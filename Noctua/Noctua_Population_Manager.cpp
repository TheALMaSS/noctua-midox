/** \file Noctua_Population_Manager.cpp
 * \brief The Noctua pronuba population manager: lists and creation, the daily
 * environment cache and larval census, landscape supply (soil suction,
 * nectar, farm records, laying sites), the host interface and output. The
 * biology is in Noctua.cpp (charter rule 6).
 *
 * <b>Run options</b> (declared here; not biology): NOCTUA_START_NUMBER
 * (founder prepupae; compiled default 0, so a run with no configuration has
 * no animals), NOCTUA_PHENOLOGY_OUTPUT and NOCTUA_PHENOLOGY_OUTPUT_FILE.
 *
 * <b>Output.</b> One optional CSV file, the daily phenology
 * (NoctuaPhenology.csv by default), one line per day written by DoLast()
 * after the day's steps; the header in the constructor names and explains
 * each column. Columns: year, day (0-364); live eggs, feeding larvae
 * (cohort members counted one by one), prepupae, pupae, females; cumulative
 * event totals (eggs laid, hatches, pupations, female and male emergences,
 * laying refusals, pesticide deaths by stage, starvation deaths); live egg
 * batches and larval objects; activity-weighted females; and the
 * output-only pattern columns (photoperiod-permitted females, M1 young-larva
 * moisture losses, M2 outbreak areas, S1 displacements, aestivating females,
 * parasitism, N8 instar-7 counts, the NO-43 decomposition). Pattern columns
 * read the animals but change nothing they use and make no random draw.
 * One exception to "read only": the S1 light-capture ring of each active
 * female (Noctua_Female::RecordLightCapture()) is filled by WritePhenology(),
 * so it is filled only when the output is on; no behaviour reads it.
 * Other ALMaSS outputs (for example probe files) are the framework's, when
 * the run configures them.
 */
#include "Noctua_Population_Manager.h"
#include "../Landscape/Calendar.h"
#include "../Landscape/FarmTreatmentRecords.h"
#include "../Landscape/Weather.h"
#include "../core/code/common/ActivityEligibility.h"

#include <algorithm>
#include <cmath>
#include <random>
#include <stdexcept>
#include <string>
#include <iterator>
#include <limits>
#include <numeric>
#include "../Landscape/ls.h"

// ============================================================================
// Soil-moisture exposure read from the landscape (manager supply)
// (from NoctuaMoistureExposure.cpp, folded in charter refactor N2, X196)
// ============================================================================

extern CfgBool cfg_soil_water_potential_on;
extern CfgInt cfg_landscape_version_year;

namespace Noctua {
namespace {
// Reads the soil-moisture exposure at (x, y) from the landscape, in the order
// the availability gates are documented at MoistureExposureStatus in
// Noctua_Population_Manager.h. Moved here from the former test seam
// NoctuaMoistureExposureDetail.h (charter refactor N1, X195).
MoistureExposure ReadMoistureExposureFrom(Landscape& source, int x, int y,
	bool enabled, int landscape_version)
{
	using Status = MoistureExposureStatus;
	const auto unavailable = [](Status status) { return MoistureExposure{status, std::nullopt}; };
	if (x < 0 || y < 0 || x >= source.SupplySimAreaWidth() || y >= source.SupplySimAreaHeight())
		throw std::invalid_argument("Noctua moisture position outside landscape");
	if (!enabled) return unavailable(Status::Disabled);
	// Only landscapes of version 2026 or later carry the soil maps used here.
	if (landscape_version < 2026) return unavailable(Status::UnsupportedLandscape);
	if (source.IsHiddenYear()) return unavailable(Status::StartupYear);
	if (!source.SupplySoilThetaAvailable()) return unavailable(Status::MapUnavailable);
	if (!source.SupplyVolumetricSoilWaterFlag()) return unavailable(Status::WeatherUnavailable);

	const double weather_theta = source.SupplyVolumetricSoilWater();
	if (!std::isfinite(weather_theta) || weather_theta < 0.0 || weather_theta > 1.0
		|| !std::isfinite(source.SupplyTemp()))
		return unavailable(Status::InvalidWeather);

	const int width = source.SupplyRaster10Width(), height = source.SupplyRaster10Height();
	if (width <= 0 || height <= 0) return unavailable(Status::RasterUnavailable);
	if (x / 10 >= width || y / 10 >= height) return unavailable(Status::OutsideRaster);
	const int anchor_x = (x / 10) * 10, anchor_y = (y / 10) * 10;
	// Soil types 1-14 are the land soil classes of the landscape's soil map.
	const auto soil_supported = [](int soil) { return soil >= 1 && soil <= 14; };
	// Soil 0 is water; out-of-range types also become water sentinels in Landscape.
	// The map is generated from the cell corner, not from the insect's polygon.
	if (!soil_supported(source.SupplySoilType(x, y))) return unavailable(Status::NonSoilLocation);
	if (!soil_supported(source.SupplySoilType(anchor_x, anchor_y)))
		return unavailable(Status::NonSoilRasterCell);

	const double theta = source.SupplySoilTheta(x, y);
	if (!std::isfinite(theta) || theta < 0.0 || theta > 1.0)
		return unavailable(Status::InvalidTheta);
	const double suction = source.SupplySoilWaterPotential(x, y);
	// Zero has no valid land-soil interpretation in the current Landscape API.
	// The response kernel independently permits zero for other validated sources.
	if (suction == 0.0) return unavailable(Status::ZeroSentinel);
	// Match the current float pF inversion's [0,7] search range, not biology.
	constexpr double wet_limit = 1e-4, dry_limit = 1e3;
	constexpr double tolerance = 8.0 * std::numeric_limits<float>::epsilon();
	if (!std::isfinite(suction) || suction < wet_limit * (1.0 - tolerance)
		|| suction > dry_limit * (1.0 + tolerance))
		return unavailable(Status::InvalidSuction);
	const auto boundary = suction <= wet_limit * (1.0 + tolerance)
		? MoistureNumericalBoundary::WetLimit
		: suction >= dry_limit * (1.0 - tolerance)
		? MoistureNumericalBoundary::DryLimit : MoistureNumericalBoundary::Interior;
	return {Status::Available, MoistureObservation{suction, theta, source.SupplyGlobalDate(),
		anchor_x, anchor_y, boundary}};
}
}

MoistureExposure ReadMoistureExposure(Landscape& landscape, int x, int y)
{
	return ReadMoistureExposureFrom(landscape, x, y,
		cfg_soil_water_potential_on.value(), cfg_landscape_version_year.value());
}
}


// Existing ALMaSS globals: worker count and the ALMaSS random stream.
extern int g_thread_count;
extern thread_local std::mt19937 g_generator;

// ---------------------------------------------------------------------------
// Manager settings: founders and output. The biological parameters are Cfg
// keys in Noctua.cpp, held as static members of the animal classes (charter
// rule 7; refactor package N3, X197).
// ---------------------------------------------------------------------------

// --- Founders and output ---
/// Number of founders: arrested prepupae placed at random host-habitat cells
/// on the first day (Noctua overwinters as larvae; user decision X168).
/// A run setting, not a biological value; 0 places no founders.
CfgInt cfg_NoctuaStartNumber("NOCTUA_START_NUMBER", CFG_CUSTOM, 0, 0, 10000000);
/// Write one line of stage counts and event totals per day (output only).
CfgBool cfg_NoctuaPhenologyOutput("NOCTUA_PHENOLOGY_OUTPUT", CFG_CUSTOM, false);
/// File name of the daily phenology output.
CfgStr cfg_NoctuaPhenologyOutputFile("NOCTUA_PHENOLOGY_OUTPUT_FILE", CFG_CUSTOM, "NoctuaPhenology.csv");

void Noctua_Population_Manager::SetParameterValues()
{
	// The biological parameters are held by the animal classes (charter
	// rule 7; moved from the manager in refactor package N3, X197).
	Noctua_Base::SetParameterValues();
	Noctua_EggBatch::SetParameterValues();
	Noctua_Larva::SetParameterValues();
	Noctua_Pupa::SetParameterValues();
	Noctua_Female::SetParameterValues();
}

Noctua_Population_Manager::Noctua_Population_Manager(Landscape* const landscape)
	: Population_Manager(landscape, static_cast<int>(NoctuaLifeStage::Count)),
	  m_LarvaePerPolygon(static_cast<std::size_t>(landscape->SupplyLECount()), 0),
	  m_DailyTemperature(landscape->SupplyTemp()),
	  m_FlowerPatches(landscape)
{
	// The density census and same-day transitions assume serial processing.
	if (g_thread_count != 1 || omp_get_max_threads() != 1)
		throw std::invalid_argument("Noctua manager currently requires one worker");
	SetParameterValues();
	// The adults see only their species' accessible share (1 - s) of the
	// flower food (FC-2, user decision L-85; NOCTUA_FLOWER_COMPETITION).
	m_FlowerPatches.SetCompetitionShare(Noctua_Female::FlowerCompetitionShare());
	m_OutbreakThisYear.assign(static_cast<std::size_t>(landscape->SupplyLECount()), 0);
	// M2 instar-3+ census (output only, NO-71; user decision Q-NO-69c).
	m_Instar3PlusPerPolygon.assign(static_cast<std::size_t>(landscape->SupplyLECount()), 0);
	m_OutbreakInstar3PlusThisYear.assign(static_cast<std::size_t>(landscape->SupplyLECount()), 0);
	// Surface census by development, kept only when size-asymmetric crowding
	// is on (NO-83, NOC-45; the default since NO-85), so a run with the key
	// off carries no extra memory.
	if (Noctua_Larva::m_CrowdingSizeAsymmetric)
		m_SurfaceCensusStart.assign(static_cast<std::size_t>(landscape->SupplyLECount()) + 1, 0);
	m_ListNames[static_cast<unsigned>(NoctuaLifeStage::Egg)] = "Noctua_EggBatch";
	m_ListNames[static_cast<unsigned>(NoctuaLifeStage::Larva)] = "Noctua_Larva";
	m_ListNames[static_cast<unsigned>(NoctuaLifeStage::Pupa)] = "Noctua_Pupa";
	m_ListNames[static_cast<unsigned>(NoctuaLifeStage::Female)] = "Noctua_Female";
	m_ListNameLength = static_cast<int>(NoctuaLifeStage::Count);
	m_SimulationName = "Noctua";
	StateNames[static_cast<int>(NoctuaState::Initial)] = "Initial";
	StateNames[static_cast<int>(NoctuaState::Develop)] = "Develop";
	StateNames[static_cast<int>(NoctuaState::Dormant)] = "Dormant";
	StateNames[static_cast<int>(NoctuaState::Die)] = "Die";
	StateNames[static_cast<int>(NoctuaState::Remove)] = "Remove";
	StateNamesLength = 5;
	if (cfg_NoctuaPhenologyOutput.value()) {
		m_PhenologyOutput.open(cfg_NoctuaPhenologyOutputFile.value());
		m_PhenologyOutput << "year,day,egg,larva,prepupa,pupa,female,eggs_laid,hatches,"
			"pupations,female_emergences,male_emergences,laying_refusals,"
			// Pesticide deaths (user decision X240, i; appended; 0 with the
			// engine off); egg and pupal deaths appended at X3c (user
			// decision X241).
			"larval_pesticide_deaths,female_pesticide_deaths,"
			"egg_pesticide_deaths,pupal_pesticide_deaths,"
			// Starvation of females (M5, X253; appended).
			"female_starvation_deaths,"
			// Live egg batches, the egg objects (N-14; appended): the egg
			// column is the live eggs, the sum of the batch counts.
			"egg_batches,"
			// Live larval objects: cohorts and individual larvae (N-18; appended).
			"larval_objects,"
			// Activity-weighted adult count (user decision L-20; appended).
			"adult_activity_weighted,"
			// Output-only pattern columns (NO-32, L-109; appended):
			// females past their photoperiod latch, and their activity
			// weight (P1, P8 with and without pre-laying females);
			// M1 young-larva member-days and expected moisture losses by
			// side; M2 host area, outbreak area this year and today's
			// largest polygon density; S1 virtual MRR displacement.
			"female_permitted,adult_activity_weighted_permitted,"
			"young_larva_days,young_larva_moisture_wet_losses,young_larva_moisture_dry_losses,"
			"host_area_m2,larval_outbreak_area_m2,larval_max_polygon_density_m2,"
			"s1_displacement_sum_m,s1_displacement_count,"
			// NO-34 (Q-NO-33b, Q-NO-32b; appended): live females
			// aestivating today (not counted in adult_activity_weighted
			// since NO-34, user decision L-121), this year's parasitism
			// probability at pupation, prepupae killed by it (cumulative).
			"female_aestivating,pupation_parasitism_probability,pupation_parasitism_deaths,"
			// NO-36 (user decision Q-NO-35c; appended): S1 virtual
			// mark-recapture at light, cumulative sum and count of the
			// displacements between captures 1-7 days apart.
			"s1_light_displacement_sum_m,s1_light_displacement_count,"
			// NO-38 (appended): S1 in the trap-network form of Merckx et
			// al. (2009): capture pairs 2-40 days apart, cumulative.
			"s1_trap_displacement_sum_m,s1_trap_pairs,s1_trap_pairs_lt100m,s1_trap_pairs_100_300m,"
			"s1_trap_pairs_300_700m,s1_trap_pairs_700_1500m,s1_trap_pairs_ge1500m,"
			// NO-42 (pattern N8, user brief L-146; appended): larvae that
			// entered instar 7 and the adults (both sexes) they produced,
			// cumulative; founders (prepupae) are in neither.
			"instar7_entries,instar7_adults,"
			// NO-43 (user, 18 November 2026; appended): the parts of the
			// trap-count metric kept apart, so phenology (who is alive) and
			// activity (who of them flies) can be judged separately.
			// Live females not yet released by the photoperiod; of those, the
			// ones not aestivating tonight (not in summer rest; CR-1 F4);
			// females active tonight (not aestivating, night open to flight);
			// females that drank nectar tonight; females emerged today;
			// females that died today (signed; CR-1 F5).
			"female_prerelease,female_prerelease_active,female_active_tonight,female_fed_tonight,"
			"female_emerged_today,female_deaths_today,"
			// NO-71 (user decision Q-NO-69c; appended): M2 on feeding
			// cutworms only. Area of host and other polygons whose census of
			// instars 3-7 (no prepupae) has exceeded 10 per m2 this year, and
			// today's largest such polygon density. The all-instar columns
			// above are kept unchanged.
			"larval_outbreak_area_m2_i3plus,larval_max_polygon_density_m2_i3plus\n";
	}
	// Catalogue of host-habitat polygons for laying-site choice (X170): one
	// valid cell and the area of each polygon of a host element type.
	for (int i = 0; i < landscape->SupplyLECount(); ++i) {
		LE* const element = landscape->SupplyLEPointer(i);
		if (!Noctua::Reference::IsHostElement(element->GetElementType())) continue;
		m_HostAreaM2 += element->GetArea(); // M2 output denominator (NO-32)
		const int vx = element->GetValidX(), vy = element->GetValidY();
		if (vx < 0 || vy < 0 || landscape->SupplyPolyRef(vx, vy) != element->GetPoly()) continue;
		m_LayingSites.push_back({vx, vy, element->GetArea()});
	}
	// The year's longest day at this landscape's latitude (calendar day
	// lengths, sunrise to sunset), the reference of the photoperiod release
	// (Q-NO-33c, NO-34). Fixed for the run; no draw.
	for (int day = 0; day < 365; ++day) {
		const int minutes = m_TheLandscape->SupplyDaylength(static_cast<long>(day));
		if (minutes > m_LongestDayLengthMinutes) { m_LongestDayLengthMinutes = minutes; m_LongestDayInYear = day; }
	}
	SeedFounders();
}

void Noctua_Population_Manager::Run(const int steps)
{
	if (g_thread_count != 1 || omp_get_max_threads() != 1)
		throw std::invalid_argument("Noctua manager currently requires one worker");
	Population_Manager::Run(steps);
}

void Noctua_Population_Manager::ValidatePosition(const int x, const int y) const
{
	if (x < 0 || y < 0 || x >= m_TheLandscape->SupplySimAreaWidth()
		|| y >= m_TheLandscape->SupplySimAreaHeight())
		throw std::invalid_argument("Noctua position outside landscape");
}

// ---------------------------------------------------------------------------
// Creation
// ---------------------------------------------------------------------------

TAnimal* Noctua_Population_Manager::CreateObjects(const NoctuaLifeStage stage,
	const struct_Noctua& data, const int number)
{
	ValidatePosition(data.x, data.y);
	const auto index = static_cast<unsigned>(stage);
	TAnimal* animal = nullptr;
	for (int i = 0; i < number; ++i) {
		switch (stage) {
		case NoctuaLifeStage::Egg:
			animal = new Noctua_EggBatch(data.x, data.y, m_TheLandscape, this, data.progress, data.count);
			break;
		case NoctuaLifeStage::Larva: {
			auto* const larva = new Noctua_Larva(data.x, data.y, m_TheLandscape, this, data.larva, data.count);
			// Register the larva in the host register (X171; host interface
			// below): one identity per larva, a block of them for a cohort (N-18).
			larva->SetHostIds(m_NextHostId, data.count);
			if (larva->IsCohort()) m_Cohorts[m_NextHostId] = larva;
			else m_Hosts[m_NextHostId] = larva;
			m_NextHostId += static_cast<std::uint64_t>(data.count);
			animal = larva;
			break;
		}
		case NoctuaLifeStage::Pupa:
			animal = new Noctua_Pupa(data.x, data.y, m_TheLandscape, this, data.progress);
			break;
		case NoctuaLifeStage::Female: {
			// Individual allocation, drawn from the ALMaSS random stream.
			const auto a = Noctua_Female::DrawAllocation();
			animal = new Noctua_Female(data.x, data.y, m_TheLandscape, this,
				{a.photoperiod_release_fall_h, a.lifespan_days},
				{Noctua_Female::m_MaturationDelayDays, Noctua_Female::m_LayingWindowDays},
				a.lifetime_eggs, a.batches, a.aestivation_temperature_c);
			break;
		}
		default:
			throw std::invalid_argument("Noctua: no such life stage");
		}
		PushIndividual(index, animal);
		IncLiveArraySize(index);
		if (data.step_done) animal->SetStepDone(true);
	}
	return animal;
}

Noctua_EggBatch* Noctua_Population_Manager::CreateEgg(const int x, const int y, const double progress,
	const int eggs)
{
	struct_Noctua data;
	data.x = x; data.y = y; data.progress = progress; data.count = eggs;
	return static_cast<Noctua_EggBatch*>(CreateObjects(NoctuaLifeStage::Egg, data));
}

Noctua_Larva* Noctua_Population_Manager::CreateLarva(const int x, const int y,
	const Noctua::LarvalDevelopmentState state, const int count)
{
	struct_Noctua data;
	data.x = x; data.y = y; data.larva = state; data.count = count;
	return static_cast<Noctua_Larva*>(CreateObjects(NoctuaLifeStage::Larva, data));
}

Noctua_Larva* Noctua_Population_Manager::CreateIndividualFromCohort(Noctua_Larva& cohort, const std::uint64_t id)
{
	if (!cohort.IsCohort() || !cohort.HasMember(id))
		throw std::logic_error("Noctua: no such cohort member");
	// The member keeps its identity, place, development, day state and burden.
	auto* const larva = new Noctua_Larva(cohort.Supply_m_Location_x(), cohort.Supply_m_Location_y(),
		m_TheLandscape, this, {cohort.Stage(), cohort.DevelopmentProgress()});
	larva->SetHostIds(id, 1);
	m_Hosts[id] = larva;
	const auto index = static_cast<unsigned>(NoctuaLifeStage::Larva);
	PushIndividual(index, larva);
	IncLiveArraySize(index);
	cohort.CopyStateTo(*larva);
	return larva;
}

Noctua_Larva* Noctua_Population_Manager::FindLarva(const std::uint64_t id) const
{
	const auto individual = m_Hosts.find(id);
	if (individual != m_Hosts.end())
		return individual->second->GetCurrentStateNo() >= 0 ? individual->second : nullptr;
	// The cohort whose identity block starts at or before id (blocks do not overlap).
	auto cohort = m_Cohorts.upper_bound(id);
	if (cohort == m_Cohorts.begin()) return nullptr;
	--cohort;
	Noctua_Larva* const larva = cohort->second;
	return larva->GetCurrentStateNo() >= 0 && larva->HasMember(id) ? larva : nullptr;
}

Noctua_Larva* Noctua_Population_Manager::IndividualiseHost(const std::uint64_t id)
{
	Noctua_Larva* const larva = FindLarva(id);
	if (!larva || !larva->IsCohort()) return larva;
	Noctua_Larva* const individual = CreateIndividualFromCohort(*larva, id);
	if (!larva->RemoveMember(id)) larva->KillThis(); // its last member left
	return individual;
}

void Noctua_Population_Manager::ForgetCohort(const std::uint64_t first_id)
{
	m_Cohorts.erase(first_id);
}

std::uint64_t Noctua_Population_Manager::LiveLarvae()
{
	std::uint64_t larvae = 0;
	for (auto* list : (*SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Larva)])
		for (auto* animal : *list)
			if (animal->GetCurrentStateNo() >= 0) larvae += static_cast<Noctua_Larva*>(animal)->Count();
	return larvae;
}

Noctua_Pupa* Noctua_Population_Manager::CreatePupa(const int x, const int y, const double progress)
{
	struct_Noctua data;
	data.x = x; data.y = y; data.progress = progress;
	return static_cast<Noctua_Pupa*>(CreateObjects(NoctuaLifeStage::Pupa, data));
}

Noctua_Female* Noctua_Population_Manager::CreateFemale(const int x, const int y)
{
	struct_Noctua data;
	data.x = x; data.y = y;
	return static_cast<Noctua_Female*>(CreateObjects(NoctuaLifeStage::Female, data));
}

int Noctua_Population_Manager::CreateEggClutch(const int x, const int y, const int count)
{
	ValidatePosition(x, y);
	if (count < 0) throw std::invalid_argument("Noctua clutch size must be non-negative");
	// The clutch is one egg batch (N-14; NOC-31). Laid eggs develop from the
	// next day, even if the scheduler repeats a pass.
	struct_Noctua data;
	data.x = x; data.y = y; data.step_done = true; data.count = count;
	if (count > 0) CreateObjects(NoctuaLifeStage::Egg, data);
	return count;
}

void Noctua_Population_Manager::SeedFounders()
{
	const int founders = cfg_NoctuaStartNumber.value();
	if (founders <= 0) return;
	const int width = m_TheLandscape->SupplySimAreaWidth();
	const int height = m_TheLandscape->SupplySimAreaHeight();
	std::uniform_int_distribution<int> random_x(0, width - 1), random_y(0, height - 1);
	// Arrested prepupae have completed feeding development (the feeding
	// fraction of the larval budget) and wait for spring release.
	const Noctua::LarvalDevelopmentState prepupa{Noctua::LarvalStage::Prepupa,
		Noctua_Larva::m_FeedingDevelopmentFraction};
	long long attempts = 0;
	const long long limit = 10000LL * founders;
	int placed = 0;
	while (placed < founders) {
		if (++attempts > limit)
			throw std::runtime_error("Noctua founders: too little host habitat in the landscape");
		const int x = random_x(g_generator), y = random_y(g_generator);
		if (!Noctua::Reference::IsHostElement(m_TheLandscape->SupplyElementType(x, y))) continue;
		CreateLarva(x, y, prepupa);
		++placed;
	}
}

// ---------------------------------------------------------------------------
// Life-stage transitions requested by animals
// ---------------------------------------------------------------------------

// Stage-day rule (package SD-1, user decision Q-MX6-3): a successor created
// by a change of stage is created already stepped, so it first acts on the
// next day (BeginStep and Step); today was the old stage's day. The share of
// today the old stage did not need is handed on (SetCarriedDayFraction()).

Noctua_Larva* Noctua_Population_Manager::HatchLarvae(const int x, const int y, const int count,
	const double carried)
{
	struct_Noctua data;
	data.x = x; data.y = y; data.count = count; data.step_done = true;
	auto* const larva = static_cast<Noctua_Larva*>(CreateObjects(NoctuaLifeStage::Larva, data));
	larva->SetCarriedDayFraction(carried);
	m_HatchEvents += static_cast<std::uint64_t>(count);
	return larva;
}

Noctua_Pupa* Noctua_Population_Manager::Pupate(const int x, const int y, const double carried)
{
	struct_Noctua data;
	data.x = x; data.y = y; data.step_done = true;
	auto* const pupa = static_cast<Noctua_Pupa*>(CreateObjects(NoctuaLifeStage::Pupa, data));
	pupa->SetCarriedDayFraction(carried);
	++m_PupationEvents;
	return pupa;
}

Noctua_Female* Noctua_Population_Manager::EmergeAdult(const int x, const int y, const bool female)
{
	if (female) {
		struct_Noctua data;
		data.x = x; data.y = y; data.step_done = true;
		auto* const adult = static_cast<Noctua_Female*>(CreateObjects(NoctuaLifeStage::Female, data));
		++m_FemaleEmergences;
		return adult;
	}
	++m_MaleEmergences;
	return nullptr;
}

void Noctua_Population_Manager::RecordPesticideDeath(const NoctuaLifeStage stage, const int deaths)
{
	if (deaths < 0) throw std::invalid_argument("Noctua: negative pesticide deaths");
	if (stage != NoctuaLifeStage::Egg && stage != NoctuaLifeStage::Larva && deaths != 1)
		throw std::invalid_argument("Noctua: only an egg batch or a larval cohort records several pesticide deaths");
	switch (stage) {
	case NoctuaLifeStage::Egg: m_EggPesticideDeaths += static_cast<std::uint64_t>(deaths); break;
	case NoctuaLifeStage::Larva: m_LarvalPesticideDeaths += static_cast<std::uint64_t>(deaths); break;
	case NoctuaLifeStage::Pupa: ++m_PupalPesticideDeaths; break;
	case NoctuaLifeStage::Female: ++m_FemalePesticideDeaths; break;
	default: throw std::invalid_argument("Noctua: no such life stage");
	}
}

// ---------------------------------------------------------------------------
// Soil moisture supplied to the immature stages
// ---------------------------------------------------------------------------

namespace Noctua {
const std::vector<std::pair<int, int>>& WaterCellSearchOffsets()
{
	// Built for the current radius (NOCTUA_WATER_CELL_SEARCH_RADIUS_M) and
	// rebuilt only if the radius changes (the Noctua manager runs on one
	// worker, so no other thread reads the list meanwhile).
	static int built_for = -1;
	static std::vector<std::pair<int, int>> offsets;
	if (built_for == Noctua_Base::m_WaterCellSearchRadiusM) return offsets;
	built_for = Noctua_Base::m_WaterCellSearchRadiusM;
	offsets = [] {
		const int reach = Noctua_Base::m_WaterCellSearchRadiusM / 10; // in 10 m blocks
		std::vector<std::pair<int, int>> list;
		for (int dy = -reach; dy <= reach; ++dy)
			for (int dx = -reach; dx <= reach; ++dx)
				if ((dx || dy) && dx * dx + dy * dy <= reach * reach) list.push_back({dx, dy});
		// Clockwise bearing from north (dy < 0 is north): 0 for N, 90 for E.
		const auto bearing = [](const std::pair<int, int>& o) {
			const double b = std::atan2(static_cast<double>(o.first), static_cast<double>(-o.second));
			return b < 0.0 ? b + 2.0 * 3.14159265358979323846 : b;
		};
		std::sort(list.begin(), list.end(), [&](const auto& a, const auto& b) {
			const int da = a.first * a.first + a.second * a.second;
			const int db = b.first * b.first + b.second * b.second;
			return da != db ? da < db : bearing(a) < bearing(b);
		});
		return list;
	}();
	return offsets;
}

std::optional<std::pair<int, int>> NearestBlockWithValue(const int x, const int y, const int width,
	const int height, const std::function<bool(int, int)>& has_value)
{
	for (const auto& [dx, dy] : WaterCellSearchOffsets()) {
		// The block's generating corner; the landscape is toroidal, so the
		// edges wrap.
		const int nx = (((x / 10) + dx) * 10 % width + width) % width;
		const int ny = (((y / 10) + dy) * 10 % height + height) % height;
		if (has_value(nx, ny)) return std::make_pair(nx, ny);
	}
	return std::nullopt;
}
} // namespace Noctua

// Deviation NOC-11: water cells take the nearest land 10 m block within 50 m (X200, N-7).
double Noctua_Population_Manager::SoilSuctionAt(const int x, const int y) const
{
	using Status = Noctua::MoistureExposureStatus;
	const auto exposure = Noctua::ReadMoistureExposure(*m_TheLandscape, x, y);
	if (exposure.status == Status::Available && exposure.observation)
		return exposure.observation->suction_mpa;

	// Water cells (user decisions X200, N-7). The 10 m moisture raster takes its
	// soil from the cell corner, so an immature on land can sit on a raster cell
	// generated from water (soil code 0), or on a land cell coded as water. Water
	// has no soil suction, and an immature in host habitat is not in open water,
	// so the cell takes the value of the nearest land 10 m cell within 50 m, in
	// the fixed order of WaterCellSearchOffsets() (the eight neighbours first,
	// N, E, S, W, NE, SE, SW, NW, as X200; then outwards ring by ring, N-7:
	// DK_ID127 has host cells whose eight neighbours are all water, NO-9). The
	// order is fixed (no random draw) so the random stream is unchanged.
	// Missing soil (-9999) is not water: it is a landscape error and still stops
	// the run, as does any other reason and water with no land within 50 m (no
	// silent defaults).
	const bool water = (exposure.status == Status::NonSoilLocation
			&& m_TheLandscape->SupplySoilType(x, y) == 0)
		|| (exposure.status == Status::NonSoilRasterCell
			&& m_TheLandscape->SupplySoilType((x / 10) * 10, (y / 10) * 10) == 0);
	if (water) {
		double suction = 0.0;
		const auto found = Noctua::NearestBlockWithValue(x, y, m_TheLandscape->SupplySimAreaWidth(),
			m_TheLandscape->SupplySimAreaHeight(), [&](int nx, int ny) {
				// The block is read at its own corner, which generates its value.
				const auto neighbour = Noctua::ReadMoistureExposure(*m_TheLandscape, nx, ny);
				if (neighbour.status != Status::Available || !neighbour.observation) return false;
				suction = neighbour.observation->suction_mpa;
				return true;
			});
		if (found) return suction;
	}
	throw std::runtime_error(std::string("Noctua moisture unavailable: ")
		+ Noctua::MoistureExposureStatusName(exposure.status)
		+ (water ? " (water cell with no land within 50 m)" : ""));
}

// ---------------------------------------------------------------------------
// Adults
// ---------------------------------------------------------------------------

// Deviation NOC-16: rain and wind flight gates added to the temperature gate (X133).
void Noctua_Population_Manager::NightFlightInputs(std::array<ActivityEligibility::HourlyWeather, 24>& weather,
	ActivityEligibility::Thresholds& thresholds) const
{
	for (int h = 0; h < 24; ++h)
		weather[h] = {g_weather->GetTempHour(h), g_weather->GetRainHour(h), g_weather->GetWindHour(h)};
	thresholds = ActivityEligibility::Thresholds{};
	thresholds.min_temperature_c = Noctua_Female::m_FlightMinimumTemperature;
	thresholds.max_rainfall_mm_per_hour = Noctua_Female::m_FlightMaximumRain;
	thresholds.max_wind_m_per_sec = Noctua_Female::m_FlightMaximumWind;
	// An hour between sunset and sunrise is open to flight if it passes all
	// three gates (X133 decision 6).
	thresholds.use_wind_gate = true;
}

double Noctua_Population_Manager::NocturnalActivityFraction() const
{
	const double sunrise = g_date->SunRiseTime() / 60.0;
	const double sunset = g_date->SunSetTime() / 60.0;
	std::array<ActivityEligibility::HourlyWeather, 24> weather{};
	ActivityEligibility::Thresholds thresholds;
	NightFlightInputs(weather, thresholds);
	return ActivityEligibility::AssessNocturnal(weather, sunrise, sunset, thresholds).active_fraction;
}

void Noctua_Population_Manager::NightFlightHours(bool a_hours[24]) const
{
	std::fill(a_hours, a_hours + 24, false);
	std::array<ActivityEligibility::HourlyWeather, 24> weather{};
	ActivityEligibility::Thresholds thresholds;
	NightFlightInputs(weather, thresholds);
	// The night window of AssessNocturnal(): whole hours from sunset to 23,
	// then from 0 to the hour before sunrise; each is tested alone.
	const int sunset = static_cast<int>(g_date->SunSetTime() / 60.0);
	const int sunrise = static_cast<int>(g_date->SunRiseTime() / 60.0);
	const auto open = [&](int h) {
		return ActivityEligibility::AssessWindow(weather, h, h + 1, thresholds).eligible_hours > 0.0;
	};
	for (int h = std::max(0, sunset); h < 24; ++h) a_hours[h] = open(h);
	for (int h = 0; h < std::min(24, sunrise); ++h) a_hours[h] = open(h);
}

Noctua::PatchNectar Noctua_Population_Manager::CurrentPatchNectar(const int x, const int y) const
{
	const Pollinator::StandingFlowerFood standing = m_FlowerPatches.FoodAt(x, y);
	Noctua::PatchNectar nectar;
	// Only nectar the live cell map reaches.
	if (!standing.nectar_reachable) return nectar;
	nectar.sugarMg = standing.nectar_mg;
	if (standing.area_m2 > 0.0) nectar.sugarDensityMgPerM2 = standing.nectar_mg / standing.area_m2;
	return nectar;
}

double Noctua_Population_Manager::TakeNectarSugar(const int x, const int y, const double sugarMg)
{
	return m_FlowerPatches
		.Take(m_TheLandscape->SupplyPolyRefIndex(x, y), Pollinator::FlowerResourceKind::Nectar, sugarMg)
		.nutrient_mg;
}

std::vector<Pollinator::FoodPatchCandidate> Noctua_Population_Manager::NectarPatchesInRange(
	const int x, const int y, const double maximumDistance) const
{
	return m_FlowerPatches.PatchesInRange(x, y, Pollinator::FlowerResourceKind::Nectar, maximumDistance);
}

std::vector<Noctua_Population_Manager::LayingSite>
Noctua_Population_Manager::LayingSitesWithin(const int x, const int y, const double range_m) const
{
	// Linear scan of the host-polygon catalogue with toroidal distance. The
	// catalogue holds one cell per polygon, so a large polygon is reached
	// when that cell is in range.
	const double width = m_TheLandscape->SupplySimAreaWidth();
	const double height = m_TheLandscape->SupplySimAreaHeight();
	std::vector<LayingSite> sites;
	for (const auto& site : m_LayingSites) {
		double dx = std::abs(site.x - x), dy = std::abs(site.y - y);
		dx = std::min(dx, width - dx);
		dy = std::min(dy, height - dy);
		if (std::hypot(dx, dy) <= range_m) sites.push_back(site);
	}
	return sites;
}

bool Noctua_Population_Manager::VegetationRemovedToday(const int x, const int y) const
{
	return LandscapeTreatments::HarvestOrCutting(FarmTreatmentsAt(x, y));
}

void Noctua_Population_Manager::LayClutch(const Noctua_Female& female, const int eggs)
{
	// Her first batch is the one laid before the schedule records a laying day.
	const bool first = !female.Schedule().FirstLayingDay().has_value();
	CreateEggClutch(female.Supply_m_Location_x(), female.Supply_m_Location_y(), eggs);
	m_EggsLaid += static_cast<std::uint64_t>(eggs);
	if (first) { ++m_FirstLayingEvents; m_FirstBatchEggs += static_cast<std::uint64_t>(eggs); }
	else ++m_LaterLayingEvents;
}

// ---------------------------------------------------------------------------
// Daily environment and census (mortality is in the animals since N4, X198)
// ---------------------------------------------------------------------------

std::vector<FarmToDo> Noctua_Population_Manager::FarmTreatmentsAt(const int x, const int y) const
{
	return m_TheLandscape->SupplyFarmTreatmentRecords(x, y);
}

void Noctua_Population_Manager::DoFirst()
{
	Population_Manager::DoFirst();
	m_DailyTemperature = m_TheLandscape->SupplyTemp();
	m_MinimumTemperature = m_TheLandscape->SupplyMinTemp();
	// 7-day mean air temperature, today and the six days before, from the
	// landscape's daily means (Q-NO-33b; as the NO-33 replay;
	// NOCTUA_AESTIVATION_WINDOW_DAYS, 7 by default). Fewer days only before
	// the weather record starts.
	{
		const long today = m_TheLandscape->SupplyGlobalDate();
		const int days = static_cast<int>(std::min<long>(Noctua_Female::m_AestivationWindowDays, today + 1));
		double sum = 0.0;
		for (int i = 0; i < days; ++i) sum += m_TheLandscape->SupplyTemp(today - i);
		m_WeeklyMeanTemperature = sum / days;
	}
	// Today's day length below the year's longest day (h): 0 up to the longest
	// day, then the fall since it (Q-NO-33c).
	{
		const int day = m_TheLandscape->SupplyDayInYear();
		m_DayLengthFallHours = day < m_LongestDayInYear ? 0.0
			: (m_LongestDayLengthMinutes - m_TheLandscape->SupplyDaylength(static_cast<long>(day))) / 60.0;
		// Today's day length (h): the prepupal diapause cue (NO-50, NOC-39).
		m_DayLengthHours = m_TheLandscape->SupplyDaylength(static_cast<long>(day)) / 60.0;
	}
	// This year's parasitism probability at pupation, drawn once a year,
	// uniform in [0, maximum] (Q-NO-32b, L-114; Deviation NOC-34). No draw
	// when the maximum is 0 (off).
	if (m_TheLandscape->SupplyYearNumber() != m_PupationParasitismYear) {
		m_PupationParasitismYear = m_TheLandscape->SupplyYearNumber();
		m_PupationParasitismThisYear = Noctua_Larva::m_PupationParasitismMaximum > 0.0
			? Noctua_Larva::m_PupationParasitismMaximum * g_rand_uni_fnc() : 0.0;
	}
	// One open hour is enough for flight tonight; on a night with none the
	// females do not fly, feed or lay (X133).
	m_NightActivityFraction = NocturnalActivityFraction();
	m_NightFlightPossible = m_NightActivityFraction > 0.0;
	{
		bool hours[24];
		NightFlightHours(hours);
		m_NightFlightHourCount = static_cast<int>(std::count(hours, hours + 24, true));
	}
	// Tonight's flower patches for the females (shared supply; M5, X253).
	m_FlowerPatches.RebuildCatalogues();
	if (!std::isfinite(m_DailyTemperature))
		throw std::invalid_argument("Noctua daily temperature must be finite");
	// Cohorts that reached their split instar yesterday become individual
	// larvae before today's census and steps (N-18; a list cannot gain
	// animals while it is stepped). The census total is unchanged.
	for (Noctua_Larva* const cohort : m_CohortsToSplit)
		if (cohort->GetCurrentStateNo() >= 0) cohort->SplitIntoIndividuals();
	m_CohortsToSplit.clear();
	RebuildLarvalDensity();
	// The winter-onset and cultivation kills are applied by each egg, larva
	// and pupa in its BeginStep() (refactor N4, X198).
}

// Deviation NOC-25: Eq. 3 density d = larvae and prepupae per 100 m2 of their polygon (N-1, NO-7).
void Noctua_Population_Manager::RebuildLarvalDensity()
{
	// Start-of-day census of live larvae and prepupae (X15/X16), counted per
	// landscape polygon (N-1, 23 October 2026): Eq. 3 crowding is the number
	// of larvae against the host area that supports them, so it rises with
	// the number of clutches laid in a polygon, not with the size of one
	// clutch. All instars and prepupae count equally; hatchlings join
	// tomorrow's census; deaths today do not lower today's density.
	m_HasLarvalDensitySnapshot = false;
	std::fill(m_LarvaePerPolygon.begin(), m_LarvaePerPolygon.end(), 0);
	const bool by_development = Noctua_Larva::m_CrowdingSizeAsymmetric; // NO-83, NOC-45
	m_SurfaceCensusRecords.clear();
	for (auto* list : (*SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Larva)])
		for (auto* animal : *list) {
			if (animal->GetCurrentStateNo() < 0) continue;
			const auto* larva = static_cast<Noctua_Larva*>(animal);
			const auto polygon = static_cast<std::size_t>(m_TheLandscape->SupplyPolyRefIndex(
				larva->Supply_m_Location_x(), larva->Supply_m_Location_y()));
			const auto members = static_cast<std::uint64_t>(larva->Count()); // a cohort counts all its members (N-18)
			m_LarvaePerPolygon.at(polygon) += members;
			// Size-asymmetric crowding counts only the surface instars 1-6:
			// instar 7 and the prepupa lie singly in the soil (formal model
			// p. 10) and neither take nor, under this rule, give crowding.
			if (by_development && larva->Stage() < Noctua::LarvalStage::Seventh)
				m_SurfaceCensusRecords.push_back({polygon, larva->DevelopmentProgress(), members});
		}
	if (by_development) BuildSurfaceCensusByDevelopment();
	m_HasLarvalDensitySnapshot = true;
	TallyCensusOutputs();
}

// Deviation NOC-45: size-asymmetric crowding, d = surface larvae at least as far developed, per 100 m2 of the polygon (NO-83).
void Noctua_Population_Manager::BuildSurfaceCensusByDevelopment()
{
	// Exact, not binned: the larvae of a polygon at each development progress
	// and the running total from the most developed down. Within instars 1-6
	// all larvae of a polygon develop at the curve's rate (no individual rate
	// before instar 7, NOC-36), so those hatched on the same day share their
	// progress exactly and a polygon has about one entry per hatch day; the
	// sort is over the surface larval objects (mostly egg-batch cohorts),
	// which the census visits anyway.
	auto& records = m_SurfaceCensusRecords;
	std::sort(records.begin(), records.end(), [](const SurfaceCensusRecord& a, const SurfaceCensusRecord& b) {
		return a.polygon != b.polygon ? a.polygon < b.polygon : a.progress > b.progress;
	});
	std::fill(m_SurfaceCensusStart.begin(), m_SurfaceCensusStart.end(), 0);
	m_SurfaceCensus.resize(records.size());
	std::uint64_t at_least = 0;
	for (std::size_t i = 0; i < records.size(); ++i) {
		if (i == 0 || records[i].polygon != records[i - 1].polygon) at_least = 0;
		// Running total in order of falling progress: for the last of a run
		// of equal progress it includes the whole run, which is the entry the
		// query finds, so larvae at equal progress crowd each other.
		at_least += records[i].count;
		m_SurfaceCensus[i] = {records[i].progress, at_least};
		++m_SurfaceCensusStart.at(records[i].polygon + 1);
	}
	std::partial_sum(m_SurfaceCensusStart.begin(), m_SurfaceCensusStart.end(), m_SurfaceCensusStart.begin());
}

void Noctua_Population_Manager::TallyCensusOutputs()
{
	// Output only (NO-32): reads the census, changes nothing the animals see.
	// M1: young-larva member-days (instars 1-3).
	// M2 since NO-71: the feeding-cutworm census per polygon, instars 3-7
	// (see m_Instar3PlusPerPolygon for why instars 1-2 and prepupae are out).
	std::fill(m_Instar3PlusPerPolygon.begin(), m_Instar3PlusPerPolygon.end(), 0);
	for (auto* list : (*SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Larva)])
		for (auto* animal : *list) {
			if (animal->GetCurrentStateNo() < 0) continue;
			const auto* larva = static_cast<Noctua_Larva*>(animal);
			const auto stage = larva->Stage();
			if (stage == Noctua::LarvalStage::First || stage == Noctua::LarvalStage::Second
				|| stage == Noctua::LarvalStage::Third)
				m_YoungLarvaDays += static_cast<std::uint64_t>(larva->Count());
			if (stage != Noctua::LarvalStage::First && stage != Noctua::LarvalStage::Second
				&& stage != Noctua::LarvalStage::Prepupa)
				m_Instar3PlusPerPolygon.at(static_cast<std::size_t>(m_TheLandscape->SupplyPolyRefIndex(
					larva->Supply_m_Location_x(), larva->Supply_m_Location_y())))
					+= static_cast<std::uint64_t>(larva->Count());
		}
	// M2: polygons whose census density exceeds the outbreak density at any
	// census of the calendar year; the flags clear on 1 January.
	if (m_TheLandscape->SupplyDayInYear() == 0) {
		std::fill(m_OutbreakThisYear.begin(), m_OutbreakThisYear.end(), 0);
		m_OutbreakAreaThisYearM2 = 0.0;
		std::fill(m_OutbreakInstar3PlusThisYear.begin(), m_OutbreakInstar3PlusThisYear.end(), 0);
		m_OutbreakAreaInstar3PlusThisYearM2 = 0.0;
	}
	m_MaxPolygonLarvalDensityM2 = 0.0;
	for (std::size_t i = 0; i < m_LarvaePerPolygon.size(); ++i) {
		if (m_LarvaePerPolygon[i] == 0) continue;
		const double area_m2 = m_TheLandscape->SupplyPolygonAreaVector(static_cast<int>(i));
		if (!(area_m2 > 0.0)) continue;
		const double density = static_cast<double>(m_LarvaePerPolygon[i]) / area_m2;
		m_MaxPolygonLarvalDensityM2 = std::max(m_MaxPolygonLarvalDensityM2, density);
		if (density > OutbreakLarvaePerM2 && !m_OutbreakThisYear[i]) {
			m_OutbreakThisYear[i] = 1;
			m_OutbreakAreaThisYearM2 += area_m2;
		}
	}
	// M2 as scored since NO-71 (user decision Q-NO-69c): the same polygon
	// rule and the same 10 per m2 threshold on the feeding cutworms only.
	// The threshold is a feeding-larva density (reference note, DiFonzo &
	// Russell 2010), so it is applied to the stages that feed in the crop.
	m_MaxPolygonInstar3PlusDensityM2 = 0.0;
	for (std::size_t i = 0; i < m_Instar3PlusPerPolygon.size(); ++i) {
		if (m_Instar3PlusPerPolygon[i] == 0) continue;
		const double area_m2 = m_TheLandscape->SupplyPolygonAreaVector(static_cast<int>(i));
		if (!(area_m2 > 0.0)) continue;
		const double density = static_cast<double>(m_Instar3PlusPerPolygon[i]) / area_m2;
		m_MaxPolygonInstar3PlusDensityM2 = std::max(m_MaxPolygonInstar3PlusDensityM2, density);
		if (density > OutbreakLarvaePerM2 && !m_OutbreakInstar3PlusThisYear[i]) {
			m_OutbreakInstar3PlusThisYear[i] = 1;
			m_OutbreakAreaInstar3PlusThisYearM2 += area_m2;
		}
	}
}

std::uint64_t Noctua_Population_Manager::LarvaeInPolygonAt(const int x, const int y) const
{
	if (!m_HasLarvalDensitySnapshot)
		throw std::logic_error("Noctua larval density requires a start-of-day census");
	ValidatePosition(x, y);
	return m_LarvaePerPolygon.at(static_cast<std::size_t>(m_TheLandscape->SupplyPolyRefIndex(x, y)));
}

double Noctua_Population_Manager::SurfaceLarvalDensityAtLeastAsDevelopedPer100SquareMetresAt(
	const int x, const int y, const double progress) const
{
	if (!m_HasLarvalDensitySnapshot)
		throw std::logic_error("Noctua larval density requires a start-of-day census");
	if (m_SurfaceCensusStart.empty())
		throw std::logic_error("Noctua surface census by development needs NOCTUA_LARVAL_CROWDING_SIZE_ASYMMETRIC");
	ValidatePosition(x, y);
	const auto polygon = static_cast<std::size_t>(m_TheLandscape->SupplyPolyRefIndex(x, y));
	const auto first = m_SurfaceCensus.begin() + static_cast<std::ptrdiff_t>(m_SurfaceCensusStart.at(polygon));
	const auto last = m_SurfaceCensus.begin() + static_cast<std::ptrdiff_t>(m_SurfaceCensusStart.at(polygon + 1));
	// Entries run from the most developed down: the last one at or beyond
	// `progress` holds the number of larvae at least that far developed.
	const auto beyond = std::partition_point(first, last,
		[progress](const SurfaceCensusEntry& e) { return e.progress >= progress; });
	const std::uint64_t larvae = beyond == first ? 0 : std::prev(beyond)->at_least;
	const double area_m2 = m_TheLandscape->SupplyPolygonAreaVector(static_cast<int>(polygon));
	if (!(area_m2 > 0.0)) throw std::logic_error("Noctua larval density needs a polygon of positive area");
	return static_cast<double>(larvae) * 100.0 / area_m2;
}

double Noctua_Population_Manager::LarvalDensityPer100SquareMetresAt(const int x, const int y) const
{
	const std::uint64_t larvae = LarvaeInPolygonAt(x, y);
	// Polygon area in m2 (1 m map cells); every polygon has at least one cell.
	const double area_m2 = m_TheLandscape->SupplyPolygonAreaVector(m_TheLandscape->SupplyPolyRefIndex(x, y));
	if (!(area_m2 > 0.0)) throw std::logic_error("Noctua larval density needs a polygon of positive area");
	return static_cast<double>(larvae) * 100.0 / area_m2;
}

void Noctua_Population_Manager::DoLast()
{
	Population_Manager::DoLast();
	++m_CompletedDays;
	// Drop development factors dated before the new day.
	for (auto it = m_ExternalDevelopmentMultipliers.begin(); it != m_ExternalDevelopmentMultipliers.end();)
		it = it->second.first < static_cast<int>(m_CompletedDays) ? m_ExternalDevelopmentMultipliers.erase(it) : std::next(it);
	WritePhenology();
}

// ---------------------------------------------------------------------------
// Host interface for an optional interacting population (X171; neutral, D11)
// ---------------------------------------------------------------------------

std::optional<Noctua_Population_Manager::HostView>
Noctua_Population_Manager::FindHost(const std::uint64_t id) const
{
	const Noctua_Larva* const larva = FindLarva(id);
	if (!larva) return std::nullopt;
	return HostView{id, static_cast<int>(larva->Stage()),
		static_cast<float>(larva->Supply_m_Location_x()), static_cast<float>(larva->Supply_m_Location_y())};
}

std::vector<Noctua_Population_Manager::HostView> Noctua_Population_Manager::HostSnapshot() const
{
	// Every live larva, each cohort member as its own host (N-18), in identity order.
	std::vector<HostView> result;
	result.reserve(m_Hosts.size());
	const auto view = [](std::uint64_t id, const Noctua_Larva& larva) {
		return HostView{id, static_cast<int>(larva.Stage()),
			static_cast<float>(larva.Supply_m_Location_x()), static_cast<float>(larva.Supply_m_Location_y())};
	};
	for (const auto& entry : m_Hosts)
		if (entry.second->GetCurrentStateNo() >= 0) result.push_back(view(entry.first, *entry.second));
	for (const auto& entry : m_Cohorts)
		if (entry.second->GetCurrentStateNo() >= 0)
			for (const std::uint64_t id : entry.second->MemberIds()) result.push_back(view(id, *entry.second));
	std::sort(result.begin(), result.end(), [](const HostView& a, const HostView& b) { return a.id < b.id; });
	return result;
}

bool Noctua_Population_Manager::KillHostExternally(const std::uint64_t id)
{
	Noctua_Larva* const larva = FindLarva(id);
	if (!larva) return false;
	// A cohort member dies alone; the cohort goes with its last member.
	if (!larva->IsCohort() || !larva->RemoveMember(id)) larva->KillThis(); // also forgets the host
	return true;
}

bool Noctua_Population_Manager::ArrestHostPupation(const std::uint64_t id)
{
	// An attacked cohort member first leaves its cohort as an individual (N-18).
	Noctua_Larva* const larva = IndividualiseHost(id);
	if (!larva) return false;
	larva->ArrestPupation();
	return true;
}

void Noctua_Population_Manager::SetExternalDevelopmentMultiplier(const std::uint64_t id,
	const int effective_day, const double multiplier)
{
	if (!FindHost(id) || effective_day < static_cast<int>(m_CompletedDays)
		|| !std::isfinite(multiplier) || multiplier < 0.0)
		throw std::invalid_argument("Invalid Noctua external development factor");
	// The factor belongs to one larva: a cohort member becomes an individual (N-18).
	IndividualiseHost(id);
	m_ExternalDevelopmentMultipliers[id] = {effective_day, multiplier};
}

double Noctua_Population_Manager::ExternalDevelopmentMultiplier(const std::uint64_t id) const
{
	const auto found = m_ExternalDevelopmentMultipliers.find(id);
	return found != m_ExternalDevelopmentMultipliers.end()
		&& found->second.first == static_cast<int>(m_CompletedDays) ? found->second.second : 1.0;
}

void Noctua_Population_Manager::ForgetHost(const std::uint64_t id)
{
	m_Hosts.erase(id);
	m_ExternalDevelopmentMultipliers.erase(id);
}

std::uint64_t Noctua_Population_Manager::LiveEggs()
{
	std::uint64_t eggs = 0;
	for (auto* list : (*SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Egg)])
		for (auto* animal : *list)
			if (animal->GetCurrentStateNo() >= 0) eggs += static_cast<Noctua_EggBatch*>(animal)->EggCount();
	return eggs;
}

void Noctua_Population_Manager::WritePhenology()
{
	if (!m_PhenologyOutput.is_open()) return;
	unsigned prepupae = 0;
	for (auto* list : (*SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Larva)])
		for (auto* animal : *list)
			if (animal->GetCurrentStateNo() >= 0
				&& static_cast<Noctua_Larva*>(animal)->Stage() == Noctua::LarvalStage::Prepupa)
				++prepupae;
	// Live larvae, cohort members counted one by one (N-18); prepupae are individuals.
	const std::uint64_t larvae = LiveLarvae();
	m_PhenologyOutput << m_TheLandscape->SupplyYearNumber() << ','
		<< m_TheLandscape->SupplyDayInYear() << ','
		<< LiveEggs() << ','
		<< larvae - std::min<std::uint64_t>(larvae, prepupae) << ',' << prepupae << ','
		<< GetLiveArraySize(static_cast<unsigned>(NoctuaLifeStage::Pupa)) << ','
		<< GetLiveArraySize(static_cast<unsigned>(NoctuaLifeStage::Female)) << ','
		<< m_EggsLaid << ',' << m_HatchEvents << ',' << m_PupationEvents << ','
		<< m_FemaleEmergences << ',' << m_MaleEmergences << ',' << m_LayingRefusals << ','
		<< m_LarvalPesticideDeaths << ',' << m_FemalePesticideDeaths << ','
		<< m_EggPesticideDeaths << ',' << m_PupalPesticideDeaths << ','
		<< m_StarvationDeaths << ','
		<< GetLiveArraySize(static_cast<unsigned>(NoctuaLifeStage::Egg)) << ','
		<< GetLiveArraySize(static_cast<unsigned>(NoctuaLifeStage::Larva)) << ',';
	// Output-only pattern columns (NO-32, L-109; no draw, nothing read back).
	// Females past their photoperiod latch (permitted to mature and lay;
	// formal model p. 12): counting only these as flying is the what-if of
	// NO-31 (P8) and the aestivation question (L-109).
	// S1 virtual mark-release-recapture (patterns_pronuba.md S1, Merckx et
	// al. 2009: mean displacement 867 m between release and recapture after
	// 1-7 nights): each female is "released" where she emerged; every day on
	// which she has lived 1-7 calendar days adds her straight-line (toroidal)
	// distance from that point, so the mean is over recapture intervals of
	// 1-7 nights, weighted by survival.
	std::uint64_t permitted = 0, aestivating = 0, live_females = 0;
	// NO-43 decomposition (output only): pre-release females not aestivating
	// tonight (AestivatingToday(): in summer rest), and females that drank
	// nectar tonight.
	std::uint64_t prerelease_active = 0, fed_tonight = 0;
	double displacement_sum = 0.0;
	std::uint64_t displacement_count = 0;
	const int width = m_TheLandscape->SupplySimAreaWidth(), height = m_TheLandscape->SupplySimAreaHeight();
	// S1 at light (NO-36, user decision Q-NO-35c): Merckx et al. (2009)
	// marked moths caught at light traps and recaptured them at light, so
	// the marked moths are flying adults of any age, not newly emerged ones.
	// A female is "caught" on every night on which she is active (not
	// aestivating and the night open to flight: the moths a light trap can
	// take); each capture 1-7 days after an earlier capture of hers adds the
	// straight-line (toroidal) distance between the two positions. Every
	// pair counts once, so the mean is over recapture intervals of 1-7
	// nights, weighted by survival and activity. No draw: output only.
	double light_sum = 0.0;
	std::uint64_t light_count = 0;
	const int today = static_cast<int>(m_CompletedDays);
	auto torus = [width, height](int x0, int y0, int x1, int y1) {
		int dx = std::abs(x1 - x0), dy = std::abs(y1 - y0);
		dx = std::min(dx, width - dx);
		dy = std::min(dy, height - dy);
		return std::sqrt(static_cast<double>(dx) * dx + static_cast<double>(dy) * dy);
	};
	for (auto* list : (*SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Female)])
		for (auto* animal : *list) {
			if (animal->GetCurrentStateNo() < 0) continue;
			auto* active_female = static_cast<Noctua_Female*>(animal);
			if (active_female->AestivatingToday() || !m_NightFlightPossible) continue;
			const int fx = active_female->Supply_m_Location_x(), fy = active_female->Supply_m_Location_y();
			for (const auto& capture : active_female->LightCaptures()) {
				if (capture.day < 0) continue;
				const int interval = today - capture.day;
				if (interval >= 1 && interval <= 7) {
					light_sum += torus(capture.x, capture.y, fx, fy);
					++light_count;
				}
				// Trap-network form (NO-38; Merckx et al. 2009): recaptures 2-40
				// days after a capture, by distance class.
				if (interval >= 2 && interval <= 40) {
					const double distance = torus(capture.x, capture.y, fx, fy);
					m_S1TrapDisplacementSumM += distance;
					++m_S1TrapPairs[0];
					++m_S1TrapPairs[distance < 100.0 ? 1 : distance < 300.0 ? 2 : distance < 700.0 ? 3 : distance < 1500.0 ? 4 : 5];
				}
			}
			active_female->RecordLightCapture(today, fx, fy);
		}
	m_S1LightDisplacementSumM += light_sum;
	m_S1LightDisplacementCount += light_count;
	for (auto* list : (*SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Female)])
		for (auto* animal : *list) {
			if (animal->GetCurrentStateNo() < 0) continue;
			const auto* female = static_cast<Noctua_Female*>(animal);
			++live_females;
			if (female->AestivatingToday()) ++aestivating;
			const auto& timing = female->Schedule().TimingState();
			if (timing.photoperiod_permitted) ++permitted;
			else if (!female->AestivatingToday()) ++prerelease_active; // NO-43
			if (female->NectarSugarTonightMg() > 0.0) ++fed_tonight;  // NO-43
			if (timing.calendar_days_processed >= 1 && timing.calendar_days_processed <= 7) {
				int dx = std::abs(female->Supply_m_Location_x() - female->MarkX());
				int dy = std::abs(female->Supply_m_Location_y() - female->MarkY());
				dx = std::min(dx, width - dx);
				dy = std::min(dy, height - dy);
				displacement_sum += std::sqrt(static_cast<double>(dx) * dx + static_cast<double>(dy) * dy);
				++displacement_count;
			}
		}
	// Activity-weighted adults (L-20): the sum over active live females of
	// the share of tonight each was active. Activity eligibility is tonight's
	// weather, the same for every female (NocturnalActivityFraction(): the
	// share of tonight's hours open to flight, temperature, rain and wind
	// gates; X133). Since NO-34 an aestivating female is not active (user
	// decision L-121: the phenology metric counts adults active as
	// monitoring would; Q-NO-33b), so the sum is the active females x that
	// share. Output only (no draw).
	m_PhenologyOutput << static_cast<double>(live_females - aestivating) * m_NightActivityFraction << ',';
	m_S1DisplacementSumM += displacement_sum;
	m_S1DisplacementCount += displacement_count;
	m_PhenologyOutput << permitted << ',' << static_cast<double>(permitted) * m_NightActivityFraction << ','
		<< m_YoungLarvaDays << ',' << m_YoungLarvalWetLosses << ',' << m_YoungLarvalDryLosses << ','
		<< m_HostAreaM2 << ',' << m_OutbreakAreaThisYearM2 << ',' << m_MaxPolygonLarvalDensityM2 << ','
		<< m_S1DisplacementSumM << ',' << m_S1DisplacementCount << ','
		<< aestivating << ',' << m_PupationParasitismThisYear << ',' << m_PupationParasitismDeaths << ','
		<< m_S1LightDisplacementSumM << ',' << m_S1LightDisplacementCount << ','
		<< m_S1TrapDisplacementSumM << ',' << m_S1TrapPairs[0] << ',' << m_S1TrapPairs[1] << ',' << m_S1TrapPairs[2] << ','
		<< m_S1TrapPairs[3] << ',' << m_S1TrapPairs[4] << ',' << m_S1TrapPairs[5] << ','
		<< m_SeventhInstarEntries << ',' << m_SeventhInstarAdults << ',';
	// NO-43 decomposition of the trap-count metric (output only; no draw,
	// nothing read back). Phenology: females alive (the `female` column),
	// emerged today and died today; deaths today = alive at yesterday's
	// census + emerged today - alive now (every cause: background, energy,
	// pesticide). Activity: pre-release females (not yet released by the
	// photoperiod, formal model p. 12), those of them not aestivating
	// tonight (not in summer rest, NOC-35), and the females active tonight:
	// not resting on a night with an hour open to flight (X133), the females
	// that take Noctua_Female::st_Forage() and could come to a light trap.
	// adult_activity_weighted
	// is this count times tonight's open share.
	const std::uint64_t emerged_today = m_FemaleEmergences - m_FemaleEmergencesAtLastCensus;
	// Signed, as Eristalis (CR-1 F5): a female created other than through
	// EmergeAdult() (CreateFemale() in the contracts, a future adult
	// founder) would make an unsigned difference wrap; here it shows as a
	// negative count instead.
	const long long deaths_today = static_cast<long long>(m_FemalesAliveAtLastCensus) +
		static_cast<long long>(emerged_today) - static_cast<long long>(live_females);
	m_PhenologyOutput << (live_females - permitted) << ',' << prerelease_active << ','
		<< (m_NightFlightPossible ? live_females - aestivating : 0) << ',' << fed_tonight << ','
		<< emerged_today << ',' << deaths_today << ','
		<< m_OutbreakAreaInstar3PlusThisYearM2 << ',' << m_MaxPolygonInstar3PlusDensityM2 << '\n';
	m_FemaleEmergencesAtLastCensus = m_FemaleEmergences;
	m_FemalesAliveAtLastCensus = live_females;
}

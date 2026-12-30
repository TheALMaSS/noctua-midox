#pragma once
/** \file Noctua_Population_Manager.h
 * \brief The Noctua pronuba population manager (Osmia layout), with the
 * larval-density census (per polygon) and the soil-moisture read it supplies to the animals.
 *
 * Contents: the soil-moisture read from the landscape (namespace Noctua:
 * MoistureExposureStatus, ReadMoistureExposure(), the water-cell search),
 * the life-stage lists (NoctuaLifeStage) and Noctua_Population_Manager.
 * The manager has three tasks that bear on the biology and are documented
 * at their methods: the start-of-day larval census that gives the density d
 * of Eq. 3 (RebuildLarvalDensity(); NOC-25, NOC-45), the soil suction read
 * for the moisture survival (SoilSuctionAt(); NOC-11), and the yearly
 * parasitism probability of the stand-in (DoFirst(); NOC-34). Everything
 * else it supplies is weather, landscape or creation; the decisions are
 * made by the animals. The output columns are listed in
 * Noctua_Population_Manager.cpp.
 */

#include "Noctua.h"

#include <cstdint>
#include <fstream>
#include <map>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

// ============================================================================
// Soil-moisture exposure read from the landscape (manager supply)
// (from NoctuaMoistureExposure.h, folded in charter refactor N2, X196)
// ============================================================================

class Landscape;

namespace Noctua {
/** \brief Why a soil-moisture reading is, or is not, available at a cell.
 *
 * Returned by ReadMoistureExposure(); the checks run in this order and the
 * first that fails gives the status. Available: a valid suction reading.
 * Disabled: soil water potential is off (SOIL_WATER_POTENTIAL_ON).
 * UnsupportedLandscape: landscape version before 2026 has no soil-moisture
 * map. StartupYear: the hidden start-up year. MapUnavailable: no soil
 * theta map. WeatherUnavailable: no volumetric soil water in the weather.
 * InvalidWeather: that value, or the temperature, is out of range.
 * RasterUnavailable: no 10 m moisture raster. OutsideRaster: the cell lies
 * outside it. NonSoilLocation: the animal's cell has no soil type 1-14
 * (water 0, or missing). NonSoilRasterCell: the 10 m cell corner that
 * generates the raster value has no soil. ZeroSentinel: suction is zero,
 * which the landscape uses for "no value". InvalidTheta: water content out
 * of [0,1]. InvalidSuction: suction outside the numerical range of the
 * landscape's pF inversion. Noctua_Population_Manager::SoilSuctionAt()
 * replaces water cells by a land neighbour (X200) and stops on any other
 * status. */
enum class MoistureExposureStatus {
	Available, Disabled, UnsupportedLandscape, StartupYear, MapUnavailable,
	WeatherUnavailable, InvalidWeather, RasterUnavailable, OutsideRaster,
	NonSoilLocation, NonSoilRasterCell, ZeroSentinel, InvalidTheta, InvalidSuction
};

/// Whether a suction reading lies at a numerical limit of the landscape's pF
/// inversion: Interior (inside the range), WetLimit (at 1e-4 MPa) or
/// DryLimit (at 1e3 MPa). A limit value may be clipped, not measured.
enum class MoistureNumericalBoundary { Interior, WetLimit, DryLimit };

/// The status as a short text, for error messages.
inline const char* MoistureExposureStatusName(MoistureExposureStatus status)
{
	switch (status) {
	case MoistureExposureStatus::Available: return "available";
	case MoistureExposureStatus::Disabled: return "disabled";
	case MoistureExposureStatus::UnsupportedLandscape: return "unsupported_landscape";
	case MoistureExposureStatus::StartupYear: return "startup_year";
	case MoistureExposureStatus::MapUnavailable: return "map_unavailable";
	case MoistureExposureStatus::WeatherUnavailable: return "weather_unavailable";
	case MoistureExposureStatus::InvalidWeather: return "invalid_weather";
	case MoistureExposureStatus::RasterUnavailable: return "raster_unavailable";
	case MoistureExposureStatus::OutsideRaster: return "outside_raster";
	case MoistureExposureStatus::NonSoilLocation: return "non_soil_location";
	case MoistureExposureStatus::NonSoilRasterCell: return "non_soil_raster_cell";
	case MoistureExposureStatus::ZeroSentinel: return "zero_sentinel";
	case MoistureExposureStatus::InvalidTheta: return "invalid_theta";
	case MoistureExposureStatus::InvalidSuction: return "invalid_suction";
	}
	return "unknown_status";
}

/// One valid soil-moisture reading at a cell, built by ReadMoistureExposure().
struct MoistureObservation {
	double suction_mpa; ///< Native positive magnitude, unmodified.
	double theta;       ///< Local volumetric fraction, NOT dry-mass percentage.
	long read_date;     ///< Landscape date at READ time, not a map-update timestamp.
	int cell_anchor_x;  ///< x of the 10 m cell corner that generates the raster value (m).
	int cell_anchor_y;  ///< y of that corner (m).
	MoistureNumericalBoundary numerical_boundary; ///< Whether the suction lies at a numerical limit.
};

/// Result of a soil-moisture read: a status, and a reading only if Available.
struct MoistureExposure {
	MoistureExposureStatus status;                  ///< Why a reading is or is not available.
	std::optional<MoistureObservation> observation; ///< The reading, if available.
};

/// Read the current 10 m exposure after Landscape::Tick/TurnTheWorld completes,
/// before its next update. Does not advance weather, update maps or draw RNG.
/// Coordinates outside the simulation throw invalid_argument, even if disabled.
/// All other rejected inputs have an explicit status and no observation.
/// No fallback, unit conversion, interpolation or mortality policy is applied.
/// Existing Landscape getters lack const qualifiers, hence the mutable reference.
/// Map freshness cannot be independently certified: Landscape has no update stamp.
MoistureExposure ReadMoistureExposure(Landscape& landscape, int x, int y);


/** \brief The 10 m blocks a water cell searches for a land soil-moisture
 *  value, nearest first (user decisions X200, N-7).
 *
 * Offsets (dx, dy) in 10 m blocks from the cell's own block, every block
 * whose centre lies within Noctua_Base::m_WaterCellSearchRadiusM
 * (NOCTUA_WATER_CELL_SEARCH_RADIUS_M, 50 m by default; |offset| x 10 m <=
 * the radius), ordered by distance and, at equal distance, clockwise from north
 * (y grows southwards). The first eight are the X200 order N, E, S, W, NE,
 * SE, SW, NW. Fixed, so no random draw is used. Built for the radius set
 * by Noctua_Base::SetParameterValues() and rebuilt if that radius changes
 * (single-threaded use: the Noctua manager runs on one worker). */
const std::vector<std::pair<int, int>>& WaterCellSearchOffsets();

/** \brief The first block, in WaterCellSearchOffsets() order, that has a
 *  value.
 *
 * \param x, y The water cell (m).
 * \param width, height Landscape size (m); the landscape is toroidal, so
 *  the search wraps at the edges.
 * \param has_value Whether the block whose generating corner is (nx, ny) (m)
 *  supplies a land value.
 * \return That corner, or nothing if no block within 50 m has a value. */
std::optional<std::pair<int, int>> NearestBlockWithValue(int x, int y, int width, int height,
	const std::function<bool(int, int)>& has_value);
}


/** \brief Life-stage lists of the Noctua manager, in daily processing order. */
enum class NoctuaLifeStage : unsigned {
	Egg,    ///< Egg batches: one object per clutch laid, with its egg count (N-14).
	Larva,  ///< Feeding instars 1-7 and the overwintering (arrested) prepupa; early instars as cohorts (N-18).
	Pupa,   ///< Pupae in the soil.
	Female, ///< Adult females (males leave the model at emergence).
	Count   ///< Number of lists (not a stage).
};

/** \brief Population manager for Noctua pronuba (formal model: Topping &
 *  Pettersson 2025; charter form, handoff X168).
 *
 * One concrete manager, as Osmia_Population_Manager: it owns the stage lists,
 * creates animals, caches the day's environment in DoFirst(), supplies the
 * landscape and random draws, and writes the phenology output. Animals call it
 * directly through m_OurPopulationManager. Biology stays in the animals'
 * st_ methods and in the documented functions of Noctua.h/.cpp: since
 * refactor N4 (X198) the animals make their own mortality, emergence and
 * allocation draws; the manager only creates the animals they ask for and
 * supplies temperature, the larval census, soil suction, nectar, farm
 * records and laying sites.
 *
 * Daily order: DoFirst caches the environment and takes the larval density
 * census; in BeginStep each egg, larva and pupa applies the winter-onset and
 * cultivation kills to itself; then eggs, larvae, pupae and females step in
 * turn (refactor N4, X198), the passes repeating until every animal has
 * finished its day; DoLast() then counts the day and writes the phenology
 * line. The full daily order, the treatment of animals created during the
 * day and every random draw are listed in the description of Noctua.h. The
 * manager's own draws: founder placement (construction) and the year's
 * parasitism probability (DoFirst()).
 *
 * The biological parameters are Cfg keys in Noctua.cpp, copied into static
 * members of the animal classes by their SetParameterValues(), which the
 * manager's SetParameterValues() calls (charter rule 7; refactor N3, X197).
 * Every value has a default. A value with no published source is marked
 * "[Unsupported by literature]" and its default is the current provisional
 * value; after calibration the defaults become the calibrated values (D10 as
 * clarified by the user, X204).
 */
class Noctua_Population_Manager final : public Population_Manager {
public:
	/// Set the parameters, name the lists, open the phenology output, build
	/// the laying-site catalogue and place the founders. Throws unless the
	/// run uses one worker thread.
	explicit Noctua_Population_Manager(Landscape* landscape);
	~Noctua_Population_Manager() override = default;
	/// Run `steps` days; throws unless one worker thread is used (serial census).
	void Run(int steps) override;

	// --- Creation (Osmia pattern: struct_Noctua and CreateObjects) ---
	/** \brief Create `number` animals of one stage from `data`, in order;
	 *  larvae enter the host register and females draw
	 *  their individual allocation. \return The last animal created. */
	TAnimal* CreateObjects(NoctuaLifeStage stage, const struct_Noctua& data, int number = 1);
	/** \brief Create an egg batch of `eggs` eggs (initial cohorts and tests;
	 *  one egg by default); it develops the same day. */
	Noctua_EggBatch* CreateEgg(int x, int y, double progress = 0.0, int eggs = 1);
	/** \brief Create a larva, or a cohort of `count` larvae (N-18), in the
	 *  given state (founders, hatching, tests). */
	Noctua_Larva* CreateLarva(int x, int y, Noctua::LarvalDevelopmentState state = {}, int count = 1);
	/** \brief Create an individual larva for member `id` of a cohort, with the
	 *  cohort's place, development, day state and pesticide burden (N-18). The
	 *  caller removes the member from the cohort. \return The new larva. */
	Noctua_Larva* CreateIndividualFromCohort(Noctua_Larva& cohort, std::uint64_t id);
	/** \brief Create a pupa (pupation, initial cohorts, tests). */
	Noctua_Pupa* CreatePupa(int x, int y, double progress = 0.0);
	/** \brief Create a female with an individual allocation drawn now:
	 *  photoperiod release fall, lifespan in active nights and lifetime egg
	 *  batches (Noctua_Female::DrawAllocation()). */
	Noctua_Female* CreateFemale(int x, int y);
	/** \brief Lay a whole clutch as one egg batch (N-14; NOC-31): its eggs
	 *  wait for the next day's processing. \return The number of eggs laid. */
	int CreateEggClutch(int x, int y, int count);
	/** \brief Place the founders: NOCTUA_START_NUMBER arrested prepupae at
	 *  random host-habitat cells over the whole landscape (user decision X168).
	 *
	 * Called once by the constructor. Each attempt draws a uniform x and y
	 * (ALMaSS stream) and keeps the cell if its element type is host habitat
	 * (Noctua::Reference::IsHostElement); a founder is a prepupa at the end of
	 * feeding development (progress = NOCTUA_FEEDING_DEVELOPMENT_FRACTION)
	 * that waits for its spring release. The compiled default, 0, places no
	 * founders. Throws after 10,000 x NOCTUA_START_NUMBER attempts. */
	void SeedFounders();

	// --- Called by animals ---
	/** \brief Today's daily mean air temperature (°C), cached in DoFirst();
	 *  drives development and thermal mortality of the immatures. */
	double DailyTemperature() const { return m_DailyTemperature; }
	/** \brief An egg batch hatched: create `count` first-instar larvae at its
	 *  place as one cohort (N-18), or one individual larva for count 1,
	 *  already stepped (they first act tomorrow; stage-day rule, SD-1).
	 *  \param x Landscape x coordinate of the batch (the larvae's place).
	 *  \param y Landscape y coordinate of the batch.
	 *  \param count Number of larvae hatched (1: one individual larva).
	 *  \param carried Share of today (0-1) the eggs did not need, credited
	 *  to the larvae's first developing day.
	 *  \return The new larva or cohort (to receive the egg's pesticide burden, X3c). */
	Noctua_Larva* HatchLarvae(int x, int y, int count, double carried = 0.0);
	/** \brief A prepupa completed development: create a pupa at its place,
	 *  already stepped (stage-day rule, SD-1).
	 *  \param x Landscape x coordinate of the prepupa (the pupa's place).
	 *  \param y Landscape y coordinate of the prepupa.
	 *  \param carried Share of today (0-1) the prepupa did not need.
	 *  \return The new pupa (to receive the larva's pesticide burden, X240). */
	Noctua_Pupa* Pupate(int x, int y, double carried = 0.0);
	/** \brief An adult emerged from a pupa (the pupa drew its sex): create a
	 *  female, already stepped (her first night is tomorrow; stage-day rule,
	 *  SD-1), or count a male, which leaves the model.
	 *  \return The new female, or nullptr for a male (X240). */
	Noctua_Female* EmergeAdult(int x, int y, bool female);
	/** \brief Create the female's clutch at her place and count it. */
	void LayClutch(const Noctua_Female& female, int eggs);

	// --- Environment and landscape supplied to animals (X170) ---
	/** \brief A host-habitat polygon where a female may lay (formal model p. 14). */
	struct LayingSite {
		int x;          ///< A cell inside the polygon (m).
		int y;          ///< A cell inside the polygon (m).
		double area_m2; ///< Polygon area (m²).
	};
	/** \brief Tonight has at least one hour open to flight (temperature, rain,
	 *  wind; X133). Cached once a day in DoFirst(). */
	bool NightFlightPossible() const { return m_NightFlightPossible; }
	/** \brief Tonight's hours open to flight, as 24 hourly flags (package X3).
	 *
	 *  The hours of the night window, sunset to midnight and midnight to
	 *  sunrise (whole hours, as ActivityEligibility::AssessNocturnal()), that
	 *  pass the night flight gates of temperature, rain and wind (X133): the
	 *  hours counted by NocturnalActivityFraction(). Today's hourly weather;
	 *  no draw. Used for the adults' TKTD exposure hours. */
	void NightFlightHours(bool a_hours[24]) const;
	/// Tonight's hours open to flight (the hours of NightFlightHours()),
	/// cached in DoFirst(): her active time (M5, X253).
	int NightFlightHourCount() const { return m_NightFlightHourCount; }
	/** \brief Soil water suction at (x, y) today (MPa), read from the landscape
	 *  (X26).
	 *
	 *  A cell whose soil, or whose 10 m raster corner, is coded as water (soil 0)
	 *  takes the value of the nearest 10 m cell within 50 m that has one, in
	 *  the fixed order of Noctua::WaterCellSearchOffsets() (user decision X200,
	 *  widened from the eight neighbours by N-7). Throws, naming the reason,
	 *  if no land lies within 50 m or the landscape cannot supply a value
	 *  otherwise (for example missing soil, -9999, a landscape error). */
	double SoilSuctionAt(int x, int y) const;
	/** \brief Today's minimum air temperature (°C), cached in DoFirst(). */
	double MinimumTemperature() const { return m_MinimumTemperature; }
	/** \brief Mean of the daily mean air temperatures of today and the days
	 *  before it (°C; NOCTUA_AESTIVATION_WINDOW_DAYS days, 7 by default:
	 *  today and the six before), cached in DoFirst(): the warmth that keeps
	 *  a pre-release female in summer aestivation (Q-NO-33b, NO-34). */
	double WeeklyMeanTemperature() const { return m_WeeklyMeanTemperature; }
	/** \brief How far today's day length lies below the year's longest day
	 *  (h), cached in DoFirst(); 0 until the longest day. The photoperiod cue
	 *  of the female's release (Q-NO-33c, NO-34). The day lengths are the
	 *  landscape calendar's (sunrise to sunset at the landscape's latitude). */
	double DayLengthFallHours() const { return m_DayLengthFallHours; }
	/** \brief Today's day length (h, sunrise to sunset at the landscape's
	 *  latitude, from the landscape calendar), cached in DoFirst(). The cue
	 *  that ends the prepupal diapause (NO-50, Deviation NOC-39). */
	double DayLengthHours() const { return m_DayLengthHours; }
	/// The site's longest day length of the year (h; set at construction).
	/// Caps a prepupa's own release day length (NOCTUA_PREPUPAL_RELEASE_SD_H;
	/// NO-67, NOC-39), so that every prepupa is released by midsummer.
	double LongestDayLengthHours() const { return m_LongestDayLengthMinutes / 60.0; }
	/** \brief This year's probability that a pupating prepupa dies of
	 *  parasitism (fraction), drawn on the year's first day uniform in
	 *  [0, NOCTUA_PUPATION_PARASITISM_MAX] (Q-NO-32b, L-114). The manager
	 *  supplies the year's value, as weather; the prepupa decides
	 *  (Noctua_Larva::st_Pupate()). */
	double PupationParasitismToday() const { return m_PupationParasitismThisYear; }
	/// Count a prepupa killed by the parasitism stand-in at pupation (phenology column).
	void RecordPupationParasitism() { ++m_PupationParasitismDeaths; }
	/// Prepupae killed by the parasitism stand-in so far (Q-NO-32b).
	std::uint64_t PupationParasitismDeaths() const { return m_PupationParasitismDeaths; }
	/** \brief Pattern N8 (output only, NO-42): count `members` larvae
	 *  entering the 7th (last feeding) instar today.
	 *
	 *  N8 compares survival from the last larval instar to the adult with
	 *  0.6-0.7 (Sherlock 1983, field cohorts of the related cutworm
	 *  *Agrotis segetum*; user decision N-8). The count and the adult count
	 *  of RecordSeventhInstarAdult() are cumulative phenology columns; the
	 *  scorer takes their ratio per generation. No draw, nothing read back. */
	void RecordSeventhInstarEntries(int members) { m_SeventhInstarEntries += static_cast<std::uint64_t>(members); }
	/// Pattern N8 (output only, NO-42): count an adult (female or male)
	/// emerging from a larva that entered instar 7 in this run.
	void RecordSeventhInstarAdult() { ++m_SeventhInstarAdults; }
	/// Adults (female or male) emerged so far from larvae that entered instar 7
	/// in this run (cumulative; pattern N8, NO-42). Output only.
	std::uint64_t SeventhInstarAdults() const { return m_SeventhInstarAdults; }
	/** \brief Pattern M2 (output only): area (m²) of the polygons whose
	 *  start-of-day census of larvae and prepupae of every instar has
	 *  exceeded OutbreakLarvaePerM2 at least once this calendar year
	 *  (phenology column larval_outbreak_area_m2; NO-32). Kept beside the
	 *  instar-3+ measure; no longer the scored one since NO-71. */
	double OutbreakAreaThisYearM2() const { return m_OutbreakAreaThisYearM2; }
	/** \brief Pattern M2 as scored since NO-71 (user decision Q-NO-69c,
	 *  output only): area (m²) of the polygons whose census of feeding
	 *  cutworms (instars 3 to 7; no prepupae) has exceeded
	 *  OutbreakLarvaePerM2 at least once this calendar year (phenology
	 *  column larval_outbreak_area_m2_i3plus). */
	double OutbreakAreaInstar3PlusThisYearM2() const { return m_OutbreakAreaInstar3PlusThisYearM2; }
	/// Today's largest polygon census density of instars 3-7 (larvae per m²;
	/// phenology column larval_max_polygon_density_m2_i3plus; NO-71).
	double MaxPolygonInstar3PlusDensityM2() const { return m_MaxPolygonInstar3PlusDensityM2; }
	// --- Flower patches (shared supply, Pollinator::FlowerPatchSupply; the
	// manager supplies, the female decides; M5, X253) ---
	/** \brief Nectar sugar standing in the flower patch (landscape element)
	 *  at (x, y) that the live cell map reaches, with its density per m2 (the
	 *  F of Eq. 19). */
	Noctua::PatchNectar CurrentPatchNectar(int x, int y) const;
	/** \brief Remove up to `sugarMg` of nectar sugar from the patch at (x, y).
	 *  \return The sugar removed (mg). */
	double TakeNectarSugar(int x, int y, double sugarMg);
	/** \brief Flower patches with nectar within `maximumDistance` (m) of
	 *  (x, y), from today's catalogue, except the patch at (x, y);
	 *  attractiveness = the patch's nectar sugar (mg). */
	std::vector<Pollinator::FoodPatchCandidate> NectarPatchesInRange(int x, int y, double maximumDistance) const;
	/// Count a female starving (lifetime unpaid energy beyond the tolerance; M5, X253).
	void RecordStarvation() { ++m_StarvationDeaths; }
	/// Females starved so far (M5, X253).
	std::uint64_t StarvationDeaths() const { return m_StarvationDeaths; }
	/** \brief Host-habitat polygons with a cell within range_m of (x, y)
	 *  (toroidal distance), from the catalogue built at construction. */
	std::vector<LayingSite> LayingSitesWithin(int x, int y, double range_m) const;
	/** \brief Today's farm records at (x, y) include a harvest, mowing or
	 *  cutting that removes the above-ground vegetation. */
	bool VegetationRemovedToday(int x, int y) const;
	/** \brief Count a night on which a due batch could not be laid. */
	void RecordLayingRefusal() { ++m_LayingRefusals; }
	/** \brief Add today's expected soil-moisture losses of young larvae
	 *  (instars 1-3) to the M1 output columns (NO-32; output only).
	 *
	 *  Pattern M1 (patterns_pronuba.md, weak, direction only): wet soil kills
	 *  young cutworm larvae (Esbjerg & Sigsgaard 2019, *A. segetum*). The
	 *  expected loss (members x (1 - moisture survival)) is recorded, not
	 *  the binomial deaths, so no random draw is added and the run is
	 *  unchanged; it is filed as wet or dry by the side of the neutral
	 *  plateau on which the soil suction lies.
	 *  \param expected_losses Members x (1 - today's moisture survival).
	 *  \param wet True if the suction is below the wet edge (wetter soil). */
	void RecordYoungLarvalMoistureLoss(double expected_losses, bool wet)
	{
		(wet ? m_YoungLarvalWetLosses : m_YoungLarvalDryLosses) += expected_losses;
	}
	/** \brief Count deaths in the daily pesticide test of an egg batch
	 *  (`deaths` eggs), a larva or larval cohort (`deaths` larvae, with
	 *  prepupae), a pupa or a female (one death)
	 *  (engine on only; user decisions X240, i, and X241). */
	void RecordPesticideDeath(NoctuaLifeStage stage, int deaths = 1);

	// --- Host interface for an optional interacting population (X171) ---
	// Used only by adapters in PopulationCouplings/; Noctua does not know which
	// population acts on it (charter rule 9). The surface is neutral (D11,
	// charter refactor N6): external death, external development factor and
	// external pupation arrest.
	/** \brief What an adapter may see of one live Noctua larva (a cohort
	 *  member is seen as its own larva, N-18). */
	struct HostView {
		std::uint64_t id; ///< Host identity, unique for the run.
		int stage;        ///< Larval stage: 0-6 instars 1-7, 7 the prepupa.
		float x;          ///< Position (m).
		float y;          ///< Position (m).
	};
	/// The live larva with this identity, or nullopt.
	std::optional<HostView> FindHost(std::uint64_t id) const;
	/// All live larvae.
	std::vector<HostView> HostSnapshot() const;
	/// Kill a larva from outside. \return false if already dead.
	bool KillHostExternally(std::uint64_t id);
	/// Arrest a larva's pupation from outside (it will not pupate). \return false if dead.
	bool ArrestHostPupation(std::uint64_t id);
	/// Multiply this larva's development on day `effective_day` (this manager's day count).
	void SetExternalDevelopmentMultiplier(std::uint64_t id, int effective_day, double multiplier);
	/// Today's external development factor of a larva (1 if none).
	double ExternalDevelopmentMultiplier(std::uint64_t id) const;
	/// Remove a dead or pupated larva from the host register.
	void ForgetHost(std::uint64_t id);
	/// Remove a cohort (by the first identity of its block) from the host register (N-18).
	void ForgetCohort(std::uint64_t first_id);
	/// A cohort reached its split instar today: split it in tomorrow's DoFirst() (N-18).
	void RequestCohortSplit(Noctua_Larva& cohort) { m_CohortsToSplit.push_back(&cohort); }
	/** \brief The individual larva with identity `id`: a cohort member is first
	 *  taken out of its cohort as an individual (N-18). \return nullptr if dead. */
	Noctua_Larva* IndividualiseHost(std::uint64_t id);

	// --- Inspection ---
	/** \brief Local larval density d of formal model Eq. 3 (p. 17) at (x, y):
	 *  live larvae and prepupae in the polygon that contains (x, y), per
	 *  100 m² of that polygon, from the start-of-day census.
	 *
	 * The polygon is the unit of host habitat (a host polygon is host habitat
	 * over its whole area, Noctua::Reference::IsHostElement), so d is the
	 * number of larvae against the area that supports them (user decision
	 * N-1, 23 October 2026; cross-species rule X-1). Females lay every clutch
	 * at the polygon's one catalogue cell (NOC-22) and larvae do not move; a
	 * 10 m cell census therefore measured one clutch, not the population
	 * (noctua_log.md NO-1). Hatchlings count from the next day's census.
	 * \return Larvae per 100 m² (>= 0). Throws before the first census, or if
	 *  (x, y) is outside the landscape. */
	double LarvalDensityPer100SquareMetresAt(int x, int y) const;
	/** \brief Live larvae and prepupae counted in the polygon containing
	 *  (x, y) at the start-of-day census (the numerator of Eq. 3 d). */
	std::uint64_t LarvaeInPolygonAt(int x, int y) const;
	/** \brief Eq. 3 d under size-asymmetric crowding
	 *  (NOCTUA_LARVAL_CROWDING_SIZE_ASYMMETRIC, NO-83, the default since
	 *  NO-85; Deviation NOC-45): the
	 *  surface larvae (instars 1-6) in the polygon containing (x, y) whose
	 *  development progress at the start-of-day census is at least
	 *  `progress`, per 100 m² of that polygon.
	 *
	 * The larvae a surface larva meets and that can harm it are, under this
	 * rule, those of its own development or further on (its own cohort, the
	 * larvae hatched before it); younger larvae and the soil stages (instar 7,
	 * prepupa) are not counted. The count is exact, not binned: within
	 * instars 1-6 every larva of a polygon develops at the curve's rate
	 * (NOC-36), so larvae hatched on the same day share their progress and a
	 * polygon holds about one progress value per hatch day.
	 * \param x Landscape x coordinate of the asking larva.
	 * \param y Landscape y coordinate of the asking larva.
	 * \param progress The asking larva's development progress (0 to 1).
	 * \return Larvae per 100 m² (>= 0). Throws before the first census, if
	 *  the key is off (no census by development is kept), or if (x, y) is
	 *  outside the landscape. */
	double SurfaceLarvalDensityAtLeastAsDevelopedPer100SquareMetresAt(int x, int y, double progress) const;
	/** \brief Today's farm operations at (x, y), as recorded by the landscape;
	 *  read by the immatures for the cultivation kill and by the larvae for
	 *  vegetation removal. */
	std::vector<FarmToDo> FarmTreatmentsAt(int x, int y) const;
	/// Live eggs: the sum of the counts of the live egg batches (N-14). The
	/// egg list's live size is the number of batches.
	std::uint64_t LiveEggs();
	/// Live larvae (with prepupae): cohort members counted one by one (N-18).
	/// The larval list's live size is the number of objects.
	std::uint64_t LiveLarvae();
	// Running totals since the start of the run (events, not live counts).
	std::uint64_t EggsLaid() const { return m_EggsLaid; }
	std::uint64_t HatchEvents() const { return m_HatchEvents; }
	std::uint64_t PupationEvents() const { return m_PupationEvents; }
	std::uint64_t FemaleEmergences() const { return m_FemaleEmergences; }
	std::uint64_t MaleEmergences() const { return m_MaleEmergences; }
	std::uint64_t LayingRefusals() const { return m_LayingRefusals; }
	/// Larvae (with prepupae) and females dead in the pesticide test (X240),
	/// eggs and pupae (X3c, X241).
	std::uint64_t LarvalPesticideDeaths() const { return m_LarvalPesticideDeaths; }
	std::uint64_t FemalePesticideDeaths() const { return m_FemalePesticideDeaths; }
	std::uint64_t EggPesticideDeaths() const { return m_EggPesticideDeaths; }
	std::uint64_t PupalPesticideDeaths() const { return m_PupalPesticideDeaths; }
	/// Clutches that were a female's first, and their eggs; later clutches.
	std::uint64_t FirstLayingEvents() const { return m_FirstLayingEvents; }
	std::uint64_t FirstBatchEggs() const { return m_FirstBatchEggs; }
	std::uint64_t LaterLayingEvents() const { return m_LaterLayingEvents; }
	/// Days completed by this manager; also the "today" index of the host
	/// interface and of the daily moisture assessment.
	unsigned CompletedDays() const { return m_CompletedDays; }

	/** \brief Set the static parameters of every animal class from Cfg;
	 *  throws if a required value has not been supplied. Called by the
	 *  constructor. */
	static void SetParameterValues();

protected:
	/** \brief Start of the day, before any animal's BeginStep.
	 *
	 * In order: cache the daily mean and minimum air temperature, the 7-day
	 * mean (today and the six days before by default;
	 * NOCTUA_AESTIVATION_WINDOW_DAYS), the day
	 * length and its fall from the year's longest day; on the first day of a
	 * simulation year draw the year's pupation-parasitism probability (one
	 * uniform, none when the maximum is 0); work out tonight's share and
	 * number of hours open to flight; rebuild the flower-patch catalogue;
	 * split the cohorts that asked to split yesterday; take the start-of-day
	 * larval census (RebuildLarvalDensity()) and its output tallies. */
	void DoFirst() override;
	/// End of the day: count the day, drop expired external development
	/// factors, write the phenology line.
	void DoLast() override;

private:
	/// Throws if (x, y) lies outside the landscape.
	void ValidatePosition(int x, int y) const;
	/// Start-of-day census of live larvae and prepupae per polygon (X15/X16;
	/// per polygon since N-1, NO-7).
	void RebuildLarvalDensity();
	/// Sort today's surface larvae (m_SurfaceCensusRecords) by polygon and
	/// development and sum, per polygon, the larvae at each progress or
	/// further (size-asymmetric crowding, NO-83; key on only).
	void BuildSurfaceCensusByDevelopment();
	/// Fraction of tonight's hours open to flight (temperature, rain, wind; X133).
	double NocturnalActivityFraction() const;
	/// Today's hourly weather and the night flight gates (X133), shared by
	/// NocturnalActivityFraction() and NightFlightHours().
	void NightFlightInputs(std::array<ActivityEligibility::HourlyWeather, 24>& weather,
		ActivityEligibility::Thresholds& thresholds) const;
	/// Append today's stage counts and event totals to the phenology file, if open.
	void WritePhenology();

	// --- Daily state ---
	/// Start-of-day census: live larvae and prepupae per landscape polygon,
	/// indexed by the landscape's polygon vector index (SupplyPolyRefIndex).
	std::vector<std::uint64_t> m_LarvaePerPolygon;
	bool m_HasLarvalDensitySnapshot = false;  ///< The census has been taken (density may be read).
	/** \brief One development class of the surface census by development
	 *  (size-asymmetric crowding, NO-83, NOC-45): a development progress
	 *  present among the surface larvae (instars 1-6) of a polygon, and how
	 *  many surface larvae of that polygon are at that progress or further. */
	struct SurfaceCensusEntry {
		double progress = 0.0;        ///< Development progress (0 to 1) of one or more surface larval objects.
		std::uint64_t at_least = 0;   ///< Surface larvae of the polygon with progress >= `progress` (cohort members one by one).
	};
	/// One surface larval object at the census (polygon, progress, members);
	/// the working list from which m_SurfaceCensus is built (key on only).
	struct SurfaceCensusRecord {
		std::size_t polygon = 0;      ///< Landscape polygon vector index.
		double progress = 0.0;        ///< Development progress (0 to 1).
		std::uint64_t count = 0;      ///< Members (a cohort counts all; N-18).
	};
	/// Start-of-day surface census by development (key on only; empty when
	/// off): for each polygon, its entries sorted by progress, most developed
	/// first, in m_SurfaceCensus[m_SurfaceCensusStart[i] .. m_SurfaceCensusStart[i + 1]).
	std::vector<SurfaceCensusEntry> m_SurfaceCensus;
	std::vector<std::size_t> m_SurfaceCensusStart;     ///< Per polygon, first entry; size polygons + 1 (key on only).
	std::vector<SurfaceCensusRecord> m_SurfaceCensusRecords; ///< Today's surface larval objects (working list, key on only).
	double m_DailyTemperature = 0.0;          ///< Today's daily mean air temperature (°C).
	double m_MinimumTemperature = 0.0;  ///< Today's minimum air temperature (°C).
	double m_WeeklyMeanTemperature = 0.0; ///< Mean daily air temperature of today and the days before (°C; 7 days by default, NOCTUA_AESTIVATION_WINDOW_DAYS; Q-NO-33b).
	double m_DayLengthFallHours = 0.0;  ///< Today's day length below the year's longest day (h; Q-NO-33c).
	double m_DayLengthHours = 0.0;      ///< Today's day length (h; NO-50).
	int m_LongestDayInYear = 0;         ///< Day of the year (0-364) with the longest day (set at construction).
	int m_LongestDayLengthMinutes = 0;  ///< Its day length (minutes; set at construction).
	/// This year's parasitism probability at pupation (fraction; Q-NO-32b).
	double m_PupationParasitismThisYear = 0.0;
	int m_PupationParasitismYear = -1;  ///< Year (SupplyYearNumber) for which it was drawn; -1 none yet.
	bool m_NightFlightPossible = false; ///< Tonight has an hour open to flight.
	/// Share of tonight's hours open to flight (0-1; NocturnalActivityFraction(),
	/// cached in DoFirst()): the activity weight of each female in the
	/// phenology column adult_activity_weighted (user decision L-20).
	double m_NightActivityFraction = 0.0;
	int m_NightFlightHourCount = 0;     ///< Tonight's hours open to flight (M5, X253).
	std::vector<LayingSite> m_LayingSites; ///< Host-habitat polygons (built once).
	/// Today's flower patches with nectar, the nectar standing at a point, its
	/// removal and the patches in range (shared with the other pollinators;
	/// rebuilt in DoFirst(); M5, X253).
	Pollinator::FlowerPatchSupply m_FlowerPatches;
	std::uint64_t m_NextHostId = 1;        ///< Next larval host identity.
	/// Live individual larvae by identity (not owned). Ordered by identity, as Pieris and
	/// Scripta keep theirs, so the host snapshot a parasitoid searches does
	/// not depend on hash-table internals (P5a, L4, X260; was unordered_map).
	std::map<std::uint64_t, Noctua_Larva*> m_Hosts;
	/// Live larval cohorts by the first identity of their block (not owned; N-18).
	std::map<std::uint64_t, Noctua_Larva*> m_Cohorts;
	/// Cohorts that reached their split instar, split in the next DoFirst() (not owned).
	std::vector<Noctua_Larva*> m_CohortsToSplit;
	/// The live larva holding identity `id` (individual or cohort), or nullptr.
	Noctua_Larva* FindLarva(std::uint64_t id) const;
	/// External development factors: identity -> (day, factor), set through the host interface.
	std::unordered_map<std::uint64_t, std::pair<int, double>> m_ExternalDevelopmentMultipliers;
	unsigned m_CompletedDays = 0; ///< Days completed (see CompletedDays()).
	// Event totals for output and the runtime contracts (see the getters above).
	std::uint64_t m_EggsLaid = 0, m_HatchEvents = 0, m_PupationEvents = 0;
	std::uint64_t m_FemaleEmergences = 0, m_MaleEmergences = 0, m_LayingRefusals = 0;
	/// Pesticide deaths of larvae (with prepupae) and females (engine on only,
	/// 0 otherwise; phenology columns; user decision X240, i).
	std::uint64_t m_LarvalPesticideDeaths = 0, m_FemalePesticideDeaths = 0;
	std::uint64_t m_StarvationDeaths = 0; ///< Females starved (phenology column; M5, X253).
	/// Prepupae killed by the parasitism stand-in at pupation (phenology column; Q-NO-32b, NO-34).
	std::uint64_t m_PupationParasitismDeaths = 0;
	/// N8 (output only, NO-42): larvae (cohort members counted one by one)
	/// that entered instar 7, and the adults of both sexes they produced
	/// (cumulative; founders excluded, as they start as prepupae).
	std::uint64_t m_SeventhInstarEntries = 0, m_SeventhInstarAdults = 0;
	/// NO-43 decomposition (output only): female emergences and live females
	/// at the previous phenology line, for the daily emerged and death columns.
	std::uint64_t m_FemaleEmergencesAtLastCensus = 0, m_FemalesAliveAtLastCensus = 0;
	/// Pesticide deaths of eggs and pupae (engine on only, 0 otherwise;
	/// phenology columns appended at X3c, user decision X241).
	std::uint64_t m_EggPesticideDeaths = 0, m_PupalPesticideDeaths = 0;
	std::uint64_t m_FirstLayingEvents = 0, m_FirstBatchEggs = 0, m_LaterLayingEvents = 0;
	std::ofstream m_PhenologyOutput; ///< Daily phenology file (NOCTUA_PHENOLOGY_OUTPUT_FILE), if on.

	// --- Output-only pattern columns (NO-32, user approval L-109). None is
	// read by the animals, and none makes a random draw. ---
	/// M1: young-larva (instars 1-3) member-days at the start-of-day census
	/// (cumulative), the denominator of the moisture loss rates.
	std::uint64_t m_YoungLarvaDays = 0;
	/// M1: expected young-larva losses to soil moisture on the wet and dry
	/// sides of the neutral plateau (cumulative; RecordYoungLarvalMoistureLoss()).
	double m_YoungLarvalWetLosses = 0.0, m_YoungLarvalDryLosses = 0.0;
	/// M2: total area of host-habitat polygons (m²), the denominator of the
	/// outbreak share; set at construction.
	double m_HostAreaM2 = 0.0;
	/// M2: per polygon (landscape vector index), whether its census density
	/// has exceeded the M2 outbreak density this year; cleared on 1 January.
	std::vector<char> m_OutbreakThisYear;
	/// M2: area (m²) of the polygons flagged in m_OutbreakThisYear.
	double m_OutbreakAreaThisYearM2 = 0.0;
	/// M2: today's largest polygon census density (larvae and prepupae per m²).
	double m_MaxPolygonLarvalDensityM2 = 0.0;
	/// M2 since NO-71 (user decision Q-NO-69c): feeding cutworms per polygon
	/// (landscape vector index) at today's start-of-day census, i.e. live
	/// larvae in instars 3, 4, 5, 6 and 7, cohort members counted one by one.
	/// Prepupae are left out: they have stopped feeding and lie in the soil
	/// until pupation, so they do no crop damage and are not "cutworms" in
	/// the sense of the outbreak sources (DiFonzo & Russell 2010,
	/// doi:10.1603/IPM10005, feeding-larva densities). Instars 1-2 are left
	/// out because the sources count from instar 3: Bowden et al. (1983,
	/// doi:10.1111/j.1744-7348.1983.tb02663.x) index cutworm years by
	/// survival to the third instar, and NO-69 found that the all-instar
	/// count is dominated by hatchlings beside egg batches in late August.
	/// Separate from m_LarvaePerPolygon (Eq. 3 d, all instars and prepupae),
	/// which the animals read; this one nobody reads but the output.
	std::vector<std::uint64_t> m_Instar3PlusPerPolygon;
	/// M2 (NO-71): per polygon, whether its instar-3+ census density has
	/// exceeded OutbreakLarvaePerM2 this year; cleared on 1 January.
	std::vector<char> m_OutbreakInstar3PlusThisYear;
	/// M2 (NO-71): area (m²) of the polygons flagged in
	/// m_OutbreakInstar3PlusThisYear; the scored numerator of the outbreak
	/// share (denominator m_HostAreaM2).
	double m_OutbreakAreaInstar3PlusThisYearM2 = 0.0;
	/// M2 (NO-71): today's largest polygon census density of instars 3-7 (per m²).
	double m_MaxPolygonInstar3PlusDensityM2 = 0.0;
	/// S1: summed displacement (m) from the emergence point of females 1-7
	/// days after emergence, and the number of female-days summed (cumulative).
	double m_S1DisplacementSumM = 0.0;
	std::uint64_t m_S1DisplacementCount = 0;
	/// S1 at light (NO-36): cumulative displacement (m) and count of capture
	/// pairs 1-7 days apart among active females (output only).
	double m_S1LightDisplacementSumM = 0.0;
	std::uint64_t m_S1LightDisplacementCount = 0;
	/// S1 in the trap-network form of Merckx et al. (2009) (NO-38): capture
	/// pairs 2-40 days apart (their 20 sites were not run on consecutive
	/// nights over a 40-night season), cumulative displacement sum (m), pair
	/// count, and pairs by distance class: < 100 m (their sites were > 100 m
	/// apart, so a recapture at the same site), 100-300, 300-700, 700-1,500
	/// and >= 1,500 m (output only).
	double m_S1TrapDisplacementSumM = 0.0;
	std::array<std::uint64_t, 6> m_S1TrapPairs{}; ///< All pairs, then the five distance classes.
	/// M2 outbreak density: larvae per m² of a polygon (patterns_pronuba.md
	/// M2, C11: "larvae > 10 m-2 in < 20% of host area in any year").
	static constexpr double OutbreakLarvaePerM2 = 10.0;
	/// Tally the M1 and M2 census columns from today's m_LarvaePerPolygon
	/// and larval list (called at the end of RebuildLarvalDensity()); since
	/// NO-71 also the instar-3+ M2 census (m_Instar3PlusPerPolygon). The
	/// same threshold OutbreakLarvaePerM2 applies to both M2 measures.
	void TallyCensusOutputs();
};

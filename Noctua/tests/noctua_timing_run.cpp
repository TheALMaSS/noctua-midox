#include "noctua_timing_run.h"
#include "../Noctua_Population_Manager.h"
#include "../Noctua.h"
#include <array>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <random>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <unordered_map>

// Diagnostic tooling (charter rule 8): drives the ordinary Noctua manager over
// a JSON scenario and records daily counts. Its JSON values are set as the
// manager's Cfg keys; the diagnostic female cap is applied here, outside the
// biology (X168). Timing-only: not calibrated abundance.
extern CfgFloat cfg_NoctuaEggBackgroundMortality;
extern CfgFloat cfg_NoctuaLarvalBaselineMortality;
extern CfgFloat cfg_NoctuaLarvalDensityAlpha;
extern CfgFloat cfg_NoctuaLarvalDensityBeta;
extern CfgFloat cfg_NoctuaLarvalColdUpperTemperature;
extern CfgFloat cfg_NoctuaLarvalColdDailyMortality;
extern CfgFloat cfg_NoctuaPupalMortalityAboveZero;
extern CfgFloat cfg_NoctuaPupalMortalityZeroToMinusFive;
extern CfgFloat cfg_NoctuaPupalMortalityMinusFiveToMinusTen;
extern CfgFloat cfg_NoctuaPupalMortalityBelowMinusTen;
extern CfgBool cfg_NoctuaMoistureMortality;
extern CfgArray_Double cfg_NoctuaMoistureLarvae;
extern CfgArray_Double cfg_NoctuaMoisturePrepupae;
extern CfgArray_Double cfg_NoctuaMoisturePupae;
extern CfgInt cfg_NoctuaStartNumber;
extern CfgFloat cfg_NoctuaLarvalVegetationRemovalMortality;
extern thread_local std::mt19937 g_generator;

namespace {
int Integer(const json& value, int low, int high)
{
	if (!value.is_number_integer() || value < low || value > high)
		throw std::invalid_argument("Timing diagnostic integer outside allowed range");
	return value.get<int>();
}
std::vector<double> Doubles(const json& value, std::size_t size)
{
	if (!value.is_array() || value.size() != size) throw std::invalid_argument("Wrong parameter array size");
	std::vector<double> result;
	for (const auto& v : value) result.push_back(v.get<double>());
	return result;
}

/// Optional density census (NO-1, docs/species/noctua_log.md): how the Eq. 3
/// local density d (live larvae and prepupae per 10 x 10 m cell, the
/// manager's census unit) is distributed over cells and over larvae, and the
/// daily density mortality alpha d^beta it implies. Also groups the larvae by
/// landscape polygon, to show what d would be if a polygon's larvae were
/// spread over the whole polygon. Diagnostic tooling only (charter rule 8).
json DensityCensus(Noctua_Population_Manager& manager, Landscape& landscape, double alpha, double beta)
{
	std::unordered_map<std::int64_t, std::uint64_t> larvae_per_cell, eggs_per_cell;
	std::unordered_map<int, std::uint64_t> larvae_per_polygon;
	// 10 x 10 m cells: the Eq. 3 census unit until N-1 (NO-7); kept here to
	// show the clumping of clutches.
	constexpr int size = 10;
	const std::int64_t columns = 1 + (landscape.SupplySimAreaWidth() - 1) / size;
	const auto cell = [&](TAnimal* a) {
		return static_cast<std::int64_t>(a->Supply_m_Location_y() / size) * columns
			+ a->Supply_m_Location_x() / size; };
	for (auto* list : (*manager.SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Larva)])
		for (auto* a : *list) if (a->GetCurrentStateNo() >= 0) {
			const auto n = static_cast<std::uint64_t>(static_cast<Noctua_Larva*>(a)->Count()); // cohorts (N-18)
			larvae_per_cell[cell(a)] += n;
			larvae_per_polygon[landscape.SupplyPolyRef(a->Supply_m_Location_x(), a->Supply_m_Location_y())] += n;
		}
	for (auto* list : (*manager.SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Egg)])
		for (auto* a : *list) if (a->GetCurrentStateNo() >= 0)
			eggs_per_cell[cell(a)] += static_cast<Noctua_EggBatch*>(a)->EggCount(); // eggs, not batches (N-14)
	// Bins of animals per 100 m2 cell (inclusive upper edges; last bin open).
	const std::vector<std::uint64_t> edges{1, 5, 10, 25, 50, 100, 250, 500, 1000, 2500, 5000, 10000};
	const auto summarise = [&](const std::unordered_map<std::int64_t, std::uint64_t>& m) {
		std::vector<std::uint64_t> cells(edges.size() + 1, 0), animals(edges.size() + 1, 0);
		std::vector<std::uint64_t> values; values.reserve(m.size());
		std::uint64_t total = 0, maximum = 0;
		double mortality_sum = 0.0;
		for (const auto& [k, n] : m) {
			const std::size_t bin = std::lower_bound(edges.begin(), edges.end(), n) - edges.begin();
			++cells[bin]; animals[bin] += n; total += n; maximum = std::max(maximum, n);
			values.push_back(n);
			mortality_sum += n * std::min(1.0, alpha * std::pow(static_cast<double>(n), beta));
		}
		// Animal-weighted quantiles: the density met by the median and the
		// 90th-percentile animal.
		std::sort(values.begin(), values.end());
		std::uint64_t q50 = 0, q90 = 0, run = 0;
		for (const auto n : values) {
			run += n;
			if (!q50 && run * 2 >= total) q50 = n;
			if (!q90 && run * 10 >= total * 9) q90 = n;
		}
		return json{{"animals", total}, {"occupied_cells", m.size()}, {"max_per_cell", maximum},
			{"animal_weighted_median_per_cell", q50}, {"animal_weighted_p90_per_cell", q90},
			{"bin_upper_edges", edges}, {"cells_per_bin", cells}, {"animals_per_bin", animals},
			{"mean_daily_eq3_excess_mortality", total ? mortality_sum / total : 0.0}};
	};
	// Larvae per 100 m2 if each polygon's larvae were spread over the polygon.
	std::vector<std::pair<double, std::uint64_t>> spread;
	std::uint64_t total = 0;
	for (const auto& [poly, n] : larvae_per_polygon) {
		spread.push_back({n * 100.0 / std::max(1.0, landscape.SupplyPolygonArea(poly)), n});
		total += n;
	}
	std::sort(spread.begin(), spread.end());
	double s50 = 0.0, s90 = 0.0; std::uint64_t run = 0;
	for (const auto& [d, n] : spread) {
		run += n;
		if (s50 == 0.0 && run * 2 >= total) s50 = d;
		if (s90 == 0.0 && run * 10 >= total * 9) s90 = d;
	}
	return json{{"larvae", summarise(larvae_per_cell)}, {"eggs", summarise(eggs_per_cell)},
		{"polygons_with_larvae", larvae_per_polygon.size()},
		{"larva_weighted_median_if_spread_over_polygon_per_100m2", s50},
		{"larva_weighted_p90_if_spread_over_polygon_per_100m2", s90}};
}

/// Mortality decomposition (NO-12, docs/species/noctua_log.md): for every
/// live egg, larva, prepupa and pupa at the start of the day, the daily
/// probability of each cause, computed with the animals' own functions and
/// parameters and today's inputs (temperature, polygon density, soil
/// suction, farm records), before the manager runs the day. Each animal's
/// death probability P = 1 - prod(1 - p_i) is shared among the causes in
/// proportion to their hazards -ln(1 - p_i), giving expected deaths per
/// cause (competing risks). Diagnostic tooling only (charter rule 8): it
/// reads, it draws no random numbers and it changes nothing.
enum Cause { cWinterOnset, cCultivation, cVegetationRemoval, cBackground, cDensity, cThermal, cColdRule,
	cPupalBands, cMoisture, cCauseCount };
const char* const CauseNames[cCauseCount] = {"winter_onset_eggs", "farm_cultivation", "farm_vegetation_removal",
	"background_m0", "eq3_density", "eq8_thermal", "cold_period_rule", "pupal_temperature_bands", "soil_moisture"};
enum DecompStage { dEgg, dLarva1to6, dLarva7, dPrepupa, dPupa, dStageCount };
const char* const StageNames[dStageCount] = {"egg", "larva_1_6", "larva_7", "prepupa", "pupa"};
struct Decomposition {
	// [month 0-11][stage][cause] expected deaths, and animal-days per [month][stage].
	double deaths[12][dStageCount][cCauseCount]{};
	double animal_days[12][dStageCount]{};
};
/// `animals`: how many animals share these probabilities (the eggs of a batch, N-14).
void AddAnimal(Decomposition& d, int month, DecompStage stage, const double (&p)[cCauseCount],
	double animals = 1.0)
{
	d.animal_days[month][stage] += animals;
	double hazard = 0.0, h[cCauseCount];
	for (int i = 0; i < cCauseCount; ++i) {
		h[i] = p[i] >= 1.0 ? 50.0 : -std::log1p(-std::max(0.0, p[i]));
		hazard += h[i];
	}
	if (hazard <= 0.0) return;
	const double total = 1.0 - std::exp(-hazard);
	for (int i = 0; i < cCauseCount; ++i) d.deaths[month][stage][i] += animals * total * h[i] / hazard;
}
void Decompose(Decomposition& d, Noctua_Population_Manager& manager, Landscape& landscape)
{
	const double t = landscape.SupplyTemp();
	const int day_in_year = landscape.SupplyDayInYear();
	const int month = landscape.SupplyMonth() - 1;
	// Polygon census as the manager takes it in DoFirst (N-1): live larvae and prepupae.
	std::unordered_map<int, std::uint64_t> per_polygon;
	for (auto* list : (*manager.SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Larva)])
		for (auto* a : *list) if (a->GetCurrentStateNo() >= 0)
			per_polygon[landscape.SupplyPolyRefIndex(a->Supply_m_Location_x(), a->Supply_m_Location_y())]
				+= static_cast<Noctua_Larva*>(a)->Count(); // cohorts (N-18)
	const auto moisture = [&](TAnimal* a, const Noctua::MoistureSurvivalParameters& mp) {
		return 1.0 - Noctua::MoistureDailySurvivalFactor(
			manager.SoilSuctionAt(a->Supply_m_Location_x(), a->Supply_m_Location_y()), mp).value();
	};
	const auto cultivation = [&](TAnimal* a) {
		for (const FarmToDo e : manager.FarmTreatmentsAt(a->Supply_m_Location_x(), a->Supply_m_Location_y()))
			if (Noctua::ClassifyCultivationTreatment(e) == Noctua::CultivationTreatment::QualifyingCultivation)
				return Noctua_Base::m_CultivationMortality;
		return 0.0;
	};
	for (auto* list : (*manager.SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Egg)])
	for (auto* a : *list) {
		if (a->GetCurrentStateNo() < 0) continue;
		double p[cCauseCount]{};
		p[cWinterOnset] = Noctua::WinterOnsetMortalityOccurs(Noctua::WinterImmatureStage::Egg, day_in_year) ? 1.0 : 0.0;
		p[cCultivation] = cultivation(a);
		p[cBackground] = Noctua_EggBatch::m_EggMortality.background_daily_probability;
		p[cThermal] = 1.0 - Noctua::EggThermalSurvivalFactor(t);
		if (Noctua_Base::m_Moisture) p[cMoisture] = moisture(a, Noctua_Base::m_Moisture->developing_larvae);
		AddAnimal(d, month, dEgg, p, static_cast<Noctua_EggBatch*>(a)->EggCount());
	}
	for (auto* list : (*manager.SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Larva)])
		for (auto* a : *list) {
			if (a->GetCurrentStateNo() < 0) continue;
			const auto stage = static_cast<Noctua_Larva*>(a)->Stage();
			const bool prepupa = stage == Noctua::LarvalStage::Prepupa;
			const bool soil = prepupa || stage == Noctua::LarvalStage::Seventh;
			double p[cCauseCount]{};
			p[cCultivation] = cultivation(a);
			if (!soil && manager.VegetationRemovedToday(a->Supply_m_Location_x(), a->Supply_m_Location_y()))
				p[cVegetationRemoval] = cfg_NoctuaLarvalVegetationRemovalMortality.value();
			// Eq. 3: m0 + alpha d^beta (one capped sum, split in proportion).
			const auto& m = Noctua_Larva::m_LarvalMortality;
			const auto poly = landscape.SupplyPolyRefIndex(a->Supply_m_Location_x(), a->Supply_m_Location_y());
			const double density = per_polygon[poly] * 100.0 / landscape.SupplyPolygonAreaVector(poly);
			const double eq3 = Noctua::DensityDailyMortalityProbability(density, m);
			const double share_m0 = eq3 > 0.0 ? std::min(1.0, m.baseline_daily_probability / eq3) : 0.0;
			const double h3 = eq3 >= 1.0 ? 50.0 : -std::log1p(-eq3);
			p[cBackground] = -std::expm1(-h3 * share_m0);
			p[cDensity] = -std::expm1(-h3 * (1.0 - share_m0));
			if (!prepupa) {
				if (Noctua_Larva::m_LarvalCold && t <= Noctua_Larva::m_LarvalCold->upper_temperature)
					p[cColdRule] = Noctua_Larva::m_LarvalCold->daily_probability;
				else p[cThermal] = 1.0 - Noctua::LarvalThermalSurvivalFactor(t);
			}
			if (Noctua_Base::m_Moisture)
				p[cMoisture] = moisture(a, prepupa ? Noctua::PrepupalMoistureParameters(*Noctua_Base::m_Moisture)
					: Noctua_Base::m_Moisture->developing_larvae);
			AddAnimal(d, month, prepupa ? dPrepupa : soil ? dLarva7 : dLarva1to6, p, static_cast<Noctua_Larva*>(a)->Count());
		}
	for (auto* list : (*manager.SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Pupa)])
		for (auto* a : *list) {
			if (a->GetCurrentStateNo() < 0) continue;
			double p[cCauseCount]{};
			p[cCultivation] = cultivation(a);
			p[cPupalBands] = Noctua::PupalDailyMortalityProbability(t, Noctua_Pupa::m_PupalMortality);
			if (Noctua_Base::m_Moisture) p[cMoisture] = moisture(a, Noctua_Base::m_Moisture->pupae);
			AddAnimal(d, month, dPupa, p);
		}
}
json DecompositionJson(const Decomposition& d, int year)
{
	json rows = json::array();
	for (int m = 0; m < 12; ++m)
		for (int st = 0; st < dStageCount; ++st) {
			if (d.animal_days[m][st] == 0.0) continue;
			json row = {{"year", year}, {"month", m + 1}, {"stage", StageNames[st]}, {"animal_days", d.animal_days[m][st]}};
			for (int c = 0; c < cCauseCount; ++c) row[CauseNames[c]] = d.deaths[m][st][c];
			rows.push_back(row);
		}
	return rows;
}
} // namespace

int RunNoctuaTimingDiagnostic(Landscape& landscape)
{
	try {
		std::ifstream input("noctua-timing-input.json");
		if (!input) throw std::runtime_error("Missing noctua-timing-input.json");
		json spec; input >> spec;
		const int days = Integer(spec.at("days"), 1, 3650);
		const int seed = Integer(spec.at("seed"), 0, 2147483647);
		const int cap = Integer(spec.at("population_cap"), 1, 50000000);
		std::optional<unsigned> female_cap;
		if (spec.contains("adult_female_cap") && !spec.at("adult_female_cap").is_null())
			female_cap = static_cast<unsigned>(Integer(spec.at("adult_female_cap"), 1, 1000000));
		const auto& founders = spec.at("founders");
		const int founder_day = Integer(founders.at("run_day"), 0, days - 1);
		const int count = Integer(founders.at("count"), 1, cap);
		const int x = Integer(founders.at("x"), 0, landscape.SupplySimAreaWidth() - 1);
		const int y = Integer(founders.at("y"), 0, landscape.SupplySimAreaHeight() - 1);
		// "random_host_prepupae" (NO-1): the ordinary founders, arrested
		// prepupae at random host-habitat cells placed by the manager's
		// SeedFounders() on construction (run day 0); x and y are not used.
		const bool random_founders = founders.at("stage") == "random_host_prepupae";
		if (random_founders && founder_day != 0)
			throw std::invalid_argument("Random host founders are placed on run day 0");
		const bool prepupal_founders = random_founders || founders.at("stage") == "arrested_prepupa";
		if (!prepupal_founders && founders.at("stage") != "ready_pupa")
			throw std::invalid_argument("Driver founders must be ready_pupa, arrested_prepupa or random_host_prepupae");
		// Optional density census every N run days (NO-1); absent = none.
		const int census_every = spec.contains("density_census_every_days")
			? Integer(spec.at("density_census_every_days"), 1, 365) : 0;
		// Optional mortality decomposition by cause, stage and month (NO-12).
		const bool decompose = spec.value("mortality_decomposition", false);
		// Mortality parameters become the manager's Cfg keys.
		const auto pupal = Doubles(spec.at("pupal_mortality"), 4);
		const auto larval = Doubles(spec.at("larval_mortality"), 3);
		cfg_NoctuaPupalMortalityAboveZero.set(pupal[0]);
		cfg_NoctuaPupalMortalityZeroToMinusFive.set(pupal[1]);
		cfg_NoctuaPupalMortalityMinusFiveToMinusTen.set(pupal[2]);
		cfg_NoctuaPupalMortalityBelowMinusTen.set(pupal[3]);
		cfg_NoctuaLarvalBaselineMortality.set(larval[0]);
		cfg_NoctuaLarvalDensityAlpha.set(larval[1]);
		cfg_NoctuaLarvalDensityBeta.set(larval[2]);
		cfg_NoctuaEggBackgroundMortality.set(spec.at("egg_background_mortality").get<double>());
		const json cold = spec.value("larval_cold_mortality", json(nullptr));
		cfg_NoctuaLarvalColdUpperTemperature.set(cold.is_null() ? -1000.0 : cold.at("upper_temperature").get<double>());
		cfg_NoctuaLarvalColdDailyMortality.set(cold.is_null() ? 0.0 : cold.at("daily_probability").get<double>());
		const json& water = spec.at("moisture");
		cfg_NoctuaMoistureMortality.set(!water.is_null());
		if (!water.is_null()) {
			cfg_NoctuaMoistureLarvae.set(Doubles(water.at("developing_larvae"), 4));
			cfg_NoctuaMoisturePrepupae.set(Doubles(water.at("prepupae"), 2));
			cfg_NoctuaMoisturePupae.set(Doubles(water.at("pupae"), 4));
		}
		// X170: harvest/cutting mortality of surface larvae; 0 unless the
		// scenario gives it (earlier specs predate it).
		cfg_NoctuaLarvalVegetationRemovalMortality.set(
			spec.value("larval_vegetation_removal_mortality", 0.0));
		cfg_NoctuaStartNumber.set(random_founders ? count : 0); // founders come from the JSON scenario
		g_generator.seed(static_cast<unsigned>(seed));
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		if (!std::filesystem::create_directory("noctua-timing-results"))
			throw std::runtime_error("Output directory already exists; use a fresh isolated run directory");
		std::ofstream daily("noctua-timing-results/daily.jsonl"), summary("noctua-timing-results/summary.json");
		if (!daily || !summary) throw std::runtime_error("Cannot open diagnostic output files");
		json metadata = {{"schema", 5}, {"status", "running"}, {"input", spec},
			{"purpose", "Timing-only diagnostic of the ordinary Noctua manager (X168), not calibrated abundance"},
			{"host_policy", "Host habitat always required for laying (X132; X168)"},
			{"cap_policy", "Diagnostic only: excess females removed at random at the end of each day"}};
		metadata["founder_host_habitat"] = Noctua::Reference::IsHostElement(landscape.SupplyElementType(x, y));
		summary << metadata.dump(2) << '\n'; summary.flush();
		std::ofstream density;
		if (census_every) {
			density.open("noctua-timing-results/density.jsonl");
			// Laying-site catalogue as the manager builds it: one cell per
			// host polygon, so all clutches laid in a polygon share one cell.
			std::vector<double> areas;
			for (int i = 0; i < landscape.SupplyLECount(); ++i) {
				LE* const element = landscape.SupplyLEPointer(i);
				if (!Noctua::Reference::IsHostElement(element->GetElementType())) continue;
				const int vx = element->GetValidX(), vy = element->GetValidY();
				if (vx < 0 || vy < 0 || landscape.SupplyPolyRef(vx, vy) != element->GetPoly()) continue;
				areas.push_back(element->GetArea());
			}
			std::sort(areas.begin(), areas.end());
			double sum = 0.0; for (const double a : areas) sum += a;
			density << json{{"laying_sites", areas.size()}, {"host_area_m2", sum},
				{"median_site_area_m2", areas.empty() ? 0.0 : areas[areas.size() / 2]},
				{"alpha", cfg_NoctuaLarvalDensityAlpha.value()}, {"beta", cfg_NoctuaLarvalDensityBeta.value()}}.dump() << '\n';
		}
		std::ofstream decomposition;
		if (decompose) decomposition.open("noctua-timing-results/decomposition.jsonl");
		Decomposition decomp;
		int decomp_year = 1;
		std::uint64_t cap_removals = 0;
		// Previous day's census and cumulative counters, for daily events and
		// the conservation balance (the schema read by NoctuaPhenologyData and
		// tests/check_timing_output.ps1).
		struct Previous {
			std::array<std::int64_t, 4> counts{};
			std::uint64_t eggs = 0, first_eggs = 0, hatches = 0, pupations = 0, females = 0, males = 0,
				first_events = 0, later_events = 0, refusals = 0, cap_removals = 0;
		} previous;
		const unsigned female_list = static_cast<unsigned>(NoctuaLifeStage::Female);
		for (int day = 0; day < days; ++day) {
			landscape.TurnTheWorld();
			// Today's causes for the animals alive at the start of the day,
			// with today's inputs, before the manager runs the day (NO-12).
			if (decompose) {
				if (day > 0 && landscape.SupplyDayInYear() == 0) {
					for (const auto& row : DecompositionJson(decomp, decomp_year)) decomposition << row.dump() << '\n';
					decomposition.flush(); decomp = Decomposition{}; ++decomp_year;
				}
				Decompose(decomp, *manager, landscape);
			}
			if (day == founder_day && !random_founders) for (int i = 0; i < count; ++i) {
				if (prepupal_founders) manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, Noctua_Larva::m_FeedingDevelopmentFraction});
				else manager->CreatePupa(x, y, 1.0);
			}
			manager->Run(1);
			if (female_cap) {
				std::vector<TAnimal*> live;
				for (auto* list : (*manager->SupplyTheSubArrayPtr())[female_list])
					for (auto* animal : *list) if (animal->GetCurrentStateNo() >= 0) live.push_back(animal);
				std::shuffle(live.begin(), live.end(), g_generator);
				for (std::size_t i = *female_cap; i < live.size(); ++i) { live[i]->KillThis(); ++cap_removals; }
			}
			// Live census (animals killed today, including cap removals, excluded).
			std::array<std::int64_t, 4> counts{};
			std::uint64_t total = 0;
			for (unsigned stage = 0; stage < static_cast<unsigned>(NoctuaLifeStage::Count); ++stage)
				for (auto* list : (*manager->SupplyTheSubArrayPtr())[stage])
					for (auto* animal : *list)
						if (animal->GetCurrentStateNo() >= 0) {
							// Eggs as eggs, not batches (N-14); larvae as larvae, not cohorts (N-18).
							const std::int64_t n = stage == static_cast<unsigned>(NoctuaLifeStage::Egg)
								? static_cast<Noctua_EggBatch*>(animal)->EggCount()
								: stage == static_cast<unsigned>(NoctuaLifeStage::Larva)
								? static_cast<Noctua_Larva*>(animal)->Count() : 1;
							counts[stage] += n; total += n;
						}
			std::array<unsigned, 8> instars{};
			for (auto* list : (*manager->SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Larva)])
				for (auto* animal : *list)
					if (animal->GetCurrentStateNo() >= 0)
						instars.at(static_cast<unsigned>(static_cast<Noctua_Larva*>(animal)->Stage()))
							+= static_cast<unsigned>(static_cast<Noctua_Larva*>(animal)->Count());
			// Today's events, as differences of the manager's cumulative counters.
			const std::int64_t laid = static_cast<std::int64_t>(manager->EggsLaid() - previous.eggs);
			const std::int64_t first_eggs = static_cast<std::int64_t>(manager->FirstBatchEggs() - previous.first_eggs);
			const std::int64_t hatched = static_cast<std::int64_t>(manager->HatchEvents() - previous.hatches);
			const std::int64_t pupated = static_cast<std::int64_t>(manager->PupationEvents() - previous.pupations);
			const std::int64_t females = static_cast<std::int64_t>(manager->FemaleEmergences() - previous.females);
			const std::int64_t males = static_cast<std::int64_t>(manager->MaleEmergences() - previous.males);
			const std::int64_t removed = static_cast<std::int64_t>(cap_removals - previous.cap_removals);
			const std::int64_t founders_today = day == founder_day ? count : 0;
			// Closed diagnostic population: deaths inferred by conservation, not by cause.
			const std::array<std::int64_t, 4> deaths{
				previous.counts[0] + laid - hatched - counts[0],
				previous.counts[1] + (prepupal_founders ? founders_today : 0) + hatched - pupated - counts[1],
				previous.counts[2] + (prepupal_founders ? 0 : founders_today) + pupated - females - males - counts[2],
				previous.counts[3] + females - removed - counts[3]};
			for (const auto n : deaths)
				if (n < 0) throw std::runtime_error("Negative stage balance in timing diagnostic");
			json row = {{"run_day", day}, {"date", landscape.SupplyGlobalDate()},
				{"day_in_year", landscape.SupplyDayInYear()},
				{"temperature_c", landscape.SupplyTemp()},
				{"daylength_hours", Noctua::ReadAdultDaylengthHours(landscape)},
				{"stage_counts_egg_larva_pupa_female", counts},
				{"larval_instars_1_to_7_then_prepupa", instars},
				{"deaths_by_balance_egg_larva_pupa_female", deaths},
				{"hatch_events", hatched}, {"pupation_events", pupated},
				{"female_emergences", females}, {"omitted_male_emergences", males},
				{"eggs_laid", laid}, {"first_batch_eggs", first_eggs}, {"later_batch_eggs", laid - first_eggs},
				{"first_laying_events", manager->FirstLayingEvents() - previous.first_events},
				{"later_laying_events", manager->LaterLayingEvents() - previous.later_events},
				{"laying_refusals", manager->LayingRefusals() - previous.refusals},
				{"diagnostic_female_cap_removals", removed}};
			daily << row.dump() << '\n'; daily.flush();
			if (census_every && day % census_every == 0) {
				json census = DensityCensus(*manager, landscape, cfg_NoctuaLarvalDensityAlpha.value(),
					cfg_NoctuaLarvalDensityBeta.value());
				census["run_day"] = day; census["date"] = landscape.SupplyGlobalDate();
				census["day_in_year"] = landscape.SupplyDayInYear();
				density << census.dump() << '\n'; density.flush();
			}
			previous = {counts, manager->EggsLaid(), manager->FirstBatchEggs(), manager->HatchEvents(),
				manager->PupationEvents(), manager->FemaleEmergences(), manager->MaleEmergences(),
				manager->FirstLayingEvents(), manager->LaterLayingEvents(), manager->LayingRefusals(), cap_removals};
			metadata["diagnostic_female_cap_removals"] = cap_removals;
			metadata["recorded_days"] = day + 1;
			if (total > static_cast<unsigned>(cap)) {
				metadata["status"] = "stopped_population_cap"; metadata["stop_run_day"] = day;
				summary.close(); summary.open("noctua-timing-results/summary.json", std::ios::trunc);
				summary << metadata.dump(2) << '\n';
				throw std::runtime_error("Diagnostic population safety cap exceeded; run stopped, not thinned");
			}
			if (day % 30 == 0 || day == days - 1)
				std::cout << "Timing diagnostic day " << day + 1 << '/' << days << ", population " << total << std::endl;
		}
		if (decompose) for (const auto& row : DecompositionJson(decomp, decomp_year)) decomposition << row.dump() << '\n';
		metadata["status"] = "complete"; metadata["completed_days"] = days;
		metadata["eggs_laid"] = manager->EggsLaid(); metadata["female_emergences"] = manager->FemaleEmergences();
		metadata["male_emergences"] = manager->MaleEmergences();
		summary.close(); summary.open("noctua-timing-results/summary.json", std::ios::trunc);
		summary << metadata.dump(2) << '\n';
		if (!summary) throw std::runtime_error("Summary write failed");
		std::cout << "NOCTUA_TIMING_DIAGNOSTIC_PASSED\n";
		return 0;
	} catch (const std::exception& error) {
		std::cerr << "Noctua timing diagnostic failed: " << error.what() << '\n'; return 1;
	}
}

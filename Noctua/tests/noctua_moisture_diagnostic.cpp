#include "noctua_moisture_diagnostic.h"
#include "../Noctua_Population_Manager.h"
#include "NoctuaMoistureDiagnosticStats.h"
#include "NoctuaMoistureScreening.h"
#include "../../Landscape/ls.h"
#include <array>
#include <chrono>
#include <fstream>
#include <map>
#include <set>
#include <stdexcept>

extern CfgBool cfg_soil_water_potential_on;
static CfgInt diagnostic_days("NOCTUA_MOISTURE_DIAGNOSTIC_DAYS", CFG_CUSTOM, 365, 1, 365);
// Empty preserves the exposure-only diagnostic. Never read by a population.
static CfgStr screening_file("NOCTUA_MOISTURE_SCREENING_FILE", CFG_CUSTOM, "");

namespace {
using Status = Noctua::MoistureExposureStatus;
using Boundary = Noctua::MoistureNumericalBoundary;
const char* StatusName(Status status)
{
	switch (status) {
	case Status::Available: return "available";
	case Status::Disabled: return "disabled";
	case Status::UnsupportedLandscape: return "unsupported_landscape";
	case Status::StartupYear: return "startup_year";
	case Status::MapUnavailable: return "map_unavailable";
	case Status::WeatherUnavailable: return "weather_unavailable";
	case Status::InvalidWeather: return "invalid_weather";
	case Status::RasterUnavailable: return "raster_unavailable";
	case Status::OutsideRaster: return "outside_raster";
	case Status::NonSoilLocation: return "non_soil_location";
	case Status::NonSoilRasterCell: return "non_soil_raster_cell";
	case Status::ZeroSentinel: return "zero_sentinel";
	case Status::InvalidTheta: return "invalid_theta";
	case Status::InvalidSuction: return "invalid_suction";
	}
	throw std::logic_error("Unrecognised moisture status");
}
json Distribution(const std::vector<double>& values)
{
	if (values.empty()) return nullptr;
	const auto s = Noctua::diagnostic::Summarise(values);
	return {{"count", s.count}, {"min", s.minimum}, {"p01", s.p01}, {"p05", s.p05},
		{"median", s.median}, {"p95", s.p95}, {"p99", s.p99}, {"max", s.maximum}};
}
struct Totals {
	std::map<std::string, size_t> status_counts;
	size_t wet_limit = 0, dry_limit = 0, theta_zero = 0, total = 0;
	std::vector<double> suction, theta;
	void Add(const Noctua::MoistureExposure& exposure) {
		if ((exposure.status == Status::Available) != exposure.observation.has_value())
			throw std::logic_error("Exposure status/value mismatch");
		++total; ++status_counts[StatusName(exposure.status)];
		if (!exposure.observation) return;
		const auto& value = *exposure.observation;
		suction.push_back(value.suction_mpa); theta.push_back(value.theta);
		wet_limit += value.numerical_boundary == Boundary::WetLimit;
		dry_limit += value.numerical_boundary == Boundary::DryLimit;
		theta_zero += value.theta == 0.0;
	}
	json Report() const {
		size_t count = 0;
		for (const auto& item : status_counts) count += item.second;
		if (count != total || suction.size() != theta.size() || wet_limit + dry_limit > suction.size())
			throw std::logic_error("Diagnostic count conservation failed");
		return {{"queries", total}, {"status_counts", status_counts}, {"wet_limit_count", wet_limit},
			{"dry_limit_count", dry_limit}, {"interior_count", suction.size() - wet_limit - dry_limit},
			{"valid_theta_zero_count", theta_zero},
			{"suction_mpa", Distribution(suction)}, {"theta_fraction", Distribution(theta)}};
	}
};
struct Position { int x, y, soil, anchor_soil; };
void Require(bool condition, const char* message)
{
	if (!condition) throw std::runtime_error(message);
}

struct ScreenScenario {
	std::string name;
	Noctua::MoistureSurvivalParameters parameters;
	std::vector<Noctua::diagnostic::MoistureHistory> annual, monthly;
};

// Optional offline screening, local to this Noctua diagnostic. Neither the
// Landscape nor the live manager is changed by enabling it.
class Screening {
	json specification, periods = json::array();
	std::vector<ScreenScenario> scenarios;
	const std::vector<Position>& positions;
	std::ofstream histories_file;
	std::string current_month;
	int month_days = 0, total_days = 0;
	long month_first = 0, first_date = 0, last_date = 0;

	json Report(const std::vector<Noctua::diagnostic::MoistureHistory>& histories,
		int expected_days, std::optional<int> soil) const
	{
		std::vector<double> survival;
		size_t positions_count = 0, missing_days = 0, wet_days = 0, dry_days = 0;
		size_t wet_positions = 0, dry_positions = 0, zero_survival = 0;
		double sum = 0.0;
		for (size_t i = 0; i < positions.size(); ++i) {
			if (soil && positions[i].anchor_soil != *soil) continue;
			++positions_count;
			const auto& h = histories[i];
			missing_days += h.missing_days;
			wet_days += h.wet_limit_days; dry_days += h.dry_limit_days;
			const auto value = h.Survival(expected_days);
			if (!value) continue;
			survival.push_back(*value); sum += *value;
			wet_positions += h.wet_limit_days > 0; dry_positions += h.dry_limit_days > 0;
			zero_survival += *value == 0.0;
		}
		json result = {{"positions", positions_count}, {"complete_histories", survival.size()},
			{"excluded_incomplete_histories", positions_count - survival.size()},
			{"missing_position_days", missing_days}, {"wet_limit_position_days", wet_days},
			{"dry_limit_position_days", dry_days}, {"complete_histories_with_wet_limit", wet_positions},
			{"complete_histories_with_dry_limit", dry_positions}, {"zero_survival_histories", zero_survival},
			{"moisture_only_survival", Distribution(survival)}};
		result["mean_moisture_only_survival"] = survival.empty() ? json(nullptr) : json(sum / survival.size());
		return result;
	}

	void FinishPeriod(const std::string& label, int days, long start, long end, bool annual)
	{
		std::set<int> soils;
		for (const auto& p : positions) soils.insert(p.anchor_soil);
		json period = {{"period", label}, {"days", days}, {"first_global_date", start},
			{"last_global_date", end}, {"scenarios", json::array()}};
		for (const auto& scenario : scenarios) {
			const auto& histories = annual ? scenario.annual : scenario.monthly;
			json result = {{"name", scenario.name}, {"overall", Report(histories, days, std::nullopt)}};
			for (int soil : soils) result["by_anchor_soil"][std::to_string(soil)] = Report(histories, days, soil);
			period["scenarios"].push_back(result);
			// Ordered exactly as moisture-positions.json, retaining individual
			// endpoint survival, not pretending quantiles are exposure histories.
			json values = json::array();
			for (const auto& history : histories) {
				const auto value = history.Survival(days);
				values.push_back(value ? json(*value) : json(nullptr));
			}
			histories_file << json{{"period", label}, {"scenario", scenario.name},
				{"days", days}, {"survival_by_position", values}}.dump() << '\n';
		}
		histories_file.flush();
		Require(static_cast<bool>(histories_file), "Unable to write screening histories");
		periods.push_back(period);
	}

public:
	explicit Screening(const std::vector<Position>& sample) : positions(sample)
	{
		const std::string filename = screening_file.value();
		if (filename.empty()) return;
		std::ifstream input(filename);
		Require(static_cast<bool>(input), "Unable to read explicit moisture screening specification");
		input >> specification;
		Require(specification.at("schema").get<int>() == 1, "Unknown screening specification schema");
		const auto& records = specification.at("scenarios");
		Require(records.is_array() && !records.empty() && records.size() <= 100,
			"Screening requires 1..100 explicit scenario records");
		std::set<std::string> names;
		for (const auto& record : records) {
			const auto name = record.at("name").get<std::string>();
			Require(!name.empty() && names.insert(name).second, "Screening scenario names must be unique and nonempty");
			Noctua::MoistureSurvivalParameters p{record.at("wet_edge_mpa").get<double>(),
				record.at("dry_edge_mpa").get<double>(), record.at("wet_hazard_per_day").get<double>(),
				record.at("dry_hazard_per_day").get<double>()};
			Noctua::MoistureDailySurvivalFactor(std::nullopt, p);
			scenarios.push_back({name, p, std::vector<Noctua::diagnostic::MoistureHistory>(positions.size()),
				std::vector<Noctua::diagnostic::MoistureHistory>(positions.size())});
		}
		histories_file.open("moisture-screening-histories.jsonl");
		Require(static_cast<bool>(histories_file), "Unable to open screening histories");
	}
	void BeginDay(const std::string& month, long date)
	{
		if (scenarios.empty()) return;
		if (total_days) Require(date == last_date + 1, "Screening calendar gap");
		if (!current_month.empty() && current_month != month) {
			FinishPeriod(current_month, month_days, month_first, last_date, false);
			for (auto& scenario : scenarios)
				std::fill(scenario.monthly.begin(), scenario.monthly.end(), Noctua::diagnostic::MoistureHistory{});
			month_days = 0;
		}
		if (month_days == 0) { current_month = month; month_first = date; }
		if (total_days == 0) first_date = date;
		++month_days; ++total_days; last_date = date;
	}
	void Add(size_t position, const Noctua::MoistureExposure& exposure)
	{
		for (auto& scenario : scenarios) {
			scenario.annual[position].Add(exposure, scenario.parameters);
			scenario.monthly[position].Add(exposure, scenario.parameters);
		}
	}
	void Finish()
	{
		if (scenarios.empty()) return;
		FinishPeriod(current_month, month_days, month_first, last_date, false);
		FinishPeriod("whole_run", total_days, first_date, last_date, true);
		std::ofstream output("moisture-screening-summary.json");
		Require(static_cast<bool>(output), "Unable to open screening summary");
		output << json{{"schema", 1}, {"specification", specification}, {"periods", periods},
			{"meaning", "Fixed-location fixed-response moisture-only survival; incomplete histories excluded; not population or stage-completion survival"}}
			.dump(2) << '\n';
		output.flush();
		Require(static_cast<bool>(output), "Unable to write screening summary");
	}
};
}

int RunNoctuaMoistureDiagnostic(Landscape& landscape)
{
	try {
		Require(cfg_soil_water_potential_on.value(), "Diagnostic requires enabled soil-water calculation");
		Require(!landscape.IsHiddenYear(), "Diagnostic must follow the hidden year");
		Require(landscape.SupplyVolumetricSoilWaterFlag(), "Diagnostic needs layer-1 weather soil water");
		Require(landscape.SupplyRaster10Width() > (landscape.SupplySimAreaWidth() - 1) / 10
			&& landscape.SupplyRaster10Height() > (landscape.SupplySimAreaHeight() - 1) / 10,
			"Diagnostic requires complete raster coverage");
		const int days = diagnostic_days.value();
		Require(days >= 1 && days <= 365, "Diagnostic days must be in [1,365]");
		// Fixed systematic sample, not a habitat/animal-weighted or random sample.
		constexpr int stride = 100, offset = 5;
		std::vector<Position> positions;
		json sample_metadata = json::array();
		std::map<int, size_t> location_soils, anchor_soils;
		size_t mismatched_soils = 0;
		for (int y = offset; y < landscape.SupplySimAreaHeight(); y += stride)
			for (int x = offset; x < landscape.SupplySimAreaWidth(); x += stride) {
				Position p{x, y, landscape.SupplySoilType(x, y), landscape.SupplySoilType(x / 10 * 10, y / 10 * 10)};
				positions.push_back(p);
				++location_soils[p.soil]; ++anchor_soils[p.anchor_soil]; mismatched_soils += p.soil != p.anchor_soil;
				sample_metadata.push_back({{"x", x}, {"y", y}, {"soil", p.soil}, {"anchor_soil", p.anchor_soil},
					{"polygon", landscape.SupplyPolyRef(x, y)}, {"element_type", static_cast<int>(landscape.SupplyElementType(x, y))}});
			}
		Require(!positions.empty(), "Diagnostic sample is empty");
		Screening screening(positions);
		std::ofstream daily_file("moisture-daily.jsonl"), samples_file("moisture-positions.json"), result_file("moisture-summary.json");
		Require(daily_file && samples_file && result_file, "Unable to open diagnostic outputs");
		samples_file << sample_metadata.dump(2) << '\n';
		Totals before, overall;
		for (const auto& p : positions) before.Add(Noctua::ReadMoistureExposure(landscape, p.x, p.y));
		// The soil-water map used to be filled only from the first ordinary
		// day, so this check required it to be empty here. Since the local
		// soil-water balance (SOIL_WATER_MODE 2-3) the hidden start-up year
		// already runs the balance and fills the map, so the state before
		// the first day is reported (before_first_daily_update), not required
		// (NO-32: the old requirement stopped every run).
		Require(before.total == positions.size(), "Every sample position was read before the first day");
		json daily_reports = json::array();
		std::map<int, Totals> by_soil;
		std::map<std::string, Totals> by_month;
		long previous_date = landscape.SupplyGlobalDate();
		const auto start = std::chrono::steady_clock::now();
		for (int day = 0; day < days; ++day) {
			landscape.TurnTheWorld();
			const long date = landscape.SupplyGlobalDate();
			Require(date == previous_date + 1, "Daily scheduler did not advance exactly once");
			previous_date = date;
			Require(landscape.SupplySoilThetaAvailable(), "Enabled daily update did not populate map");
			Totals daily;
			std::map<int, Totals> daily_soil;
			json rejected_examples = json::array();
			std::map<Status, int> example_counts;
			const std::string month = std::to_string(landscape.SupplyYear()) + "-" + std::to_string(landscape.SupplyMonth());
			screening.BeginDay(month, date);
			for (size_t i = 0; i < positions.size(); ++i) {
				const auto& p = positions[i];
				const auto exposure = Noctua::ReadMoistureExposure(landscape, p.x, p.y);
				if (exposure.observation) Require(exposure.observation->read_date == date, "Exposure read date mismatch");
				daily.Add(exposure); overall.Add(exposure); by_soil[p.anchor_soil].Add(exposure);
				daily_soil[p.anchor_soil].Add(exposure); by_month[month].Add(exposure);
				screening.Add(i, exposure);
				if (!exposure.observation && example_counts[exposure.status]++ < 2)
					rejected_examples.push_back({{"x", p.x}, {"y", p.y}, {"status", StatusName(exposure.status)},
						{"raw_theta", landscape.SupplySoilTheta(p.x, p.y)}, {"raw_suction_mpa", landscape.SupplySoilWaterPotential(p.x, p.y)}});
			}
			Require(landscape.SupplyGlobalDate() == date, "Sampling advanced the calendar");
			json report = daily.Report();
			report["year"] = landscape.SupplyYear(); report["month"] = landscape.SupplyMonth();
			report["day_in_month"] = landscape.SupplyDayInMonth(); report["global_date"] = date;
			report["weather_theta_fraction"] = landscape.SupplyVolumetricSoilWater();
			report["air_temperature_c"] = landscape.SupplyTemp();
			report["rejected_examples"] = rejected_examples;
			for (const auto& [soil, counts] : daily_soil) report["by_anchor_soil"][std::to_string(soil)] = counts.Report();
			daily_file << report.dump() << '\n'; daily_file.flush();
			Require(static_cast<bool>(daily_file), "Unable to write daily diagnostic");
			// Compact date/count information in the summary; full daily strata are in JSONL.
			report.erase("by_anchor_soil"); report.erase("rejected_examples"); daily_reports.push_back(report);
			std::cout << "Moisture diagnostic day " << day + 1 << '/' << days << ": "
				<< daily.suction.size() << " available, " << daily.wet_limit << " wet-limit, "
				<< daily.dry_limit << " dry-limit" << std::endl;
		}
		json result = {{"schema", 1}, {"days", days}, {"samples_per_day", positions.size()},
			{"sample_stride_m", stride}, {"sample_offset_m", offset},
			{"purpose", "Landscape exposure diagnostic, not mortality calibration or validation"},
			{"simulation_width", landscape.SupplySimAreaWidth()}, {"simulation_height", landscape.SupplySimAreaHeight()},
			{"raster_width", landscape.SupplyRaster10Width()}, {"raster_height", landscape.SupplyRaster10Height()},
			{"quantile_method", "linear interpolation at p*(n-1) of sorted valid observations"},
			{"before_first_daily_update", before.Report()}, {"overall", overall.Report()}, {"daily", daily_reports}};
		for (const auto& [soil, count] : location_soils) result["sample_position_soil_counts"][std::to_string(soil)] = count;
		for (const auto& [soil, count] : anchor_soils) result["sample_anchor_soil_counts"][std::to_string(soil)] = count;
		result["sample_soil_mismatch_count"] = mismatched_soils;
		for (const auto& [soil, counts] : by_soil) result["by_anchor_soil"][std::to_string(soil)] = counts.Report();
		for (const auto& [month, counts] : by_month) result["by_month"][month] = counts.Report();
		result["elapsed_seconds_after_hidden_year"] = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
		result_file << result.dump(2) << '\n'; result_file.flush(); samples_file.flush();
		Require(result_file && samples_file, "Unable to write diagnostic result");
		Require(overall.total == positions.size() * static_cast<size_t>(days), "Diagnostic count mismatch");
		screening.Finish();
		std::cout << "NOCTUA_MOISTURE_DIAGNOSTIC_COMPLETE" << std::endl;
		return 0;
	}
	catch (const std::exception& e) { std::cerr << "Moisture diagnostic failed: " << e.what() << '\n'; return 1; }
}

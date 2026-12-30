/** \file Noctua.cpp
 * \brief Biology of Noctua pronuba: the equations and rules of each life stage
 * and the stage classes declared in Noctua.h. Sections follow Noctua.h.
 * Folded from 13 separate files in charter refactor package N2 (handoff X196).
 *
 * <b>Parameters.</b> The biological Cfg keys (NOCTUA_*) are declared here, in
 * two groups: the immature keys before Noctua_Base::SetParameterValues() and
 * the adult keys before Noctua_Female::SetParameterValues(). Each key is
 * copied once, at manager construction, into a documented static member of
 * the class that uses it (charter rule 7); the animals read only the static
 * members. The run-option keys (founders, output) are in
 * Noctua_Population_Manager.cpp, the parasitoid keys in
 * PopulationCouplings/NoctuaParasitoidComposition.cpp and the two
 * application keys (NOCTUA_WITH_PARASITOIDS, NOCTUA_SAFETY_STOP_LIVE) in
 * BatchALMaSS/ALMaSS_CmdLine.cpp. A configuration file overrides a
 * declaration default; the documented baseline of the model is the set of
 * declaration defaults (MIDox baseline record, docs/papers/noctua/).
 *
 * <b>Biological values that were compiled-in constants</b> until MX-6
 * amendment A-1 (package SD-1, user decision Q-MX6-1, 5 December 2026) are
 * keys now, with the former values as defaults: the LRF tuples of egg,
 * larval and pupal development and their 6/7 °C cutoffs; the Eq. 8 egg and
 * larval tuples; the onset of winter (day 334, 1 December); the pupal
 * temperature-band edges (0, -5, -10 °C); the egg-budget limits (75, 1,680,
 * 75 and 850 eggs, 225 eggs for one batch, 3-5 batches) and beta shapes
 * (15.55, 4.449); the 16 qualifying cultivation operations; the 27
 * host-habitat element types; the 50 m water-cell search radius; the 7-day
 * window of the aestivation temperature; the 23 °C reference of the
 * resting power.
 *
 * <b>Constants still compiled in</b>, by design: seven instars (the
 * LarvalStage enumeration; formal model p. 7), the night window (sunset to
 * sunrise, a definition; the dusk-temperature hour went with NOC-38 at
 * NO-95), the shared 900 s energy step, and
 * numerical guards (3 SD and 2 SD clamps, 0.05 rate floor, 100-draw redraw
 * limits, 1,000-trial binomial limit).
 */
#include "Noctua.h"
#include "../core/code/common/ThermalPerformance.h"
#include "../core/code/common/DailyMortality.h"
#include "../Landscape/ls.h"
#include "Noctua_Population_Manager.h"
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <array>
#include <limits>
#include <cstdint>
#include <string>
#include <random>

// ============================================================================
// Development of the immature stages (temperature responses, instars, prepupa)
// (from NoctuaDevelopment, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {
namespace {

// The LRF tuples and cutoffs of egg, larval and pupal development were
// compiled-in constants until MX-6 amendment A-1 (package SD-1, user
// decision Q-MX6-1); they are now the Cfg keys NOCTUA_EGG_DEVELOPMENT_LRF,
// NOCTUA_LARVAL_DEVELOPMENT_LRF, NOCTUA_PUPAL_DEVELOPMENT_LRF and the three
// NOCTUA_*_DEVELOPMENT_CUTOFF_C keys, declared with their provenance before
// Noctua_Base::SetParameterValues() and held by the stage classes.

// Topping & Pettersson (2025), pp. 7-8, doi:10.3897/fmj.6.165232:
// truncate the fitted response below the stage's cutoff (6 °C for eggs and
// larvae, 7 °C for pupae by default; NOCTUA_*_DEVELOPMENT_CUTOFF_C).
// These are external cutoffs, not replacements for the fitted Tmin.
double Increment(const double temperature, const ThermalPerformanceParameters& parameters,
	const double development_cutoff)
{
	if (!std::isfinite(temperature)) {
		throw std::invalid_argument("Noctua temperature must be finite");
	}
	if (temperature < development_cutoff) return 0.0;
	return ThermalPerformance(temperature, parameters);
}

double AccumulatedProgress(const double progress, const double increment)
{
	ValidateDevelopmentProgress(progress);
	ValidateDevelopmentProgress(increment);
	const double result = progress + increment;
	ValidateDevelopmentProgress(result);
	return result;
}

} // namespace

double EggDevelopmentIncrement(const double temperature)
{
	return Increment(temperature, Noctua_EggBatch::m_DevelopmentCurve, Noctua_EggBatch::m_DevelopmentCutoffC);
}

double PupalDevelopmentIncrement(const double temperature)
{
	return Increment(temperature, Noctua_Pupa::m_DevelopmentCurve, Noctua_Pupa::m_DevelopmentCutoffC);
}

// Deviation NOC-46: stage-day rule; the successor first acts the next day, the unused share of the completion day carried (SD-1, Q-MX6-3).
double SurplusDayFraction(const double before, const double after, const double increment)
{
	if (!(before < 1.0) || !(increment > 0.0) || after < 1.0) return 0.0;
	return std::clamp((after - 1.0) / increment, 0.0, 1.0);
}

double LarvalDevelopmentIncrement(const double temperature)
{
	return Increment(temperature, Noctua_Larva::m_DevelopmentCurve, Noctua_Larva::m_DevelopmentCutoffC);
}

// Deviation NOC-06: prepupal development only above 8 °C, the lowest threshold consistent with Singh 1956 Table XXIV (X50, NO-47).
double PrepupalDevelopmentIncrement(const double temperature)
{
	if (!std::isfinite(temperature)) {
		throw std::invalid_argument("Noctua prepupal temperature must be finite");
	}
	// Singh (1956), Table XXIV: dormant at 8 C (Noctua_Larva::m_PrepupalThresholdC).
	// Boundary kept as implemented when calibration closed; retain the existing total larval curve above it,
	// including its upper limit.
	return temperature <= Noctua_Larva::m_PrepupalThresholdC ? 0.0 : LarvalDevelopmentIncrement(temperature);
}

void ValidateDevelopmentProgress(const double progress)
{
	if (!std::isfinite(progress) || progress < 0.0) {
		throw std::invalid_argument("Noctua progress/increment must be finite and non-negative");
	}
}

void ValidateLarvalDevelopmentState(const LarvalDevelopmentState& state)
{
	ValidateDevelopmentProgress(state.progress);
	const int stage = static_cast<int>(state.stage);
	if (stage < 0 || stage > static_cast<int>(LarvalStage::Prepupa)) {
		throw std::invalid_argument("Invalid Noctua larval stage");
	}
}

bool AdvanceStageDevelopment(double& progress, const double daily_increment)
{
	progress = AccumulatedProgress(progress, daily_increment);
	return progress >= 1.0;
}

// Deviation NOC-06: instars take 80% of development; the prepupa develops above 8 °C (X50).
LarvalDevelopmentOutcome AdvanceLarvalDevelopment(
	LarvalDevelopmentState& state, const double daily_increment)
{
	ValidateLarvalDevelopmentState(state);
	if (state.stage == LarvalStage::Prepupa) {
		throw std::invalid_argument("Noctua prepupa cannot accumulate larval development");
	}

	// Instar boundaries at equal shares of the feeding fraction (formal model
	// p. 7: stage progression at each 1/7, here of the feeding part; X50).
	state.progress = AccumulatedProgress(state.progress, daily_increment);
	const int next_stage = static_cast<int>(state.stage) + 1;
	const double boundary = Noctua_Larva::m_FeedingDevelopmentFraction * static_cast<double>(next_stage) / 7.0;
	if (state.progress < boundary) {
		return LarvalDevelopmentOutcome::Develop;
	}
	state.stage = static_cast<LarvalStage>(next_stage);
	return state.stage == LarvalStage::Prepupa
		? LarvalDevelopmentOutcome::EnterPrepupa
		: LarvalDevelopmentOutcome::AdvanceInstar;
}

bool AdvancePrepupalDevelopment(LarvalDevelopmentState& state, const double daily_increment)
{
	ValidateLarvalDevelopmentState(state);
	if (state.stage != LarvalStage::Prepupa)
		throw std::invalid_argument("Prepupal development requires prepupal stage");
	state.progress = AccumulatedProgress(state.progress, daily_increment);
	// Pupation needs a day warm enough to develop (a positive increment), so a
	// founder placed with completed progress still waits for a warm day.
	return daily_increment > 0.0 && state.progress >= 1.0;
}

} // namespace Noctua

// ============================================================================
// Daily mortality of the immature stages (temperature, density, cold, pupal frost)
// (from NoctuaMortality, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {
namespace {
// The Eq. 8 egg and larval tuples (a, b, c) were compiled-in constants until
// MX-6 amendment A-1 (SD-1); they are the Cfg keys
// NOCTUA_EGG_THERMAL_SURVIVAL and NOCTUA_LARVAL_THERMAL_SURVIVAL (Deviations
// NOC-24 and NOC-04 at the declarations), held by Noctua_EggBatch and
// Noctua_Larva.
void Probability(double p)
{
	if (!std::isfinite(p) || p < 0.0 || p > 1.0)
		throw std::invalid_argument("Noctua daily mortality probability must be in [0,1]");
}
}

double DensityDailyMortalityProbability(double density, const DensityMortalityParameters& p)
{
	Probability(p.baseline_daily_probability);
	if (!std::isfinite(density) || density < 0.0
		|| !std::isfinite(p.density_coefficient) || p.density_coefficient < 0.0
		|| !std::isfinite(p.density_exponent) || p.density_exponent <= 0.0)
		throw std::invalid_argument("Noctua density requires finite d >= 0, alpha >= 0 and beta > 0");
	if (density == 0.0 || p.density_coefficient == 0.0 || p.baseline_daily_probability == 1.0)
		return p.baseline_daily_probability;
	// The three readings of Eq. 3 (NO-72; DensityMortalityForm in Noctua.h,
	// deviation NOC-43). They agree while alpha d^beta is small and differ in
	// crowded polygons, where only WithinDay keeps a polygon's survivors
	// rising with its density.
	switch (p.form) {
	case DensityMortalityForm::CappedProbability:
		break; // the capped probability below (the rule and default until NO-76)
	case DensityMortalityForm::Exponential: {
		// Crowding as a constant hazard alpha d^beta over the day at the
		// morning density (user Q-NO-70b): survival (1 - m0) exp(-alpha d^beta).
		const double hazard = std::exp(std::log(p.density_coefficient) + p.density_exponent * std::log(density));
		return -std::expm1(std::log1p(-p.baseline_daily_probability) - hazard);
	}
	case DensityMortalityForm::WithinDay: {
		// Crowding as an instantaneous rate with the density D falling as the
		// crowded larvae die: dD/dt = -alpha D^(1 + beta) gives after one day
		// D = d (1 + alpha beta d^beta)^(-1/beta), so the crowding survival is
		// (1 + alpha beta d^beta)^(-1/beta), and d times it rises with d
		// towards (alpha beta)^(-1/beta) (NO-72). m0 an independent factor.
		const double x = std::exp(std::log(p.density_coefficient) + std::log(p.density_exponent)
			+ p.density_exponent * std::log(density)); // alpha beta d^beta
		const double log_crowding_survival = -std::log1p(x) / p.density_exponent;
		return -std::expm1(std::log1p(-p.baseline_daily_probability) + log_crowding_survival);
	}
	default:
		throw std::invalid_argument("Noctua: unknown Eq. 3 density form");
	}
	// Compare in log space before exponentiation: huge finite density/exponents
	// saturate at one without an overflowing pow or alpha*pow intermediate.
	const double log_extra = std::log(p.density_coefficient) + p.density_exponent * std::log(density);
	if (log_extra >= std::log1p(-p.baseline_daily_probability)) return 1.0;
	return std::min(1.0, p.baseline_daily_probability + std::exp(log_extra));
}

double ThermalSurvivalFactor(double temperature, const ThermalSurvivalParameters& p)
{
	if (!std::isfinite(temperature) || !std::isfinite(p.intercept)
		|| !std::isfinite(p.linear) || !std::isfinite(p.quadratic))
		throw std::invalid_argument("Noctua thermal survival inputs must be finite");
	const double z = std::fma(std::fma(p.quadratic, temperature, p.linear), temperature, p.intercept);
	if (!std::isfinite(z)) throw std::overflow_error("Noctua thermal survival polynomial overflow");
	if (z >= 0.0) {
		const double e = std::exp(-z);
		return e / (1.0 + e);
	}
	return 1.0 / (1.0 + std::exp(z));
}

double CombineDailyMortalityWithSurvival(double mortality, double survival)
{
	Probability(mortality);
	if (!std::isfinite(survival) || survival < 0.0 || survival > 1.0)
		throw std::invalid_argument("Noctua daily survival factor must be in [0,1]");
	// Algebraically 1-(1-mortality)*survival, avoiding cancellation of a tiny
	// mortality when survival is one. Validate both inputs even at endpoints.
	return std::fma(1.0 - mortality, 1.0 - survival, mortality);
}

// Deviation NOC-08: no Eq. 8 temperature factor for arrested prepupae (X16).
// Deviation NOC-25: Eq. 3 density mortality for larvae and prepupae only, not eggs or pupae (X205); d per polygon area (N-1).
// The larva passes d = 0 for instar 7 and the prepupa (crowding on instars 1-6 only, NO-58; Noctua_Larva::DeathsToday).
double LarvalDailyMortalityProbability(LarvalStage stage, double temperature,
	double density, const DensityMortalityParameters& parameters)
{
	if (static_cast<int>(stage) < static_cast<int>(LarvalStage::First)
		|| static_cast<int>(stage) > static_cast<int>(LarvalStage::Prepupa))
		throw std::invalid_argument("Invalid Noctua mortality larval stage");
	if (!std::isfinite(temperature))
		throw std::invalid_argument("Noctua mortality temperature must be finite");
	const double background_density = DensityDailyMortalityProbability(density, parameters);
	// The prepupal exclusion (NOC-08) is explicit, not inferred from zero growth.
	if (stage == LarvalStage::Prepupa) return background_density;
	return CombineDailyMortalityWithSurvival(background_density, LarvalThermalSurvivalFactor(temperature));
}

bool MortalityOccurs(double probability, double draw)
{
	Probability(probability);
	if (!std::isfinite(draw) || draw < 0.0 || draw >= 1.0)
		throw std::invalid_argument("Noctua mortality draw must be in [0,1)");
	return DailyMortalityOccurs(probability, draw);
}

int BinomialDraw(const int trials, const double probability, const double draw)
{
	Probability(probability);
	if (trials < 0 || trials > 1000)
		throw std::invalid_argument("Noctua binomial draw needs 0 to 1000 trials");
	if (!std::isfinite(draw) || draw < 0.0 || draw >= 1.0)
		throw std::invalid_argument("Noctua mortality draw must be in [0,1)");
	if (trials == 0 || probability == 0.0) return 0;
	if (probability == 1.0) return trials;
	// Above 0.5, draw the survivors (probability 1 - p) and return the rest,
	// so that P(0) = (1 - p)^n >= 0.5^1000, well above the double range limit.
	if (probability > 0.5) return trials - BinomialDraw(trials, 1.0 - probability, draw);
	// Inversion: the smallest k with P(X <= k) > draw. P(k+1) = P(k) (n-k)/(k+1) p/(1-p).
	const double odds = probability / (1.0 - probability);
	double term = std::exp(trials * std::log1p(-probability)); // P(X = 0)
	double cumulative = term;
	int k = 0;
	while (cumulative <= draw && k < trials) {
		term *= odds * (trials - k) / (k + 1.0);
		++k;
		cumulative += term;
	}
	return k; // rounding can leave the sum just below 1: k stops at trials
}

double EggThermalSurvivalFactor(double temperature)
{
	return ThermalSurvivalFactor(temperature, Noctua_EggBatch::m_ThermalSurvival);
}

// Deviation NOC-05: fixed cold-period mortality replaces Eq. 8 at or below 10 °C (X45, X46).
double LarvalColdPeriodMortalityProbability(LarvalStage stage, double temperature,
	double density, const DensityMortalityParameters& parameters,
	const LarvalColdMortalityParameters& cold)
{
	// Like LarvalDailyMortalityProbability, but with the X45/X46 cold rule.
	if (!std::isfinite(cold.upper_temperature) || !std::isfinite(temperature))
		throw std::invalid_argument("Noctua cold-period temperatures must be finite");
	Probability(cold.daily_probability);
	if (stage < LarvalStage::First || stage > LarvalStage::Prepupa)
		throw std::invalid_argument("Invalid Noctua cold-period larval stage");
	const double background_density = DensityDailyMortalityProbability(density, parameters);
	if (stage == LarvalStage::Prepupa) return background_density;
	// Cold period (X45/X46): the fixed cold-day probability replaces the Eq. 8
	// thermal factor at or below the upper temperature; it is not added to it.
	if (temperature <= cold.upper_temperature)
		return CombineDailyMortalityWithSurvival(background_density, 1.0-cold.daily_probability);
	return CombineDailyMortalityWithSurvival(background_density, LarvalThermalSurvivalFactor(temperature));
}

double EggDailyMortalityProbability(double temperature, const EggMortalityParameters& parameters)
{
	Probability(parameters.background_daily_probability);
	return CombineDailyMortalityWithSurvival(parameters.background_daily_probability,
		EggThermalSurvivalFactor(temperature));
}

// Deviation NOC-09: pupal temperature bands instead of an Eq. 8 curve (X19).
double PupalDailyMortalityProbability(double temperature, const PupalMortalityParameters& p)
{
	if (!std::isfinite(temperature))
		throw std::invalid_argument("Noctua pupal mortality requires finite daily mean air temperature");
	Probability(p.above_zero);
	Probability(p.minus_five_to_zero);
	Probability(p.minus_ten_to_minus_five);
	Probability(p.at_or_below_minus_ten);
	if (p.above_zero > p.minus_five_to_zero
		|| p.minus_five_to_zero > p.minus_ten_to_minus_five
		|| p.minus_ten_to_minus_five > p.at_or_below_minus_ten)
		throw std::invalid_argument("Noctua pupal mortality must not decrease in colder bands");
	// Band edges (°C; 0, -5 and -10 by default): the X19 bands, named in the
	// NOCTUA_PUPAL_MORTALITY_* keys; NOCTUA_PUPAL_MORTALITY_BAND_EDGES_C
	// (compiled in until MX-6 amendment A-1, SD-1).
	const auto& edge = Noctua_Pupa::m_MortalityBandEdgesC;
	if (temperature > edge[0]) return p.above_zero;
	if (temperature > edge[1]) return p.minus_five_to_zero;
	if (temperature > edge[2]) return p.minus_ten_to_minus_five;
	return p.at_or_below_minus_ten;
}

double LarvalThermalSurvivalFactor(double temperature)
{
	return ThermalSurvivalFactor(temperature, Noctua_Larva::m_ThermalSurvival);
}
} // namespace Noctua

// ============================================================================
// Mortality at the onset of winter
// (from NoctuaWinterMortality, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {

WinterImmatureStage WinterStageForLarva(LarvalStage stage)
{
	if (stage < LarvalStage::First || stage > LarvalStage::Prepupa)
		throw std::invalid_argument("Noctua winter rule received an invalid larval stage");
	return stage == LarvalStage::Prepupa ? WinterImmatureStage::ArrestedPrepupa
		: WinterImmatureStage::DevelopingLarva;
}

// Deviation NOC-01: only eggs die at the onset of winter (X18, X19, X45).
bool WinterOnsetMortalityOccurs(WinterImmatureStage stage, int day_in_year)
{
	if (day_in_year < 0 || day_in_year >= 365)
		throw std::invalid_argument("Noctua winter rule requires a valid ALMaSS day in year");
	if (stage < WinterImmatureStage::Egg || stage > WinterImmatureStage::Pupa)
		throw std::invalid_argument("Noctua winter rule received an invalid immature stage");
	// Onset of winter: 1 December (formal model p. 21), day 334 by default
	// (NOCTUA_WINTER_ONSET_DAY; compiled in until MX-6 amendment A-1, SD-1).
	// January 1 is day 0; ALMaSS has no leap day.
	return day_in_year == Noctua_Base::m_WinterOnsetDay
		&& stage == WinterImmatureStage::Egg;
}

} // namespace Noctua

// ============================================================================
// Soil-moisture survival of larvae, prepupae and pupae
// (from NoctuaMoisture, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {
MoistureSurvivalParameters PrepupalMoistureParameters(const ImmatureMoistureParameters& p)
{
	return {p.developing_larvae.wet_edge_mpa, p.developing_larvae.dry_edge_mpa,
		p.prepupae.wet_hazard_per_day, p.prepupae.dry_hazard_per_day};
}

void ValidateImmatureMoistureParameters(const ImmatureMoistureParameters& p)
{
	MoistureDailySurvivalFactor(std::nullopt, p.developing_larvae);
	MoistureDailySurvivalFactor(std::nullopt, PrepupalMoistureParameters(p));
	MoistureDailySurvivalFactor(std::nullopt, p.pupae);
}

// Deviation NOC-11: Eq. 9 replaced by a soil-suction (MPa) response (X23, X26).
std::optional<double> MoistureDailySurvivalFactor(
	std::optional<double> suction, const MoistureSurvivalParameters& p)
{
	if (!std::isfinite(p.wet_edge_mpa) || !std::isfinite(p.dry_edge_mpa)
		|| p.wet_edge_mpa <= 0.0 || p.dry_edge_mpa < p.wet_edge_mpa
		|| !std::isfinite(p.wet_hazard_per_day) || p.wet_hazard_per_day < 0.0
		|| !std::isfinite(p.dry_hazard_per_day) || p.dry_hazard_per_day < 0.0)
		throw std::invalid_argument("Noctua moisture requires ordered positive MPa edges and finite non-negative hazards");
	if (!suction) return std::nullopt;
	if (!std::isfinite(*suction) || *suction < 0.0)
		throw std::invalid_argument("Noctua moisture requires finite non-negative suction in MPa");

	// Between the wet and dry edges the soil is suitable: no extra hazard,
	// survival 1. Outside, hazard rises with the squared distance from the
	// edge (provisional X23 form, see Noctua.h).
	double scaled_distance = 0.0;
	if (*suction < p.wet_edge_mpa) {
		scaled_distance = std::sqrt(p.wet_hazard_per_day) * (1.0 - *suction / p.wet_edge_mpa);
	}
	else if (*suction > p.dry_edge_mpa) {
		// Difference of logs avoids overflow in a ratio of finite positive inputs.
		const double distance = std::log(*suction) - std::log(p.dry_edge_mpa);
		scaled_distance = std::sqrt(p.dry_hazard_per_day) * distance;
	}
	// A huge finite hazard may overflow this positive square to +infinity;
	// exp(-infinity) correctly gives zero survival, never NaN or a negative value.
	return std::exp(-(scaled_distance * scaled_distance));
}
} // namespace Noctua

// ============================================================================
// Mortality from soil cultivation
// (from NoctuaCultivation, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {

CultivationTreatment ClassifyCultivationTreatment(FarmToDo treatment)
{
	if (treatment < start || treatment >= last_treatment)
		throw std::invalid_argument("Noctua cultivation received an undeclared treatment");
	// The operations that turn the soil over its whole area (ploughing,
	// heavy and pre-sowing cultivation, harrowing) count as "soil cultivation"
	// (formal model p. 21; user decision X17, noctua_cultivation_mortality.md):
	// the list NOCTUA_CULTIVATION_OPERATIONS (16 operations by default;
	// compiled in until MX-6 amendment A-1, SD-1).
	if (Noctua_Base::m_CultivationOperations[static_cast<std::size_t>(treatment)])
		return CultivationTreatment::QualifyingCultivation;
	if (treatment == sleep_all_day) return CultivationTreatment::NoOperation;
	return CultivationTreatment::Unresolved;
}

} // namespace Noctua

namespace Noctua::Reference {
bool IsHostElement(const TTypesOfLandscapeElement element)
{
	const auto& host = Noctua_Base::m_HostElementTypes;
	if (host.empty())
		throw std::logic_error("Noctua host habitat read before Noctua_Base::SetParameterValues()");
	const auto code = static_cast<std::size_t>(element);
	return code < host.size() && host[code];
}
} // namespace Noctua::Reference

// ============================================================================
// Sex of the emerging adult
// (from NoctuaAdultSex, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {
void ValidateFemaleProbability(double probability)
{
	if (!std::isfinite(probability) || probability < 0.0 || probability > 1.0)
		throw std::invalid_argument("Noctua female probability must be finite in [0,1]");
}
AdultSex AssignAdultSex(double probability, double draw)
{
	ValidateFemaleProbability(probability);
	if (!std::isfinite(draw) || draw < 0.0 || draw >= 1.0)
		throw std::invalid_argument("Noctua sex draw must be finite in [0,1)");
	// Female if the draw falls below the female probability (X34).
	return draw < probability ? AdultSex::Female : AdultSex::Male;
}
}

// ============================================================================
// Day length read by the adult
// (from NoctuaAdultEnvironment, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {
double AdultDaylengthHoursFromMinutes(int minutes)
{
	if (minutes < 0 || minutes > 1440)
		throw std::invalid_argument("Noctua daylight minutes must be in [0,1440]");
	return minutes / 60.0;
}

double ReadAdultDaylengthHours(Landscape& landscape)
{
	if (!g_date || g_date->DayInYear() < 0 || g_date->DayInYear() >= 365)
		throw std::invalid_argument("Noctua adult daylight requires an initialised calendar");
	return AdultDaylengthHoursFromMinutes(landscape.SupplyDaylength());
}
}

// ============================================================================
// Lifetime egg budget and egg-batch plan of the female
// (from NoctuaAdultEggBudget, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {
namespace {
// Egg-budget limits, all from the formal model (p. 14, after Singh 1956 and
// Madge 1962; noctua_adult_egg_budget.md, X30). Compiled-in constants until
// MX-6 amendment A-1 (SD-1); now the NOCTUA_LIFETIME_EGGS_*, NOCTUA_BATCH_*
// and NOCTUA_SINGLE_BATCH_BELOW_EGGS keys, held by Noctua_Female.

void ValidateTotal(int eggs)
{
	if (eggs < Noctua_Female::m_LifetimeEggsMinimum || eggs > Noctua_Female::m_LifetimeEggsMaximum)
		throw std::invalid_argument("Noctua lifetime eggs outside NOCTUA_LIFETIME_EGGS_MIN..MAX");
}
void ValidateCount(int eggs, int count)
{
	ValidateTotal(eggs);
	if (eggs < Noctua_Female::m_SingleBatchBelowEggs) {
		if (count == 1) return;
	} else if (count >= Noctua_Female::m_BatchesMinimum && count <= Noctua_Female::m_BatchesMaximum
		&& eggs >= count * Noctua_Female::m_BatchEggsMinimum
		&& eggs <= count * Noctua_Female::m_BatchEggsMaximum) return;
	throw std::invalid_argument("Noctua batch count is infeasible for this lifetime allocation");
}

/// ways[k][t]: the number of ordered k-batch compositions of t eggs, each
/// batch within the batch limits. Built by RebuildEggBatchPlanCounts() from
/// the egg-budget keys (Noctua_Female::SetParameterValues(), before any
/// animal exists); read-only afterwards. A derived table, not a parameter.
std::vector<std::vector<std::uint64_t>> PlanCounts;

/// The batch-plan table; throws if it has not been built yet.
const std::vector<std::vector<std::uint64_t>>& Counts()
{
	if (PlanCounts.empty())
		throw std::logic_error("Noctua egg-batch plan table used before Noctua_Female::SetParameterValues()");
	return PlanCounts;
}
}

void RebuildEggBatchPlanCounts()
{
	// ways[k][t] counts ordered k-batch compositions of t. A sliding sum
	// implements ways[k][t] = sum(ways[k-1][t-b], b = batch min..batch max).
	// The default limits (75-850 eggs a batch, at most 5 batches, at most
	// 1,680 eggs) give fewer than C(1684,4) < 2^53 plans, well inside uint64;
	// other limits are checked for overflow here.
	const int min_batch = Noctua_Female::m_BatchEggsMinimum;
	const int max_batch = Noctua_Female::m_BatchEggsMaximum;
	const int max_total = Noctua_Female::m_LifetimeEggsMaximum;
	const int max_batches = Noctua_Female::m_BatchesMaximum;
	std::vector<std::vector<std::uint64_t>> ways(static_cast<std::size_t>(max_batches) + 1,
		std::vector<std::uint64_t>(static_cast<std::size_t>(max_total) + 1, 0));
	ways[0][0] = 1;
	for (int k = 1; k <= max_batches; ++k) {
		std::uint64_t window = 0;
		for (int total = 0; total <= max_total; ++total) {
			if (total >= min_batch) {
				const std::uint64_t add = ways[k - 1][total - min_batch];
				if (add > std::numeric_limits<std::uint64_t>::max() - window)
					throw std::invalid_argument("Noctua egg-budget limits give too many batch plans");
				window += add;
			}
			if (total > max_batch) window -= ways[k - 1][total - max_batch - 1];
			ways[k][total] = window;
		}
	}
	PlanCounts = std::move(ways);
}

LifetimeEggDistribution FormalLifetimeEggDistribution()
{
	// Beta shapes a = 15.55 and b = 4.449 by default (formal model p. 14,
	// Fig. 3; NOCTUA_LIFETIME_EGGS_BETA).
	return {Noctua_Female::m_LifetimeEggsMinimum, Noctua_Female::m_LifetimeEggsMaximum,
		Noctua_Female::m_LifetimeEggsBetaShapes[0], Noctua_Female::m_LifetimeEggsBetaShapes[1]};
}

int LifetimeEggsFromBetaFraction(double fraction)
{
	if (!std::isfinite(fraction) || fraction < 0.0 || fraction > 1.0)
		throw std::invalid_argument("Noctua beta fraction must be finite in [0,1]");
	const int minimum = Noctua_Female::m_LifetimeEggsMinimum;
	const int maximum = Noctua_Female::m_LifetimeEggsMaximum;
	return static_cast<int>(std::floor(minimum + (maximum - minimum) * fraction + 0.5));
}

std::vector<int> FeasibleEggBatchCounts(int total)
{
	ValidateTotal(total);
	if (total < Noctua_Female::m_SingleBatchBelowEggs) return {1};
	std::vector<int> counts;
	for (int count = Noctua_Female::m_BatchesMinimum; count <= Noctua_Female::m_BatchesMaximum; ++count)
		if (total >= count * Noctua_Female::m_BatchEggsMinimum
			&& total <= count * Noctua_Female::m_BatchEggsMaximum) counts.push_back(count);
	return counts;
}

std::uint64_t EggBatchPlanCount(int total, int count)
{
	ValidateCount(total, count);
	return Counts()[count][total];
}

std::vector<int> EggBatchPlanFromRank(int total, int count, std::uint64_t rank)
{
	if (rank >= EggBatchPlanCount(total, count))
		throw std::invalid_argument("Noctua batch partition rank is out of range");
	std::vector<int> batches;
	batches.reserve(count);
	for (int remaining = count; remaining > 0; --remaining) {
		for (int size = Noctua_Female::m_BatchEggsMinimum;
			size <= std::min(Noctua_Female::m_BatchEggsMaximum, total); ++size) {
			const auto suffixes = Counts()[remaining - 1][total - size];
			if (rank < suffixes) {
				batches.push_back(size);
				total -= size;
				break;
			}
			rank -= suffixes;
		}
	}
	return batches;
}

AdultEggBudget::AdultEggBudget(int total, const std::vector<int>& batches)
	: m_LifetimeEggs(total), m_Batches(batches)
{
	ValidateTotal(total);
	if (batches.size() > static_cast<std::size_t>(Noctua_Female::m_BatchesMaximum))
		throw std::invalid_argument("Noctua batch plan is too long");
	ValidateCount(total, static_cast<int>(batches.size()));
	int sum = 0;
	for (int size : batches) {
		if (size < Noctua_Female::m_BatchEggsMinimum || size > Noctua_Female::m_BatchEggsMaximum)
			throw std::invalid_argument("Noctua batch eggs outside NOCTUA_BATCH_EGGS_MIN..MAX");
		sum += size; // A few validated terms of at most 1,000 eggs, so no integer overflow.
	}
	if (sum != total) throw std::invalid_argument("Noctua batch plan must conserve lifetime eggs");
}

int AdultEggBudget::NextBatchEggs() const
{
	return m_Closed ? 0 : m_Batches[m_Next];
}

int AdultEggBudget::CommitBatch(std::size_t index)
{
	if (m_Closed) throw std::logic_error("Noctua egg allocation is closed");
	if (index != m_Next) throw std::invalid_argument("Noctua batch commit must identify the next batch");
	const int eggs = m_Batches[m_Next];
	m_Committed += eggs;
	++m_Next;
	if (m_Next == m_Batches.size()) m_Closed = true;
	return eggs;
}

} // namespace Noctua

// ============================================================================
// Adult maturation, lifespan and daily survival
// (from NoctuaAdultTiming, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {
namespace {
void ValidateDayLength(double hours)
{
	if (!std::isfinite(hours) || hours < 0.0 || hours > 24.0)
		throw std::invalid_argument("Noctua adult photoperiod must be finite hours in [0,24]");
}
}

AdultTiming::AdultTiming(const AdultTimingParameters& parameters) : m_Parameters(parameters)
{
	ValidateDayLength(parameters.photoperiod_release_fall_hours);
	if (parameters.reproductive_active_days <= 0)
		throw std::invalid_argument("Noctua adult active-day lifespan must be positive");
}

// Deviation NOC-13: short-day latch released by a fall of N(1.5, 0.5) h, clamped 1.0-2.0 h, from the year's longest day (Q-NO-33c, NO-34; was 15 h, X133).
// Deviation NOC-40: closed population and this one day-length cue end every female's summer rest; the western early-August peak is a documented limitation (Q-NO-57a, NO-57); cause (NO-63, NO-65; Q-NO-63d, Q-NO-65a/b): NL/DE females rest from emergence, which the NL/DE records contradict; regions differ in the size of the early flight, not its date; late, bunched emergence open (NO-66).
bool AdultTiming::PhotoperiodPermits(double fall_hours) const
{
	ValidateDayLength(fall_hours);
	// Laying is permitted once the days have shortened from the year's longest
	// day by her release fall (late summer), and stays permitted. The formal
	// model (p. 12, Novák & Spitzer 1971; X133 decision 7) gives a fixed
	// critical day length of about 15 h; user decision Q-NO-33c (L-123)
	// replaced it by this fall, which equals 15 h at 50°N (the Czech origin of
	// the 15 h) and gives 16.4 h at 57°N and 14.4 h at 47.5°N. It cannot be
	// told apart from a latitudinal cline in the critical day length with the
	// data at hand (noctua_log.md NO-33).
	return m_State.photoperiod_permitted || fall_hours >= m_Parameters.photoperiod_release_fall_hours;
}

AdultTimingOutcome AdultTiming::AdvanceDay(const AdultTimingDay& day)
{
	if (m_State.death != AdultTimingDeath::None)
		throw std::logic_error("Cannot process a dead Noctua adult clock");
	if (day.day_index != m_State.calendar_days_processed)
		throw std::invalid_argument("Noctua adult days must be consecutive, starting at zero");
	const bool permitted = PhotoperiodPermits(day.day_length_fall_hours);
	// Reuse the validated species mortality boundary; no random generation here.
	const bool dies = MortalityOccurs(day.background_daily_probability, day.mortality_draw);
	if (m_State.calendar_days_processed == std::numeric_limits<int>::max())
		throw std::overflow_error("Noctua adult calendar-day counter overflow");

	AdultTimingOutcome outcome;
	++m_State.calendar_days_processed; // Includes a day ending in death.
	if (dies) {
		m_State.death = outcome.death = AdultTimingDeath::Background;
		return outcome;
	}
	// Lifespan used up on an earlier day: she dies at today's assessment.
	if (m_State.reproductive_active_days_used == m_Parameters.reproductive_active_days) {
		m_State.death = outcome.death = AdultTimingDeath::ActiveLifespan;
		return outcome;
	}
	if (permitted && !m_State.photoperiod_permitted) {
		m_State.photoperiod_permitted = outcome.permission_granted_today = true;
	}
	if (m_State.photoperiod_permitted && day.maturation_complete && !m_State.mature) {
		m_State.mature = outcome.matured_today = true;
	}
	if (m_State.mature && day.activity_allowed) {
		++m_State.reproductive_active_days_used;
		outcome.reproductive_activity_allowed = true;
	}
	return outcome;
}

} // namespace Noctua

// ============================================================================
// Egg-laying schedule of the female
// (from NoctuaAdultSchedule, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {

std::vector<int> LayingBatchOffsets(int count, int window)
{
	if ((count != 1 && (count < 3 || count > 5)) || window < count)
		throw std::invalid_argument("Noctua laying window must cover a feasible batch count");
	if (count == 1) return {0};
	// Batches spread evenly over the window: batch i at i(W-1)/(K-1) days
	// after the first, rounded half up (X12; equal spacing is an assumption).
	std::vector<int> offsets;
	for (int i = 0; i < count; ++i) {
		const std::int64_t numerator = static_cast<std::int64_t>(i) * (window - 1);
		const int denominator = count - 1;
		offsets.push_back(static_cast<int>((2 * numerator + denominator) / (2 * denominator)));
	}
	return offsets;
}

AdultSchedule::AdultSchedule(const AdultTimingParameters& timing,
	const AdultScheduleParameters& schedule, int total, const std::vector<int>& batches)
	: m_Timing(timing), m_Eggs(total, batches), m_Parameters(schedule),
	  m_Offsets(LayingBatchOffsets(static_cast<int>(batches.size()), schedule.laying_window_days))
{
	if (schedule.maturation_delay_days <= 0)
		throw std::invalid_argument("Noctua maturation requires positive elapsed calendar days");
}

// Deviation NOC-14: 7-day maturation and 10-day laying window (X31).
AdultScheduleOutcome AdultSchedule::AdvanceDay(const AdultScheduleDay& day)
{
	if (m_Pending) throw std::logic_error("Resolve the Noctua laying request before advancing day");
	const bool mature = m_PermissionDay
		&& static_cast<std::int64_t>(day.day_index) - *m_PermissionDay >= m_Parameters.maturation_delay_days;
	AdultScheduleOutcome result;
	// Clock validates before mutation and assesses death before maturation/activity.
	result.timing = m_Timing.AdvanceDay({day.day_index, day.day_length_fall_hours, mature,
		day.activity_allowed, day.background_daily_probability, day.mortality_draw});
	if (result.timing.death != AdultTimingDeath::None) {
		CloseReproduction();
		return result;
	}
	if (result.timing.permission_granted_today) m_PermissionDay = day.day_index;
	if (m_Eggs.Closed() || !m_Timing.State().mature) return result;
	result.batch_due = !m_FirstLayingDay
		|| static_cast<std::int64_t>(day.day_index) - *m_FirstLayingDay >= m_Offsets[m_Eggs.NextBatchIndex()];
	if (result.batch_due && result.timing.reproductive_activity_allowed) {
		m_Pending = ScheduledEggBatch{day.day_index, m_Eggs.NextBatchIndex(), m_Eggs.NextBatchEggs()};
		result.request = m_Pending;
	}
	return result;
}

int AdultSchedule::ResolveBatch(int day, std::size_t index, bool laid)
{
	if (!m_Pending) throw std::logic_error("No Noctua laying request to resolve");
	if (day != m_Pending->day_index || index != m_Pending->batch_index)
		throw std::invalid_argument("Noctua laying confirmation does not match its request");
	int eggs = 0;
	if (laid) {
		eggs = m_Eggs.CommitBatch(index);
		if (!m_FirstLayingDay) m_FirstLayingDay = day;
	}
	m_Pending.reset();
	return eggs;
}

void AdultSchedule::CloseReproduction()
{
	m_Eggs.Close();
	m_Pending.reset();
}

} // namespace Noctua

// ============================================================================
// Immature stages: Noctua_Base, egg, larva, pupa
// (from NoctuaAnimal, folded in charter refactor N2, X196)
// ============================================================================

// --- Immature parameters held by the animal classes (charter rule 7; X170; N3, X197) ---
// Defaults (D10 as clarified by the user, X204): every value has a default.
// A value with no published source carries the flag "[Unsupported by
// literature]" and its default is the value of the current parameter set
// (the ordinary scenario, Noctua/tests/noctua_ordinary.cfg); after
// calibration the defaults are set to the calibrated values. Search for the
// flag to list every such value. N7 (X202) had removed these defaults.

// --- Immature mortality (formal model Eq. 3 and 8, pp. 17-21; X15-X21, X45-X46) ---
/// Egg background daily mortality, besides the Eq. 8 thermal survival (X21).
/// [Unsupported by literature] 0.005 (user decision X168); not calibrated,
/// kept as implemented when calibration closed.
CfgFloat cfg_NoctuaEggBackgroundMortality(
	"NOCTUA_EGG_BACKGROUND_MORTALITY", CFG_CUSTOM, 0.005, 0.0, 1.0);
/// m0 of Eq. 3: density-independent larval daily mortality.
/// [Unsupported by literature] Value 0.001 (N-8, NO-14: lowered from
/// 0.005 of X168 towards high overwinter survival of late larvae: Madge 1962
/// p. 265, alive after ~5 months at 0.8-5 C; Sherlock 1983, 68% of field
/// larvae emerged; mortality concentrated in young larvae, Bowden et al. 1983,
/// Esbjerg & Sigsgaard 2019). Since NO-64 it applies to the surface instars 1-6
/// only; instar 7 and the prepupa take NOCTUA_SOIL_STAGE_BASELINE_MORTALITY.
/// Calibrated (NO-95 record; noctua_calibration_midox.md section 3): fitted with N8 and the overwinter survival of late larvae (N-8);
/// confirmed by NO-86 and NO-95. Still [Unsupported by literature] as a value.
CfgFloat cfg_NoctuaLarvalBaselineMortality(
	"NOCTUA_LARVAL_BASELINE_MORTALITY", CFG_CUSTOM, 0.001, 0.0, 1.0);
/// m0 of Eq. 3 for the two soil stages, instar 7 and the prepupa: their
/// daily probability of dying of background causes (disease, predation in
/// the soil and all else not named elsewhere), besides the cold-period rule,
/// soil moisture, cultivation and the parasitism stand-in. Daily
/// probability, 0-1. Default 0.00015 since NO-85 (user decision Q-NO-80b,
/// 1 December 2026; NO-80 N8 refit); 0.0003 from NO-64 (user decision
/// Q-NO-63a, L-180).
/// [Unsupported by literature] A background rate in the soil cannot be
/// measured, so this is a fitting value. Provenance: the NO-63 screen
/// (noctua_log.md NO-63 section 1) found the larval m0 (0.001) to be the
/// largest single loss between instar 7 and the adult (17 % of instar-7
/// entrants over about 184 soil days per larva) and 0.0003 the smallest of
/// the values screened (0.001, 0.0003, 0) that brings survival from instar 7
/// to the adult (pattern N8) into 0.6-0.7 on every Danish window
/// (0.60-0.64). The N8 band itself is from larvae reared at 20 °C, with no
/// soil winter (Sherlock 1983, doi:10.1111/j.1744-7348.1983.tb02664.x).
/// Madge (1962, p. 265) found late larvae alive after about five months at
/// 0.8-5 °C, which agrees with a low rate. Crowding does not act on these
/// stages (NOC-25, NO-58), so with the surface m0 this completes Eq. 3.
/// NO-80 refit: with N8 scored on run years 5-10 (as every pattern but D3),
/// 0.0003 left N8 below 0.6 on two Danish full maps (DK_ID143 0.584,
/// DK_ID265 0.597, NO-76 runs); a replay of the NO-76 runs (soil residence
/// about 187 days, survival x ((1 - x) / (1 - 0.0003))^187) and a full-map
/// screen of 0.00015 and 0.0001 on DK_ID143, DK_ID265, DK_ID548 and
/// DK_ID605 put N8 into 0.6-0.7 on all four at either value (medians
/// 0.613-0.683 at 0.00015); 0.00015 is the smaller step and was chosen by
/// the user (Q-NO-80b). The top of the band is the risk (DK_ID548 0.683).
/// Still a fitting value [Unsupported by literature].
/// Calibrated (NO-95 record; noctua_calibration_midox.md section 3): fitted to N8 (0.657-0.690 on the 19 Danish landscapes);
/// confirmed by NO-86 and NO-95. Still [Unsupported by literature] as a value.
// Deviation NOC-25: instar 7 and the prepupa take their own m0 (0.00015 since NO-85), without crowding (NO-58, NO-64, NO-80).
CfgFloat cfg_NoctuaSoilStageBaselineMortality(
	"NOCTUA_SOIL_STAGE_BASELINE_MORTALITY", CFG_CUSTOM, 0.00015, 0.0, 1.0);
/// alpha of Eq. 3: the strength of crowding mortality, per day per
/// (larvae per 100 m² of their polygon)^beta (density per polygon since
/// N-1, NO-7). [Unsupported by literature] Crowding alone (Ohira 1978) gives
/// 1.9e-9, negligible at field densities, so alpha here stands for all
/// density-dependent losses of the larvae (disease, parasitoids,
/// cannibalism; formal model pp. 16-17). Provisional 0.0001 (N-10, NO-16):
/// with beta 1.5, moisture on, Madge development (N-9) and m0 and the
/// cold-period rate 0.001 (N-8), 1 January larvae are 0.10-0.13 per m2 of
/// host habitat (larval D1 0.1-1) and the adult peak 29-51/ha (D1 100-1000,
/// within 10x) on the 2 x 2 km windows (health label NO-16-w-a1e-4; 58-100/ha
/// at the NO-34 defaults). Full 10 x 10 km landscapes run at this value since
/// egg batches, larval cohorts and the shared patch index (NO-20 to NO-22:
/// DK_ID300 10 years in about 3 h, 6.9 GB); 0.001 was used on full maps
/// before that (2-4 adults/ha, NO-9). Until NO-16:
/// 0.001; until N-1: 0.0001 per 10 m cell (X168). Since NO-58 the crowding
/// term acts on the surface instars 1-6 only (instar 7 and the prepupa take
/// m0 alone; user decision Q-NO-46c; NOC-25). With that rule 0.0001 let more
/// larvae through the winter and the outbreak pattern M2 failed (6-13 % of
/// host area above 10 larvae per m2 against < 5 %, 6 Danish windows); 0.000175
/// (screened 0.00015, 0.000175, 0.0002; NO-58) keeps M2 at 2.7-4.0 %, 1 January
/// larvae 0.10-0.11 per m2 of host habitat (D1 0.1-1), adults 74-127/ha
/// (D1 100-1000, 4 of 6 windows in range against 0 of 6 before) and the
/// flight period unchanged. Since NO-76 (decided: user Q-NO-72b, 23 November
/// 2026) the default is 0.000194, refitted for the within-day form of Eq. 3
/// that became the default with it (NOCTUA_LARVAL_DENSITY_FORM 2): the
/// within-day form kills fewer larvae in crowded polygons than the capped
/// probability at the same alpha, so alpha was raised to keep 1 January
/// larvae at about 0.11 per m2 of host habitat (D1; NO-72 arm W1, 6 Danish
/// windows). Since NO-85 (decided: user Q-NO-84a, 30 November 2026) the
/// default is 1.28e-3, refitted with size-asymmetric crowding, which became
/// the default with it (NOCTUA_LARVAL_CROWDING_SIZE_ASYMMETRIC; NOC-45): a
/// surface larva is then crowded only by the larvae at least as far
/// developed as itself, so a smaller d acts on most larvae and alpha must
/// rise to hold 1 January larvae. Replay of 72 run-years (NO-83 section 2)
/// gave 1.589e-3; two window runs at that value gave larval D1 0.091-0.099
/// per m2, so alpha was lowered by the compensation rule
/// N ~ alpha^(-1/beta): 1.589e-3 x (0.095/0.11)^1.5 = 1.28e-3 (NO-83; with
/// the NO-84 K02 wet limit, D1 0.097-0.125 per m2 on the Danish windows,
/// seeds 42-44). Still a fitting value [Unsupported by literature]; the
/// full-map check is in NO-85. Until NO-85: 0.000194 (NO-76); until NO-76:
/// 0.000175 (NO-58).
/// Calibrated (NO-95 record; noctua_calibration_midox.md section 3): fitted to the 1 January larval density (D1, 0.101-0.155 per m2 on the 19 Danish landscapes);
/// confirmed by NO-86 and NO-95. Still [Unsupported by literature] as a value.
CfgFloat cfg_NoctuaLarvalDensityAlpha(
	"NOCTUA_LARVAL_DENSITY_ALPHA", CFG_CUSTOM, 1.28e-3, 0.0, 1000.0);
/// beta of Eq. 3 (> 0; dimensionless): how steeply crowding mortality rises
/// with density. 1.5 is the project's own fit to the survival of Agrotis
/// ipsilon larvae reared at 1-30 per dish (Ohira 1978, Table 2, 25 °C):
/// excess daily mortality against larvae per 100 m², log-log fit over
/// 28,300-95,500 per 100 m², beta 1.50 (user decision N-3, 23 October 2026;
/// noctua_log.md NO-5). Ohira gives no equation or exponent; the value is
/// ours, not his. A congener in the laboratory, so a shape, not a field
/// value. Until N-3: 1 (X168).
CfgFloat cfg_NoctuaLarvalDensityBeta(
	"NOCTUA_LARVAL_DENSITY_BETA", CFG_CUSTOM, 1.5, 0.0, 100.0);
/// Form of Eq. 3 in one day (NO-72, user Q-NO-70b, L-188): how the rate
/// m(d) = m0 + alpha d^beta of the formal model (p. 17, which calls it a
/// "mortality rate" and does not say more) becomes the day's death
/// probability of a surface larva (Noctua::DensityMortalityForm, Noctua.h):
/// 0 = a daily probability capped at 1 (the rule until NO-76);
/// 1 = daily survival (1 - m0) exp(-alpha d^beta), the crowding term as a
/// hazard over the day at the morning density; 2 = daily survival
/// (1 - m0) (1 + alpha beta d^beta)^(-1/beta), the crowding term as an
/// instantaneous rate while the density falls through the day (the default
/// since NO-76). The forms agree while alpha d^beta is small (about 1.7
/// larvae per m2 and below at alpha 1.75e-4) and differ in crowded polygons:
/// with 0 a polygon's survivors fall once alpha d^beta passes 0.4 and are
/// none once it passes 1 (over-compensation), with 1 they fall once
/// alpha beta d^beta passes 1 (a Ricker curve), with 2 they never fall.
/// Default 2, decided by the user (Q-NO-72b, 23 November 2026; NO-76): the
/// only reading in which more larvae never leave fewer survivors; alpha was
/// refitted with it (0.000194; 1.28e-3 since NO-85, refitted again with
/// size-asymmetric crowding). No source chooses between the readings
/// [Unsupported by literature]; 0 reproduces the runs before NO-76 (with
/// NOCTUA_LARVAL_DENSITY_ALPHA 0.000175).
// Deviation NOC-43: the daily form of Eq. 3 is not given by the formal model; default the within-day form (NO-72, NO-76).
CfgInt cfg_NoctuaLarvalDensityForm(
	"NOCTUA_LARVAL_DENSITY_FORM", CFG_CUSTOM, 2, 0, 2);
/// Size-asymmetric Eq. 3 crowding (NO-83; user Q-NO-82b, 30 November 2026,
/// "Implement and screen"), a behaviour switch agreed by the user (charter
/// rule 8). **On by default since NO-85** (decided: user Q-NO-84a,
/// 30 November 2026, arm K02 of NO-84, with alpha 1.28e-3 and the moist-soil
/// wet limit of the surface larvae). false (the rule until NO-85, kept as an
/// option): the density d in a surface larva's crowding term counts every
/// larva and prepupa in its polygon (NOC-25). true: d counts only the surface larvae
/// (instars 1-6) of its polygon whose development progress is at least its
/// own (its own cohort and every larva hatched earlier or grown faster), per
/// 100 m² of the polygon, from the same start-of-day census. Younger,
/// smaller larvae no longer crowd older ones; instar 7 and the prepupa,
/// which lie singly in the soil and take no crowding themselves (NOC-25),
/// no longer crowd the surface larvae either.
/// Why (noctua_log.md NO-82): hatching in a polygon lasts about four weeks,
/// and with every larva crowded by the whole census the later hatchlings
/// kill the earlier, larger larvae; the more hatchlings, the younger the
/// survivors, the longer they stay at the surface and the more they die of
/// winter crowding and of any surface loss, so the surface stage
/// over-compensates (slope of log survivors per hatchling on log hatchlings
/// -1.1 to -1.2; -0.9 in the replay with this rule).
/// Biology and sources (noctua_no82_crowding_sources.md): Eq. 3 stands for
/// disease and cannibalism among larvae (formal model p. 17), which says
/// nothing about age. In other noctuids larger larvae harm smaller ones and
/// no source has young larvae lowering the survival of older ones: Agrotis
/// ipsilon (Ohira 1978; Murai 1974; Mansour & Dimetry 1972), Spodoptera
/// frugiperda (Chapman et al. 1999, Ecol. Entomol. 24: 268-275 and Behav.
/// Ecol. 10: 298-303), Helicoverpa armigera (Tang et al. 2016); a
/// stage-structured moth model with young larvae as weak competitors fits
/// where uniform competition does not (Briggs et al. 2000, J. Anim. Ecol.
/// 69: 352-366). In N. pronuba "provided food was plentiful, cannibalism
/// was negligible" (Madge 1962, p. 265), and there is no N. pronuba evidence
/// on the direction: an assumption taken by analogy from related species
/// [Unsupported by literature for N. pronuba]. Screens (NO-83, NO-84, seeds
/// 42-44): with the weather held the survivor-per-hatchling slope is -0.94
/// to -0.98 (whole-census rule -1.09 to -1.17), the Danish D3 pattern
/// passes on the pooled long weather and the cool 2000-2009 decade (which
/// fail with the whole census), and the year match with the Danish station
/// index rises (mean r +0.17 -> +0.39 with the K02 wet limit). Switching it
/// off needs alpha refitted to the 1 January larvae (D1; 0.000194 for the
/// whole census, NO-76).
/// MIDox wording (Eq. 3; NO-83, adopted NO-85): "Density-dependent larval
/// mortality (Eq. 3) acts asymmetrically: a surface larva is crowded only by
/// larvae at its own or a later stage of development (its own cohort and the
/// larvae hatched before it); younger, smaller larvae and the larvae lying
/// in the soil (instar 7, prepupa) do not crowd it. This is an assumption
/// taken by analogy from related species [Unsupported by literature for
/// N. pronuba]. The exponent beta = 1.5 is the project's fit to Ohira (1978)
/// Table 2 (NO-5)."
// Deviation NOC-45: a surface larva is crowded only by surface larvae at least as far developed as itself; default since NO-85 (user Q-NO-84a).
CfgBool cfg_NoctuaLarvalCrowdingSizeAsymmetric(
	"NOCTUA_LARVAL_CROWDING_SIZE_ASYMMETRIC", CFG_CUSTOM, true);
/// Cold-period rule (X45/X46): at daily mean temperature at or below this
/// (°C) the larval thermal factor is replaced by NOCTUA_LARVAL_COLD_DAILY_MORTALITY.
/// [Unsupported by literature] 10 °C (X132 screen; user decision
/// X168; decided as implemented, NOC-05, NO-95). A value below -100 turns the rule off (used by test fixtures).
/// Until X204 the default was that "off" value, -1000.
CfgFloat cfg_NoctuaLarvalColdUpperTemperature(
	"NOCTUA_LARVAL_COLD_UPPER_C", CFG_CUSTOM, 10.0, -1000.0, 50.0);
/// Larval daily mortality in the cold period (probability per day).
/// [Unsupported by literature] 0.001 (N-8, NO-14; 0.005 until
/// then, X132): lowered with m0, same evidence.
/// Calibrated (NO-95 record; noctua_calibration_midox.md section 3): fitted with N8 and the overwinter survival of late larvae (N-8; register NOC-05);
/// confirmed by NO-86 and NO-95. Still [Unsupported by literature] as a value.
CfgFloat cfg_NoctuaLarvalColdDailyMortality(
	"NOCTUA_LARVAL_COLD_DAILY_MORTALITY", CFG_CUSTOM, 0.001, 0.0, 1.0);
/// Pupal daily mortality above 0 °C (X19 bands; totals, not increments).
/// The formal model gives no pupal thermal tuple. [Unsupported by literature]
/// 0.005 (user decision X168: a small background). Checked at
/// N-13 (noctua_log.md NO-19) and kept: it is of the order of the total
/// pupal losses observed in favourable conditions, not a fit. Field-collected
/// cutworms reared at 20 °C: 68% emerged of 79% pupated, 86% pupal survival
/// (Sherlock 1983), about 0.4%/day over the 37-day pupa at 20 °C (Madge
/// 1962); Singh (1956, Table XXIII) 12/16 and 8/12 pupae completed at his
/// two best soil moistures, 67-75%. 0.005/day gives 83% over 37 days.
/// Kept as implemented when calibration closed (NOC-09, user Q-DOC-1).
CfgFloat cfg_NoctuaPupalMortalityAboveZero(
	"NOCTUA_PUPAL_MORTALITY_ABOVE_ZERO", CFG_CUSTOM, 0.005, 0.0, 1.0);
/// Pupal daily mortality, -5 < T <= 0 °C. [Unsupported by literature]
/// 0.01 (rising in the cold; X168; kept as implemented, NOC-09, Q-DOC-1).
CfgFloat cfg_NoctuaPupalMortalityZeroToMinusFive(
	"NOCTUA_PUPAL_MORTALITY_0_TO_M5", CFG_CUSTOM, 0.01, 0.0, 1.0);
/// Pupal daily mortality, -10 < T <= -5 °C. [Unsupported by literature]
/// 0.02 (X168; kept as implemented, NOC-09, Q-DOC-1).
CfgFloat cfg_NoctuaPupalMortalityMinusFiveToMinusTen(
	"NOCTUA_PUPAL_MORTALITY_M5_TO_M10", CFG_CUSTOM, 0.02, 0.0, 1.0);
/// Pupal daily mortality, T <= -10 °C. [Unsupported by literature]
/// 0.05 (X168; kept as implemented, NOC-09, Q-DOC-1).
CfgFloat cfg_NoctuaPupalMortalityBelowMinusTen(
	"NOCTUA_PUPAL_MORTALITY_BELOW_M10", CFG_CUSTOM, 0.05, 0.0, 1.0);
/// Soil-moisture mortality of eggs, larvae, prepupae and pupae (X26; eggs
/// X170; formal model pp. 21-22, Eq. 9). A biological mechanism switch, not
/// a diagnostic. On by default since NO-32 (user approval L-109, 13 November
/// 2026; charter rule 7, X204: the defaults are the parameter set in use):
/// every ordinary and health run has had it on since user decision N-4
/// (23 October 2026; the weather key factor of cutworm survival, Esbjerg &
/// Sigsgaard 2019). Off until NO-32. The three parameter groups below are
/// decided (NOC-11, NO-95; the fitted larval wet values are in
/// NOCTUA_MOISTURE_LARVAE). It needs the landscape's soil water potential
/// (SOIL_WATER_POTENTIAL_ON, on by default) on a 2026 landscape: a run that
/// cannot supply a suction where an immature lives stops with the reason
/// (no silent default; Noctua_Population_Manager::SoilSuctionAt()).
CfgBool cfg_NoctuaMoistureMortality("NOCTUA_MOISTURE_MORTALITY", CFG_CUSTOM, true);
/// Developing larvae (and eggs): wet edge (MPa), dry edge (MPa), wet hazard, dry hazard per day (X26).
/// Prepupae use these edges with their own strengths (X26). With the
/// soil-stage wet edge on (the default since NO-85) this record acts on the
/// eggs and the surface instars 1-6 only; instar 7 and the prepupa read the
/// soil-stage edge (NOCTUA_SOIL_STAGE_WET_EDGE_MPA).
/// [Unsupported by literature] No published values (the formal model's Singh
/// percentages are not suction). Default since NO-85 (decided: user
/// Q-NO-84a, 30 November 2026, arm K02 of NO-84) {0.01, 1.5, 0.02, 0.01}:
/// a moist-soil wet limit of the young larvae. Wet edge 0.01 MPa (NO-70
/// section 2): the host-habitat soil of DK_ID300 lies near field capacity
/// (0.005-0.01 MPa) in most autumns and passes below 0.01 MPa only in the
/// wettest spells, so this edge varies about three times more between years
/// than 0.03 MPa for the same mean loss; it stands for drowning and disease
/// of young cutworms in wet soil, the weather key factor of cutworm survival
/// (Esbjerg & Sigsgaard 2019), and is the route by which wet and dry
/// autumns reach the yearly catch (Danish trap index; NO-69, NO-81). Wet
/// hazard 0.02 per day: screened 0.1, 0.05 (NO-81: over-compensating swings
/// with the whole-census crowding) and 0.02 under size-asymmetric crowding
/// (NO-84 K02: Danish D3 passes on the pooled long weather and the
/// 2000-2009 chunks in all 9 window runs, the quiet 2016-2025 chunks too
/// steady in 2 of 9 against 6 of 9 without it, the DK pilot cell passes).
/// Both values [Unsupported by literature], fitting values for calibration.
/// Until NO-85 the wet edge and hazard were the X27 exploratory screening
/// values "wide_both_0.01" (0.001 MPa, 0.01 per day). Read only
/// when the mechanism is on (the default since NO-32). Dry edge 1.5 MPa (user decision
/// N-15, 27 October 2026, noctua_log.md NO-21; 0.3 until then): Singh
/// (1956, Table XXII) had his best larval completion at 6-8% water per dry
/// sandy loam (16/20), the pupae's best class, read on the ALMaSS sandy-loam
/// retention curve as for the pupae (NO-19). Singh's wet failures (10-12%,
/// 4/20 larvae) lie at 0.08-0.34 MPa, inside the neutral plateau: the wet
/// edge is left unchanged by user decision N-16 (NOC-11; the NO-85 wet edge,
/// 0.01 MPa, still lies wetter than Singh's 0.08-0.34 MPa). Until X204 the
/// defaults were zero placeholders that failed validation.
/// Calibrated (NO-95 record; noctua_calibration_midox.md section 3): wet edge and wet hazard fitted with the crowding change (NO-84, NO-85; register NOC-11); dry edge from Singh (1956);
/// confirmed by NO-86 and NO-95. Wet values [Unsupported by literature].
// Deviation NOC-11: surface wet limit 0.01 MPa, 0.02 per day; default since NO-85 (user Q-NO-84a; screened NO-81, NO-84).
CfgArray_Double cfg_NoctuaMoistureLarvae("NOCTUA_MOISTURE_LARVAE", CFG_CUSTOM, 4, std::vector<double>{0.01, 1.5, 0.02, 0.01});
/// Prepupae: wet and dry hazard per day, at the larval edges (X26); with the
/// soil-stage wet edge on (the default since NO-85) instar 7 and the prepupa
/// take these hazards at NOCTUA_SOIL_STAGE_WET_EDGE_MPA and the larval dry
/// edge. [Unsupported by literature] The X27 exploratory values 0.01 and 0.01
/// per day (the larval record held the same X27 values until NO-85).
CfgArray_Double cfg_NoctuaMoisturePrepupae("NOCTUA_MOISTURE_PREPUPAE", CFG_CUSTOM, 2, std::vector<double>{0.01, 0.01});
/// Soil-stage wet edge (MPa of soil suction; 0 = off; default 0.001 since
/// NO-85, decided: user Q-NO-84a, 30 November 2026): when
/// above 0, the two soil stages, instar 7 and the prepupa, read soil
/// wetness against this edge instead of the larval wet edge, and both take
/// the prepupal hazards (NOCTUA_MOISTURE_PREPUPAE) at the larval dry edge.
/// It separates the winter wetness of the larvae lying in the soil from the
/// wetness response of the surface instars 1-6 and the eggs, which keep
/// NOCTUA_MOISTURE_LARVAE. Biologically: a wet winter soil (wetter than
/// this edge, i.e. near saturation) kills overwintering cutworms in their
/// earth cells, independently of their density. Off (0): instar 7 takes the
/// larval record and the prepupa the larval edges with its own hazards, the
/// rule before NO-70 (X26). Screening key of NO-70 (user Q-NO-69b, lead log
/// L-186: a weather route to the adults that crowding cannot cancel; NO-69
/// candidate 2). [Unsupported by literature] No source gives a wet-winter
/// hazard for N. pronuba larvae in the soil; the Danish observed index falls
/// after wet October-March soils (NO-69 section 2), and Esbjerg's evidence of
/// moisture deaths is for young instars. Must not exceed the larval dry edge.
/// Default 0.001 MPa since NO-85 (arm K02 of NO-84; NO-81): with the
/// prepupal hazards at 0.01 and 0.01 per day it keeps instar 7 and the
/// prepupa exactly at the X27 response they had before NO-85 (edge
/// 0.001 MPa, 0.01 per day each side), while the eggs and the surface
/// instars take the moist-soil wet limit of NOCTUA_MOISTURE_LARVAE. So the
/// key here holds the soil winter unchanged, as NO-70 (user Q-NO-70a, L-188)
/// kept it for; no wet-winter loss in the soil is added (NO-70 Change 2,
/// dropped: N8). The 0.001 MPa itself is the X27 screening value
/// [Unsupported by literature].
// Deviation NOC-11: soil-stage wet edge 0.001 MPa by default since NO-85 (user Q-NO-84a); keeps the soil stages at the X27 wet response.
CfgFloat cfg_NoctuaSoilStageWetEdge("NOCTUA_SOIL_STAGE_WET_EDGE_MPA", CFG_CUSTOM, 0.001, 0.0, 10.0);
/// Highest surface instar that takes wet-soil deaths (instar number, 0-6;
/// default 6 = every surface instar, the rule until NO-91, byte-identical).
/// Biologically: the surface wet limit of NOCTUA_MOISTURE_LARVAE stands for
/// drowning and disease of young cutworms in wet soil. The evidence is for
/// young larvae only: in Agrotis segetum soil moisture had a pronounced
/// effect on young cutworms, mortality rising with soil wetness, while air
/// humidity and falling rain had none; young larvae hide in the topmost soil
/// and wet soil disturbs this (Esbjerg et al. 1986, Z. angew. Entomol. 102:
/// 277-285); the UK cutworm forecast built on Bowden et al. (1983, Ann.
/// Appl. Biol. 102: 29-47) counts rain as killing only larvae hatched within
/// the previous ~20 days. Surface instars above this number take no wet
/// hazard (their wet hazard is set to 0); their dry hazard and both edges
/// are unchanged, and eggs and the soil stages (instar 7, prepupa) are not
/// affected. Why a key: in the cool, wet autumn of 2017 at least a third of
/// the wet hazard met by the surviving larvae fell on instars 4-6, past most
/// of the crowding, and made most of the model's 2018 crash (NO-89). The
/// instar-3 value is the screened candidate (NO-90 replay, NO-91 screen); the
/// boundary at instar 3 follows the instar 1-3 output counter of pattern M1
/// [Unsupported by literature for N. pronuba: no source gives the instar at
/// which wet soil stops killing]. Screening key of NO-91 (user Q-NO-89b,
/// Q-NO-90c, 5 December 2026); 6 kept (user Q-NO-91a; decided, NOC-11, NO-95).
// Deviation NOC-11: surface wet limit restricted to instars 1..NOCTUA_MOISTURE_WET_MAX_INSTAR (NO-91; default 6 = unchanged).
CfgInt cfg_NoctuaMoistureWetMaxInstar("NOCTUA_MOISTURE_WET_MAX_INSTAR", CFG_CUSTOM, 6, 0, 6);
/// Pupae: wet edge, dry edge, wet hazard, dry hazard per day (X26).
/// [Unsupported by literature] Wet edge and hazards: the X27 exploratory
/// values 0.001 MPa, 0.01 and 0.01 per day (the larval record held them until
/// NO-85; it now has its own NO-85 wet limit). Dry edge 1.5 MPa (N-13, noctua_log.md NO-19;
/// 0.3 until then): Singh (1956, Table XXIII) had his best pupal completion
/// at 6-8% water per dry sandy loam (12/16; 4-6%: 8/12), and his field
/// capacity, 27%, equals the volumetric water of the ALMaSS sandy-loam
/// retention curve at pF 2 (SWRC_PARAMS soil 3). Read on that curve, with
/// volumetric = gravimetric water or with a bulk density of 1.5 g/cm3,
/// 6-8% is 0.4-1.5 MPa and 4-6% 1.3-4.2 MPa, all drier than 0.3 MPa, where
/// the old edge started dry mortality. 1.5 MPa (pF 4.2, the wilting point)
/// is the driest suction that both readings place in a well-completing
/// class. The conversion is an assumption (Singh gives no retention curve).
CfgArray_Double cfg_NoctuaMoisturePupae("NOCTUA_MOISTURE_PUPAE", CFG_CUSTOM, 4, std::vector<double>{0.001, 1.5, 0.01, 0.01});
/// Soil suction scale k (dimensionless): the moisture response reads k x the
/// landscape's soil suction (MPa) against the edges above. The edges come
/// from Singh's (1956) laboratory soils (sandy loam, water per dry soil),
/// while the landscape supplies a modelled field suction on Danish soils;
/// treating the two as 1:1 puts the host soils wetter than 0.08 MPa nearly
/// all year, so Singh's wet edge (NO-30 variant B) acts as a constant loss
/// (NO-32). User (L-123): keep variant B and add a scaling between the two
/// measures (NO-34 screen). Applies to both edges; k x suction against an edge
/// is the same as suction against the edge / k. Default 1 (read 1:1, the
/// behaviour until NO-34). [Unsupported by literature]
// Deviation NOC-11: soil suction read k x the landscape value (NO-34).
CfgFloat cfg_NoctuaSoilSuctionScale("NOCTUA_SOIL_SUCTION_SCALE", CFG_CUSTOM, 1.0, 0.0001, 10000.0);

// --- Development curves, Eq. 8 survival, winter onset, pupal bands,
// cultivation and host habitat (compiled-in constants until MX-6 amendment
// A-1, package SD-1, user decision Q-MX6-1, 5 December 2026; defaults equal
// to the former constants, so a run at the defaults is unchanged) ---
/// Egg development rate: the Lobry-Rosso-Flandrois (LRF) curve of formal
/// model Eq. 1 (p. 3, core/code/common/ThermalPerformance) with the egg tuple
/// of the formal model's Table 2 (p. 7): four values, (U_opt per day, T_min,
/// T_opt, T_max in °C) = (0.205836, 0, 25.986514, 29.000124) as printed.
/// The defaults are the printed values as single-precision numbers widened
/// exactly to double (the former compiled constant was written with float
/// literals), so the run is unchanged: a configuration file that writes the
/// printed decimals gives a curve that differs in the eighth digit.
/// Published source (formal model; Singh 1956 data).
CfgArray_Double cfg_NoctuaEggDevelopmentCurve("NOCTUA_EGG_DEVELOPMENT_LRF", CFG_CUSTOM, 4,
	std::vector<double>{0.2058359980583191, 0.0, 25.986513137817383, 29.000123977661133});
/// Larval development rate (feeding instars and prepupa together): LRF
/// tuple (U_opt per day, T_min, T_opt, T_max in °C), refitted to Madge
/// (1962, Table VI, p. 266): mean durations at constant 10, 15, 20 and 25 °C
/// of larva including prepupa 132, 91.2, 47.9, 31.7 d (user decision N-9,
/// 26 October 2026; pattern P6, a strong pattern: within 25% of each mean).
/// Least squares on log rate with T_max held at the formal-model value (Madge
/// has no data above 25 °C); optimum rate, T_min and T_opt free (noctua_log.md
/// NO-15; script out/wnoctua/fit_madge.py). The formal-model fit to Singh
/// (1956) (Table 3, p. 7), {0.0299096, 0, 26.2327, 27.500043} in the ordered
/// form of X13, gave 211/95/54/37 d, outside P6 at 10 °C.
/// One larval curve for every region, driven by air temperature only. In
/// Finland (pilot cell 60.5°N), with a cold continental autumn and spring,
/// larvae reach only 0.47 of their growth by 31 December and the flight is
/// simulated 5-13 days late at the 10, 50 and 90 % days (register NOC-41,
/// SD-2; 16-20 days before SD-2, NO-59). The user's likely cause is genetic
/// adaptation of northern populations to cold (Valtonen et al. 2014, Glob.
/// Change Biol. 20: 16-27, doi:10.1111/gcb.12372; noctuid precedent Bues et
/// al. 1989, Entomol. Exp. Appl. 50: 101-111,
/// doi:10.1111/j.1570-7458.1989.tb02379.x); no N. pronuba study exists, so
/// no regional curve is used (user decision Q-NO-59a/b, L-171).
/// The temperatures must rise (T_min < T_opt < T_max; checked at start-up).
// Deviation NOC-41: one air-temperature larval curve for all regions; Finland's late flight is a documented limitation (Q-NO-59a/b, L-171).
CfgArray_Double cfg_NoctuaLarvalDevelopmentCurve("NOCTUA_LARVAL_DEVELOPMENT_LRF", CFG_CUSTOM, 4,
	std::vector<double>{0.034741, -4.2427, 27.45, 27.500043});
/// Pupal development rate: LRF tuple (U_opt per day, T_min, T_opt, T_max in
/// °C) (user decision P1-b, L-47, 30 October 2026; noctua_log.md NO-28):
/// fitted to Singh at 10-15 °C and Madge (1962, Table VI) at 20-25 °C.
/// Points: 10 °C 96.5 d (Singh 1962, Table III, p. 36); 15 °C 43.3 d (the
/// formal model's Singh fit, Table 4, at 15 °C; Singh's own mean was not at
/// hand); 20 °C 36.7 d and 25 °C 22 d (Madge). Same method, T_max 35 °C held
/// (script out/wnoctua/no28/fit_pupa_p1b.py); the curve gives
/// 92.6/49.9/31.8/22.9 d. Why: the two laboratory sources disagree at
/// 10-15 °C (Madge 136 and 85.7 d, Singh about half; neither states where
/// its pupae came from, and Madge reports no pupal dormancy, NO-27). With
/// Madge's slow pupa, adults pupating in late May emerged in late July, six
/// weeks after the Danish flight start (P1 q10 DOY 175) and against Madge's
/// own seasonal account (pupae May-June, adults from June; Table VII). P6
/// for the pupa is judged at 20-25 °C only, where the sources nearly agree.
/// Worked check (NO-41, DK_ID300 weather 2016-2025, pupation on DOY 136, the
/// model's median): emergence DOY 184 (175-188) with this curve, 197 with a
/// fit to Madge, 201 (184-211) with Madge's table read directly; observed
/// Danish flight start about DOY 191. Hourly rate summation (Kaufmann effect;
/// Hagstrum & Milliken 1991, Worner 1992) or soil instead of air temperature
/// move emergence by 1-4 d only. The flight period, which is observed,
/// outranks the timing of the soil stages, which is not. Formal model (Singh
/// fit, Table 4), for reference: {0.05870, 0, 28.65, 35.0}. Until P1-b the
/// pupa was fitted to Madge at all four temperatures: {0.079578, -0.1094,
/// 34.9387, 35.0} (N-9).
// Deviation NOC-30: larval curve refitted to Madge 1962; pupal curve to Singh at 10-15 °C and Madge at 20-25 °C (N-9, P1-b).
CfgArray_Double cfg_NoctuaPupalDevelopmentCurve("NOCTUA_PUPAL_DEVELOPMENT_LRF", CFG_CUSTOM, 4,
	std::vector<double>{0.051141, -3.3223, 29.9625, 35.0});
/// Egg development cutoff (°C): no egg development on a day whose mean air
/// temperature is below this, whatever the LRF curve gives (formal model
/// pp. 7-8: the fitted response is truncated below 6 °C for eggs and larvae;
/// an external cutoff, not a replacement of the fitted T_min). Published
/// source (formal model).
CfgFloat cfg_NoctuaEggDevelopmentCutoff("NOCTUA_EGG_DEVELOPMENT_CUTOFF_C", CFG_CUSTOM, 6.0, -50.0, 50.0);
/// Larval development cutoff (°C): as the egg's, 6 °C (formal model pp.
/// 7-8). It also marks a feeding day (the X240 pesticide routes read a
/// positive larval increment). The prepupa has its
/// own, higher threshold (NOCTUA_PREPUPAL_THRESHOLD_C). Published source.
CfgFloat cfg_NoctuaLarvalDevelopmentCutoff("NOCTUA_LARVAL_DEVELOPMENT_CUTOFF_C", CFG_CUSTOM, 6.0, -50.0, 50.0);
/// Pupal development cutoff (°C): 7 °C (formal model pp. 7-8). Published
/// source (formal model).
CfgFloat cfg_NoctuaPupalDevelopmentCutoff("NOCTUA_PUPAL_DEVELOPMENT_CUTOFF_C", CFG_CUSTOM, 7.0, -50.0, 50.0);
/// Eq. 8 egg thermal survival, three values (a; b per °C; c per °C²):
/// daily survival 1/(1 + exp(a + bT + cT²)) at the daily mean temperature T.
/// Formal model p. 21: fitted to 5% survival over the egg stage at 6 and
/// 28 °C, after Madge 1962, with the daily survival raised to the egg
/// development time of Eq. 1. The printed a = 15.48, c = 0.1157 give 39.5% at
/// 6 °C and 98.2% at 28 °C with the model's Eq. 1 egg rate (Table 2).
/// Refitted to the text's constraints with b = -4 as printed (user decision
/// X205): 5.0% at 6 °C, 4.7% at 28 °C, 80% at 27 °C, about 100% at 10-25 °C.
// Deviation NOC-24: Eq. 8 egg a = 16.465, c = 0.1213, printed 15.48, 0.1157 (X205).
CfgArray_Double cfg_NoctuaEggThermalSurvival("NOCTUA_EGG_THERMAL_SURVIVAL", CFG_CUSTOM, 3,
	std::vector<double>{16.465, -4.0, 0.1213});
/// Eq. 8 larval thermal survival (a; b per °C; c per °C²), feeding instars
/// only (the prepupa takes none, NOC-08). Formal model p. 20 prints
/// a = -22.33, b = -4.0, c = 0.119 (Singh 1956 larval survival); with -22.33
/// survival is close to one at both 5 and 28 °C, unlike the declines shown
/// in its Figure 5. User-approved provisional sign correction (accepted
/// 21 September 2026); preserves neither the printed curve nor the legacy
/// float calculation. See noctua_mortality_review.md.
// Deviation NOC-04: Eq. 8 larval a = +22.33, printed -22.33 (X14).
CfgArray_Double cfg_NoctuaLarvalThermalSurvival("NOCTUA_LARVAL_THERMAL_SURVIVAL", CFG_CUSTOM, 3,
	std::vector<double>{22.33, -4.0, 0.119});
/// Onset of winter (day in year, 0 = 1 January; ALMaSS has no leap day):
/// every egg still alive dies on this day (formal model p. 21: non-diapause
/// stages die at the onset of winter, taken as 1 December, day 334; X45:
/// eggs only). Published source (formal model) for the date.
CfgInt cfg_NoctuaWinterOnsetDay("NOCTUA_WINTER_ONSET_DAY", CFG_CUSTOM, 334, 0, 364);
/// Upper edges of the three colder pupal mortality bands (°C, descending):
/// a pupa takes NOCTUA_PUPAL_MORTALITY_ABOVE_ZERO above the first,
/// _0_TO_M5 above the second, _M5_TO_M10 above the third and _BELOW_M10 at or
/// below it. 0, -5 and -10 °C: the X19 bands, chosen to name the keys, not
/// from a source (the formal model gives no pupal thermal response; NOC-09).
/// [Unsupported by literature]
CfgArray_Double cfg_NoctuaPupalMortalityBandEdges("NOCTUA_PUPAL_MORTALITY_BAND_EDGES_C", CFG_CUSTOM, 3,
	std::vector<double>{0.0, -5.0, -10.0});
/// Farm operations that count as "soil cultivation" (formal model p. 21: all
/// soil cultivation kills immatures in the soil): the 16 operations that turn
/// the soil over its whole area: ploughing (autumn, stubble, winter, deep,
/// spring, summer, autumn-or-spring), heavy and pre-sowing cultivation
/// (stubble cultivator heavy, heavy cultivator aggregate, pre-seeding
/// cultivator, pre-seeding cultivator with sowing) and harrowing (autumn,
/// spring, summer, winter, stubble). FarmToDo codes (Landscape/Treatment.h);
/// a configuration file gives the integer codes, 16 of them. User decision
/// X17 (noctua_cultivation_mortality.md): a reading of "soil cultivation",
/// no published list. Every other operation is "unresolved" and does not
/// kill, which is not a claim that it is harmless.
// Deviation NOC-10: soil cultivation kills with a chance (0.99), not 100% (X17).
CfgArray_Int cfg_NoctuaCultivationOperations("NOCTUA_CULTIVATION_OPERATIONS", CFG_CUSTOM, 16,
	std::vector<int>{autumn_plough, stubble_plough, winter_plough, deep_ploughing, spring_plough,
		summer_plough, autumn_or_spring_plough, stubble_cultivator_heavy, heavy_cultivator_aggregate,
		preseeding_cultivator, preseeding_cultivator_sow, autumn_harrow, spring_harrow, summer_harrow,
		winter_harrow, stubble_harrowing});
/// Landscape element types that are larval host habitat (formal model
/// p. 14: suitable herbaceous vegetation, excluding arable and rotational
/// grass fields): founder placement, the laying-site catalogue and the
/// larval density census. The 27 types of the legacy NoctuaIsToleHost (X132):
/// hedges, woodland margin, forest aisle, copse, marsh, heath, wet natural
/// grass, wet tussocky permanent pasture, roadside verge, field boundary,
/// low-yield permanent pasture, tussocky permanent pasture, permanent
/// set-aside, permanent pasture, dry natural grass, disused pit, young
/// forest, hedge bank, beetle bank, roadside slope, heritage site, unknown
/// grass, wasteland, farm young forest (conventional and organic), organic
/// permanent pasture and organic low-yield permanent pasture.
/// TTypesOfLandscapeElement codes; a configuration file gives the integer
/// codes, 27 of them. A habitat proxy, not a resolved host-plant map; no
/// published source for the mapping. [Unsupported by literature]
// Deviation NOC-22: host-element proxy for laying habitat, includes woody types (X132, X170).
CfgArray_Int cfg_NoctuaHostElementTypes("NOCTUA_HOST_ELEMENT_TYPES", CFG_CUSTOM, 27,
	std::vector<int>{tole_Hedges, tole_WoodlandMargin, tole_ForestAisle, tole_Copse, tole_Marsh,
		tole_Heath, tole_NaturalGrassWet, tole_PermPastureTussockyWet, tole_RoadsideVerge,
		tole_FieldBoundary, tole_PermPastureLowYield, tole_PermPastureTussocky, tole_PermanentSetaside,
		tole_PermPasture, tole_NaturalGrassDry, tole_PitDisused, tole_YoungForest, tole_HedgeBank,
		tole_BeetleBank, tole_RoadsideSlope, tole_HeritageSite, tole_UnknownGrass, tole_Wasteland,
		tole_FarmYoungForest, tole_OFarmYoungForest, tole_OPermPasture, tole_OPermPastureLowYield});
/// Furthest distance (m) at which an immature on a water cell (no soil
/// moisture of its own) looks for the soil moisture of the nearest land cell
/// (user decision N-7, 23 October 2026; 50 m). A numerical reading rule, not
/// a measured value. [Unsupported by literature]
CfgInt cfg_NoctuaWaterCellSearchRadius("NOCTUA_WATER_CELL_SEARCH_RADIUS_M", CFG_CUSTOM, 50, 10, 1000);

// --- Larval development and cultivation (formerly fixed constants; N3, X197) ---
/// Fraction of total larval development spent feeding (instar boundaries at
/// this fraction x i/7). [Unsupported by literature] 0.8 (decided, NOC-06, NO-95), read
/// from Singh's phase durations (X50), not a published value; dimensionless.
/// The formal model uses each 1/7 of the total (p. 7).
CfgFloat cfg_NoctuaFeedingDevelopmentFraction(
	"NOCTUA_FEEDING_DEVELOPMENT_FRACTION", CFG_CUSTOM, 0.8, 0.01, 0.99);
/// The prepupa develops only above this daily mean temperature (°C).
/// 8 °C is the lowest threshold consistent with Singh (1956, Table XXIV,
/// printed pp. 125-127): fully fed larvae kept at constant 5 and 8 °C stayed
/// dormant, surviving 170-190 days without pupating (X50). No source fixes
/// the value itself. The formal model's general growth threshold is 6 °C
/// (p. 8); 6 °C was screened at NO-47 (Danish adults alive 6-8 d earlier,
/// P4 fails, a quarter to half of western pupation moves into winter) and
/// not adopted (user, Q-NO-47a/b, L-156).
CfgFloat cfg_NoctuaPrepupalThreshold("NOCTUA_PREPUPAL_THRESHOLD_C", CFG_CUSTOM, 8.0, -50.0, 50.0);
/// Day length (hours, sunrise to sunset at the landscape's latitude) that
/// ends the prepupal diapause (NO-50, Deviation NOC-39). A prepupa does not
/// develop until the first day, from the day after its entry to the prepupa, on which
/// the day length is at least this value; from then on it develops by the
/// 8 °C rule above. Prepupae formed in autumn (day length below the value)
/// therefore wait to the spring day on which it is first reached. 0 = off
/// (the model before NO-50: a prepupa develops on every day above 8 °C).
/// Default 14 h since NO-53 (decided, user Q-NO-52a, 19 Nov 2026, on the NO-52
/// screen; still a fitting value, range 13.5-14.5 h): first reached on about DOY 107
/// at 51.8° N, 104 at 55.5° N, 99-100 at 60.5° N; with the 8 °C rule after it,
/// pupation medians DOY 130-132 in NL/DE and 136 at Rothamsted 1952-61
/// (Madge 1962: mid-May), none in autumn or winter; P4 passes on counts and
/// records. 13.5 h fitted the western alive starts 2 d better but pupated
/// 6-9 d before mid-May (NO-52).
/// [Unsupported by literature] Fitting parameter. Biology: Madge (1962,
/// Entomol. Exp. Appl. 5: 261-269, p. 268; Rothamsted insectary 1961-62)
/// describes a prepupal diapause from early January that "persists until
/// mid-May" when the prepupae pupate, but gives no cue for its end. The
/// day-length cue is an analogy: in the European corn borer *Ostrinia
/// nubilalis* long days end the diapause of the full-grown larva without
/// chilling (McLeod & Beck 1963, Biol. Bull. 124: 84-96). In noctuids, long
/// days end the larval diapause of *Sesamia nonagrioides* (Fantinou et al.
/// 1998, Environ. Entomol. 27: 53-58; pupation about 14 d after transfer to
/// 16 h) and short days delay late-larval development of the cutworm
/// *Xestia c-nigrum* (Oku 1984, Appl. Entomol. Zool. 19: 483-490; same tribe
/// as N. pronuba); both read as abstracts only. No *N. pronuba* source on
/// what ends the prepupal diapause was found (NO-49, NO-50 searches). The
/// value is fitted to Madge's mid-May pupation at Rothamsted (51.8° N) and to
/// the P4 pattern (flight timing nearly independent of spring warmth): the
/// NO-49 replay put about 14.5 h at mid-May; 14.5 and 15 h were screened at
/// NO-50 and 13.5 and 14 h at NO-52, and 14 h was adopted (NO-53, above).
/// Calibrated (NO-95 record; noctua_calibration_midox.md section 3): fitted to the Rothamsted pupation date and P4 (NO-53);
/// confirmed by NO-86 and NO-95. Still [Unsupported by literature] as a value.
CfgFloat cfg_NoctuaPrepupalReleaseDayLength(
	"NOCTUA_PREPUPAL_RELEASE_DAYLENGTH_H", CFG_CUSTOM, 14.0, 0.0, 24.0);
/// Between-individual spread of the day length that ends the prepupal
/// diapause (hours; standard deviation; NO-66, NO-67, Deviation NOC-39).
/// With a value above 0 (and the release rule above on), each prepupa draws
/// its own release day length once, on its first dormant day:
/// NOCTUA_PREPUPAL_RELEASE_DAYLENGTH_H + N(0, SD), the offset held within
/// 2 SD, and the result held at most at the site's longest day, so that
/// every prepupa is released by midsummer (also in Washington at 47° N,
/// where 16 h is never reached). The prepupa is then released on the first
/// day with at least its own value. 0 = off: every prepupa of a site is
/// released on one day, with no random draw (the model before NO-67).
/// Why: with one threshold all overwintered prepupae of a site are released
/// on the same spring day, which bunches pupation into a 2-8 day pulse and
/// emergence into about a week in the Netherlands, Great Britain and
/// Washington (NO-66, section 2). In Denmark and Sweden the spread changes
/// little, because an early release falls on days below the 8 °C prepupal
/// threshold. At SD 1 h the release spreads over about +-16 days at 51.5° N.
/// [Unsupported by literature] Fitting value; no individual spread of the
/// diapause-ending day length is published for N. pronuba or a close
/// noctuine. Indirect support: a population's photoperiodic response
/// switches over about 1 h of day length in the noctuid *Mamestra brassicae*
/// (Furunishi et al. 1982, Appl. Entomol. Zool. 17: 398-409,
/// doi:10.1303/aez.17.398: winter diapause at 13 h light or less, mostly
/// none at 14 h), so a population threshold is a distribution, not a line.
/// Default 1.0 h: decided by the user (Q-NO-67a, 21 Nov 2026, on the NO-67
/// confirmation, where 0.75 and 1.0 h both kept persistence and every
/// counted pattern, and 1.0 h widened the western and Washington emergence
/// more and put the P4 q10 slope at the observed value); adopted in NO-68.
/// It stays a fitting value. 0 restores the single release day per site.
/// Calibrated (NO-95 record; noctua_calibration_midox.md section 3): fitted to the spread of western and Washington emergence and P4 (NO-67, NO-68);
/// confirmed by NO-86 and NO-95. Still [Unsupported by literature] as a value.
CfgFloat cfg_NoctuaPrepupalReleaseSd("NOCTUA_PREPUPAL_RELEASE_SD_H", CFG_CUSTOM, 1.0, 0.0, 2.0);
/// Between-individual SD of the development rate of the soil stages, as a
/// fraction of the mean rate (dimensionless; NO-45, Deviation NOC-36). Each
/// larva from instar 7 on and each pupa draws its own rate multiplier
/// N(1, SD), held within 3 SD (and above 0.05): a larva once for instar 7
/// and the prepupa together, a pupa once; its daily
/// increment is the curve's increment times the multiplier. The formal model's
/// development is deterministic (Eq. 1, p. 7), so all animals of a window
/// develop alike; 0 keeps that, with no random draw. Default 0.05 since
/// NO-53 (decided, user Q-NO-52a, 19 Nov 2026, on the NO-52 screen; still a
/// fitting value): with the day-length release (NOC-39) all
/// prepupae of a window are released on one day, and without rate variation
/// a year's emergence fell on one or two days; at 0.05 the central 80 % of
/// emergence spans 4-8 d, with no pattern changed (NO-45, NO-52).
/// Source of a value: Madge (1962, Table VI; 200 larvae a temperature) gives
/// the limits of each duration. Read as SD = range / the expected range of a
/// normal sample of the survivors (n about 14, 96, 82, 20 at 25, 20, 15,
/// 10 °C from his % developed; expected range 3.4-5.0 SD), the coefficient
/// of variation is 0.05-0.07 for the larva including the prepupa
/// (26-34, 41-56, 78-103, 120-144 d) and 0.03-0.07 for the pupa (19-24,
/// 33-41, 80-91, 131-148 d); median of the eight 0.05. The prepupa alone
/// (2-5, 4-10, 18-22, 21-32 d) gives 0.04-0.25, read at one-day resolution.
/// Singh (1956) gives means only (as used in the formal model). The reading
/// of a range as an SD is an estimate (n per mean not printed); independent
/// draws per stage because neither source says whether fast larvae make fast
/// pupae.
CfgFloat cfg_NoctuaDevelopmentRateSd("NOCTUA_DEVELOPMENT_RATE_SD", CFG_CUSTOM, 0.05, 0.0, 0.3);
/// Daily probability that an immature on a cell cultivated today dies
/// (formal model p. 21: initially 100%). [Unsupported by literature] X17:
/// user-selected 0.99, so that some survival remains possible; not fitted;
/// kept as implemented when calibration closed (NOC-10, user Q-DOC-1).
CfgFloat cfg_NoctuaCultivationMortality("NOCTUA_CULTIVATION_MORTALITY", CFG_CUSTOM, 0.99, 0.0, 1.0);

// --- Emergence ---
/// Probability an emerging adult is female; males leave the model (only
/// females are represented as adults). [Unsupported by literature]
/// Provisional 0.5, not fitted (user decision X34; noctua_sex_and_mating_policy.md).
CfgFloat cfg_NoctuaFemaleFraction("NOCTUA_FEMALE_FRACTION", CFG_CUSTOM, 0.5, 0.0, 1.0);

// --- Further immature parameters (X170) ---
/// MinT: eggs die on a day whose minimum air temperature is below this (°C).
/// Formal model p. 21: -10 °C, for non-diapause stages; eggs only (user
/// decision X170: larvae and prepupae are the overwintering stage, pupae
/// have their own cold band).
CfgFloat cfg_NoctuaEggKillTemperature("NOCTUA_EGG_KILL_TEMPERATURE_C", CFG_CUSTOM, -10.0, -100.0, 50.0);
/// Probability that a surface larva (instars 1-6) dies when its cell is
/// harvested, mown or cut (formal model p. 21). [Unsupported by literature]
/// 0.3 (user decision N-17, 27 October 2026; 0.5 until then,
/// X170): caterpillars placed in meadows were killed or injured at 20%
/// (bar mower) to 37% (rotary drum mower) (Humbert et al. 2010); review of
/// 13 studies, invertebrates 18-35% (Humbert, Ghazoul & Walter 2009).
/// Cutworms shelter by day, which argues for the lower part of the range. No
/// cutworm measurement; decided as implemented (NOC-07, NO-95).
CfgFloat cfg_NoctuaLarvalVegetationRemovalMortality(
	"NOCTUA_LARVAL_VEGETATION_REMOVAL_MORTALITY", CFG_CUSTOM, 0.3, 0.0, 1.0);
/// Instar (1-7) at which a larval cohort, the larvae of one egg batch kept
/// as one object with a count, becomes individual larvae (user decision
/// N-18, 27 October 2026; deviation NOC-32). 7: the cohort splits when it
/// enters instar 7, which burrows into the top soil (formal model p. 10).
/// Why there: (1) until instar 7 the members are alike in the model: the
/// formal model's surface larvae (instars 1-6) feed at night on the
/// vegetation of the cell where the batch was laid, and the model does not
/// move larvae, so they share place, temperature, moisture, density, farm
/// operations and pesticide dose, and therefore development; (2) instars
/// 1-6 are the parasitoid's attack window (NoctuaParasitoidComposition),
/// handled member by member; (3) instar 7, the prepupa and the pupa are the
/// solitary soil stages and few enough to keep as individuals (the windows'
/// overwintering soil stages are tens of thousands against millions of
/// surface larvae, NO-20). 1: no cohorts (every hatchling an individual),
/// used to check the representation. A representation choice, not a
/// biological value; the distribution of deaths is that of individuals.
CfgInt cfg_NoctuaLarvalCohortSplitInstar("NOCTUA_LARVAL_COHORT_SPLIT_INSTAR", CFG_CUSTOM, 7, 1, 7);
/// Parasitism at pupation, stand-in for the parasitoids of N. pronuba that
/// the model does not represent (user decision Q-NO-32b, L-114): each year
/// the manager draws a parasitism probability uniform in [0, this maximum];
/// every prepupa that pupates that year dies of parasitism with it. At
/// pupation because Amblyteles armatorius, the only local specialist,
/// emerges from the host pupa (Hinz 1985 via Burmeister & Diller 1997), and
/// after Eq. 3 so that density does not compensate it. Maximum 0.15: Danish
/// and German cutworms (Agrotis) 0.3-11 % a year (Jørgensen 1978; Broad et
/// al. 2015), 15 % in southern Spain (Cabello 1989); no N. pronuba rate
/// (noctua_log.md NO-32 section 2). NW European cutworm dynamics are
/// weather-driven, so the rate is random, not density-dependent. 0 turns it
/// off. [Unsupported by literature]
// Deviation NOC-34: random annual parasitism U(0, 0.15) at pupation (Q-NO-32b, NO-34).
CfgFloat cfg_NoctuaPupationParasitismMaximum("NOCTUA_PUPATION_PARASITISM_MAX", CFG_CUSTOM, 0.15, 0.0, 1.0);

// --- Immature pesticide exposure and response (Pollinator::
// ImmaturePesticideResponse; packages X3, X3b, X3c) ---
// Osmia's egg rule (Osmia_Egg::BeginStep(); OSMIA_PPP_EGG_*), with the
// routes the formal model gives (pp. 18-19, Eq. 4-6) to stages not in the
// soil: overspray of eggs and surface larvae, contact and leaf intake of
// feeding surface larvae. The pupa (in the soil) has a death test on its
// carried burden only (X241). Thresholds in ng per animal. Used only with
// the pesticide engine on.
/// Use the Osmia egg rule for the larva's pesticide death
/// (Pollinator::ImmaturePesticideResponse): an exposure that leaves its body
/// burden above NOCTUA_PPP_LARVA_THRESHOLD kills it with probability
/// NOCTUA_PPP_LARVA_PROB, one draw (Osmia
/// OSMIA_EGG_THRESHOLD_BASED_PESTICIDE_RESPONSE).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgBool cfg_NoctuaLarvaThresholdBasedPesticideResponse("NOCTUA_LARVA_THRESHOLD_BASED_PESTICIDE_RESPONSE", CFG_CUSTOM, false);
/// Probability (0-1) that an exposure leaving the larva's body burden
/// above NOCTUA_PPP_LARVA_THRESHOLD kills it (Osmia OSMIA_PPP_EGG_PROB).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaLarvaPesticideProbability("NOCTUA_PPP_LARVA_PROB", CFG_CUSTOM, 0.0);
/// Body burden (ng of active substance per larva, summed over pesticides)
/// above which an exposure can kill (Osmia OSMIA_PPP_EGG_THRESHOLD, ng per
/// egg). The Osmia default (10000 ng) is a larval LD50 in Osmia's use.
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaLarvaPesticideThreshold("NOCTUA_PPP_LARVA_THRESHOLD", CFG_CUSTOM, 10000.0);
/// Body surface of the feeding larva in contact with plant surfaces
/// (m2). Contact dose on a night it feeds at the surface: the plant-surface
/// residue of its cell (g/m2) x this surface x
/// NOCTUA_PPP_ABSORPTION_RATE_Contact (formal model p. 18, Eq. 5: contact of
/// "foraging adults and larvae" with sprayed plant surfaces).
/// The Osmia default 0 gives no contact dose (Osmia
/// OSMIA_PPP_CONTACT_BODY_SURFACE).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaLarvaPesticideContactBodySurface("NOCTUA_PPP_LARVA_CONTACT_BODY_SURFACE", CFG_CUSTOM, 0.0);
/// Body surface of a surface larva (instars 1-6) exposed to overspray (m2).
/// Overspray dose: today's application on its element (g/m2) x this surface
/// x NOCTUA_PPP_ABSORPTION_RATE_Overspray (formal model pp. 18-19, Eq. 6:
/// overspray of moths "active or resting (adults or larvae)", "not in the soil"). User decision X240:
/// surface larvae are assumed active when spraying occurs, so they are
/// oversprayed whenever their element is sprayed.
/// The Osmia default 0 gives no overspray dose (Osmia
/// OSMIA_PPP_OVERSPRAY_BODY_SURFACE).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaLarvaPesticideOversprayBodySurface("NOCTUA_PPP_LARVA_OVERSPRAY_BODY_SURFACE", CFG_CUSTOM, 0.0);
/// Leaf a feeding larva (instars 1-6) eats on a night it feeds, as the area
/// of its 1 m2 cell's vegetation (m2 per larva per day; equivalently the
/// fraction of the cell's leaf residue it takes). Oral dose of the larval
/// leaf-intake route (formal model p. 18, P_I of Eq. 4: "larvae may eat
/// contaminated leaves"; package X3b): the cell's leaf residue (g/m2, on and in the plants)
/// x this amount (Pollinator::ImmaturePesticideResponse::TakeLeafIntake()).
/// 0 = route inactive (no landscape read). [Unsupported by literature] dose
/// determination deferred (user, X240): the daily leaf intake is not a single
/// number (it changes with instar, temperature and food plant).
CfgFloat cfg_NoctuaLarvalLeafIntake("NOCTUA_PPP_LARVAL_LEAF_INTAKE", CFG_CUSTOM, 0.0);
/// Use the Osmia egg rule for the egg's pesticide death
/// (Pollinator::ImmaturePesticideResponse): an exposure that leaves its body
/// burden above NOCTUA_PPP_EGG_THRESHOLD kills it with probability
/// NOCTUA_PPP_EGG_PROB, one draw (Osmia
/// OSMIA_EGG_THRESHOLD_BASED_PESTICIDE_RESPONSE; package X3c, user decision X241).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgBool cfg_NoctuaEggThresholdBasedPesticideResponse("NOCTUA_EGG_THRESHOLD_BASED_PESTICIDE_RESPONSE", CFG_CUSTOM, false);
/// Probability (0-1) that an exposure leaving the egg's body burden above
/// NOCTUA_PPP_EGG_THRESHOLD kills it (Osmia OSMIA_PPP_EGG_PROB).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaEggPesticideProbability("NOCTUA_PPP_EGG_PROB", CFG_CUSTOM, 0.0);
/// Body burden (ng of active substance per egg, summed over pesticides)
/// above which an exposure can kill (Osmia OSMIA_PPP_EGG_THRESHOLD, ng per
/// egg). The Osmia default (10000 ng) is a larval LD50 in Osmia's use.
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaEggPesticideThreshold("NOCTUA_PPP_EGG_THRESHOLD", CFG_CUSTOM, 10000.0);
/// Body surface of the egg exposed to overspray (m2). Overspray dose: today's
/// application on its element (g/m2) x this surface x
/// NOCTUA_PPP_ABSORPTION_RATE_Overspray (formal model p. 18, overspray of "any
/// moth life stage present ... not in the soil"; eggs on plants, user decision
/// X241). The Osmia default 0 gives no overspray dose (Osmia
/// OSMIA_PPP_OVERSPRAY_BODY_SURFACE).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaEggPesticideOversprayBodySurface("NOCTUA_PPP_EGG_OVERSPRAY_BODY_SURFACE", CFG_CUSTOM, 0.0);
/// Use the Osmia egg rule for the pupa's pesticide death on the burden it
/// carries from the larva (Pollinator::ImmaturePesticideResponse; the carried
/// burden is tested once against NOCTUA_PPP_PUPA_THRESHOLD with probability
/// NOCTUA_PPP_PUPA_PROB). The pupa is in the soil and takes no route yet; a
/// soil route may come later (user decision X241). Osmia
/// OSMIA_EGG_THRESHOLD_BASED_PESTICIDE_RESPONSE.
/// Copied from Osmia (X236). [Unsupported by literature]
CfgBool cfg_NoctuaPupaThresholdBasedPesticideResponse("NOCTUA_PUPA_THRESHOLD_BASED_PESTICIDE_RESPONSE", CFG_CUSTOM, false);
/// Probability (0-1) that a burden above NOCTUA_PPP_PUPA_THRESHOLD kills the
/// pupa, one draw per new burden (Osmia OSMIA_PPP_EGG_PROB).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaPupaPesticideProbability("NOCTUA_PPP_PUPA_PROB", CFG_CUSTOM, 0.0);
/// Body burden (ng of active substance per pupa, summed over pesticides)
/// above which the pupa can die of it (Osmia OSMIA_PPP_EGG_THRESHOLD, ng per
/// egg; a larval LD50 in Osmia's use).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaPupaPesticideThreshold("NOCTUA_PPP_PUPA_THRESHOLD", CFG_CUSTOM, 10000.0);
// The species' absorptions (NOCTUA_PPP_ABSORPTION_RATE_Contact and _Overspray)
// and daily breakdown factor (NOCTUA_PPP_DECAY_RATE) are declared with the
// adult pesticide keys below and shared by the immatures (one value per
// species in the formal model; breakdown: user decision X240, e).
extern CfgFloat cfg_NoctuaPesticideAbsorptionRateContact;
extern CfgFloat cfg_NoctuaPesticideAbsorptionRateOverspray;
extern CfgFloat cfg_NoctuaPesticideDecayRate;

// Static parameters: set only by SetParameterValues() (no duplicated defaults).
std::optional<Noctua::ImmatureMoistureParameters> Noctua_Base::m_Moisture;
double Noctua_Base::m_SoilSuctionScale = 1.0;
double Noctua_Base::m_CultivationMortality = 0.0;
double Noctua_Base::m_DevelopmentRateSd = 0.0;
int Noctua_Base::m_WinterOnsetDay = 0;
std::vector<bool> Noctua_Base::m_CultivationOperations;
std::vector<bool> Noctua_Base::m_HostElementTypes;
int Noctua_Base::m_WaterCellSearchRadiusM = 0;
ThermalPerformanceParameters Noctua_EggBatch::m_DevelopmentCurve{0.0, 0.0, 0.0, 0.0};
double Noctua_EggBatch::m_DevelopmentCutoffC = 0.0;
Noctua::ThermalSurvivalParameters Noctua_EggBatch::m_ThermalSurvival{0.0, 0.0, 0.0};
ThermalPerformanceParameters Noctua_Larva::m_DevelopmentCurve{0.0, 0.0, 0.0, 0.0};
double Noctua_Larva::m_DevelopmentCutoffC = 0.0;
Noctua::ThermalSurvivalParameters Noctua_Larva::m_ThermalSurvival{0.0, 0.0, 0.0};
ThermalPerformanceParameters Noctua_Pupa::m_DevelopmentCurve{0.0, 0.0, 0.0, 0.0};
double Noctua_Pupa::m_DevelopmentCutoffC = 0.0;
std::array<double, 3> Noctua_Pupa::m_MortalityBandEdgesC{0.0, 0.0, 0.0};
double Noctua_EggBatch::m_KillTemperature = 0.0;
Noctua::EggMortalityParameters Noctua_EggBatch::m_EggMortality{0.0};
Pollinator::ImmaturePesticideParameters Noctua_EggBatch::m_EggPesticide;
double Noctua_Larva::m_VegetationRemovalMortality = 0.0;
Noctua::DensityMortalityParameters Noctua_Larva::m_LarvalMortality{0.0, 0.0, 1.0};
std::optional<Noctua::LarvalColdMortalityParameters> Noctua_Larva::m_LarvalCold;
double Noctua_Larva::m_FeedingDevelopmentFraction = 0.0;
double Noctua_Larva::m_PrepupalThresholdC = 0.0;
double Noctua_Larva::m_PrepupalReleaseDayLengthH = 0.0;
double Noctua_Larva::m_PrepupalReleaseSdH = 0.0;
int Noctua_Larva::m_CohortSplitInstar = 7;
double Noctua_Larva::m_PupationParasitismMaximum = 0.0;
double Noctua_Larva::m_SoilStageBaselineMortality = 0.0;
double Noctua_Larva::m_SoilStageWetEdgeMpa = 0.0;
int Noctua_Larva::m_MoistureWetMaxInstar = 6;
bool Noctua_Larva::m_CrowdingSizeAsymmetric = false;
Pollinator::ImmaturePesticideParameters Noctua_Larva::m_LarvalPesticide;
double Noctua_Larva::m_LarvalLeafIntakeM2 = 0.0;
Pollinator::ImmaturePesticideParameters Noctua_Pupa::m_PupalPesticide;
Noctua::PupalMortalityParameters Noctua_Pupa::m_PupalMortality{0.0, 0.0, 0.0, 0.0};
double Noctua_Pupa::m_FemaleFraction = 0.0;

namespace {
Noctua::MoistureSurvivalParameters MoistureFromArray(const std::vector<double>& v)
{
	return {v.at(0), v.at(1), v.at(2), v.at(3)};
}

/// An LRF development tuple from its four-value key, checked for rising
/// temperatures and a positive optimum rate (the curve is not defined
/// otherwise).
ThermalPerformanceParameters DevelopmentCurveFromArray(const std::vector<double>& v, const char* key)
{
	const ThermalPerformanceParameters p{v.at(0), v.at(1), v.at(2), v.at(3)};
	if (!(p.optimum_rate > 0.0 && p.minimum_temperature < p.optimum_temperature
		&& p.optimum_temperature < p.maximum_temperature))
		throw std::invalid_argument(std::string("Noctua: ") + key
			+ " needs a positive optimum rate and T_min < T_opt < T_max");
	return p;
}

/// An Eq. 8 tuple (a, b, c) from its three-value key.
Noctua::ThermalSurvivalParameters ThermalSurvivalFromArray(const std::vector<double>& v)
{
	return {v.at(0), v.at(1), v.at(2)};
}

/// A membership table indexed by code (size `size`) from a list of codes;
/// every code must lie in [first, size).
std::vector<bool> MembershipFromList(const std::vector<int>& codes, const int first, const int size,
	const char* key)
{
	std::vector<bool> member(static_cast<std::size_t>(size), false);
	for (const int code : codes) {
		if (code < first || code >= size)
			throw std::invalid_argument(std::string("Noctua: ") + key + " holds an unknown code");
		member[static_cast<std::size_t>(code)] = true;
	}
	return member;
}
} // namespace

void Noctua_Base::SetParameterValues()
{
	m_Moisture.reset();
	if (cfg_NoctuaMoistureMortality.value()) {
		const auto prepupae = cfg_NoctuaMoisturePrepupae.value();
		m_Moisture = Noctua::ImmatureMoistureParameters{
			MoistureFromArray(cfg_NoctuaMoistureLarvae.value()),
			{prepupae.at(0), prepupae.at(1)},
			MoistureFromArray(cfg_NoctuaMoisturePupae.value())};
		Noctua::ValidateImmatureMoistureParameters(*m_Moisture);
	}
	m_CultivationMortality = cfg_NoctuaCultivationMortality.value();
	m_SoilSuctionScale = cfg_NoctuaSoilSuctionScale.value();
	m_DevelopmentRateSd = cfg_NoctuaDevelopmentRateSd.value();
	if (!(m_DevelopmentRateSd >= 0.0 && m_DevelopmentRateSd <= 0.3))
		throw std::invalid_argument("Noctua: NOCTUA_DEVELOPMENT_RATE_SD must be in [0, 0.3]");
	m_WinterOnsetDay = cfg_NoctuaWinterOnsetDay.value();
	// Qualifying cultivations by FarmToDo code; the no-operation record
	// (sleep_all_day) cannot be one.
	m_CultivationOperations = MembershipFromList(cfg_NoctuaCultivationOperations.value(),
		static_cast<int>(start), static_cast<int>(last_treatment), "NOCTUA_CULTIVATION_OPERATIONS");
	if (m_CultivationOperations[static_cast<std::size_t>(sleep_all_day)])
		throw std::invalid_argument("Noctua: NOCTUA_CULTIVATION_OPERATIONS cannot hold sleep_all_day");
	m_HostElementTypes = MembershipFromList(cfg_NoctuaHostElementTypes.value(),
		0, static_cast<int>(tole_Foobar), "NOCTUA_HOST_ELEMENT_TYPES");
	m_WaterCellSearchRadiusM = cfg_NoctuaWaterCellSearchRadius.value();
}

extern thread_local std::mt19937 g_generator;

// Deviation NOC-36: individual development rate of the soil stages, N(1, SD) per animal and stage (NO-45).
double Noctua_Base::DrawDevelopmentRateMultiplier()
{
	// SD 0 is the formal model's deterministic development: no draw, so the
	// random stream (and the run) is unchanged.
	if (m_DevelopmentRateSd <= 0.0) return 1.0;
	// One normal draw from the ALMaSS stream (as the photoperiod release,
	// NOC-13), held within 3 SD of the mean: Madge's limits span about 3.4-5
	// SD, so 3 SD on each side covers his observed range. The floor 0.05
	// only guards against a zero rate (unreachable at SD <= 0.3).
	// std::normal_distribution is implementation-defined, so GCC and MSVC
	// runs draw different values from the same stream (CR-1 F9); the
	// references are per platform (GDK-*), and byte identity across
	// compilers is not required.
	std::normal_distribution<double> rate(1.0, m_DevelopmentRateSd);
	return std::max(0.05, std::clamp(rate(g_generator),
		1.0 - 3.0 * m_DevelopmentRateSd, 1.0 + 3.0 * m_DevelopmentRateSd));
}

void Noctua_EggBatch::SetParameterValues()
{
	m_KillTemperature = cfg_NoctuaEggKillTemperature.value();
	m_DevelopmentCurve = DevelopmentCurveFromArray(cfg_NoctuaEggDevelopmentCurve.value(), "NOCTUA_EGG_DEVELOPMENT_LRF");
	m_DevelopmentCutoffC = cfg_NoctuaEggDevelopmentCutoff.value();
	m_ThermalSurvival = ThermalSurvivalFromArray(cfg_NoctuaEggThermalSurvival.value());
	m_EggMortality = {cfg_NoctuaEggBackgroundMortality.value()};
	// Egg pesticide overspray and response (package X3c, user decision X241):
	// Osmia egg copies under the NOCTUA_ names; the species' overspray
	// absorption and daily breakdown factor.
	m_EggPesticide = Pollinator::ImmaturePesticideParameters{};
	m_EggPesticide.threshold_based_response = cfg_NoctuaEggThresholdBasedPesticideResponse.value();
	m_EggPesticide.effect_probability = cfg_NoctuaEggPesticideProbability.value();
	m_EggPesticide.threshold_ng = cfg_NoctuaEggPesticideThreshold.value();
	m_EggPesticide.overspray_body_surface_m2 = cfg_NoctuaEggPesticideOversprayBodySurface.value();
	m_EggPesticide.absorption_rate_overspray = cfg_NoctuaPesticideAbsorptionRateOverspray.value();
	m_EggPesticide.decay_rate = cfg_NoctuaPesticideDecayRate.value();
	// Validate now, before any animal exists.
	Noctua::EggDailyMortalityProbability(10.0, m_EggMortality);
}

void Noctua_Larva::SetParameterValues()
{
	m_VegetationRemovalMortality = cfg_NoctuaLarvalVegetationRemovalMortality.value();
	m_CohortSplitInstar = cfg_NoctuaLarvalCohortSplitInstar.value();
	m_PupationParasitismMaximum = cfg_NoctuaPupationParasitismMaximum.value();
	m_LarvalMortality = {
		cfg_NoctuaLarvalBaselineMortality.value(),
		cfg_NoctuaLarvalDensityAlpha.value(),
		cfg_NoctuaLarvalDensityBeta.value(),
		static_cast<Noctua::DensityMortalityForm>(cfg_NoctuaLarvalDensityForm.value())};
	m_SoilStageBaselineMortality = cfg_NoctuaSoilStageBaselineMortality.value();
	m_CrowdingSizeAsymmetric = cfg_NoctuaLarvalCrowdingSizeAsymmetric.value();
	m_SoilStageWetEdgeMpa = cfg_NoctuaSoilStageWetEdge.value();
	if (!(m_SoilStageWetEdgeMpa >= 0.0))
		throw std::invalid_argument("Noctua: NOCTUA_SOIL_STAGE_WET_EDGE_MPA must not be negative");
	m_MoistureWetMaxInstar = cfg_NoctuaMoistureWetMaxInstar.value();
	if (m_MoistureWetMaxInstar < 0 || m_MoistureWetMaxInstar > 6)
		throw std::invalid_argument("Noctua: NOCTUA_MOISTURE_WET_MAX_INSTAR must lie in 0-6");
	// Validate the soil-stage record now, before any animal exists (moisture on only).
	if (m_Moisture && m_SoilStageWetEdgeMpa > 0.0)
		Noctua::MoistureDailySurvivalFactor(std::nullopt, MoistureResponse(Noctua::LarvalStage::Seventh));
	m_LarvalCold.reset();
	// An upper temperature below -100 °C means the cold-period rule is off.
	if (cfg_NoctuaLarvalColdUpperTemperature.value() > -100.0) {
		m_LarvalCold = Noctua::LarvalColdMortalityParameters{
			cfg_NoctuaLarvalColdUpperTemperature.value(),
			cfg_NoctuaLarvalColdDailyMortality.value()};
	}
	m_FeedingDevelopmentFraction = cfg_NoctuaFeedingDevelopmentFraction.value();
	m_DevelopmentCurve = DevelopmentCurveFromArray(cfg_NoctuaLarvalDevelopmentCurve.value(), "NOCTUA_LARVAL_DEVELOPMENT_LRF");
	m_DevelopmentCutoffC = cfg_NoctuaLarvalDevelopmentCutoff.value();
	m_ThermalSurvival = ThermalSurvivalFromArray(cfg_NoctuaLarvalThermalSurvival.value());
	m_PrepupalThresholdC = cfg_NoctuaPrepupalThreshold.value();
	m_PrepupalReleaseDayLengthH = cfg_NoctuaPrepupalReleaseDayLength.value();
	m_PrepupalReleaseSdH = cfg_NoctuaPrepupalReleaseSd.value();
	// Larval pesticide exposure (contact) and response (package X3): Osmia
	// copies under the NOCTUA_ names; the absorption is the species' sc.
	m_LarvalPesticide = Pollinator::ImmaturePesticideParameters{};
	m_LarvalPesticide.threshold_based_response = cfg_NoctuaLarvaThresholdBasedPesticideResponse.value();
	m_LarvalPesticide.effect_probability = cfg_NoctuaLarvaPesticideProbability.value();
	m_LarvalPesticide.threshold_ng = cfg_NoctuaLarvaPesticideThreshold.value();
	m_LarvalPesticide.contact_body_surface_m2 = cfg_NoctuaLarvaPesticideContactBodySurface.value();
	m_LarvalPesticide.absorption_rate_contact = cfg_NoctuaPesticideAbsorptionRateContact.value();
	// Overspray of surface larvae (user decision X240, h) and the daily
	// breakdown of the burden (user decision X240, e).
	m_LarvalPesticide.overspray_body_surface_m2 = cfg_NoctuaLarvaPesticideOversprayBodySurface.value();
	m_LarvalPesticide.absorption_rate_overspray = cfg_NoctuaPesticideAbsorptionRateOverspray.value();
	m_LarvalPesticide.decay_rate = cfg_NoctuaPesticideDecayRate.value();
	m_LarvalLeafIntakeM2 = cfg_NoctuaLarvalLeafIntake.value();
	if (!(m_LarvalLeafIntakeM2 >= 0.0))
		throw std::invalid_argument("Noctua: NOCTUA_PPP_LARVAL_LEAF_INTAKE must not be negative");
	if (!(m_SoilStageBaselineMortality >= 0.0 && m_SoilStageBaselineMortality <= 1.0))
		throw std::invalid_argument("Noctua: NOCTUA_SOIL_STAGE_BASELINE_MORTALITY must lie in [0, 1]");
	// Validate now, before any animal exists.
	Noctua::DensityDailyMortalityProbability(0.0, m_LarvalMortality);
}

void Noctua_Pupa::SetParameterValues()
{
	m_DevelopmentCurve = DevelopmentCurveFromArray(cfg_NoctuaPupalDevelopmentCurve.value(), "NOCTUA_PUPAL_DEVELOPMENT_LRF");
	m_DevelopmentCutoffC = cfg_NoctuaPupalDevelopmentCutoff.value();
	{
		const auto edges = cfg_NoctuaPupalMortalityBandEdges.value();
		m_MortalityBandEdgesC = {edges.at(0), edges.at(1), edges.at(2)};
		if (!(m_MortalityBandEdgesC[0] > m_MortalityBandEdgesC[1] && m_MortalityBandEdgesC[1] > m_MortalityBandEdgesC[2]))
			throw std::invalid_argument("Noctua: NOCTUA_PUPAL_MORTALITY_BAND_EDGES_C must descend");
	}
	m_PupalMortality = {
		cfg_NoctuaPupalMortalityAboveZero.value(),
		cfg_NoctuaPupalMortalityZeroToMinusFive.value(),
		cfg_NoctuaPupalMortalityMinusFiveToMinusTen.value(),
		cfg_NoctuaPupalMortalityBelowMinusTen.value()};
	// Validate now (all bands, and non-decreasing towards the cold), before any animal exists.
	Noctua::PupalDailyMortalityProbability(10.0, m_PupalMortality);
	m_FemaleFraction = cfg_NoctuaFemaleFraction.value();
	Noctua::ValidateFemaleProbability(m_FemaleFraction);
	// The pupa in the soil takes no route (no body surfaces); the burden it
	// carries from the larva breaks down daily (user decision X240, e-f) and
	// is tested by the pupal death test (user decision X241; Osmia egg copies).
	m_PupalPesticide = Pollinator::ImmaturePesticideParameters{};
	m_PupalPesticide.threshold_based_response = cfg_NoctuaPupaThresholdBasedPesticideResponse.value();
	m_PupalPesticide.effect_probability = cfg_NoctuaPupaPesticideProbability.value();
	m_PupalPesticide.threshold_ng = cfg_NoctuaPupaPesticideThreshold.value();
	m_PupalPesticide.decay_rate = cfg_NoctuaPesticideDecayRate.value();
}

Noctua_Base::Noctua_Base(const int x, const int y, Landscape* const landscape,
	Noctua_Population_Manager* const manager) : TAnimalToxicity(x, y, landscape)
{
	if (!manager) throw std::invalid_argument("Noctua animal requires its population manager");
	m_OurPopulationManager = manager;
	m_NoctuaState = NoctuaState::Initial;
}

int Noctua_Base::WhatState()
{
	return static_cast<int>(m_NoctuaState);
}

bool Noctua_Base::CanProcessDay() const
{
	return !m_StepDone && m_CurrentStateNo != -1;
}

void Noctua_Base::BeginStep()
{
	if (m_CurrentStateNo == -1) return;
	// Onset of winter (formal model p. 21): only eggs die (X18/X19).
	if (Noctua::WinterOnsetMortalityOccurs(WinterStage(), m_OurLandscape->SupplyDayInYear())) {
		KillThis();
		return;
	}
	// Today's farm operations at this cell (the landscape has executed them).
	for (const FarmToDo event : m_OurPopulationManager->FarmTreatmentsAt(m_Location_x, m_Location_y))
		if (OnFarmEvent(event)) break;
}

// Deviation NOC-10: soil cultivation kills with a chance (0.99), not 100% (X17).
bool Noctua_Base::OnFarmEvent(const FarmToDo event)
{
	if (Noctua::ClassifyCultivationTreatment(event) != Noctua::CultivationTreatment::QualifyingCultivation)
		return false; // not a soil cultivation (unresolved operations are ignored, X17)
	if (Noctua::MortalityOccurs(m_CultivationMortality, g_rand_uni_fnc())) KillThis();
	return true;
}

void Noctua_Base::SetCarriedDayFraction(const double share)
{
	if (!(share >= 0.0 && share <= 1.0))
		throw std::invalid_argument("Noctua: a carried share of a day must lie in [0, 1]");
	m_CarriedDayFraction = share;
}

double Noctua_Base::TakeCarriedDayFraction()
{
	const double share = m_CarriedDayFraction;
	m_CarriedDayFraction = 0.0;
	return share;
}

void Noctua_Base::MarkMoistureAssessedToday()
{
	m_MoistureAssessedDay = static_cast<int>(m_OurPopulationManager->CompletedDays());
}

double Noctua_Base::MoistureSurvival(const Noctua::MoistureSurvivalParameters& parameters)
{
	const int today = static_cast<int>(m_OurPopulationManager->CompletedDays());
	if (m_MoistureAssessedDay == today) return 1.0;
	m_MoistureAssessedDay = today;
	// The landscape suction read on Singh's laboratory scale (x k, NO-34; 1:1 by default).
	return Noctua::MoistureDailySurvivalFactor(
		m_SoilSuctionScale * m_OurPopulationManager->SoilSuctionAt(m_Location_x, m_Location_y), parameters).value();
}

NoctuaState Noctua_Base::st_Dying()
{
	KillThis();
	return NoctuaState::Die;
}

NoctuaState Noctua_Base::st_Removing()
{
	KillThis();
	return NoctuaState::Remove;
}

void Noctua_Base::PassPesticideTo(Noctua_Base* const successor)
{
	// The same individual in its next stage keeps its body burden (user
	// decisions X240, f, and X241). nullptr: no successor was created.
	if (successor) m_PesticideResponse.PassOn(*this, *successor, &successor->m_PesticideResponse);
}

void Noctua_Base::PassPesticideTo(Noctua_Female* const female)
{
	if (female) m_PesticideResponse.PassOn(*this, *female, nullptr);
}

// ---------------------------------------------------------------------------
// Egg batch (N-14). Deviation NOC-31: one object per laid batch with a count.
// ---------------------------------------------------------------------------

Noctua_EggBatch::Noctua_EggBatch(const int x, const int y, Landscape* const landscape,
	Noctua_Population_Manager* const manager, const double progress, const int eggs)
	: Noctua_Base(x, y, landscape, manager), m_Progress(progress), m_EggCount(eggs)
{
	Noctua::ValidateDevelopmentProgress(progress);
	if (eggs < 1) throw std::invalid_argument("Noctua egg batch needs at least one egg");
}

void Noctua_EggBatch::Step()
{
	if (!CanProcessDay()) return;
	switch (m_NoctuaState) {
	case NoctuaState::Initial:
		// Initialisation pass, followed by one daily pass in ALMaSS.
		m_NoctuaState = NoctuaState::Develop;
		return;
	case NoctuaState::Develop:
		m_NoctuaState = st_Develop();
		break;
	default:
		break;
	}
	m_StepDone = true;
}

// Deviation NOC-10: soil cultivation kills with a chance (0.99), not 100% (X17);
// for a batch, each egg independently (NOC-31).
bool Noctua_EggBatch::OnFarmEvent(const FarmToDo event)
{
	if (Noctua::ClassifyCultivationTreatment(event) != Noctua::CultivationTreatment::QualifyingCultivation)
		return false; // not a soil cultivation (unresolved operations are ignored, X17)
	if (!RemoveEggs(Noctua::BinomialDraw(m_EggCount, m_CultivationMortality, g_rand_uni_fnc()))) KillThis();
	return true;
}

bool Noctua_EggBatch::RemoveEggs(const int deaths)
{
	if (deaths < 0 || deaths > m_EggCount) throw std::logic_error("Noctua egg deaths outside the batch");
	m_EggCount -= deaths;
	return m_EggCount > 0;
}

NoctuaState Noctua_EggBatch::st_Develop()
{
	// Pesticide first (engine on only; package X3c), before the day's other
	// mortality, as Osmia tests its egg in BeginStep().
	if (!RemoveEggs(PesticideDeaths())) return st_Dying();
	// Deviation NOC-02: MinT (-10 °C) kills eggs only (X170).
	// A night below MinT kills every egg of the batch (formal model p. 21; X170).
	if (m_OurPopulationManager->MinimumTemperature() < m_KillTemperature) return st_Dying();
	// Mortality is assessed before development (X21).
	if (!RemoveEggs(DeathsToday())) return st_Dying();
	// The batch's eggs share place and temperature, so they develop together.
	const double increment = Noctua::EggDevelopmentIncrement(m_OurPopulationManager->DailyTemperature());
	const double before = m_Progress;
	if (Noctua::AdvanceStageDevelopment(m_Progress, increment)) {
		// Stage-day rule (SD-1): today was the egg's day; the larvae first
		// act tomorrow and are credited the share of today the eggs did not need.
		m_SurplusDayFraction = Noctua::SurplusDayFraction(before, m_Progress, increment);
		return st_Hatch();
	}
	return NoctuaState::Develop;
}

int Noctua_EggBatch::DeathsToday()
{
	double probability = Noctua::EggDailyMortalityProbability(
		m_OurPopulationManager->DailyTemperature(), m_EggMortality);
	// Egg moisture survival (formal model p. 21, Eq. 9): Singh (1956) did not
	// report eggs, so they take the larval response (X170), when moisture
	// mortality is enabled. One soil reading for the batch: its eggs share the cell.
	if (m_Moisture)
		probability = Noctua::CombineDailyMortalityWithSurvival(probability,
			MoistureSurvival(m_Moisture->developing_larvae));
	// Each egg dies with this probability, independently: a binomial number (NOC-31).
	return Noctua::BinomialDraw(m_EggCount, probability, g_rand_uni_fnc());
}

int Noctua_EggBatch::PesticideDeaths()
{
	// Start of the batch's day: the burden breaks down (user decision X240, e).
	// False with the engine off (no read, no draw) or if already started today.
	if (m_PesticideResponse.StartDay(*this, m_EggPesticide, m_OurPopulationManager->CompletedDays()))
		// Overspray of eggs on a plant in an element sprayed today (formal
		// model p. 18: "any moth life stage present ... not in the soil";
		// user decision X241). Eggs do not feed: no contact or oral route.
		// The batch carries the burden of one egg: each egg gets the same dose.
		m_PesticideResponse.TakeOverspray(*this, m_EggPesticide);
	// The shared test (Osmia egg rule) makes one draw for one animal. For a
	// batch it is asked with certain effect, which answers only whether
	// today's burden is a new exposure above the threshold (it spends that
	// exposure as for an individual); then each egg dies with the egg
	// probability NOCTUA_PPP_EGG_PROB, a binomial number of the batch (NOC-31).
	Pollinator::ImmaturePesticideParameters exposure_test = m_EggPesticide;
	exposure_test.effect_probability = 1.0;
	if (!m_PesticideResponse.KillsToday(*this, exposure_test)) return 0;
	const int deaths = Noctua::BinomialDraw(m_EggCount, m_EggPesticide.effect_probability, g_rand_uni_fnc());
	// Counted for the phenology output (egg_pesticide_deaths; X3c).
	m_OurPopulationManager->RecordPesticideDeath(NoctuaLifeStage::Egg, deaths);
	return deaths;
}

NoctuaState Noctua_EggBatch::st_Hatch()
{
	// The batch hatches as one larval cohort of first instars (N-18; NOC-32),
	// or, with cohorts off (split instar 1), as individual larvae. The larvae
	// carry the egg's pesticide burden (user decisions X240, f, and X241);
	// the egg's tests are taken over (as Scripta and Pieris).
	// The larvae are created already stepped (stage-day rule, SD-1).
	if (Noctua_Larva::m_CohortSplitInstar > 1)
		PassPesticideTo(m_OurPopulationManager->HatchLarvae(m_Location_x, m_Location_y, m_EggCount,
			m_SurplusDayFraction));
	else
		for (int i = 0; i < m_EggCount; ++i)
			PassPesticideTo(m_OurPopulationManager->HatchLarvae(m_Location_x, m_Location_y, 1,
				m_SurplusDayFraction));
	return st_Removing();
}

// ---------------------------------------------------------------------------
// Larva
// ---------------------------------------------------------------------------

Noctua_Larva::Noctua_Larva(const int x, const int y, Landscape* const landscape,
	Noctua_Population_Manager* const manager, const Noctua::LarvalDevelopmentState development,
	const int count)
	: Noctua_Base(x, y, landscape, manager), m_Count(count), m_Development(development)
{
	Noctua::ValidateLarvalDevelopmentState(development);
	if (count < 1) throw std::invalid_argument("Noctua larva needs a count of at least one");
}

// ---- Larval cohorts (N-18; deviation NOC-32) ----

void Noctua_Larva::SetHostIds(const std::uint64_t first, const int block)
{
	if (block != m_Count) throw std::logic_error("Noctua larval identity block must match the count");
	m_HostId = first;
	// A cohort keeps one flag per member of its block; an individual keeps none.
	m_Members.assign(block > 1 ? static_cast<std::size_t>(block) : 0, true);
}

bool Noctua_Larva::HasMember(const std::uint64_t id) const
{
	if (!IsCohort()) return id == m_HostId;
	return id >= m_HostId && id - m_HostId < m_Members.size() && m_Members[id - m_HostId];
}

std::vector<std::uint64_t> Noctua_Larva::MemberIds() const
{
	if (!IsCohort()) return {m_HostId};
	std::vector<std::uint64_t> ids;
	ids.reserve(static_cast<std::size_t>(m_Count));
	for (std::size_t i = 0; i < m_Members.size(); ++i)
		if (m_Members[i]) ids.push_back(m_HostId + i);
	return ids;
}

bool Noctua_Larva::RemoveMember(const std::uint64_t id)
{
	if (!HasMember(id)) throw std::logic_error("Noctua larva has no such member");
	if (IsCohort()) m_Members[id - m_HostId] = false;
	--m_Count;
	return m_Count > 0;
}

bool Noctua_Larva::RemoveDeaths(int deaths)
{
	if (deaths < 0 || deaths > m_Count) throw std::logic_error("Noctua larval deaths outside the count");
	m_Count -= deaths;
	// The members are alike, so which ones die does not matter: the highest
	// live identities are cleared.
	for (std::size_t i = m_Members.size(); deaths > 0 && i-- > 0;)
		if (m_Members[i]) { m_Members[i] = false; --deaths; }
	return m_Count > 0;
}

int Noctua_Larva::Deaths(const double probability)
{
	// An individual keeps the strict draw < probability of Noctua::MortalityOccurs;
	// a cohort draws its deaths at once (same distribution as one draw per member).
	if (!IsCohort()) return Noctua::MortalityOccurs(probability, g_rand_uni_fnc()) ? 1 : 0;
	return Noctua::BinomialDraw(m_Count, probability, g_rand_uni_fnc());
}

// Deviation NOC-10 (0.99 per animal), per member for a cohort (NOC-32).
bool Noctua_Larva::OnFarmEvent(const FarmToDo event)
{
	if (!IsCohort()) return Noctua_Base::OnFarmEvent(event);
	if (Noctua::ClassifyCultivationTreatment(event) != Noctua::CultivationTreatment::QualifyingCultivation)
		return false;
	if (!RemoveDeaths(Noctua::BinomialDraw(m_Count, m_CultivationMortality, g_rand_uni_fnc()))) KillThis();
	return true;
}

void Noctua_Larva::CopyStateTo(Noctua_Larva& individual) const
{
	// The member was part of this object until now: same day, same burden.
	individual.m_NoctuaState = m_NoctuaState;
	individual.m_MoistureAssessedDay = m_MoistureAssessedDay;
	individual.SetStepDone(GetStepDone());
	individual.m_CarriedDayFraction = m_CarriedDayFraction; // 0 unless split before its first developing day
	individual.m_EnteredSeventhInstar = m_EnteredSeventhInstar; // N8 output mark (NO-42)
	if (Pollinator::ImmaturePesticideResponse::EngineOn()) {
		individual.copyPesticide(const_cast<Noctua_Larva*>(this));
		individual.m_PesticideResponse = m_PesticideResponse; // not a stage change: no new test
	}
}

NoctuaState Noctua_Larva::st_SplitCohort()
{
	// The cohort has had today's step. Its members become individuals at the
	// start of the next day (the manager's DoFirst(): a list cannot gain
	// animals while it is being stepped); until then it stays one object.
	m_OurPopulationManager->RequestCohortSplit(*this);
	return Stage() == Noctua::LarvalStage::Prepupa ? NoctuaState::Dormant : NoctuaState::Develop;
}

void Noctua_Larva::SplitIntoIndividuals()
{
	// Every live member becomes an individual larva with its own identity,
	// today's state and burden; then the cohort object goes.
	// Called before today's steps (DoFirst): the individuals step today.
	for (const std::uint64_t id : MemberIds())
		m_OurPopulationManager->CreateIndividualFromCohort(*this, id)->SetStepDone(false);
	m_Count = 0;
	KillThis(); // leaves the host register as a cohort (its block)
	m_Members.clear();
}

void Noctua_Larva::Step()
{
	if (!CanProcessDay()) return;
	switch (m_NoctuaState) {
	case NoctuaState::Initial:
		// Initialisation pass: a founder or a pupating-age larva may already be a prepupa.
		m_NoctuaState = Stage() == Noctua::LarvalStage::Prepupa
			? NoctuaState::Dormant : NoctuaState::Develop;
		return;
	case NoctuaState::Develop:
		m_NoctuaState = st_Develop();
		break;
	case NoctuaState::Dormant:
		m_NoctuaState = st_Dormant();
		break;
	default:
		break;
	}
	m_StepDone = true;
}

// Deviation NOC-07: vegetation removal kills surface larvae with a chance, not certainly (X170, N-17).
int Noctua_Larva::VegetationRemovalDeaths()
{
	// Instar 7 and the prepupa live in the soil (formal model p. 10).
	const auto stage = m_Development.stage;
	if (stage == Noctua::LarvalStage::Seventh || stage == Noctua::LarvalStage::Prepupa) return 0;
	if (m_VegetationRemovalMortality <= 0.0) return 0; // no draw
	if (!m_OurPopulationManager->VegetationRemovedToday(m_Location_x, m_Location_y)) return 0;
	return Deaths(m_VegetationRemovalMortality);
}

// Deviation NOC-25: Eq. 3 crowding acts on the surface instars 1-6 only; instar 7 and the prepupa take their own m0 alone (NO-58, NO-64).
int Noctua_Larva::DeathsToday()
{
	// Eq. 3 (formal model p. 17) stands for the losses that rise with
	// crowding: transmissible disease and cannibalism among larvae (pp.
	// 16-17). The formal model does not say which stages it covers. Instars
	// 1-6 feed together at the soil surface at night, where they meet; instar
	// 7 and the prepupa lie singly in the soil (p. 10) and stop feeding, so
	// they do not meet the crowd. For them d is taken as 0, so Eq. 3 gives
	// m(0) = m0, the density-independent rate, and the crowding term is
	// skipped (user decision Q-NO-46c, L-155; NO-58). Without this the soil
	// stages kept dying of the crowding of the overwintering stock all winter
	// (0.68-0.78 of their hazard, NO-46), and survival from instar 7 to the
	// adult was 0.27 against 0.6-0.7 (pattern N8; Sherlock 1983). They still
	// count in the census d of the surface larvae (NOC-25).
	// The soil stages also have their own m0 (NOCTUA_SOIL_STAGE_BASELINE_
	// MORTALITY, 0.00015 a day since NO-85 against 0.001 at the surface; user
	// decisions Q-NO-63a, L-180, NO-64 and Q-NO-80b, NO-80): background death in the soil cannot be
	// measured, and at the surface rate it was the largest single loss
	// between instar 7 and the adult (NO-63), which kept survival over that
	// span (pattern N8) below the 0.6-0.7 of Sherlock (1983).
	const auto stage = Stage();
	const bool in_soil = stage == Noctua::LarvalStage::Seventh || stage == Noctua::LarvalStage::Prepupa;
	const double temperature = m_OurPopulationManager->DailyTemperature();
	// Deviation NOC-45: NOCTUA_LARVAL_CROWDING_SIZE_ASYMMETRIC (NO-83; on by
	// default since NO-85, user Q-NO-84a). With it on, d counts only the surface larvae of
	// the polygon at least as far developed as this one (the larva reads its
	// own progress, unchanged since the census because mortality comes before
	// growth): younger, smaller larvae do not crowd it, by analogy with
	// size-structured cannibalism in other noctuids [Unsupported by
	// literature for N. pronuba]. The within-day form then reads this d as the
	// density that falls through the day; see NOC-45 for the approximation.
	double density = 0.0;
	if (!in_soil)
		density = m_CrowdingSizeAsymmetric
			? m_OurPopulationManager->SurfaceLarvalDensityAtLeastAsDevelopedPer100SquareMetresAt(
				m_Location_x, m_Location_y, m_Development.progress)
			: m_OurPopulationManager->LarvalDensityPer100SquareMetresAt(m_Location_x, m_Location_y);
	Noctua::DensityMortalityParameters mortality = m_LarvalMortality;
	if (in_soil) mortality.baseline_daily_probability = m_SoilStageBaselineMortality;
	double probability = m_LarvalCold
		? Noctua::LarvalColdPeriodMortalityProbability(stage, temperature, density, mortality, *m_LarvalCold)
		: Noctua::LarvalDailyMortalityProbability(stage, temperature, density, mortality);
	if (m_Moisture) {
		// The stage's soil-moisture record: surface instars the larval one,
		// the soil stages their own when NOCTUA_SOIL_STAGE_WET_EDGE_MPA is on
		// (NO-70), see MoistureResponse().
		const double survival = MoistureSurvival(MoistureResponse(stage));
		probability = Noctua::CombineDailyMortalityWithSurvival(probability, survival);
		// Output only (pattern M1, NO-32): the expected moisture loss of young
		// larvae (instars 1-3), filed as wet or dry by the side of the neutral
		// plateau; no draw, nothing read back.
		if (survival < 1.0 && (stage == Noctua::LarvalStage::First || stage == Noctua::LarvalStage::Second
				|| stage == Noctua::LarvalStage::Third))
			m_OurPopulationManager->RecordYoungLarvalMoistureLoss(Count() * (1.0 - survival),
				m_SoilSuctionScale * m_OurPopulationManager->SoilSuctionAt(m_Location_x, m_Location_y)
					< m_Moisture->developing_larvae.wet_edge_mpa);
	}
	return Deaths(probability);
}

Noctua::MoistureSurvivalParameters Noctua_Larva::MoistureResponse(const Noctua::LarvalStage stage)
{
	const bool in_soil = stage == Noctua::LarvalStage::Seventh || stage == Noctua::LarvalStage::Prepupa;
	// NO-70 key (on at 0.001 MPa by default since NO-85, user Q-NO-84a;
	// Deviation NOC-11): both soil stages read wetness against their own wet
	// edge, with the prepupal hazards and the larval dry edge, so the surface
	// wet limit (0.01 MPa, 0.02 per day since NO-85) does not touch the soil
	// winter, which keeps the X27 response (0.001 MPa, 0.01 per day).
	if (in_soil && m_SoilStageWetEdgeMpa > 0.0)
		return {m_SoilStageWetEdgeMpa, m_Moisture->developing_larvae.dry_edge_mpa,
			m_Moisture->prepupae.wet_hazard_per_day, m_Moisture->prepupae.dry_hazard_per_day};
	// Off: the rule of X26. The prepupa takes the larval edges with its own
	// hazards; instar 7 and the surface instars take the larval record.
	if (stage == Noctua::LarvalStage::Prepupa) return Noctua::PrepupalMoistureParameters(*m_Moisture);
	// NO-91 key (Deviation NOC-11): wet-soil deaths are documented for young
	// cutworms only (Esbjerg et al. 1986; Bowden et al. 1983). A surface
	// instar above NOCTUA_MOISTURE_WET_MAX_INSTAR keeps the edges and the dry
	// hazard but takes no wet hazard. Instar 7 is a soil stage and is not
	// touched here. Default 6: every surface instar keeps the wet hazard.
	const int instar = static_cast<int>(stage) + 1; // First = instar 1
	if (stage != Noctua::LarvalStage::Seventh && instar > m_MoistureWetMaxInstar) {
		Noctua::MoistureSurvivalParameters older = m_Moisture->developing_larvae;
		older.wet_hazard_per_day = 0.0;
		return older;
	}
	return m_Moisture->developing_larvae;
}

void Noctua_Larva::KillThis()
{
	// An individual leaves the host register by its identity, a cohort by its block.
	if (IsCohort()) m_OurPopulationManager->ForgetCohort(m_HostId);
	else m_OurPopulationManager->ForgetHost(m_HostId);
	TAnimal::KillThis();
}

double Noctua_Larva::LarvalLeafIntakeM2()
{
	return m_LarvalLeafIntakeM2;
}

// Deviation NOC-23: instars 1-6 oversprayed (assumed active when spraying), contact and leaf intake above 6 °C, leaf dose deferred (X240).
int Noctua_Larva::PesticideDeaths()
{
	if (!Pollinator::ImmaturePesticideResponse::EngineOn()) return 0; // no read, no draw
	// Start of the larva's day: the burden breaks down (user decision X240,
	// e); false if this individual has already started today.
	if (m_PesticideResponse.StartDay(*this, m_LarvalPesticide, m_OurPopulationManager->CompletedDays())) {
		// Instar 7 and the prepupa are in the soil (formal model p. 10) and
		// take no route; instars 1-6 live at the surface.
		const auto stage = m_Development.stage;
		const bool at_surface = stage != Noctua::LarvalStage::Seventh && stage != Noctua::LarvalStage::Prepupa;
		// Overspray of larvae "not in the soil" (p. 19, Eq. 6). User decision
		// X240: assumed active when spraying occurs, so a surface larva is
		// oversprayed whenever its element is sprayed today.
		if (at_surface) m_PesticideResponse.TakeOverspray(*this, m_LarvalPesticide);
		// Formal model p. 10: instars 1-6 feed above ground at night when the
		// temperature is above a thermal minimum, which is the larval
		// developmental minimum, 6 °C daily mean (user decision X240, d): a
		// day on which larval development advances. Such a larva takes the
		// plant-surface residue by contact (p. 18, Eq. 5) and the leaf residue
		// it eats (p. 18, P_I of Eq. 4; user decision X240, g; amount deferred, 0 by
		// default).
		const bool feeds_at_surface = at_surface
			&& Noctua::LarvalDevelopmentIncrement(m_OurPopulationManager->DailyTemperature()) > 0.0;
		if (feeds_at_surface) {
			m_PesticideResponse.TakeContact(*this, m_LarvalPesticide);
			m_PesticideResponse.TakeLeafIntake(*this, LarvalLeafIntakeM2());
		}
	}
	int deaths = 0;
	if (!IsCohort()) {
		if (!m_PesticideResponse.KillsToday(*this, m_LarvalPesticide)) return 0;
		deaths = 1;
	}
	else {
		// A cohort's members carry the same burden: the shared test, asked
		// with certain effect, says whether it is a new exposure above the
		// threshold; then each member dies at NOCTUA_PPP_LARVA_PROB (NOC-32, as NOC-31).
		Pollinator::ImmaturePesticideParameters exposure_test = m_LarvalPesticide;
		exposure_test.effect_probability = 1.0;
		if (!m_PesticideResponse.KillsToday(*this, exposure_test)) return 0;
		deaths = Noctua::BinomialDraw(m_Count, m_LarvalPesticide.effect_probability, g_rand_uni_fnc());
	}
	// Counted for the phenology output (user decision X240, i).
	m_OurPopulationManager->RecordPesticideDeath(NoctuaLifeStage::Larva, deaths);
	return deaths;
}

NoctuaState Noctua_Larva::st_Develop()
{
	// Pesticide first (engine on only; package X3), as Osmia tests its egg
	// before the day's other mortality.
	if (!RemoveDeaths(PesticideDeaths())) return st_Dying();
	// Mortality precedes growth, including on cold days.
	if (!RemoveDeaths(VegetationRemovalDeaths())) return st_Dying();
	if (!RemoveDeaths(DeathsToday())) return st_Dying();
	// An interacting population may slow this larva's development (external
	// factor set through the host interface; 1 otherwise).
	// The larva's own rate multiplier (instar 7 on, individuals only; NOC-36).
	// A hatchling's first developing day also counts the share of its hatch
	// day carried from the egg (stage-day rule, SD-1; weight 1 + share).
	const double increment = Noctua::LarvalDevelopmentIncrement(m_OurPopulationManager->DailyTemperature())
		* m_OurPopulationManager->ExternalDevelopmentMultiplier(m_HostId) * DevelopmentRateMultiplier()
		* (1.0 + TakeCarriedDayFraction());
	const auto outcome = Noctua::AdvanceLarvalDevelopment(m_Development, increment);
	// Pattern N8 (output only, NO-42): count the members entering the last
	// (7th) feeding instar today, and mark them, so that the adults they
	// produce can be counted at emergence. Survival from instar 7 to the
	// adult is compared with 0.6-0.7 (Sherlock 1983, Agrotis segetum; user
	// decision N-8). No draw and nothing read back: the run is unchanged.
	if (outcome == Noctua::LarvalDevelopmentOutcome::AdvanceInstar
		&& m_Development.stage == Noctua::LarvalStage::Seventh) {
		m_EnteredSeventhInstar = true;
		m_OurPopulationManager->RecordSeventhInstarEntries(m_Count);
	}
	// Deviation NOC-32: a cohort becomes individuals at the split instar (N-18).
	if (IsCohort() && static_cast<int>(m_Development.stage) + 1 >= m_CohortSplitInstar)
		return st_SplitCohort();
	if (outcome == Noctua::LarvalDevelopmentOutcome::EnterPrepupa)
		return NoctuaState::Dormant; // no release check on the day of entry
	return NoctuaState::Develop;
}

// Deviation NOC-36: individual development rate from instar 7 on (NO-45).
double Noctua_Larva::DevelopmentRateMultiplier()
{
	// Instars 1-6 and cohorts develop at the curve's rate: a cohort's members
	// share cell, temperature and development (NOC-32), and Madge's limits are
	// of whole larval durations, so the variation is placed on the solitary
	// soil stages, where the model's emergence spread collapses (NO-45: the
	// prepupae wait together below 8 °C and pupate within a few days).
	if (IsCohort() || Stage() < Noctua::LarvalStage::Seventh) return 1.0;
	if (!m_DevelopmentRateDrawn) {
		m_DevelopmentRateMultiplier = DrawDevelopmentRateMultiplier();
		m_DevelopmentRateDrawn = true;
	}
	return m_DevelopmentRateMultiplier;
}

NoctuaState Noctua_Larva::st_Dormant()
{
	// Pesticide first (engine on only): the prepupa in the soil takes no
	// route, but its burden breaks down daily (user decision X240, e).
	if (!RemoveDeaths(PesticideDeaths())) return st_Dying();
	// Mortality precedes prepupal release, including on cold days. (A
	// prepupa is always an individual: cohorts split by instar 7.)
	if (!RemoveDeaths(VegetationRemovalDeaths())) return st_Dying();
	if (!RemoveDeaths(DeathsToday())) return st_Dying();
	// Deviation NOC-39: prepupal diapause ended by day length (NO-50; off at 0).
	// Madge (1962, p. 268) found the prepupa in diapause from early January
	// to mid-May. With the key on, the prepupa stays in diapause (no
	// development, whatever the temperature) until the first day on which
	// the day length reaches NOCTUA_PREPUPAL_RELEASE_DAYLENGTH_H; then it is
	// released for good. A prepupa formed in autumn, when days are shorter
	// than the value, waits to the spring day on which it is first reached;
	// one formed in early summer is released at once. The cue is a corn-borer
	// analogy (McLeod & Beck 1963) and the value a fitting value.
	// Deviation NOC-39 (NO-67): the prepupa's own release day length, drawn
	// once on its first dormant day. With NOCTUA_PREPUPAL_RELEASE_SD_H at 0
	// it is the site value and no random number is drawn (the model before
	// NO-67). Otherwise (default 1.0 h since NO-68, user Q-NO-67a) the offset N(0, SD) is held within 2 SD
	// (no prepupa far outside the population's switching range) and the
	// value at most the site's longest day, so every prepupa is released by
	// midsummer even where the long tail would never be reached. The draw
	// comes before the instar-7 rate multiplier of a founder (asked for
	// below), as in the NO-66 screen.
	// Deviation NOC-42 (NO-68, documented limitation): the release here and
	// the 8 °C prepupal hold below set the leading edge of emergence. The
	// first moths caught in light traps still come about 15 d before the
	// model's early females in Denmark and about 4 weeks at Rothamsted; the
	// leading edge is scored on count-weighted catch quantiles with a 5 d
	// protandry allowance, and first-night dates are diagnostics only.
	if (!m_PrepupalReleaseDrawn) {
		m_PrepupalReleaseDrawn = true;
		m_OwnReleaseDayLengthH = m_PrepupalReleaseDayLengthH;
		if (m_PrepupalReleaseSdH > 0.0 && m_PrepupalReleaseDayLengthH > 0.0) {
			std::normal_distribution<double> offset(0.0, m_PrepupalReleaseSdH);
			m_OwnReleaseDayLengthH = std::min(m_OurPopulationManager->LongestDayLengthHours(),
				m_PrepupalReleaseDayLengthH + std::clamp(offset(g_generator),
					-2.0 * m_PrepupalReleaseSdH, 2.0 * m_PrepupalReleaseSdH));
		}
	}
	if (!m_PrepupalReleased
		&& (m_OwnReleaseDayLengthH <= 0.0
			|| m_OurPopulationManager->DayLengthHours() >= m_OwnReleaseDayLengthH))
		m_PrepupalReleased = true;
	// Prepupal development uses the same total-development units, but is zero
	// at or below 8 °C, so the prepupa stays arrested over winter (X50), and
	// zero while it is in diapause (above).
	// The prepupa's own rate multiplier scales the increment (NOC-36); it
	// cannot make a zero increment positive, so the 8 °C arrest is kept. It is
	// asked for on every day, released or not, so its random draw comes on
	// the prepupa's first day, as without the diapause.
	const double increment = m_PrepupalReleased
		? Noctua::PrepupalDevelopmentIncrement(m_OurPopulationManager->DailyTemperature()) : 0.0;
	const double before = m_Development.progress;
	const double own_increment = increment * DevelopmentRateMultiplier();
	if (Noctua::AdvancePrepupalDevelopment(m_Development, own_increment)
		&& !m_PupationArrested) { // an externally arrested larva does not pupate (X171)
		// Stage-day rule (SD-1): the pupa first acts tomorrow, credited the
		// share of today the prepupa did not need.
		m_SurplusDayFraction = Noctua::SurplusDayFraction(before, m_Development.progress, own_increment);
		return st_Pupate();
	}
	return NoctuaState::Dormant;
}

NoctuaState Noctua_Larva::st_Pupate()
{
	// Parasitism stand-in (user decision Q-NO-32b, L-114): the prepupa dies at
	// pupation with this year's parasitism probability, drawn by the manager
	// uniform in [0, NOCTUA_PUPATION_PARASITISM_MAX] on the year's first day.
	// No draw when the probability is 0 (off).
	// Deviation NOC-34: random annual parasitism U(0, 0.15) at pupation (Q-NO-32b, NO-34).
	const double parasitism = m_OurPopulationManager->PupationParasitismToday();
	if (parasitism > 0.0 && g_rand_uni_fnc() < parasitism) {
		m_OurPopulationManager->RecordPupationParasitism();
		return st_Dying();
	}
	// The pupa carries the larva's pesticide burden (user decision X240, f).
	// The burden is new to the pupa, which tests it once against its own
	// threshold (user decision X241; every successor since D26, X258).
	// Created already stepped: it first acts tomorrow (stage-day rule, SD-1).
	Noctua_Pupa* const pupa = m_OurPopulationManager->Pupate(m_Location_x, m_Location_y, m_SurplusDayFraction);
	// N8 output mark (NO-42): the pupa remembers whether this larva entered
	// instar 7 in the run (founders start as prepupae and did not).
	pupa->SetFromSeventhInstar(m_EnteredSeventhInstar);
	PassPesticideTo(pupa);
	return st_Removing();
}

// ---------------------------------------------------------------------------
// Pupa
// ---------------------------------------------------------------------------

Noctua_Pupa::Noctua_Pupa(const int x, const int y, Landscape* const landscape,
	Noctua_Population_Manager* const manager, const double progress)
	: Noctua_Base(x, y, landscape, manager), m_Progress(progress)
{
	Noctua::ValidateDevelopmentProgress(progress);
}

void Noctua_Pupa::Step()
{
	if (!CanProcessDay()) return;
	switch (m_NoctuaState) {
	case NoctuaState::Initial:
		// Initialisation pass, followed by one daily pass in ALMaSS.
		m_NoctuaState = NoctuaState::Develop;
		return;
	case NoctuaState::Develop:
		m_NoctuaState = st_Develop();
		break;
	default:
		break;
	}
	m_StepDone = true;
}

NoctuaState Noctua_Pupa::st_Develop()
{
	// Pesticide first (engine on only; packages X3b, X3c), before the day's
	// other mortality.
	if (DiesOfPesticide()) return st_Dying();
	if (DiesToday()) return st_Dying();
	// The pupa's own rate multiplier (NOC-36), drawn on its first developing
	// day (after that day's mortality, so only survivors draw) and kept.
	if (!m_DevelopmentRateDrawn) {
		m_DevelopmentRateMultiplier = DrawDevelopmentRateMultiplier();
		m_DevelopmentRateDrawn = true;
	}
	// The first developing day also counts the share of the pupation day
	// carried from the prepupa (stage-day rule, SD-1; weight 1 + share).
	const double increment = Noctua::PupalDevelopmentIncrement(m_OurPopulationManager->DailyTemperature())
		* m_DevelopmentRateMultiplier * (1.0 + TakeCarriedDayFraction());
	if (Noctua::AdvanceStageDevelopment(m_Progress, increment)) return st_Emerge();
	return NoctuaState::Develop;
}

// Deviation NOC-27: the pupa in the soil has no route but tests the burden carried from the larva; the burden passes between stages (X241).
bool Noctua_Pupa::DiesOfPesticide()
{
	// The burden carried from the larva breaks down at the start of the day
	// (user decision X240, e). The pupa is in the soil (formal model p. 10):
	// no exposure route. User decision X241: the death test is added now;
	// exposure from the soil may come later (a soil route would be taken
	// here, after StartDay()).
	m_PesticideResponse.StartDay(*this, m_PupalPesticide, m_OurPopulationManager->CompletedDays());
	// The Osmia egg rule on the carried burden: new to the pupa
	// (as to every successor, Pollinator::ImmaturePesticideResponse::PassOn()),
	// so it gets one draw; no draw after that unless the burden grows.
	if (!m_PesticideResponse.KillsToday(*this, m_PupalPesticide)) return false;
	// Counted for the phenology output (pupal_pesticide_deaths; X3c).
	m_OurPopulationManager->RecordPesticideDeath(NoctuaLifeStage::Pupa);
	return true;
}

bool Noctua_Pupa::DiesToday()
{
	double probability = Noctua::PupalDailyMortalityProbability(
		m_OurPopulationManager->DailyTemperature(), m_PupalMortality);
	if (m_Moisture)
		probability = Noctua::CombineDailyMortalityWithSurvival(probability,
			MoistureSurvival(m_Moisture->pupae));
	return Noctua::MortalityOccurs(probability, g_rand_uni_fnc());
}

NoctuaState Noctua_Pupa::st_Emerge()
{
	// Deviation NOC-12: sex drawn at emergence; males leave the model (X34).
	// One sex draw per surviving emergence. Males leave the represented
	// population; mating is not limiting for females (first-diagnostic assumption).
	const bool female = Noctua::AssignAdultSex(m_FemaleFraction, g_rand_uni_fnc()) == Noctua::AdultSex::Female;
	// Pattern N8 (output only, NO-42): an adult of either sex from a larva
	// that entered instar 7 in the run is counted.
	if (m_FromSeventhInstar) m_OurPopulationManager->RecordSeventhInstarAdult();
	// A female carries the pupa's pesticide burden (user decision X240, f).
	// She is created already stepped and has her first night tomorrow; she
	// has no development, so no share of today is carried (stage-day rule, SD-1).
	PassPesticideTo(m_OurPopulationManager->EmergeAdult(m_Location_x, m_Location_y, female));
	return st_Removing();
}

// ============================================================================
// Adult female
// (from NoctuaFemale, folded in charter refactor N2, X196)
// ============================================================================

// --- Adults (formal model pp. 10-14; X12, X133) ---
/// Adult background daily mortality (probability per day), applied every
/// calendar day. The formal model has no adult background mortality (its
/// lifespan draw ends adult life; pp. 12-13). [Unsupported by literature]
/// Arbitrary 0.005 (user decision X205; was 0.02, the legacy value);
/// calibration parameter. Key renamed from CFG_DAILY_MORTALITY_NOCTUA_ADULT
/// (N7, X202).
// Deviation NOC-15: adult background mortality 0.005 a day besides the lifespan (X205).
CfgFloat cfg_NoctuaAdultDailyMortality("NOCTUA_ADULT_DAILY_MORTALITY", CFG_CUSTOM, 0.005, 0.0, 1.0);
// --- Photoperiod release and summer aestivation (user decisions Q-NO-33b,
// Q-NO-33c, L-123; noctua_log.md NO-33, NO-34) ---
/// Mean individual photoperiod release (h): laying is permitted once the day
/// length has fallen this far from the year's longest day. User decision
/// Q-NO-33c (L-123): 1.5 h, which equals the formal model's critical day
/// length of about 15 h (p. 12; Novák & Spitzer 1971, Czech material) at
/// 50°N, and scales with latitude (16.4 h at 57°N, 14.4 h at 47.5°N; NO-33
/// replay: passes Denmark and the Washington late flight together, which a
/// fixed 15 h cannot). It cannot be told apart from a latitudinal cline in
/// the critical day length with these data; no source tests a
/// change-of-day-length cue in N. pronuba. Replaces
/// NOCTUA_PHOTOPERIOD_THRESHOLD_MEAN_H (15 h).
/// [Unsupported by literature]
/// Calibrated (NO-95 record; noctua_calibration_midox.md section 3): fitted to the Danish and Washington flight periods together (NO-33, NO-34; register NOC-13);
/// confirmed by NO-86 and NO-95. Still [Unsupported by literature] as a value.
// Deviation NOC-13: release by a fall of day length from the longest day (Q-NO-33c, NO-34).
CfgFloat cfg_NoctuaPhotoperiodFallMean("NOCTUA_PHOTOPERIOD_RELEASE_FALL_MEAN_H", CFG_CUSTOM, 1.5, 0.0, 24.0);
/// Standard deviation of the individual release fall (h). [Unsupported by
/// literature] 0.5 (X133): the formal model gives the range of
/// its threshold Gaussian (14.5-15.5 h) but not the spread, and says both
/// Gaussians are to be calibrated (pp. 12-13); kept for the fall.
/// Calibrated (NO-95 record; noctua_calibration_midox.md section 3): set with the mean on the Danish and Washington flight periods (NO-34; register NOC-13);
/// confirmed by NO-86 and NO-95. Still [Unsupported by literature] as a value.
CfgFloat cfg_NoctuaPhotoperiodFallSd("NOCTUA_PHOTOPERIOD_RELEASE_FALL_SD_H", CFG_CUSTOM, 0.5, 0.0, 12.0);
/// Clamp of the individual release fall (h): 1.0-2.0, the formal model's
/// 14.5-15.5 h range (p. 12; X133 decision 8) as a fall around 1.5 h.
/// [Unsupported by literature]
/// Calibrated (NO-95 record; noctua_calibration_midox.md section 3): set with the mean on the Danish and Washington flight periods (NO-34; register NOC-13);
/// confirmed by NO-86 and NO-95. Still [Unsupported by literature] as a value.
CfgFloat cfg_NoctuaPhotoperiodFallMin("NOCTUA_PHOTOPERIOD_RELEASE_FALL_MIN_H", CFG_CUSTOM, 1.0, 0.0, 24.0);
/// Upper clamp of the individual release fall (h): 2.0, the 14.5 h end of the
/// formal model's 14.5-15.5 h range as a fall (see the lower clamp above).
/// [Unsupported by literature]
/// Calibrated (NO-95 record; noctua_calibration_midox.md section 3): set with the mean on the Danish and Washington flight periods (NO-34; register NOC-13);
/// confirmed by NO-86 and NO-95. Still [Unsupported by literature] as a value.
CfgFloat cfg_NoctuaPhotoperiodFallMax("NOCTUA_PHOTOPERIOD_RELEASE_FALL_MAX_H", CFG_CUSTOM, 2.0, 0.0, 24.0);
/// Aestivation temperature (°C): a female not yet released by the photoperiod
/// aestivates (summer diapause: no flight, no feeding) on a day whose 7-day
/// mean air temperature (today and the six days before;
/// NOCTUA_AESTIVATION_WINDOW_DAYS) is at or above this
/// value, and is active on cooler days. User decision Q-NO-33b (L-123),
/// calibrated within 15-16 °C. Sources for the form, not the value: high
/// temperature and long days induce and maintain summer diapause, short days
/// and low temperature prevent or end it (Saulich & Musolin 2017, Entomol.
/// Rev. 97: 1183-1212); N. pronuba moths "initially fly and feed", then
/// become largely inactive, more so in continental than Atlantic climates
/// (Steiner 2000, not peer-reviewed); "temperature may influence the
/// proportion of adults that enter a summer diapause" (formal model p. 8).
/// Default 15.5 from the NO-34 replay screen of the code's form (individual
/// release fall N(1.5, 0.5) h): the one value that passes DK onset weighted
/// by individuals (3/3), 6 of 9 pilot cells, the Washington ratios (0.047,
/// 0.045; observed 0.011-0.021, pass <= 0.05), P8 and Hosny 1951-52 together;
/// 16 fails Washington narrowly (0.057), 15 puts DK q10 15 d late (NO-33 had
/// proposed 16 with a fixed 1.5 h fall). [Unsupported by literature]
/// Since NO-97 this is the mean of the females' individual thresholds (see
/// NOCTUA_AESTIVATION_TEMPERATURE_SD_C below); with that SD at 0 it is the
/// one threshold of every female, as calibrated.
// Deviation NOC-35: pre-release aestivation at a 7-day mean of 15.5 °C or more (Q-NO-33b, NO-34).
CfgFloat cfg_NoctuaAestivationTemperature("NOCTUA_AESTIVATION_TEMPERATURE_C", CFG_CUSTOM, 15.5, -50.0, 100.0);
/// Standard deviation (°C) of the individual summer-rest threshold. Each
/// female draws her own threshold at emergence from a normal distribution
/// with mean NOCTUA_AESTIVATION_TEMPERATURE_C and this SD, unclamped
/// (Noctua_Female::DrawAllocation()); before her photoperiod release she
/// rests in any week whose 7-day mean air temperature is at or above it.
/// Why: with one shared threshold and one landscape-wide 7-day mean, the
/// whole pre-release cohort flies or rests together, which gives the model
/// flight curve an early-July spike and a mid-July gap that the light traps
/// do not show (noctua_log.md NO-96). A spread between females turns the
/// switch into a share of resting females that rises smoothly with the
/// week's temperature: at a 7-day mean T the expected share resting is
/// Phi((T - mean) / SD). The formal model (p. 8) says only that
/// "temperature may influence the proportion of adults that enter a summer
/// diapause" (cf. Novák & Spitzer 1975), for warmer southern parts of the
/// range; it gives no curve, so no SD can be derived from it. The
/// individual release fall (NOC-13) is drawn in the same way. A screen value
/// of 0.5 °C would make the user's calibration range for the mean, 15-16 °C
/// (Q-NO-33b), the middle 68 % of females, as the release fall's SD of 0.5 h
/// spans its 1.0-2.0 h range; that reading is ours, not a source.
/// Default 0: one threshold for every female, no random draw, outputs
/// byte-identical to NO-96 (author decision 16 Dec 2026, NO-97; a non-zero
/// default is the author's decision after a screen).
/// [Unsupported by literature] (NO-97)
// Deviation NOC-35: individual summer-rest threshold, N(15.5, SD) °C, SD 0 by default (NO-97).
CfgFloat cfg_NoctuaAestivationTemperatureSd("NOCTUA_AESTIVATION_TEMPERATURE_SD_C", CFG_CUSTOM, 0.0, 0.0, 20.0);
/// Days in the running mean air temperature compared with
/// NOCTUA_AESTIVATION_TEMPERATURE_C: today and the days before it, 7 in all
/// (user decision Q-NO-33b, as the NO-33 replay; a week smooths single warm
/// days). Fewer only before the weather record starts. Compiled in until
/// MX-6 amendment A-1 (SD-1). [Unsupported by literature]
CfgInt cfg_NoctuaAestivationWindowDays("NOCTUA_AESTIVATION_WINDOW_DAYS", CFG_CUSTOM, 7, 1, 60);
/// Share of the resting power an aestivating female pays (fraction 0-1).
/// User decision Q-NO-34b (NO-34): 0.2, calibrated within 0.09-0.72. No
/// N. pronuba value. Bounds: upper 0.72, the CO2 output of diapausing adult
/// Euploea butterflies, only 28 % below active adults (Canzano et al. 2006,
/// Physiol. Entomol., doi:10.1111/j.1365-3032.2006.00506.x); lower 0.09, the
/// Bogong moth Agrotis infusa (a noctuid) aestivating unfed for about 5
/// months on fat that is 51 % of the female abdomen's dry mass (Common 1954,
/// Aust. J. Zool., doi:10.1071/ZO9540223): about 150 days on our 1,000 J
/// reserve at our resting cost needs about 0.09, partly a cool-cave
/// temperature effect rather than suppression. Deep metabolic suppression is
/// a pupal trait (Schneiderman & Williams 1953; Roberts et al. 2025, Biol.
/// Lett., doi:10.1098/rsbl.2025.0192); general review Hahn & Denlinger 2011,
/// Annu. Rev. Entomol. 56: 103-121. 0.2 lets a female live through Singh's
/// (1956) longest aestivation, 70 days (formal model p. 12), on her 1,000 J
/// fat reserve without feeding: 70 d x 0.2 x 58.7 J/d (1.26 mW at 23 °C, Q10
/// 2.8, at 17 °C) = 820 J; at 1 she would starve in about 17 days.
/// [Unsupported by literature]
CfgFloat cfg_NoctuaAestivationRestingFactor("NOCTUA_AESTIVATION_RESTING_FACTOR", CFG_CUSTOM, 0.2, 0.0, 1.0);
/// Highest temperature (°C) at which an aestivating female's resting power
/// is reckoned (user decision Q-NO-61a, L-178; screened NO-61, default since
/// NO-62). On an aestivation day she pays NOCTUA_AESTIVATION_RESTING_FACTOR
/// x the resting power at min(daily mean air temperature, this value): her
/// depressed metabolism does not rise further with heat (thermal
/// compensation of dormancy metabolism). On cooler days, and for every
/// female that is not aestivating, the cost follows the day's mean
/// temperature as before.
/// Sources for the form (not the value): summer diapause brings a decreased
/// level of metabolism and greater resistance to adverse conditions
/// (Saulich & Musolin 2017, Entomol. Rev. 97: 1183-1212,
/// doi:10.1134/S0013873817090019); the summer-and-winter dormant pierid
/// Anthocharis cardamines keeps its metabolic suppression when acclimated to
/// high temperature, so that its mass loss does not rise in the heat, unlike
/// the winter-only dormant Pieris napi (Roberts, Bosua & Lehmann 2025, Biol.
/// Lett. 21: 20250192, doi:10.1098/rsbl.2025.0192; another species and
/// stage, the pupa, so an analogue for the form only). Why the rule is
/// needed: in eastern Washington N. pronuba flies in May-June and again from
/// late August into October (Landolt, Zack & Roberts 2015, Pan-Pac. Entomol.
/// 91: 20-28, doi:10.3956/2014-91.1.020), so the adults live through a hot
/// summer rest of two months or more; without the cap the model's resting
/// females starve in about 40 days at daily means of 22-27 °C and every
/// Washington run dies out (NO-61).
/// Why 17 °C: it is the temperature at which the 0.2 resting factor was set
/// against Singh's (1956) 70-day aestivation (NO-34), so the factor keeps
/// its meaning: the female never pays more than the cost from which her
/// 70-day survival was derived. 15.5 °C gave the same results (NO-61).
/// Value [Unsupported by literature]. 100 = no cap
/// (the NO-34 model).
/// Calibrated (NO-95 record; noctua_calibration_midox.md section 3): chosen from the screen of no cap, 17 and 15.5 °C on Washington persistence (NO-61, NO-62; register NOC-35);
/// confirmed by NO-86 and NO-95. Still [Unsupported by literature] as a value.
// Deviation NOC-35: aestivation cost capped at 17 °C (user decision Q-NO-61a, L-178; NO-61, NO-62).
CfgFloat cfg_NoctuaAestivationCostMaxTemperature("NOCTUA_AESTIVATION_COST_MAX_TEMPERATURE_C", CFG_CUSTOM, 17.0, -50.0, 100.0);
/// Adult lifespan in active nights from maturity (formal model pp. 12-13,
/// user decision X205): a Gaussian draw, rounded to whole nights and redrawn
/// below the minimum (truncated, not clamped). Minimum 30: formal model p. 12
/// ("the minimum lifespan is set to 30 days", from Singh 1956's 30-50-day
/// reproductive period). A float key read as whole nights: the value is
/// truncated towards zero (SetParameterValues()), so 30.9 acts as 30.
CfgFloat cfg_NoctuaLifespanMin("NOCTUA_ADULT_LIFESPAN_MIN_DAYS", CFG_CUSTOM, 30.0, 1.0, 365.0);
/// Mean and standard deviation of the lifespan Gaussian (active nights).
/// [Unsupported by literature] 40 and 5 (X205): the formal model leaves both
/// to calibration against the phenology (pp. 12-13); with the minimum of 30
/// most draws fall within Singh's 30-50 days. Not varied in runs; the NO-56
/// replay of longer lives moved only the season end, and P8 passes at 40/5
/// (register NOC-15, decided).
CfgFloat cfg_NoctuaLifespanMean("NOCTUA_ADULT_LIFESPAN_MEAN_DAYS", CFG_CUSTOM, 40.0, 1.0, 365.0);
/// Standard deviation of the lifespan Gaussian (active nights): 5 (X205;
/// see the mean above; NOC-15). [Unsupported by literature]
CfgFloat cfg_NoctuaLifespanSd("NOCTUA_ADULT_LIFESPAN_SD_DAYS", CFG_CUSTOM, 5.0, 0.0, 365.0);
/// Days from photoperiod permission to maturity. [Unsupported by literature]
/// 7 days, not a source estimate (noctua_adult_schedule_proposal.md; X12);
/// screened by replay (NO-32, NO-56) and kept as implemented (NOC-14, user
/// Q-DOC-1).
CfgInt cfg_NoctuaMaturationDelay("NOCTUA_MATURATION_DELAY_DAYS", CFG_CUSTOM, 7, 1, 365);
/// Nominal laying window (days) over which batches are spread: the midpoint
/// of the 8-12-day oviposition period of Singh (1956), Table 1
/// (noctua_adult_schedule_proposal.md; X12). Kept as implemented (NOC-14,
/// user Q-DOC-1).
CfgInt cfg_NoctuaLayingWindow("NOCTUA_LAYING_WINDOW_DAYS", CFG_CUSTOM, 10, 1, 365);
// --- Lifetime egg budget and batches (formal model p. 14, after Singh 1956
// and Madge 1962; noctua_adult_egg_budget.md, X30). Compiled-in constants
// until MX-6 amendment A-1 (package SD-1, user decision Q-MX6-1); defaults
// equal to the former constants, so a run at the defaults is unchanged ---
/// Fewest eggs a female lays in her life (eggs): 75 (formal model p. 14).
/// The lower end of the scaled beta distribution of lifetime eggs.
CfgInt cfg_NoctuaLifetimeEggsMin("NOCTUA_LIFETIME_EGGS_MIN", CFG_CUSTOM, 75, 1, 10000);
/// Most eggs a female lays in her life (eggs): 1,680, Singh's (1956)
/// maximum (formal model p. 14). The upper end of the scaled beta.
CfgInt cfg_NoctuaLifetimeEggsMax("NOCTUA_LIFETIME_EGGS_MAX", CFG_CUSTOM, 1680, 1, 10000);
/// Beta shapes (a, b) of a female's lifetime eggs, scaled to
/// NOCTUA_LIFETIME_EGGS_MIN..MAX: 15.55 and 4.449 (formal model p. 14,
/// Fig. 3; mean about 1,323 eggs). Published source (formal model).
CfgArray_Double cfg_NoctuaLifetimeEggsBeta("NOCTUA_LIFETIME_EGGS_BETA", CFG_CUSTOM, 2,
	std::vector<double>{15.55, 4.449});
/// Fewest eggs in one batch (eggs): 75 (formal model p. 14, the same number
/// as the lifetime minimum).
CfgInt cfg_NoctuaBatchEggsMin("NOCTUA_BATCH_EGGS_MIN", CFG_CUSTOM, 75, 1, 1000);
/// Most eggs in one batch (eggs): 850 (formal model p. 14). At most 1,000:
/// an egg batch is one object whose deaths are drawn binomially (NOC-31),
/// and the binomial draw is limited to 1,000 eggs.
CfgInt cfg_NoctuaBatchEggsMax("NOCTUA_BATCH_EGGS_MAX", CFG_CUSTOM, 850, 1, 1000);
/// A female whose lifetime total is below this lays it in one batch (eggs):
/// 225 (formal model p. 14).
CfgInt cfg_NoctuaSingleBatchBelowEggs("NOCTUA_SINGLE_BATCH_BELOW_EGGS", CFG_CUSTOM, 225, 1, 10000);
/// Fewest batches of a female at or above NOCTUA_SINGLE_BATCH_BELOW_EGGS: 3
/// (formal model p. 14, "3-5 batches").
CfgInt cfg_NoctuaBatchesMin("NOCTUA_BATCHES_MIN", CFG_CUSTOM, 3, 1, 20);
/// Most batches a female lays: 5 (formal model p. 14).
CfgInt cfg_NoctuaBatchesMax("NOCTUA_BATCHES_MAX", CFG_CUSTOM, 5, 1, 20);
/// Night flight gates (X133): an hour is open to flight when its temperature
/// is at least the minimum (°C), its rain below the maximum (mm/h) and its
/// wind below the maximum (m/s). The formal model asks for a minimum
/// temperature only (p. 16). Keys renamed from CFG_NOCTUA_MIN_FLIGHT_TEMP,
/// _RAIN_SUPPRESSION, _WIND_SUPPRESSION (N7, X202). Calibration parameters.
/// Minimum temperature 8 °C: Taylor & Carter (1961), for medium-sized
/// noctuids, via Dreyer et al. (2018) (X133 decision 1; default restored X204).
CfgFloat cfg_NoctuaMinFlightTemperature("NOCTUA_FLIGHT_MIN_TEMPERATURE_C", CFG_CUSTOM, 8.0, -50.0, 50.0);
/// Rain and wind maxima. [Unsupported by literature] 5 mm/h and 12 m/s, the
/// legacy values, set high so that they rarely act (X133); kept as
/// implemented when calibration closed (NOC-16, user Q-DOC-1).
CfgFloat cfg_NoctuaRainSuppression("NOCTUA_FLIGHT_MAX_RAIN_MM_PER_H", CFG_CUSTOM, 5.0, 0.0, 1000.0);
/// Wind maximum (m/s): an hour with wind at or above it is closed to flight.
/// 12 m/s, the legacy value (X133; see the rain maximum above; NOC-16).
/// [Unsupported by literature]
CfgFloat cfg_NoctuaWindSuppression("NOCTUA_FLIGHT_MAX_WIND_M_PER_S", CFG_CUSTOM, 12.0, 0.0, 1000.0);

// --- Adult night behaviour (formal model pp. 11, 14-16; charter rule 7; X170) ---
/// D_min: shortest nightly dispersal distance (m). Formal model p. 16: 100 m.
CfgFloat cfg_NoctuaDispersalMinimum("NOCTUA_DISPERSAL_MIN_M", CFG_CUSTOM, 100.0, 0.0, 100000.0);
/// D_max: longest nightly dispersal distance (m). Formal model p. 16: 11 km
/// (pp. 14-15: Jones et al. 2016 flight mill; spread of 129 km a year in the USA).
CfgFloat cfg_NoctuaDispersalMaximum("NOCTUA_DISPERSAL_MAX_M", CFG_CUSTOM, 11000.0, 0.0, 100000.0);
/// Spread of the half-normal nightly distance above D_min, as a fraction of
/// D_max - D_min: sigma = fraction x range. User decision X170: 1/3, so that
/// D_max lies three standard deviations above D_min. [Unsupported by
/// literature] Fitting value.
CfgFloat cfg_NoctuaDispersalSigmaFraction("NOCTUA_DISPERSAL_SIGMA_FRACTION", CFG_CUSTOM, 1.0 / 3.0, 0.0001, 10.0);
/// Largest nectar meal a night (mg of nectar solution): 86.3 µl of 35% sucrose
/// at 1.158 mg/µl = 0.1 g, the 21% weight loss after long flights (formal
/// model p. 11; Jones 2014).
CfgFloat cfg_NoctuaNectarDailyMaximum("NOCTUA_NECTAR_DAILY_MAX_MG", CFG_CUSTOM, 100.0, 0.0, 10000.0);
// --- Energy, nectar and movement on the shared adult model (M5, X253) ---
// User decisions D15d, D32a, D32b (X243) and 21 October 2026: an energy
// budget on the shared gut and two-pool model, feeding on flower patches with
// Eq. 19 leaving, then the laying flight, every flight paid with the
// survival reserve. The broken-stick portions and the best-of-N walk went
// (NOC-17, NOC-18). Literature search X253; all values fitting parameters.
/// Adult female mass (mg): 476, so that the formal 0.1 g weight loss after
/// long flights is 21% of it (formal model p. 11; Jones 2014). Used for the
/// allometric resting power only. [Unsupported by literature]
CfgFloat cfg_NoctuaAdultMass("NOCTUA_ADULT_MASS_MG", CFG_CUSTOM, 476.0, 1.0, 10000.0);
/// Flight power (W): 0.123, the formal model's "about 1.76 cal/min" of flight
/// (p. 11); moth hovering allometry gives 0.124 W at 0.3 g (Bartholomew &
/// Casey 1978, J. Exp. Biol. 76:11).
CfgFloat cfg_NoctuaFlightPower("NOCTUA_FLIGHT_POWER_W", CFG_CUSTOM, 0.123, 0.0, 10.0);
/// Flight speed (m/s): 4, the airspeed of migrating noctuids, 3-5 m/s by
/// radar (Alerstam et al. 2011, Proc. R. Soc. B 278:3074; Chapman et al. 2008,
/// Curr. Biol. 18:514). [Unsupported by literature] (no foraging-flight value)
CfgFloat cfg_NoctuaFlightSpeed("NOCTUA_FLIGHT_SPEED_M_PER_S", CFG_CUSTOM, 4.0, 0.01, 100.0);
/// Resting power at 23 °C (W): 1.26 mW, the resting allometry of moths,
/// VO2 = 0.402 M^0.775 ml O2/h at 22-24 °C (Bartholomew & Casey 1978) at
/// 476 mg, x 20.1 J/ml O2. [Unsupported by literature] (no noctuid value)
CfgFloat cfg_NoctuaRestingPower("NOCTUA_RESTING_POWER_W_AT_23C", CFG_CUSTOM, 0.00126, 0.0, 1.0);
/// Q10 of the resting power: 2.8, as Pieris (moths 2-4, Bartholomew, Vleck &
/// Vleck 1981). [Unsupported by literature]
CfgFloat cfg_NoctuaRestingQ10("NOCTUA_RESTING_Q10", CFG_CUSTOM, 2.8, 1.0, 10.0);
/// Reference temperature (°C) of NOCTUA_RESTING_POWER_W_AT_23C: the resting
/// power is that value x Q10^((T - reference) / 10). 23 °C, the middle of
/// the 22-24 °C of the allometry (Bartholomew & Casey 1978). Compiled in
/// until MX-6 amendment A-1 (SD-1); changing it without the power key moves
/// the curve.
CfgFloat cfg_NoctuaRestingReferenceTemperature("NOCTUA_RESTING_POWER_REFERENCE_C", CFG_CUSTOM, 23.0, -50.0, 60.0);
/// Nectar crop (µL): 86.3, the formal largest nightly meal (86.3 µl of 35%
/// sucrose at 1.158 mg/µl = 0.1 g; p. 11). [Unsupported by literature]
CfgFloat cfg_NoctuaGutVolume("NOCTUA_GUT_VOLUME_UL", CFG_CUSTOM, 86.3, 0.001, 10000.0);
/// Hours in which a full crop passes on: 6, Manduca sexta crop emptying at
/// rest (DeFino & Davidowitz 2024, J. Insect Physiol. 154:104617).
/// [Unsupported by literature] (other species)
CfgFloat cfg_NoctuaGutTurnover("NOCTUA_GUT_TURNOVER_H", CFG_CUSTOM, 6.0, 0.01, 1000.0);
/// Nectar solution density (mg/µL): 1.158 at 35% sucrose (formal model p. 11).
CfgFloat cfg_NoctuaNectarDensity("NOCTUA_NECTAR_DENSITY_MG_PER_UL", CFG_CUSTOM, 1.158, 0.01, 10.0);
/// Nectar sugar fraction (mass fraction): 0.35 (formal model p. 11).
CfgFloat cfg_NoctuaNectarSugarFraction("NOCTUA_NECTAR_SUGAR_FRACTION", CFG_CUSTOM, 0.35, 0.000001, 1.0);
/// Energy of sugar (J/mg): 17, as the hoverflies (App et al. 2025).
CfgFloat cfg_NoctuaSugarEnergy("NOCTUA_SUGAR_ENERGY_J_PER_MG", CFG_CUSTOM, 17.0, 0.0, 100.0);
/// Short-term pool capacity (J): 594, the sugar energy of one full crop
/// (86.3 µl x 1.158 x 0.35 x 17 J/mg); opens empty. [Unsupported by literature]
CfgFloat cfg_NoctuaShortTermPool("NOCTUA_SHORT_TERM_POOL_J", CFG_CUSTOM, 594.0, 0.0, 100000.0);
/// Fat reserve at emergence and capacity (J): 1,000 (about 27 mg lipid, 6% of
/// 476 mg), set so that an unfed female flying the mean 3 km a night starves
/// in about 6 nights at 20 °C, against 8.6 days on water only in Helicoverpa
/// armigera (Song et al. 2007, Eur. J. Entomol. 104:721): "moths that do not
/// feed have greatly reduced life spans" (formal model p. 10). [Unsupported by literature]
CfgFloat cfg_NoctuaFatReserve("NOCTUA_FAT_RESERVE_J", CFG_CUSTOM, 1000.0, 0.0, 100000.0);
/// Share of the energy a surplus keeps when stored as fat: 1, as the other
/// species. [Unsupported by literature]
CfgFloat cfg_NoctuaReserveStorageEfficiency("NOCTUA_RESERVE_STORAGE_EFFICIENCY", CFG_CUSTOM, 1.0, 0.0, 1.0);
/// Lifetime unpaid energy (J) beyond which she starves: 50, as Pieris.
/// [Unsupported by literature]
CfgFloat cfg_NoctuaDeficitTolerance("NOCTUA_ENERGY_DEFICIT_TOLERANCE_J", CFG_CUSTOM, 50.0, 0.0, 100000.0);
/// Share of tonight's open hours spent feeding: 0.25. No noctuid time budget
/// is published (activity mainly before midnight; Persson 1971). [Unsupported by literature]
CfgFloat cfg_NoctuaFeedingTimeFraction("NOCTUA_FEEDING_TIME_FRACTION", CFG_CUSTOM, 0.25, 0.0, 1.0);
/// Perception radius (m): the furthest flower patch she can choose when she
/// leaves a patch while feeding. 500 m since NO-39 (user decision Q-NO-38c,
/// 18 November 2026), calibration range 100-1,000 m (calibration paper
/// Table 3): with 100 m (D_min, as
/// Pieris, X216; the default until NO-39) the simulated moths moved 224-231 m
/// in 1-7 nights; with 500 m, 911-924 m on full Danish landscapes, and moved
/// between light-trap-like sites 2-40 days apart as far as or further than
/// the mobile species of Merckx et al. (2009; pattern S1), with no change in
/// timing, density, growth or year-to-year variation (noctua_log.md NO-37,
/// NO-38). No study measures a moth's nectar search radius.
/// [Unsupported by literature] Calibrated against S1 (NO-39).
// Deviation NOC-18: patch choice within 500 m (calibrated against S1), not D_min (NO-39).
CfgFloat cfg_NoctuaPerceptionRadius("NOCTUA_PERCEPTION_RADIUS_M", CFG_CUSTOM, 500.0, 0.1, 100000.0);
/// Distance offset (m) of the patch choice: weight = nectar sugar / (distance
/// + offset)^exponent. 10 m, as the other species. [Unsupported by literature]
CfgFloat cfg_NoctuaPatchChoiceDistanceOffset("NOCTUA_PATCH_CHOICE_DISTANCE_OFFSET", CFG_CUSTOM, 10.0, 0.0001, 1.0e6);
/// Distance exponent of the patch choice: 1. [Unsupported by literature]
CfgFloat cfg_NoctuaPatchChoiceDistanceExponent("NOCTUA_PATCH_CHOICE_DISTANCE_EXPONENT", CFG_CUSTOM, 1.0, 0.0, 10.0);
/// Flower competition of N. pronuba adults (FC-2; user decision L-85): the
/// share s of every flower patch's standing nectar that the adults cannot
/// reach, because other flower visitors that need the same resources use it
/// (fraction 0-1). The adults see, weigh and take only (1 - s) of the standing
/// food; what they take still leaves the real patch
/// (Pollinator::FlowerPatchSupply::SetCompetitionShare()). Species need different
/// resources and so meet different competitors: each species has its own value
/// (no common figure). 0: the adults have the flowers to themselves, as in the
/// formal model (Deviation NOC-33). No published value; the default 0
/// keeps outputs unchanged; calibration closed without setting s, so 0 is
/// decided as implemented (NOC-33, NO-95).
/// [Unsupported by literature] The share caps each visit only; the daily
/// per-species cap waits for the landscape flower counts (FC-6, L-91). No
/// landscape-wide removal for unmodelled visitors (FC-1 key withdrawn, L-86;
/// deleted at FC-7).
CfgFloat cfg_NoctuaFlowerCompetition("NOCTUA_FLOWER_COMPETITION", CFG_CUSTOM, 0.0, 0.0, 1.0);
/// p0 of Eq. 19 (Eristalis formal model p. 35): 0. [Unsupported by literature]
CfgFloat cfg_NoctuaPatchLeaveBaseProbability("NOCTUA_PATCH_LEAVE_BASE_PROBABILITY", CFG_CUSTOM, 0.0, 0.0, 1.0);
/// k of Eq. 19 (per hour in the patch): 4, anchored to her distance budget
/// (mean 3 km a night at moves of up to 100 m allows about 30 moves, against
/// about 8 feeding steps), so the mean residence at F_ref is one step.
/// This anchor was written at M5 (X253), when the perception radius was
/// 100 m; it was not re-derived when the radius became 500 m (NO-39), and the
/// value was kept (MIDox discrepancy MXD-N09). [Unsupported by literature]
CfgFloat cfg_NoctuaPatchLeaveTimeCoefficient("NOCTUA_PATCH_LEAVE_TIME_COEFFICIENT", CFG_CUSTOM, 4.0, 0.0, 100.0);
/// F_ref of Eq. 19 (mg nectar sugar per m2): 4, as the other species (X245).
/// [Unsupported by literature]
CfgFloat cfg_NoctuaPatchLeaveReferenceDensity("NOCTUA_PATCH_LEAVE_REFERENCE_DENSITY", CFG_CUSTOM, 4.0, 1.0e-6, 1.0e6);
/// A: laying-site polygon area of maximum attractiveness (m²). Formal model
/// p. 14: e.g. 1 ha; probability of choice is proportional to min(area, A).
CfgFloat cfg_NoctuaLayingSiteFullArea("NOCTUA_LAYING_SITE_FULL_AREA_M2", CFG_CUSTOM, 10000.0, 1.0, 1.0e9);

// --- Adult pesticide exposure and response (Pollinator_Adult; packages
// X1-X2, handoff X236-X237) ---
// User decision X236: pesticides follow Osmia; until species inputs are
// supplied every key below is a copy of the Osmia key with the same suffix
// (OSMIA_PPP_*, Osmia_Population_Manager.cpp; OSMIA_FEMALE_*, Osmia.cpp),
// with the Osmia default, under the Noctua name. Copied from Osmia
// (X236). [Unsupported by literature] Used only with the pesticide engine on
// (PEST_ENABLE_PESTICIDE_ENGINE). The TKTD inputs (package X3) follow the
// adult keys; the immature keys (packages X3, X3b, X3c) are declared with
// the other immature parameters, above.
// Formal model pp. 18-19 (Eq. 4-6): intake, contact and overspray give a
// body burden that decays daily and causes acute mortality. Units: body burden
// and threshold in g of active substance per adult (the engine's unit),
// residues in g/m2, body surfaces in m2.
// Deviation NOC-28: Osmia's mechanism and Osmia-copied values; decay is the fraction kept, default 0 (X236, X241).
/// Probability (0-1) of dying on a day on which the adult's body burden is at
/// or above NOCTUA_PPP_THRESHOLD (threshold model; Pollinator_Adult::BeginStep()).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaPesticideProbability("NOCTUA_PPP_PROB", CFG_CUSTOM, 0.0);
/// Body burden (g of active substance, summed over pesticides) at or above
/// which the threshold model applies NOCTUA_PPP_PROB. The Osmia default (10000 g)
/// is never reached: no threshold deaths unless set.
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaPesticideThreshold("NOCTUA_PPP_THRESHOLD", CFG_CUSTOM, 10000.0);
/// Daily breakdown of the body burden: the fraction (0-1) of each pesticide's
/// burden kept from one day to the next (TAnimalToxicity::doDecay() multiplies
/// the burden by it, as Osmia's OSMIA_PPP_DECAY_RATE): a kept fraction, not
/// a loss rate. 1 = no breakdown, 0 = the whole burden is gone the next day.
/// The adult's threshold model tests the burden before the day's breakdown
/// (Pollinator_Adult::BeginStep; NOC-28), so with 0 an adult is tested on
/// yesterday's exposure and the burden is then gone; an immature is tested
/// on the day of its exposure.
/// The immatures break their burden down by the same factor at the start of
/// each of their days, before exposure (user decision X240, e).
/// User decision X241: the default stays the Osmia copy, 0.
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaPesticideDecayRate("NOCTUA_PPP_DECAY_RATE", CFG_CUSTOM, 0.0);
/// Probability (0-1) that the adult is in an element while it is sprayed
/// (overspray; once a day).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaPesticideOversprayChance("NOCTUA_PPP_OVERSPRAY_CHANCE", CFG_CUSTOM, 0.5);
/// Fraction (0-1) of the plant-surface residue picked up by the contact body
/// surface that enters the body (contact while feeding).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaPesticideAbsorptionRateContact("NOCTUA_PPP_ABSORPTION_RATE_Contact", CFG_CUSTOM, 0.1);
/// Fraction (0-1) of the spray landing on the body that enters it (overspray).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaPesticideAbsorptionRateOverspray("NOCTUA_PPP_ABSORPTION_RATE_Overspray", CFG_CUSTOM, 0.1);
/// Body surface exposed to overspray (m2). The Osmia default 0 gives no
/// overspray dose.
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaPesticideOversprayBodySurface("NOCTUA_PPP_OVERSPRAY_BODY_SURFACE", CFG_CUSTOM, 0.0);
/// Body surface in contact with plant surfaces while feeding (m2). The Osmia
/// default 0 gives no contact dose.
/// Copied from Osmia (X236). [Unsupported by literature]
CfgFloat cfg_NoctuaPesticideContactBodySurface("NOCTUA_PPP_CONTACT_BODY_SURFACE", CFG_CUSTOM, 0.0);
/// Use the threshold model for the adult's daily pesticide death (Osmia
/// OSMIA_FEMALE_THRESHOLD_BASED_PESTICIDE_RESPONSE).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgBool cfg_NoctuaAdultThresholdBasedPesticideResponse("NOCTUA_ADULT_THRESHOLD_BASED_PESTICIDE_RESPONSE", CFG_CUSTOM, false);
/// Use the damage model for the adult's daily pesticide death: hourly BufferGUTS
/// TKTD under __POLLINERA_TKTD (defined in ALMaSSDefines.h; its table is read
/// from NOCTUA_TKTD_ECAGS_FILE when this and the engine are on, X3),
/// GUTS-SD without it (Osmia OSMIA_FEMALE_DAMAGE_BASED_PESTICIDE_RESPONSE).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgBool cfg_NoctuaAdultDamageBasedPesticideResponse("NOCTUA_ADULT_DAMAGE_BASED_PESTICIDE_RESPONSE", CFG_CUSTOM, false);
/// TKTD only: oral exposure from the nectar drunk (Osmia
/// OSMIA_FEMALE_INTAKE_EXPOSURE_ON).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgBool cfg_NoctuaAdultIntakeExposureOn("NOCTUA_ADULT_INTAKE_EXPOSURE_ON", CFG_CUSTOM, true);
/// TKTD only: topical exposure from overspray while flying (Osmia
/// OSMIA_FEMALE_TOPICAL_CONTACT_EXPOSURE_ON).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgBool cfg_NoctuaAdultTopicalContactExposureOn("NOCTUA_ADULT_TOPICAL_CONTACT_EXPOSURE_ON", CFG_CUSTOM, true);
/// TKTD only: contact exposure from plant surfaces while feeding (Osmia
/// OSMIA_FEMALE_SURFACE_CONTACT_EXPOSURE_ON).
/// Copied from Osmia (X236). [Unsupported by literature]
CfgBool cfg_NoctuaAdultSurfaceContactExposureOn("NOCTUA_ADULT_SURFACE_CONTACT_EXPOSURE_ON", CFG_CUSTOM, true);

// --- TKTD inputs of the adult damage model (package X3; handoff X237 item 1) ---
/// TKTD only (the damage model under __POLLINERA_TKTD): the Noctua eCAGs JSON,
/// path from the run directory, from which the TKTD values k_d, b, m, w_o and
/// w_t of each pesticide slot are read (Pollinator_Adult::
/// LoadSpeciesTKTDParameters(), TAnimalToxicity::LoadTKTDParams()). Read only
/// when the engine and NOCTUA_ADULT_DAMAGE_BASED_PESTICIDE_RESPONSE are on;
/// it must list the same eCAGs as the landscape's JSON_CAGS_FILENAME. The
/// default file is a copy, under the Noctua name, of Osmia's TKTD input: the
/// landscape JSON of the Osmia configuration (ALMaSS_debug osmia_ecags.cfg:
/// JSON_CAGS_PATH "CAGs/", JSON_CAGS_FILENAME "ecags_dk_20260728.json"),
/// whose TKTD values are Osmia's.
/// Copied from Osmia (X236). [Unsupported by literature]
CfgStr cfg_NoctuaTKTDECagsFile("NOCTUA_TKTD_ECAGS_FILE", CFG_CUSTOM, "CAGs/noctua_ecags_dk_20260728.json");
/// TKTD only: each adult draws her TKTD values from the posterior samples
/// files named in that JSON ("tktd_samples_file"; Osmia
/// TKTD_PARAMETER_SAMPLES_ON). The default file names none.
/// Copied from Osmia (X236). [Unsupported by literature]
CfgBool cfg_NoctuaTKTDParameterSamplesOn("NOCTUA_TKTD_PARAMETER_SAMPLES_ON", CFG_CUSTOM, false);

// Static parameters: set only by SetParameterValues() (no duplicated defaults).
Pollinator::PesticideParameters Noctua_Female::m_PesticideParameters;
double Noctua_Female::m_FlowerCompetitionShare = 0.0;
double Noctua_Female::m_AdultDailyMortality = 0.0;
double Noctua_Female::m_PhotoperiodFallMeanHours = 0.0;
double Noctua_Female::m_PhotoperiodFallSdHours = 0.0;
double Noctua_Female::m_PhotoperiodFallMinimumHours = 0.0;
double Noctua_Female::m_PhotoperiodFallMaximumHours = 0.0;
double Noctua_Female::m_AestivationTemperatureC = 0.0;
double Noctua_Female::m_AestivationTemperatureSdC = 0.0;
double Noctua_Female::m_AestivationRestingFactor = 0.0;
double Noctua_Female::m_AestivationCostMaxTemperatureC = 17.0;
int Noctua_Female::m_LifespanMinimumDays = 0;
double Noctua_Female::m_LifespanMeanDays = 0.0;
double Noctua_Female::m_LifespanSdDays = 0.0;
int Noctua_Female::m_MaturationDelayDays = 0;
int Noctua_Female::m_LayingWindowDays = 0;
double Noctua_Female::m_FlightMinimumTemperature = 0.0;
double Noctua_Female::m_FlightMaximumRain = 0.0;
double Noctua_Female::m_FlightMaximumWind = 0.0;
double Noctua_Female::m_DispersalMinimumM = 0.0;
double Noctua_Female::m_DispersalMaximumM = 0.0;
double Noctua_Female::m_DispersalSigmaM = 0.0;
double Noctua_Female::m_NectarDailyMaximumMg = 0.0;
Noctua::AdultEnergy Noctua_Female::m_AdultEnergy;
Pollinator::EnergyParameters Noctua_Female::m_EnergyParameters;
Pollinator::PatchLeavingParameters Noctua_Female::m_PatchLeaving;
Pollinator::FoodPatchSearchParameters Noctua_Female::m_PatchChoice;
double Noctua_Female::m_LayingSiteFullAreaM2 = 0.0;
int Noctua_Female::m_AestivationWindowDays = 0;
int Noctua_Female::m_LifetimeEggsMinimum = 0;
int Noctua_Female::m_LifetimeEggsMaximum = 0;
std::array<double, 2> Noctua_Female::m_LifetimeEggsBetaShapes{0.0, 0.0};
int Noctua_Female::m_BatchEggsMinimum = 0;
int Noctua_Female::m_BatchEggsMaximum = 0;
int Noctua_Female::m_SingleBatchBelowEggs = 0;
int Noctua_Female::m_BatchesMinimum = 0;
int Noctua_Female::m_BatchesMaximum = 0;

void Noctua_Female::SetParameterValues()
{
	// The species' flower competition share (FC-2), handed by the manager to
	// its flower-patch supply.
	m_FlowerCompetitionShare = cfg_NoctuaFlowerCompetition.value();
	if (!(m_FlowerCompetitionShare >= 0.0 && m_FlowerCompetitionShare <= 1.0))
		throw std::invalid_argument("NOCTUA_FLOWER_COMPETITION must lie in [0, 1]");
	m_AdultDailyMortality = cfg_NoctuaAdultDailyMortality.value();
	m_PhotoperiodFallMeanHours = cfg_NoctuaPhotoperiodFallMean.value();
	m_PhotoperiodFallSdHours = cfg_NoctuaPhotoperiodFallSd.value();
	m_PhotoperiodFallMinimumHours = cfg_NoctuaPhotoperiodFallMin.value();
	m_PhotoperiodFallMaximumHours = cfg_NoctuaPhotoperiodFallMax.value();
	m_AestivationTemperatureC = cfg_NoctuaAestivationTemperature.value();
	m_AestivationTemperatureSdC = cfg_NoctuaAestivationTemperatureSd.value();
	m_AestivationWindowDays = cfg_NoctuaAestivationWindowDays.value();
	m_AestivationRestingFactor = cfg_NoctuaAestivationRestingFactor.value();
	m_AestivationCostMaxTemperatureC = cfg_NoctuaAestivationCostMaxTemperature.value();
	m_LifespanMinimumDays = static_cast<int>(cfg_NoctuaLifespanMin.value());
	m_LifespanMeanDays = cfg_NoctuaLifespanMean.value();
	m_LifespanSdDays = cfg_NoctuaLifespanSd.value();
	m_MaturationDelayDays = cfg_NoctuaMaturationDelay.value();
	m_LayingWindowDays = cfg_NoctuaLayingWindow.value();
	// Egg budget (formal model p. 14; MX-6 A-1): checked for a usable
	// combination, then the batch-plan table is built from it.
	m_LifetimeEggsMinimum = cfg_NoctuaLifetimeEggsMin.value();
	m_LifetimeEggsMaximum = cfg_NoctuaLifetimeEggsMax.value();
	{
		const auto shapes = cfg_NoctuaLifetimeEggsBeta.value();
		m_LifetimeEggsBetaShapes = {shapes.at(0), shapes.at(1)};
	}
	m_BatchEggsMinimum = cfg_NoctuaBatchEggsMin.value();
	m_BatchEggsMaximum = cfg_NoctuaBatchEggsMax.value();
	m_SingleBatchBelowEggs = cfg_NoctuaSingleBatchBelowEggs.value();
	m_BatchesMinimum = cfg_NoctuaBatchesMin.value();
	m_BatchesMaximum = cfg_NoctuaBatchesMax.value();
	if (m_LifetimeEggsMaximum < m_LifetimeEggsMinimum || m_BatchEggsMaximum < m_BatchEggsMinimum
		|| m_BatchesMaximum < m_BatchesMinimum
		|| !(m_LifetimeEggsBetaShapes[0] > 0.0 && m_LifetimeEggsBetaShapes[1] > 0.0))
		throw std::invalid_argument("Noctua: egg-budget keys out of order or beta shapes not positive");
	Noctua::RebuildEggBatchPlanCounts();
	m_FlightMinimumTemperature = cfg_NoctuaMinFlightTemperature.value();
	m_FlightMaximumRain = cfg_NoctuaRainSuppression.value();
	m_FlightMaximumWind = cfg_NoctuaWindSuppression.value();
	if (m_PhotoperiodFallMaximumHours < m_PhotoperiodFallMinimumHours) {
		throw std::invalid_argument("Noctua: a maximum is below its minimum");
	}
	m_DispersalMinimumM = cfg_NoctuaDispersalMinimum.value();
	m_DispersalMaximumM = cfg_NoctuaDispersalMaximum.value();
	if (m_DispersalMaximumM < m_DispersalMinimumM)
		throw std::invalid_argument("Noctua: NOCTUA_DISPERSAL_MAX_M is below NOCTUA_DISPERSAL_MIN_M");
	m_DispersalSigmaM = cfg_NoctuaDispersalSigmaFraction.value() * (m_DispersalMaximumM - m_DispersalMinimumM);
	m_NectarDailyMaximumMg = cfg_NoctuaNectarDailyMaximum.value();
	m_AdultEnergy = Noctua::AdultEnergy{cfg_NoctuaAdultMass.value(), cfg_NoctuaFlightPower.value(),
		cfg_NoctuaFlightSpeed.value(), cfg_NoctuaRestingPower.value(), cfg_NoctuaRestingQ10.value(),
		cfg_NoctuaGutVolume.value(), cfg_NoctuaShortTermPool.value(), cfg_NoctuaFatReserve.value(),
		cfg_NoctuaFeedingTimeFraction.value(), cfg_NoctuaPerceptionRadius.value(),
		cfg_NoctuaRestingReferenceTemperature.value()};
	// The Noctua values of the shared gut and energy model (M5, X253): a
	// nectar-only crop; eggs cost no energy ("no food limit on egg
	// production", formal model p. 10).
	Pollinator::EnergyParameters shared;
	shared.max_nectar_fraction = 1.0;
	shared.max_pollen_fraction = 0.0;
	shared.gut_turnover_hours = cfg_NoctuaGutTurnover.value();
	shared.reserve_storage_efficiency = cfg_NoctuaReserveStorageEfficiency.value();
	shared.deficit_tolerance_j = cfg_NoctuaDeficitTolerance.value();
	shared.nectar_density_mg_per_ul = cfg_NoctuaNectarDensity.value();
	shared.nectar_sugar_fraction = cfg_NoctuaNectarSugarFraction.value();
	shared.sugar_energy_j_per_mg = cfg_NoctuaSugarEnergy.value();
	shared.assimilation_efficiency = 1.0;
	shared.egg_energy_j = 0.0;
	m_EnergyParameters = shared;
	m_PatchLeaving = Pollinator::PatchLeavingParameters{cfg_NoctuaPatchLeaveBaseProbability.value(),
		cfg_NoctuaPatchLeaveTimeCoefficient.value(), cfg_NoctuaPatchLeaveReferenceDensity.value()};
	m_PatchChoice = Pollinator::FoodPatchSearchParameters{m_AdultEnergy.perceptionRadiusM,
		cfg_NoctuaPatchChoiceDistanceOffset.value(), cfg_NoctuaPatchChoiceDistanceExponent.value()};
	m_LayingSiteFullAreaM2 = cfg_NoctuaLayingSiteFullArea.value();
	// The adult's pesticide exposure and response (Pollinator_Adult; X1-X2,
	// handoff X236-X237): Osmia copies under the NOCTUA_* keys above.
	Pollinator::PesticideParameters pesticide;
	pesticide.effect_probability = cfg_NoctuaPesticideProbability.value();
	pesticide.threshold = cfg_NoctuaPesticideThreshold.value();
	pesticide.decay_rate = cfg_NoctuaPesticideDecayRate.value();
	pesticide.overspray_chance = cfg_NoctuaPesticideOversprayChance.value();
	pesticide.absorption_rate_contact = cfg_NoctuaPesticideAbsorptionRateContact.value();
	pesticide.absorption_rate_overspray = cfg_NoctuaPesticideAbsorptionRateOverspray.value();
	pesticide.overspray_body_surface_m2 = cfg_NoctuaPesticideOversprayBodySurface.value();
	pesticide.contact_body_surface_m2 = cfg_NoctuaPesticideContactBodySurface.value();
	pesticide.threshold_based_response = cfg_NoctuaAdultThresholdBasedPesticideResponse.value();
	pesticide.damage_based_response = cfg_NoctuaAdultDamageBasedPesticideResponse.value();
	pesticide.intake_exposure_on = cfg_NoctuaAdultIntakeExposureOn.value();
	pesticide.topical_exposure_on = cfg_NoctuaAdultTopicalContactExposureOn.value();
	pesticide.surface_contact_exposure_on = cfg_NoctuaAdultSurfaceContactExposureOn.value();
	pesticide.tktd_ecags_file = cfg_NoctuaTKTDECagsFile.value();
	pesticide.tktd_parameter_samples_on = cfg_NoctuaTKTDParameterSamplesOn.value();
	m_PesticideParameters = pesticide;
	// The TKTD table of the damage model, read only when the engine and the
	// damage model are on (package X3).
	LoadSpeciesTKTDParameters(m_PesticideParameters, "Noctua");
}

// Deviation NOC-20: broken stick as a uniform integer composition (X30).
Noctua_Female::Allocation Noctua_Female::DrawAllocation()
{
	// Lifetime eggs: beta distribution scaled to 75-1680 (formal model p. 14,
	// Fig. 3), sampled through two gamma variates.
	const auto distribution = Noctua::FormalLifetimeEggDistribution();
	std::gamma_distribution<double> alpha(distribution.alpha, 1.0), beta(distribution.beta, 1.0);
	const double a = alpha(g_generator), b = beta(g_generator);
	if (!std::isfinite(a + b) || a + b <= 0.0)
		throw std::runtime_error("Invalid Noctua beta sample");
	const int total = Noctua::LifetimeEggsFromBetaFraction(a / (a + b));
	// Batches: a feasible count (1, or 3-5 of 75-850 eggs) and one ordered
	// partition, both uniform (X30, broken-stick interpretation).
	const auto counts = Noctua::FeasibleEggBatchCounts(total);
	std::uniform_int_distribution<std::size_t> choose_count(0, counts.size() - 1);
	const int count = counts[choose_count(g_generator)];
	std::uniform_int_distribution<std::uint64_t> choose_plan(
		0, Noctua::EggBatchPlanCount(total, count) - 1);
	auto batches = Noctua::EggBatchPlanFromRank(total, count, choose_plan(g_generator));
	// Individual photoperiod release fall, Gaussian and clamped (the formal
	// model's threshold Gaussian, Novák & Spitzer 1971, X133, as a fall from
	// the longest day; Q-NO-33c).
	std::normal_distribution<double> photoperiod(m_PhotoperiodFallMeanHours, m_PhotoperiodFallSdHours);
	const double threshold = std::clamp(photoperiod(g_generator),
		m_PhotoperiodFallMinimumHours, m_PhotoperiodFallMaximumHours);
	// Lifespan in active nights: Gaussian, rounded, redrawn below the minimum
	// (formal model pp. 12-13; X205). At most 100 draws, then the minimum: a
	// numerical guard, not biology (with mean 40 and SD 5 about 2% of draws
	// are redrawn).
	std::normal_distribution<double> lifespan(m_LifespanMeanDays, m_LifespanSdDays);
	int days = m_LifespanMinimumDays;
	for (int attempt = 0; attempt < 100; ++attempt) {
		const long nights = std::lround(lifespan(g_generator));
		if (nights >= m_LifespanMinimumDays) { days = static_cast<int>(std::min<long>(nights, 100000)); break; }
	}
	// Individual summer-rest threshold (°C, 7-day mean air temperature;
	// NO-97, NOC-35): normal around the calibrated 15.5 °C, so that the share
	// of pre-release females at rest rises with the week's warmth (formal
	// model p. 8: temperature may set the proportion entering summer
	// diapause). Drawn last, and only when the spread is above 0: at SD 0
	// every female has the mean threshold and the random stream, and so
	// every output, is that of NO-96.
	double rest_threshold = m_AestivationTemperatureC;
	if (m_AestivationTemperatureSdC > 0.0) {
		std::normal_distribution<double> rest(m_AestivationTemperatureC, m_AestivationTemperatureSdC);
		rest_threshold = rest(g_generator);
	}
	return {threshold, days, total, std::move(batches), rest_threshold};
}

// Deviation NOC-19: half-normal above D_min, sigma = (D_max - D_min)/3 (X170).
double Noctua_Female::NightlyDispersalDistance()
{
	// Half-normal above D_min, truncated at D_max by redrawing (formal model
	// p. 16 "Gaussian from D_min to D_max"; user decision X170).
	std::normal_distribution<double> normal(0.0, m_DispersalSigmaM);
	// At most 100 draws, then D_max: a numerical guard, not biology. With
	// sigma = (D_max - D_min)/3 a draw beyond D_max is rare (about 0.3%).
	for (int attempt = 0; attempt < 100; ++attempt) {
		const double distance = m_DispersalMinimumM + std::abs(normal(g_generator));
		if (distance <= m_DispersalMaximumM) return distance;
	}
	return m_DispersalMaximumM;
}

Noctua_Female::Noctua_Female(int x, int y, Landscape* landscape,
	Noctua_Population_Manager* manager, const Noctua::AdultTimingParameters& timing,
	const Noctua::AdultScheduleParameters& schedule, int eggs, const std::vector<int>& batches,
	const double aestivation_temperature_c)
	: Lepidoptera_Adult(x, y, landscape, m_AdultEnergy.bodyMassMg,
		// Tonight's sugar cap: the formal largest meal (0.1 g of nectar
		// solution, p. 11) as sugar.
		m_NectarDailyMaximumMg * m_EnergyParameters.nectar_sugar_fraction,
		TTypeOfPollinatorAdultState::toPAS_Develop),
	  m_OurPopulationManager(manager), m_AestivationThresholdC(aestivation_temperature_c),
	  m_Schedule(timing, schedule, eggs, batches),
	  m_MarkX(x), m_MarkY(y)
{
	if (!landscape || !manager) throw std::invalid_argument("Noctua female requires landscape and manager");
	if (x < 0 || y < 0 || x >= landscape->SupplySimAreaWidth() || y >= landscape->SupplySimAreaHeight())
		throw std::invalid_argument("Noctua female position outside landscape");
	if (!std::isfinite(aestivation_temperature_c))
		throw std::invalid_argument("Noctua female summer-rest threshold must be finite");
	// The shared crop (nectar only) and two pools (M5, X253; D15d, D32a): the
	// short-term pool opens empty, the fat reserve full.
	OpenGut(m_AdultEnergy.gutVolumeUl, m_EnergyParameters);
	OpenEnergyPools({m_AdultEnergy.shortTermPoolJ, m_AdultEnergy.fatReserveJ}, {0.0, m_AdultEnergy.fatReserveJ});
}

double Noctua::RestingPowerW(const AdultEnergy& energy, const double temperatureC)
{
	return energy.restingPowerWAt23C * std::pow(energy.restingQ10, (temperatureC - energy.restingReferenceC) / 10.0);
}

double Noctua_Female::RestingPowerAtTodayW() const
{
	// The resting power follows the day's mean temperature (Q10; X253).
	return Noctua::RestingPowerW(m_AdultEnergy, m_OurPopulationManager->DailyTemperature());
}

void Noctua_Female::KillThis()
{
	m_Schedule.CloseReproduction();
	TAnimal::KillThis();
}

TTypeOfPollinatorAdultState Noctua_Female::st_Develop()
{
	const int day_index = m_Schedule.TimingState().calendar_days_processed;
	// Today's inputs: day length, tonight's activity, and background mortality
	// with her draw. Her lifespan is counted in active nights (formal model
	// pp. 12-13; user decision X205, replacing the X133 calendar count): a
	// night with an hour open to flight uses one night once she is mature; a
	// closed night uses none, and no laying is requested on it.
	// The photoperiod is read as today's fall of day length from the year's
	// longest day (Q-NO-33c; supplied by the manager).
	const Noctua::AdultScheduleDay day{day_index, m_OurPopulationManager->DayLengthFallHours(),
		m_OurPopulationManager->NightFlightPossible(), m_AdultDailyMortality, g_rand_uni_fnc()};
	const auto result = m_Schedule.AdvanceDay(day);
	if (result.timing.death != Noctua::AdultTimingDeath::None)
		return TTypeOfPollinatorAdultState::toPAS_Die;
	// Pesticide death after background mortality, as Osmia_Female::st_Develop()
	// (X2, handoff X237; engine off: no draw).
	if (PesticideKillsToday())
		return TTypeOfPollinatorAdultState::toPAS_Die;
	m_TodaysRequest = result.request;
	m_NectarSugarTonightMg = 0.0;
	m_DistanceRemainingM = 0.0;
	m_MovesTonight = 0;
	ResetDailyNectar(); // Tonight's sugar cap restarts.
	// Summer aestivation (user decision Q-NO-33b, L-123; NO-34): before her
	// photoperiod release she is in summer diapause while the week is warm
	// (7-day mean air temperature at or above her threshold) and active on
	// cooler days, the temperature dependence of summer diapause (Saulich &
	// Musolin 2017; formal model p. 8: temperature may set the share of
	// adults that aestivate). A female released today is active. The
	// threshold is her own (NO-97): with a spread between females the share
	// at rest rises with the week's warmth instead of switching the whole
	// cohort at once; with no spread it is 15.5 °C for every female.
	// Deviation NOC-35: pre-release aestivation at a 7-day mean at or above her own threshold, mean 15.5 °C (Q-NO-33b, NO-34; NO-97).
	m_AestivatingToday = !m_Schedule.TimingState().photoperiod_permitted
		&& m_OurPopulationManager->WeeklyMeanTemperature() >= m_AestivationThresholdC;
	// The day's energy account opens: flight at the formal 1.76 cal/min, rest
	// at today's resting power (M5, X253). An aestivating female pays only
	// a share of the resting power (diapause metabolic depression, Hahn &
	// Denlinger 2011; NO-34). The crop carries over.
	// Deviation NOC-17: the shared gut and two-pool energy model; nectar pays for survival and flight, not for eggs (M5, X253).
	// An aestivating female's resting power is reckoned at no more than
	// NOCTUA_AESTIVATION_COST_MAX_TEMPERATURE_C, 17 °C (user decision
	// Q-NO-61a, L-178): her depressed metabolism does not rise further in
	// the heat (thermal compensation of dormancy metabolism; Saulich &
	// Musolin 2017; Roberts et al. 2025), so she can live through the hot
	// eastern-Washington summer rest (Landolt et al. 2015; NO-61). 17 °C is
	// the temperature at which the 0.2 factor was set (NO-34).
	// Deviation NOC-35: aestivation cost capped at 17 °C (user decision Q-NO-61a, L-178; NO-61, NO-62).
	const double restingPowerW = m_AestivatingToday
		? Noctua::RestingPowerW(m_AdultEnergy,
			std::min(m_OurPopulationManager->DailyTemperature(), m_AestivationCostMaxTemperatureC))
		: RestingPowerAtTodayW();
	OpenEnergyDay(m_AdultEnergy.flightPowerW,
		restingPowerW * (m_AestivatingToday ? m_AestivationRestingFactor : 1.0));
	// An aestivating female rests all night: no flight, feeding or laying (she
	// cannot have a batch due before her release).
	if (m_AestivatingToday)
		return TTypeOfPollinatorAdultState::toPAS_Reproduce;
	// A night with no hour open to flight (temperature, rain, wind; X133):
	// no flight, feeding or laying.
	if (!m_OurPopulationManager->NightFlightPossible())
		return TTypeOfPollinatorAdultState::toPAS_Reproduce;
	// Tonight's dispersal cap: how far she may fly toward food and a laying
	// site, not a distance she must fly (as Pieris X157; X170).
	m_DistanceRemainingM = NightlyDispersalDistance();
	return TTypeOfPollinatorAdultState::toPAS_Forage;
}

void Noctua_Female::MoveTo(const int x, const int y, const double distance_m)
{
	m_Location_x = x;
	m_Location_y = y;
	m_DistanceRemainingM = std::max(0.0, m_DistanceRemainingM - distance_m);
}

bool Noctua_Female::FlyTo(const int x, const int y)
{
	// Straight towards the target along the shorter way round the toroidal
	// landscape, at most tonight's distance left.
	const int width = m_OurLandscape->SupplySimAreaWidth();
	const int height = m_OurLandscape->SupplySimAreaHeight();
	const auto shortest = [](int from, int to, int extent) {
		int d = to - from;
		if (d > extent / 2) d -= extent;
		else if (d < -extent / 2) d += extent;
		return d;
	};
	const double dx = shortest(m_Location_x, x, width), dy = shortest(m_Location_y, y, height);
	const double distance = std::hypot(dx, dy);
	const double flown = std::min(distance, m_DistanceRemainingM);
	if (!(flown > 0.0)) return false;
	// Paid at flight power and kept only if paid in full with enough left for
	// the rest of the day at rest (shared survival reserve, D15d).
	if (!FundFlight(flown / m_AdultEnergy.flightSpeedMPerS)) return false;
	const int nx = ((m_Location_x + static_cast<int>(std::lround(dx * flown / distance))) % width + width) % width;
	const int ny = ((m_Location_y + static_cast<int>(std::lround(dy * flown / distance))) % height + height) % height;
	MoveTo(nx, ny, flown);
	++m_MovesTonight;
	return true;
}

Pollinator::FoodPatchTarget Noctua_Female::SelectPatchTarget()
{
	// Weight = the patch's nectar sugar / (distance + offset)^exponent within
	// her perception radius; one draw, made even when nothing is offered.
	// Deviation NOC-18: patch choice by nectar over distance within 500 m (NO-39; 100 m until then), Eq. 19 leaving; no concentration test (M5, X253).
	return Pollinator::SelectFoodPatchTarget(
		m_OurPopulationManager->NectarPatchesInRange(m_Location_x, m_Location_y, m_AdultEnergy.perceptionRadiusM),
		m_PatchChoice, g_rand_uni_fnc());
}

TTypeOfPollinatorAdultState Noctua_Female::st_Forage()
{
	// Nectar feeding (formal model p. 11) on the shared pattern (M5, X253;
	// D32b): her feeding share of tonight's open hours, resident in flower
	// patches in 15-minute steps.
	const double feedingSeconds = std::min(EnergySecondsRemaining(),
		m_AdultEnergy.feedingTimeFraction * m_OurPopulationManager->NightFlightHourCount() * 3600.0);
	double remainingSeconds = feedingSeconds;
	double hoursInPatch = 0.0;
	double visitSugarMg = 0.0;
	while (remainingSeconds > 0.0 && EnergySecondsRemaining() > 0.0) {
		const double stepSeconds =
			std::min({remainingSeconds, Pollinator::EnergyStepSeconds, EnergySecondsRemaining()});
		remainingSeconds -= stepSeconds;
		// Demand: nectar to refill both pools after the rest of the day at
		// rest, within what the crop takes in this step (shared model) and
		// tonight's sugar cap (the formal 0.1 g meal, Lepidoptera_Adult).
		const double demandUl = std::min(NectarDemandUl(stepSeconds),
			Pollinator::NectarVolumeUl(RemainingNectarAllowance(), m_EnergyParameters));
		const Noctua::PatchNectar patch = m_OurPopulationManager->CurrentPatchNectar(m_Location_x, m_Location_y);
		const double wantedSugarMg = std::min(Pollinator::NectarSugarMg(demandUl, m_EnergyParameters), patch.sugarMg);
		const double takenSugarMg = wantedSugarMg > 0.0
			? m_OurPopulationManager->TakeNectarSugar(m_Location_x, m_Location_y, wantedSugarMg) : 0.0;
		ConsumeNectarSugar(takenSugarMg);
		visitSugarMg += takenSugarMg;
		m_NectarSugarTonightMg += takenSugarMg;
		// The shared model tops the crop up from what she took and pays the step.
		FeedInPatch(stepSeconds, Pollinator::GutContents{Pollinator::NectarVolumeUl(takenSugarMg, m_EnergyParameters), 0.0});
		hoursInPatch += stepSeconds / 3600.0;
		if (remainingSeconds <= 0.0) break;
		// Eq. 19 (Eristalis formal model p. 35, Noctua values): she leaves with
		// p0 + k t F_ref / F, F the patch's nectar sugar density (mg/m2); 1
		// without nectar. No draw when the probability is 0 or 1.
		const double leaveProbability =
			Pollinator::PatchLeavingProbability(hoursInPatch, patch.sugarDensityMgPerM2, m_PatchLeaving);
		const bool leave = leaveProbability >= 1.0 || (leaveProbability > 0.0 && g_rand_uni_fnc() < leaveProbability);
		if (!leave) continue;
		// Pesticide where she fed (Osmia form; X2, handoff X237): contact with
		// the plants and the nectar sugar of the visit (mg). Engine off: no effect.
		// Deviation NOC-29: contact and nectar intake per patch visit (X237, X239, X253).
		PesticideExposureAtFeedingSite(m_Location_x, m_Location_y, visitSugarMg);
		visitSugarMg = 0.0;
		const Pollinator::FoodPatchTarget target = SelectPatchTarget();
		if (Pollinator::HasFoodPatchTarget(target) && FlyTo(target.x, target.y)) hoursInPatch = 0.0;
	}
	// Pesticide of the last visit of the night.
	if (feedingSeconds > 0.0) PesticideExposureAtFeedingSite(m_Location_x, m_Location_y, visitSugarMg);
	m_NectarSugarTotalMg += m_NectarSugarTonightMg;
	return TTypeOfPollinatorAdultState::toPAS_Reproduce;
}

// Deviation NOC-22: host-element proxy for laying habitat, includes woody types (X132, X170).
bool Noctua_Female::FlyToLayingSite()
{
	// Formal model p. 14: suitable herbaceous vegetation (non-arable, not
	// rotational grass: the X132 host list) within tonight's remaining range,
	// chosen with probability proportional to polygon area up to A.
	const auto sites = m_OurPopulationManager->LayingSitesWithin(
		m_Location_x, m_Location_y, m_DistanceRemainingM);
	// Weight of each site: its area, capped at A (larger polygons are no more
	// attractive than A; formal model p. 14).
	double total = 0.0;
	for (const auto& site : sites) total += std::min(site.area_m2, m_LayingSiteFullAreaM2);
	if (sites.empty() || total <= 0.0) return false;
	double pick = g_rand_uni_fnc() * total;
	for (const auto& site : sites) {
		pick -= std::min(site.area_m2, m_LayingSiteFullAreaM2);
		if (pick <= 0.0) {
			const int width = m_OurLandscape->SupplySimAreaWidth();
			const int height = m_OurLandscape->SupplySimAreaHeight();
			double dx = std::abs(site.x - m_Location_x), dy = std::abs(site.y - m_Location_y);
			dx = std::min(dx, width - dx); dy = std::min(dy, height - dy);
			const double distance = std::hypot(dx, dy);
			// The laying flight is paid at flight power with the survival
			// reserve (M5, X253); if her energy cannot pay it she stays and
			// the batch waits.
			if (distance > 0.0 && !FundFlight(distance / m_AdultEnergy.flightSpeedMPerS)) return false;
			MoveTo(site.x, site.y, distance);
			if (distance > 0.0) ++m_MovesTonight;
			return true;
		}
	}
	return false;
}

TTypeOfPollinatorAdultState Noctua_Female::st_Reproduce()
{
	if (m_TodaysRequest) {
		const auto request = *m_TodaysRequest;
		m_TodaysRequest.reset();
		// Only on a flying night, and only if a laying site lies within
		// tonight's remaining range; otherwise the batch keeps its eggs for a
		// later night (X133 decision 6).
		const bool laid = m_OurPopulationManager->NightFlightPossible() && FlyToLayingSite();
		if (laid) m_OurPopulationManager->LayClutch(*this, request.eggs);
		else m_OurPopulationManager->RecordLayingRefusal();
		m_Schedule.ResolveBatch(request.day_index, request.batch_index, laid);
	}
	// The rest of the day (and the day after the night) at resting power,
	// paid in 15-minute steps with fat mobilised before each (shared model).
	CloseEnergyDay();
	// Starvation: lifetime unpaid energy beyond the tolerance (M5, X253).
	if (DeficitToleranceExceeded()) {
		m_OurPopulationManager->RecordStarvation();
		KillThis();
		return TTypeOfPollinatorAdultState::toPAS_Die;
	}
	return TTypeOfPollinatorAdultState::toPAS_Develop;
}

void Noctua_Female::RecordPesticideDeath()
{
	// Counted for the phenology output (female_pesticide_deaths; user
	// decision X240, i). Called once per death by the shared adult code.
	m_OurPopulationManager->RecordPesticideDeath(NoctuaLifeStage::Female);
}

#ifdef __POLLINERA_TKTD
void Noctua_Female::PesticideActiveHoursToday(bool a_hours[24]) const
{
	// Her exposure hours are her flight hours tonight (package X3; X237 item
	// 2): the hours of the night open to flight, not the daylight hours of
	// the day-active adults.
	m_OurPopulationManager->NightFlightHours(a_hours);
}
#endif

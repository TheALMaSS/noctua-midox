#pragma once
/** \file Noctua.h
 * \brief Noctua pronuba (large yellow underwing): the animal classes and their
 * biology, following the Osmia layout (Osmia.h/.cpp). The population manager
 * is in Noctua_Population_Manager.h/.cpp.
 *
 * <b>Formal model.</b> Topping, C. J. and Pettersson, L. B. (2025) The Formal
 * Model for Noctua pronuba (Lepidoptera, Noctuidae) representing a typical
 * agricultural-landscape night-flying moth species for pesticide risk
 * assessment. Food and Ecological Systems Modelling Journal 6: e165232,
 * https://doi.org/10.3897/fmj.6.165232. Page and equation numbers in the
 * comments ("formal model p. 14", "Eq. 3") refer to it. Where the code
 * departs from it, the comment carries a `Deviation NOC-nn` tag, and the row
 * of that number in docs/model_refactoring/formal_model_deviations.md gives
 * the formal rule, the code rule, the reason and the status.
 *
 * <b>Contents.</b> Sections, in order: immature development, immature
 * mortality (daily, winter onset, soil moisture, cultivation), larval host
 * habitat, adult sex, day length, egg budget, adult timing and laying
 * schedule, then the stage classes (Noctua_Base, egg batch, larva, pupa) and
 * the adult female. The equations and rules are documented free functions of
 * namespace Noctua or member functions of the stage classes (charter rule 4).
 * Folded from 13 separate files in charter refactor package N2 (handoff X196).
 *
 * <b>Class hierarchy</b> (linear single inheritance, charter rule 1):
 *  - TAnimal → TAnimalToxicity → Noctua_Base → Noctua_EggBatch, Noctua_Larva
 *    (feeding instars 1-7 and the prepupa), Noctua_Pupa;
 *  - TAnimal → TAnimalToxicity → Pollinator_Adult → Lepidoptera_Adult →
 *    Noctua_Female. Only females are represented as adults; males leave the
 *    model at emergence (Deviation NOC-12).
 *
 * <b>Representation.</b> An egg batch is one object with an egg count
 * (NOC-31); the larvae of one batch are one cohort object with a count until
 * instar 7, then individuals (NOC-32); prepupae, pupae and females are
 * individuals. Each egg or cohort member still dies on its own (binomial
 * number of deaths at the individual probability).
 *
 * <b>Daily order</b> (Population_Manager::Run, one call a day; serial, one
 * worker thread):
 *  1. Noctua_Population_Manager::DoFirst(): caches the day's weather (daily
 *     mean and minimum air temperature, 7-day mean, day
 *     length and its fall from the year's longest day, tonight's hours open
 *     to flight), draws the year's pupation-parasitism probability on the
 *     first day of each year, rebuilds the flower-patch catalogue, splits the
 *     cohorts that reached instar 7 the day before, and takes the start-of-day
 *     larval census per polygon (density d of Eq. 3).
 *  2. BeginStep of every animal, lists in the order egg batches, larvae,
 *     pupae, females: each immature applies the winter-onset kill (eggs on
 *     1 December) and then today's farm operations at its cell (soil
 *     cultivation kill); a female applies the pesticide tests (engine on only).
 *  3. Step passes, lists in the same order, repeated until every animal has
 *     finished its day. An immature runs its whole day in one Step() call
 *     (mortality, then development, then any change of stage at the end of
 *     the day; plan L3, SD-1). A
 *     female runs her whole night in one call: st_Develop() → st_Forage() →
 *     st_Reproduce() on a night open to flight, st_Develop() →
 *     st_Reproduce() otherwise.
 *  4. Noctua_Population_Manager::DoLast(): day count, expiry of external
 *     development factors, phenology output line.
 *
 * <b>New animals on the day they are created</b> (stage-day rule, package
 * SD-1, user decision Q-MX6-3 of 5 December 2026, one rule for the four
 * species, as the parasitoid library and Osmia): laid egg batches are
 * created already stepped and develop from the next day. A successor
 * created by a change of stage (larvae from a hatching batch, a pupa from a
 * pupating prepupa, a female from an emerging pupa) is created at the end of
 * the completing stage's day, also already stepped: the calendar day of the
 * change is the old stage's day (its mortality, its development), and the
 * successor first acts on the next day (BeginStep and Step). So every
 * animal meets one day of daily mortality per calendar day. The share of
 * the completion day that the old stage did not need (its development
 * beyond completion divided by the day's increment, 0-1) is carried over:
 * the successor's first developing day counts as 1 + that share of a day
 * at that day's conditions (Noctua::SurplusDayFraction()). A female has no
 * development, so nothing is carried to her. Until SD-1 the successor ran a
 * full day in its new stage on the day of the change (two days of daily
 * mortality, an extra day of development; the overshoot dropped; MXD-N16).
 *
 * <b>Random draws</b> (all from the ALMaSS stream: g_rand_uni_fnc() or
 * std:: distributions on g_generator; with G_RNG_MODE 0, the default, both
 * are the same generator), in the order made:
 *  - manager, at construction: two uniform integers (x, y) per attempt to
 *    place each founder prepupa on a host-habitat cell (NOCTUA_START_NUMBER);
 *  - manager, DoFirst() on the first day of a year: one uniform for the
 *    year's parasitism probability (none when NOCTUA_PUPATION_PARASITISM_MAX
 *    is 0);
 *  - every immature, BeginStep(): one draw on a qualifying soil cultivation
 *    (a binomial number by inversion from one uniform for a batch or cohort);
 *  - egg batch, Step(): pesticide (engine on only), then one uniform for the
 *    day's binomial number of deaths; no draw at hatch;
 *  - feeding larva, Step(): pesticide (engine on only); one draw if its
 *    vegetation is removed today (instars 1-6); one draw for the day's
 *    mortality; from instar 7 an individual draws its development-rate
 *    multiplier once (normal; none when NOCTUA_DEVELOPMENT_RATE_SD is 0);
 *  - prepupa, Step(): pesticide (engine on only); one draw for the day's
 *    mortality; on its first dormant day one normal draw of its own release
 *    day length (none when NOCTUA_PREPUPAL_RELEASE_SD_H is 0) and, for a
 *    founder, its rate multiplier; at pupation one uniform for parasitism
 *    (none when the year's probability is 0);
 *  - pupa, Step(): pesticide (engine on only); one uniform for the day's
 *    mortality; its rate multiplier on its first developing day; at
 *    emergence one uniform for the sex, then, for a female, her allocation
 *    (Noctua_Female::DrawAllocation(): two gamma variates, two uniform
 *    integers, one normal, at least one normal, then one normal for her
 *    summer-rest threshold, none when NOCTUA_AESTIVATION_TEMPERATURE_SD_C
 *    is 0; NO-97);
 *  - female, Step(): one uniform for background mortality every day;
 *    pesticide (engine on only); at least one normal
 *    for tonight's dispersal cap on a flying night; while feeding, one
 *    uniform for each patch-leaving test whose probability lies strictly
 *    between 0 and 1 and one uniform for each patch choice; one uniform for
 *    the laying site when a batch is due and a site lies in range.
 *
 * <b>Comment conventions and record codes.</b> `[Unsupported by literature]`
 * marks a value with no published source (its default is the provisional or
 * fitted value, X204). X numbers are entries of the refactor handoff
 * (docs/model_refactoring/eristalis_refactor_handoff.md); N-, NO- and Q-NO-
 * numbers are packages and user decisions of the Noctua calibration
 * (docs/species/noctua_log.md); L- numbers are lead-log entries
 * (docs/species/lead_log.md); D numbers are the charter-refactor decisions
 * (docs/model_refactoring/charter_refactor_plan.md, open_decisions.md);
 * NOC-nn are rows of the deviation register. Pattern names (D1, D3, M1, M2,
 * N8, P1-P8, S1) are the Noctua calibration patterns
 * (docs/CalibrationInfo/patterns_pronuba.md); they are provenance of
 * values, not part of the implementation.
 */
#include <array>
#include "../core/code/common/ThermalPerformance.h"
#include "../Landscape/Treatment.h"
#include "../Landscape/LandscapeFarmingEnums.h"
#include "../BatchALMaSS/ALMaSS_Setup.h"
#include "../ALMaSSDefines.h"
#include "../Landscape/ls.h"
#include "../BatchALMaSS/PopulationManager.h"
#include "../Pollinator/Lepidoptera_Adult.h"
#include "../Pollinator/Pollinator_ImmaturePesticide.h"
#include "../Pollinator/Pollinator_FlowerPatches.h" // flower-patch supply and choice (M5, X253)
#include <optional>
#include <vector>
#include <cstddef>
#include <cstdint>

// ============================================================================
// Development of the immature stages (temperature responses, instars, prepupa)
// (from NoctuaDevelopment, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {

// The feeding fraction of larval development (instar boundaries) and the
// prepupal threshold are parameters of Noctua_Larva (charter rule 7; N3, X197).
/** \brief Larval stage: seven feeding instars, then the prepupa.
 *
 * The stages follow one another forward only, First → ... → Seventh →
 * Prepupa, as development accumulates (AdvanceLarvalDevelopment). Instars
 * 1-6 feed at the soil surface at night; instar 7 burrows into the top
 * soil (formal model p. 10). The prepupa has stopped feeding, rests in an
 * earthen cell and is the overwintering (arrested) stage (formal model
 * pp. 5, 8). The formal model places an instar boundary at each 1/7 of the
 * total larval development (p. 7); here the seven boundaries share the
 * feeding fraction Noctua_Larva::m_FeedingDevelopmentFraction (X50).
 *
 * Enumerators (kept on one line): First to Sixth, feeding instars 1-6 at the
 * soil surface at night; Seventh, feeding instar 7 in the top soil layer;
 * Prepupa, feeding has stopped and the animal is arrested over winter until
 * it is warm enough to develop on to pupation.
 */
enum class LarvalStage { First, Second, Third, Fourth, Fifth, Sixth, Seventh, Prepupa };

/** \brief Instar and development progress of one larva.
 *
 * Held by Noctua_Larva and passed in struct_Noctua when a larva is created
 * (hatching, founders). Changed only by AdvanceLarvalDevelopment() and
 * AdvancePrepupalDevelopment(). */
struct LarvalDevelopmentState {
	LarvalStage stage = LarvalStage::First; ///< Current instar or prepupa.
	/// Fraction of TOTAL larval development completed, feeding and prepupal
	/// phases together (dimensionless, 0 to 1; pupation at 1).
	double progress = 0.0;
};

/** \brief Result of one day of feeding-larva development (AdvanceLarvalDevelopment).
 *
 * Develop: still in the same instar. AdvanceInstar: crossed an instar
 * boundary today and moults to the next instar. EnterPrepupa: crossed the
 * last feeding boundary, so feeding stops and the prepupa begins. */
enum class LarvalDevelopmentOutcome { Develop, AdvanceInstar, EnterPrepupa };

/// Source-derived rates in fraction of a stage per day at degrees C.
/// These use the shared double-precision thermal function, not legacy float
/// arithmetic. Larval development includes the feeding and prepupal phases.
/// Published external cutoffs: zero below 6 C for eggs/larvae, 7 C for pupae
/// (formal model pp. 7-8).
/// Equality uses the fitted curve; this does not change its fitted Tmin or
/// suppress mortality, which the animal assesses before requesting a rate.
/// The curves are the Lobry-Rosso-Flandrois (LRF) thermal performance curve
/// of formal model Eq. 1 (p. 3, core/code/common/ThermalPerformance). The egg
/// uses the formal model's Table 2 (p. 7). The larva and the pupa do not use
/// Tables 3 and 4: the larval curve is refitted to Madge (1962, Table VI) and
/// the pupal curve to Singh at 10-15 °C and Madge at 20-25 °C (Deviation
/// NOC-30; user decisions N-9 and P1-b; the tuples and their provenance are
/// in Noctua.cpp). The tuples and the cutoffs are the Cfg keys
/// NOCTUA_*_DEVELOPMENT_LRF and NOCTUA_*_DEVELOPMENT_CUTOFF_C (compiled-in
/// constants until MX-6 amendment A-1, package SD-1), held by the stage
/// classes. Called once a day by each developing animal (deterministic; no
/// draw).
/// \param temperature Daily mean air temperature (°C).
/// \return Fraction of the stage completed today (per day, >= 0).
double EggDevelopmentIncrement(double temperature);
double LarvalDevelopmentIncrement(double temperature);
double PupalDevelopmentIncrement(double temperature);
/** \brief The share of the day a stage did not need to complete its
 *  development (stage-day rule, package SD-1, user decision Q-MX6-3).
 *
 * A stage that reaches development 1 today has used only part of today's
 * increment: the share of the day left over is (after - 1) / increment.
 * The successor, which first acts tomorrow, is credited that share of a day
 * of development on its first developing day (1 + share days at that day's
 * conditions), so the stage change does not round the life cycle up or
 * down by whole days. Deterministic; no draw.
 * \param before Development before today's increment (stage fraction).
 * \param after Development after it (>= 1 on the day of completion).
 * \param increment Today's increment (stage fraction per day).
 * \return The share, 0-1; 0 if the stage had completed before today (a
 *  founder placed complete) or the increment is not positive. */
double SurplusDayFraction(double before, double after, double increment);
/// Same total-development units as the larval fit, but zero at or below
/// Noctua_Larva::m_PrepupalThresholdC (8 °C; Singh 1956, Table XXIV; X50).
/// The formal model stops growth below 6 °C (p. 8); the prepupal boundary is
/// provisional.
double PrepupalDevelopmentIncrement(double temperature);

/// Progress through the reserved prepupal fraction, retaining overshoot.
/// Completion requires a positive increment; cold completed founders stay held.
bool AdvancePrepupalDevelopment(LarvalDevelopmentState& state, double daily_increment);

/// Reject non-finite/negative state and rates rather than silently repair them.
void ValidateDevelopmentProgress(double progress);
void ValidateLarvalDevelopmentState(const LarvalDevelopmentState& state);

/// Add a non-negative daily fraction. Completion includes equality at one.
bool AdvanceStageDevelopment(double& progress, double daily_increment);

/// Advance at most one boundary (f/7, 2f/7, ..., f, where f is
/// Noctua_Larva::m_FeedingDevelopmentFraction, 0.8 by default), retaining overshoot.
/// Call only for a developing instar, after its daily mortality assessment.
/// Entry to prepupa finishes this day's development; release is a separate
/// decision on a subsequent day, completing the remaining requirement to 1.0.
LarvalDevelopmentOutcome AdvanceLarvalDevelopment(
	LarvalDevelopmentState& state, double daily_increment);

} // namespace Noctua

// ============================================================================
// Daily mortality of the immature stages (temperature, density, cold, pupal frost)
// (from NoctuaMortality, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {


/// Equation 3 inputs (formal model p. 17): m(d) = m0 + alpha d^beta.
/// Density d is counted per 100 m2 of the polygon the larva is in (N-1,
/// NO-7; until then per 10 x 10 m cell), from the start-of-day census. Which
/// larvae d counts depends on NOCTUA_LARVAL_CROWDING_SIZE_ASYMMETRIC: on (the
/// default since NO-85; NOC-45), the surface larvae (instars 1-6) at least as
/// far developed as the asking larva; off, every live larva and prepupa of
/// the polygon. Instar 7 and the prepupa take d = 0 (NOC-25). alpha has units
/// (individuals/100 m2)^(-beta) per daily probability increment. Baseline is
/// a probability in [0,1]. To migrate a hectare-based coefficient:
/// alpha_100m2 = alpha_ha * 100^beta.
/// Filled by Noctua_Larva::SetParameterValues() from Cfg (m_LarvalMortality);
/// used by the larva's daily mortality. Formal model Eq. 3, p. 17.
/** \brief How the Eq. 3 rate m(d) = m0 + alpha d^beta becomes one day's death probability.
 *
 * The formal model (p. 17) gives m(d) as a "mortality rate" and does not say
 * whether it is a daily probability or an instantaneous rate, nor whether d
 * is held at the morning count or falls as larvae die during the day. All
 * three forms agree when alpha d^beta is small (survival about
 * 1 - m0 - alpha d^beta); they differ only in crowded polygons. With S(d) the
 * day's survival, the survivors of a polygon are d S(d) per 100 m2:
 * - CappedProbability (0; the default until NO-76): m read as a daily probability,
 *   S = 1 - min(1, m0 + alpha d^beta). Survivors d S fall as d rises once
 *   alpha d^beta > 1/(1 + beta) (0.4 at beta 1.5) and are 0 once
 *   m0 + alpha d^beta >= 1 (over-compensation; NO-70).
 * - Exponential (1): the crowding term read as a constant hazard over the
 *   day at the morning density, S = (1 - m0) exp(-alpha d^beta) (user
 *   Q-NO-70b, L-188). Never 0, but survivors d S (a Ricker curve) still fall
 *   once alpha beta d^beta > 1 (alpha d^beta > 0.67 at beta 1.5; NO-72).
 * - WithinDay (2): the crowding term read as an instantaneous rate with d
 *   falling as the crowded larvae die through the day,
 *   dD/dt = -alpha D^(1 + beta), whose one-day solution gives
 *   S = (1 - m0) (1 + alpha beta d^beta)^(-1/beta). Survivors d S rise with
 *   d for every beta > 0 towards a ceiling (alpha beta)^(-1/beta) per
 *   100 m2 per day (compensation without over-compensation; at beta = 1 the
 *   Beverton-Holt form d / (1 + alpha d)). Screened in NO-72; the default
 *   since NO-76 (user decision Q-NO-72b, 23 November 2026), with alpha refitted.
 * m0 acts as an independent daily factor in forms 1 and 2, so d = 0 gives
 * exactly m0 in every form (the soil stages, which take d = 0, NOC-25).
 * Chosen by NOCTUA_LARVAL_DENSITY_FORM (Noctua.cpp); deviation row NOC-43.
 */
enum class DensityMortalityForm : int {
	CappedProbability = 0, ///< m0 + alpha d^beta as a daily probability capped at 1 (the rule until NO-76).
	Exponential = 1,       ///< Daily survival (1 - m0) exp(-alpha d^beta): hazard at the morning density.
	WithinDay = 2          ///< Daily survival (1 - m0) (1 + alpha beta d^beta)^(-1/beta): d falls through the day (the default since NO-76).
};

/** \brief The values of Eq. 3 for one stage: m0, alpha, beta and the daily
 *  form. Held in Noctua_Larva::m_LarvalMortality (from Cfg); the larva copies
 *  it and replaces m0 by the soil-stage m0 for instar 7 and the prepupa. */
struct DensityMortalityParameters {
	double baseline_daily_probability; ///< m0: density-independent daily mortality (probability, 0-1).
	double density_coefficient;        ///< alpha: scaling coefficient (>= 0), units as above.
	double density_exponent;           ///< beta: density exponent (> 0; dimensionless).
	/// How m0 + alpha d^beta becomes a daily probability (NO-72; see DensityMortalityForm).
	/// The initialiser serves code that builds the struct by hand; a run copies
	/// NOCTUA_LARVAL_DENSITY_FORM (default 2, WithinDay, since NO-76).
	DensityMortalityForm form = DensityMortalityForm::CappedProbability;
};

/// Daily death probability of Eq. 3 in the chosen form (DensityMortalityForm):
/// capped m0 + alpha*d^beta by default; beta > 0, alpha >= 0, d >= 0.
/// This is only the non-parasitoid density/background component, not total death.
double DensityDailyMortalityProbability(double individuals_per_100_square_metres,
	const DensityMortalityParameters& parameters);

/// Equation 8 coefficients. No implicit species tuple or stage-to-day conversion.
/// Daily survival = 1/(1+exp(a + bT + cT²)) at daily mean temperature T (°C)
/// (formal model Eq. 8, p. 20). The egg and larval tuples are the Cfg keys
/// NOCTUA_EGG_THERMAL_SURVIVAL and NOCTUA_LARVAL_THERMAL_SURVIVAL (Noctua.cpp).
struct ThermalSurvivalParameters {
	double intercept; ///< a (dimensionless).
	double linear;    ///< b (per °C).
	double quadratic; ///< c (per °C²).
};

/// Evaluate 1/(1+exp(a+b*T+c*T*T)) stably. This is a survival factor, not mortality.
/// All inputs must be finite; reject overflow in the polynomial argument.
double ThermalSurvivalFactor(double temperature, const ThermalSurvivalParameters& parameters);

/// Equation 8 daily thermal factors, before baseline/other causes are combined.
/// Egg: the formal model prints a = 15.48, b = -4.0, c = 0.1157 (p. 21); the
/// code uses a = 16.465, b = -4.0, c = 0.1213, refitted to the text's
/// constraints (user decision X205; Deviation NOC-24).
/// Larval +22.33 intercept is the user's provisional correction of the printed
/// -22.33 (p. 20), accepted 21 September 2026, not a new fitted value
/// (Deviation NOC-04). Both tuples are Cfg keys (Noctua.cpp; compiled in
/// until MX-6 amendment A-1, SD-1).
/// \param temperature Daily mean air temperature (°C). \return Daily survival factor (0-1).
/// Do not convert these factors from stage to daily survival a second time.
double EggThermalSurvivalFactor(double temperature);
double LarvalThermalSurvivalFactor(double temperature);

/// X21 egg-specific background probability per day, finite in [0,1].
/// Provisional default, unsupported by literature (X204); excludes thermal mortality.
/// Filled by Noctua_EggBatch::SetParameterValues() (m_EggMortality).
struct EggMortalityParameters {
	double background_daily_probability; ///< Egg background mortality per day (probability, 0-1).
};

/// 1-(1-background)*egg_thermal_survival, using daily mean air temperature.
/// No egg-density effect provisionally (X21), no development-rate multiplier.
/// Cultivation/calendar mortality and unresolved causes are separate.
double EggDailyMortalityProbability(double temperature, const EggMortalityParameters& parameters);

/// Compose one daily mortality probability with an additional daily survival
/// factor: 1 - (1 - mortality)*survival. Both inputs must be finite in [0,1].
/// Mortality already includes background; do not apply background again here.
/// The survival factor must describe an additional effect conditional on prior
/// survival (or be modelled as independent), not an all-cause survival estimate.
/// No stage policy, cumulative survival, coefficient default or RNG is implied.
double CombineDailyMortalityWithSurvival(double daily_mortality, double daily_survival_factor);

/// Background/density plus thermal component for an explicitly supplied stage.
/// Instars 1-7 use the accepted larval thermal factor. Prepupae provisionally
/// use background/density only (user decision, 21 September 2026).
/// Requires finite temperature even when the stage does not use the curve.
/// Parameters come from Cfg (provisional defaults, X204). This is not total mortality: management,
/// winter extremes, moisture, pesticides and parasitoids remain outside it.
double LarvalDailyMortalityProbability(LarvalStage stage, double temperature,
	double individuals_per_100_square_metres, const DensityMortalityParameters& parameters);

/// Validated wrapper around the common strict draw < probability decision.
/// Caller owns random generation. Probability is [0,1]; draw must be [0,1).
bool MortalityOccurs(double daily_probability, double unit_uniform_draw);

/** \brief How many of `trials` independent animals die today, each with
 *  probability `probability`: one binomial draw by inversion of the binomial
 *  distribution from a single uniform draw (egg batches, N-14).
 *
 * Used for the eggs of a batch (Noctua_EggBatch), which share a cell and a
 * day and so share each daily probability: the binomial number is
 * distributed exactly as the deaths of the same eggs drawn one by one.
 * Inversion walks the cumulative distribution from 0 deaths upwards
 * (for a probability above 0.5, the survivors are drawn instead, so the walk
 * stays short and the first term cannot underflow for a batch of up to 850
 * eggs). Caller owns random generation (the ALMaSS stream, g_rand_uni_fnc()).
 * \param trials Number of eggs at risk (>= 0; at most 1,000, beyond a batch).
 * \param probability Daily death probability of each (0-1).
 * \param unit_uniform_draw Uniform draw in [0,1).
 * \return Deaths, 0 to trials. Throws on invalid input. */
int BinomialDraw(int trials, double probability, double unit_uniform_draw);

/// X45 candidate cold-period component. Explicit diagnostic/calibration inputs,
/// not fitted defaults. The boundary is inclusive; subzero injury is unresolved.
/// Filled by Noctua_Larva::SetParameterValues() when the rule is on (m_LarvalCold).
struct LarvalColdMortalityParameters {
	double upper_temperature; ///< At daily mean temperature at or below this (°C) the cold rule applies.
	double daily_probability; ///< Larval mortality per cold day, replacing the thermal factor (0-1).
};

/// Replace (do not add to) the old thermal factor at T <= upper_temperature.
/// Other temperatures retain the old response. Background/density is applied
/// once, and prepupae retain their existing exemption from thermal mortality.
/// X46: enabled explicitly by the manager's optional cold-period parameters.
double LarvalColdPeriodMortalityProbability(LarvalStage stage, double temperature,
	double individuals_per_100_square_metres, const DensityMortalityParameters& density,
	const LarvalColdMortalityParameters& cold);

/// X19 pupal background/cold probabilities per day (not fitted; kept as
/// implemented, register NOC-09, user Q-DOC-1), not increments to add to another background term. All four must be
/// supplied, finite in [0,1], and non-decreasing towards colder bands.
/// Filled by Noctua_Pupa::SetParameterValues() (m_PupalMortality). Each value
/// is a total daily mortality probability (0-1) for one band of daily mean
/// air temperature.
struct PupalMortalityParameters {
	double above_zero;              ///< T > 0 °C.
	double minus_five_to_zero;      ///< -5 < T <= 0 °C.
	double minus_ten_to_minus_five; ///< -10 < T <= -5 °C.
	double at_or_below_minus_ten;   ///< T <= -10 °C.
};

/// Daily mean AIR temperature (C), provisionally using Landscape::SupplyTemp.
/// Bands: T>0; -5<T<=0; -10<T<=-5; T<=-10. All parameters are validated,
/// including unused bands. No date, development-rate multiplier, stage-survival
/// conversion, implicit certain-death threshold or additional baseline.
/// This component excludes cultivation and other separately modelled causes.
double PupalDailyMortalityProbability(double daily_mean_air_temperature,
	const PupalMortalityParameters& parameters);

} // namespace Noctua

// ============================================================================
// Mortality at the onset of winter
// (from NoctuaWinterMortality, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {

/** \brief Immature stage as seen by the winter-onset rule.
 *
 * Egg: an egg (not in diapause; killed at the onset of winter).
 * DevelopingLarva: a feeding instar 1-7, also on a cold day without growth.
 * ArrestedPrepupa: the overwintering prepupa. Pupa: a pupa in the soil.
 * The order follows the life cycle. Each immature reports its value through
 * Noctua_Base::WinterStage(). */
enum class WinterImmatureStage { Egg, DevelopingLarva, ArrestedPrepupa, Pupa };

/// Map actual development stage, not temperature or percentage progress.
/// A cold-paused instar is still DevelopingLarva. Reject invalid stage values.
WinterImmatureStage WinterStageForLarva(LarvalStage stage);

/// Formal model p. 21: non-diapause stages die at the onset of winter, taken
/// as 1 December (NOCTUA_WINTER_ONSET_DAY, day 334 by default; Cfg since MX-6
/// amendment A-1). X45: retain certain death on that day for eggs only. Developing larvae,
/// prepupae and pupae are not killed by date; their other mortality still applies.
/// Day uses the existing ALMaSS 365-day calendar, zero-based [0,364].
/// This is an annual date check, not a winter-long ban, temperature threshold,
/// RNG draw or adult policy. The caller owns scheduling before development
/// (Noctua_Base::BeginStep()). \return True if the animal dies today.
bool WinterOnsetMortalityOccurs(WinterImmatureStage stage, int day_in_year);

} // namespace Noctua

// ============================================================================
// Soil-moisture survival of larvae, prepupae and pupae
// (from NoctuaMoisture, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {

/// Candidate X23 response to ALMaSS's POSITIVE suction magnitude in MPa:
/// smaller means wetter, larger means drier. Not signed matric potential,
/// volumetric water content, or Singh's percent water per dry soil mass.
/// Required, unfitted inputs: 0 < wet_edge <= dry_edge; hazards >= 0;
/// every parameter finite. No species/stage defaults or implicit conversion.
/// The formal model describes the response as a super-Gaussian of soil
/// moisture in percent of dry weight (Eq. 9, pp. 21-22); this record holds the
/// X23 suction form instead (see MoistureDailySurvivalFactor; an implementation
/// compromise, Deviation NOC-11, decided at NO-95).
/// Filled from the NOCTUA_MOISTURE_* Cfg arrays by Noctua_Base::SetParameterValues().
struct MoistureSurvivalParameters {
	double wet_edge_mpa; ///< Suction (MPa) below which the soil is too wet; survival falls towards zero suction.
	double dry_edge_mpa; ///< Suction (MPa) above which the soil is too dry; survival falls with ln(suction).
	/// Additional hazard per day at zero suction (not a mortality probability).
	double wet_hazard_per_day;
	/// Additional hazard per day at suction = e * dry_edge_mpa.
	double dry_hazard_per_day;
};

/// X26: prepupae share developing larvae's moisture edges and response shape,
/// with independently supplied wet/dry strengths. Reduced strength is a testable
/// user hypothesis, not an enforced inequality or a calibrated default.
struct PrepupalMoistureStrengths {
	double wet_hazard_per_day; ///< Prepupal hazard per day at zero suction (>= 0).
	double dry_hazard_per_day; ///< Prepupal hazard per day at suction = e x the larval dry edge (>= 0).
};
/// The soil-moisture parameters of all immature stages, held in
/// Noctua_Base::m_Moisture when NOCTUA_MOISTURE_MORTALITY is on. Eggs use the
/// developing-larva record (Singh 1956 did not report eggs; formal model p. 21; X170).
struct ImmatureMoistureParameters {
	MoistureSurvivalParameters developing_larvae; ///< Instars 1-7 (and eggs).
	PrepupalMoistureStrengths prepupae;           ///< Prepupae: own strengths at the larval edges.
	MoistureSurvivalParameters pupae;             ///< Pupae: own edges and strengths.
};
/// The full prepupal record: the developing-larva edges with the prepupal strengths (X26).
MoistureSurvivalParameters PrepupalMoistureParameters(const ImmatureMoistureParameters& parameters);
/// Validate every stage's record, including stages absent from the population.
void ValidateImmatureMoistureParameters(const ImmatureMoistureParameters& parameters);

/// One-day ADDITIONAL survival factor, not all-cause or stage-completion
/// survival. Neutral between the two edges. Outside that interval:
/// wet hazard = wet_hazard * (1 - suction/wet_edge)^2;
/// dry hazard = dry_hazard * ln(suction/dry_edge)^2; survival = exp(-hazard).
/// The plateau, quadratic shoulders and log dry axis are design assumptions,
/// not fits to Singh (1956) (kept when NOC-11 was decided, NO-95). See
/// noctua_moisture_response.md.
///
/// nullopt means unavailable and returns nullopt, NEVER neutral survival.
/// Parameters are validated even when the observation is unavailable. A valid
/// zero observation is distinct from missing data; negative/non-finite readings
/// throw invalid_argument. No clipping, absolute value, RNG, stage policy or
/// Landscape access. Caller must validate observation provenance: ALMaSS
/// also uses zero as a missing-map/water-polygon sentinel. The animals call
/// it through Noctua_Base::MoistureSurvival(), with the suction read by
/// Noctua_Population_Manager::SoilSuctionAt().
/// \param suction_mpa Soil water suction (MPa, positive), or nullopt if unavailable.
/// \param parameters The stage's edges and hazard strengths (validated).
/// \return Today's additional survival factor (0-1), or nullopt.
std::optional<double> MoistureDailySurvivalFactor(
	std::optional<double> suction_mpa, const MoistureSurvivalParameters& parameters);

} // namespace Noctua

// ============================================================================
// Mortality from soil cultivation
// (from NoctuaCultivation, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {

// The daily cultivation kill probability is Noctua_Base::m_CultivationMortality (N3, X197).

/** \brief How a farm operation affects the Noctua immatures in the soil (X17).
 *
 * QualifyingCultivation: ploughing, heavy or pre-sowing cultivation, or
 * full-area harrowing; kills an immature with probability
 * Noctua_Base::m_CultivationMortality (formal model p. 21: "all soil
 * cultivation"). NoOperation: the explicit no-operation record
 * (sleep_all_day). Unresolved: every other operation; no cultivation kill
 * is applied, which is not a claim that it is harmless. See
 * noctua_cultivation_mortality.md for the full list. */
enum class CultivationTreatment { QualifyingCultivation, NoOperation, Unresolved };

/// Species interpretation only. Unresolved is not a claim of harmlessness.
/// Reject undeclared codes; preserve combined cultivation-and-sowing membership.
/// The qualifying list is the Cfg key NOCTUA_CULTIVATION_OPERATIONS
/// (Noctua_Base::m_CultivationOperations; compiled in until MX-6 A-1).
CultivationTreatment ClassifyCultivationTreatment(FarmToDo treatment);



} // namespace Noctua

// ============================================================================
// Larval host habitat
// (from NoctuaHostHabitat, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua::Reference {
// The legacy NoctuaIsToleHost element classification, kept distinct from
// nectar availability. This is a habitat proxy, not a resolved host-plant map.
/** \brief True if a landscape element type is larval host habitat.
 *
 * Formal model p. 14: suitable herbaceous vegetation, excluding arable and
 * rotational grass fields. The element types are the Cfg key
 * NOCTUA_HOST_ELEMENT_TYPES (Noctua.cpp; the 27 types copied from the legacy
 * NoctuaIsToleHost in X132, no published source for the mapping; a
 * compiled-in list until MX-6 amendment A-1, package SD-1), held in
 * Noctua_Base::m_HostElementTypes. Used for founder placement, the density
 * census and the laying-site catalogue of the manager. Throws if called
 * before the manager has set the parameters. */
bool IsHostElement(TTypesOfLandscapeElement element);
} // namespace Noctua::Reference

// ============================================================================
// Sex of the emerging adult
// (from NoctuaAdultSex, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {
/// Sex assigned at adult emergence (user decision X34). Male: leaves the model
/// (male behaviour is not modelled). Female: becomes a Noctua_Female.
enum class AdultSex { Male, Female };
/// Throws unless the female probability is finite in [0,1].
void ValidateFemaleProbability(double female_probability);
/// Assign once at surviving adult emergence; finite probability [0,1] and
/// caller-owned draw [0,1). Female iff draw < probability. No individual is lost.
AdultSex AssignAdultSex(double female_probability, double unit_draw);
}

// ============================================================================
// Day length read by the adult
// (from NoctuaAdultEnvironment, folded in charter refactor N2, X196)
// ============================================================================

class Landscape;

namespace Noctua {
/// ALMaSS daylight interval is whole minutes, not hours or a day fraction.
double AdultDaylengthHoursFromMinutes(int minutes);
/// Read current Landscape daylight without advancing the calendar. Rejects
/// absent/startup calendars; no temperature or astronomical fallback.
double ReadAdultDaylengthHours(Landscape& landscape);
}

// ============================================================================
// Lifetime egg budget and egg-batch plan of the female
// (from NoctuaAdultEggBudget, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {

/// Scaled beta distribution of a female's lifetime eggs (formal model p. 14,
/// Fig. 3). Returned by FormalLifetimeEggDistribution(); used by
/// Noctua_Female::DrawAllocation().
struct LifetimeEggDistribution {
	int minimum;  ///< Fewest lifetime eggs (NOCTUA_LIFETIME_EGGS_MIN, 75; formal model p. 14).
	int maximum;  ///< Most lifetime eggs (NOCTUA_LIFETIME_EGGS_MAX, 1680; formal model p. 14, Singh 1956 maximum).
	double alpha; ///< Beta shape a (NOCTUA_LIFETIME_EGGS_BETA, 15.55).
	double beta;  ///< Beta shape b (NOCTUA_LIFETIME_EGGS_BETA, 4.449).
};

/// Published formal-model values (2025, p. 14/Figure 3), not a new fit, as
/// held in the egg-budget keys (Noctua_Female statics; Cfg since MX-6 A-1).
/// This component does not generate beta samples or own an RNG.
LifetimeEggDistribution FormalLifetimeEggDistribution();
/// Build the table of batch-plan counts from the egg-budget keys. Called by
/// Noctua_Female::SetParameterValues() before any animal exists; throws if
/// the limits would overflow the 64-bit counts.
void RebuildEggBatchPlanCounts();
/// Scale a supplied beta variate in [0,1] to [75,1680], rounding to nearest
/// whole egg (half upwards). A uniform variate is NOT a beta variate.
int LifetimeEggsFromBetaFraction(double beta_fraction);

/// Valid total is [75,1680]. One batch below 225; otherwise feasible counts
/// from 3..5, requiring 75..850 eggs in every batch (formal model p. 14,
/// after Singh 1956 and Madge 1962; the default values of the egg-budget
/// keys). No count probabilities.
std::vector<int> FeasibleEggBatchCounts(int lifetime_eggs);

/// Number of ordered integer partitions with the requested feasible count.
/// Uniform rank selection is a discrete constrained broken-stick interpretation,
/// not independent uniform choices of each batch size. No rejection loop.
std::uint64_t EggBatchPlanCount(int lifetime_eggs, int batch_count);
/// Lexicographic rank in [0, EggBatchPlanCount). Exact conservation and bounds.
std::vector<int> EggBatchPlanFromRank(int lifetime_eggs, int batch_count, std::uint64_t rank);

/// One lifetime allocation and ordered batch ledger. No timing, mating, egg
/// creation, sex ratio, thinning or replenishment. The caller decides when a
/// batch is laid and coordinates offspring creation with committing the ledger.
/// Held inside AdultSchedule, one per female.
class AdultEggBudget {
public:
	/// Throws unless the batches are a feasible plan that sums to lifetime_eggs.
	AdultEggBudget(int lifetime_eggs, const std::vector<int>& batches);
	int LifetimeEggs() const { return m_LifetimeEggs; }
	int EggsRemaining() const { return m_LifetimeEggs - m_Committed; }
	const std::vector<int>& Batches() const { return m_Batches; }
	std::size_t NextBatchIndex() const { return m_Next; }
	int NextBatchEggs() const;
	bool Closed() const { return m_Closed; }
	/// Commit exactly the next whole batch, using its explicit zero-based index.
	/// Duplicate/out-of-order requests fail without mutation. Exhaustion closes
	/// the ledger permanently; no new allocation follows a zero remaining count.
	int CommitBatch(std::size_t batch_index);
	/// End reproduction, e.g. on death. Idempotent, retains unlaid eggs for audit.
	void Close() { m_Closed = true; }

private:
	const int m_LifetimeEggs;         ///< Lifetime egg budget (eggs, 75-1680).
	const std::vector<int> m_Batches; ///< Ordered batch sizes (eggs, 75-850 each).
	int m_Committed = 0;              ///< Eggs laid so far.
	std::size_t m_Next = 0;           ///< Index of the next batch to lay.
	bool m_Closed = false;            ///< No more laying (all laid, or the female died).
};

} // namespace Noctua

// ============================================================================
// Adult maturation, lifespan and daily survival
// (from NoctuaAdultTiming, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {

/// Explicit individual inputs, not fitted defaults or sampling distributions.
/// Built by the manager's CreateObjects() from Noctua_Female::DrawAllocation().
/// photoperiod_release_fall_hours: how far (h) the day must have shortened
/// from the year's longest day before laying is permitted. User decision
/// Q-NO-33c (L-123, NO-34) replaced the fixed critical day length of about
/// 15 h (formal model p. 12; X133) by this fall: 1.5 h from the summer
/// maximum equals a 15 h threshold at 50°N, the origin of Novák & Spitzer's
/// value, and scales with latitude (Deviation NOC-13).
/// reproductive_active_days: active nights she may live once mature (formal
/// model pp. 12-13: lifespan counted from the start of reproduction, in
/// active days). Noctua_Female counts a night as active when it has an hour
/// open to flight (X205; until X205 every calendar day counted).
struct AdultTimingParameters {
	double photoperiod_release_fall_hours; ///< Finite, in [0,24]. Stored once.
	int reproductive_active_days; ///< Positive; not a guarantee against other deaths.
};

/// Cause of an adult's death in AdultTiming. None: alive. Background: the
/// daily background-mortality draw. ActiveLifespan: her lifespan is used up.
enum class AdultTimingDeath { None, Background, ActiveLifespan };

/// The adult clock's state, changed only by AdultTiming::AdvanceDay().
struct AdultTimingState {
	int calendar_days_processed = 0;         ///< Days assessed so far, including a day ending in death.
	int reproductive_active_days_used = 0;   ///< Lifespan days used since maturity.
	bool photoperiod_permitted = false;      ///< Day length has fallen by her release fall (latches).
	bool mature = false;                     ///< Reproductively mature (latches).
	AdultTimingDeath death = AdultTimingDeath::None; ///< Cause of death, or None.
};

/// One day's inputs to AdultTiming::AdvanceDay(), built by AdultSchedule::AdvanceDay().
struct AdultTimingDay {
	int day_index; ///< Consecutive daily assessments, starting at zero.
	double day_length_fall_hours; ///< Finite, in [0,24]: fall of today's day length from the year's longest day (0 until it).
	bool maturation_complete; ///< Supplied policy result, not a rate inferred here.
	bool activity_allowed; ///< Supplied weather/activity policy, independent of maturity.
	double background_daily_probability; ///< Finite [0,1], assessed even if inactive.
	double mortality_draw; ///< Caller-owned uniform draw in [0,1).
};

/// What happened to the adult clock today; returned by AdultTiming::AdvanceDay().
struct AdultTimingOutcome {
	bool permission_granted_today = false;      ///< Photoperiod permission was reached today.
	bool matured_today = false;                 ///< She became mature today.
	bool reproductive_activity_allowed = false; ///< Mature and active today (used one lifespan day).
	AdultTimingDeath death = AdultTimingDeath::None; ///< Died today, and why.
};

/// Isolated timing/survival component, not a TAnimal or egg-laying implementation.
/// No RNG, biological defaults, temperature proxy, egg budget or resource policy.
class AdultTiming {
public:
	/// Validates the parameters (release fall in [0,24] h, positive lifespan); throws otherwise.
	explicit AdultTiming(const AdultTimingParameters& parameters);
	const AdultTimingParameters& Parameters() const { return m_Parameters; }
	const AdultTimingState& State() const { return m_State; }

	/// Lets the external maturation policy check permission for this day's light:
	/// true once the day length has fallen from the year's longest day by at
	/// least her release fall (Q-NO-33c). One-way permission includes equality;
	/// this query does not change state. Timing permission only, not a
	/// survival, maturity or activity decision.
	bool PhotoperiodPermits(double day_length_fall_hours) const;

	/// Validate all inputs before mutation. Repeated/skipped days are rejected;
	/// processing after death is a logic error. Invalid input leaves state unchanged.
	/// Order: calendar counter, background death, exhausted lifespan, permission,
	/// maturation, activity. Permission/maturity latch and never depend on egg count.
	/// A maturation result on a non-permitted day is ignored, not saved for later.
	/// An explicitly complete result may mature on the permission day; short days
	/// alone never mature an adult. The external policy must justify its own timing.
	/// The first mature, activity-allowed day consumes one unit, including the day
	/// maturity is reached. N units allow N days; death occurs on the NEXT daily
	/// assessment, even if inactive. Background mortality takes precedence then too.
	/// A final allowed day leaves a living state with an exhausted budget, so the
	/// caller can perform that day's activity before the next assessment removes it.
	AdultTimingOutcome AdvanceDay(const AdultTimingDay& day);

private:
	AdultTimingParameters m_Parameters; ///< Her release fall and active-night lifespan (fixed at creation).
	AdultTimingState m_State;           ///< Her clock: days processed, permission, maturity, lifespan used, death.
};

} // namespace Noctua

// ============================================================================
// Egg-laying schedule of the female
// (from NoctuaAdultSchedule, folded in charter refactor N2, X196)
// ============================================================================

namespace Noctua {

/// Built by the manager's CreateObjects() from Noctua_Female::m_MaturationDelayDays
/// and m_LayingWindowDays (X12; noctua_adult_schedule_proposal.md).
struct AdultScheduleParameters {
	int maturation_delay_days; ///< Positive elapsed calendar days after permission.
	int laying_window_days; ///< Positive inclusive nominal window, >= batch count.
};

/// Whole-day offsets, nearest integer with halves upwards. Count is 1 or 3..5.
/// Single batch has offset zero. No RNG or implicit trial parameter values.
std::vector<int> LayingBatchOffsets(int batch_count, int window_days);

/// One day's inputs to AdultSchedule::AdvanceDay(), built in Noctua_Female::st_Develop().
struct AdultScheduleDay {
	int day_index;                       ///< Consecutive days since emergence, from zero.
	double day_length_fall_hours;        ///< Fall of today's day length from the year's longest day (h, 0-24; 0 up to that day).
	bool activity_allowed;               ///< Tonight has an hour open to flight (X205): uses one lifespan night once mature.
	double background_daily_probability; ///< Adult background mortality per day (0-1).
	double mortality_draw;               ///< Her uniform draw for today, in [0,1).
};

/// An egg batch due to be laid today, identified for ResolveBatch().
struct ScheduledEggBatch {
	int day_index;           ///< The day it was requested.
	std::size_t batch_index; ///< Zero-based index in the batch plan.
	int eggs;                ///< Eggs in the batch.
};

/// Result of one schedule day: the clock's outcome and any batch due.
struct AdultScheduleOutcome {
	AdultTimingOutcome timing; ///< Timing, maturation and death today.
	bool batch_due = false; ///< May be true while inactive; not permission to lay.
	std::optional<ScheduledEggBatch> request; ///< The batch to lay today, if due and active.
};

/// Isolated composition of timing, calendar maturation, schedule and egg ledger.
/// Not an adult agent: no mating, resource/host checks or offspring creation.
/// Caller must resolve a request (success OR failure) before the next day.
/// A success is an assertion by the caller, not verification of egg creation.
class AdultSchedule {
public:
	AdultSchedule(const AdultTimingParameters& timing, const AdultScheduleParameters& schedule,
		int lifetime_eggs, const std::vector<int>& batches);
	/// Advance one calendar day: death first, then permission and maturity
	/// (maturation_delay_days after permission), then whether the next batch
	/// is due (first batch on the first mature day, later ones at the
	/// LayingBatchOffsets() from the first laying day). A death closes reproduction.
	AdultScheduleOutcome AdvanceDay(const AdultScheduleDay& day);
	/// Explicit identity prevents duplicate/stale/out-of-order confirmations.
	/// Failure retains eggs and schedule; either result uses this day's sole attempt.
	int ResolveBatch(int day_index, std::size_t batch_index, bool laid);
	/// Idempotent terminal stop of egg requests; retains unlaid eggs and does not
	/// kill/reset the independent adult clock. Cancels any unresolved request.
	void CloseReproduction();
	const AdultTimingState& TimingState() const { return m_Timing.State(); }
	const AdultEggBudget& EggBudget() const { return m_Eggs; }
	std::optional<int> FirstLayingDay() const { return m_FirstLayingDay; }

private:
	AdultTiming m_Timing;                       ///< Permission, maturity, lifespan and background death.
	AdultEggBudget m_Eggs;                      ///< Lifetime egg ledger.
	const AdultScheduleParameters m_Parameters; ///< Maturation delay and laying window.
	const std::vector<int> m_Offsets;           ///< Day offset of each batch from the first laying day.
	std::optional<int> m_PermissionDay;         ///< Day photoperiod permission was reached.
	std::optional<int> m_FirstLayingDay;        ///< Day the first batch was laid.
	std::optional<ScheduledEggBatch> m_Pending; ///< Today's unresolved laying request.
};

} // namespace Noctua

// ============================================================================
// Immature stages: Noctua_Base, egg, larva, pupa
// (from NoctuaAnimal, folded in charter refactor N2, X196)
// ============================================================================

class Noctua_Population_Manager;
class Noctua_Female;

namespace Noctua {
/** \brief The adult female's energy, nectar and movement values on the
 *  shared adult model (Pollinator_Adult; package M5, X253; user decisions
 *  D15d, D32a, D32b of X243 and of 21 October 2026).
 *
 * The formal model gives the flight cost (about 1.76 cal/min) and the
 * largest nightly meal (0.1 g, the 21% weight loss after long flights; Jones
 * 2014); the rest comes from moth allometry and noctuid starvation data
 * (literature search, X253). All values are fitting parameters (Cfg keys in
 * Noctua.cpp). */
struct AdultEnergy {
	double bodyMassMg = 0;           ///< Adult female mass (mg): 476, so that 0.1 g is the formal 21% (p. 11).
	double flightPowerW = 0;         ///< Flight power (W): 0.123, formal 1.76 cal/min (p. 11).
	double flightSpeedMPerS = 0;     ///< Flight speed (m/s): 4, noctuid airspeed 3-5 m/s (radar).
	double restingPowerWAt23C = 0;   ///< Resting power at 23 °C (W): 1.26 mW, moth allometry at 476 mg.
	double restingQ10 = 0;           ///< Q10 of the resting power: 2.8 (as Pieris; moths 2-4).
	double gutVolumeUl = 0;          ///< Nectar crop (µL): 86.3, the formal nightly maximum (p. 11).
	double shortTermPoolJ = 0;       ///< Short-term pool capacity (J): 594, the sugar of a full crop; opens empty.
	double fatReserveJ = 0;          ///< Fat at emergence and capacity (J): 1,000 (unfed females starve in about 6 nights).
	double feedingTimeFraction = 0;  ///< Share of tonight's open hours spent feeding: 0.25 (no source).
	double perceptionRadiusM = 0;    ///< Furthest flower patch she can choose (m): 500 since NO-39 (user Q-NO-38c; 100, D_min, until then; NOC-18).
	double restingReferenceC = 0;    ///< Reference temperature of restingPowerWAt23C (°C): 23 (Bartholomew & Casey 1978, 22-24 °C; NOCTUA_RESTING_POWER_REFERENCE_C, MX-6 A-1).
};

/** \brief Resting power (W) at a temperature: restingPowerWAt23C x
 *  Q10^((T - restingReferenceC) / 10), the reference 23 °C by default. */
double RestingPowerW(const AdultEnergy& energy, double temperatureC);

/** \brief Nectar in the flower patch where a female is: supplied by
 *  Noctua_Population_Manager::CurrentPatchNectar() from the shared
 *  flower-patch supply (M5, X253). */
struct PatchNectar {
	double sugarMg = 0;              ///< Nectar sugar the live cell map reaches (mg).
	double sugarDensityMgPerM2 = 0;  ///< That sugar per m2 of the patch (mg/m2): the F of Eq. 19.
};
} // namespace Noctua

/** \brief The data needed to create a Noctua animal (Osmia pattern:
 *  struct_Osmia). Assembled by the creator (the manager's Create* helpers,
 *  an animal changing stage, a female laying) and consumed by
 *  Noctua_Population_Manager::CreateObjects(). A female's individual
 *  allocation is drawn at creation (Noctua_Female::DrawAllocation). */
struct struct_Noctua {
	int x = 0;                                ///< Position (m).
	int y = 0;                                ///< Position (m).
	double progress = 0.0;                    ///< Egg batch or pupa: fraction of development completed (0-1).
	int count = 1;                            ///< Egg batch: eggs in it (N-14); larva: cohort members (N-18; 1 = an individual).
	Noctua::LarvalDevelopmentState larva{};   ///< Larva: instar and development progress.
	bool step_done = false;                   ///< Created already stepped: first acts tomorrow (laid eggs; since SD-1 also every successor of a change of stage).
};

/** \brief Behavioural states of the Noctua immature stages.
 *
 * Each stage's Step() is a switch over this state (Osmia pattern, charter
 * rule 3); each st_ method returns the next state. A day runs in one Step()
 * call (Develop or Dormant: mortality, development and any change of stage),
 * which keeps the order of random draws of the earlier code (D2, D3; plan
 * section 10, L3).
 *
 * Initial uses up the first scheduler pass after creation; Develop is a
 * feeding or developing day; Dormant is the arrested (overwintering) prepupa,
 * which waits for spring release; Die and Remove end the individual.
 * Normal order: Initial → Develop (egg batch, pupa, feeding larva) →
 * Dormant (larva entering the prepupa) → Remove (next stage created) or Die.
 * An animal created during a pass (laid eggs, or a successor created by a
 * change of stage) is created already stepped: its Initial pass and its
 * first day come on the next calendar day (stage-day rule, SD-1; see the
 * file description, "New animals on the day they are created").
 */
enum class NoctuaState {
	Initial, ///< Created; the first daily pass only initialises.
	Develop, ///< Daily mortality, then development.
	Dormant, ///< Arrested prepupa: mortality, then release when warm enough.
	Die,     ///< Died today.
	Remove   ///< Became the next stage today.
};

/** \brief Base of the Noctua egg, larva and pupa (charter: TAnimal → TAnimalToxicity →
 *  Noctua_Base → stage; TAnimalToxicity, the pesticide body burden, enters the line at X1, X236).
 *
 * Holds the typed pointer to the manager, which the animal calls directly
 * for the day's temperature, mortality decisions and creation of the next
 * stage (charter rule 5; handoff X168). */
class Noctua_Base : public TAnimalToxicity {
public:
	/// Create an immature at (x, y) (m); throws without a manager.
	Noctua_Base(int x, int y, Landscape* landscape, Noctua_Population_Manager* manager);
	/// The current NoctuaState as an integer (for the ALMaSS state counts).
	int WhatState() override;
	/// Copy the parameters shared by the immature stages from Cfg (called by the manager).
	static void SetParameterValues();

	/** \brief Start of the day, before any animal steps (scheduler BeginStep
	 *  pass: eggs, then larvae, then pupae, in list order). First the
	 *  winter-onset kill (formal model p. 21), then today's farm operations
	 *  at this cell, each passed to OnFarmEvent() until one is a qualifying
	 *  cultivation (D12, X187; refactor N4, X198). */
	void BeginStep() override;
	/** \brief React to one farm operation at this cell today. A soil
	 *  cultivation (ClassifyCultivationTreatment) kills the animal with
	 *  probability m_CultivationMortality (formal model p. 21; X17).
	 *  \return True on a qualifying cultivation: one draw per animal and day,
	 *  so later records are not examined. */
	bool OnFarmEvent(FarmToDo event) override;
	/// Mark the animal as assessed for soil moisture today (called by the
	/// manager and the runtime contracts).
	void MarkMoistureAssessedToday();
	/** \brief Hand this successor the share of its day of creation that it
	 *  spent in its new stage (stage-day rule, SD-1): its first developing
	 *  day then counts as 1 + share days. Called by the manager's HatchLarvae()
	 *  and Pupate(). \param share Share of a day, 0-1; throws
	 *  std::invalid_argument outside that range. */
	void SetCarriedDayFraction(double share);

	// --- Parameters shared by the immature stages (static; set from Cfg by
	// SetParameterValues(); read by the animals, and m_Moisture also by the
	// manager's Pupate(); refactor N4, X198) ---
	/// Soil-moisture survival of eggs, larvae, prepupae and pupae (X26; eggs
	/// X170); empty if NOCTUA_MOISTURE_MORTALITY is off (on by default since
	/// NO-32). No published values for the wet edges and hazards: the code
	/// defaults were decided as calibrated (NOC-11, NO-95; [Unsupported by
	/// literature]); the dry edge is from Singh (1956).
	static std::optional<Noctua::ImmatureMoistureParameters> m_Moisture;
	/// Soil suction scale k (dimensionless; NOCTUA_SOIL_SUCTION_SCALE): the
	/// suction the moisture response sees is k x the landscape's soil suction,
	/// so that the landscape measure can be matched to Singh's (1956) lab
	/// suctions, on which the edges are read (user, L-123, NO-34). 1 = read
	/// 1:1. [Unsupported by literature]
	static double m_SoilSuctionScale;
	/// Daily probability that an egg, larva or pupa on a cell cultivated today
	/// dies (formal model p. 21: initially 100%; X17: 0.99, user-selected so
	/// that some survival remains possible, not fitted; kept as implemented,
	/// NOC-10, user Q-DOC-1). [Unsupported by literature]
	static double m_CultivationMortality;
	/** \brief Between-individual standard deviation of the development rate
	 *  of the soil stages, as a fraction of the mean rate
	 *  (NOCTUA_DEVELOPMENT_RATE_SD; NO-45, Deviation NOC-36).
	 *
	 * Each larva from instar 7 on (for the rest of instar 7 and the prepupa)
	 * and each pupa draws its own rate multiplier once, from a normal
	 * distribution with mean 1 and this SD, held within 3 SD of the mean;
	 * its daily development increment is the population curve's increment
	 * times the multiplier. 0 is the formal model's
	 * deterministic development: every animal develops at the curve's rate
	 * and no random number is drawn. Source of a value: the limits of
	 * Madge (1962, Table VI) at 10-25 °C, read as SD = range / expected
	 * range of a normal sample of the survivors (NO-45): larva including
	 * prepupa 0.05-0.07, pupa 0.03-0.07 of the mean duration. Code
	 * default 0.05 (NO-52 screen; user decision Q-NO-52a, adopted in
	 * NO-53; fitting value). */
	static double m_DevelopmentRateSd;
	/// Onset of winter (day in year, 0 = 1 January): every egg dies on this
	/// day (NOCTUA_WINTER_ONSET_DAY, 334 = 1 December; formal model p. 21;
	/// NOC-01).
	static int m_WinterOnsetDay;
	/// Qualifying soil cultivations, by FarmToDo code (true = kills with
	/// m_CultivationMortality; NOCTUA_CULTIVATION_OPERATIONS, 16 operations;
	/// formal model p. 21, user decision X17; NOC-10).
	static std::vector<bool> m_CultivationOperations;
	/// Larval host habitat, by landscape element type (true = host;
	/// NOCTUA_HOST_ELEMENT_TYPES, 27 types; X132, no published mapping;
	/// NOC-22). Read by Noctua::Reference::IsHostElement().
	static std::vector<bool> m_HostElementTypes;
	/// Furthest distance (m) a water cell searches for a land soil-moisture
	/// value (NOCTUA_WATER_CELL_SEARCH_RADIUS_M, 50; user decision N-7).
	static int m_WaterCellSearchRadiusM;

protected:
	/** \brief Draw this animal's development-rate multiplier from the
	 *  ALMaSS random stream (NO-45, Deviation NOC-36): normal with mean 1
	 *  and SD m_DevelopmentRateSd, held within 3 SD of the mean (and above
	 *  0.05, so that development never stops).
	 *  \return The multiplier; exactly 1, with no draw, when the SD is 0. */
	static double DrawDevelopmentRateMultiplier();
	/// This animal's stage for the winter-onset rule (WinterOnsetMortalityOccurs).
	virtual Noctua::WinterImmatureStage WinterStage() const = 0;
	/** \brief Today's soil-moisture survival factor at this cell (X26; the
	 *  formal model's mechanism, pp. 21-22, in the X23 suction form of
	 *  MoistureDailySurvivalFactor rather than Eq. 9; NOC-11). Each animal is assessed at most once a day: 1 if it has
	 *  already been assessed today. Throws if the landscape cannot supply the
	 *  soil water potential here. */
	double MoistureSurvival(const Noctua::MoistureSurvivalParameters& parameters);
	/// True if the animal is alive and has not yet completed today's step.
	bool CanProcessDay() const;
	/// The animal dies today. \return NoctuaState::Die.
	NoctuaState st_Dying();
	/// The animal became the next stage today and leaves its list. \return NoctuaState::Remove.
	NoctuaState st_Removing();
	/** \brief Pass the body burden to the next stage of the same individual
	 *  (user decisions X240, f, and X241): egg to larva, larva to pupa.
	 *  The successor tests the carried burden once against its own threshold
	 *  (every stage change since D26, X258).
	 *  \param successor The new stage; nullptr if none was created.
	 *  Engine off: nothing. */
	void PassPesticideTo(Noctua_Base* successor);
	/// The same at emergence: the pupa's burden passes to the female (X240,
	/// f); nullptr for a male, which leaves the model.
	void PassPesticideTo(Noctua_Female* female);
	/** \brief The carried share of a day, taken once: 1 + the share is the
	 *  weight of this animal's first developing day, after which it is 0
	 *  (stage-day rule, SD-1). \return The share (0-1), then 0. */
	double TakeCarriedDayFraction();
	/// Its pesticide exposure, daily breakdown, death test and passage to the
	/// next stage (X3, X3b, X3c; engine on only): eggs and surface larvae are
	/// exposed; instar 7, prepupae and pupae in the soil only carry a burden.
	Pollinator::ImmaturePesticideResponse m_PesticideResponse;
	NoctuaState m_NoctuaState = NoctuaState::Initial; ///< Current behavioural state (Step() switch).
	Noctua_Population_Manager* m_OurPopulationManager = nullptr; ///< Not owned; outlives the animal.
	int m_MoistureAssessedDay = -1; ///< Manager day count of the last moisture assessment.
	/// Share of its day of creation (0-1) that this successor spent in its
	/// new stage after the old stage completed: added once, as 1 + share,
	/// to the weight of its first developing day (stage-day rule, SD-1).
	/// 0 for founders, laid eggs and every animal after its first day.
	double m_CarriedDayFraction = 0.0;
};

/** \brief Noctua pronuba egg batch: the eggs one female laid together in one
 *  place, held as one object with a count (user decision N-14, 26 October
 *  2026; deviation NOC-31).
 *
 * The female lays each batch as one clutch at one cell (formal model p. 14),
 * so its eggs share a place, a laying day, a temperature history, a soil
 * moisture and any pesticide dose. They therefore develop together: the
 * batch holds one development progress and hatches as a whole. Each egg
 * still dies on its own: each day's mortality removes a binomial number of
 * eggs from the count (Noctua::BinomialDraw(), one uniform draw from the
 * ALMaSS random stream per cause and day), with the same daily
 * probabilities that each egg had as an individual. Causes that the formal
 * model applies to every egg alike (the onset of winter, a night below MinT)
 * kill the whole batch. At hatch every surviving egg becomes an individual
 * first-instar larva. The batch is created with `new` and removed by the
 * normal Population_Manager machinery when its count reaches zero or it
 * hatches (no pooling or recycling; charter rule 2).
 *
 * Why: at the biological Eq. 3 density (alpha 1e-4, N-14) a 2 x 2 km window
 * peaks at 5-11 M live objects, mostly eggs (~1,200 per female), so a
 * 10 x 10 km landscape would need 100-230 GB. Batches cut the egg objects
 * by the clutch size (75-850 eggs per batch). A usual ALMaSS optimisation
 * (user, N-14). */
class Noctua_EggBatch : public Noctua_Base {
public:
	/// Create a batch of `eggs` eggs (>= 1) at (x, y) with development
	/// progress 0-1 (laid batches start at 0).
	Noctua_EggBatch(int x, int y, Landscape* landscape, Noctua_Population_Manager* manager,
		double progress = 0.0, int eggs = 1);
	/// The batch's day: a switch over NoctuaState (Initial, then Develop).
	void Step() override;
	double DevelopmentProgress() const { return m_Progress; }
	/// Live eggs in the batch (>= 1 while the batch is alive).
	int EggCount() const { return m_EggCount; }
	/** \brief A soil cultivation at this cell today (NOC-10) kills each egg
	 *  with probability m_CultivationMortality: a binomial number of the
	 *  batch's eggs (one draw); the batch dies if none is left.
	 *  \return True on a qualifying cultivation (later records are not examined). */
	bool OnFarmEvent(FarmToDo event) override;
	/// Copy the egg's Cfg parameters into its static members (called by the manager).
	static void SetParameterValues();
	/// Egg background daily mortality, besides the Eq. 8 thermal survival
	/// (X21). No published source: the run supplies it (NOCTUA_EGG_BACKGROUND_MORTALITY).
	static Noctua::EggMortalityParameters m_EggMortality;
	/// Egg development LRF curve (NOCTUA_EGG_DEVELOPMENT_LRF; formal model
	/// Eq. 1, Table 2). Read by Noctua::EggDevelopmentIncrement().
	static ThermalPerformanceParameters m_DevelopmentCurve;
	/// No egg development below this daily mean (°C; NOCTUA_EGG_DEVELOPMENT_CUTOFF_C, 6; formal model pp. 7-8).
	static double m_DevelopmentCutoffC;
	/// Eq. 8 egg thermal survival tuple (NOCTUA_EGG_THERMAL_SURVIVAL; X205 refit, NOC-24).
	static Noctua::ThermalSurvivalParameters m_ThermalSurvival;
	/** \brief Egg pesticide exposure (overspray) and response (Osmia egg
	 *  rule; package X3c, user decision X241):
	 *  NOCTUA_EGG_THRESHOLD_BASED_PESTICIDE_RESPONSE, NOCTUA_PPP_EGG_PROB,
	 *  NOCTUA_PPP_EGG_THRESHOLD (ng per egg),
	 *  NOCTUA_PPP_EGG_OVERSPRAY_BODY_SURFACE (m2), the species' absorption
	 *  NOCTUA_PPP_ABSORPTION_RATE_Overspray and daily breakdown
	 *  NOCTUA_PPP_DECAY_RATE. Osmia copies, flagged [Unsupported by
	 *  literature] (X236). */
	static Pollinator::ImmaturePesticideParameters m_EggPesticide;

private:
	/** \brief Pesticide first, then daily mortality; the surviving eggs
	 *  develop and may hatch. Eggs are not in diapause: a night below MinT
	 *  kills them, so the whole batch (formal model p. 21; user decision
	 *  X170: eggs only). \return Develop, Remove (hatched) or Die (no egg left). */
	NoctuaState st_Develop();
	/** \brief Pesticide, the first cause of the batch's day (package X3c).
	 *
	 * Eggs on plants are not in the soil, so they are oversprayed: formal
	 * model p. 18, overspray of "any moth life stage present ... not in the
	 * soil" (user decision X241). The batch holds the burden of one egg
	 * (every egg of the batch receives the same dose). At the start of the
	 * day the burden breaks down (NOCTUA_PPP_DECAY_RATE; X240, e); if the
	 * batch's element is sprayed today, today's application x
	 * NOCTUA_PPP_EGG_OVERSPRAY_BODY_SURFACE x the overspray absorption joins
	 * the burden. Then the Osmia egg rule decides for each egg: if the
	 * burden is a new exposure above NOCTUA_PPP_EGG_THRESHOLD, each egg dies
	 * with probability NOCTUA_PPP_EGG_PROB, a binomial number of the batch;
	 * the deaths are counted (egg_pesticide_deaths). Eggs take no contact or
	 * oral route (they do not feed). Engine off: 0 at once, no read and no draw.
	 * \return The number of eggs that die of pesticide today. */
	int PesticideDeaths();
	/** \brief Daily mortality of the batch's eggs: each egg dies with the
	 *  egg's daily probability, background plus Eq. 8 thermal survival (X21),
	 *  combined with soil-moisture survival when enabled (eggs take the
	 *  larval response, X170); a binomial number of the batch, one draw.
	 *  \return The number of eggs that die today. */
	int DeathsToday();
	/// Remove `deaths` eggs from the batch (0 <= deaths <= EggCount()).
	/// \return True if eggs are left.
	bool RemoveEggs(int deaths);
	Noctua::WinterImmatureStage WinterStage() const override { return Noctua::WinterImmatureStage::Egg; }
	/// MinT: a daily minimum below this kills eggs (°C; formal model p. 21: -10 °C).
	static double m_KillTemperature;
	/// Every egg hatches: one first-instar larva per egg here, each carrying
	/// the batch's per-egg pesticide burden; the batch leaves the egg list.
	/// The larvae are created as one cohort object of m_EggCount members
	/// (N-18), or as individuals when NOCTUA_LARVAL_COHORT_SPLIT_INSTAR is 1.
	/// They start at development 0 and first act tomorrow, with the batch's
	/// surplus share of today carried over (m_SurplusDayFraction; stage-day
	/// rule SD-1, see the file description). No draw.
	/// \return NoctuaState::Remove.
	NoctuaState st_Hatch();
	double m_Progress = 0.0; ///< Fraction of egg development completed (0-1), shared by the batch's eggs.
	/// Share of today (0-1) not needed to complete the egg stage, set on the
	/// day the batch completes and handed to the larvae (stage-day rule, SD-1).
	double m_SurplusDayFraction = 0.0;
	int m_EggCount = 1;      ///< Live eggs in the batch (eggs; 75-850 when laid, formal model p. 14).
};

/** \brief Noctua pronuba larva: seven feeding instars, then the arrested
 *  prepupa, which overwinters and pupates after release (X50).
 *
 * Larval cohorts (user decision N-18, 27 October 2026; deviation NOC-32):
 * the larvae hatched from one egg batch stay one object with a count until
 * they reach instar m_CohortSplitInstar (7 by default), when every member
 * becomes an individual larva. Until then the members share everything the
 * model gives a surface larva: the cell where the batch was laid (larvae do
 * not move in the model), the day's temperature, soil moisture, density,
 * farm operations and pesticide dose, and so the same development. Each
 * daily cause kills a binomial number of the members at the individual
 * probability (Noctua::BinomialDraw, ALMaSS stream), and Eq. 3 density
 * counts all members (the start-of-day census adds the cohort's count).
 * Each member keeps its own host identity (a block of identities per
 * cohort), so an interacting population (the parasitoid) sees and attacks
 * members one by one: an attacked member leaves the cohort as an individual
 * larva first (Noctua_Population_Manager::IndividualiseHost). An individual
 * larva is a larva with a count of 1. Created with `new` and removed by the
 * normal Population_Manager machinery (no pooling, charter rule 2). */
class Noctua_Larva : public Noctua_Base {
public:
	/// Create a larva, or a cohort of `count` larvae (>= 1), at (x, y) in the
	/// given instar and progress (first instar by default).
	Noctua_Larva(int x, int y, Landscape* landscape, Noctua_Population_Manager* manager,
		Noctua::LarvalDevelopmentState development = {}, int count = 1);
	/// The larva's day: a switch over NoctuaState (Initial, then Develop for
	/// a feeding instar or Dormant for the prepupa).
	void Step() override;
	Noctua::LarvalStage Stage() const { return m_Development.stage; }
	double DevelopmentProgress() const { return m_Development.progress; }
	/// Copy the larva's Cfg parameters into its static members (called by the manager).
	static void SetParameterValues();

	// --- Parameters (static; set from Cfg by SetParameterValues(); read by
	// the larva, the development functions and the manager's founders) ---
	/// Eq. 3: m0, alpha and beta of the density-dependent daily mortality
	/// (density: larvae per 100 m² of their polygon; X15-X16, N-1; formal
	/// model p. 17). beta 1.5 is the project's fit to Ohira (1978) Table 2
	/// (N-3, NO-5; Ohira gives no exponent); m0 and alpha calibrated
	/// (NO-95 record). The density term acts on instars 1-6 only
	/// (NO-58); instar 7 and the prepupa take their own m0
	/// (m_SoilStageBaselineMortality) in place of this m0. Its `form`
	/// (NOCTUA_LARVAL_DENSITY_FORM, NO-72) says how m0 + alpha d^beta
	/// becomes a daily probability; the within-day form by default since
	/// NO-76 (user decision Q-NO-72b).
	static Noctua::DensityMortalityParameters m_LarvalMortality;
	/// m0 of Eq. 3 for the soil stages, instar 7 and the prepupa: daily
	/// probability of background death in the soil (0-1). Default 0.00015
	/// since NO-85 (user decision Q-NO-80b; NO-80 refit; 0.0003 from NO-64,
	/// Q-NO-63a), against 0.001 for the surface instars; a fitting value,
	/// chosen to bring survival from instar 7 to the adult into 0.6-0.7
	/// (pattern N8, run years 5-10). [Unsupported by
	/// literature] See cfg NOCTUA_SOIL_STAGE_BASELINE_MORTALITY.
	static double m_SoilStageBaselineMortality;
	/** \brief Size-asymmetric Eq. 3 crowding (NO-83; default since NO-85).
	 *
	 * NOCTUA_LARVAL_CROWDING_SIZE_ASYMMETRIC; default true since NO-85 (user
	 * Q-NO-84a, 30 November 2026). When false (the rule until NO-85), d
	 * counts every larva and prepupa in the polygon. When true, the d of a surface larva (instars 1-6) counts only the surface
	 * larvae of its polygon whose development progress is at least its own
	 * (Noctua_Population_Manager::SurfaceLarvalDensityAtLeastAsDevelopedPer100SquareMetresAt):
	 * younger, smaller larvae do not crowd older ones. Biology: in other
	 * noctuids the larger larvae harm the smaller ones, not the reverse
	 * (noctua_no82_crowding_sources.md); it removes the over-compensation
	 * that four weeks of hatching in one polygon gives under the whole-census
	 * rule (NO-82). Screened in NO-83 and NO-84 and adopted with alpha
	 * 1.28e-3 (user Q-NO-84a). [Unsupported by literature for N. pronuba]
	 * Deviation NOC-45. */
	static bool m_CrowdingSizeAsymmetric;
	/// Soil-stage wet edge (MPa of soil suction; NOCTUA_SOIL_STAGE_WET_EDGE_MPA):
	/// 0 = off (the soil stages read wetness against the larval wet edge, as
	/// before NO-70). Above 0, instar 7 and the prepupa read soil wetness
	/// against this edge with the prepupal hazards, independently of the
	/// surface instars' wet response. Key of NO-70 (user Q-NO-69b); default
	/// 0.001 MPa since NO-85 (user Q-NO-84a), which keeps the soil stages at
	/// the X27 response while the surface instars take the 0.01 MPa wet
	/// limit. [Unsupported by literature] Deviation NOC-11.
	static double m_SoilStageWetEdgeMpa;
	/** \brief Highest surface instar that takes wet-soil deaths
	 *  (NOCTUA_MOISTURE_WET_MAX_INSTAR; instar number 0-6, default 6).
	 *
	 * Surface instars 1 to this number take the full developing-larva
	 * moisture record; surface instars above it take the same edges and dry
	 * hazard with a wet hazard of 0. Biology: the wet-soil deaths of
	 * cutworms are documented for young larvae only (Esbjerg et al. 1986;
	 * Bowden et al. 1983, rain kills larvae hatched within ~20 days). Default
	 * 6 keeps the rule before NO-91; 3 is the screened candidate (NO-89,
	 * NO-90, NO-91) [Unsupported by literature for N. pronuba]. Eggs and the
	 * soil stages are not affected. Deviation NOC-11. */
	static int m_MoistureWetMaxInstar;
	/** \brief The soil-moisture response of a larva at this stage.
	 *
	 * Surface instars 1-6 take the developing-larva record
	 * (NOCTUA_MOISTURE_LARVAE); a surface instar above
	 * NOCTUA_MOISTURE_WET_MAX_INSTAR (default 6) takes it with a wet hazard
	 * of 0 (NO-91). With the soil-stage wet edge off, instar 7
	 * takes the same record and the prepupa the larval edges with its own
	 * hazards (X26). With it on (NO-70), instar 7 and the prepupa both take
	 * {soil-stage wet edge, larval dry edge, prepupal wet hazard, prepupal
	 * dry hazard}.
	 * \pre Moisture mortality is on (Noctua_Base::m_Moisture holds a value).
	 * \param stage The larval stage.
	 * \return The edges and hazards the stage's daily moisture survival reads. */
	static Noctua::MoistureSurvivalParameters MoistureResponse(Noctua::LarvalStage stage);
	/// Cold-period rule (X45/X46): empty if NOCTUA_LARVAL_COLD_UPPER_C is off
	/// (below -100 °C). No published source: 10 °C and 0.001 a day decided as
	/// calibrated (NOC-05, NO-95). [Unsupported by literature]
	static std::optional<Noctua::LarvalColdMortalityParameters> m_LarvalCold;
	/// Fraction of total larval development spent feeding: the seven instar
	/// boundaries are at this fraction x i/7, the prepupa takes the rest.
	/// 0.8 (decided, NOC-06, NO-95), anchored to Singh's phase durations (not a rate refit;
	/// X50). The formal model puts the boundaries at each 1/7 of the total (p. 7).
	static double m_FeedingDevelopmentFraction;
	/// Larval (feeding and prepupal) development LRF curve
	/// (NOCTUA_LARVAL_DEVELOPMENT_LRF; refit to Madge 1962, N-9; NOC-30).
	/// Read by Noctua::LarvalDevelopmentIncrement().
	static ThermalPerformanceParameters m_DevelopmentCurve;
	/// No larval development below this daily mean (°C; NOCTUA_LARVAL_DEVELOPMENT_CUTOFF_C, 6; formal model pp. 7-8).
	static double m_DevelopmentCutoffC;
	/// Eq. 8 larval thermal survival tuple (NOCTUA_LARVAL_THERMAL_SURVIVAL; sign-corrected, NOC-04).
	static Noctua::ThermalSurvivalParameters m_ThermalSurvival;
	/// The prepupa develops only above this daily mean temperature (°C).
	/// 8 °C, the lowest threshold consistent with Singh (1956, Table XXIV: dormant at 5 and 8 °C); 6 °C screened and not adopted (NO-47; Deviation NOC-06).
	static double m_PrepupalThresholdC;
	/// Day length (h) that ends the prepupal diapause: a prepupa develops only
	/// from the first day (from the day after its entry on) with at least this day length
	/// (NOCTUA_PREPUPAL_RELEASE_DAYLENGTH_H; NO-50, Deviation NOC-39). 0 = off;
	/// default 14 h (NO-52 screen; user decision Q-NO-52a, adopted in NO-53).
	/// [Unsupported by literature] fitting value; cue by analogy with the corn
	/// borer (McLeod & Beck 1963); timing from Madge (1962): pupation mid-May.
	static double m_PrepupalReleaseDayLengthH;
	/// Between-individual SD (h) of the release day length
	/// (NOCTUA_PREPUPAL_RELEASE_SD_H; NO-67, Deviation NOC-39). Default 1.0 h
	/// (user decision Q-NO-67a, NO-68); 0 = off (one release day per site, no
	/// draw). Each prepupa draws its own value
	/// m_PrepupalReleaseDayLengthH + N(0, SD), held within 2 SD and at most the
	/// site's longest day, once on its first dormant day.
	/// [Unsupported by literature] fitting value; noctuid photoperiodic
	/// responses switch over about 1 h (Furunishi et al. 1982).
	static double m_PrepupalReleaseSdH;
	/** \brief Larval pesticide exposure (contact, overspray) and response
	 *  (Osmia egg rule; packages X3, X3b):
	 *  NOCTUA_LARVA_THRESHOLD_BASED_PESTICIDE_RESPONSE, NOCTUA_PPP_LARVA_PROB,
	 *  NOCTUA_PPP_LARVA_THRESHOLD, NOCTUA_PPP_LARVA_CONTACT_BODY_SURFACE,
	 *  NOCTUA_PPP_LARVA_OVERSPRAY_BODY_SURFACE (X240, h), the species'
	 *  absorptions NOCTUA_PPP_ABSORPTION_RATE_Contact and _Overspray and the
	 *  daily breakdown NOCTUA_PPP_DECAY_RATE (X240, e). Osmia copies, flagged
	 *  [Unsupported by literature] (X236). */
	static Pollinator::ImmaturePesticideParameters m_LarvalPesticide;
	/// Leaf a feeding larva eats a night (m2 of its cell's vegetation;
	/// NOCTUA_PPP_LARVAL_LEAF_INTAKE, default 0 = route inactive).
	/// [Unsupported by literature] dose determination deferred (user, X240).
	static double m_LarvalLeafIntakeM2;
	/** \brief The leaf a larva eats on a night it feeds, for its oral
	 *  pesticide intake (m2 of its cell's vegetation per day; package X3b).
	 *
	 * The one place where the larval leaf dose is set. User decision X240:
	 * "defer how we determine the dose since this is not a single number"; until
	 * then the run's NOCTUA_PPP_LARVAL_LEAF_INTAKE, default 0 (route inactive).
	 * [Unsupported by literature] */
	static double LarvalLeafIntakeM2();
	/// Instar at which a cohort splits into individual larvae (1-7; 1: no
	/// cohorts, every hatchling an individual). See cfg NOCTUA_LARVAL_COHORT_SPLIT_INSTAR.
	static int m_CohortSplitInstar;
	/// Upper bound of the year's parasitism probability at pupation
	/// (fraction; each year's value is drawn uniform in [0, this] by the
	/// manager). 0.15 (user decision Q-NO-32b, L-114; NW European cutworm
	/// rates 0.3-11 %, 15 % in S Spain; noctua_log.md NO-32 section 2).
	/// [Unsupported by literature] for N. pronuba.
	static double m_PupationParasitismMaximum;
	/// Identity of this larva in the host register, unique for the run, through
	/// which an optional interacting population reaches it (X171). For a
	/// cohort, the first identity of its block (members: HostId() + i).
	std::uint64_t HostId() const { return m_HostId; }
	/** \brief Set by the manager's CreateObjects() when the larva is
	 *  registered: the first of `block` consecutive identities, one per
	 *  member (block = the count at creation). */
	void SetHostIds(std::uint64_t first, int block);
	/// Live larvae this object stands for (1 for an individual larva).
	int Count() const { return m_Count; }
	/// True for a cohort (an object holding a block of member identities).
	bool IsCohort() const { return !m_Members.empty(); }
	/// True if `id` is a live member of this larva (its own identity, for an individual).
	bool HasMember(std::uint64_t id) const;
	/// The identities of the live members, in increasing order.
	std::vector<std::uint64_t> MemberIds() const;
	/** \brief Take member `id` out of the cohort (it becomes an individual
	 *  larva elsewhere, or is killed from outside). \return True if members remain. */
	bool RemoveMember(std::uint64_t id);
	/** \brief Soil cultivation at this cell today (NOC-10): an individual
	 *  as Noctua_Base; a cohort loses a binomial number of members at
	 *  m_CultivationMortality (NOC-32). \return True on a qualifying cultivation. */
	bool OnFarmEvent(FarmToDo event) override;
	/// Copy this larva's day state, pesticide burden and response to a new
	/// individual split from it (same stage, same day; NOC-32).
	void CopyStateTo(Noctua_Larva& individual) const;
	/** \brief Called by the manager's DoFirst() the day after a split request:
	 *  one new individual larva per live member, each keeping the member's
	 *  identity, the day's state and the pesticide burden; the cohort object
	 *  then leaves the list (NOC-32). */
	void SplitIntoIndividuals();
	/** \brief Arrest this larva's pupation from outside (X171): it lives and
	 *  develops on but never pupates. Set through the manager's host
	 *  interface by an interacting population (neutral surface, D11). */
	void ArrestPupation() { m_PupationArrested = true; }
	bool PupationArrested() const { return m_PupationArrested; }
	/// This prepupa's own release day length (h; NO-67, NOC-39); 0 until its
	/// first dormant day.
	double OwnReleaseDayLengthHours() const { return m_OwnReleaseDayLengthH; }
	/// A larva leaves the host register when it dies or pupates (X171).
	void KillThis() override;

private:
	std::uint64_t m_HostId = 0;       ///< Host identity (0: not registered); a cohort's first.
	bool m_PupationArrested = false;  ///< Pupation arrested from outside; does not pupate.
	/// The prepupal diapause has ended: the day length has reached
	/// m_PrepupalReleaseDayLengthH on a day since this larva became a prepupa
	/// (always true at once when the rule is off; NO-50, NOC-39).
	bool m_PrepupalReleased = false;
	/// This prepupa's own release day length (h; NO-67, NOC-39): the site
	/// value, or its individual draw when NOCTUA_PREPUPAL_RELEASE_SD_H > 0.
	/// Set on the first dormant day (m_PrepupalReleaseDrawn).
	double m_OwnReleaseDayLengthH = 0.0;
	bool m_PrepupalReleaseDrawn = false; ///< m_OwnReleaseDayLengthH has been set.
	/// Output only (pattern N8, NO-42): this larva (or cohort) entered the
	/// 7th instar in this run; founders, created as prepupae, did not.
	bool m_EnteredSeventhInstar = false;
	/// This larva's own development-rate multiplier for instar 7 and the
	/// prepupa (NO-45, NOC-36); drawn on its first day as an individual in
	/// instar 7 or the prepupa (m_DevelopmentRateDrawn), 1 until then.
	double m_DevelopmentRateMultiplier = 1.0;
	bool m_DevelopmentRateDrawn = false; ///< m_DevelopmentRateMultiplier has been drawn.
	/** \brief Today's development-rate multiplier of this larva (NOC-36):
	 *  1 for a feeding larva before instar 7 and for a cohort (whose
	 *  members are alike, NOC-32); an individual in instar 7 or the
	 *  prepupa draws its own multiplier on its first such day and keeps it. */
	double DevelopmentRateMultiplier();
	int m_Count = 1;                  ///< Live larvae this object stands for (cohort members, or 1).
	/// Cohort only: which members of the identity block are alive (index =
	/// identity - m_HostId); empty for an individual larva.
	std::vector<bool> m_Members;
	/** \brief Remove `deaths` members (0 to Count()), the highest live
	 *  identities first (members are alike). \return True if larvae remain. */
	bool RemoveDeaths(int deaths);
	/// Deaths among this object's larvae at a daily probability: one draw;
	/// an individual uses Noctua::MortalityOccurs, a cohort Noctua::BinomialDraw.
	int Deaths(double probability);
	/** \brief Instars 1-6 feed at the soil surface at night; when the
	 *  vegetation of their cell is harvested, mown or cut they may die (formal
	 *  model p. 21; user decision X170: a chance, not certain death). Instar 7
	 *  and the prepupa are in the soil and are not affected.
	 *  \return The number of larvae that die today (0 or 1 for an individual). */
	int VegetationRemovalDeaths();
	/** \brief Larval daily mortality: Eq. 3 background and density (start-of-day
	 *  census) with the thermal factor, or the cold-period rule (X45/X46);
	 *  combined with soil-moisture survival when enabled (the prepupa has its
	 *  own strengths at the larval edges, X26). The crowding term of Eq. 3
	 *  (disease, cannibalism) acts only on the surface instars 1-6; instar 7
	 *  and the prepupa, alone in the soil, take m0 only (user decision
	 *  Q-NO-46c; NO-58; NOC-25). \return The number of larvae that die today. */
	int DeathsToday();
	/** \brief A cohort that has reached m_CohortSplitInstar asks the manager
	 *  to split it into individual larvae at the start of the next day
	 *  (SplitIntoIndividuals()). \return Develop, or Dormant for a prepupa. */
	NoctuaState st_SplitCohort();
	/** \brief Pesticide, the first cause of the larva's day (packages X3,
	 *  X3b). At the start of the day the body burden breaks down by the
	 *  species' daily factor (user decision X240, e). Instars 1-6 live at the
	 *  surface: they are oversprayed when their element is sprayed today
	 *  (p. 19, Eq. 6: larvae "not in the soil"; user decision X240, h: assumed
	 *  active when spraying occurs). They feed at night when the temperature
	 *  is above a thermal minimum (p. 10), the larval developmental minimum,
	 *  6 °C daily mean (user decision X240, d): on such a day a larva takes
	 *  the plant-surface residue of its cell by contact (p. 18, Eq. 5) and
	 *  the leaf residue it eats (P_I of Eq. 4; user decision X240, g; amount
	 *  LarvalLeafIntakeM2(), deferred). Instar 7 and the prepupa are in the
	 *  soil and take no route; their burden only breaks down. Then the Osmia
	 *  egg rule decides, for a cohort each member (a binomial number at
	 *  NOCTUA_PPP_LARVA_PROB once the burden is a new exposure above the
	 *  threshold, as egg batches); deaths are counted for the phenology
	 *  output. Engine off: 0 at once, no read and no draw.
	 *  \return The number of larvae that die of pesticide today. */
	int PesticideDeaths();
	Noctua::WinterImmatureStage WinterStage() const override { return Noctua::WinterStageForLarva(Stage()); }
	/// Probability that a surface larva dies when its vegetation is removed.
	/// The formal model's first assumption is that they die (p. 21); 0.3
	/// (user decision N-17; Humbert et al. 2009, 2010), decided as implemented
	/// (NOC-07, NO-95). No cutworm measurement.
	static double m_VegetationRemovalMortality;
	/// Feeding instar: daily mortality, then development through the instar
	/// boundaries; entering the prepupa ends the day's development. A cohort
	/// reaching m_CohortSplitInstar splits into individuals (st_SplitCohort).
	/// Order: pesticide (engine on only), vegetation removal (instars 1-6),
	/// daily mortality (DeathsToday()), development at the curve's rate x the
	/// external factor of an interacting population x its own multiplier
	/// (instar 7, individuals only), then the N8 output count on entering
	/// instar 7 (no draw). At most one instar boundary is crossed a day.
	/// \return Develop (also after a split request), Dormant (entered the
	/// prepupa) or Die (no member left).
	NoctuaState st_Develop();
	/// Arrested prepupa: daily mortality, then development, which resumes
	/// only above the prepupal threshold (8 °C; X50) and, with the day-length
	/// rule on, only once the day length has reached
	/// m_PrepupalReleaseDayLengthH (prepupal diapause; NO-50, NOC-39).
	/// \return Dormant, Remove (pupated) or Die.
	NoctuaState st_Dormant();
	/** \brief Pupation: the prepupa dies of parasitism with the year's
	 *  parasitism probability (stand-in for the unmodelled parasitoids, e.g.
	 *  Amblyteles armatorius, which emerges from the host pupa; user decision
	 *  Q-NO-32b, L-114; Deviation NOC-34); otherwise a pupa is created here,
	 *  at development 0, already stepped: it first acts tomorrow, with the
	 *  prepupa's surplus share of today carried over (stage-day rule, SD-1;
	 *  see the file description).
	 *  One uniform draw when the year's probability is above 0.
	 *  \return NoctuaState::Remove, or Die if parasitised. */
	NoctuaState st_Pupate();
	Noctua::LarvalDevelopmentState m_Development; ///< Instar and fraction of total larval development.
	/// Share of today (0-1) not needed to complete the prepupa, set on the
	/// day it completes and handed to the pupa (stage-day rule, SD-1).
	double m_SurplusDayFraction = 0.0;
};

/** \brief Noctua pronuba pupa: temperature-driven development in the soil,
 *  then emergence of the adult.
 *
 * Created by the manager's Pupate() when a prepupa completes its development
 * (Noctua_Larva::st_Pupate(), after the parasitism stand-in), at the
 * prepupa's cell, with development progress 0. Each day (Step(), Develop
 * state): the pesticide test on the burden carried from the larva (engine on
 * only), then daily mortality by daily mean air temperature band (X19;
 * Deviation NOC-09) combined with soil-moisture survival, then development
 * by the pupal LRF curve (refit, NOC-30) above the 7 °C cutoff, scaled by
 * its own rate multiplier (NOC-36). At completion the adult emerges: one sex
 * draw; a female becomes a Noctua_Female at the same cell, a male leaves the
 * model (NOC-12). The pupa does not move; like every immature it can die of
 * soil cultivation at its cell (Noctua_Base::BeginStep(), NOC-10). */
class Noctua_Pupa : public Noctua_Base {
public:
	/// Create a pupa at (x, y) with development progress 0-1.
	Noctua_Pupa(int x, int y, Landscape* landscape, Noctua_Population_Manager* manager,
		double progress = 0.0);
	/// The pupa's day: a switch over NoctuaState (Initial, then Develop).
	void Step() override;
	double DevelopmentProgress() const { return m_Progress; }
	/** \brief Output only (pattern N8, NO-42): mark that this pupa comes from
	 *  a larva that entered the 7th instar in this run, so that its adult is
	 *  counted in the instar7_adults column. Changes no biology. */
	void SetFromSeventhInstar(bool from_seventh_instar) { m_FromSeventhInstar = from_seventh_instar; }
	/// Copy the pupa's Cfg parameters into its static members (called by the manager).
	static void SetParameterValues();

	// --- Parameters (static; set from Cfg by SetParameterValues(); read by
	// the pupa; refactor N4, X198) ---
	/// Pupal daily mortality by daily mean temperature band (X19). No
	/// published values: the run supplies them (X168; kept as implemented,
	/// NOC-09, user Q-DOC-1). [Unsupported by literature]
	static Noctua::PupalMortalityParameters m_PupalMortality;
	/// Upper edges of the colder pupal mortality bands (°C, descending; NOCTUA_PUPAL_MORTALITY_BAND_EDGES_C, 0/-5/-10; X19, NOC-09).
	static std::array<double, 3> m_MortalityBandEdgesC;
	/// Pupal development LRF curve (NOCTUA_PUPAL_DEVELOPMENT_LRF; P1-b refit,
	/// NOC-30). Read by Noctua::PupalDevelopmentIncrement().
	static ThermalPerformanceParameters m_DevelopmentCurve;
	/// No pupal development below this daily mean (°C; NOCTUA_PUPAL_DEVELOPMENT_CUTOFF_C, 7; formal model pp. 7-8).
	static double m_DevelopmentCutoffC;
	/// Probability that the emerging adult is female; males leave the model
	/// (only females are represented as adults). Provisional 0.5, configurable,
	/// not fitted (user decision X34; noctua_sex_and_mating_policy.md).
	static double m_FemaleFraction;
	/** \brief Pesticide values of the pupa (packages X3b, X3c): the daily
	 *  breakdown factor (NOCTUA_PPP_DECAY_RATE; user decision X240, e) of the
	 *  burden it carries from the larva (X240, f), and its death test on that
	 *  burden (user decision X241): NOCTUA_PUPA_THRESHOLD_BASED_PESTICIDE_RESPONSE,
	 *  NOCTUA_PPP_PUPA_PROB, NOCTUA_PPP_PUPA_THRESHOLD (ng per pupa). Osmia
	 *  copies, flagged [Unsupported by literature] (X236). The pupa is in the
	 *  soil (formal model p. 10): no exposure route (no body surface). */
	static Pollinator::ImmaturePesticideParameters m_PupalPesticide;

private:
	/// Pesticide first, then daily mortality; a survivor develops and may emerge.
	/// \return Develop, Remove (emerged) or Die.
	NoctuaState st_Develop();
	/** \brief Pesticide, the first cause of the pupa's day (packages X3b,
	 *  X3c). The burden carried from the larva breaks down at the start of
	 *  the day (X240, e). The pupa is in the soil (formal model p. 10) and
	 *  takes no route; user decision X241: "we should add the death test,
	 *  exposure could come from soil later too", so a soil route may be added
	 *  later. The death test is the Osmia egg rule on the carried burden,
	 *  which is new to the pupa (as to every successor, D26, X258): it
	 *  gets one draw against the pupal threshold and probability. A death is
	 *  counted (pupal_pesticide_deaths). Engine off: false, no draw.
	 *  \return True if the pupa dies of pesticide today. */
	bool DiesOfPesticide();
	/** \brief Pupal daily mortality by daily mean temperature band (X19),
	 *  combined with soil-moisture survival when enabled. \return True if it dies today. */
	bool DiesToday();
	Noctua::WinterImmatureStage WinterStage() const override { return Noctua::WinterImmatureStage::Pupa; }
	/** \brief The adult emerges: one sex draw (m_FemaleFraction); a female
	 *  becomes an adult, a male leaves the model (only females are
	 *  represented as adults; X34); the pupa is removed. \return NoctuaState::Remove. */
	NoctuaState st_Emerge();
	double m_Progress = 0.0; ///< Fraction of pupal development completed (0-1).
	/// This pupa's own development-rate multiplier (NO-45, NOC-36), drawn on
	/// its first developing day (m_DevelopmentRateDrawn); 1 until then.
	double m_DevelopmentRateMultiplier = 1.0;
	bool m_DevelopmentRateDrawn = false; ///< m_DevelopmentRateMultiplier has been drawn.
	/// Output only (N8, NO-42): from a larva that entered instar 7 in this run.
	bool m_FromSeventhInstar = false;
};

// ============================================================================
// Adult female
// (from NoctuaFemale, folded in charter refactor N2, X196)
// ============================================================================

class Noctua_Population_Manager;

/** \brief Adult female Noctua pronuba (female-only representation).
 *
 * Derives from Lepidoptera_Adult (linear inheritance, design charter rule 1).
 * Created by the manager's EmergeAdult() when a pupa's sex draw gives a
 * female, at the pupa's cell, in state toPAS_Develop. EmergeAdult() marks
 * her as stepped for that day, so she first acts on the next day and her
 * first night is the night of the day after her emergence. Pollinator_Adult::Step() runs the female's
 * whole night in one call as a state machine:
 *
 *   st_Develop()   — today's fall of day length from the year's longest
 *                    day and her background-mortality draw advance the
 *                    adult schedule: photoperiod permission (release after
 *                    a fall of about 1.5 h; Q-NO-33c, NO-34), calendar
 *                    maturation, lifespan in active nights and background
 *                    mortality, and whether an egg batch is due; then the
 *                    pesticide death test (engine on only). Before her
 *                    release she is in summer rest while the 7-day mean air
 *                    temperature is at or above a threshold (Q-NO-33b,
 *                    NO-34): she aestivates (no flight, no feeding, a lowered
 *                    resting cost, capped at 17 °C). Her energy day
 *                    opens. On a night open to
 *                    flight she draws tonight's dispersal cap (half-normal,
 *                    100 m-11 km; formal model p. 16; X170).
 *   st_Forage()    — nectar feeding on the shared flower patches (M5, X253;
 *                    NOC-17, NOC-18): a share of tonight's open hours in
 *                    15-minute steps, leaving a patch with the Eq. 19
 *                    probability and choosing the next within her perception
 *                    radius, every flight paid on the shared energy account.
 *                    (The broken-stick portions and directed random walk of
 *                    X170 were replaced at M5.)
 *   st_Reproduce() — if a batch is due, she flies to a host-habitat polygon
 *                    within her remaining range, chosen in proportion to its
 *                    area up to 1 ha, and lays the whole clutch there if her
 *                    energy pays the flight (formal model p. 14; X170, M5);
 *                    then the rest of the day is paid at rest and a female
 *                    past her energy-deficit tolerance dies of starvation.
 *
 * Overwintering is by
 * larvae and prepupae, so st_Overwinter() is not used. The individual
 * allocation (photoperiod release fall, lifespan, egg batches) is drawn at
 * emergence (DrawAllocation). She calls the manager directly (charter rule 5; X168).
 */
class Noctua_Female final : public Lepidoptera_Adult {
public:
	/// Create a newly emerged female at (x, y) with her individual timing,
	/// schedule, egg plan and summer-rest threshold (°C, 7-day mean air
	/// temperature; NOC-35, NO-97), all from DrawAllocation(), via the
	/// manager's CreateObjects(). Throws if the position is outside the
	/// landscape or the threshold is not finite.
	Noctua_Female(int x, int y, Landscape* landscape, Noctua_Population_Manager* manager,
		const Noctua::AdultTimingParameters& timing,
		const Noctua::AdultScheduleParameters& schedule, int eggs, const std::vector<int>& batches,
		double aestivation_temperature_c);
	/// Death or external removal closes reproduction, keeping unlaid eggs for diagnostics.
	void KillThis() override;
	const Noctua::AdultSchedule& Schedule() const { return m_Schedule; }
	/// Nectar sugar drunk tonight and over her life (mg; M5, X253: was nectar
	/// solution, X170).
	double NectarSugarTonightMg() const { return m_NectarSugarTonightMg; }
	double NectarSugarTotalMg() const { return m_NectarSugarTotalMg; }
	/// Flights made tonight (feeding moves and the laying flight).
	int MovesTonight() const { return m_MovesTonight; }
	/// The Noctua values of the shared gut and energy model (M5, X253).
	static const Pollinator::EnergyParameters& SharedEnergyParameters() { return m_EnergyParameters; }
	/// Her energy, nectar and movement values (M5, X253).
	static const Noctua::AdultEnergy& EnergySettings() { return m_AdultEnergy; }
	/// Distance she may still fly tonight (m).
	double DistanceRemainingM() const { return m_DistanceRemainingM; }
	/// Where she emerged (map cells, 1 m): the "release" point of the
	/// virtual mark-release-recapture of pattern S1 (output only; NO-32).
	int MarkX() const { return m_MarkX; }
	int MarkY() const { return m_MarkY; }
	/// True if she aestivates today (pre-release summer diapause; Q-NO-33b,
	/// NO-34): she neither flies nor feeds and is not counted as active in
	/// the phenology output (adult_activity_weighted; user decision L-121).
	bool AestivatingToday() const { return m_AestivatingToday; }
	/// Her own summer-rest threshold (°C, 7-day mean air temperature; NOC-35,
	/// NO-97): drawn at emergence, equal to NOCTUA_AESTIVATION_TEMPERATURE_C
	/// for every female while NOCTUA_AESTIVATION_TEMPERATURE_SD_C is 0.
	double AestivationTemperatureC() const { return m_AestivationThresholdC; }
	/** \brief One light-trap capture of the S1 virtual mark-recapture (NO-36).
	 *
	 * Output only: written and read by the manager's phenology output, never
	 * by her behaviour, and no random draw. A capture is a night on which she
	 * is active (not aestivating, a night open to flight), as a moth caught
	 * at light is (Merckx et al. 2009 marked and recaptured moths at light
	 * traps). */
	struct LightCapture {
		int day = -1; ///< Simulation day of the capture (manager day count); -1 = empty slot.
		int x = 0;    ///< Her position that night (map cells, 1 m).
		int y = 0;    ///< Her position that night (map cells, 1 m).
	};
	/// Her captures on her last 40 active nights (oldest overwritten; NO-36,
	/// widened from 7 to 40 at NO-38 for the trap-network form of S1: the
	/// 40-night season of Merckx et al. 2009; output only).
	const std::array<LightCapture, 40>& LightCaptures() const { return m_LightCaptures; }
	/// Record tonight's capture position (manager phenology output only; NO-36).
	void RecordLightCapture(int day, int x, int y)
	{
		m_LightCaptures[m_NextLightCapture] = LightCapture{day, x, y};
		m_NextLightCapture = (m_NextLightCapture + 1) % static_cast<int>(m_LightCaptures.size());
	}
	/// Copy the female's Cfg parameters into her static members (called by the manager).
	static void SetParameterValues();
	/// The Noctua values of the shared adult pesticide exposure and
	/// response (Pollinator_Adult; X1-X2, X236-X237), set by
	/// SetParameterValues(): Osmia copies until species inputs exist.
	static const Pollinator::PesticideParameters& PesticideParameters() { return m_PesticideParameters; }
	/// The flower competition share s of this species (NOCTUA_FLOWER_COMPETITION; fraction 0-1;
	/// FC-2): its manager's flower-patch supply offers the adults only (1 - s)
	/// of each patch's standing food. Set by SetParameterValues().
	static double FlowerCompetitionShare() { return m_FlowerCompetitionShare; }
	/** \brief Tonight's dispersal cap (m): D_min + |N(0, sigma)|, redrawn
	 *  above D_max (formal model p. 16; user decision X170). */
	static double NightlyDispersalDistance();

	/** \brief A female's individual allocation, drawn once at emergence. */
	struct Allocation {
		double photoperiod_release_fall_h; ///< Fall of day length from the longest day after which laying is permitted (h).
		int lifespan_days;              ///< Active nights she may live once mature (nights open to flight, X205; not calendar days).
		int lifetime_eggs;              ///< Lifetime egg budget (75-1680).
		std::vector<int> batches;       ///< Ordered egg batches summing to lifetime_eggs.
		/// Her summer-rest threshold (°C, 7-day mean air temperature): before
		/// her photoperiod release she rests in any week at least this warm
		/// (NOC-35). N(NOCTUA_AESTIVATION_TEMPERATURE_C,
		/// NOCTUA_AESTIVATION_TEMPERATURE_SD_C), unclamped; exactly the mean
		/// when the SD is 0 (NO-97).
		double aestivation_temperature_c;
	};
	/** \brief Draw an individual allocation from the ALMaSS random stream,
	 *  in this order: lifetime eggs (beta scaled to 75-1680 through two gamma
	 *  variates; formal model p. 14, Fig. 3), batch count and ordered batch
	 *  plan (uniform; X30 broken-stick interpretation), photoperiod release
	 *  fall (Gaussian, clamped to 1.0-2.0 h; the formal model's 14.5-15.5 h
	 *  Gaussian, p. 12 after Novák & Spitzer 1971, X133, re-expressed as a
	 *  fall from the longest day, Q-NO-33c), lifespan (Gaussian active
	 *  nights, minimum 30; formal model pp. 12-13; X205), and last her
	 *  summer-rest threshold (Gaussian around NOCTUA_AESTIVATION_TEMPERATURE_C
	 *  with SD NOCTUA_AESTIVATION_TEMPERATURE_SD_C; NO-97). The last draw is
	 *  not made when the SD is 0: every female then has the mean threshold
	 *  and the random stream is that of NO-95 (byte-identical outputs). All
	 *  draws come from the ALMaSS random stream. */
	static Allocation DrawAllocation();

	// --- Parameters (static; set from Cfg by SetParameterValues()). The
	// maturation delay and laying window are read by the manager at creation,
	// the flight limits by its nightly flight gate (environment supply) ---
	// Sources and provenance are with the Cfg keys in Noctua.cpp.
	static double m_AdultDailyMortality;      ///< Adult background mortality per day (probability; no source, run-supplied).
	static double m_PhotoperiodFallMeanHours;    ///< Mean individual release fall of day length from the longest day (h; 1.5, Q-NO-33c, calibrated; NOC-13).
	static double m_PhotoperiodFallSdHours;      ///< Its standard deviation (h; 0.5, X133, calibrated with the mean; NOC-13).
	static double m_PhotoperiodFallMinimumHours; ///< Lower clamp of the individual release fall (h; 1.0).
	static double m_PhotoperiodFallMaximumHours; ///< Upper clamp of the individual release fall (h; 2.0).
	static double m_AestivationTemperatureC;     ///< Mean summer-rest threshold: pre-release females aestivate at a 7-day mean air temperature at or above their own threshold (°C; 15.5, Q-NO-33b, calibrated; NOC-35).
	static double m_AestivationTemperatureSdC;   ///< Standard deviation of the individual summer-rest threshold between females (°C; default 0 = one shared threshold, the NO-34 to NO-96 model; NO-97, [Unsupported by literature]; NOC-35).
	static int m_AestivationWindowDays;          ///< Days in that running mean, today included (NOCTUA_AESTIVATION_WINDOW_DAYS, 7; Q-NO-33b; read by the manager's DoFirst()).
	// Lifetime egg budget and batches (formal model p. 14; MX-6 A-1 keys):
	static int m_LifetimeEggsMinimum;            ///< Fewest lifetime eggs (NOCTUA_LIFETIME_EGGS_MIN, 75).
	static int m_LifetimeEggsMaximum;            ///< Most lifetime eggs (NOCTUA_LIFETIME_EGGS_MAX, 1,680).
	static std::array<double, 2> m_LifetimeEggsBetaShapes; ///< Beta shapes a, b of lifetime eggs (NOCTUA_LIFETIME_EGGS_BETA, 15.55 and 4.449).
	static int m_BatchEggsMinimum;               ///< Fewest eggs in a batch (NOCTUA_BATCH_EGGS_MIN, 75).
	static int m_BatchEggsMaximum;               ///< Most eggs in a batch (NOCTUA_BATCH_EGGS_MAX, 850; at most 1,000).
	static int m_SingleBatchBelowEggs;           ///< A lifetime total below this is one batch (NOCTUA_SINGLE_BATCH_BELOW_EGGS, 225).
	static int m_BatchesMinimum;                 ///< Fewest batches otherwise (NOCTUA_BATCHES_MIN, 3).
	static int m_BatchesMaximum;                 ///< Most batches (NOCTUA_BATCHES_MAX, 5).
	static double m_AestivationRestingFactor;    ///< Share of the resting power paid on an aestivation day (fraction; 0.2, NO-34, calibrated; NOC-35).
	static double m_AestivationCostMaxTemperatureC; ///< Highest temperature at which an aestivating female's resting power is reckoned (°C; default 17, user decision Q-NO-61a, L-178; 100 = no cap, the NO-34 model).
	static int m_LifespanMinimumDays;         ///< Shortest adult lifespan once mature (active nights; 30, formal model p. 12).
	static double m_LifespanMeanDays;         ///< Mean of the lifespan Gaussian (active nights; 40, X205; [Unsupported by literature]; NOC-15).
	static double m_LifespanSdDays;           ///< Standard deviation of the lifespan Gaussian (active nights; 5, X205; [Unsupported by literature]; NOC-15).
	static int m_MaturationDelayDays;         ///< Days from photoperiod permission to maturity (7, X12; [Unsupported by literature]; NOC-14).
	static int m_LayingWindowDays;            ///< Nominal laying window over which batches are spread (days; 10, Singh 1956 Table 1 midpoint, X12; NOC-14).
	static double m_FlightMinimumTemperature; ///< Night flight needs at least this hourly temperature (°C; run-supplied).
	static double m_FlightMaximumRain;        ///< ... less than this rain (mm/h; run-supplied).
	static double m_FlightMaximumWind;        ///< ... and less than this wind (m/s; run-supplied).

protected:
	/** \brief Advance the adult schedule by one calendar day.
	 *
	 * Today's inputs (day length; background mortality and her draw, by age
	 * index) advance timing, maturation and mortality (AdultSchedule::AdvanceDay).
	 * Her energy day opens (flight power, and the resting power of today's
	 * mean temperature; M5, X253). On a night open to flight she then draws
	 * tonight's dispersal cap, the flight distance left.
	 *
	 * Before her photoperiod release she is in summer rest while the 7-day
	 * mean air temperature is at or above her own threshold,
	 * m_AestivationThresholdC (Q-NO-33b, NO-34; individual since NO-97): she aestivates, paying only
	 * m_AestivationRestingFactor of the resting power, and neither flies nor
	 * feeds.
	 *
	 * Random draws, in order: her background-mortality uniform (every day,
	 * drawn before the schedule is advanced); the pesticide test (engine on
	 * only); tonight's dispersal cap (NightlyDispersalDistance(), on a
	 * flying night only).
	 *
	 * \return toPAS_Die if the female dies today (background mortality,
	 * exhausted active lifespan, or pesticide); toPAS_Forage on a night open to flight
	 * when she is not aestivating; otherwise toPAS_Reproduce (no flight,
	 * feeding or laying tonight).
	 */
	TTypeOfPollinatorAdultState st_Develop() override;

	/** \brief Nectar feeding on a flying night (formal model p. 11; M5,
	 *  X253: the shared pattern of all four species, D32b).
	 *
	 * Her feeding share of tonight's open hours is spent resident in flower
	 * patches (landscape elements) in 15-minute steps; each step she asks
	 * for nectar (what refills both pools after the rest of the day, within
	 * the crop room and tonight's sugar cap, the formal 0.1 g meal) and the
	 * shared Pollinator_Adult::FeedInPatch() pays the step; after each step
	 * but the last she leaves with the Eq. 19 probability and chooses a
	 * patch within her perception radius (weighted choice), flying only if
	 * FlyTo() can fund it within tonight's distance left.
	 * Feeding time: min(the energy day's time left, NOCTUA_FEEDING_TIME_FRACTION
	 * x tonight's open hours, NightFlightHourCount()). Nectar is removed from
	 * the patch (shared supply; side effect on the landscape's standing
	 * nectar). Random draws: one uniform for each leaving test whose
	 * probability lies strictly between 0 and 1, and one uniform for each
	 * patch choice after she leaves (made even when no patch is offered).
	 * Pesticide contact and nectar intake are taken once per patch visit
	 * (engine on only; NOC-29).
	 * \return toPAS_Reproduce. */
	TTypeOfPollinatorAdultState st_Forage() override;

	/** \brief Lay today's due egg batch, if any.
	 *
	 * On a flying night she chooses a laying site within her remaining range
	 * (FlyToLayingSite), flies there if her energy pays the flight with the
	 * survival reserve, and lays the entire clutch; otherwise the batch keeps
	 * its eggs for a later night. The rest of the day is paid at rest
	 * (Pollinator_Adult::CloseEnergyDay()); a female whose lifetime unpaid
	 * energy exceeds the tolerance dies of starvation (M5, X253). Ends the day.
	 * A batch is due only on a night open to flight (AdultSchedule), so the
	 * test of a flying night here only guards that rule. Random draws: one
	 * uniform for the site choice when a site lies in range. Side effects:
	 * a laid clutch becomes one egg batch at the site's catalogue cell
	 * (Noctua_Population_Manager::LayClutch()); a refusal is counted.
	 *
	 * \return toPAS_Develop, or toPAS_Die after starvation.
	 */
	TTypeOfPollinatorAdultState st_Reproduce() override;

#ifdef __POLLINERA_TKTD
	/** \brief TKTD only: the hours in which she can be exposed, from her own
	 *  night activity (package X3; handoff X237 item 2).
	 *
	 * Noctua is nocturnal, so the day-time default of Pollinator_Adult
	 * (sunrise to sunset) does not apply. Her feeding and flight hours are
	 * tonight's hours open to flight: from sunset to midnight and from
	 * midnight to sunrise, each hour that passes the night flight gates of
	 * temperature, rain and wind (NOCTUA_FLIGHT_MIN_TEMPERATURE_C,
	 * NOCTUA_FLIGHT_MAX_RAIN_MM_PER_H, NOCTUA_FLIGHT_MAX_WIND_M_PER_S; X133),
	 * the same hours that make tonight a flying night
	 * (Noctua_Population_Manager::NightFlightHours()). */
	void PesticideActiveHoursToday(bool a_hours[24]) const override;
#endif

private:
	/// Choose a host-habitat polygon within range (probability proportional
	/// to area up to A) and fly to it if her energy pays the flight.
	/// \return False if none is in range or the flight is not funded.
	bool FlyToLayingSite();
	/** \brief Fly straight (toroidally) towards (x, y), at most tonight's
	 *  distance left; kept only if paid in full with the survival reserve
	 *  (Pollinator_Adult::FundFlight()). \return True if she moved. */
	bool FlyTo(int x, int y);
	/** \brief Choose the next flower patch within her perception radius:
	 *  weight = the patch's nectar sugar / (distance + offset)^exponent, one
	 *  draw. \return The patch, or none. */
	Pollinator::FoodPatchTarget SelectPatchTarget();
	/// Today's resting power (W) at the day's mean temperature.
	double RestingPowerAtTodayW() const;
	/// Move to (x, y), spending distance_m of tonight's allowance.
	void MoveTo(int x, int y, double distance_m);

	Noctua_Population_Manager* m_OurPopulationManager; ///< Not owned; outlives the female.
	double m_DistanceRemainingM = 0.0; ///< Tonight's remaining flight distance (m).
	double m_NectarSugarTonightMg = 0.0; ///< Nectar sugar drunk tonight (mg).
	double m_NectarSugarTotalMg = 0.0;   ///< Nectar sugar drunk over her life (mg).
	int m_MovesTonight = 0;              ///< Flights made tonight.
	bool m_AestivatingToday = false;     ///< She aestivates today: in summer rest, before her release in a warm week (set in st_Develop(); Q-NO-33b, NO-34).
	/// Her own summer-rest threshold (°C, 7-day mean air temperature),
	/// drawn at emergence by DrawAllocation() (NO-97; NOC-35). The spread
	/// between females turns the all-or-none switch of one shared threshold
	/// into a share of resting females that rises as the week warms, the
	/// "proportion of adults that enter a summer diapause" of the formal
	/// model (p. 8).
	const double m_AestivationThresholdC;

	// --- Parameters (static; set from Cfg by SetParameterValues; sources with the Cfg keys) ---
	static double m_DispersalMinimumM;     ///< D_min: shortest nightly dispersal (m; 100, formal model p. 16).
	static double m_DispersalMaximumM;     ///< D_max: longest nightly dispersal (m; 11,000, formal model p. 16).
	static double m_DispersalSigmaM;       ///< sigma of the half-normal above D_min (m; (D_max - D_min)/3, X170).
	/// Largest nightly nectar meal (mg of solution; 100, formal model p. 11).
	/// Turned into tonight's sugar cap (x NOCTUA_NECTAR_SUGAR_FRACTION) when she
	/// is created (Lepidoptera_Adult). The crop volume NOCTUA_GUT_VOLUME_UL
	/// (86.3 µL) encodes the same 0.1 g meal; the two keys are set separately.
	static double m_NectarDailyMaximumMg;
	/// Her energy, nectar and movement values (M5, X253).
	static Noctua::AdultEnergy m_AdultEnergy;
	/// The Noctua values of the shared gut and energy model, held by
	/// reference by every female (M5, X253).
	static Pollinator::EnergyParameters m_EnergyParameters;
	/// Eq. 19 patch leaving: p0, k (per h), F_ref (mg/m2) (M5, X253).
	static Pollinator::PatchLeavingParameters m_PatchLeaving;
	/// Patch choice: maximum distance (the perception radius), offset (m), exponent (M5, X253).
	static Pollinator::FoodPatchSearchParameters m_PatchChoice;
	static double m_LayingSiteFullAreaM2;  ///< A: area of maximum attractiveness (m²; 1 ha, formal model p. 14).
	/// The Noctua pesticide values, set only by SetParameterValues()
	/// (X1, X236-X237).
	static Pollinator::PesticideParameters m_PesticideParameters;
	/// The flower competition share s (NOCTUA_FLOWER_COMPETITION, fraction 0-1; FC-2); set
	/// only by SetParameterValues(). Provisional 0. [Unsupported by literature]
	static double m_FlowerCompetitionShare;
	/// The shared adult pesticide code reads the Noctua values.
	const Pollinator::PesticideParameters& SpeciesPesticideParameters() const override { return m_PesticideParameters; }
	/// A pesticide death is counted for the phenology output
	/// (female_pesticide_deaths; user decision X240, i).
	void RecordPesticideDeath() override;
	Noctua::AdultSchedule m_Schedule;  ///< Timing, maturation and lifetime egg ledger.
	/// Emergence position (map cells, 1 m), kept for the S1 virtual
	/// mark-release-recapture output (NO-32; read only by the manager's
	/// phenology output, never by her behaviour).
	int m_MarkX = 0, m_MarkY = 0;
	/// Light-trap captures on her last 40 active nights, for the S1 output
	/// (NO-36, NO-38; read only by the manager's phenology output).
	std::array<LightCapture, 40> m_LightCaptures{};
	int m_NextLightCapture = 0; ///< Slot of m_LightCaptures written next.
	std::optional<Noctua::ScheduledEggBatch> m_TodaysRequest; ///< Batch due today, from st_Develop() to st_Reproduce().
};

#pragma once
/** \file Pollinator_Adult.h
 * \brief <B>The shared adult base class of the ALMaSS pollinator adults
 * (Eristalis tenax, Sphaerophoria scripta, Pieris napi, Noctua pronuba): the
 * daily st_ state machine, the gut and two-pool energy model, the
 * patch-leaving rule and the pesticide exposure and response.</B>
 *
 * One shared component with four consumers (design charter rule 4). Every
 * rule is written once here; each species supplies only its parameter values
 * (Pollinator::EnergyParameters, Pollinator::PatchLeavingParameters,
 * Pollinator::PesticideParameters, set from its own Cfg keys) and its st_
 * methods. For Eristalis the values are documented at the ERISTALIS_* keys in
 * Eristalis/Eristalis.cpp, and the departures of this shared code from the
 * Eristalis formal model are register rows ERI-17 to ERI-19, ERI-24, ERI-38,
 * ERI-39 and ERI-41. For Noctua the values are at the NOCTUA_* keys in
 * Noctua/Noctua.cpp, and the departures are rows NOC-17, NOC-18, NOC-28 and
 * NOC-29 (Noctua uses the energy model with a nectar-only crop and no egg
 * cost, Eq. 19 patch leaving, the patch choice and the adult pesticide code).
 */

#include <algorithm>
#include <string>

#include "../BatchALMaSS/ALMaSS_Setup.h"
#include "../ALMaSSDefines.h"
#include "../Landscape/ls.h"
#include "../BatchALMaSS/PopulationManager.h"
#include "../BatchALMaSS/PesticideToxicity.h" // TAnimalToxicity (base of Pollinator_Adult; X236)
#include "../core/code/common/ActivityEligibility.h"

namespace Pollinator {

/** \brief Species values of the shared adult pesticide exposure and response
 *  (Pollinator_Adult; pesticide packages X1-X2, handoff X236-X237).
 *
 * The mechanism is Osmia's (Osmia_Female: Osmia.cpp BeginStep(),
 * OnFarmEvent(), st_Develop(), DoPesticideContact(), DoTopicalOverspray()
 * and the nectar intake in st_ReproductiveBehaviour()), written once here
 * for all four adults (Eristalis, Scripta, Pieris, Noctua). One static
 * instance per species, filled from the species' own `<SPECIES>_PPP_*` and
 * `<SPECIES>_ADULT_*_PESTICIDE_*` / `*_EXPOSURE_ON` Cfg keys by its
 * SetParameterValues() (charter rule 7) and returned by the adult's
 * SpeciesPesticideParameters(). User decision X236: every value is a copy of
 * the Osmia default under the species' name, flagged [Unsupported by
 * literature], until species inputs are supplied. Everything is used only
 * when the pesticide engine is on (PEST_ENABLE_PESTICIDE_ENGINE).
 *
 * Units: the body burden is in grams of active substance, the unit the
 * pesticide engine supplies (GetValueGrams); residues are g/m2.
 */
struct PesticideParameters {
    /// Probability (0-1) of dying on a day on which the body burden is at or
    /// above `threshold` (threshold model). Osmia OSMIA_PPP_PROB: 0.
    double effect_probability = 0.0;
    /// Body burden (g of active substance per adult, summed over pesticides)
    /// at or above which the threshold model applies `effect_probability`.
    /// Osmia OSMIA_PPP_THRESHOLD: 10000 g (no effect in practice). Note the
    /// unit differs from the immatures' threshold (ng; Osmia's egg unit).
    double threshold = 0.0;
    /// Factor (0-1) by which the body burden is multiplied each day after
    /// the daily threshold test (TAnimalToxicity::doDecay(); 1 = no loss,
    /// 0 = all lost): the fraction kept, not a loss rate. Osmia
    /// OSMIA_PPP_DECAY_RATE: 0, kept as the default (user decision X241).
    /// Since X258 (D27, Deviation ERI-38) the test comes before the decay,
    /// so the threshold test sees the burden carried from yesterday; Osmia
    /// decays first. The TKTD damage model is not affected.
    double decay_rate = 0.0;
    /// Probability (0-1) that the adult is in the element while it is
    /// sprayed (overspray). Osmia OSMIA_PPP_OVERSPRAY_CHANCE: 0.5.
    double overspray_chance = 0.0;
    /// Fraction (0-1) of the residue taken up by the body surface in contact
    /// with sprayed plants that enters the body. Osmia
    /// OSMIA_PPP_ABSORPTION_RATE_Contact: 0.1.
    double absorption_rate_contact = 0.0;
    /// Fraction (0-1) of the spray landing on the body that enters it.
    /// Osmia OSMIA_PPP_ABSORPTION_RATE_Overspray: 0.1.
    double absorption_rate_overspray = 0.0;
    /// Body surface exposed to overspray (m2). Osmia
    /// OSMIA_PPP_OVERSPRAY_BODY_SURFACE: 0.
    double overspray_body_surface_m2 = 0.0;
    /// Body surface in contact with plant surfaces while feeding (m2). Osmia
    /// OSMIA_PPP_CONTACT_BODY_SURFACE: 0.
    double contact_body_surface_m2 = 0.0;
    /// Use the threshold model for the daily pesticide death
    /// (`effect_probability` at or above `threshold`, then the daily decay;
    /// D27, X258). Osmia OSMIA_FEMALE_THRESHOLD_BASED_PESTICIDE_RESPONSE: false.
    bool threshold_based_response = false;
    /// Use the damage model for the daily pesticide death: the hourly
    /// BufferGUTS TKTD when __POLLINERA_TKTD is defined (it is, in
    /// ALMaSSDefines.h, since the X235 merge), GUTS-SD
    /// (TAnimalToxicity::doToxicity()) without it. Under TKTD the species'
    /// TKTD table is loaded from `tktd_ecags_file` when this is on and the
    /// engine runs (LoadSpeciesTKTDParameters(); package X3). Osmia
    /// OSMIA_FEMALE_DAMAGE_BASED_PESTICIDE_RESPONSE: false.
    bool damage_based_response = false;
    /// TKTD only: the species' eCAGs JSON with the TKTD values (k_d, b, m,
    /// w_o, w_t) per pesticide slot, path relative to the run directory
    /// (`<SPECIES>_TKTD_ECAGS_FILE`; package X3). Osmia reads these values
    /// from the landscape's JSON_CAGS_FILENAME, "ecags_dk_20260728.json" in
    /// its configuration (ALMaSS_debug osmia_ecags.cfg); each species' default
    /// file is a copy of it under the species' name (user decision X236).
    std::string tktd_ecags_file;
    /// TKTD only: each adult draws her TKTD values from the posterior samples
    /// files named in that JSON (`<SPECIES>_TKTD_PARAMETER_SAMPLES_ON`). Osmia
    /// TKTD_PARAMETER_SAMPLES_ON: false.
    bool tktd_parameter_samples_on = false;
    /// TKTD only: oral exposure from the nectar drunk. Osmia
    /// OSMIA_FEMALE_INTAKE_EXPOSURE_ON: true.
    bool intake_exposure_on = true;
    /// TKTD only: topical exposure from overspray while flying. Osmia
    /// OSMIA_FEMALE_TOPICAL_CONTACT_EXPOSURE_ON: true.
    bool topical_exposure_on = true;
    /// TKTD only: contact exposure from plant surfaces while feeding. Osmia
    /// OSMIA_FEMALE_SURFACE_CONTACT_EXPOSURE_ON: true.
    bool surface_contact_exposure_on = true;
};

/*
 * Shared adult gut and two-pool energy model (charter refactor packages H1
 * and H1b, X233-X234; moved up from Hoverfly_Adult to Pollinator_Adult in
 * package M1, X244, user decision D32a, X243: one energy model for all four
 * species, species differing in values only).
 *
 * Built for the hoverflies: Eristalis tenax (X127) and Sphaerophoria scripta
 * (X173) use it as a user amendment to both formal models (Eristalis formal
 * model pp. 4, 23, 48 has no energy budget; Scripta Eq. 39-41, 45-47 are
 * replaced; Deviations ERI-19 and SCR-17). Pieris (replacing its formal
 * stomach, X158) and Noctua (which has no energy budget yet, NOC-17) join it
 * in packages M4 and M5. Every rule and every line of arithmetic of it is
 * here; the species differ only in parameter values (EnergyParameters,
 * filled from each species' own Cfg keys by its SetParameterValues()), in
 * the gut volume and pool capacities they give an adult at creation, and in
 * the flight and resting powers they give her each day:
 *
 *  - a gut (crop) of fixed volume, split into a nectar and a pollen
 *    partition, which empties at a constant rate: a full partition passes on
 *    in the gut turnover time (X126-X127). The one gut is carried through
 *    the 24 h account from day to day; it is never reset. The rest of the day
 *    (the night) is longer than the turnover time, so the gut is normally
 *    empty when the next day opens (H1b, X234; the X134 "daily gut reset"
 *    never reached the energy account and was removed);
 *  - two energy pools: a short-term pool (sugar in the crop and haemolymph)
 *    and a reserve pool (fat body). Assimilated sugar fills the short-term
 *    pool first; the surplus is stored as fat at a storage efficiency;
 *    costs are paid from the short-term pool only, and fat must first be
 *    mobilised into it (X127-X128);
 *  - the energy of nectar: volume x solution density x sugar fraction x
 *    sugar energy x assimilation efficiency (Eristalis X116; Scripta Eq. 24);
 *  - a 24 h day clock: every second of the day is paid for, at flight or
 *    resting power. While nectar passes on, its sugar and the running cost
 *    are netted; once the crop is empty the rest of the cost is charged
 *    separately, so that an early surplus cannot hide a later cost (X127);
 *  - every stretch of the day (flight, patch residence, the rest of the day)
 *    is paid in steps of at most EnergyStepSeconds (15 min), with the fat
 *    the step needs mobilised before each. Fat can be moved into the
 *    short-term pool only up to its capacity, so a stretch paid in one piece
 *    can go unfunded while fat is left (the Scripta X174 fix, applied to both
 *    hoverflies since H1b);
 *  - a flight is tried on the account and kept only if it is paid in full;
 *    otherwise the adult does not fly and her gut, pools and clock are as
 *    before (Eristalis X127; Scripta since H1b);
 *  - each egg laid costs the species' egg energy, charged to the short-term
 *    pool (Scripta Eq. 43; Eristalis value 0);
 *  - a lifetime energy deficit: the cost the pools could not pay. An adult
 *    whose lifetime deficit exceeds her tolerance dies of starvation (X127).
 */

/** \brief Species values of the shared gut and energy model.
 *
 * One static instance per species, filled from the species' own Cfg keys by
 * its SetParameterValues() (charter rule 7) and held by reference by every
 * adult of that species (Pollinator_Adult::OpenGut()). Values, sources and
 * provisional status are documented at the keys (Eristalis.cpp:
 * ERISTALIS_TENAX_*; Scripta.cpp: SCRIPTA_*; Pieris.cpp: PIERIS_*;
 * Noctua.cpp: NOCTUA_*, set in Noctua_Female::SetParameterValues()).
 */
struct EnergyParameters {
    /// Largest share of the gut volume that nectar may fill (0-1). Eristalis
    /// 0.6, Scripta 0.7: imported or provisional values with no source.
    double max_nectar_fraction = 0.0;
    /// Largest share of the gut volume that pollen may fill (0-1). Eristalis
    /// 0.4, Scripta 0.3 (no source).
    double max_pollen_fraction = 0.0;
    /// Time for a full gut partition to pass on to the midgut (h): the
    /// constant gut turnover of the X127 model, not the formal model's
    /// food-acquisition rate r_h (Eristalis Eq. 12; Deviation ERI-18).
    /// Eristalis and Scripta 4 h, provisional.
    double gut_turnover_hours = 0.0;
    /// Fraction of surplus sugar energy kept when it is stored as fat (0-1).
    /// Both 1, provisional.
    double reserve_storage_efficiency = 0.0;
    /// Lifetime unpaid energy (J) an adult survives; beyond it she dies of
    /// starvation. Eristalis 10 J, Scripta 2 J, provisional.
    double deficit_tolerance_j = 0.0;
    /// Density of the nectar solution (mg/µL). Eristalis 1.15 (imported, at
    /// about 35% sugar); Scripta 1.23 (formal Eq. 24, at 50% sugar).
    double nectar_density_mg_per_ul = 0.0;
    /// Sugar mass fraction of nectar (0-1). Eristalis 0.35 (provisional);
    /// Scripta 0.5 (the formal Eq. 24 example).
    double nectar_sugar_fraction = 0.0;
    /// Energy content of sugar (J/mg). Both 17 J/mg (App et al. 2025;
    /// Scripta formal model pp. 26, 28).
    double sugar_energy_j_per_mg = 0.0;
    /// Fraction of the sugar energy absorbed (0-1). Both 1 (Eristalis
    /// provisional; Scripta formal Eq. 24).
    double assimilation_efficiency = 0.0;
    /// Energy to lay one egg (J), charged to the short-term pool. Scripta
    /// E_egg (Eq. 43; formal range 0.05-0.2 J, provisional 0.1 J); Eristalis
    /// 0 (the Eristalis formal model has no energy budget; provisional, H1b).
    double egg_energy_j = 0.0;
};

/** \brief Longest step (s) in which a stretch of the day is paid: 15 min.
 *
 * Numerical resolution of the 24 h account, not a behaviour: the gut is
 * topped up and fat is mobilised once per step (Eristalis patch feeding X126;
 * Scripta X174 fix; one step length for every species since H1b, X234). */
constexpr double EnergyStepSeconds = 900.0;

/** \brief Energy assimilated from a volume of nectar (J): volume x solution
 *  density x sugar fraction x sugar energy x assimilation efficiency,
 *  multiplied in that order (Eristalis X116; Scripta Eq. 24 per volume).
 *  At the Scripta values a 2.14 µL crop holds 22.4 J (formal model p. 28).
 * \param nectar_ul Nectar volume (µL, >= 0).
 * \param parameters The species' energy parameters (solution density,
 *        sugar fraction, sugar energy, assimilation efficiency). */
double NectarEnergyJ(double nectar_ul, const EnergyParameters& parameters);

/** \brief Volume of nectar solution (µL) that holds `sugar_mg` of sugar:
 *  sugar / (solution density x sugar fraction) (package M3a, X246; user
 *  decision D4, X243).
 *
 * The landscape gives nectar as sugar mass (the flower curves' nectar
 * quality, mg). Before M3a both hoverflies divided by the density only, so
 * a gut volume held 1/fraction too little solution and NectarEnergyJ()
 * applied the sugar fraction a second time: Eristalis drew 35% and Scripta
 * 50% of the sugar's energy. With this conversion 1 mg of sugar gives
 * sugar_energy_j_per_mg x assimilation_efficiency joules, and the sugar
 * fraction sets only how much gut room it takes.
 * \param sugar_mg Sugar (mg, >= 0).
 * \param parameters The species' energy parameters (solution density,
 *        sugar fraction). \pre nectar_sugar_fraction > 0. */
double NectarVolumeUl(double sugar_mg, const EnergyParameters& parameters);

/** \brief Sugar (mg) in `nectar_ul` of nectar solution: volume x solution
 *  density x sugar fraction (the inverse of NectarVolumeUl(); M3a, X246). */
double NectarSugarMg(double nectar_ul, const EnergyParameters& parameters);

/** \brief Volumes in the gut (µL), nectar and pollen separately (Eristalis
 *  formal model p. 23: gut filling is tracked separately for each food).
 *  Used for gut contents, partition room, food offered and food taken. */
struct GutContents {
    double nectar_ul = 0.0; ///< Nectar (µL).
    double pollen_ul = 0.0; ///< Pollen (µL).
};

/** \brief Energy in, or capacities of, the two pools (J). */
struct EnergyPools {
    double short_term_j = 0.0; ///< Short-term pool: sugar in the crop and haemolymph (J).
    double reserve_j = 0.0;    ///< Reserve pool: fat body (J).
};

/** \brief Where a credit of assimilated sugar energy went (J). The four
 *  parts add up to the credit. */
struct SugarReceipt {
    double short_term_added_j = 0.0; ///< Added to the short-term pool.
    double reserve_added_j = 0.0;    ///< Added to the reserve after the storage loss.
    double storage_loss_j = 0.0;     ///< Lost in converting the surplus to fat (1 - storage efficiency).
    double unaccepted_j = 0.0;       ///< Could not be stored: both pools full.
};

/** \brief Outcome of charging a cost to the short-term pool (J). */
struct EnergyCharge {
    double paid_j = 0.0;     ///< Paid from the short-term pool.
    double unfunded_j = 0.0; ///< Not covered: part of the day's energy deficit.
};

/** \brief One adult's energy flows for one day (Pollinator_Adult::EnergyDay()).
 *
 * Opened by OpenEnergyDay(), updated by every operation of the day and
 * returned by CloseEnergyDay(). Eristalis writes it to its energy-budget
 * output (ERISTALIS_ENERGY_BUDGET_ADULT_ID). Reserve mobilisation is an
 * internal transfer, not income, in the conservation balance. */
struct EnergyDayRecord {
    EnergyPools opening{};         ///< Pools at the start of the day (J).
    EnergyPools closing{};         ///< Pools now, or at the end of the day (J).
    GutContents opening_gut{};     ///< Gut at the start of the day (µL).
    GutContents closing_gut{};     ///< Gut now, or at the end of the day (µL).
    double nectar_fed_ul = 0.0;    ///< Nectar taken into the gut (µL).
    double pollen_fed_ul = 0.0;    ///< Pollen taken into the gut (µL).
    double nectar_assimilated_j = 0.0; ///< Energy assimilated from nectar passing on (J).
    double flight_seconds = 0.0;   ///< Time in flight (s).
    double nonflight_seconds = 0.0; ///< Time not flying (s).
    double flight_cost_j = 0.0;    ///< Flight cost (J).
    double nonflight_cost_j = 0.0; ///< Resting cost (J).
    double egg_cost_j = 0.0;       ///< Energy of the eggs laid (J).
    double reserve_mobilised_j = 0.0; ///< Fat moved to the short-term pool (J).
    double storage_loss_j = 0.0;   ///< Lost in storing surplus as fat (J).
    double unaccepted_j = 0.0;     ///< Assimilated energy the full pools could not take (J).
    double unfunded_j = 0.0;       ///< Costs not paid: today's energy deficit (J).
    int forage_visits = 0;         ///< Patch-residence calls of FeedInPatch(): Eristalis one per 15-min residence step since M2 (X245), Scripta one per day.
    int meals = 0;                 ///< Of those, the calls in which she took any food.

    /// Opening + income - costs - losses - closing (J); 0 up to rounding when energy is conserved.
    double BalanceResidualJ() const;
};

/** \brief What an adult took during one patch-residence bout
 *  (Pollinator_Adult::FeedInPatch()). */
struct PatchResidence {
    GutContents intake;   ///< Food accepted into the gut (µL).
    GutContents peak_gut; ///< Fullest gut reached (µL); Eristalis reads it for tomorrow's reproductive fill fractions.
};

/** \brief Species values of the shared patch-leaving rule (package M2, X245;
 *  user decisions D15b and D32b, X243).
 *
 * The rule is the Eristalis formal model's Eq. 19 (p. 35),
 * p_move(t, F_h) = p0 + k t / F_h: the longer an adult has fed in a patch,
 * the more likely she is to leave it, and the sooner the poorer the patch.
 * It is applied after each residence step of EnergyStepSeconds, so an adult
 * may change patch several times a day (D15b). Here F_h is written as F /
 * F_ref, so that k has the plain unit "per hour" and is the hourly rise of
 * the leaving probability on a patch of the reference food density.
 *
 * F_h of the formal model is the food attractiveness of Eq. 13-14, which
 * needs pollen preference scores that do not exist yet; F is the stand-in
 * the patch choice already uses (Deviation ERI-23): the nutrient mass per
 * m2 of the food she is seeking (nectar, plus pollen when she seeks it).
 * One static instance per species, set by its SetParameterValues(). */
struct PatchLeavingParameters {
    /// p0 of Eq. 19: chance of leaving after a step, whatever the time spent
    /// and the food (0-1).
    double base_probability = 0.0;
    /// k of Eq. 19 (per hour): rise of the leaving chance per hour spent in a
    /// patch of the reference food density.
    double time_coefficient_per_h = 0.0;
    /// F_ref (mg/m2): the food density at which k applies as given; a richer
    /// patch is left more slowly, a poorer one faster.
    double reference_food_density_mg_per_m2 = 0.0;
};

/** \brief Probability of leaving a patch after a residence step (Eq. 19).
 *
 * min(1, p0 + k x hours_in_patch x F_ref / F); 1 if the patch has no food
 * (F <= 0), so an adult never stays on an empty patch by choice.
 * \param hours_in_patch Time since she arrived in the patch (h, >= 0).
 * \param food_density_mg_per_m2 F: the food she seeks per m2 of the patch.
 * \param parameters p0, k and F_ref of the species.
 * \return Probability (0-1). */
double PatchLeavingProbability(double hours_in_patch, double food_density_mg_per_m2,
                               const PatchLeavingParameters& parameters);

/** \brief The gut, pools, day clock and day record of an adult at one
 *  moment: saved before a flight that is kept only if paid in full, and
 *  restored if it is not. */
struct EnergyDaySnapshot {
    GutContents gut;           ///< Gut contents (µL).
    EnergyPools pools;         ///< Pool contents (J).
    double seconds_used = 0.0; ///< Seconds of the day accounted for.
    EnergyDayRecord record;    ///< The day's record.
    double pollen_passed_ul = 0.0; ///< Pollen passed on and not yet taken (µL).
};

} // namespace Pollinator

/** \brief Behavioural states shared by all pollinator adults.
 *
 * Following the ALMaSS/Osmia convention, an adult's day is a state machine:
 * Step() calls the st_ method for the current state, and each st_ method
 * returns the next state. A day normally runs
 *
 *   Develop → Forage → Reproduce          (active day)
 *   Develop → Forage → Lay → Forage → ... → Reproduce
 *                                         (active day of a species with a
 *                                          laying state: Eristalis since LAY-1,
 *                                          Pieris since LAY-2)
 *   Develop → Reproduce                   (inactive day: no feeding or flight)
 *   Overwinter                            (dormant day)
 *   Overwinter → Develop → ...            (day of release from dormancy)
 *
 * The state left at the end of the day (Develop or Overwinter) is where the
 * next day starts. Species override the st_ methods; they do not override
 * Step(). Design charter rule 3, handoff X138–X140.
 *
 * Laying as its own state (user decision L-105, package LAY-1; design note
 * docs/species/laying_state_design.md): laying is not tied to the end of the
 * feeding day. Between feeding steps the species' st_Forage() tests its
 * laying gate (eggs ready, energy for the trip with the survival reserve
 * kept, the species' laying restrictions); an open gate sends her to
 * toPAS_Lay, which makes one laying trip and returns her to toPAS_Forage
 * with the time left (formal models: "foraging activity is resumed" after
 * laying, Eristalis p. 28). A species without a laying state never enters
 * toPAS_Lay and lays in st_Reproduce() as before (Scripta and Noctua; Pieris
 * until LAY-2).
 */
enum class TTypeOfPollinatorAdultState {
    toPAS_Initial,    ///< Newly created adult. Initialisation uses up one scheduler pass; the day itself runs on the next pass.
    toPAS_Overwinter, ///< Dormant (hibernating/overwintering) adult. Checks the species' release rule each day.
    toPAS_Develop,    ///< Start of an active-season day: survival, activity for the day and internal (physiological and reproductive) state.
    toPAS_Forage,     ///< Feeding and food-directed movement. Reached only on days when the adult can be active.
    toPAS_Lay,        ///< One laying trip during the day (site choice, flight, site test, clutch); returns to Forage (LAY-1).
    toPAS_Reproduce,  ///< End-of-day accounting (and egg laying for a species without a laying state). Always ends the day.
    toPAS_Die         ///< The adult dies and is removed by the population manager.
};

/** \brief Abstract base class for all pollinator adults (Eristalis, Scripta,
 *  Pieris, Noctua).
 *
 * Owns the daily state machine (Step() and the TTypeOfPollinatorAdultState
 * states), the attributes every adult has, the shared gut and two-pool
 * energy model (described above namespace Pollinator's EnergyParameters;
 * moved here from Hoverfly_Adult in M1, user decision D32a, X243) and the
 * shared pesticide exposure and response (Osmia form; packages X1-X2,
 * handoff X236-X237). Inheritance
 * is linear: TAnimal → TAnimalToxicity → Pollinator_Adult → Hoverfly_Adult /
 * Lepidoptera_Adult → species adult (design charter rule 1, amended X236:
 * TAnimalToxicity enters the line).
 *
 * Pesticides (all only with PEST_ENABLE_PESTICIDE_ENGINE on; with it off
 * nothing below runs, draws or allocates):
 *  - BeginStep(): today's farm records at her cell (overspray through
 *    OnFarmEvent()), then the daily pesticide death test of the threshold
 *    or damage model, before the day's other mortality, as in
 *    Osmia_Female::BeginStep();
 *  - the species' st_Develop() calls PesticideKillsToday() right after its
 *    background mortality, as Osmia_Female::st_Develop() does;
 *  - the species' feeding calls PesticideExposureAtFeedingSite() at each
 *    place she feeds: contact with plant surfaces, (TKTD) topical overspray
 *    and oral intake with the nectar sugar she takes.
 *
 * Energy (all four species: Eristalis and Scripta since H1-H1b, Pieris
 * since M4, Noctua since M5). A species calls, in its st_ states:
 *  - OpenGut() and OpenEnergyPools() once at creation;
 *  - OpenEnergyDay() at the start of each processed day, with the day's
 *    flight and resting powers;
 *  - FundFlight() for each flight, FeedInPatch() for each residence bout and
 *    ChargeEggEnergy() for eggs laid;
 *  - CloseEnergyDay() at the end of the day, then DeficitToleranceExceeded().
 *
 * Step() runs a whole day in one call: states follow one another until one
 * of them ends the day. This keeps each adult's sequence of random draws and
 * resource use the same as before the X140 restructuring. Osmia instead runs
 * one state per scheduler pass; switching to that would be a separate,
 * deliberate change (user decision, handoff X140).
 */
class Pollinator_Adult : public TAnimalToxicity {
public:
    /** \brief Create an adult at (x, y).
     *
     * \param x Landscape x coordinate (m).
     * \param y Landscape y coordinate (m).
     * \param landscape The ALMaSS landscape (not owned).
     * \param mass_mg Body mass at emergence (mg).
     * \param initial_state Where the first day starts: toPAS_Initial if
     *        initialisation should use up one scheduler pass, otherwise
     *        toPAS_Develop (active) or toPAS_Overwinter (dormant).
     */
    Pollinator_Adult(int x, int y, Landscape* landscape, double mass_mg,
                     TTypeOfPollinatorAdultState initial_state = TTypeOfPollinatorAdultState::toPAS_Initial);
    virtual ~Pollinator_Adult() = default;

    /** \brief Run one simulated day as a sequence of st_ states.
     *
     * Rules for ending the day, as in Osmia_Female::Step():
     *  - toPAS_Initial always returns after one transition (uses up the pass).
     *  - toPAS_Overwinter ends the day if the adult stays dormant; a release
     *    goes straight on to toPAS_Develop on the same day.
     *  - toPAS_Develop ends the day if it returns toPAS_Overwinter (dormancy
     *    entered) or toPAS_Develop (nothing more to do today).
     *  - toPAS_Forage and toPAS_Lay continue the day (Forage -> Lay ->
     *    Forage while foraging time is left; LAY-1).
     *  - toPAS_Reproduce always ends the day.
     *  - Death (toPAS_Die, or KillThis() inside any state) ends the day.
     */
    void Step() override;

    /** \brief Start of the day, before any adult steps: pesticide overspray
     *  and the daily pesticide death test (Osmia_Female::BeginStep()).
     *
     * Only with the pesticide engine on. First today's farm records at her
     * cell are passed to OnFarmEvent() (CheckManagement()): a pesticide
     * application there (product_treat) may overspray her. Then, if the
     * species uses the threshold model, she dies with probability
     * `effect_probability` if the body burden is at or above `threshold`,
     * and the burden then decays by decay_rate (test before decay since
     * X258, D27; Osmia decays first); if it uses the damage model, she
     * dies with the hourly BufferGUTS probability of yesterday's exposure
     * (__POLLINERA_TKTD, defined in this build; needs the species' TKTD
     * table, LoadSpeciesTKTDParameters()) or the GUTS-SD probability of
     * doToxicity() (without __POLLINERA_TKTD).
     * A death sets toPAS_Die, so today's Step() only removes her. It comes
     * before every other mortality of the day, as in Osmia. */
    void BeginStep() override;

    /** \brief React to one farm operation at her cell today (called by
     *  CheckManagement() from BeginStep(), engine on only).
     *
     * A pesticide application (product_treat) oversprays her with
     * probability overspray_chance: the body burden gains the application
     * on her element today (g/m2) x overspray_body_surface_m2 x
     * absorption_rate_overspray (TAnimalToxicity::doOverspray(); the old
     * body-burden overspray of Osmia_Female::OnFarmEvent(), threshold and
     * GUTS-SD models).
     * \return True for a pesticide application (later records are not
     *         examined), as Osmia. */
    bool OnFarmEvent(FarmToDo event) override;

    /// Body mass (mg) fixed at emergence. The shared code only stores it;
    /// a species may use it in its own rules (Pieris: egg mass, Eq. 6).
    double MassMilligrams() const { return m_MassMilligrams; }

    /// Current behavioural state.
    TTypeOfPollinatorAdultState CurrentAdultState() const { return m_CurrentAdultState; }

    // --- Gut and energy (shared model; M1, D32a) ---

    /// Gut (crop) volume (µL).
    double GutVolumeUl() const { return m_GutVolumeUl; }
    /// Nectar partition of the gut: max_nectar_fraction x volume (µL).
    double MaximumNectarUl() const { return m_MaximumNectarUl; }
    /// Pollen partition of the gut: max_pollen_fraction x volume (µL).
    double MaximumPollenUl() const { return m_MaximumPollenUl; }
    /// Gut contents now (µL): the one gut, carried from day to day.
    const Pollinator::GutContents& GutContents() const { return m_Gut; }
    /// Energy in her two pools now (J).
    const Pollinator::EnergyPools& Energy() const { return m_Energy; }
    /// Capacities of her two pools (J).
    const Pollinator::EnergyPools& EnergyCapacities() const { return m_EnergyCapacities; }
    /// Energy she could not pay over her life (J).
    double CumulativeUnfundedEnergyJ() const { return m_CumulativeUnfundedEnergyJ; }
    /// True from OpenEnergyDay() to CloseEnergyDay().
    bool EnergyDayOpen() const { return m_EnergyDayOpen; }
    /// Today's energy record so far (the last day's after CloseEnergyDay()).
    const Pollinator::EnergyDayRecord& EnergyDay() const { return m_EnergyDay; }
    /// Today's flight power (W), set by OpenEnergyDay().
    double FlightPowerTodayW() const { return m_FlightPowerTodayW; }
    /// Today's resting (non-flight) power (W), set by OpenEnergyDay().
    double RestingPowerTodayW() const { return m_RestingPowerTodayW; }

    // --- Active-time clock of the day (LAY-1, user decision L-105) ---

    /// Foraging time she was given today (s): OpenActiveTime(); 0 before.
    double ActiveSecondsToday() const { return m_ActiveSecondsToday; }
    /// Foraging time left today (s): feeding steps and flights draw on it.
    double ActiveSecondsRemaining() const { return std::max(0.0, m_ActiveSecondsToday - m_ActiveSecondsUsedToday); }
    /// Seconds flown today on the clock (FundTimedFlight()); output only.
    double FlightSecondsToday() const { return m_FlightSecondsToday; }

    /** \brief Load the species' TKTD table for the damage model (package X3,
     *  handoff X237 item 1).
     *
     * Called by each species adult's SetParameterValues() once its pesticide
     * values are set, before any of its animals exists (the managers call
     * SetParameterValues() in their constructors, single-threaded). Only
     * under __POLLINERA_TKTD, with the pesticide engine on and the species'
     * damage model on: then TAnimalToxicity::LoadTKTDParams() reads
     * `tktd_ecags_file` (the species' copy of the Osmia inputs) into the
     * shared TKTD table, as InitTKTDParams() does for Osmia from the
     * landscape's JSON. Otherwise nothing is read, so a run that does not use
     * the damage model needs no TKTD file. A run holds one TKTD table: the
     * first species to load it sets it.
     * \param p The species' pesticide values.
     * \param species Species name for the messages. */
    static void LoadSpeciesTKTDParameters(const Pollinator::PesticideParameters& p, const char* species);

protected:
    /** \brief First pass after creation. The default goes to toPAS_Develop.
     *  \return The state in which the first day starts (next pass). */
    virtual TTypeOfPollinatorAdultState st_Initial() { return TTypeOfPollinatorAdultState::toPAS_Develop; }

    /** \brief One dormant day: apply the species' release rule.
     *
     * The default has no dormancy and releases immediately.
     * \return toPAS_Overwinter to stay dormant (ends the day), or
     * toPAS_Develop if released (the day continues).
     */
    virtual TTypeOfPollinatorAdultState st_Overwinter() { return TTypeOfPollinatorAdultState::toPAS_Develop; }

    /** \brief Start of an active-season day: survival, today's activity and
     *  internal state (e.g. reproductive physiology, gut, energy reserves).
     *
     * \return toPAS_Die if the adult dies; toPAS_Overwinter if it enters
     * dormancy (ends the day); toPAS_Forage if it can be active today;
     * toPAS_Reproduce if it cannot (no feeding or flight today).
     */
    virtual TTypeOfPollinatorAdultState st_Develop() = 0;

    /** \brief Feeding and food-directed movement on an active day.
     *  \return Normally toPAS_Reproduce; toPAS_Lay when a species with a
     *  laying state (Eristalis since LAY-1, Pieris since LAY-2) leaves to lay; toPAS_Die if the
     *  adult dies. */
    virtual TTypeOfPollinatorAdultState st_Forage() = 0;

    /** \brief One laying trip during the day (LAY-1, user decision L-105).
     *
     * Entered from st_Forage() when the species' laying gate opens. The
     * species chooses a site, flies there on the day's clock, tests the site
     * and lays or not, then returns her to feeding. The default is for a
     * species without a laying state, which never enters toPAS_Lay: reaching
     * it is a programming error and stops the run.
     * \return toPAS_Forage (feeding resumes with the time left), or toPAS_Die. */
    virtual TTypeOfPollinatorAdultState st_Lay();

    /** \brief Egg laying, other movement and end-of-day accounting.
     *
     * Always ends the day.
     * \return The state in which the next day starts (toPAS_Develop), or
     * toPAS_Die if the adult died (e.g. from an energy deficit).
     */
    virtual TTypeOfPollinatorAdultState st_Reproduce() = 0;

    /// Death: remove the adult (the population manager deletes it).
    virtual void st_Dying() { KillThis(); }

    /// Mark today's step complete for the scheduler.
    void FinishStep();

    // --- Gut and energy (shared model; M1, D32a) ---

    /** \brief Give the adult an empty gut of the given volume and the
     *  species' energy values. Called once, at creation, by the species
     *  (through Hoverfly_Adult for Eristalis and Scripta; Pieris and Noctua
     *  from M4, M5). Every other gut and energy member needs it first.
     *
     * \param gut_volume_ul Her gut (crop) volume (µL), from her mass by the
     *        species' own rule (Eristalis Eq. 11; Scripta allometry).
     * \param energy_parameters The species' static parameter set (held by
     *        reference; it must outlive the adult).
     * \throws std::invalid_argument if the gut volume is not positive or a
     *         partition fraction lies outside 0-1.
     *
     * The pools are empty until the species opens them (OpenEnergyPools()). */
    void OpenGut(double gut_volume_ul, const Pollinator::EnergyParameters& energy_parameters);
    /// The species values in use.
    const Pollinator::EnergyParameters& SpeciesEnergyParameters() const { return *m_SpeciesEnergyParameters; }

    /// Nectar passing on per second (µL/s): the nectar partition over the
    /// gut turnover time.
    double NectarTurnoverUlPerSecond() const;
    /// Pollen passing on per second (µL/s): the pollen partition over the
    /// gut turnover time.
    double PollenTurnoverUlPerSecond() const;
    /** \brief Volumes that would pass on from the gut in `seconds` at the
     *  turnover rates, never more than it holds (µL). Changes nothing. */
    Pollinator::GutContents GutPassage(double seconds) const;
    /** \brief Most food the gut can take while she stays `seconds` in a
     *  patch: the room in each partition now plus what passes on meanwhile
     *  (µL). An upper bound for patch-resident feeding (X126-X127), not the
     *  formal model's food-acquisition rate (Eq. 12; Deviation ERI-18). */
    Pollinator::GutContents GutRoom(double seconds) const;
    /// Energy assimilated from `nectar_ul` of nectar at the species values (J).
    double NectarEnergyJ(double nectar_ul) const
    {
        return Pollinator::NectarEnergyJ(nectar_ul, *m_SpeciesEnergyParameters);
    }

    /** \brief Set the pool capacities and opening energy (J). Called once,
     *  at creation, by the species (capacities and opening values are
     *  species values: fixed Cfg values in Eristalis, allometry at her mass
     *  in Scripta). Each opening value must lie within its capacity. */
    void OpenEnergyPools(const Pollinator::EnergyPools& capacities,
                         const Pollinator::EnergyPools& initial);

    /** \brief Start a new 24 h day: no second of it is yet paid for, and the
     *  day's record opens on her pools and gut as they stand.
     *
     * The gut is not reset: what is left in it keeps passing on (H1b, X234).
     * \param flight_power_w Today's flight power (W): Eristalis a fixed rate
     *        (Sotavalta & Laulajainen 1961); Scripta Eq. 20 at her mass.
     * \param resting_power_w Today's resting power (W): Eristalis the fitted
     *        tenax curve at today's temperature; Scripta Eq. 18 at her mass. */
    void OpenEnergyDay(double flight_power_w, double resting_power_w);
    /// Seconds of today not yet paid for (86,400 - used).
    double EnergySecondsRemaining() const { return 86400.0 - m_SecondsUsedToday; }
    /** \brief Energy she needs to pay for the rest of the day at today's
     *  resting power and refill both pools (J; X127). Never negative. */
    double EnergyToRefillJ() const;
    /** \brief Nectar she seeks in a residence bout of `seconds` (µL): what
     *  refills both pools after paying for the rest of the day
     *  (EnergyToRefillJ()), but no more than the gut can take in the bout
     *  (GutRoom()). The X127 nectar demand (Deviation ERI-17). */
    double NectarDemandUl(double seconds) const;
    /** \brief Feed in one patch for `seconds`, topping up the gut as it
     *  empties, and pay the resting cost meanwhile (X126-X127).
     *
     * The adult has already removed `available` from the patch. The gut is
     * topped up from it at the start and after each step of at most
     * EnergyStepSeconds, each food to its partition maximum; the resting
     * cost of each step is paid with fat mobilised first if needed.
     * \pre The day is open and `seconds` lies within EnergySecondsRemaining().
     * \return The food taken and the fullest gut reached. */
    Pollinator::PatchResidence FeedInPatch(double seconds, Pollinator::GutContents available);
    /** \brief Try a flight of `seconds` at today's flight power, keeping the
     *  survival reserve.
     *
     * The flight is paid in steps with fat mobilised before each. It is
     * abandoned if any of its cost is left unpaid, if it is longer than the
     * rest of the day (X127), or if afterwards her pools and the nectar
     * energy in her gut would no longer pay the rest of her 24 h day at
     * resting power: she does not fly if the flight could make her starve
     * (survival reserve, user decisions D15a and D15c, X243; M2, X245). An
     * abandoned flight leaves her gut, pools, clock and day record as before,
     * and the caller must not move her. Every flight of every species goes
     * through here (feeding moves, laying-site and hibernation-site search,
     * displacement).
     * \return True if the flight is paid in full (the caller moves her). */
    bool FundFlight(double seconds);
    /** \brief Energy she still has to call on today (J): both pools plus the
     *  energy of the nectar in her gut (Pollinator_Adult::NectarEnergyJ()). */
    double EnergyAvailableJ() const;
    /** \brief Energy the rest of her 24 h day costs at resting power (J):
     *  the survival reserve a flight must leave (D15a). */
    double SurvivalReserveJ() const;

    // --- Active-time clock of the day (LAY-1, user decision L-105) ---
    //
    // One clock per day for the time she spends foraging: feeding steps,
    // flights (distance / her speed) and any laying handling time are taken
    // from it, so a long flight leaves less time to feed. It replaces a
    // separate daily flight-distance cap (Eristalis Eq. 18, Deviation
    // ERI-41). The species opens it in st_Develop() with its own foraging
    // time; a species that never opens it is unaffected (Eristalis and
    // Pieris open it; Scripta and Noctua do not). The 24 h energy clock (EnergySecondsRemaining()) is
    // separate: every second of the day is still paid for.

    /** \brief Open today's clock with `seconds` of foraging time (s, 0 on an
     *  inactive day); today's flight time is reset. */
    void OpenActiveTime(double seconds);
    /** \brief Take `seconds` of the day's foraging time (a feeding step or
     *  a laying handling time). \pre seconds <= ActiveSecondsRemaining() (to rounding). */
    void UseActiveSeconds(double seconds);
    /** \brief A flight of `seconds` on the day's clock: made only if it fits
     *  in the foraging time left and FundFlight() pays it with the survival
     *  reserve kept; its seconds are then taken from the clock and counted as
     *  flight time.
     * \return True if the flight is made (the caller moves her). */
    bool FundTimedFlight(double seconds);
    /** \brief Energy gate of a laying trip (LAY-1; user decision 13 November
     *  2026): after a flight of `flight_seconds` at today's flight power, her
     *  pools (short-term and fat; gut nectar not counted) would still cover
     *  the rest of her 24 h day and night at resting power (the survival
     *  reserve of FundFlight(), D15a, tested before she sets out). No change
     *  to her state. */
    bool LayingTripAffordable(double flight_seconds) const;

    /** \brief Charge the energy of `eggs` laid eggs (egg_energy_j each, J).
     *
     *  The short-term pool pays first; the part it cannot pay is mobilised
     *  from the fat reserve beforehand (MobiliseReserveJ(), as for flight
     *  and rest), and only what neither pool can pay is unfunded (added to
     *  the day's unpaid energy and so to her lifetime deficit). Fat
     *  mobilisation for eggs since PI-29 (user decision 11 November 2026;
     *  before, eggs were charged to the short-term pool alone, PI-28). */
    void ChargeEggEnergy(int eggs);
    /** \brief Close today's account: pay the rest of the day at resting
     *  power (in steps, fat mobilised before each) and add the day's unpaid
     *  energy to her lifetime deficit. The gut and pools carry over to
     *  tomorrow. The caller then tests DeficitToleranceExceeded().
     * \return The day's record. */
    const Pollinator::EnergyDayRecord& CloseEnergyDay();
    /// True once her lifetime deficit exceeds the species' tolerance: she
    /// dies of starvation (X127; Deviation ERI-19, SCR-17).
    bool DeficitToleranceExceeded() const;
    /** \brief Pollen that has passed on through her gut since the last call
     *  (µL), and reset it to zero. A species that digests pollen into a
     *  reserve takes it here (Scripta: her pollen reserve for egg maturation,
     *  M3b, X250); a species that does not call it is unaffected. */
    double TakePassedPollenUl();

    // --- Pesticides (Osmia form; X1-X2, handoff X236-X237) ---

    /** \brief The species' pesticide values (a static of the species adult,
     *  set by its SetParameterValues() from its own Cfg keys). */
    virtual const Pollinator::PesticideParameters& SpeciesPesticideParameters() const = 0;

    /** \brief Pesticide exposure at a place where she feeds: contact with
     *  the plant surfaces, (TKTD) topical overspray and oral intake with the
     *  nectar she takes, in that order (Osmia_Female::st_ReproductiveBehaviour()).
     *
     * Engine off: returns at once (no draw, no landscape read). Engine on:
     *  - contact: the plant-surface residue at (x, y) (g/m2) x
     *    contact_body_surface_m2 x absorption_rate_contact joins the body
     *    burden (TAnimalToxicity::doContact()); under TKTD it is also
     *    today's contact dose, spread over her active hours;
     *  - topical (TKTD only): if her element was sprayed today, one draw a
     *    day against overspray_chance; the dose is the application (g/m2,
     *    as mg) x overspray_body_surface_m2;
     *  - oral: the nectar residue at (x, y) (g/m2) x the flower area whose
     *    sugar she took (nectar_sugar_mg / the element's sugar per m2, as
     *    Osmia's "squares needed") joins the body burden, and likewise the
     *    pollen residue x the flower area whose pollen she ate (hoverflies;
     *    pollen_mg / the element's pollen nutrient per m2; user decision D21,
     *    X243; X258); under TKTD the oral exposure is the day's dose over the
     *    food mass eaten at this visit, nectar and pollen together (mg/mg).
     * \param x, y Her feeding cell.
     * \param nectar_sugar_mg Sugar taken from the landscape's nectar here
     *        (mg; the landscape's nectar quality unit); 0 for contact only.
     * \param pollen_mg Pollen nutrient taken here (mg; the landscape's pollen
     *        quality unit); 0 for the Lepidoptera, which take no pollen. */
    void PesticideExposureAtFeedingSite(int x, int y, double nectar_sugar_mg, double pollen_mg = 0.0);

    /** \brief The day's second pesticide death draw, after the species'
     *  background mortality (Osmia_Female::st_Develop()).
     *
     * Engine on only: one draw against supplyPestMortality(), the GUTS-SD
     * probability last set by doToxicity() in BeginStep(). It stays 0 under
     * the threshold model and under the TKTD build (doToxicity() is not
     * called), where the draw cannot kill. Without __POLLINERA_TKTD the
     * GUTS-SD damage model is therefore applied twice a day (BeginStep() and
     * here), as in Osmia; see handoff X237. Calls RecordPesticideDeath() on
     * a death.
     * \return True if she dies of pesticide today (the caller returns
     *         toPAS_Die). */
    bool PesticideKillsToday();

    /** \brief Count a pesticide death in the species' own output (default:
     *  the species counts no adult causes of death). Called once per death,
     *  by BeginStep() or PesticideKillsToday(). */
    virtual void RecordPesticideDeath() {}

    /// True when the pesticide engine runs (PEST_ENABLE_PESTICIDE_ENGINE).
    static bool PesticideEngineOn();

#ifdef __POLLINERA_TKTD
    /** \brief TKTD only: the hours (0-23) of today in which she can be
     *  exposed, written to a_hours (24 flags).
     *
     * Osmia flags the daylight hours open to flight (sunrise to sunset,
     * temperature, wind and rain limits; Osmia_Population_Manager::
     * CalForageHours()). The default here flags sunrise to sunset only, for
     * the day-active adults (Eristalis, Scripta, Pieris); Noctua, which is
     * nocturnal, overrides it with its night flight hours (package X3,
     * handoff X239). The sunrise-to-sunset default is provisional (handoff
     * X237, item 2): it does not apply the species' flight weather limits.
     * [Unsupported by literature] */
    virtual void PesticideActiveHoursToday(bool a_hours[24]) const;
#endif

    TTypeOfPollinatorAdultState m_CurrentAdultState; ///< Current behavioural state; persists between days (Develop or Overwinter at day start).
    double m_MassMilligrams; ///< Body mass (mg) set at emergence.

private:
    // --- Gut and energy (shared model; M1, D32a) ---

    /// Store assimilated sugar energy (J): the short-term pool is filled
    /// first; the surplus goes to the reserve at the storage efficiency;
    /// what neither pool can take is unaccepted.
    Pollinator::SugarReceipt CreditAssimilatedJ(double assimilated_j);
    /// Move up to `requested_j` from the reserve into the short-term pool,
    /// as far as the short-term pool has room. \return Joules moved.
    double MobiliseReserveJ(double requested_j);
    /// Charge a cost (J) to the short-term pool; the part it cannot pay is
    /// unfunded. The reserve is never spent implicitly.
    Pollinator::EnergyCharge ChargeJ(double required_j);
    /// Cost (J) of the next `seconds` of flight or rest that nectar passing
    /// on in that time will not cover.
    double ExpectedNetEnergyCostJ(double seconds, bool flying) const;
    /// Pay for `seconds` (at most one step) of flight or rest while the gut
    /// turns over, netting passing sugar against cost (X127); updates the
    /// day record.
    void AdvanceEnergyInterval(double seconds, bool flying);
    /// Pay a stretch of the day in steps of at most EnergyStepSeconds,
    /// mobilising before each step the fat it needs (X174 fix; H1b).
    void PayEnergySeconds(double seconds, bool flying);
    /// Put food in the gut, each held at its partition maximum (µL); the
    /// day record is updated. \return The volumes accepted (µL).
    Pollinator::GutContents FeedGut(Pollinator::GutContents offered);
    /// The gut, pools, clock and day record now (for a flight trial).
    Pollinator::EnergyDaySnapshot SaveEnergyDay() const;
    /// Return the gut, pools, clock and day record to a saved state.
    void RestoreEnergyDay(const Pollinator::EnergyDaySnapshot& snapshot);

    /// The species' values (static in the species class; not owned); set by OpenGut().
    const Pollinator::EnergyParameters* m_SpeciesEnergyParameters = nullptr;
    double m_GutVolumeUl = 0.0;              ///< Gut volume (µL), fixed at creation.
    double m_MaximumNectarUl = 0.0;          ///< Nectar partition (µL), fixed at creation.
    double m_MaximumPollenUl = 0.0;          ///< Pollen partition (µL), fixed at creation.
    Pollinator::GutContents m_Gut;           ///< Gut contents (µL); carried over between days.
    double m_PollenPassedUl = 0.0;           ///< Pollen passed on and not yet taken (µL; TakePassedPollenUl()).
    Pollinator::EnergyPools m_EnergyCapacities; ///< Pool capacities (J), fixed at creation.
    Pollinator::EnergyPools m_Energy;        ///< Pool contents (J); carried over between days.
    double m_SecondsUsedToday = 0.0;         ///< Seconds of today already paid for.
    double m_FlightPowerTodayW = 0.0;        ///< Today's flight power (W).
    double m_RestingPowerTodayW = 0.0;       ///< Today's resting (non-flight) power (W).
    bool m_EnergyDayOpen = false;            ///< Between OpenEnergyDay() and CloseEnergyDay().
    Pollinator::EnergyDayRecord m_EnergyDay; ///< Today's energy record.
    double m_CumulativeUnfundedEnergyJ = 0.0; ///< Lifetime unpaid energy (J).
    double m_ActiveSecondsToday = 0.0;       ///< Foraging time opened today (s; LAY-1).
    double m_ActiveSecondsUsedToday = 0.0;   ///< Foraging time used today (s; LAY-1).
    double m_FlightSecondsToday = 0.0;       ///< Flight time on today's clock (s; LAY-1).

    /// Pesticide from contact with the plant surfaces at (x, y) (engine on).
    void TakePesticideContact(int x, int y);
    /// Pesticide in the nectar whose sugar (mg) and the pollen whose nutrient
    /// (mg) she took at (x, y) (engine on).
    void TakePesticideWithFood(int x, int y, double nectar_sugar_mg, double pollen_mg);
    /// She dies of pesticide today: toPAS_Die and one RecordPesticideDeath().
    void DieOfPesticide();
#ifdef __POLLINERA_TKTD
    /// TKTD topical overspray in an element sprayed today (Osmia DoTopicalOverspray()).
    void TakeTopicalOverspray(int x, int y);
    /// Hours of the last feeding day in which today's exposure applies; set
    /// at each feeding site, used and cleared by the next BeginStep().
    bool m_PesticideActiveHours[24] = { false };
    /// Day (g_date->Date()) of her overspray roll: at most one a day.
    long m_TopicalCheckDay = -1;
#endif
};

/** \file Pollinator_Adult.cpp
 * \brief The shared pollinator adult: daily state machine (Step()),
 * pesticide exposure and response (Osmia form), and the gut and two-pool
 * energy model with the patch-leaving rule (see Pollinator_Adult.h).
 *
 * Random draws made here (ALMaSS stream, g_rand_uni_fnc()): only the
 * pesticide draws, and only with the pesticide engine on (the TKTD
 * parameter draw at creation, BeginStep(), PesticideKillsToday(), the TKTD
 * overspray roll). The gut and energy model is deterministic.
 */
#include "Pollinator_Adult.h"

#include "../BatchALMaSS/ALMaSS_Random.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstdlib>
#include <stdexcept>

// Pesticide engine switch and number of pesticides (eCAGs) in the run
// (Landscape/pesticide.cpp; X236).
extern CfgBool l_pest_enable_pesticide_engine;
extern int g_pest_NoPPPs;

Pollinator_Adult::Pollinator_Adult(int x, int y, Landscape* landscape, double mass_mg,
                                   TTypeOfPollinatorAdultState initial_state)
    : TAnimalToxicity(x, y, landscape), m_CurrentAdultState(initial_state), m_MassMilligrams(mass_mg)
{
#ifdef __POLLINERA_TKTD
    // Her own TKTD parameters (one posterior sample per pesticide when
    // samples are loaded), as Osmia_Female::ReInit(). No-op unless the TKTD
    // table is loaded.
    if (l_pest_enable_pesticide_engine.value()) drawTKTDParameters();
#endif
}

void Pollinator_Adult::Step()
{
    if (m_StepDone || m_CurrentStateNo == -1) return;
    // A whole day runs in this call (X140). Each st_ method returns the next
    // state; the loop stops when a state ends the day or the adult dies
    // (KillThis() sets m_StepDone).
    while (!m_StepDone) {
        switch (m_CurrentAdultState) {
        case TTypeOfPollinatorAdultState::toPAS_Initial:
            // Initialisation uses up this scheduler pass; the day runs next pass.
            m_CurrentAdultState = st_Initial();
            return;
        case TTypeOfPollinatorAdultState::toPAS_Overwinter:
            m_CurrentAdultState = st_Overwinter();
            // Still dormant: nothing more today. Released: carry on today.
            if (m_CurrentAdultState == TTypeOfPollinatorAdultState::toPAS_Overwinter) FinishStep();
            break;
        case TTypeOfPollinatorAdultState::toPAS_Develop:
            m_CurrentAdultState = st_Develop();
            // Entering dormancy, or no further action, ends the day.
            if (m_CurrentAdultState == TTypeOfPollinatorAdultState::toPAS_Overwinter
                || m_CurrentAdultState == TTypeOfPollinatorAdultState::toPAS_Develop) FinishStep();
            break;
        case TTypeOfPollinatorAdultState::toPAS_Forage:
            m_CurrentAdultState = st_Forage();
            break;
        case TTypeOfPollinatorAdultState::toPAS_Lay:
            // One laying trip; feeding resumes with the time left (LAY-1).
            m_CurrentAdultState = st_Lay();
            break;
        case TTypeOfPollinatorAdultState::toPAS_Reproduce:
            m_CurrentAdultState = st_Reproduce();
            FinishStep();
            break;
        case TTypeOfPollinatorAdultState::toPAS_Die:
            st_Dying();
            break;
        default:
            m_OurLandscape->Warn("Pollinator_Adult::Step()", "unknown state - default");
            std::exit(1);
        }
    }
}

void Pollinator_Adult::FinishStep()
{
    m_StepDone = true;
}

TTypeOfPollinatorAdultState Pollinator_Adult::st_Lay()
{
    // Only a species with a laying state may enter toPAS_Lay (LAY-1).
    m_OurLandscape->Warn("Pollinator_Adult::st_Lay()", "laying state not provided by this species");
    std::exit(1);
}

// ============================================================================
// Pesticides (Osmia form; packages X1-X2, handoff X236-X237)
// ============================================================================

void Pollinator_Adult::BeginStep()
{
    // With the engine off (every scenario so far) nothing happens: no farm
    // records are read and no draw is made, so outputs are unchanged.
    if (!l_pest_enable_pesticide_engine.value()) return;
    // Today's farm operations at her cell: a pesticide application oversprays
    // her (OnFarmEvent()). Osmia_Female::BeginStep() does this first.
    CheckManagement();
    const Pollinator::PesticideParameters& p = SpeciesPesticideParameters();
    // Threshold model (Osmia OSMIA_FEMALE_THRESHOLD_BASED_PESTICIDE_RESPONSE):
    // a body burden at or above the threshold kills with the daily effect
    // probability ("<=" as in Osmia), then the burden decays by the daily
    // factor. Osmia decays first; with the default decay 0 (the fraction
    // kept, X241) the burden was then always cleared before the test, so the
    // threshold model could never kill. The test now sees yesterday's
    // exposure (user decision D27, X243; X258).
    // Deviation ERI-38: threshold test before the daily breakdown, not after as Osmia (D27, X258).
    // Deviation NOC-28: the same order for Noctua (D27, X258).
    // Deviation PIE-15: the same order for Pieris (D27, X258).
    // Deviation SCR-33: the same order for Scripta (D27, X258).
    if (p.threshold_based_response) {
        if (supplyTotalPesticide() >= p.threshold && g_rand_uni_fnc() <= p.effect_probability) {
            DieOfPesticide();
        }
        doDecay(p.decay_rate);
    }
    // Damage model (Osmia OSMIA_FEMALE_DAMAGE_BASED_PESTICIDE_RESPONSE).
    if (p.damage_based_response) {
#ifdef __POLLINERA_TKTD
        // Hourly BufferGUTS for the exposure picked up at yesterday's feeding
        // sites, in the hours she was active then (Osmia uses the manager's
        // hourly flags of yesterday). The species' TKTD table is loaded at
        // set-up (LoadSpeciesTKTDParameters(); package X3); without it no
        // species parameters exist and the test is skipped (handoff X237).
        if (s_tktd_loaded
            && g_rand_uni_fnc() <= calMortalityHourlyBufferBased(m_PesticideActiveHours)) {
            DieOfPesticide();
        }
        std::fill(std::begin(m_PesticideActiveHours), std::end(m_PesticideActiveHours), false);
#else
        // GUTS-SD (Ashauer 2015) on the decayed body burden: the probability
        // of dying today from the hazard of yesterday and today.
        if (g_rand_uni_fnc() <= doToxicity(p.decay_rate)) {
            DieOfPesticide();
        }
#endif
    }
}

bool Pollinator_Adult::OnFarmEvent(const FarmToDo event)
{
    // Only a pesticide application, and only with the engine on (BeginStep()
    // calls CheckManagement() only then). The old body-burden overspray of
    // Osmia_Female::OnFarmEvent(): one draw against the overspray chance
    // (TAnimalToxicity::doOverspray()), dose = today's application on her
    // element x exposed body surface x absorption.
    if (event != product_treat || !l_pest_enable_pesticide_engine.value()) return false;
    const Pollinator::PesticideParameters& p = SpeciesPesticideParameters();
    doOverspray(p.overspray_body_surface_m2, p.overspray_chance, p.absorption_rate_overspray);
    return true;
}

void Pollinator_Adult::PesticideExposureAtFeedingSite(const int x, const int y, const double nectar_sugar_mg,
                                                      const double pollen_mg)
{
    if (!l_pest_enable_pesticide_engine.value()) return;
#ifdef __POLLINERA_TKTD
    // Today's exposure applies in her active hours (used by the next
    // BeginStep()).
    PesticideActiveHoursToday(m_PesticideActiveHours);
#endif
    // Osmia order: contact, topical overspray, then the food eaten.
    TakePesticideContact(x, y);
#ifdef __POLLINERA_TKTD
    TakeTopicalOverspray(x, y);
#endif
    TakePesticideWithFood(x, y, nectar_sugar_mg, pollen_mg);
}

bool Pollinator_Adult::PesticideKillsToday()
{
    // Osmia_Female::st_Develop(): after background mortality, one draw
    // against the GUTS-SD probability set by today's BeginStep() (0 unless
    // the damage model ran).
    if (!l_pest_enable_pesticide_engine.value()) return false;
    if (g_rand_uni_fnc() < supplyPestMortality()) {
        RecordPesticideDeath();
        return true;
    }
    return false;
}

bool Pollinator_Adult::PesticideEngineOn()
{
    return l_pest_enable_pesticide_engine.value();
}

void Pollinator_Adult::LoadSpeciesTKTDParameters(const Pollinator::PesticideParameters& p, const char* species)
{
#ifdef __POLLINERA_TKTD
    // Only the damage model uses the TKTD table, and only with the engine on
    // (as Osmia, whose table is loaded only with the engine on). With either
    // off nothing is read, so outputs and inputs are unchanged.
    if (!l_pest_enable_pesticide_engine.value() || !p.damage_based_response) return;
    TAnimalToxicity::LoadTKTDParams(p.tktd_ecags_file, p.tktd_parameter_samples_on, species);
#else
    (void)p;
    (void)species;
#endif
}

void Pollinator_Adult::DieOfPesticide()
{
    // Both daily models may kill on the same day; count the death once.
    if (m_CurrentAdultState == TTypeOfPollinatorAdultState::toPAS_Die) return;
    m_CurrentAdultState = TTypeOfPollinatorAdultState::toPAS_Die;
    RecordPesticideDeath();
}

void Pollinator_Adult::TakePesticideContact(const int x, const int y)
{
    const Pollinator::PesticideParameters& p = SpeciesPesticideParameters();
    // Body burden: plant-surface residue (g/m2) x contact surface (m2) x
    // absorption (Osmia_Female::DoPesticideContact()).
    doContact(p.contact_body_surface_m2, p.absorption_rate_contact, x, y);
#ifdef __POLLINERA_TKTD
    if (!p.surface_contact_exposure_on) return;
    // TKTD contact dose per active hour: the residue spread over her active
    // hours x the contact surface; the engine gives g/m2, the TKTD weights
    // expect mg, hence x1000 (as Osmia).
    const int active_hours = static_cast<int>(std::count(
        std::begin(m_PesticideActiveHours), std::end(m_PesticideActiveHours), true));
    if (active_hours <= 0) return;
    for (int i = 0; i < g_pest_NoPPPs; ++i) {
        const double surface_residue = m_OurLandscape->SupplyPesticidePlantSurface(x, y, i);
        if (surface_residue <= 0.0) continue;
        setContactExposure(i, surface_residue * 1000.0 / active_hours * p.contact_body_surface_m2);
    }
#endif
}

void Pollinator_Adult::TakePesticideWithFood(const int x, const int y, const double nectar_sugar_mg,
                                             const double pollen_mg)
{
    // The flower area whose food she took (m2): her sugar over the element's
    // sugar per m2 (Osmia: daily sugar / nectar quality, "squares needed"),
    // and her pollen nutrient over the element's pollen nutrient per m2. The
    // food mass eaten is that area x the element's nectar (Osmia
    // nectar_mg_taken) or pollen per m2.
    double nectar_area_m2 = 0.0, pollen_area_m2 = 0.0, food_mg = 0.0;
    if (nectar_sugar_mg > 0.0) {
        const PollenNectarData nectar = m_OurLandscape->SupplyNectar(x, y);
        if (nectar.m_quality > 0.0) {
            nectar_area_m2 = nectar_sugar_mg / nectar.m_quality;
            food_mg += nectar_area_m2 * nectar.m_quantity;
        }
    }
    // Pollen eaten by hoverfly adults (Eristalis and Scripta formal models:
    // oral intake with the food eaten; user decision D21, X243; X258). Osmia
    // adults take no pollen themselves (it goes into the provision).
    if (pollen_mg > 0.0) {
        const PollenNectarData pollen = m_OurLandscape->SupplyPollen(x, y);
        if (pollen.m_quality > 0.0) {
            pollen_area_m2 = pollen_mg / pollen.m_quality;
            food_mg += pollen_area_m2 * pollen.m_quantity;
        }
    }
    if (!(nectar_area_m2 > 0.0) && !(pollen_area_m2 > 0.0)) return;
#ifdef __POLLINERA_TKTD
    const bool oral_exposure = SpeciesPesticideParameters().intake_exposure_on && food_mg > 0.0;
#endif
    for (int i = 0; i < g_pest_NoPPPs; ++i) {
        // Residue in the nectar and the pollen (g/m2) x area = grams of each
        // pesticide eaten.
        const double dose_g = m_OurLandscape->SupplyPesticideNectar(x, y, i) * nectar_area_m2
            + (pollen_area_m2 > 0.0 ? m_OurLandscape->SupplyPesticidePollen(x, y, i) * pollen_area_m2 : 0.0);
        if (dose_g <= 0.0) continue;
        addPesticide(dose_g, i);
#ifdef __POLLINERA_TKTD
        // Oral exposure = concentration in her food (mg a.i. per mg food).
        if (oral_exposure) setOralExposure(i, dose_g * 1000.0 / food_mg);
#endif
    }
}

#ifdef __POLLINERA_TKTD
void Pollinator_Adult::TakeTopicalOverspray(const int x, const int y)
{
    // Osmia_Female::DoTopicalOverspray(): she flies in an element sprayed
    // today; she is there while the sprayer passes with probability
    // overspray_chance, rolled once a day; the dose is today's application
    // (g/m2 -> mg/m2) x the exposed body surface, the whole dose at once.
    const Pollinator::PesticideParameters& p = SpeciesPesticideParameters();
    if (!p.topical_exposure_on) return;
    if (std::none_of(std::begin(m_PesticideActiveHours), std::end(m_PesticideActiveHours),
                     [](bool active) { return active; })) return;
    const std::vector<double>& applied = m_OurLandscape->SupplyDailyPesticide(x, y);
    if (std::none_of(applied.begin(), applied.end(), [](double a) { return a > 0.0; })) return;
    const long today = g_date->Date();
    if (m_TopicalCheckDay == today) return; // already rolled today
    m_TopicalCheckDay = today;
    if (g_rand_uni_fnc() >= p.overspray_chance) return; // not there when it was sprayed
    for (int i = 0; i < static_cast<int>(applied.size()); ++i) {
        if (applied[i] <= 0.0) continue;
        setTopicalExposure(i, applied[i] * 1000.0 * p.overspray_body_surface_m2);
    }
}

void Pollinator_Adult::PesticideActiveHoursToday(bool a_hours[24]) const
{
    // Default: the daylight hours, sunrise to sunset inclusive, the frame of
    // Osmia's CalForageHours() without its weather limits (provisional,
    // handoff X237 item 2; Noctua overrides it with its night flight hours,
    // X239). [Unsupported by literature]
    std::fill(a_hours, a_hours + 24, false);
    const int sunrise = g_date->SunRiseTime() / 60;
    const int sunset = g_date->SunSetTime() / 60;
    for (int hour = std::max(0, sunrise); hour <= std::min(23, sunset); ++hour) a_hours[hour] = true;
}
#endif

// ============================================================================
// Shared gut and two-pool energy model (H1, X233; H1b, X234; moved here from
// Hoverfly_Adult in M1, X244, user decision D32a, X243). Merges the shared
// gut (Hoverfly/HoverflyGut, X134), the two-pool accounting
// (core/code/common/TwoPoolEnergyStores.h, X127-X128), the Eristalis daily
// ledger (X127) and the Scripta copy (X173). Every rule of the model is in
// the Eristalis form, except the payment of every stretch in 15-minute
// steps, which is the Scripta X174 fix for a defect of the shared model (fat
// moves only up to the short-term capacity). The arithmetic is unchanged by
// the move (M1).
// ============================================================================

namespace {

/// Check that the pools are within their capacities (debug builds).
void AssertValidPools(const Pollinator::EnergyPools& capacities, const Pollinator::EnergyPools& pools)
{
    assert(std::isfinite(capacities.short_term_j) && capacities.short_term_j >= 0.0);
    assert(std::isfinite(capacities.reserve_j) && capacities.reserve_j >= 0.0);
    assert(std::isfinite(pools.short_term_j) && pools.short_term_j >= 0.0
        && pools.short_term_j <= capacities.short_term_j + 1e-10);
    assert(std::isfinite(pools.reserve_j) && pools.reserve_j >= 0.0
        && pools.reserve_j <= capacities.reserve_j + 1e-10);
    (void)capacities;
    (void)pools;
}

} // namespace

namespace Pollinator {

double NectarEnergyJ(const double nectar_ul, const EnergyParameters& p)
{
    assert(std::isfinite(nectar_ul) && nectar_ul >= 0.0);
    assert(p.nectar_density_mg_per_ul >= 0.0);
    assert(p.nectar_sugar_fraction >= 0.0 && p.nectar_sugar_fraction <= 1.0);
    assert(p.sugar_energy_j_per_mg >= 0.0);
    assert(p.assimilation_efficiency >= 0.0 && p.assimilation_efficiency <= 1.0);
    // Volume (µL) x density (mg/µL) gives solution mass; x sugar fraction
    // gives sugar mass; x sugar energy (J/mg) gives its energy; x
    // assimilation gives the energy absorbed (Eristalis X116; Scripta Eq. 24).
    return nectar_ul
        * p.nectar_density_mg_per_ul
        * p.nectar_sugar_fraction
        * p.sugar_energy_j_per_mg
        * p.assimilation_efficiency;
}

double NectarVolumeUl(const double sugar_mg, const EnergyParameters& p)
{
    assert(std::isfinite(sugar_mg) && sugar_mg >= 0.0);
    assert(p.nectar_density_mg_per_ul > 0.0 && p.nectar_sugar_fraction > 0.0);
    // Sugar over the sugar per µL of solution (density x sugar fraction):
    // the D4 fix, so that the sugar fraction is applied once (M3a, X246).
    return sugar_mg / (p.nectar_density_mg_per_ul * p.nectar_sugar_fraction);
}

double NectarSugarMg(const double nectar_ul, const EnergyParameters& p)
{
    assert(std::isfinite(nectar_ul) && nectar_ul >= 0.0);
    return nectar_ul * p.nectar_density_mg_per_ul * p.nectar_sugar_fraction;
}

double EnergyDayRecord::BalanceResidualJ() const
{
    return opening.short_term_j + opening.reserve_j
        + nectar_assimilated_j + unfunded_j
        - flight_cost_j - nonflight_cost_j - egg_cost_j
        - storage_loss_j - unaccepted_j
        - closing.short_term_j - closing.reserve_j;
}

// Deviation ERI-24: Eq. 19 leaving rule with F_h replaced by the density of the food she seeks (no Eq. 13-14 preference scores; M2, X245).
double PatchLeavingProbability(const double hours_in_patch, const double food_density_mg_per_m2,
                               const PatchLeavingParameters& p)
{
    assert(std::isfinite(hours_in_patch) && hours_in_patch >= 0.0);
    // No food: she leaves (Eq. 19 tends to 1 as F_h tends to 0).
    if (!(food_density_mg_per_m2 > 0.0)) {
        return 1.0;
    }
    // Eq. 19, p0 + k t / F_h, with F_h = F / F_ref so that k is per hour.
    const double probability = p.base_probability + p.time_coefficient_per_h * hours_in_patch
        * p.reference_food_density_mg_per_m2 / food_density_mg_per_m2;
    return std::clamp(probability, 0.0, 1.0);
}

} // namespace Pollinator

void Pollinator_Adult::OpenGut(const double gut_volume_ul,
                               const Pollinator::EnergyParameters& energy_parameters)
{
    if (!std::isfinite(gut_volume_ul) || gut_volume_ul <= 0.0)
        throw std::invalid_argument("Pollinator gut volume must be positive");
    if (energy_parameters.max_nectar_fraction < 0.0 || energy_parameters.max_nectar_fraction > 1.0 ||
        energy_parameters.max_pollen_fraction < 0.0 || energy_parameters.max_pollen_fraction > 1.0)
        throw std::invalid_argument("Pollinator gut partition fractions must be in [0, 1]");
    m_SpeciesEnergyParameters = &energy_parameters;
    m_GutVolumeUl = gut_volume_ul;
    // Nectar and pollen share the gut; each is held at most to its partition.
    m_MaximumNectarUl = energy_parameters.max_nectar_fraction * m_GutVolumeUl;
    m_MaximumPollenUl = energy_parameters.max_pollen_fraction * m_GutVolumeUl;
}

double Pollinator_Adult::NectarTurnoverUlPerSecond() const
{
    // A full nectar partition passes on in the gut turnover time (X127).
    return m_MaximumNectarUl / (m_SpeciesEnergyParameters->gut_turnover_hours * 3600.0);
}

double Pollinator_Adult::PollenTurnoverUlPerSecond() const
{
    // A full pollen partition passes on in the same time.
    return m_MaximumPollenUl / (m_SpeciesEnergyParameters->gut_turnover_hours * 3600.0);
}

Pollinator::GutContents Pollinator_Adult::GutPassage(const double seconds) const
{
    assert(std::isfinite(seconds) && seconds >= 0.0);
    // Constant-rate turnover, never more than the gut holds.
    return {std::min(m_Gut.nectar_ul, NectarTurnoverUlPerSecond() * seconds),
            std::min(m_Gut.pollen_ul, PollenTurnoverUlPerSecond() * seconds)};
}

Pollinator::GutContents Pollinator_Adult::GutRoom(const double seconds) const
{
    assert(std::isfinite(seconds) && seconds >= 0.0);
    // Room now plus the volume that passes on while she stays.
    return {std::max(0.0, m_MaximumNectarUl - m_Gut.nectar_ul)
                + std::max(0.0, NectarTurnoverUlPerSecond()) * seconds,
            std::max(0.0, m_MaximumPollenUl - m_Gut.pollen_ul)
                + std::max(0.0, PollenTurnoverUlPerSecond()) * seconds};
}

void Pollinator_Adult::OpenEnergyPools(const Pollinator::EnergyPools& capacities,
                                     const Pollinator::EnergyPools& initial)
{
    AssertValidPools(capacities, initial);
    m_EnergyCapacities = capacities;
    m_Energy = initial;
}

Pollinator::SugarReceipt Pollinator_Adult::CreditAssimilatedJ(const double assimilated_j)
{
    AssertValidPools(m_EnergyCapacities, m_Energy);
    const double efficiency = m_SpeciesEnergyParameters->reserve_storage_efficiency;
    assert(std::isfinite(assimilated_j) && assimilated_j >= 0.0);
    assert(std::isfinite(efficiency) && efficiency >= 0.0 && efficiency <= 1.0);
    Pollinator::SugarReceipt result;
    // The short-term pool is filled first (X127).
    result.short_term_added_j = std::min(assimilated_j,
        std::max(0.0, m_EnergyCapacities.short_term_j - m_Energy.short_term_j));
    m_Energy.short_term_j += result.short_term_added_j;
    const double excess_j = assimilated_j - result.short_term_added_j;
    if (efficiency > 0.0) {
        // The surplus is stored as fat, losing (1 - efficiency) of it, up to
        // the reserve capacity.
        const double convertible_j = std::min(excess_j,
            std::max(0.0, m_EnergyCapacities.reserve_j - m_Energy.reserve_j) / efficiency);
        result.reserve_added_j = convertible_j * efficiency;
        result.storage_loss_j = convertible_j - result.reserve_added_j;
        result.unaccepted_j = excess_j - convertible_j;
        m_Energy.reserve_j += result.reserve_added_j;
    } else {
        result.unaccepted_j = excess_j;
    }
    return result;
}

double Pollinator_Adult::MobiliseReserveJ(const double requested_j)
{
    AssertValidPools(m_EnergyCapacities, m_Energy);
    assert(std::isfinite(requested_j) && requested_j >= 0.0);
    // Fat moves only as far as the short-term pool has room (X127; X174).
    const double moved_j = std::min({requested_j, m_Energy.reserve_j,
        std::max(0.0, m_EnergyCapacities.short_term_j - m_Energy.short_term_j)});
    m_Energy.reserve_j -= moved_j;
    m_Energy.short_term_j += moved_j;
    m_EnergyDay.reserve_mobilised_j += moved_j;
    m_EnergyDay.closing = m_Energy;
    return moved_j;
}

Pollinator::EnergyCharge Pollinator_Adult::ChargeJ(const double required_j)
{
    AssertValidPools(m_EnergyCapacities, m_Energy);
    assert(std::isfinite(required_j) && required_j >= 0.0);
    Pollinator::EnergyCharge result;
    result.paid_j = std::min(required_j, m_Energy.short_term_j);
    m_Energy.short_term_j -= result.paid_j;
    result.unfunded_j = required_j - result.paid_j;
    return result;
}

void Pollinator_Adult::OpenEnergyDay(const double flight_power_w, const double resting_power_w)
{
    assert(std::isfinite(flight_power_w) && flight_power_w >= 0.0);
    assert(std::isfinite(resting_power_w) && resting_power_w >= 0.0);
    m_FlightPowerTodayW = flight_power_w;
    m_RestingPowerTodayW = resting_power_w;
    m_SecondsUsedToday = 0.0;
    // The day's record opens (and, until something happens, closes) on her
    // pools and gut as they stand. The gut is not reset: nectar and pollen
    // left at yesterday's close keep passing on (H1b, X234).
    m_EnergyDay = {};
    m_EnergyDay.opening = m_Energy;
    m_EnergyDay.closing = m_Energy;
    m_EnergyDay.opening_gut = m_Gut;
    m_EnergyDay.closing_gut = m_Gut;
    m_EnergyDayOpen = true;
}

double Pollinator_Adult::ExpectedNetEnergyCostJ(const double seconds, const bool flying) const
{
    assert(std::isfinite(seconds) && seconds >= 0.0);
    // The nectar that will pass on in this time pays first.
    const double power_w = flying ? m_FlightPowerTodayW : m_RestingPowerTodayW;
    return std::max(0.0, seconds * power_w - NectarEnergyJ(GutPassage(seconds).nectar_ul));
}

// Deviation ERI-19, SCR-17: a two-pool energy budget with starvation death (X127, X173).
void Pollinator_Adult::AdvanceEnergyInterval(const double seconds, const bool flying)
{
    assert(m_EnergyDayOpen);
    assert(std::isfinite(seconds) && seconds >= 0.0);
    assert(seconds <= EnergySecondsRemaining() + 1e-6);
    const double power_w = flying ? m_FlightPowerTodayW : m_RestingPowerTodayW;
    // The gut passes on its turnover; the sugar of the nectar passing on is
    // assimilated.
    const double nectar_before_ul = m_Gut.nectar_ul;
    const double nectar_rate = NectarTurnoverUlPerSecond();
    const Pollinator::GutContents passed = GutPassage(seconds);
    const double assimilated_j = NectarEnergyJ(passed.nectar_ul);
    m_Gut.nectar_ul = m_Gut.nectar_ul - passed.nectar_ul;
    m_Gut.pollen_ul = m_Gut.pollen_ul - passed.pollen_ul;
    // Pollen passing on is digested: held for a species that takes it.
    m_PollenPassedUl += passed.pollen_ul;
    // With a constant rate, supply and demand can be netted while nectar
    // remains in the gut. Once it runs out, the rest is charged separately;
    // netting the whole interval could hide store overflow before that cost.
    const double passing_seconds = nectar_rate > 0.0
        ? std::min(seconds, nectar_before_ul / nectar_rate) : 0.0;
    const double concurrent_cost_j = power_w * passing_seconds;
    double unfunded_j = 0.0;
    if (assimilated_j >= concurrent_cost_j) {
        const Pollinator::SugarReceipt stored = CreditAssimilatedJ(assimilated_j - concurrent_cost_j);
        m_EnergyDay.storage_loss_j += stored.storage_loss_j;
        m_EnergyDay.unaccepted_j += stored.unaccepted_j;
    } else {
        unfunded_j = ChargeJ(concurrent_cost_j - assimilated_j).unfunded_j;
    }
    // The interval's unpaid cost: the part while nectar passed on, then the
    // part after (Eristalis order, X127).
    unfunded_j += ChargeJ(power_w * (seconds - passing_seconds)).unfunded_j;
    m_SecondsUsedToday += seconds;
    // The day record.
    const double cost_j = seconds * power_w;
    m_EnergyDay.nectar_assimilated_j += assimilated_j;
    m_EnergyDay.unfunded_j += unfunded_j;
    if (flying) {
        m_EnergyDay.flight_seconds += seconds;
        m_EnergyDay.flight_cost_j += cost_j;
    } else {
        m_EnergyDay.nonflight_seconds += seconds;
        m_EnergyDay.nonflight_cost_j += cost_j;
    }
    m_EnergyDay.closing = m_Energy;
    m_EnergyDay.closing_gut = m_Gut;
}

void Pollinator_Adult::PayEnergySeconds(const double seconds, const bool flying)
{
    assert(std::isfinite(seconds) && seconds >= 0.0);
    // Fat can be moved into the short-term pool only up to its capacity, so a
    // long stretch is paid in steps, mobilising before each the fat that the
    // step's cost needs beyond the short-term pool and the passing nectar.
    // Paid in one piece, a small Scripta female's night (about 5 J at 6.9 mg
    // against a 2.8 J short-term pool) went unfunded with her fat untouched
    // (X174 fix; both species since H1b, X234).
    double remaining = std::min(seconds, EnergySecondsRemaining());
    while (remaining > 0.0) {
        const double step = std::min(remaining, Pollinator::EnergyStepSeconds);
        // Fat is mobilised only when the energy balance of the step is
        // negative (Scripta formal model p. 45).
        MobiliseReserveJ(std::max(0.0, ExpectedNetEnergyCostJ(step, flying) - m_Energy.short_term_j));
        AdvanceEnergyInterval(step, flying);
        remaining -= step;
    }
}

double Pollinator_Adult::EnergyToRefillJ() const
{
    // The rest of the day at resting power, plus what refills both pools.
    return std::max(0.0, m_RestingPowerTodayW * EnergySecondsRemaining()
        + m_EnergyCapacities.short_term_j + m_EnergyCapacities.reserve_j
        - m_Energy.short_term_j - m_Energy.reserve_j);
}

double Pollinator_Adult::NectarDemandUl(const double seconds) const
{
    // (1e-9 J/µL guards the division when nectar carries no energy.)
    return std::min(GutRoom(seconds).nectar_ul,
        EnergyToRefillJ() / std::max(1e-9, NectarEnergyJ(1.0)));
}

Pollinator::GutContents Pollinator_Adult::FeedGut(const Pollinator::GutContents offered)
{
    assert(std::isfinite(offered.nectar_ul) && std::isfinite(offered.pollen_ul));
    const Pollinator::GutContents before = m_Gut;
    // Add the offer (a negative offer, a rounding remainder, is ignored),
    // then hold each partition at its maximum (Eristalis form, H1b).
    m_Gut.nectar_ul = std::clamp(before.nectar_ul + std::max(0.0, offered.nectar_ul), 0.0, m_MaximumNectarUl);
    m_Gut.pollen_ul = std::clamp(before.pollen_ul + std::max(0.0, offered.pollen_ul), 0.0, m_MaximumPollenUl);
    const Pollinator::GutContents accepted{m_Gut.nectar_ul - before.nectar_ul,
                                         m_Gut.pollen_ul - before.pollen_ul};
    m_EnergyDay.nectar_fed_ul += accepted.nectar_ul;
    m_EnergyDay.pollen_fed_ul += accepted.pollen_ul;
    m_EnergyDay.closing_gut = m_Gut;
    return accepted;
}

Pollinator::PatchResidence Pollinator_Adult::FeedInPatch(const double seconds,
                                                     const Pollinator::GutContents available)
{
    assert(m_EnergyDayOpen);
    assert(std::isfinite(seconds) && seconds >= 0.0);
    assert(seconds <= EnergySecondsRemaining() + 1e-6);
    Pollinator::PatchResidence result;
    result.peak_gut = m_Gut;
    ++m_EnergyDay.forage_visits;
    Pollinator::GutContents remaining = available;
    const auto top_up = [&]() {
        const Pollinator::GutContents accepted = FeedGut(remaining);
        remaining.nectar_ul -= accepted.nectar_ul;
        remaining.pollen_ul -= accepted.pollen_ul;
        result.intake.nectar_ul += accepted.nectar_ul;
        result.intake.pollen_ul += accepted.pollen_ul;
        result.peak_gut.nectar_ul = std::max(result.peak_gut.nectar_ul, m_Gut.nectar_ul);
        result.peak_gut.pollen_ul = std::max(result.peak_gut.pollen_ul, m_Gut.pollen_ul);
    };
    // Residence is a feeding opportunity, not a succession of meals: the gut
    // is topped up at the start and after each step (a numerical step, X126).
    top_up();
    double remaining_seconds = std::min(seconds, EnergySecondsRemaining());
    while (remaining_seconds > 0.0) {
        const double step = std::min(remaining_seconds, Pollinator::EnergyStepSeconds);
        PayEnergySeconds(step, false);
        remaining_seconds -= step;
        top_up();
    }
    if (result.intake.nectar_ul > 0.0 || result.intake.pollen_ul > 0.0) {
        ++m_EnergyDay.meals;
    }
    return result;
}

bool Pollinator_Adult::FundFlight(const double seconds)
{
    assert(m_EnergyDayOpen);
    assert(std::isfinite(seconds) && seconds >= 0.0);
    if (seconds > EnergySecondsRemaining()) {
        return false;
    }
    // The flight is tried on the account and undone unless fully funded, so
    // an unfunded flight neither moves the adult nor spends her last joules
    // (X127). The fat it needs is mobilised before each step.
    const Pollinator::EnergyDaySnapshot saved = SaveEnergyDay();
    PayEnergySeconds(seconds, true);
    if (m_EnergyDay.unfunded_j > saved.record.unfunded_j) {
        RestoreEnergyDay(saved);
        return false;
    }
    // Deviation ERI-41: no flight that would leave less than the rest of the 24 h day at resting power (D15a; M2, X245).
    // Deviation SCR-35: the same survival reserve for Scripta flights (D15a; M2, X245).
    // Survival before movement (user decision D15a, X243; M2, X245): she
    // does not fly if what she would have left could not pay the rest of
    // her 24 h day at resting power, i.e. if the flight could make her
    // starve. A female already below the reserve therefore stays and feeds
    // where she is.
    if (EnergyAvailableJ() < SurvivalReserveJ()) {
        RestoreEnergyDay(saved);
        return false;
    }
    return true;
}

void Pollinator_Adult::OpenActiveTime(const double seconds)
{
    assert(std::isfinite(seconds) && seconds >= 0.0);
    m_ActiveSecondsToday = seconds;
    m_ActiveSecondsUsedToday = 0.0;
    m_FlightSecondsToday = 0.0;
}

void Pollinator_Adult::UseActiveSeconds(const double seconds)
{
    assert(std::isfinite(seconds) && seconds >= 0.0);
    assert(seconds <= ActiveSecondsRemaining() + 1e-6);
    m_ActiveSecondsUsedToday += seconds;
}

bool Pollinator_Adult::FundTimedFlight(const double seconds)
{
    // Deviation ERI-41: flight takes time from the day's foraging time instead of an Eq. 18 distance cap (L-105, LAY-1).
    // No flight that does not fit in the foraging time left: she does not
    // set out on a flight she cannot finish today (LAY-1).
    if (seconds > ActiveSecondsRemaining()) {
        return false;
    }
    if (!FundFlight(seconds)) {
        return false;
    }
    m_ActiveSecondsUsedToday += seconds;
    m_FlightSecondsToday += seconds;
    return true;
}

bool Pollinator_Adult::LayingTripAffordable(const double flight_seconds) const
{
    assert(m_EnergyDayOpen);
    assert(std::isfinite(flight_seconds) && flight_seconds >= 0.0);
    if (flight_seconds > EnergySecondsRemaining()) {
        return false;
    }
    // The FundFlight() survival reserve (D15a), applied before she sets out
    // and to her pools only, short-term and fat (user decision, 13 November
    // 2026): what they would hold after the trip's flight cost must still pay
    // the rest of her 24 h day and night at resting power. Nectar in the gut
    // is not counted (FundFlight() counts it when she flies).
    const double after_flight_j = m_Energy.short_term_j + m_Energy.reserve_j
        - flight_seconds * m_FlightPowerTodayW;
    return after_flight_j >= m_RestingPowerTodayW * (EnergySecondsRemaining() - flight_seconds);
}

double Pollinator_Adult::EnergyAvailableJ() const
{
    return m_Energy.short_term_j + m_Energy.reserve_j + NectarEnergyJ(m_Gut.nectar_ul);
}

double Pollinator_Adult::SurvivalReserveJ() const
{
    return m_RestingPowerTodayW * EnergySecondsRemaining();
}

void Pollinator_Adult::ChargeEggEnergy(const int eggs)
{
    assert(m_EnergyDayOpen);
    assert(eggs >= 0);
    const double cost_j = eggs * m_SpeciesEnergyParameters->egg_energy_j;
    if (!(cost_j > 0.0)) {
        return;
    }
    m_EnergyDay.egg_cost_j += cost_j;
    // Fat pays eggs as it pays flight and rest (PayEnergySeconds()): the part
    // of the egg cost the short-term pool cannot pay is first mobilised from
    // the fat reserve (MobiliseReserveJ(), within the room in the short-term
    // pool). Before PI-29 the egg was charged to the short-term pool alone and
    // the rest booked as unpaid while the fat stood full, so a Pieris female
    // laying her summer allowance (about 80 J a day at 17 °C) starved with
    // her fat untouched (PI-28, user decision 11 November 2026). Only what
    // neither pool can pay is unfunded. Eristalis and Noctua eggs cost
    // nothing (early return above); Scripta lays only while the short-term
    // pool alone covers the egg (Scripta_Female::ReadyToLay()), so nothing is
    // mobilised for her and her account is unchanged.
    const double shortfall_j = cost_j - m_Energy.short_term_j;
    if (shortfall_j > 0.0) {
        MobiliseReserveJ(shortfall_j);
    }
    m_EnergyDay.unfunded_j += ChargeJ(cost_j).unfunded_j;
    m_EnergyDay.closing = m_Energy;
}

const Pollinator::EnergyDayRecord& Pollinator_Adult::CloseEnergyDay()
{
    assert(m_EnergyDayOpen);
    // The rest of the day (and night) at resting power, in steps.
    PayEnergySeconds(EnergySecondsRemaining(), false);
    m_CumulativeUnfundedEnergyJ += m_EnergyDay.unfunded_j;
    m_EnergyDayOpen = false;
    return m_EnergyDay;
}

Pollinator::EnergyDaySnapshot Pollinator_Adult::SaveEnergyDay() const
{
    return {m_Gut, m_Energy, m_SecondsUsedToday, m_EnergyDay, m_PollenPassedUl};
}

void Pollinator_Adult::RestoreEnergyDay(const Pollinator::EnergyDaySnapshot& snapshot)
{
    m_Gut = snapshot.gut;
    m_Energy = snapshot.pools;
    m_SecondsUsedToday = snapshot.seconds_used;
    m_EnergyDay = snapshot.record;
    m_PollenPassedUl = snapshot.pollen_passed_ul;
}

double Pollinator_Adult::TakePassedPollenUl()
{
    const double passed_ul = m_PollenPassedUl;
    m_PollenPassedUl = 0.0;
    return passed_ul;
}

bool Pollinator_Adult::DeficitToleranceExceeded() const
{
    return m_CumulativeUnfundedEnergyJ > m_SpeciesEnergyParameters->deficit_tolerance_j;
}

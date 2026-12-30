#include "Pollinator_ImmaturePesticide.h"

#include <algorithm>

#include "../BatchALMaSS/ALMaSS_Random.h"
#include "../Landscape/ls.h"

// Pesticide engine switch (Landscape/pesticide.cpp; X236).
extern CfgBool l_pest_enable_pesticide_engine;
// Number of pesticide slots (eCAGs) of the run (as in TAnimalToxicity).
extern int g_pest_NoPPPs;
// The landscape (as in TAnimalToxicity, PesticideToxicity.cpp).
extern Landscape* g_landscape_ptr;

namespace Pollinator {

bool ImmaturePesticideResponse::StartDay(TAnimalToxicity& animal, const ImmaturePesticideParameters& p, const long today)
{
    if (!l_pest_enable_pesticide_engine.value()) return false;
    // Once a day per individual: a successor created today inherits the day
    // from its predecessor (PassOn()), so the transition day is not counted
    // twice (no second breakdown, no second overspray of the same application).
    if (today == m_LastDay) return false;
    m_LastDay = today;
    // Daily breakdown of the body burden, the adults' call
    // (Pollinator_Adult::BeginStep(); user decision X240, e), before today's
    // exposure, so that today's exposure is tested at its full size.
    const double before_g = animal.supplyTotalPesticide();
    animal.doDecay(p.decay_rate);
    const double after_g = animal.supplyTotalPesticide();
    // The tested burden breaks down with the burden. If nothing was added
    // since the last test, the whole remaining burden has been tested (taking
    // the burden itself avoids rounding differences between the sum of the
    // decayed pesticides and the decayed sum). If something was added
    // untested (a dose given before the day), only the tested part decays
    // into the tested burden, so the untested part still counts as new.
    m_TestedBurdenG = before_g > m_TestedBurdenG ? std::min(m_TestedBurdenG * p.decay_rate, after_g) : after_g;
    return true;
}

void ImmaturePesticideResponse::TakeOverspray(TAnimalToxicity& animal, const ImmaturePesticideParameters& p) const
{
    if (!l_pest_enable_pesticide_engine.value() || !(p.overspray_body_surface_m2 > 0.0)) return;
    // Today's application on the animal's element, per pesticide (empty if
    // none; recorded by the landscape's ApplyPesticide, as for the adults'
    // overspray). Dose = application x exposed surface x absorption
    // (TAnimalToxicity::doOverspray() without its presence draw).
    const std::vector<double>& applied = g_landscape_ptr->SupplyDailyPesticide(
        animal.Supply_m_Location_x(), animal.Supply_m_Location_y());
    for (int i = 0; i < static_cast<int>(applied.size()); ++i) {
        if (applied[i] <= 0.0) continue;
        animal.addPesticide(p.overspray_body_surface_m2 * p.absorption_rate_overspray * applied[i], i);
    }
}

void ImmaturePesticideResponse::TakeDriftOverspray(TAnimalToxicity& animal, const ImmaturePesticideParameters& p) const
{
    if (!l_pest_enable_pesticide_engine.value() || !(p.overspray_body_surface_m2 > 0.0)) return;
    const int x = animal.Supply_m_Location_x(), y = animal.Supply_m_Location_y();
    // A sprayed element is covered by TakeOverspray(): no second dose.
    const std::vector<double>& applied = g_landscape_ptr->SupplyDailyPesticide(x, y);
    if (std::any_of(applied.begin(), applied.end(), [](double a) { return a > 0.0; })) return;
    // Today's drifted deposit at its cell (same units as the application:
    // the engine spreads the applied amount by the drift table).
    for (int i = 0; i < g_pest_NoPPPs; ++i) {
        const double deposit = g_landscape_ptr->SupplyPesticideOverspray(x, y, i);
        if (deposit <= 0.0) continue;
        animal.addPesticide(p.overspray_body_surface_m2 * p.absorption_rate_overspray * deposit, i);
    }
}

void ImmaturePesticideResponse::TakeContact(TAnimalToxicity& animal, const ImmaturePesticideParameters& p) const
{
    if (!l_pest_enable_pesticide_engine.value() || !(p.contact_body_surface_m2 > 0.0)) return;
    // Plant-surface residue at its cell (g/m2) x contact surface x absorption.
    animal.doContact(p.contact_body_surface_m2, p.absorption_rate_contact);
}

void ImmaturePesticideResponse::TakeLeafIntake(TAnimalToxicity& animal, const double leaf_eaten_m2) const
{
    // Route inactive (the default: dose determination deferred, user X240):
    // no landscape read.
    if (!l_pest_enable_pesticide_engine.value() || !(leaf_eaten_m2 > 0.0)) return;
    const int x = animal.Supply_m_Location_x(), y = animal.Supply_m_Location_y();
    // Leaf residue per pesticide (g in the 1 m2 cell): on the leaf surface
    // plus inside the plant (the fate engine's OnPlant and InPlant layers).
    std::vector<double> residue(static_cast<std::size_t>(g_pest_NoPPPs), 0.0);
    for (int i = 0; i < g_pest_NoPPPs; ++i)
        residue[static_cast<std::size_t>(i)] = g_landscape_ptr->SupplyPesticidePlantSurface(x, y, i)
            + g_landscape_ptr->SupplyPesticideInPlant(x, y, i);
    AddLeafIntake(animal, residue, leaf_eaten_m2);
}

void ImmaturePesticideResponse::AddLeafIntake(TAnimalToxicity& animal, const std::vector<double>& leaf_residue_g_per_m2,
                                              const double leaf_eaten_m2) const
{
    if (!l_pest_enable_pesticide_engine.value() || !(leaf_eaten_m2 > 0.0)) return;
    // Oral dose = leaf residue (g per m2 of ground) x leaf eaten (m2 of the
    // cell's vegetation): the larva takes the residue of the share of the
    // cell's plants it eats (user decision X240, item g).
    for (int i = 0; i < static_cast<int>(leaf_residue_g_per_m2.size()); ++i) {
        const double residue = leaf_residue_g_per_m2[static_cast<std::size_t>(i)];
        if (residue > 0.0) animal.addPesticide(residue * leaf_eaten_m2, i);
    }
}

bool ImmaturePesticideResponse::KillsToday(TAnimalToxicity& animal, const ImmaturePesticideParameters& p)
{
    if (!l_pest_enable_pesticide_engine.value() || !p.threshold_based_response) return false;
    const double burden_g = animal.supplyTotalPesticide();
    // No exposure since the last test: the earlier exposure's draw is spent
    // (Osmia_Egg::BeginStep() sets m_egg_pest_mortality to 0 after a survived
    // draw). Since X240 the burden is not reset: it breaks down daily
    // (StartDay(), which breaks the tested burden down with it).
    if (!(burden_g > m_TestedBurdenG)) return false;
    m_TestedBurdenG = burden_g;
    // Osmia compares the dose in ng with OSMIA_PPP_EGG_THRESHOLD, "above" (>),
    // and kills when the draw is below the probability (<).
    if (!(burden_g * 1.0e9 > p.threshold_ng)) return false;
    return g_rand_uni_fnc() < p.effect_probability;
}

void ImmaturePesticideResponse::PassOn(TAnimalToxicity& from, TAnimalToxicity& to,
                                       ImmaturePesticideResponse* const to_response) const
{
    // Engine off: no burden storage exists, nothing to pass (user decision X240, f).
    if (!l_pest_enable_pesticide_engine.value()) return;
    // The same individual in its next stage keeps its body burden.
    to.copyPesticide(&from);
    if (to_response) {
        // Tested again at every stage change (user decision D26, X258; until
        // X258 only the Noctua pupa, X241): a tested burden of 0 makes the
        // whole carried burden new to the successor, so its first
        // KillsToday() draws once for it (if above its threshold).
        // Deviation NOC-27: the carried burden is tested again by every immature successor (D26, X258).
        // Deviation PIE-14: the same for Pieris (D26, X258).
        // Deviation SCR-32: the same for Scripta (D26, X258).
        to_response->m_TestedBurdenG = 0.0;
        // The day already started passes on: no second
        // breakdown or exposure on the day of the stage change.
        to_response->m_LastDay = m_LastDay;
    }
}

bool ImmaturePesticideResponse::EngineOn()
{
    return l_pest_enable_pesticide_engine.value();
}

} // namespace Pollinator

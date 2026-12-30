#pragma once

#include <vector>

#include "../BatchALMaSS/ALMaSS_Setup.h"
#include "../ALMaSSDefines.h"
#include "../Landscape/ls.h"
#include "../BatchALMaSS/PopulationManager.h"
#include "../BatchALMaSS/PesticideToxicity.h" // TAnimalToxicity (base of every <Species>_Base; X236)

/** \file Pollinator_ImmaturePesticide.h
 * \brief Pesticide exposure and response of the egg, larva and pupa of the
 *  three pollinator species (pesticide packages X3, X3b and X3c, handoff
 *  X236-X241).
 *
 * One shared component with three consumers (Scripta, Pieris, Noctua;
 * Eristalis immatures take no route, user decision X240; charter rule 4),
 * used by composition from the stage classes, which derive from
 * TAnimalToxicity through their \<Species\>_Base (charter rule 1, as amended at
 * X236). It is not a base class.
 *
 * The day of an immature, with the engine on (user decisions X240):
 *  1. StartDay(): once a day, at the start of the stage's day and before any
 *     exposure, the body burden breaks down by the species' daily factor
 *     (TAnimalToxicity::doDecay(), the call the adults use; the species'
 *     \<SPECIES\>_PPP_DECAY_RATE). It returns false if this individual has
 *     already started today (in this stage or in the stage it came from), so
 *     that no exposure is taken twice on the day an animal changes stage.
 *  2. The routes the species gives for this stage: TakeOverspray(),
 *     TakeDriftOverspray() (stages outside the sprayed field; used by
 *     Pieris), TakeContact(), TakeLeafIntake().
 *  3. KillsToday(): Osmia's egg rule (Osmia_Egg::BeginStep(), Osmia.cpp; the
 *     dose is set in Osmia_Female when she provisions the cell): when an
 *     exposure leaves the body burden above the stage's threshold (ng of
 *     active substance per animal, Osmia OSMIA_PPP_EGG_THRESHOLD), the animal
 *     dies with the stage's probability (Osmia OSMIA_PPP_EGG_PROB), one draw,
 *     and the effect of that exposure is then spent (Osmia sets
 *     m_egg_pest_mortality to 0 after a survived draw). Osmia's egg has one
 *     exposure (its provision); our immatures can be exposed on several days,
 *     and each new exposure that leaves the burden above the threshold gives
 *     one more draw.
 *
 * Since X240 (user decision e) the burden itself is not spent: it persists
 * and breaks down daily, and it passes to the next stage when the animal
 * changes stage (PassOn(); user decision f). Only the death draw of an
 * exposure is spent. The two rules meet in the "tested burden": the burden
 * at the last test, which breaks down with the burden (StartDay()), so that
 * only burden added since the last test (today's exposure) counts as new.
 * At every stage change the carried burden is new to the successor, which
 * tests it once against its own threshold and probability (user decision
 * D26, X243; X258: one rule for all stages and species). Until X258 only the
 * Noctua pupa did (X241); the other successors took over the tested burden
 * (X240).
 *
 * With the pesticide engine off (PEST_ENABLE_PESTICIDE_ENGINE false: the
 * compiled default, and the ordinary and calibrated runs; the species'
 * pesticide scenarios, e.g. Pieris pieris_pesticide.cfg, turn it on) every
 * method returns at once: no landscape read, no draw, no allocation.
 */
namespace Pollinator {

/** \brief The values of one immature stage's pesticide exposure and response.
 *
 * One static instance per stage that has a route or carries a burden, filled
 * by the species' SetParameterValues() from its own Cfg keys (charter rule 7).
 * User decision X236: every value is a copy of the Osmia value under the
 * species' name, flagged [Unsupported by literature], until species inputs
 * are supplied. Units: the body burden is in grams of active substance (the
 * unit the pesticide engine supplies); the threshold is in ng per animal,
 * Osmia's egg unit. */
struct ImmaturePesticideParameters {
    /// Use the threshold rule for this stage's pesticide death (Osmia
    /// OSMIA_EGG_THRESHOLD_BASED_PESTICIDE_RESPONSE: false).
    bool threshold_based_response = false;
    /// Probability (0-1) of dying of an exposure that leaves the burden above
    /// `threshold_ng`; one draw per such exposure (Osmia OSMIA_PPP_EGG_PROB: 0).
    double effect_probability = 0.0;
    /// Body burden (ng of active substance per animal, summed over
    /// pesticides) above which an exposure can kill (Osmia
    /// OSMIA_PPP_EGG_THRESHOLD: 10000 ng, a larval LD50 in Osmia's use).
    double threshold_ng = 0.0;
    /// Body surface exposed to overspray (m2); 0 for a stage without the
    /// overspray route (Osmia OSMIA_PPP_OVERSPRAY_BODY_SURFACE: 0).
    double overspray_body_surface_m2 = 0.0;
    /// Fraction (0-1) of the spray landing on the body that enters it: the
    /// species' so (\<SPECIES\>_PPP_ABSORPTION_RATE_Overspray; Osmia 0.1).
    double absorption_rate_overspray = 0.0;
    /// Body surface in contact with plant surfaces while feeding (m2); 0 for
    /// a stage without the contact route (Osmia OSMIA_PPP_CONTACT_BODY_SURFACE: 0).
    double contact_body_surface_m2 = 0.0;
    /// Fraction (0-1) of the contacted residue that enters the body: the
    /// species' sc (\<SPECIES\>_PPP_ABSORPTION_RATE_Contact; Osmia 0.1).
    double absorption_rate_contact = 0.0;
    /// Daily breakdown factor of the body burden: the fraction (0-1) of each
    /// pesticide's burden kept from one day to the next. It is the species'
    /// \<SPECIES\>_PPP_DECAY_RATE, used as the adults and Osmia use their decay
    /// rate (TAnimalToxicity::doDecay() multiplies the burden by it): 1 keeps
    /// the whole burden, 0 (the copied Osmia default) clears it overnight.
    /// User decision X240 (e): immatures break down with the species' adult
    /// value; the default stays the Osmia copy, 0 (confirmed, user X241).
    /// Because StartDay() breaks down before the day's exposure, an
    /// immature is still tested on the day it is exposed.
    /// [Unsupported by literature]
    double decay_rate = 0.0;
};

/** \brief One immature's pesticide exposure, daily breakdown, death test and
 *  passage to the next stage (see the file description).
 *
 * Held by value in each stage object that can carry a burden; the body burden
 * itself is the animal's TAnimalToxicity burden. */
class ImmaturePesticideResponse {
public:
    /** \brief Start of the stage's day, before any exposure (user decision
     *  X240, e): the body burden breaks down by `p.decay_rate`
     *  (TAnimalToxicity::doDecay(), once a day), and the tested burden breaks
     *  down with it.
     *
     * \param animal The immature (its TAnimalToxicity body burden).
     * \param p Its stage's values (decay_rate is used here).
     * \param today The species manager's day count (one value per simulated
     *  day). An animal that has already started this day, in this stage or in
     *  the stage it came from (PassOn() carries the day), does not break down
     *  or take exposure again today.
     * \return True if the day starts now: the caller then takes the stage's
     *  exposure routes. False with the engine off (nothing done) or if the
     *  day has already started. */
    bool StartDay(TAnimalToxicity& animal, const ImmaturePesticideParameters& p, long today);

    /** \brief Overspray: if the animal's element was sprayed today, the
     *  application (g/m2 per pesticide) x overspray_body_surface_m2 x
     *  absorption_rate_overspray joins its body burden.
     *
     * The formula of TAnimalToxicity::doOverspray() (formal models: PO = so S
     * a), without its presence draw: an egg, larva or pupa cannot leave, so
     * it is in the element when the sprayer passes. Engine off: nothing. */
    void TakeOverspray(TAnimalToxicity& animal, const ImmaturePesticideParameters& p) const;

    /** \brief Drift overspray: on a day its element was not sprayed, today's
     *  drifted deposit at the animal's cell (g/m2 per pesticide, the engine's
     *  Overspray layer; Rautmann or dust-drift tables up to 250 m from a
     *  sprayed field) x overspray_body_surface_m2 x absorption_rate_overspray
     *  joins its body burden.
     *
     * Eq. 11 overspray at the drifted dose, for stages that live outside the
     * sprayed field (user decision D29, X243; X258). On a sprayed element
     * TakeOverspray() applies instead, so nothing is counted twice. Needs the
     * engine's detailed model (PEST_DETAILED_MODEL), which fills the layer;
     * with the simple model the layer is empty and nothing is taken. Engine
     * off: nothing. */
    void TakeDriftOverspray(TAnimalToxicity& animal, const ImmaturePesticideParameters& p) const;

    /** \brief Contact while feeding: the plant-surface residue of the
     *  animal's cell (g/m2 per pesticide) x contact_body_surface_m2 x
     *  absorption_rate_contact joins its body burden
     *  (TAnimalToxicity::doContact(); formal models: PC = sc S Ps). The caller
     *  decides whether the animal fed at the surface today. Engine off: nothing. */
    void TakeContact(TAnimalToxicity& animal, const ImmaturePesticideParameters& p) const;

    /** \brief Oral intake with the leaves a larva eats today (user decision
     *  X240, item g; the formal models of Pieris, p. 20, and Noctua, p. 18: larvae
     *  eat contaminated leaves).
     *
     * The leaf residue of the animal's 1 m2 cell, per pesticide, is the
     * landscape's residue on the plants plus in the plants
     * (Landscape::SupplyPesticidePlantSurface() + SupplyPesticideInPlant(): the
     * fate engine's OnPlant and InPlant layers, g in the cell, i.e. g per m2
     * of ground; the pollen and nectar layers are not leaf). The dose is that
     * residue x `leaf_eaten_m2`, the leaf the larva eats today expressed as
     * the area of the cell's vegetation (m2; the species' leaf-intake
     * function). A value of 0 (the default of every species while the dose
     * determination is deferred) gives no intake and reads nothing.
     * Engine off: nothing. */
    void TakeLeafIntake(TAnimalToxicity& animal, double leaf_eaten_m2) const;

    /** \brief Add the leaf intake for given leaf residues (g per m2 of ground,
     *  one value per pesticide): residue x leaf_eaten_m2 joins the burden.
     *
     * The arithmetic of TakeLeafIntake(), which calls it with the landscape's
     * residues; a runtime contract calls it with a set residue because the
     * contract landscape has no fate engine (handoff X240). Engine off or
     * leaf_eaten_m2 <= 0: nothing. */
    void AddLeafIntake(TAnimalToxicity& animal, const std::vector<double>& leaf_residue_g_per_m2,
                       double leaf_eaten_m2) const;

    /** \brief Today's pesticide death test, before the day's other mortality.
     *
     * Engine on and threshold rule on only. If the burden has grown since the
     * last test (a new exposure) and is above threshold_ng, one draw against
     * effect_probability; either way that exposure's draw is then spent (the
     * burden itself stays and breaks down, X240).
     * \return True if the animal dies of pesticide today. */
    bool KillsToday(TAnimalToxicity& animal, const ImmaturePesticideParameters& p);

    /** \brief The animal becomes its next stage (user decision X240, f): its
     *  body burden passes to the successor (TAnimalToxicity::copyPesticide()),
     *  and with it, for an immature successor, the tested burden and the day
     *  already started, so that the successor neither redraws for an exposure
     *  already tested nor takes today's exposure again.
     *
     * \param from The animal leaving its stage (this response's animal).
     * \param to The successor (an immature or the adult), created with the
     *  engine on, so its burden storage exists.
     * \param to_response The successor's response, or nullptr for an adult,
     *  whose daily test (Pollinator_Adult::BeginStep()) works on the burden
     *  itself.
     * An immature successor's tested burden starts at 0, so its first
     * KillsToday() gives the whole carried burden one draw against its own
     * threshold and probability (user decision D26, X258). The started day
     * passes on, so the successor takes no second breakdown or exposure
     * today. Engine off: nothing. */
    void PassOn(TAnimalToxicity& from, TAnimalToxicity& to, ImmaturePesticideResponse* to_response) const;

    /// True when the pesticide engine runs (PEST_ENABLE_PESTICIDE_ENGINE), for
    /// a caller that must decide a route before exposure.
    static bool EngineOn();

private:
    /// Body burden (g) at the last test, broken down daily with the burden:
    /// only a burden above it is a new exposure.
    double m_TestedBurdenG = 0.0;
    /// The manager's day count of the day this individual last started
    /// (StartDay()); -1 before its first day.
    long m_LastDay = -1;
};

} // namespace Pollinator

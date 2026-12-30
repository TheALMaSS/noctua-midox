#pragma once

/** \file NoctuaParasitoidComposition.h
 * \brief Noctua pronuba with its optional parasitoid (formal model p. 16; X171).
 *
 * Cross-species code lives here, outside both modules (charter rule 9; X81
 * rule 3). The parasitoid library sees Noctua larvae only through
 * NoctuaHostAdapter; Noctua does not know which population attacks it.
 */

#include "../Parasitoids/ParasitoidHosts.h"
#include "../Parasitoids/Parasitoid_Population_Manager.h"

#include <memory>

class Noctua_Population_Manager;
class Landscape;
class PopulationManagerList;

namespace PopulationCouplings
{
class ParasitoidDailyTrace;

/** \brief Parasitoid-side view of a Noctua population (X171).
 *
 * Exposes every live larva (instars 1-7 as sub-stages 0-6, the prepupa as 7)
 * as a HostLarva; the parasitoid's own host targets decide which it attacks
 * (instars 1-6 by default). An accepted attack marks the larva parasitised,
 * so that it does not pupate; the brood kills it on emergence.
 */
class NoctuaHostAdapter final : public Parasitoids::HostService
{
  public:
    explicit NoctuaHostAdapter(Noctua_Population_Manager &hosts) : m_Hosts(hosts) {}

    /// The live larva (or cohort member) with this identity, as a host larva; none if dead.
    std::optional<Parasitoids::HostView> Find(Parasitoids::HostId id) const override;
    /// Every live larva, each cohort member as its own host, in identity order.
    std::vector<Parasitoids::HostView> Snapshot() const override;
    /// An accepted attack arrests the larva's pupation (it lives on, never pupates;
    /// a cohort member first becomes an individual). Throws if the host is dead.
    void RecordAcceptedAttack(Parasitoids::HostId id) override;
    /// Always none: the Noctua brood completes by day-degrees, not at a host stage boundary.
    std::optional<Parasitoids::HostBoundaryCompletion>
    TakeBoundaryCompletion(Parasitoids::HostId id) override;
    /// The brood emerges and kills its host. \return False if the host was already dead.
    bool KillForEmergence(Parasitoids::HostId id) override;
    /// Multiply the host's development on one day (Noctua manager's day count)
    /// by the parasitoid's host development factor (0.6 by default).
    void SetDevelopmentMultiplier(Parasitoids::HostId id, int effectiveDay,
                                  double multiplier) override;

  private:
    Noctua_Population_Manager &m_Hosts; ///< The host manager (not owned).
};

/** \brief The Noctua parasitoid's parameters, read from the PARASITOID_NOCTUA_*
 *  Cfg keys declared in NoctuaParasitoidComposition.cpp (X171; moved out of
 *  the parasitoid library by D11, charter refactor N6). Throws if a value is
 *  outside its valid range. */
Parasitoids::Parameters NoctuaParasitoidParameters();

/** \brief Application-lifetime owner of Noctua and its parasitoid (X171).
 *
 * Two independent managers are registered in daily order (TOP_Noctua, then
 * TOP_NoctuaParasitoids); the parasitoid sees its hosts only through the
 * adapter owned here. Both are unregistered before the adapter is destroyed.
 * The parasitoid's parameters come from NoctuaParasitoidParameters(); it is
 * founded inside its hosts by FoundIfDue() (D11, charter refactor N6).
 */
class NoctuaParasitoidComposition final
{
  public:
    NoctuaParasitoidComposition(Landscape *landscape, PopulationManagerList &registry);
    ~NoctuaParasitoidComposition();

    /** \brief Found the parasitoid on its founding day (X171, as X154 for
     *  Pieris): broods are laid directly in a fraction of the attackable
     *  larvae (NOCTUA_PARASITOID_FOUNDER_DAY, NOCTUA_PARASITOID_FOUNDER_FRACTION),
     *  and the number founded is written to the console.
     *  \param runDay Day of the run (0 = first simulated day), called once a
     *  day after the landscape has turned and before the populations step. */
    void FoundIfDue(int runDay);
    /// Open ParasitoidDaily.csv (throws if it exists); the run calls this once.
    /// The parasitoid fills the "primary" columns; there is no hyperparasitoid.
    void OpenDailyTrace();
    /// Write today's line of ParasitoidDaily.csv, if it is open (P6, X214).
    void WriteDailyTrace(int runDay);

    NoctuaParasitoidComposition(const NoctuaParasitoidComposition &) = delete;
    NoctuaParasitoidComposition &operator=(const NoctuaParasitoidComposition &) = delete;

    Noctua_Population_Manager &Hosts() const { return *m_Hosts; }
    std::shared_ptr<Noctua_Population_Manager> HostsShared() const { return m_Hosts; }
    Parasitoid_Population_Manager &Parasitoid() const { return *m_Parasitoids; }

  private:
    PopulationManagerList &m_Registry;                             ///< The application's list of managers (not owned).
    std::shared_ptr<Noctua_Population_Manager> m_Hosts;            ///< The Noctua manager (registered as TOP_Noctua).
    std::unique_ptr<NoctuaHostAdapter> m_HostAdapter;              ///< The parasitoid's view of the hosts.
    std::shared_ptr<Parasitoid_Population_Manager> m_Parasitoids;  ///< The parasitoid manager (TOP_NoctuaParasitoids).
    std::unique_ptr<ParasitoidDailyTrace> m_Trace; ///< ParasitoidDaily.csv, when opened.
};
} // namespace PopulationCouplings

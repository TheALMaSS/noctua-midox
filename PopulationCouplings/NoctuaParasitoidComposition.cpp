/** \file NoctuaParasitoidComposition.cpp
 * \brief The optional Noctua parasitoid (formal model p. 16; X171): its
 * PARASITOID_NOCTUA_* and NOCTUA_PARASITOID_* keys, the host adapter and
 * the composition that registers the two managers (see
 * NoctuaParasitoidComposition.h). Used only when the application key
 * NOCTUA_WITH_PARASITOIDS is set (BatchALMaSS/ALMaSS_CmdLine.cpp). The
 * parasitoid's own random draws are made in the parasitoid library
 * (Parasitoids/), outside the Noctua code.
 */
#include "NoctuaParasitoidComposition.h"
#include "ParasitoidDailyTrace.h"
#include "../Noctua/Noctua_Population_Manager.h"

#include <iostream>
#include <stdexcept>
#include <utility>

namespace
{
/// Parasitoid of Noctua pronuba (formal model Topping & Pettersson 2025,
/// p. 16: "a parasitoid model of the type suggested for Pieris napi"; X171).
/// Attacks the surface larvae, instars 1-6 (sub-stages 0-5): instar 7 and the
/// prepupa are in the soil (p. 10). All other values are the parasitoid
/// library's reference values (RoleDefaults and the constructor defaults,
/// diapause day length 15.5 h), not the calibrated values of the Pieris
/// primary (user decision X171; fitting values). One value is added, a summer
/// delay of the cocoon (user decision X171): Noctua larvae are absent from June to
/// mid-August, so cocoons formed in spring wait until the day length falls to
/// 15.0 h (about 17 August at the DK_ID300 site). [Unsupported by literature]
/// Chosen so that adults emerge, after 130 day-degrees, when the autumn
/// larvae have hatched.
/// Declared here, not in the parasitoid library, so that the library holds no
/// host-species values (D11, charter refactor N6). The constructor generates
/// 30 keys PARASITOID_NOCTUA_* (Parasitoids::ConfiguredParameters, in
/// Parasitoid.h): host kind 0 (host larva), stages 0-5 (instars 1-6), host
/// development factor 0.6, summer delay 15.0 h; the rest take the library's
/// reference defaults (RoleDefaults). The compiled default of
/// PARASITOID_NOCTUA_EGGS_PER_HOST is 1; the ordinary scenario
/// (Noctua/tests/noctua_ordinary.cfg) sets 5, as the Pieris primary (X155;
/// MIDox discrepancy MXD-N13). Calibration ran without this parasitoid (it
/// dies out, N-6); kept as implemented (NOC-21, user Q-DOC-1).
// Deviation NOC-21: cocoon summer delay until the day length falls to 15.0 h (X171).
Parasitoids::ConfiguredParameters cfg_NoctuaParasitoid("PARASITOID_NOCTUA_", 0, 5, 0.6, 15.0);
/// Run day on which the Noctua parasitoid is founded inside its hosts (X171,
/// as X154 for Pieris): day 260 of year 1. [Unsupported by literature]
/// Fitting value.
// Deviation NOC-26: parasitoid founded in 50% of attackable larvae on day 260 of year 1 (X171, X205).
CfgInt cfg_NoctuaParasitoidFounderDay("NOCTUA_PARASITOID_FOUNDER_DAY", CFG_CUSTOM, 260, 0, 100000);
/// Proportion of the attackable Noctua larvae given a brood at founding.
/// [Unsupported by literature] Starting value 0.5 (user decision X171, as
/// X154); fitting value.
CfgFloat cfg_NoctuaParasitoidFounderFraction("NOCTUA_PARASITOID_FOUNDER_FRACTION", CFG_CUSTOM, 0.5, 0.0, 1.0);
} // namespace

namespace PopulationCouplings
{
namespace
{
Parasitoids::HostView Translate(const Noctua_Population_Manager::HostView &host)
{
    return {host.id, {Parasitoids::HostKind::HostLarva, host.stage}, host.x, host.y};
}
} // namespace

Parasitoids::Parameters NoctuaParasitoidParameters() { return cfg_NoctuaParasitoid.Read(); }

std::optional<Parasitoids::HostView> NoctuaHostAdapter::Find(Parasitoids::HostId id) const
{
    const auto host = m_Hosts.FindHost(id);
    return host ? std::optional<Parasitoids::HostView>(Translate(*host)) : std::nullopt;
}

std::vector<Parasitoids::HostView> NoctuaHostAdapter::Snapshot() const
{
    std::vector<Parasitoids::HostView> result;
    for (const auto &host : m_Hosts.HostSnapshot()) result.push_back(Translate(host));
    return result;
}

void NoctuaHostAdapter::RecordAcceptedAttack(Parasitoids::HostId id)
{
    // A parasitised larva does not pupate (as Pieris X150; X171): the host
    // side sees this as an external arrest of its pupation.
    if (!m_Hosts.ArrestHostPupation(id))
        throw std::logic_error("Accepted parasitoid attack has no Noctua host");
}

std::optional<Parasitoids::HostBoundaryCompletion>
NoctuaHostAdapter::TakeBoundaryCompletion(Parasitoids::HostId)
{
    return std::nullopt; // the brood completes by day-degrees, not at a host boundary
}

bool NoctuaHostAdapter::KillForEmergence(Parasitoids::HostId id)
{
    return m_Hosts.KillHostExternally(id);
}

void NoctuaHostAdapter::SetDevelopmentMultiplier(Parasitoids::HostId id, int effectiveDay,
                                                  double multiplier)
{
    m_Hosts.SetExternalDevelopmentMultiplier(id, effectiveDay, multiplier);
}

NoctuaParasitoidComposition::NoctuaParasitoidComposition(
    Landscape *landscape, PopulationManagerList &registry)
    : m_Registry(registry),
      m_Hosts(std::make_shared<Noctua_Population_Manager>(landscape)),
      m_HostAdapter(std::make_unique<NoctuaHostAdapter>(*m_Hosts)),
      m_Parasitoids(std::make_shared<Parasitoid_Population_Manager>(
          landscape, *m_HostAdapter, NoctuaParasitoidParameters()))
{
    m_Registry.SetPopulation(m_Hosts, TOP_Noctua);
    try
    {
        m_Registry.SetPopulation(m_Parasitoids, TOP_NoctuaParasitoids);
    }
    catch (...)
    {
        m_Registry.RemovePopulation(m_Hosts, TOP_Noctua);
        throw;
    }
}

NoctuaParasitoidComposition::~NoctuaParasitoidComposition()
{
    m_Registry.RemovePopulation(m_Parasitoids, TOP_NoctuaParasitoids);
    m_Registry.RemovePopulation(m_Hosts, TOP_Noctua);
}

void NoctuaParasitoidComposition::FoundIfDue(int runDay)
{
    if (runDay != cfg_NoctuaParasitoidFounderDay.value()) return;
    // Broods laid directly in a fraction of the attackable larvae (X171, as X154).
    const int founders = m_Parasitoids->FoundInHosts(cfg_NoctuaParasitoidFounderFraction.value());
    std::cout << "NOCTUA_PARASITOID_FOUNDERS day=" << runDay << " broods=" << founders << std::endl;
}

void NoctuaParasitoidComposition::OpenDailyTrace()
{
    m_Trace = std::make_unique<ParasitoidDailyTrace>();
}

void NoctuaParasitoidComposition::WriteDailyTrace(int runDay)
{
    if (m_Trace) m_Trace->Write(runDay, *m_Parasitoids, nullptr);
}
} // namespace PopulationCouplings

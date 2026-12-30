/** \file Lepidoptera_Adult.cpp
 * \brief The nightly nectar sugar cap of the lepidoptera adults (see
 * Lepidoptera_Adult.h). Deterministic: no random draw.
 */
#include "Lepidoptera_Adult.h"
#include <algorithm>
#include <cmath>

Lepidoptera_Adult::Lepidoptera_Adult(int x, int y, Landscape* landscape,
                                     double mass_mg, double daily_nectar_sugar_limit_mg,
                                     TTypeOfPollinatorAdultState initial_state)
    : Pollinator_Adult(x, y, landscape, mass_mg, initial_state),
      m_DailyNectarSugarLimitMg(daily_nectar_sugar_limit_mg)
{
}

double Lepidoptera_Adult::RemainingNectarAllowance() const
{
    return std::max(0.0, m_DailyNectarSugarLimitMg - m_NectarSugarConsumedToday);
}

double Lepidoptera_Adult::ConsumeNectarSugar(double offered_mg)
{
    if (!std::isfinite(offered_mg) || offered_mg < 0.0) return 0.0;
    const double consumed = std::min(offered_mg, RemainingNectarAllowance());
    m_NectarSugarConsumedToday += consumed;
    return consumed;
}

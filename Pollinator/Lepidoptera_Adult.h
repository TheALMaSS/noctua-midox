#pragma once
/** \file Lepidoptera_Adult.h
 * \brief Lepidoptera_Adult, the shared base of the Pieris napi and Noctua
 * pronuba adults (between Pollinator_Adult and the species class; charter
 * rule 1). It holds only the daily (nightly) nectar sugar cap.
 */

#include "Pollinator_Adult.h"

/** \brief Intermediate base for lepidoptera adults (Pieris, Noctua).
 *
 * Adds daily nectar intake tracking with a configurable sugar cap. It has no
 * lifespan mechanism: each species keeps its own (Pieris degree-day ageing;
 * Noctua a count of active nights, X205, in Noctua::AdultTiming); each
 * species implements its own st_ states.
 *
 * Concrete lepidoptera species inherit from this and override the st_
 * state methods of Pollinator_Adult: Pieris_Adult (X142) and Noctua_Female
 * (X143). Both feed on the shared flower patches and pay their costs on
 * the shared gut and two-pool account of Pollinator_Adult (Pieris M4, X252;
 * Noctua M5, X253); the daily (nightly) sugar cap is kept here.
 */
class Lepidoptera_Adult : public Pollinator_Adult {
public:
    Lepidoptera_Adult(int x, int y, Landscape* landscape, double mass_mg,
                      double daily_nectar_sugar_limit_mg,
                      TTypeOfPollinatorAdultState initial_state = TTypeOfPollinatorAdultState::toPAS_Initial);

    /// Daily nectar sugar consumed so far (mg).
    double NectarSugarConsumedToday() const { return m_NectarSugarConsumedToday; }

    /// Remaining nectar sugar allowance for today (mg).
    double RemainingNectarAllowance() const;

    /// Record nectar sugar consumption. Returns actual amount consumed
    /// (may be less than offered if daily limit reached). A negative or
    /// non-finite offer is ignored (0 consumed).
    double ConsumeNectarSugar(double offered_mg);

protected:
    /// Reset daily nectar tracking. Called by species at start of active day.
    void ResetDailyNectar() { m_NectarSugarConsumedToday = 0.0; }

    double m_DailyNectarSugarLimitMg;          ///< Tonight's (today's) sugar cap (mg of sugar), set at creation by the species.
    double m_NectarSugarConsumedToday = 0.0;   ///< Sugar taken since the last ResetDailyNectar() (mg).
};

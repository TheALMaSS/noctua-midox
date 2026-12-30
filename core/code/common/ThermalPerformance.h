#pragma once
/** \file ThermalPerformance.h
 * \brief <B>The Lobry-Rosso-Flandrois temperature-response curve, shared by
 * several ALMaSS insects.</B>
 *
 * A rate (development per day) or a share (stage survival) that rises from 0
 * at a minimum temperature to its optimum value at an optimum temperature
 * and falls back to 0 at a maximum temperature: the cardinal temperature
 * model with inflection (Lobry et al. 1991; Rosso, Lobry & Flandrois 1993,
 * J. Theor. Biol. 162: 447-463, https://doi.org/10.1006/jtbi.1993.1099), as
 * the formal models of the ALMaSS insects use it. Callers include Eristalis (pupal
 * development, formal model Eq. 9; pupal survival, Eq. 26), Noctua and
 * Pieris. The helper has no state and no random draws.
 */

/** \brief The four values of one curve, set by the calling species.
 *
 * The temperatures must rise: minimum < optimum < maximum (the curve is not
 * defined otherwise). */
struct ThermalPerformanceParameters {
	double optimum_rate;        ///< Value at the optimum temperature, in the units of the modelled response (e.g. per day, or a fraction).
	double minimum_temperature; ///< Temperature (°C) below which the response is 0.
	double optimum_temperature; ///< Temperature (°C) at which the response is optimum_rate.
	double maximum_temperature; ///< Temperature (°C) above which the response is 0.
};

/** \brief The response at this temperature.
 *
 * R(T) = R_opt (T - T_max)(T - T_min)² /
 * ((T_opt - T_min)[(T_opt - T_min)(T - T_opt) - (T_opt - T_max)(T_opt + T_min - 2T)])
 * for T_min <= T <= T_max, and 0 outside that range (the limits themselves
 * give 0).
 * \param temperature Temperature (°C), e.g. the day's mean air temperature.
 * \param parameters The curve's optimum value and cardinal temperatures.
 * \return The response, in the units of optimum_rate; 0 outside the range.
 *         Not clamped: callers that need a probability clamp it. */
double ThermalPerformance(
	double temperature,
	const ThermalPerformanceParameters& parameters);

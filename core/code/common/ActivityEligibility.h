#pragma once

#include <array>
#include <stdexcept>
#include <cmath>

/** \file ActivityEligibility.h
 * \brief <B>Hourly weather gate on insect activity, shared by several species.</B>
 *
 * Counts the hours of a day's activity window (daylight for day-active
 * insects, night for night-active ones) in which the weather allows an
 * insect to fly: the hour's air temperature lies within a lower and an upper
 * limit, and its rain and (optionally) its wind lie below their limits. Each
 * species supplies the window (from the day's sunrise and sunset) and the
 * limits (Thresholds); the helper returns the number of open hours and the
 * open share of the window (Result).
 *
 * The temperature gate is a step: an hour is open or shut, with no partial
 * hours. Every caller uses it so:
 *  - Eristalis (diurnal window, AssessDiurnal): the lower limit is the
 *    female's own threshold for the day, drawn by the species between the
 *    no-activity and full-activity temperatures of the formal model's Eq. 10
 *    (7-15 °C), which realises Eq. 10's graded share of active females
 *    across the population (Deviation ERI-21); upper limit 30 °C (Jarlan et
 *    al. 1997); rain and wind gates always on. The species, not this helper,
 *    makes the draw.
 *  - Pieris napi (diurnal window, strict "greater than" temperature test).
 *  - Noctua pronuba (nocturnal window, AssessNocturnal; single hours,
 *    AssessWindow).
 * The helper itself has no species-specific logic, no landscape access and
 * no random draws; its results depend only on its arguments.
 */

namespace ActivityEligibility {

/** \brief The weather of one clock hour, as the species reads it from the
 *  landscape's hourly (or daily) weather. */
struct HourlyWeather {
    double temperature_c;        ///< Air temperature of the hour (°C).
    double rainfall_mm_per_hour; ///< Rain in the hour (mm/h).
    double wind_m_per_sec;       ///< Wind speed in the hour (m/s).
};

/** \brief The weather limits within which an insect can be active in an
 *  hour; set by each species from its own parameters.
 *
 * An hour is open when all of these hold: temperature at or above
 * min_temperature_c (strictly above if strict_temperature), temperature at
 * or below max_temperature_c, rain below max_rainfall_mm_per_hour, and, if
 * use_wind_gate, wind below max_wind_m_per_sec. The defaults leave only the
 * lower temperature limit (0 °C) and a rain limit of 100 mm/h; species set
 * the values they use.
 */
struct Thresholds {
    /// Lower temperature limit (°C): the hour is open if its temperature is
    /// at or above this (above it if strict_temperature). A very low value
    /// turns the lower limit off. For Eristalis it is the female's own
    /// threshold of the day (Eq. 10, see the file description).
    double min_temperature_c = 0.0;

    /// Upper temperature limit (°C): the hour is open only if its
    /// temperature is at or below this. Default very high (no upper limit).
    /// Eristalis uses 30 °C (formal model p. 17, after Jarlan et al. 1997;
    /// X166).
    double max_temperature_c = 1.0e9;

    /// True: the lower temperature test is strict (temperature > limit), not
    /// at-or-above. Pieris uses the strict test to match its reference
    /// implementation.
    bool strict_temperature = false;

    /// Rain limit (mm/h): the hour is open only if its rain is below this. A
    /// very high value turns the limit off.
    double max_rainfall_mm_per_hour = 100.0;

    /// Wind limit (m/s): the hour is open only if its wind is below this,
    /// when use_wind_gate is true. Ignored when use_wind_gate is false (the
    /// wind gate is switched by that flag, not by this value).
    double max_wind_m_per_sec = 0.0;

    /// True: apply the wind limit. False: wind is ignored whatever
    /// max_wind_m_per_sec says.
    bool use_wind_gate = false;
};

/** \brief The outcome of one assessment of an activity window. */
struct Result {
    double eligible_hours = 0.0;   ///< Number of whole clock hours in the window that are open (hours).
    double total_hours = 0.0;      ///< Length of the window (hours); see each function for how it is measured.
    double active_fraction = 0.0;  ///< eligible_hours / total_hours, or 0 if total_hours is 0.
};

/** \brief Assess the clock hours start_hour to end_hour - 1 of a day.
 *
 * \param weather  The day's 24 hourly records (index = hour 0-23).
 * \param start_hour  First hour of the window (inclusive), 0-23.
 * \param end_hour    End of the window (exclusive), 0-24. A night window
 *                    that wraps midnight needs two calls (sunset to 24, then
 *                    0 to sunrise) or AssessNocturnal().
 * \param thresholds  The species' weather limits.
 * \return Open hours, the number of hours in the window, and their ratio.
 * \throws std::invalid_argument if the hours are outside 0-24 or reversed. */
Result AssessWindow(const std::array<HourlyWeather, 24>& weather,
                    int start_hour, int end_hour,
                    const Thresholds& thresholds);

/** \brief Assess a day-active insect's window, sunrise to sunset.
 *
 * Sunrise and sunset are in fractional hours after midnight (e.g. 6.5 =
 * 06:30). The hours tested are the whole clock hours from floor(sunrise) to
 * floor(sunset) inclusive (at most hour 23), the convention of the earlier
 * Pieris and Scripta code: the hours that contain sunrise and sunset count
 * in full. total_hours, in contrast, is the exact day length (sunset -
 * sunrise), so active_fraction can slightly exceed 1 on a day on which every
 * hour is open. Eristalis reads only eligible_hours (the number of open
 * hours, which sets her foraging time; LAY-1).
 * \param weather  The day's 24 hourly records.
 * \param sunrise_hours  Sunrise (h after midnight, 0-24).
 * \param sunset_hours  Sunset (h after midnight, sunrise-24); equal to
 *                      sunrise gives an empty window (all results 0).
 * \param thresholds  The species' weather limits.
 * \throws std::invalid_argument if sunrise or sunset is not finite, outside
 *         0-24, or sunrise is after sunset. */
Result AssessDiurnal(const std::array<HourlyWeather, 24>& weather,
                     double sunrise_hours, double sunset_hours,
                     const Thresholds& thresholds);

/** \brief Assess a night-active insect's window, sunset to sunrise across
 *  midnight.
 *
 * The hours tested are floor(sunset) to 23, then 0 to floor(sunrise) - 1;
 * total_hours is the number of hours tested.
 * \throws std::invalid_argument as AssessDiurnal(). */
Result AssessNocturnal(const std::array<HourlyWeather, 24>& weather,
                       double sunrise_hours, double sunset_hours,
                       const Thresholds& thresholds);

} // namespace ActivityEligibility

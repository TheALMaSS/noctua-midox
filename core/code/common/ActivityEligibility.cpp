/** \file ActivityEligibility.cpp
 * \brief Hourly weather gate on insect activity (see ActivityEligibility.h). */
#include "ActivityEligibility.h"

namespace ActivityEligibility {

namespace {
/// True if the hour's weather lies within every limit of t (Thresholds).
bool HourEligible(const HourlyWeather& w, const Thresholds& t)
{
    if (t.strict_temperature ? w.temperature_c <= t.min_temperature_c
                             : w.temperature_c < t.min_temperature_c) return false;
    if (w.temperature_c > t.max_temperature_c) return false;
    if (w.rainfall_mm_per_hour >= t.max_rainfall_mm_per_hour) return false;
    if (t.use_wind_gate && w.wind_m_per_sec >= t.max_wind_m_per_sec) return false;
    return true;
}

/// Pack the counts, with the open share (0 if the window is empty).
Result MakeResult(double eligible, double total)
{
    return {eligible, total, total > 0.0 ? eligible / total : 0.0};
}
} // namespace

Result AssessWindow(const std::array<HourlyWeather, 24>& weather,
                    int start_hour, int end_hour,
                    const Thresholds& thresholds)
{
    if (start_hour < 0 || end_hour > 24 || start_hour > end_hour)
        throw std::invalid_argument("Invalid activity eligibility hour range");
    double eligible = 0.0, total = 0.0;
    for (int h = start_hour; h < end_hour; ++h) {
        total += 1.0;
        if (HourEligible(weather[h], thresholds))
            eligible += 1.0;
    }
    return MakeResult(eligible, total);
}

Result AssessDiurnal(const std::array<HourlyWeather, 24>& weather,
                     double sunrise_hours, double sunset_hours,
                     const Thresholds& thresholds)
{
    if (!std::isfinite(sunrise_hours) || !std::isfinite(sunset_hours) ||
        sunrise_hours < 0 || sunset_hours > 24 || sunrise_hours > sunset_hours)
        throw std::invalid_argument("Invalid diurnal activity window");
    if (sunrise_hours == sunset_hours)
        return {0.0, 0.0, 0.0};
    const int start = static_cast<int>(sunrise_hours);
    const int end = static_cast<int>(sunset_hours);
    // Inclusive loop to match existing Pieris/Scripta convention:
    // hours from floor(sunrise) up to and including floor(sunset), capped at 23.
    // The window length passed to MakeResult is the exact day length, not
    // the number of hours tested (see AssessDiurnal() in the header).
    double eligible = 0.0, total = 0.0;
    for (int h = start; h <= end && h < 24; ++h) {
        total += 1.0;
        if (HourEligible(weather[h], thresholds))
            eligible += 1.0;
    }
    return MakeResult(eligible, sunset_hours - sunrise_hours);
}

Result AssessNocturnal(const std::array<HourlyWeather, 24>& weather,
                       double sunrise_hours, double sunset_hours,
                       const Thresholds& thresholds)
{
    if (!std::isfinite(sunrise_hours) || !std::isfinite(sunset_hours) ||
        sunrise_hours < 0 || sunset_hours > 24 || sunrise_hours > sunset_hours)
        throw std::invalid_argument("Invalid nocturnal activity window");
    const int sunset_int = static_cast<int>(sunset_hours);
    const int sunrise_int = static_cast<int>(sunrise_hours);
    double eligible = 0.0, total = 0.0;
    // Evening: sunset to midnight
    for (int h = sunset_int; h < 24; ++h) {
        total += 1.0;
        if (HourEligible(weather[h], thresholds))
            eligible += 1.0;
    }
    // Pre-dawn: midnight to sunrise
    for (int h = 0; h < sunrise_int; ++h) {
        total += 1.0;
        if (HourEligible(weather[h], thresholds))
            eligible += 1.0;
    }
    return MakeResult(eligible, total);
}

} // namespace ActivityEligibility

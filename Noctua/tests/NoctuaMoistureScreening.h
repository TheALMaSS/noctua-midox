#pragma once

#include "../Noctua_Population_Manager.h"
#include <cmath>
#include <cstddef>
#include <stdexcept>

namespace Noctua::diagnostic {

/// Fixed-location, fixed-response history for an offline sensitivity experiment.
/// Not an animal, stage duration, population forecast or live missing-data policy.
struct MoistureHistory {
	std::size_t days = 0, missing_days = 0, wet_limit_days = 0, dry_limit_days = 0;
	double log_survival = 0.0;

	void Add(const MoistureExposure& exposure, const MoistureSurvivalParameters& parameters)
	{
		if ((exposure.status == MoistureExposureStatus::Available) != exposure.observation.has_value())
			throw std::invalid_argument("Screening exposure status/value mismatch");
		// Use the production kernel, including validation when an input is missing.
		const auto survival = MoistureDailySurvivalFactor(exposure.observation
			? std::optional<double>(exposure.observation->suction_mpa) : std::nullopt, parameters);
		++days;
		if (!survival) { ++missing_days; return; }
		wet_limit_days += exposure.observation->numerical_boundary == MoistureNumericalBoundary::WetLimit;
		dry_limit_days += exposure.observation->numerical_boundary == MoistureNumericalBoundary::DryLimit;
		log_survival += std::log(*survival); // log(0) = -infinity: zero remains zero.
	}

	std::optional<double> Survival(std::size_t expected_days) const
	{
		if (expected_days == 0 || days != expected_days)
			throw std::invalid_argument("Screening history does not cover the requested interval");
		if (missing_days) return std::nullopt; // Exclude the entire incomplete history.
		return std::exp(log_survival);
	}
};

} // namespace Noctua::diagnostic

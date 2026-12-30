#pragma once

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace Noctua::diagnostic {

/// Descriptive statistics of the supplied observations only, with no biological
/// thresholds, weighting, filtering, fitting or missing-value substitution.
struct DistributionSummary {
	std::size_t count;
	double minimum;
	double p01;
	double p05;
	double median;
	double p95;
	double p99;
	double maximum;
};

/// Sorts a private copy. Percentiles use linear interpolation at p * (n - 1),
/// including both sample endpoints. Empty or non-finite input is rejected;
/// any finite signed value is allowed, leaving units and validity to the caller.
inline DistributionSummary Summarise(std::vector<double> values)
{
	if (values.empty())
		throw std::invalid_argument("Cannot summarise an empty distribution");
	for (double value : values)
		if (!std::isfinite(value))
			throw std::invalid_argument("Distribution observations must be finite");
	std::sort(values.begin(), values.end());

	const auto quantile = [&values](double probability) {
		const double position = probability * static_cast<double>(values.size() - 1);
		const auto lower = static_cast<std::size_t>(position);
		const auto upper = std::min(lower + 1, values.size() - 1);
		const double fraction = position - static_cast<double>(lower);
		const double a = values[lower];
		const double b = values[upper];
		if (a == b || fraction == 0.0) return a;
		// Subtraction can overflow across opposite-sign extreme endpoints. A
		// weighted sum avoids that; same-sign subtraction retains small gaps.
		const double interpolated = a < 0.0 && b > 0.0
			? (1.0 - fraction) * a + fraction * b
			: a + fraction * (b - a);
		// Keep rounding at an endpoint within the observed range.
		return std::max(a, std::min(b, interpolated));
	};

	return {values.size(), values.front(), quantile(0.01), quantile(0.05),
		quantile(0.5), quantile(0.95), quantile(0.99), values.back()};
}

} // namespace Noctua::diagnostic

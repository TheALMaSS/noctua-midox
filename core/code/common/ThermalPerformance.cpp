/** \file ThermalPerformance.cpp
 * \brief The Lobry-Rosso-Flandrois curve (see ThermalPerformance.h). */
#include "ThermalPerformance.h"

double ThermalPerformance(
	const double temperature,
	const ThermalPerformanceParameters& parameters)
{
	if (temperature < parameters.minimum_temperature
		|| temperature > parameters.maximum_temperature) {
		return 0.0;
	}

	const double minimum = parameters.minimum_temperature;
	const double optimum = parameters.optimum_temperature;
	const double maximum = parameters.maximum_temperature;
	const double numerator =
		(temperature - maximum)
		* (temperature - minimum)
		* (temperature - minimum);
	const double denominator =
		(optimum - minimum)
		* ((optimum - minimum) * (temperature - optimum)
			- (optimum - maximum)
				* (optimum + minimum - 2.0 * temperature));
	return parameters.optimum_rate * numerator / denominator;
}

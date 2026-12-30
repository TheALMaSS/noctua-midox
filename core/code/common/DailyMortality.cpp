/** \file DailyMortality.cpp
 * \brief The daily survival test (see DailyMortality.h). */
#include "DailyMortality.h"

#include <algorithm>

double BoundedDailyMortalityProbability(
	const double configured_probability)
{
	return std::clamp(configured_probability, 0.0, 1.0);
}

bool DailyMortalityOccurs(
	const double configured_probability,
	const double unit_uniform_draw)
{
	return unit_uniform_draw
		< BoundedDailyMortalityProbability(configured_probability);
}

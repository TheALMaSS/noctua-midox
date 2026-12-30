#pragma once
/** \file DailyMortality.h
 * \brief <B>The daily survival test (a Bernoulli trial), shared by several
 * species.</B>
 *
 * The species computes an animal's probability of dying today from its own
 * equations (e.g. Eristalis: egg Eq. 23, larval Eq. 24-25 and Eq. 3, pupal
 * Eq. 26, adult background mortality) and draws a uniform number from the
 * ALMaSS random stream; this helper only compares the two. It makes no draw
 * itself, so the caller owns the random sequence. Callers include Eristalis
 * and Noctua. To be inlined in each species (plan item X1 / D14 part 1; not
 * yet done).
 */

/** \brief The configured probability held within 0-1.
 * \param configured_probability The species' daily mortality probability.
 * \return The same value clamped to [0, 1]. */
double BoundedDailyMortalityProbability(double configured_probability);

/** \brief True if the animal dies today.
 *
 * Death occurs when the draw is strictly below the probability (held within
 * 0-1), so a probability of 0 never kills and 1 always kills (the draw is
 * below 1).
 * \param configured_probability Probability of dying today (fraction).
 * \param unit_uniform_draw A uniform draw on [0, 1) supplied by the caller.
 * \return True: the animal dies today. */
bool DailyMortalityOccurs(
	double configured_probability,
	double unit_uniform_draw);

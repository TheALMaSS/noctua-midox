/** \file Pollinator_FlowerPatches.cpp
 * \brief The flower-patch food supply and the weighted patch choice (see
 * Pollinator_FlowerPatches.h). The supply reads and debits the landscape's
 * flower resources and makes no random draw; the choice,
 * SelectFoodPatchTarget(), uses the one uniform draw the adult passes in.
 */
#include "Pollinator_FlowerPatches.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <vector>

namespace Pollinator {

// ============================================================================
// Flower resources and access points
// ============================================================================

double AvailableNutrientMass(const LocalFlowerResource resource)
{
	if (resource.curve_quantity <= 0.0
		|| resource.curve_quality <= 0.0
		|| resource.local_quantity <= 0.0) {
		return 0.0;
	}
	return resource.local_quantity
		* resource.curve_quality / resource.curve_quantity;
}

ElementAccessPoint FindElementAccessPoint(
	Landscape* const landscape,
	LE* const element)
{
	const int landscape_width = landscape->SupplySimAreaWidth();
	const int landscape_height = landscape->SupplySimAreaHeight();
	const int element_id = element->GetPoly();
	const auto belongs_to_element = [=](const int x, const int y) {
		return x >= 0 && x < landscape_width
			&& y >= 0 && y < landscape_height
			&& landscape->SupplyPolyLEptr(x, y)->GetPoly() == element_id;
	};

	if (belongs_to_element(element->GetCentroidX(), element->GetCentroidY())) {
		return {element->GetCentroidX(), element->GetCentroidY()};
	}
	if (belongs_to_element(element->GetValidX(), element->GetValidY())) {
		return {element->GetValidX(), element->GetValidY()};
	}

	const int minimum_x = std::max(0, element->GetMinX());
	const int maximum_x = std::min(landscape_width - 1, element->GetMaxX());
	const int minimum_y = std::max(0, element->GetMinY());
	const int maximum_y = std::min(landscape_height - 1, element->GetMaxY());
	if (maximum_x < minimum_x || maximum_y < minimum_y) {
		return {-1, -1};
	}
	for (int y = minimum_y; y <= maximum_y; ++y) {
		for (int x = minimum_x; x <= maximum_x; ++x) {
			if (belongs_to_element(x, y)) {
				return {x, y};
			}
		}
	}

	return {-1, -1};
}

// ============================================================================
// Food patch catalogue
// ============================================================================

namespace {

int ShortestWrappedDelta(const int from, const int to, const int extent)
{
	int delta = to - from;
	const int half_extent = extent / 2;
	if (delta > half_extent) {
		delta -= extent;
	} else if (delta < -half_extent) {
		delta += extent;
	}
	return delta;
}

/// Side of a spatial-index cell (m). Computational only (lead, 27 October
/// 2026): about the smallest search radius in use (Scripta 200 m), so a query
/// visits few cells; any value gives the same candidates.
constexpr int FoodPatchIndexCellSize = 250;

} // namespace

int FoodPatchCatalogue::CellOf(
	const int position,
	const int extent,
	const int cell_count)
{
	// Cells of near-equal width (at least FoodPatchIndexCellSize m each):
	// cell = position x cell_count / extent.
	return static_cast<int>(
		static_cast<long long>(position) * cell_count / extent);
}

std::vector<int> FoodPatchCatalogue::CellsWithinReach(
	const int from,
	const int reach,
	const int extent,
	const int cell_count)
{
	std::vector<int> cells;
	if (2LL * reach + 1 >= extent || cell_count <= 1) {
		for (int cell = 0; cell < cell_count; ++cell) {
			cells.push_back(cell);
		}
		return cells;
	}
	// Step along [from - reach, from + reach] by the narrowest cell width, so
	// no cell is stepped over, then add the far end; wrap toroidally.
	const int step = std::max(1, extent / cell_count);
	const auto add = [&](const int unwrapped) {
		const int wrapped = ((unwrapped % extent) + extent) % extent;
		cells.push_back(CellOf(wrapped, extent, cell_count));
	};
	for (int position = from - reach; position < from + reach; position += step) {
		add(position);
	}
	add(from + reach);
	std::sort(cells.begin(), cells.end());
	cells.erase(std::unique(cells.begin(), cells.end()), cells.end());
	return cells;
}

void FoodPatchCatalogue::Rebuild(
	const int landscape_width,
	const int landscape_height,
	std::vector<FoodPatch> patches)
{
	assert(landscape_width > 0);
	assert(landscape_height > 0);
	for (const FoodPatch& patch : patches) {
		assert(patch.patch_id >= 0);
		assert(patch.x >= 0 && patch.x < landscape_width);
		assert(patch.y >= 0 && patch.y < landscape_height);
		assert(patch.attractiveness >= 0.0);
	}
	m_LandscapeWidth = landscape_width;
	m_LandscapeHeight = landscape_height;
	m_Patches = std::move(patches);

	// Bucket the patches by grid cell (counting sort, so each cell keeps the
	// catalogue order).
	m_CellsX = std::max(1, landscape_width / FoodPatchIndexCellSize);
	m_CellsY = std::max(1, landscape_height / FoodPatchIndexCellSize);
	const std::size_t cell_total =
		static_cast<std::size_t>(m_CellsX) * static_cast<std::size_t>(m_CellsY);
	m_CellStart.assign(cell_total + 1, 0);
	std::vector<int> patch_cell(m_Patches.size());
	for (std::size_t i = 0; i < m_Patches.size(); ++i) {
		const int cell =
			CellOf(m_Patches[i].y, m_LandscapeHeight, m_CellsY) * m_CellsX
			+ CellOf(m_Patches[i].x, m_LandscapeWidth, m_CellsX);
		patch_cell[i] = cell;
		++m_CellStart[static_cast<std::size_t>(cell) + 1];
	}
	for (std::size_t cell = 0; cell < cell_total; ++cell) {
		m_CellStart[cell + 1] += m_CellStart[cell];
	}
	m_CellPatches.assign(m_Patches.size(), 0);
	std::vector<int> next(m_CellStart.begin(), m_CellStart.end() - 1);
	for (std::size_t i = 0; i < m_Patches.size(); ++i) {
		m_CellPatches[static_cast<std::size_t>(next[patch_cell[i]]++)] =
			static_cast<int>(i);
	}
}

const std::vector<FoodPatch>& FoodPatchCatalogue::Patches() const
{
	return m_Patches;
}

std::vector<FoodPatchCandidate> FoodPatchCatalogue::QueryCandidates(
	const int from_x,
	const int from_y,
	const double maximum_distance) const
{
	assert(m_LandscapeWidth > 0);
	assert(m_LandscapeHeight > 0);
	assert(from_x >= 0 && from_x < m_LandscapeWidth);
	assert(from_y >= 0 && from_y < m_LandscapeHeight);
	assert(maximum_distance >= 0.0);

	// Only the index cells within reach can hold a patch within
	// maximum_distance (+1 m margin for rounding); the filter below is the
	// full-scan test, and the sort fixes the order, so the result is the same.
	const int reach = static_cast<int>(std::ceil(maximum_distance)) + 1;
	const std::vector<int> cells_x =
		CellsWithinReach(from_x, reach, m_LandscapeWidth, m_CellsX);
	const std::vector<int> cells_y =
		CellsWithinReach(from_y, reach, m_LandscapeHeight, m_CellsY);

	std::vector<FoodPatchCandidate> candidates;
	for (const int cell_y : cells_y) {
		for (const int cell_x : cells_x) {
			const std::size_t cell =
				static_cast<std::size_t>(cell_y) * static_cast<std::size_t>(m_CellsX)
				+ static_cast<std::size_t>(cell_x);
			for (int k = m_CellStart[cell]; k < m_CellStart[cell + 1]; ++k) {
				const FoodPatch& patch =
					m_Patches[static_cast<std::size_t>(m_CellPatches[static_cast<std::size_t>(k)])];
				if (patch.attractiveness <= 0.0) {
					continue;
				}
				const int delta_x = ShortestWrappedDelta(
					from_x, patch.x, m_LandscapeWidth);
				const int delta_y = ShortestWrappedDelta(
					from_y, patch.y, m_LandscapeHeight);
				// Integer prefilter (E-4, user 23 October 2026): a patch whose squared
				// distance exceeds the squared radius is out of range whatever hypot
				// rounds to, so skip it before the exact distance. Computational only;
				// the candidates and their distances are unchanged.
				const double squared = static_cast<double>(delta_x) * delta_x
					+ static_cast<double>(delta_y) * delta_y;
				if (squared > maximum_distance * maximum_distance * (1.0 + 1e-12) + 1.0) {
					continue;
				}
				const double distance = std::hypot(
					static_cast<double>(delta_x),
					static_cast<double>(delta_y));
				if (distance <= maximum_distance) {
					candidates.push_back({
						patch.patch_id,
						patch.x,
						patch.y,
						distance,
						patch.attractiveness
					});
				}
			}
		}
	}

	std::sort(candidates.begin(), candidates.end(),
		[](const FoodPatchCandidate& left,
			const FoodPatchCandidate& right) {
			if (left.distance != right.distance) {
				return left.distance < right.distance;
			}
			return left.patch_id < right.patch_id;
		});
	return candidates;
}

// ============================================================================
// The daily flower-patch supply
// ============================================================================

FlowerPatchSupply::FlowerPatchSupply(Landscape* const landscape)
	: m_TheLandscape(landscape)
{
	assert(landscape != nullptr);
}

void FlowerPatchSupply::SetCompetitionShare(const double share)
{
	if (!(share >= 0.0 && share <= 1.0)) {
		throw std::invalid_argument("a species' FLOWER_COMPETITION share must lie in [0, 1]");
	}
	m_CompetitionShare = share;
}

void FlowerPatchSupply::RebuildCatalogues()
{
	std::vector<FoodPatch> pollen_patches;
	std::vector<FoodPatch> nectar_patches;
	const int element_count = m_TheLandscape->SupplyLECount();
	pollen_patches.reserve(element_count);
	nectar_patches.reserve(element_count);
	if (m_AccessPoints.size() != static_cast<std::size_t>(element_count)) {
		// One access point per element, found once: the patch's position for
		// targets and distances. A computational choice, not biology. (Until
		// M3b, up to 16 points were sampled per element, as in handoff entry
		// 42, where a second draw chose among them; only the first was used,
		// so keeping only that one changes no output.)
		m_AccessPoints.assign(static_cast<std::size_t>(element_count), {});
		for (int i = 0; i < element_count; ++i) {
			m_AccessPoints[static_cast<std::size_t>(i)] =
				FindElementAccessPoint(m_TheLandscape, m_TheLandscape->SupplyLEPointer(i));
		}
	}

	for (int i = 0; i < element_count; ++i) {
		LE* const element = m_TheLandscape->SupplyLEPointer(i);
		const ElementAccessPoint access = m_AccessPoints[static_cast<std::size_t>(i)];
		if (access.x < 0 || access.y < 0 || element->GetArea() <= 0.0) {
			continue;
		}

		const auto add_resource_patch = [&, i, access](
			std::vector<FoodPatch>& patches,
			const PollenNectarData curve,
			const double total_quantity) {
			if (curve.m_quantity <= 0.0 || curve.m_quality <= 0.0
				|| total_quantity <= 0.0) {
				return;
			}
			const double nutrient_mass = total_quantity
				* curve.m_quality / curve.m_quantity;
			const double nutrient_density =
				nutrient_mass / element->GetArea();
			if (nutrient_density > 0.0) {
				patches.push_back({
					i, access.x, access.y, nutrient_density});
			}
		};

		add_resource_patch(
			pollen_patches, element->GetPollen(), element->GetTotalPollen());
		add_resource_patch(
			nectar_patches, element->GetNectar(), element->GetTotalNectar());
	}

	// A new day: the landscape has reset every element's stocked-cell index,
	// so forget yesterday's answers (see Stocked()).
	m_StockedPollen.assign(static_cast<std::size_t>(element_count), StockUnknown);
	m_StockedNectar.assign(static_cast<std::size_t>(element_count), StockUnknown);

	const int width = m_TheLandscape->SupplySimAreaWidth();
	const int height = m_TheLandscape->SupplySimAreaHeight();
	m_PollenPatchCatalogue.Rebuild(
		width, height, std::move(pollen_patches));
	m_NectarPatchCatalogue.Rebuild(
		width, height, std::move(nectar_patches));
}

StandingFlowerFood FlowerPatchSupply::FoodAt(const int x, const int y) const
{
	const int patch_id = m_TheLandscape->SupplyPolyRefIndex(x, y);
	LE* const patch = m_TheLandscape->SupplyLEPointer(patch_id);
	StandingFlowerFood food;
	food.patch_id = patch_id;
	food.area_m2 = std::max(0.0, patch->GetArea());
	food.nectar_mg = AvailableNutrientMass({
		patch->GetNectar().m_quantity,
		patch->GetNectar().m_quality,
		std::max(0.0, patch->GetTotalNectar())});
	food.pollen_mg = AvailableNutrientMass({
		patch->GetPollen().m_quantity,
		patch->GetPollen().m_quality,
		std::max(0.0, patch->GetTotalPollen())});
	food.nectar_reachable = Stocked(patch_id, false);
	food.pollen_reachable = Stocked(patch_id, true);
	// Deviation ERI-45, Deviation NOC-33, Deviation PIE-22, Deviation SCR-40:
	// the species sees only the accessible share (1 - s_sp) of the standing
	// food; the rest is used by the other visitors that compete for the
	// resources it needs (FC-2, user decision L-85). At s_sp = 0 nothing is
	// scaled, so the formal rule holds and outputs are unchanged. The share
	// caps each visit only; the daily per-species cap waits for the flower
	// counts (FC-6, L-91). Nothing is removed from the landscape for the
	// other visitors (the FC-1 removal was withdrawn, L-86, and deleted at
	// FC-7); Bombus keeps its own daily allowance (BOM-11, B115-B116).
	if (m_CompetitionShare > 0.0) {
		const double accessible = 1.0 - m_CompetitionShare;
		food.nectar_mg *= accessible;
		food.pollen_mg *= accessible;
	}
	return food;
}

bool FlowerPatchSupply::Stocked(const int patch_id, const bool pollen) const
{
	// Whether the element still has a cell with food that the live cell map
	// can reach, remembered for the rest of the day (E-4, user 23 October
	// 2026; computational, not biology). Valid because, within a day, cell
	// food only falls and only through RemoveResource(), which forgets the
	// answer for that element; RebuildCatalogues() forgets all of them each
	// day, when the landscape resets its stocked-cell indices. Without the
	// cache, the landscape's map lookups for every candidate of every
	// female took most of an Eristalis run (W-Eristalis profile, ER-2).
	std::vector<signed char>& cache = pollen ? m_StockedPollen : m_StockedNectar;
	const std::size_t index = static_cast<std::size_t>(patch_id);
	if (index < cache.size() && cache[index] != StockUnknown) {
		return cache[index] == StockYes;
	}
	const APoint point = pollen
		? m_TheLandscape->SupplyALocPollenPoly(patch_id)
		: m_TheLandscape->SupplyALocNectarPoly(patch_id);
	const bool stocked = point.m_x >= 0;
	if (index < cache.size()) {
		cache[index] = stocked ? StockYes : StockNo;
	}
	return stocked;
}

double FlowerPatchSupply::RemoveResource(
	const int patch_id, const bool pollen, const double requested_quantity)
{
	// Food is about to leave this element's cells: forget whether it is
	// stocked (Stocked()).
	{
		std::vector<signed char>& cache = pollen ? m_StockedPollen : m_StockedNectar;
		const std::size_t index = static_cast<std::size_t>(patch_id);
		if (index < cache.size()) {
			cache[index] = StockUnknown;
		}
	}
	double remaining = std::min(std::max(0.0, requested_quantity),
		std::max(0.0, pollen
			? m_TheLandscape->SupplyTotalPollen(patch_id)
			: m_TheLandscape->SupplyTotalNectar(patch_id)));
	const double requested = remaining;
	while (remaining > 1e-6) {
		const APoint point = pollen
			? m_TheLandscape->SupplyALocPollenPoly(patch_id)
			: m_TheLandscape->SupplyALocNectarPoly(patch_id);
		if (point.m_x < 0 || point.m_y < 0) {
			break;
		}
		const double available = std::max(0.0, pollen
			? m_TheLandscape->SupplyPollenQuantity(point.m_x, point.m_y)
			: m_TheLandscape->SupplyNectarQuantity(point.m_x, point.m_y));
		const double taken = std::min(remaining, available);
		// The cell map is float-valued. Do not debit the double-valued
		// polygon total for an amount too small to alter that cell.
		if (taken <= 0.0
			|| static_cast<float>(available - taken)
				>= static_cast<float>(available)) {
			break;
		}
		if (pollen) {
			m_TheLandscape->RemovePollenInLoc(point.m_x, point.m_y, taken);
		} else {
			m_TheLandscape->RemoveNectarInLoc(point.m_x, point.m_y, taken);
		}
		remaining -= taken;
		const double after = pollen
			? m_TheLandscape->SupplyPollenQuantity(point.m_x, point.m_y)
			: m_TheLandscape->SupplyNectarQuantity(point.m_x, point.m_y);
		if (after >= available) {
			break;
		}
	}
	return requested - remaining;
}

TakenFlowerFood FlowerPatchSupply::Take(
	const int patch_id, const FlowerResourceKind kind, const double nutrient_mg)
{
	assert(kind != FlowerResourceKind::None);
	const bool pollen = kind == FlowerResourceKind::Pollen;
	LE* const patch = m_TheLandscape->SupplyLEPointer(patch_id);
	const PollenNectarData curve = pollen ? patch->GetPollen() : patch->GetNectar();
	if (curve.m_quality <= 0.0 || curve.m_quantity <= 0.0) {
		return {};
	}
	// The curve gives `quality` mg of nutrient per `quantity` of resource.
	double raw_quantity = nutrient_mg * curve.m_quantity / curve.m_quality;
	// The species can take no more than its accessible share (1 - s_sp) of
	// what stands in the element now (FC-2, user decision L-85); what it
	// takes leaves the real patch (RemoveResource()), so a later visit sees
	// (1 - s_sp) of the smaller standing crop. At s_sp = 0 the cap is the
	// standing total, which RemoveResource() applies anyway.
	if (m_CompetitionShare > 0.0) {
		const double standing = std::max(0.0, pollen
			? m_TheLandscape->SupplyTotalPollen(patch_id)
			: m_TheLandscape->SupplyTotalNectar(patch_id));
		raw_quantity = std::min(raw_quantity, (1.0 - m_CompetitionShare) * standing);
	}
	const double removed = RemoveResource(patch_id, pollen, raw_quantity);
	return {removed, removed * curve.m_quality / curve.m_quantity};
}

std::vector<FoodPatchCandidate> FlowerPatchSupply::PatchesInRange(
	const int x,
	const int y,
	const FlowerResourceKind kind,
	const double maximum_distance) const
{
	assert(kind != FlowerResourceKind::None);
	const bool pollen = kind == FlowerResourceKind::Pollen;
	const int current_id = m_TheLandscape->SupplyPolyRefIndex(x, y);
	const FoodPatchCatalogue& catalogue =
		pollen ? m_PollenPatchCatalogue : m_NectarPatchCatalogue;
	std::vector<FoodPatchCandidate> offers;
	for (auto candidate : catalogue.QueryCandidates(x, y, maximum_distance)) {
		if (candidate.patch_id == current_id) {
			continue;
		}
		LE* const patch = m_TheLandscape->SupplyLEPointer(candidate.patch_id);
		const auto curve = pollen ? patch->GetPollen() : patch->GetNectar();
		const double quantity = pollen ? patch->GetTotalPollen() : patch->GetTotalNectar();
		const double area = std::max(0.0, patch->GetArea());
		const bool stocked = Stocked(candidate.patch_id, pollen);
		// The catalogue is the day's start; food taken since may have emptied
		// a patch or its live cells.
		if (curve.m_quantity <= 0.0 || curve.m_quality <= 0.0
			|| quantity <= 0.0 || area <= 0.0 || !stocked) {
			continue;
		}
		candidate.attractiveness = quantity * curve.m_quality / curve.m_quantity;
		// The species weighs a patch by the food it can reach there:
		// (1 - s_sp) of what stands (FC-2). At s_sp = 1 it reaches none, and
		// the patch is not offered.
		if (m_CompetitionShare > 0.0) {
			candidate.attractiveness *= 1.0 - m_CompetitionShare;
			if (!(candidate.attractiveness > 0.0)) {
				continue;
			}
		}
		offers.push_back(candidate);
	}
	return offers;
}

// ============================================================================
// The female's choice of a patch
// ============================================================================

double FoodPatchSelectionWeight(
	const FoodPatchCandidate& candidate,
	const FoodPatchSearchParameters& parameters)
{
	assert(candidate.distance >= 0.0);
	assert(candidate.attractiveness >= 0.0);
	assert(parameters.maximum_distance >= 0.0);
	assert(parameters.distance_offset > 0.0);
	assert(parameters.distance_exponent >= 0.0);
	if (candidate.distance > parameters.maximum_distance
		|| candidate.attractiveness <= 0.0) {
		return 0.0;
	}
	return candidate.attractiveness / std::pow(
		candidate.distance + parameters.distance_offset,
		parameters.distance_exponent);
}

FoodPatchTarget SelectFoodPatchTarget(
	const std::vector<FoodPatchCandidate>& candidates,
	const FoodPatchSearchParameters& parameters,
	const double unit_interval_draw)
{
	// Each candidate's weight is worked out once and kept for the cumulative
	// pass of SelectWeightedFoodPatchTarget() (PI-46). Until PI-46 that pass
	// worked it out again, with its std::pow; FoodPatchSelectionWeight() is a
	// pure function of the candidate and the parameters, so the kept value is
	// the same double and the total, the running sum and the chosen patch are
	// unchanged (D7 note, pieris_log.md PI-46). The buffer is kept between
	// calls (one per thread), so a choice allocates no memory once it has
	// grown.
	static thread_local std::vector<double> weights;
	weights.clear();
	for (const FoodPatchCandidate& candidate : candidates) {
		weights.push_back(FoodPatchSelectionWeight(candidate, parameters));
	}
	return SelectWeightedFoodPatchTarget(candidates, weights, unit_interval_draw);
}

FoodPatchTarget SelectWeightedFoodPatchTarget(
	const std::vector<FoodPatchCandidate>& candidates,
	const std::vector<double>& weights,
	const double unit_interval_draw)
{
	assert(unit_interval_draw >= 0.0 && unit_interval_draw < 1.0);
	assert(weights.size() == candidates.size());
	double total_weight = 0.0;
	for (const double weight : weights) {
		total_weight += weight;
	}
	if (!(total_weight > 0.0)
		|| !std::isfinite(total_weight)) {
		return {};
	}

	const double sampled_weight = unit_interval_draw * total_weight;
	double cumulative_weight = 0.0;
	const FoodPatchCandidate* last_selectable = nullptr;
	for (std::size_t i = 0; i < candidates.size(); ++i) {
		const FoodPatchCandidate& candidate = candidates[i];
		const double weight = weights[i];
		if (weight <= 0.0) {
			continue;
		}
		last_selectable = &candidate;
		cumulative_weight += weight;
		if (sampled_weight < cumulative_weight) {
			return {candidate.patch_id, candidate.x, candidate.y};
		}
	}

	// Protect against the final floating-point addition landing just below
	// total_weight.
	return last_selectable == nullptr
		? FoodPatchTarget{}
		: FoodPatchTarget{
			last_selectable->patch_id,
			last_selectable->x,
			last_selectable->y};
}

bool HasFoodPatchTarget(const FoodPatchTarget target)
{
	return target.patch_id >= 0 && target.x >= 0 && target.y >= 0;
}

} // namespace Pollinator

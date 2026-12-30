#pragma once

#include <vector>

#include "../Landscape/ls.h"

/** \file Pollinator_FlowerPatches.h
 * \brief The flower-patch food supply of the pollinator adults: today's
 *  patches with nectar or pollen, the food standing where a female is, the
 *  food she takes, the patches within her reach, and her weighted choice among
 *  them (M3b, handoff X249; user decision (5) of X246).
 *
 * A flower patch is a landscape element (polygon) with standing nectar or
 * pollen on the ALMaSS flower-resource curves. Food is counted as nutrient
 * mass (mg): nectar as its sugar, pollen as its nutrient amount, as the
 * landscape gives them. Each species turns mass into gut volume with its own
 * values (Pollinator::NectarVolumeUl() for nectar, Pollinator_Adult.h).
 *
 * One shared component with four consumers, Eristalis (M3b), Scripta (M3b
 * step 2), Pieris (M4) and Noctua (M5) (charter rule 4). Each population
 * manager owns one
 * FlowerPatchSupply by composition, rebuilds its catalogues in DoFirst() and
 * supplies the food to its adults (charter rule 6: the manager supplies). The
 * choice of a patch, SelectFoodPatchTarget(), is the adult's decision and is
 * called from the adult. Moved from Eristalis/ unchanged in M3b step 1
 * (Eristalis outputs byte-identical); before that from
 * core/code/common/FoodPatchSearch (folded into Eristalis at E2, X226).
 *
 * Competition per species (FC-2; user decision L-85): species need different
 * flower resources, so they meet different competitors, and each species has
 * its own competition share s_sp (`<SPECIES>_FLOWER_COMPETITION`, set by the
 * species' SetParameterValues() and handed to its manager's supply with
 * FlowerPatchSupply::SetCompetitionShare()). The species sees, and can take,
 * only the accessible share (1 - s_sp) of a patch's standing nectar and
 * pollen; what it takes still leaves the real patch, so other species and
 * the species' own later visits see the patch as it now is. At s_sp = 0 (the
 * default) the species sees everything, as in its formal model.
 */
namespace Pollinator {

/** \brief The flower resource a female is looking for. */
enum class FlowerResourceKind {
	None,   ///< No food sought.
	Nectar, ///< Nectar: sugar for energy (Eristalis formal model p. 22).
	Pollen  ///< Pollen: protein for ovary development and egg maturation (p. 22).
};

/** \brief A flower resource as the ALMaSS landscape gives it: the day's
 *  curve values (quantity and its nutrient quality) and what is left. */
struct LocalFlowerResource {
	double curve_quantity = 0.0; ///< Today's resource-curve quantity of the element.
	double curve_quality = 0.0;  ///< Today's resource-curve nutrient amount for that quantity (mg).
	double local_quantity = 0.0; ///< Quantity still standing (after removals).
};

/** \brief Nutrient mass (mg) still standing in a flower resource:
 *  local quantity x curve quality / curve quantity; 0 if any is non-positive. */
double AvailableNutrientMass(LocalFlowerResource resource);

/// A cell (m) at which a female reaches a landscape element.
struct ElementAccessPoint {
	int x = 0; ///< x (m).
	int y = 0; ///< y (m).
};

/** \brief A cell inside a landscape element where a female can reach it:
 *  its centroid if that lies inside, else its valid point, else the first
 *  cell of the element found in its bounding box; (-1, -1) if none. A
 *  computational choice of position, not biology. */
ElementAccessPoint FindElementAccessPoint(Landscape* landscape, LE* element);

/** \brief A flower patch (landscape element) with standing food of one kind,
 *  as entered in the day's food patch catalogue. */
struct FoodPatch {
	int patch_id = -1;           ///< Landscape element (polygon index).
	int x = -1;                  ///< Access point x (m).
	int y = -1;                  ///< Access point y (m).
	double attractiveness = 0.0; ///< Nutrient density of the food (mg/m²); patches without food are left out.
};

/** \brief A flower patch within a female's search distance (from the
 *  food patch catalogue). */
struct FoodPatchCandidate {
	int patch_id = -1;           ///< Landscape element (polygon index).
	int x = -1;                  ///< Access point x (m).
	int y = -1;                  ///< Access point y (m).
	double distance = 0.0;       ///< Toroidal distance from the female (m).
	double attractiveness = 0.0; ///< Encounter weight: the patch's nutrient mass of the food sought (mg).
};

/** \brief Today's flower patches with one kind of food (nectar or pollen),
 *  rebuilt daily, and the range query of a foraging female. */
class FoodPatchCatalogue {
public:
	/// Replace the patches with today's, on a landscape of this size (m).
	void Rebuild(
		int landscape_width,
		int landscape_height,
		std::vector<FoodPatch> patches);

	/// Today's patches.
	const std::vector<FoodPatch>& Patches() const;
	/// Patches with food within `maximum_distance` (m, toroidal) of
	/// (from_x, from_y), nearest first.
	std::vector<FoodPatchCandidate> QueryCandidates(
		int from_x,
		int from_y,
		double maximum_distance) const;

private:
	/// Collect the grid cells along one axis that hold every position within
	/// `reach` (m) of `from` on a toroidal axis of `extent` (m) cut into
	/// `cell_count` cells; each cell once.
	static std::vector<int> CellsWithinReach(
		int from, int reach, int extent, int cell_count);
	/// Grid cell (along one axis) of a position.
	static int CellOf(int position, int extent, int cell_count);

	int m_LandscapeWidth = 0;         ///< Landscape width (m).
	int m_LandscapeHeight = 0;        ///< Landscape height (m).
	std::vector<FoodPatch> m_Patches; ///< Today's patches.

	// Spatial index (lead, 27 October 2026). A computational device, not
	// biology: the patches are bucketed by grid cell so that a query visits
	// only the cells within reach instead of every patch of the landscape.
	// QueryCandidates() returns exactly the same candidates, in the same
	// order (nearest first, ties by patch_id), as the full scan did.
	int m_CellsX = 1;                  ///< Grid cells along x.
	int m_CellsY = 1;                  ///< Grid cells along y.
	std::vector<int> m_CellStart;      ///< Start of each cell's run in m_CellPatches (cells x*y + 1 entries).
	std::vector<int> m_CellPatches;    ///< Patch indices (into m_Patches) ordered by cell.
};

/** \brief Food standing in the flower patch (landscape element) at a point,
 *  as nutrient mass, with whether the live cell map can reach it. */
struct StandingFlowerFood {
	int patch_id = -1;         ///< Landscape element (polygon index).
	double area_m2 = 0.0;      ///< Element area (m², 0 if not positive).
	double nectar_mg = 0.0;    ///< Nectar sugar standing (mg).
	double pollen_mg = 0.0;    ///< Pollen nutrient standing (mg).
	/// Landscape totals may outlive the element's indexed positive cells: only
	/// food reachable through the live cell map may be offered to an adult.
	bool nectar_reachable = false;
	bool pollen_reachable = false; ///< As nectar_reachable, for pollen.
};

/** \brief Food taken from a flower patch. */
struct TakenFlowerFood {
	double quantity_removed = 0.0; ///< Landscape resource quantity removed (curve units).
	double nutrient_mg = 0.0;      ///< Its nutrient mass (mg): sugar or pollen nutrient.
};

/** \brief The daily flower-patch supply of one population manager.
 *
 * Owned by the manager (composition), rebuilt in its DoFirst(). Reads and
 * debits the landscape's flower resources; makes no random draw and no
 * biological decision. It shows its species only the accessible share
 * (1 - s_sp) of each patch's standing food (FC-2; SetCompetitionShare()).
 */
class FlowerPatchSupply {
public:
	/// The supply reads and debits this landscape.
	explicit FlowerPatchSupply(Landscape* landscape);

	/** \brief Set the competition share s_sp of this supply's species
	 *  (FC-2; user decision L-85): the share of every flower patch's standing
	 *  nectar and pollen that the species cannot reach because other flower
	 *  visitors, which compete for the resources it needs, use it (fraction
	 *  0-1; 0: the species sees all the food, as in its formal model; 1: it
	 *  sees none). FoodAt(), PatchesInRange() and Take() then offer the
	 *  species only (1 - s_sp) of what stands; what it takes still leaves the
	 *  real patch. The manager calls this once, at construction, with the
	 *  value its species' SetParameterValues() copied from
	 *  `<SPECIES>_FLOWER_COMPETITION` (charter rule 7).
	 *  \param share s_sp, in [0, 1] (checked; std::invalid_argument otherwise). */
	void SetCompetitionShare(double share);

	/// The competition share s_sp of this supply's species (fraction 0-1; FC-2).
	double CompetitionShare() const { return m_CompetitionShare; }

	/** \brief Rebuild today's pollen and nectar patch catalogues from the
	 *  elements' standing food (attractiveness = nutrient density, mg/m²).
	 *  Each element is entered at one access point, found on the first call
	 *  and kept (FindElementAccessPoint()). Call once a day, before the
	 *  adults step. */
	void RebuildCatalogues();

	/** \brief Food standing in the element at (x, y) that this supply's
	 *  species can reach: (1 - s_sp) of the element's standing nectar and
	 *  pollen (FC-2; all of it at s_sp = 0). */
	StandingFlowerFood FoodAt(int x, int y) const;

	/** \brief Remove up to `nutrient_mg` of nectar sugar or pollen nutrient
	 *  from the stocked cells of an element, but no more than the species can
	 *  reach: (1 - s_sp) of the element's standing food at the time of the
	 *  take (FC-2). What is removed leaves the real patch.
	 *  \param patch_id The flower patch (landscape element) fed on.
	 *  \param kind Nectar or Pollen.
	 *  \param nutrient_mg Nectar sugar or pollen nutrient she asks for (mg).
	 *  \return The quantity and nutrient mass actually removed; nothing if the
	 *  element's curve has no food today. */
	TakenFlowerFood Take(int patch_id, FlowerResourceKind kind, double nutrient_mg);

	/** \brief Flower patches offering `kind` within `maximum_distance` (m) of
	 *  (x, y), nearest first, from today's catalogue: every patch with
	 *  standing food the live cell map can reach, except the element at
	 *  (x, y). Attractiveness = the patch's nutrient mass of that food now
	 *  that the species can reach, (1 - s_sp) of what stands (mg; FC-2), the
	 *  encounter weight of SelectFoodPatchTarget(). At s_sp = 1 no patch is
	 *  offered. */
	std::vector<FoodPatchCandidate> PatchesInRange(int x, int y,
		FlowerResourceKind kind, double maximum_distance) const;

private:
	/// Remove up to `requested_quantity` (curve units) of pollen or nectar
	/// from the stocked cells of an element. \return The quantity removed.
	double RemoveResource(int patch_id, bool pollen, double requested_quantity);

	/** \brief Whether the element still has a cell with pollen (or nectar)
	 *  that the live cell map can reach, remembered until food is taken from
	 *  it or the day ends. A computational cache (E-4, 23 October 2026): the
	 *  answers are those of Landscape::SupplyALocPollenPoly() /
	 *  SupplyALocNectarPoly(), so outputs are unchanged. */
	bool Stocked(int patch_id, bool pollen) const;

	static constexpr signed char StockUnknown = -1; ///< Not asked today, or food taken since.
	static constexpr signed char StockNo = 0;       ///< No reachable cell with food.
	static constexpr signed char StockYes = 1;      ///< A reachable cell with food.

	Landscape* m_TheLandscape; ///< The landscape read and debited.
	/** \brief Competition share s_sp of this supply's species (fraction 0-1;
	 *  FC-2, user decision L-85): the share of each patch's standing nectar
	 *  and pollen it cannot reach. Set by the manager from the species' own
	 *  `<SPECIES>_FLOWER_COMPETITION`; default 0. Provisional, to be set in
	 *  calibration. [Unsupported by literature] */
	double m_CompetitionShare = 0.0;
	/// Today's Stocked() answers for pollen, one per element (index = element).
	mutable std::vector<signed char> m_StockedPollen;
	/// Today's Stocked() answers for nectar, one per element (index = element).
	mutable std::vector<signed char> m_StockedNectar;
	/// Access point of every element (index = element), found once;
	/// (-1, -1) for an element no female can reach.
	std::vector<ElementAccessPoint> m_AccessPoints;
	FoodPatchCatalogue m_PollenPatchCatalogue; ///< Today's pollen patches.
	FoodPatchCatalogue m_NectarPatchCatalogue; ///< Today's nectar patches.
};

// --- The female's choice of a patch (an adult decision) ---

/** \brief The distance weighting of the food patch choice (Eristalis: handoff
 *  entry 41; ERISTALIS_FORAGE_SEARCH_DISTANCE*, 1,000 m since user decision
 *  E-3 (provisional), offset 10 m and exponent 1; E13). */
struct FoodPatchSearchParameters {
	double maximum_distance = 0.0;  ///< Patches farther than this are not considered (m).
	double distance_offset = 1.0;   ///< Offset added to the distance (m, > 0).
	double distance_exponent = 1.0; ///< Exponent of the distance penalty (0: none; 1: inverse distance).
};

/** \brief The chosen flower patch (access point, m). */
struct FoodPatchTarget {
	int patch_id = -1; ///< Landscape element; -1: none chosen.
	int x = -1;        ///< Access point x (m).
	int y = -1;        ///< Access point y (m).
};

/** \brief Selection weight of a candidate patch: attractiveness /
 *  (distance + offset)^exponent; 0 beyond the maximum distance or without
 *  food. Stands in for the Eristalis formal model's food attractiveness F_h
 *  (Eq. 13-14, p. 24), deferred until pollen preference scores exist (X166;
 *  Deviation ERI-23). */
double FoodPatchSelectionWeight(
	const FoodPatchCandidate& candidate,
	const FoodPatchSearchParameters& parameters);

/** \brief Choose a patch with probability proportional to its weight (one
 *  uniform draw). \return The patch, or none if no candidate has weight. */
FoodPatchTarget SelectFoodPatchTarget(
	const std::vector<FoodPatchCandidate>& candidates,
	const FoodPatchSearchParameters& parameters,
	double unit_interval_draw);

/** \brief Choose a patch with probability proportional to a weight the
 *  caller has already worked out, one per candidate (one uniform draw). The
 *  cumulative pass of SelectFoodPatchTarget(), for a caller that keeps the
 *  distance penalties (PI-46: the Pieris laying search reads them from a
 *  table of cell-centre distances). Each weight must be the
 *  FoodPatchSelectionWeight() of its candidate, so the choice is the one
 *  SelectFoodPatchTarget() would make.
 *  \param candidates Candidate patches (as for SelectFoodPatchTarget()).
 *  \param weights Selection weights, in the order of the candidates (same
 *  size; asserted).
 *  \param unit_interval_draw One uniform draw in [0, 1), made by the
 *  caller (Pieris: its manager's Draw()).
 *  \return The patch, or none if no candidate has weight. */
FoodPatchTarget SelectWeightedFoodPatchTarget(
	const std::vector<FoodPatchCandidate>& candidates,
	const std::vector<double>& weights,
	double unit_interval_draw);

/// True if the target names a patch and a position.
bool HasFoodPatchTarget(FoodPatchTarget target);

} // namespace Pollinator

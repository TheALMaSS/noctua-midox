#include "noctua_runtime_contract_tests.h"
#include "../Noctua_Population_Manager.h"
#include "../Noctua.h"
#include "../../Landscape/Calendar.h"
#include "../../Landscape/Weather.h"
#include "../../PopulationCouplings/NoctuaParasitoidComposition.h"

#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// Runtime contracts of the ordinary Noctua manager (charter form, X168). The
// animals call the real manager, so every case runs the real scheduler on the
// real landscape. Outcomes are made deterministic through the Cfg values
// (probabilities 0 or 1, development already complete) rather than injected
// random draws.

extern CfgFloat cfg_NoctuaEggBackgroundMortality;
extern CfgFloat cfg_NoctuaFatReserve;
extern CfgFloat cfg_NoctuaFeedingTimeFraction;
extern CfgFloat cfg_NoctuaDeficitTolerance;
extern CfgFloat cfg_NoctuaLarvalBaselineMortality;
extern CfgFloat cfg_NoctuaSoilStageBaselineMortality; // NO-64
extern CfgFloat cfg_NoctuaSoilStageWetEdge; // NO-70
extern CfgInt cfg_NoctuaMoistureWetMaxInstar; // NO-91
extern CfgFloat cfg_NoctuaLarvalDensityAlpha;
extern CfgFloat cfg_NoctuaLarvalDensityBeta;
extern CfgInt cfg_NoctuaLarvalDensityForm; // NO-72
extern CfgBool cfg_NoctuaLarvalCrowdingSizeAsymmetric; // NO-83
extern CfgFloat cfg_NoctuaLarvalColdUpperTemperature;
extern CfgFloat cfg_NoctuaLarvalColdDailyMortality;
extern CfgFloat cfg_NoctuaPupalMortalityAboveZero;
extern CfgFloat cfg_NoctuaPupalMortalityZeroToMinusFive;
extern CfgFloat cfg_NoctuaPupalMortalityMinusFiveToMinusTen;
extern CfgFloat cfg_NoctuaPupalMortalityBelowMinusTen;
extern CfgFloat cfg_NoctuaFemaleFraction;
extern CfgFloat cfg_NoctuaAdultDailyMortality;
extern CfgInt cfg_NoctuaStartNumber;
extern CfgInt cfg_NoctuaLarvalCohortSplitInstar;
extern CfgFloat cfg_NoctuaLarvalVegetationRemovalMortality;
extern CfgBool cfg_NoctuaMoistureMortality;
// Photoperiod release, aestivation and parasitism stand-in (NO-34; Q-NO-33b,
// Q-NO-33c, Q-NO-32b).
extern CfgFloat cfg_NoctuaAestivationTemperature;
// Individual summer-rest threshold (NO-97).
extern CfgFloat cfg_NoctuaAestivationTemperatureSd;
// Aestivation resting factor and the temperature cap of its cost (NO-34;
// user decision Q-NO-61a, NO-62).
extern CfgFloat cfg_NoctuaAestivationRestingFactor;
extern CfgFloat cfg_NoctuaAestivationCostMaxTemperature;
extern CfgFloat cfg_NoctuaPupationParasitismMaximum;
// Adult pesticide keys (declared in Noctua.cpp; X1-X2, X237) and the pesticide
// engine switch and slot count (Landscape/pesticide.cpp).
extern CfgFloat cfg_NoctuaPesticideProbability;
extern CfgFloat cfg_NoctuaPesticideThreshold;
extern CfgFloat cfg_NoctuaPesticideDecayRate;
extern CfgBool cfg_NoctuaAdultThresholdBasedPesticideResponse;
// Larval pesticide keys (declared in Noctua.cpp; X3).
extern CfgFloat cfg_NoctuaLarvaPesticideProbability;
extern CfgFloat cfg_NoctuaLarvaPesticideThreshold;
extern CfgBool cfg_NoctuaLarvaThresholdBasedPesticideResponse;
// Larval leaf intake (declared in Noctua.cpp; X3b, X240).
extern CfgFloat cfg_NoctuaLarvalLeafIntake;
// Egg and pupal pesticide keys (declared in Noctua.cpp; X3c, X241).
extern CfgFloat cfg_NoctuaEggPesticideProbability;
extern CfgFloat cfg_NoctuaEggPesticideThreshold;
extern CfgBool cfg_NoctuaEggThresholdBasedPesticideResponse;
extern CfgFloat cfg_NoctuaPupaPesticideProbability;
extern CfgFloat cfg_NoctuaPupaPesticideThreshold;
extern CfgBool cfg_NoctuaPupaThresholdBasedPesticideResponse;
extern CfgBool l_pest_enable_pesticide_engine;
extern CfgFloat cfg_NoctuaDevelopmentRateSd;
// Prepupal diapause ended by day length (NO-50, NOC-39).
extern CfgFloat cfg_NoctuaPrepupalReleaseDayLength;
extern CfgFloat cfg_NoctuaPrepupalReleaseSd; // NO-67 (NOC-39)
extern CfgFloat cfg_NoctuaPrepupalThreshold; // CR-2 (F8 case)
extern int g_pest_NoPPPs;

namespace {
using Stage = NoctuaLifeStage;
unsigned Index(Stage stage) { return static_cast<unsigned>(stage); }
void Require(bool condition, const char* message)
{
	if (!condition) throw std::runtime_error(message);
}
void Near(double actual, double expected, const char* message, double tolerance = 1e-10)
{
	Require(std::isfinite(actual) && std::abs(actual - expected) < tolerance, message);
}

/// Sets every Noctua mortality key for one case and restores them afterwards.
struct Parameters {
	struct Saved { CfgFloat* cfg; double value; };
	std::vector<Saved> saved;
	int start_number = cfg_NoctuaStartNumber.value();
	int density_form = cfg_NoctuaLarvalDensityForm.value();
	bool size_asymmetric = cfg_NoctuaLarvalCrowdingSizeAsymmetric.value();
	void Set(CfgFloat& cfg, double value) { saved.push_back({&cfg, cfg.value()}); cfg.set(value); }
	explicit Parameters(double immature_mortality = 0.0, double female_fraction = 1.0,
		double adult_mortality = 0.0)
	{
		Set(cfg_NoctuaEggBackgroundMortality, immature_mortality);
		Set(cfg_NoctuaLarvalBaselineMortality, immature_mortality);
		// NO-64: the soil stages take the same background here, so the
		// other cases test what they tested before; the soil-stage rate has
		// its own case.
		Set(cfg_NoctuaSoilStageBaselineMortality, immature_mortality);
		Set(cfg_NoctuaLarvalDensityAlpha, 0.0);
		Set(cfg_NoctuaLarvalDensityBeta, 1.0);
		Set(cfg_NoctuaLarvalColdUpperTemperature, -1000.0);
		Set(cfg_NoctuaLarvalColdDailyMortality, 0.0);
		Set(cfg_NoctuaPupalMortalityAboveZero, immature_mortality);
		Set(cfg_NoctuaPupalMortalityZeroToMinusFive, immature_mortality);
		Set(cfg_NoctuaPupalMortalityMinusFiveToMinusTen, immature_mortality);
		Set(cfg_NoctuaPupalMortalityBelowMinusTen, immature_mortality);
		Set(cfg_NoctuaFemaleFraction, female_fraction);
		Set(cfg_NoctuaAdultDailyMortality, adult_mortality);
		Set(cfg_NoctuaLarvalVegetationRemovalMortality, 0.0);
		// The NO-34 rules are tested in their own cases; elsewhere no female
		// aestivates and no prepupa is parasitised, so the other cases test
		// what they tested before.
		Set(cfg_NoctuaAestivationTemperature, 100.0);
		Set(cfg_NoctuaPupationParasitismMaximum, 0.0);
		// NO-53: the day-length release (NOC-39, default 14 h) and the
		// individual development rate (NOC-36, default SD 0.05) are code
		// defaults since NO-53 and are tested in their own cases; elsewhere
		// they are off (0), so the other cases keep the deterministic
		// development and the 8 °C prepupal rule they were written for.
		Set(cfg_NoctuaPrepupalReleaseDayLength, 0.0);
		Set(cfg_NoctuaDevelopmentRateSd, 0.0);
		// NO-68: the release spread (NOC-39, default 1.0 h since user
		// decision Q-NO-67a) is tested in its own case; elsewhere it is 0, so
		// a case that switches the release rule on still has one release day.
		Set(cfg_NoctuaPrepupalReleaseSd, 0.0);
		// NO-76: the within-day form of Eq. 3 (NOC-43) is the code default
		// since user decision Q-NO-72b; it is tested in its own case and in
		// the defaults case. Elsewhere the capped probability (form 0) is
		// kept, so the crowding cases still test min(1, m0 + alpha d^beta).
		cfg_NoctuaLarvalDensityForm.set(0);
		// NO-85: size-asymmetric crowding (NOC-45) is the code default since
		// user decision Q-NO-84a; it is tested in its own case and in the
		// defaults case. Elsewhere d counts the whole polygon census, so the
		// crowding cases still test the census they were written for.
		cfg_NoctuaLarvalCrowdingSizeAsymmetric.set(false);
		cfg_NoctuaStartNumber.set(0);
	}
	~Parameters()
	{
		for (auto it = saved.rbegin(); it != saved.rend(); ++it) it->cfg->set(it->value);
		cfg_NoctuaStartNumber.set(start_number);
		cfg_NoctuaLarvalDensityForm.set(density_form);
		cfg_NoctuaLarvalCrowdingSizeAsymmetric.set(size_asymmetric);
	}
};

class TreatmentFixture {
public:
	explicit TreatmentFixture(LE& element) : element_(element), saved_(element.GetFarmTreatmentRecords()) { element_.Tick(); }
	~TreatmentFixture() { element_.Tick(); for (auto code : saved_) element_.SetLastTreatment(code); }
private:
	LE& element_;
	std::vector<FarmToDo> saved_;
};

class CalendarFixture {
public:
	CalendarFixture() : saved_(*g_date) {}
	~CalendarFixture() { *g_date = saved_; }
	void AdvanceTo(int day) {
		for (int i = 0; g_date->DayInYear() != day && i < 366; ++i) g_date->Tick();
		Require(g_date->DayInYear() == day, "calendar reaches requested day");
	}
private:
	Calendar saved_;
};

void CheckLists(Noctua_Population_Manager& manager)
{
	for (unsigned stage = 0; stage < Index(Stage::Count); ++stage) {
		unsigned count = 0;
		for (auto* list : (*manager.SupplyTheSubArrayPtr())[stage])
			for (auto* animal : *list) {
				Require(animal && animal->GetCurrentStateNo() >= 0, "no dead animal stays in a list");
				++count;
			}
		Require(count == manager.GetLiveArraySize(stage) && count == manager.SupplyListSize(stage),
			"owned list length agrees with both manager counts");
	}
}

/// A host-habitat cell of the test landscape.
void FindHost(Landscape& landscape, int& x, int& y, bool host = true)
{
	for (y = 0; y < landscape.SupplySimAreaHeight(); y += 7)
		for (x = 0; x < landscape.SupplySimAreaWidth(); x += 7)
			if (Noctua::Reference::IsHostElement(landscape.SupplyElementType(x, y)) == host) return;
	throw std::runtime_error("no suitable cell in the test landscape");
}

void DefaultsFormACompleteParameterSet(Landscape& landscape)
{
	// D10 as clarified by the user (X204): every value has a default; one
	// with no published source is flagged "[Unsupported by literature]" and
	// keeps the value it had when calibration closed, unless calibration set it. The
	// contract configuration does not supply the immature values, so here
	// they hold their code defaults: each must be a finite value, and the
	// manager must start from them without any value from the run.
	CfgFloat* provisional[] = {&cfg_NoctuaEggBackgroundMortality, &cfg_NoctuaLarvalBaselineMortality,
		&cfg_NoctuaSoilStageBaselineMortality, &cfg_NoctuaLarvalDensityAlpha, &cfg_NoctuaLarvalDensityBeta, &cfg_NoctuaLarvalColdUpperTemperature,
		&cfg_NoctuaLarvalColdDailyMortality, &cfg_NoctuaPupalMortalityAboveZero,
		&cfg_NoctuaPupalMortalityZeroToMinusFive, &cfg_NoctuaPupalMortalityMinusFiveToMinusTen,
		&cfg_NoctuaPupalMortalityBelowMinusTen, &cfg_NoctuaLarvalVegetationRemovalMortality,
		&cfg_NoctuaFemaleFraction};
	int checked = 0;
	for (CfgFloat* cfg : provisional) {
		if (cfg->get_definedinconfig()) continue;
		Require(std::isfinite(cfg->value()), "a value the run did not supply has a finite code default");
		++checked;
	}
	Require(checked > 0, "the contract configuration leaves some provisional values to their defaults");
	const int start_number = cfg_NoctuaStartNumber.value();
	cfg_NoctuaStartNumber.set(0);
	bool started = true;
	try { Noctua_Population_Manager manager(&landscape); }
	catch (const std::exception&) { started = false; }
	cfg_NoctuaStartNumber.set(start_number);
	Require(started, "the manager starts from the code defaults alone");
	// NO-53 (user decision Q-NO-52a): the prepupal day-length release
	// (NOC-39) is 14 h and the individual development-rate SD (NOC-36) is
	// 0.05 by code default; the default manager copies both into its statics.
	Require(!cfg_NoctuaPrepupalReleaseDayLength.get_definedinconfig()
		&& cfg_NoctuaPrepupalReleaseDayLength.value() == 14.0
		&& Noctua_Larva::m_PrepupalReleaseDayLengthH == 14.0,
		"the prepupal release day length is 14 h by code default (NO-53)");
	Require(!cfg_NoctuaDevelopmentRateSd.get_definedinconfig()
		&& cfg_NoctuaDevelopmentRateSd.value() == 0.05 && Noctua_Base::m_DevelopmentRateSd == 0.05,
		"the development-rate SD is 0.05 by code default (NO-53)");
	// NO-64 (user decision Q-NO-63a, L-180): the soil stages' m0 has its own
	// key, with no sentinel, and the manager copies it; 0.00015 by code
	// default since NO-85 (user decision Q-NO-80b, NO-80 refit; 0.0003 before).
	Require(!cfg_NoctuaSoilStageBaselineMortality.get_definedinconfig()
		&& cfg_NoctuaSoilStageBaselineMortality.value() == 0.00015
		&& Noctua_Larva::m_SoilStageBaselineMortality == 0.00015,
		"the soil-stage background rate is 0.00015 by code default (NO-85)");
	// NO-68 (user decision Q-NO-67a, L-182): the individual spread of the
	// prepupal release day length (NOC-39) is 1.0 h by code default, and
	// the manager copies it.
	Require(!cfg_NoctuaPrepupalReleaseSd.get_definedinconfig()
		&& cfg_NoctuaPrepupalReleaseSd.value() == 1.0
		&& Noctua_Larva::m_PrepupalReleaseSdH == 1.0,
		"the prepupal release spread is 1.0 h by code default (NO-68)");
	// NO-76 (user decision Q-NO-72b, 23 November 2026; NOC-43): Eq. 3 runs in
	// the within-day form (2) with alpha 0.000194 (refitted to keep 1 January
	// larvae) by code default, and the manager copies both.
	Require(!cfg_NoctuaLarvalDensityForm.get_definedinconfig() && cfg_NoctuaLarvalDensityForm.value() == 2
		&& Noctua_Larva::m_LarvalMortality.form == Noctua::DensityMortalityForm::WithinDay,
		"the Eq. 3 form is the within-day form by code default (NO-76)");
	// NO-85 (user decision Q-NO-84a, 30 November 2026; NOC-45): alpha
	// 1.28e-3, refitted with size-asymmetric crowding, which is on by code
	// default with it; the manager copies both.
	Require(!cfg_NoctuaLarvalDensityAlpha.get_definedinconfig() && cfg_NoctuaLarvalDensityAlpha.value() == 1.28e-3
		&& Noctua_Larva::m_LarvalMortality.density_coefficient == 1.28e-3,
		"the Eq. 3 alpha is 1.28e-3 by code default (NO-85)");
	Require(!cfg_NoctuaLarvalCrowdingSizeAsymmetric.get_definedinconfig()
		&& cfg_NoctuaLarvalCrowdingSizeAsymmetric.value() && Noctua_Larva::m_CrowdingSizeAsymmetric,
		"size-asymmetric crowding is on by code default (NO-85)");
	// Soil-moisture mortality is on by default (NO-32, user approval L-109;
	// rule 7: the defaults are the parameter set in use). Its default edges
	// and hazards are the NOC-11 set: since NO-85 (user Q-NO-84a) eggs and
	// surface larvae wet edge 0.01 MPa, wet hazard 0.02 per day, dry edge
	// 1.5 MPa, dry hazard 0.01; the soil stages their own wet edge 0.001 MPa
	// with the prepupal hazards 0.01 and 0.01; pupae 0.001 MPa, 1.5 MPa,
	// 0.01 per day each side.
	Require(!cfg_NoctuaMoistureMortality.get_definedinconfig() && cfg_NoctuaMoistureMortality.value(),
		"moisture mortality is on by code default");
	Require(Noctua_Base::m_Moisture.has_value(), "the default manager holds the moisture parameters");
	const auto& larvae = Noctua_Base::m_Moisture->developing_larvae;
	const auto& pupae = Noctua_Base::m_Moisture->pupae;
	Require(larvae.wet_edge_mpa == 0.01 && larvae.dry_edge_mpa == 1.5 && larvae.wet_hazard_per_day == 0.02
		&& larvae.dry_hazard_per_day == 0.01 && pupae.wet_edge_mpa == 0.001 && pupae.dry_edge_mpa == 1.5
		&& pupae.wet_hazard_per_day == 0.01 && pupae.dry_hazard_per_day == 0.01
		&& Noctua_Base::m_Moisture->prepupae.wet_hazard_per_day == 0.01
		&& Noctua_Base::m_Moisture->prepupae.dry_hazard_per_day == 0.01,
		"the default moisture edges and hazards are the NOC-11 set (NO-85)");
	Require(!cfg_NoctuaSoilStageWetEdge.get_definedinconfig() && cfg_NoctuaSoilStageWetEdge.value() == 0.001
		&& Noctua_Larva::m_SoilStageWetEdgeMpa == 0.001,
		"the soil-stage wet edge is 0.001 MPa by code default (NO-85)");
	Require(!cfg_NoctuaMoistureWetMaxInstar.get_definedinconfig() && cfg_NoctuaMoistureWetMaxInstar.value() == 6
		&& Noctua_Larva::m_MoistureWetMaxInstar == 6,
		"every surface instar (1-6) takes wet-soil deaths by code default (NO-91)");
}

void ForwardStages(Landscape& landscape)
{
	const Parameters parameters(0.0, 1.0);
	CalendarFixture calendar; calendar.AdvanceTo(180);
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	int x, y; FindHost(landscape, x, y);
	manager->CreateEgg(x, y, 1.0);
	manager->CreatePupa(x, y, 1.0);
	manager->Run(1);
	Require(manager->GetLiveArraySize(Index(Stage::Egg)) == 0 && manager->HatchEvents() == 1,
		"a completed egg hatches into one larva");
	Require(manager->GetLiveArraySize(Index(Stage::Larva)) == 1, "the hatchling is a larva");
	Require(manager->GetLiveArraySize(Index(Stage::Pupa)) == 0 && manager->FemaleEmergences() == 1
		&& manager->GetLiveArraySize(Index(Stage::Female)) == 1, "a completed pupa emerges as a female");
	CheckLists(*manager);
}

void StageDayRule(Landscape& landscape)
{
	// Stage-day rule (package SD-1, user decision Q-MX6-3): a successor
	// created by a change of stage takes no mortality and no development on
	// its day of creation (it is created already stepped) and first acts the
	// next day, when its first developing day counts 1 + the share of the
	// completion day the old stage did not need (Noctua::SurplusDayFraction).
	// Midsummer (DOY 180), deterministic development (SD 0).
	Near(Noctua::SurplusDayFraction(0.9, 1.05, 0.2), 0.25, "surplus share (after - 1) / increment");
	Near(Noctua::SurplusDayFraction(1.0, 1.2, 0.2), 0.0, "no share for a stage complete before today");
	{
		// Egg -> larvae. Larval background mortality 1: a hatchling that took
		// the larval day on its hatch day would die.
		Parameters parameters(0.0, 1.0);
		parameters.Set(cfg_NoctuaLarvalBaselineMortality, 1.0);
		CalendarFixture calendar; calendar.AdvanceTo(180);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		const double start = 0.99;
		manager->CreateEgg(x, y, start, 100);
		manager->Run(1);
		const double egg_increment = Noctua::EggDevelopmentIncrement(manager->DailyTemperature());
		Require(egg_increment > 1.0 - start, "the contract day completes the batch");
		Require(manager->HatchEvents() == 100 && manager->LiveLarvae() == 100,
			"hatchlings take no larval mortality on their hatch day (SD-1)");
		Noctua_Larva* larva = nullptr;
		for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Larva)])
			for (auto* a : *list) larva = static_cast<Noctua_Larva*>(a);
		Require(larva && larva->DevelopmentProgress() == 0.0,
			"the cohort does not develop on its hatch day (SD-1)");
		manager->Run(1);
		Require(manager->LiveLarvae() == 0, "the larvae take their first larval day the next day");
		CheckLists(*manager);
	}
	{
		// The carried share, larval background mortality 0.
		Parameters parameters(0.0, 1.0);
		CalendarFixture calendar; calendar.AdvanceTo(180);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		const double start = 0.99;
		manager->CreateEgg(x, y, start, 10);
		manager->Run(1);
		const double egg_increment = Noctua::EggDevelopmentIncrement(manager->DailyTemperature());
		const double carried = (start + egg_increment - 1.0) / egg_increment;
		manager->Run(1);
		Noctua_Larva* larva = nullptr;
		for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Larva)])
			for (auto* a : *list) larva = static_cast<Noctua_Larva*>(a);
		Require(larva != nullptr, "the cohort lives");
		Near(larva->DevelopmentProgress(),
			Noctua::LarvalDevelopmentIncrement(manager->DailyTemperature()) * (1.0 + carried),
			"the first larval day counts 1 + the share carried from the egg (SD-1)");
		std::cout << "SD-1 Noctua egg->larva: egg increment " << egg_increment << ", carried share "
			<< carried << ", first larval day " << larva->DevelopmentProgress() << '\n';
	}
	{
		// Prepupa -> pupa -> female.
		Parameters parameters(0.0, 1.0);
		CalendarFixture calendar; calendar.AdvanceTo(180);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		const double start = 0.999;
		manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, start});
		manager->Run(1);
		const double pre_increment = Noctua::PrepupalDevelopmentIncrement(manager->DailyTemperature());
		Require(pre_increment > 1.0 - start && manager->PupationEvents() == 1, "the prepupa pupates");
		Noctua_Pupa* pupa = nullptr;
		for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Pupa)])
			for (auto* a : *list) pupa = static_cast<Noctua_Pupa*>(a);
		Require(pupa && pupa->DevelopmentProgress() == 0.0,
			"the pupa does not develop on its pupation day (SD-1)");
		const double carried = (start + pre_increment - 1.0) / pre_increment;
		manager->Run(1);
		Near(pupa->DevelopmentProgress(),
			Noctua::PupalDevelopmentIncrement(manager->DailyTemperature()) * (1.0 + carried),
			"the first pupal day counts 1 + the share carried from the prepupa (SD-1)");
		manager->CreatePupa(x, y, 1.0);
		manager->Run(1);
		Noctua_Female* female = nullptr;
		for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Female)])
			for (auto* a : *list) female = static_cast<Noctua_Female*>(a);
		Require(female && manager->FemaleEmergences() == 1, "the pupa emerges as a female");
		Require(female->Schedule().TimingState().calendar_days_processed == 0,
			"the female has no night on her emergence day (SD-1)");
		manager->Run(1);
		Require(female->Schedule().TimingState().calendar_days_processed == 1,
			"her first night is the next day (SD-1)");
		CheckLists(*manager);
	}
}

void SexAtEmergence(Landscape& landscape)
{
	const Parameters parameters(0.0, 0.0);
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	int x, y; FindHost(landscape, x, y);
	for (int i = 0; i < 5; ++i) manager->CreatePupa(x, y, 1.0);
	manager->Run(1);
	Require(manager->MaleEmergences() == 5 && manager->GetLiveArraySize(Index(Stage::Female)) == 0,
		"males leave the model at emergence");
	CheckLists(*manager);
}

void MortalityBeforeDevelopment(Landscape& landscape)
{
	const Parameters parameters(1.0, 1.0);
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	int x, y; FindHost(landscape, x, y);
	manager->CreateEgg(x, y, 1.0);
	manager->CreateLarva(x, y);
	manager->CreatePupa(x, y, 1.0);
	manager->Run(1);
	Require(manager->HatchEvents() == 0 && manager->FemaleEmergences() == 0,
		"a stage that dies today does not develop or transform");
	for (unsigned stage = 0; stage < Index(Stage::Count); ++stage)
		Require(manager->GetLiveArraySize(stage) == 0, "certain mortality empties every immature list");
	CheckLists(*manager);
}

void ArrestedPrepupaHoldsInColdAndReleasesWarm(Landscape& landscape)
{
	const Parameters parameters;
	{
		CalendarFixture calendar; calendar.AdvanceTo(15);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, 1.0});
		manager->Run(1);
		if (manager->DailyTemperature() <= 8.0)
			Require(manager->GetLiveArraySize(Index(Stage::Larva)) == 1 && manager->PupationEvents() == 0,
				"a completed prepupa stays arrested at or below 8 C");
	}
	CalendarFixture calendar; calendar.AdvanceTo(180);
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	int x, y; FindHost(landscape, x, y);
	manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, 1.0});
	manager->Run(1); // initialisation pass and first dormant day
	manager->Run(1);
	Require(manager->DailyTemperature() > 8.0, "midsummer test day is above 8 C");
	Require(manager->PupationEvents() == 1, "a completed prepupa pupates on a warm day");
	CheckLists(*manager);
}

void PrepupalDiapauseEndsAtADayLength(Landscape& landscape)
{
	// NO-50 (Deviation NOC-39): with NOCTUA_PREPUPAL_RELEASE_DAYLENGTH_H on,
	// a prepupa does not develop until the first day (from the day after its
	// entry on; on the entry day itself st_Develop() makes no release test) with
	// at least that day length; then it is released for good and develops by
	// the 8 °C rule. Tested in midsummer (warm days, the 8 °C rule open).
	int x, y; FindHost(landscape, x, y);
	const int day = 180;
	const double today_h = landscape.SupplyDaylength(static_cast<long>(day)) / 60.0;
	// (1) A completed prepupa on a warm day: held while the day length is
	// below the value (24 h is never reached), pupates at once when it is
	// reached.
	for (const double h : {24.0, today_h - 0.01}) {
		Parameters parameters;
		parameters.Set(cfg_NoctuaPrepupalReleaseDayLength, h);
		CalendarFixture calendar; calendar.AdvanceTo(day);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, 1.0});
		manager->Run(1); // initialisation pass and first dormant day
		manager->Run(1);
		Require(manager->DailyTemperature() > 8.0, "midsummer test day is above 8 C");
		Near(manager->DayLengthHours(), landscape.SupplyDaylength() / 60.0,
			"the manager's day length is the calendar's (h)");
		if (h > 23.0)
			Require(manager->PupationEvents() == 0 && manager->GetLiveArraySize(Index(Stage::Larva)) == 1,
				"a prepupa in diapause does not pupate on a warm day");
		else
			Require(manager->PupationEvents() == 1, "a released prepupa pupates on a warm day");
		CheckLists(*manager);
	}
	// (2) The release holds after the days shorten again: a prepupa just
	// entered (progress 0.8) is released on its first day (the value just
	// below the day-180 day length), and still develops and pupates in the
	// following weeks, when the day length is below the value (days shorten
	// after the longest day, DOY 171-172).
	{
		Parameters parameters;
		parameters.Set(cfg_NoctuaPrepupalReleaseDayLength, today_h - 0.01);
		CalendarFixture calendar; calendar.AdvanceTo(day);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, 0.8});
		manager->Run(1); // initialisation pass and first dormant day: released
		Require(manager->PupationEvents() == 0, "a prepupa just entered does not pupate at once");
		// The calendar is moved on by hand (the manager alone does not tick it).
		for (int i = 1; i <= 60 && manager->PupationEvents() == 0; ++i) {
			calendar.AdvanceTo(day + i);
			manager->Run(1);
			Require(manager->DayLengthHours() < today_h - 0.01, "the day length is below the value after day 180");
		}
		Require(manager->PupationEvents() == 1, "a released prepupa stays released and pupates");
		CheckLists(*manager);
	}
}

void ClutchWaitsForTheNextDay(Landscape& landscape)
{
	const Parameters parameters;
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	int x, y; FindHost(landscape, x, y);
	Require(manager->CreateEggClutch(x, y, 3) == 3, "the whole clutch is created");
	for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Egg)])
		for (auto* egg : *list) Require(egg->GetStepDone(), "laid eggs wait for the next day");
	CheckLists(*manager);
}

void EggBatchCountsAndHatch(Landscape& landscape)
{
	// Egg batches (user decision N-14; deviation NOC-31). (1) A laid clutch
	// is one object holding all its eggs, and the live-egg total is the sum
	// of the counts. (2) Daily mortality removes a binomial number of eggs:
	// ten batches of 800 eggs at a background of 0.3 lose, in total, the
	// number expected of 8,000 individual eggs at today's egg probability
	// (within 5 standard deviations), and every batch keeps its count in
	// 0-800. (3) At hatch every surviving egg becomes one first-instar
	// larva, each registered as a host, and the batch leaves its list.
	// Moisture is off in the contract cases after the defaults case (checked).
	{
		const Parameters parameters;
		CalendarFixture calendar; calendar.AdvanceTo(200);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		Require(manager->CreateEggClutch(x, y, 500) == 500 && manager->CreateEggClutch(x, y, 75) == 75,
			"each whole clutch is laid");
		Require(manager->GetLiveArraySize(Index(Stage::Egg)) == 2 && manager->LiveEggs() == 575,
			"two clutches are two objects holding 575 eggs");
		CheckLists(*manager);
	}
	{
		Parameters parameters(0.3);
		CalendarFixture calendar; calendar.AdvanceTo(200);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		Require(!Noctua_Base::m_Moisture, "moisture mortality is off in these contract cases");
		for (int i = 0; i < 10; ++i) manager->CreateEgg(x, y, 0.0, 800);
		manager->Run(1);
		const double p = Noctua::EggDailyMortalityProbability(manager->DailyTemperature(),
			Noctua_EggBatch::m_EggMortality);
		const double expected = 8000.0 * (1.0 - p), sd = std::sqrt(8000.0 * p * (1.0 - p));
		std::uint64_t survivors = 0;
		for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Egg)])
			for (auto* animal : *list) {
				const int n = static_cast<Noctua_EggBatch*>(animal)->EggCount();
				Require(n >= 1 && n <= 800, "a live batch keeps 1-800 of its eggs");
				survivors += n;
			}
		Require(survivors == manager->LiveEggs(), "the live-egg total is the sum of the batch counts");
		Require(std::abs(static_cast<double>(survivors) - expected) <= 5.0 * sd + 1.0,
			"batch deaths match independent egg deaths at the egg probability");
		CheckLists(*manager);
	}
	{
		// The hatchlings first act the next day (SD-1); Eq. 8 can kill a first instar on
		// a hot day, so the cold-period rule with mortality 0 covers every
		// daily mean up to 50 C (as EggBurdenPassesToTheLarva): they live.
		Parameters parameters;
		parameters.Set(cfg_NoctuaLarvalColdUpperTemperature, 50.0);
		CalendarFixture calendar; calendar.AdvanceTo(200);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		manager->CreateEgg(x, y, 1.0, 300);
		manager->Run(1);
		// Since N-18 the hatchlings are one larval cohort (NOC-32).
		Require(manager->HatchEvents() == 300 && manager->LiveLarvae() == 300
			&& manager->GetLiveArraySize(Index(Stage::Larva)) == 1,
			"every egg of a completed batch hatches, as one cohort of 300 larvae");
		Require(manager->HostSnapshot().size() == 300, "each hatchling is registered as a host");
		Require(manager->GetLiveArraySize(Index(Stage::Egg)) == 0 && manager->LiveEggs() == 0,
			"the hatched batch leaves the egg list");
		CheckLists(*manager);
	}
	// The binomial draw at its edges (inversion; NOC-31).
	Require(Noctua::BinomialDraw(850, 0.0, 0.999) == 0 && Noctua::BinomialDraw(850, 1.0, 0.0) == 850,
		"probability 0 or 1 kills none or all");
	Require(Noctua::BinomialDraw(850, 0.99, 0.0) <= 850 && Noctua::BinomialDraw(1, 0.5, 0.49) == 0
		&& Noctua::BinomialDraw(1, 0.5, 0.51) == 1, "a single egg dies when the draw is below its probability");
}

void LarvalCohorts(Landscape& landscape)
{
	// Larval cohorts (user decision N-18; deviation NOC-32).
	const auto cohorts = [&](Noctua_Population_Manager& m) {
		std::vector<Noctua_Larva*> v;
		for (auto* list : (*m.SupplyTheSubArrayPtr())[Index(Stage::Larva)])
			for (auto* a : *list) if (a->GetCurrentStateNo() >= 0) v.push_back(static_cast<Noctua_Larva*>(a));
		return v;
	};
	// (1) Binomial deaths and the census: 10 cohorts of 400 first instars at
	// background 0.3 lose, in total, what 4,000 individuals would at the
	// day's larval probability (within 5 SD); the start-of-day census counts
	// every member (Eq. 3 d).
	{
		Parameters parameters(0.3);
		CalendarFixture calendar; calendar.AdvanceTo(200);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		Require(!Noctua_Base::m_Moisture, "moisture mortality is off in these contract cases");
		int x, y; FindHost(landscape, x, y);
		for (int i = 0; i < 10; ++i) manager->CreateLarva(x, y, {}, 400);
		manager->Run(1);
		Require(manager->LarvaeInPolygonAt(x, y) == 4000, "the census counts every cohort member");
		const double p = Noctua::LarvalDailyMortalityProbability(Noctua::LarvalStage::First,
			manager->DailyTemperature(), manager->LarvalDensityPer100SquareMetresAt(x, y),
			Noctua_Larva::m_LarvalMortality);
		const double expected = 4000.0 * (1.0 - p), sd = std::sqrt(4000.0 * p * (1.0 - p));
		const double survivors = static_cast<double>(manager->LiveLarvae());
		Require(std::abs(survivors - expected) <= 5.0 * sd + 1.0,
			"cohort deaths match independent larval deaths at the larval probability");
		std::uint64_t members = 0;
		for (auto* c : cohorts(*manager)) members += c->MemberIds().size();
		Require(members == manager->LiveLarvae() && manager->HostSnapshot().size() == members,
			"each live member keeps one host identity");
		CheckLists(*manager);
	}
	// (2) The split: a cohort of 50 about to enter instar 7 becomes 50
	// individual larvae with the cohort's identities, at the start of the
	// next day (no mortality: the
	// cold-period rule at 0 covers every daily mean up to 50 C).
	{
		Parameters parameters;
		parameters.Set(cfg_NoctuaLarvalColdUpperTemperature, 50.0);
		CalendarFixture calendar; calendar.AdvanceTo(200);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		const double boundary = Noctua_Larva::m_FeedingDevelopmentFraction * 6.0 / 7.0;
		auto* cohort = manager->CreateLarva(x, y, {Noctua::LarvalStage::Sixth, boundary - 1e-9}, 50);
		const auto first = cohort->HostId();
		manager->Run(1); // enters instar 7: the split is requested
		Require(manager->LiveLarvae() == 50, "the cohort lives through its last day as a cohort");
		manager->Run(1); // split at the start of the day, then the individuals' day
		const auto larvae = cohorts(*manager);
		Require(larvae.size() == 50 && manager->LiveLarvae() == 50, "the cohort split into 50 individuals");
		for (auto* larva : larvae)
			Require(!larva->IsCohort() && larva->Stage() == Noctua::LarvalStage::Seventh
				&& larva->HostId() >= first && larva->HostId() < first + 50,
				"each individual is an instar 7 with a member identity of the cohort");
		const auto snapshot = manager->HostSnapshot();
		Require(snapshot.size() == 50 && snapshot.front().id == first && snapshot.back().id == first + 49,
			"the hosts are the cohort's identities");
		CheckLists(*manager);
	}
	// (3) The host interface on a member: an attack takes the member out as
	// an individual with its pupation arrested; an external kill of another
	// member lowers the count; the attacked individual can be killed.
	{
		const Parameters parameters;
		CalendarFixture calendar; calendar.AdvanceTo(200);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		auto* cohort = manager->CreateLarva(x, y, {}, 5);
		const auto first = cohort->HostId();
		Require(manager->ArrestHostPupation(first + 2), "a member can be attacked");
		Require(cohort->Count() == 4 && !cohort->HasMember(first + 2), "the attacked member left the cohort");
		Require(manager->FindHost(first + 2) && manager->GetLiveArraySize(Index(Stage::Larva)) == 2,
			"it lives on as an individual larva");
		Require(manager->KillHostExternally(first + 4) && cohort->Count() == 3, "an external kill takes one member");
		Require(manager->KillHostExternally(first + 2) && !manager->FindHost(first + 2),
			"the attacked individual can be killed");
		Require(manager->LiveLarvae() == 3 && manager->HostSnapshot().size() == 3, "three members remain");
		// (The killed individual leaves its list in the next day's step loops.)
	}
	// (4) Split instar 1: no cohorts, a batch hatches as individuals.
	{
		Parameters parameters;
		parameters.Set(cfg_NoctuaLarvalColdUpperTemperature, 50.0);
		const int saved = cfg_NoctuaLarvalCohortSplitInstar.value();
		cfg_NoctuaLarvalCohortSplitInstar.set(1);
		CalendarFixture calendar; calendar.AdvanceTo(200);
		{
			auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
			int x, y; FindHost(landscape, x, y);
			manager->CreateEgg(x, y, 1.0, 20);
			manager->Run(1);
			Require(manager->GetLiveArraySize(Index(Stage::Larva)) == 20 && manager->LiveLarvae() == 20,
				"with split instar 1 the hatchlings are individuals");
			CheckLists(*manager);
		}
		cfg_NoctuaLarvalCohortSplitInstar.set(saved);
	}
}

void DensityCensus(Landscape& landscape)
{
	const Parameters parameters;
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	int x, y; FindHost(landscape, x, y);
	bool before_census = false;
	try { manager->LarvalDensityPer100SquareMetresAt(x, y); } catch (const std::logic_error&) { before_census = true; }
	Require(before_census, "density is not available before the first census");
	// N-1 (NO-7): Eq. 3 density is the polygon's larvae per 100 m2 of the
	// polygon. Find a host polygon of at least 400 m2 and a second cell of it
	// at least 20 m from the first, and a cell of another polygon.
	int px = -1, py = -1, qx = -1, qy = -1;
	for (int sy = 0; sy < landscape.SupplySimAreaHeight() && qx < 0; sy += 7)
		for (int sx = 0; sx < landscape.SupplySimAreaWidth() && qx < 0; sx += 7) {
			if (!Noctua::Reference::IsHostElement(landscape.SupplyElementType(sx, sy))) continue;
			const int index = landscape.SupplyPolyRefIndex(sx, sy);
			if (landscape.SupplyPolygonAreaVector(index) < 400.0) continue;
			for (int dy = -40; dy <= 40 && qx < 0; ++dy)
				for (int dx = -40; dx <= 40 && qx < 0; ++dx) {
					const int tx = sx + dx, ty = sy + dy;
					if (tx < 0 || ty < 0 || tx >= landscape.SupplySimAreaWidth()
						|| ty >= landscape.SupplySimAreaHeight() || std::hypot(dx, dy) < 20.0) continue;
					if (landscape.SupplyPolyRefIndex(tx, ty) == index) { px = sx; py = sy; qx = tx; qy = ty; }
				}
		}
	Require(qx >= 0, "the test landscape has a host polygon of at least 400 m2");
	const int polygon = landscape.SupplyPolyRefIndex(px, py);
	const double area = landscape.SupplyPolygonAreaVector(polygon);
	int ox = -1, oy = -1;
	for (int dy = -60; dy <= 60 && ox < 0; ++dy)
		for (int dx = -60; dx <= 60 && ox < 0; ++dx) {
			const int tx = px + dx, ty = py + dy;
			if (tx < 0 || ty < 0 || tx >= landscape.SupplySimAreaWidth() || ty >= landscape.SupplySimAreaHeight()) continue;
			if (landscape.SupplyPolyRefIndex(tx, ty) != polygon) { ox = tx; oy = ty; }
		}
	Require(ox >= 0, "a cell of another polygon lies near the test polygon");
	// Two larvae at one end of the polygon, one at the other, one outside.
	manager->CreateLarva(px, py);
	manager->CreateLarva(px, py);
	manager->CreateLarva(qx, qy);
	manager->CreateLarva(ox, oy);
	manager->Run(1);
	Require(manager->LarvaeInPolygonAt(px, py) == 3 && manager->LarvaeInPolygonAt(qx, qy) == 3,
		"every larva of a polygon counts wherever it is in the polygon");
	Near(manager->LarvalDensityPer100SquareMetresAt(qx, qy), 300.0 / area,
		"density is the polygon's larvae per 100 m2 of the polygon");
	Near(manager->LarvalDensityPer100SquareMetresAt(px, py), manager->LarvalDensityPer100SquareMetresAt(qx, qy),
		"the whole polygon has one density");
	const int other = landscape.SupplyPolyRefIndex(ox, oy);
	Near(manager->LarvalDensityPer100SquareMetresAt(ox, oy), 100.0 / landscape.SupplyPolygonAreaVector(other),
		"larvae in another polygon do not count");
	// A larva added to the polygon raises its density at the next census.
	manager->CreateLarva(qx, qy);
	manager->Run(1);
	Require(manager->LarvaeInPolygonAt(px, py) == 4, "a new larva counts from the next census");
	Near(manager->LarvalDensityPer100SquareMetresAt(px, py), 400.0 / area,
		"density follows the polygon count");
	CheckLists(*manager);
}

void OutbreakCensusCountsInstarThreeAndOlder(Landscape& landscape)
{
	// NO-71 (user decision Q-NO-69c): pattern M2 counts feeding cutworms
	// only. Three small host polygons each hold more than 10 larvae per m2:
	// A first instars (one cohort), B instar 3 (one cohort, 6 per m2) plus
	// instar 7 (individuals, 5 per m2), C prepupae (individuals). The
	// all-instar measure (NO-32) flags all three; the instar-3+ measure
	// flags B only, and only because instar 7 counts with instar 3 (each
	// alone is below 10 per m2). Mortality is 0 and the census is taken at
	// the start of the day, before any development or death.
	const Parameters parameters;
	CalendarFixture calendar; calendar.AdvanceTo(200);
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	std::vector<int> polygons;
	std::vector<std::pair<int, int>> cells;
	for (int sy = 0; sy < landscape.SupplySimAreaHeight() && polygons.size() < 3; sy += 3)
		for (int sx = 0; sx < landscape.SupplySimAreaWidth() && polygons.size() < 3; sx += 3) {
			if (!Noctua::Reference::IsHostElement(landscape.SupplyElementType(sx, sy))) continue;
			const int index = landscape.SupplyPolyRefIndex(sx, sy);
			const double area = landscape.SupplyPolygonAreaVector(index);
			if (area < 10.0 || area > 150.0) continue;
			if (std::find(polygons.begin(), polygons.end(), index) != polygons.end()) continue;
			polygons.push_back(index);
			cells.push_back({sx, sy});
		}
	Require(polygons.size() == 3, "the test landscape has three host polygons of 10-150 m2");
	const auto area = [&](int i) { return landscape.SupplyPolygonAreaVector(polygons[static_cast<std::size_t>(i)]); };
	const auto above = [&](int i, double per_m2) { return static_cast<int>(std::ceil(per_m2 * area(i))) + 1; };
	const double fdf = Noctua_Larva::m_FeedingDevelopmentFraction;
	// A: first instars above 10 per m2.
	manager->CreateLarva(cells[0].first, cells[0].second, {}, above(0, 10.0));
	// B: instar 3 at 6 per m2 and instar 7 at 5 per m2 (together above 10).
	const int b3 = above(1, 6.0), b7 = above(1, 5.0);
	Require(b3 <= 10.0 * area(1) && b7 <= 10.0 * area(1), "each instar alone is below the threshold in B");
	manager->CreateLarva(cells[1].first, cells[1].second, {Noctua::LarvalStage::Third, fdf * 2.5 / 7.0}, b3);
	for (int i = 0; i < b7; ++i)
		manager->CreateLarva(cells[1].first, cells[1].second, {Noctua::LarvalStage::Seventh, fdf * 6.5 / 7.0});
	// C: prepupae above 10 per m2.
	const int c = above(2, 10.0);
	for (int i = 0; i < c; ++i)
		manager->CreateLarva(cells[2].first, cells[2].second, {Noctua::LarvalStage::Prepupa, fdf});
	manager->Run(1);
	Near(manager->OutbreakAreaThisYearM2(), area(0) + area(1) + area(2),
		"the all-instar M2 measure (NO-32) flags every crowded polygon", 1e-6);
	Near(manager->OutbreakAreaInstar3PlusThisYearM2(), area(1),
		"the instar-3+ M2 measure flags only the polygon of instars 3-7 (no instars 1-2, no prepupae)", 1e-6);
	Near(manager->MaxPolygonInstar3PlusDensityM2(), static_cast<double>(b3 + b7) / area(1),
		"the instar-3+ density counts instar 3 and instar 7 together", 1e-9);
	std::cout << "NO-71 M2 census: polygons " << area(0) << ", " << area(1) << ", " << area(2)
		<< " m2; instar-3+ density " << manager->MaxPolygonInstar3PlusDensityM2() << " per m2\n";
	CheckLists(*manager);
}

void DevelopmentAtConstantTemperatureMatchesMadge()
{
	// Pattern P6 (strong; user decision N-9, NO-15): at constant 10-25 °C the
	// larva (feeding + prepupa) takes within 25% of Madge's (1962, Table VI)
	// mean durations. The pupa (user decision P1-b, L-47, NO-28) is judged
	// against Madge at 20 and 25 °C only; at 10 and 15 °C, where Madge's pupae
	// took about twice Singh's, against the Singh points of the fit (96.5 d,
	// Singh 1962 Table III; 43.3 d, the formal model's Table 4 fit).
	// Days are counted with the animals' own daily steps: feeding instars,
	// entry to prepupa ending that day, prepupal release on a later day,
	// then the pupa.
	const double temps[4] = {10.0, 15.0, 20.0, 25.0};
	const double madge_larva[4] = {132.0, 91.2, 47.9, 31.7}, madge_pupa[4] = {136.0, 85.7, 36.7, 22.0};
	const double pupa_reference[4] = {96.5, 43.3, 36.7, 22.0}; // Singh, Singh, Madge, Madge
	std::cout << "P6 constant temperature (days): T, larva, Madge, pupa, reference (P1-b), Madge\n";
	for (int i = 0; i < 4; ++i) {
		const double t = temps[i];
		Noctua::LarvalDevelopmentState state;
		int larva_days = 0;
		for (bool done = false; !done; ) {
			++larva_days;
			Require(larva_days < 2000, "larval development completes at constant temperature");
			if (state.stage != Noctua::LarvalStage::Prepupa)
				Noctua::AdvanceLarvalDevelopment(state, Noctua::LarvalDevelopmentIncrement(t));
			else done = Noctua::AdvancePrepupalDevelopment(state, Noctua::PrepupalDevelopmentIncrement(t));
		}
		double progress = 0.0;
		int pupa_days = 0;
		while (!Noctua::AdvanceStageDevelopment(progress, Noctua::PupalDevelopmentIncrement(t)))
			Require(++pupa_days < 2000, "pupal development completes at constant temperature");
		++pupa_days;
		std::cout << "P6 " << t << ", " << larva_days << ", " << madge_larva[i] << ", "
			<< pupa_days << ", " << pupa_reference[i] << ", " << madge_pupa[i] << '\n';
		Require(std::abs(larva_days / madge_larva[i] - 1.0) <= 0.25, "larva within 25% of Madge (P6)");
		Require(std::abs(pupa_days / pupa_reference[i] - 1.0) <= 0.25,
			"pupa within 25% of Madge at 20-25 C and of Singh at 10-15 C (P6, P1-b)");
	}
}

void WaterCellsTakeTheNearestLandWithin50m(Landscape& landscape)
{
	// User decisions X200 and N-7 (NO-11): a water-coded cell takes the soil
	// moisture of the nearest land 10 m cell within 50 m, the eight
	// neighbours first in the X200 order, then outwards by distance and
	// bearing; no random draw.
	const auto& offsets = Noctua::WaterCellSearchOffsets();
	const std::vector<std::pair<int, int>> x200{{0, -1}, {1, 0}, {0, 1}, {-1, 0}, {1, -1}, {1, 1}, {-1, 1}, {-1, -1}};
	Require(offsets.size() == 80, "every 10 m cell within 50 m is searched once (80 cells)");
	Require(std::equal(x200.begin(), x200.end(), offsets.begin()), "the eight neighbours come first, in the X200 order");
	const auto r2 = [](const std::pair<int, int>& o) { return o.first * o.first + o.second * o.second; };
	for (std::size_t i = 1; i < offsets.size(); ++i)
		Require(r2(offsets[i - 1]) <= r2(offsets[i]) && r2(offsets[i]) <= 25, "nearest first, none beyond 50 m");
	const int width = landscape.SupplySimAreaWidth(), height = landscape.SupplySimAreaHeight();
	// Only the cell 50 m away (3 and 4 blocks) has a value: it is found; with
	// none, nothing is found (the manager then stops the run).
	const auto far = Noctua::NearestBlockWithValue(505, 505, width, height,
		[](int nx, int ny) { return nx == 530 && ny == 540; });
	Require(far && far->first == 530 && far->second == 540, "land 50 m away is used");
	Require(!Noctua::NearestBlockWithValue(505, 505, width, height, [](int, int) { return false; }),
		"no land within 50 m gives no value");
	// An all-water 3 x 3 block of the real landscape (soil code 0 at the
	// corner of the cell's 10 m block and of its eight neighbours) with land
	// within 50 m: the land block found is the first land block in the order.
	const auto land = [&](int nx, int ny) { const int t = landscape.SupplySoilType(nx, ny); return t >= 1 && t <= 14; };
	const auto corner = [&](int bx, int by, std::size_t i) {
		return std::make_pair(((bx / 10 + offsets[i].first) * 10 % width + width) % width,
			((by / 10 + offsets[i].second) * 10 % height + height) % height);
	};
	bool tested = false;
	for (int by = 10; by < height - 10 && !tested; by += 10)
		for (int bx = 10; bx < width - 10 && !tested; bx += 10) {
			bool all_water = landscape.SupplySoilType(bx, by) == 0;
			for (std::size_t i = 0; i < 8 && all_water; ++i) {
				const auto c = corner(bx, by, i);
				all_water = landscape.SupplySoilType(c.first, c.second) == 0;
			}
			if (!all_water) continue;
			const auto found = Noctua::NearestBlockWithValue(bx + 3, by + 3, width, height, land);
			if (!found) continue;
			std::size_t first = 8;
			while (!land(corner(bx, by, first).first, corner(bx, by, first).second)) ++first;
			Require(*found == corner(bx, by, first), "the nearest land block in the fixed order is used");
			tested = true;
		}
	Require(tested, "the test landscape has an all-water 3 x 3 block with land within 50 m");
}

void CultivationKillsImmatures(Landscape& landscape)
{
	const Parameters parameters;
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	int x = 12, y = 34;
	auto* element = landscape.SupplyLEPointer(landscape.SupplyPolyRef(x, y));
	TreatmentFixture fixture(*element);
	element->SetLastTreatment(autumn_plough);
	for (int i = 0; i < 50; ++i) manager->CreateLarva(x, y);
	manager->Run(1);
	// X17: 0.99 per cultivation event.
	Require(manager->GetLiveArraySize(Index(Stage::Larva)) <= 5,
		"soil cultivation kills almost every immature on the cell");
	CheckLists(*manager);
}

void WinterOnsetKillsEggs(Landscape& landscape)
{
	const Parameters parameters;
	CalendarFixture calendar; calendar.AdvanceTo(334);
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	int x, y; FindHost(landscape, x, y);
	manager->CreateEgg(x, y);
	manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, Noctua_Larva::m_FeedingDevelopmentFraction});
	manager->Run(1);
	Require(manager->GetLiveArraySize(Index(Stage::Egg)) == 0, "eggs die on 1 December");
	Require(manager->GetLiveArraySize(Index(Stage::Larva)) == 1, "the overwintering prepupa survives it");
	CheckLists(*manager);
}

void FoundersOnHostHabitat(Landscape& landscape)
{
	const Parameters parameters;
	cfg_NoctuaStartNumber.set(40);
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	Require(manager->GetLiveArraySize(Index(Stage::Larva)) == 40, "every founder is placed");
	for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Larva)])
		for (auto* animal : *list) {
			const auto* larva = static_cast<Noctua_Larva*>(animal);
			Require(larva->Stage() == Noctua::LarvalStage::Prepupa, "founders are arrested prepupae");
			Require(Noctua::Reference::IsHostElement(landscape.SupplyElementType(
				larva->Supply_m_Location_x(), larva->Supply_m_Location_y())), "founders sit on host habitat");
		}
}

void FemaleAllocation(Landscape& landscape)
{
	const Parameters parameters;
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	int x, y; FindHost(landscape, x, y);
	for (int i = 0; i < 20; ++i) {
		const auto* female = manager->CreateFemale(x, y);
		const auto& schedule = female->Schedule();
		const int eggs = schedule.EggBudget().EggsRemaining();
		Require(eggs >= 75 && eggs <= 1680, "lifetime eggs within the formal range");
		const auto& timing = schedule.TimingState();
		Require(timing.calendar_days_processed == 0, "a new female has processed no day");
	}
	CheckLists(*manager);
}

void LayingSitesAreHostHabitatInRange(Landscape& landscape)
{
	const Parameters parameters;
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	int x, y; FindHost(landscape, x, y, false);
	Require(manager->LayingSitesWithin(x, y, 0.0).empty(),
		"from non-host habitat no laying site lies at zero range");
	const auto sites = manager->LayingSitesWithin(x, y, 2000.0);
	Require(!sites.empty(), "host habitat lies within 2 km");
	for (const auto& site : sites) {
		Require(Noctua::Reference::IsHostElement(landscape.SupplyElementType(site.x, site.y)),
			"every laying site is host habitat");
		Require(site.area_m2 > 0.0, "every laying site has an area");
	}
}

void NightlyDispersalDistances(Landscape& landscape)
{
	const Parameters parameters;
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	double sum = 0.0;
	const int draws = 4000;
	for (int i = 0; i < draws; ++i) {
		const double d = Noctua_Female::NightlyDispersalDistance();
		Require(d >= 100.0 && d <= 11000.0, "nightly distance between 100 m and 11 km");
		sum += d;
	}
	// Half-normal above 100 m with sigma = 10.9 km / 3: mean about 100 + 0.8 x 3633 m.
	Require(sum / draws > 2600.0 && sum / draws < 3400.0, "mean nightly cap about 3 km");
}

void VegetationRemovalKillsSurfaceLarvae(Landscape& landscape)
{
	const Parameters parameters;
	const double saved = cfg_NoctuaLarvalVegetationRemovalMortality.value();
	cfg_NoctuaLarvalVegetationRemovalMortality.set(1.0);
	{
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		const int x = 12, y = 34;
		auto* element = landscape.SupplyLEPointer(landscape.SupplyPolyRef(x, y));
		TreatmentFixture fixture(*element);
		element->SetLastTreatment(mow);
		manager->CreateLarva(x, y);
		manager->CreateLarva(x, y, {Noctua::LarvalStage::Seventh, 0.75});
		manager->Run(1); // initialisation pass
		manager->Run(1);
		Require(manager->GetLiveArraySize(Index(Stage::Larva)) == 1,
			"mowing kills the surface larva and spares the soil-dwelling seventh instar");
		CheckLists(*manager);
	}
	cfg_NoctuaLarvalVegetationRemovalMortality.set(saved);
}

void ParasitoidCoupling(Landscape& landscape)
{
	// X171: the parasitoid library sees Noctua larvae through the adapter.
	const Parameters parameters;
	CalendarFixture calendar; calendar.AdvanceTo(260);
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	PopulationCouplings::NoctuaHostAdapter adapter(*manager);
	auto parasitoid_parameters = PopulationCouplings::NoctuaParasitoidParameters();
	parasitoid_parameters.adultDailyMortality = 0.0;
	auto parasitoid = std::make_unique<Parasitoid_Population_Manager>(&landscape, adapter, parasitoid_parameters);
	int x, y; FindHost(landscape, x, y);
	auto* surface = manager->CreateLarva(x, y);
	auto* soil = manager->CreateLarva(x, y, {Noctua::LarvalStage::Seventh, 0.75});
	auto* prepupa = manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, 1.0});
	Require(adapter.Snapshot().size() == 3, "every live larva is visible to the adapter");
	const auto view = adapter.Find(surface->HostId());
	Require(view && view->target.kind == Parasitoids::HostKind::HostLarva && view->target.stage == 0,
		"a first instar is seen as host larva sub-stage 0");
	Require(parasitoid->FoundInHosts(1.0) == 1,
		"founding lays a brood only in the attackable surface instar");
	Require(surface->PupationArrested() && !soil->PupationArrested() && !prepupa->PupationArrested(),
		"only the attacked larva has its pupation arrested");
	adapter.RecordAcceptedAttack(prepupa->HostId());
	manager->Run(1); // initialisation pass
	manager->Run(1);
	Require(manager->PupationEvents() == 0 || !prepupa->PupationArrested(),
		"a parasitised prepupa does not pupate");
	Require(adapter.KillForEmergence(surface->HostId()) && !adapter.Find(surface->HostId()),
		"a brood's emergence kills its host");
	Require(!adapter.KillForEmergence(surface->HostId()), "a dead host cannot be killed again");
	parasitoid.reset();
}

void NightFeedingWithinTheCap(Landscape& landscape)
{
	const Parameters parameters;
	CalendarFixture calendar; calendar.AdvanceTo(200);
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	int x, y; FindHost(landscape, x, y);
	std::vector<Noctua_Female*> females;
	for (int i = 0; i < 20; ++i) females.push_back(manager->CreateFemale(x, y));
	manager->Run(1);
	// Read the females from the manager's live list: a female that died today
	// has already been deleted (X248).
	const double sugarCap = 100.0 * Noctua_Female::SharedEnergyParameters().nectar_sugar_fraction;
	for (auto* list : (*manager->SupplyTheSubArrayPtr())[static_cast<unsigned>(NoctuaLifeStage::Female)])
		for (auto* animal : *list) {
			const auto* female = static_cast<const Noctua_Female*>(animal);
			Require(female->NectarSugarTonightMg() >= 0.0 && female->NectarSugarTonightMg() <= sugarCap + 1e-9,
				"a night's nectar is at most the formal 0.1 g meal (as sugar)");
			Require(female->DistanceRemainingM() >= 0.0, "flight never exceeds tonight's cap");
			const auto pools = female->Energy();
			Require(pools.short_term_j >= 0.0 && pools.reserve_j >= 0.0 &&
					pools.reserve_j <= Noctua_Female::EnergySettings().fatReserveJ + 1e-9,
				"her pools stay within their capacities");
		}
	CheckLists(*manager);
	// Starvation (M5, X253): with no fat, no feeding time and a 1 J tolerance
	// a female cannot pay her first day and starves.
	{
		Parameters starving;
		starving.Set(cfg_NoctuaFatReserve, 0.0);
		starving.Set(cfg_NoctuaFeedingTimeFraction, 0.0);
		starving.Set(cfg_NoctuaDeficitTolerance, 1.0);
		auto hungry = std::make_unique<Noctua_Population_Manager>(&landscape);
		hungry->CreateFemale(x, y);
		hungry->Run(1);
		Require(hungry->StarvationDeaths() == 1, "a female with no food and no reserve starves");
		CheckLists(*hungry);
	}
}

/// Apply f to every live female of the manager.
template <class F> void ForEachFemale(Noctua_Population_Manager& manager, F f)
{
	for (auto* list : (*manager.SupplyTheSubArrayPtr())[Index(Stage::Female)])
		for (auto* animal : *list) f(static_cast<Noctua_Female*>(animal));
}

void PhotoperiodReleaseByAFallFromTheLongestDay(Landscape& landscape)
{
	// Q-NO-33c (L-123, NO-34): a female is released (permitted to mature and
	// lay) once the day length has fallen from the year's longest day by her
	// individual fall, N(1.5, 0.5) h clamped to 1.0-2.0 h. The manager supplies
	// the fall from the landscape calendar: 0 until the longest day.
	const Parameters parameters;
	int x, y; FindHost(landscape, x, y);
	int longest = 0, longest_minutes = 0;
	for (int day = 0; day < 365; ++day)
		if (landscape.SupplyDaylength(static_cast<long>(day)) > longest_minutes) {
			longest_minutes = landscape.SupplyDaylength(static_cast<long>(day)); longest = day;
		}
	{
		CalendarFixture calendar; calendar.AdvanceTo(longest - 10);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		for (int i = 0; i < 20; ++i) manager->CreateFemale(x, y);
		manager->Run(1);
		Require(manager->DayLengthFallHours() == 0.0, "no fall of day length before the longest day");
		ForEachFemale(*manager, [](Noctua_Female* female) {
			Require(!female->Schedule().TimingState().photoperiod_permitted,
				"no female is released before the longest day"); });
	}
	// The first day with a fall of more than the largest individual fall (2 h).
	int late = longest;
	while (late < 364 && (longest_minutes - landscape.SupplyDaylength(static_cast<long>(late))) / 60.0 <= 2.0) ++late;
	Require(late < 364, "the test landscape's days shorten by more than 2 h after the longest day");
	CalendarFixture calendar; calendar.AdvanceTo(late);
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	for (int i = 0; i < 20; ++i) manager->CreateFemale(x, y);
	manager->Run(1);
	Near(manager->DayLengthFallHours(), (longest_minutes - landscape.SupplyDaylength(static_cast<long>(late))) / 60.0,
		"the fall is the longest day's length minus today's (h)");
	ForEachFemale(*manager, [](Noctua_Female* female) {
		Require(female->Schedule().TimingState().photoperiod_permitted,
			"every female is released after a fall of more than 2 h"); });
	CheckLists(*manager);
}

void PreReleaseFemalesAestivateInAWarmWeek(Landscape& landscape)
{
	// Q-NO-33b (L-123, NO-34): a female not yet released aestivates (no
	// flight, no feeding) while the 7-day mean temperature is at or above the
	// threshold, and is active below it; a released female never aestivates.
	// The threshold is set below or above any temperature to make each case
	// certain.
	int x, y; FindHost(landscape, x, y);
	const auto run_case = [&](int day, double threshold, bool expect_aestivating) {
		Parameters parameters;
		parameters.Set(cfg_NoctuaAestivationTemperature, threshold);
		CalendarFixture calendar; calendar.AdvanceTo(day);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		for (int i = 0; i < 10; ++i) manager->CreateFemale(x, y);
		manager->Run(1);
		Require(std::isfinite(manager->WeeklyMeanTemperature()), "the 7-day mean temperature is supplied");
		ForEachFemale(*manager, [&](Noctua_Female* female) {
			Require(female->AestivatingToday() == expect_aestivating, "aestivation follows release and the threshold");
			if (expect_aestivating)
				Require(female->MovesTonight() == 0 && female->NectarSugarTonightMg() == 0.0,
					"an aestivating female neither flies nor feeds");
		});
		CheckLists(*manager);
	};
	run_case(170, -50.0, true);    // before the longest day: not released, warm by definition
	run_case(170, 100.0, false);    // cool by definition: active
	run_case(300, -50.0, false);   // released (fall of day length well over 2 h): never aestivates
}

void IndividualSummerRestThresholds(Landscape& landscape)
{
	// NO-97 (NOC-35): each female draws her own summer-rest threshold at
	// emergence, N(NOCTUA_AESTIVATION_TEMPERATURE_C,
	// NOCTUA_AESTIVATION_TEMPERATURE_SD_C). At SD 0 every female has exactly
	// the mean (no draw: the NO-96 model); with a spread the thresholds
	// differ, and a pre-release female rests exactly when the 7-day mean
	// reaches her own threshold, so one week can hold resting and active
	// females together.
	int x, y; FindHost(landscape, x, y);
	{
		Parameters parameters;
		parameters.Set(cfg_NoctuaAestivationTemperature, 15.5);
		parameters.Set(cfg_NoctuaAestivationTemperatureSd, 0.0);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		for (int i = 0; i < 20; ++i)
			Require(manager->CreateFemale(x, y)->AestivationTemperatureC() == 15.5,
				"at SD 0 every female has the mean threshold exactly");
		CheckLists(*manager);
	}
	Parameters parameters;
	CalendarFixture calendar; calendar.AdvanceTo(170); // before the longest day: none released
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	// Thresholds drawn around the week's own mean temperature with a wide
	// spread, so that the day holds both resting and active females.
	manager->Run(1);
	const double week = manager->WeeklyMeanTemperature();
	Require(std::isfinite(week), "the 7-day mean temperature is supplied");
	parameters.Set(cfg_NoctuaAestivationTemperature, week);
	parameters.Set(cfg_NoctuaAestivationTemperatureSd, 3.0);
	Noctua_Female::SetParameterValues();
	const int n = 400;
	double sum = 0.0, sum2 = 0.0;
	for (int i = 0; i < n; ++i) {
		const double t = manager->CreateFemale(x, y)->AestivationTemperatureC();
		sum += t; sum2 += t * t;
	}
	const double mean = sum / n, sd = std::sqrt(std::max(0.0, sum2 / n - mean * mean));
	Require(std::abs(mean - week) < 0.6, "individual thresholds centre on the mean key");
	Require(sd > 2.4 && sd < 3.6, "individual thresholds spread by the SD key");
	manager->Run(1);
	const double today = manager->WeeklyMeanTemperature();
	int resting = 0, active = 0;
	ForEachFemale(*manager, [&](Noctua_Female* female) {
		Require(!female->Schedule().TimingState().photoperiod_permitted, "no female is released before the longest day");
		Require(female->AestivatingToday() == (today >= female->AestivationTemperatureC()),
			"a pre-release female rests exactly when the week reaches her own threshold");
		(female->AestivatingToday() ? resting : active)++;
	});
	Require(resting > 0 && active > 0, "with a spread, resting and active females share one week");
	CheckLists(*manager);
}

void AestivationCostStopsRisingAboveTheCap(Landscape& landscape)
{
	// User decision Q-NO-61a (L-178, NO-62; Deviation NOC-35): an aestivating
	// female pays factor x the resting power at min(daily mean temperature,
	// cap); above the cap her cost no longer rises with temperature. A female
	// that is not aestivating pays the full resting power at the day's mean,
	// whatever the cap. Two summer days of the test weather with different
	// daily means are used; the aestivation threshold is set below (all
	// aestivate) or above (none do) any temperature to make each case certain.
	int x, y; FindHost(landscape, x, y);
	if (!cfg_NoctuaAestivationCostMaxTemperature.get_definedinconfig())
		Near(cfg_NoctuaAestivationCostMaxTemperature.value(), 17.0, "the cap defaults to 17 degrees C (Q-NO-61a)");
	const auto& energy = Noctua_Female::EnergySettings();
	// One-day run: returns the day's mean temperature and the expected
	// resting power, after checking every female's resting power today.
	const auto run_day = [&](int day, double cap, double threshold, bool aestivating) {
		Parameters parameters;
		parameters.Set(cfg_NoctuaAestivationTemperature, threshold);
		parameters.Set(cfg_NoctuaAestivationCostMaxTemperature, cap);
		// The weather is moved to the requested day with the calendar, and back
		// to the saved day after the calendar is restored (the restorer is
		// declared first, so it is destroyed last), so that the two days have
		// their own daily means (Weather::Tick reads g_date; as the Pieris
		// contracts do).
		struct WeatherRestorer { ~WeatherRestorer() { g_weather->Tick(); } } weather_restorer;
		CalendarFixture calendar; calendar.AdvanceTo(day);
		g_weather->Tick();
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		for (int i = 0; i < 5; ++i) manager->CreateFemale(x, y);
		manager->Run(1);
		const double t = manager->DailyTemperature();
		const double factor = cfg_NoctuaAestivationRestingFactor.value();
		const double expected = aestivating
			? factor * Noctua::RestingPowerW(energy, std::min(t, cap))
			: Noctua::RestingPowerW(energy, t);
		int n = 0;
		ForEachFemale(*manager, [&](Noctua_Female* female) {
			++n;
			Require(female->AestivatingToday() == aestivating, "aestivation follows the threshold");
			Near(female->RestingPowerTodayW(), expected, "resting power today follows the capped rule", 1e-15);
		});
		Require(n == 5, "every female is alive after one day");
		CheckLists(*manager);
		return std::pair<double, double>{t, expected};
	};
	// Each day's mean temperature and aestivation cost, uncapped (cap 100).
	const auto [t1, p1] = run_day(170, 100.0, -50.0, true);
	const auto [t2, p2] = run_day(200, 100.0, -50.0, true);
	Require(std::abs(t1 - t2) > 0.5, "the two test days differ in mean temperature");
	Require(p1 != p2, "uncapped, the aestivation cost differs between the days");
	// Cap below both days' means: the cost is the cost at the cap on both
	// days, so it does not rise from the cooler to the warmer day, and it is
	// below the uncapped cost.
	const double cap = std::min(t1, t2) - 2.0;
	const auto [u1, q1] = run_day(170, cap, -50.0, true);
	const auto [u2, q2] = run_day(200, cap, -50.0, true);
	Near(u1, t1, "same weather on day 170");
	Near(u2, t2, "same weather on day 200");
	Near(q1, q2, "above the cap the aestivation cost no longer rises with temperature", 1e-15);
	Near(q1, cfg_NoctuaAestivationRestingFactor.value() * Noctua::RestingPowerW(energy, cap),
		"the capped cost is the factor x the resting power at the cap", 1e-15);
	Require(q1 < p1 && q2 < p2, "the capped cost is below the uncapped cost on days above the cap");
	// Cap above both days' means: the cap never binds (the NO-34 rule).
	const double high = std::max(t1, t2) + 5.0;
	Near(run_day(170, high, -50.0, true).second, p1, "a cap above the day's mean does not change the cost", 1e-15);
	// An active female (threshold above any temperature) pays the full
	// resting power at the day's mean: the cap is for aestivation only.
	run_day(200, cap, 100.0, false);
	std::cout << "NO-62 day means " << t1 << " / " << t2 << " C; aestivation cost uncapped "
		<< p1 * 1e3 << " / " << p2 * 1e3 << " mW; cap " << cap << " C: " << q1 * 1e3 << " / " << q2 * 1e3 << " mW" << std::endl;
}

void CrowdingActsOnSurfaceInstarsOnly(Landscape& landscape)
{
	// NO-58 (user decision Q-NO-46c; NOC-25): Eq. 3 crowding (alpha d^beta)
	// kills the surface instars 1-6; instar 7 and the prepupa, in the soil,
	// take only m0. One polygon holds 10 cohorts of 400 first instars and 100
	// individual instar-7 larvae and 100 prepupae, all counted in its census.
	// m0 = 0, alpha 1, beta 1; the cold rule up to 50 °C at probability 0
	// removes the thermal factor; moisture is off. So every surface larva dies
	// with probability min(1, d) and no soil larva can die.
	Parameters parameters;
	parameters.Set(cfg_NoctuaLarvalDensityAlpha, 1.0);
	parameters.Set(cfg_NoctuaLarvalColdUpperTemperature, 50.0);
	CalendarFixture calendar; calendar.AdvanceTo(200);
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	Require(!Noctua_Base::m_Moisture, "moisture mortality is off in this contract case");
	int x, y; FindHost(landscape, x, y);
	const double instar7 = Noctua_Larva::m_FeedingDevelopmentFraction * 6.5 / 7.0; // mid instar 7
	for (int i = 0; i < 10; ++i) manager->CreateLarva(x, y, {}, 400);
	for (int i = 0; i < 100; ++i) manager->CreateLarva(x, y, {Noctua::LarvalStage::Seventh, instar7});
	for (int i = 0; i < 100; ++i)
		manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, Noctua_Larva::m_FeedingDevelopmentFraction});
	manager->Run(1);
	Require(manager->LarvaeInPolygonAt(x, y) == 4200, "the census counts surface and soil larvae");
	const double d = manager->LarvalDensityPer100SquareMetresAt(x, y);
	const double p_surface = Noctua::LarvalColdPeriodMortalityProbability(Noctua::LarvalStage::First,
		manager->DailyTemperature(), d, Noctua_Larva::m_LarvalMortality, *Noctua_Larva::m_LarvalCold);
	Require(std::abs(p_surface - std::min(1.0, d)) < 1e-12, "a surface larva's probability is min(1, alpha d)");
	std::uint64_t surface = 0, soil = 0;
	for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Larva)])
		for (auto* a : *list) {
			if (a->GetCurrentStateNo() < 0) continue;
			const auto* larva = static_cast<Noctua_Larva*>(a);
			const auto stage = larva->Stage();
			if (stage == Noctua::LarvalStage::Seventh || stage == Noctua::LarvalStage::Prepupa)
				soil += static_cast<std::uint64_t>(larva->Count());
			else surface += static_cast<std::uint64_t>(larva->Count());
		}
	Require(soil == 200, "no instar 7 or prepupa dies of crowding (NO-58)");
	const double expected = 4000.0 * (1.0 - p_surface), sd = std::sqrt(4000.0 * p_surface * (1.0 - p_surface));
	Require(std::abs(static_cast<double>(surface) - expected) <= 5.0 * sd + 1.0,
		"the first instars die at the crowding probability");
	Require(p_surface > 0.01, "the polygon is crowded enough for the case to test something");
	CheckLists(*manager);
}

void CrowdingSizeAsymmetric(Landscape& landscape)
{
	// NO-83 (user Q-NO-82b; NOC-45): NOCTUA_LARVAL_CROWDING_SIZE_ASYMMETRIC is
	// on by code default since NO-85 (user Q-NO-84a). With it on, a surface larva's d counts only the
	// surface larvae of its polygon at least as far developed as itself. One
	// host polygon holds one cohort of 400 fourth instars (older), 10 cohorts
	// of 400 first instars (new hatchlings) and 100 instar-7 larvae (soil).
	// m0 0, beta 1, form 0 (probability min(1, alpha d)), no thermal factor,
	// moisture and vegetation removal off: crowding is the only cause of
	// death. alpha is set so that a first instar dies with probability 0.5
	// with the key on. Key on: the older cohort is crowded by itself only
	// (p = 0.5 x 400/4,400) and the first instars by all 4,400 surface
	// larvae; instar 7 crowds nobody. Key off: every surface larva takes the
	// whole census of 4,500 (p = 0.5 x 4,500/4,400).
	Require(!cfg_NoctuaLarvalCrowdingSizeAsymmetric.get_definedinconfig()
		&& cfg_NoctuaLarvalCrowdingSizeAsymmetric.value(),
		"size-asymmetric crowding is on by code default (NO-85)");
	const bool saved = cfg_NoctuaLarvalCrowdingSizeAsymmetric.value();
	int x, y; FindHost(landscape, x, y);
	const double area_m2 = landscape.SupplyPolygonAreaVector(landscape.SupplyPolyRefIndex(x, y));
	const double alpha = 0.5 / (4400.0 * 100.0 / area_m2);
	const double older = Noctua_Larva::m_FeedingDevelopmentFraction * 3.5 / 7.0; // mid instar 4
	const double instar7 = Noctua_Larva::m_FeedingDevelopmentFraction * 6.5 / 7.0; // mid instar 7
	struct Day { long older_alive, young_alive; };
	const auto one_day = [&](const bool key_on) -> Day {
		Parameters parameters;
		parameters.Set(cfg_NoctuaLarvalDensityAlpha, alpha);
		parameters.Set(cfg_NoctuaLarvalColdUpperTemperature, 50.0);
		cfg_NoctuaLarvalCrowdingSizeAsymmetric.set(key_on);
		CalendarFixture calendar; calendar.AdvanceTo(200);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		Require(!Noctua_Base::m_Moisture, "moisture mortality is off in this contract case");
		Require(Noctua_Larva::m_CrowdingSizeAsymmetric == key_on, "the manager copies the key");
		manager->CreateLarva(x, y, {Noctua::LarvalStage::Fourth, older}, 400);
		for (int i = 0; i < 10; ++i) manager->CreateLarva(x, y, {}, 400);
		for (int i = 0; i < 100; ++i) manager->CreateLarva(x, y, {Noctua::LarvalStage::Seventh, instar7});
		manager->Run(1);
		Require(manager->LarvaeInPolygonAt(x, y) == 4500, "the census still counts every larva");
		if (key_on) {
			// The census by development: 400 at the older progress or beyond,
			// 4,400 at progress 0 or beyond; instar 7 is not counted.
			Require(std::abs(manager->SurfaceLarvalDensityAtLeastAsDevelopedPer100SquareMetresAt(x, y, older)
				- 400.0 * 100.0 / area_m2) < 1e-9, "the older larva counts only its own cohort");
			Require(std::abs(manager->SurfaceLarvalDensityAtLeastAsDevelopedPer100SquareMetresAt(x, y, 0.0)
				- 4400.0 * 100.0 / area_m2) < 1e-9, "a first instar counts every surface larva");
			Require(manager->SurfaceLarvalDensityAtLeastAsDevelopedPer100SquareMetresAt(x, y, 0.5) == 0.0,
				"no surface larva is beyond instar 4");
		}
		else {
			bool threw = false;
			try { manager->SurfaceLarvalDensityAtLeastAsDevelopedPer100SquareMetresAt(x, y, 0.0); }
			catch (const std::logic_error&) { threw = true; }
			Require(threw, "key off: no census by development is kept");
		}
		Day day{0, 0};
		long soil = 0;
		for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Larva)])
			for (auto* a : *list) {
				if (a->GetCurrentStateNo() < 0) continue;
				const auto* larva = static_cast<Noctua_Larva*>(a);
				if (larva->Stage() >= Noctua::LarvalStage::Seventh) soil += larva->Count();
				else if (larva->DevelopmentProgress() >= older) day.older_alive += larva->Count();
				else day.young_alive += larva->Count();
			}
		Require(soil == 100, "instar 7 takes no crowding");
		CheckLists(*manager);
		return day;
	};
	const auto near = [](const long alive, const double n, const double p) {
		return std::abs(static_cast<double>(alive) - n * (1.0 - p)) <= 5.0 * std::sqrt(n * p * (1.0 - p)) + 1.0;
	};
	const Day on = one_day(true);
	Require(near(on.older_alive, 400.0, 0.5 * 400.0 / 4400.0),
		"key on: the older larvae take no crowding from the new hatchlings");
	Require(near(on.young_alive, 4000.0, 0.5),
		"key on: the first instars are crowded by the older larvae and each other");
	const Day off = one_day(false);
	Require(near(off.older_alive, 400.0, 0.5 * 4500.0 / 4400.0) && near(off.young_alive, 4000.0, 0.5 * 4500.0 / 4400.0),
		"key off: every surface larva takes the whole census, as before");
	Require(on.older_alive > off.older_alive + 100, "the key spares the older larvae");
	cfg_NoctuaLarvalCrowdingSizeAsymmetric.set(saved);
}

void DensityFormSurvivorsRiseWithDensity(Landscape& landscape)
{
	// NO-72 (user Q-NO-70b, L-188; NOC-43): NOCTUA_LARVAL_DENSITY_FORM is 2
	// (the within-day form) by code default since NO-76 (user Q-NO-72b; 0,
	// the daily probability capped at 1, until then). Under form
	// 2 (WithinDay: survival (1 + alpha beta d^beta)^(-1/beta)) a polygon's
	// daily survivors rise with its density; under form 0 they fall to none
	// and under form 1 (Exponential, survival exp(-alpha d^beta), a Ricker
	// curve) they fall once alpha beta d^beta > 1. One host polygon holds
	// 1,000, 2,000 or 4,000 first instars (cohorts of 500); beta 1 and alpha
	// set so that alpha d = 0.5, 1 and 2; m0 0, no thermal factor (the cold
	// rule up to 50 °C at probability 0), no moisture. Expected survivors:
	// form 0: 500, 0, 0; form 1: 607, 736, 541; form 2: 667, 1000, 1333.
	Require(!cfg_NoctuaLarvalDensityForm.get_definedinconfig() && cfg_NoctuaLarvalDensityForm.value() == 2,
		"the Eq. 3 form is 2 (within-day) by code default (NO-76)");
	int x, y; FindHost(landscape, x, y);
	const double area = landscape.SupplyPolygonAreaVector(landscape.SupplyPolyRefIndex(x, y));
	const double d1 = 100.0 * 1000.0 / area; // larvae per 100 m2 at 1,000 larvae
	const int saved_form = cfg_NoctuaLarvalDensityForm.value();
	for (const int form : {0, 1, 2}) {
		double survivors[3] = {};
		const int sizes[3] = {1, 2, 4};
		for (int k = 0; k < 3; ++k) {
			Parameters parameters;
			parameters.Set(cfg_NoctuaLarvalDensityAlpha, 0.5 / d1);
			parameters.Set(cfg_NoctuaLarvalColdUpperTemperature, 50.0);
			cfg_NoctuaLarvalDensityForm.set(form);
			CalendarFixture calendar; calendar.AdvanceTo(200);
			auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
			Require(!Noctua_Base::m_Moisture, "moisture mortality is off in this contract case");
			Require(static_cast<int>(Noctua_Larva::m_LarvalMortality.form) == form, "the manager copies the Eq. 3 form");
			for (int i = 0; i < 2 * sizes[k]; ++i) manager->CreateLarva(x, y, {}, 500);
			manager->Run(1);
			const double n = 1000.0 * sizes[k];
			const double ad = 0.5 * sizes[k]; // alpha d
			const double s = form == 0 ? std::max(0.0, 1.0 - ad) : form == 1 ? std::exp(-ad) : 1.0 / (1.0 + ad);
			Near(1.0 - Noctua::DensityDailyMortalityProbability(manager->LarvalDensityPer100SquareMetresAt(x, y),
				Noctua_Larva::m_LarvalMortality), s, "the day's crowding survival of the form", 1e-9);
			std::uint64_t alive = 0;
			for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Larva)])
				for (auto* a : *list)
					if (a->GetCurrentStateNo() >= 0) alive += static_cast<std::uint64_t>(static_cast<Noctua_Larva*>(a)->Count());
			survivors[k] = static_cast<double>(alive);
			Require(std::abs(survivors[k] - n * s) <= 5.0 * std::sqrt(n * s * (1.0 - s)) + 1.0,
				"the first instars survive at the form's probability");
			CheckLists(*manager);
		}
		if (form == 2)
			Require(survivors[0] < survivors[1] && survivors[1] < survivors[2],
				"form 2: a polygon's daily survivors rise with its density (no over-compensation)");
		else if (form == 0)
			Require(survivors[1] == 0.0 && survivors[2] == 0.0 && survivors[0] > 0.0,
				"form 0: once m0 + alpha d reaches 1 no larva survives the day (over-compensation)");
		else
			Require(survivors[2] < survivors[1], "form 1: survivors fall once alpha beta d^beta > 1 (Ricker)");
	}
	cfg_NoctuaLarvalDensityForm.set(saved_form);
}

void SoilStagesTakeTheirOwnBackgroundRate(Landscape& landscape)
{
	// NO-64 (user decision Q-NO-63a, L-180; NOC-25): instar 7 and the
	// prepupa die at the soil-stage m0 (NOCTUA_SOIL_STAGE_BASELINE_MORTALITY),
	// the surface instars 1-6 at the larval m0
	// (NOCTUA_LARVAL_BASELINE_MORTALITY). One polygon holds 10 first instars,
	// 10 sixth instars, 10 instar-7 larvae and 10 prepupae, all individuals.
	// No crowding (alpha 0), no thermal factor (the cold rule up to 50 °C at
	// probability 0), no moisture, no parasitism. With one rate 1 and the
	// other 0, the day's deaths show which rate each stage takes, without
	// depending on a draw: (a) soil 1, surface 0: every soil larva dies and
	// every surface larva lives; (b) soil 0, surface 1: the reverse.
	int x, y; FindHost(landscape, x, y);
	const double f = Noctua_Larva::m_FeedingDevelopmentFraction;
	for (const bool soil_rate_one : {true, false}) {
		Parameters parameters;
		parameters.Set(cfg_NoctuaLarvalBaselineMortality, soil_rate_one ? 0.0 : 1.0);
		parameters.Set(cfg_NoctuaSoilStageBaselineMortality, soil_rate_one ? 1.0 : 0.0);
		parameters.Set(cfg_NoctuaLarvalColdUpperTemperature, 50.0);
		CalendarFixture calendar; calendar.AdvanceTo(200);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		Require(!Noctua_Base::m_Moisture, "moisture mortality is off in this contract case");
		Require(Noctua_Larva::m_SoilStageBaselineMortality == (soil_rate_one ? 1.0 : 0.0)
			&& Noctua_Larva::m_LarvalMortality.baseline_daily_probability == (soil_rate_one ? 0.0 : 1.0),
			"the manager copies both rates into the larva's statics");
		for (int i = 0; i < 10; ++i) {
			manager->CreateLarva(x, y, {Noctua::LarvalStage::First, f * 0.5 / 7.0});
			manager->CreateLarva(x, y, {Noctua::LarvalStage::Sixth, f * 5.5 / 7.0});
			manager->CreateLarva(x, y, {Noctua::LarvalStage::Seventh, f * 6.5 / 7.0});
			manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, f});
		}
		manager->Run(1);
		int by_stage[8] = {};
		for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Larva)])
			for (auto* a : *list) {
				if (a->GetCurrentStateNo() < 0) continue;
				const auto* larva = static_cast<Noctua_Larva*>(a);
				by_stage[static_cast<int>(larva->Stage())] += larva->Count();
			}
		int surface = 0; // instars 1-6, whatever instar they reached today
		for (int i = static_cast<int>(Noctua::LarvalStage::First); i <= static_cast<int>(Noctua::LarvalStage::Sixth); ++i)
			surface += by_stage[i];
		const int seventh = by_stage[static_cast<int>(Noctua::LarvalStage::Seventh)];
		const int prepupae = by_stage[static_cast<int>(Noctua::LarvalStage::Prepupa)];
		if (soil_rate_one) {
			Require(seventh == 0 && prepupae == 0 && manager->GetLiveArraySize(Index(Stage::Pupa)) == 0,
				"at soil m0 = 1 every instar-7 larva and prepupa dies");
			Require(surface == 20, "at larval m0 = 0 no surface larva dies, whatever the soil rate");
		}
		else {
			Require(surface == 0, "at larval m0 = 1 every surface larva dies");
			Require(seventh == 10 && prepupae == 10,
				"at soil m0 = 0 no instar-7 larva or prepupa dies, whatever the larval rate");
		}
		CheckLists(*manager);
	}
}

void SoilStageWetEdge(Landscape& landscape)
{
	// NO-70 (user Q-NO-69b, L-186; NOC-11): NOCTUA_SOIL_STAGE_WET_EDGE_MPA is
	// 0.001 MPa by code default since NO-85 (user Q-NO-84a; 0 = off until
	// then). Off (0), instar 7 takes the larval moisture record and the
	// prepupa the larval edges with its own hazards (X26). Set above 0, instar 7 and the prepupa read wetness against that edge with
	// the prepupal hazards and the larval dry edge, while the surface instars
	// keep the larval record. The response is read through the larva's own
	// selection (Noctua_Larva::MoistureResponse), as DeathsToday reads it;
	// the contract landscape has no soil suction, so no animal is stepped.
	// An edge drier than the dry edge stops the manager at the start.
	const bool moisture = cfg_NoctuaMoistureMortality.value();
	const int start_number = cfg_NoctuaStartNumber.value();
	cfg_NoctuaMoistureMortality.set(true);
	cfg_NoctuaStartNumber.set(0);
	Parameters parameters;
	using L = Noctua::LarvalStage;
	const auto same = [](const Noctua::MoistureSurvivalParameters& a, const Noctua::MoistureSurvivalParameters& b) {
		return a.wet_edge_mpa == b.wet_edge_mpa && a.dry_edge_mpa == b.dry_edge_mpa
			&& a.wet_hazard_per_day == b.wet_hazard_per_day && a.dry_hazard_per_day == b.dry_hazard_per_day;
	};
	Require(!cfg_NoctuaSoilStageWetEdge.get_definedinconfig() && cfg_NoctuaSoilStageWetEdge.value() == 0.001,
		"the soil-stage wet edge is 0.001 MPa by code default (NO-85)");
	{
		parameters.Set(cfg_NoctuaSoilStageWetEdge, 0.0);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		Require(Noctua_Larva::m_SoilStageWetEdgeMpa == 0.0, "the manager copies the off value");
		const auto& m = *Noctua_Base::m_Moisture;
		Require(same(Noctua_Larva::MoistureResponse(L::First), m.developing_larvae)
			&& same(Noctua_Larva::MoistureResponse(L::Sixth), m.developing_larvae)
			&& same(Noctua_Larva::MoistureResponse(L::Seventh), m.developing_larvae)
			&& same(Noctua_Larva::MoistureResponse(L::Prepupa), Noctua::PrepupalMoistureParameters(m)),
			"off: instar 7 takes the larval record, the prepupa the larval edges with its own hazards (X26)");
	}
	{
		parameters.Set(cfg_NoctuaSoilStageWetEdge, 0.02);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		Require(Noctua_Larva::m_SoilStageWetEdgeMpa == 0.02, "the manager copies the soil-stage wet edge");
		const auto& m = *Noctua_Base::m_Moisture;
		const Noctua::MoistureSurvivalParameters soil{0.02, m.developing_larvae.dry_edge_mpa,
			m.prepupae.wet_hazard_per_day, m.prepupae.dry_hazard_per_day};
		Require(same(Noctua_Larva::MoistureResponse(L::Seventh), soil)
			&& same(Noctua_Larva::MoistureResponse(L::Prepupa), soil),
			"on: instar 7 and the prepupa take the soil-stage edge with the prepupal hazards");
		Require(same(Noctua_Larva::MoistureResponse(L::First), m.developing_larvae)
			&& same(Noctua_Larva::MoistureResponse(L::Sixth), m.developing_larvae),
			"on: the surface instars keep the larval record");
		// At a suction of 0.015 MPa (moist, unsaturated) a soil larva now
		// takes the wet hazard h (1 - 0.015 / 0.02)^2 = 0.0625 h, while the
		// surface larva (wet edge 0.01 MPa by default since NO-85) takes none.
		Near(Noctua::MoistureDailySurvivalFactor(0.015, Noctua_Larva::MoistureResponse(L::Seventh)).value(),
			std::exp(-m.prepupae.wet_hazard_per_day * 0.0625), "soil stage wet survival at 0.015 MPa");
		Near(Noctua::MoistureDailySurvivalFactor(0.015, Noctua_Larva::MoistureResponse(L::First)).value(), 1.0,
			"surface instar takes no wet hazard at 0.015 MPa");
		// The NO-85 surface wet limit (edge 0.01 MPa, 0.02 per day): at
		// 0.005 MPa a surface larva survives exp(-0.02 (1 - 0.005/0.01)^2) =
		// exp(-0.005) = 0.995012.
		Near(Noctua::MoistureDailySurvivalFactor(0.005, Noctua_Larva::MoistureResponse(L::First)).value(),
			std::exp(-0.005), "surface instar wet survival at 0.005 MPa under the NO-85 default");
	}
	{
		parameters.Set(cfg_NoctuaSoilStageWetEdge, 2.0); // drier than the 1.5 MPa dry edge
		bool stopped = false;
		try { Noctua_Population_Manager manager(&landscape); }
		catch (const std::invalid_argument&) { stopped = true; }
		Require(stopped, "a soil-stage wet edge above the dry edge stops the manager");
	}
	cfg_NoctuaStartNumber.set(start_number);
	cfg_NoctuaMoistureMortality.set(moisture);
}

void WetMaxInstar(Landscape& landscape)
{
	// NO-91 (user Q-NO-89b, Q-NO-90c; NOC-11): NOCTUA_MOISTURE_WET_MAX_INSTAR
	// is the highest surface instar that takes the wet hazard of
	// NOCTUA_MOISTURE_LARVAE (wet deaths of young cutworms only: Esbjerg et
	// al. 1986; Bowden et al. 1983). Default 6 reproduces the rule before
	// NO-91: every surface instar keeps the full larval record. At 3, instars
	// 4-6 keep the edges and the dry hazard but take no wet death; instars 1-3,
	// instar 7 and the prepupa are unchanged. Read through the larva's own
	// selection (Noctua_Larva::MoistureResponse), as DeathsToday reads it; the
	// contract landscape has no soil suction, so no animal is stepped. A
	// value outside 0-6 stops the manager at the start.
	const bool moisture = cfg_NoctuaMoistureMortality.value();
	const int max_instar = cfg_NoctuaMoistureWetMaxInstar.value();
	cfg_NoctuaMoistureMortality.set(true);
	Parameters parameters;
	using L = Noctua::LarvalStage;
	const auto same = [](const Noctua::MoistureSurvivalParameters& a, const Noctua::MoistureSurvivalParameters& b) {
		return a.wet_edge_mpa == b.wet_edge_mpa && a.dry_edge_mpa == b.dry_edge_mpa
			&& a.wet_hazard_per_day == b.wet_hazard_per_day && a.dry_hazard_per_day == b.dry_hazard_per_day;
	};
	const L surface[] = {L::First, L::Second, L::Third, L::Fourth, L::Fifth, L::Sixth};
	{
		// Default 6: the current behaviour, every surface instar the larval record.
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		Require(Noctua_Larva::m_MoistureWetMaxInstar == 6, "the manager copies the default 6");
		const auto& m = *Noctua_Base::m_Moisture;
		bool all = true;
		for (const L stage : surface) all = all && same(Noctua_Larva::MoistureResponse(stage), m.developing_larvae);
		Require(all, "default 6: surface instars 1-6 take the full larval record (rule before NO-91)");
		// Wet soil at 0.005 MPa: exp(-0.02 (1 - 0.005/0.01)^2) = exp(-0.005).
		Near(Noctua::MoistureDailySurvivalFactor(0.005, Noctua_Larva::MoistureResponse(L::Sixth)).value(),
			std::exp(-0.005), "default 6: instar 6 takes the wet death at 0.005 MPa");
	}
	{
		cfg_NoctuaMoistureWetMaxInstar.set(3);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		Require(Noctua_Larva::m_MoistureWetMaxInstar == 3, "the manager copies the value 3");
		const auto& m = *Noctua_Base::m_Moisture;
		Require(same(Noctua_Larva::MoistureResponse(L::First), m.developing_larvae)
			&& same(Noctua_Larva::MoistureResponse(L::Third), m.developing_larvae),
			"at 3: instars 1-3 keep the full larval record");
		Noctua::MoistureSurvivalParameters older = m.developing_larvae;
		older.wet_hazard_per_day = 0.0;
		Require(same(Noctua_Larva::MoistureResponse(L::Fourth), older)
			&& same(Noctua_Larva::MoistureResponse(L::Sixth), older),
			"at 3: instars 4-6 keep the edges and dry hazard, with no wet hazard");
		// Instar 7 and the prepupa are soil stages: unchanged (soil-stage edge 0.001 MPa by default).
		const Noctua::MoistureSurvivalParameters soil{cfg_NoctuaSoilStageWetEdge.value(), m.developing_larvae.dry_edge_mpa,
			m.prepupae.wet_hazard_per_day, m.prepupae.dry_hazard_per_day};
		Require(same(Noctua_Larva::MoistureResponse(L::Seventh), soil)
			&& same(Noctua_Larva::MoistureResponse(L::Prepupa), soil),
			"at 3: instar 7 and the prepupa are not affected");
		// A larva above the limit takes no wet death, whatever the wetness;
		// the young larva still does; the dry side is unchanged.
		Near(Noctua::MoistureDailySurvivalFactor(0.005, Noctua_Larva::MoistureResponse(L::Fourth)).value(), 1.0,
			"at 3: instar 4 takes no wet death at 0.005 MPa");
		Near(Noctua::MoistureDailySurvivalFactor(0.0001, Noctua_Larva::MoistureResponse(L::Sixth)).value(), 1.0,
			"at 3: instar 6 takes no wet death in saturated soil");
		Near(Noctua::MoistureDailySurvivalFactor(0.005, Noctua_Larva::MoistureResponse(L::Third)).value(),
			std::exp(-0.005), "at 3: instar 3 still takes the wet death at 0.005 MPa");
		// Dry side: at 15 MPa, exp(-0.01 ln(15/1.5)^2) = exp(-0.01 x 5.3019) = 0.94834.
		Near(Noctua::MoistureDailySurvivalFactor(15.0, Noctua_Larva::MoistureResponse(L::Fourth)).value(),
			Noctua::MoistureDailySurvivalFactor(15.0, m.developing_larvae).value(),
			"at 3: instar 4 keeps the dry death");
	}
	{
		cfg_NoctuaMoistureWetMaxInstar.set(7);
		bool stopped = false;
		try { Noctua_Population_Manager manager(&landscape); }
		catch (const std::invalid_argument&) { stopped = true; }
		Require(stopped, "a wet max instar above 6 stops the manager");
	}
	cfg_NoctuaMoistureWetMaxInstar.set(max_instar);
	cfg_NoctuaMoistureMortality.set(moisture);
}

void ParasitismAtPupation(Landscape& landscape)
{
	// Q-NO-32b (L-114, NO-34): the manager draws the year's parasitism
	// probability uniform in [0, maximum]; each pupating prepupa dies of it
	// with that probability. Maximum 0: none; maximum 1: every pupation is
	// either a pupa or a parasitism death.
	int x, y; FindHost(landscape, x, y);
	for (const double maximum : {0.0, 1.0}) {
		Parameters parameters;
		parameters.Set(cfg_NoctuaPupationParasitismMaximum, maximum);
		CalendarFixture calendar; calendar.AdvanceTo(180);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		for (int i = 0; i < 200; ++i) manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, 1.0});
		manager->Run(1); // initialisation pass and first dormant day
		manager->Run(1);
		const double p = manager->PupationParasitismToday();
		Require(p >= 0.0 && p <= maximum, "the year's probability lies in [0, maximum]");
		Require(manager->PupationEvents() + manager->PupationParasitismDeaths() == 200,
			"every completed prepupa either pupates or dies of parasitism on a warm day");
		if (maximum == 0.0) Require(manager->PupationParasitismDeaths() == 0, "no parasitism when off");
		// Binomial(200, p): far outside 6 standard deviations only by error.
		const double sd = std::sqrt(200.0 * p * (1.0 - p));
		Require(std::abs(static_cast<double>(manager->PupationParasitismDeaths()) - 200.0 * p) <= 6.0 * sd + 1.0,
			"parasitism deaths are consistent with the year's probability");
		CheckLists(*manager);
	}
}

void MultiDayConsistency(Landscape& landscape)
{
	const Parameters parameters(0.01, 0.5, 0.02);
	CalendarFixture calendar; calendar.AdvanceTo(150);
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	int x, y; FindHost(landscape, x, y);
	for (int i = 0; i < 20; ++i) manager->CreatePupa(x, y, 0.9);
	for (int i = 0; i < 20; ++i) manager->CreateLarva(x, y);
	for (int day = 0; day < 30; ++day) { g_date->Tick(); manager->Run(1); CheckLists(*manager); }
	Require(manager->FemaleEmergences() + manager->MaleEmergences() > 0, "pupae emerge over a month");
}
/** \brief Turns the pesticide engine switch on, with one pesticide slot,
 *  for one case, and restores both (adult pesticide contract, X2, X237).
 *
 * The contract landscape is built with the engine off, so its fate engine is
 * not set up and every residue it supplies reads 0 (PesticideEngineCPU is a
 * no-op until initialised): exposure in the case comes only from a dose given
 * directly (TAnimalToxicity::addPesticide()). Animals must be created inside
 * the scope (the body-burden vector is sized at creation) and destroyed
 * before it ends. */
struct PesticideEngineScope {
	bool saved_switch = l_pest_enable_pesticide_engine.value();
	int saved_slots = g_pest_NoPPPs;
	PesticideEngineScope() { l_pest_enable_pesticide_engine.set(true); g_pest_NoPPPs = 1; }
	~PesticideEngineScope() { l_pest_enable_pesticide_engine.set(saved_switch); g_pest_NoPPPs = saved_slots; }
};

/// Sets one CfgBool for a case and restores it.
struct CfgBoolScope {
	CfgBool& cfg;
	bool saved;
	CfgBoolScope(CfgBool& a_cfg, bool value) : cfg(a_cfg), saved(a_cfg.value()) { cfg.set(value); }
	~CfgBoolScope() { cfg.set(saved); }
};

void AdultPesticideDeath(Landscape& landscape)
{
	// Adult pesticide death (shared Pollinator_Adult code; X2, handoff X237).
	// Threshold model, as Osmia: threshold 1 g, death probability 1 and no
	// decay. With the engine on (PesticideEngineScope), two adults on the same
	// cell; one is given 10 g of body burden. In the next day's BeginStep() she
	// dies of pesticide, before any other mortality; the unexposed one lives
	// (background mortality is off). Exposure from the landscape is not tested
	// here: the contract landscape has no fate engine (every residue reads 0).
	Parameters parameters;
	parameters.Set(cfg_NoctuaPesticideThreshold, 1.0);
	parameters.Set(cfg_NoctuaPesticideProbability, 1.0);
	parameters.Set(cfg_NoctuaPesticideDecayRate, 1.0);
	const CfgBoolScope threshold(cfg_NoctuaAdultThresholdBasedPesticideResponse, true);
	CalendarFixture calendar; calendar.AdvanceTo(200);
	const PesticideEngineScope engine;
	{
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		Noctua_Female* const dosed = manager->CreateFemale(x, y);
		Noctua_Female* const unexposed = manager->CreateFemale(x, y);
		Require(dosed->supplyTotalPesticide() == 0.0 && unexposed->supplyTotalPesticide() == 0.0,
			"a new female carries no pesticide");
		dosed->addPesticide(10.0, 0);
		manager->Run(1);
		Require(manager->GetLiveArraySize(Index(Stage::Female)) == 1, "the dosed female dies of pesticide");
		const Noctua_Female* survivor = nullptr;
		for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Female)])
			for (auto* animal : *list)
				if (animal->GetCurrentStateNo() >= 0) survivor = static_cast<const Noctua_Female*>(animal);
		Require(survivor == unexposed, "the unexposed female lives");
		Require(manager->FemalePesticideDeaths() == 1, "the female's pesticide death is counted (X240)");
		CheckLists(*manager);
	} // the animals go before the engine switch is restored
}

void LarvalPesticideDeath(Landscape& landscape)
{
	// Larval pesticide death (Pollinator::ImmaturePesticideResponse, Osmia egg
	// rule; X3). Threshold 1 ng, death probability 1; immature mortality off.
	// With the engine on (PesticideEngineScope), two first instars on the same
	// host cell; one is given 1 ug (1000 ng) of body burden. On its first
	// developing day the dosed larva dies of pesticide before its other
	// mortality; the undosed one carries nothing and lives. The contact route
	// is not exercised: the contract landscape has no fate engine (every
	// residue reads 0), so the dose is given directly, as in the adult case.
	// Breakdown factor 1 (the burden is kept overnight; X240): at the
	// default 0 the day's breakdown would clear the direct dose before the test.
	Parameters parameters;
	parameters.Set(cfg_NoctuaLarvaPesticideThreshold, 1.0);
	parameters.Set(cfg_NoctuaLarvaPesticideProbability, 1.0);
	parameters.Set(cfg_NoctuaPesticideDecayRate, 1.0);
	const CfgBoolScope threshold(cfg_NoctuaLarvaThresholdBasedPesticideResponse, true);
	CalendarFixture calendar; calendar.AdvanceTo(200);
	const PesticideEngineScope engine;
	{
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		Noctua_Larva* const dosed = manager->CreateLarva(x, y);
		Noctua_Larva* const undosed = manager->CreateLarva(x, y);
		Require(dosed->supplyTotalPesticide() == 0.0 && undosed->supplyTotalPesticide() == 0.0,
			"a new larva carries no pesticide");
		dosed->addPesticide(1.0e-6, 0);
		manager->Run(1); // initialisation pass
		manager->Run(1);
		// The undosed larva still meets the day's Eq. 8 thermal mortality (a
		// random draw, not switched off here), so whether it lives depends on
		// the random stream (NO-7: the stream changed with the density test).
		// The contract is that the pesticide death is the dosed larva's: one
		// pesticide death, and if the undosed larva lives it carries none (a
		// dead one is not read: it may already be deleted).
		Require(manager->LarvalPesticideDeaths() == 1, "the larval pesticide death is counted (X240)");
		std::size_t live = 0;
		for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Larva)])
			for (auto* animal : *list)
				if (animal->GetCurrentStateNo() >= 0) {
					++live;
					Require(animal == undosed, "the dosed larva dies of pesticide");
					Require(undosed->supplyTotalPesticide() == 0.0, "the undosed larva carries no pesticide");
				}
		Require(live <= 1, "the dosed larva dies of pesticide");
		CheckLists(*manager);
	} // the animals go before the engine switch is restored
}

void PesticideBurdenBreaksDownAndPassesOn(Landscape& landscape)
{
	// Daily breakdown and passage to the next stage (user decisions X240, e
	// and f). Breakdown factor 0.5 (half the burden kept each day); the death
	// test is off (Osmia default); immature mortality off; midsummer, warm
	// enough for prepupal release. (1) A completed prepupa given 1 ug halves
	// its burden at the start of each of its days, pupates, and its pupa
	// carries the burden of the same individual; the pupa then halves it
	// again on its own first day. (2) A completed pupa given 1 ug halves it on
	// its day and the emerging female carries 0.5 ug.
	Parameters parameters;
	parameters.Set(cfg_NoctuaPesticideDecayRate, 0.5);
	CalendarFixture calendar; calendar.AdvanceTo(180);
	const PesticideEngineScope engine;
	{
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, 1.0})->addPesticide(1.0e-6, 0);
		double expected = 1.0e-6;
		for (int day = 0; day < 5 && manager->PupationEvents() == 0; ++day) {
			manager->Run(1);
			expected *= 0.5; // the prepupa's day starts with the breakdown
		}
		Require(manager->PupationEvents() == 1, "the completed prepupa pupates on a warm day");
		Noctua_Pupa* pupa = nullptr;
		for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Pupa)])
			for (auto* animal : *list) pupa = static_cast<Noctua_Pupa*>(animal);
		Require(pupa && pupa->supplyTotalPesticide() == expected,
			"the pupa carries the larva's burden, broken down once a day (not again on the day it formed)");
		manager->Run(1);
		Require(pupa->GetCurrentStateNo() >= 0 && pupa->supplyTotalPesticide() == expected * 0.5,
			"the pupa's burden halves on its own next day");
		CheckLists(*manager);
	}
	{
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		manager->CreatePupa(x, y, 1.0)->addPesticide(1.0e-6, 0);
		manager->Run(1);
		Require(manager->FemaleEmergences() == 1, "the completed pupa emerges as a female");
		Noctua_Female* female = nullptr;
		for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Female)])
			for (auto* animal : *list) female = static_cast<Noctua_Female*>(animal);
		Require(female && female->supplyTotalPesticide() == 0.5e-6,
			"the female carries the pupa's burden after the pupa's breakdown");
		CheckLists(*manager);
	} // the animals go before the engine switch is restored
}

void LarvalLeafIntakeGivesABurden(Landscape& landscape)
{
	// Larval leaf intake (user decision X240, g). The contract landscape has
	// no fate engine, so it cannot supply a leaf residue (every residue reads
	// 0): the intake arithmetic is exercised with a set residue
	// (Pollinator::ImmaturePesticideResponse::AddLeafIntake(), which
	// TakeLeafIntake() calls with the landscape's residue). With
	// NOCTUA_PPP_LARVAL_LEAF_INTAKE 0.5 m2 a day (a test value; the real
	// amount is deferred), a leaf residue of 2 ug per m2 gives 1 ug. That
	// burden then kills the larva in its death test (threshold 1 ng,
	// probability 1, breakdown factor 1), and the death is counted.
	Parameters parameters;
	parameters.Set(cfg_NoctuaLarvalLeafIntake, 0.5);
	parameters.Set(cfg_NoctuaLarvaPesticideThreshold, 1.0);
	parameters.Set(cfg_NoctuaLarvaPesticideProbability, 1.0);
	parameters.Set(cfg_NoctuaPesticideDecayRate, 1.0);
	const CfgBoolScope threshold(cfg_NoctuaLarvaThresholdBasedPesticideResponse, true);
	CalendarFixture calendar; calendar.AdvanceTo(200);
	const PesticideEngineScope engine;
	{
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		Require(Noctua_Larva::LarvalLeafIntakeM2() == 0.5, "the species' leaf intake is the run's value");
		int x, y; FindHost(landscape, x, y);
		Noctua_Larva* const larva = manager->CreateLarva(x, y);
		Pollinator::ImmaturePesticideResponse().AddLeafIntake(*larva, {2.0e-6}, Noctua_Larva::LarvalLeafIntakeM2());
		Require(larva->supplyTotalPesticide() == 1.0e-6, "leaf residue x leaf eaten joins the burden");
		manager->Run(1); // initialisation pass
		manager->Run(1);
		Require(manager->GetLiveArraySize(Index(Stage::Larva)) == 0 && manager->LarvalPesticideDeaths() == 1,
			"the leaf dose kills the larva in its pesticide test");
		CheckLists(*manager);
	} // the animals go before the engine switch is restored
}

void EggPesticideDeath(Landscape& landscape)
{
	// Egg pesticide death (egg overspray route, user decision X241; Osmia egg
	// rule; package X3c). Threshold 1 ng, death probability 1, breakdown
	// factor 1; immature mortality off. With the engine on, two eggs on the
	// same host cell; one is given 1 ug (1000 ng), standing for an overspray
	// dose (the contract landscape has no fate engine, so no spray reaches
	// it). On its first day the dosed egg dies of pesticide before its other
	// mortality and the death is counted; the undosed egg lives with no burden.
	Parameters parameters;
	parameters.Set(cfg_NoctuaEggPesticideThreshold, 1.0);
	parameters.Set(cfg_NoctuaEggPesticideProbability, 1.0);
	parameters.Set(cfg_NoctuaPesticideDecayRate, 1.0);
	const CfgBoolScope threshold(cfg_NoctuaEggThresholdBasedPesticideResponse, true);
	CalendarFixture calendar; calendar.AdvanceTo(200);
	const PesticideEngineScope engine;
	{
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		Noctua_EggBatch* const dosed = manager->CreateEgg(x, y, 0.0);
		Noctua_EggBatch* const undosed = manager->CreateEgg(x, y, 0.0);
		Require(dosed->supplyTotalPesticide() == 0.0 && undosed->supplyTotalPesticide() == 0.0,
			"a new egg carries no pesticide");
		dosed->addPesticide(1.0e-6, 0);
		manager->Run(1);
		Require(manager->GetLiveArraySize(Index(Stage::Egg)) == 1, "the dosed egg dies of pesticide");
		const Noctua_EggBatch* survivor = nullptr;
		for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Egg)])
			for (auto* animal : *list)
				if (animal->GetCurrentStateNo() >= 0) survivor = static_cast<const Noctua_EggBatch*>(animal);
		Require(survivor == undosed && undosed->supplyTotalPesticide() == 0.0,
			"the undosed egg lives and carries no pesticide");
		Require(manager->EggPesticideDeaths() == 1, "the egg's pesticide death is counted (X3c)");
		Require(manager->LarvalPesticideDeaths() == 0 && manager->PupalPesticideDeaths() == 0,
			"no other stage's pesticide death is counted");
		CheckLists(*manager);
	} // the animals go before the engine switch is restored
}

void EggBurdenPassesToTheLarva(Landscape& landscape)
{
	// Egg to larva carry-over (user decisions X240, f, and X241). Breakdown
	// factor 0.5; the death tests are off (Osmia default); immature mortality
	// off. A completed egg given 1 ug halves its burden at the start of its
	// day, hatches, and the first-instar larva carries 0.5 ug (it is the same
	// individual and takes no second breakdown on the day it hatched); on its
	// next day the larva halves it again. The larva's Eq. 8 thermal survival
	// is stochastic (a hot day can kill a first instar), so the cold-period
	// rule is set to cover every daily mean up to 50 °C (the key's upper
	// limit) with a daily mortality of 0: the larva certainly lives.
	Parameters parameters;
	parameters.Set(cfg_NoctuaPesticideDecayRate, 0.5);
	parameters.Set(cfg_NoctuaLarvalColdUpperTemperature, 50.0);
	CalendarFixture calendar; calendar.AdvanceTo(200);
	const PesticideEngineScope engine;
	{
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		manager->CreateEgg(x, y, 1.0)->addPesticide(1.0e-6, 0);
		manager->Run(1);
		Require(manager->HatchEvents() == 1, "the completed egg hatches");
		Noctua_Larva* larva = nullptr;
		for (auto* list : (*manager->SupplyTheSubArrayPtr())[Index(Stage::Larva)])
			for (auto* animal : *list) larva = static_cast<Noctua_Larva*>(animal);
		Require(larva && larva->supplyTotalPesticide() == 0.5e-6,
			"the larva carries the egg's burden after the egg's breakdown");
		manager->Run(1);
		Require(larva->GetCurrentStateNo() >= 0 && larva->supplyTotalPesticide() == 0.25e-6,
			"the larva's burden halves on its own next day");
		CheckLists(*manager);
	} // the animals go before the engine switch is restored
}

void PupalPesticideDeathOnACarriedBurden(Landscape& landscape)
{
	// Pupal pesticide death on the burden carried from the larva (user
	// decision X241; package X3c). Breakdown factor 1; immature mortality off;
	// midsummer, warm enough for prepupal release. A completed prepupa given
	// 1 ug is tested by the larval rule with probability 0 (it survives, and
	// its burden is now a tested burden), pupates, and its pupa tests the
	// carried burden once against its own threshold (1 ng) with probability 1
	// (re-tested at every stage change, D26): the pupa dies of pesticide,
	// counted as a pupal death, although the pupa takes no route.
	Parameters parameters;
	parameters.Set(cfg_NoctuaPesticideDecayRate, 1.0);
	parameters.Set(cfg_NoctuaLarvaPesticideThreshold, 1.0);
	parameters.Set(cfg_NoctuaLarvaPesticideProbability, 0.0);
	parameters.Set(cfg_NoctuaPupaPesticideThreshold, 1.0);
	parameters.Set(cfg_NoctuaPupaPesticideProbability, 1.0);
	const CfgBoolScope larval_threshold(cfg_NoctuaLarvaThresholdBasedPesticideResponse, true);
	const CfgBoolScope pupal_threshold(cfg_NoctuaPupaThresholdBasedPesticideResponse, true);
	CalendarFixture calendar; calendar.AdvanceTo(180);
	const PesticideEngineScope engine;
	{
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		int x, y; FindHost(landscape, x, y);
		manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, 1.0})->addPesticide(1.0e-6, 0);
		for (int day = 0; day < 5 && manager->PupalPesticideDeaths() == 0; ++day) manager->Run(1);
		Require(manager->PupationEvents() == 1, "the completed prepupa pupates on a warm day");
		Require(manager->LarvalPesticideDeaths() == 0, "the prepupa survives its own test (probability 0)");
		Require(manager->PupalPesticideDeaths() == 1 && manager->GetLiveArraySize(Index(Stage::Pupa)) == 0,
			"the pupa dies of the burden it carries from the larva");
		Require(manager->FemaleEmergences() + manager->MaleEmergences() == 0, "no adult emerges");
		CheckLists(*manager);
	} // the animals go before the engine switch is restored
}

/// Day (1 = first day after the initialisation pass) on which each of `n`
/// prepupae (progress 0.8, just entered) or new pupae (progress 0) placed on
/// DOY 180 completes the stage: pupation for prepupae, emergence for pupae.
std::vector<int> CompletionDays(Landscape& landscape, double sd, bool prepupae, int n)
{
	Parameters parameters(0.0, 0.0); // no mortality; adults are males and leave
	parameters.Set(cfg_NoctuaDevelopmentRateSd, sd);
	CalendarFixture calendar; calendar.AdvanceTo(180);
	auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
	int x, y; FindHost(landscape, x, y);
	for (int i = 0; i < n; ++i) {
		if (prepupae) manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, 0.8});
		else manager->CreatePupa(x, y, 0.0);
	}
	manager->Run(1); // initialisation pass
	std::vector<int> days;
	std::uint64_t done = 0;
	for (int day = 1; day <= 200 && static_cast<int>(days.size()) < n; ++day) {
		manager->Run(1);
		const std::uint64_t now = prepupae ? manager->PupationEvents()
			: manager->FemaleEmergences() + manager->MaleEmergences();
		for (; done < now; ++done) days.push_back(day);
	}
	Require(static_cast<int>(days.size()) == n, "every animal completes the stage within 200 days");
	CheckLists(*manager);
	return days;
}

void IndividualDevelopmentRate(Landscape& landscape)
{
	// NO-45, Deviation NOC-36: NOCTUA_DEVELOPMENT_RATE_SD. (1) At 0 (the
	// formal rule; the code default is 0.05 since NO-53, set to 0 here by
	// the case) development is the formal model's deterministic rule: all
	// prepupae entered on the same day pupate on the same day, all pupae
	// formed on the same day emerge on the same day, and that day is the day
	// the population curve gives (summed daily increments of the same
	// weather). (2) At SD 0.1 the same animals complete over several days,
	// around the deterministic day (each draws its own multiplier, N(1, SD)
	// held within 3 SD).
	for (const bool prepupae : {true, false}) {
		const auto fixed = CompletionDays(landscape, 0.0, prepupae, 60);
		Require(fixed.front() == fixed.back(), "SD 0: animals that start together finish together");
		// The deterministic day from the curve on the same days' temperatures.
		{
			const Parameters parameters(0.0, 0.0);
			CalendarFixture calendar; calendar.AdvanceTo(180);
			auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
			// The animals' first developing day is the day of the
			// initialisation pass (ALMaSS steps an animal again the same day
			// after its Initial pass), counted here as day 0.
			double progress = prepupae ? 0.8 : 0.0;
			int day = -1;
			for (bool complete = false; !complete && day < 200; ) {
				manager->Run(1);
				++day;
				const double t = manager->DailyTemperature();
				if (prepupae) {
					const double increment = Noctua::PrepupalDevelopmentIncrement(t);
					progress += increment;
					complete = increment > 0.0 && progress >= 1.0;
				} else {
					progress += Noctua::PupalDevelopmentIncrement(t);
					complete = progress >= 1.0;
				}
			}
			std::cout << "NOC-36 " << (prepupae ? "prepupa" : "pupa") << ": curve day " << day
				<< ", model day " << fixed.front() << '\n';
			Require(day == fixed.front(), "SD 0: completion on the day the development curve gives");
		}
		const auto varied = CompletionDays(landscape, 0.1, prepupae, 60);
		Require(varied.back() - varied.front() >= 2, "SD 0.1: completion spreads over several days");
		double mean = 0.0;
		for (const int d : varied) mean += d;
		mean /= static_cast<double>(varied.size());
		Require(std::abs(mean - fixed.front()) <= 0.15 * fixed.front() + 1.0,
			"SD 0.1: completion centred near the deterministic day");
		std::cout << "NOC-36 " << (prepupae ? "prepupa" : "pupa") << ": SD 0 day " << fixed.front()
			<< ", SD 0.1 days " << varied.front() << "-" << varied.back() << " (mean " << mean << ")\n";
	}
}
void PrepupalReleaseDayLengthDrawnPerIndividual(Landscape& landscape)
{
	// NO-67 (Deviation NOC-39, NOCTUA_PREPUPAL_RELEASE_SD_H): each prepupa
	// draws its own release day length once, on its first dormant day:
	// site value + N(0, SD), the offset held within 2 SD, the result at most
	// the site's longest day. At SD 0 (default) every prepupa keeps the site
	// value. Midsummer (DOY 180), warm, mortality off, 400 prepupae on one
	// host cell at progress 0.8 (none can pupate on the first day).
	int x, y; FindHost(landscape, x, y);
	const int day = 180, n = 400;
	const double today_h = landscape.SupplyDaylength(static_cast<long>(day)) / 60.0;
	struct Draws { std::vector<double> own; double longest = 0.0; int released = 0, held = 0; };
	const auto make = [&](double value, double sd) {
		Parameters parameters;
		parameters.Set(cfg_NoctuaPrepupalReleaseDayLength, value);
		parameters.Set(cfg_NoctuaPrepupalReleaseSd, sd);
		CalendarFixture calendar; calendar.AdvanceTo(day);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		std::vector<Noctua_Larva*> prepupae;
		for (int i = 0; i < n; ++i)
			prepupae.push_back(manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, 0.8}));
		manager->Run(1); // initialisation pass and first dormant day
		Require(manager->DailyTemperature() > 8.0, "midsummer test day is above 8 C");
		Require(manager->GetLiveArraySize(Index(Stage::Larva)) == static_cast<unsigned>(n)
			&& manager->PupationEvents() == 0, "no prepupa dies or pupates on the first day");
		Draws draws; draws.longest = manager->LongestDayLengthHours();
		for (auto* p : prepupae) {
			const double own = p->OwnReleaseDayLengthHours();
			draws.own.push_back(own);
			// A prepupa develops on its first day only if released, i.e. if
			// today's day length reaches its own value.
			if (manager->DayLengthHours() >= own) {
				Require(p->DevelopmentProgress() > 0.8, "a prepupa whose own value is reached develops");
				++draws.released;
			} else {
				Require(p->DevelopmentProgress() == 0.8, "a prepupa whose own value is not reached is held");
				++draws.held;
			}
		}
		CheckLists(*manager);
		return draws;
	};
	// NO-68 (user decision Q-NO-67a): 1.0 h by code default; the defaults
	// case checks that the default manager copies it into the static.
	Require(!cfg_NoctuaPrepupalReleaseSd.get_definedinconfig() && cfg_NoctuaPrepupalReleaseSd.value() == 1.0,
		"the release spread is 1.0 h by code default (NO-68)");
	// (1) SD 0: every prepupa has the site value.
	{
		const Draws d = make(14.0, 0.0);
		for (const double own : d.own) Require(own == 14.0, "SD 0: each prepupa keeps the site value");
	}
	// (2) SD 1 h around 14 h (below the DOY-180 day length, so the cap at the
	// longest day does not bind): values spread within 12-16 h, centred on
	// 14 h. The offset is clamped (draws beyond 2 SD set to +-2 SD, 2.3 % at
	// each end), so the expected SD is 0.959 h (D7 hand check, NO-67).
	{
		const Draws d = make(14.0, 1.0);
		Require(d.longest > 16.0, "the test landscape's longest day exceeds 16 h");
		double mean = 0.0, ss = 0.0;
		for (const double own : d.own) {
			Require(own >= 12.0 && own <= 16.0, "SD 1 h: each value within 2 SD of 14 h");
			mean += own;
		}
		mean /= n;
		for (const double own : d.own) ss += (own - mean) * (own - mean);
		const double sd = std::sqrt(ss / (n - 1));
		Require(std::abs(mean - 14.0) < 0.15, "SD 1 h: values centred on 14 h");
		Require(sd > 0.85 && sd < 1.07, "SD 1 h: spread of a normal clamped at 2 SD (0.959 h, +-3 SE)");
		const auto low = std::count(d.own.begin(), d.own.end(), 12.0);
		const auto high = std::count(d.own.begin(), d.own.end(), 16.0);
		Require(low > 0 && high > 0 && low + high < 40, "SD 1 h: a few draws (about 2.3 % each end) clamped at 2 SD");
		std::cout << "NOC-39 release spread SD 1 h at 14 h: mean " << mean << " h, SD " << sd
			<< " h, clamped at 12 h " << low << ", at 16 h " << high << " of " << n << '\n';
	}
	// (3) Cap and release: site value = the DOY-180 day length, just below
	// the longest day. Draws above the longest day are set to it; draws above
	// today's day length are held; the others are released today and develop.
	{
		const Draws d = make(today_h, 1.0);
		Require(d.longest > today_h && d.longest - today_h < 1.0, "DOY 180 is just after the longest day");
		int capped = 0;
		for (const double own : d.own) {
			Require(own <= d.longest && own >= today_h - 2.0, "each value within 2 SD and at most the longest day");
			if (own == d.longest) ++capped;
		}
		Require(capped > 0, "draws above the longest day are capped at it");
		Require(d.released > n / 4 && d.held > n / 4, "released and held prepupae both occur");
		std::cout << "NOC-39 cap: site " << today_h << " h, longest " << d.longest << " h, capped "
			<< capped << ", released " << d.released << ", held " << d.held << " of " << n << '\n';
	}
}

// CR-2 (CR-1 F8): run last. The calendar is stepped from the contract day
// through the year end to DOY 90; CalendarFixture restores the date, but each
// Calendar::Tick() also advances the keyed random stream
// (g_rng_advance_step_fnc), which the fixture cannot undo, so cases after this
// one would see other draws.
void PrepupalDiapauseReleasedOnTheFirstQualifyingDay(Landscape& landscape)
{
	int x, y; FindHost(landscape, x, y);
	// The main NOC-39 behaviour (CR-1 F8): a spring prepupa (DOY 90),
	// value = the day length of DOY 100. It is held, with no development on
	// any day before DOY 100, although the prepupal temperature threshold is
	// set far below the day's temperature (every day "warm"), and is released
	// on DOY 100, the first day the value is reached; from then on it
	// develops on every day with a positive increment.
	{
		const int start = 90, release = 100;
		const double release_h = landscape.SupplyDaylength(static_cast<long>(release)) / 60.0;
		Require(landscape.SupplyDaylength(static_cast<long>(release - 1)) / 60.0 < release_h,
			"the day length rises in spring (DOY 99 shorter than DOY 100)");
		Parameters parameters;
		parameters.Set(cfg_NoctuaPrepupalReleaseDayLength, release_h);
		parameters.Set(cfg_NoctuaPrepupalThreshold, -50.0); // the key's lowest value
		CalendarFixture calendar; calendar.AdvanceTo(start);
		auto manager = std::make_unique<Noctua_Population_Manager>(&landscape);
		Noctua_Larva* prepupa = manager->CreateLarva(x, y, {Noctua::LarvalStage::Prepupa, 0.8});
		bool developed = false;
		for (int d = start; d <= release + 30 && manager->PupationEvents() == 0; ++d) {
			if (d > start) calendar.AdvanceTo(d);
			const double before = prepupa->DevelopmentProgress();
			manager->Run(1); // on DOY 90 also the initialisation pass
			if (manager->PupationEvents() > 0) { // pupated: the prepupa is gone
				Require(d >= release, "a held prepupa does not pupate before the day length is reached");
				developed = true;
				break;
			}
			const double after = prepupa->DevelopmentProgress();
			if (d < release) {
				Require(manager->DayLengthHours() < release_h, "the day length is below the value before DOY 100");
				Require(after == before, "a held prepupa does not develop before the day length is reached");
			} else if (Noctua::PrepupalDevelopmentIncrement(manager->DailyTemperature()) > 0.0) {
				Require(after > before, "a released prepupa develops on a day with a positive increment");
				developed = true;
			}
		}
		Require(developed, "the prepupa developed after its release on DOY 100");
		std::cout << "NOC-39 spring release: value " << release_h << " h, held DOY " << start << "-"
			<< release - 1 << ", released DOY " << release << '\n';
		CheckLists(*manager);
	}
}

} // namespace

int RunNoctuaRuntimeContracts(Landscape& landscape)
{
	int failures = 0, cases = 0;
	const auto run = [&](const char* name, auto test) {
		++cases;
		std::cout << "RUN " << name << std::endl;
		try { test(); std::cout << "PASS " << name << std::endl; }
		catch (const std::exception& error) { ++failures; std::cerr << "FAIL " << name << ": " << error.what() << '\n'; }
	};
	run("defaults form a complete parameter set", [&] { DefaultsFormACompleteParameterSet(landscape); });
	// The contract configuration has no soil water potential
	// (SOIL_WATER_POTENTIAL_ON false), so an immature on the default
	// moisture-on path would stop the run for want of a suction. The
	// remaining cases test other mechanisms with moisture mortality off
	// (the default is on since NO-32; checked in the case above).
	cfg_NoctuaMoistureMortality.set(false);
	run("forward stages", [&] { ForwardStages(landscape); });
	run("stage-day rule: a new stage first acts the next day, surplus carried (SD-1)", [&] { StageDayRule(landscape); });
	run("sex at emergence", [&] { SexAtEmergence(landscape); });
	run("mortality before development", [&] { MortalityBeforeDevelopment(landscape); });
	run("arrested prepupa holds in cold, releases warm", [&] { ArrestedPrepupaHoldsInColdAndReleasesWarm(landscape); });
	run("prepupal diapause ends at a day length (NO-50, NOC-39)", [&] { PrepupalDiapauseEndsAtADayLength(landscape); });
	run("clutch waits for the next day", [&] { ClutchWaitsForTheNextDay(landscape); });
	run("egg batches: counts, binomial deaths and hatch (N-14)", [&] { EggBatchCountsAndHatch(landscape); });
	run("larval cohorts: deaths, census, split and host interface (N-18)", [&] { LarvalCohorts(landscape); });
	run("start-of-day density census", [&] { DensityCensus(landscape); });
	run("M2 outbreak census counts instar 3 and older, no prepupae (NO-71, Q-NO-69c)", [&] { OutbreakCensusCountsInstarThreeAndOlder(landscape); });
	run("Eq. 3 crowding acts on the surface instars only (NO-58, NOC-25)", [&] { CrowdingActsOnSurfaceInstarsOnly(landscape); });
	run("Size-asymmetric Eq. 3 crowding: on by default since NO-85, key off keeps the whole census (NO-83, NOC-45)", [&] { CrowdingSizeAsymmetric(landscape); });
	run("Eq. 3 daily form: survivors rise with density only in the within-day form (NO-72, NOC-43)", [&] { DensityFormSurvivorsRiseWithDensity(landscape); });
	run("instar 7 and the prepupa take the soil-stage background rate (NO-64, NOC-25)", [&] { SoilStagesTakeTheirOwnBackgroundRate(landscape); });
	run("soil-stage wet edge: 0.001 MPa by default (NO-85), for instar 7 and the prepupa only (NO-70, NOC-11)", [&] { SoilStageWetEdge(landscape); });
	run("wet-soil deaths up to NOCTUA_MOISTURE_WET_MAX_INSTAR, default 6 = every surface instar (NO-91, NOC-11)", [&] { WetMaxInstar(landscape); });
	run("water cells take the nearest land within 50 m (X200, N-7)", [&] { WaterCellsTakeTheNearestLandWithin50m(landscape); });
	run("development at constant temperature matches Madge, pupa Singh at 10-15 C (P6, N-9, P1-b)", [&] { DevelopmentAtConstantTemperatureMatchesMadge(); });
	run("individual development rate of the soil stages (NO-45, NOC-36)", [&] { IndividualDevelopmentRate(landscape); });
	run("cultivation kills immatures",[&] { CultivationKillsImmatures(landscape); });
	run("winter onset kills eggs", [&] { WinterOnsetKillsEggs(landscape); });
	run("founders on host habitat", [&] { FoundersOnHostHabitat(landscape); });
	run("female allocation", [&] { FemaleAllocation(landscape); });
	run("laying sites are host habitat in range", [&] { LayingSitesAreHostHabitatInRange(landscape); });
	run("nightly dispersal distances", [&] { NightlyDispersalDistances(landscape); });
	run("vegetation removal kills surface larvae", [&] { VegetationRemovalKillsSurfaceLarvae(landscape); });
	run("night feeding within the cap; energy account and starvation (M5)", [&] { NightFeedingWithinTheCap(landscape); });
	run("parasitoid coupling", [&] { ParasitoidCoupling(landscape); });
	run("photoperiod release by a fall from the longest day (Q-NO-33c)", [&] { PhotoperiodReleaseByAFallFromTheLongestDay(landscape); });
	run("pre-release females aestivate in a warm week (Q-NO-33b)", [&] { PreReleaseFemalesAestivateInAWarmWeek(landscape); });
	run("individual summer-rest thresholds (NO-97)", [&] { IndividualSummerRestThresholds(landscape); });
	run("aestivation cost stops rising above the cap (Q-NO-61a, NOC-35)", [&] { AestivationCostStopsRisingAboveTheCap(landscape); });
	run("parasitism at pupation (Q-NO-32b)", [&] { ParasitismAtPupation(landscape); });
	run("multi-day list consistency", [&] { MultiDayConsistency(landscape); });
	run("adult pesticide death (threshold model)", [&] { AdultPesticideDeath(landscape); });
	run("larval pesticide death (Osmia egg rule)", [&] { LarvalPesticideDeath(landscape); });
	run("pesticide burden breaks down and passes on (X240)", [&] { PesticideBurdenBreaksDownAndPassesOn(landscape); });
	run("larval leaf intake gives a burden (X240)", [&] { LarvalLeafIntakeGivesABurden(landscape); });
	run("egg pesticide death (X3c)", [&] { EggPesticideDeath(landscape); });
	run("egg burden passes to the larva (X3c)", [&] { EggBurdenPassesToTheLarva(landscape); });
	run("pupal pesticide death on a carried burden (X3c)", [&] { PupalPesticideDeathOnACarriedBurden(landscape); });
	run("individual release day length, drawn and capped (NO-67, NOC-39)", [&] { PrepupalReleaseDayLengthDrawnPerIndividual(landscape); });
	run("prepupal diapause: held, then released on the first day the day length is reached (NOC-39, CR-2)", [&] { PrepupalDiapauseReleasedOnTheFirstQualifyingDay(landscape); });
	if (!failures) std::cout << "NOCTUA_RUNTIME_CONTRACTS_PASSED (" << cases << " cases)\n";
	return failures ? 1 : 0;
}

/*
*******************************************************************************************************
Copyright (c) 2011, Christopher John Topping, Aarhus University
All rights reserved.

Redistribution and use in source and binary forms, with or without modification, are permitted provided
that the following conditions are met:

Redistributions of source code must retain the above copyright notice, this list of conditions and the
following disclaimer.
Redistributions in binary form must reproduce the above copyright notice, this list of conditions and
the following disclaimer in the documentation and/or other materials provided with the distribution.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND ANY EXPRESS OR
IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND
FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS
BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
********************************************************************************************************
*/
//

#include "lock_profile.h"
#include "phase_timing.h"
#include "CrashHandler.h"
#include "RunSetup.h"

#include "../Landscape/pesticide.h"

using namespace std;

#include "assert.h"
#include <cstdlib>
#include <cstring>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <iostream>
#include <fstream>
#include <time.h>
#include <cmath>
#include <vector>
#include <list>
#include <string>
#include <sstream>
#include <numeric>
#pragma warning(push)
#pragma warning(disable : 4100)
#pragma warning(disable : 4127)
#pragma warning(disable : 4244)
#pragma warning(disable : 4267)
#pragma warning(pop)
#include "../BatchALMaSS/ALMaSS_Setup.h"
#include "../ALMaSSDefines.h"
#include "../Landscape/ls.h"
#include "../BatchALMaSS/MovementMap.h"
#include "../BatchALMaSS/BinaryMapBase.h"
#include "../BatchALMaSS/PopulationManager.h"
#include "../Beetles/Beetle_BaseClasses.h"
#include "../Beetles/PoecilusCupreus_All.h"
#include "../Beetles/Ladybird_All.h"
#include "../Beetles/Bembidion_All.h"
#include "../Vole/GeneticMaterial.h"
#include "../Skylark/skylarks_all.h"
#include "../Partridge/Partridge_All.h"
#include "../Partridge/Partridge_Population_Manager.h"
#include "../Vole/vole_all.h"
#include "../Vole/VolePopulationManager.h"
#include "../Vole/Predators.h"
#include "../Hare/Hare_All.h"
#include "../Spiders/Spider_BaseClasses.h"
#include "../Spiders/Erigone.h"
#include "../Spiders/Erigone_Population_Manager.h"
#include "../Spiders/Oedothorax.h"
#include "../Spiders/Oedothorax_Population_Manager.h"
#include "../GooseManagement/GooseMemoryMap.h"
#include "../GooseManagement/Goose_Base.h"
#include "../BatchALMaSS/CurveClasses.h"
#include "../People/Hunters/Hunters_all.h"
#include "../GooseManagement/Goose_Population_Manager.h"
#include "../RoeDeer/Roe_all.h"
#include "../RoeDeer/Roe_pop_manager.h"
#include "../Rabbit/Rabbit.h"
#include "../Rabbit/Rabbit_Population_Manager.h"
#include "../Newt/Newt.h"
#include "../Newt/Newt_Population_Manager.h"
#include "../Eristalis/Eristalis_Population_Manager.h"
#include "../Noctua/Noctua_Population_Manager.h"
#include "../Bombus/Bombus_Population_Manager.h"
#include "../PopulationCouplings/PierisParasitoidComposition.h"
#include "../PopulationCouplings/NoctuaParasitoidComposition.h"
#include "ALMaSS_Random.h"
#ifdef ALMASS_RUNTIME_CONTRACT_TESTS
#include "../Eristalis/tests/eristalis_runtime_contract_tests.h"
#include "../Scripta/tests/scripta_runtime_contract_tests.h"
#include "../Scripta/tests/scripta_laying_diagnostic.h"
#include "../Scripta/Scripta_Population_Manager.h"
#include "../PopulationCouplings/ScriptaArtificialPrey.h"
#include "../PopulationCouplings/ScriptaApplicationComposition.h"
#include "../Noctua/tests/noctua_runtime_contract_tests.h"
#include "../Noctua/tests/noctua_timing_run.h"
#include "../Noctua/tests/noctua_moisture_diagnostic.h"
#include "../PopulationCouplings/pieris_parasitoid_contracts.h"
#endif
#include "../Osmia/Osmia.h"
#include "../Osmia/Osmia_Population_Manager.h"
#include "../HoneyBee/HoneyBee.h"
#include "../HoneyBee/HoneyBee_Colony.h"
extern CfgInt cfg_HoneyBeeResetIntervalDays;
#include "../SubPopulation/SubPopulation.h"
#include "../SubPopulation/SubPopulation_Population_Manager.h"
#include "../Aphid/Aphid.h"
#include "../Aphid/Aphid_Population_Manager.h"
#include "../Collembola/Collembola.h"
#include "../Collembola/Collembola_Population_Manager.h"
#include "../People/Hunters/Disturbers_All.h"
#include <filesystem>
#ifdef _OPENMP
#include <omp.h>
#endif

extern int g_thread_count;
//#include <cfenv>

#define _CRT_SECURE_NO_DEPRECATE

const double g_randmaxp = RAND_MAX + 1.0;

static CfgInt cfg_DayInMonth("PRB_DAYINMONTH", CFG_CUSTOM, 1);
static CfgInt cfg_DisturbersNo("DISTURBERS_NO", CFG_CUSTOM, 1, 0, 1000);
static CfgBool cfg_UseEasyPop("VOLE_USEEASYPOP", CFG_CUSTOM, false);
static CfgBool cfg_VoleCatastrophe_on("VOLE_CATASTROPHE_ON", CFG_CUSTOM, false);
static CfgInt cfg_VoleCatastrophe_interval("VOLE_CATASTROPHE_I", CFG_CUSTOM, 365 * 5);
static CfgInt cfg_VoleCatastrophe_mortality("VOLE_CATASTROPHE_M", CFG_CUSTOM, 90);
CfgStr cfg_AORProbeName("AOR_PROBE_NAME", CFG_CUSTOM, "AOR_Probe.txt");
CfgStr cfg_ProbeName("PROBE_NAME", CFG_CUSTOM, "Probe.res");
CfgBool cfg_OldProbeNames("OLDSTYLEPROBENAMES", CFG_CUSTOM, true); // if true will write Prob.res and AOR_Probe as before, if false-- adds the species name
CfgInt cfg_SimulationNoProbes("SIMULATION_NO_PROBES", CFG_CUSTOM, 0);
CfgArray_Str cfg_SimulationProbeFiles("SIMULATION_PROBE_FILES", CFG_CUSTOM, 0, {});
CfgStr cfg_SimulationResultsDir("SIMULATION_RESULTS_DIR", CFG_CUSTOM, "");
CfgInt cfg_SimulationYearsToRun("SIMULATION_YEARS_TO_RUN", CFG_CUSTOM, 10);
CfgInt cfg_SimulationSpecies("SIMULATION_SPECIES", CFG_CUSTOM, 0);
// Explicit integration founders, placed by the manager at random host-habitat
// cells on the start day (X255; until X254 at one cell, PIERIS_INTEGRATION_START_X/Y).
// No Pieris animals are inferred from the pressure-test profile or created by
// the composition root.
/// Pieris founders: adult females placed on the start day (count; > 0 required
/// for a Pieris run). Run option.
static CfgInt cfg_PierisStartNumber("PIERIS_INTEGRATION_START_NUMBER", CFG_CUSTOM, 0, 0, 1000000);
/// Run day (0 = first day of the run, not the day of the year) on which the
/// founders are placed. Run option.
static CfgInt cfg_PierisStartDay("PIERIS_INTEGRATION_START_DAY", CFG_CUSTOM, 90, 0, 364);
/// Body mass of each founder (mg; > 0 required, -1 = unset). Run option.
static CfgFloat cfg_PierisStartMass("PIERIS_INTEGRATION_START_MASS_MG", CFG_CUSTOM, -1.0);
/// Lifetime egg allocation of each founder (eggs; > 0 required, -1 = unset).
/// Run option.
static CfgInt cfg_PierisStartEggs("PIERIS_INTEGRATION_START_EGGS", CFG_CUSTOM, -1);
/// Opening energy of each founder's short-term pool (J; > 0 required, -1 =
/// unset; capped at its capacity, as Pieris_Adult). Run option.
static CfgFloat cfg_PierisStartEnergy("PIERIS_INTEGRATION_START_ENERGY_J", CFG_CUSTOM, -1.0);
// Diagnostic only: stop creating Pieris eggs while this many host animals are
// alive (0 = off). Keeps host-only runs tractable without parasitoids; not a
// biological mechanism and not an abundance estimate (X146).
/// Diagnostic live cap (host animals alive; 0 = off): see the comment above.
static CfgInt cfg_PierisDiagnosticLiveCap("PIERIS_DIAGNOSTIC_LIVE_CAP", CFG_CUSTOM, 0, 0, 100000000);
// Natural enemies of Pieris (X148). The composition is chosen here, at the
// application entry point (charter rule 9); the parasitoid parameters are the
// PARASITOID_PRIMARY_* and PARASITOID_HYPER_* keys (Parasitoids/Parasitoid.cpp).
/// Compose Pieris with its primary parasitoid.
static CfgBool cfg_PierisWithParasitoids("PIERIS_WITH_PARASITOIDS", CFG_CUSTOM, false);
/// Machine-safety stop (0 = off): end the run when more than this many Pieris are alive.
/// Diagnostic only; protects memory in uncapped runs (X152).
static CfgInt cfg_PierisSafetyStopLive("PIERIS_SAFETY_STOP_LIVE", CFG_CUSTOM, 0, 0, 2000000000);
/// Machine-safety stop (0 = off): end an Eristalis run when this many Eristalis
/// (all stages) are alive. Diagnostic only; protects memory and time in
/// uncalibrated runs (X162).
static CfgInt cfg_EristalisSafetyStopLive("ERISTALIS_SAFETY_STOP_LIVE", CFG_CUSTOM, 0, 0, 2000000000);
/// Compose Noctua with its parasitoid (formal model p. 16; X171). The
/// parasitoid library sees Noctua through an adapter in PopulationCouplings/;
/// the parasitoid's parameters and founding belong to the composition (N6).
static CfgBool cfg_NoctuaWithParasitoids("NOCTUA_WITH_PARASITOIDS", CFG_CUSTOM, false);
// The Scripta prey source, artificial prey and parasitoid keys and the
// composition live in PopulationCouplings/ScriptaApplicationComposition.cpp
// and ScriptaArtificialPrey.cpp (D11, charter refactor S5).
/// With live aphids (SCRIPTA_PREY_SOURCE = 1): let farmers respond to aphid
/// damage (Crop::AphidDamage, threshold COMMONAPHIDDAMAGETHRESHOLD) using the
/// composed aphid densities. Default off: pesticide use for the four species
/// is set by defined scenarios (user decision X177).
static CfgBool cfg_ScriptaAphidDamageSpraying("SCRIPTA_APHID_DAMAGE_SPRAYING", CFG_CUSTOM, false);
/// Diagnostic safety stop for Scripta runs (memory protection, not biology; X172). 0: off.
static CfgInt cfg_ScriptaSafetyStopLive("SCRIPTA_SAFETY_STOP_LIVE", CFG_CUSTOM, 0, 0, 2000000000);
/// Diagnostic safety stop for Noctua runs: end the run once more animals are
/// alive (memory protection, not biology; X168). 0: off.
static CfgInt cfg_NoctuaSafetyStopLive("NOCTUA_SAFETY_STOP_LIVE", CFG_CUSTOM, 0, 0, 2000000000);
/// Also compose a hyperparasitoid attacking the primary (needs PIERIS_WITH_PARASITOIDS).
static CfgBool cfg_PierisWithHyperparasitoids("PIERIS_WITH_HYPERPARASITOIDS", CFG_CUSTOM, false);
// The parasitoid founder keys (PARASITOID_FOUNDER_*) and the founding live in
// PopulationCouplings/PierisParasitoidComposition.cpp (D11, charter refactor P6).
CfgInt cfg_SimulationNoPredProbes("SIMULATION_NO_PRED_PROBES", CFG_CUSTOM, 0);
CfgArray_Str cfg_SimulationPredProbeFiles("SIMULATION_PRED_PROBE_FILES", CFG_CUSTOM, 0, {});
CfgStr cfg_SimulationPredResultsDir("SIMULATION_PRED_RESULTS_DIR", CFG_CUSTOM, "");
extern CfgBool cfg_dumpvegjan;
extern CfgStr cfg_dumpvegjanfile;
extern CfgBool cfg_dumpvegjune;
extern CfgStr cfg_dumpvegjunefile;
static CfgInt cfg_tracelevel("G_TRACELEVEL", CFG_CUSTOM, 4);
extern CfgBool cfg_AorOutput_used;

extern PopulationManagerList g_PopulationManagerList;
extern CfgInt cfg_LadybirdAphidPreySpecies;
extern CfgStr cfg_AphidSpeciesName;
extern CfgInt cfg_LadybirdAphidPreyIndex;
/** \brief ApisRAM: number of colonies at the focal hive position, the focal colony included (an apiary; EFSA-DK sites
 * kept 6-10 colonies). 1 = one colony, as before. */
CfgInt cfg_HoneyBeeApiarySize("HONEY_BEE_APIARY_SIZE", CFG_CUSTOM, 1, 1, 200);
/** \brief ApisRAM: further colonies elsewhere, "x y;x y;..." in landscape coordinates (one colony each). */
CfgStr cfg_HoneyBeeExtraHives("HONEY_BEE_EXTRA_HIVES", CFG_CUSTOM, "");

//---------------------------------------------------------------------------

void RunTheSim();
void CloseDownSim();
void SetOutputFiles();
void GetProbeInput_ini(std::shared_ptr<Population_Manager_Base>, std::string filename);
bool CreatePopulationManager();
Landscape* CreateLandscape();
//void SpeciesSpecificReporting();
//void SpeciesSpecificActions();
//bool BeginningOfMonth();
//void DumpVegAreaData( int a_day );
//void PredProbeReportDay0( int a_time );
//void ProbeReport( int a_time );
//void ImpactProbeReport( int a_time );

//-----------------------------------------------------------------------------

// Globals
Landscape* g_ALandscape;
std::shared_ptr<Population_Manager_Base> g_AManager;
std::unique_ptr<PopulationCouplings::PierisHostComposition> g_PierisHostComposition;
std::unique_ptr<PopulationCouplings::PierisParasitoidComposition> g_PierisParasitoidComposition;
/// Scripta's artificial prey source (X172), when SCRIPTA_PREY_SOURCE is 0.
/// Live Aphid populations and Scripta (X176), when SCRIPTA_PREY_SOURCE is 1.
std::unique_ptr<PopulationCouplings::ScriptaApplicationComposition> g_ScriptaComposition;
/// Noctua with its parasitoid (X171), when NOCTUA_WITH_PARASITOIDS is set.
std::unique_ptr<PopulationCouplings::NoctuaParasitoidComposition> g_NoctuaParasitoidComposition;
/// The live Pieris manager, whichever composition owns it (nullptr if none).
Pieris_Population_Manager *PierisHosts()
{
	if (g_PierisHostComposition) return &g_PierisHostComposition->Hosts();
	if (g_PierisParasitoidComposition) return &g_PierisParasitoidComposition->Hosts();
	return nullptr;
}
std::shared_ptr<Hunter_Population_Manager> g_Hunter_Population_Manager;
std::shared_ptr<Disturber_Population_Manager> g_Disturber_Population_Manager;
std::shared_ptr<TPredator_Population_Manager> g_PredatorManager;
int g_torun;
char* g_files[100];
char* g_Predfiles[100];
char g_ResultsDir[255];
char g_PredResultsDir[255];
int g_time = 0;
int g_Year;
int g_Steps;
int g_NoProbes;
unsigned g_NoOfPredProbes;
PopulationManagerList g_PopulationManagerList;
ALMaSS_MathFuncs g_AlmassMathFuncs;

extern TTypesOfPopulation g_Species;

//-----------------------------------------------------------------------------------------


//------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------

// int boost_random010000(int /* a_range */) {
//unsigned result=*g_chance010000++;
//return result;
// }
//------------------------------------------------------------------------------

void delay(int secs)
{
	time_t start_time, cur_time;
	time(&start_time);
	do {
		time(&cur_time);
	} while ((cur_time - start_time) < secs);
}
//------------------------------------------------------------------------------

/*
#if (defined __UNIX) | ( defined __BORLANDC__)
void FloatToDouble(double &d, float f) {
	d = f;
}
#else
void FloatToDouble(double &d, float f) {
    char * num = 0;
    num = new char[_CVTBUFSIZE];
    errno_t err = _gcvt_s(num, _CVTBUFSIZE,f,8);
    if (err!=0) {
      assert(0);
    }
    d = atof(num);
	delete [] num;
}
#endif
*/
//------------------------------------------------------------------------------

int main(int argc, char* argv[])
{
#ifdef ALMASS_RUNTIME_CONTRACT_TESTS
	const bool eristalis_contract_tests = argc == 4
		&& std::strcmp(argv[3], "--eristalis-contract-tests") == 0;
	const bool noctua_contract_tests = argc == 4
		&& std::strcmp(argv[3], "--noctua-contract-tests") == 0;
	const bool scripta_contract_tests = argc == 4
		&& std::strcmp(argv[3], "--scripta-contract-tests") == 0;
	const bool pieris_contract_tests = argc == 4
		&& std::strcmp(argv[3], "--pieris-contract-tests") == 0;
	const bool noctua_moisture_diagnostic = argc == 4
		&& std::strcmp(argv[3], "--noctua-moisture-diagnostic") == 0;
	const bool noctua_timing_diagnostic = argc == 4
		&& std::strcmp(argv[3], "--noctua-timing-diagnostic") == 0;
	// Scripta laying and larval-instar diagnostic (SC-8; Scripta/tests).
	const bool scripta_laying_diagnostic = argc == 4
		&& std::strcmp(argv[3], "--scripta-laying-diagnostic") == 0;
	if (eristalis_contract_tests || noctua_contract_tests || scripta_contract_tests || pieris_contract_tests || noctua_moisture_diagnostic || noctua_timing_diagnostic || scripta_laying_diagnostic) {
		// The test runner selects an isolated working directory and input config.
		// Test animals and expectations are deliberately single-worker contracts.
		--argc;
		g_thread_count = 1;
		omp_set_dynamic(0);
		omp_set_num_threads(1);
	}
#endif
	RunSetup::InitThreads();
	Eigen::setNbThreads(RunSetup::LandscapeThreads());
	//feenableexcept(FE_INVALID);
#ifdef _DEBUG
#if 0
	// Get the current state of the flag
	// and store it in a temporary variable
	int tmpFlag = _CrtSetDbgFlag( _CRTDBG_REPORT_FLAG );

	// Turn On (OR) - Keep freed memory blocks in the
	// heap's linked list and mark them as freed
	tmpFlag |= _CRTDBG_DELAY_FREE_MEM_DF;

	// Turn Off (AND) - prevent _CrtCheckMemory from
	// being called at every allocation request
	tmpFlag &= ~_CRTDBG_CHECK_ALWAYS_DF;
	// Set the new state for the flag
	_CrtSetDbgFlag( tmpFlag );
#endif
#endif

	CrashHandler_Install(argc, argv);

	// almass_cmd [configuration file [error file]]; without them TIALMaSSConfig.cfg and ErrorFile.txt in the current folder
	std::string ConfigurationFile = argc > 1 ? argv[1] : RunSetup::kDefaultConfigFile;
	std::string ErrorFileName = argc > 2 ? argv[2] : RunSetup::kDefaultErrorFile;
	if (!RunSetup::FileExists(ConfigurationFile)) {
		// From a terminal the user can choose the run folder and configuration file; a batch job stops here.
		if (!RunSetup::ChooseConfigInTerminal(ConfigurationFile)) {
			cerr << "ALMaSS: configuration file not found: " << ConfigurationFile << " (in " << RunSetup::CurrentFolder() << ")\n"
				 << "Usage: almass_cmd [configuration file [error file]]\n"
				 << "Without arguments ALMaSS uses " << RunSetup::kDefaultConfigFile << " and " << RunSetup::kDefaultErrorFile
				 << " in the current folder.\n";
			return 1;
		}
	}
	cout << "Running with config file: " << ConfigurationFile << "\n";
	cout << "Error file: " << ErrorFileName << "\n";
	cout << "Run folder: " << RunSetup::CurrentFolder() << "\n";

	// Must come first. Used by the configurator below.
	g_msg = CreateErrorMsg();
	g_msg->SetFilename(ErrorFileName);
	g_msg->SetWarnLevel(WARN_MSG);
	g_cfg->ReadSymbols(ConfigurationFile.c_str());
	// Configurator instantiation is automatic.
	g_cfg = CreateConfigurator();

	//g_cfg->DumpAllSymbolsAndExit( "allsymbols.cfg" );
	// Load batch settings from cfg
	g_NoProbes = cfg_SimulationNoProbes.value();
	{
		auto probefiles = cfg_SimulationProbeFiles.value();
		for (int i = 0; i < g_NoProbes; i++) {
			g_files[i] = new char[255];
			strncpy(g_files[i], probefiles[i].c_str(), 254);
			g_files[i][254] = '\0';
		}
	}
	{
		std::string rdir = cfg_SimulationResultsDir.value();
		if (rdir.empty()) rdir = std::filesystem::current_path().string();
		// g_ResultsDir is concatenated directly with the AOR/Probe file name
		// (no separator inserted downstream), so make sure it ends with one.
		// Accept either separator so existing cfg values keep working, and use
		// the platform's preferred separator when appending (Windows-safe).
		if (!rdir.empty() && rdir.back() != '/' && rdir.back() != '\\') {
			rdir += static_cast<char>(std::filesystem::path::preferred_separator);
		}
		strncpy(g_ResultsDir, rdir.c_str(), 254);
		g_ResultsDir[254] = '\0';
	}
	g_torun = cfg_SimulationYearsToRun.value() * 365;
	g_Species = TTypesOfPopulation(cfg_SimulationSpecies.value());
	RunSetup::SetupThreadsForSpecies(g_Species);
	if (g_Species == TOP_Vole) {
		g_NoOfPredProbes = cfg_SimulationNoPredProbes.value();
		auto predfiles = cfg_SimulationPredProbeFiles.value();
		for (int i = 0; i < (int)g_NoOfPredProbes; i++) {
			g_Predfiles[i] = new char[255];
			strncpy(g_Predfiles[i], predfiles[i].c_str(), 254);
			g_Predfiles[i][254] = '\0';
		}
		{
			std::string pdir = cfg_SimulationPredResultsDir.value();
			if (pdir.empty()) pdir = std::filesystem::current_path().string();
			strncpy(g_PredResultsDir, pdir.c_str(), 254);
			g_PredResultsDir[254] = '\0';
		}
	}
	switch (g_Species) {
		case TOP_NoSpecies:    cout << "Running Landscape only, animal species not selected" << endl; break;
		case TOP_Skylark:      cout << "Running Skylarks" << endl; break;
		case TOP_Vole:         cout << "Running Voles" << endl; break;
		case TOP_Erigone:      cout << "Running Erigone" << endl; break;
		case TOP_Bembidion:    cout << "Running Bembidon" << endl; break;
		case TOP_PoecilusCupreus: cout << "Running Poecilus" << endl; break;
		case TOP_Hare:         cout << "Running Hares" << endl; break;
		case TOP_Partridge:    cout << "Running Partridges" << endl; break;
		case TOP_Goose:        cout << "Running Goose Management" << endl; break;
		case TOP_RoeDeer:      cout << "Running Roe Deer" << endl; break;
		case TOP_Rabbit:       cout << "Running Rabbits" << endl; break;
		case TOP_Newt:         cout << "Running Newts" << endl; break;
		case TOP_Osmia:        cout << "Running Osmia" << endl; break;
		case TOP_ApisRAM:      cout << "Running Honey Bee" << endl; break;
		case TOP_Oedothorax:   cout << "Running Oedothorax" << endl; break;
		case TOP_Bombus:       cout << "Running Bombus terrestris" << endl; break;
		case TOP_Aphid:        cout << "Running Aphid" << endl; break;
		case TOP_Ladybird:     cout << "Running Ladybird" << endl; break;
		case TOP_Collembola:    cout << "Running Collembola" << endl; break;
		case TOP_Eristalis:     cout << "Running Eristalis" << endl; break;
		case TOP_Noctua:        cout << "Running Noctua" << endl; break;
		case TOP_Scripta:       cout << "Running Scripta" << endl; break;
		case TOP_Pieris:        cout << "Running Pieris host-only integration profile" << endl; break;
		default:               cout << "Running unknown species " << g_Species << endl; break;
	}

	g_init_random_seed_fnc();

	g_date = CreateCalendar();
	cout << "Created Calendar Object" << endl;

	g_weather = CreateWeather();
	cout << "Created Weather Object " << endl;

	g_letype = CreateLETypeClass();
	cout << "Created LE_TypeClass Object" << endl;

	g_crops = CreatePlantGrowthData();
	cout << "Created PlantGrowthData Object " << endl;

	g_nectarpollen = CreateFlowerResourceData();
	cout << "Created FlowerResourceData Object" << endl;
	cout << "Creating Landscape Object ..." << endl;

	g_ALandscape = new Landscape();
	cout << "Landscape Object Done" << endl;

	/* Now latitude and longitude given, or using DK as default. Calculate daylength */
	g_date->CreateDaylength(g_ALandscape->SupplyLatitude(), g_ALandscape->SupplyLongitude(), g_ALandscape->SupplyTimezone());

    if (l_pest_enable_pesticide_engine.value()) {
	    g_ALandscape->InitPesticideEngine();
    }

	g_ALandscape->SetThePopManagerList(&g_PopulationManagerList);
#ifdef ALMASS_RUNTIME_CONTRACT_TESTS
	if (eristalis_contract_tests || noctua_contract_tests || scripta_contract_tests || pieris_contract_tests || noctua_moisture_diagnostic || noctua_timing_diagnostic || scripta_laying_diagnostic) {
		if (g_Species != TOP_Eristalis) {
			cerr << "Insect contract fixture requires SIMULATION_SPECIES=18\n";
			return 1;
		}
		g_ALandscape->RunHiddenYear();
		// Noctua borrows the landscape fixture, not Eristalis animal biology.
		const int result = scripta_laying_diagnostic ? RunScriptaLayingDiagnostic(*g_ALandscape)
			: scripta_contract_tests ? RunScriptaRuntimeContracts(*g_ALandscape)
			: pieris_contract_tests ? RunPierisParasitoidContracts(*g_ALandscape)
			: noctua_timing_diagnostic ? RunNoctuaTimingDiagnostic(*g_ALandscape)
			: noctua_moisture_diagnostic ? RunNoctuaMoistureDiagnostic(*g_ALandscape) : noctua_contract_tests
			? RunNoctuaRuntimeContracts(*g_ALandscape)
			: RunEristalisRuntimeContracts(*g_ALandscape);
		return result;
	}
#endif
	RunSetup::UseSpeciesThreads();
	if (!CreatePopulationManager())
		return false;
	else if (g_Species != -1) {
		cout << "Population Manager Created" << endl; // Now got to get the probe files read in
	}
	/* Landscape module is still operating with raw pointers (therefore we give the reference to g_PopulationManagerList):
     * this will be changed in the next stage of operation
     * However the pointers inside the g_PopulationManagerList are smart, this is not a problem, since all reference operations on the
     * smart pointers are the same as on the raw ones
     * */

	RunSetup::UseLandscapeThreads();
	g_ALandscape->RunHiddenYear();
	SetOutputFiles();
	// Ready to go
	RunTheSim();
	if (PierisHosts()) {
		const auto diagnostics = PierisHosts()->ReadDiagnostics();
		cout << "PIERIS_INTEGRATION_SUMMARY days="
			<< PierisHosts()->CompletedDays();
		for (unsigned stage = 0; stage < unsigned(Pieris::Stage::Count); ++stage)
			cout << " stage" << stage << "_entries=" << diagnostics.entries[stage]
				<< " stage" << stage << "_exits=" << diagnostics.exits[stage];
		cout << endl;
	}
	CloseDownSim();

	return 0;
}
//------------------------------------------------------------------------------

bool CreatePopulationManager()
{
	// SET UP THE ANIMAL POPULATION
	// THE LANDSCAPE MUST BE SETUP BEFORE THE CALL HERE

	if (g_Species == TOP_NoSpecies) {
		g_AManager = std::make_shared<None_Population_Manager>(g_ALandscape);
		// Do not set in g_PopulationManagerList
	} else if (g_Species == TOP_Skylark) {
		g_AManager = std::make_shared<Skylark_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Skylark);
		std::static_pointer_cast<Skylark_Population_Manager>(g_AManager)->OpenTheBreedingPairsProbe();
		std::static_pointer_cast<Skylark_Population_Manager>(g_AManager)->OpenTheBreedingSuccessProbe();
		std::static_pointer_cast<Skylark_Population_Manager>(g_AManager)->OpenTheFledgelingProbe();
	} else if (g_Species == TOP_Vole) {
		g_AManager = std::make_shared<Vole_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Vole);
		g_PredatorManager = std::make_shared<TPredator_Population_Manager>(g_ALandscape, static_cast<Vole_Population_Manager*>(g_AManager.get()));
		g_PredatorManager->SetNoProbesAndSpeciesSpecificFunctions(g_NoOfPredProbes);
		g_PopulationManagerList.SetPopulation(g_PredatorManager, TOP_Predators);
	} else if (g_Species == TOP_Erigone) {
		g_AManager = std::make_shared<Erigone_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Erigone);

	} else if (g_Species == TOP_Oedothorax) {
		g_AManager = std::make_shared<Oedothorax_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Oedothorax);
	} else if (g_Species == TOP_Bembidion) {
		g_AManager = std::make_shared<Bembidion_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Bembidion);

	} else if (g_Species == TOP_PoecilusCupreus) {
		//std::shared_ptr<AphidsD_Population_Manager> apMan ( new AphidsD_Population_Manager(g_ALandscape));
		//g_PopulationManagerList.SetPopulation(apMan, TOP_AphidsD);
		g_AManager = std::make_shared<PoecilusCupreus_Population_Manager>(g_ALandscape);
		//std::shared_ptr<PoecilusCupreus_Population_Manager> lbMan(new PoecilusCupreus_Population_Manager(g_ALandscape)) ;
		//lbMan->Init();
		//g_AManager = lbMan;
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_PoecilusCupreus);

	} else if (g_Species == TOP_Hare) { // Hare
		g_AManager = std::make_shared<THare_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Hare);

	} else if (g_Species == TOP_Partridge) {
		g_AManager = std::make_shared<Partridge_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Partridge);
	} else if (g_Species == TOP_Goose) {
		g_AManager = std::make_shared<Goose_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Goose);
		g_Hunter_Population_Manager = std::make_shared<Hunter_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_Hunter_Population_Manager, TOP_Hunters);
		CfgInt cfg_DisturbersSetNo("DISTURBERS_SETS_NO", CFG_CUSTOM, 1);
		if (cfg_DisturbersSetNo.value() > 0) {
			cout << "Disturbers are ON. Initiating." << endl;
			g_Disturber_Population_Manager = std::make_shared<Disturber_Population_Manager>(cfg_DisturbersNo.value(), g_ALandscape, TOP_Goose);
			g_PopulationManagerList.SetPopulation(g_Disturber_Population_Manager, TOP_Disturbers);
			g_Disturber_Population_Manager->Init();
		}
	} else if (g_Species == TOP_RoeDeer) {
		g_AManager = std::make_shared<RoeDeer_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_RoeDeer);
	} else if (g_Species == TOP_Rabbit) {
		g_AManager = std::make_shared<Rabbit_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Rabbit);
	} else if (g_Species == TOP_Newt) {
		g_AManager = std::make_shared<Newt_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Newt);
	} else if (g_Species == TOP_Eristalis) {
		g_AManager = std::make_shared<Eristalis_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Eristalis);
	} else if (g_Species == TOP_Scripta) {
		// Scripta with its prey (artificial or live aphids) and its optional
		// parasitoid, composed outside the species and registered in daily
		// order: Aphids, Scripta, parasitoids (X176, S5).
		try {
			g_ScriptaComposition = std::make_unique<PopulationCouplings::ScriptaApplicationComposition>(
				g_ALandscape, g_PopulationManagerList,
				PopulationCouplings::ConfiguredScriptaSettings(g_ALandscape));
		} catch (const std::exception &error) {
			// Report a missing or invalid parameter before stopping (X172).
			cerr << "Scripta set-up failed: " << error.what() << endl;
			cout << "Scripta set-up failed: " << error.what() << endl;
			throw;
		}
		g_AManager = g_ScriptaComposition->ScriptaShared();
	} else if (g_Species == TOP_Noctua) {
		if (cfg_NoctuaWithParasitoids.value()) {
			// Noctua and its parasitoid, composed outside both modules (X171).
			g_NoctuaParasitoidComposition = std::make_unique<PopulationCouplings::NoctuaParasitoidComposition>(
				g_ALandscape, g_PopulationManagerList);
			g_AManager = g_NoctuaParasitoidComposition->HostsShared();
		} else {
			g_AManager = std::make_shared<Noctua_Population_Manager>(g_ALandscape);
			g_PopulationManagerList.SetPopulation(g_AManager, TOP_Noctua);
		}
	} else if (g_Species == TOP_Pieris) {
		if (cfg_PierisStartNumber.value() <= 0 ||
			cfg_PierisStartMass.value() <= 0 || cfg_PierisStartEggs.value() <= 0 ||
			cfg_PierisStartEnergy.value() <= 0) {
			throw std::invalid_argument("Pieris integration founders require explicit positive count, mass, eggs and energy");
		}
		// The Pieris parameters are read from the PIERIS_* configuration keys
		// when the manager is built (Pieris_Base and Pieris_Adult
		// SetParameterValues(); charter rule 7, P3, X210).
		if (cfg_PierisWithParasitoids.value()) {
			PopulationCouplings::PierisParasitoidComposition::CheckFounderSettings(
				*g_ALandscape, cfg_PierisWithHyperparasitoids.value());
			PopulationCouplings::PierisParasitoidSettings composed{
				Parasitoids::ConfiguredPrimaryParameters(), std::nullopt};
			if (cfg_PierisWithHyperparasitoids.value())
				composed.hyper = Parasitoids::ConfiguredHyperParameters();
			g_PierisParasitoidComposition = std::make_unique<PopulationCouplings::PierisParasitoidComposition>(
				g_ALandscape, g_PopulationManagerList, std::move(composed));
		} else if (cfg_PierisWithHyperparasitoids.value()) {
			throw std::invalid_argument("PIERIS_WITH_HYPERPARASITOIDS requires PIERIS_WITH_PARASITOIDS");
		} else {
			g_PierisHostComposition = std::make_unique<PopulationCouplings::PierisHostComposition>(
				g_ALandscape, g_PopulationManagerList);
		}
		g_AManager = g_PopulationManagerList.GetPopulation_smart(TOP_Pieris);
		if (cfg_PierisDiagnosticLiveCap.value() > 0)
			PierisHosts()->SetDiagnosticLiveCap(std::size_t(cfg_PierisDiagnosticLiveCap.value()));
		const auto &host = Pieris_Base::HostSettings();
		cout << "Pieris standard parameter set (formal-model mortality, X146): background "
			<< host.eggDailyMortality << "/" << host.larvalDailyMortality << "/"
			<< host.pupalDailyMortality << " per day; winter onset day "
			<< host.winterOnsetDay << ", kill below " << host.winterKillMinimumTemperatureC
			<< " C; diapause DL50 " << host.diapauseInduction.dayLength50RefH
			<< " h at " << host.diapauseInduction.referenceLatitudeDeg
			<< " N (graded, PI-22); parasitoids " << (cfg_PierisWithParasitoids.value()
				? (cfg_PierisWithHyperparasitoids.value() ? "primary+hyper" : "primary") : "none")
			<< "; founders on day " << cfg_PierisStartDay.value()
			<< "; diagnostic live cap " << cfg_PierisDiagnosticLiveCap.value() << endl;
	} else if (g_Species == TOP_Osmia) {
		g_AManager = std::make_shared<Osmia_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Osmia);
	} else if (g_Species == TOP_Bombus) {
		// Bombus terrestris (cjt_bombus, package B1); runs 24 hourly passes per day.
		g_AManager = std::make_shared<Bombus_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Bombus);
	} else if (g_Species == TOP_ApisRAM) {
		g_AManager = std::make_shared<HoneyBee_Colony>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_ApisRAM);
		// Several colonies (2026-10-22): one HoneyBee_Colony manager each, sharing the landscape's nectar and pollen.
		// Colony 0 above is the focal one (g_AManager, unchanged outputs); the others free their guard map, since the
		// landscape only uses g_AManager's.
		std::vector<std::pair<int, int>> extra;
		for (int k = 1; k < cfg_HoneyBeeApiarySize.value(); k++) extra.push_back({ -1, -1 });
		{
			std::string s = cfg_HoneyBeeExtraHives.value();
			for (char& c : s) if (c == ';' || c == ',') c = ' ';
			std::istringstream in(s);
			int x, y;
			while (in >> x >> y) {
				if (x < 0 || y < 0 || x >= g_ALandscape->SupplySimAreaWidth() || y >= g_ALandscape->SupplySimAreaHeight()) {
					g_msg->Warn(WARN_FILE, "HONEY_BEE_EXTRA_HIVES: hive outside the landscape at x ", x);
					exit(1);
				}
				extra.push_back({ x, y });
			}
		}
		for (size_t k = 0; k < extra.size(); k++) {
			auto colony = std::make_shared<HoneyBee_Colony>(g_ALandscape, false, extra[k].first, extra[k].second, int(k) + 1);
			colony->ReleaseGuardMap();
			g_PopulationManagerList.SetPopulation(colony, TOP_ApisRAM);
		}
		if (!extra.empty()) cout << "ApisRAM: " << extra.size() + 1 << " colonies" << endl;
	} else if (g_Species == TOP_Aphid) {
		g_AManager = std::make_shared<Aphid_Population_Manager>(g_ALandscape, cfg_AphidSpeciesName.value());
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Aphid);
	} else if (g_Species == TOP_Collembola) {
		g_AManager = std::make_shared<Collembola_Population_Manager>(g_ALandscape);
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Collembola);
	} else if (g_Species == TOP_Ladybird) {
		Aphid_Population_Manager** aphid_manager_ptr;
		if (cfg_LadybirdAphidPreySpecies.value() > 0) {
			string aphid_species_name_list[4] = { "English grain aphid", "Pea aphid", "Aphis fabae", "Peach potato aphid" };
			aphid_manager_ptr = new Aphid_Population_Manager*[cfg_LadybirdAphidPreySpecies.value()];
			for (int i = 0; i < cfg_LadybirdAphidPreySpecies.value(); i++) {
				int aphid_index = 0;
				if (cfg_LadybirdAphidPreySpecies.value() <= 1) {
					aphid_index = cfg_LadybirdAphidPreyIndex.value();
				} else {
					aphid_index = i;
				}
				cfg_AphidSpeciesName.set(aphid_species_name_list[aphid_index]);
				std::shared_ptr<Aphid_Population_Manager> apMan(new Aphid_Population_Manager(g_ALandscape, aphid_species_name_list[aphid_index]));
				g_PopulationManagerList.SetPopulation(apMan, TOP_Aphid);
				aphid_manager_ptr[i] = apMan.get();
			}
		}
		std::shared_ptr<Ladybird_Population_Manager> lbMan(new Ladybird_Population_Manager(g_ALandscape, 7));
		g_AManager = lbMan;
		g_PopulationManagerList.SetPopulation(g_AManager, TOP_Ladybird);
		if (cfg_LadybirdAphidPreySpecies.value() > 0) {
			for (int i = 0; i < cfg_LadybirdAphidPreySpecies.value(); i++) {
				lbMan->SetAphidPopulationManager(aphid_manager_ptr[i]);
			}
			delete[] aphid_manager_ptr;
		}
	}


	else {
		g_msg->Warn("Population_Manager::CreatePopulationManager()  Unknown species number> ", int(g_Species));
		exit(0);
	}

	g_AManager->SetNoProbesAndSpeciesSpecificFunctions(g_NoProbes);
	// Live aphids beside Scripta (X177): the vegetation must also compute the
	// aphid drivers, or aphid reproduction fails (X176 runs: about 10^4 times
	// fewer nymphs by day 91 than an Aphid-only run).
	if (g_ScriptaComposition && g_ScriptaComposition->LiveAphids()) {
		g_ALandscape->AddAphidDrivers();
		// Farmers' aphid-damage responses (spraying in some crop plans) are
		// optional: off by default, because pesticides for the four
		// pollinator species are controlled by defined scenarios (user
		// decision X177).
		if (cfg_ScriptaAphidDamageSpraying.value()) {
			auto *const composition = g_ScriptaComposition.get();
			g_ALandscape->EnableAphidDamageResponse(
				[composition](int x, int y) { return composition->AphidDensity(x, y); });
		}
	}
#ifdef __FLOWERTESTING
	g_ALandscape->SetSpeciesFunctions(TOP_ApisRAM);
#endif
	return true;
}
//---------------------
void SetOutputFiles()
{
	const string resultsDir = g_ResultsDir;
	if (cfg_OldProbeNames.value()) {
		for (int i = 0; i < TOP_foobar; i++) {
			auto PM = g_PopulationManagerList.GetPopulation_smart(i);
			if (PM != nullptr) {
				if (cfg_AorOutput_used.value()) {
					PM->OpenTheAOROutputProbe(resultsDir + cfg_AORProbeName.value());
				}
				GetProbeInput_ini(PM, cfg_ProbeName.value());
			}
		}
	} else {
		for (int i = 0; i < TOP_foobar; i++) {
			auto PM = g_PopulationManagerList.GetPopulation_smart(i);
			if (PM != nullptr) {
				if (cfg_AorOutput_used.value()) {
					PM->OpenTheAOROutputProbe(resultsDir + PM->SupplySimulationName() + "_" + cfg_AORProbeName.value());
				}
				GetProbeInput_ini(PM, PM->SupplySimulationName() + "_" + cfg_ProbeName.value());
			}
		}
	}
}
//------------------------------------------------------------------------------
void GetProbeInput_ini(std::shared_ptr<Population_Manager_Base> p_PM, std::string ProbeName)
{
	ofstream* AFile = NULL;

	string NoProbes_String;


	NoProbes_String.append(g_ResultsDir);

	for (int NProbes = 0; NProbes < g_NoProbes; NProbes++) {
		// Must read the probe from a file
		p_PM->TheProbe[NProbes] = new Probe_Data;
		p_PM->ProbeFileInput((char*)g_files[NProbes], NProbes);


		NoProbes_String.append(ProbeName);
		if (NProbes == 0) {
			AFile = p_PM->TheProbe[NProbes]->OpenFile(NoProbes_String);
			if (!AFile) {
				g_msg->Warn("BatchALMSS - cannot open Probe File", "");
				exit(1);
			}
		} else
			p_PM->TheProbe[NProbes]->SetFile(AFile);
	}
	if (p_PM->SupplySimulationName() == "Vole Predator") {
		for (int NProbes = 0; NProbes < (int)g_NoOfPredProbes; NProbes++) {
			g_PredatorManager->TheProbe[NProbes] = new Probe_Data;
			g_PredatorManager->ProbeFileInput((char*)g_Predfiles[NProbes], NProbes);
			string nme = g_ResultsDir;
			nme.append("PredProbe");
			nme.append(to_string(NProbes + 1));
			nme.append(".res");
			//      strcpy( Nme, g_PredResultsDir );
			if (NProbes == 0) {
				AFile = g_PredatorManager->TheProbe[NProbes]->OpenFile(nme);
				if (!AFile) {
					g_ALandscape->Warn("BatchALMSS - cannot open Probe File", nme);
					exit(1);
				}
			} else
				g_PredatorManager->TheProbe[NProbes]->SetFile(AFile);
		}
	}
}

//-----------------------------------------------------------------------------
void CloseDownSim()
{
	LockProfile::Report();   // no-op unless -DLOCK_PROFILE
	PhaseTiming::Report();   // no-op unless -DPHASE_TIMING
	if (g_AManager) {
		g_ALandscape->SimulationClosingActions();
		// Close the probe file
		if (g_AManager->TheProbe[0] != NULL)
			g_AManager->TheProbe[0]->CloseFile();
		// delete all probes
		for (int i = 0; i < g_NoProbes; i++)
			delete g_AManager->TheProbe[i];
	}
	if (g_NoctuaParasitoidComposition) {
		g_NoctuaParasitoidComposition.reset();
		g_AManager.reset();
	}
	if (g_ScriptaComposition) {
		// The landscape's aphid-damage hook and the Scripta manager refer to
		// the composition: release them first.
		g_ALandscape->EnableAphidDamageResponse(nullptr);
		g_AManager.reset();
		g_ScriptaComposition.reset();
	}
	if (g_PierisHostComposition || g_PierisParasitoidComposition) {
		g_PierisHostComposition.reset();
		g_PierisParasitoidComposition.reset();
		g_AManager.reset();
	}
	/*
	 * the following delete statements will all be removed once we move to smart pointers entirely
	 * For now, we can remove the tests, since removing a null pointer has no effect
	 * */

	delete g_ALandscape;
	delete g_msg;
	delete g_crops;
	delete g_letype;
	delete g_weather;
	delete g_date;
	delete g_nectarpollen;

	for (int NProbes = 0; NProbes < g_NoProbes; NProbes++) {
		delete[] g_files[NProbes];
	}
	for (int NProbes = 0; NProbes < (int)g_NoOfPredProbes; NProbes++) {
		delete[] g_Predfiles[NProbes];
	}
}

//------------------------------------------------------------------------------

void RunTheSim()
{
	std::ofstream pieris_trace;
	if (g_Species == TOP_Pieris) {
		if (std::filesystem::exists("PierisIntegrationDaily.csv"))
			throw std::runtime_error("PierisIntegrationDaily.csv already exists; use an isolated run directory");
		pieris_trace.open("PierisIntegrationDaily.csv");
		if (!pieris_trace)
			throw std::runtime_error("Cannot open Pieris integration trace");
		pieris_trace << "day,temperature_c,daylength_h,egg_increment,egg_entries,egg_exits,egg_live,larva_entries,larva_exits,larva_live,pupa_entries,pupa_exits,pupa_live,adult_entries,adult_exits,adult_live"
			<< ",emergences_direct,emergences_post_diapause";
		for (const char *stage : {"egg", "larva", "pupa", "adult"})
			pieris_trace << ',' << stage << "_farm_deaths," << stage << "_daily_deaths,"
				<< stage << "_winter_deaths," << stage << "_assessments,"
				<< stage << "_background_hazard_sum";
		pieris_trace << ",adult_starvation_deaths,adult_age_deaths,cap_suppressed_eggs"
			<< ",pupations,pupal_mass_fraction_sum,laying_sites_without_plants"
			// Pesticide deaths by stage (user decision X240, i; appended so the
			// earlier columns keep their positions; 0 with the engine off).
			<< ",egg_pesticide_deaths,larva_pesticide_deaths,pupa_pesticide_deaths,adult_pesticide_deaths"
			// Larval competition deaths (P-1, PIE-19; appended).
			<< ",larva_competition_deaths"
			// Activity-weighted adult count for sighting patterns (user
			// decision L-20; appended, output only):
			// Pieris_Population_Manager::ActivityWeightedAdults().
			<< ",adult_activity_weighted"
			// Laying time of day and time budget (LAY-2, PI-39; appended,
			// output only, cumulative): eggs laid by the share of the day's
			// foraging time used when laid (exactly 0, then by quarter), and
			// the adults' foraging and flight seconds on flying days.
			<< ",eggs_laid,laying_at_start,laying_q1,laying_q2,laying_q3,laying_q4"
			<< ",adult_active_seconds,adult_flight_seconds"
			// Wider patch searches after a laying bout (CR-2, PI-Q42;
			// appended, output only, cumulative): searches, and those that
			// found a patch.
			<< ",post_laying_searches,post_laying_found\n";
	}
	// Parasitoid trace ParasitoidDaily.csv (X148), written by the composition (D11, P6).
	if (g_PierisParasitoidComposition) g_PierisParasitoidComposition->OpenDailyTrace();
	if (g_NoctuaParasitoidComposition) g_NoctuaParasitoidComposition->OpenDailyTrace();
	if (g_ScriptaComposition) g_ScriptaComposition->OpenDailyTrace();
	for (int i = 0; i < g_torun; i++) {
		RunSetup::UseLandscapeThreads();
		g_ALandscape->TurnTheWorld();
		if (g_Species == TOP_Pieris && i == cfg_PierisStartDay.value()) {
			auto &hosts = *PierisHosts();
			hosts.SeedFounders(cfg_PierisStartNumber.value(),
				static_cast<float>(cfg_PierisStartMass.value()), cfg_PierisStartEggs.value(),
				cfg_PierisStartEnergy.value());
			cout << "PIERIS_INTEGRATION_FOUNDERS placed=" << cfg_PierisStartNumber.value()
				<< " at random host-habitat cells" << endl;
		}
		if (g_NoctuaParasitoidComposition) g_NoctuaParasitoidComposition->FoundIfDue(i);
		if (g_ScriptaComposition) g_ScriptaComposition->FoundIfDue(i);
		if (g_PierisParasitoidComposition) g_PierisParasitoidComposition->FoundIfDue(i);
		RunSetup::UseSpeciesThreads();
		// Update the Date
		g_time++;
		int day = g_ALandscape->SupplyDayInMonth();
		int month = g_ALandscape->SupplyMonth();

		if ((day == 1) && (month == 1)) {
			g_Year++;
			cout << "Year; " << g_Year << '\n';
		}
		cout << g_time << '\n';

		if (g_Species == TOP_Vole)
			g_PredatorManager->Run(1);
		//       if (g_Species== TOP_Ladybird) g_PopulationManagerList.GetPopulation(TOP_AphidsD)->Run(1);
		if ((g_Species == TOP_Goose) || (g_Species == TOP_RoeDeer) || (g_Species == TOP_ApisRAM)) {
			for (int tenmin = 0; tenmin < 144; tenmin++) {
				for (int p = 0; p < TOP_foobar; p++) {
					int popu_num = g_PopulationManagerList.GetPopulationManagerNum(p);
					if (popu_num < 1)
						continue;
					// Each manager in turn (was GetPopulation(p), i.e. manager 0 popu_num times). Several colonies
					// take turns within the 10 minutes, so the order is shuffled each time: no colony always meets
					// the refilled flowers first. One manager draws nothing (same random stream as before).
					std::vector<int> order(popu_num);
					std::iota(order.begin(), order.end(), 0);
					if (g_get_rng_mode_fnc() == 1) {
						// G_RNG_MODE 1: the order is keyed by (species, day, 10-minute step), so it does not depend
						// on how many numbers other code took from the thread generator
						KeyedStream order_stream(RngDomain::AnimalOrder, (static_cast<uint64_t>(p) << 16) | 0xFFFEu, g_rng_step_fnc(), static_cast<uint32_t>(tenmin));
						for (int k = popu_num - 1; k > 0; k--) std::swap(order[k], order[order_stream.below(k + 1)]);
					}
					else for (int k = popu_num - 1; k > 0; k--) std::swap(order[k], order[g_random_fnc(k + 1)]);
					for (int i : order) {
						if (g_PopulationManagerList.GetPopulation(p, i) != nullptr) {
							g_PopulationManagerList.GetPopulation(p, i)->SetStepCounterInADay(tenmin);
							g_PopulationManagerList.GetPopulation(p, i)->IncreaseStepCounterInAnHour();
							g_PopulationManagerList.GetPopulation(p, i)->Run(1);
						}
					}
				}

				if (g_date->TickMinute10())
					g_date->TickHour();
			}
		} else {
			for (int p = 0; p < TOP_foobar; p++) {
				int popu_num = g_PopulationManagerList.GetPopulationManagerNum(p);
				if (popu_num < 1)
					continue;
				for (int i = 0; i < popu_num; i++) {
					if (g_PopulationManagerList.GetPopulation(p, i) != nullptr) {
						g_PopulationManagerList.GetPopulation(p, i)->Run(1);
					}
				}
			}
		}
		//for 1 day-time step, always 0
		g_AManager->SetStepCounterInADay(0);
		for (int i = 1; i < g_PopulationManagerList.GetPopulationManagerNum(TOP_ApisRAM); i++)
			g_PopulationManagerList.GetPopulation(TOP_ApisRAM, i)->SetStepCounterInADay(0); // other colonies too
		if (PierisHosts()) {
			const auto &hosts = *PierisHosts();
			const auto counts = hosts.ReadDiagnostics();
			pieris_trace << i << ',' << hosts.Temperature() << ',' << hosts.DayLength()
				<< ',' << hosts.ThermalIncrements().egg;
			for (unsigned stage = 0; stage < unsigned(Pieris::Stage::Count); ++stage)
				pieris_trace << ',' << counts.entries[stage] << ',' << counts.exits[stage]
					<< ',' << counts.entries[stage] - counts.exits[stage];
			// X144 diagnostics: emergences by pupal pathway, deaths by stage and
			// cause, and summed daily hazard components (no random draws).
			pieris_trace << ',' << counts.emergencesByPupalState[unsigned(Pieris::Reference::PupalState::Normal)]
				<< ',' << counts.emergencesByPupalState[unsigned(Pieris::Reference::PupalState::PostHibernation)];
			for (unsigned stage = 0; stage < unsigned(Pieris::Stage::Count); ++stage)
				pieris_trace << ',' << counts.farmDeaths[stage] << ',' << counts.dailyDeaths[stage]
					<< ',' << counts.winterDeaths[stage] << ',' << counts.mortalityAssessments[stage]
					<< ',' << counts.backgroundHazardSum[stage];
			pieris_trace << ',' << counts.adultStarvationDeaths << ',' << counts.adultAgeDeaths
				<< ',' << counts.capSuppressedEggs << ',' << counts.pupations
				<< ',' << counts.pupalMassFractionSum << ',' << counts.layingSitesWithoutPlants;
			pieris_trace << ',' << counts.immaturePesticideDeaths[unsigned(Pieris::Stage::Egg)]
				<< ',' << counts.immaturePesticideDeaths[unsigned(Pieris::Stage::Larva)]
				<< ',' << counts.immaturePesticideDeaths[unsigned(Pieris::Stage::Pupa)]
				<< ',' << counts.adultPesticideDeaths
				<< ',' << counts.larvalCompetitionDeaths
				<< ',' << hosts.ActivityWeightedAdults()
				<< ',' << counts.eggsLaid;
			for (const auto n : counts.layingTimeCounts) pieris_trace << ',' << n;
			pieris_trace << ',' << counts.adultActiveSeconds << ',' << counts.adultFlightSeconds
				<< ',' << counts.postLayingSearches << ',' << counts.postLayingFound << '\n';
			pieris_trace.flush();
		}
		if (g_PierisParasitoidComposition) g_PierisParasitoidComposition->WriteDailyTrace(i);
		if (g_NoctuaParasitoidComposition) g_NoctuaParasitoidComposition->WriteDailyTrace(i);
		if (g_ScriptaComposition) g_ScriptaComposition->WriteDailyTrace(i);
		// Machine-safety stop (diagnostic, not biology): end the run cleanly
		// before an unregulated host population exhausts memory (X151-X152).
		if (PierisHosts() && cfg_PierisSafetyStopLive.value() > 0) {
			const auto counts = PierisHosts()->ReadDiagnostics();
			std::uint64_t live = 0;
			for (unsigned stage = 0; stage < unsigned(Pieris::Stage::Count); ++stage)
				live += counts.entries[stage] - counts.exits[stage];
			if (live > std::uint64_t(cfg_PierisSafetyStopLive.value())) {
				cout << "PIERIS_SAFETY_STOP day=" << i << " live=" << live << endl;
				break;
			}
		}
		if (g_Species == TOP_Scripta && cfg_ScriptaSafetyStopLive.value() > 0) {
			std::uint64_t live = 0;
			if (auto* const scripta = dynamic_cast<Population_Manager*>(g_AManager.get()))
				for (unsigned stage = 0; stage < scripta->SupplyListIndexSize(); ++stage)
					live += scripta->GetLiveArraySize(stage);
			if (live > std::uint64_t(cfg_ScriptaSafetyStopLive.value())) {
				cout << "SCRIPTA_SAFETY_STOP day=" << i << " live=" << live << endl;
				break;
			}
		}
		if (g_Species == TOP_Noctua && cfg_NoctuaSafetyStopLive.value() > 0) {
			std::uint64_t live = 0;
			if (auto* const noctua = dynamic_cast<Population_Manager*>(g_AManager.get()))
				for (unsigned stage = 0; stage < noctua->SupplyListIndexSize(); ++stage)
					live += noctua->GetLiveArraySize(stage);
			if (live > std::uint64_t(cfg_NoctuaSafetyStopLive.value())) {
				cout << "NOCTUA_SAFETY_STOP day=" << i << " live=" << live << endl;
				break;
			}
		}
		if (g_Species == TOP_Eristalis && cfg_EristalisSafetyStopLive.value() > 0) {
			std::uint64_t live = 0;
			if (auto* const eristalis = dynamic_cast<Population_Manager*>(g_AManager.get()))
				for (unsigned stage = 0; stage < eristalis->SupplyListIndexSize(); ++stage)
					live += eristalis->GetLiveArraySize(stage);
			if (live > std::uint64_t(cfg_EristalisSafetyStopLive.value())) {
				cout << "ERISTALIS_SAFETY_STOP day=" << i << " live=" << live << endl;
				break;
			}
		}
		if (g_Species != TOP_Aphid && g_Species != TOP_Collembola) {
			char str[255];
			strcpy(str, g_AManager->SpeciesSpecificReporting(g_Species, g_time));
		}
		g_ALandscape->DumpVegAreaData(g_time);

        //for honeybee simulations, the colony can be reset every HONEY_BEE_RESET_INTERVAL_DAYS days (0 = never, the default
        //since C41: beekeepers replace queens, not colonies; HoneyBee/calibration/literature/Y_queen_turnover_swarming.md)
        if(g_Species == TOP_ApisRAM && cfg_HoneyBeeResetIntervalDays.value() > 0 && g_time % cfg_HoneyBeeResetIntervalDays.value() == 0 && i < g_torun-1 ){
            //delete the current population manager
            //g_PopulationManagerList.RemovePopulation(g_AManager, TOP_ApisRAM);
            //g_AManager.reset();
            //create a new population manager
            g_ALandscape->ReinitialisePolygonLocks();
            //g_AManager = std::make_shared<HoneyBee_Colony>(g_ALandscape, true);
	        //g_PopulationManagerList.SetPopulation(g_AManager, TOP_ApisRAM);
            for (int k = 0; k < g_PopulationManagerList.GetPopulationManagerNum(TOP_ApisRAM); k++)
                dynamic_cast<HoneyBee_Colony*>(g_PopulationManagerList.GetPopulation(TOP_ApisRAM, k))->resetColony();
            std::cout << "The old colony has been removed and a new one has been created!" << std::endl;
        }
	}
}
//---------------------------------------------------------------------------

Landscape* CreateLandscape()
{
	g_ALandscape = new Landscape();
	return g_ALandscape;
}
//---------------------------------------------------------------------------

# MIDox process record: ALMaSS *Noctua pronuba*

> **What this file is.** The working record of the documentation of the model,
> kept while the source was inventoried, commented and documented (December
> 2026). It is published so that a reader can see what was checked, what was
> found and what was decided. It is a log, not a description of the model: later
> entries correct earlier ones, and counts such as the number of keys are those of
> the date of the entry. The description of the model is the paper.
>
> **Codes.** NOC-nn (and ERI, PIE, PAR, SCR): rows of the deviation register,
> `docs/model_refactoring/formal_model_deviations.md`. MXD-Nnn: discrepancies found,
> C-nn: comment changes, A-n: changes to the code proposed to the author,
> Q-MX6-n: questions to the author, all listed in this file. MXP-n: decisions of
> the author on the MIDox work. MX, SD, NO, N, Q-NO, X, L, DOC and PAPER numbers:
> entries of the project's internal work logs, given for provenance only; those
> logs, the cluster job logs and files under `ALMaSS_debug/` are not part of this
> release. "User" is the author, C. J. Topping. "Worker", "lead" and "agent" are AI
> agents (Claude Code) working under the author's direction.

Started from `docs/MIDoxInstructions/templates/MIDox_Process_Record_Template.md`
(MIDox author information package v2.2). AI-assisted track (Build-MIDox,
MIDox-Documentation-Enhancement, followed as instruction documents from
`ALMaSS_debug/out/midox_skills/`). Package MX-6 (lead log L-243), laid out
as the Eristalis worked example (`docs/papers/eristalis/`, MX-2 to MX-5).
The calibration text `docs/species/noctua_calibration_midox.md` is
calibration provenance for the companion calibration paper, not part of this
MIDox (user, L-243).

## Project

- **Model:** ALMaSS *Noctua pronuba* (large yellow underwing) model: egg
  batch, larva (seven feeding instars and the overwintering prepupa), pupa
  and adult female, individual based, daily step (`SIMULATION_SPECIES=28`),
  with an optional parasitoid composed outside the model
  (`PopulationCouplings/NoctuaParasitoidComposition`).
- **MIDox version:** author information package v2.2 (August 2026), AI-assisted track.
- **Journal:** AEM, Agricultural and Environmental Modelling (publication
  plan Q-PUB-2).
- **Authors:** Christopher J. Topping, Social-Ecological Systems Simulation
  Centre, Department of Agroecology, Aarhus University, Aarhus, Denmark. [Co-authors, ORCIDs, funding and acknowledgements:
  to be supplied by the user; question Q-MX6-6; none is assumed here.]
- **Source identifier (frozen baseline):** `22b51bc` (branch
  `lead/health-run`, "Lead L-243: Noctua MIDox Stage 1 (MX-6) started"). The
  Noctua calibration was closed at the NO-85 defaults (L-243); the Noctua code
  at `22b51bc` is the NO-85 code plus NO-91 (one key at its default,
  byte-identical). The documented baseline is the compiled code at this
  commit.
- **Annotated Stage 1 source:** branch `w/mx6`, commits `52ba8a3` and
  `5c31e52` (comments only; see the change report). Later commits on `w/mx6`
  add only these records, the inventory CSV and the `noctua_log.md` entry.
- **Licence:** repository `LICENSE` is BSD-style ("Copyright (c) 2017,
  Christopher John Topping"); the Noctua files carry no licence header. The
  release licence is to be confirmed (Q-MX6-6; Eristalis: BSD 3-Clause, user
  Q-MX2-5).
- **Formal Model:** Topping, C. J. and Pettersson, L. B. (2025) The Formal
  Model for *Noctua pronuba* (Lepidoptera, Noctuidae) representing a typical
  agricultural-landscape night-flying moth species for pesticide risk
  assessment. Food and Ecological Systems Modelling Journal 6: e165232.
  https://doi.org/10.3897/fmj.6.165232 (citation as verified in
  `docs/model_refactoring/noctua_seasonal_targets.md` and
  `noctua_adult_egg_budget.md`, publisher record
  https://zenodo.org/records/17908382).
- **Configuration baseline:** the compiled declaration defaults of the
  biology keys in `Noctua/Noctua.cpp` at `22b51bc` (as Eristalis, user
  decision L-168). The run-option defaults create no founders and write no
  output; which run configuration the paper names is question Q-MX6-2.

## Baseline record (before Stage 1)

| Item | Record |
|---|---|
| Source version | `22b51bc` on `lead/health-run` (clean) |
| Included (Stage 1 annotation) | `Noctua/Noctua.h`, `Noctua/Noctua.cpp`, `Noctua/Noctua_Population_Manager.h`, `Noctua/Noctua_Population_Manager.cpp`; `PopulationCouplings/NoctuaParasitoidComposition.h/.cpp` (the optional parasitoid's keys and adapter); `Pollinator/Lepidoptera_Adult.h/.cpp` (the female's direct base) |
| Shared, used by Noctua, comment check only | `Pollinator/Pollinator_Adult.h/.cpp`, `Pollinator/Pollinator_FlowerPatches.h/.cpp` (annotated in the Eristalis MX-2; one stale pointer corrected here in `Pollinator_Adult.h`), `Pollinator/Pollinator_ImmaturePesticide.h/.cpp` (not yet given a MIDox pass; Q-MX6-5), `core/code/common/ActivityEligibility`, `ThermalPerformance`, `DailyMortality` (annotated in MX-3) |
| Used but outside the scope | the parasitoid library `Parasitoids/` (Pieris MIDox; cited); the ALMaSS framework (`TAnimal`, `TAnimalToxicity`, `Population_Manager`, `Landscape`, `LandscapeTreatments::HarvestOrCutting`); `BatchALMaSS/ALMaSS_CmdLine.cpp` (entry point, keys `NOCTUA_WITH_PARASITOIDS`, `NOCTUA_SAFETY_STOP_LIVE`) |
| Excluded | `Noctua/tests/` (runtime contracts, diagnostic runners, scenario configurations), other species, `Pollinator/Hoverfly_Adult` (not used by Noctua) |
| Build platform | GenomeDK; conda-forge GCC 15.3.0, CMake 4.4.4, Ninja, `RelWithDebInfo`, runtime contract tests on (`software/build_almass.sh`); runtime inputs `ALMaSS_debug` |
| Formal Model role | Conceptual comparator; page and equation references in the code are to it; departures are the 45 NOC rows of `docs/model_refactoring/formal_model_deviations.md` |
| Calibration role | Provenance only. Calibrated values cite their records (N-, NO-, Q-NO- numbers in `docs/species/noctua_log.md`; L numbers in `docs/species/lead_log.md`); patterns in `docs/CalibrationInfo/patterns_pronuba.md`. Calibration methods and results belong to the companion calibration paper (`docs/species/noctua_calibration_midox.md` is its draft) |
| Configuration precedence | Compiled declaration default, overridden by any key set in the run's `.cfg`; the documented baseline is the compiled default |
| Reference outputs | `GDK-L217` (`docs/model_refactoring/baselines/GDK-L217.manifest.tsv`; recorded at `a54b7ba`; Noctua scenarios Noctua, Noctua-noparasitoid, Noctua-timing). Noctua code changed after `a54b7ba` only by NO-91 (key at its default, byte-identical) |
| Licence position | Repository `LICENSE` BSD-style (2017, C. J. Topping); no licence header in the Noctua files; release licence to be confirmed (Q-MX6-6) |
| Known publication placeholders | Co-authors, ORCIDs, funding, acknowledgements, competing interests; public repository URL, GitHub Pages URL, release tag, Zenodo DOI |

## Scope decisions

- Stage 1 only (inventory, trace, annotation, ledgers, compile and test
  handover). Stage 2 (Doxygen) is held until all species are calibrated, as
  for Eristalis (user, L-243).
- Comments only: no change to code behaviour, parameter values or defaults.
  Checked mechanically (`tools/midox/midox_comment_only_check.py`: code token
  streams of every changed file identical to `22b51bc`) and by a fixed-seed
  comparison with the reference set `GDK-L217`.
- Shared files: only comments that concern Noctua or are verifiably stale
  for every species were changed (`Pollinator_Adult.h`: the pointer to the
  species keys of the energy model, Eristalis MXD-16; `Lepidoptera_Adult`:
  a "lifespan mechanism" the class does not have). Nothing other species
  rely on was given a new meaning.
- Defects and legacy code are not changed; they are listed as proposed
  amendments (A-1 to A-3) for the user to approve.

## Stage record

| Date | Stage | Activity | Input evidence | Output evidence | Decision |
|---|---|---|---|---|---|
| 5 Dec 2026 | 0 | Baseline frozen; MIDox package, Build-MIDox and Documentation-Enhancement skills, Eristalis worked example (records, L-170 to L-178) read | `22b51bc`; `docs/MIDoxInstructions/`; `docs/papers/eristalis/` | This record | Baseline = compiled defaults at `22b51bc` |
| 5 Dec 2026 | 1 | Inventory, trace, comment annotation, ledgers | Source at `22b51bc`; register NOC rows; `docs/papers/params/noctua.md`; `noctua_ordinary.cfg` | `w/mx6` `52ba8a3`, `5c31e52`; `midox/Stage1_Cfg_Inventory.csv` (`tools/midox/noctua_cfg_inventory.py`); this record | Comment-only change set; ready for compilation |
| 5 Dec 2026 | 1 | Developer check: clean build, full CTest, comment-only check, register check, Noctua fixed-seed scenarios against `GDK-L217` | `w/mx6` `5c31e52` | `ALMaSS_debug/out/health/MX-6/` (job script `build_test_compare.sbatch`, log `check_11511960.log`) | See "Stage 1 handover evidence"; Stage 1 handover to the user |
| 5 Dec 2026 | 1 (controlled amendment) | User decisions Q-MX6-1/4 (A-1, A-2: both) and Q-MX6-3 (fix, all four species); package SD-1 | lead log L-246 | `w/sd1` commit A (A-1, A-2), commit B (stage-day rule) | See "Controlled amendments" |

## Stage 1: inventory (source inventory ledger)

### Files and entities (in scope)

| File | Content |
|---|---|
| `Noctua/Noctua.h` | 8 enumerations, 24 structs (two nested in `Noctua_Female`), 8 classes: the component classes `Noctua::AdultEggBudget`, `AdultTiming`, `AdultSchedule`, and the animals `Noctua_Base`, `Noctua_EggBatch`, `Noctua_Larva`, `Noctua_Pupa`, `Noctua_Female`; the documented functions of namespace `Noctua` (development, mortality, winter, moisture, cultivation, host habitat, sex, day length, egg budget) |
| `Noctua/Noctua.cpp` | Implementations; 107 biology and pesticide Cfg keys; the five `SetParameterValues()` |
| `Noctua/Noctua_Population_Manager.h/.cpp` | Soil-moisture read (`MoistureExposureStatus`, `ReadMoistureExposure()`, water-cell search), `NoctuaLifeStage`, `Noctua_Population_Manager` (lists, creation, `DoFirst` cache and census, supply, host interface, phenology output); 3 run-option keys |
| `PopulationCouplings/NoctuaParasitoidComposition.h/.cpp` | `NoctuaHostAdapter`, `NoctuaParasitoidComposition`; the 27 generated `PARASITOID_NOCTUA_*` keys and 2 founding keys |
| `Pollinator/Lepidoptera_Adult.h/.cpp` | `Lepidoptera_Adult` (nightly nectar sugar cap) |

### States

- Immatures: `NoctuaState` (Initial, Develop, Dormant, Die, Remove). Egg
  batch and pupa: Initial → Develop → Remove or Die. Larva: Initial →
  Develop (feeding instars) → Dormant (prepupa) → Remove (pupated) or Die. A
  whole day per `Step()` call (plan L3).
- Larval development: `LarvalStage` (First ... Seventh, Prepupa), outcome
  `LarvalDevelopmentOutcome` (Develop, AdvanceInstar, EnterPrepupa).
- Adult behaviour: `TTypeOfPollinatorAdultState` (shared); Noctua overrides
  `st_Develop`, `st_Forage`, `st_Reproduce`. A night runs Develop → Forage
  → Reproduce (open night), Develop → Reproduce (closed night or
  aestivation), or Develop → Die. `st_Overwinter` and `st_Lay` are not used.
- Adult clock: `AdultTimingState` (permission and maturity latch), cause of
  death `AdultTimingDeath` (None, Background, ActiveLifespan; pesticide and
  starvation deaths are taken outside the clock).
- Other: `WinterImmatureStage`, `CultivationTreatment`, `AdultSex`,
  `DensityMortalityForm`, `MoistureExposureStatus`,
  `MoistureNumericalBoundary`, `NoctuaLifeStage`.

### Configuration declarations

`docs/papers/noctua/midox/Stage1_Cfg_Inventory.csv` lists every Cfg
declaration that bears on a Noctua run, extracted mechanically from the
annotated source by `tools/midox/noctua_cfg_inventory.py` (key, group, C++
type, declaration default, bounds, units, role, whether active code applies
it, `[Unsupported by literature]` flag, Deviation tags, declaration
file:line, every `.value()` read site, comment present). Line locators refer
to `5c31e52`; Stage 3 must re-extract from the accepted source.

| Group | Keys | Note |
|---|---|---|
| Biology (`Noctua.cpp`) | 79 | 57 flagged `[Unsupported by literature]`; 6 have no effect at their default (`NOCTUA_MOISTURE_WET_MAX_INSTAR` 6, `NOCTUA_SOIL_SUCTION_SCALE` 1, `NOCTUA_AESTIVATION_ACTIVITY_FRACTION` 0, `NOCTUA_RESERVE_STORAGE_EFFICIENCY` 1, `NOCTUA_FLOWER_COMPETITION` 0, `NOCTUA_PATCH_LEAVE_BASE_PROBABILITY` 0); 2 switches off by default (`NOCTUA_LARVAL_CROWDING_FEEDING_DAYS_ONLY`, `NOCTUA_WARM_DUSK_ACTIVITY`) and the two warm-dusk values read only when it is on |
| Pesticide (`Noctua.cpp`) | 28 | All Osmia copies, all flagged; applied only with `PEST_ENABLE_PESTICIDE_ENGINE` on (off in every ordinary scenario) |
| Parasitoid (`NoctuaParasitoidComposition.cpp`) | 2 + 27 | `NOCTUA_PARASITOID_FOUNDER_DAY`, `_FRACTION`; 27 `PARASITOID_NOCTUA_*` generated by `Parasitoids::ConfiguredParameters` (documented in `Parasitoids/Parasitoid.h`); used only with `NOCTUA_WITH_PARASITOIDS` |
| Run options (`Noctua_Population_Manager.cpp`, `ALMaSS_CmdLine.cpp`) | 5 | Founders, phenology output (2), parasitoid switch, safety stop |

NO-95 (8 December 2026; user PAPER-Q3, L-297): the five keys of the screened, off-by-default mechanisms (`NOCTUA_AESTIVATION_ACTIVITY_FRACTION`, NOC-37; `NOCTUA_WARM_DUSK_ACTIVITY`, `_SLOPE_PER_C`, `_FULL_ACTIVITY_C`, NOC-38; `NOCTUA_LARVAL_CROWDING_FEEDING_DAYS_ONLY`, NOC-44) were removed from the code; the inventory was regenerated (biology group 97 keys after MX-6 A-1, 58 flagged `[Unsupported by literature]`, 5 with no effect at their default, no switch off by default).
| **Total** | **141** | 114 `NOCTUA_*` + 27 `PARASITOID_NOCTUA_*`. Every `NOCTUA_*` key has its own `///` comment (3 had none before this package, MXD-N12); every key is read where `SetParameterValues()` or the manager uses it; none is declared but never read |

Types: 108 `CfgFloat`, 13 `CfgInt`, 15 `CfgBool`, 3 `CfgArray_Double`, 2 `CfgStr`.

Mechanical check of the tracked scenario `Noctua/tests/noctua_ordinary.cfg`
against the inventory: its 21 biology keys equal the compiled defaults; it
sets the run options (100 founders, output on, safety stop 20,000,000,
parasitoid on) and `PARASITOID_NOCTUA_EGGS_PER_HOST` 5 (compiled default 1;
MXD-N13).

### Hard-coded biological constants (not configuration keys)

**Status after amendment A-1 (SD-1, 5 December 2026):** every row of the
table below except the number of instars, the dusk hour and the energy step
is now a documented Cfg key with the constant as its default (keys listed
under "Controlled amendments"). The table is kept as the Stage 1 record.

Compiled in (at the baseline); a configuration file could not change them. Documented at their
declaration; listed here because the Stage 3 parameter appendix must decide
how to show them (Q-MX6-1). Locations in `Noctua/Noctua.cpp` unless stated.

| Constant | Value | Location | Source in the comment |
|---|---|---|---|
| Egg development (LRF) | U_opt 0.205836 d⁻¹; T_min 0, T_opt 25.986514, T_max 29.000124 °C | `EggParameters` | Formal model Eq. 1, Table 2 |
| Larval development (LRF, feeding + prepupa) | 0.034741 d⁻¹; -4.2427, 27.45, 27.500043 °C | `LarvalParameters` | Refit to Madge 1962 Table VI (N-9, NO-15; NOC-30) |
| Pupal development (LRF) | 0.051141 d⁻¹; -3.3223, 29.9625, 35.0 °C | `PupalParameters` | Singh 10-15 °C + Madge 20-25 °C (P1-b, NO-28; NOC-30) |
| Development cutoffs | 6 °C (egg, larva), 7 °C (pupa) | `EggDevelopmentIncrement()` etc. | Formal model pp. 7-8 |
| Eq. 8 egg survival | a 16.465, b -4.0, c 0.1213 | `EggThermalParameters` | Refit X205 (NOC-24) |
| Eq. 8 larval survival | a +22.33, b -4.0, c 0.119 | `LarvalSurvivalCoefficients` | Sign-corrected printed tuple (X14; NOC-04) |
| Onset of winter | day 334 (1 December) | `WinterOnsetMortalityOccurs()` | Formal model p. 21 (NOC-01) |
| Pupal temperature bands | edges 0, -5, -10 °C | `PupalDailyMortalityProbability()` | X19 (NOC-09) |
| Egg budget | 75-1,680 eggs; batches 75-850; one batch below 225 eggs, else 3-5 | `MinimumEggs` ... `MaximumBatches` | Formal model p. 14 (Singh 1956, Madge 1962) |
| Lifetime-egg beta shapes | 15.55, 4.449 | `FormalLifetimeEggDistribution()` | Formal model p. 14, Fig. 3 |
| Qualifying soil cultivations | 16 operation codes | `ClassifyCultivationTreatment()` | X17 (NOC-10) |
| Host-habitat element types | 27 types | `Noctua::Reference::IsHostElement()` (`Noctua.h`) | Legacy `NoctuaIsToleHost`, X132, no published mapping (NOC-22) |
| Vegetation removal | harvest, mowing, cutting | `LandscapeTreatments::HarvestOrCutting()` (shared) | Formal model p. 21 (NOC-07) |
| Aestivation temperature window | 7 days (today and 6 before) | `Noctua_Population_Manager::DoFirst()` | Q-NO-33b (NOC-35) |
| Resting-power reference temperature | 23 °C | `Noctua::RestingPowerW()`; key name | Bartholomew & Casey 1978 (22-24 °C) |
| Number of instars | 7, boundaries at f·i/7 | `AdvanceLarvalDevelopment()` | Formal model p. 7 (NOC-06) |
| Dusk hour | the hour containing sunset | `DoFirst()` | NO-48 (NOC-38) |
| Water-cell search radius | 50 m | `WaterCellSearchRadiusMetres` (manager header) | N-7 (NOC-11) |
| Energy step | 900 s | `Pollinator::EnergyStepSeconds` (shared) | Numerical resolution of the shared account (X126, X174) |

Numerical guards and output-only constants (not biology): 3 SD clamp of the
rate multiplier and its 0.05 floor; 2 SD clamp of the release day length;
100-draw redraw limits of the lifespan and dispersal draws; 1,000-trial
limit of the binomial draw; M2 outbreak density 10 larvae per m² (output);
S1 windows 1-7 and 2-40 nights, distance classes and the 40-capture ring
(output).

### Inputs and outputs

- Inputs (through the landscape and weather): daily mean and minimum air
  temperature, the daily means of the six days before; hourly temperature,
  rain and wind; sunrise and sunset; day length of every day of the year;
  landscape elements, their types, areas and polygons; soil type, soil
  water content and soil water suction on the 10 m raster (landscape version
  2026 or later, `SOIL_WATER_POTENTIAL_ON`); the day's farm operation
  records per cell; standing nectar of the flower patches
  (`Pollinator::FlowerPatchSupply`); pesticide applications and residues
  (engine on only).
- Outputs: the optional daily phenology CSV (`NOCTUA_PHENOLOGY_OUTPUT`;
  columns described at the top of `Noctua_Population_Manager.cpp`); with
  the parasitoid, `ParasitoidDaily.csv` and the console line
  `NOCTUA_PARASITOID_FOUNDERS`; the console line `NOCTUA_SAFETY_STOP` when
  the safety stop ends a run.
- Side effects on shared state: nectar removed from the flower patches by
  feeding females (`TakeNectarSugar()`); nothing else outside the Noctua
  objects (eggs and larvae change no vegetation).

## Stage 1: trace (where it is documented)

- Daily order (DoFirst → BeginStep → Step passes egg batches, larvae, pupae,
  females until every animal has finished its day → DoLast): `Noctua.h` file
  description and the class description of `Noctua_Population_Manager`.
- Every random draw, by stage and in order: `Noctua.h` file description;
  for the female also `Noctua_Female::st_Develop()`, `st_Forage()`,
  `st_Reproduce()`, `DrawAllocation()`.
- Immature day: `Noctua_EggBatch::st_Develop()`, `Noctua_Larva::st_Develop()`,
  `st_Dormant()`, `st_Pupate()`, `Noctua_Pupa` class description and
  `st_Develop()`, `Noctua_Base::BeginStep()`.
- Adult night: `Noctua_Female` class description and each `st_` method;
  the shared account in `Pollinator_Adult`.
- New animals on their first day (observed): a successor created by a
  change of stage is initialised in the pass in which it is created and
  runs a full day in its new stage on the same calendar day; its
  development starts at 0 (the completed stage's overshoot is dropped);
  soil moisture is assessed once that day. `Noctua.h` file description,
  `NoctuaState`, `st_Hatch()`, `st_Pupate()`. Confirmed in the runtime
  contracts ("The hatchlings step the same day";
  `IndividualDevelopmentRate`). Question Q-MX6-3.

## Stage 1: change report (`22b51bc` → `5c31e52`)

Nine source files changed (+401, -74 lines in the two code commits,
comments only), plus two new tools. Check: `tools/midox/midox_comment_only_check.py 22b51bc`
(comments removed, string and character literals compared exactly,
whitespace normalised) reports identical code tokens for all nine changed
source files. `tools/check_deviation_register.py`: 173 rows, 351 code tags,
0 problems (no NOC tag added or removed).

| ID | File | Change |
|---|---|---|
| C-01 | `Noctua.h` | New `\file` description: formal model citation, contents, class hierarchy, representation, daily order, new animals on the day they are created, every random draw by stage, comment conventions and record codes |
| C-02 | `Noctua.h` | Development functions: the larva and pupa do not use formal Tables 3-4 but the N-9 and P1-b refits (NOC-30); cutoffs cited (MXD-N01) |
| C-03 | `Noctua.h` | Eq. 3 inputs: which larvae d counts under the size-asymmetric default (MXD-N07); `DensityMortalityParameters` given a description |
| C-04 | `Noctua.h` | Eq. 8: the code uses the X205 egg refit, not the printed tuple (MXD-N02) |
| C-05 | `Noctua.h` | `AdultEnergy::perceptionRadiusM`: 500 m since NO-39 (MXD-N04) |
| C-06 | `Noctua.h` | `NoctuaState`: normal order; same-day full step of a new stage (MXD-N16) |
| C-07 | `Noctua.h` | `Noctua_Pupa` class description (was one line) |
| C-08 | `Noctua.h` | `Noctua_Female` class description: feeding on the shared patches since M5, not broken-stick portions and a directed walk (MXD-N03); first night on emergence day; pesticide and starvation; aestivation rules |
| C-09 | `Noctua.h` | `Noctua_Female::Allocation::lifespan_days`: active nights, not calendar days (MXD-N05) |
| C-10 | `Noctua.h` | `st_Develop()`, `st_Forage()`, `st_Reproduce()`: random draws in order, feeding time, side effects; pesticide death in the `st_Develop()` return (MXD-N25) |
| C-11 | `Noctua.h` | `m_NectarDailyMaximumMg`: turned into the sugar cap; the same meal in `NOCTUA_GUT_VOLUME_UL` (MXD-N23) |
| C-12 | `Noctua.h` | `Noctua_EggBatch::st_Hatch()`, `Noctua_Larva::st_Pupate()`: cohort at hatch, development restarts at 0, same-day step, draws |
| C-13 | `Noctua.h` | `Noctua_Larva::st_Develop()`: order of causes; `\return` corrected (a split returns Develop; it never returns Remove; MXD-N06) |
| C-14 | `Noctua.h` | `///<` field comments: `AdultTimingParameters`, `AdultTimingDay`, `AdultScheduleParameters`, `AdultScheduleOutcome::batch_due`, `AdultTiming` members and constructor (were plain `//`, invisible to Doxygen) |
| C-15 | `Noctua.cpp` | New `\file` paragraphs: where the keys are, configuration precedence, the compiled-in constants |
| C-16 | `Noctua.cpp` | `NOCTUA_LARVAL_DENSITY_FORM`: alpha refitted again at NO-85 (MXD-N10); `NOCTUA_MOISTURE_PREPUPAE`, `NOCTUA_MOISTURE_PUPAE`: the X27 values stated, not "see larvae" (MXD-N11) |
| C-17 | `Noctua.cpp` | Own `///` comments for `NOCTUA_PHOTOPERIOD_RELEASE_FALL_MAX_H`, `NOCTUA_ADULT_LIFESPAN_SD_DAYS`, `NOCTUA_FLIGHT_MAX_WIND_M_PER_S` (MXD-N12) |
| C-18 | `Noctua.cpp` | `NOCTUA_PATCH_LEAVE_TIME_COEFFICIENT`: anchor written for the 100 m radius, not re-derived (MXD-N09); `NOCTUA_ADULT_LIFESPAN_MIN_DAYS`: truncated to whole nights (MXD-N22) |
| C-19 | `Noctua_Population_Manager.h` | New `\file` description (the three biology-related manager tasks); class description: passes, DoLast, the manager's draws; `DoFirst()`, `SeedFounders()`, `CreateFemale()` (release fall, not threshold; MXD-N08) |
| C-20 | `Noctua_Population_Manager.h` | `MoistureObservation` fields as `///<` |
| C-21 | `Noctua_Population_Manager.cpp` | New `\file` paragraphs: run options, the output file and its columns, the S1 capture ring filled by the output routine (MXD-N20) |
| C-22 | `Lepidoptera_Adult.h/.cpp` | New `\file` descriptions; the class has no lifespan mechanism (MXD-N14); members documented (shared with Pieris) |
| C-23 | `Pollinator_Adult.h` | File description: Noctua keys and rows NOC-17, NOC-18, NOC-28, NOC-29; `EnergyParameters`: Pieris and Noctua keys named (MXD-N15; Eristalis MXD-16) (shared) |
| C-24 | `NoctuaParasitoidComposition.h/.cpp` | New `\file` description (.cpp); the generated keys and the scenario's eggs per host (MXD-N13); adapter overrides and members documented |
| C-25 | `tools/midox/noctua_cfg_inventory.py` (new) | Mechanical extraction of the key inventory |
| C-26 | `tools/midox/midox_comment_only_check.py` (new) | Mechanical comment-only check against a base commit |
| C-27 | `Noctua.cpp`, `Noctua.h` (SD-1 A) | A-1: development tuples and cutoffs, Eq. 8 tuples, winter-onset day, pupal band edges, cultivation and host lists, water-cell radius as keys copied into statics of `Noctua_Base`, `Noctua_EggBatch`, `Noctua_Larva`, `Noctua_Pupa` |
| C-28 | `Noctua.cpp`, `Noctua.h`, manager (SD-1 A) | A-1: egg-budget limits and beta shapes, aestivation window, resting reference temperature as keys (`Noctua_Female` statics); batch-plan table rebuilt from the keys at start-up, with an overflow check |
| C-29 | `Noctua.h`, `Noctua.cpp`, manager header (SD-1 A) | A-2: unread accessors, empty namespace, repeated `extern` removed |
| C-30 | `tools/midox/noctua_cfg_inventory.py` (SD-1 A) | Units and roles of the 23 new keys |
| C-31 | `Noctua.h/.cpp`, manager (SD-1 B) | Stage-day rule: `Noctua::SurplusDayFraction()`, carried share, successors created already stepped (`HatchLarvae`, `Pupate`, `EmergeAdult`); file description and `NoctuaState` rewritten; contract "stage-day rule" |

Behavioural changes: none made. Proposed amendments: A-1 to A-3 below.

## Stage 1: coverage report

Heuristic scan of the four in-scope headers (a declaration is covered if it
has a trailing comment or an adjacent preceding comment): `Noctua.h` 390
declarations, 37 without their own comment after this package, all trivial
getters (e.g. `LifetimeEggs()`, `DevelopmentProgress()`, `Stage()`),
override declarations documented at the base (`WinterStage()`), or members
of a documented group; `Noctua_Population_Manager.h` 175, 16, all trivial
event-count getters or the second member of a documented group;
`Lepidoptera_Adult.h` 8, 1 (constructor parameter line);
`NoctuaParasitoidComposition.h` 26, 9 (copy control, trivial accessors and the constructor declarations, documented at their class).
Every `NOCTUA_*` key has its own `///` comment (114/114). Functions in
unnamed namespaces in the `.cpp` files are commented; whether Doxygen shows
them depends on the Stage 2 configuration (`EXTRACT_ANON_NSPACES`).

## Questions and decisions (decision ledger)

| Identifier | Question or discrepancy | Evidence | Recommendation / author decision | Affected files |
|---|---|---|---|---|
| Q-MX6-1 | **Decided (user, 5 Dec 2026, L-246): yes, A-1 done in SD-1 commit A.** Should the compiled-in biological constants become documented Cfg keys (defaults unchanged), as the user decided for Eristalis (Q-MX2-4, MX-3)? | Constants table above (about 18 groups: development curves and cutoffs, Eq. 8 tuples, winter day, pupal bands, egg budget and beta shapes, cultivation list, host-habitat list, 7-day window, 23 °C reference) | Recommendation: yes, as amendment A-1 (byte-identical; physical constants, the fixed scales of the formal model, numerical guards and output constants stay in code) | `Noctua.cpp`, `Noctua.h`, manager |
| Q-MX6-2 | **Decided (user, 22 Dec 2026, MIDox session): as recommended.** Which run configuration does the paper name? The compiled defaults create no founders and write no output; the calibration ran the scenario without the parasitoid (health scenario `Noctua-noparasitoid`), with founders near equilibrium density | `noctua_ordinary.cfg` (21 biology keys equal the compiled defaults, checked mechanically; parasitoid on, `PARASITOID_NOCTUA_EGGS_PER_HOST` 5 against compiled 1); `tools/health/health.py` | Recommendation: biology = compiled defaults; run options = `Noctua/tests/noctua_ordinary.cfg` with `NOCTUA_WITH_PARASITOIDS` false (the configuration of the calibration runs), named in the paper; the parasitoid described as an optional composition with its own configuration; calibration founding cited only as provenance | Stage 3 |
| Q-MX6-3 | **Decided (user, 5 Dec 2026, L-246): fix it, in all four species; done in SD-1 commit B (stage-day rule, below).** A new stage created by a change of stage (hatchling larvae, a new pupa, a new female) takes a full day in its new stage on the same calendar day, so on that day the animal meets two days of daily mortality (old and new stage; soil moisture only once) and one extra day of development, while the old stage's overshoot is dropped. Intended? | Scheduler: `Population_Manager::RunStepMethods()` repeats passes until all are done; new animals are pushed with step not done; contracts ("The hatchlings step the same day"; `IndividualDevelopmentRate`) | Recommendation: keep it, and describe it in the paper as an implementation property: the calibration was done with it, and a change shifts every transition by about a day (amendment A-3, not recommended) | `Noctua.h` (documented) |
| Q-MX6-4 | **Decided (user, 5 Dec 2026, L-246): remove; A-2 done in SD-1 commit A.** Code with no reader: accessors `AdultEggBudget::EggsCommitted()`, `AdultSchedule::PermissionDay()`, `PendingBatch()`, `BatchOffsets()`, `Noctua_Population_Manager::SeventhInstarEntries()` (no caller in the source tree or tests); an empty anonymous namespace before `Noctua_Female::SetParameterValues()`; a second `extern` declaration of `g_generator` in `Noctua.cpp` | Reference search over `Noctua/`, `PopulationCouplings/`, `BatchALMaSS/`, `Pollinator/`, `Parasitoids/`, `Noctua/tests/` | Recommendation: remove in amendment A-2 (byte-identical), as Eristalis Q-MX2-3. Keep `ReadAdultDaylengthHours()` (read by a runtime contract) | `Noctua.h/.cpp`, manager header |
| Q-MX6-5 | **Decided (user, 22 Dec 2026): scope as recommended; the comment pass on `Pollinator_ImmaturePesticide` done (`69bcf99e`, comment-only PASS).** Doxygen input scope for Stage 2 (when it starts) | Noctua uses `Lepidoptera_Adult`, `Pollinator_Adult`, `Pollinator_FlowerPatches`, `Pollinator_ImmaturePesticide`, the three core helpers, the composition and (optionally) the parasitoid library | Recommendation: the four Noctua files, the composition, `Lepidoptera_Adult`, the three Pollinator files used, `Pollinator_ImmaturePesticide` and the three core helpers; a comments-only pass on `Pollinator_ImmaturePesticide` before Stage 2 (it has not had one); exclude the parasitoid library and the framework (cite them) | Stage 2 |
| Q-MX6-6 | Licence, co-authors, funding of the release | Repository `LICENSE` (BSD-style, 2017); Eristalis: BSD 3-Clause, no co-authors (Q-MX2-5); the formal model has a second author (L. B. Pettersson) | User to decide: BSD 3-Clause as Eristalis is recommended; co-authors to be stated by the user (no default assumed) | Stage 3-4 |
| Q-MX6-7 (rechecked 22 Dec 2026 against the Noctua calibration paper v12, Box 03 Noctua, and the project records) | Open references in the code comments | **Settled by v12's reference list:** Novák & Spitzer (1971) J. Res. Lepid. 10: 181-184 (year 1971, as in the code); Singh (1956) MSc thesis, Univ. Nottingham; Madge (1962) Entomol. Exp. Appl. 5: 261-269. **No longer cited in the code:** the Frontiers in Insect Science 2023 item and Larsen (1943) (removed with the aestivation activity key, NO-95). **Details in the project records (sensitivity supplement, noctua_log NO-32, NO-49/50):** Fantinou et al. (1998) Environ. Entomol. 27: 53-58; Oku (1984) Appl. Entomol. Zool. 19: 483-490 (both read as abstracts); Taylor & Carter (1961) Trans. R. Entomol. Soc. Lond. 113: 369-386 via Dreyer et al. (2018) J. Exp. Biol. 221: jeb179218 (Dreyer read in full); Jørgensen (1978) Z. angew. Ent. 86: 76-81; Broad et al. (2015) J. Hym. Res. 46: 115-125. **Supplied by the user (22 Dec 2026):** Steiner A (2000) Noctua pronuba [Leps-L mailing list post, 6 September 2000]. https://mailman.yale.edu/pipermail/leps-l/2000-September/001712.html [accessed 22 December 2026] (Axel Steiner, State Museum of Natural History, Stuttgart; not peer-reviewed; long days 16-17 h delay ovary development, moths first fly and feed then become largely inactive; short days 8-14 h trigger ovary development, laying about 3-4 weeks after the start of short days; the code's comment at `Noctua.cpp` 2684-2686 matches and implies no calendar date). The post summarises the primary sources Novák I, Spitzer K (1975) Adult dormancy in some species of the genus Noctua (Lepidoptera, Noctuidae) in Central Europe. Acta Entomologica Bohemoslovaca 72: 215-221 (cited as "cf." at `Noctua.cpp` 2712; a different paper from the 1971 one) and Cayrol RA (1972) Noctuidae. In: Balachowski AS (Ed.) Entomologie appliquée à l'agriculture, Tome 2, Lépidoptères. Masson, Paris. Hinz R (1985) Über die Lebensweise von Amblyteles armatorius (Forster, 1771). Entomofauna 6(8): 73-77. Cabello T (1989) Natural enemies of noctuid pests (Lep., Noctuidae) on alfalfa, corn, cotton and soybean crops in southern Spain. Journal of Applied Entomology 108: 80-88. **None left open.** | Closed: the Stage 3 parameter appendix uses v12's references and these | Stage 3 references |
| Q-MX6-8 | **Decided (user, 22 Dec 2026): accepted.** Approve the comment corrections in shared files (C-22, C-23) | They correct statements no longer true for any species; no other species' meaning changed | Recommendation: accept | `Pollinator/` |
| Q-MX6-9 | **Decided (user, 22 Dec 2026): keep all four as they are; state them in the paper's limitations or parameter notes.** Smaller items to confirm as documented, not changed: (a) the Eq. 19 time coefficient k = 4 per h was anchored to the old 100 m radius (MXD-N09); (b) the 0.1 g nightly meal is set in two keys and the 594 J pool by hand from four others (MXD-N23); (c) `NOCTUA_ADULT_LIFESPAN_MIN_DAYS` is a float truncated to whole nights (MXD-N22); (d) Noctua's normal, gamma and uniform-integer draws use `g_generator` directly, so under `G_RNG_MODE 1` they bypass the keyed per-animal streams (MXD-N21; mode 0, the default, is used in every Noctua run) | Code at the keys and draws | Recommendation: keep all four as they are (calibration closed; no run uses `G_RNG_MODE 1`); state them in the paper's limitations or parameter notes | none |

## Discrepancy ledger

Observed behaviour versus comments, documents and the formal model, found
in this audit. The formal-model departures themselves are the 45 NOC rows of
`formal_model_deviations.md`; none was added, changed or resolved here.

| ID | Discrepancy | Kind | Status |
|---|---|---|---|
| MXD-N01 | Development header said the larva and pupa use formal Tables 3-4; they use the N-9 and P1-b refits (NOC-30) | stale comment | corrected (C-02) |
| MXD-N02 | Eq. 8 header gave the printed egg tuple as the one used; the code uses the X205 refit (NOC-24) | wrong comment | corrected (C-04) |
| MXD-N03 | Female class description: broken-stick nectar portions after directed random-walk steps (X170), replaced at M5 by the shared patch feeding | stale comment | corrected (C-08) |
| MXD-N04 | `AdultEnergy::perceptionRadiusM` "100, D_min"; 500 m since NO-39 | stale comment | corrected (C-05) |
| MXD-N05 | `Allocation::lifespan_days` "calendar days"; active nights since X205 | stale comment | corrected (C-09) |
| MXD-N06 | Larval `st_Develop()` documented a `Remove (split)` return; a split returns Develop | wrong comment | corrected (C-13) |
| MXD-N07 | Eq. 3 d documented as every larva and prepupa; under the size-asymmetric default it is the surface larvae at least as far developed | stale comment | corrected (C-03) |
| MXD-N08 | `CreateFemale()` drew a "photoperiod threshold"; a release fall since NO-34 | stale comment | corrected (C-19) |
| MXD-N09 | `NOCTUA_PATCH_LEAVE_TIME_COEFFICIENT` anchored to moves of up to 100 m (the radius before NO-39); not re-derived for 500 m | provenance | documented (C-18); Q-MX6-9a |
| MXD-N10 | `NOCTUA_LARVAL_DENSITY_FORM` comment named alpha 0.000194 as the refit in use (1.28e-3 since NO-85) | stale comment | corrected (C-16) |
| MXD-N11 | `NOCTUA_MOISTURE_PREPUPAE`, `_PUPAE` referred to the larval key for X27 values it no longer holds | stale comment | corrected (C-16) |
| MXD-N12 | Three keys shared another key's comment (no comment of their own) | missing comment | corrected (C-17) |
| MXD-N13 | `noctua_ordinary.cfg` sets `PARASITOID_NOCTUA_EGGS_PER_HOST` 5 (compiled default 1) and says the values "start from the Pieris primary's"; the other compiled parasitoid defaults are the library's reference values | baseline definition | documented (C-24); Q-MX6-2 |
| MXD-N14 | `Lepidoptera_Adult` described a lifespan mechanism it does not have | stale comment (shared) | corrected (C-22) |
| MXD-N15 | `Pollinator::EnergyParameters` pointed only to the Eristalis and Scripta keys (Eristalis MXD-16) | stale comment (shared) | corrected (C-23) |
| MXD-N16 | A successor stage takes a full day on the day of its creation (two days of daily mortality, one extra day of development; the completed stage's overshoot dropped) | observed behaviour (scheduler) | resolved: SD-1 commit B (stage-day rule; C-31); Q-MX6-3 |
| MXD-N17 | About 18 groups of compiled-in biological constants are invisible to configuration and to the parameter appendix | parameter provenance | resolved: A-1, SD-1 commit A (C-27, C-28) |
| MXD-N18 | Accessors with no reader, an empty namespace, a duplicate `extern` | inactive code | resolved: A-2, SD-1 commit A (C-29) |
| MXD-N19 | `docs/species/noctua_calibration_midox.md` (sections 1 and 8) gives the formal model DOI as fmj.6.138726; the correct DOI is fmj.6.165232 (as `docs/CalibrationInfo/calibration_log.md` already notes) | calibration document | for the lead (not in the source scope) |
| MXD-N20 | The S1 light-capture ring of each female is filled by the output routine, so only when the phenology output is on; no behaviour reads it | observed behaviour (output only) | documented (C-21) |
| MXD-N21 | Draws from `std::` distributions on `g_generator` bypass the keyed streams of `G_RNG_MODE 1` | observed behaviour | documented; Q-MX6-9d |
| MXD-N22 | `NOCTUA_ADULT_LIFESPAN_MIN_DAYS` is a float key truncated to an integer | key type | documented (C-18); Q-MX6-9c |
| MXD-N23 | The 0.1 g nightly meal is in `NOCTUA_NECTAR_DAILY_MAX_MG` (100 mg solution) and in `NOCTUA_GUT_VOLUME_UL` (86.3 µL); `NOCTUA_SHORT_TERM_POOL_J` 594 J is derived by hand from gut volume, density, sugar fraction and sugar energy; changing one does not change the others | derived values held as keys | documented (C-11); Q-MX6-9b |
| MXD-N24 | Compiled run-option defaults run no animals (`NOCTUA_START_NUMBER` 0) | baseline definition | Q-MX6-2 |
| MXD-N25 | Female `st_Develop()` return did not list pesticide death | incomplete comment | corrected (C-10) |
| MXD-N26 | `Noctua/Noctua.h` `IsHostElement` (27 types) includes woody types (hedges, copses, young forest) under "herbaceous vegetation" | formal-model departure already in the register | NOC-22 (no change) |

## Proposed behavioural amendments (for the user to approve)

None is made in this package. Each would reopen Stage 1 (a controlled
amendment, as MX-3 to MX-5 for Eristalis).

| ID | Current behaviour | Intended change | Evidence | Consequence | Test |
|---|---|---|---|---|---|
| A-1 (Q-MX6-1) | Biological constants compiled in (table above) | Each becomes a documented Cfg key in `Noctua.cpp`, copied by `SetParameterValues()`, default equal to the constant, checked at start-up | Charter rule 7; Eristalis precedent (MX-3) | No output change; about 35 new keys in the appendix; configuration files may change them | Clean build, CTest 11/11, inventory re-extracted, Noctua scenarios byte-identical to `GDK-L217` |
| A-2 (Q-MX6-4) | Five accessors with no reader; empty namespace; duplicate `extern` | Removed | Reference search (Q-MX6-4) | None (no reader) | Build, CTest, scenarios byte-identical |
| A-3 (Q-MX6-3) | A successor stage runs a full day on the day it is created | A successor created during the day's passes waits for the next day (created already stepped, as laid eggs) | Scheduler behaviour; contracts | Every transition shifts by about one day; outputs change; the calibration (NO-85, NO-86) would need re-checking | Contracts on development timing; full re-run of the confirmation patterns. **Not recommended** |

## Claims ledger

Not started (Stage 3). The calibration record's limitations (section 7 of
`noctua_calibration_midox.md`) are calibration provenance and are not
implementation claims of this MIDox.

## Stage 1 handover evidence

Developer check, Slurm job 11511960 (5 December 2026), on `w/mx6`
`5c31e52`, all in `ALMaSS_debug/out/health/MX-6/` (job script
`build_test_compare.sbatch`, log `check_11511960.log`):

- **Build:** clean full build (new build directory), GCC 15.3.0, CMake
  4.4.4, RelWithDebInfo: no error, 33 warnings, none in `Noctua/`,
  `Pollinator/` or the Noctua composition (the same count as the Eristalis
  checks MX-2 to MX-5). Executable sha256 `93147ee3…`
  (`bin/almass_cmd`); reference `GDK-L217` executable `e55a0a27…`.
- **Tests:** CTest 11/11 passed (including `noctua_runtime_contracts`, which
  builds the manager from the code defaults, and the two architecture
  contracts).
- **Comment-only check:** `tools/midox/midox_comment_only_check.py 22b51bc`:
  identical code tokens in all nine changed source files, RESULT: PASS.
- **Register:** `tools/check_deviation_register.py`: 173 rows, 351 code
  tags, 0 problems.
- **Identity:** the three ordinary Noctua fixed-seed scenarios of
  `tools/baseline/record.ps1` (Noctua with the parasitoid, Noctua without it,
  Noctua-timing; seed 42, one run each; 20.4, 27.4 and 2.3 min) with the
  annotated executable (`runs_candidate/manifest.tsv`), compared with
  `compare.ps1` against the reference `GDK-L217`: "All outputs identical to
  the reference" (only the executable differs; no configuration or input
  warning). The phenology, parasitoid, timing, farm-event and log files are
  byte-identical, so the comment changes and NO-91 (the only Noctua code
  change since `GDK-L217`) leave the output unchanged.
- **Other species:** not rerun. The shared files changed only in comments
  (`Pollinator_Adult.h`, `Lepidoptera_Adult.h/.cpp`; code tokens identical,
  which is the evidence for Eristalis, Scripta and Pieris; the Pieris
  references of `GDK-L217` are in any case out of date after PI-51 to PI-54).

## Controlled amendments

Package SD-1 (`w/sd1`; user decisions of 5 December 2026, lead log L-246).
Write-up: `docs/species/sd1_stage_day.md`.

**A-1 (Q-MX6-1) and A-2 (Q-MX6-4), SD-1 commit A, byte-identical.** 23 new
keys, defaults equal to the former constants (inventory re-extracted: 164
keys, 137 `NOCTUA_*` + 27 `PARASITOID_NOCTUA_*`; every key has its `///`
comment, units and role): `NOCTUA_EGG_DEVELOPMENT_LRF`,
`NOCTUA_LARVAL_DEVELOPMENT_LRF`, `NOCTUA_PUPAL_DEVELOPMENT_LRF` (the egg
default is the printed tuple as single precision widened exactly, as the
compiled float literals were), `NOCTUA_EGG_DEVELOPMENT_CUTOFF_C`,
`NOCTUA_LARVAL_DEVELOPMENT_CUTOFF_C`, `NOCTUA_PUPAL_DEVELOPMENT_CUTOFF_C`,
`NOCTUA_EGG_THERMAL_SURVIVAL`, `NOCTUA_LARVAL_THERMAL_SURVIVAL`,
`NOCTUA_WINTER_ONSET_DAY`, `NOCTUA_PUPAL_MORTALITY_BAND_EDGES_C`,
`NOCTUA_CULTIVATION_OPERATIONS` (16 FarmToDo codes),
`NOCTUA_HOST_ELEMENT_TYPES` (27 element types; `IsHostElement` is no longer
`constexpr`), `NOCTUA_WATER_CELL_SEARCH_RADIUS_M`,
`NOCTUA_AESTIVATION_WINDOW_DAYS`, `NOCTUA_LIFETIME_EGGS_MIN`, `_MAX`,
`NOCTUA_LIFETIME_EGGS_BETA`, `NOCTUA_BATCH_EGGS_MIN`, `_MAX` (at most 1,000,
the binomial limit), `NOCTUA_SINGLE_BATCH_BELOW_EGGS`, `NOCTUA_BATCHES_MIN`,
`_MAX`, `NOCTUA_RESTING_POWER_REFERENCE_C`. Kept in code by design: seven
instars (the `LarvalStage` enumeration), the dusk hour (a definition), the
shared 900 s energy step, numerical guards. A-2 removed
`AdultEggBudget::EggsCommitted()`, `AdultSchedule::PermissionDay()`,
`PendingBatch()`, `BatchOffsets()`,
`Noctua_Population_Manager::SeventhInstarEntries()`, the empty anonymous
namespace and the repeated `extern g_generator`. Evidence (Slurm job
11516149, `ALMaSS_debug/out/health/SD-1/checkA_11516149.log`): build clean
(33 warnings, none in `Noctua/`), CTest 11/11, register 0 problems; Noctua,
Noctua-noparasitoid, Noctua-timing (seed 42) compared with `GDK-L217`:
"All outputs identical to the reference"; Noctua-pesticide against
`GDK-L217-pest`: also identical. `docs/papers/params/noctua.*`
regenerated (164 keys).

**A-3 (Q-MX6-3), SD-1 commit B, outputs change by design.** Stage-day rule
for the four species (rows NOC-46, ERI-50, PIE-28, SCR-41): a successor
created by a change of stage is created already stepped and first acts the
next day; the unused share of the completion day is carried to its first
developing day. For Noctua: larvae from a hatching batch and the pupa from
a prepupa (carried), the female from a pupa (nothing to carry). Replaces the
behaviour documented as MXD-N16 (C-01, C-06, C-12 rewritten). The calibration
(NO-85, NO-86) needs a recheck (SD-1 write-up).

## Final release

- GitHub repository: https://github.com/TheALMaSS/noctua-midox
- Documentation site: https://thealmass.github.io/noctua-midox/
- Release tag and URL: v1.0.0, https://github.com/TheALMaSS/noctua-midox/releases/tag/v1.0.0
- Zenodo DOI: issued when the release is archived; see the Zenodo record and the paper
- Released source: ALMaSS commit `d1f934abc22439e530f6903c36d82ff3cd7b4743`; model code identical to `calib-release-1` (`0bd0801b`), comments only
- Journal files: with the journal; the paper is not part of this release

## Stage 3: stale comments found while drafting the paper (22 December 2026)

The Stage 3 draft follows the code. The comments below disagree with the code or the register. They are not fixed. Fixing them is comment-only, but they lie in files in the accepted Noctua Doxygen scope, so a fix needs the user's approval and a Doxygen iteration 05.

| Place | Comment says | Code / register says |
|---|---|---|
| Noctua.h:1622-1624 | her first night is the night of her emergence | `EmergeAdult` marks her stepped; she first acts the next step |
| Noctua.cpp:1244-1249 | Finland 16-20 days late (NO-59) | register NOC-41: 5-13 days (SD-2) |
| Noctua.cpp:2820 | beta mean about 1,390 eggs | 75 + 1605 x 15.55/20 = about 1,323 |
| Noctua.cpp:2936, 2941 | perception radius calibration range 300-1,000 m; "Calibrated against S1 (NO-39)" | v12 Table 3: calibrated over 100-1,000 m |
| Noctua.cpp:870, 121, 282 | "provisional" values | register and v12: no Noctua value is provisional; kept as implemented |
| Noctua.cpp:3009-3010 | adult threshold model decays the burden before its test | Pollinator_Adult.cpp:118-123 tests first, then decays |
| Noctua.cpp:1462 | multiplier drawn once per stage | drawn once for instar 7 and the prepupa together |
| Noctua.cpp:2965 vs Pollinator_Adult.h:318 | Eristalis formal model Eq. 19 on p. 34 vs p. 35 | to check against the formal model |
| NoctuaParasitoidComposition.cpp:22-23 | other values start equal to the Pieris primary's | `ConfiguredParameters` uses the library RoleDefaults and 15.5 h |
| Jorgensen 1978 citation in code | volume 86 | Crossref: Z. angew. Entomol. 87: 76-81 |
| Pollinator_Adult.h:374-376, 385-394, 588-590, 719-722; ActivityEligibility.h:27, 67-69; Pollinator_Adult.h:159-163; Pollinator_ImmaturePesticide.h:12-14 | shared-component comments on which species use the laying state, clock and immature pesticide component | reported by the drafting agent; not yet checked by the lead |

## Stage 2 iteration 05 (23 December 2026)

Purpose: the stale comments listed above, fixed at the user's request (comment only), commit `370540b5`. Five files: Noctua.h, Noctua.cpp, NoctuaParasitoidComposition.cpp, Pollinator_Adult.h, Pollinator_ImmaturePesticide.h. `midox_comment_only_check.py` PASS; register 182 rows, 407 tags, 0 problems.

Not changed, after checking: the Jørgensen volume (no volume in any code comment); ActivityEligibility.h's list of callers (Pieris does call it); the "Calibrated against S1" note on the perception radius (correct: v12 Table 3).

Job 14328616 on cn-1045 (2 min 22 s), Doxygen 1.18.0, output `ALMaSS_debug/out/midox/noctua_iter05`: 295 HTML pages, 33,113 local references, 0 broken files or anchors; one justified warning (as iteration 04); ZIP `Noctua_MIDox_Doxygen_Return_05.zip`, sha256 starts `38803b2211c57542`. Local copy the local copy of iteration 05. The 103 links of the paper draft resolve. Paper line references remapped to the new line numbers.

Acceptance: PASS (user, 23 December 2026).

The shared headers also appear in the Eristalis, Scripta and Pieris Doxygen sites; their accepted returns predate these comment changes and will be regenerated at Stage 4.

Doxygen iteration 06 (Slurm job 14389708, source e760ab85, rebuilt after the register update and the regenerated parameter pages): 33,113 local references, 0 broken files, 0 broken anchors, 2 justified warnings. RESULT: PASS. Package Noctua_MIDox_Doxygen_Return_06.zip (sha256 fc1f6a841d560f4f...). All 103 Doxygen links of the Stage 3 paper resolve in it. Acceptance: PASS (user, 23 December 2026); it supersedes the earlier package of record.

Doxygen iteration 07 (Slurm job 14428151, source d1f934ab, rebuilt after the NOC-33 wording change): 33,113 local references, 0 broken files, 0 broken anchors, 1 justified warning. RESULT: PASS. Package Noctua_MIDox_Doxygen_Return_07.zip (sha256 1d46974dff482497...). Acceptance: PASS (user, 24 December 2026); it supersedes iteration 06 as the package of record.

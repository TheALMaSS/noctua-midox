# MIDox stage acceptance record: ALMaSS *Noctua pronuba*

From `docs/MIDoxInstructions/templates/MIDox_Stage_Acceptance_Record.md`
(package v2.2). Stage 1 accepted by the user (PASS, 8 December 2026); Stage 2
accepted by the user (PASS, 22 December 2026); Stages 3-4: see the end of this file. Details,
ledgers and questions: `MIDox_Process_Record.md`.

## Baseline

- Model and version: ALMaSS *Noctua pronuba* model (`SIMULATION_SPECIES=28`), version at the frozen commit below (Noctua calibration closed at the NO-85 defaults, L-243)
- Source tag, commit or archive hash: frozen baseline `22b51bc` (`lead/health-run`); annotated Stage 1 source `5c31e52` (`w/mx6`, comments only; code commits `52ba8a3`, `5c31e52`)
- Included source scope: `Noctua/Noctua.h/.cpp`, `Noctua/Noctua_Population_Manager.h/.cpp`, `PopulationCouplings/NoctuaParasitoidComposition.h/.cpp`, `Pollinator/Lepidoptera_Adult.h/.cpp`; shared files checked and one stale pointer corrected in `Pollinator/Pollinator_Adult.h` (Doxygen scope: question Q-MX6-5)
- Formal Model: Topping & Pettersson (2025), FESMJ 6: e165232, https://doi.org/10.3897/fmj.6.165232
- Documented configuration baseline: compiled declaration defaults of the biology keys at `22b51bc`; run-option configuration to be named (Q-MX6-2)
- Calibration/testing role: provenance only (values cite their N, NO, Q-NO and L records); calibration methods and results belong to the companion paper
- Licence: repository `LICENSE` BSD-style (2017, C. J. Topping); release licence BSD (Q-MX6-6, L-295)
- Author/developer responsible for compilation: the lead (worker W-MIDox), acting as developer on GenomeDK (L-168); acceptance by the user

## Stage 1: source documentation

- [x] Source inventory complete (process record: files, entities, states; 141 Cfg declarations in `midox/Stage1_Cfg_Inventory.csv`, extracted by `tools/midox/noctua_cfg_inventory.py`; about 18 groups of compiled-in constants; inputs, outputs, side effects)
- [x] Important classes, methods, states and configuration declarations documented (new file descriptions for the four Noctua files, the composition and `Lepidoptera_Adult`; every `NOCTUA_*` key has its own comment, 114/114; coverage scan: the remaining uncommented declarations are trivial getters, overrides or grouped members)
- [x] Scheduling, state transitions, random draws and side effects traced (`Noctua.h` file description; `Noctua_Female` `st_` methods; `Noctua_Population_Manager` class description and `DoFirst()`)
- [ ] Author questions resolved or logged — logged (Q-MX6-1 to Q-MX6-9), not yet resolved
- [x] Behavioural changes separately approved and tested — none made; three proposed (A-1 to A-3) for the user's decision
- [ ] Diff and change report reviewed — change report C-01 to C-26 ready for the user's review
- [x] Complete amended source compiled successfully — clean full build of `5c31e52` (GCC 15.3.0, CMake 4.4.4, RelWithDebInfo), no error; 33 compiler warnings, none in `Noctua/`, `Pollinator/` or the composition
- [x] Relevant tests passed or limitations recorded — CTest 11/11 passed (including `noctua_runtime_contracts`); comment-only check PASS (nine files); the three Noctua fixed-seed scenarios (Noctua, Noctua-noparasitoid, Noctua-timing) give outputs identical to the reference `GDK-L217` (`compare.ps1`: "All outputs identical to the reference"); `tools/check_deviation_register.py`: 0 problems

Evidence and date: 5 December 2026. Slurm job 11511960, log `ALMaSS_debug/out/health/MX-6/check_11511960.log` (job script `build_test_compare.sbatch`); annotated executable `ALMaSS_debug/out/health/MX-6/bin/almass_cmd` (sha256 `93147ee3…`); candidate manifest `ALMaSS_debug/out/health/MX-6/runs_candidate/manifest.tsv`; reference `docs/model_refactoring/baselines/GDK-L217.manifest.tsv`.

Decision: **PASS** (user, 8 December 2026; lead log L-294). Note: since this check the Noctua code changed by user decision (A-1 and A-2, and the stage-day rule, all in SD-1, L-247; Noctua rechecked in SD-2). Stage 2 starts from a new frozen baseline that includes those changes, and its comment pass covers the changed lines.

## Stage 2: Doxygen

MIDox session, 22 December 2026 (user decisions MXP-1, MXP-7, Q-MX6-2, -5,
-8, -9). Lead: this session (user, 22 December 2026).

Baseline and preparation:

- [x] New frozen baseline (MXP-1): `cjt_refactor_sp`; code identical to `calib-release-1` (`0bd0801b`) in every model file (comment-only check; the only token difference in the tree is the one-off sensitivity tool `tools/sensitivity/oneoff/sa12_release_dates.cpp`, not model code). Doxygen source `c31ec949` (`midox/main`, merged into `cjt_refactor_sp`)
- [x] Comment pass on code changed since Stage 1 (`22b51bc`): Doxygen undocumented-entity check of the whole scope, each gap sorted by `git blame`; new-code gaps fixed (`da7f0a00`: `HatchLarvae()`, `Pupate()` parameters); no stale comments for SD-1, A-1/A-2, NO-95, NO-97
- [x] `Pollinator/Pollinator_ImmaturePesticide.h/.cpp` comment pass (Q-MX6-5; `69bcf99e`)
- [x] Cfg inventory re-extracted on the baseline: 163 keys (the NO-97 SD key and two parasitoid-library keys added since Stage 1)
- [x] Build and CTest of the baseline source (job 14283285, source `fcdaf2bc`): clean full build, 33 compiler warnings (as before, none in the scope), CTest 11/11. Later commits to `c31ec949` change comments, documents and tools only (comment-only check PASS)
- [x] `tools/check_deviation_register.py`: 182 rows, 397 code tags, 0 problems

Doxygen:

- Scope (Q-MX6-5): `Noctua/Noctua.h/.cpp`, `Noctua/Noctua_Population_Manager.h/.cpp`, `PopulationCouplings/NoctuaParasitoidComposition.h/.cpp`, `Pollinator/Lepidoptera_Adult.h/.cpp`, `Pollinator/Pollinator_Adult.h/.cpp`, `Pollinator/Pollinator_FlowerPatches.h/.cpp`, `Pollinator/Pollinator_ImmaturePesticide.h/.cpp`, `core/code/common/ActivityEligibility`, `ThermalPerformance`, `DailyMortality`; the parasitoid library and the ALMaSS framework cited, not included; tests excluded
- Documented configuration (Q-MX6-2): compiled defaults of the biology keys; run options `Noctua/tests/noctua_ordinary.cfg` with `NOCTUA_WITH_PARASITOIDS` false (its 21 biology keys equal the compiled defaults, checked)

- [x] Front-page source and Doxyfile retained: `docs/papers/noctua/doxygen/` (`mainpage.md`, `Doxyfile`, generated `pages/noctua_parameters.md` and `pages/noctua_deviations.md`, `run_doxygen.sh`, `warning_justifications.txt`); tools in `tools/midox/` (made species-general: `midox_species.py`, `midox_doxygen_pages.py`, `run_midox_doxygen.sh`; Eristalis output unchanged)
- [x] Clean author-run build returned: iteration 03 (job 14283518), output directory deleted and recreated by the helper; return ZIP `Noctua_MIDox_Doxygen_Return_03.zip` (sha256 `1053ad1d9389f4fe…`)
- [x] Tool versions and source identifier recorded (`versions.txt`): Doxygen 1.18.0, Graphviz 14.1.2, Python 3.9.25, AlmaLinux 9.9, bash 5.1.8; source `c31ec949` (clean)
- [x] Required pages and search render: 295 HTML pages, 1,752 SVG diagrams, search index; parameter page renders all 163 keys as table rows, deviation page all 46 NOC rows as sections (rendering check)
- [x] Source-level references pass: 165 `@ref` and 57 anchors checked against the in-scope source before generation
- [x] Generated file and anchor links pass: 33,110 local references, 0 broken files, 0 broken anchors, 0 expected terms missing
- [x] Warnings resolved or justified: iteration 01, 5 unjustified (two partly documented functions, older code; fixed comment-only) and 6 broken anchors (below); iteration 03, 0 in the documented files; 1 left, a framework header outside the scope, justified in `warning_justifications.txt`
- [x] Post-build repairs deterministic and documented: the qindex repair (48 links, 5 anchors, 0 unresolved), and a new source-line repair (`midox_repair_source_lines.py`) for a Doxygen 1.18.0 defect reproduced on a two-file test case: the definition link of the `std::array` static member `Noctua_Female::m_LifetimeEggsBetaShapes` (`Noctua.cpp:3110`) is written to line 3110 of the header's source page, which has 1,947 lines. 6 links rewritten to the `.cpp` source line, 0 unresolved; a code change does not help (`= {}` gives the same defect)
- [x] User inspection of the generated HTML (copy for the user: the local copy of iteration 03; on GenomeDK `ALMaSS_debug/out/midox/noctua/html`)

Evidence and date: 22 December 2026. `ALMaSS_debug/out/midox/noctua/` (HTML,
logs, `link_check_report.txt`, `index_link_repair.log`,
`source_line_repair.log`, `versions.txt`, return ZIP); Slurm logs
`ALMaSS_debug/out/midox/logs/noctua_s2_*.out` (iteration 01: 14283377,
02: 14283502, 03: 14283518); build `ALMaSS_debug/out/midox/baseline_build/`.

Decision: **PASS** (user, 22 December 2026, on iteration 03 at `c31ec949`; MIDox decision log MXP-10).

Iteration 04 (job 14300825, source `0aa65961`, clean): rebuilt after the PASS for one main-page change only, the full author affiliation (user, 22 December 2026). All checks as iteration 03 (33,110 references, 0 broken; 48 qindex links, 6 source-line links repaired; 1 justified warning). Return ZIP `Noctua_MIDox_Doxygen_Return_04.zip` (sha256 `b2536f18fb686d2f…`); this is the package of record.

Iteration 05 (job 14328616, source `370540b5`): rebuilt after comment-only corrections of stale comments found while drafting the Stage 3 paper (Noctua and shared Pollinator headers; comment-only check PASS; register 0 problems). 295 pages, 33,113 references, 0 broken; 1 justified warning. Return ZIP `Noctua_MIDox_Doxygen_Return_05.zip` (sha256 `38803b2211c57542…`). Decision: **PASS** (user, 23 December 2026; MIDox decision log MXP-20). This is now the package of record.

## Stage 3: paper and repository inputs

The paper was drafted from the accepted source and site on 23 and 24 December 2026
and is in preparation for *Agricultural and Environmental Modelling*.

## Stage 4: publication and archive

The release package was prepared on 30 December 2026.

## Outstanding items

| Item | Owner | Required before | Status |
|---|---|---|---|
| Q-MX6-1 compiled-in constants as Cfg keys (amendment A-1) | user | Stage 2 | answered yes (L-246); done in SD-1 (L-247) |
| Q-MX6-2 run configuration named for the run options | user | Stage 3 | answered (MXP-8): defaults + `noctua_ordinary.cfg`, `NOCTUA_WITH_PARASITOIDS` false |
| Q-MX6-3 same-day full step of a new stage | user | Stage 3 | answered: fix it (L-246); stage-day rule in SD-1 (L-247) |
| Q-MX6-4 code with no reader (amendment A-2) | user | Stage 2 | answered: remove (L-246); done in SD-1 (L-247) |
| Q-MX6-5 Doxygen input scope; comment pass on `Pollinator_ImmaturePesticide` | user | Stage 2 | answered (MXP-8): recommended scope + pass; done (`69bcf99e`, `41d357f7`) |
| Q-MX6-6 licence, co-authors, funding | user | Stage 3 | answered (L-295): BSD; no co-authors; PollinERA, grant agreement No. 101135005 (`docs/papers/funding_statement.md`) |
| Q-MX6-7 open references | user | Stage 3 | closed (v12 references plus the four supplied by the user, 22 Dec 2026) |
| Q-MX6-8 shared-file comment corrections | user | Stage 2 | answered (MXP-8): accepted |
| Q-MX6-9 small items kept as documented | user | Stage 3 | answered (MXP-8): keep all four; state them in the paper |
| MXD-N19 wrong formal-model DOI in the calibration record | lead | calibration paper | open |
| Public URLs, release tag, DOI | user | Stage 4 | in progress |

Doxygen iteration 06 (Slurm job 14389708, source e760ab85, rebuilt after the register update and the regenerated parameter pages): 33,113 local references, 0 broken files, 0 broken anchors, 2 justified warnings. RESULT: PASS. Package Noctua_MIDox_Doxygen_Return_06.zip (sha256 fc1f6a841d560f4f...). All 103 Doxygen links of the Stage 3 paper resolve in it. Acceptance: PASS (user, 23 December 2026); it supersedes the earlier package of record.

Doxygen iteration 07 (Slurm job 14428151, source d1f934ab, rebuilt after the NOC-33 wording change): 33,113 local references, 0 broken files, 0 broken anchors, 1 justified warning. RESULT: PASS. Package Noctua_MIDox_Doxygen_Return_07.zip (sha256 1d46974dff482497...). Acceptance: PASS (user, 24 December 2026); it supersedes iteration 06 as the package of record.

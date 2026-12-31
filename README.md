# ALMaSS *Noctua pronuba* model: implementation documentation (MIDox)

This repository documents the C++ implementation of the ALMaSS individual-based model of the large yellow underwing
moth *Noctua pronuba*, after calibration. It holds the commented source of the model, the technical documentation
generated from it with Doxygen, the complete parameter tables, the register of departures from the Formal Model, and
the records and tools of the documentation work. It is an implementation record, not a stand-alone ALMaSS program:
the complete source and the run data are in the calibration archive named below.

- **Online documentation:** https://thealmass.github.io/noctua-midox/
- **Archived release:** v1.0.0, https://doi.org/10.5281/zenodo.25823909
- **Documented source:** ALMaSS commit `d1f934ab` (`SOURCE_COMMIT.txt`). The model code is identical to release
  `calib-release-1` (commit `0bd0801b`), used in the calibration; only comments differ.
- **Complete source, build environment and run data:** Topping CJ, Duan X (2026) ALMaSS calibration of four insect
  models: code, inputs and scored results. Zenodo. https://doi.org/10.5281/zenodo.25591410
- **Formal Model:** Topping CJ, Pettersson LB (2025) The Formal Model for *Noctua pronuba* (Lepidoptera, Noctuidae)
  representing a typical agricultural-landscape night-flying moth species for pesticide risk assessment. Food and
  Ecological Systems Modelling Journal 6: e165232. https://doi.org/10.3897/fmj.6.165232
- **Paper:** the MIDox paper is in preparation for *Agricultural and Environmental Modelling*.

The default values of the pesticide parameters are placeholders. Species-specific values are needed before the model
is used in pesticide risk assessment.

## Contents

Files keep their paths in the ALMaSS source tree, because the paper cites them by path and line.

| Path | Contents |
|:---|:---|
| `Noctua/` | The model and its population manager; `tests/` holds the run configurations and the contract tests |
| `Pollinator/`, `core/code/common/` | General ALMaSS components used by the model |
| `PopulationCouplings/` | The optional parasitoid coupling (off in the documented run) |
| `BatchALMaSS/ALMaSS_CmdLine.cpp` | The program entry point, which declares two of the run options |
| `CAGs/` | Pesticide input file of the model (not read in the documented run) |
| `environment/` | The conda-forge build environment (`almass-env.yml`, exact versions in `almass-env.lock.txt`) |
| `docs/papers/noctua/midox/` | Parameter tables (`Appendix_Parameters.md`, `.csv`) and the key inventory: 163 keys |
| `docs/model_refactoring/formal_model_deviations.md` | Register of departures from the Formal Models; this model has the rows NOC-01 to NOC-46 |
| `docs/papers/noctua/` | MIDox process record and stage acceptance record |
| `docs/papers/noctua/doxygen/` | Doxygen configuration, front page and generated pages |
| `tools/` | Scripts that generate and check the documentation |
| `site/` | The accepted Doxygen site; open `site/index.html` to read it offline |
| `evidence/` | Tool versions and link-check report of the accepted site |

The register also lists the rows of the other ALMaSS insect models, because the general components carry tags of
several species.

## Building and running the model

Linux. From the calibration archive, unzip `almass_calibration_code.zip` and `almass_calibration_inputs.zip`, then:

```sh
conda env create -f code/almass-env.yml -n almass
conda activate almass
tar -xzf code/ALMaSS_all_calib-release-1.tar.gz
cd ALMaSS_all_calib-release-1
cp -r <this repository>/{Noctua,Pollinator,PopulationCouplings,core,BatchALMaSS} .   # commented source; optional
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DBUILD_IMGUI_GUI=OFF
cmake --build build
```

The documented run is `Noctua/tests/noctua_ordinary.cfg` with `NOCTUA_WITH_PARASITOIDS` changed to `false`: landscape
DK_ID300, three years, 100 founders, fixed random seed 42. Copy the file to a new folder that holds a link or copy
named `DK` of `inputs/runtime/DK`, and start it there:

```sh
OMP_NUM_THREADS=1 <build folder>/almass_cmd noctua_ordinary.cfg errors.txt
```

It took 35 to 38 minutes and 6.0 GB of memory on one thread of an AMD EPYC processor.

## Rebuilding the documentation

With Doxygen 1.18.0, Graphviz and Python 3.9 or later on the path:

```sh
docs/papers/noctua/doxygen/run_doxygen.sh
```

The script checks the references, builds the site in `doxygen_output/noctua/html` and checks all local links. The
published `site/` is the build accepted by the author on 24 December 2026 (Doxygen 1.18.0, Graphviz 14.1.2), in which
one sentence of the front page, on where the source is published, was completed for the release.

Three tools need the complete ALMaSS source tree or its git history and do not run on this repository alone:
`tools/check_deviation_register.py`, `tools/midox/midox_comment_only_check.py` and
`tools/midox/midox_parameter_appendix.py`.

## Citation

Topping CJ (2026) Implementation documentation (MIDox) of the ALMaSS Noctua pronuba model, version 1.0.0. Zenodo.
https://doi.org/10.5281/zenodo.25823909 (see also `CITATION.cff`).

## Funding

PollinERA receives funding from the European Union's Horizon Europe Research and Innovation Programme under grant
agreement No. 101135005. Views and opinions expressed are those of the author(s) only and do not necessarily reflect
those of the European Union (EU) or the European Research Executive Agency (REA). Neither the EU nor REA can be held
responsible for them.

## Licence

BSD 3-Clause, as ALMaSS (`LICENSE`), except `CAGs/noctua_ecags_dk_20260728.json`, which is under
[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/) as in the calibration archive. The JavaScript files in
`site/` that come with Doxygen keep their own licences.

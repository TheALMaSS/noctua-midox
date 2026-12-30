#!/bin/bash
# Noctua MIDox, Stage 2: generate the Doxygen HTML and check it.
#
# Usage: docs/papers/noctua/doxygen/run_doxygen.sh [OUT] [ITERATION]
# A wrapper of tools/midox/run_midox_doxygen.sh noctua (see there; generalised
# from this script, MX-5, on 22 December 2026). On GenomeDK run it on a
# compute node (sbatch or srun), not the login node.
exec "$(cd "$(dirname "$0")/../../../.." && pwd)/tools/midox/run_midox_doxygen.sh" noctua "$@"

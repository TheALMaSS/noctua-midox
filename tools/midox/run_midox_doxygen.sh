#!/bin/bash
# MIDox Stage 2 for one species: generate the Doxygen HTML and check it.
#
# Usage: tools/midox/run_midox_doxygen.sh SPECIES [OUT] [ITERATION]
#   SPECIES    a name in tools/midox/midox_species.py (eristalis, noctua);
#              its files are in docs/papers/SPECIES/doxygen/ (Doxyfile,
#              mainpage.md, pages/, warning_justifications.txt).
#   OUT        output directory, outside the repository (default
#              doxygen_output/SPECIES under the repository root);
#              it is deleted and recreated, so no stale page survives.
#   ITERATION  Stage 2 iteration number for the return ZIP (default 01).
# On GenomeDK run it on a compute node (sbatch or srun), not the login node.
# Needs doxygen and dot on PATH (or in the environment named by DOXYGEN_ENV)
# and python3.
#
# Steps: (1) generated pages are current; (2) source-level @ref check;
# (3) clean output; (4) doxygen; (5) deterministic qindex-link repair
# (Doxygen 1.18.0 defect, as in the Osmia worked example) and source-line
# link repair (midox_repair_source_lines.py, another 1.18.0 defect); (6) generated
# pages fully rendered (every key a table row, every register row a
# section); link, anchor, expected-term and warning check; (7) versions,
# source id and the return ZIP. The last line printed is RESULT: PASS or
# RESULT: FAIL.
# Generalised from docs/papers/eristalis/doxygen/run_doxygen.sh (MX-5) for
# the Noctua Stage 2 (22 December 2026); the Eristalis steps are unchanged.
set -uo pipefail
SPECIES="${1:?usage: run_midox_doxygen.sh SPECIES [OUT] [ITERATION]}"
ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
D="docs/papers/$SPECIES/doxygen"
OUT="${2:-$ROOT/doxygen_output/$SPECIES}"
ITER="${3:-01}"
[ -n "${DOXYGEN_ENV:-}" ] && export PATH="$DOXYGEN_ENV/bin:$PATH"
cd "$ROOT"

fail() { echo "ERROR: $1"; echo "RESULT: FAIL"; exit 1; }
[ -f "$D/Doxyfile" ] || fail "no $D/Doxyfile"
LABEL="$(python3 -c "import sys; sys.path.insert(0, 'tools/midox'); import midox_species; print(midox_species.get('$SPECIES')['label'])")" || fail "unknown species $SPECIES"

SRC_ID="$(head -c 8 SOURCE_COMMIT.txt)"
export MIDOX_SOURCE_ID="source $SRC_ID"
export MIDOX_OUT="$OUT"

python3 tools/midox/midox_doxygen_pages.py --species "$SPECIES" --check || fail "generated pages are stale"
python3 tools/midox/midox_check_source_refs.py "$SPECIES" || fail "source-level reference check"

rm -rf "$OUT"
mkdir -p "$OUT"
{
  echo "species: $LABEL"
  echo "source: $SRC_ID ($(head -n 1 SOURCE_COMMIT.txt), ALMaSS source commit)"
  echo "doxygen: $(doxygen --version)"
  echo "graphviz: $(dot -V 2>&1)"
  echo "python: $(python3 --version 2>&1)"
  echo "os: $(uname -srm); $(grep PRETTY_NAME /etc/os-release 2>/dev/null | cut -d= -f2)"
  echo "shell: bash $BASH_VERSION"
  echo "host: $(hostname); date: $(date -u +%Y-%m-%dT%H:%M:%SZ)"
} > "$OUT/versions.txt"
cat "$OUT/versions.txt"

stdbuf -oL -eL doxygen "$D/Doxyfile" > "$OUT/doxygen_run.log" 2>&1 || fail "doxygen exited non-zero (see doxygen_run.log)"
echo "Doxygen warning lines: $(grep -c . "$OUT/doxygen_warnings.log" || true)"

python3 tools/midox/midox_repair_index_links.py "$OUT/html" "$LABEL"; REPAIR=$?
python3 tools/midox/midox_repair_source_lines.py "$OUT/html" "$LABEL"; LINES=$?
python3 tools/midox/midox_doxygen_pages.py --species "$SPECIES" --check-html "$OUT/html"; PAGES=$?
python3 tools/midox/midox_verify_html.py "$OUT" "$D/warning_justifications.txt" "$SPECIES"; VERIFY=$?

# Return package: HTML, logs, inputs used, helper scripts, versions.
PKG="$OUT/return_inputs"
mkdir -p "$PKG/tools"
cp "$D/Doxyfile" "$D/mainpage.md" "$D/warning_justifications.txt" "$D/run_doxygen.sh" "$PKG/"
cp -r "$D/pages" "$PKG/"
cp tools/midox/run_midox_doxygen.sh tools/midox/midox_species.py tools/midox/midox_doxygen_pages.py \
   tools/midox/midox_check_source_refs.py tools/midox/midox_repair_index_links.py \
   tools/midox/midox_verify_html.py tools/midox/midox_repair_source_lines.py "$PKG/tools/"
ZIP="$OUT/${LABEL}_MIDox_Doxygen_Return_${ITER}.zip"
( cd "$OUT" && python3 -c "
import os, sys, zipfile
z = zipfile.ZipFile(sys.argv[1], 'w', zipfile.ZIP_DEFLATED)
for top in ['html', 'return_inputs']:
    for d, _, fs in os.walk(top):
        for f in sorted(fs):
            z.write(os.path.join(d, f))
for f in ['doxygen_run.log', 'doxygen_warnings.log', 'index_link_repair.log', 'source_line_repair.log',
          'link_check_report.txt', 'versions.txt', sys.argv[2] + '_midox.tag']:
    if os.path.exists(f):
        z.write(f)
z.close()
" "$(basename "$ZIP")" "$SPECIES" ) || fail "ZIP"
echo "Return package: $ZIP"

if [ $REPAIR -ne 0 ] || [ $LINES -ne 0 ] || [ $PAGES -ne 0 ] || [ $VERIFY -ne 0 ]; then echo "RESULT: FAIL"; exit 1; fi
echo "RESULT: PASS"

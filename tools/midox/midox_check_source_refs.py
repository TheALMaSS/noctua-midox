#!/usr/bin/env python3
"""Check the hand-written and generated Doxygen references before generation.

Adapted from the Collembola MIDox (XD/collembola-midox/tools/
check_doxygen_source_links.py). Run from the repository root:
    python3 tools/midox/midox_check_source_refs.py [SPECIES]
(SPECIES from midox_species.py, default eristalis.)
Checks every `@ref` in the species' MIDox pages against the in-scope source
(read from the Doxyfile INPUT list): a page or anchor defined in the pages,
a file in the input, a type (class, struct, enum) declared in the input, a
member that appears as a call or declaration in the input, or a global
variable declared in the input. No predicted .html filenames are used.
"""

from __future__ import annotations

import os
import re
import sys
from pathlib import Path

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import midox_species

DOXYFILE = Path(midox_species.get(sys.argv[1] if len(sys.argv) > 1 else "eristalis")["doxyfile"])


def input_files() -> list[Path]:
    text = DOXYFILE.read_text(encoding="utf-8")
    match = re.search(r"^INPUT\s*=\s*((?:.*\\\n)*.*)$", text, re.MULTILINE)
    if not match:
        sys.exit("INPUT not found in Doxyfile")
    return [Path(item) for item in match.group(1).replace("\\\n", " ").split()]


def main() -> int:
    files = input_files()
    missing = [str(path) for path in files if not path.is_file()]
    if missing:
        print("ERROR: missing input files: " + ", ".join(missing))
        return 1
    pages = [path for path in files if path.suffix == ".md"]
    sources = [path for path in files if path.suffix in {".h", ".cpp"}]
    page_text = "\n".join(path.read_text(encoding="utf-8") for path in pages)
    source = "\n".join(path.read_text(encoding="utf-8-sig", errors="replace") for path in sources)
    file_names = {path.name for path in sources}

    failures: list[str] = []
    if "](@ref" in page_text:
        failures.append("Markdown/Doxygen hybrid link syntax")
    anchors = re.findall(r"@anchor\s+([A-Za-z_][A-Za-z0-9_]*)", page_text)
    anchors += re.findall(r"\{#([A-Za-z_][A-Za-z0-9_]*)\}", page_text)
    duplicates = sorted({name for name in anchors if anchors.count(name) > 1})
    if duplicates:
        failures.append("duplicate anchors: " + ", ".join(duplicates))

    references = re.findall(r"@ref\s+([^\s\"]+)", page_text)
    for reference in references:
        if reference in anchors or reference in file_names:
            continue
        parts = reference.split("::")
        name = parts[-1]
        if len(parts) == 1:
            if re.search(rf"\b(?:class|struct|enum(?:\s+class)?)\s+{re.escape(name)}\b", source):
                continue
            if re.search(rf"^\s*(?:static\s+)?Cfg\w+\s+{re.escape(name)}\s*\(", source, re.MULTILINE):
                continue
            failures.append(f"unrecognised reference: {reference}")
            continue
        scope = parts[-2]
        anonymous = re.fullmatch(r"anonymous_namespace\{(.+)\}", scope)
        if anonymous:
            if anonymous.group(1) not in file_names:
                failures.append(f"anonymous namespace of a file outside the input: {reference}")
            elif not re.search(rf"\b{re.escape(name)}\b", source):
                failures.append(f"unrecognised member: {reference}")
            continue
        if not re.search(rf"\b(?:class|struct|enum(?:\s+class)?|namespace)\s+{re.escape(scope)}\b", source):
            failures.append(f"unrecognised scope: {reference}")
            continue
        if not re.search(rf"\b{re.escape(name)}\b", source):
            failures.append(f"unrecognised member: {reference}")

    print(f"Checked {len(anchors)} anchors and {len(references)} Doxygen references "
          f"in {len(pages)} pages against {len(sources)} source files.")
    if failures:
        for failure in failures:
            print(f"ERROR: {failure}")
        print("RESULT: FAIL")
        return 1
    print("Source-level Doxygen reference checks passed.")
    print("RESULT: PASS")
    return 0


if __name__ == "__main__":
    sys.exit(main())

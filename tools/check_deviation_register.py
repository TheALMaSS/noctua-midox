"""Check the register of deviations from the formal models against the code.

Charter refactor plan R0.5 (user decision D17, X182; created X194). Standard
library only.

The register is docs/model_refactoring/formal_model_deviations.md: one
Markdown table per species, columns ID | Formal model item | Formal model
says | Code does | Kind | Status | Handoff | Code. The code marks each
deviation with a comment holding the same ID, e.g.

    // Deviation SCR-07: Eq. 49 held within the fitted range (X175).

Checks:
  1. every ID is well formed (ERI/NOC/PIE/PAR/SCR-nn) and appears in only
     one row;
  2. every tag in the source has a row;
  3. every row that is not resolved names a file (in backticks in the Code
     column) that exists and holds the row's tag;
  4. a resolved row has no tag left anywhere in the source.

Exit code 0 when all checks pass, 1 otherwise (each problem is printed).

Usage: python tools/check_deviation_register.py [repository root]
"""
import os
import re
import sys

ID_PATTERN = r"(?:ERI|NOC|PIE|PAR|SCR)-\d{2,}"
TAG = re.compile(r"Deviation\s+(" + ID_PATTERN + r")\b")
ROW_ID = re.compile(r"^" + ID_PATTERN + r"$")
REGISTER = os.path.join("docs", "model_refactoring", "formal_model_deviations.md")
SOURCE_SUFFIXES = (".h", ".hpp", ".cpp", ".c")
SKIPPED_DIRECTORIES = {".git", "out", "docs", "lib", "build", ".vs"}


def read_rows(path):
    """Return the register rows as dictionaries keyed by column name."""
    rows = []
    header = None
    with open(path, encoding="utf-8") as handle:
        for number, line in enumerate(handle, 1):
            line = line.strip()
            if not line.startswith("|"):
                header = None
                continue
            cells = [cell.strip() for cell in line.strip("|").split("|")]
            if cells and cells[0] == "ID":
                header = cells
                continue
            if header is None or set(cells[0]) <= set("-: "):
                continue
            row = dict(zip(header, cells))
            row["_line"] = number
            rows.append(row)
    return rows


def find_tags(root):
    """Return {ID: [(relative path, line number), ...]} for every code tag."""
    tags = {}
    for directory, subdirectories, files in os.walk(root):
        subdirectories[:] = [d for d in subdirectories if d not in SKIPPED_DIRECTORIES]
        for name in files:
            if not name.endswith(SOURCE_SUFFIXES):
                continue
            path = os.path.join(directory, name)
            relative = os.path.relpath(path, root).replace(os.sep, "/")
            with open(path, encoding="utf-8", errors="replace") as handle:
                for number, line in enumerate(handle, 1):
                    for match in TAG.finditer(line):
                        tags.setdefault(match.group(1), []).append((relative, number))
    return tags


def main():
    root = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else
                           os.path.join(os.path.dirname(__file__), ".."))
    register = os.path.join(root, REGISTER)
    problems = []
    rows = read_rows(register)
    tags = find_tags(root)

    seen = {}
    for row in rows:
        identifier = row.get("ID", "")
        where = f"{REGISTER}:{row['_line']}"
        if not ROW_ID.match(identifier):
            problems.append(f"{where}: malformed ID '{identifier}'")
            continue
        if identifier in seen:
            problems.append(f"{where}: {identifier} also in row at line {seen[identifier]}")
        seen[identifier] = row["_line"]
        resolved = row.get("Status", "").strip("* ").lower().startswith("resolved")
        if resolved:
            for path, number in tags.get(identifier, []):
                problems.append(f"{path}:{number}: tag {identifier} left in code, but its row is resolved")
            continue
        files = re.findall(r"`([^`]+\.(?:h|hpp|cpp|c))`", row.get("Code", ""))
        if not files:
            problems.append(f"{where}: {identifier} names no source file in the Code column")
        for name in files:
            if not os.path.isfile(os.path.join(root, name)):
                problems.append(f"{where}: {identifier} names missing file {name}")
            elif not any(path == name for path, _ in tags.get(identifier, [])):
                problems.append(f"{where}: {identifier} has no 'Deviation {identifier}' tag in {name}")

    for identifier, places in sorted(tags.items()):
        if identifier not in seen:
            for path, number in places:
                problems.append(f"{path}:{number}: tag {identifier} has no row in the register")

    for problem in problems:
        print(problem)
    print(f"{len(rows)} register rows, {sum(len(p) for p in tags.values())} code tags, "
          f"{len(problems)} problems")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())

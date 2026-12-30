#!/usr/bin/env python3
"""Repair Doxygen source-line links that point into the wrong file.

Usage: midox_repair_source_lines.py HTML_DIR [LABEL]

Doxygen 1.18.0 defect (found in the Noctua Stage 2, 22 December 2026, and
reproduced on a two-file test case): the "Definition at line N" link of a
static data member of template type (std::array) defined in a .cpp file
names the line in the *header's* source page, X_8h_source.html#lN, where
line N does not exist. The line is the definition line in the paired
X_8cpp_source.html.

A link is rewritten only when all of these hold, so nothing else is touched:
  - it points to a *_8h_source.html page (or, inside such a page, to its
    own #lNNNNN) and that anchor is missing there;
  - the paired *_8cpp_source.html page exists and has that anchor;
  - the text of that .cpp line contains "::" (a qualified definition).
Every rewritten link and every link left unresolved is listed in
HTML_DIR/../source_line_repair.log. Exit 1 if a missing header anchor could
not be repaired under these rules.
"""
from __future__ import annotations

import html
import re
import sys
from pathlib import Path

LINK = re.compile(r'href="([^"#]*?)([A-Za-z0-9_]+)_8h_source\.html#(l\d+)"')
# The same link inside a header's own source page (tooltips) is a bare #lNNNNN.
SELF = re.compile(r'href="#(l\d+)"')


def anchors_and_lines(page: Path) -> tuple[set[str], dict[str, str]]:
    text = page.read_text(encoding="utf-8", errors="replace")
    anchors = set(re.findall(r'(?:id|name)="(l\d+)"', text))
    lines: dict[str, str] = {}
    for m in re.finditer(r'<div class="line"><a id="(l\d+)" name="l\d+"></a>(.*?)</div>', text):
        lines[m.group(1)] = html.unescape(re.sub(r"<[^>]+>", "", m.group(2)))
    return anchors, lines


def main() -> int:
    root = Path(sys.argv[1] if len(sys.argv) > 1 else "html").resolve()
    label = sys.argv[2] if len(sys.argv) > 2 else "MIDox"
    cache: dict[Path, tuple[set[str], dict[str, str]]] = {}

    def info(page: Path) -> tuple[set[str], dict[str, str]]:
        if page not in cache:
            cache[page] = anchors_and_lines(page) if page.is_file() else (set(), {})
        return cache[page]

    repaired: list[str] = []
    unresolved: list[str] = []
    for page in sorted(root.rglob("*.html")):
        text = page.read_text(encoding="utf-8", errors="replace")
        changed = False

        def fix(m: re.Match[str]) -> str:
            nonlocal changed
            prefix, stem, anchor = m.groups()
            header = (page.parent / f"{prefix}{stem}_8h_source.html").resolve()
            if anchor in info(header)[0]:
                return m.group(0)
            source = (page.parent / f"{prefix}{stem}_8cpp_source.html").resolve()
            src_anchors, src_lines = info(source)
            where = f"{page.relative_to(root)} -> {prefix}{stem}_8h_source.html#{anchor}"
            if anchor in src_anchors and "::" in src_lines.get(anchor, ""):
                changed = True
                repaired.append(f"{where} => {stem}_8cpp_source.html#{anchor}: {src_lines[anchor].strip()}")
                return f'href="{prefix}{stem}_8cpp_source.html#{anchor}"'
            unresolved.append(where)
            return m.group(0)

        new = LINK.sub(fix, text)
        if page.name.endswith("_8h_source.html"):
            stem = page.name[: -len("_8h_source.html")]

            def fix_self(m: re.Match[str]) -> str:
                full = f'href="{stem}_8h_source.html#{m.group(1)}"'
                result = fix(re.match(LINK, full))
                return m.group(0) if result == full else result

            new = SELF.sub(fix_self, new)
        if changed:
            page.write_text(new, encoding="utf-8")

    lines = [
        f"{label} MIDox Doxygen source-line link repair",
        f"Header source-line links repaired to the .cpp source page: {len(repaired)}",
        f"Missing header source-line anchors left unresolved: {len(unresolved)}",
    ]
    if repaired:
        lines.extend(("", "Repaired:", *(f"- {r}" for r in repaired)))
    if unresolved:
        lines.extend(("", "Unresolved:", *(f"- {u}" for u in unresolved)))
    lines.extend(("", "RESULT: " + ("FAIL" if unresolved else "PASS")))
    (root.parent / "source_line_repair.log").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))
    return 1 if unresolved else 0


if __name__ == "__main__":
    sys.exit(main())

#!/usr/bin/env python3
"""Verify generated Doxygen HTML and report unresolved local links.

Adapted from the Collembola MIDox (XD/collembola-midox/tools/
verify_doxygen_output.py): same link and anchor checks; expected terms and
title per species (midox_species.py). Usage:
midox_verify_html.py OUT [JUSTIFICATIONS] [SPECIES] (OUT: the directory
holding html/ and doxygen_warnings.log; SPECIES default eristalis). Writes
OUT/link_check_report.txt.
"""

from __future__ import annotations

import html
import os
import re
import sys
from html.parser import HTMLParser
from pathlib import Path
from urllib.parse import unquote, urlsplit


sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import midox_species

SPECIES = midox_species.get(sys.argv[3] if len(sys.argv) > 3 else "eristalis")
EXPECTED_TERMS = SPECIES["expected_terms"]


class ReferenceParser(HTMLParser):
    def __init__(self) -> None:
        super().__init__(convert_charrefs=True)
        self.references: list[tuple[str, str]] = []
        self.anchors: set[str] = set()

    def handle_starttag(self, tag: str, attrs: list[tuple[str, str | None]]) -> None:
        values = dict(attrs)
        if values.get("id"):
            self.anchors.add(values["id"] or "")
        if values.get("name"):
            self.anchors.add(values["name"] or "")
        if tag in {"a", "link"} and values.get("href"):
            self.references.append((tag, values["href"] or ""))
        if tag in {"script", "img", "source"} and values.get("src"):
            self.references.append((tag, values["src"] or ""))


def local_target(page: Path, reference: str, html_root: Path) -> tuple[Path, str] | None:
    reference = html.unescape(reference).strip()
    if not reference or reference.startswith(("javascript:", "mailto:", "data:")):
        return None
    parsed = urlsplit(reference)
    if parsed.scheme or parsed.netloc:
        return None
    path_text = unquote(parsed.path)
    if not path_text:
        target = page
    elif path_text.startswith("/"):
        target = html_root / path_text.lstrip("/")
    else:
        target = page.parent / path_text
    return target.resolve(), unquote(parsed.fragment)


def main() -> int:
    root = Path(sys.argv[1] if len(sys.argv) > 1 else "doxygen_output").resolve()
    html_root = root / "html"
    report = root / "link_check_report.txt"
    lines: list[str] = []

    if not (html_root / "index.html").is_file():
        lines.append("FAIL: html/index.html is missing")
        report.parent.mkdir(parents=True, exist_ok=True)
        report.write_text("\n".join(lines) + "\n", encoding="utf-8")
        print(lines[-1])
        return 1

    pages = sorted(html_root.rglob("*.html"))
    parsed_pages: dict[Path, ReferenceParser] = {}
    corpus_parts: list[str] = []
    for page in pages:
        content = page.read_text(encoding="utf-8", errors="replace")
        parser = ReferenceParser()
        parser.feed(content)
        parsed_pages[page.resolve()] = parser
        corpus_parts.append(content)

    broken_files: list[str] = []
    broken_anchors: list[str] = []
    checked_references = 0
    for page, parser in parsed_pages.items():
        for _, reference in parser.references:
            target_info = local_target(page, reference, html_root)
            if target_info is None:
                continue
            checked_references += 1
            target, fragment = target_info
            if not target.exists():
                broken_files.append(f"{page.relative_to(html_root)} -> {reference}")
                continue
            if fragment and target.suffix.lower() in {".html", ".htm"}:
                target_parser = parsed_pages.get(target)
                if target_parser is not None and fragment not in target_parser.anchors:
                    broken_anchors.append(f"{page.relative_to(html_root)} -> {reference}")

    corpus = "\n".join(corpus_parts)
    missing_terms = [term for term in EXPECTED_TERMS if term not in corpus]
    warning_file = root / "doxygen_warnings.log"
    warning_lines: list[str] = []
    if warning_file.exists():
        warning_lines = [line for line in warning_file.read_text(encoding="utf-8", errors="replace").splitlines() if line.strip()]
    # Individually justified warnings (outside the documented scope only):
    # tab-separated regex and reason, from the file named as argument 2.
    justifications: list[tuple[re.Pattern[str], str]] = []
    if len(sys.argv) > 2:
        for raw in Path(sys.argv[2]).read_text(encoding="utf-8").splitlines():
            if raw.strip() and not raw.startswith("#"):
                pattern, reason = raw.split("\t", 1)
                justifications.append((re.compile(pattern), reason))
    justified = [line for line in warning_lines if any(p.search(line) for p, _ in justifications)]
    unjustified = [line for line in warning_lines if line not in justified]
    warning_count = len(unjustified)

    lines.extend(
        (
            f"{SPECIES['label']} MIDox Doxygen link check",
            f"HTML pages: {len(pages)}",
            f"Local references checked: {checked_references}",
            f"Broken file references: {len(broken_files)}",
            f"Broken anchor references: {len(broken_anchors)}",
            f"Expected documentation terms missing: {len(missing_terms)}",
            f"Non-empty Doxygen warning lines: {len(warning_lines)}",
            f"  individually justified (outside the documented scope): {len(justified)}",
            f"  unjustified: {warning_count}",
        )
    )
    for heading, items in (
        ("Broken file references", broken_files),
        ("Broken anchor references", broken_anchors),
        ("Missing expected terms", missing_terms),
        ("Justified warnings", justified),
        ("Unjustified warnings", unjustified),
    ):
        if items:
            lines.extend(("", heading + ":", *(f"- {item}" for item in items)))

    failed = bool(broken_files or broken_anchors or missing_terms or warning_count)
    lines.extend(("", "RESULT: " + ("FAIL" if failed else "PASS")))
    report.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())

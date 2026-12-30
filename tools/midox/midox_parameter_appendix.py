#!/usr/bin/env python3
"""Generate the parameter appendix of a species' MIDox paper (Stage 3).

Usage (from the repository root):
    python3 tools/midox/midox_parameter_appendix.py --species noctua [--check]

Writes, from tracked sources only:
  docs/papers/<species>/midox/Appendix_Parameters.csv   one row per key (machine-readable)
  docs/papers/<species>/midox/Appendix_Parameters.md    the same as the human-readable appendix

Joins two mechanical extractions of the Cfg declarations at the checked-out
commit, and nothing typed by hand:
  - the MIDox key inventory docs/papers/<species>/midox/Stage1_Cfg_Inventory.csv
    (tools/midox/<species>_cfg_inventory.py: exact key, variable, type,
    default, bounds, units, role, the condition under which the key applies,
    deviation tags written at the key, declaration and read sites);
  - the provenance table of docs/papers/tools/param_tables.py, run here on
    HEAD into a temporary directory (status, citations and Formal Model
    references parsed from the declaration comment; status rules in
    docs/papers/tools/README.md).
The two must hold the same keys with the same defaults, or the tool stops.
Counts in the appendix header are computed from the joined rows. With
--check, the files are generated in memory and compared with those on disk.
Written for the Noctua MIDox Stage 3 (22 December 2026).
"""
import argparse, collections, csv, io, os, re, subprocess, sys, tempfile

SPECIES = {
    'noctua': dict(label='Noctua', latin='*Noctua pronuba*', tool_name='Noctua'),
    'eristalis': dict(label='Eristalis', latin='*Eristalis tenax*', tool_name='Eristalis'),
    'scripta': dict(label='Scripta', latin='*Sphaerophoria scripta*', tool_name='Scripta'),
    'pieris': dict(label='Pieris', latin='*Pieris napi*', tool_name='Pieris'),
}
GROUP_ORDER = ['biology', 'artificial prey', 'live prey', 'natural-enemy founders', 'parasitoid', 'primary natural enemy',
               'hyperparasitoid', 'pesticide', 'run option']
GROUP_TITLE = {
    'biology': 'Biology',
    'artificial prey': 'Prey: artificial prey (the default prey source)',
    'live prey': 'Prey: live aphids (SCRIPTA_PREY_SOURCE 1)',
    'parasitoid': 'Optional parasitoid (parasitoid library keys)',
    'natural-enemy founders': 'Natural-enemy founders',
    'primary natural enemy': 'Primary parasitoid',
    'hyperparasitoid': 'Hyperparasitoid',
    'pesticide': 'Pesticide response (pesticide engine on only)',
    'run option': 'Run options (not biology)',
}
STATUS_TEXT = {
    'literature': 'from the literature or the Formal Model',
    'reference': 'from the earlier reference code',
    'provisional': 'provisional',
    'calibrated': 'set by calibration',
    'unknown': 'no source recorded',
}
# Internal record codes are provenance for the project, not for the reader.
CODE = re.compile(r'\b(?:[A-Z]{1,6}-Q?\d+[a-z]?|X\d+[a-z]?|N-\d+|D\d+[a-z]?|L-\d+)\b')


def group_from_applied(applied):
    """Group for an inventory without a group column (Eristalis, Stage 1 form):
    pesticide-engine keys, run options, and biology for the rest."""
    if applied.startswith('conditional') and 'PEST_ENABLE_PESTICIDE_ENGINE' in applied:
        return 'pesticide'
    if applied.startswith('run option'):
        return 'run option'
    return 'biology'


def norm_default(text):
    """Defaults in comparable form: arrays as bracketed lists, quotes dropped."""
    t = ' '.join(text.split())
    m = re.match(r'\d+, std::vector<\w+>\{(.*)\}$', t)
    if m:
        t = '[' + m.group(1) + ']'
    m = re.match(r'\d+, (std::vector<\w+>\(.*\))$', t)
    if m:  # a filled array, e.g. 9, std::vector<double>(9, -1.0)
        t = m.group(1)
    t = re.sub(r' \(n=\d+\)$', '', t).strip('"')
    return t.replace(' ,', ',')


def same_default(a, b):
    a, b = norm_default(a), norm_default(b)
    if a == b:
        return True
    try:
        return abs(eval(a, {}, {}) - float(b)) < 1e-6 * max(1.0, abs(float(b)))
    except Exception:
        return False


def clean_codes(text):
    text = CODE.sub('', text)
    text = re.sub(r'\(\s*[;,\s]*\)', '', text)
    text = re.sub(r'\s*;\s*(;\s*)+', '; ', text)
    text = re.sub(r'[;,]\s*\)', ')', text)
    text = re.sub(r'\s+([;,])', r'\1', text)
    return ' '.join(text.split()).strip(' ;,')


def provenance(sp):
    with tempfile.TemporaryDirectory() as d:
        subprocess.run([sys.executable, 'docs/papers/tools/param_tables.py', '--ref', 'HEAD',
                        '--out', d, '--species', SPECIES[sp]['tool_name']],
                       check=True, stdout=subprocess.DEVNULL)
        path = os.path.join(d, sp + '.csv')
        return {r['key']: r for r in csv.DictReader(open(path, encoding='utf-8'))}


def md_cell(text):
    return ' '.join(str(text).split()).replace('|', '\\|')


def build(sp):
    inv_path = f'docs/papers/{sp}/midox/Stage1_Cfg_Inventory.csv'
    inv = list(csv.DictReader(open(inv_path, encoding='utf-8')))
    prov = provenance(sp)
    keys = [r['key'] for r in inv]
    if len(set(keys)) != len(keys):
        sys.exit('duplicate keys in the inventory')
    missing, extra = set(keys) - set(prov), set(prov) - set(keys)
    if missing or extra:
        sys.exit(f'key sets differ: only inventory {sorted(missing)}; only param_tables {sorted(extra)}')
    bad = [k for k in keys if not same_default(next(r for r in inv if r['key'] == k)['default'],
                                               prov[k]['default'])]
    if bad:
        sys.exit(f'defaults differ: {bad}')
    commit = subprocess.run(['git', 'rev-parse', '--short', 'HEAD'], capture_output=True,
                            text=True, check=True).stdout.strip()
    rows = []
    for r in inv:
        p = prov[r['key']]
        gap = []
        if r['unsupported_flag'] == 'yes':
            gap.append('value has no published source ([Unsupported by literature])')
        if p['status'] == 'unknown':
            gap.append('no source recorded at the declaration')
        rows.append(collections.OrderedDict([
            ('key', r['key']),
            ('variable', r['variable']),
            ('type', r['type']),
            ('default', norm_default(r['default'])),
            ('bounds', r['bounds']),
            ('units', r['units']),
            ('meaning', clean_codes(r['role'])),
            ('group', r.get('group') or group_from_applied(r['applied'])),
            ('applies', r['applied']),
            ('status', p['status']),
            ('sources', clean_codes(p['citations'])),
            ('formal_model', clean_codes(p['formal_model'])),
            ('deviation', r['deviation_tags_at_key']),
            ('declared', r['declared']),
            ('evidence_gap', '; '.join(gap)),
        ]))
    return rows, commit


def to_csv(rows):
    buf = io.StringIO()
    w = csv.DictWriter(buf, fieldnames=list(rows[0].keys()), lineterminator='\n')
    w.writeheader()
    w.writerows(rows)
    return buf.getvalue()


def to_md(sp, rows, commit):
    S = SPECIES[sp]
    n = len(rows)
    status = collections.Counter(r['status'] for r in rows)
    groups = collections.Counter(r['group'] for r in rows)
    unknown = sorted(set(groups) - set(GROUP_ORDER))
    if unknown:
        sys.exit(f'groups not in GROUP_ORDER (keys would be dropped): {unknown}')
    applies = collections.Counter(r['applies'] for r in rows)
    gaps = sum(1 for r in rows if 'published source' in r['evidence_gap'])
    devs = sum(1 for r in rows if r['deviation'])
    out = [
        f'# Appendix: parameters of the ALMaSS {S["latin"]} model',
        '',
        f'Every configuration key of the model, {n} keys, one row each, generated by '
        f'`tools/midox/midox_parameter_appendix.py --species {sp}` from the source at commit '
        f'`{commit}`; do not edit by hand. Machine-readable form: `Appendix_Parameters.csv`.',
        '',
        'The documented baseline is the compiled default of every key; a key set in a '
        "run's configuration file overrides it. **Default** is the declaration default "
        '(arrays in brackets). **Applies** says when the key acts in a run. **Status** '
        'is the provenance of the value as written at its declaration: from the '
        'literature or the Formal Model; from the earlier reference code; set by '
        'calibration (see the companion calibration paper); provisional (a starting or '
        'fitting value without a published source); or no source recorded. **Sources** '
        'are the works named at the declaration; **Formal Model** the equations, tables and '
        'pages named there (parsed from the comment; a page or table number can belong to a cited '
        'source or to the calibration paper rather than the Formal Model); **Deviation** the rows of the deviation register written at '
        'the key. **Evidence gap** is empty unless a gap is recorded. The declaration '
        'comment in the source (and its Doxygen page) is the full account of each key.',
        '',
        '## Counts',
        '',
        '| Group | Keys |',
        '|:---|---:|',
    ]
    for g in GROUP_ORDER:
        if groups.get(g):
            out.append(f'| {GROUP_TITLE[g]} | {groups[g]} |')
    out += ['| **All** | **' + str(n) + '** |', '',
            '| Status | Keys |', '|:---|---:|']
    for s in ['literature', 'reference', 'calibrated', 'provisional', 'unknown']:
        if status.get(s):
            out.append(f'| {STATUS_TEXT[s].capitalize()} | {status[s]} |')
    out += ['', '| Applies | Keys |', '|:---|---:|']
    for a, c in sorted(applies.items(), key=lambda x: -x[1]):
        out.append(f'| {md_cell(a)} | {c} |')
    out += ['', f'Keys whose value has no published source: {gaps}. Keys with a deviation tag '
            f'at the declaration: {devs}.', '']
    for g in GROUP_ORDER:
        sel = [r for r in rows if r['group'] == g]
        if not sel:
            continue
        out += [f'## {GROUP_TITLE[g]} ({len(sel)} keys)', '',
                '| Key | Default | Units | Meaning | Applies | Status | Sources | Formal Model | Deviation | Evidence gap | Declared |',
                '|:---|:---|:---|:---|:---|:---|:---|:---|:---|:---|:---|']
        for r in sel:
            out.append('| ' + ' | '.join([
                f'`{r["key"]}`', f'`{md_cell(r["default"])}`', md_cell(r['units']),
                md_cell(r['meaning']), md_cell(r['applies']), STATUS_TEXT[r['status']],
                md_cell(r['sources']), md_cell(r['formal_model']), md_cell(r['deviation']),
                md_cell(r['evidence_gap']), f'`{r["declared"].split(" ")[0]}`']) + ' |')
        out.append('')
    return '\n'.join(out)


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument('--species', required=True, choices=sorted(SPECIES))
    ap.add_argument('--check', action='store_true')
    a = ap.parse_args(argv)
    rows, commit = build(a.species)
    d = f'docs/papers/{a.species}/midox'
    files = {os.path.join(d, 'Appendix_Parameters.csv'): to_csv(rows),
             os.path.join(d, 'Appendix_Parameters.md'): to_md(a.species, rows, commit)}
    if a.check:
        stale = [p for p, t in files.items()
                 if not os.path.exists(p) or open(p, encoding='utf-8').read() != t
                 and not p.endswith('.md')]
        # The .md header names the commit, so only the CSV is compared exactly.
        print('STALE: ' + ', '.join(stale) if stale else 'Appendix is current.')
        return 1 if stale else 0
    for p, t in files.items():
        with open(p, 'w', encoding='utf-8', newline='\n') as f:
            f.write(t)
        print(f'wrote {p}')
    print(f'{len(rows)} keys; reconciliation: same keys and defaults in both extractions')
    return 0


if __name__ == '__main__':
    sys.exit(main())

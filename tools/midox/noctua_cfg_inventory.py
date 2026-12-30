"""Extract the Noctua Cfg key inventory from the source (MIDox Stage 1/3).

Usage (from the repository root):
    python3 tools/midox/noctua_cfg_inventory.py [--out OUT.csv]

Finds every Cfg declaration whose key names Noctua (NOCTUA_* in Noctua/*.cpp,
PopulationCouplings/NoctuaParasitoidComposition.cpp and
BatchALMaSS/ALMaSS_CmdLine.cpp), with its C++ type, default, bounds,
declaration line, variable, visibility, every `.value()` read in the source
tree, whether a `///` comment precedes it, whether that comment carries
[Unsupported by literature], and the Deviation tags in it. It also lists the
28 PARASITOID_NOCTUA_* keys that Parasitoids::ConfiguredParameters generates
from its prefix (defaults resolved from the constructor call in
NoctuaParasitoidComposition.cpp and RoleDefaults in Parasitoid.h).

The hand-written columns (units, role, applied) come from HAND below; the
machine columns are never edited by hand. Written for MX-6 (Noctua MIDox
Stage 1), after tools/midox/eristalis_cfg_inventory.py (MX-3).
"""
import argparse, csv, glob, os, re

FILES = sorted(glob.glob('Noctua/*.cpp')) + [
    'PopulationCouplings/NoctuaParasitoidComposition.cpp', 'BatchALMaSS/ALMaSS_CmdLine.cpp']
CSV = 'docs/papers/noctua/midox/Stage1_Cfg_Inventory.csv'
FIELDS = ['key', 'group', 'type', 'default', 'bounds', 'units', 'role', 'applied',
          'unsupported_flag', 'deviation_tags_at_key', 'declared', 'variable',
          'visibility', 'value_reads', 'read_count', 'commented']

A = 'active'
P = 'pesticide engine on only'
O0 = 'active; no effect at its default'
HAND = {
    # --- immature mortality ---
    'NOCTUA_EGG_BACKGROUND_MORTALITY': ('probability per day', 'egg background mortality (with Eq. 8)', A),
    'NOCTUA_LARVAL_BASELINE_MORTALITY': ('probability per day', 'Eq. 3 m0, surface instars 1-6', A),
    'NOCTUA_SOIL_STAGE_BASELINE_MORTALITY': ('probability per day', 'Eq. 3 m0, instar 7 and prepupa (NOC-25)', A),
    'NOCTUA_LARVAL_DENSITY_ALPHA': ('per day per (larvae per 100 m²)^beta', 'Eq. 3 alpha', A),
    'NOCTUA_LARVAL_DENSITY_BETA': ('dimensionless', 'Eq. 3 beta', A),
    'NOCTUA_LARVAL_DENSITY_FORM': ('code 0-2', 'daily form of Eq. 3 (NOC-43)', A),
    'NOCTUA_LARVAL_CROWDING_SIZE_ASYMMETRIC': ('switch', 'size-asymmetric Eq. 3 crowding (NOC-45)', A),
    'NOCTUA_LARVAL_COLD_UPPER_C': ('°C (daily mean)', 'cold-period rule threshold (NOC-05); below -100 off', A),
    'NOCTUA_LARVAL_COLD_DAILY_MORTALITY': ('probability per day', 'cold-period larval mortality (NOC-05)', A),
    'NOCTUA_PUPAL_MORTALITY_ABOVE_ZERO': ('probability per day', 'pupal mortality, T > 0 °C (NOC-09)', A),
    'NOCTUA_PUPAL_MORTALITY_0_TO_M5': ('probability per day', 'pupal mortality, -5 < T <= 0 °C', A),
    'NOCTUA_PUPAL_MORTALITY_M5_TO_M10': ('probability per day', 'pupal mortality, -10 < T <= -5 °C', A),
    'NOCTUA_PUPAL_MORTALITY_BELOW_M10': ('probability per day', 'pupal mortality, T <= -10 °C', A),
    'NOCTUA_MOISTURE_MORTALITY': ('switch', 'soil-moisture survival of the immatures (NOC-11)', A),
    'NOCTUA_MOISTURE_LARVAE': ('MPa, MPa, per day, per day', 'eggs and surface larvae: wet edge, dry edge, wet hazard, dry hazard', A),
    'NOCTUA_MOISTURE_PREPUPAE': ('per day, per day', 'prepupal (and soil-stage) wet and dry hazards', A),
    'NOCTUA_SOIL_STAGE_WET_EDGE_MPA': ('MPa of soil suction', 'wet edge of instar 7 and prepupa (0 = off)', A),
    'NOCTUA_MOISTURE_WET_MAX_INSTAR': ('instar number 0-6', 'highest surface instar with wet hazard', O0),
    'NOCTUA_MOISTURE_PUPAE': ('MPa, MPa, per day, per day', 'pupae: wet edge, dry edge, wet hazard, dry hazard', A),
    'NOCTUA_SOIL_SUCTION_SCALE': ('dimensionless', 'scale k on the landscape suction', O0),
    # --- development, cultivation, emergence ---
    'NOCTUA_FEEDING_DEVELOPMENT_FRACTION': ('fraction of total larval development', 'feeding share; instar boundaries (NOC-06)', A),
    # --- MX-6 amendment A-1 (SD-1): compiled-in constants made keys, same defaults ---
    'NOCTUA_EGG_DEVELOPMENT_LRF': ('per day; °C, °C, °C', 'egg LRF development curve (formal Eq. 1, Table 2)', A),
    'NOCTUA_LARVAL_DEVELOPMENT_LRF': ('per day; °C, °C, °C', 'larval LRF development curve (NOC-30, NOC-41)', A),
    'NOCTUA_PUPAL_DEVELOPMENT_LRF': ('per day; °C, °C, °C', 'pupal LRF development curve (NOC-30)', A),
    'NOCTUA_EGG_DEVELOPMENT_CUTOFF_C': ('°C (daily mean)', 'no egg development below', A),
    'NOCTUA_LARVAL_DEVELOPMENT_CUTOFF_C': ('°C (daily mean)', 'no larval development below; feeding day', A),
    'NOCTUA_PUPAL_DEVELOPMENT_CUTOFF_C': ('°C (daily mean)', 'no pupal development below', A),
    'NOCTUA_EGG_THERMAL_SURVIVAL': ('dimensionless; per °C; per °C²', 'Eq. 8 egg tuple (NOC-24)', A),
    'NOCTUA_LARVAL_THERMAL_SURVIVAL': ('dimensionless; per °C; per °C²', 'Eq. 8 larval tuple (NOC-04)', A),
    'NOCTUA_WINTER_ONSET_DAY': ('day in year (0 = 1 Jan)', 'eggs die at the onset of winter (NOC-01)', A),
    'NOCTUA_PUPAL_MORTALITY_BAND_EDGES_C': ('°C (daily mean)', 'pupal mortality band edges (NOC-09)', A),
    'NOCTUA_CULTIVATION_OPERATIONS': ('FarmToDo codes', 'qualifying soil cultivations (NOC-10)', A),
    'NOCTUA_HOST_ELEMENT_TYPES': ('landscape element type codes', 'larval host habitat (NOC-22)', A),
    'NOCTUA_WATER_CELL_SEARCH_RADIUS_M': ('m', 'water-cell soil-moisture search (N-7)', A),
    'NOCTUA_AESTIVATION_WINDOW_DAYS': ('days', 'running mean of the aestivation temperature (NOC-35)', A),
    'NOCTUA_LIFETIME_EGGS_MIN': ('eggs', 'fewest lifetime eggs', A),
    'NOCTUA_LIFETIME_EGGS_MAX': ('eggs', 'most lifetime eggs', A),
    'NOCTUA_LIFETIME_EGGS_BETA': ('dimensionless', 'beta shapes of lifetime eggs', A),
    'NOCTUA_BATCH_EGGS_MIN': ('eggs', 'fewest eggs in a batch', A),
    'NOCTUA_BATCH_EGGS_MAX': ('eggs', 'most eggs in a batch', A),
    'NOCTUA_SINGLE_BATCH_BELOW_EGGS': ('eggs', 'one batch below this lifetime total', A),
    'NOCTUA_BATCHES_MIN': ('batches', 'fewest batches otherwise', A),
    'NOCTUA_BATCHES_MAX': ('batches', 'most batches', A),
    'NOCTUA_RESTING_POWER_REFERENCE_C': ('°C', 'reference temperature of the resting power', A),
    'NOCTUA_PREPUPAL_THRESHOLD_C': ('°C (daily mean)', 'prepupa develops only above (NOC-06)', A),
    'NOCTUA_PREPUPAL_RELEASE_DAYLENGTH_H': ('h of day length', 'prepupal diapause release (NOC-39); 0 off', A),
    'NOCTUA_PREPUPAL_RELEASE_SD_H': ('h', 'individual spread of the release (NOC-39); 0 off', A),
    'NOCTUA_DEVELOPMENT_RATE_SD': ('fraction of mean rate', 'individual development rate, soil stages (NOC-36)', A),
    'NOCTUA_CULTIVATION_MORTALITY': ('probability per qualifying operation', 'soil cultivation kill (NOC-10)', A),
    'NOCTUA_FEMALE_FRACTION': ('probability', 'sex at emergence (NOC-12)', A),
    'NOCTUA_EGG_KILL_TEMPERATURE_C': ('°C (daily minimum)', 'MinT, eggs only (NOC-02)', A),
    'NOCTUA_LARVAL_VEGETATION_REMOVAL_MORTALITY': ('probability per removal', 'harvest/mowing/cutting kill, instars 1-6 (NOC-07)', A),
    'NOCTUA_LARVAL_COHORT_SPLIT_INSTAR': ('instar number 1-7', 'cohort representation (NOC-32)', 'active; representation only'),
    'NOCTUA_PUPATION_PARASITISM_MAX': ('probability', 'upper bound of the yearly parasitism stand-in (NOC-34)', A),
    # --- immature pesticide ---
    'NOCTUA_LARVA_THRESHOLD_BASED_PESTICIDE_RESPONSE': ('switch', 'larval pesticide death rule', P),
    'NOCTUA_PPP_LARVA_PROB': ('probability', 'larval pesticide death probability', P),
    'NOCTUA_PPP_LARVA_THRESHOLD': ('ng per larva', 'larval burden threshold', P),
    'NOCTUA_PPP_LARVA_CONTACT_BODY_SURFACE': ('m²', 'larval contact surface', P),
    'NOCTUA_PPP_LARVA_OVERSPRAY_BODY_SURFACE': ('m²', 'larval overspray surface', P),
    'NOCTUA_PPP_LARVAL_LEAF_INTAKE': ('m² of leaf per larva per day', 'larval leaf-intake route (0 = inactive)', P + '; no effect at its default'),
    'NOCTUA_EGG_THRESHOLD_BASED_PESTICIDE_RESPONSE': ('switch', 'egg pesticide death rule', P),
    'NOCTUA_PPP_EGG_PROB': ('probability', 'egg pesticide death probability', P),
    'NOCTUA_PPP_EGG_THRESHOLD': ('ng per egg', 'egg burden threshold', P),
    'NOCTUA_PPP_EGG_OVERSPRAY_BODY_SURFACE': ('m²', 'egg overspray surface', P),
    'NOCTUA_PUPA_THRESHOLD_BASED_PESTICIDE_RESPONSE': ('switch', 'pupal pesticide death rule', P),
    'NOCTUA_PPP_PUPA_PROB': ('probability', 'pupal pesticide death probability', P),
    'NOCTUA_PPP_PUPA_THRESHOLD': ('ng per pupa', 'pupal burden threshold', P),
    # --- adult timing ---
    'NOCTUA_ADULT_DAILY_MORTALITY': ('probability per day', 'adult background mortality (NOC-15)', A),
    'NOCTUA_PHOTOPERIOD_RELEASE_FALL_MEAN_H': ('h (fall from longest day)', 'mean release fall (NOC-13)', A),
    'NOCTUA_PHOTOPERIOD_RELEASE_FALL_SD_H': ('h', 'SD of the release fall', A),
    'NOCTUA_PHOTOPERIOD_RELEASE_FALL_MIN_H': ('h', 'lower clamp of the release fall', A),
    'NOCTUA_PHOTOPERIOD_RELEASE_FALL_MAX_H': ('h', 'upper clamp of the release fall', A),
    'NOCTUA_AESTIVATION_TEMPERATURE_C': ('°C (7-day mean)', 'summer rest threshold (NOC-35)', A),
    'NOCTUA_AESTIVATION_TEMPERATURE_SD_C': ('°C', 'SD of the individual summer rest threshold (NOC-35, NO-97)', A),
    'NOCTUA_AESTIVATION_RESTING_FACTOR': ('fraction of resting power', 'aestivation cost (NOC-35)', A),
    'NOCTUA_AESTIVATION_COST_MAX_TEMPERATURE_C': ('°C', 'cap of the aestivation cost temperature (NOC-35)', A),
    'NOCTUA_ADULT_LIFESPAN_MIN_DAYS': ('active nights (truncated to integer)', 'lifespan minimum (NOC-15)', A),
    'NOCTUA_ADULT_LIFESPAN_MEAN_DAYS': ('active nights', 'lifespan Gaussian mean', A),
    'NOCTUA_ADULT_LIFESPAN_SD_DAYS': ('active nights', 'lifespan Gaussian SD', A),
    'NOCTUA_MATURATION_DELAY_DAYS': ('calendar days', 'permission to maturity (NOC-14)', A),
    'NOCTUA_LAYING_WINDOW_DAYS': ('days', 'batch spacing window (NOC-14)', A),
    'NOCTUA_FLIGHT_MIN_TEMPERATURE_C': ('°C (hourly)', 'night flight gate (NOC-16)', A),
    'NOCTUA_FLIGHT_MAX_RAIN_MM_PER_H': ('mm/h', 'night flight gate (NOC-16)', A),
    'NOCTUA_FLIGHT_MAX_WIND_M_PER_S': ('m/s', 'night flight gate (NOC-16)', A),
    # --- adult movement and energy ---
    'NOCTUA_DISPERSAL_MIN_M': ('m', 'D_min of the nightly cap (NOC-19)', A),
    'NOCTUA_DISPERSAL_MAX_M': ('m', 'D_max of the nightly cap (NOC-19)', A),
    'NOCTUA_DISPERSAL_SIGMA_FRACTION': ('fraction of D_max - D_min', 'sigma of the half-normal (NOC-19)', A),
    'NOCTUA_NECTAR_DAILY_MAX_MG': ('mg of nectar solution', 'nightly sugar cap (x sugar fraction)', A),
    'NOCTUA_ADULT_MASS_MG': ('mg', 'adult mass (shared base; no allometry computed in code)', A),
    'NOCTUA_FLIGHT_POWER_W': ('W', 'flight power (NOC-17)', A),
    'NOCTUA_FLIGHT_SPEED_M_PER_S': ('m/s', 'flight speed (flight time per distance)', A),
    'NOCTUA_RESTING_POWER_W_AT_23C': ('W', 'resting power at 23 °C', A),
    'NOCTUA_RESTING_Q10': ('dimensionless', 'Q10 of the resting power', A),
    'NOCTUA_GUT_VOLUME_UL': ('µL', 'nectar crop volume', A),
    'NOCTUA_GUT_TURNOVER_H': ('h', 'crop passage time', A),
    'NOCTUA_NECTAR_DENSITY_MG_PER_UL': ('mg/µL', 'nectar solution density', A),
    'NOCTUA_NECTAR_SUGAR_FRACTION': ('mass fraction', 'nectar sugar fraction', A),
    'NOCTUA_SUGAR_ENERGY_J_PER_MG': ('J/mg', 'energy of sugar', A),
    'NOCTUA_SHORT_TERM_POOL_J': ('J', 'short-term pool capacity', A),
    'NOCTUA_FAT_RESERVE_J': ('J', 'fat at emergence and capacity', A),
    'NOCTUA_RESERVE_STORAGE_EFFICIENCY': ('fraction', 'energy kept when stored as fat', O0),
    'NOCTUA_ENERGY_DEFICIT_TOLERANCE_J': ('J', 'starvation tolerance', A),
    'NOCTUA_FEEDING_TIME_FRACTION': ('fraction of open hours', 'feeding time per night', A),
    'NOCTUA_PERCEPTION_RADIUS_M': ('m', 'patch choice range (NOC-18)', A),
    'NOCTUA_PATCH_CHOICE_DISTANCE_OFFSET': ('m', 'patch weight offset', A),
    'NOCTUA_PATCH_CHOICE_DISTANCE_EXPONENT': ('dimensionless', 'patch weight exponent', A),
    'NOCTUA_FLOWER_COMPETITION': ('fraction', 'unreachable share of standing nectar (NOC-33)', O0),
    'NOCTUA_PATCH_LEAVE_BASE_PROBABILITY': ('probability', 'Eq. 19 p0', O0),
    'NOCTUA_PATCH_LEAVE_TIME_COEFFICIENT': ('per hour', 'Eq. 19 k', A),
    'NOCTUA_PATCH_LEAVE_REFERENCE_DENSITY': ('mg sugar per m²', 'Eq. 19 F_ref', A),
    'NOCTUA_LAYING_SITE_FULL_AREA_M2': ('m²', 'A of the laying-site choice (NOC-22)', A),
    # --- adult pesticide ---
    'NOCTUA_PPP_PROB': ('probability per day', 'adult threshold-model death probability', P),
    'NOCTUA_PPP_THRESHOLD': ('g per adult', 'adult burden threshold', P),
    'NOCTUA_PPP_DECAY_RATE': ('fraction kept per day', 'burden breakdown (all stages)', P),
    'NOCTUA_PPP_OVERSPRAY_CHANCE': ('probability per day', 'adult overspray chance', P),
    'NOCTUA_PPP_ABSORPTION_RATE_Contact': ('fraction', 'contact absorption (all stages)', P),
    'NOCTUA_PPP_ABSORPTION_RATE_Overspray': ('fraction', 'overspray absorption (all stages)', P),
    'NOCTUA_PPP_OVERSPRAY_BODY_SURFACE': ('m²', 'adult overspray surface', P),
    'NOCTUA_PPP_CONTACT_BODY_SURFACE': ('m²', 'adult contact surface', P),
    'NOCTUA_ADULT_THRESHOLD_BASED_PESTICIDE_RESPONSE': ('switch', 'adult threshold model', P),
    'NOCTUA_ADULT_DAMAGE_BASED_PESTICIDE_RESPONSE': ('switch', 'adult damage (TKTD) model', P),
    'NOCTUA_ADULT_INTAKE_EXPOSURE_ON': ('switch', 'TKTD nectar intake route', P + ' (TKTD)'),
    'NOCTUA_ADULT_TOPICAL_CONTACT_EXPOSURE_ON': ('switch', 'TKTD overspray route', P + ' (TKTD)'),
    'NOCTUA_ADULT_SURFACE_CONTACT_EXPOSURE_ON': ('switch', 'TKTD surface contact route', P + ' (TKTD)'),
    'NOCTUA_TKTD_ECAGS_FILE': ('file path', 'TKTD input table', P + ' (TKTD)'),
    'NOCTUA_TKTD_PARAMETER_SAMPLES_ON': ('switch', 'TKTD posterior samples', P + ' (TKTD)'),
    # --- run options and application ---
    'NOCTUA_START_NUMBER': ('founder prepupae', 'run option: founders', 'run option'),
    'NOCTUA_PHENOLOGY_OUTPUT': ('switch', 'run option: phenology file', 'output only'),
    'NOCTUA_PHENOLOGY_OUTPUT_FILE': ('file name', 'run option: phenology file name', 'output only'),
    'NOCTUA_PARASITOID_FOUNDER_DAY': ('run day', 'parasitoid founding day (NOC-26)', 'parasitoid on only'),
    'NOCTUA_PARASITOID_FOUNDER_FRACTION': ('fraction of attackable larvae', 'parasitoid founding share (NOC-26)', 'parasitoid on only'),
    'NOCTUA_WITH_PARASITOIDS': ('switch', 'application: compose the parasitoid', 'run option'),
    'NOCTUA_SAFETY_STOP_LIVE': ('live objects', 'application: memory safety stop', 'run option'),
}

DECL = re.compile(r'^(?:static\s+)?(Cfg(?:Float|Int|Bool|Str|Array_Int|Array_Double))\s+(cfg_\w+)\s*\(\s*"([^"]+)"\s*,\s*(CFG_\w+)\s*,\s*(.*?)\)\s*;',
                  re.S | re.M)
PARA_INIT = re.compile(r'(\w+)\(p \+ "(\w+)", CFG_CUSTOM, ([^,]+), ([^,]+), ([^)]+)\)')


def split_args(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '{(': depth += 1
        if ch in '})': depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur.strip()); cur = ''
        else:
            cur += ch
    if cur.strip(): out.append(cur.strip())
    return out


def source_files():
    for root, _, files in os.walk('.'):
        if root.startswith(('./out', './docs', './.git', './lib', './.claude')):
            continue
        for f in files:
            if f.endswith(('.cpp', '.h')):
                yield os.path.join(root, f)[2:]


def group_of(key, f):
    if f.startswith('BatchALMaSS') or key in ('NOCTUA_START_NUMBER',) or 'PHENOLOGY_OUTPUT' in key:
        return 'run option'
    if f.startswith('PopulationCouplings'):
        return 'parasitoid'
    if 'PPP' in key or 'PESTICIDE' in key or 'TKTD' in key or 'EXPOSURE_ON' in key:
        return 'pesticide'
    return 'biology'


def parasitoid_rows(texts):
    """The PARASITOID_NOCTUA_* keys generated by Parasitoids::ConfiguredParameters."""
    h = texts['Parasitoids/Parasitoid.h']
    comp = texts['PopulationCouplings/NoctuaParasitoidComposition.cpp']
    m = re.search(r'ConfiguredParameters\s+(cfg_\w+)\("(PARASITOID_NOCTUA_)",\s*([^;]+)\);', comp)
    var, prefix, args = m.group(1), m.group(2), [a.strip() for a in m.group(3).split(',')]
    ctor = dict(zip(['kind', 'maxStage', 'multiplier', 'aestivation', 'diapause', 'emergenceDD'],
                    args + [None] * 6))
    ctor = {k: v for k, v in ctor.items() if v is not None}
    ctor.setdefault('diapause', '15.5'); ctor.setdefault('emergenceDD', '90.0')
    ctor.setdefault('aestivation', '0.0')
    role = {}
    rd = re.search(r'struct RoleDefaults\s*\{(.*?)\};', h, re.S).group(1)
    for mm in re.finditer(r'(int|double)\s+(\w+)\s*=\s*([^;]+);', rd):
        role['fitted.' + mm.group(2)] = mm.group(3).strip()
    decl_line = comp[:m.start()].count('\n') + 1
    rows = []
    for mm in PARA_INIT.finditer(h):
        member, suffix, default, lo, hi = mm.groups()
        default = ctor.get(default.strip(), role.get(default.strip(), default.strip()))
        line = h[:mm.start()].count('\n') + 1
        rows.append(dict(
            key=prefix + suffix, group='parasitoid', type='CfgInt' if member in (
                'hostKind', 'hostMinStage', 'hostMaxStage', 'eggsPerHost', 'preOvipositionDays') else 'CfgFloat',
            default=default, bounds=f'{lo.strip()} to {hi.strip()}',
            units='see Parasitoid.h', role=f'parasitoid {member}', applied='parasitoid on only',
            unsupported_flag='see Parasitoid.h', deviation_tags_at_key='NOC-21',
            declared=f'Parasitoids/Parasitoid.h:{line} (instance PopulationCouplings/NoctuaParasitoidComposition.cpp:{decl_line})',
            variable=f'{var}.{member}', visibility='CFG_CUSTOM',
            value_reads='Parasitoids/Parasitoid.h (ConfiguredParameters::Read)', read_count='1',
            commented='yes'))
    return rows


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default=CSV)
    a = ap.parse_args()
    texts = {f: open(f, encoding='utf-8', errors='replace').read() for f in source_files()}
    rows = []
    for f in FILES:
        text = texts[f]
        lines = text.split('\n')
        for m in DECL.finditer(text):
            ctype, var, key, level, rest = m.groups()
            if 'NOCTUA' not in key:
                continue
            line = text.count('\n', 0, m.start()) + 1
            args = split_args(rest)
            if ctype.startswith('CfgArray'):
                default, bounds = ', '.join(args), ''
            else:
                default = args[0]
                bounds = f'{args[1]} to {args[2]}' if len(args) >= 3 else ''
            j, comment = line - 2, []
            while j >= 0 and lines[j].lstrip().startswith('//'):
                comment.insert(0, lines[j]); j -= 1
            ctext = '\n'.join(comment)
            reads = []
            pat = re.compile(r'\b' + re.escape(var) + r'\s*\.\s*value\s*\(')
            for g, t in sorted(texts.items()):
                for i, l in enumerate(t.split('\n'), 1):
                    if pat.search(l):
                        reads.append(f'{g}:{i}')
            units, role, applied = HAND.get(key, ('', '', ''))
            rows.append(dict(
                key=key, group=group_of(key, f), type=ctype, default=default, bounds=bounds,
                units=units, role=role, applied=applied,
                unsupported_flag='yes' if '[Unsupported by literature' in re.sub(r'\s*\n\s*(?:/{2,3}<?|\*)?\s*', ' ', ctext) else 'no',  # a marker may wrap over comment lines
                deviation_tags_at_key=' '.join(sorted(set(re.findall(r'Deviation (NOC-\d+)', ctext)))),
                declared=f'{f}:{line}', variable=var, visibility=level,
                value_reads=' '.join(reads), read_count=str(len(reads)),
                commented='yes' if any(c.lstrip().startswith('///') for c in comment) else 'no'))
    rows += parasitoid_rows(texts)
    os.makedirs(os.path.dirname(a.out), exist_ok=True)
    with open(a.out, 'w', newline='', encoding='utf-8') as fh:
        w = csv.DictWriter(fh, fieldnames=FIELDS, lineterminator='\n')
        w.writeheader(); w.writerows(rows)
    noctua = [r for r in rows if r['key'].startswith('NOCTUA_')]
    groups = {}
    for r in rows: groups[r['group']] = groups.get(r['group'], 0) + 1
    types = {}
    for r in rows: types[r['type']] = types.get(r['type'], 0) + 1
    missing = [r['key'] for r in noctua if not r['units']]
    print(f'{len(rows)} keys written to {a.out} ({len(noctua)} NOCTUA_*, '
          f'{len(rows) - len(noctua)} PARASITOID_NOCTUA_*); groups {groups}; types {types}; '
          f'NOCTUA_* flagged unsupported: {sum(r["unsupported_flag"] == "yes" for r in noctua)}; '
          f'never read: {[r["key"] for r in noctua if r["read_count"] == "0"]}; '
          f'without a /// comment: {[r["key"] for r in noctua if r["commented"] == "no"]}; '
          f'without units/role: {missing}')


if __name__ == '__main__':
    main()

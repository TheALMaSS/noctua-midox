"""Per-species settings of the MIDox Stage 2 tools (Doxygen site).

Used by midox_doxygen_pages.py, midox_check_source_refs.py,
midox_verify_html.py and midox_repair_index_links.py. Eristalis is the
default everywhere, so the Eristalis run helper and its generated pages are
unchanged. Written for the Noctua Stage 2 (MIDox session, 22 December 2026).
"""

SPECIES = {
    'eristalis': {
        'label': 'Eristalis',
        'page_prefix': 'eristalis',
        'inventory': 'docs/papers/eristalis/midox/Stage1_Cfg_Inventory.csv',
        'pages_dir': 'docs/papers/eristalis/doxygen/pages',
        'doxyfile': 'docs/papers/eristalis/doxygen/Doxyfile',
        'generator': 'tools/midox/eristalis_doxygen_pages.py',
        'keys_named': '*Eristalis*',
        'register_heading': '## Eristalis tenax',
        'register_species': '*Eristalis tenax*',
        'register_title': 'Eristalis rows',
        'id_prefix': 'ERI',
        'formal_model_short': 'Ziółkowska, Walczyńska & Topping 2025',
        # Declarations inside the Doxygen input, with the Doxygen scope of
        # their variables: the biology keys are file-scope globals of
        # Eristalis.cpp; the run-option keys sit in the manager file's
        # anonymous namespace, which Doxygen names anonymous_namespace{file}.
        # Keys declared elsewhere get no link.
        'key_scopes': {
            'Eristalis/Eristalis.cpp': '',
            'Eristalis/Eristalis_Population_Manager.cpp':
                'anonymous_namespace{Eristalis_Population_Manager.cpp}::',
        },
        'expected_terms': (
            'Eristalis_Population_Manager', 'Eristalis_Adult', 'Eristalis_Egg',
            'Eristalis_Larva', 'Eristalis_Pupa', 'Pollinator_Adult', 'Hoverfly_Adult',
            'FlowerPatchSupply', 'ActivityEligibility', 'ThermalPerformance',
            'DailyMortality', 'eristalis_parameters', 'eristalis_deviations',
            'BSD 3-Clause', 'https://doi.org/10.3897/fmj.6.152847',
        ),
    },
    'noctua': {
        'label': 'Noctua',
        'page_prefix': 'noctua',
        'inventory': 'docs/papers/noctua/midox/Stage1_Cfg_Inventory.csv',
        'pages_dir': 'docs/papers/noctua/doxygen/pages',
        'doxyfile': 'docs/papers/noctua/doxygen/Doxyfile',
        'generator': 'tools/midox/midox_doxygen_pages.py --species noctua',
        'keys_named': '*Noctua* (the NOCTUA_* keys, and the PARASITOID_NOCTUA_* keys '
                      'that the parasitoid library generates for the optional parasitoid)',
        'register_heading': '## Noctua pronuba',
        'register_species': '*Noctua pronuba*',
        'register_title': 'Noctua rows',
        'id_prefix': 'NOC',
        'formal_model_short': 'Topping & Pettersson 2025',
        # Biology, pesticide and manager run-option keys are file-scope
        # globals; the composition's two keys sit in its anonymous namespace.
        'key_scopes': {
            'Noctua/Noctua.cpp': '',
            'Noctua/Noctua_Population_Manager.cpp': '',
            'PopulationCouplings/NoctuaParasitoidComposition.cpp':
                'anonymous_namespace{NoctuaParasitoidComposition.cpp}::',
        },
        'expected_terms': (
            'Noctua_Population_Manager', 'Noctua_Female', 'Noctua_EggBatch',
            'Noctua_Larva', 'Noctua_Pupa', 'Noctua_Base', 'Lepidoptera_Adult',
            'Pollinator_Adult', 'FlowerPatchSupply', 'ImmaturePesticideResponse',
            'NoctuaParasitoidComposition', 'ActivityEligibility', 'ThermalPerformance',
            'DailyMortality', 'noctua_parameters', 'noctua_deviations',
            'BSD 3-Clause', 'https://doi.org/10.3897/fmj.6.165232',
        ),
    },
    'scripta': {
        'label': 'Scripta',
        'page_prefix': 'scripta',
        'inventory': 'docs/papers/scripta/midox/Stage1_Cfg_Inventory.csv',
        'pages_dir': 'docs/papers/scripta/doxygen/pages',
        'doxyfile': 'docs/papers/scripta/doxygen/Doxyfile',
        'generator': 'tools/midox/midox_doxygen_pages.py --species scripta',
        'keys_named': '*Scripta* (the SCRIPTA_* keys, and the PARASITOID_SCRIPTA_* keys '
                      'that the parasitoid library generates for the optional parasitoid)',
        'register_heading': '## Sphaerophoria scripta',
        'register_species': '*Sphaerophoria scripta*',
        'register_title': 'Scripta rows',
        'id_prefix': 'SCR',
        'formal_model_short': 'Ziółkowska, Sowa, Duan & Topping 2026',
        # Every key in the Doxygen input is a file-scope global (Scripta.cpp,
        # the manager, the composition and the stand-in prey); the
        # PARASITOID_SCRIPTA_* keys are declared in the parasitoid library,
        # outside the input, and get no link. Scripta Stage 2, 22 December 2026.
        'key_scopes': {
            'Scripta/Scripta.cpp': '',
            'Scripta/Scripta_Population_Manager.cpp': '',
            'PopulationCouplings/ScriptaApplicationComposition.cpp': '',
            'PopulationCouplings/ScriptaArtificialPrey.cpp': '',
        },
        'expected_terms': (
            'Scripta_Population_Manager', 'Scripta_Female', 'Scripta_Egg',
            'Scripta_Larva', 'Scripta_Pupa', 'Scripta_Base', 'Hoverfly_Adult',
            'Pollinator_Adult', 'FlowerPatchSupply', 'ImmaturePesticideResponse',
            'ScriptaApplicationComposition', 'ScriptaArtificialPrey', 'PreyService',
            'ActivityEligibility', 'DailyMortality', 'scripta_parameters',
            'scripta_deviations', 'BSD 3-Clause', 'https://doi.org/10.3897/fmj.7.169793',
        ),
    },
    'pieris': {
        'label': 'Pieris',
        'page_prefix': 'pieris',
        'inventory': 'docs/papers/pieris/midox/Stage1_Cfg_Inventory.csv',
        'pages_dir': 'docs/papers/pieris/doxygen/pages',
        'doxyfile': 'docs/papers/pieris/doxygen/Doxyfile',
        'generator': 'tools/midox/midox_doxygen_pages.py --species pieris',
        'keys_named': '*Pieris* and its natural enemies (the PIERIS_* keys, the '
                      'PARASITOID_FOUNDER_* keys of the composition and the '
                      'PARASITOID_PRIMARY_* and PARASITOID_HYPER_* keys that the '
                      'parasitoid library generates for the two natural enemies)',
        'register_heading': '## Pieris napi',
        # Two register sections: the host (PIE) and its natural enemies (PAR),
        # one model (user, 22 December 2026). Pieris Stage 2.
        'register_headings': ('## Pieris napi', '## Parasitoids'),
        'register_species': '*Pieris napi* and natural-enemy',
        'register_title': 'Pieris and natural-enemy rows',
        'id_prefix': 'PIE',
        'id_prefixes': ('PIE', 'PAR'),
        'formal_model_short': 'Topping & Duan 2025',
        # Pieris.cpp and the composition declare their keys at file scope; the
        # natural-enemy keys are members of Parasitoids::ConfiguredParameters
        # (variable 'cfg_PrimaryParasitoid.member'), linked to the member. The
        # run keys in ALMaSS_CmdLine.cpp are outside the input (no link).
        'key_scopes': {
            'PierisNapi/Pieris.cpp': '',
            'PopulationCouplings/PierisParasitoidComposition.cpp': '',
            'Parasitoids/Parasitoid.h': ('member', 'Parasitoids::ConfiguredParameters::'),
        },
        'expected_terms': (
            'Pieris_Population_Manager', 'Pieris_Adult', 'Pieris_Egg',
            'Pieris_Larva', 'Pieris_Pupa', 'Pieris_Base', 'Lepidoptera_Adult',
            'Pollinator_Adult', 'FlowerPatchSupply', 'Parasitoid_Population_Manager',
            'Parasitoid_Adult', 'Parasitoid_Cocoon', 'Parasitoid_Immature',
            'PierisParasitoidComposition', 'PierisHostAdapter', 'ParasitoidHostAdapter',
            'HostService', 'ThermalPerformance', 'DailyMortality',
            'pieris_parameters', 'pieris_deviations', 'BSD 3-Clause',
            'https://doi.org/10.3897/fmj.6.142802',
        ),
    },

}


def get(name):
    try:
        return SPECIES[name]
    except KeyError:
        raise SystemExit(f'unknown species {name!r}; known: {", ".join(SPECIES)}')

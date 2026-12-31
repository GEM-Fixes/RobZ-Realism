"""Checks that every vehicle, gun and mortar of the mod has a wreck, and damaged parts where its sister has them.

A destroyed unit takes the model of the entity "<own name>_xx" ({set_skeleton "_xx" sync} in set/interaction_entity/
vehicle.inc and cannon.inc). Without that entity it keeps its intact model. A damaged part of a unit takes its look
from "<own name>_x" (engine: eVehiclePart::Update); without it the part keeps its intact look.

Fails when
  - a unit has no "_xx" entity, neither in the mod nor in the base game (list VANILLA_XX below);
  - a unit has no "_x" entity, while another unit with the same model has one;
  - a wreck or a set of damaged parts names a model file that does not exist;
  - two files of one layer have the same entity name (the engine keeps only one of them),
    except the old ones of KNOWN_TWICE.
A unit outside as64/ is checked against resource/ alone, because the game without AS64 reads only that folder.
Reads the mod only, never the game's own files; what it relies on there is listed in this program.

    python tests/check_wrecks.py [mod folder]
"""
import concurrent.futures
import os
import pathlib
import posixpath
import re
import sys

VEHICLES = "entity/-vehicle"

# Units that have no wreck on purpose.
NO_WRECK = {
    "airborne_spawner": "drops men, is not a unit",
    "airborne_spawner_m1_57mm": "drops a gun, is not a unit",
    "airborne_spawner_m8_howitzer": "drops a gun, is not a unit",
    "84_smoke_off_map": "guns outside the map",
    "mk10": "fixed ship gun; the base game has no wreck for it either",
    "mk10_single": "fixed ship gun; the base game has no wreck for it either",
    "sdkfz303": "Goliath; the base game has no wreck for it either",
}

# Names that two folders of the mod have used since before this check, with the same look in both. The Sd.Kfz. 251 of
# 2010 (np_sdkfz251_...) stands in btr/ and in car/. A new name must not be added here: rename the file instead.
KNOWN_TWICE = re.compile(r"np_sdkfz251_(1|1w|10|16|hun)(_xx?)?|browningm2hb_m2_xx")

# Wrecks ("_xx") and damaged parts ("_x") that only the base game has: names without the suffix.
VANILLA_XX = set("""
a6m_m21_86 bf109g bishop black_prince blitz3_6eng_ger2 blitz3_6m bm13 bm37 browning_stan browning_stan_fix centurion
degtyarev_stan degtyarev_stan_fix dodge dshk_stan flak37 flak38 gmc_cckw gmc_fuel horch il-2 ju-52 k61_fix karlthor
kfz15 kubel lefh18 lefh18_ger2 m1mortar m5 maxson maxson_fix mg34_stan mg42_stan mg42_stan_fix ml3 oerlikon_fix
p-51mustang pak40_ger2 pg1 pz_turret sdkfz232 sgrw42 type1hmg_stan type1hmg_stan_fix type_97_150mm universal
vickers_stan vickers_stan_fix willysat zsu37
""".split())

VANILLA_X = set("""
120mm_l50 155gpf 203b4 a6m_m21_86 achilles archer ba11 ba64 bedford bedford_art bedford_eng bedford_inf bf109g
bishop bl6 black_prince blitz3_6 blitz3_6_ger2 blitz3_6art blitz3_6art_ger2 blitz3_6eng blitz3_6eng_ger2 blitz3_6f
blitz3_6inf blitz3_6m bm13 bm37 bm_8_24 bofors browning_stan browning_stan_fix brummbar bs3 bt7a centurion chi-ha120
chi-ha47 chi-ha57 chi-he chi-nu chi-ri chi-to churchill_avre churchill_crocodile churchill_mk_vii cometa34
cromwell_mk_vi cromwell_mk_vii crusaderaa1 crusaderaa2 d1 degtyarev_stan degtyarev_stan_fix dodge dodgewc55
dshk_stan elefant elefant_ger2 flak18 flak37 flak38 flak38_wheeled flak41 gaz67 gaz67b gmc gmc_art gmc_cckw gmc_eng
gmc_fuel gmc_inf grant_m3 ha-go ha-to hd hetzer_ger2 ho-ha3mgun ho-i ho-ni1 ho-ni2 ho-ni_3 ho-ri ho-ri_1 ho-ro horch
hummel il-2 is2 isu122 isu152 isuzutx40 isuzutx40_aa isuzutx40_eng isuzutx40_inf isuzutx40_mort isuzutx40art
jagdpanzer_iv jagdtiger_ger2 ju-52 k18 k61 k61_fix ke-nu kfz15 kfz15_gun kubel kubel_mgun kv1 kv2 kv85 land_mattress
lcvp lefh18 lefh18_ger2 lvt4 m10wolverine m114 m12gmc m16 m18 m19 m1_57mm m1mortar m20 m24 m26_pershing m26e4 m2a1l
m3 m30_1938 m36 m37 m3_eng m3_usa m3cannon m4a3_105 m4a3_75 m4a3_zippo m4a3c m4a3e2_jumbo m4a3e2_jumbo_76 m4a3e8
m4a3m m4a3m_eng m4a4 m4a4_firefly m4a4_tulip m5 m5a1 m7 m72 m7_eng m8 m8_howitzer m8grayhound marder_3h maxim maxson
maxson_fix mg34_stan mg34_tower mg42_stan mg42_stan_fix mk2a mk2daimler mk3 mk6 mk7 ml3 nashorn_ger2 nebelwerfer41
nebelwerfer42 oerlikon oerlikon_fix ostwind ostwind_ger2 p-51mustang pak36 pak36_ger2 pak38 pak38_ger2 pak40_ger2
pak43 pak47 pak57 pdr25 pg1 pz1 pz1_ger2 pz1b_ger2 pz2f pz2l pz3 pz3_ger2 pz3f_ger2 pz3n pz4g pz4g_ger2 pz4h
pz4h_ger2 pz5g pz5g_ger2 pz6bh pz6bh_ger2 pz6e pz6e_ger2 pz_turret qf17 qf2 qf6 r12 r12_ger2 sdkfz138_1 sdkfz222
sdkfz223 sdkfz232 sdkfz234_1 sdkfz234_3 sdkfz234_4 sdkfz234_ger2 sdkfz250_1 sdkfz250_11 sdkfz251_1 sdkfz251_1_stuka
sdkfz4 sdkfz7 sdkfz7_2 sdkfz8 sfh18 sfh18_ger2 sgrw42 ss-d steyr_rso stug3g stuh42 sturmtiger su100 su122 su85 swg41
t20 t34_0 t34_1 t34_2 t34_3 t34_3_ger2 t34m t60 t70 t90_75m t91_105m type1hmg_stan type1hmg_stan_fix type2_20mm
type2_20mm_stand type4_200mm type4_75mm type93scout type96_150mm type97 type_97_150mm universal universal_carrier
veteran_tiger vickers vickers_mgun vickers_stan vickers_stan_fix welberwind wespe wespe_ger2 willysat willysmb
willysmb_eng zis2 zis3 zis5 zis5art zis5eng zis5inf zis_30 zsu37
""".split())

# Models of the base game that wrecks and damaged parts of the mod use, below entity/-vehicle/.
VANILLA_MODELS = set("""
airborne/x/a6m_m21_86_x/a6m_m21_86_x.mdl airborne/x/a6m_m21_86_xx/a6m_m21_86_xx.mdl airborne/x/bf109g_x/bf109g_x.mdl
airborne/x/bf109g_xx/bf109g_xx.mdl airborne/x/il-2_x/il-2_x.mdl airborne/x/il-2_xx/il-2_xx.mdl
airborne/x/ju-52_x/ju-52_x.mdl airborne/x/p-51mustang_x/p-51mustang_x.mdl
airborne/x/p-51mustang_xx/p-51mustang_xx.mdl btr/x/ha-to_xx/ha-to_xx.mdl btr/x/ho-ha3mgun_x/ho-ha3mgun_x.mdl
btr/x/m3_eng_x/m3_x.mdl btr/x/m3_usa_x/m3_x.mdl btr/x/mk2daimler_x/mk2daimler_x.mdl
btr/x/sdkfz250_1_x/sdkfz250_1_x.mdl btr/x/sdkfz251_1_stuka_xx/sdkfz251_1_stuka_xx.mdl btr/x/t20_x/t20_x.mdl
btr/x/type93scout_xx/type93scout_xx.mdl btr/x/universal_carrier_x/universal_carrier_x.mdl
cannon/x/120mm_l50_x/120mm_l50_x.mdl cannon/x/155gpf_x/155gpf_x.mdl cannon/x/203b4_x/203b4_x.mdl
cannon/x/bofors_x/40mm_bofors_x.mdl cannon/x/flak41_x/flak41_x.mdl cannon/x/k18_xx/k18_xx.mdl
cannon/x/lefh18_x/lefh18_x.mdl cannon/x/lefh18_xx/lefh18_xx.mdl cannon/x/m114_x/m114_x.mdl cannon/x/m37_x/m37_x.mdl
cannon/x/m3cannon_x/m3cannon_x.mdl cannon/x/m8_howitzer_x/m8_howitzer_x.mdl
cannon/x/nebelwerfer41_x/nebelwerfer41_x.mdl cannon/x/pak36_x/pak36_x.mdl cannon/x/pak38_x/pak38_x.mdl
cannon/x/pak40_x/pak40_x.mdl cannon/x/pak47_x/pak47_x.mdl cannon/x/searchlight_x/searchlight_x.mdl
cannon/x/t90_75m_x/t90_75m_x.mdl cannon/x/t91_105m_x/t90_105m_x.mdl cannon/x/type2_20mm_x/type2_20mm_x.mdl
cannon/x/type4_200mm_x/type4_200mm_x.mdl cannon/x/type4_75mm_x/type4_75mm_x.mdl car/x/bedford_x/bedford_x.mdl
car/x/blitz3_6f_x/blitz3_6f_x.mdl car/x/bmw-r12_x/bmw-r12_x.mdl car/x/gaz67_xx/gaz67_xx.mdl
car/x/gmc_fuel_x/gmc_fuel_x.mdl car/x/gmc_fuel_xx/gmc_fuel_xx.mdl car/x/isuzutx40_x/isuzutx40_x.mdl
car/x/kubel_mgun_x/kubel_mgun_x.mdl car/x/willysmb_xx/willysmb_xx.mdl marine/x/armor_barge_xx/armor_barge_xx.mdl
marine/x/pg1_x/pg1_x.mdl marine/x/pg1_xx/pg1_xx.mdl tank_heavy/x/chi-ri_x/chi-ri_x.mdl
tank_heavy/x/churchill_crocodile_x/churchill_crocodile_x.mdl tank_heavy/x/churchill_mk_vii_x/churchill_mk_vii_x.mdl
tank_heavy/x/churchill_mk_vii_xx/churchill_mk_vii_xx.mdl tank_heavy/x/elefant_x/elefant_x.mdl
tank_heavy/x/is2_x/is2_x.mdl tank_heavy/x/isu122_x/isu122_x.mdl tank_heavy/x/isu152_x/isu152_x.mdl
tank_heavy/x/jagdtiger_x/jagdtiger_x.mdl tank_heavy/x/jagdtiger_xx/jagdtiger_xx.mdl
tank_heavy/x/m26_pershing_x/m26_pershing_x.mdl tank_heavy/x/m26e4_x/m26e4_x.mdl tank_heavy/x/pz6e_x/pz6e_x.mdl
tank_light/x/bt7a_x/bt7a_x.mdl tank_light/x/bt7a_xx/bt7a_xx.mdl tank_light/x/ha-go_x/ha-go_x.mdl
tank_light/x/lvt4_x/lvt4_x.mdl tank_light/x/m18_x/m18_x.mdl tank_light/x/m24_x/m24_x.mdl
tank_light/x/marder_3h_x/marder_3h_x.mdl tank_light/x/mk7_x/mk7_x.mdl tank_light/x/pz1b_x/pz1b_x.mdl
tank_light/x/pz1b_xx/pz1b_xx.mdl tank_light/x/pz2f_x/pz2f_x.mdl tank_light/x/shinhoto_x/chi-ha47_x.mdl
tank_light/x/ss-d_x/ss-d_x.mdl tank_light/x/t70_x/t70_x.mdl tank_light/x/wespe_x/wespe_x.mdl
tank_medium/x/bishop_x/bishop_x.mdl tank_medium/x/bishop_xx/bishop_xx.mdl tank_medium/x/chi-he_x/chi-he_x.mdl
tank_medium/x/chi-to_x/chi-to_x.mdl tank_medium/x/cromwell_mk_vi_x/cromwell_mk_vi_x.mdl
tank_medium/x/cromwell_mk_vii_x/cromwell_mk_vii_x.mdl tank_medium/x/grant_m3_xx/grant_m3_xx.mdl
tank_medium/x/ho-i_x/ho-i_x.mdl tank_medium/x/hummel_x/hummel_x.mdl tank_medium/x/jagdpanther_xx/jagdpanther_xx.mdl
tank_medium/x/jagdpanzer_iv_x/jagdpanzer_iv_x.mdl tank_medium/x/m10wolverine_x/m10wolverine_x.mdl
tank_medium/x/m12gmc_x/m12_gmc_x.mdl tank_medium/x/m36_x/m36_x.mdl tank_medium/x/m4a3_105_x/m4a3_105_x.mdl
tank_medium/x/m4a3e2_jumbo_76_x/m4a3e2_jumbo_76_x.mdl tank_medium/x/m4a3m_xx/m4a3m_xx.mdl
tank_medium/x/m4a4_firefly_x/m4a4_firefly_x.mdl tank_medium/x/m4a4_x/m4a4_x.mdl tank_medium/x/m7_x/m7_x.mdl
tank_medium/x/mk2a_x/mk2a_x.mdl tank_medium/x/mk3_x/mk3_x.mdl tank_medium/x/nashorn_x/nashorn_x.mdl
tank_medium/x/nashorn_xx/nashorn_xx.mdl tank_medium/x/pz3_x/pz3j_x.mdl tank_medium/x/pz3n_x/pz3n_x.mdl
tank_medium/x/pz4g_x/pz4g_x.mdl tank_medium/x/pz4h_x/pz4h_x.mdl tank_medium/x/pz5g_x/pz5g_x.mdl
tank_medium/x/stug3g_x/stug3g_x.mdl tank_medium/x/t34_1_x/t34-57_x.mdl tank_medium/x/t34_2_x/t34-76_x.mdl
tank_medium/x/t34_3_x/t34-85_x.mdl tank_medium/x/welberwind_x/wirbelwind_x.mdl
train/x/crane_rail_xx/crane_rail_xx.mdl
""".split())


def text(path):
    return re.sub(r";[^\n]*", "", pathlib.Path(path).read_bytes().decode("latin-1"))


def resolve(name, folder):
    """The virtual path of a file that a def in `folder` names."""
    name = name.replace("\\", "/").lower()
    return posixpath.normpath(name.lstrip("/") if name.startswith("/") else folder + "/" + name)


class Layer:
    def __init__(self, root):
        self.files = {}  # virtual path in small letters -> real path
        self.defs = {}   # entity name -> virtual paths
        base = str(root)
        for folder, _, names in os.walk(root / VEHICLES):
            virtual = folder[len(base):].replace("\\", "/").strip("/").lower()
            for name in names:
                low = name.lower()
                self.files[virtual + "/" + low] = folder + "/" + name
                if low.endswith(".def"):
                    self.defs.setdefault(low[:-4], []).append(virtual + "/" + low)


def model_of(path, layers, depth=0):
    """The model (virtual path) that a def or an include of it names last, or None."""
    real = next((layer.files[path] for layer in layers if path in layer.files), None)
    if real is None or depth > 4:
        return None
    folder = posixpath.dirname(path)
    found = None
    for hit in re.finditer(r'\{\s*extension\s+"([^"]+)"|\(\s*include\s+"([^"/][^"]*)"', text(real), re.I):
        if hit.group(1):
            found = resolve(hit.group(1), folder)
        else:
            found = model_of(resolve(hit.group(2), folder), layers, depth + 1) or found
    return found


def main():
    here = pathlib.Path(__file__).resolve().parent.parent
    mod = pathlib.Path(sys.argv[1]) if len(sys.argv) > 1 else here / "robz realism mod 1.31.0"
    base, as64 = Layer(mod / "resource"), Layer(mod / "as64" / "resource")
    if not base.defs:
        print("FAIL no vehicle files below", mod)
        return 1

    faults = []
    for layer, title in ((base, "resource"), (as64, "as64/resource")):
        for name, paths in layer.defs.items():
            if len(paths) > 1 and not KNOWN_TWICE.fullmatch(name):
                faults.append(f"{title}: the name {name} is used by {', '.join(sorted(paths))}")

    # Each def as the game of its layer reads it: (name, virtual path, layers that this game reads).
    jobs = [(name, paths[0], (base,)) for name, paths in base.defs.items()]
    jobs += [(name, paths[0], (as64, base)) for name, paths in as64.defs.items()]
    with concurrent.futures.ThreadPoolExecutor(16) as pool:
        models = list(pool.map(lambda job: model_of(job[1], job[2]), jobs))

    units, wrecks, parts, with_parts, same_model = [], 0, 0, 0, {}
    for (name, path, layers), model in zip(jobs, models):
        if name.endswith(("_x", "_xx")):
            wrecks += name.endswith("_xx")
            parts += name.endswith("_x")
            if model is None:
                faults.append(f"{path}: names no model")
            elif not any(model in layer.files for layer in layers) and model[len(VEHICLES) + 1:] not in VANILLA_MODELS:
                faults.append(f"{path}: the model {model} does not exist")
        else:
            units.append((name, path, layers, model))

    def has(name, suffix, layers):
        known = VANILLA_XX if suffix == "_xx" else VANILLA_X
        return name in known or any(name + suffix in layer.defs for layer in layers)

    for name, path, layers, model in units:
        if not has(name, "_xx", layers) and name not in NO_WRECK:
            faults.append(f"{path}: no wreck {name}_xx, the destroyed unit keeps its intact model")
        if has(name, "_x", layers):
            with_parts += 1
            same_model.setdefault(model, name)
    for name, path, layers, model in units:
        if model in same_model and not has(name, "_x", layers):
            faults.append(f"{path}: no damaged parts {name}_x, but {same_model[model]} with the same model has them")

    for fault in sorted(set(faults)):
        print("FAIL", fault)
    print(f"{len(units)} units, {wrecks} wrecks and {parts} sets of damaged parts in the mod; "
          f"{with_parts} units have damaged parts, {len(NO_WRECK)} names have no wreck on purpose; "
          f"{len(set(faults))} faults")
    return 1 if faults else 0


if __name__ == "__main__":
    sys.exit(main())

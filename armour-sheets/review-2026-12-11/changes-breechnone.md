# changes-breechnone: gun_breech boxes left at the model origin (follow-up to N-657)

Owner order 2026-12-11: "breach box should be a gun component" (the box is now part gun, tank_unarmed.ext).
Worker: breechnone, 2026-12-11. Nothing run in the game. Nothing committed.
Scratch: E:/arsenal-tmp/wave28/FIX/breechnone/
Backups: E:/RobZ Realism/backups/modelfix/breechnone/<path relative to MOD>.
Recipe: E:/arsenal-tmp/wave28/FIX/BREECH.md.

## 1. The 8 listed vehicle defs: no change, they have no gun_breech box [V armorview]

The guess in N-657 was wrong for these. They call ("armor_medium") / ("armor_light") / ("armor_light_btr"), but they
include properties/car.ext or properties/armoredcar.ext, which define their own armor_light / armor_medium /
armor_light_btr (car.ext:313-325, armoredcar.ext:271-280: armor_car / armor_btr only, no new_components). So no
gun_breech volume, no bone additional_components/gun_breech, nothing to hit. armorview before and after: no
gun_breech volume, avdiff 0 differences each.

| def            | file                                     | macro source   | gun_breech | action |
|----------------|------------------------------------------|----------------|------------|--------|
| m16            | -vehicle/btr/m16/m16.def                 | armoredcar.ext | none       | none   |
| np_sdkfz250_7  | -vehicle/btr/np_sdkfz250_7/...def        | armoredcar.ext | none       | none   |
| np_sdkfz251_1w | -vehicle/btr/np_sdkfz251_1/...def        | armoredcar.ext | none       | none   |
| sdkfz4         | -vehicle/btr/sdkfz4/sdkfz4.def           | armoredcar.ext | none       | none   |
| bm13           | -vehicle/car/bm13/bm13.def               | car.ext        | none       | none   |
| gazaaa4m       | -vehicle/car/gazaaa4m/gazaaa4m.def       | car.ext        | none       | none   |
| np_bm31        | -vehicle/car/np_bm31/np_bm31.def         | car.ext        | none       | none   |
| np_willysat    | -vehicle/car/np_willysmb/np_willysat.def | car.ext        | none       | none   |

The single player files properties/new_components.ext and new_components_vol.ext ((mod not "mp") blocks) are not
included by any def or shared file (grep of resource for "new_components": only tank_unarmed.ext and defs that name
it in comments), so single player adds no box either.

## 2. Scan of all vehicle defs

- Text scan (scan scripts in scratch: textscan.js, scan.js): every -vehicle def (no x folder, no _x / _xx) that calls
  one of the 14 class macros of tank_unarmed.ext calling new_components (armor_light, armor_light_custom,
  armor_medium(_advanced|_custom), armor_heavy(_advanced), armor_spa, armor_spa_light|medium|heavy(_advanced),
  armor_spa_heavy_sturmtiger, armor_jagdpanzer) and does not include car.ext / armoredcar.ext / car1.ext /
  cannon_armor.ext: 537 defs; 118 with no place line and no robz_breech_none.
- Cross-check with the armorview JSON of 2026-12-10/11 (P/json/data, 682 defs): 314 defs have a gun_breech volume;
  22 still on additional_components/gun_breech with no place line and no skip.
- Of the 22: 3 in -vehicle/cannon (cannon worker), 12 skip list (mantlet first lot + Black Prince), 7 fixed below.
  The other 96 text-scan rows are -vehicle/cannon, single_only and marine pg1: their JSON shows no gun_breech (the
  cannon ext redefines the macros), so nothing to do there.

## 3. Changes (class a: cannon with a real breech in a closed casemate -> box at the breech)

Per def: before the class macro line `(define "robz_breech_box" {Box ...})` (calibre norm BREECH.md 3), after it
`{volume "gun_breech" {Bone ...} {Position ...}}` (breech.js measure), each with the dated comment
(; 2026-12-11 owner: "breach box should be a gun component": ... Was: ...). Values unchanged (area gun).

| def             | gun           | box L W H | bone     | Position        | mm | after id (all interior)      |
|-----------------|---------------|-----------|----------|-----------------|----|------------------------------|
| isu122          | 122 mm A-19S  | 14 10 10  | gun_rot  | -7 0.03 0       | 54 | gun_rot1/gun_rot/gun_breech  |
| isu122_44       | 122 mm A-19S  | 14 10 10  | gun_rot  | -7 0.03 0       | 54 | gun_rot1/gun_rot/gun_breech  |
| isu122_guard    | 122 mm A-19S  | 14 10 10  | gun_rot  | -7 0.03 0       | 54 | gun_rot1/gun_rot/gun_breech  |
| isu122_guard_44 | 122 mm A-19S  | 14 10 10  | gun_rot  | -7 0.03 0       | 54 | gun_rot1/gun_rot/gun_breech  |
| isu152          | 152 mm ML-20S | 18 12 12  | gun_rot  | -27.46 -0.01 0  | 52 | gun_rot1/gun_rot/gun_breech  |
| isu152_guard    | 152 mm ML-20S | 18 12 12  | gun_rot  | -27.46 -0.01 0  | 52 | gun_rot1/gun_rot/gun_breech  |
| hetzer_ger2     | 75 mm PaK 39  | 10 7 7    | gun_rot1 | -4.96 0.97 0.01 | 33 | gun_rot2/gun_rot1/gun_breech |

Measures (breech.js): isu122 box was 0.78 m under the gun, tube mesh ends 0.55 m ahead of the trunnion, so the box
front face sits at the trunnion [I]. isu152 gun mesh reaches 1.82 m behind the trunnion (large ML-20 breech), box rear
face at that end, centre 1.37 m behind the trunnion [I]. hetzer_ger2 box was 0.34 m under the gun, tube mesh ends
0.23 m ahead of the trunnion, box front face at the trunnion [I]. Sisters share isu122.mdl / isu152.mdl: measured once.

Files (all under MOD/resource/entity/-vehicle/): tank_heavy/isu122/isu122.def, isu122_44.def, isu122_guard.def,
isu122_guard_44.def; tank_heavy/isu152/isu152.def, isu152_guard.def; tank_medium/hetzer_ger2/hetzer_ger2.def.
+10 lines each, CRLF kept, nothing else touched.

## 4. Checks

- armorview --batch (15 defs) before and after, json + png in the scratch before/ and after/ folders.
- avdiff: the 8 listed defs 0 differences; the 7 changed defs only gun_breech rows (6 GONE additional_components
  rows, 6 NEW <elevating bone>/gun_breech rows at the same mm, VOL+ / VOL-), 14 each. All 7 boxes interior.
- defcheck (whole mod, --exe as64): 0 findings in the 7 changed defs; 2 old unrelated findings
  (LAMP_GLASS_BONE_MISSING, flashlight.def). Output: scratch defcheck.txt.

## 5. Not changed, for the owner / other workers

- Skip list (mantlet first lot, other workers): churchill_mk_ix, churchill_mk_v_cs, mk4, mk4_42, mk6, mk6_42,
  crusaderi, crusaderics, crusaderii, crusaderaa2, pz3e, and black_prince: gun_breech still at the model origin.
  staghound_mk3 includes armoredcar.ext, so it has no gun_breech box at all.
- -vehicle/cannon with gun_breech at the origin (cannon worker): 203b4, 280br5, karlthor.
- Towed / stand defs of the N-657 list, not changed (gun batches): brixia45, land_mattress, maxson, maxson_fix,
  nebelwerfer41, nebelwerfer41_2, nebelwerfer42, raketenwerfer. None of the eight shows a gun_breech volume in the
  armorview JSON of 2026-12-10/11 (their ext redefines the macros), so they need nothing either [V JSON].
- x files: wreck defs do not call the class macros; no follow-up.

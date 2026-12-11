# Batch 13 model fixes, second wave, 2026-12-11 (RobZ Realism 1.31.0)

Owner answers of 2026-12-11 (ANSWERS.md A1..A11). Nothing was run in the game. Nothing committed. No x file changed
(see x follow-up). VEH = resource/entity/-vehicle. Backups: E:\RobZ Realism\backups\modelfix\13-w2\<path relative
to the mod>. Before JSON: E:\arsenal-tmp\wave28\FIX\13-w2\before (drawn after wave 1, before these edits). After
sheets: armour-sheets\review-2026-12-11\after\<kind>\<name>.png (26 defs, overwrites wave 1), JSON in
E:\arsenal-tmp\wave28\FIX\13-w2\after. Scripts: edit.js, mgfit2.js, chk.js in that folder.
Off limits kept: crusaderi, crusaderics, crusaderii, crusaderaa2 (mantlet job), mantlets, turret .vol files.

## A1 gun_breech to the breech (26 defs) and A3 value (2 defs)

Size define before the class macro, place line after it (BREECH.md steps 2-4), measured with coord\breech.js.
All new boxes ride the elevating bone; "off" = old distance under the gun at the model origin.

| Def(s)                       | Cal mm | Box      | Bone    | Position            | Off m | Interior | Note           |
|------------------------------|--------|----------|---------|---------------------|-------|----------|----------------|
| achilles, achilles_elite_gun | 76.2   | 10 7 7   | gun_rot | -20.78 0.19 0.09    | 1.12  | yes      | long 17pdr     |
| archer                       | 76.2   | 10 7 7   | gun_rot | -11.32 0.01 0       | 0.77  | yes      |                |
| bishop                       | 87.6   | 10 7 7   | gun_rot | -17.14 1.58 -1.27   | 1.07  | yes      | mdl in game pak|
| brummbar_early               | 150    | 18 12 12 | gun_rot | -14 1.52 -0.05      | 0.90  | yes      | moved back [1] |
| challenger_a30, _43          | 76.2   | 10 7 7   | gun_rot | -5 0.11 0.12        | 1.13  | yes      |                |
| chi-he                       | 47     | 8 6 6    | gun_rot | -4 0.93 1.31        | 0.88  | yes      |                |
| chi-nu                       | 75     | 10 7 7   | gun_rot | -5 0.9 0.05         | 0.99  | yes      |                |
| chi-to, chi-to_2             | 75     | 10 7 7   | gun_rot | -5 0.05 0.19        | 1.11  | yes      |                |
| cometa34, _elite_gun         | 77     | 10 7 7   | gun_rot | -8 -0.31 0          | 1.02  | yes      | moved back [2] |
| cromwell_mk_iv, _mk_vii      | 75     | 10 7 7   | gun_rot | -5 -0.04 3.14       | 0.81  | yes      |                |
| cromwell_mk_vi, _mk_viii     | 95     | 14 10 10 | gun_rot | -7 -0.04 3.14       | 0.81  | yes      |                |
| crusaderaa1                  | 40     | 6 5 5    | gun_rot | -10.74 0.03 0.02    | 0.96  | no [3]   | open AA turret |
| grant_m3, _m3r (body inc)    | 75     | 10 7 7   | gun_rot | 5 -0.3 0.09         | 1.76  | yes      | hull 75 [4]    |
| toldi1                       | 20     | 6 5 5    | mantlet | -3 -0.24 -3.09      | 0.65  | yes      |                |
| toldi2                       | 40     | 6 5 5    | mantlet | -3 -0.23 -1.96      | 0.65  | yes      |                |
| wespe, wespe_ger2            | 105    | 14 10 10 | gun_rot | -17.59 0.02 0.03    | 0.93  | no [3]   | open comp.     |
| zis_30                       | 57     | 8 6 6    | gun_rot | -8.91 2.05 0.03     | 0.70  | no [3]   | open gun mount |
| toldi1_rocket                | -      | skip     | -       | ("robz_breech_none")| 1.21  | -        | launcher only  |

[1] breech.js pick -9 showed through the casemate front in front/left/top/right; moved 0.25 m back (-14) [I].
[2] pick -5 showed in the top view through the gap behind the mantlet; moved 0.15 m back (-8) [I].
[3] open-top vehicles: the breech really stands in the open compartment, so it is seen from top/sides/rear (wespe,
    zis_30) or top (crusaderaa1). Left there, on the bore axis behind the trunnion [I]; see question.
[4] grant_m3_body.inc holds the class macro and {Extension} for both defs, so the define, the place line and the A3
    value went there: gun_breech 0 -> 26 (the 75 mm barrel figure of both defs), comment quotes "3 give value".
Values read: every gun_breech keeps its old value (25 / 34 / 48 / 15 / 29 / 26 as before) except grant 0 -> 26.
toldi1_rocket: its own line {volume "gun_breech" {thickness 15}} stays (dead under {able clear}; not removed).
x follow-up: no wreck mdl or _x/_xx def of this batch names gun_breech (grep): nothing to copy.

## A8 interior engine boxes (13 defs)

Engine volume interior on the before sheet (enclosed by the hull) -> realistic figure, [I] per ANSWERS.md A8 (10 on
tanks, 5 on light armour), same form as the wave 1 precedent t(10 10 10 10).

| Def(s)                       | Was (read)                             | Now          | How                           |
|------------------------------|----------------------------------------|--------------|-------------------------------|
| achilles, achilles_elite_gun | t(40 25 25 19)                         | t(10 x4)     | line replaced                 |
| challenger_a30, _43          | t(38 38 38 38)                         | t(10 x4)     | line replaced                 |
| chi-nu                       | t(10 30 20 22)                         | t(10 x4)     | line replaced                 |
| chi-to, chi-to_2             | t(50 35 35 20)                         | t(10 x4)     | line replaced                 |
| grant_m3, _m3r (body inc)    | t(40 38 38 25)                         | t(10 x4)     | line replaced in the inc      |
| archer                       | 20 all (armor_spa_light area)          | t(10 x4)     | armor_engine line added       |
| chi-he                       | 25 all (armor_medium area)             | t(10 x4)     | armor_engine line added       |
| wespe, wespe_ger2            | 20 all (armor_spa_light area)          | t(5 x4)      | added; Pz II chassis = light  |
Not changed (engine not interior, faces are outer plates): bishop, brummbar_early, cometa34 x2, cromwell x4,
crusaderaa1, toldi1, toldi1_rocket, toldi2, zis_30.
x follow-up: achilles_xx, achilles_elite_gun_xx, chi-he_xx, chi-nu_xx, chi-to_xx, chi-to_2_xx, archer_xx defs carry
an engine block: re-value to 10 (wespe_xx / wespe_ger2_xx and grant_m3_xx: check, none found by grep).

## A6 MG barrel volumes (10 mdl + 15 defs)

mdl `{Volume "<bone>" {Box ..} {Bone "<bone>"} {Position ..}}` before the ram block; def own `{thickness 6}`
(MG barrel 6 mm). Box = front 60 % of the MG mesh (the barrel), cross-section from the front 30 %, minimum 1 unit,
measured with mgfit2.js [M] [I]. No component (tank MGs have none; same as the wave 1 MG barrels).

| Model (defs)                                   | Volume(s)                          | Box (units)                  |
|------------------------------------------------|------------------------------------|------------------------------|
| chi-he.mdl (chi-he)                            | mgun1 hull, mgun3 turret rear      | 1.06x1.06x3.6, 5.98x1.21x1.18|
| chi-nu.mdl (chi-nu)                            | mgun1 hull                         | 1.06 1.06 3.6                |
| chi-to.mdl (chi-to, chi-to_2)                  | mgun hull                          | 1.25 1.25 4.82               |
| cometa34.mdl (cometa34, _elite_gun)            | mgun hull Besa                     | 6.99 1 1                     |
| cromwell_mk_vii.mdl (mk_iv, mk_vii)            | mgun hull Besa                     | 6.99 1 1                     |
| cromwell_mk_vi.mdl (mk_vi, mk_viii)            | mgun hull Besa                     | 6.99 1 1                     |
| grant_m3.mdl (grant_m3, _m3r; values in inc)   | mgun01 coax 37 mm, mgun cupola     | 10.44x1x1, 1x1x4.12          |
| toldi1.mdl (toldi1)                            | mgun1 coax                         | 3.5 1 1                      |
| toldi1_rocket.mdl (toldi1_rocket)              | mgun1 coax                         | 3.5 1 1                      |
| zis30.mdl (zis_30)                             | mgun hull DT                       | 1 1 9.43                     |
Rows closed: W1262, W1263 (toldi1 mgun1), W1226, W1227 (grant mgun), W1102 (zis_30 mgun).
Not added: achilles (the .50 pintle bones mgun_rot / mgun2 carry no mesh; turret_mgun.ply is a 0.2 m mount, no
barrel), challenger_a30 x2 (bone mgun has no mesh), toldi2 (no MG bone; the MG is part of the gun mesh), coaxial
Besa of cometa / cromwell (no own mesh), chi-to turret_mgun mesh (0.26 m stub, not clearly a barrel) [I].
x follow-up: copy the Volume blocks into chi-he_xx, chi-nu_xx, chi-to_xx (bone mgun is a socket there: check),
cometa34_xx, cromwell_mk_vi_xx, cromwell_mk_vii_xx, grant_m3_xx (mgun01 only; no bone mgun), zis30_xx (socket
mgun: check) with value 6 in the _xx defs; toldi1_xx / toldi1_rocket_xx have no mgun bone: none.

## A2 ring bands, A4, A9, A11, leftovers

- A2: the only open Q1 row was W0666 achilles hole_ot_ring. No band added [I]: the ring gap is closed by body4, the
  turret ring plate (20, seen on front/left/right/rear), and hole_ot_ring only opens its top for the open turret.
  Challenger band was done in wave 1. 0 left.
- A4: no car or truck in batch 13. A9: no capitalised volume names in the batch mdl / def / inc files (grep).
- A11: Matilda I not in batch 13. Leftovers (m2halftrack_2, m4a3m, L3, sdkfz303): not in batch 13.
- Not touched: mantlets (W0650 cromwell internal mantlet stays an owner / mantlet job question).

## Checks

- armorview: before 26 ok; two trial runs (26 defs, then 3); final after run 26 ok, 0 problems.
- avdiff before -> after: only gun_breech rows (GONE additional_components, NEW <elev>/gun_breech), engine rows on
  the 13 A8 defs, NEW mgun rows (6 mm) + VOL+ on the 15 A6 defs, and at-line shifts of {able clear} hole rows
  (grant hole_bod, crusaderaa1 ot_holed: 0 -> 0, line numbers only). No other row changed.
- chk.js: gun_breech id on the elevating bone in 25 defs, interior in 21 (the 4 open-top ones see note [3]);
  toldi1_rocket keeps the macro box as no_target (skip form).
- defcheck: 2 findings (flashlight LAMP_GLASS_BONE_MISSING x2, not this batch), none on batch 13.
- Sheets looked at: grant_m3 (breech in the sponson, mgun01 / cupola mgun 6), zis_30 (breech in the open mount, DT
  6), cometa34 trial (breech now hidden); the others checked through the JSON flags, not each picture by eye.
- Not run in the game.

## Questions for the owner

- Open-top breeches (wespe, wespe_ger2, zis_30, crusaderaa1) can be hit from above / behind: keep, or shrink?
- Tank MG barrels have no component (a hit only stops the round): add an MG component per weapon, or keep?
- Wespe engine 5 (light armour) vs 10 (tank) for a Panzer II based SPG: which?
- achilles .50 and challenger hull MG have no MG mesh: add a barrel box anyway from the weapon bone, or leave?

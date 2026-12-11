# Wave 28 model fixes, batch 01, second wave (owner answers of 2026-12-11), worker 01

Owner answers ANSWERS.md A1-A11 applied to batch 01. Nothing was run in the game. Nothing committed. No x file
changed. Every changed block carries a dated comment with the owner words and the old value.
Backups: E:\RobZ Realism\backups\modelfix\01-w2\. Before JSON (state after wave 1): E:\arsenal-tmp\wave28\FIX\01-w2\
before\. After sheets: armour-sheets\review-2026-12-11\after\btr\ (23 defs, wave 1 sheets overwritten).
After JSON: E:\arsenal-tmp\wave28\FIX\01-w2\after-json\. Edit spec: E:\arsenal-tmp\wave28\FIX\01-w2\spec.js.
Tags: [M] mesh measure, [E] existing rule figure, [I] my pick for owner review.

## Changes

| ans | unit                 | what was wrong            | done (old -> new)                     | source              |
|-----|----------------------|---------------------------|---------------------------------------|---------------------|
| A1  | gun_carrier_3_inch   | gun_breech at the model   | define robz_breech_box {Box 7 7 10};  | mortar cylinder of  |
|     |                      | origin, not interior      | place {Bone "gun"} {Position 3.70     | gun_carrier.mdl,    |
|     |                      | (Q19 W0013)               | -0.52 4.89}: box at the tube base,    | conv.js; breech.js  |
|     |                      |                           | now interior; value stays area gun 25 | WEAK [I]            |
| A1  | ha-to                | gun_breech at the model   | define {Box 10 7 7} (not the 300 mm   | gun cylinder of     |
|     |                      | origin, 2.9 m under the   | size: 18 12 12 and 14 10 10 poke out  | ha-to.mdl, conv.js; |
|     |                      | gun (Q19 W1293)           | of the tilted tube); place {Bone      | breech.js WEAK [I]  |
|     |                      |                           | "gun_rot"} {Position -51.58 -16.81    |                     |
|     |                      |                           | 0.03}: inside the tube, 0.7 m up from |                     |
|     |                      |                           | its base, inside the hull length;     |                     |
|     |                      |                           | interior; value stays area gun 30     |                     |
| A6  | ab41                 | rear hull MG (Breda 38)   | new mgun2 box 2.26x1.08x8.87 on bone  | mgun_rear.ply [M];  |
|     |                      | barrel had no volume      | mgun_rear + def 6                     | MG 6 [E]            |
| A6  | ba11                 | hull MG (DT ball, bone    | new mgun box 7.68x0.76x1.52 on bone   | mgun.ply [M];       |
|     |                      | mgun) had no volume       | mgun + def 6                          | MG 6 [E]            |
| A6  | np_m15a1             | twin .50 (browning_x2)    | new mgun1 / mgun2 boxes 16.06 long,   | mgun_m15.ply        |
|     |                      | barrels had no volume     | one per barrel, on bone mgun + def 6  | [M][I]              |
| A8  | ba11, ba64, m20,     | interior engine box read  | engine 10 -> 5                        | A8 light armour 5   |
|     | m8grayhound,         | 10                        |                                       | [I]; interior true  |
|     | mk2daimler(_43,_lj)  |                           |                                       | before and after    |
| A8  | ho-ha3mgun (+single) | interior engine 10        | ho-ha3mgun_body.inc engine 10 -> 5    | as above            |
| A8  | m3, m3_single,       | interior engine 10        | m3_body.inc, m3_eng_body.inc,         | as above            |
|     | m3_rus(_single),     |                           | m3_usa_body.inc engine 10 -> 5        |                     |
|     | m3_eng(_single),     |                           | (8 defs)                              |                     |
|     | m3_usa(_single)      |                           |                                       |                     |
| A8  | csaba39m, csaba40m   | engine 9 / rear 13, now   | {thickness 9 {rear 13}} -> 5          | as above; wave 1    |
|     |                      | interior (wave 1 moved    |                                       | W0009 moved it off  |
|     |                      | it off the rear plate)    |                                       | the rear plate      |
| A8  | gun_carrier_3_inch   | interior engine read the  | {armor {setting "engine" {thickness   | as above            |
|     |                      | class area 25 (Q7 W0014)  | 5}}} (area engine 25 -> 5)            |                     |
| A9  | ab41                 | model volume "Turret"     | ab41.mdl Volume "Turret" -> "turret"  | rule                |
|     |                      |                           | (bone "Turret", Turret.vol kept)      |                     |
| A9  | ba11, csaba39m,      | def blocks {Volume "Gun"} | -> {Volume "gun"} (matched the model  | rule                |
|     | m8grayhound,         |                           | gun already: no value change)         |                     |
|     | mk2daimler(_43,_lj)  |                           |                                       |                     |

x file follow-ups (not changed now): gun_carrier / ha-to wrecks: none (no gun_breech in wreck defs). ab41_x /
_xx: add mgun2 box + def 6; ab41_xx.mdl:173 Volume Turret -> turret. ba11_xx: add mgun box + def 6. m15_x / m15_xx
(np_m15a1 wrecks): add mgun1 / mgun2 boxes + def 6 if the wreck keeps bone mgun. _xx defs of ba11, ba64, m20, m8,
mk2daimler x3, ho-ha3mgun x2, m3 family, csaba39m / 40m, gun_carrier: engine 5 where they copy the living engine.

## Per answer: done / left

- A1: 2 of 2 defs with a gun_breech box done (gun_carrier_3_inch, ha-to). No other batch 01 def calls the
  new_components macro (armoured cars, half-tracks, aircraft: no gun_breech volume on any sheet).
- A2: 0. No ring band left open in batch 01 (W0029 Lancia done in wave 1).
- A3: 0. No gun_breech reading 0 in batch 01 (gun_carrier 25, ha-to 30 from the class gun area).
- A4: 0. CARVALUES.md lists no batch 01 def; no batch 01 def reads above the car guide on a car area.
- A5, A7, A10: not in this batch (A7: no MG stand in batch 01).
- A6: 3 defs, 4 new barrel volumes (ab41, ba11, np_m15a1). Checked and left (no barrel mesh on the weapon bone, the
  MG is not drawn by the model): ba64 (mgun bone has no mesh; turret.ply holds no barrel, W0008), m20 and
  m8grayhound .50 ring / pintle and m8 coaxial (post mesh only, W0039), m3 family 8 defs, np_m5, np_t19 MG,
  ho-ha3mgun (+single) 3 MGs (pintle posts only, W0025), gun_carrier Bren (mgun bone has no mesh; mgun.ply in the
  folder is not used by the model). Aircraft guns (il-2 rear gun_back.ply, ju-52 turret_mgun.ply): left, Q10 is
  open and the aircraft .mdl files are vanilla (not in the mod).
- A8: 20 defs changed (ba11, ba64, m20, m8grayhound, mk2daimler x3, ho-ha3mgun x2, m3 family x8, csaba39m,
  csaba40m, gun_carrier_3_inch). Kept (faces are outer plates, interior false): ab41, lancia1ZM (armoured bonnet),
  np_m15a1 / np_m5 / np_t15 / np_t19 / np_t48 (+en, us) engine.vol, ha-to (W0021: the box faces are the outer
  engine deck; it keeps armor_engine 15/8/8/8). Aircraft engines: Q10.
- A9: 7 defs (ab41 model name; 6 defs def block name). Component names "Gun" (ba11, csaba39m, m8, mk2daimler x3)
  are part names, not volume names: not changed (owner question below).
- A11: Matilda I not in batch 01. Leftovers (m2halftrack_2, m4a3m, L3, sdkfz303): not in batch 01.

## Checks run

- avdiff before -> after, 23 defs: only intended rows. gun_breech GONE additional_components/... NEW
  <elev>/gun_breech (same 25 / 30); engine 6 MM rows 10 (or 9/13, or area 25) -> 5; NEW mgun / mgun1 / mgun2 /
  mgun2 rows 6; ab41 Turret GONE / turret NEW with the same figures; ha-to hole_bod rows show only a def line
  shift (0 -> 0). File: E:\arsenal-tmp\wave28\FIX\01-w2\avdiff.txt.
- Interior: gun_breech interior true on both; engines still interior true on all changed defs.
- defcheck (whole mod, as64): 2 findings, both the flashlight lamp bone (not this batch), as before.
- After PNGs looked at (ab41, np_m15a1, gun_carrier_3_inch in detail; the rest value-only): barrels sit on the
  MG meshes, gun_carrier breech dashed (i8) in the centre tunnel, engine reads 5.
- Not run in the game.

## Seen, for the owner / coordinator

- Wave 1 W1198 (ba11): its "mgun1" box sits on the coaxial DT (bone mgun1 under gun_rot, place mgun2), not the hull
  MG as its row says. Not undone; the hull MG now has its own "mgun" box.
- ha-to model: the base of the mortar tube hangs 0.4 m behind the rear plate (gun.ply base piece); the breech box
  was kept inside the hull length.

## Questions for the owner (one line each)

- Mortar carriers (gun_carrier_3_inch, ha-to): keep a breech box at the tube base, or use robz_breech_none (no
  breech block on a mortar)?
- ha-to breech box: 0.50 x 0.35 x 0.35 m inside the 300 mm tube, smaller than the > 130 mm norm: fine?
- A8 figure 5 for armoured car / half-track engines [I]: confirm, or another figure?
- Component names "Gun" (6 defs): rename to "gun" too (touches damage scheme part names, x defs)?
- Aircraft gun barrels (il-2 rear gun, ju-52 dorsal MG): add with Q10, needs mod copies of vanilla .mdl or def blocks?

# Batch 13 model fixes, 2026-12-11 (RobZ Realism 1.31.0)

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh." Nothing was run in the game. Nothing committed. No x file changed (see x follow-up).
VEH = resource/entity/-vehicle. Backups: E:\RobZ Realism\backups\modelfix\13\<path relative to the mod>.
After sheets: E:\RobZ Realism\armour-sheets\review-2026-12-11\after\<kind>\<name>.png, JSON in
E:\arsenal-tmp\wave28\FIX\13\json. Each changed block carries a dated owner comment with "Was:".

## Fixes

| Row(s)              | Unit(s)              | Volume            | Old -> new                      | Cl  | Pick | N |
|---------------------|----------------------|-------------------|---------------------------------|-----|------|---|
| W0653               | crusaderaa2          | gun (def line)    | dead block -> commented out     | R   |      | 1 |
| W0640               | brummbar_early       | engine rear       | 45 -> 20                        | H>G |      | 2 |
| W0625               | zis_30               | engine            | t(10 15 15 7) -> t(7 7 7 7)     | H>G |      | 3 |
| W0623               | wespe, wespe_ger2    | mantlet rear      | 15 -> 10                        | M>G |      | 4 |
| W0638               | bishop               | body1, body2      | 60 (area) -> 40 own, top 22     | H>G |      | 5 |
| W0638               | bishop               | body3-body6       | 60 (area) -> 60 own (same read) | H>G |      | 5 |
| W0643               | challenger_a30, _43  | ring (new)        | open gap -> ring band 22        | Q1  | [I]  | 6 |
| W0620, W1052, W1053 | toldi1_rocket        | gun (new)         | no volume -> box, 2             | G   | [I]  | 7 |
| W0648               | cometa34, _elite_gun | body4 right strip | rear 0.1 -> right 42.5          | M   | [I]  | 8 |

Notes (what was wrong, what was done, source, x follow-up):

1. crusaderaa2.def `{volume "gun" {thickness 25}}` named no model volume: crusaderaa.mdl has gun1 and gun2 (own
   blocks 10 on the next lines). Line commented out; no reading changes. x: none (the _x/_xx defs have no such line).
2. brummbar_early.def armor_engine t(10 10 45 20) -> t(10 10 20 20). Rear engine plate 45 had no source.
   [G] GoH sturmpanzer4.ext engine1 and engine2 rear 20, equal to the hull rear (body1 rear 20 in the def).
   x: none (brummbar_early_x/_xx defs carry no armor_engine).
3. zis_30.def armor_engine t(10 15 15 7) -> t(7 7 7 7). [G] GoH ussr/tank_light/zis30/zis30.ext engine1 and
   engine2 thickness 7 (Komsomolets engine housing). x: none (zis_30_xx.def has no armor_engine).
4. wespe.def and wespe_ger2.def mantlet {rear 15} -> {rear 10}; old cp1251 comment kept. [G] GoH wespe.ext
   gun_shield 10 on every face. mantlet.vol lives in the game pak, so the value was fixed, not the face.
   x: none (wespe_xx, wespe_ger2_xx have no mantlet slots).
5. bishop.def: area body(60 60 60 22) gave the casemate 60. Area set to 0; every body volume now has own slots:
   body1 (casemate) and body2 (casemate front) {thickness 40 {top 22} {bottom 22}}; body3, body4, body5, body6
   {thickness 60 {top 22} {bottom 22}} (their reading is unchanged). [G] GoH eng/tank_medium/bishop/bishop.ext
   body4 cabin main and body5 cabin front 40, top 22. x: no bishop x folder found.
6. challenger_a30.mdl new `{Volume "ring" {Cylinder 18 2.9} {Bone "body"} {Position 4.69 -0.12 10.66}}`: the raised
   turret left an open gap between body.vol top (z 30.7 units) and turret.vol bottom (z 33.0). World box of the band
   x -15.0..21.0, y -18..18, z 30.4..33.3 (centred on the turret bone x 3.0). Both defs: `{volume "ring" {tags
   "body"} {component "body"} {thickness 22}}`. Value [G] GoH challenger_a30.ext turret5 "Turret ring" 22, below
   hull side 29 and turret side 63 (coordinator Q1 rule) [I]. x: add the same Volume to challenger_a30_xx.mdl on its
   body bone and the ring line to challenger_a30_xx.def and challenger_a30_43_xx.def.
7. toldi1_rocket.def: the 215 mm launcher had no hit volume (rule 15, gun scan). Def-level `{Volume "gun" {Box 21.79
   5.05 12.44} {Bone "215_gun_rot_1"} {Position 0 -1.69 0}}` from rocket00.ply and rocket01.ply in that bone frame
   (x -10.90..10.89, y -4.21..0.84, z -6.22..6.22 units; one box over both rockets and the gap) [I]. Area gun set to
   0; gun 2 [E], the Calliope tube figure (BALANCE.md rocket tubes 25 -> 2); gun_breech keeps 15 as its own value.
   No GoH Toldi. x: toldi1_rocket_xx.def: add the same box if the wreck keeps bone 215_gun_rot_1, value 2.
8. cometa34/body4.vol (shared by cometa34_elite_gun through cometa34.mdl): the two thin side strips of the lower
   front plate (plane groups at y +19.1 and -19.1) were tagged left and rear; the right one read rear 0.1 while the
   left read 42.5. Group 8 set to right (2 SIDE bytes, vol.js); now both read the side 42.5 [I: the strips face
   mostly rearward on the mesh, so the owner may want both on the side value or both 0.1]. x: same 2 bytes in
   cometa34_xx/body4_live.vol if its mesh is the same (compare first).

## Rows not fixed

| Row(s)                      | Unit(s)                 | Why                                                          |
|-----------------------------|-------------------------|--------------------------------------------------------------|
| W0618                       | toldi1, _rocket, toldi2 | needs a mesh tool: body1 bottom is one coplanar group (inner |
|                             |                         | joint 0.1 and the overhang); side bytes cannot split it      |
| W0633                       | achilles, _elite_gun    | needs a mesh tool: same, body2/body3 bottom group            |
| W0637                       | archer                  | needs a mesh tool: turret/body4 undersides coplanar with     |
|                             |                         | inner faces                                                  |
| W0652, W0655                | crusader family         | needs a mesh tool: engine underside overhangs body3 rear by  |
|                             |                         | 0.27 m in one plane group; body3 top join the same           |
| W0644                       | challenger_a30, _43     | needs a mesh tool: hull and turret split into GoH plates     |
| W0645                       | challenger_a30, _43     | GoH has no separate mantlet or cupola volume (turret7 front  |
|                             |                         | 102, turret6 gun hole 60); nothing to convert. Left          |
| W0646                       | chi-he                  | false alarm [I]: the 50 band in the top view is the inward   |
|                             |                         | sloped turret front and cheeks seen edge-on                  |
| W0651, W0654                | crusader family         | already sourced: GoH crusader_mk1.ext glacis 9, turret 20/23 |
| W0660                       | grant_m3, _m3r          | already sourced: GoH m3_lee.ext:77 38.1 cast -> 32.3         |
| W0647                       | chi-to, chi-to_2        | already sourced: MACE cupola 75 cast -> 68                   |
| W0649                       | cromwell_mk_iv          | already decided: BALANCE section 11, owner 39/44/46          |
| W0621                       | toldi2                  | already sourced: WT wiki 20+13 add-on; no GoH Toldi          |
| W0650                       | cromwell family         | owner question, see Q list (internal mantlet)                |
| W0990, W0991                | crusaderaa2             | scan wrong: cylinder 13.70 = gun1.ply length; the 2.10 m     |
|                             |                         | includes the gun_rot receiver mesh                           |
| W1285, W1286                | cromwell_mk_vi, _viii   | scan wrong: front at the muzzle, rear at the breech; A15     |
| W1048, W1049, W1080, W1146, | grant, chi-he, chi-to   | scan wrong [I]: each mantlet sits flush on its hull/turret   |
| W1147                       |                         | face (scan measured against the gun_rot mesh)                |
| W1447, W1448, W1449, W1450, | toldi1, wespe, chi-nu,  | GUNS.md:245-246 wrong-bone 0.5 rows: mantlet bone is right   |
| W1451, W1452                | crusaderaa2             | (elevating mount / traverse-only shield). Left               |
| W1145                       | brummbar_early          | mantlet sphere on body: a sphere does not turn. Left         |
| W1262, W1263, W1226, W1227, | toldi1, grant, zis_30   | MG barrel without gun volume: no precedent, no component     |
| W1102                       |                         | for tank MGs (Q6). Left                                      |
| W0622                       | wespe, wespe_ger2       | false alarm: "detail13" is detail3, box fits its mesh, spare |
|                             |                         | track 7.5 per A6                                             |
| W0642                       | brummbar_early          | no sister set: stug4g has no inbody/crew volumes either [I]  |
| W0626                       | zis_30                  | ot_floor is by design (owner 2026-12-04 "Do all of it for    |
|                             |                         | all", Q11)                                                   |
| 21 Q19 rows                 | see below               | gun_breech at the model origin: left (game test decides)     |

Q19 rows left: W1123 W1124 W1148 W1149 W1210 W1211 W1256 W1308 W1309 W1317 W1318 W1323 W1356 W1405 W1406 W1478
W1479 W1490 W1491 W1492 W1493.

## Questions for the owner (Q rows)

- W0619 toldi1/_rocket/toldi2 body2 rear-low and top 0.1: inner joint faces or real plates? (rule 7, unsure)
- W0627 zis_30 body1 front and bottom 0.1: inner joint faces or real plates? (rule 7, unsure)
- W0634 achilles body4 top 0.1 seen only in the legend: leave hidden faces as they are? (Q15)
- W0661 grant_m3/_m3r body4 bottom 0.1 seen only in the legend: leave hidden faces as they are? (Q15)
- W0635 archer body1/body5: the gun end is the rear; which end gets the driver front figure? (front-end question)
- W0641 brummbar_early detail15/detail17 rear boxes 20: which soft-part figure for this stowage? (rule 4)
- W0659 grant_m3/_m3r gun_breech 0 against the gun figure 26: which value? (Q18)
- W0666 achilles hole_ot_ring: does a no-hit ring marker count as the turret ring, or add a band? (Q1)
- W0650 cromwell family: GoH has an 88.9 mantlet on gun_rot; ours sits behind the turret front face (internal).
  Keep a second layer in the gun opening or not?

## Requests for shared files

- set/interaction_entity/robz_rocket_launchers.inc (and the robz_rl / robz_rlck tags): the Toldi 215 mm launcher
  (toldi1_rocket) now has a gun volume of 2; it is not in the launcher break / cook-off blocks. Add it if wanted.

## Seen, not in the findings

- brummbar_early engine sides read 10 (box turned), GoH sturmpanzer4.ext engine sides 30: not my row, left.
- bishop: the casemate front plate (body2) also read 60 before; now 40 with the casemate (GoH body5 cabin front).
- cometa34 top view: "not labelled body1 0.1" (reviewer note 1, second half) not checked further.

## Checks

- One armorview --batch run, 11 defs, all ok (after PNGs listed above; JSON in FIXjson).
- avdiff before -> after: crusaderaa2 0 (dead line, as meant); brummbar_early 1 (engine rear 45 -> 20); zis_30 4
  (engine 7 all round); wespe, wespe_ger2 1 each (mantlet rear 15 -> 10); bishop 36 (body1/body2 60 -> 40, body3-6
  same values, now own slots); challenger_a30, _43 7 each (ring band new, 22); toldi1_rocket 13 (gun box new, 2;
  gun_breech 15 now own); cometa34, _elite_gun 0 slot changes. Face check in the JSON: the right view of cometa34
  listed body4 0.1 before and not after (only body4 42.5). No other row changed.
- Sheets looked at: challenger ring band shows on every side view at 22; toldi1_rocket gun box sits on the
  rockets (2); bishop casemate reads 40, lower hull 60.
- defcheck: 2 findings before and after (flashlight LAMP_GLASS_BONE_MISSING x2, not this batch); none on my defs.
- Not run in the game.

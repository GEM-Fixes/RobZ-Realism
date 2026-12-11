# changes-02-w2: model fix wave 28, batch 02, second wave (owner answers of 2026-12-11)

Worker 02 (second wave). Nothing was run in game. Nothing committed. No x file touched (follow-ups in section 3).
Backups: E:\RobZ Realism\backups\modelfix\02-w2\<path in MOD>, each file before its first change.
Before JSON (state after wave 1): E:\arsenal-tmp\wave28\FIX\02-w2\before\. After JSON: ...\02-w2\after\.
After sheets (overwrite wave 1): review-2026-12-11\after\btr\ humber, m16, m2halftrack_2, np_sdkfz231,
np_sdkfz251_16, sdkfz234_1, sdkfz234_3, np_sdkfz234_1, np_sdkfz234_3, np_sdkfz234_4; after\car\np_sdkfz251_16.
Edit script and list: E:\arsenal-tmp\wave28\FIX\02-w2\apply2.js, edits.js. Tags: [M] mesh measure, [I] my pick.
Every changed block carries a dated comment quoting the owner answer and a "Was:".

## 1. Per answer

| ans | defs done / left | summary                                                                            |
|-----|------------------|------------------------------------------------------------------------------------|
| A1  | 0 / 0            | No def of batch 02 has gun_breech: all use armoredcar.ext armor_light_btr /         |
|     |                  | armor_medium (armor_btr), which never call new_components (armoredcar.ext:271-280; |
|     |                  | no gun_breech row in any before JSON). Nothing to move, no robz_breech_none needed. |
| A2  | 0 / 1            | Only ring row left: W0412 (car + btr np_sdkfz251_10). Not done, see section 2.     |
| A3  | 0 / 0            | No gun_breech (as A1).                                                             |
| A4  | 0 / 0            | CARVALUES.md lists no batch 02 def; armoured np_sdkfz251 car copies stay.           |
| A5  | -                | note only, nothing in batch 02.                                                     |
| A6  | 3 defs / ~18     | Barrel meshes in the vehicle model: done (231 coax MG, 251/16 two flame nozzles,   |
|     |                  | btr + car). MGs drawn by an attached weapon item (no barrel mesh in the model):     |
|     |                  | not done, owner question Q-A6 in section 4.                                         |
| A7  | -                | cannon worker.                                                                      |
| A8  | 4 / 0            | humber, m16, sdkfz234_1, sdkfz234_3 interior engine boxes -> 5. Other engine       |
|     |                  | volumes of the batch are the outer bonnet / deck polyhedra: kept.                   |
| A9  | 8 def files / 1  | Def blocks "Gun" -> "gun" in 8 defs. humber.mdl (Crew, Body1, Turret, Gun) is not   |
|     |                  | in the batch file list: request in section 4.                                       |
| A10 | -                | nothing (already F2).                                                               |
| A11 | -                | Matilda I not in batch 02.                                                          |
| +   | 1 / 0            | m2halftrack_2 open-top floor box ot_floor added (leftover from the breech worker).  |

## 2. Changes

| unit / file                 | ans | old -> new                  | measure / source, notes                                  |
|-----------------------------|-----|-----------------------------|----------------------------------------------------------|
| humber humber.def           | A8  | engine 15 -> 5 [I]          | W0028. Box interior on the sheet (no face seen); 15 came |
|                             |     |                             | from shared armoredcar.ext:108; def line after include.  |
| humber humber.def           | A9  | block Gun -> gun            | def side only; names match without case, no value change |
| m16 m16.def                 | A8  | engine 10 -> 5 [I]          | interior box, m16.def own block                          |
| m16 m16.def                 | A9  | block Gun -> gun            | model volume already gun (wave 1)                        |
| sdkfz234_1 def              | A8  | engine 10 -> 5 [I]          | interior box                                             |
| sdkfz234_3 def              | A8  | engine 10 -> 5 [I]          | interior box                                             |
| sdkfz234_1, sdkfz234_3,     | A9  | block Gun -> gun            | cosmetic (case-free match), avdiff 0 on the np_ defs     |
| np_sdkfz231, np_sdkfz234_1, |     |                             |                                                          |
| np_sdkfz234_3, _234_4 defs  |     |                             |                                                          |
| np_sdkfz231 sdkfz231.mdl    | A6  | none -> mgun Cylinder       | W1107 coax MG34: mgun.ply on bone mgun, z -13.5..0.4 u,  |
| + def                       |     | 0.6 x 13.9 u, 6 mm          | r 0.6 u [M]; 6 = MG barrel (A6), no component as the    |
|                             |     |                             | ba11 / mk2daimler precedent. Fits the mesh in the json.  |
| np_sdkfz251_16 btr + car    | A6  | none -> flamer1, flamer2    | W0413: flamer*.ply nozzle tube x 0.9..16.0 u, r 0.66-0.77|
| sdkfz251_16.mdl + defs      |     | Cylinder 0.75 x 15.1 u, 6   | (slice) [M]; on bones flamer1/2 (follow traverse and     |
|                             |     |                             | elevation); 6 [I] (MG barrel figure, no projector source)|
|                             |     |                             | Rest pose points the nozzles outward, so the sheet span  |
|                             |     |                             | grows to 2.6 m wide: that is the mesh, not an error.     |
| m2halftrack_2 m2_2.mdl      | +   | none -> ot_floor 1 mm       | copied m2.mdl:890-894 (same hull, same body bone) + def  |
| + def                       |     |                             | block as m2halftrack.def:166 (op_in, able clear). Draws  |
|                             |     |                             | interior.                                                |

Checks: avdiff before/after on all 11 defs: only the intended rows (engine 6 slots x4 defs; NEW mgun; NEW flamer1/2
x2; NEW ot_floor; 0 on the np_234 rename-only defs and nothing else on the others). defcheck on a scratch copy of
the changed unit folders + properties (E:\arsenal-tmp\wave28\FIX\02-w2\dcmod): 0 findings, 115 files. Looked at the
after PNGs of the shape changes (np_sdkfz251_16, np_sdkfz231, m2halftrack_2); value-only changes are on interior
boxes (not drawn as faces) or rename-only.

## 3. x file follow-ups (not done)

| unit           | x file work                                                                                   |
|----------------|-----------------------------------------------------------------------------------------------|
| humber         | humber_xx.def:24 engine -> 5; :28, :32 block Gun -> gun; humber_xx.mdl Body1/Turret/Gun ->    |
|                | lower case (with the living humber.mdl rename, section 4).                                    |
| m16            | m16_xx.def:77 engine -> 5.                                                                    |
| sdkfz234_1/_3  | sdkfz234_1_xx.def:21, sdkfz234_3_xx.def:21 engine -> 5 if the wreck box is the interior box.  |
| np_sdkfz231    | no wreck folder in this batch; if a 231 wreck keeps bone mgun, copy the mgun cylinder + 6.    |
| np_sdkfz251_16 | no wreck in batch; same if a wreck keeps flamer1/2 bones.                                     |

## 4. Not done, questions for the owner (one line each)

- Q-A6: about 30 MG places in ~18 defs (m2halftrack x3, m4halftrack, m3a1scout x3, np_sdkfz234_3, np_sdkfz250_1 x2,
  np_sdkfz250_10, the np_sdkfz251 family btr + car front / rear MG) show the MG from the attached weapon item, no
  barrel mesh in the vehicle model: add a 6 mm cylinder on the link bone along the mgun -> foresight line, or skip?
- W0412 ring (A2): the 251/10 Pak 36 sits on an open pedestal over the open bay; below the shield is the open
  fighting compartment, not a turret ring: leave without a band (my reading), or add one anyway?
- A9 request: humber.mdl (not in the batch list) has Crew, Body1, Turret, Gun (+ bone Turret): rename to crew,
  body1, turret, gun by the coordinator (values do not change, names match without case).
- A9: component "Gun" in np_sdkfz231, np_sdkfz234_1/_3/_4, sdkfz234_1/_3 defs left as is (part names tie to the
  damage scheme): rename to gun too?
- A8: shared armoredcar.ext:108 gives every interior engine box of armoured cars 15; lower the shared default to 5?
- A8 figure 5 for light armour is the [I] default of ANSWERS.md, no BALANCE source: confirm.
- Flame nozzle wall 6 [I]: any figure for the 251/16 projector tube?

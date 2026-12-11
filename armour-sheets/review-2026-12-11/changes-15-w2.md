# Changes, model fix batch 15, second wave (Shermans: owner answers A1..A11 of 2026-12-11)

Owner answers: E:\arsenal-tmp\wave28\FIX\ANSWERS.md. Every changed block has a dated 2026-12-11 comment with the
owner words and the old value. NOTHING WAS RUN IN THE GAME: all of it is untested in game [T]. x files not changed
(see the x follow-up). Nothing committed. Backups: E:\RobZ Realism\backups\modelfix\15-w2\ . Before JSON (state
after wave 1): E:\arsenal-tmp\wave28\FIX\15-w2\before\ ; after JSON: E:\arsenal-tmp\wave28\FIX\15-w2\after\ ;
after sheets: review-2026-12-11\after\tank_medium\ (23 defs, one batch run, overwrites the wave 1 after sheets).
Scripts: E:\arsenal-tmp\wave28\FIX\15-w2\scr\apply.js (all edits), apply2.js (breech moved back on 7 defs),
mgmeasure.js (MG barrel measure). Folders below are under resource/entity/-vehicle/tank_medium/.

## Per answer

| Ans | Defs | Result                                                                                         |
| --- | ---- | ---------------------------------------------------------------------------------------------- |
| A1  | 23   | 20 armed defs: gun_breech on the elevating bone at the breech + size define; 3 m4a3m defs:     |
|     |      | ("robz_breech_none"). 0 left.                                                                  |
| A2  | 0    | no ring band left open in batch 15 (m4a1 + m4a1_eng ring done in wave 1).                      |
| A3  | 0    | no gun_breech reads 0 (all read 25, jumbos 30; sheets checked).                                |
| A4  | 0    | no car in batch 15.                                                                            |
| A6  | 16   | hull MG barrel Cylinder added (15 mdl, 16 defs). Coax and .50 pintle: no mesh on the bone      |
|     |      | (the weapon model is not part of the tank model), nothing to cover. Fireflies, m4a3m: no hull  |
|     |      | MG mesh.                                                                                       |
| A8  | 16   | interior engine box t(40 38 38 22) / jumbo t(30 76 38 22) -> t(10). 0 left.                    |
| A9  | 0    | no capitalised volume names in batch 15 (sheet scan).                                          |
| A11 | 0    | no Matilda I in batch 15.                                                                      |
| lo  | 3    | m4a3m, m4a3m_eng, m4a3m_eng_single: hand line -> ("robz_breech_none").                         |

## A1 gun_breech (owner "No game test" / "1 move"), measured with FIX\coord\breech.js

Def lines: `(define "robz_breech_box" {Box ..})` just before the class macro, place line after the gun_breech
thickness line. Values kept (25, jumbos 30). Was: bone additional_components/gun_breech at the model origin,
{Box 10 10 10}. Checks: every after json has id .../<elev bone>/gun_breech, interior true, no view label.

| Def(s)                                   | Gun         | Box      | Bone    | Position          | Behind trunnion |
| ---------------------------------------- | ----------- | -------- | ------- | ----------------- | --------------- |
| m4a1, m4a1_eng                           | 75 mm M3    | 10 7 7   | gun_rot | -5 0.24 0.05      | 0 - 0.5 m       |
| m4a1_76w, m4a1_76w_eng                   | 76 mm M1    | 10 7 7   | gun_rot | -10 -0.34 -0.16   | 0.25 - 0.75 m * |
| m4a3_105                                 | 105 mm M4   | 14 10 10 | gun_rot | -12 -0.26 -0.66   | 0.25 - 0.95 m * |
| m36b1                                    | 90 mm M3    | 10 7 7   | gun_rot | -19.72 -0.12 0.11 | 0.74 - 1.24 m   |
| m4a3_75, m4a3_zippo, m4a3c               | 75 mm M3    | 10 7 7   | gun_rot | -5 -0.26 -0.02    | 0 - 0.5 m       |
| m4a3e2_jumbo                             | 75 mm M3    | 10 7 7   | gun_rot | -10 0.22 0.2      | 0.25 - 0.75 m * |
| m4a3e2_jumbo_76, _vet                    | 76 mm M1    | 10 7 7   | gun_rot | -10 0.17 0.22     | 0.25 - 0.75 m * |
| m4a3e8                                   | 76 mm M1    | 10 7 7   | gun_rot | -5 -0.35 -0.14    | 0 - 0.5 m       |
| m4a3e8_fury                              | 76 mm M1    | 10 7 7   | mantlet | -10 -0.76 -0.68   | 0.25 - 0.75 m * |
| m4a4, m4a4_tulip                         | 75 mm M3    | 10 7 7   | gun_rot | -5 -0.27 -0.02    | 0 - 0.5 m       |
| m4a4_firefly, _elite_gun, _vet, _tulip   | 17 pdr      | 10 7 7   | gun_rot | -5 -0.66 0        | 0 - 0.5 m       |
| m4a3m, m4a3m_eng, m4a3m_eng_single       | none        | -        | -       | robz_breech_none  | -               |

`*` first try at the trunnion showed through the turret front edge / sides on the sheet: moved 5 units back
(as pz4h), one trial redraw, then interior [I]. m36b1: the M36 gun mesh has the breech behind the pivot, so the box
covers its rear end (open-top turret, still interior on the sheet). m4a3c: main gun = 75 mm, not the T34 tubes;
tulips: main gun, not the rockets. m4a3_zippo: 75 mm main gun kept beside the flame projector. m4a3m: the wave 1 hand
line (`{able {Visible 0} {Obstacle 0} {Contact 0}}`, still took bullets and blast) commented out, skip form added;
the sheet now marks the box "not hit by shells".

## A6 hull MG barrel volumes (owner "6 add them")

mdl block (before `{Volume "ram"`): `{Volume "<n>" {Cylinder r L} {Bone "<n>"} {Matrix34 0 0 -1 / 0 1 0 / 1 0 0 /
centre}}`, Cylinder = the front 60 % of the MG mesh (the barrel out of the ball mount), axis along the bone x
[M] [I]. Def line `{volume "<n>" {thickness 6}}`: MG barrel 6 (BALANCE barrel rule, as the wave 1 MG barrels on
ba11 / csaba / Lancia) [E]. Name matches no area, own value read. No component / tags (the defs have no MG
component; wave 1 precedent the same) [I]. Was: none. All new MG volumes are seen from outside on the sheets.

| mdl                                    | Name  | Mesh      | Cyl r x L (u) | Centre (bone)    | Defs                 |
| -------------------------------------- | ----- | --------- | ------------- | ---------------- | -------------------- |
| m4a1/m4a1.mdl, m4a1_eng/m4a1.mdl       | mgun1 | mgun2.ply | 0.45 x 5.25   | 5.18 -0.01 0     | m4a1, m4a1_eng       |
| m4a1_76w/, m4a1_76w_eng/m4a1_76w.mdl   | mgun1 | mgun2.ply | 0.45 x 5.25   | 5.18 -0.01 0     | m4a1_76w, _eng       |
| m4a3_105, m36b1, m4a3_75, m4a3_zippo,  | mgun  | mgun.ply  | 0.49 x 5.04   | 5.63 0 0         | those + jumbo_76_vet |
| m4a3c, m4a3e2_jumbo, m4a3e2_jumbo_76,  |       |           |               |                  |                      |
| m4a3e8 (.mdl each)                     |       |           |               |                  |                      |
| m4a3e8_fury/m4a3e8.mdl                 | mgun1 | mgun1.ply | 0.49 x 5.03   | 1.68 0.03 0      | m4a3e8_fury          |
| m4a4/m4a4.mdl, m4a4_tulip.mdl          | mgun  | mgun.ply  | 0.45 x 5.25   | 5.68 0 -0.01     | m4a4, m4a4_tulip     |

Not added: coaxial MG (bone mgun2 under gun_rot, no mesh) and .50 pintle (turret_mgun / mgun_rot, no mesh: the
weapon item draws its own model); m4a4_firefly set (no hull MG in the model), m4a3m (MG only on the roof mount,
no mesh; its mgun_shield1/2 stay).

## A8 interior engine boxes (owner "8 if the face is enclosed by other polygons then engines should just be some
## realistic number")

16 defs: m4a3_105, m4a3_75, m4a3_zippo, m4a3c, m4a3e2_jumbo, m4a3e2_jumbo_76, m4a3e2_jumbo_76_vet, m4a3e8, m4a3m,
m4a3m_eng, m4a3m_eng_single, m4a4, m4a4_tulip, m4a4_firefly, m4a4_firefly_elite_gun, m4a4_firefly_vet.
`("armor_engine" t(40 38 38 22))` (jumbos t(30 76 38 22)) -> `t(10)`: the engine Box lies 0.1-0.6 m inside the hull
skin on every side (bbox vs hull bbox; sheet: interior), so 10 = the A8 tank figure [I] (no interior engine figure
in RULES / BALANCE). Sheets now read engine 10 on all six slots.
Kept (faces are the outer deck / rear plates, engine.vol polyhedron seen from outside): m36b1, m4a1, m4a1_eng,
m4a1_76w, m4a1_76w_eng, m4a4_firefly_tulip. Kept: m4a3e8_fury (interior since wave 1, reads front 10 firewall and
0.1 elsewhere; not hull figures, so not an A8 case).

## x file follow-up (after owner review)

- Wreck _x / _xx defs do not call the class macros: no gun_breech line needed unless a wreck mdl / def names it
  (grep at x time).
- A6: copy the new mgun / mgun1 Volume block into each x / xx mdl whose skeleton keeps the mgun / mgun1 bone
  (m4a1_x / _xx, m4a1_76w_x / _xx, m4a3_105_xx, m4a3_75_x / _xx (m4a3_75 and m36b1), m4a3_zippo, m4a3c, jumbo,
  jumbo_76, m4a3e8, m4a4_xx, m4a4_tulip_xx) and the `{volume "<n>" {thickness 6}}` line into the matching _xx defs
  (wreck volume = living value).
- A8: the _xx defs that repeat the engine value: 10 on every slot for the 16 defs above.
- m4a3m_xx defs: nothing (no gun_breech there unless grep finds one).

## Checks

- avdiff before -> after, 23 defs: only gun_breech rows (GONE additional_components/..., NEW <elev>/gun_breech),
  new mgun / mgun1 rows (6 mm), engine MM rows on the 16 A8 defs, and on m4a3m x3 the gun_breech rows 25 -> 0
  "not hit by shells". Nothing else. armorview 23 ok, 0 problems, notInModel empty.
- PNG looked at: m4a3_75 (breech i11 in the turret, mgun on the bow, engine 10), m36b1 (breech in the turret),
  m4a3e8_fury (breech in the turret, mgun1). The other 20 checked through the json (interior flag, view labels,
  engine rows) and avdiff only.
- defcheck (whole mod, as64): 2 findings, both LAMP_GLASS_BONE_MISSING in inventory, same as wave 1, none here.

## Not done / notes

- A5, A7, A10: not this batch's work (note only / cannon worker / done).
- Mantlets, turret plates behind mantlets, turret .vol files: not touched (mantlet job).
- First wave left questions stand as written in changes-15.md (0.1 edge strips, m36b1 / tulip crew + outer engine,
  fury interior set, m4a1 interior set, 76w turret2 box, jumbo mantlet place, M4A4 side slot, roof chamfer bands,
  firefly inventory2 right 25). Nothing re-decided.

## Questions for the owner

- MG barrel volumes have no component: should a hit on them break anything (e.g. a new "mgun" component that
  disables the hull MG place), or stay a plain 6 mm hit volume as on the wave 1 armoured cars?
- Interior engine 10 on all six slots on 16 Shermans (was 40 / 38 / 22 hull-like): confirm 10, or another figure?
- Fury engine reads 0.1 on five slots (interior since wave 1): raise to 10 like the other Shermans?

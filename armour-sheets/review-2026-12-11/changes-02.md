# changes-02: model fix wave 28, batch 02 (2026-12-11)

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh". Worker 02. Nothing was run in game. Nothing committed. No x file touched (follow-ups in 2).
Backups: E:\RobZ Realism\backups\modelfix\02\<path in MOD>, each file before its first change.
After sheets: review-2026-12-11\after\btr\*.png and after\car\np_sdkfz251_10.png. JSON and avdiff output:
E:\arsenal-tmp\wave28\FIX\02\json and avdiff.txt. Each changed block carries a dated owner comment with "Was:".
Tags: [G] GoH reference (converted, nothing copied), [H] historical, [M] mesh measure, [I] my pick, [T] needs a test.

## 1. Fixes made (51 rows: 21 fixed, 12 Q, 18 left with a reason)

| row         | unit / file        | old -> new       | cls | what was wrong, what was done, source                   |
|-------------|--------------------|------------------|-----|---------------------------------------------------------|
| W0035       | m16 m16.def body1  | 0.1 -> 6.35      | M   | Rear slot of body1.vol = sloped lower rear underside    |
|             |                    |                  |     | (faces 10-11, seen), not an inner face [M]; 1/4 inch    |
|             |                    |                  |     | [G] m16_mgmc.ext body 6.4.                              |
| W0036 W0958 | m16 m16.mdl        | 1 box -> 4 cyl,  | M G | One 0.49 m gun box lay across the quad mount (crossed), |
| W1014-17    | m16.def            | 11               |     | barrels uncovered: replaced by one cylinder per barrel  |
|             |                    |                  |     | on bones gun1-gun4 (1.63 m [M], r 1.0 u [I]); names     |
|             |                    |                  |     | gun, gun2-gun4 (B13); def blocks gun2-4 as Gun (11,     |
|             |                    |                  |     | A14/A15).                                               |
| W0041 W0044 | m2halftrack,       | none -> 6.35     | M   | Cab rear face (body2) read its inner 0.1 below the      |
|             | m2halftrack_2,     |                  |     | floor, open to the rear: new def box body8              |
|             | m4halftrack defs   |                  |     | (vol_body_plate_lower) at world x -0.10..-0.02, y       |
|             |                    |                  |     | +-1.0, z 0.53..1.07 m [M]; [G] m2_halftrack.ext body    |
|             |                    |                  |     | 6.4.                                                    |
| W0040 W0045 | m2.mdl m2_2.mdl    | none -> 2 / 2    | M   | No interior set: inbody + inbody1 copied from           |
|             | m4.mdl             |                  |     | m16.mdl:779-788 (same hull mesh, same body bone) [M];   |
|             |                    |                  |     | area armoredcar.ext:299, :304. Both draw interior. No   |
|             |                    |                  |     | engine box (name is the hood, B13).                     |
| W1024       | m4halftrack m4.mdl | none -> 5 [I]    | G   | 81 mm tube had no gun volume: cylinder on bone gun,     |
|             | def                |                  |     | 1.69 m, r 1.2 u, from gun.ply to foresight1 [M]; def    |
|             |                    |                  |     | gun, tag gun, part gun. GoH m4_mortar_carrier has a     |
|             |                    |                  |     | barrel volume (gun 8, GoH scale, not copied); 5 = what  |
|             |                    |                  |     | the mod 81 mm tubes read [I].                           |
| W0049       | m3a1scout          | z -5.03 -> -11.4 | M   | Fuel box stood above the floor, seen from the top:      |
|             | m3a1_white.mdl     |                  |     | moved 6.37 u down inside body2 (world z 0.57-0.73 m),   |
|             |                    |                  |     | now interior [M][I].                                    |
| W0051       | m3a1scout def      | 12 -> 12.7       | H G | Front above sides: shutter and door flaps (shield       |
|             |                    |                  |     | macro) 1/2 inch [G] GoH m3a1_commander.ext armor4 12.7, |
|             |                    |                  |     | body and engine 6.4 (hull already 6.35).                |
| W0069       | np_sdkfz234_1 def  | 10 -> 8          | R G | Sloped upper plates over the engine (engine faces       |
|             |                    |                  |     | 4,5,8,9, 50 deg, seen from top) read 10: engine         |
|             |                    |                  |     | left/right 8 [G] sdkfz234_1.ext body4 base 8; the deck  |
|             |                    |                  |     | itself is body top 5 already.                           |
| W0073       | np_sdkfz250_11     | 14.5 -> 8        | M   | Engine side faces 32-37 sat in the front slot (14.5     |
|             | engine.vol         |                  |     | patch): side bytes 32-34 -> left, 35-37 -> right via    |
|             |                    |                  |     | vol.js (6 bytes) [M]. Used by sdkfz250_1, _10, _11      |
|             |                    |                  |     | mdls.                                                   |
| W0077       | np_sdkfz250_9      | 0.1 -> 10        | M   | Rear faces 52-54 sat in the front slot (0.1 open top):  |
|             | turret.vol         |                  |     | side bytes -> rear via vol.js (3 bytes) [M].            |
| W0079       | np_sdkfz250_9 def  | 8 -> 10          | R G | Driver front plate (body.vol faces 22-23): body front   |
|             |                    |                  |     | 10 [G] sdkfz250a_9.ext body3 front 10, as np_sdkfz250_1 |
|             |                    |                  |     | / 250_7.                                                |
| W0076       | np_sdkfz250_7 mdl  | none -> 5 [I]    | G   | Mortar had no volume: cylinder on bone gun 1.17 m r 1.1 |
|             | def                |                  |     | u from gun.ply to foresight1 [M]; def gun, part gun; 5  |
|             |                    |                  |     | as mortars/sgrw_34 reads [I]; no GoH 250/7. Draws       |
|             |                    |                  |     | interior (inside the bay catch box).                    |
| W0081       | np_sdkfz251_1,     | 8 -> 5.5         | G   | Belly = body.vol rear slot (faces 12-17) [M]: body rear |
|             | _1_late, _4, _10,  |                  |     | 5.5 [G] GoH sdkfz251b.ext body1-3 bottom 5.5.           |
|             | _16 (btr)          |                  |     |                                                         |
| W0083 W0411 | np_sdkfz251_10 btr | 15 -> 5          | R   | Turret volume = Pak 36 shield: 5 by the gun shield rule |
|             | + car defs         |                  |     | (owner 59.7 a, BALANCE gun shields Pak 36 5).           |
| W0103       | sdkfz234_1 def     | live -> comment  | M   | crew named, no crew volume in the model (interior is    |
|             |                    |                  |     | inbody, inbody1, engine, inventory): dead block kept as |
|             |                    |                  |     | a comment.                                              |

avdiff (before json vs after): only the intended rows changed. m16 36 (gun -> gun1-4, body1 rear), m2halftrack 21,
m2halftrack_2 21, m4halftrack 28, m3a1scout 19 (shield 12.7, fuel interior), np_sdkfz234_1 2, np_sdkfz250_9 7
(one is a line number move of mesh_cap), np_sdkfz250_7 7, np_sdkfz251_1/_1_late/_4/_16 1 each, np_sdkfz251_10 7,
car np_sdkfz251_10 6, sdkfz234_1 0 (dead line), np_sdkfz250_1/_10 0 (side bytes are face level; the sheet shows
the 14.5 side patch gone). Volume boxes checked against the meshes in the after json (barrels, tubes, fuel, body8).

defcheck: the whole-mod run timed out (PC load); a scratch copy of the changed btr unit folders (59 files, MOD
not touched) gave 0 findings. car np_sdkfz251_10 was not in that copy (one thickness value only, no bone block).

## 2. x file follow-ups (after the owner review)

| row             | x file work                                                                                        |
|-----------------|----------------------------------------------------------------------------------------------------|
| W0035           | m16_xx def: body1 rear 6.35.                                                                       |
| W0036 W1014-17  | m16_xx.mdl: the same 4 barrel cylinders on gun1-gun4 if the wreck keeps those bones; _xx def       |
|                 | gun2-gun4 11.                                                                                      |
| W0079           | np_sdkfz250_9_xx def: body front 10.                                                               |
| W0077           | np_sdkfz250_9_xx: same 3 side bytes if its turret vol is a copy (check the triangle order first).  |
| W0073           | sdkfz250_1_xx: check its engine vol for the same front-slot side faces.                            |
| W0081           | sdkfz251_1_xx defs: body rear 5.5 (copy of body.vol: check the slot).                              |
| W0069 W0103     | sdkfz234_1_xx: engine left/right 8 if it repeats np_sdkfz234_1 engine; drop crew if named.         |
| others          | m2 / m4 / m3a1 / 250_7 / 251_10: no x folder in this batch.                                        |

## 3. Rows not fixed

| row         | unit                   | question or reason                                                           |
|-------------|------------------------|------------------------------------------------------------------------------|
| W0028       | humber                 | Q7: interior engine box with the hull figure?                                |
| W0037       | m16                    | Q: bumper figure, m16 10 against m2 0: which is right?                       |
| W0042       | m2halftrack            | Q11: inventory box 2 on the open rear: keep?                                 |
| W0043       | m2halftrack_2          | Q11: canvas cover volume shield: name and figure?                            |
| W0071       | np_sdkfz234_3, _4      | Q: 1 mm bay_floor strips on the belly: edge seen side-on? A shot from below  |
|             |                        | decides.                                                                     |
| W0074       | np_sdkfz250_1, _10     | Q17: tracks 20 on soft half-tracks?                                          |
| W0082       | np_sdkfz251_1 family   | Q: belly bay_floor strips, as W0071.                                         |
| W0085       | np_sdkfz251_17         | Q: shrink the Flak stand or lower its figure?                                |
| W0086 W0414 | np_sdkfz251_1w         | Q: rack supports sup1-sup6 / Wurfrahmen frame figure?                        |
| W0410       | np_sdkfz251_10, _1w    | Q N-597: drop or supply the missing extension files (EXTENSION_MISSING       |
|             |                        | sdkfz251_10.mdl:18, :737).                                                   |
| W0413       | np_sdkfz251_16         | Q6: car weapon / MG volumes.                                                 |
| W1107       | np_sdkfz231            | Q6: car weapon gun volume.                                                   |
| W0075       | np_sdkfz250_10         | Q: turret35.ply shows no shield plate (0.7 m block, off centre) and GoH has  |
|             |                        | no 250/10: add a Pak 36 shield box, 5 mm?                                    |
| W0406       | car np_sdkfz251 x6     | Q7: np 251 models (btr too) have no interior set; engine is the nose         |
|             |                        | polyhedron, so an interior engine box needs a new name. Fit a set to this    |
|             |                        | hull?                                                                        |
| W0412       | np_sdkfz251_10         | Q1 ring: gap under the raised Pak 36 mount; needs a look in the model        |
|             |                        | viewer.                                                                      |
| W0070       | np_sdkfz234_3          | Needs a mesh tool: body.vol has no free slot (all 6 hold real plates), so    |
|             |                        | the closed top over the open bay (faces 56-59, reads 5) cannot get 0.1;      |
|             |                        | hole_bay and holed should let rounds pass [T].                               |
| W0078       | np_sdkfz250_9          | Scan wrong: turret.ply has the pivot post down to the floor (2.3 u at the    |
|             |                        | base); turret1 matches it, under the roof.                                   |
| W0080 W0408 | np_sdkfz251 btr + car  | Shared request (engine_2.vol not in batch), see section 3.                   |
| W0050       | m3a1scout              | No change: shieldl1/l2/r3 match their meshes (windscreen shutter, door       |
|             |                        | flaps).                                                                      |
| W0052       | m3a1scout              | No change: floor 6.35 = GoH m3a1_commander body 6.4 [G].                     |
| W0067       | np_sdkfz231            | No change: the 0.1 labels are edge slivers; no exposed face reads <= 1 mm    |
|             |                        | [M].                                                                         |
| W0072       | np_sdkfz250_1, _10     | No change: no exposed front face reads 0.1 (edge labels; bay floor top is    |
|             |                        | inner) [M].                                                                  |
| W0084       | np_sdkfz251_17         | No change: GUNS offset 0.                                                    |
| W1025 W1026 | np_sdkfz251_9,         | Scan wrong: gun + gun1 together cover muzzle to mantlet; the rest of the     |
|             | np_sdkfz234_3          | mesh is the breech inside.                                                   |
| W1028       | sdkfz234_3             | Scan wrong [I]: split barrel, the tube is in gun_rot.ply, gun.ply holds the  |
|             |                        | muzzle part only.                                                            |

## 4. Requests for shared or out-of-batch files

- engine_2.vol (btr/np_sdkfz251_1, car/np_sdkfz251_1, btr/np_sdkfz251_9, identical copies): side bytes of faces
  10 and 11 -> rear (5). The exposed nose belly (faces 12/13) reads their plane group, now bottom 0.1, then rear 8.
- m2halftrack_2: def has no open-top block and m2_2.mdl no ot_floor box; not added here (needs the otfinal block).

## 5. Seen, not in the review

- m2halftrack rear view still labels a small body2 0.1 strip at a lower corner beside body8 (edge) [I].
- engine.vol of np_sdkfz250_11 is also used by sdkfz250_11.mdl: the side fix applies there too.
- m16 Gun def block has able Visible 0 / Obstacle 0 / Contact 0: the four barrels keep that, as the old box did.
- car np_sdkfz251_10 draws with EXTENSION_MISSING (sdkfz251_10.mdl:18, :737), as before (W0410).
- np_sdkfz251 btr models have no interior set either (same as W0406).

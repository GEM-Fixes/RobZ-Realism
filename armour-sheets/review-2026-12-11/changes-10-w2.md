# Wave 28 model fixes, batch 10, second wave (owner answers of 2026-12-11)

Owner answers 2026-12-11 (FIX\ANSWERS.md A1..A11). Worker 10-w2, 2026-12-11. Nothing was run in the game: every
change below is [T] (needs a game test). No x file was changed. Nothing committed.
Backups: E:\RobZ Realism\backups\modelfix\10-w2\ (same paths as in the mod).
Before json: E:\arsenal-tmp\wave28\FIX\10-w2\before\. After sheets: armour-sheets\review-2026-12-11\after\
tank_light\, tank_heavy\, and the kind folder of each def. Scripts: E:\arsenal-tmp\wave28\FIX\10-w2\apply.js,
apply2.js (byte-safe, CRLF kept, anchors matched once). Every def / mdl line carries a dated comment quoting the
owner words. Off-limits units, mantlets, turret .vol files, shared files: not touched.

## 1. A1 gun_breech moved to the real breech (owner "No game test" / "1 move")

Measured with FIX\coord\breech.js, size by the BREECH.md calibre norm. Define placed before the class macro, place
line after it. Was: bone additional_components/gun_breech at the model origin, {Box 10 10 10}, not on the gun.
Value read is unchanged (own line or class gun area) unless named.

| Unit(s)                    | Gun    | Size (define) | Place line, bone / Position (u) | Note                      |
|----------------------------|--------|---------------|---------------------------------|---------------------------|
| pz6bh (body.inc: pz6bh,    | 88 mm  | Box 10 7 7    | gun_rot -10 -0.23 -0.55         | breech.js gave -5: box    |
| pz6bh_ss), pz6bh_ger2,     |        |               |                                 | showed through turret     |
| pz6bh_vet, pz6bh_ace       |        |               |                                 | front; moved back 5 u [I] |
| pz6e, pz6e_ger2,           | 88 mm  | Box 10 7 7    | gun_rot -5 0.08 0.91            | was 1.10 m under the gun  |
| pz6e_hungarian, pz6e_ace,  |        |               |                                 |                           |
| veteran_tiger, pz6h        |        |               |                                 |                           |
| sturmtiger                 | 380 mm | Box 18 12 12  | gun_rot -9 0.01 0.27            | reads 80 (class gun area, |
|                            |        |               |                                 | tank_unarmed.ext:1606)    |
| bt42                       | 114 mm | Box 14 10 10  | gun_rot -7 0.58 7.93            |                           |
| bt5                        | 45 mm  | Box 8 6 6     | gun_rot -6.15 0.43 -0.68        |                           |
| bt7_35, bt7_35k, bt7_37_0, | 45 mm  | Box 8 6 6     | gun_rot -9 0.12 -0.22           | breech.js gave -4: poked  |
| bt7_37_1                   |        |               |                                 | through turret front [I]  |
| l335c                      | 20 mm  | Box 6 5 5     | gun_rot1 12 0 0.16              | breech.js gave 3: poked   |
|                            |        |               |                                 | 5 cm over the roof [I]    |

No main gun, `("robz_breech_none")` after the class macro (no hit, no blast):
- l335: two MGs only. bm_8_24: rocket rails only.
- l35lf: flamethrower, no breech. Note: W0548 was listed under A3 (reads 0); the skip form was used instead of
  giving it a value, because there is no gun to carry a breech (owner question 1).

## 2. A3 gun_breech reading 0

Only l35lf in this batch: handled by the skip form above. No other batch def reads gun_breech 0 (after json).

## 3. A6 MG barrel volumes, 6 mm (owner "6 add them")

Form as wave 1 (t60, mk2daimler, ba11): Volume cylinder in the mdl on the weapon bone, def `{volume .. {thickness 6}}`,
no component line. Sized on the weapon mesh (mgun.ply / coaxial mesh).

| Unit(s)                             | mdl block (units)                                        | Def line          |
|-------------------------------------|----------------------------------------------------------|-------------------|
| pz6e, pz6e_ger2, pz6e_hungarian     | pz6e/pz6e.mdl: "mgun" Cylinder 0.55 5.24, Bone mgun,     | mgun thickness 6  |
| (share pz6e.mdl)                    | Matrix34 rot, at 4.79 0.03 0.03 (jacket x 2.17..7.41)    |                   |
| pz6e_ace                            | pz6e_ace/pz6e.mdl: same block                            | mgun thickness 6  |
| veteran_tiger                       | veteran_tiger/pz6e.mdl: same block                       | mgun thickness 6  |
| pz6h                                | pz6h/pz6h.mdl: same block                                | mgun thickness 6  |
| sturmtiger                          | sturmtiger.mdl: Cylinder 0.55 5.24 at 4.94 0 0.11        | mgun thickness 6  |
| bt7_35, bt7_35k, bt7_37_0, bt7_37_1 | own .mdl: "mgun" Cylinder 0.45 8.36, Bone coaxial_mgun,  | mgun thickness 6  |
|                                     | Position 0 -0.06 3.33 (covers W1174-W1177)               |                   |
| l35lf                               | l35lf.mdl: "mgun1" Cylinder 0.35 4.2, Bone shooter01, at | mgun1 thickness 6 |
|                                     | -2.184 0.026 -0.05 (copy of the l335 gun1 geometry)      |                   |
Was: no volume on these barrels (bullets and shells passed through). 12 defs.

Not done (no barrel mesh on the bone, nothing to size a cylinder on): pz6bh family hull MG (mgun_rot2 has no mesh),
AA MGs (mgun2 no mesh), Tiger I and bt5 coaxial (no mesh bone), bt42 (no MG).

## 4. A8 interior engine boxes (owner "8 if the face is enclosed by other polygons ...")

Figure [I] by ANSWERS.md: 10 on tanks, 5 on light armour. Checked on the before sheets: engine faces not seen from
outside (fully enclosed) = changed; engine faces forming the outer deck / plates = kept.

| Unit(s)                           | Old -> new                               | Note                               |
|-----------------------------------|------------------------------------------|------------------------------------|
| pz6bh_body.inc (pz6bh, pz6bh_ss), | ("armor_engine" t(40 80 80 40)) -> t(10) | enclosed by hull volumes           |
| pz6bh_ger2                        |                                          |                                    |
| pz6e, pz6e_ger2, pz6e_hungarian,  | t(10 82 82 25) -> t(10)                  | enclosed                           |
| pz6e_ace, veteran_tiger           |                                          |                                    |
| sturmtiger                        | t(40 82 82 40) -> t(10)                  | enclosed                           |
| bt5                               | t(13) -> t(5) [I]                        | light armour figure                |
| bm_8_24                           | 12 (class engine area,                   | new own line after the class macro |
|                                   | tank_unarmed.ext:717) -> t(5) [I]        |                                    |
Kept (engine polyhedron forms the outer deck): pz6bh_vet, pz6bh_ace, pz6h.

## 5. Leftovers: L3 interior boxes (BREECH.md step 7, place form, no shape line)

l335, l335c, l35lf: the new_components 0.5 m cubes stood at the model origin and showed outside the small hull.
Placed in body units: internal_components, turret_drive, vertical_drive at Position -10 0 12; transmission at
0 0 11. Was: model origin, 1 m up. After: all interior (l35lf internal_components was not interior before).

## 6. Not in this batch / nothing to do

A2: no ring band left open (bt42, bt5 done by the wave 1 worker). A4: no CARVALUES row in batch 10.
A5, A7, A10: not unit work here. A9: no capitalised volume names in the batch. A11: Matilda I not in batch 10.

## 7. x file follow-ups (not changed)

- Wreck _x / _xx defs do not call the class macros: no gun_breech or engine line goes there unless a wreck def or
  mdl names them (grep the wreck folders of pz6bh, pz6e, pz6h, sturmtiger, bt*, l3*, bm_8_24 before the x pass).
- The new mgun / mgun1 cylinders: copy into the wreck .mdl only where the bone mgun / coaxial_mgun / shooter01
  exists in the wreck skeleton, with a def `{volume "mgun" {thickness 6}}` line.

## 8. Questions for the owner (one line each)

1. l35lf: flamethrower, so skip form for gun_breech instead of A3 "give value" - OK?
2. bm_8_24 engine: class 12 -> own 5 [I] - OK, or keep the class figure?
3. Sturmtiger gun_breech reads 80 from the class gun area (W0497) - keep, or give it a lower own figure?
4. New MG barrel volumes have no component: should an MG barrel hit damage the weapon (component line)?
5. l335 gun / gun1 still read 15, above the MG 6 rule - bring to 6?
6. bt5 engine 13 -> 5 [I] - OK?

## 9. Checks done

- before / after armorview --batch (one process at a time), 22 defs, after run EXIT 0.
- Every gun_breech: id on the elevating bone, interior true, no view label; skip defs show no hit.
- avdiff: only intended rows (gun_breech GONE / NEW, engine MM, mgun NEW, L3 box moves) plus tank_unarmed line shifts.
- defcheck on the batch defs: 0 findings (2 LAMP_GLASS in flashlight.def, not this batch).
- After PNGs looked at; pz6e, pz6bh, l35lf, bt7_35 checked closely: fine.
- Nothing was run in the game.

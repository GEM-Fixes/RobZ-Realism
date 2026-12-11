# Batch 16 model fixes, second wave, 2026-12-11 (worker 16-w2)

Owner answers of 2026-12-11 (ANSWERS.md A1..A11) applied to batch 16. Off limits and not touched: mk4, mk4_42, mk6,
mk6_42, pz3e (mantlet job), mantlets, turret .vol files, x files, shared files.
Defs in scope (27): m7 m7_eng m7518 m9053 m9053_vet mk2a mk3 mk3_43 nashorn nashorn_ger2 nashorn_ss ostwind
ostwind_ger2 pz3 pz3_ger2 pz3_l pz3j pz3_m pz3_m_ss pz3_m_flamer pz3n pz3n_42 pz3n_ss pz3f pz3f_ger2 pz4d pz4f.
Scripts: E:\arsenal-tmp\wave28\FIX\16-w2\scr\apply.js, fix2.js (byte-safe, latin1, CRLF kept, anchors matched once).
Backups: E:\RobZ Realism\backups\modelfix\16-w2\. Every changed block has a dated comment quoting the owner words.
Nothing was run in the game. Nothing committed. Positions in bone units (20 per metre), bboxes in metres.

## A1 gun_breech moved to the breech (25 defs) and skip form (1 def)

Size define before the class macro, place line after it (BREECH.md). Measured with coord\breech.js. All [I].

| Unit(s)                         | File (lines)             | Gun / box            | Bone / Position (was: origin)  | Interior |
|---------------------------------|--------------------------|----------------------|--------------------------------|----------|
| m7, m7_eng                      | own defs                 | 105 mm, Box 14 10 10 | gun_rot -7 -2.01 6.55          | no (1)   |
| m7518                           | m7518.def                | 75 mm, Box 10 7 7    | Gun_rot -5 -0.14 0.03          | yes      |
| m9053, m9053_vet                | own defs                 | 90 mm, Box 10 7 7    | Gun_rot -5 0.05 0.08 (2)       | yes      |
| mk2a                            | mk2a.def                 | 40 mm, Box 6 5 5     | gun_rot -3 -0.08 0             | yes      |
| mk3, mk3_43                     | own defs                 | 40 mm, Box 6 5 5     | gun_rot -3 -1 0.38             | yes      |
| ostwind, ostwind_ger2           | own defs                 | 37 mm, Box 6 5 5     | gun_rot -6.79 -0.41 -4.84      | yes      |
| nashorn, nashorn_ss             | nashorn_body.inc         | 88 mm, Box 10 7 7    | gun_rot -24.03 -2.71 0.34      | yes      |
| nashorn_ger2                    | nashorn_ger2.def         | 88 mm, Box 10 7 7    | gun_rot -24.03 -2.71 0.34      | yes      |
| pz3, pz3_ger2                   | own defs                 | 50 mm, Box 8 6 6     | gun_rot -4 -0.21 -0.89         | yes      |
| pz3_l                           | pz3_l.def                | 50 mm, Box 8 6 6     | gun_rot -8 -0.21 -0.89 (3)     | yes      |
| pz3_m, pz3_m_ss                 | pz3_m_body.inc           | 50 mm, Box 8 6 6     | gun_rot -8 -0.21 -0.89 (3)(4)  | yes      |
| pz3j, pz3f, pz3f_ger2           | own defs                 | 50 mm, Box 8 6 6     | gun_rot -8 -0.05 -0.93 (3)     | yes      |
| pz3n, pz3n_ss / pz3n_42         | pz3n_body.inc / own def  | 75 mm, Box 10 7 7    | gun_rot -9 -0.21 -0.9 (3)(5)   | yes      |
| pz4d                            | pz4d.def                 | 75 mm, Box 10 7 7    | gun_rot -5 0.09 -1.28          | yes      |
| pz4f                            | pz4f.def                 | 75 mm, Box 10 7 7    | gun_rot -5 0.1 -1.29           | yes      |
| pz3_m_flamer                    | pz3_m_flamer.def         | flame projector      | ("robz_breech_none") (6)       | not hit  |

(1) M7 is open-topped: the box sits in the open fighting compartment and is seen only from above, as the real
    breech is. Left so [I].
(2) breech.js put the box over the rear end of the breech mesh (1.21 m behind the trunnion); that is behind the turret
    volume and showed from the sides, rear and below. Moved to front face at the trunnion, inside the turret volume.
(3) At the trunnion the box showed through the narrow Pz III turret front (left / top / right views); moved back
    0.2 m along the bore (one trial run). pz3 / pz3_ger2 (pz3j.mdl) were interior at the trunnion and stay there.
(4) breech.js misread gun_m.ply (muzzle behind the pivot); pz3_m.mdl has the same gun_rot / gun bones as pz3_l.mdl,
    so the pz3_l bore axis is used.
(5) breech.js found no barrel on the short KwK 37 mesh; bore axis from the pz3n.mdl gun bone (y -0.21, z -0.90).
(6) No breech: no target, able clear (sheet: "not hit by shells"); its old thickness 25 line stays, harmless.

Check: every after json gives gun_breech on the elevating bone (gun_rot / Gun_rot), values unchanged (24-39).

## A3 gun_breech reading 0: none in batch 16 (all read the gun figure already). Not done: 0 to do.

## A2 ring bands: nothing open in the allowed units. W0779 (mk6) is off limits (mantlet job); W0771 mk3 had no open
gap (wave 1); mk4 band was wave 1 and mk4 is off limits.

## A4 car values: no cars or trucks in batch 16.

## A6 MG barrel volumes (10 mdl, 14 defs / incs)

New mdl volumes, Cylinder r 0.28 u, length 2.91 u (0.15 m) = front 60 % of the MG34 mesh, along the bone x (forward
checked from the bone world axis), Matrix34 as batch 15. Def line `{volume "mgunN" {thickness 6}}` (A6 MG 6 mm). [M][I]

| mdl                                      | Volumes (centre x)              | Defs / incs with the 6 mm line               |
|------------------------------------------|---------------------------------|----------------------------------------------|
| pz3j, pz3_l, pz3j_kwk38, pz3_m,          | mgun1 hull (3.35), mgun2 coax   | pz3, pz3_ger2, pz3_l, pz3j, pz3_m_body.inc,  |
| pz3_m_flamer, pz3n, pz3f                 | (2.75)                          | pz3_m_flamer, pz3n_body.inc, pz3n_42, pz3f,  |
|                                          |                                 | pz3f_ger2                                    |
| pz4d, pz4f                               | mgun1 hull, mgun2 coax (0.97)   | pz4d, pz4f                                   |
| ostwind                                  | mgun1 hull (0.97)               | ostwind, ostwind_ger2                        |

Not done, no MG mesh in the tank model: m7 (.50 on ring: bones mgun_rot / mgun2 carry no mesh; the gun is the
weapon item; mgun_rot volume 10 exists), m7518 (Breda 38: bones mgun_rot / mgun, no mesh), mk2a / mk3 / mk3_43 (Besa
coax has no bone or own mesh). m9053, nashorn: no MG mount. pz3e: off limits.

## A8 interior engine boxes -> 10 (24 defs)

Every engine box with armorview interior true (no face in any view) and hull figures. [I] 10 for tanks.

| Unit(s)                                   | Old -> new                                      |
|-------------------------------------------|-------------------------------------------------|
| m7, m7_eng                                | ("armor_engine" t(30 38 38 20)) -> t(10)        |
| mk2a                                      | t(30 70 55 22) -> t(10)                         |
| mk3, mk3_43                               | area 25 (tank_unarmed class) -> new t(10) line  |
| ostwind x2, pz3f x2                       | t(30 30 30 20) -> t(10)                         |
| pz3, pz3_ger2, pz3_l, pz3j, pz3_m(+ss),   | t(30 30 50 20) -> t(10)                         |
| pz3_m_flamer, pz3n(+ss), pz3n_42          |                                                 |
| pz4d / pz4f                               | t(30 30 20 12) / t(30 30 20 22) -> t(10)        |
| nashorn, nashorn_ss (inc), nashorn_ger2   | own block 20 / front 10 / rear 10 / left 15 /   |
|                                           | right 10 ([G] GoH engine1/2 hull faces) -> 10;  |
|                                           | old block kept as comment                       |

Kept (faces are outer plates, interior false): m9053 / m9053_vet engine 10/20/32 (W0764), m7518 engine 20.

## A9 capitalised names (2 mdl)

m7518.mdl and m9053.mdl: Engine, Inventory, Crew -> engine, inventory, crew. No def names them. Values unchanged
(engine 20 / 10-32, inventory 0.1, crew 1). W0759 (m7518 crew / inventory boxes at the body1/body2 seam, not inside the
hull) is renamed only; moving them inside is not done (owner question below).

## A11 Matilda I: not in batch 16. Leftovers (m2halftrack_2, m4a3m, L3, sdkfz303): not in batch 16.

## Checks

- Before: one armorview batch run of the 27 defs (state after wave 1) -> E:\arsenal-tmp\wave28\FIX\16-w2\before\.
- One trial run (11 defs, breech moves) -> 16-w2\trial\. After: one batch run, 27 ok, 0 problems ->
  armour-sheets\review-2026-12-11\after\tank_medium\*.png, json 16-w2\after\.
- avdiff (16-w2\avdiff.txt): only gun_breech, engine, mgun1 / mgun2 and the renamed rows change. No other row.
- defcheck (whole mod, as64): 2 findings, both flashlight LAMP_GLASS_BONE_MISSING, none in batch 16.
- PNGs looked at: pz3j (trial state, before the move back), pz4f, m7 after; the other sheets checked through the json
  (interior flags, ids, values), not each picture by eye.

## x file follow-up (after the owner review)

| Fix | x files                                              | Needed                                          |
|-----|------------------------------------------------------|-------------------------------------------------|
| A1  | x\*_x / *_xx defs of these units                     | wrecks do not call the class macros: nothing,   |
|     |                                                      | unless a wreck mdl names gun_breech (none seen) |
| A6  | x\pz3n_x, pz3n_xx, pz3f_x, pz3f_xx, pz4f_x, pz4f_xx, | add mgun1 / mgun2 cylinders if the wreck keeps  |
|     | ostwind_xx mdl                                       | the MG bones (mostly not needed on wrecks)      |
| A8  | x\nashorn_xx, pz3n_xx, pz3f_xx, ... defs             | engine figure 10 if the wreck def sets engines  |
| A9  | x\m9053_x\m9053_x.mdl, x\m9053_xx\m9053_xx.mdl       | rename Engine / Inventory / Crew if present     |
|     | (m7518_x / _xx likewise)                             |                                                 |

## Questions for the owner

- A1: open-topped M7 keeps its breech box visible from above (true to the vehicle): fine, or tuck it lower?
- A1: pz3_m_flamer treated as no main gun (skip form): fine?
- A6: m7 .50, m7518 Breda 38 and the 2 pdr Besa coax have no MG mesh in the tank model: leave without barrel volume?
- A8: nashorn engine was a GoH-sourced own block (10-20); now 10 like the others: fine?
- W0759: m7518 crew / inventory boxes still stand at the body1/body2 seam outside the hull skin: move them inside?

# Wave 28 model fix, batch 03 second pass: changes for owner review (2026-12-11)

Rows the first batch 03 worker left "not reached": W0104 W0128 W0132 W0134 W0136 W0137 W0152.
Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh." Nothing was run in the game. Nothing committed. No x files changed (follow-ups below).
Before state = the files after the first worker (its edits kept). Backups: E:\RobZ Realism\backups\modelfix\03b\.
Model units 20 per metre. Measures (scratch E:\arsenal-tmp\wave28\FIX\03b\js): gap.js = vertical rays, hull top
against turret bottom; probe.js = 294 surface points of a test box against the skin union; frontray.js = first
face hit from ahead with the side it reads. After sheets: armour-sheets\review-2026-12-11\after\btr\<name>.png.

## Fixes

| row   | unit (defs)             | old -> new                          | cl | [I] | source                            |
|-------|-------------------------|-------------------------------------|----|-----|-----------------------------------|
| W0128 | staghound               | no ring -> ring cylinder 26.8       | Q1 | [I] | GoH staghound_mk1.ext turret3 32  |
|       |                         |                                     |    |     | cast x 0.8378; gap.js             |
| W0134 | staghound_e1            | no ring -> ring cylinder 26.8       | Q1 | [I] | as W0128                          |
| W0136 | staghound_mk3           | no ring -> ring cylinder 20         | Q1 | [I] | GoH staghound_mk3.ext turret2 20  |
|       |                         |                                     |    |     | (rolled 1:1, r 0.78 m); gap.js    |
| W0104 | sdkfz234, sdkfz234_ger2 | no interior set -> inbody, inbody1, | M  | [I] | as sister sdkfz234_1; probe.js    |
|       |                         | inventory, inventory1 (2/2/2/0.1)   |    |     | 0/294 outside; armoredcar.ext     |
| W0152 | zgkw303f                | no interior set -> inbody 2 (cab)   | M  | [I] | probe.js 0/294; car.ext:321       |

### Per fix: what was wrong, what was done, x-file follow-up

- W0128 / W0134 staghound, staghound_e1: body top z 1.62..1.65 m, turret volume bottom z 1.70..1.73 m: an open
  5 to 11 cm wedge, widest at the rear. Added `{Volume "ring" {Cylinder 15 3} {Bone "body"} {Position 6.0028
  -0.0158 12.16}}` in staghound.mdl and staghound_e1.mdl (r 0.75 m on the turret axis, z 1.60..1.75 m; stays under
  the 0.86 m turret half width at any turret angle, so it is seen only in the gap), and
  `{volume "ring" {tags "body"} {component "body"} {thickness 26.8}}` in both defs. 26.8 = the GoH ring figure
  converted (cast 32 x 0.8378), equal to the turret side, not thicker. Cylinder: one figure on every face (E5).
  x follow-up: add the same cylinder block to staghound_xx.mdl / staghound_e1_xx.mdl (bone body exists there)
  and `ring` 26.8 to staghound_xx.def / staghound_e1_xx.def; the _x mdls have no volumes.
- W0136 staghound_mk3: hull roof z 1.61..1.64 m; the turret underside reaches 1.56 m in the middle but rises to
  1.66..1.82 m at the sides and rear (wedge up to 18 cm at the rear). Added `{Cylinder 16 4}` on bone body at
  `-0.5028 0 12.26` (r 0.80 m, z 1.58..1.78 m; GoH ring r 0.78 m; turret half width 0.99 m) and `ring` 20,
  tags / component body. x follow-up: same block in staghound_mk3_xx.mdl and `ring` 20 in staghound_mk3_xx.def.
- W0104 sdkfz234 / ger2 (shared sdkfz234.mdl): added text boxes on bone body, all inside the hull skin
  (0 of 294 points outside, armorview interior true): inbody x -0.40..1.60 y +-0.45 z 0.95..1.75 m (fighting
  compartment, mesh bodyinside.ply x -0.61..2.85), inbody1 (driver) x 1.60..2.20 y +-0.40 z 0.95..1.50,
  inventory / inventory1 x -0.20..0.80, |y| 0.50..0.70, z 1.20..1.60 (side racks as on 234_1). No def lines:
  values come from armoredcar.ext defaults as on sdkfz234_1 (inbody / inbody1 2 with able clear bullet / blast,
  inventory 2 explosive, inventory1 0.1 explosive). The engine (outer, engine deck 5 from W0105) is left.
  x follow-up: the four boxes into sdkfz234_xx.mdl (wreck defs get the same names from armoredcar.ext if they
  include it; check sdkfz234_xx.def / sdkfz234_ger2_xx.def).
- W0152 zgkw303f: added inbody box in the cab (body + body2), x -0.30..0.50 y +-0.60 z 0.85..1.35 m,
  0 of 294 points outside, interior true; value car.ext:321 inbody 2, no bullet / blast. The engine volume stays:
  it is the hood armour ahead of the cab (no hull plate in front of it). inventory was moved by worker 03 (W0153).
  x follow-up: same box into zgkw303f_xx.mdl (and zgkw303f_x.mdl, which carries volumes).

## Rows not fixed

| row   | why                                                                                            |
|-------|------------------------------------------------------------------------------------------------|
| W0132 | scan wrong: every staghound body.vol face reads its own side byte (plane group = own, 40 faces |
|       | measured) and rays from ahead hit front 22 or left / right 19 symmetrically on both corners;   |
|       | no face reads bottom 8 from ahead. The "body 8" front label is an off-plate sliver. No change. |
| W0137 | already decided: staghound_mk3 turret rear 29.7 / sides 23.5 were set 2026-11-30 from GoH      |
|       | staghound_mk3.ext turret1 under "Assume goh is right" (armour split). GoH notes rear = 17 +    |
|       | 12.7, sides = 14 + 9.5 (layered), so rear above sides is the model, not a slip. No lookup.     |

## Questions for the owner

- W0137 side point: GoH turret1 carries CastSteel 0.88 (its note: layered array about 21.5 / 27 mm effective);
  RobZ took 23.5 / 29.7 raw. Apply x 0.88 (20.7 / 26.1) or keep the nominal sum?
- Q1 rings are [I]: confirm the GoH ring figure is the right source (staghound 26.8, mk3 20).

## Requests for shared files

- None.

## Seen, not in the review

- staghound_mk3/body.vol is byte-identical to staghound/body.vol (both fine, see W0132).
- The rings are visible only in the side and rear views under the turret, as intended (not interior).

## Checks

- avdiff (before = P json for staghound / mk3, worker 03 after json for the others): only the new volumes appear
  (ring x3 defs, inbody / inbody1 / inventory / inventory1 on both 234 defs, inbody on zgkw303f); no other row
  changed.
- After sheets drawn in one armorview batch (6 defs, all ok). The worker 03 after sheets of staghound_e1,
  sdkfz234, sdkfz234_ger2 and zgkw303f were overwritten with the newer state (both passes).
- defcheck (as64): no findings on these defs (2 findings elsewhere: LAMP_GLASS_BONE_MISSING).
- Nothing was run in the game.

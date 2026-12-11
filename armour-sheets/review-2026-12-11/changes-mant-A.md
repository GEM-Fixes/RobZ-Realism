# Mantlet build, group A (batches 01, 02, 03, 11) - 2026-12-11

Mod: robz realism mod 1.31.0. Nothing was run in the game. Nothing committed.
Backups: E:\RobZ Realism\backups\mantlet\A\<rel>. Scratch, scripts, logs: E:\arsenal-tmp\wave28\MANTL\build-A\.
Shape rows: E:\arsenal-tmp\wave28\MANTL\build-A\shape-changes.tsv.
After sheets: after\btr\, after\tank_light\ (21 units round 1; ba11, m18 round 2 from the run already going when the
owner order came: "sheets not drawn (owner 2026-12-11)" applies to any later change; none owed, sheets-owed.txt).

Method (follows the ADDED section of BUILD.md, written after the first-lot review):
- all five built units have the mantlet on the turret bone (fixed mantlet), so the plate goes on the turret bone,
  Position 0, inside the mantlet outline; no 0.1 helper volumes; no zero-area faces
- new def line in each unit:
  {volume "plate_mantlet" {tags "turret" "mantlet_plate"} {component "turret"} {thickness 0.1} {able {blast 0}}}
- pass check = reviewer checker (copy of MANTB\review, review.js) at 0 / min / max and 3 elevations between,
  plus the group ray tool rt2 at 0 / +A / -A; both: 0 plate-first rays, 0 gaps, 0 open pit rays

## Built units

| unit     | treatment        | mantlet old -> new          | sources                                     | tag |
|----------|------------------|-----------------------------|---------------------------------------------|-----|
| chi-ha57 | FULL             | 35 -> 25.0 (area macro)     | Tomczyk via en Wikipedia, combat1, USSS34   | I   |
| ke-nu    | FULL             | 30 -> 25.0 (rear 10 kept)   | Tomczyk via en Wikipedia, combat1, USSS34   | I   |
| ha-go    | FULL             | 12 -> same                  | plan                                        | -   |
| lvt4     | PORT 35 %        | 38.1 -> same                | plan                                        | -   |
| m8       | PORT 30 %        | 38.1 -> same                | plan                                        | -   |
| m18      | NONE, value only | 25.4 -> 15.6 (rear 15 kept) | AFV Database, Quartermaster, Osprey 0.75 in | V   |
| ba11     | NONE, value only | turret right 0.1 -> 13      | ray + blast check below                     | V/I |

Cast check (rule A1, round 2), plan column first, then GoH material / real construction:
- m18: plan said rolled; the gun shield was a casting (AFV Database "cast gun mantlet 19 mm"; Osprey: cast gun
  shield 19 to 25 mm). GoH m18_hellcat files carry no cast steel key, so real construction decides: cast.
  Written: cast: nominal 19.05 mm x 0.8171 = 15.6 (was 19.1 written as rolled).
- chi-ha57, ke-nu: rolled, kept at 25.0. Basis: plan column (rolled), Japanese tank armour of the time was rolled
  plate, no source found for a cast mantlet; GoH has no Chi-Ha / Ke-Nu to compare. Tag stays I.

## Ray checks (plate-first / rays, every pose)

| unit     | rt2 0 / +A / -A          | gap before->after | reviewer poses (deg)            | plate-first | pit open |
|----------|--------------------------|-------------------|---------------------------------|-------------|----------|
| chi-ha57 | 0/495024 x3              | 0->0 x3           | 0, -8, 25, 0.25, 8.5, 16.75     | 0/1608828   | 0        |
| ke-nu    | 0/495024 x3              | 0->0 x3           | 0, -12, 14, -5.5, 1, 7.5        | 0/1691332   | 0        |
| ha-go    | 0/495024 x3              | 0->0 x3           | 0, -12, 14, -5.5, 1, 7.5        | 0/1650080   | 0        |
| lvt4     | 0/495024 x3              | 0->0 x3           | 0, -8, 15, -2.25, 3.5, 9.25     | 0/1650080   | 0        |
| m8       | 0/495024 x3              | 0->0 x3           | 0, -20, 40, -5, 10, 25          | 0/1691332   | 0        |

Silhouette flag (not a failure, plate-first stays 0): ke-nu at -12 has 1683 of 5202 plate cells outside the
mantlet silhouette (ke-nu turret bone has +y forward, the checker axis is likely misread); ha-go at +14 has
128 of 13056 cells outside, shielded by the turret front.

Other checks: avdiff before/after = only the mantlet value rows, the new plate_mantlet rows and VOL+ changed;
0 differences on all other defs. defcheck on the whole mod: 2 findings, both flashlight LAMP_GLASS_BONE_MISSING
(not in this group). Front and top views looked at: the plate shows only as an interior part (i5..i7), no 0.1
face seen from outside. m8 turret top 0.1 and mantlet rear 0.1 read the same as before (open top).

Accepted as they are (coordinator decision 5 / lesson 7): ke-nu 1683 of 5202 and ha-go 128 of 13056 plate cells
outside the mantlet silhouette at one end elevation, plate-first 0 and blast off; cut pit walls read the bottom
slot (chi-ha57 8, ke-nu 11, ha-go 9, lvt4 / m8 25.4) and no ray reaches them (pit open 0 at every pose).

## ba11 (round 2): existing 0.1 turret area

The turret right slot 0.1 (vanilla) is used only by 7 faces behind the mantlet (the outer right wall uses
another slot). Ray check (review/ba11chk.js, 168 targets on those faces, 10313 directions, gun 0 / -15 / 12 /
-8.25 / -1.5 / 5.25): 987543 rays enter the turret through a 0.1 face per pose, 0 reach it first. Blast: the
blast reads the face nearest to its centre (edamageblastwave.cpp:289, [I]); for 2174 of 23277 blast centres round
the turret that is a 0.1 face, and a face cannot have blast off on its own. Not fixable without a cut, so the
slot now reads the real turret front 13 (coordinator fallback). Was: 0.1.

## Round 2 checks

Text check def against mdl (chi-ha57, ke-nu, ha-go, lvt4, m8, m18, ba11): every def volume is in the mdl
(gun_breech comes from the shared property files); plate_mantlet has {able {blast 0}} in all five built defs.
defcheck rerun on the whole mod: see build-Adefcheck2.txt. Rear and side-rear directions were not limited
in round 1 (full sphere was used); round 2 built no new plate, so no new targeted ray run was needed.

x follow-up (wreck folders keep the uncut turret, no plate; not touched by rule):
chi-ha57_x, chi-ha57_xx, ke-nu_xx, ha-go_xx, lvt4_xx, m8_x, m8_xx, m18_xx.

## NONE rows, nothing to do

mk2daimler (x3), np_sdkfz234_3, sdkfz250_11, sdkfz7_2, staghound, staghound_e1, marder_3h.
Round 2 NONE for m8grayhound, m5a1, m5a1_eng is superseded by round 3 below (plate pieces built).

## Units not built and why

| unit    | reason                                                                                     |
|---------|--------------------------------------------------------------------------------------------|
| ho-ni_3 | body5.vol is a base game file; no new base game copies without the owner                   |
m24 (round 2 not built) is built in round 3 below. Round 2 staged files stay in build-A/stage and build-A/ovl.

Shared files used outside the group: none.

## Owner notes and questions

- m5a1, m5a1_eng: turret.vol front reads 10 behind turret1; not mantlet work, not changed (owner note).
- ho-ni_3: allow one new copy of base game body5.vol in the mod for the cut?
- m24, m8grayhound, m5a1: built in round 3 as several small pieces inside the mantlet (owner order).

## Round 3: plate pieces behind the mantlet (owner: "You can use multiple polygons")

Units: m24 (13 pieces), m8grayhound (28), m5a1 + m5a1_eng (8, shared m5a1.mdl). Pieces plate_mantlet,
plate_mantlet2 ... are mdl Box volumes on Bone "gun_rot" (Position = box centre, gun_rot frame), each 0.1,
component "turret", tags "turret" "mantlet_plate", {able {blast 0}}. One def line per piece after the
mantlet volume. Backups: backups/mantlet/A/<rel>.r3pre. One row per piece in build-A/shape-changes.tsv.

How: pieces.js lays a grid of 8 x 8 cells over the mantlet outline in the gun_rot frame (cell grown 0.6 must
be inside the outline). Try 1 (box behind the mantlet rear face) failed for m24 and m5a1: hole_man makes the
holed turret see-through, so rays from above reached the rear face of the pieces. Try 2 (kept): each piece
sits wholly inside the mantlet, rear face 0.05 in front of the deepest mantlet rear point, front 0.1 behind
the mantlet front. Cells hit first by any ray were dropped; row runs merged; final check at 12 x 12 targets.
Pieces are 0.002 smaller on each y / z side so no two share a face. hole_man not split (no crew count change).
Cells kept of 32: m24 13, m8grayhound 28, m5a1 32 (as 8 row boxes). Uncovered cells read the mantlet only.

Checks (gun 0 / min / max; rear and side-rear directions not checked by pieces.js):
- pieces.js (az -75..75, el -20..75, 5 deg, + 4 axes, 12 x 12 per face): 0 piece-first at every pose.
- rv3.js, full sphere 10313 directions, 40 targets per piece, mod files read through the fixed dump:
  piece-first / piece before mantlet and turret / thin faces only = 0 / 0 / 0 at every pose
  (rays reaching a piece per pose: m24 5280256, m8grayhound 11550560, m5a1 3382664; per piece in the tsv).
- Raw review.js parity reading counts a ray that clips a piece edge (two crossings merged by the 1e-4 rule,
  odd count, read as entered at t 0) as first: m24 155 / 142 / 139, m8grayhound 820 / 754 / 894,
  m5a1 101 / 130 / 106 of 3.4 to 11.6 million rays. With the real first crossing used, all are 0.
  Every sampled raw case was such a clip [I: engine handling of a merged odd crossing not read].
- Pit open: no turret cut in round 3, no pit. defcheck: 2 flashlight findings only (unchanged).
- Sheets not drawn (owner 2026-12-11): m24, m8grayhound, m5a1, m5a1_eng listed in build-A/sheets-owed.txt.

## Blast off on old plates

Owner: "Just make sure none of the 0.1 backing turret dummy plates are exposed to blasts or hits by themselves".
Five 0.1 plate_mantlet lines from 2026-12-06 took blast. Each line now ends {able {blast 0}}, the same form as
the other plate_mantlet lines, with a dated comment line above it ("Was: blast on"). Script build-A/scr/blastoff.js
(latin1, CRLF kept, anchor found once per file, link count 1 in every file). Backups are in backups/mantlet/A/blastoff.

| file (resource/entity/-vehicle/)       | old line | now                                 |
|----------------------------------------|----------|-------------------------------------|
| btr/staghound/staghound.def            | 60       | comment 60, plate line 61           |
| btr/staghound/staghound_e1.def         | 63       | comment 63, plate line 64           |
| tank_medium/m3grant/m3grant.def        | 30       | comment 30, plate line 31           |
| tank_medium/ostwind/ostwind.def        | 91       | comment 91, plate line 92           |
| tank_medium/ostwind/ostwind_ger2.def   | 91       | comment 91, plate line 92           |

Scan of every def in the mod (build-A/scr/scan01.js): a volume with the mantlet_plate tag, or with a
plate/mantlet name and a 0.1 thickness, still without blast off. After the change only the KV-1 family is
left (kv1s, kv1s_42, kv1s_guard, kv1_40, kv8_41). There, mantlet and mantlet2 have a base of 0.1 with every face
set, and only the left face is 0.1. These are mantlets, not backing plates; they are listed here and not changed.

Hit check (review/rv3.js; full sphere, 10313 directions, 160 targets on the plate). Every plate is an mdl Box on the
turret bone, so the eBox rule from BUILD.md (7) applies: an edge clip counts as a hit at its real first crossing.
"raw" is the odd-count reading. Pit: turret.vol is unchanged since the 2026-11-16 start commit, so there is no
cut and no pit (0 open).

| unit         | gun  | rays    | plate first | no mantlet/turret before | thin faces only | raw odd |
|--------------|------|---------|-------------|--------------------------|-----------------|---------|
| staghound    | -6   | 1608828 | 276836      | 291008                   | 1422            | 0       |
| staghound    | 0    | 1608828 | 250465      | 265003                   | 1422            | 0       |
| staghound    | 15   | 1608828 | 142563      | 158200                   | 1214            | 0       |
| staghound_e1 | -6   | 1608828 | 86091       | 291008                   | 1422            | 0       |
| staghound_e1 | 0    | 1608828 | 76029       | 265003                   | 1422            | 0       |
| staghound_e1 | 15   | 1608828 | 54050       | 158200                   | 1214            | 0       |
| m3grant      | -20  | 1608828 | 0           | 0                        | 0               | 0       |
| m3grant      | 0    | 1608828 | 0           | 0                        | 0               | 0       |
| m3grant      | 9    | 1608828 | 0           | 0                        | 0               | 0       |
| ostwind      | -6   | 1650080 | 102728      | 102769                   | 24944           | 0       |
| ostwind      | 0    | 1650080 | 109228      | 109268                   | 25576           | 0       |
| ostwind      | 45   | 1650080 | 258547      | 258686                   | 31025           | 0       |
| ostwind_ger2 | same as ostwind (same mdl, same plate)                                                  |

At gun 0 (2000-direction sample), the plate-first rays on staghound come from every side, both level and from
above. On ostwind they come mostly from above and from the sides (an open-top turret); on staghound_e1 they come
level from the front and sides. Nothing was rebuilt (coordinator order); this is for the coordinator to decide.
Blast is now off on all five plates, so a blast no longer reaches them; the hits above are still open.

## Old plates fix

Owner: "Just make sure none of the 0.1 backing turret dummy plates are exposed to blasts or hits by themselves".
The 2026-12-06 0.1 plate_mantlet boxes on staghound, staghound_e1 and ostwind / ostwind_ger2 were reached first by
54050 to 276836 rays per gun pose (section above). Script build-A/scr/oldplates.js: latin1, CRLF kept, each anchor
found once, link count 1 in every file. Whole-file backups are in backups/mantlet/A/oldplates. m3grant was not touched.

| unit                     | way | old -> new                                                                       |
|--------------------------|-----|----------------------------------------------------------------------------------|
| staghound, staghound_e1  | (a) | one 0.1 Box 0.6 x 0.8094 x 9.2608 on the turret bone -> 18 0.1 Box pieces on     |
|                          |     | gun_rot, wholly inside the mantlet (25, [G] staghound_mk1.ext), on the gun line  |
|                          |     | (gun bone y -0.39 z 2.22 in the gun_rot frame is covered), blast off, no cut     |
| ostwind, ostwind_ger2    | (b) | 0.1 Box 0.6 x 6.9943 x 10.2853 on the turret bone -> removed (mdl block and both |
|                          |     | def lines). (a) one try: 36 cells, 6 left at the coarse check, 0 at 12 x 12.     |

Source for (b): git 6fdc59aed (2026-12-06) added plate_mantlet as a new volume. It had no figure before, so there is
no earlier turret-front value to give back. The mantlet here is the open gun cradle (7; the real mount had no plate,
see the def comment), and the turret front stays the open 25 turret. Taking the volume out restores the 2026-11-16
start state for this part: gun-axis total, front paths and crew rays are the same as at the start.

Pass check on staghound and staghound_e1 (rv3.js; full sphere, 10313 directions, 40 targets per piece; the eBox rule
from BUILD.md (7), so an edge clip counts at its real first crossing). 9 poses each: gun -6 / 0 / 15 x traverse
0 / 90 / -90. Every pose shows piece first 0, piece before mantlet and turret 0, thin faces only 0, 7425360 rays.
The raw odd-count column (not a fail, BUILD.md (8)) reads 832 to 1005 per pose. Open pit 0: no turret cut, and
turret.vol is unchanged since the start commit. Gun axis: the 0.1 plate is swapped for 0.1 pieces inside the mantlet,
so the total is unchanged apart from the 0.1. Front paths outside the mantlet are unchanged. Crew rays only gain
(the pieces add hits). The pieces are named plate_mantlet ... plate_mantlet18. The tank.inc alert checks the name
plate_mantlet only; the turret tag carries the turret damage for every piece.
Sheets not drawn: staghound, staghound_e1, ostwind, ostwind_ger2 are in build-A/sheets-owed.txt. Rows are appended in
build-A/shape-changes.tsv (a gen.js rerun would drop them; regenerate by appending again).

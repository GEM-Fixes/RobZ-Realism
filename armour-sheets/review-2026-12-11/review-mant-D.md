# Mantlet build group D - independent review (2026-12-11)

Reviewer: read only on the mod (no mod file changed, nothing committed, nothing run in the game, no armorview,
no usage read). Scratch, scripts, logs and JSON: E:\arsenal-tmp\wave28\MANTL\review-D\ (dump.js = fixed copy
from build-G + group D old-turret map, review2.js, volcheck.js, hyg.js, out2\<def>.json, log-<def>.txt).
Scope: chi-ha47, chi-ha120, pz6h, pz6e, pz6e_ger2, pz6e_hungarian, pz6e_ace, veteran_tiger.
Not in scope: p40, pzkpfw38t_b, pz6bh family, pz2l, pzkpfw38t_aufk (one note at the end).

## Result

| def            | 1 rays | 2 def text | 3 values | 4 hygiene | 5 mesh | overall                        |
|----------------|--------|------------|----------|-----------|--------|--------------------------------|
| chi-ha47       | PASS   | FAIL (txt) | PASS     | PASS      | FAIL   | FAIL (minor: comment, mesh)    |
| chi-ha120      | PASS   | PASS       | PASS     | PASS      | FAIL   | FAIL (minor: shared mesh)      |
| pz6h           | PASS   | PASS       | PASS     | FAIL (txt)| PASS   | FAIL (minor: stale comment)    |
| pz6e           | PASS   | PASS       | PASS     | PASS      | PASS   | PASS                           |
| pz6e_ger2      | PASS   | PASS       | PASS     | PASS      | PASS   | PASS                           |
| pz6e_hungarian | PASS   | PASS       | PASS     | PASS      | PASS   | PASS                           |
| pz6e_ace       | PASS   | PASS       | PASS     | PASS      | PASS   | PASS                           |
| veteran_tiger  | PASS   | PASS       | PASS     | PASS      | PASS   | PASS                           |

No ray failure anywhere: 0 rays reach a 0.1 face first, 0 open pit rays, 0 thin-only paths, 0 cut gaps, at every
pose, both elevation signs. The three FAILs are text and mesh-hygiene items; fix orders at the end.

## Elevation sign (settled)

- Engine: eRevoluteBone::SetLimits swaps the two numbers so low < high (gem/anim/eBoneIK.cpp:665-671), Clamp keeps
  the bone value inside [low, high] (eBoneIK.cpp:681-693), AdjustLocal turns the bone by RotateZ(value)
  (eBoneIK.cpp:744-746, RotateZ at 1075-1082: x' = x c + y s, y' = y c - x s). The review geometry (geo.js turnZ)
  is the same formula, so the reviewer's turn by the limit value IS the engine pose; a tool that turns by -value
  checks poses the engine never reaches on one side.
- Mesh: gun_rot +X is the barrel axis (turret front at x +25). Tiger turnZ(+15): axis z +0.2588 (barrel up),
  turnZ(-10): z -0.1736 (down); chi-ha120 +30: z +0.5. Positive = elevation, negative = depression, as the
  real ranges (Tiger mdl -10 / +15, chi-ha120 def -18 / +30).
- chi-ha47 def reads {limits 12 -10} (chi-ha47.def:290): engine range -10..12 after the swap.
- Poses checked (both signs): chi-ha47 0, -10, 12, 10, -12 (def); chi-ha120 0, -18, 30, 18, -30 (def);
  pz6h and the Tigers 0, -10, 15, 10, -15 (mdl, no def limits). The mantlet is on bone turret on chi-ha (does
  not elevate); on pz6h / Tigers it is on gun_rot.

## Dump check (ADDED 4)

Fixed dump.js (brace-matched blocks). holed marked: turret on pz6e, pz6e_ger2, pz6e_hungarian, pz6e_ace,
veteran_tiger (def:66) and chi-ha47 (def:216), chi-ha120 (def:203); pz6h none. Def text agrees; the global
includes (robz/volumes.inc, tank.ext -> tank_unarmed.ext, vehicle.ext, tank_crew.ext, robz/armor.inc) have no
holed. blast 0 read on plate_mantlet only. Every count below is from this dump.

## Ray counts per pose (check 1)

sphere = 10313 directions (full sphere) x plate surface targets (150..164); tgt = FASTER targeted: 12 x 12 grid
on every plate triangle (910 / 1092 / 2002 targets), 624 directions (az +-75, el -20..75, 5 deg, plus above,
below, both sides); rim = points on the new inner faces of the cut turret, same directions; gap = ray reaches
the rim without meeting mantlet, plate or a plate over 1 mm; thin = plate reached past faces of 1 mm or less
only; inner1 = a new inner turret face hit first; pit = points removed from the old turret and in no volume
now, 2600 directions each; frontW = front ray (turret front zone, 10 deg) weaker than before without passing
the mantlet; aboveD = roof / cupola path from above (vertical, 30 and 60 deg, 4 headings) that changed.

```
def            pose  sphere 1st/rays thin   tgt 1st/rays thin rim gap/rays inner1 pit open/rays frontW aboveD
chi-ha47       0           0/1650080    0       0/681408    0     0/315120      0      0/109200      0      0
chi-ha47       -10         0/1650080    0       0/681408    0     0/315120      0      0/109200      0      0
chi-ha47       12          0/1650080    0       0/681408    0     0/315120      0      0/109200      0      0
chi-ha47       10          0/1650080    0       0/681408    0     0/315120      0      0/109200      0      0
chi-ha47       -12         0/1650080    0       0/681408    0     0/315120      0      0/109200      0      0
chi-ha120      0           0/1650080    0       0/681408    0     0/315120      0      0/109200      0      0
chi-ha120      -18         0/1650080    0       0/681408    0     0/315120      0      0/109200      0      0
chi-ha120      30          0/1650080    0       0/681408    0     0/315120      0      0/109200      0      0
chi-ha120      18          0/1650080    0       0/681408    0     0/315120      0      0/109200      0      0
chi-ha120      -30         0/1650080    0       0/681408    0     0/315120      0      0/109200      0      0
pz6h           0           0/1546950    0       0/567840    0     0/104832      0           0/0      2      0
pz6h           -10         0/1546950    0       0/567840    0     0/104832      0           0/0      2      0
pz6h           15          0/1546950    0       0/567840    0     0/104832      0           0/0      2      0
pz6h           10          0/1546950    0       0/567840    0     0/104832      0           0/0      2      0
pz6h           -15         0/1546950    0       0/567840    0     0/104832      0           0/0      2      0
pz6e           0           0/1691332    0      0/1249248    0     0/174720      0           0/0      0      0
pz6e           -10         0/1691332    0      0/1249248    0     0/174720      0           0/0      0      0
pz6e           15          0/1691332    0      0/1249248    0     0/174720      0           0/0      0      0
pz6e           10          0/1691332    0      0/1249248    0     0/174720      0           0/0      0      0
pz6e           -15         0/1691332    0      0/1249248    0     0/174720      0           0/0      0      0
```

pz6e_ger2, pz6e_hungarian, pz6e_ace, veteran_tiger: every number the same as pz6e at every pose (same mdl
geometry, same turret.vol md5 e61d8ab1, same plate_mantlet.vol md5 f617e4bc); full table in
E:\arsenal-tmp\wave28\MANTL\review-D\posetable.txt. Builder counts agree (sphere rays 1650080 / 1546950 /
1691332 per pose, 0 plate-first).

Pit: pz6h and Tigers 0 pit points (the piece fills the removed part exactly; removed points 1512 / 2828 all
inside plate_mantlet); chi-ha 42 pit points, 0 of 109200 rays open.

frontW 2 on pz6h and the Tiger hole-box set (1 of 37440 per pose) are degenerate rays, not exposure: the ray
lies in a plate face plane or passes exactly through a plate edge, so its entry and exit merge (1e-4,
eTraceVolume.cpp:1260) and the odd count is read as "inside" (eTraceVolume.cpp:1293-1305). pz6h sample: target
(24.30, -7.25, 40.43), direction from (0.663, -0.383, 0.643), raw plate crossings 2.3e-5 apart, both with
barycentric v = 0 (on the plate bottom edge). Tiger sample: direction exactly el -10 / az 0, parallel to the
mantlet-box face the piece was cut with. Same kind on the gun-axis grid (chi-ha47 1 at -10, chi-ha120 3 at
30, ray in the plate side plane; turret shows an odd count there too). Not counted; no fix needed.

### New inner faces (what they read)

| def            | inner tris | slot (value)                   | hit first by any ray |
|----------------|------------|--------------------------------|----------------------|
| chi-ha47 / 120 | 19         | 17 front (33.0), 2 bottom (10) | 0                    |
| pz6h           | 6          | 6 bottom (26)                  | 0                    |
| Tigers (all 5) | 10         | 10 bottom (25)                 | 0                    |

No inner face reads 0.1. changes-mant-D.md line 61 says chi-ha cut walls read the bottom slot: they mostly read
front 33.0 (17 of 19) - text only.

### Hole boxes

- Tigers: hole_man (turret bone) spans x 0.82..30.82 world and overlaps the plate (301 of 400 plate points
  inside) and the cut (2222 of 2828 removed points). plate_mantlet is not holed, so the hole does not open it:
  0 plate-first in every set. Before the build the turret front behind the mantlet already sat inside this
  hole (turret entry moved to the hole exit, no slot read) - pre-existing.
- chi-ha: hole_man holds the whole plate (400 / 400) and the whole cut (9272 / 9272); same reading, 0 rays.
- pz6h: no hole box.

### Gun axis totals and front paths

Gun-axis grid (0.1 unit steps over mantlet + plate silhouette): no path is higher than before by more than 0.1.
The "+0.1" rows (Tigers 3828 / 1740 / 2262 at 15 / 10 / -15; chi-ha 1..159) are rays that met mantlet then a
hole-moved turret entry (no figure) before and now meet mantlet + plate 0.1. Through the plate the total is
mantlet + 0.1 (Tiger 129.4, chi-ha 35.1); before it was mantlet + turret front 100 (229.3) where the turret was
outside the hole box, and mantlet + a hole-moved turret entry where it was inside (chi-ha: everywhere behind the
mantlet). Front zone rays weaker than before without the mantlet: 0 (pz6h 2 degenerate, above). Rays
weaker through the mantlet (allowed): pz6h 15308 of 48984, Tigers about 8600 of 60842, chi-ha about 845 of 70739.

### Tiger roof and cupola from above

Vertical, 30 and 60 deg from vertical at 4 headings over the turret: 0 changed first hits (pz6h 0 of 80316, Tigers
0 of 78498 at each pose), 0 plate-first from above. Cupola 73.2 / roof 34 (pz6e) and 21.5 (pz6h) unchanged.

## Def text (check 2)

- plate line in all 8 defs: {volume "plate_mantlet" {tags "turret" "mantlet_plate"} {component "turret"}
  {thickness 0.1} {able {blast 0}}} (pz6h.def:55, pz6e*.def:130, chi-ha47.def:29, chi-ha120.def:29).
- Names: every def volume exists in the scene; plate_mantlet in each mdl (pz6h.mdl:905, pz6e.mdl:910 in
  pz6e / pz6e_ace / veteran_tiger, chi-ha47.mdl:721, chi-ha120.mdl:694); every Polyhedron file present in the
  folder except trackleft / trackright / ram .vol from the base game (pre-existing). Names lower-case.
  chi-ha defs name engine01, engine02, gun2, turret2, turret3 (turret4) with no mdl volume - pre-existing.
- pz6e_ger2.def:274 and pz6e_hungarian.def:275 read {Extension "Pz6e.mdl"}; loader resolves both to
  tank_heavy/pz6e/pz6e.mdl. No other def (2228 scanned) points at the changed mdl / vol files; pz6e_hun /
  pz6e_hun_vet use turret1.vol (base game), untouched.
- FAIL chi-ha47.def:28: comment names gun poses 0 / 6 / 15 / 30 / -18 / -9 (chi-ha120 poses); chi-ha47 is
  -10..12 (def:290).

## Values (check 3)

| def       | volume / slot      | plan value_written | written | rule                     | result |
|-----------|--------------------|--------------------|---------|--------------------------|--------|
| pz6h      | turret1 thickness  | 100.0              | 100.0   | rolled 1:1               | PASS   |
| chi-ha47  | turret front       | 33.0               | 33.0    | rolled 1:1 [I]           | PASS   |
| chi-ha120 | turret front       | 33.0               | 33.0    | rolled 1:1 [I]           | PASS   |
| Tigers    | turret 100, mantlet 129.3 | no change   | same    | -                        | PASS   |

Cast rule V = N x min(1, 0.7866 + 0.0016 N) not used: both changed parts are rolled (plan cast "no").
Diff against the D backups: no other value changed.

## Hygiene (check 4)

All 14 changed text files: CRLF kept (no bare LF), high-byte counts unchanged (pz6e defs 234, mdl 5, chi-ha defs
369), no BOM, 0 apostrophes in added lines, dated 2026-12-11 comments with owner quotes. git diff against the
backups shows only the plate lines, the two value lines and their comments, and the mdl plate blocks.
No backup or undo file in the touched folders; files changed today match the apply logs (pz6e_hun* changed
00:47 / 01:54 by earlier work, not this build). Shared files: shinhoto/turret.vol and plate_mantlet.vol serve
chi-ha47 + chi-ha120 only; pz6e/turret.vol + plate_mantlet.vol serve pz6e, pz6e_ger2, pz6e_hungarian only.
- FAIL pz6h.def:61: the new turret1 comment says "No 0.1 plate here: the cut turret left a gap open between
  mantlet and turret front at gun elevation, so the turret front stays whole" - the opposite of what was built
  (turret1.vol is cut and plate_mantlet added, pz6h.def:54-55, pz6h.mdl:904-909).

## Mesh (check 5)

| file                          | tris | zero-area | open edges | T-junction | not T-junction | non-manifold |
|-------------------------------|------|-----------|------------|------------|----------------|--------------|
| pz6h/turret1.vol              | 104  | 0         | 28         | 28         | 0              | 0            |
| pz6h/plate_mantlet.vol        | 10   | 0         | 6          | 6          | 0              | 0            |
| pz6e, _ace, vet turret.vol    | 124  | 0         | 42         | 42         | 0              | 0            |
| pz6e, _ace, vet plate_mantlet | 22   | 0         | 18         | 18         | 0              | 0            |
| shinhoto/turret.vol           | 88   | 0         | 42         | 39         | 3              | 0            |
| shinhoto/plate_mantlet.vol    | 12   | 0         | 0          | -          | -              | 0            |

Volumes: pz6h turret1 29924.62 -> 29905.12 + piece 19.50; Tiger turret 26226.27 -> 26154.50 + piece 71.76
(sums match). FAIL shinhoto/turret.vol (turret bone frame): 3 open edges are near, not exact, T-junctions:
edge (13.7185, 0.8676, -7.5764)-(13.8918, 0, -7.5764) meets a vertex at (13.8911, 0, -7.5764), 0.0007 apart;
a crack triangle (12.5683, 0, 0.2523) / (12.5701, -0.0094, 0.2523) / (12.5720, 0, 0.2523), sides 0.0096
(0.5 mm). All close at 0.01 tolerance; no ray in any set found them (0 exposure), but the mesh is not watertight.

## Fix orders

1. tank_light/shinhoto/turret.vol (shared, fixes chi-ha47 and chi-ha120): weld vertex (13.8911, 0, -7.5764) to
   (13.8918, 0, -7.5764) and move (12.5701, -0.0094, 0.2523) onto the line y = 0 (or split the long edge there)
   so every open edge is an exact T-junction; keep sides; re-run volcheck + rays at the 5 chi-ha poses.
2. tank_heavy/pz6h/pz6h.def:61: replace the sentence "No 0.1 plate here: ... stays whole." with what was built
   (turret1.vol cut in place, piece plate_mantlet.vol behind the mantlet, see line 54). Text only.
3. tank_light/shinhoto/chi-ha47.def:28: gun poses "0 / 6 / 15 / 30 / -18 / -9" -> chi-ha47 poses
   "0 / -10 / 12" (and the checked extras), with its own ray count. Text only.
4. changes-mant-D.md line 61: chi-ha cut walls read front 33.0 (17) and bottom 10 (2), not the bottom slot.

## Notes outside scope

- pzkpfw38t_aufk.def:203-204 in the mod now reads {thickness 8 {front 30}} on plate_mantlet with a dated
  comment, but changes-mant-D.md (Not built table and question 1) says the 0.1 plate was kept and asks the owner.
  The coordinator should settle which is meant; backup at backups\mantlet\D\...\pzkpfw38t_aufk.def.
- Wrecks (x\pz6e_x, x\pz6h_xx, x\shinhoto_xx and the others the builder lists) keep the uncut turret; their
  mdls point at their own files, so nothing in them changed.
- Nothing was run in the game. Mantlet values were not reviewed (unchanged by this build).

## Third try - 2026-12-11 (slot fillers, aufk plate, Chi-Ha weld, pz2l)

Reviewer: read only (no mod file changed, git read only: archive of HEAD 809495198 and of 6fdc59aed^ into
review-D\h3 and review-D\p3), nothing run in the game, no armorview. Scripts: dump3.js (fixed dump, old turret
and old hole_man from HEAD), review3.js (review2 + fillers + HEAD hole_man + crew rays), axis3.js, aufk*.js,
leak*.js, crew3.js, hyg3.js; results out3\<def>.json, log3-<def>.txt. "Old" scene = the def of today with the
HEAD turret.vol (and HEAD hole_man.vol on pz6bh), no plate_mantlet, no fill_mantlet1-4.

### Result (third try)

| def            | rays (all poses) | fillers | axis gun 0 HEAD -> now | mesh / text        | verdict        |
|----------------|------------------|---------|------------------------|--------------------|----------------|
| p40            | thin 7 at +17    | 60 all  | 120 -> 105.1           | zero-area 5 tris   | FAIL (2 items) |
| pzkpfw38t_b    | 0                | 25 all  | 50 -> 33.1             | clean              | PASS           |
| pz6bh          | 0                | 185 all | 292.9 -> 146 [I]       | zero-area 1 tri    | FAIL (mesh)    |
| pz6bh_ss       | 0 (pz6bh_body)   | 185 all | 292.9 -> 146 [I]       | as pz6bh           | FAIL (mesh)    |
| pz6bh_ger2     | 0                | 185 all | 292.9 -> 146 [I]       | as pz6bh           | FAIL (mesh)    |
| pz6bh_ace      | 0                | 185 all | 290.9 -> 146           | clean              | PASS           |
| pz6bh_vet      | 0                | 185 all | 290.9 -> 146           | clean              | PASS           |
| pzkpfw38t_aufk | plate 1st 77031+ | -       | 60 / 60.1 -> 90        | -                  | FAIL           |
| chi-ha47       | 0                | -       | -                      | sliver crack left  | FAIL (mesh)    |
| chi-ha120      | 0                | -       | -                      | sliver crack left  | FAIL (mesh)    |
| pz6h           | -                | -       | -                      | comment :61 fixed  | PASS           |
| pz2l           | -                | -       | -                      | equal to HEAD      | PASS           |

"0" = 0 plate-first, 0 thin-only, 0 unknown-only, 0 rim gaps, 0 hole gaps, 0 pit open, 0 front paths weaker
without the mantlet, 0 roof faces lower, at every pose. Poses: gun 0 / min / max and the same with the other
sign (limits from the mdl: p40 -5..17, 38t_b and pz6bh family -7..15; chi-ha47 def -10..12, chi-ha120 def
-18..30), so 5 poses per def.

### (a) Slot fillers: ray counts per def (sum of 5 poses)

| def         | sphere rays/pose | plate 1st | thin | inner 1st | filler 1st (thin) | targeted rays | rim rays | exp |
|-------------|------------------|-----------|------|-----------|-------------------|---------------|----------|-----|
| p40         | 1701644          | 0         | 7    | 60 (*)    | 352095 (0)        | 1703520       | 384384   | 0   |
| pzkpfw38t_b | 1670706          | 0         | 0    | 0         | 1289181 (0)       | 1703520       | 384384   | 0   |
| pz6bh (x3)  | 1691332          | 0         | 0    | 0         | 215388 (0)        | 1589952       | 384384   | 0   |
| pz6bh_ace/v | 1681019          | 0         | 0    | 0         | 246225 (0)        | 1703520       | 384384   | 0   |

pz6bh family hole set: 0 of 44928 rays reach plate or a cut face first. Pit: no point of the HEAD turret is left
outside the new turret + plate + mantlet near the front (pit points 0). Hole overlap: 0 plate points in a hole.
(*) p40 inner 1st 12 per pose: all rays cross the HEAD-old rear crack of p40 turret.vol (see mesh): the turret
gets an odd crossing count, is read "inside" (enter 0) and stands first; the plate still comes after mantlet 60.
- Fillers: every slot of fill_mantlet1-4 reads the def figure (p40 60 = turret right slot, the real front;
  38t_b 25 = turret front; pz6bh 185 = turret front): no face can read 1 mm or less. Filler first hits read
  only 60 / 25 / 185, thin 0. They are hit first where the old path met turret or mantlet: they only add
  armour (axis-grid "higher": p40 1251-2814, 38t_b 219-376, pz6bh 1877-4574, ace/vet 1110-1726 rays per pose,
  all mantlet + filler + turret or plate; "lower without the mantlet" 0 everywhere).
- p40 thin 7 at gun +17 only (0 at 0 / -5 / 5 / -17): sample at (29.35,3.87,40.99) from (0.18,-0.93,-0.33):
  now mantlet/left 0.1 > plate_mantlet 0.1, at HEAD mantlet/left 0.1 > turret/right 60. The mantlet back face
  reads 0.1 (P40.def:75 {left 0.1}, 2026-11-30, "inner"); at +17 it is seen from below the side and the plate
  behind it is reached through 0.1 + 0.1 only. Breaks the owner rule (plate reached with no real armour).
- Gun axis (ray through the gun_rot origin, gun 0, gun parts left out; same 0.5 unit off the axis):
  p40 HEAD mantlet 60 > turret front 60 = 120, now mantlet 60 > plate 0.1 > turret cut wall bottom 45 = 105.1.
  38t_b HEAD 25 > 25 = 50, now 25 > 0.1 > cut wall bottom 8 = 33.1. pz6bh_ace / vet HEAD 105.9 > 185 = 290.9,
  now 105.9 > 0.1 > cut wall top 40 = 146. pz6bh / ss / ger2 at HEAD: mantlet 105.9 > inturret 2 > turret
  entry moved by the long hole_man span to the hole exit (eRayTrace.cpp:466-470 keeps the hit and only moves
  distance and normal, so it reads the entry face, front 185 [I]) = 292.9; now 146.
  This is the intended removal of the doubled turret front (BUILDPLAN PORT "turret 185 / 60 / 25 -> 0.1 in the
  box, plate kept round it", value_change no). The cut wall after the plate (45 / 8 / 40) is the slot figure of
  the new wall, as accepted for the Tigers (decision 7). None is higher than before (pass rule kept).
- Mantlet figures (unchanged by this build, compare nominal with nominal): pz6bh family 105.9 = cast N 110 x
  min(1, 0.7866 + 0.0016 x 110) = 110 x 0.9626 = 105.886 [cast rule A1 kept]; 38t_b 25 rolled 1:1; p40 60 as
  written [H] (no cast factor in the def; not changed here). BUILDPLAN rows for all seven: value_change no.
- pz6bh hole_man.vol: 46 tris, volume 1812.271 (was 20 tris, 2631.188), closed, convex pieces not needed (one
  plane cut + cap, no notch, ADDED 6 kept). Crew rays (top hemisphere, 1216 directions, 200 points of the HEAD
  hole_man, 243200 rays per pose, armour summed before the point): 20 lower and 48100 higher at every pose.
  All 20 lower pass the mantlet (elevation <= 20.6 deg): mantlet 105.9 > turret 185 (HEAD) -> mantlet > 0.1 >
  40, the intended PORT path. The 48100 higher are rays the HEAD hole span let through with the turret front
  dropped (top: "mantlet" -> "mantlet > fill_mantlet1" 5469, "mantlet > turret" -> "mantlet > fill > plate >
  turret" 1902). The builder count "0 changed" is a first-hit count; by armour sum it is 20 / 48100. Reported
  per ADDED 6; the lower 20 are by design, nothing loses armour outside the mantlet path.
- Hygiene (HEAD diff): every changed def / inc / mdl keeps CRLF, 0 bare LF, high bytes unchanged, only added
  lines (aufk +2 -1), no apostrophes added, dated owner quotes present.

### (b) pzkpfw38t_aufk

Gun axis (through the gun_rot origin; gun 10 and gun_breech 15 left out of the totals):

| gun | 6fdc59aed^ (before any mantlet work) | HEAD (plate 0.1)         | now ({thickness 8 {front 30}}) |
|-----|--------------------------------------|--------------------------|--------------------------------|
| 0   | turret 30 > mantlet 30 = 60          | 30 > 30 > plate 0.1 = 60.1 | 30 > 30 > plate 30 = 90      |
| -3  | 60                                   | 60.1                     | 90                             |
| 5   | 60                                   | 60.1                     | 90                             |

Axis-parallel grid over the mantlet at gun 0 (0.05 step, 7480 plate rays): turret 30 > mantlet 30 > plate 6966,
mantlet > plate 404, turret > plate 104, plate alone 6. Now +30 on the axis and on most of the mantlet: FAIL
against the pass rule (gun-axis total not higher than before). Plate first, full sphere 10313 directions x 160
targets (1608828 rays): HEAD 101769 / 88605 / 77138 / 102204 / 77031 at 0 / -3 / 5 / 3 / -5, now the same rays
(geometry unchanged, only the figure): top face 85915 at gun 0 from above, front face 7641 from above and 45
from below at 0, 13360 + 200 at +3. So yes, still hit first from above, exactly as at HEAD; it now reads 8 / 30.
Restoring HEAD is not the fix (0.1 plate first in 77031-102204 rays per pose). {thickness 8 {front 0.1}} is not
either (front face first 7641 at 0, 13560 at +3). Fix orders below.

### (c) Chi-Ha pair and comments

chi-ha47 poses 0 / -10 / 12 / 10 / -12, chi-ha120 0 / -18 / 30 / 18 / -30: 0 plate-first of 1650080, 0 thin,
targeted 0 of 681408, rim 0 of 316992, hole 0 of 37440, pit 0 of 109200 per pose. Inner faces 17 front 33.0 +
2 bottom 10, as before. pz6h.def:61 now names the cut and the 0.1 piece: PASS. chi-ha47.def:28 lists its own
poses (0 / 10 / 12 / -10 / -12, range -10..12): PASS.
Open edges at (12.57,0,0.2523), shinhoto turret.vol: the three short edges join vertices 12.5720, 12.5701 and
12.5683 (y 0, z 0.2523) and close two sliver cracks that run from there to (12.3123,-1.2998) (1.33 long) and to
(11.65,4.60) / (11.72,4.27) (4.4 long), up to 0.0019 units wide, in the plane z 0.2523. A ray can pass: lines
through the edges cross the turret an odd number of times (60944 of 234000 sample lines at offsets 0-1e-2 for the
1.33 edge; control lines away from edges 0 of 400). The engine then reads the turret "inside" (enter 0,
eTraceVolume.cpp:1293-1305): the turret stands first, so it is no path to the plate (0 plate-first above), but
the mesh is not closed there. Fix: weld 12.5720 and 12.5683 onto 12.5701 (one vertex).

### (d) Mesh notes

| file                           | open | not covered | non-manifold | odd lines (crack test)                       |
|--------------------------------|------|-------------|--------------|----------------------------------------------|
| p40 turret.vol (now)           | 7    | 6           | 1            | open 102743-112958 / 234000 each; NM 22/360000|
| p40 turret.vol (HEAD)          | 6    | 6           | 0            | the same 6 edges, same counts                |
| pz6bh turret.vol               | 1    | 0           | 1            | NM 91 at offset 0 only, 1 of 360000 at 0.05  |
| shinhoto turret.vol            | 42   | 0 (2e-3)    | 0            | sliver near (12.57,0,0.2523), see (c)        |
| 38t_b, pz6bh_vet turret.vol    | 0    | 0           | 0            | -                                            |
| p40 fill_mantlet2 / 4          | 0    | 0           | 7 / 4        | zero-area tris 3 / 2; odd as control         |
| pz6bh fill_mantlet2            | 2    | 0           | 2            | zero-area tri 1; odd as control              |

- p40: the 6 open edges are two sliver cracks at the turret rear sides (x -9.24..-6.00, y -10.7..-6.1 and
  5.3..10.1, z 10.4..21.8), a vertex (-7.7172,+-8.6/7.9,15.6568) 0.033 / 0.029 units (1.6 / 1.5 mm) off the long
  edge. Real leak paths (about half the lines through them are odd), but present at HEAD unchanged: not from this
  build, and not the "side seams near the opening" the builder names. The new non-manifold edge at
  (22.05..22.31, 8.47..8.33, 13.89..12.89) by the opening is no leak (odd only on lines grazing other vertices).
- pz6bh: the 1 open edge is a covered T-junction, the non-manifold edge (28.26..28.78, -8.03..-6.45, 0.19..-2.76)
  is no leak.
- Zero-area tris (REVIEW check 2: none allowed in new volumes): p40 fill_mantlet2.vol 3, fill_mantlet4.vol 2,
  pz6bh fill_mantlet2.vol 1. No leak (lines round their vertices odd 0.18-0.24 %, control mesh 0.18 %).
- plate_mantlet.vol of all four: 0 open, 0 non-manifold, volumes 62.721 / 12.950 / 68.175 / 83.330 (as claimed).

### (e) pz2l

git diff HEAD on the pz2l folder: none; no untracked or ignored files; the folder holds its 9 tracked files.
Restored equal to HEAD: PASS.

### Fix orders (third try)

1. P40.def:75: the mantlet back face {left 0.1} is reachable at gun +17 and leads straight to the 0.1
   plate (7 rays). Either let the back face read the mantlet figure (drop {left 0.1}: base 60) [I], or keep the
   plate out of the mantlet back-face shadow at +17 (re-cut the plate). Re-run the full sphere at 0 / -5 / 17 /
   5 / -17: thin 0.
2. p40 fill_mantlet2.vol (3) and fill_mantlet4.vol (2), pz6bh fill_mantlet2.vol (1, shared by pz6bh, pz6bh_ss,
   pz6bh_ger2): drop the zero-area triangles (weld their collapsed vertices), keep the mesh closed.
3. pzkpfw38t_aufk: do not restore HEAD (0.1 plate first from above). Rebuild plate_mantlet as a box inside the
   mantlet box at every gun pose (-3..5 and the other sign; the mantlet is 5 units deep along the bore, a 0.6
   deep plate in its rear part, inset 0.02, fits), {thickness 0.1} {able {blast 0}}: every ray then enters the
   mantlet first and the axis is 30 + 30 + 0.1 = 60.1 (HEAD). Fallback: remove plate_mantlet (def line + mdl
   volume, back to 6fdc59aed^): axis 60, nothing exposed, but the 404 mantlet-only paths (5 % at gun 0) reach no
   turret volume, as before 2026-12-06. Re-run the full sphere at 0 / -3 / 5 / 3 / -5.
4. shinhoto turret.vol: weld 12.5720 and 12.5683 onto 12.5701 (y 0, z 0.2523); re-run chi-ha47 / chi-ha120.
5. p40 turret.vol rear cracks (HEAD, not this build): weld (-7.7172,-8.5994,15.6568) and (-7.7172,7.9043,15.6568)
   onto their long edges or split those edges there. fix-later row is enough.
6. changes-mant-D.md: correct the p40 mesh note (the 6 open edges are the old rear cracks, not seams by the
   opening), the pz6bh axis "before" (292.9 with inturret, entry moved by the hole span [I]) and the crew count
   (by armour sum 20 lower, all through the mantlet, 48100 higher).

Nothing was run in the game.

## Re-review after fix orders 1-6 - 2026-12-11

Own run, full sphere (10313 directions), triangle trace (review.js / review3.js, TAG -r5), odd crossing counts in
their own column (ADDED 8), not counted as FAIL. Old = HEAD 809495198 (git archive). Read only; no mod file changed.

### Result per def

| def | result | key counts (per pose, all poses) |
|---|---|---|
| p40 | FAIL (minor) | plate-first 0, thin 0, pit 0, targeted 0/4088448, rim 0/384384; fill5 raises paths above HEAD |
| pz6bh, pz6bh_ss, pz6bh_ger2 | PASS | plate-first 0, thin 0, hole 0/44928, rim 0/384384, targeted 0/1589952 |
| pzkpfw38t_aufk | PASS | 0 of 792 plate points outside mantlet, plate-first 0, targeted 0/681408, axis 60.1 |
| chi-ha47, chi-ha120 | PASS | targeted 0/681408, rim 0/299520, hole 0/37440, pit 0/109200; cracks closed |
| pz2l | PASS | equal to HEAD |
| pz6bh_ace, pz6bh_vet, pzkpfw38t_b, pz6h | PASS | unchanged since the third try |
| notes 5-6 | PASS | present in changes-mant-D.md |

### 1. p40

- Poses 0 / -5 / 17 / 5 / -17. Limits come from the mdl, -5..17; P40.def sets none. -17 is outside the real range.
- The 7 thin rays are gone: thin 0 at every pose. plate-first 0, unknown 0, pit 0 (187200 / 187200 / 62400 /
  156000 / 187200 rays).
- Gun axis 105.1 at 0 / -5 / 17 / 5 (HEAD 105.1). 165.1 at -17, outside the limits.
- Odd column: 153-158 sphere rays per pose (all first hits), targeted 486-510. inner-first 9 per pose and
  targeted inner 33: odd count through the old rear crack (fix-later row), same as before.
- frontWeakNoM 2 of 48984: degenerate vertex grazes, not a path.
- fill_mantlet5 (60) first on 29 sphere rays per pose (rear 10, front 9, bottom 8, right 2), all reading 60.
  Axis-parallel 0.1 grid (grid5.js): every one of 1930-2316 fill5 rays per pose passes the mantlet first, so
  fill5 is never reached without the mantlet.
- FINDING: fill5 raises paths above HEAD. Just above the gun axis (about 0.5 unit) the path is now
  mantlet 60 + fill5 60 + turret 45 = 165 against HEAD 120. Grid rays higher than HEAD: 1930 (0), 2122 (-5),
  2316 (17), 2123 (5). The axis itself is not raised, but the pass rule (no path above HEAD) is broken.
- Mesh: plate 54.0817 + fill5 8.6390 = 62.7207, equal to the old plate, so the solid is unchanged.
  fill_mantlet5.vol has 1 zero-area triangle (1 open edge, 3 non-manifold); no leak (odd lines 0.23% against
  control 0.18%).

### 2. Zero-area triangles

- p40 fill_mantlet2 / fill_mantlet4 and pz6bh fill_mantlet2: 0 zero-area triangles, closed, volumes unchanged
  (4.4983 / 1.5453 / 8.3423).
- New: fill_mantlet5.vol has 1 (see above).
- pz6bh / ss / ger2 re-run: odd 49-54 per pose, targeted odd 90-99, crew rays 20 lower (all through the mantlet)
  / 48100 higher, as in the third try.

### 3. pzkpfw38t_aufk

- plate_mantlet is mdl {Box 0.6 3.35489 5.46} on gun_rot; def 0.1, blast 0.
- 0 of 792 plate surface points outside the mantlet at 0 / -3 / 5 / 3 / -5 (same bone, margin 0.02).
- plate-first 0 from every direction (was 77000-102000 from above), thin 0, targeted 0/681408.
- Axis-parallel grid: plate never reached without the mantlet (0).
- Gun axis 60.1 at all poses (pre 60, HEAD 60.1). Nothing weaker than HEAD except 1 frontWeakNoM ray of 42432
  at +5, not examined further; likely a degenerate graze as on p40 [I].
- Odd column 15-25 per pose, targeted odd 0-3. Box traced as triangles gave 0 plate hits, so the eBox recount
  (ADDED 7) is not needed.

### 4. Chi-Ha shinhoto turret.vol weld

- Both chi-ha at 5 poses: all counts 0 (see table). Inner faces 18 (16 front, 2 bottom), odd 44-53 per pose.
- Weld: vertices 8.7e-6 off line, all 38 old open edges covered. Odd lines at offset 1e-4: 3228 (was 34111);
  at 1e-3: 144 (was 15834). Cracks closed.
- "Solid unchanged within 1.4e-4" could not be checked: no copy of the pre-weld file was kept. Volume now
  9266.783.

### 5-6. Notes, pz2l

- Notes present in changes-mant-D.md. pz2l equal to HEAD.

### Fix orders

1. p40: fill_mantlet5 lifts paths above the gun axis to 165 against HEAD 120. Either set fill_mantlet5 to 15 so
   the path reads 60 + 15 + 45 = 120 [I], or the coordinator accepts the raise and records it.
2. p40 fill_mantlet5.vol: remove the 1 zero-area triangle.
3. Keep the pre-weld file (or a hash and volume) for future weld claims.

Nothing was run in the game. No armorview was run.

## Final check - 2026-12-11

Own scripts, own run (review3.js TAG -r6, fullpath.js, grid6.js, f5first.js, f5mesh.js, aufkbox.js in
E:\arsenal-tmp\wave28\MANTL\review-D). Triangle trace, odd counts in their own column (ADDED 8), aufk plate also by
the strict eBox rule (ADDED 7). Old = HEAD 809495198. Read only; nothing committed, nothing run in the game.

| unit | result | counts |
|---|---|---|
| p40 | PASS | plate-first 0, thin 0, pit 0, axis 105.1 (HEAD 120), front full path weaker without mantlet 3 (all odd) |
| pzkpfw38t_aufk | PASS | the +5 ray: plate not first under eBox; path equals HEAD |
| def / file form | PASS (1 note) | dated, owner quote, "Was: 60", no apostrophes, CRLF, no backup in the mod folder |
| others in group D | PASS | unchanged since the re-review |

### p40

- fill_mantlet5 reads 15 (P40.def:20, cache refreshed). fill_mantlet5.vol: 57 -> 54 triangles, 0 open, 0 non-manifold,
  0 zero-area (pre-edit copy: 5 open, 3 non-manifold). Volume 8.638988 -> 8.639014. Every vertex now lies on the
  pre-edit surface (max 0), every pre-edit vertex within 3.8e-6 of the new surface: shape unchanged apart from the weld.
- Poses 0 / -5 / 17 / 5 / -17 (mdl limits -5..17): plate-first 0, thin 0, unknown 0, targeted 0 of 4088448,
  rim 0 of 384384, pit 0 (187200 / 187200 / 62400 / 156000 / 187200), fillThin 0, above (roof) lower 0.
  Odd column 153-158 per pose, targeted odd 485-509; inner-first 9 / 33 (old rear crack, fix-later), as before.
- Gun axis to the first turret entry: 105.1 at 0 / -5 / 17 / 5 (HEAD 120); 120.1 at -17 (outside the limits).
  Not above HEAD.
- Front "weaker without mantlet" 1138 per pose (cut count) checked by full path, ray not cut, armour summed to the
  first turret entry (the crew space):
  - 1068 / 1068 / 1068 / 1068 / 1068 of them read HEAD (120 = 120, 146 = 146). The builder claim holds for these.
  - 70 / 70 / 70 / 70 / 70 read lower (75.1 or 60 vs 120, 101.1 vs 146), but all through the mantlet
    (mantlet 60 > fill_mantlet5 15 > plate 0.1): the mantlet-as-turret-front rule, same class as the 11506 rays
    mantlet 60 > plate 0.1 per pose. The builder note "all read HEAD or +0.1" is not exact for these 70.
  - Full path weaker without the mantlet: 3 per pose of 48984, all odd-count rays (2 turret 60 odd, 1 plate 0.1
    odd). Offset tests: odd on 1-2 of 36 rays moved by 1e-4 to 1e-2, so edge / vertex grazes. Odd column only.
- Sphere rays meeting fill_mantlet5 first: 29 per pose, all odd-count (enter 0). Under ADDED 8 they would read 15
  (was 60 in the re-review). Odd column only; same rays as before.
- Rays above HEAD (axis-parallel 0.1 grid, ray by ray against the third-try scene):
  - 0: 1431 now, the same 1431 as the third try, none raised.
  - -5 / 5 / 17 / -17: 2013 / 2222 / 3004 / 3180 now. All third-try rays are still there and none gone; the new ones
    are 193 / 194 / 194 / 388 rays at 120.1 vs HEAD 120 (plate 0.1 now in the path), trivial.
  - Raised within the same set: +17 970 rays (607 mantlet > fill_mantlet1 > fill_mantlet5 > turret, 363
    fill_mantlet1 > mantlet > fill_mantlet5 > turret), +5 388 rays: 165.1 in the third try -> 180 now (HEAD 120).
    Same rays already accepted, now equal to the other fill1 / fill2 stacks of 180 that were accepted
    (976 + 588 at -5). Builder counts 938 + 220 and 386 are close to mine.
  - -17 also has 582 rays at 165.1 (outside the limits).

### pzkpfw38t_aufk

- The +5 ray (from 0.4924 0.5868 0.6428 at 7.0647 -2.9501 28.6543, old 8, now 0.1): triangle trace reads the plate Box
  as odd with enter 0. Strict eBox: 2 crossings at 597.95159 and 597.95162 (3e-5 long, on the -x face 2.1e-5 from an
  edge), so the box IS hit, but behind the turret entry (590.26) and inside the mantlet (592.20-597.99). The path is
  turret first, equal to HEAD. Builder wording "not hit at all" is not exact; the conclusion (no weaker path) holds.

### Form

- P40.def:18-20 and pzkpfw38t_aufk.def:185-186: dated 2026-12-11, owner quote, "Was: 60" / "Was: {thickness 8 ...}",
  no apostrophes; CRLF on every line (P40.def 164 / 164, aufk def 194 / 194; p40.mdl as HEAD, no final newline).
- No backup, undo or pre-edit copy inside the mod folder (git status: only the new .vol files; pre-edit copy is in
  build-D\pre-degen-p40).
- Note: P40.def:18 still says fill_mantlet5 "reads the turret front 60 like the other fillers". Line 19 corrects it
  to 15, but line 18 should drop the "60" words.

Nothing was run in the game. No armorview was run.

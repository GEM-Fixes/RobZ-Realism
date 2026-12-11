# Mantlet build, group D (batches 10, 12) - 2026-12-11

Mod: robz realism mod 1.31.0. Nothing was run in the game. Nothing committed.
Backups: E:\RobZ Realism\backups\mantlet\D\<rel>. Scratch, scripts, logs: E:\arsenal-tmp\wave28\MANTL\build-D\.
Shape rows: E:\arsenal-tmp\wave28\MANTL\build-D\shape-changes.tsv (one row per piece).
Sheets not drawn (owner 2026-12-11): defs owed are listed in build-D\sheets-owed.txt (16 defs).

Method:
- chi-ha47 / chi-ha120: FULL window cut, plate on the turret bone inside the mantlet outline (round 1 method)
- pz6h and the Tiger I family: owner order "There is a way to make a plate behind those mantlets you skiped.
  You can use multiple polygons" (ADDED 3). Piece = turret volume n K, K = the mantlet box at gun 0 / min / max
  and the same angles with the other sign, moved 0.02 (1 mm) inside. The piece fills its part of the turret
  exactly (no pit, no gap); the new turret inner faces read side 6. One piece per unit was enough.
- every new plate line: {volume "plate_mantlet" {tags "turret" "mantlet_plate"} {component "turret"}
  {thickness 0.1} {able {blast 0}}}; piece on bone turret, Position 0
- pass = reviewer (fixed dump.js, ADDED 4) at 0 / min / max: 0 plate-first, 0 pit open; plus the targeted ray
  tool (FASTER.md: plate faces, cut rim, front hemisphere az +-75 el -20..75 5 deg, above, below, sides)
- rear and side-rear directions were not checked (FASTER.md targeted rays)
- the elevation sign of the build tool and the reviewer turned opposite ways; the first Tiger pieces (built for
  one sign only) failed the reviewer at +15 (pz6h 519, Tiger 1353 plate-first); rebuilt for both signs: 0

## Built units

| unit           | treatment          | old -> new                          | sources                       | tag |
|----------------|--------------------|-------------------------------------|-------------------------------|-----|
| chi-ha47       | FULL               | turret front 57 -> 33.0, mantlet 35 | plan, Zaloga 2012, rolled 1:1 | I   |
| chi-ha120      | FULL               | turret front 57 -> 33.0, mantlet 35 | plan, Zaloga 2012, rolled 1:1 | I   |
| pz6h           | PIECE (1 volume)   | turret1 130 -> 100.0, mantlet 129.3 | plan + decision list, rolled  | V   |
| pz6e           | PIECE (1 volume)   | turret 100 same, mantlet 129.3 same | plan                          | ----|
| pz6e_ger2      | as pz6e (same mdl) | same                                | plan                          | ----|
| pz6e_hungarian | as pz6e (same mdl) | same                                | plan                          | ----|
| pz6e_ace       | PIECE (1 volume)   | same                                | plan                          | ----|
| veteran_tiger  | PIECE (1 volume)   | same                                | plan                          | ----|

Cast check (every changed value): pz6h turret1 100.0 is the rolled turret front plate (nominal 100 mm 1:1),
plan and decision list agree; chi-ha 33.0 rolled (plan, Japanese rolled plate, Zaloga 2012) [I]. Mantlets
not changed.

## Ray checks (reviewer, plate-first / rays, every pose; pit open)

| unit          | poses (deg) | plate-first    | pit open | targeted tool (5 poses) |
|---------------|-------------|----------------|----------|-------------------------|
| chi-ha47      | 0, -10, 12  | 0/1650080 each | 0        | round 1: 0              |
| chi-ha120     | 0, -18, 30  | 0/1650080 each | 0        | round 1: 0              |
| pz6h          | 0, -10, 15  | 0/1546950 each | 0        | 0/256900                |
| pz6e          | 0, -10, 15  | 0/1691332 each | 0        | 0/565180                |
| pz6e_ace      | 0, -10, 15  | 0/1691332 each | 0        | 0/565180                |
| veteran_tiger | 0, -10, 15  | 0/1691332 each | 0        | 0/565180                |

Dump fix (ADDED 4), old -> new counts: chi-ha47 and chi-ha120 plate-first 0 -> 0, pit open 0 -> 0, thin
turret entry 0 -> 0 at every pose (turret now read as holed). pz6h and the Tigers were checked with the fixed
dump only. ADDED 5 (casemate traverse x elevation): no casemate built in group D.

Other checks: defcheck on the whole mod: 2 findings, both flashlight LAMP_GLASS_BONE_MISSING (not this group).
Def / mdl text check: every def volume has a mdl Volume, plate_mantlet in each mdl (gun_breech, turret_drive
come from includes; trackleft / trackright .vol from the base game, as before). Hatch boxes: none changed;
crew hit counts unchanged. Mesh: new turrets have open edges at T-junctions from the cut (pz6h 28, Tiger 42,
chi-ha 42), volume balance 0, 0 non-manifold [T]. Hun models (pz6e_hun.mdl) use turret1.vol: not touched.

Accepted as they are (decision 7): plate cells outside the mantlet silhouette 0 on every built unit; cut walls
reading the bottom slot (pz6h 26, Tiger 25) with pit open 0 at every pose. chi-ha: 17 of 19 cut walls read
front 33.0 (FULL window cut), not the bottom slot; pit open 0 at every pose.

Review fixes (review-mant-D.md): shinhoto turret.vol welded (13.8911,0,-7.5764) with (13.8918,0,-7.5764) and
(12.5701,-0.0094,0.2523) moved onto y=0; re-run, both chi-ha, 6 poses each: 0 plate-first of 1650080, pit open
0/291200. Second round (review third try, fix 4): 12.5720 and 12.5683 welded onto 12.5701 (and a vertex
4e-5 off it), 3 vertices put back on their long edges (moves up to 1.4e-4); 88 -> 86 tris, volume 9266.785 ->
9266.783; 38 open edges left, all covered T-junctions at 1e-4 (0 sliver cracks). Re-run chi-ha47 0 / -10 / 12 /
10 / -12 and chi-ha120 0 / -18 / 30 / 18 / -30: 0 plate-first of 1650080, pit open 0/291200 at every pose
(review.js reading). pz6h.def:61 comment now says what was built; chi-ha47.def:28 now lists its own poses
(0 / 10 / 12 / -10 / -12, range -10..12).

x follow-up (wrecks keep the uncut turret): x\pz6e_x, x\pz6e_xx, x\pz6e_ace_x, x\pz6e_ace_xx, x\pz6h_xx,
x\veteran_tiger_x, x\veteran_tiger_xx, x\shinhoto_xx (chi-ha47_xx, chi-ha120_xx). Third try: the x folders
of p40, pzkpfw38t_b, pz6bh and pz6bh_vet keep their uncut turret too (not checked one by one).

Shared files: tank_heavy\pz6e\turret.vol and pz6e.mdl serve pz6e, pz6e_ger2, pz6e_hungarian (all group D);
tank_light\shinhoto\turret.vol serves chi-ha47 and chi-ha120 (both group D). None outside the group.

## Third try (owner answers Q1, Q2)

pzkpfw38t_aufk (Q1, owner: "none of the 0.1 backing turret dummy plates are exposed to blasts or hits by
themselves"): first answer {thickness 8 {front 30}} failed review (gun axis 60.1 -> 90). Now (fix 3):
plate_mantlet is a mdl {Box 0.6 3.35489 5.46} on bone gun_rot with the mantlet axes, centre x 0.56064: wholly
inside the mantlet box {Box 5 3.39489 5.5} (0.02 inside every face, the rear 0.6 of its depth), so it moves
with the mantlet; def back to {thickness 0.1} {able {blast 0}}. Was: box on bone turret behind the mantlet.
Plate points outside the mantlet 0 at 0 / -3 / 5 / 3 / -5 (min inset 0.02). Rays at the plate (160 targets x
10313 directions, 1650080 per pose): plate-first 0 raw (review.js) and 0 engine (eBox for every Box volume,
ePolyhedron odd-count for .vol), thin-only 0, at all 5 poses. Gun axis: turret 30 > mantlet 30 > plate 0.1 =
60.1 at all 5 poses (HEAD 60.1). Rays from above that met
the old box first now meet the mantlet first.

Slot fillers (Q2, BUILD.md ADDED 3, tool fill.js): opening O = largest rectangle (y z) inside the mantlet at
every pose (both signs) at the mantlet front cap xf, from the turret face - 0.3 to xf. Plate = turret n O
(0.1, blast off); turret = turret - O (new walls side 6; pz6bh side 2). Four fill_mantlet1-4 boxes (margin 0.3)
round the opening, turret face -0.05 to xf, minus the turret, each reading the real front figure, bone
turret, Position 0. Meshes welded (T-junctions split, polygons fanned).

| unit        | defs                     | fill | piece vol | rays / pose | plate-first | pit | axis gun 0   |
|-------------|--------------------------|------|-----------|-------------|-------------|-----|--------------|
| p40         | p40                      | 60   | 62.72     | 1701644     | 0 (0,-5,17) | 0   | 120 -> 105.1 |
| pzkpfw38t_b | pzkpfw38t_b              | 25   | 12.95     | 1670706     | 0 (0,-7,15) | 0   | 50 -> 33.1   |
| pz6bh_vet   | pz6bh_ace, pz6bh_vet     | 185  | 83.33     | 1681019     | 0 (0,-7,15) | 0   | 290.9 -> 146 |
| pz6bh       | pz6bh_body.inc (pz6bh,   | 185  | 68.17     | 1691332     | 0 (0,-7,15) | 0   | 292.9 -> 146 |
|             | pz6bh_ss), pz6bh_ger2    |      |           |             |             |     |              |

Full sphere review.js, fixed dump, 10313 directions, gun 0 / min / max. Targeted rays (fill.js, 5 poses both
signs): 0 piece-first of 770700 (pz6bh 719320). Gun axis lies inside the opening on all four. Axis after:
p40 60 + 0.1 + turret bottom slot 45; 38t_b 25 + 0.1 + 8; pz6bh 105.9 + 0.1 + top 40. Front paths: fillers
only add armour outside the mantlet; the path through the mantlet to the 0.1 plate is weaker by design (PORT
intent, same as the built Tiger units).
pz6bh hole_man.vol: reached x 37.15, ahead of the turret face, so its one span dropped the turret (first fill
try 137 plate-first). Trimmed at x 27.155 by one plane cut and a cap (ADDED 6: no notch); volume 2631.188 ->
1812.271, 20 -> 46 tris. Crew rays from the top hemisphere (243200 per pose), by armour sum before the point:
20 lower (all through the mantlet: mantlet > turret 185 at HEAD -> mantlet > 0.1 > 40, the PORT path) and
48100 higher; the earlier builder count "0 changed" was a first-hit count. pz6bh "before" axis is 292.9:
mantlet 105.9 > inturret 2 > turret 185 (entry moved by the HEAD hole span) [I]; pz6bh_ace / vet 290.9.
Mesh: p40 turret 6 open edges = the two old rear-side sliver cracks of HEAD (x -9.24..-6.00, not from this
build, not by the opening) and 1 new non-manifold edge by the opening (no leak); pz6bh turret 1 open (covered
T-junction), 1 non-manifold (no leak); 38t_b, pz6bh_vet 0; plates 0 open [T].
Zero-area triangles (fix 2) removed by welding their collapsed vertices: p40 fill_mantlet2.vol 36 -> 30 tris,
fill_mantlet4.vol 28 -> 24, pz6bh fill_mantlet2.vol (pz6bh, _ss, _ger2) 26 -> 24; volumes unchanged (4.4983,
1.5453, 8.3423), 0 open, 0 non-manifold. Re-run pz6bh, pz6bh_ss, pz6bh_ger2 (review3 reading, 5 poses):
0 plate-first, thin 0, unknown 0, rim gaps 0/384384, hole 0/44928, pit 0 at 0 / -7 / 15 / 7 / -15,
each of the three; crew rays 20 lower / 48100 higher as before.
fix-later: p40 turret.vol rear cracks (HEAD, up to 1.6 mm): weld (-7.7172,-8.5994,15.6568) and
(-7.7172,7.9043,15.6568) onto their long edges or split those edges there. Not this build.

p40 fix 1 (7 thin rays at gun +17: mantlet inner face {left 0.1} > plate 0.1): plate_mantlet.vol split at
turret-bone z 20.95 by one plane cut; the upper slice is the new fill_mantlet5.vol (8.639, reads 60), the plate
keeps 54.082 (was 62.721). Cut at 21.0 / 21.05 left 1 / 2 plate-first rays per pose on mesh edges; 20.95 none.
Reviewer (review3 reading, 160 targets x 10313 dirs, 1835713 rays per pose) at 0 / -5 / 17 / 5 / -17: plate-first
0, thin 0 (was 7 at +17), unknown 0, rim gaps 0/384384, pit 0, lower without mantlet 0. Gun axis 105.1 at 0 /
-5 / 17 / 5 (HEAD 105.1); 165.1 at -17 only (fill_mantlet5 60 on the axis), outside the real range -5..17. The
mantlet inner face stays {left 0.1}.

pz2l ADDED 7 recount (staged build, overlay only, mod not touched): plate and fillers are .vol, so the engine
reads them with ePolyhedron (odd crossing count = inside, enter 0); boxes on the path (turret1, hole_man) with
eBox. Raw (review.js) 3 plate-first per pose of 1846025 at 0 / -9 / 20 / 9 / -20; engine reading 3 (rays cut
at the target) and 5 (full-length rays). The same 3 rays at every pose (plate on the turret bone), targets
(15.4212,9.9506,34.3637), (15.1058,9.9506,36.1523), (14.8854,5.1251,37.3926), from (-0.12,-0.73,0.67),
(-0.13,-0.70,0.70), (0.00,0.93,-0.38): each passes exactly through a plate mesh edge at its target, the plate
gets 1 crossing (odd) and is read "inside". Moved 1e-4 to 1e-2 sideways (48 lines each): turret 10 / 20
first, 0 plate-first. So 0 only off the exact edge, not 0 under the engine rule: left restored (git clean).
Rest of the full run (review3 reading, 5 poses): thin 0, unknown 0, rim gaps 0/419328, pit 0, lower without
mantlet 0; axis grid max 90 -> 120 at gun 0 (fillers 30 on the axis rows), crew rays not counted (no hole
change).

## Re-review fixes (p40 fill_mantlet5) - 2026-12-11

Order 1: fill_mantlet5 60 -> 15 (P40.def, dated comment, Was: 60). Since the cut the turret face behind fill5
reads 45, so the path just above the gun axis is mantlet 60 + fill5 15 + turret 45 = 120 = HEAD (was 165).
grid5.js (axis-parallel 0.1 grid, triangle trace) at 0 / -5 / 17 / 5, rays passing fill5 that read above HEAD:
1930 / 2122 / 2316 / 2123 -> 0 / 193 / 1737 / 579. The rest are not fill5 raises:
- mantlet 60 > plate 0.1 > fill5 15 > turret 45 = 120.1 (0.1 over, the dummy plate): 193 at -5, 386 at 17,
  193 at 5.
- mantlet 60 > fill_mantlet1 60 > fill5 15 > turret 45 = 180 (fill1 stacked in front, was 225): 938 + 220 at
  17, 386 at 5. fill1..4 alone also read above HEAD on 1472-1688 rays per pose (mantlet 60 > fill 60 > turret
  60), unchanged since the third try.
- 193 rays at 17 meet fill5 only after the turret entry.
fill5 never reached without the mantlet in front (0 at every pose). Lower than HEAD: all mantlet 60 > plate
0.1 > turret 45 = 105.1 (the axis), plus 4 rays at -5 that start inside the turret (odd crossing count
through the old turret rear crack, same in HEAD; fix-later row).
Full run (review3 reading, 1835713 rays per pose) at 0 / -5 / 17 / 5 / -17: plate-first 0, thin 0 (the 7 rays
at +17 stay gone), unknown 0, rim gaps 0/384384, pit 0, lower without mantlet 0. front weakNoM 2 -> 1138: the
check cuts the ray at the old turret front, which now lies inside fill5, so it sees mantlet 60 + fill5 15 and
its tn<0 branch files these as without mantlet. Traced on to the turret (review3y.js) every one reads
the HEAD total or 0.1 above (120 / 120.1 / 146 / 146.1); the 2 left are the old odd-count rear-crack rays.

Order 2: fill_mantlet5.vol 3 sliver triangles (coincident vertices 9/10, 6/32, 9/26; areas 1.5e-6, 2.4e-7,
8.7e-6) welded out at 1e-5: 57 -> 54 tris, 0 open edges, 0 degenerate. Pre-edit file kept at
build-D/pre-degen-p40/fill_mantlet5.vol, sha256 d6da6d96562c2fb8e69e708b07b51774bc2d41a0df7956bafab5cae5834a3b71,
volume 8.638988; now sha256 d691232930aef37c285de823d85ea139c81f0d2d46d8d91f450d0ae67ee2e5cc, volume 8.639014.

aufk ray (frontWeakNoM 1 of 42432 at +5, from (0.4924,0.5868,0.6428) at (7.0647,-2.9501,28.6543)): corner
graze. The ray touches the plate box along an edge (slab test enter = exit = -2.0484, zero length) and lies
inside the mantlet span (-7.7995 .. -2.0143). Traced as triangles it gets one crossing (odd) and is read
inside from the start: 0.1. Moved 1e-4 it reads turret 8 > mantlet 30 > gun 10 (> plate 0.1 inside the
mantlet), equal to HEAD. Under eBox (strict crossings) the plate is not hit. Not real.

Welds from now on: pre-weld copy or hash + volume kept for every mesh weld.

## Not built

| unit                      | plan | why (two tries, counts)                                                  |
|---------------------------|------|--------------------------------------------------------------------------|
| pz2l                      | PORT | no overlap; trunnion turret1 behind the mantlet, holed turret + hole_man.|
|                           |      | ADDED 7 recount: see pz2l paragraph above; still restored.               |
|                           |      | Fill try (front 30): 1 plate-first per pose of 1846025 (0 / -9 / 20);    |
|                           |      | depth 0.31 retry: 3 per pose. Rays start inside plate, turret and fill   |
|                           |      | at once (target on a shared edge). Restored, git clean.                  |
| sturmtiger                | PORT | body1.vol is a base game file (decision 3)                               |
| bt42, l335, l335c, l35lf, | NONE | plan: no change                                                          |
| matildamk1, mk7, mk7_43,  |      |                                                                          |
| su76, su76_guard, t26,    |      |                                                                          |
| t60, t70, t70_guard       |      |                                                                          |

Earlier tries (before the fillers): p40 gaps 6298; 38t_b gaps 7975 (slot of 0.007 units); pz6bh plate in
the mantlet + pit 6423 / 9204 gaps. The fillers closed p40, 38t_b and the pz6bh family.

## Questions

None open. Q1 and Q2 answered and done (see Third try).

## Requests to the coordinator

- CHANGES / BALANCE: pz6h turret1 front 130 -> 100.0 (rolled 1:1); Chi-Ha 47 / 120 turret front 57 -> 33.0.
- RULES 3: pieces = turret n mantlet at all poses, both elevation signs (the build tool and the reviewer turn
  the gun opposite ways).


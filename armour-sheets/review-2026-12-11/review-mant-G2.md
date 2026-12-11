# Mantlet build, group G retry (port method): independent alignment review (2026-12-11)

Reviewer: read-only. No mod file changed, nothing committed, nothing run in the game, no armorview, no usage read.
Scope: the 11 retry defs built with the port method: pz3f, pz3f_ger2, pz3_l, pz3j, pz3_m, pz3_m_ss, pz3_m_flamer,
pz4f, pz4d, pz3, pz3_ger2. Not in scope: isu152 (being retried), the 5 earlier group G units (other reviewer).
Scratch and all scripts / logs: `E:\arsenal-tmp\wave28\MANTL\review-G2\` (logs\, out\).

## Result

def           | 1 rays | 2 def text | 3 values | 4 hygiene | 5 mesh | overall
--------------|--------|------------|----------|-----------|--------|--------
pz3f          | PASS   | PASS       | PASS     | PASS      | PASS   | PASS
pz3f_ger2     | PASS   | PASS       | PASS     | PASS      | PASS   | PASS
pz3_l         | PASS   | PASS       | PASS     | PASS      | PASS   | PASS
pz3j          | PASS   | PASS       | PASS     | PASS      | PASS   | PASS
pz3_m         | PASS   | PASS       | PASS     | PASS      | PASS   | PASS
pz3_m_ss      | PASS   | PASS       | PASS     | PASS      | PASS   | PASS
pz3_m_flamer  | PASS   | PASS       | PASS     | PASS      | PASS   | PASS
pz4f          | PASS   | PASS       | PASS     | PASS      | PASS   | PASS
pz4d          | PASS   | PASS       | PASS     | PASS      | PASS   | PASS
pz3           | PASS   | PASS       | PASS     | PASS      | PASS   | PASS (note N1)
pz3_ger2      | PASS   | PASS       | PASS     | PASS      | PASS   | PASS (note N1)

11 of 11 PASS. No fix order. One note (N1) for the coordinator, no action required by the rules.

## Checker set-up (own copies, own counts)

- review.js copied from `MANTB\review` unchanged (cut volume "turret", pitch bone gun_rot: both right for all 11).
- dump.js copied from `build-G\review` (brace-matched {volume} blocks, comments skipped, local .inc followed).
  Verified by hand: the only `{able {holed}}` in scope are pz3.def / pz3_ger2.def lines 50-64 (turret, turret1,
  multi-line blocks); the dump marks exactly these holed. The other 9 defs and pz3_m_body.inc have no hole volume
  and no holed flag; `/properties/robz/volumes.inc` vol_turret_hole_only gives hole_man the hole ability only.
- Poses: gun_rot 0 / -8 / +22 (mdl limits; no def has {limits} on gun_rot). All 11 are turreted: plate, ring,
  cut and mantlet all turn with the turret bone, so no traverse poses are needed (REVIEW.md (5) does not apply).
- Own targeted check t2.js (FASTER.md section 2): 936 targets on plate_mantlet (12 x 12 grid per face),
  1716 / 1560 targets on the new faces of the cut turret (pit floor, pit walls, re-cut front), pit void points,
  ring targets; 844 directions per target = front hemisphere (azimuth -75..75, elevation -20..75, 5 deg) + both
  side edges (azimuth 80..90) + above (80..89) and below (-30..-89). Engine hole rule as review.js (effHits).

## Check 1: rays (per pose: gun 0 / -8 / +22)

review.js, full sphere, 160 targets x 10313 directions (rays reaching the plate / first=plate / pit open):

def           | gun 0                 | gun -8                     | gun +22
--------------|-----------------------|----------------------------|---------------------------
pz3f          | 1650080 / 0 / 0 of 0  | 1650080 / 0 / 0 of 114400  | 1650080 / 0 / 0 of 270400
pz3f_ger2     | 1650080 / 0 / 0 of 0  | 1650080 / 0 / 0 of 114400  | 1650080 / 0 / 0 of 270400
pz3_l         | 1650080 / 0 / 0 of 0  | 1650080 / 0 / 0 of 114400  | 1650080 / 0 / 0 of 270400
pz3j          | 1650080 / 0 / 0 of 0  | 1650080 / 0 / 0 of 114400  | 1650080 / 0 / 0 of 270400
pz3_m         | 1650080 / 0 / 0 of 0  | 1650080 / 0 / 0 of 114400  | 1650080 / 0 / 0 of 270400
pz3_m_ss      | 1650080 / 0 / 0 of 0  | 1650080 / 0 / 0 of 114400  | 1650080 / 0 / 0 of 270400
pz3_m_flamer  | 1650080 / 0 / 0 of 0  | 1650080 / 0 / 0 of 114400  | 1650080 / 0 / 0 of 270400
pz4f          | 1650080 / 0 / 0 of 0  | 1650080 / 0 / 0 of 0       | 1650080 / 0 / 0 of 0
pz4d          | 1650080 / 0 / 0 of 0  | 1650080 / 0 / 0 of 0       | 1650080 / 0 / 0 of 0
pz3           | 1650080 / 0 / 0 of 0  | 1650080 / 0 / 0 of 0       | 1650080 / 0 / 0 of 36400
pz3_ger2      | 1650080 / 0 / 0 of 0  | 1650080 / 0 / 0 of 0       | 1650080 / 0 / 0 of 36400

Mantlet outline vs plate along the gun axis (all poses): 0 plate cells outside the mantlet silhouette; margins
Pz III 232.5 / 237.5 / 87.5 / 67.5 mm (left / right / top / bottom), Pz IV 130 / 135 / 85 / 75 mm (inset >= 10 %).

t2.js targeted (each pose: 936 plate targets x 844 = 789984 rays, all reach the plate):

def           | plate first | plate past 0.1 only | pit faces first, reading     | pit void open | ring first, reading
--------------|-------------|---------------------|------------------------------|---------------|--------------------
pz3f, _ger2   | 0 / 0 / 0   | 0 / 0 / 0           | front 30 only, 0 below front | 0 / 0 / 0     | 30 only
pz3_l, pz3j   | 0 / 0 / 0   | 0 / 0 / 0           | front 50 only, 0 below front | 0 / 0 / 0     | 50 only
pz3_m, _ss    | 0 / 0 / 0   | 0 / 0 / 0           | front 50 only, 0 below front | 0 / 0 / 0     | 50 only
pz3_m_flamer  | 0 / 0 / 0   | 0 / 0 / 0           | front 50 only, 0 below front | 0 / 0 / 0     | 50 only
pz4f          | 0 / 0 / 0   | 0 / 0 / 0           | front 50 only, 0 below front | 0 / 0 / 0     | 50 only
pz4d          | 0 / 0 / 0   | 0 / 0 / 0           | front 30 only, 0 below front | 0 / 0 / 0     | 30 only
pz3, _ger2    | 0 / 0 / 0   | 0 / 0 / 0           | front 50 only, 0 below front | 0 / 0 / 0     | 50 only

- "plate past 0.1 only" = rays whose every earlier entry reads 1 mm or less (or no earlier entry): 0 everywhere.
- Pit faces hit first (rays, gun 0 / -8 / +22): pz3f 211337 / 216708 / 129071; pz3_l 192097 / 193547 / 117242;
  pz3j 210558 / 215296 / 129062; pz3_m 187421 / 190049 / 109982; pz4f 363600 / 369697 / 299917; pz4d 364359 /
  370457 / 300699; pz3 150038 / 137973 / 98605. Every one enters a side-1 (front) face at the def front figure;
  the extra side-6 faces of the cut .vol are never hit first.
- Pit void points (in the old turret, not in the new turret / plate / ring / mantlet): 0 at every pose for all 11:
  plate + ring fill the pit at -8 and +22 too (review.js "pit open 0 of N" counts points inside the ring).
- hole_man (pz3, pz3_ger2): the trimmed box (world x 18.66..25.17) still overlaps the plate (x 17.2..21.74) and
  turret1; with the engine hole rule the turret / turret1 entries inside it are dropped or moved, yet 0 rays reach
  the plate first or past 0.1 only (mantlet or plate_ring always before). The Achilles fault is not present.
- hole_man trim, top hemisphere, crew boxes (182400 rays, 2000-dir sphere z > 0.05, as builder crew.js):
  hole trim alone 0 rays changed; cut turret alone 0; open (no armour before crew) 0 now / 0 backup. Builder claim
  confirmed. Whole build against the backup scene: see note N1.
- Front rays into the crew boxes, old vs new hole (rest as now): 2498 of 142464 change, first hit 0 changed; the
  change is the intended one (turret entry read at the pit floor instead of a moved entry with no side).

## Check 2: def text

- plate_mantlet: thickness 0.1, `{able {blast 0}}` (dump blast=false), component turret, tags turret mantlet_plate,
  bone gun_rot, Position 0: pz3f.def:75, pz3f_ger2.def:75, pz3_l.def:74, pz3j.def:74, pz3_m_body.inc:74 (pz3_m,
  pz3_m_ss), pz3_m_flamer.def:79, pz4f.def:70, pz4d.def:70, pz3.def:131, pz3_ger2.def:131.
- plate_ring: thickness = def turret front figure on all 6 sides (turret(30 ..) pz3f / pz4d -> 30, else 50),
  component turret, tag turret, blast default: line after each plate_mantlet line (+2).
- Names lower-case; every volume in the defs exists in the mdl and the reverse (dump: 0 missing); each new
  Polyhedron file exists and loads (plate 12 tris, ring 64, cut turret 58 / 60).
- Only in-scope defs use these mdl files (pz3j.mdl: pz3, pz3_ger2; pz3_m.mdl via pz3_m_body.inc: pz3_m, pz3_m_ss).
  pz3_m_flamer.def does not include pz3_m_body.inc (no double entries).

## Check 3: values

- BUILDPLAN rows (batch 16, PORT 40 % est, value change "no"): no armour figure changed. Diff against
  `backups\mantlet\G\`: defs only gain the 6 new lines; mdl files only gain the 2 volumes and swap the turret
  Polyhedron file; pz3j.mdl also hole_man Box 20 -> 6.5091, Position 13 -> 19.7454 (lines 737-741).
- Cast rule: not touched (no value written); turret fronts rolled per the def notes.

## Check 4: hygiene

- All 18 changed files CRLF only (0 LF-only lines), bytes above 127 unchanged in count (pz3.def / pz3_ger2.def
  240 -> 240, others 0 -> 0), 0 added bytes above 127, only the intended lines changed (no deletions in defs).
- Dated comments 2026-12-11 with owner quotes ("Do as you think best ..." and "amend the polygon shape ..."),
  poses named ("gun at 0 / min / max and 3 elevations between"); 0 apostrophes in added comment lines.
- Old .vol files untouched: pz3f/turret.vol, pz3/pz3_l__turret.vol, pz3/pz3j_kwk38__turret.vol,
  pz3n/pz3_m__turret.vol, pz3n/pz3_m_flamer__turret.vol = backup bytes; pz3/turret.vol, pz4f/turret.vol (shared
  with pz4e, group H) and the mantled.vol files = git HEAD.
- No backup or stray file inside the mod: untracked files in the 4 folders are only the 24 new __port_*.vol files of
  this build (+ pz4e__port_* of group H, pz3n__* of the earlier group G lot). The *backup* names elsewhere in the
  mod are old tracked files.

## Check 5: mesh

- 0 zero-area triangles in all 24 new .vol files (min area: cut turret 2.39, plate 10.6, ring 0.5).
- Plate and ring: 0 open edges. Cut turret: 22 open half-edges (pz3j__port_turret 24), all T-junctions (each is
  covered by opposite collinear half-edges); 0 truly open.

## Note N1 (pz3, pz3_ger2; smaller in all 11): plate_ring adds armour where turret1 top read 10

Not a 0.1 exposure and allowed by the rule that a gap filler reads the real figure on every face, but the ring
changes first hits that the backup scene gave to thinner faces:
- pz3 / pz3_ger2, top-hemisphere crew rays (182400): first hit changed on 694, all to plate_ring 50 (631 from
  turret1/top 10, 52 from turret/front 50, 11 from mantlet/30); hit paths changed on 7831 (1612 by hole+cut
  together, first hit unchanged). The ring top (world z 41.15) stands 0.18 unit above the turret1 top (40.97).
- Rays into ring targets (full sphere, 4000 dirs, gun 0 / -8 / +22) that read thinner in the backup scene:
  pz3 32623 / 47226 / 2042 (mostly turret1/top 10); pz3f, pz3_l 7033 / 9279 / 690 (mantled rear face);
  pz4f 1 / 10417 / 504, pz4d 1 / 10390 / 533 (gun_breech 25 at -8).
Option for the coordinator (not ordered): on pz3j__port_ring.vol lower the ring top to the turret1 top
(z 40.97 world) and re-run the checks; otherwise accept as is.

Nothing was run in the game.

## Second review 2026-12-11: pz3n family new build + ring top lowering

Independent run by the reviewer (scratch E:\arsenal-tmp\wave28\MANTL\review-G2\, logs in r2\). Builder logs and
changes-mant-G.md counts were not used. Fixed dump (brace-matched volumes, local .inc followed). Poses: gun_rot
elevation 0 / -8 / 22 (mdl limits; no def sets limits; all turreted, no traverse poses). Read only: no mod file
was changed. No armorview was started. Nothing was run in the game.

### Scope
- (a) pz3n, pz3n_42, pz3n_ss: pz3n.mdl turret -> pz3n__port_turret.vol, plate_mantlet pz3n__port_plate.vol and
  plate_ring pz3n__port_ring.vol on gun_rot; pz3n_body.inc:127/129 and pz3n_42.def:131/133 (plate 0.1 blast 0,
  ring 50 on all sides). hole_man unchanged (Box 20 20 6 at 13 0 7). pz3n/turret.vol equals the backup; the
  first-lot pz3n__plate_mantlet.vol and seal files are gone.
- (b) lowered ring tops (gun_rot local y / bone z): pz3 + pz3n + pz3j 4.3097 / 10.49; pz3f, pz3_l, pz3j_kwk38,
  pz3_m, pz3_m_flamer 3.8514 / 10.03; pz4f, pz4d 3.7333 / 9.8. Plate tops 3.4159 (pz3 family) and 2.748 (pz4).

### Results per def (all three poses 0 / -8 / 22)
Full sphere = review.js, 160 plate targets x 10313 directions = 1650080 rays reaching the plate per pose.
Targeted = t2.js, 936 targets x 844 directions = 789984 rays per pose, all reach the plate.

| def          | sphere first=plate | pit open | targeted plate/noReal/u10/pitVoid   | ring first (fig)      | verdict |
|--------------|--------------------|----------|-------------------------------------|-----------------------|---------|
| pz3n         | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 105 / 20337 / 4227 50 | PASS    |
| pz3n_42      | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 105 / 20337 / 4227 50 | PASS    |
| pz3n_ss      | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 105 / 20337 / 4227 50 | PASS    |
| pz3          | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 286 / 20355 / 7934 50 | PASS    |
| pz3_ger2     | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 286 / 20355 / 7934 50 | PASS    |
| pz3f         | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 18589/33364/6205 30   | PASS    |
| pz3f_ger2    | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 18589/33364/6205 30   | PASS    |
| pz3_l        | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 18589/33364/5030 50   | PASS    |
| pz3j         | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 18589/33364/6205 50   | PASS    |
| pz3_m        | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 18446/33221/3957 50   | PASS    |
| pz3_m_ss     | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 18446/33221/3957 50   | PASS    |
| pz3_m_flamer | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 18446/33221/3957 50   | PASS    |
| pz4f         | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 18343/29770/7817 50   | PASS    |
| pz4d         | 0 / 0 / 0          | 0 0 0    | 0 / 0 / 0 / 0                       | 18343/29770/7817 30   | PASS    |

- Pit sample points tested per pose (all 0 open): pz3n and pz3 families 0 / 0 / 36400; pz3f-style 0 / 114400 /
  270400; pz4 0 / 0 / 0. plateCellsOutsideMantletSilhouette 0 everywhere.
- Pit new faces hit first: front faces only, at the front figure (pz3n 142547 / 132177 / 71226 at front 50);
  belowFront 0 for every def. Ring first hits read only the ring figure (= def front figure).
- pz3n skirts: under10 0 at every pose (first-lot fault of 280 rays past only the 5 mm skirts is gone).
- Plate top covered from above at every pose: 0 plate-first from the full sphere and from the targeted above
  directions on all 14 defs; every ring top stays above its plate top (4.31 / 3.85 / 3.73 > 3.42 / 3.42 / 2.75).

### Mesh and hygiene
- pz3n__port_turret.vol: 60 tris, 0 zero-area, 24 open half-edges, all at T-junctions (0 truly open).
- pz3n__port_plate.vol and all 9 ring files: closed, 0 zero-area triangles. Smallest ring triangle area 0.4049
  (pz3j/pz3n), 0.1748 (pz3f family), 0.4926 (pz4).
- pz3n.mdl CRLF 1034->1047, +14 / -1 (the Polyhedron line). pz3n_body.inc and pz3n_42.def +6 each, high bytes
  240->240 (cp1251 comments kept). Re-edited mdl files of (b): CRLF only, 0 LF, 0 high bytes added, 0 apostrophes,
  ring comments name the new z (10.49 x2, 10.03 x5, 9.8 x2).

### Crew rays (ADDED 6; 182400 rays, top hemisphere, against the backup scene)
- pz3n: open 0 now / 0 backup; first hit changed 0; paths changed with plate and ring left out 0; all changes
  7730 paths changed, first hit 0. pz3: first hit changed 0 (694 before the ring was lowered), paths 7730.
- Changed paths only gain real armour (ring 50 on top of existing hits). Acceptable under ADDED (6).

### Roof rays (ring hit first from above where the backup read a 10 mm roof)
Metric: rays from the upper hemisphere that now hit plate_ring first, and the first hit of the same ray in the
backup scene; plus a straight-down grid of 0.05 u cells (0.0625 cm2 each). Counts per pose 0 / -8 / 22:

| unit       | ring first from above | backup read roof/top 10 | down-grid cells was roof 10 (area)  |
|------------|-----------------------|-------------------------|-------------------------------------|
| pz3n (x3)  | 85 / 33842 / 2761     | 2 / 23655 / 269         | 67 (4.2) / 6141 (383.8) / 1 (0.1)   |
| pz3 (x2)   | 121 / 33842 / 3237    | 2 / 23655 / 269         | 67 (4.2) / 6141 (383.8) / 1 (0.1)   |
| pz3f style | 31564 / 54438 / 3058  | 0 / 0 / 0               | 36 (2.3) / 0 / 0                    |
| pz4f, pz4d | 20270 / 45232 / 3706  | 1 / 3 / 1               | 0 / 239 (14.9) / 264 (16.5)         |

- The coordinator's 10299 / 82 used another sampling; same direction and order of size at -8 and 22.
- Cause: at -8 the ring's rear-top edge (local x -2.79) rises about 0.39 u (2.79 x sin 8) above the turret1 top
  (world z 40.97). turret1 is the front-plate box whose top face reads 10.
- Answer: yes, on those paths a ray reads ring 50 where the mod roof is 10 (about 384 cm2 seen straight down at
  -8 on pz3 / pz3n, a few cm2 elsewhere). It is not a 0.1 exposure and no ray reads less than before; the real
  edge-on front plate and mantlet sit there, so 50 is closer to reality than 10. Verdict: acceptable, a note,
  not a FAIL.

### Fix orders
- None required. All 14 defs PASS.
- Optional (coordinator's call): slope the pz3 / pz3n / pz3j ring top so the rear-top edge sits at about bone
  z 10.10 with the front edge kept at 10.49 (stays above the plate top: 3.92 > 3.42 local), then re-run the
  full sphere, t2 and roof checks at 0 / -8 / 22.

Nothing was run in the game.

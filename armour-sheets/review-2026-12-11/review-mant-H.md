# Mantlet alignment review, group H (2026-12-11)

Reviewer: independent reviewer for group H, per E:\arsenal-tmp\wave28\MANTL\REVIEW.md (G = H).
Scope: 20 defs on 10 mdls. Mod read only; no mod file changed. Nothing was run in the game:
every result below is a geometry trace against the engine hole rules, not an in-game test.

Scratch and scripts: E:\arsenal-tmp\wave28\MANTL\review-H\ (dumpH.js, checkH.js, axisH.js, holecov.js,
meshH.js, tjunc.js, sum.js; results in out\, first run in out1\, summary in sum.txt, gun axis in axis.txt).

## Verdict

| Unit                | mdl          | 1 rays | 2 text | 3 values | 4 hygiene | 5 leftovers | Result       |
|---------------------|--------------|--------|--------|----------|-----------|-------------|--------------|
| pz4e                | pz4e         | PASS   | PASS   | PASS     | PASS      | PASS        | PASS (warn)  |
| pz4g                | pz4g         | PASS   | PASS   | PASS     | PASS      | PASS        | PASS (warn)  |
| pz4g_42             | pz4g         | PASS   | PASS   | PASS     | PASS      | PASS        | PASS (warn)  |
| pz4g_ger2           | pz4g         | PASS   | PASS   | PASS     | PASS      | PASS        | PASS (warn)  |
| pz4h                | pz4h         | PASS   | PASS   | PASS     | PASS      | PASS        | PASS (warn)  |
| pz4h_ger2           | pz4h         | PASS   | PASS   | PASS     | PASS      | PASS        | PASS (warn)  |
| pz4h_vet            | pz4h         | PASS   | PASS   | PASS     | PASS      | PASS        | PASS (warn)  |
| pz4j                | pz4j         | PASS   | PASS   | PASS     | PASS      | PASS        | PASS (warn)  |
| pz4j_vet            | pz4j         | PASS   | PASS   | PASS     | PASS      | PASS        | PASS (warn)  |
| pz5d                | pz5d         | PASS   | PASS   | PASS     | PASS      | PASS        | PASS (warn)  |
| pz5g_veteran        | pz5g         | PASS   | PASS   | PASS     | PASS      | PASS        | PASS (warn)  |
| pz5g_ace            | pz5g         | PASS   | PASS   | PASS     | PASS      | PASS        | PASS (warn)  |
| panther5g_hungarian | pz5g         | PASS   | PASS   | PASS     | PASS      | PASS        | PASS (warn)  |
| stug3g              | stug3g       | PASS   | PASS   | PASS     | PASS      | PASS        | PASS         |
| stug3g_vet          | stug3g       | PASS   | PASS   | PASS     | PASS      | PASS        | PASS         |
| stug3g_ace          | stug3g (ace) | PASS   | PASS   | PASS     | PASS      | PASS        | PASS         |
| stuh42              | stuh42       | PASS   | PASS   | PASS     | PASS      | PASS        | PASS         |
| stuh42_vet          | stuh42       | PASS   | PASS   | PASS     | PASS      | PASS        | PASS         |
| su85                | su85         | FAIL   | PASS   | PASS (n) | PASS      | PASS        | FAIL         |
| su85_guard          | su85         | FAIL   | PASS   | PASS (n) | PASS      | PASS        | FAIL         |

(warn) = pit floor adds armour on the gun axis, see W1. (n) = stale comment, see N1.

## Dump fault (REVIEW.md ADDED 2026-12-11 (4))

- My dump (review-H\dumpH.js) does NOT have the fault: it reads {able {holed}} from brace-matched def AND mdl
  volume blocks with comments stripped, so multi-line blocks count. Holed found: pz4g/pz4h family turret,
  turret1; pz5g family turret1, turret2; stug3g/stuh42 body2, mantlet1 (mdl); su85 body, body2; pz4e, pz4j,
  pz5d none. No re-dump with build-A\review\dump.js was needed.
- The builder's run used the faulty one-line regex, its pit check read "pit open 0/0" (measured nothing),
  its runs for stug3g_ace, stug3g_vet, stuh42_vet crashed (no cache json) and it never turned gun_rot2.
  Its PASS does not count.
- Engine rule used (game/eRayTrace.cpp:432-476, TraceHoles): a holed volume whose enter and exit both lie
  in a hole span is dropped; otherwise only its entry moves to the hole exit and hit.material (the entry
  face side, eGameEntityVolume.cpp:126) is kept. My first run read a moved entry as side 0; the second run
  keeps the entry side. Both runs below.

## Check 1: targeted rays

Poses: gun_rot 0 / min / max; casemates (stug3g, stuh42, su85) crossed with gun_rot2 0 / min / max = 9 poses
(REVIEW.md ADDED (5) met: stug3g / stuh42 el -6 / 0 / 20 x tr -12 / 0 / 12, su85 el -5 / 0 / 20 x tr -5 / 0 / 5).
A = plate_mantlet grid 12 (936 targets x 626 dirs = 591552 rays per pose): plateFirst, noCover.
B = pit points (inside old cut vol, outside new cut / plate / ring / mantlets), rays in: gap = reach the
point without meeting mantlet, plate_ring or a real plate (>= 1); plateOnly = only plate_mantlet.
C = new pit faces of the cut vols: thin = a face < 1 mm (or null) is hit first.

| Unit family (all sister defs equal) | Pose (el / tr)   | plateFirst | noCover run2 (run1) | gap | thin |
|-------------------------------------|------------------|------------|---------------------|-----|------|
| pz4e, pz4g x3, pz4h x3, pz4j x2     | 0 / -8 / 22      | 0          | 0 (0)               | 0   | 0    |
| pz5d, pz5g x3                       | 0 / -8 / 14      | 0          | 0 (0)               | 0   | 0    |
| stug3g, _vet, _ace                  | -6 / -12         | 0          | 0 (3)               | 0   | 0    |
| stug3g, _vet, _ace                  | -6 / +12         | 0          | 0 (4)               | 0   | 0    |
| stug3g, _vet, _ace                  | other 7 poses    | 0          | 0 (0)               | 0   | 0    |
| stuh42, _vet                        | all 9 poses      | 0          | 0 (0)               | 0   | 0    |
| su85, su85_guard                    | 0 / 0, +-5       | 0          | 0 (0)               | 0   | 0    |
| su85, su85_guard                    | -5 / -5          | 0          | 0 (0)               | 3   | 0    |
| su85, su85_guard                    | 20 / 0           | 0          | 0 (0)               | 16  | 0    |
| su85, su85_guard                    | 20 / -5          | 0          | 0 (0)               | 54  | 1    |
| su85, su85_guard                    | 20 / +5          | 0          | 0 (0)               | 38  | 49   |

Run1 thin counts (stug 3-9, stuh 15, su85 6-59) were all moved entries read as side 0; with the entry side
kept they read 80 / 30 / 45, except the su85 0.1 hits above. The stug noCover 3 / 4 in run1 were the same
artefact.

Hole trim (rays over the interior targets and the old hole box, trimmed hole vs old size):
- pz4g, pz4h, pz5g families, su85: 0 rays change.
- stug3g family: 2705 rays change (2408 top), all from incasemate 2 (old) to body2 front 80 (trimmed);
  newLessArmour 0. stuh42: 3205 change (2874 top), newLessArmour 0, newMoreArmour 10. The trim only adds.
- holecov: trimmed holes still cover all old in-hole surface for pz4g, pz4h, pz5g, stug3g, stug3g_ace,
  stuh42. su85 hole_man: 8 body2 front samples (x 29.5-37.8) and 71 body rear (0.1 inner wall) samples
  left the hole; body2 front was a moved entry before as well (still read 45), so no armour was lost there.

Mesh: 0 zero-area and 0 sliver faces in all 32 new __port_ vols. Open edges in the new cut vols (22-44
each) are all T-junctions, 0 real gaps; inside test parity disagreement 0/4000 (Panther turret2 1/4000).

Gun axis (25 straight shots along the gun through the plate, axis.txt), trimmed vs before the build:
- pz4e 35 > 0.1 > turret bottom 10 (was 35 > 30). pz4g/h/j 50 > 0.1 > 10 (was 50 > moved front 50).
- pz5d 94.7 > 0.1 > 17 (was 94.7 > 100 > 100). pz5g 105.9 > 0.1 > 30 (was 105.9 > moved front 100).
- stug3g / stuh42 50 > 0.1 > body2 bottom 0.1 (was 50 > moved front 80). Good.
- su85 53 > 0.1 > body bottom 45 > body2 front 45 (was 53 > moved body2 front 45). At el 20, 10 of 25
  shots meet body front 45 BEFORE plate_mantlet (53 > 45 > 0.1 > 45).

### su85 / su85_guard failures

- F1 thin face first: new pit faces of su85__port_body.vol carry side "right" = 0.1 (def body thickness
  45 45 45 0.1 0.1 45). At el 20 / tr +5, 49 rays hit such a face first; at el 20 / tr -5, 1 ray. Samples at
  x 39.47, y 5.9-6.7, z 29-34, rays from the front right. Owner rule broken (0.1 exposed alone).
- F2 gap: 3 / 16 / 54 / 38 rays (el -5 tr -5, el 20 tr 0, -5, +5) reach the open pit through body/right
  0.1 only, meeting no mantlet, ring or real plate. Pit points at x 40.22, z 28.4-29.4.
- F3 port thicker, not thinner: pit floor body/bottom 45 sits behind plate_mantlet on every gun-axis shot,
  and at el 20 the body front 45 lies between mantlet and plate. Gun opening reads 53 + 45 + 45 instead of
  53 + 45.
- Files: resource/entity/-vehicle/tank_medium/su85/su85.mdl:640-645 (hole_man, Box 5.78 9.8 8.0 at x
  43.11, was 30.0 at x 31.0) and su85__port_body.vol (new faces in the old cut).

## Check 2: def text - PASS (all 20)

Every def: {volume "plate_mantlet" {tags ...} {component turret|body} {thickness 0.1} {able {blast 0}}} on
bone gun_rot; plate_ring uniform real figure equal to the cut volume front (pz4e 30, pz4g/h/j 50, Panther
100, StuG/StuH 80, su85 45). Volume names match mdl / vol both ways, lower case, 32 __port_ files present.

## Check 3: values - PASS

- pz4e ("armor_mantlet" t(35.0)) rolled, comment present, matches BUILDPLAN 35.0. The macro covers no
  volume; the mantled volume reads 35 from its own figure.
- su85 / su85_guard ("armor_mantlet" t(53.0)) at su85.def:123 and su85_guard.def:123, comment at :122
  "nominal 60 mm x 0.8826 = 53.0" (rule A1: 0.7866 + 0.0016 x 60). Matches BUILDPLAN. GoH material not
  re-checked (builder says the same).
- All other changed lines diffed against E:\RobZ Realism\backups\mantlet\H\: only intended lines changed.
- N1 (note, not a fail): su85.def:123 / su85_guard.def:123 trailing comment still says "mantlet 45.2 (cast:
  nominal 52 mm x 0.8698"; lines 91 and 94 of both defs still say "reads 45.2".

## Check 4: hygiene - PASS

CR count = line count in all 30 changed files (CRLF kept). Dated comments carry the owner quotes. 0
apostrophes in all 30 diffs. No backup files in the group folders (only the old pz5g .pdn art files).

## Check 5: leftovers - PASS

No unit of group H was restored; nothing left over.

## Warnings

- W1 pit floor on the gun axis: the bottom slot of the cut vol is read behind plate_mantlet on every
  gun-axis pierce: pz4e/g/h/j +10, pz5d +17, pz5g family +30. Never hit first (check C thin 0), so the owner
  rule holds; the brief accepted a bottom-slot pit floor only "when no ray reaches it". Fidelity only.

## Fix orders

1. su85 / su85_guard (FAIL): re-label the new pit faces of su85__port_body.vol that read side right / rear
   (0.1) to a real side (45, as the cut front), or close the pit side walls with plate_ring, so no 0.1
   face is first and no gap ray exists at el -5..20, tr -5..5. Re-run check B/C at all 9 poses.
2. su85 / su85_guard: put the pit floor (body bottom 45) behind the plate span on a thin slot, or extend
   hole_man back so it covers the pit floor while plateFirst stays 0; also keep the body front 45 out of the
   mantlet-plate span at el 20. Target gun axis 53 > 0.1 > (thin) > body2 front 45. Else treatment NONE and
   restore from backups\mantlet\H.
3. su85.def:123 and su85_guard.def:123 (N1): update the stale 45.2 / nominal 52 trailing comment; lines 91,
   94 "reads 45.2" to 53.0.
4. Optional (W1): give the pit floor of pz4/pz5 cut vols a thin slot side if the owner wants the gun
   opening to read only the mantlet.
5. In game: none of this was run in the game; test a gun-axis shot and a side shot at el 20 on su85 after
   the fix, and one on stug3g at tr 12.

## Batch 17 review, 2026-12-11 (builder claims: changes-mant-H.md section 9)

Own run, nothing run in the game. Rules: REVIEW.md with ADDED (4) fixed dump, (5) casemates at 9 poses,
(6) full sphere. Mod read only; git status / diff only (no stash, reset or checkout).
- Dump: review-H\dumpH.js re-run on su100, su100_guard, stug3f_8, stug3g, stug3g_ace, stuh42 (brace-matched
  def + mdl blocks). Holed found: su100 body, body2; stug3f_8 none; stug3g / stuh42 body2, mantlet1. Same as
  the builder's rev2 cache. Old scene = backups\mantlet\H, which equals git HEAD (checked, CR ignored).
- Checker: review-H\checkF.js (my own; results outF\, logs logsF\, summary sumF.js). Full sphere fib(10313),
  160 targets per part, holes one span per volume, a hole-moved entry keeps its entry side.
  Poses: elevation bone = the bone of plate_mantlet, traverse bone = its nearest ancestor with limits:
  stug3f_8 gun_rot -8..20 x gun_rot1 -10..10; su100 gun_rot1 -3..20 x gun_rot2 -5..5; stug3g / stuh42
  gun_rot -6..20 x gun_rot2 -12..12. Pz IV / Panther: elevation only (turret has no limits).
- Parts: A = plate_mantlet targets: plateFirst, thinOnly (no mantlet, plate_ring or face >= 1 before the
  plate). B = pit points: open (no hit at all), thinOnly. C = new pit faces of the cut vol: hit first, and
  first face < 1. W = whole-ray total (one entry per volume, all figures) new vs HEAD on every A/B/C ray
  whose new path meets no mantlet: count of rays lower than HEAD ("front path weaker"). X = 25 gun-axis
  shots: total new vs HEAD.

### Verdict, batch 17

| Def                 | A pf | A thinOnly (per pose) | B open | B thinOnly   | C first | W weaker | X higher | Result |
|---------------------|------|-----------------------|--------|--------------|---------|----------|----------|--------|
| su100               | 0    | 0                     | 0      | 0            | 0       | 0        | 0        | PASS   |
| su100_guard         | 0    | 0                     | 0      | 0            | 0       | 0        | 0        | PASS   |
| stug3f_8            | 0    | 23-47 (342 in 9)      | 0      | 127-194 el20 | 0       | 0        | 0        | FAIL   |
| stug3g              | 0    | 0                     | 0      | 0            | 0       | 0        | 0        | PASS   |
| stug3g_ace          | 0    | 0                     | 0      | 0            | 0       | 0        | 0        | PASS   |
| stuh42 (+ _vet)     | 0    | 0                     | 0      | 0            | 0       | 0        | 0        | PASS   |
| stug3f              | restored, equals HEAD                                                                | PASS   |
| su122               | restored, equals HEAD                                                                | PASS   |
| sig33b              | restored, equals HEAD                                                                | PASS   |
| stug4g, stug4g_vet  | restored, equals HEAD                                                                | PASS   |
| su85, su85_guard    | mdl equals HEAD; def = HEAD + value 53.0 and comments                                | PASS   |

All counts at all 9 poses, 1650080 plate rays per pose. su100_guard: same mdl, and its def differs from
su100 only in props, ammo, speed and tags (no armour line); its own run (2 poses) gave the same zeros, the
other 7 poses are taken from su100. stuh42_vet shares stuh42.mdl and its armour lines.

### (a) New builds

- su100 / su100_guard PASS: pit points 953-1200 per pose, all covered (open 0, thinOnly 0); pit faces never
  hit first; text: plate_mantlet {thickness 0.1} {able {blast 0}} component body on gun_rot1, plate_ring 75
  (= body2 front 75) on gun_rot1, su100__port_* present, lower case, CRLF kept, 0 apostrophes, no backups
  in the folder. Mesh: 0 zero-area / sliver faces; 24 open edges of su100__port_body2.vol all T-junctions,
  0 real gaps, parity 0/4000. Gun axis: 68 > 0.1 > incasemate 2 > body2 right 0.1 (HEAD 68 > 2 > body2
  front 75 > 10): lower at el 0 / -3, equal at el 20 (both read body2 moved front 75). Never higher.
- stug3f_8 FAIL on thin-only paths (rule: 0 thin-only paths), details in (b). Everything else passes:
  plateFirst 0, open 0, C 0, W 0, gun axis never higher (el 0 tr 0: 47 > 30 > 50 > 0.1 lower than HEAD
  47 > 30 > 50 > 50; other poses equal to HEAD). Text, CRLF, mesh (20 open edges all T-junctions) PASS.
  The builder's table gives "pitOpen 0" only; the B thin-only count below was not reported.

### (b) stug3f_8 thin-only path

- A: 23-47 rays per pose (342 over 9 poses) reach plate_mantlet past only body2/bottom 0.1. Directions:
  side and rear-side, 8-15 degrees below level (|y| 0.85-0.99, z -0.13..-0.26), not from straight below.
  The entry is the underside of the superstructure (body2 bottom side, 0.1), then the plate rear face at
  x 16.95. Same count as the builder's 23-47.
- At HEAD the same rays met body2/bottom 0.1 and then nothing real in 268 of 342, the mantlet 50 after the
  point in 71, body6 30 in 1, the mantlet before the point in 2. They did NOT meet the real front 50: the
  engine takes one entry per volume, so after the 0.1 bottom the body2 front is not met again. The thin
  path into the casemate was there at HEAD; the build puts the 0.1 plate on it.
- B (not in the builder's claim): at el 20 the raised mantlet leaves pit points 209-224, and 127 / 194 /
  192 rays (tr 0 / -10 / 10) reach them past only body2/bottom 0.1 (same side-below directions). At HEAD
  these points were inside body2 behind the same 0.1 entry (W = 0: no ray totals less than HEAD).
- Verdict: FAIL by the stated rule. Severity low: no front path is weaker, and the path existed at HEAD.
- Pit floor bottom 0.1 -> top 10: accepted. No pit face is hit first at any pose, no ray totals less than
  HEAD, and the gun axis stays below HEAD (+10 behind the plate at el 0 only).

### (c) Restores

- git status shows no change for stug3f, su122, sig33b and stug4g (incl. stug4g_vet.def): equal to HEAD.
  su85.mdl equals HEAD. No __port vol is left in these folders. No file in the mod references a vol in
  backups\mantlet\H\removed (grep for sig33b / stug3f / stug4g / su122 / su85 "__port" found only isu122,
  group of its own). plate_mantlet / plate_ring: no line in these defs and mdls.
- su85.def / su85_guard.def vs HEAD: 3 comment lines changed (91, 94: "reads 45.2" now "reads 53.0 (was
  45.2)"), 1 dated comment added (122), and line 123 ("armor_mantlet" t(45.2)) -> t(53.0) with the trailing
  comment updated. Nothing else. Rule A1: 60 x min(1, 0.7866 + 0.0016 x 60) = 60 x 0.8826 = 52.96 ->
  53.0, correct. The macro armor_mantlet (properties/tank_unarmed.ext:582) covers volumes "mantlet*" and
  su85.mdl has one such volume, "mantlet": the figure is for the mantlet alone. Gun axis 53 > body2
  moved front 45 (HEAD geometry). N1 closed.

### (d) W1 pit floors, Pz IV / Panther

pz4e, pz4g, pz4h, pz4j, pz5d, pz5g_veteran (one def per mdl), full sphere, 3 elevations: plateFirst 0,
thinOnly 0, pit faces never hit first (C first 0 over 35558-254442 face rays), W weaker 0, gun axis lower
than HEAD on all 25 shots at every pose. The floor is only met behind mantlet + plate, where it adds
10 / 17 / 30 to the ordered mantlet + 0.1. No path reads weaker than the real plate there. Can stay.

### (e) Full sphere, 9 poses: stug3g, stug3g_ace, stuh42

All zeros at all 9 poses (table above). Gun axis lower than HEAD (12-25 of 25 shots), never higher.
The earlier targeted PASS holds on the full sphere.

### Fix orders, batch 17

1. stug3f_8 (choose one): (A) add a filler volume, or several convex boxes (owner "You can use multiple
   polygons"), inside body2 below and behind plate_mantlet and under the pit, with a real figure on every
   face (10 like the pit floor, or the body2 side 30), so that no ray from the sides below reaches
   plate_mantlet or the pit past only body2/bottom 0.1. Keep the gun-axis total at or below HEAD (filler
   figure on the gun axis 39.9 or less) and re-run A / B at all 9 poses. (B) Restore stug3f_8 from
   backups\mantlet\H. Re-labelling the overhang underside of body2 to a real figure would also close it,
   but it is an armour value change and needs the owner.
2. Report the pre-existing stug3f_8 underside (body2 bottom 0.1 seen from the sides 8-15 degrees below level)
   as an open item: at HEAD it already lets side shots into the casemate past 0.1.
3. In game (not done here): on stug3f_8 after the fix, a side shot from below the superstructure line at
   el 20; on su100 a gun-axis shot and a side shot at el 20 / tr 5.

## Round 3 review, 2026-12-11 (builder claims: changes-mant-H.md section 11, not taken on trust)

Scope: stug3f_8 (re-applied with Box sills body2_sill_l / _r 30 and the T-junction split of
stug3f8__port_body2.vol, 44 -> 52 faces) and sig33b (applied with Box sills 50 under the sponsons).
Nothing was run in the game. Read only on the mod; no mod file changed.

Trace rules used (own run, eng8.js + checkF8.js in E:\arsenal-tmp\wave28\MANTL\review-H):
- mdl {Box} by eBox::Trace (eTraceVolume.cpp:718-798): a crossing counts only strictly inside the other two
  half sizes; fewer than 2 = miss; entry = nearer crossing (ADDED (7)).
- .vol by ePolyhedron (1e-4 merge). Odd crossing count on a .vol = entry hit at the step start with the
  front figure, kept in first flight (ADDED (8), eGameEntityVolume.cpp:130-137, eBullet.cpp:686). Plate-first
  rays whose first hit is such an odd entry go to the column "odd", not to "plate first".
- Full sphere 10313 directions, 160 plate targets per pose, HEAD scene = git HEAD (= backups\mantlet\H).
- Poses: stug3f_8 el -8 / 0 / 20 x tr -10 / 0 / 10 (gun_rot / gun_rot1). sig33b el -3 / 0 / 20 x
  tr -3 / 0 / 3 on Gun_rot / Gun_rot1: the shield is fixed but the gun moves, so the gun-axis shots move.

### Verdict, round 3

| def      | result | plate first | odd | thin-only | pit open / thin | weaker | gun axis higher | sills       |
|----------|--------|-------------|-----|-----------|-----------------|--------|-----------------|-------------|
| stug3f_8 | FAIL   | 0           | 0   | 0         | 0 / 0           | 0      | 0               | stick out   |
| sig33b   | FAIL   | 0           | 18  | 0         | no pit          | 0      | 5-9 of 25 at 6  | stick out   |

Both FAILs are geometry fixes (sill placement; sig33b ring seams on the gun axis), not armour holes.
Counts are per pose; every pose of stug3f_8 and of sig33b is listed below.

### (a) Pass rule, per pose

stug3f_8 (1.65 million plate rays per pose):

| el / tr  | plate first | odd | thin-only | pit points | pit open | pit thin-only | pit faces first | weaker | X up |
|----------|-------------|-----|-----------|------------|----------|---------------|-----------------|--------|------|
| 0 / 0    | 0           | 0   | 0         | 0          | 0        | 0             | 0               | 0      | 0    |
| 0 / -10  | 0           | 0   | 0         | 0          | 0        | 0             | 0               | 0      | 0    |
| 0 / 10   | 0           | 0   | 0         | 0          | 0        | 0             | 0               | 0      | 0    |
| -8 / 0   | 0           | 0   | 0         | 0          | 0        | 0             | 0               | 0      | 0    |
| -8 / -10 | 0           | 0   | 0         | 0          | 0        | 0             | 0               | 0      | 0    |
| -8 / 10  | 0           | 0   | 0         | 0          | 0        | 0             | 0               | 0      | 0    |
| 20 / 0   | 0           | 0   | 0         | 224        | 0        | 0 (was 127)   | 0               | 0      | 0    |
| 20 / -10 | 0           | 0   | 0         | 211        | 0        | 0 (was 194)   | 0               | 0      | 0    |
| 20 / 10  | 0           | 0   | 0         | 209        | 0        | 0 (was 192)   | 0               | 0      | 0    |

- The 342 thin-only rays (body2/bottom 0.1) and the pit thin-only 127 / 194 / 192 at el 20 are gone.
- Gun axis: el 0 / tr 0 lower than HEAD on 25 of 25 shots, all other poses equal; never higher.
- Blast: plate_mantlet blast 0 (def line 84). The builder's odd 0 claim holds.

sig33b (fixed shield; plate counts the same at all 9 poses):

| el / tr        | plate first | odd | thin-only | pit faces first | weaker | X higher | X max up | X lower |
|----------------|-------------|-----|-----------|-----------------|--------|----------|----------|---------|
| 0 / 0, -3 / 0  | 0           | 18  | 0         | 0               | 0      | 0        | 0        | 20      |
| 0 / +-3        | 0           | 18  | 0         | 0               | 0      | 5        | 80.3     | 20      |
| -3 / +-3       | 0           | 18  | 0         | 0               | 0      | 5        | 80.3     | 20      |
| 20 / 0         | 0           | 18  | 0         | 0               | 0      | 5        | 160.1    | 14      |
| 20 / +-3       | 0           | 18  | 0         | 0               | 0      | 9        | 160.2    | 14      |

- There are no pit points: the cut body2 and the plates fill the HEAD body2 solid. Plates have blast 0
  (def lines 44-61).
- Gun axis higher, FAIL against "gun-axis total not above HEAD" at 6 of 9 poses. The builder checked one
  pose only and reported "higher 0", but the gun moves (Gun_rot -3..20, Gun_rot1 -3..3) while the shield
  and rings do not.
  - tr +-3: the axis line runs along the seam of plate_ring2 and plate_ring3 and enters both (80 + 80):
    190.3 against HEAD 110 (mantlet 30 + body2 front 80).
  - el 20: the line enters plate_ring4 (or ring3) top and body2 front at the same point (84.09), so the
    ring 80 is added on top of the real front 80: 216.2 against HEAD 136.1. Where it also crosses ring2,
    296.2.
- Gun axis lower: 20 of 25 shots at el 0 read mantlet 30 + plate 0.1 + body2 bottom 0.1 = 30.2, against
  HEAD 110. This is through the mantlet, so the rule allows it. Noted for the owner: the gun-axis
  protection is now the mantlet box figure alone (30).

### (b) Sills

Part S: targets inside crew, engine, inventory (ammunition), trackleft, trackright. 40 points each,
full sphere, 412520 rays per target. The sum of figures before the point is compared, new against HEAD.
Direction "below" = shooter more than 30 degrees under level; "side-below" = 0 to 30 degrees under.

No "below" column: gains from below are 0 on every row.

| unit     | target     | gain  | via sill | mean | max   | side-below | lose (mantlet) |
|----------|------------|-------|----------|------|-------|------------|----------------|
| stug3f_8 | crew       | 21402 | 19645    | 31.7 | 50.1  | 0          | 0              |
| stug3f_8 | engine     | 7505  | 7135     | 31.0 | 50.1  | 0          | 0              |
| stug3f_8 | inventory  | 20212 | 19320    | 30.9 | 50.1  | 0          | 0              |
| stug3f_8 | trackleft  | 9920  | 9377     | 31.1 | 50.1  | 0          | 0              |
| stug3f_8 | trackright | 10231 | 9571     | 31.3 | 50.1  | 0          | 0              |
| sig33b   | crew       | 19802 | 18300    | 53.4 | 160.2 | 2031       | 505            |
| sig33b   | engine     | 4925  | 4694     | 52.1 | 160.2 | 2139       | 292            |
| sig33b   | inventory  | 15577 | 15131    | 51.2 | 160.2 | 0          | 293            |
| sig33b   | trackleft  | 16513 | 16002    | 52.0 | 240.3 | 0          | 21             |
| sig33b   | trackright | 16853 | 16251    | 52.4 | 240.3 | 0          | 66             |

- Shots from below are not changed at all: those reach the crew, engine and ammunition through the hull
  bottom first, and the sills lie above the hull roof.
- The gains are almost all from level or above. Plunging and side shots pass the superstructure or
  sponson side, then go down through the sill into the hull roof or onto the track top.
  - stug3f_8 example: body2 side 30 > sill 30 > body top 0.1, against HEAD body2 side 30 > body top 0.1.
  - sig33b, side-below: about 2000 rays to the crew and the engine gain through the sill.
- Gains not via a sill (gain minus via sill) are rays whose path changed through the mantlet, plate or ring
  layout.
- Losses: none on stug3f_8. On sig33b every loss goes through the mantlet (allowed).

Placement (sill volume sampled on a 12^3 grid, plus rays whose first hit is the sill):

3f8 = stug3f_8, s33 = sig33b; b = body, b1 = body1, b2 = body2. "HEAD none" = first hit is the sill
while the HEAD scene meets nothing on that whole line.

| sill       | box x / y / z                             | inside HEAD     | outside HEAD | first hit | HEAD none    |
|------------|-------------------------------------------|-----------------|--------------|-----------|--------------|
| 3f8 sill_l | -15.9..31.4 / -19.30..-14.00 / 26.0..27.6 | b2 1320, b 264  | 144 (8 %)    | 69931     | 1599 (2.3 %) |
| 3f8 sill_r | -15.9..31.4 / 14.00..19.30 / 26.0..27.6   | b2 1320, b 264  | 144 (8 %)    | 67580     | 1395 (2.1 %) |
| s33 sill_l | -17.6..28.9 / -26.8..-17.3 / 26.9..28.6   | b2 1332, b1 168 | 348 (20 %)   | 159678    | 4163 (2.6 %) |
| s33 sill_r | -17.6..28.9 / 17.3..26.8 / 26.9..28.6     | b2 1332, b1 84  | 372 (22 %)   | 162986    | 4375 (2.7 %) |

- stug3f_8:
  - HEAD body2 is |y| <= 19.03 and z >= 26.27; HEAD body is |y| <= 18.94 and z <= 26.27. The collision
    model has no sponson overhang: the superstructure is as wide as the hull.
  - The sills sit along the foot of the superstructure side walls, across the hull-roof joint.
  - Their outer faces are at |y| = 19.30, 0.27 outside body2 and body along the whole length. That strip
    catches 1395-1599 rays that miss the vehicle at HEAD. Not inside the hull outline: FAIL.
  - Real plate there [I]: the superstructure-to-hull joint. A 30 strip under the side wall adds a second
    30 to plunging shots that have already passed the 30 side. The real StuG III F/8 had no second 30 mm
    plate under the side wall as far as this review can tell. Source needed before the 30 is kept.
- sig33b:
  - HEAD body2 (the sponsons) is |y| <= 26.47 with floor z = 27.22. HEAD body1 (hull) is |y| <= 18.78 with
    roof z = 28.02.
  - The sills span |y| 17.3..26.8 and z 26.9..28.6. They stand where the sponson floor is (over the
    tracks), but stick out 0.33 past the sponson side and 0.32 below the sponson floor.
  - So 20-22 % of each sill is outside the HEAD outline, and 4163 / 4375 rays that miss the vehicle at
    HEAD hit a sill. The track targets gain up to 240.3 from above (sill 50 over a track top that was
    open at HEAD). Not inside the hull outline: FAIL.
  - Figure [I]: 50 is the casemate side figure. A sponson floor is a floor plate and was much thinner on
    the StuG III family as far as this review can tell; the 50 needs a source or a floor figure.

### (c) T-junction split, stug3f8__port_body2.vol 44 -> 52 faces - PASS

- Same 28 vertices.
- Inside parity disagrees on 0 of 40000 random points.
- Per-side areas are identical (side 1..6: 345.348 / 1255.247 / 610.185 / 1052.922 / 419.365 / 1869.828).
- Mesh: 0 open edges, 0 non-manifold, 0 zero / sliver faces.

### (d) sig33b fixed shield - PASS

- mantlet is on bone gun_shield, a plain bone under body1: not revolute, no limits in the mdl (lines
  159-163), no def bone block.
- The animations do not move it:
  - fire.anm moves body and gun only.
  - hit.anm and start.anm move body only, so the whole vehicle moves together.
  - open.anm has no gun_shield track.
- plate_mantlet..4 and plate_ring..4 sit on body1. One pose is right for the plates.
- Only the gun volume moves (Gun_rot -3..20, Gun_rot1 -3..3). That movement is why the gun-axis check
  above needs 9 poses.

### (e) sig33b odd-count rays

- 18 plate rays per pose read odd (1 crossing on the whole line), the same at all 9 poses. The builder
  said 15.
- In first flight each gives an entry hit at the step start with the front figure of the plate:
  0.1, blast 0.
- Of 15 sampled: plate_mantlet4 9, plate_mantlet 3, plate_mantlet3 3.
- The lines graze plate edges, coming from all round. Some samples:

| from (x y z)            | first-flight hit        | next on the line                                     |
|-------------------------|-------------------------|------------------------------------------------------|
| 0.46 -0.84 -0.28        | plate_mantlet3 0.1 odd  | gun 48 > mantlet 30 > plate_ring2 80                 |
| -0.04 -0.64 0.77        | plate_mantlet3 0.1 odd  | plate_ring3 80 odd > plate_ring2 80                  |
| 0.33 0.89 0.32          | plate_mantlet 0.1 odd   | mantlet 30 > plate_ring 80                           |
| 0.36 0.88 -0.32         | plate_mantlet 0.1 odd   | mantlet 30 > plate_ring 80                           |
| 0.22 -0.80 -0.56        | plate_mantlet4 0.1 odd  | trackleft 20 > body1 left 30 > gun 48 > mantlet 30   |
| -0.68 0.42 0.60         | plate_mantlet4 0.1 odd  | body2 top 20 > gun 48                                |
| 0.80 -0.49 0.35         | plate_mantlet4 0.1 odd  | gun 48 > mantlet 30 > plate_ring3 80                 |
| -0.60 0.37 -0.71        | plate_mantlet4 0.1 odd  | trackright 20 > body1 bottom 15 > body2 bottom 0.1   |
| 0.24 -0.15 -0.96        | plate_mantlet4 0.1 odd  | body1 bottom 15 > mantlet 30 > gun 48                |
| 0.12 0.80 0.58          | plate_mantlet 0.1 odd   | plate_ring 80 odd > plate_ring2 80                   |

- Rate: 18 in 1.65 million rays per pose (about 1 in 92000). Not a FAIL alone under ADDED (8).
- Note for the owner rule "the 0.1 plate never reached alone by a hit": on these lines the first-flight
  hit is the 0.1 plate itself, at the step start.

### Fix orders, round 3

1. stug3f_8 sills: pull the outer faces in to |y| = 19.03 or less (for example Box width 5.03 at
   y = +-16.515, or keep 5.3 and centre at +-16.38). Re-run the sill placement check: 0 points outside
   HEAD, 0 rays that miss at HEAD. Source the 30, or use the real figure of the plate at that joint.
2. sig33b sills:
   - Keep them inside the sponson: |y| <= 26.47 and the box bottom at z >= 27.22 (the HEAD sponson floor),
     for example height 1.38 centred at z 27.91.
   - Give them the sponson floor figure (sourced) rather than the side 50.
   - Re-run placement (0 outside HEAD, 0 catch rays) and part S.
3. sig33b gun axis:
   - Trim plate_ring2 / plate_ring3 so the two do not both lie on the gun-axis line at tr +-3.
   - Trim plate_ring3 / plate_ring4 top so the ring and body2 front do not share the entry point at
     el 20.
   - Then re-run X at all 9 poses (Gun_rot / Gun_rot1 turned), not one pose: target higher 0.
4. sig33b odd 18: no order under ADDED (8). If the owner wants the 0.1 plate never hit first even at the
   step start, close the edge grazes in sig33b__port_plate*.vol (plate_mantlet4 first) and re-count.
5. In game (not done here): stug3f_8 and sig33b, a plunging side shot over the sill line and a shot from
   the side below at the casemate foot; sig33b a gun-axis shot at el 20.

## Round 4 check, 2026-12-11 (builder report: changes-mant-H.md section 12, not taken on trust)

Own scripts only (dumpH.js, sillgeo.js, checkF8.js + eng8.js, same trace rules as round 3; builder scripts
build-H\scr\sill8b.js and build-H\rev3 not used). Nothing was run in the game. Read only on the mod; nothing
committed.

| unit     | result | counts                                                                         |
|----------|--------|--------------------------------------------------------------------------------|
| stug3f_8 | PASS   | 9 poses: plate first 0, odd 0, thin-only 0, pit open / thin 0, weaker 0, X up 0 |
| sig33b   | PASS   | equal to git HEAD; 9 port vols in backups\mantlet\H\removed, 0 in the mod       |

### stug3f_8

- Sills: mdl Box 47.28 5.03 1.32 on bone body at y +-16.515, z 6.587. World box x -15.90..31.38,
  |y| 14.00..19.03, z 26.28..27.60. def thickness 10 for both.
- Placement:
  - 4096 of 4096 grid points per sill are inside HEAD volumes; 0 are outside. On the 12^3 grid all 1728
    are inside body2.
  - 0 rays hit a sill first, so 0 rays hit a sill on a line where HEAD meets nothing (round 3:
    1599 / 1395).
- Full sphere, 1.65 million plate rays per pose, el -8 / 0 / 20 x tr -10 / 0 / 10:
  - Every pose: plate first 0, odd 0, thin-only 0, weaker 0, pit faces first 0.
  - Pit: 224 / 211 / 209 points at el 20, open 0, thin-only 0, weaker 0.
  - Gun axis higher 0 at all 9 poses; lower than HEAD on 25 of 25 at el 0 / tr 0.
- Paths (part S): 6885-19723 rays per target gain, mean +11.9 to +13.6, max 50.1. 0 gains from below,
  0 losses.
- Def and files:
  - plate_mantlet: thickness 0.1, {able {blast 0}} (dump noBlast plate_mantlet).
  - The sill comment is present: dated 2026-12-11, owner quote, "Was: 30", [I] (no source for the figure),
    0 apostrophes in added lines. The older sill comment above it still says "30 on every face"; it is
    kept as history and superseded by the line below it.
  - CR count = line count: stug3f_8.def 184 / 184, stug3f8.mdl 781 / 781. High (cp1251) bytes 0 in HEAD
    and 0 now, so no change.
  - No backup / .bak / undo / .orig file in the unit folder.
  - Listed in build-H\sheets-owed.txt (line 23), as expected for a changed unit.

### sig33b

- git status in E:\RobZ Realism: nothing for the sig33b folder; git diff is empty. def, mdl and vols are equal
  to HEAD. 0 port vols in the folder, 0 tracked.
- backups\mantlet\H\removed holds all 9: sig33b__port_body2 / plate / plate2-4 / ring / ring2-4 .vol.
- Not in build-H\sheets-owed.txt.
- No backup / .bak / undo / .orig file in the unit folder.
- The round 3 orders for sig33b (sills, ring seams, odd 18) fall away with the restore.

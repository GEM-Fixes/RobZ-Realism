# Mantlet build group G: independent alignment review (2026-12-11)

Owner rule: no 0.1 backing plate may be exposed to hits or blasts by itself. Reviewed read-only; no mod file changed.
Nothing was run in the game. Sheets not drawn (owner 2026-12-11). Scope: the 11 built units named by the coordinator
(mk2a, mk3, mk3_43, pz3n, pz3n_42, pz3n_ss, hetzer_ger2, isu122, isu122_44, isu122_guard, isu122_guard_44). The
units the builder is retrying (pz3f, pz3_l, pz3j, pz3_m family, pz4f, pz4d, isu152, pz3) were not looked at.

Method (scratch `E:\arsenal-tmp\wave28\MANTL\review-G\`, own copy of the first-lot checker, own dump of the scenes):
- review.js (first-lot checker; the cut volume and the pitch bone made settable; a yaw bone added for casemates):
  160 targets on every plate_mantlet face, 10313 directions (full sphere, a superset of the FASTER front cone),
  holes traced like the engine. first=plate = rays whose first hit is the 0.1 plate. pit open = rays from points
  removed from the old volume that leave without meeting anything.
- Poses: gun 0 / min / max, limits taken from the def where it has them, else the mdl. Casemates also at traverse
  min / max (hetzer_ger2 yaw -11 / 0 / 5 x pitch -12 / 0 / 6; isu122 yaw -3 / 0 / 3 x pitch -3 / 0 / 20).
- newface.js: the faces of the cut volume that are new (pit walls, floor): side, figure, rays that meet them first.
- thin.js: every ray that reaches the plate, grouped by what it passes before it (strongest figure under 20 mm).
- tjunc.js: open edges and zero-area triangles of every new or cut .vol.
- hyg.js: line diff against `E:\RobZ Realism\backups\mantlet\G\` with CRLF, byte and apostrophe checks.

## Result per unit and check

unit            | 1 rays            | 2 def text | 3 values | 4 hygiene | 5 restore | overall
----------------|-------------------|------------|----------|-----------|-----------|--------
mk2a            | PASS              | PASS       | PASS     | PASS      | n/a       | PASS
mk3             | PASS              | PASS       | PASS     | PASS      | n/a       | PASS
mk3_43          | PASS              | PASS       | PASS     | PASS      | n/a       | PASS
pz3n            | PASS              | PASS       | PASS     | PASS      | n/a       | PASS
pz3n_42         | PASS              | PASS       | PASS     | PASS      | n/a       | PASS
pz3n_ss         | PASS (pz3n scene) | PASS       | PASS     | PASS      | n/a       | PASS
hetzer_ger2     | PASS              | PASS       | PASS     | PASS (1)  | n/a       | PASS
isu122          | PASS              | PASS       | PASS     | PASS      | n/a       | PASS
isu122_44       | PASS (isu122)     | PASS       | PASS     | PASS      | n/a       | PASS
isu122_guard    | PASS (isu122)     | PASS       | PASS     | PASS      | n/a       | PASS
isu122_guard_44 | PASS (isu122)     | PASS       | PASS     | PASS      | n/a       | PASS

(1) comment and changes file name the wrong elevation / traverse limits; see the notes. Not a failure.
Check 5: none of the 11 units was restored; the restored units belong to the retry and are out of scope.

## Check 1: ray counts (first=plate / pit open rays / new cut face hit first)

unit             | bone of plate / mantlet       | pose (deg)       | plate rays | first=plate | pit open   | new face
-----------------|-------------------------------|------------------|------------|-------------|------------|---------
mk2a             | turret / turret (fixed)       | 0, -15, 20       | 1650080 ea | 0, 0, 0     | 0/1560000  | 0, 0, 0
mk3, mk3_43      | turret / turret               | 0, -8, 20        | 1608828 ea | 0, 0, 0     | 0 (0 pts)  | 0, 0, 0
pz3n, pz3n_42    | turret / gun_rot              | 0, -8, 22        | 1629454 ea | 0, 0, 0     | 0/1773200  | 0, 0, 0
pz3n_ss          | same scene as pz3n            | 0                | 1629454    | 0           | 0/1773200  | -
hetzer_ger2 y 0  | body / gun_rot1 < gun_rot2    | 0, -12, 6        | 1650080 ea | 0, 0, 0     | 0 (0 pts)  | 0, 0, 0
hetzer_ger2 y-11 | body / gun_rot1 < gun_rot2    | 0, -12, 6        | 1650080 ea | 0, 0, 0     | 0 (0 pts)  | 0, 0, 0
hetzer_ger2 y 5  | body / gun_rot1 < gun_rot2    | 0, -12, 6        | 1650080 ea | 0, 0, 0     | 0 (0 pts)  | 0, 0, 0
isu122 y 0       | body / gun_rot < gun_rot1     | 0, -3, 20        | 1650080 ea | 0, 0, 0     | 0 (0/16)   | 0, 0, 0
isu122 y -3      | body / gun_rot < gun_rot1     | 0, -3, 20        | 1650080 ea | 0, 0, 0     | 0 (0 pts)  | 0, 0, 0
isu122 y 3       | body / gun_rot < gun_rot1     | 0, -3, 20        | 1650080 ea | 0, 0, 0     | 0 (0/124)  | 0, 0, 0

- The isu122 variants use the same isu122.mdl and the same figures (dumped and compared): the isu122 runs stand
  for all four. mk3_43 was run in full (same counts as mk3). pz3n_ss shares pz3n_body.inc and pz3n.mdl.
- Margins of the plate inside the mantlet along the gun axis: mk3 40 mm smallest, pz3n 77.5, hetzer 155, isu122
  165, mk2a 25 at 0 and 20. mk2a at -15: the plate shows 7875 of 70500 cells outside the mantlet silhouette along
  the tilted gun axis; the mantlet is fixed to the turret there, the rays along that axis meet turret front 68
  first, first=plate is 0 and blast is off (accepted case, BUILD.md ADDED (2) 7).
- What a ray meets before the plate (thin.js, strongest figure under 20 mm): hetzer_ger2 0, isu122 0. mk2a 200043
  rays and pz3n about 350000 rays per pose come in through the turret roof (mk2a 14.7, pz3n 10 + shieldl7 5) or
  the hull floor chain then the turret floor 10; every one passes the real turret roof / floor figure first. Any
  part inside the turret is reached this way; no ray reaches the plate past a 0.1 face alone.
- pz3n seal_mantlet: reads 50 on every face (def {thickness 50}, no side override, name in no area). Seal front hit
  first: 0 at 0, 12719 at -8, 19788 at 22 (it is 50 there: fine). No 0.1 face on it.
- isu122: 6 rays per pose hit the body5 bottom face (0.1, an old inner figure, not this build) first, then pass a
  20 mm or more volume before the plate: not an exposure.
- New cut faces: mk2a front 68 x12 + bottom 10 x2; mk3 front 65 x16 + bottom 16 x2; pz3n front 50 x10 + bottom 10
  x2; hetzer body3 front 53 x16 + bottom 53 x2; isu122 body5 front 65 x14 + bottom 65 x2. None is met first by a ray
  at any pose (the bottom-slot walls are the accepted case 7).

## Check 2: def text and volumes

- plate_mantlet: {thickness 0.1} {able {blast 0}} on all; component turret (mk2a, mk3, mk3_43, pz3n_body.inc,
  pz3n_42) or body (hetzer_ger2, isu122 x4, casemates, as stated). Tags mantlet_plate; names lower case.
- Names: plate_mantlet (and pz3n seal_mantlet) named in the def, present as {Volume} in the mdl with the .vol file
  on disk (plate_mantlet.vol in mk2a, mk3, hetzer_ger2, isu122; pz3n__plate_mantlet.vol, pz3n__seal_mantlet.vol);
  every new mdl volume has its def line. pz3n.def and pz3n_ss.def get both lines through pz3n_body.inc.
- Meshes: no zero-area triangle in any new or cut .vol. Plate boxes closed (0 open edges). Cut volumes and the seal
  show open edges (mk2a 38, mk3 34, pz3n 24, seal 30, hetzer body3 22, isu122 body5 42): every one is a T-junction
  covered by collinear edges (0 uncovered samples), so the shells are closed. Info only.
- defcheck on the mod: no finding on these units (2 old flashlight findings elsewhere).

## Check 3: values

- BUILDPLAN rows for all 11 say value change = no. The def diffs add only the comment and the new volume lines;
  no existing line changed. Figures read back: mk2a turret 68 / mantlet 68, mk3 turret 65 / mantlet 57.9, pz3n
  turret 50 / turret1 50 / mantlet 30, hetzer body3 53 / mantlet 53, isu122 body5 65 / mantlet 94.7. No cast work due.

## Check 4: hygiene

- 15 changed text files: CRLF on every line before and after, the same count of bytes above 127 (cp1251 kept),
  only added lines, no apostrophe in an added line. Every added def / mdl block has the dated 2026-12-11 comment
  with both owner quotes. vol files: binary, new or cut only (turret.vol / body3.vol / body5.vol), backups match git.
- No backup or undo file inside the mod: git status in the 5 folders shows only the changed files and the 6 new vols.

## Notes and fix orders (none blocks the build)

1. hetzer_ger2.def:95 and changes-mant-G.md: the ray check is described at elev -10 / 3 and yaw -5 / 5 (mdl
   limits); the def sets gun_rot1 {limits -12 6} (hetzer_ger2.def:214) and gun_rot2 {limits -11 5} (:210). This
   review ran the def limits: 0 exposed. Fix: correct the pose list in the comment and the changes file.
2. changes-mant-G.md: "hetzer_e not run" for the reviewer check: now covered here (9 poses, 0 / 0).
3. mk2a.def:112, mk3.def:134, mk3_43.def:137: comments state the check at rest only; this review adds 0 at min and
   max. Optional wording fix.
4. shape-changes.tsv blast column says "(and seal_mantlet)" on units with no seal: wording only.
5. x / xx wreck models keep the uncut shapes (listed by the builder as x follow-up).

## ADDED 2026-12-11 (4): re-run with the fixed dump (supersedes check 1 and the overall column above)

My first dump had the fault: the one-line regex marked no volume holed on any of the 11 units (cache: holed = none),
while the defs carry {able {holed}} on its own line (mk2a.def:69; mk3.def:92,107; pz3n_body.inc:52,63;
pz3n_42.def:53,64; hetzer_ger2.def:48,62; isu122.def:65,76). Re-dumped with the build-A brace-matched block, plus the
def's own relative includes expanded (pz3n.def / pz3n_ss.def get pz3n_body.inc). Holed now: mk2a turret; mk3 turret,
turret1; pz3n turret, turret1; hetzer body2, body3; isu122 body4, body5 (as the defs). Same poses, same checker.
Scratch: `review-G\cache` (new), `cache-old`, `out-old`, `logs` (old), `logs2` (new).

first=plate = rays whose first hit is the 0.1 plate; weak = rays where the strongest volume before
the plate is under 9 mm (pz3n) or under 20 mm (others);
roof / floor entries of the turret itself are not counted as weak.

unit / pose (yaw, elev)   | first=plate old | first=plate new | weak new | what is in front (new)
--------------------------|-----------------|-----------------|----------|-----------------------------------------
mk2a 0 / -15 / 20         | 0 / 0 / 0       | 0 / 0 / 0       | 0        | turret roof 14.7 or floor 10 first: ok
mk3, mk3_43 0 / -8 / 20   | 0 / 0 / 0       | 0 / 0 / 0       | 0        | turret roof 15 / floor 16 first: ok
pz3n, _42, _ss 0 / -8     | 0 / 0           | 0 / 0           | 0 / 0    | ok
pz3n, _42, _ss 22         | 0               | 0               | 280      | 39 rays: only skirt shieldl7 5; 241: two
                          |                 |                 |          | or more 5 mm skirts (from the side front)
hetzer_ger2 y 0, all elev | 0 / 0 / 0       | 0 / 0 / 0       | 0        | ok
hetzer_ger2 y 5, all elev | 0 / 0 / 0       | 0 / 0 / 0       | 0        | ok
hetzer_ger2 y -11 e 0     | 0               | 0               | 0        | ok
hetzer_ger2 y -11 e -12   | 0               | 236             | 7007     | 236 nothing; rest hull floor 6-8 mm
hetzer_ger2 y -11 e 6     | 0               | 1869            | 27372    | 1869 nothing (straight from above); rest
                          |                 |                 |          | body2 side 16.4 / roof 6.4 / floor 6
isu122 (x4) y 0 e 0 / -3  | 0 / 0           | 0 / 0           | 0        | ok
isu122 (x4) y 0 e 20      | 0               | 0               | 7        | stowage box zipr1 / zipl1 4 mm only
isu122 y -3 all elev      | 0 / 0 / 0       | 0 / 0 / 0       | 0        | ok
isu122 y 3 e 20           | 0               | 19              | 79       | 19 nothing; 60 stowage box 4 mm only

Pit open: 0 at every pose (isu122 y 3 e 20: 0 of 322400). New cut faces met first: 0 at every pose.
isu122_44, isu122_guard, isu122_guard_44 were each run at yaw 0: same counts as isu122.

Verdict after the re-run (check 1; checks 2 to 4 unchanged, PASS):

unit                                       | check 1 | overall
-------------------------------------------|---------|--------
mk2a, mk3, mk3_43                          | PASS    | PASS
pz3n, pz3n_42, pz3n_ss                     | FAIL    | FAIL
hetzer_ger2                                | FAIL    | FAIL
isu122, isu122_44, isu122_guard, _guard_44 | FAIL    | FAIL

Fix orders:
1. hetzer_ger2: at traverse -11 (def limit, hetzer_ger2.def:210) the 0.1 plate sits in the hole_bod span and is
   reached with nothing in front (236 at elev -12, 1869 at elev 6, from straight above). The window was sized for
   the mdl traverse 5. Rebuild the window for the def limits -11..5 / -12..6, or a body-side filler with the real
   figure over the hole span; else restore the unit.
2. isu122 family: at elev 20 (yaw 0 and yaw 3) the plate is reachable inside the hole_man span past only the 4 mm
   stowage boxes or nothing (19 at yaw 3). Clip the window top / side for elev 20 x yaw 3, or restore.
3. pz3n family: at elev 22, 280 rays reach the plate past only the 5 mm skirts (39 past one skirt alone) once the
   holed turret / turret1 drop out in the hole_man span. Owner rule wants a real plate in front: clip the window
   for elev 22 or give the hole span a real-figure filler; else restore.
4. Builder ray counts for these units (shape-changes.tsv, def comments) were made with the same faulty dump and
   must be re-done after the fix.

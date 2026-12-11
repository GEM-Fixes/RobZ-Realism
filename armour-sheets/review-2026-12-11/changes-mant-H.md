# Mantlet build, group H (batch 17: Pz IV, Panther, StuG, StuH, SU, sIG 33B), 2026-12-11

Treatment PORT, built by the rework rules (BUILD.md "ADDED 2026-12-11" and "(2)", FASTER.md).
Nothing was run in the game. Nothing committed. Sheets not drawn (owner 2026-12-11): defs owed a sheet are in
E:\arsenal-tmp\wave28\MANTL\build-H\sheets-owed.txt (an armorview after-run started before the speed order was
left to end; no avdiff and no PNG look were done).

## 1. Method (every built unit)
- The cut volume (turret / turret1 / body2 / body) gets a pit under the mantlet: new file
  `<mdl>__port_<vol>.vol`, same frame as the old one. Pit walls read the front figure. The pit floor reads the
  bottom slot; no ray reaches it without the mantlet, plate_mantlet or plate_ring first (floor exposed = 0).
- plate_mantlet: a box on the ELEVATING bone (gun_rot), front face inside the mantlet, back face behind the pit
  floor at every gun pose. 0.1 on every side, `{able {blast 0}}`, tag mantlet_plate.
- plate_ring: a ring 1 unit wide round plate_mantlet, same bone and depth, closed mesh (64 tris), no zero-area
  faces. It fills the pit mouth at every elevation and reads the real front figure of the cut volume on every
  face (no 0.1 face).
- Panther: turret2 gets a tunnel through it in the same window; the pit is in turret1.
- Holes that dropped the old front (hole_man, hole_bod boxes) are shortened at the back to just ahead of the
  pit floor. They still cover the gun opening ahead of the pit.
- Component and tags: turret for tanks; body for casemates (StuG, StuH, SU-85), where body2 / body are body.

## 2. Built units
| job (mdl)                    | defs                                     | cut vol | share | ring | hole trimmed |
|------------------------------|------------------------------------------|---------|-------|------|--------------|
| pz4f/pz4e.mdl                | pz4e                                     | turret  | 40 %  | 30   | -            |
| pz4g/pz4g.mdl                | pz4g, pz4g_42, pz4g_ger2                 | turret  | 40 %  | 50   | hole_man     |
| pz4h/pz4h.mdl                | pz4h, pz4h_ger2, pz4h_vet                | turret  | 40 %  | 50   | hole_man     |
| pz4h/pz4j.mdl                | pz4j, pz4j_vet                           | turret  | 40 %  | 50   | -            |
| pz5d/pz5d.mdl                | pz5d                                     | turret1 | 41.8% | 100  | -            |
| pz5g_veteran/pz5g.mdl        | pz5g_veteran, pz5g_ace, panther5g_hung.  | turret1 | 41.8% | 100  | hole_man     |
| stug3g/stug3g.mdl            | stug3g, stug3g_vet                       | body2   | 8.1 % | 80   | hole_bod     |
| stug3g_ace/stug3g.mdl        | stug3g_ace                               | body2   | 8.1 % | 80   | hole_bod     |
| stuh42/stuh42.mdl            | stuh42, stuh42_vet                       | body2   | 4.2 % | 80   | hole_bod     |
| su85/su85.mdl                | su85, su85_guard                         | body    | 24 %  | 45   | hole_man     |
StuG / StuH openings are below the plan mm box (331x277, 326x276): they were sized down so that the 10 % inset
holds at every elevation and traverse. SU-85: pit floor set at x 40.2 (behind the mantlet rear); the default
depth left the body floor ahead of the plate (first try failed the straight-shot check).
Per-volume detail: E:\arsenal-tmp\wave28\MANTL\build-H\shape-changes.tsv.

## 3. Value changes
| def               | value                | was    | now   | basis                                          |
|-------------------|----------------------|--------|-------|------------------------------------------------|
| pz4e              | armor_mantlet macro  | t(50)  | 35.0  | rolled: nominal 35 mm 1:1 (macro covers no vol)|
| su85, su85_guard  | armor_mantlet        | 45.2   | 53.0  | cast: nominal 60 mm x 0.8826 (plan column)     |
| stug4g, _vet      | engine 30 -> 80      | -      | -     | NOT applied (see 4)                            |
The cast check used the plan column. The GoH material was not opened again for su85.

## 4. Not built
| def(s)                     | why                                                                         |
|----------------------------|-----------------------------------------------------------------------------|
| pz5a, pz5g, pz5g_ger2      | turret1 / turret2 .vol are base game files only: no copy (lesson 3)         |
| stug4g, stug4g_vet         | plan premise stale: the engine box sits at the rear after the 12-11 model   |
|                            | fix; the mantlet box is inside the casemate behind body2/body7/body3        |
| stug3f, stug3f_8           | mantlet lies inside body2 (body2 is hit before the mantlet on the lower     |
|                            | half, 15 of 41 cells), so a port would open the casemate front: needs a     |
|                            | model fix first                                                             |
| su100, su100_guard, su122  | hole_man is a polyhedron (hole_man.vol) over the front; the shortening      |
|                            | used here works on boxes only. Not cleanly possible in this pass (lesson 2) |
| sig33b                     | body2 and the mantlet box sit under scaled / sheared Matrix34; the cut      |
|                            | tools need rigid frames. Needs the scale baked into the vol first           |

## 5. Checks
- rays2 (own checker, full sphere 2 deg steps, 16022 directions per target, gun at 0 / min / max plus 3
  between; casemates also at traverse min / max): 0 plate-first, 0 exposed, 0 pit floor exposed at every pose,
  for all 10 jobs. Gaps into the interior after the build: 0. Straight shots on the gun axis: mantlet then
  plate_mantlet 9 of 9 (Pz IV H / J: the skirt shieldl6 counts as an allowed cover in front).
- Reviewer checker (MANTB review.js copy, adapted for the cut volume names, plate_ring and 3 extra
  elevations), run on the mod after apply: 0 first=plate, 0 before mantlet / plate, pit open 0 at every
  elevation for every Pz IV and Panther def that finished (see shape-changes.tsv). StuG / StuH / SU-85 were
  checked by rays2 only (the reviewer runs were still going).
- plate_ring is hit first by some rays (for example 32k of 1.6M on pz4g at 0 deg). It reads the real front
  figure, so these hits are allowed.
- The full sphere includes rear directions, which FASTER.md does not need checked.
- Text check: plate_mantlet and plate_ring are in both the mdl and every def; blast off is set in every def.
  gun_breech is a def-only extra volume (expected).
- defcheck (as64): 2 findings, both LAMP_GLASS_BONE_MISSING in flashlight.def (not group H); none in group H files.

## 6. x follow-ups (wreck folders keep the uncut volumes; not edited)
One per unit: pz4e, pz4g family, pz4h family, pz4j family, pz5d, pz5g_veteran family, stug3g, stug3g_ace, stuh42,
su85. The _x / _xx folders need the same cut if they carry the turret / casemate volume.

## 7. Files and backups
- New vols: `<mdlbase>__port_<vol>.vol`, `__port_plate.vol`, `__port_ring.vol` beside each mdl. 32 files.
  The old vols are kept and unchanged.
- Edited files (backups in E:\RobZ Realism\backups\mantlet\H\<path>): 10 mdls and 20 defs.
- Logs: E:\arsenal-tmp\wave28\MANTL\build-H\apply*.json. The su85 value change is in its own dated comment.
- No shared file outside the group was changed.

## 8. Questions
1. stug4g: should the engine 30 -> 80 change follow the turned engine box? The port needs a model fix first.
2. stug3f / stug3f_8: fix the model so the mantlet sits in front of body2?
3. su100 / su122: may hole_man.vol (polyhedron) be cut too, or replaced by a box?
4. sig33b: may the Matrix34 scale be baked into body2.vol and the mantlet box?
5. StuG / StuH ports are small (4 to 8 % of the face) because of the inset rule at full traverse: accept?

## 9. Later orders, 2026-12-11 (owner "You can use multiple polygons", review F1-F3 / N1 / W1, 9 poses, dump, full sphere)

### 9.1 Built with the new owner order (several pieces allowed), kept after the full-sphere check
| def(s)              | cut vol | pit                                        | ring | full sphere, 9 poses (10313 dirs, 160 targets)          |
|---------------------|---------|--------------------------------------------|------|---------------------------------------------------------|
| stug3f_8            | body2   | x 17.7+, floor reads top 10                | 50   | firstPlate 0, pitOpen 0 at every pose                   |
| su100, su100_guard  | body2   | deep pit x 18.6+, short core and ring      | 75   | firstPlate 0, noCover 0, pitOpen 0, thin 0 at every pose|
- stug3f_8: the pit floor first read bottom (0.1) and 1 to 6 rays met it first; it now reads top (10), same
  geometry (2 side bytes, backup in backups/mantlet/H/floorfix/). From below, 23 to 47 of 1.65 million rays per
  pose pass only the old 0.1 bottom face of body2 (the inner face on the hull, unchanged since 2026-11-30)
  before plate_mantlet; the def comment says so. The 30 mm add-on body6 in front of the mantlet stays real armour.
- Gun-axis path, both units: mantlet > plate_mantlet 0.1 > floor (stug3f_8: top 10 < old body2 front 50;
  su100: right 0.1), so the path is not stronger than before.

### 9.2 Built, failed, restored (two tries each; text files from the backups, new vols in backups/mantlet/H/removed)
| def(s)              | try 1                                   | try 2                                    | blocker                                   |
|---------------------|-----------------------------------------|------------------------------------------|-------------------------------------------|
| stug3f              | shallow pit at x 30.6: no window fits   | pit x 17.7: pit open 14250 of 2.3 M rays at elevation 20 | the deep narrow pit opens below the raised mantlet |
| su122               | deep pit, long core                     | short core and ring: pit open 1317 to 2085 rays at elevation 25 | same, at the top elevation           |
| sig33b              | one box (9212 rays plate first)         | 4 strips, Matrix34 baked: 8 to 18 rays plate first from the side below | yawed thin shield                |
| stug4g, stug4g_vet  | window as planned (all 0 in own check)  | tunnels through body7 / body3 / body6: 128 to 24536 rays reach the tunnel past nothing; some go on to gunrot (7) | the traversing mantlet uncovers the fixed tunnel |
| su85, su85_guard    | review F1-F3 build                      | deep pit behind hole_man, short core: 6 rays plate first at traverse min / elevation max | see 9.3 |
stug4g engine 30 -> 80 stays not applied. pz5a, pz5g, pz5g_ger2 stay not built (base game vols only).

### 9.3 Review fixes
- F1 / F2 / F3 (su85, su85_guard): the port is taken back. su85.mdl, su85.def and su85_guard.def are restored
  from the backup; su85__port_body / plate / ring .vol moved to backups/mantlet/H/removed. The gun axis reads
  53 > 45 again as before the build (no 0.1 face, no pit). The value change 45.2 -> 53.0 is applied again with
  its dated comment.
- N1: the trailing comment of the armor_mantlet line and the six "reads 45.2" notes now say 53.0 (was 45.2).
- W1 (pit floor adds armour on the gun axis): not fixable without new exposure. The Pz IV and Panther turrets have
  no 0.1 side to give the floor, and a hole only moves an entry, it cannot drop the floor. The gun-axis totals are
  all below the totals before the build: pz4e 35 + 0.1 + 10 (was 35 + 30); pz4g / h / j 50 + 0.1 + 10 (was 50 + 50);
  pz5d 94.7 + 0.1 + 17 (was 94.7 + 100 + 100); pz5g family 105.9 + 0.1 + 30 (was 105.9 + 100).
- Dump fault (BUILD.md (4)): my own checks were not affected. rays2 reads the holed flag from the brace-matched def
  blocks, not from the dump. Old and new counts are the same.
- Hole volumes (BUILD.md (6)): no notch was cut in any hole. The hole boxes shortened earlier (pz4g, pz4h, pz5g
  family, stug3g family, stuh42) are still single convex boxes.

### 9.4 Checker used
E:\arsenal-tmp\wave28\MANTL\build-H\rev2: a copy of the group H reviewer dumpH.js (fixed dump, balanced blocks) and
checkH.js with FULL=1 (full sphere, 10313 directions as review.js), several plate pieces, gun bones found by their
limits (gun_rot / gun_rot1 / gun_rot2), and the review.js pit-open count. Logs in rev2/logs, results in rev2/outF.
The earlier StuG / StuH units (stug3g, stug3g_ace, stuh42): own 9-pose check all 0; the reviewer runs them.

## 10. Engine-rule recount and stug3f_8 fix try (2026-12-11, after the batch 17 review)

Rules: "engine" = BUILD.md ADDED (7): mdl {Box} by eBox::Trace (strict crossings, fewer than 2 = miss),
.vol by ePolyhedron::Trace (1e-4 merge, odd crossing count = no entry hit); "triangle" = old reading.
Checkers in E:\arsenal-tmp\wave28\MANTL\build-H\rev2: engH.js (own, full sphere 10313 directions, 160 targets),
checkFc.js (copy of review-H\checkF.js with the engine trace; TRI=1 = triangle), crewck.js (crew / interior box
points, 1500 directions, path total new vs HEAD, engine rules). All 9 poses unless said.

### 10.1 stug3f_8: restored (one try failed)
- Try: two mdl Box sills body2_sill_l / body2_sill_r (bone body, 30 on all faces), world x -15.9..31.4,
  |y| 14.0..19.3, z 26.0..27.6, staged only (build-H\dry8, script scr\fill8.js).
- Thin-only from the side below, reviewer 23-47 per pose (342 in 9): triangle 0 at all poses with the sills;
  engine rule (sills by eBox) 0 from the side below as well.
- Still failing under the engine rule: plate_mantlet hit first 1-5 rays per pose (checkFc 4/1/1/0/1/0/2 ...,
  engH 5/4/1 at el 0), rays from the rear above (z +0.5..+0.7): stug3f8__port_body2.vol gives 3 crossings
  (odd) on these lines, so the engine drops the body2 entry and the plate is first. Same 5 at el 0 tr 0 on the
  reviewed build without the sills (plus thin-only 31). Not a box matter, a closure gap in the cut vol mesh.
- Restored to HEAD (scr\restore8.js, log build-H\restore-stug3f_8.json): mdl and def from backups\mantlet\H,
  the three __port vols moved to backups\mantlet\H\removed. git shows no change for the folder.

### 10.2 su85 / su85_guard: not applied (staged copy only)
- The 6 rays of the old rays2 check (trMin_elMax): rays2 / dl.js turns the bones the other way round from the
  dump checkers [I], so its "elevation max" is the gun 20 down (outside -5..20). Traced at that pose on the
  staged files: 4 of 5 sample rays hit plate_mantlet/rear first, polyhedra with even counts only, so the engine
  rule gives the same (real at that pose, but the pose is out of limits).
- Full sphere at the 9 legal poses, staged: plate first 0, thin-only 0, pit open 0 (engine and triangle);
  gun axis lower than pre-build on 20-25 shots, never higher; crew boxes: 21-42 rays per pose lower by 44.8,
  all through the mantlet (port by design), 0 lower without the mantlet.
- Fails the "no weaker path" test at el 20: pit points reached from the front above past the lower hull front
  45 and then the new pit wall body2/right 0.1 instead of the hole-moved body2/front 45: 26 rays (tr 0), 233
  (tr -5) read 45 less than HEAD (59.2 vs 104.1). So the staged build stays out; su85 stays at HEAD + 53.0.

### 10.3 sig33b: stays restored
- Engine rule makes it worse: plate first 3-5 per pose (triangle 18), thin-only 1574-1672 per pose (past only
  body2/bottom 0.1 from the rear below), checkFc 1 / 1175. The plate-first rays (from the rear above) cross the
  cut body2 vol 3 times (odd) so the engine skips body2. Real rays; listed.

## 11. After BUILD.md ADDED (8) (odd crossing count = entry hit at the step start), 2026-12-11

Reading "(8)": mdl boxes by eBox, .vol by polyhedron crossings, an odd count kept as an entry hit at the ray start
(checkFc.js with ENGODD=keep); plate-first rays that involve an odd count go to their own column "odd".
Section 10.1 / 10.3 verdicts on the odd rule are withdrawn.

### 11.1 stug3f_8: re-applied WITH the sills (for review)
- Files: the reviewed build (mdl, def, plate + ring vols) plus body2_sill_l / body2_sill_r (Box, bone body,
  30), and stug3f8__port_body2.vol with its 8 T-junctions split (scr\tjfix.js: same vertices, 44 -> 52 faces,
  every edge on 2 faces). Copied from build-H\dry8 by scr\applyStaged.js (log applyStaged-stug3f_8.json);
  the mod files equalled HEAD before. The def check comment now states the (8) result.
- 9 poses, (8): plate first 0, odd 0, thin-only 0, pit open 0, pit thin-only 0, pit faces first 0,
  weaker 0 (A, B and C), gun axis higher 0 (lower 25 at el 0 tr 0, equal elsewhere). Triangle reading: also all 0.
- The split mesh did not remove the 1-5 odd-count rays of the old drop rule (they are edge grazes, not open
  edges); under (8) they count as body2 hits.
- Crew boxes (crewck, 1500 dirs, drop rule): lower 0-5 rays per pose by 39.9, all through the mantlet
  (lowerNoMantlet 0); about 5200 rays higher.

### 11.2 sig33b: applied with sills (for review)
- One try: body2_sill_l / body2_sill_r (Box 46.5 x 9.5 x 1.7, bone body1, 50 = casemate side figure)
  under the sponsons, world x -17.6..28.9, |y| 17.3..26.8, z 26.9..28.6. Staged in build-H\dry9 (scr\fill9.js),
  applied by scr\applyStaged.js (log applyStaged-sig33b.json); def check comment corrected (one pose, fixed
  shield).
- Fixed shield, so all 9 poses are one pose: (8) plate first 0, odd 15, thin-only 0 (was 1574-1672), weaker 0,
  pit faces first 0, gun axis higher 0 (lower 20). Triangle reading: plate first 15 (the same odd rays),
  thin-only 0.
- Crew boxes: 179 rays lower by up to 79.8, all through the mantlet (lowerNoMantlet 0), 5031 higher.

### 11.3 su85 / su85_guard: HEAD + 53.0, no further try.

### 11.4 Counts taken with rays2.js / rays.js (dl.js poseOf turns the bones the other way)
All files in build-H\rays. el0 / tr0 poses are right. Every other label has its angle with the opposite sign
(elMax = gun lowered by the max, trMin = the other side, el25 / el75 = minus that angle):
- r2 / r15 / s10 / json (el0 elMin elMax el25 el50 el75): pz4e, pz4g, pz4h, pz4j, pz5d, pz5g_veteran.
- r2 / r15 / s5 (plus trMin trMax trMinElMax trMaxElMin): stug3f, stug3f_8, stug3g, stug3g_ace, stuh42, su100,
  su122, su85 (r2, r15, r15b).
- n9 / n9b / n9-built (trMin/tr0/trMax x elMin/el0/elMax): stug3f, stug3f_8, stug3g, stug3g_ace, stug4g (also s5),
  stuh42, su100 (n9: trMin_elMax 1/1, trMax_elMax 0/1), su100 n9b, su122 (n9, n9b), su85 (n9: elMax rows
  102151-104469 plate-first; n9b: trMin_elMax 6), sig33b n9 (fixed shield, no effect).
- The rev2 checkers (checkH, engH, checkFc) and the reviewer's checkF.js use geo.js, not dl.js.

## 12. Round 3 review (2026-12-11): stug3f_8 sills inside the HEAD outline, sig33b restored

stug3f_8 (in the mod, script build-H/scr/sill8b.js, backups in backups/mantlet/H/sill8b):
- Both sills (body2_sill_l / body2_sill_r, mdl Box under bone body) now sit inside the HEAD body2 outline:
  Box 47.28 x 5.03 x 1.32 at local y +-16.515 z 6.587, world x -15.9..31.38, |y| 14.0..19.03, z 26.28..27.6.
  Was 47.28 x 5.3 x 1.6 at y +-16.65 z 6.447 (|y| to 19.3, z from 26.0, 0.27 outside HEAD).
- Sill figure 10 [I], the lowest real figure; no source for it. Was 30. Dated owner Q1 comment in the def.
- Check: reviewer checkF8.js copy (eng8 rules: mdl Box by eBox, .vol by ePolyhedron, odd crossings in their own column
  per BUILD.md ADDED (8)), 9 poses (el -8 / 0 / 20 x tr -10 / 0 / 10), nt 160:
  plate first 0, odd 0, thin-only 0, pit open 0 / thin 0, weaker 0, gun axis higher 0 (el 0 tr 0: lower 25), at every pose.
- Sill box check: 1728 points per sill, 0 outside HEAD, 0 first-hit rays, 0 rays hitting a sill where HEAD meets nothing.
- Gains from above at el 0 tr 0 with figure 10 (rays that gain / mean / max, losses 0 everywhere):
  engine 6885 / 12.15 / 50.1, crew 19723 / 13.57 / 50.1, inventory 18730 / 11.91 / 50.1,
  trackleft 9091 / 12.39 / 50.1, trackright 9371 / 12.82 / 50.1. The max comes from the port parts, not the sill.
- Mod files equal the staged copy build-H/dry8b byte for byte. defcheck: only the 2 old LAMP_GLASS findings.

sig33b: restored to HEAD (build-H/scr/restoreStaged.js, log build-H/restoreStaged-sig33b.json): def and mdl from the
backups, the 9 port vols moved to backups/mantlet/H/removed. git shows the folder equal to HEAD. Taken off
sheets-owed; tsv rows marked REMOVED.
- Note for any later try: the shield is fixed, but Gun_rot (-3..20) and Gun_rot1 (-3..3) move the gun, so a try
  needs the 9 poses, not one.

No further tries on su85 (stays HEAD + 53.0) or sig33b.

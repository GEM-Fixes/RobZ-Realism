# Mantlet build group E: independent alignment review (2026-12-11)

Reviewer: independent agent, read-only on the mod. Nothing was run in the game. Nothing committed.
Brief: MANTL\REVIEW.md, BUILD.md (both ADDED sections), FASTER.md section 2.
Inputs: build-E\shape-changes.tsv, changes-mant-E.md, backups E:\RobZ Realism\backups\mantlet\E\.
Scratch: E:\arsenal-tmp\wave28\MANTL\review-E\ (out\*.json raw results, logs\*.log).

Result (REVISED, see "Re-run with the fixed dump" at the end): 8 of 10 built defs PASS; achilles and
achilles_elite_gun FAIL check 1 (open top / hole_man over the plate). cometa34 x2 restore PASS.
The first-pass tables below were made with the faulty dump (holed flags missed) and are kept for the record.

## Method

- Checker: first-lot review copy (MANTB\review) with three parameters added, reviewE.js: elevating bone name
  (ELEV), cut volume name (TUR), extra bone turn (TRAV / TRAVDEG). Logic otherwise unchanged. dumpE.js reads
  the pre-cut turret / body2 vol from the group E backups. Own geometry (geo.js), not the builder scripts.
- Rays: every plate_mantlet surface target (about 400 per unit, area weighted), 10313 directions over the full
  sphere (wider than the FASTER targeted front hemisphere; rear included), engine hole rule applied.
  first = the 0.1 plate is the first volume met (must be 0).
  pit = points cut out of the old turret and not inside new turret / plate / mantlet, 2600 directions each,
  open = ray reaches the point meeting nothing (must be 0).
  margin = least distance plate edge to mantlet outline along the gun axis (mm); unc = plate cells outside
  the mantlet silhouette along the gun axis.
- Poses: gun at 0 / min / max of the elevating bone, limits from the def where set, else the mdl:
  chi-he, chi-nu gun_rot 12 / -10 (def); chi-to, chi-to_2 -8 / 20 (def); toldi x3 bone "mantlet" -10 / 10
  (mdl); achilles x2 gun_rot -10 / 15 (mdl; the def -22 / 38 is turret_mgun); brummbar_early gun_rot -5 / 35
  (mdl), each also at ball traverse (bone turret) -15 and +15 (mdl limits): 9 poses.
- Mesh: degenerate (height < 0.01 u), open edges, and a crack test (19 points on every open edge: is each on
  another face of the same volume).

## Check 1: ray check (per pose: first / pit open / margin mm / unc)

def                  poses         rays per pose  first   pit open          margin mm min       unc  result
-------------------  ------------  -------------  ------  ----------------  ------------------  ---  ------
chi-he               0 -10 12      4135513        0 0 0   0 (no pit)        22.5 20 25          0    PASS
chi-nu               0 -10 12      4166452        0 0 0   0 of 1123200 x3   25 25 25            0    PASS
chi-to               0 -8 20       4125200        0 0 0   0 of 1123200 x3   25 25 25            0    PASS
chi-to_2             0 -8 20       4125200        0 0 0   0 of 1123200 x3   25 25 25            0    PASS
toldi1               0 -10 10      4135513        0 0 0   0 (no pit)        25 25 25            0    PASS
toldi1_rocket        0 -10 10      4135513        0 0 0   0 (no pit)        25 25 25            0    PASS
toldi2               0 -10 10      4135513        0 0 0   0 (no pit)        25 25 25            0    PASS
achilles             0 -10 15      4083948        0 0 0   0 of 1430000 x3   95 62.5 87.5        0    PASS
achilles_elite_gun   0 -10 15      4083948        0 0 0   0 of 1430000 x3   95 62.5 87.5        0    PASS
brummbar_early       0 -5 35 (x3)  4125200        0 (x9)  0 (no pit, x9)    162.5 .. 212.5      0    PASS

- Chi units: mantlet and plate both on the turret bone; elevation moves only gun / gun_breech. Margins 20 to
  25 mm hold at every pose (chi-he least 20 mm at -10). Pit "no pit" = the plate plus the mantlet fill the
  whole cut.
- Toldi: mantlet on its own elevating bone "mantlet", plate on the turret bone: least margin 25 mm at -10 / 0
  / 10, 0 cells outside the silhouette.
- Achilles: mantlet on gun_rot, plate on turret: 0 plate-first at -10 and 15. Rays that reach the plate
  without meeting mantlet or turret first: 1 / 11673 / 4935 (0 / -10 / 15); all meet turret1 (57.15 / 25.4),
  the gun (34) or gun_breech (25) first: real figures (see A2).
- Brummbar: ball (sphere, body bone, 250) and plate (body bone) do not move with gun_rot or the ball
  traverse; 0 plate-first at all 9 poses. The checker draws the ball as a 12 x 8 polygon inside the true
  sphere, so these counts err on the safe side.

## Check 2: def text, names, mesh

def                  plate line (thk / blast / component / tags)          names  mesh new vols   result
-------------------  ---------------------------------------------------  -----  --------------  ------
chi-he               0.1, {able {blast 0}}, turret, "turret" mantlet_plate ok     ok              PASS
chi-nu               same                                                  ok     ok              PASS
chi-to               same                                                  ok     ok              PASS
chi-to_2             same                                                  ok     ok              PASS
toldi1               same                                                  ok     ok              PASS
toldi1_rocket        same                                                  ok     ok              PASS
toldi2               same                                                  ok     ok              PASS
achilles             same                                                  ok     3 slivers (A1)  PASS
achilles_elite_gun   same                                                  ok     3 slivers (A1)  PASS
brummbar_early       0.1, {able {blast 0}}, body, "body" mantlet_plate     ok     ok              PASS

- names: plate_mantlet is in def and mdl (lower case); mdl Volume on bone turret (body for brummbar),
  Polyhedron "plate_mantlet.vol" present in the unit folder. Only other def-not-mdl name: gun_breech (and gun
  on toldi1_rocket), already like that before the build, not mantlet work.
- New plate meshes: 12 or 16 triangles, 0 degenerate, 0 open edges. Cut turret / body2 meshes: 0 zero-area
  faces; open edges (22 to 39 per vol) are all T-junctions from the cut: 0 of 456 to 741 edge points lie on
  no other face (no crack). Partition at 0 deg: new turret and plate do not overlap (0 cells), neither sticks
  out of the old turret (0 cells).

## Check 3: values (diff against backups mantlet\E)

Plan BUILDPLAN.tsv: value_change = no on all 16 group E rows, so no value_written to check.
Diff of every backed-up def / mdl: only added lines (plate_mantlet def line + its comment; mdl Volume block +
comment). chi-he: the one removed def line is the old plate_mantlet line (thickness 0.1, same tags, now with
blast off); the old mdl Box 0.6 x 7.72 x 1.55 at 9.38 1.19 0.98 is replaced by the polyhedron.
Mantlet values unchanged: chi-he 50, chi-nu 50, chi-to 75, toldi1 13, toldi2 33, achilles 50.2, brummbar 250.
Turret / body2 thickness lines unchanged. Result: PASS for all 10.

## Check 4: hygiene

- CRLF: every changed def / mdl is all CRLF before and after (0 bare LF); added lines end in CR.
- High bytes (cp1251 comments) kept: counts equal before / after (achilles 397, chi-he 147, chi-nu 111,
  chi-to 216); added lines are plain ASCII.
- Dated comment 2026-12-11 with the owner quote on every added def line and mdl block; brummbar also quotes
  "brumbar at 250". No apostrophes in any added line.
- No backup / undo / .bak / .orig file anywhere in the mod tree. New files in the mod: plate_mantlet.vol in
  chi-he, chi-nu, chi-to, toldi1, toldi2, achilles, brummbar_early (all referenced).
Result: PASS for all 10.

## Check 5: restored units

cometa34, cometa34_elite_gun: PASS. The apply records (apply-1 to 5) never list a cometa34 file: the trial
stayed in build-E. cometa34 folder is git clean (no modified, no untracked file), no plate_mantlet.vol, no
plate_mantlet line in def / mdl; last file times 02:05 / 02:06, before the first E apply (04:06).

## Advisories (no fix order needed for this build)

A1  achilles turret.vol (shared with achilles_elite_gun): 3 sliver triangles from the cut (tri 24 / 29 / 31,
    height 0.008 to 0.009 u, area 0.0001 to 0.085, side front) near x 16.28 y 7.93 z 11.13. Not zero area,
    0 rays pass only slivers before the plate, no crack. Same class as the staghound sliver in review-mant.md:
    clean up when the file is next touched.
A2  achilles x2: turret top side reads 0.1 (open top, op_bay) from before this build. About 508000 rays per
    pose meet the turret top 0.1 first and then the plate from inside; 2053 (at -10) meet only gun_breech
    first. The turret volume (same component) is hit first, the plate is not hit by itself, blast is off on
    it. Open-top behaviour, not mantlet work: no change.
A3  shape-changes.tsv lists chi-nu poses as 0 / -18 / 10; the def limits are 12 / -10 (changes-mant-E.md
    and the checks above use -10 / 12). Paper only: the chi-nu mantlet and plate are both on the turret bone.
A4  All built units stay [T]: in-game hit test (mantlet pierced -> turret damage; blast at the front -> no
    plate damage). Armour sheets not drawn (owner 2026-12-11).

## Fix orders

None from the first pass. See F1 below (re-run).

## Re-run with the fixed dump (2026-12-11, REVIEW.md ADDED (4))

Fault: my dump (dumpE.js, copied from MANTB\review\dump.js) read {able {holed}} only on one-line volume
lines. Compared with the brace-matched parser of build-A\review\dump.js on the same defs:

def                  holed in my first dump   holed (fixed)                  affected
-------------------  -----------------------  -----------------------------  --------
chi-he, chi-nu       -                        turret                         yes
chi-to, chi-to_2     -                        turret                         yes
toldi1 x2, toldi2    -                        -                              no
achilles x2          body2, body4             turret, turret1, body2, body4  yes
brummbar_early       -                        -                              no
noBlast sets were the same in both (plate_mantlet only).

Re-dump: review-E\dumpE2.js (dumpE.js with the fixed block), re-run on all 10 at gun 0 / min / max, Brummbar
also at ball traverse -15 / +15 (9 poses). Same targets and 10313 directions. Raw: review-E\out\*_fix*.json.
first = plate met first; bMT = plate reached without mantlet or turret first; pit = open pit rays.

def                  pose  first old -> new  bMT old -> new    pit open old -> new     result
-------------------  ----  ----------------  ----------------  ----------------------  ------
chi-he               all   0 -> 0            0 -> 0            0 -> 0 (no pit)         PASS
chi-nu               all   0 -> 0            0 -> 0            0 -> 0 of 1123200       PASS
chi-to, chi-to_2     all   0 -> 0            0 -> 0            0 -> 0 of 1123200       PASS
toldi1 x2, toldi2    all   0 -> 0            0 -> 0            0 -> 0 (no pit)         PASS
brummbar_early (x3)  all   0 -> 0            0 -> 0            0 -> 0 (no pit)         PASS
achilles x2          0     0 -> 380458       1 -> 1570138      0 -> 5863 of 1430000    FAIL
achilles x2          -10   0 -> 362006       11673 -> 1615316  0 -> 5778 of 1430000    FAIL
achilles x2          15    0 -> 391680       4935 -> 1548536   0 -> 5928 of 1430000    FAIL
(rays per pose about 4.08 M to 4.17 M; margins and silhouette cells unchanged from the first pass.)

Why achilles fails: hole_man (box x 3.3..31.3, z 37.5..47.3, turret bone) and hole_ot_tur (x -27.1..20.1)
both span the plate (plate_mantlet x 14.58..15.18, y -7.92..8.08, z 37.91..46.51). The turret is holed, so a
ray from above drops its turret entry inside the hole span and meets the 0.1 plate top / rear first (sample:
from straight above onto 14.59 -7.28 40.54). The same rays reach the cut pit meeting nothing (5800 per pose).
Chi units: turret holed but hole_man does not reach the plate: no change.

F1  achilles, achilles_elite_gun (shared achilles.mdl / turret.vol / plate_mantlet.vol): FAIL. By BUILD.md
    ADDED (2) lesson 2: either pull hole_man and hole_ot_tur back off the plate and cut (x below about 14.5)
    only if they still cover the real open roof and top-hemisphere crew hit counts are unchanged (record
    before / after), or restore both defs and the three files from backups\mantlet\E (treatment NONE, list
    the unit). Re-run the checker with the fixed dump after either fix: 0 first and 0 pit at -10 / 0 / 15.
Advisory A2 above (open-top rays) is replaced by F1.

## Re-review 2026-12-11 (3): achilles x2 after F1, cometa34 x2 new build (REVIEW.md ADDED (6))

Fixed dump (dumpE3.js = dumpE2.js + cometa34 backup turret). Before scene for crew / front path comparisons:
the same loader with every key that has a file in backups\mantlet\E served from the backup (achilles__old,
cometa34__old). Full sphere, 10313 directions, about 400 plate targets, gun_rot -10 / 0 / 15 (mdl, both
units). thin = rays that reach the plate past only faces of 1 mm or less (new count in reviewE2.js).
Raw: review-E\out\*_r6.json, logs\*_r6.log; scripts crew.js, axcount.js, axseq.js, meshE.js.

def                  pose  first (before F1 -> now)  thin     pit open          unc  result
-------------------  ----  ------------------------  -------  ----------------  ---  ------
achilles x2          0     380458 -> 0               399738   0 of 1430000      0    FAIL (thin)
achilles x2          -10   362006 -> 0               380882   0 of 1430000      0    FAIL (thin)
achilles x2          15    391680 -> 0               411357   0 of 1430000      0    FAIL (thin)
cometa34 x2          0     - -> 0                    0        0 of 1060800      0    PASS
cometa34 x2          -10   - -> 0                    0        0 of 1060800      0    PASS
cometa34 x2          15    - -> 0                    0        0 of 1060800      0    PASS

Achilles thin rays (gun 0; the other poses alike): 380458 enter the turret through its top face (0.1, the
op_bay open-top figure) inside a hole span; the engine moves that entry to the hole exit and keeps it
(eRayTrace.cpp:458-471: distance = hole exit, normal = -exit normal) [I: the face value stays the top 0.1];
then the 0.1 plate. 19260 meet the turret top 0.1 outside any hole span, then the plate. Source: F1 keeps a
solid turret block over the plate (x 14.5..19, y -8.4..8.4 up to z 47.1) and its top reads the turret top 0.1.
The turret component is met first on every such ray (no plate-first ray), but each one passes only 0.1.

Crew rays, top hemisphere, gun 0, 185 points in inturret x 1235 directions = 228475 rays (my count):
achilles open 23631 -> 23628 (3 rays now meet the turret by a moved entry through the top 0.1, no real plate;
builder 10172 -> 10163 of 182400, same size). cometa34 0 -> 0 of 302575 (245 points), no change.

Hole pieces (achilles): points of the old hole_ot_tur not inside any new piece: 310 of 6460, all in x
14.72..19.0 y -8.17..8.17 z 36.98..46.47 = the intended keep-solid block; none elsewhere: no seam, the open
roof is still covered outside that block. Old hole_man: 6292 of 10648 points not in a new hole, all x >= 15.4
(over the plate and mantlet), intended. cometa34 hole_man: 4840 of 10648 not covered, all x >= 22.75 (over the
plate and filler), intended; crew rays unchanged.

Front paths (rays from within 60 deg of the gun axis onto a 21 x 21 grid over the mantlet, and straight along
the axis over the whole turret front, 2501 rays, armour summed up to the turret interior, gun / breech left
out). Weaker than before without passing the mantlet: 0 (achilles), 0 (cometa34).
Higher on the gun axis than before:
- cometa34: 875 of 2501, 459 of them through mantlet_fill: mantlet 102 > mantlet_fill 102 > turret front 102
  (306, was 204: 47 rays at the 21 x 21 check) and 210 with no mantlet at all: mantlet_fill 102 > turret1 102 >
  turret 102 (e.g. y -15.96 z 36.6: 152 -> 254). mantlet_fill spans y -16.08..15.88, the mantlet y
  -12.44..12.21: the filler stands about 3.7 units (180 mm) beyond the mantlet each side, in front of the uncut
  turret front. The other 416 higher rays: the old hole_man let rays skip the turret behind the mantlet (old:
  mantlet > inturret); now mantlet > plate 0.1 > turret 25.4: real turret armour back, accepted.
- achilles: 552 of 2501, none through a filler; all are the hole_man cut back: mantlet 50.2 > plate 0.1 >
  turret 20 where the turret was skipped before. Behind the 0.1 plate, accepted.
mantlet_fill reads 102 on all 6 sides (def {thickness 102}, component turret, no blast off) [V].

Def text: plate_mantlet 0.1 {able {blast 0}} component turret on all 4 defs; mantlet_fill 102; 4 hole lines
("vol_turret_hole_only" name(hole_ot_tur2..5)) per achilles def; names lower case and in the mdl; all new
vol files present. CRLF kept (achilles def 289 -> 296, mdl 784 -> 815; cometa34 def 276 -> 280, mdl 791 -> 804
CRLF, 0 bare LF), high-byte counts unchanged (397 / 555), no apostrophes, nothing removed but the two hole_man
Box / Position lines per mdl. No backup file in the mod. cometa34 mantlet values unchanged (102).
mantlet.vol / trackleft.vol / trackright.vol (achilles) and mantlet.vol (cometa34) are not in the mod folder
and resolve from the base game e2.pak (364 / 416 / 416 / 364 bytes): not a finding.

Meshes: plate_mantlet (both), mantlet_fill, cometa34 turret, hole_man boxes: 0 zero-area, 0 slivers, filler and
plates closed; cometa34 turret open edges are T-junctions (0 of 418 edge points on no other face).
Achilles hole pieces: hole_ot_tur3 has a face of 2.6e-7 sq u (zero area in practice); slivers (height under
0.01 u): hole_ot_tur 6, hole_ot_tur2 12, hole_ot_tur3 4, hole_ot_tur4 11; hole_ot_tur3 / 4 are not convex
(2 faces each) and not boxes. The old hole_ot_tur had 0 slivers (14 non-convex faces, the original shape).

Hygiene finding: the F1 comments (achilles.def "2026-12-11 mantlet fix F1", achilles.mdl F1 block) and the
cometa34.mdl hole_man comment carry no owner quote.

F2  achilles x2: FAIL. About 400000 rays per pose reach the 0.1 plate past only the turret top 0.1. Either
    give the kept-solid block over the plate a real top (a cap volume, turret component, real front-top
    figure on every face, or carve the block so its top face side reads a real value), or restore achilles
    x2 to treatment NONE from backups\mantlet\E (def x2, mdl, turret.vol, hole_ot_tur.vol; delete
    plate_mantlet.vol and hole_ot_tur2..5.vol). Coordinator call: the turret is hit first on every such ray.
F3  cometa34 x2: FAIL on the gun-axis rule only (rays, holes, crew all pass). Trim mantlet_fill to the gap it
    fills: inside the mantlet outline seen along the gun axis and not in front of uncut turret / turret1
    front faces (or cut those faces behind the filler), so that no axis path exceeds its before-build total.
F4  achilles hole pieces: rebuild hole_ot_tur2 / 3 / 4 (and the trimmed hole_ot_tur) without slivers and the
    zero-area face; convex pieces as ADDED (6) asks. Re-run the full sphere after F2-F4.
F5  add the owner quote to the F1 / hole_man comments.
Nothing was run in the game.

## Re-review 2026-12-11 (4): orders F2-F5 (REVIEW.md ADDED 4-6)

Result: cometa34 x2 FAIL (F6, crew rays through the two-shell turret.vol); achilles x2 FAIL (F7, one crew ray,
F8, one comment). Everything else asked for passes. Fixed dump (dumpE3.js, brace-matched holed), full sphere, own
run, gun -10 / 0 / 15. Read only: no mod file changed. Nothing was run in the game.

Full sphere (plate rays per pose; first = plate hit first; thin = plate reached past only faces <= 1 mm):

unit                 rays/pose  pit rays/pose  pose 0 / -10 / 15: first   thin                      open pit  outside
cometa34             4125200    2191800        0 / 0 / 0                  0 / 0 / 0                 0 / 0 / 0  0
cometa34_elite_gun   4125200    2191800        0 / 0 / 0                  0 / 0 / 0                 0 / 0 / 0  0
achilles             4083948    1430000        0 / 0 / 0                  399749 / 380893 / 411368  0 / 0 / 0  0
achilles_elite_gun   4083948    1430000        0 / 0 / 0                  399749 / 380893 / 411368  0 / 0 / 0  0
(outside = plate cells outside the mantlet silhouette, every pose)

achilles thin: 380490 / 362033 / 391711 "turret/? null" (turret entry moved to a hole exit, no face figure in the
checker) + about 19000 "turret/top 0.1" per pose; the same as round (3) within 11 to 34 rays. F2 stands as the
coordinator accepted it (turret hit first, path older than the build); said in both def comments.

### cometa34 x2

- Dangling: no mantlet_fill anywhere in the cometa34 folder, the x folders or the defs (def / vol / mdl block
  gone) [V]. Def x2 278 lines, mdl 804, CRLF (0 bare LF), high bytes 555 / 0, no apostrophes. Owner quote on
  the filler, plate and hole_man comments (F5 done) [V].
- turret.vol now holds 2 shells: outer 84 tris, inner 32 tris (bb x 23.69..26.79 y -12.68..12.48
  z 36.27..45.39 world), all inner faces side front (102) [V].
- The shells overlap: 36 of 96 inner vertices lie inside the outer shell; on a 3000-point test the two ways of
  reading the solid (ray parity vs either shell) disagree on 202 points. Not two separate closed shells but one
  malformed solid [V].
- Engine reading (gem/math/eTraceVolume.cpp:1229-1319, BuildTree 1421-1427): one hit per volume, enter = first
  crossing, exit = last; an odd crossing count = ray start inside (TRACE_INSIDE, no entry hit). So a figure is
  counted once, never twice [V code]. But the polyhedron is a BSP built by inserting faces in file order; with
  overlapping shells the cells inside the overlap get a side from whichever plane split them last, so where the
  ray crosses inner faces that lie inside the outer shell the count can come out odd or the crossing order wrong
  [I: no BSP port in the checker; the triangle model below is the closest the review can do].
- Crew rays (top hemisphere, 245 points in inturret, 302575 rays, against the pre-build backup): open 0 -> 81.
  Lost: turret/left 63.5 33, turret/top 25.4 25, turret/right 25.4 15, turret/front 102 7, 1 other. Each lost
  ray crosses turret.vol 5 times (e.g. at [-1.90,-11.87,40.42] from [-0.773,-0.626,0.104]: -6.46, 32.10, 33.17,
  33.26, 37.13): odd count, so the turret is read as "ray started inside" and gives no hit; the old turret.vol
  gave 2 crossings and the side 63.5 hit. FAIL against "crew rays: none lose armour". The builder's 0 -> 0
  checker does not apply the odd-count rule.
- Gun axis (2501 rays, armour summed to the turret interior, gun / breech out): 0 through a filler volume;
  416 read 102.1 where 102 before (+0.1 plate, allowed); 70 lower, all 70 pass the mantlet (lower without the
  mantlet: 0), so they are the gun window rim behind the mantlet, allowed, no real plate lost at the rim [V].
  Front paths weaker without the mantlet: 0.
- hole_man refit: the old hole points not in the new hole (4356, box x 23.66..30.93) lie over the plate and the
  filler ring, intended.

### achilles x2

- Hole pieces (meshes): hole_ot_tur 42 tris, _tur2 8, _tur3 22, _tur4 22, _tur5 12: all closed (0 open edges),
  0 zero-area, 0 slivers (least height 0.060), convex: 0 faces off-plane except hole_ot_tur4 2 faces with a vertex
  0.0015 / 0.0018 u past the face plane (float rounding; convex for the engine) [V]. Plate closed, minH 0.60.
- Coverage: old hole_ot_tur points not in a new hole 313 of 6460: 310 in the keep-solid region round the plate
  (x 15..19 world, intended) and 3 in turret wall solid (gain armour only); hole_tur / hole_ot_ring 0.
- Crew rays (top hemisphere, 185 points, 228475 rays, against the pre-build backup): open 23631 -> 23631;
  changes: 3 open -> turret, 2 turret/top 0.1 -> open (open roof figure), 1 turret/front 57.15 -> open.
  The lost front ray, at [10.33,-4.34,43.82] from [0.486,-0.562,0.670]: hole_ot_tur2 is entered at 8.423 and the
  turret front at 8.420 (from the point), so the piece starts 0.003 outside the turret front face and the hit
  is dropped (exit 7.561 lies inside hole_ot_tur, so the moved entry is dropped too). Old hole_ot_tur started
  0.007 inside the face. Place about [14.4,-9.07,49.5] world: the hole_ot_tur2 corner at y -9.9 / x 14 meets the
  front top edge. The builder's 10172 -> 10163 is their own sample and their HEAD; not re-run against HEAD here.
- Gun axis: 81 of 441 axis rays higher (52.2 -> 72.3: the old hole_man let them skip the turret; now
  mantlet 50.2 > plate 0.1 > turret 20, accepted as in round 3); weaker without the mantlet 0.
- Def x2: 4 hole lines hole_ot_tur2..5, F2 accepted note, owner quote on the F1 / F4 block (def 266, mdl 774).
  achilles.mdl line 750 (hole_man "mantlet fix F1" comment) still has no owner quote. Def 300 / 299 lines,
  mdl 819, CRLF (0 bare LF), high bytes 397 / 0, no apostrophes.

### Fix orders (round 4)

F6  cometa34 x2: make the filler not overlap the outer turret shell. Either cut the inner shell back so it only
    touches the outer one (no inner face or vertex inside the outer solid), or merge both into one closed shell
    (one surface, no inner faces). Re-run the crew rays with the odd-count rule (0 lost) and the full sphere.
F7  achilles x2: pull hole_ot_tur2 (and any piece with the same corner) at least 0.05 inside the turret front /
    top faces near [14.4,-9.07,49.5] world, so no piece starts outside the turret face; crew rays then 0 lost.
F8  achilles.mdl line 750: add the owner quote to the hole_man F1 comment.
Nothing was run in the game.

## Re-review 2026-12-11 (5): F6-F8 and the open point (REVIEW.md ADDED (7))

Result: cometa34 x2 PASS, achilles x2 PASS (F2 stays as accepted). Open point (c): PASS, the engine keeps the
turret hit on those rays for a shot in first flight (reasons below). Own run on a fresh dump (dumpE3.js). Rule
for every count: the .vol crossings, the 1e-4 merge and the odd count with no entry hit, as in ADDED (7); there
are no {Box} pieces at the plate. Read only: no mod or engine file changed. Nothing was run in the game.

Full sphere (plate rays per pose; first = plate hit first; thin = plate reached past only faces <= 1 mm):

unit                 rays/pose  pit rays/pose  pose 0 / -10 / 15: first   thin                      open pit  outside
cometa34             4125200    1060800        0 / 0 / 0                  0 / 0 / 0                 0 / 0 / 0  0
cometa34_elite_gun   4125200    1060800        0 / 0 / 0                  0 / 0 / 0                 0 / 0 / 0  0
achilles             4083948    1430000        0 / 0 / 0                  287721 / 270660 / 297678  0 / 0 / 0  0
achilles_elite_gun   4083948    1430000        0 / 0 / 0                  287721 / 270660 / 297678  0 / 0 / 0  0
(outside = plate cells outside the mantlet silhouette, every pose. achilles thin was about 400000 per pose: the
sloped front is real again, see below; the rest is the F2 open-roof path the coordinator accepted.)

### cometa34 x2 (F6)

- turret.vol: 106 tris, one connected shell, closed (0 open edges), 0 zero-area, 0 slivers (least height 0.59).
  Parity along 5 directions agrees on 20000 of 20000 points: no shell part inside another [V].
- Against HEAD turret.vol (60000 points): 250 removed, all in the gun window (x >= 9.51); 502 added, all in the
  filler ring; 27 added just outside the claimed ring edge, at y 12.42..12.49, x 10.89..13.02 (the ring meets the
  cheek face about 0.1 further out than the comment says). This adds no axis armour (see below). Advisory only.
- Crew rays (245 points, 302575 rays, against the pre-build backup): open 0 -> 0, 0 changes.
- Gun axis (2501): 416 higher, all 102.0 -> 102.1 (mantlet > plate_mantlet); 70 lower, all through the mantlet;
  lower without the mantlet 0.
- Comments: owner quote on the filler / cut / hole_man comments. Def x2 278 lines, mdl 806 lines, CRLF, high
  bytes 555 / 0, no apostrophes.

### achilles x2 (F7, F8)

- turret.vol T-junction repair 76 -> 90 tris: the same solid as the builder's 76-tri copy
  (build-E\stageF9\achilles-turret.before-tj.vol): 0 of 60000 points differ. Against HEAD the differences are all
  in the gun window cut (1437, 0 outside the window) [V]. Closed (0 open edges), one shell, parity agreement
  20000 / 20000. 4 slivers (least height 0.008): harmless, they do not touch the 1e-4 merge.
- Hole pieces: all 5 closed, 0 zero-area, 0 slivers (least height 0.080). hole_ot_tur4 has 2 faces with a vertex
  0.004 past the plane: convex within rounding.
- Crew rays (185 points, 228475 rays, against the pre-build backup): open 23631 -> 22721. 0 lose armour;
  910 gain: 860 open -> turret/front 57.15, 49 -> turret/top 0.1, 1 other. The old hole_ot_tur cut through
  the sloped front plate near its top edge; the clipped pieces leave it solid.
- Gun axis (2501): 623 higher, 0 lower without the mantlet. 575 of them pass the mantlet; that is the hole cut
  back, accepted in round (3).
- The 48 higher WITHOUT the mantlet (46 x 0.1 -> 57.3 = turret front 57.15 + turret2 / turret3 0.1; 2 x 0 -> 57.1)
  are the turret's own front plate. That solid is in HEAD turret.vol and is unchanged outside the window [V]. The
  old hole poked through it there, so the real plate stands there. Gain only: pass.
- F8: achilles.mdl line 752 now carries the owner quote [V]. Def 300 / 299 lines, mdl 822 lines, CRLF, high
  bytes 397 / 0, no apostrophes.

### Open point (c): grazing rays, 4 raw crossings merged to 3

My checker found 0 such rays at plate-first in its own sample; this answer comes from the engine code [V code]:
- ePolyhedron::Trace (gem/math/eTraceVolume.cpp:1260-1268, 1294-1305): the crossing within 1e-4 is not stored,
  so 3 are stored. That count is odd, so the trace returns TRACE_INSIDE with enter = 0.
- eVolume::Trace (game/entity/eGameEntityVolume.cpp:130-137) does NOT drop it. It pushes an entry hit at
  distance 0 + 0.001 (VOLUME_INSIDE_ENTER_OFFSET, :38), flags ENTER | INSIDE, material 0 = SIDE_FRONT
  (eVolumeGeneric.h:20), normal = the ray direction.
- eBullet (game/entity/eBullet.cpp:686-692) keeps that hit unless the bullet has ricocheted (m_ricochets != 0).
  After the sort (:696) it is the first hit: distance 0.001 from the bullet's step start, before the plate.
- So a shot in first flight meets the turret first: the turret front figure, facing 1 (eBullet.cpp:843),
  102 on the comet and 57.15 on achilles, never the 0.1 plate. A detonating round goes off at its step start.
- Only a bullet that has already ricocheted skips the INSIDE hit and could reach the plate. That needs an exact
  1e-4 graze on an edge that every vanilla polyhedron has as well, 1-2 rays in about 4 million: no fix order.
  The plate is {able {blast 0}}, so blast traces do not apply to it.
- Correction to round (4): the 81 comet crew rays I counted as lost would, in the engine, also have given a
  turret front hit at the step start (first-flight shots). The two-shell fault was real anyway and is fixed.
- Note for ADDED (7) and the cometa34.mdl comment (line 733): "odd count = no entry hit" holds only for the trace
  result. The game turns it into an entry hit at the ray start with the front figure (dropped only after a
  ricochet). Any checker that drops the turret on an odd count over-counts plate-first.

No fix orders this round. Nothing was run in the game.

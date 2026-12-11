# Mantlet build group A: independent alignment review (2026-12-11)

Reviewed: E:\arsenal-tmp\wave28\MANTL\build-A\shape-changes.tsv, changes-mant-A.md, the mod files against
E:\RobZ Realism\backups\mantlet\A\. Read only on the mod. Nothing was run in the game. Nothing committed.
Scratch, scripts, raw results: E:\arsenal-tmp\wave28\MANTL\review-A\ (out\*.json = holed run, out-noholed\ = first
run, rv-*.log, sil.js, crack.js, pitwall.js, hyg.js).

## Verdict

| unit     | treatment     | 1 rays | 2 def text | 3 values | 4 hygiene | 5 restore | overall              |
|----------|---------------|--------|------------|----------|-----------|-----------|----------------------|
| chi-ha57 | FULL          | PASS   | PASS       | PASS     | PASS (n1) | -         | PASS                 |
| ke-nu    | FULL          | PASS   | PASS       | PASS     | PASS      | -         | PASS                 |
| ha-go    | FULL          | PASS   | PASS       | PASS     | PASS      | -         | PASS                 |
| lvt4     | PORT 35 %     | PASS   | PASS       | PASS     | PASS      | -         | PASS (note n3)       |
| m8       | PORT 30 %     | PASS   | PASS       | PASS     | PASS      | -         | PASS (note n3)       |
| m18      | NONE, value   | -      | PASS       | PASS (n2)| PASS (n1) | -         | PASS                 |
| ba11     | NONE, value   | -      | PASS       | PASS     | PASS      | -         | PASS                 |
| m24, m8grayhound, m5a1, m5a1_eng, ho-ni_3 | restored / not built | - | - | - | - | PASS | PASS            |

No FAIL. Three notes (n1..n3) below for the coordinator; none is a pass condition of the brief.

## Checker fault (REVIEW.md ADDED (4)) and re-run

My copy of MANTB\review\dump.js had the fault: turret read NOT holed on all five units (multi-line
{able {holed}}). Fixed in my copy (brace-matched {volume} blocks, comments stripped); holed / blast-off sets now
equal the fixed build-A\review\dump.js cache on all five (chi-ha57 cover1,turret; ke-nu turret; ha-go turret;
lvt4 body1,trackleft,trackright,turret; m8 body1,body2,turret; blast off = plate_mantlet only). Re-run at gun
0 / min / max. Old -> new counts (plate-first = first volume on the ray is the plate; noMT = plate reached with
neither mantlet nor turret before it; pit = rays into the cut pit meeting nothing):

| unit     | pose  | rays to plate | plate-first | noMT   | pit open (rays)  | via open roof / hole, old -> new |
|----------|-------|---------------|-------------|--------|------------------|----------------------------------|
| chi-ha57 | 0     | 1608828       | 0 -> 0      | 0 -> 0 | 0 -> 0 (1092000) | 0 -> 0                           |
| chi-ha57 | -8    | 1608828       | 0 -> 0      | 0 -> 0 | 0 -> 0           | 0 -> 0                           |
| chi-ha57 | 25    | 1608828       | 0 -> 0      | 0 -> 0 | 0 -> 0           | 0 -> 0                           |
| ke-nu    | 0     | 1691332       | 0 -> 0      | 0 -> 0 | 0 -> 0 (1164800) | 0 -> 0                           |
| ke-nu    | -12   | 1691332       | 0 -> 0      | 0 -> 0 | 0 -> 0           | 0 -> 0                           |
| ke-nu    | 14    | 1691332       | 0 -> 0      | 0 -> 0 | 0 -> 0           | 0 -> 0                           |
| ha-go    | 0     | 1650080       | 0 -> 0      | 0 -> 0 | 0 -> 0 (1820000) | 0 -> 0                           |
| ha-go    | -12   | 1650080       | 0 -> 0      | 0 -> 0 | 0 -> 0           | 0 -> 0                           |
| ha-go    | 14    | 1650080       | 0 -> 0      | 0 -> 0 | 0 -> 0           | 0 -> 0                           |
| lvt4     | 0     | 1650080       | 0 -> 0      | 0 -> 0 | 0 -> 0 (374400)  | 142198 -> 121568 (58703 moved)   |
| lvt4     | -8    | 1650080       | 0 -> 0      | 0 -> 0 | 0 -> 0           | 142198 -> 111295 (48430 moved)   |
| lvt4     | 15    | 1650080       | 0 -> 0      | 0 -> 0 | 0 -> 0           | 142198 -> 138647 (75782 moved)   |
| m8       | 0     | 1691332       | 0 -> 0      | 0 -> 0 | 0 -> 0 (182000)  | 146065 -> 157479 (106106 moved)  |
| m8       | -20   | 1691332       | 0 -> 0      | 0 -> 0 | 0 -> 0           | 124961 -> 128306 (85829 moved)   |
| m8       | 40    | 1691332       | 0 -> 0      | 0 -> 0 | 0 -> 0           | 146066 -> 198828 (147455 moved)  |

Method: review.js (first-lot checker), full sphere 10313 directions (about 2 deg), 156..164 targets on the plate
faces, engine hole rule (eRayTrace.cpp:432-474, only ABLE_HOLED volumes are cut by holes). Full sphere covers the
targeted hemisphere of FASTER.md section 2. hole_man on chi-ha57 / ke-nu / ha-go moves no entry before the plate
("moved" 0): it does not cover the turret front there.

## Check 1 extras

- Cut faces (pitwall.js: new turret triangles inside the old turret): chi-ha57 16, ke-nu 18, ha-go 10, lvt4 12,
  m8 12 (2 per unit read the bottom slot, the rest the front slot). Full-sphere rays hitting a cut face first,
  holes applied, at 0 / min / max: 0 on every unit and pose (chi-ha57 499200 rays per pose, ke-nu 561600, ha-go
  312000, lvt4 374400, m8 374400). Lesson 7 claim confirmed.
- Silhouette claim (ke-nu -12, ha-go +14): the checker gun axis is not the gun axis on ke-nu (gun_rot X reads
  world up, axis 0,0,1 at pose 0: plate cells 1836 = top view), so its 1683 is an artefact. Along the real
  forward axis (sil.js, plate thin axis, mantlet and plate both on the turret bone so the gun pose does not
  matter): ke-nu 153 of 16371 plate cells outside the mantlet seen 12 deg from below, 0 at -9..14; ha-go 128 of
  13056 at 14 deg from below, 256 at 16, 0 elsewhere; chi-ha57, lvt4, m8 0 at every view. Those edge cells are
  met behind the turret front (axis rays "turret/front 12 > plate_mantlet/bottom 0.1"), plate-first 0, blast
  off: the claim "accepted if nothing hits the plate first" holds.
- Mesh: plate_mantlet boxes 12 tris, closed, min height 0.596, no zero-area face. Cut turrets: min height 0.077
  (ke-nu) .. 0.250, no degenerate face; open edges 22 / 24 / 24 / 32 / 26 are T-junctions: every open-edge
  sample lies on another triangle (crack.js 0 unsealed of 220..320), parity disagree 0/3000. meshclose.js flags
  2 / 4 / 4 edges on ha-go / lvt4 / m8 as not collinear-matched; crack.js shows them sealed by face contact.
- Partition: plate inside the old turret, no overlap with the new turret, 0 new turret outside the old.

## Check 2 def text (all five built units)

{volume "plate_mantlet" {tags "turret" "mantlet_plate"} {component "turret"} {thickness 0.1} {able {blast 0}}}
present once; read back thk 0.1 x6, component turret, blast off; mdl {Volume "plate_mantlet" {Polyhedron
"plate_mantlet.vol"} {Bone "turret"} {Position 0 0 0}} present, file exists, names lower case. No gap filler
volume. Mantlet on the turret bone on all five (bone chain turret<body<basis), so a turret-bone plate is right.
Blast: edamageblastwave.cpp:285 skips a volume without ABLE_BLAST: confirmed.

## Check 3 values

| unit     | volume  | backup -> mod          | plan value_written | result                                         |
|----------|---------|------------------------|--------------------|------------------------------------------------|
| chi-ha57 | mantlet | t(35) -> t(25.0)       | 25.0 rolled        | PASS                                           |
| ke-nu    | mantlet | 30 -> 25.0, rear 10    | 25.0 rolled        | PASS                                           |
| m18      | mantlet | 25.4 -> 15.6, rear 15  | 19.1 rolled        | PASS by lesson 5 (n2): cast, A1 19.05 x 0.8171 |
| ba11     | turret  | right 0.1 -> 13        | no value change    | PASS (coordinator fallback, lesson 4)          |
A1 check: F = 0.8063, factor = 0.7866 + 0.0016 x 19.05 = 0.8171, 19.05 x 0.8171 = 15.57 -> 15.6. All other lines
of every changed def / mdl are byte-identical to the backup (multiset line diff, hyg.js).

ba11: turret now [13,6,13,13,13,6], mantlet [13,13,13,13,10,13]: no 0.1 left on turret or mantlet. (body1..6
and inventory1 keep vanilla 0.1 inner-wall slots: hull, not mantlet work.) Engine claim: lines 285-289 skip
non-blast volumes and take the nearest point of each volume; the side read is the face ENTERED on the ray from
the blast centre to that point (lines 150-186), and volumes met earlier on that ray absorb first. So "blast reads
the nearest face" is right for a convex part but incomplete [I]; the move to 13 is safe either way.

## Check 4 hygiene

CRLF kept on every changed text file (e.g. chi-ha57.def 282/283 -> 285/286 CRLF, last line without as before);
cp1251 comment bytes kept (ba11, ke-nu, m18 rear lines); new lines ASCII, no apostrophes; every dated comment has
an owner quote; diff = intended lines only. No .bak / undo / tmp file under -vehicle (find, depth 3). New files:
the five plate_mantlet.vol only.

## Check 5 restored / not built

git status (HEAD 2026-12-11 03:54, before the build at 04:07) with --ignored: m24, m8grayhound, m5a1, m5a1_eng,
ho-ni_3 and all wreck folders (_x, _xx) of the group: no change, no stray file, no plate_mantlet.vol. PASS.

## Notes and fix orders

n1  Stale trailing comments on the changed value lines (cosmetic, optional fix): chi-ha57.def:165
    ("armor_mantlet" t(25.0)) still ends "; ... [M] mantlet 35 ... was 25"; m18.def:91 {thickness 15.6 ends
    "; ... turret4 25.4; was 19 own"; m18.def:89 says "rolled ... = 19.1" and :90 then corrects to cast 15.6
    with "Was: 19.1", while the backup held 25.4. Fix order: none required; if touched, end those trailing
    comments with "superseded 2026-12-11, see line above" and make :90 say "Was: 25.4 (19.1 rolled in round 1)".
n2  m18 15.6 departs from the plan (19.1 rolled) on real construction (AFV Database / Osprey: cast gun shield),
    as lesson 5 allows; GoH m18_hellcat has no cast key. Tag stays [I] for cast. Owner may want to confirm.
n3  lvt4, m8 (open-top turrets): 111295..198828 rays per pose reach the plate after entering the turret through
    its open roof (top slot 0.1, or an entry moved by hole_tur / hole_tur2). The first volume met is the turret
    itself (component turret, 0.1 / hole), so the plate is not first and adds no new exposure: those shells
    already reach the turret at 0.1 through the roof, as before the build. Within the brief, not a failure.
    Same roof path reaches the pre-existing mantlet rear 0.1 (lvt4 10174, m8 5734 rays). Coordinator call
    whether the open-roof path counts as "exposed by itself"; if yes, the fix is on the roof / hole_tur
    model, not on the plate.


# Round 3 review (2026-12-11): multi-piece 0.1 plates on m24, m8grayhound, m5a1, m5a1_eng

Reviewer group A, own run. Rules: MANTL\REVIEW.md incl. ADDED 4-6, fixed dump (brace-matched {able {holed}}),
full sphere (10313 directions, about 2 deg), 40 targets per piece face set. Builder tools (build-A\review\rv3.js,
pieces.js) were read, not used: rv3.js re-sorts "inside" hits with enter = first crossing, which gives the right
answer for these units but was not tied to the engine; this review reads the engine and ports it. Read only:
no mod file changed, engine repo not touched. Nothing was run in the game.

## R3-1 Engine: how a ray that grazes a box edge or corner is traced

Every piece is an mdl {Box} (dump: kind box on all 57 pieces), so the engine traces it with eBox::Trace, not
with the polyhedron code. Source E:\as64_unbuilt\as2\src\gem\math\eTraceVolume.cpp:

| line      | what the engine does                                                                              |
|-----------|---------------------------------------------------------------------------------------------------|
| 676       | eBox ctor: half size = mdl Box size x 0.5 (mdl Box is the full size)                              |
| 718-722   | ray moved into the box frame (start and step)                                                      |
| 723, 738, | per axis only when abs(step) > 1e-4; a ray parallel to a face pair gets no crossing on that pair  |
| 753       |                                                                                                   |
| 725-764   | a face plane crossing counts only when BOTH other local coordinates are STRICTLY inside the half   |
|           | size (m_halfSize.y > fabsf(p.y) etc.); a point exactly on an edge or corner counts on no face      |
| 765-767   | fewer than 2 counted crossings = TRACE_MISS                                                        |
| 768-770   | both crossings behind the start = miss                                                             |
| 771-778   | enter = the smaller of the two crossing distances, exit = the larger; NO merge rule               |
| 785-790   | enter < 0 (start inside the box) = TRACE_INSIDE, enter 0                                           |

The 1e-4 merge (fabsf(t - lastT) > 1e-4, :1274) and the odd-count = TRACE_INSIDE rule (:1306-1318) belong to
ePolyhedron::Trace (:1243-1333) only. eRayTrace.cpp:432-476 (TraceHoles) then works on the enter / exit values the
volume trace returned; it changes only ABLE_HOLED volumes, and no piece is holed.

So, in the engine:
- a ray that clips a box corner or edge with two strict crossings is a HIT, entered at the first real crossing
  (the face it really meets), however short the chord (the samples below have chords from 1e-4 m down to under 1e-5 m);
- a ray that passes exactly through an edge or corner point counts no crossing there; if that leaves fewer than
  2 crossings it is a MISS (a measure-zero set; it can only make a piece hit less, never earlier);
- there is no case where a box is reported at enter 0 unless the ray starts inside it (shots start outside).

review.js (and the raw counts in changes-mant-A.md) traces the boxes as 12-triangle polyhedra with the polyhedron
rules: two crossings closer than 1e-4 merge to one, one crossing = odd = "inside", enter 0, so the piece sorts
ahead of everything on the ray. That is the whole source of the raw piece-first counts: every raw piece-first
ray is a ray that clips a corner or edge of a piece (another piece than the one aimed at, mostly) with a chord of
1e-4 m or less.

Gaps between pieces: pieces are inset (min distance piece -> mantlet surface m24 0.096, m8grayhound 0.204, m5a1
0.153 m) and do not overlap; smallest face-to-face gap 0.003 m (m24, m8grayhound), 0.004 m (m5a1). A ray can pass
through such a gap (and, by the strict test, exactly along a shared edge line). It then meets the mantlet and
next the turret front behind it (not cut in round 3), i.e. the same volumes as before the build: no 0.1 face is
met, nothing is exposed; the only effect is that a pierced mantlet on that thin line is not followed by the
0.1 plate, which is the pre-build state. Does not matter for the owner rule.

## R3-2 Count with the engine behaviour

eng3.js (review-A\eng3.js): per ray both readings side by side; engine reading = pieces through a port of
eBox::Trace (rules above), polyhedra as review.js / ePolyhedron, holes as TraceHoles with ADDED (6) spans.
Containment proof first (pose free, pieces and mantlet are both on gun_rot):
- contain.js: 0 of all piece surface sample points outside the mantlet;
- tribox.js (exact SAT triangle-box, box grown 1e-3): 0 mantlet triangles touch any piece, mantlet mesh closed
  (0 open edges): every piece is wholly inside the mantlet, so any ray to a piece enters the mantlet first
  (mantlet not holed on any of the units).

Counts (eng3.js, full sphere, own run; rays = rays that reach a piece in either reading):

| def         |  gun | pieces |      rays | rawFirst | engFirst | engNoMT | engThinOn | engMissOfRa |
|-------------|------|--------|-----------|----------|----------|---------|-----------|-------------|
| m24         |    0 |     13 |   5280256 |      155 |        0 |       0 |         0 |           0 |
| m24         |  -10 |     13 |   5280256 |      142 |        0 |       0 |         0 |           0 |
| m24         |   15 |     13 |   5280256 |      139 |        0 |       0 |         0 |           0 |
| m8grayhound |    0 |     28 |  11550560 |      820 |        0 |       0 |         0 |           0 |
| m8grayhound |   -8 |     28 |  11550560 |      754 |        0 |       0 |         0 |           0 |
| m8grayhound |   17 |     28 |  11550560 |      894 |        0 |       0 |         0 |           0 |
| m5a1        |    0 |      8 |   3382664 |      101 |        0 |       0 |         0 |           0 |
| m5a1        |  -12 |      8 |   3382664 |      130 |        0 |       0 |         0 |           0 |
| m5a1        |   20 |      8 |   3382664 |      106 |        0 |       0 |         0 |           0 |
| m5a1_eng    |    0 |      8 |   3382664 |      101 |        0 |       0 |         0 |           0 |
| m5a1_eng    |  -12 |      8 |   3382664 |      130 |        0 |       0 |         0 |           0 |
| m5a1_eng    |   20 |      8 |   3382664 |      106 |        0 |       0 |         0 |           0 |

rawFirst = review.js reading; engFirst / engNoMT / engThinOn = engine reading (piece first; no mantlet or turret
before the piece; only faces <= 1 mm before it); engMissOfRa = raw saw a piece, engine misses every piece: 0.
The raw counts equal the builder counts (m24 155/142/139, m8grayhound 820/754/894, m5a1 101/130/106).

## R3-3 Pass rule per def

| check                                   | m24            | m8grayhound    | m5a1           | m5a1_eng       |
|-----------------------------------------|----------------|----------------|----------------|----------------|
| plate-first (engine) 0 / min / max      | 0 / 0 / 0      | 0 / 0 / 0      | 0 / 0 / 0      | 0 / 0 / 0      |
| no mantlet or turret before the plate   | 0 / 0 / 0      | 0 / 0 / 0      | 0 / 0 / 0      | 0 / 0 / 0      |
| thin-only paths (all faces <= 1 mm)     | 0 / 0 / 0      | 0 / 0 / 0      | 0 / 0 / 0      | 0 / 0 / 0      |
| pieces wholly inside mantlet            | yes (13)       | yes (28)       | yes (8)        | yes (8)        |
| gun axis: pieces crossed per axis ray   | exactly 1      | exactly 1      | exactly 1      | exactly 1      |
| gun-axis total vs before                | +0.1 mm        | +0.1 mm        | +0.1 mm        | +0.1 mm        |
| front path weaker                       | none           | none           | none           | none           |
| blast off on every piece ({blast 0})    | 13 / 13        | 28 / 28        | 8 / 8          | 8 / 8          |
| component turret, tags turret           | yes            | yes            | yes            | yes            |
| + mantlet_plate, thickness 0.1          |                |                |                |                |
| hygiene (additions only, CRLF, ASCII)   | yes            | yes            | yes            | yes            |
| result                                  | PASS           | PASS           | PASS           | PASS           |

Gun-axis: 0.1 m grid over the gun-axis silhouette of the pieces (m24 3524, m8grayhound 6412, m5a1 4800 rays):
mantlet always met before the piece, every ray crosses exactly one piece, so the axis total is the old total +0.1.
No value line changed and the turret is not cut in round 3, so no front path is weaker. m5a1 and m5a1_eng: the
piece lines are identical in both defs (:137-145), both resolve to the same m5a1.mdl boxes (:516-555); the
eng3 counts are identical for both. Hygiene (hyg3.js, multiset line diff against the .r3pre backups): only added
lines (m24.def +14, m24.mdl +66, m8grayhound.def +29, m8grayhound.mdl +141, each m5a1 def +9, m5a1.mdl +41),
none removed, CRLF kept, new lines ASCII with owner quote in the dated comment.

## R3-4 t34_0 (staged tries in MANTL\fix-I\staged-try2): same edge reading?

No. Edge clips of a box that sits wholly inside a non-holed mantlet are always entered after the mantlet, and
they do not depend on the gun pose, because pieces and mantlet share gun_rot. The t34_0 failures depend on pose:
try 1 (one box on gun_rot) 0 / 0 / 244 plate-first at gun 0 / -3 / +10, try 2 (9 pieces, rv2 logs) 0 / 0 / 55
for plate_mantlet alone, and they come with large "before M/T" counts (14384 to 36416 per pose at +10): rays that
reach a piece with neither the mantlet nor the turret entered before it. That is a real path, not a merged
corner. The t34_0 mantlet is not holed (t34_0.def:91-97), so such paths mean the pieces reach outside the mantlet
(staged boxes, t34-76e.mdl:580-624, are 5.29 units long in one axis, i.e. they span past the mantlet into the
turret), where the turret entry is dropped by the hole_man span (turret holed, t34_0.def:65, hole_man :90) once
the gun is raised to +10. [I] from the logged counts; containment of the staged boxes was not re-run here. Fix
order for t34_0 (when reopened): size every piece to lie wholly inside mantlet.vol (contain.js / tribox.js
style: 0 points outside, 0 triangle contacts), then re-run at -3 / 0 / +10; the engine box reading will then
clear any remaining edge-clip counts, as on the A units.

## R3-5 Result and fix orders

PASS: m24, m8grayhound, m5a1, m5a1_eng. With the engine box trace: 0 plate-first, 0 no-mantlet/turret, 0
thin-only at gun 0 / min / max on every def; every raw piece-first ray (m24 155 / 142 / 139, m8grayhound
820 / 754 / 894, m5a1 and m5a1_eng 101 / 130 / 106) is a corner or edge clip that the engine enters after the mantlet.
Fix orders: none for the mod. For the checker (optional): review.js should trace mdl {Box} volumes with the
eBox::Trace rules (strict edge test, no merge, enter = first crossing) instead of as 12-triangle polyhedra, so
the raw count stops reporting these clips. Not run in game.

## R3-6 Samples: raw piece-first rays at gun 0 and what the engine returns

50 per def (first 50 sampled; 80 sampled per pose, all 960 classified the same way: SUMMARY). Columns: aim =
piece aimed at (pm = plate_mantlet), from = direction toward the shooter, raw1 = piece review.js puts first
(merged single crossing, read as "inside", enter 0), t in m from the aim point (negative = nearer the shooter),
eng box = eBox::Trace port enter / exit and entered face, mantlet t = mantlet entry on the same ray, eng first =
volume the engine meets first.

m24--10          n  80 boxHit  80 miss   0 mantletFirst  80 maxChord 0.00010 minLead 0.1330 rawT=engT 79 engPieceFirst 0
m24-0            n  80 boxHit  80 miss   0 mantletFirst  80 maxChord 0.00010 minLead 0.1120 rawT=engT 80 engPieceFirst 0
m24-15           n  80 boxHit  80 miss   0 mantletFirst  80 maxChord 0.00010 minLead 0.1129 rawT=engT 80 engPieceFirst 0
m5a1--12         n  80 boxHit  80 miss   0 mantletFirst  80 maxChord 0.00010 minLead 0.2218 rawT=engT 79 engPieceFirst 0
m5a1-0           n  80 boxHit  80 miss   0 mantletFirst  80 maxChord 0.00010 minLead 0.1850 rawT=engT 80 engPieceFirst 0
m5a1-20          n  80 boxHit  80 miss   0 mantletFirst  80 maxChord 0.00010 minLead 0.5007 rawT=engT 80 engPieceFirst 0
m5a1_eng--12     n  80 boxHit  80 miss   0 mantletFirst  80 maxChord 0.00010 minLead 0.2218 rawT=engT 79 engPieceFirst 0
m5a1_eng-0       n  80 boxHit  80 miss   0 mantletFirst  80 maxChord 0.00010 minLead 0.1850 rawT=engT 80 engPieceFirst 0
m5a1_eng-20      n  80 boxHit  80 miss   0 mantletFirst  80 maxChord 0.00010 minLead 0.5007 rawT=engT 80 engPieceFirst 0
m8grayhound--8   n  80 boxHit  80 miss   0 mantletFirst  80 maxChord 0.00010 minLead 0.3322 rawT=engT 80 engPieceFirst 0
m8grayhound-0    n  80 boxHit  80 miss   0 mantletFirst  80 maxChord 0.00010 minLead 0.3593 rawT=engT 80 engPieceFirst 0
m8grayhound-17   n  80 boxHit  80 miss   0 mantletFirst  80 maxChord 0.00010 minLead 0.2148 rawT=engT 80 engPieceFirst 0

In all 960 samples: engine box = 2 strict crossings (a hit), chord <= 1e-4 m, entered at the raw t (957 of 960
to 1e-5 m, the other 3 on the second of the two merged crossings, within 1e-4 m); the mantlet is entered 0.11 m
or more earlier on the same ray; the engine never meets a piece first.

m24 gun 0, first 50 of 155 raw piece-first rays
#   aim   from (unit dir)          raw1  raw t     eng box enter/exit face      mantlet t  eng first     eng first t
1   pm    -0.208,0.721,0.661       pm3   -0.0482   -0.04817/-0.04808 -x         -1.189     turret        -11.717
2   pm    0.254,-0.881,-0.400      pm3   0.0394    0.03936/0.03945 -z           -4.821     body1         -16.737
3   pm    -0.210,0.730,-0.651      pm3   -0.0475   -0.04753/-0.04752 -x         -0.713     trackright    -44.963
4   pm    0.041,0.705,0.708        pm6   -5.4292   -5.42916/-5.42910 +y         -9.224     mantlet       -9.224
5   pm    0.071,0.902,0.426        pm3   -0.0235   -0.02347/-0.02345 +y         -11.053    mantlet       -11.053
6   pm    -0.668,0.673,0.318       pm3   -0.0315   -0.03146/-0.03144 +y         -3.516     turret        -29.094
7   pm    0.891,0.411,0.194        pm3   -0.0515   -0.05151/-0.05148 +y         -4.152     gun           -14.041
8   pm    0.673,-0.669,-0.316      pm3   0.0316    0.03161/0.03169 -z           -2.520     mantlet       -2.520
9   pm    -0.626,-0.705,-0.333     pm3   0.0300    0.03001/0.03001 -z           -3.469     body1         -20.923
10  pm    -0.046,-0.903,-0.427     pm3   0.0234    0.02342/0.02344 -z           -4.715     body1         -16.326
11  pm    -0.581,0.810,-0.078      pm3   -0.1280   -0.12795/-0.12794 -y         -1.247     turret        -27.938
12  pm    -0.556,0.609,0.565       pm3   -0.0247   -0.02468/-0.02462 -x         -0.344     turret        -17.261
13  pm    0.640,-0.701,0.315       pm3   0.0214    0.02141/0.02144 -z           -6.073     mantlet       -6.073
14  pm    -0.674,0.736,0.064       pm3   -0.0204   -0.02038/-0.02038 -x         -0.264     turret        -30.687
15  pm    0.673,-0.739,0.005       pm3   0.0203    0.02029/0.02039 -z           -5.027     mantlet       -5.027
16  pm    -0.653,0.716,-0.246      pm3   -0.0210   -0.02102/-0.02094 -x         -0.262     body1         -33.895
17  pm    0.585,-0.641,-0.496      pm3   0.0234    0.02340/0.02346 -z           -3.918     trackleft     -35.226
18  pm    -0.449,0.491,-0.747      pm3   -0.0306   -0.03061/-0.03056 -x         -0.348     trackright    -49.294
19  pm2   -0.824,0.456,-0.338      pm5   -1.6269   -1.62691/-1.62682 -x         -1.801     trackright    -73.537
20  pm2   0.361,0.858,-0.366       pm4   -3.3530   -3.35302/-3.35295 +z         -11.838    mantlet       -11.838
21  pm2   -0.641,0.383,-0.665      pm4   -1.9340   -1.93403/-1.93394 -x         -2.209     body1         -48.612
22  pm2   -0.303,0.853,-0.425      pm6   -4.0950   -4.09501/-4.09493 -x         -4.386     body1         -30.093
23  pm2   -0.760,0.650,0.015       pm5   -1.7639   -1.76395/-1.76391 -x         -1.916     turret        -32.862
24  pm2   -0.452,0.872,0.190       pm5   -0.0243   -0.02434/-0.02427 -x         -0.432     turret        -21.933
25  pm2   0.460,-0.886,-0.060      pm5   0.0239    0.02388/0.02392 -z           -4.808     mantlet       -4.808
26  pm2   -0.438,0.843,-0.311      pm5   -0.0251   -0.02509/-0.02508 -x         -0.408     turret        -26.150
27  pm2   0.154,0.707,-0.690       pm4   -1.8656   -1.86561/-1.86560 -y         -9.272     trackright    -48.226
28  pm2   -0.025,0.455,-0.890      pm3   -4.7214   -4.72139/-4.72130 +z         -7.591     body1         -35.338
29  pm2   -0.136,0.962,0.237       pm7   -2.2383   -2.23831/-2.23822 -x         -3.089     turret        -11.418
30  pm3   -0.479,0.591,0.649       pm6   -3.9592   -3.95917/-3.95907 -x         -4.185     turret        -12.318
31  pm3   0.233,-0.960,-0.153      pm    -0.0654   -0.06535/-0.06529 -y         -3.265     mantlet       -3.265
32  pm3   -0.294,0.947,0.132       pm10  -9.5938   -9.59375/-9.59366 +z         -11.496    turret        -16.935
33  pm3   0.343,-0.091,0.935       pm4   -3.3070   -3.30700/-3.30694 +x         -5.184     mantlet       -5.184
34  pm3   -0.985,-0.009,0.175      pm    -1.6771   -1.67710/-1.67710 -x         -1.804     zip1          -43.952
35  pm3   0.680,-0.205,-0.704      pm    -0.0732   -0.07321/-0.07313 -y         -1.860     body1         -30.064
36  pm3   -0.443,-0.251,-0.861     pm    -0.0599   -0.05988/-0.05985 -y         -1.547     body1         -30.238
37  pm3   -0.111,-0.278,-0.954     pm    -0.0540   -0.05401/-0.05395 -y         -1.396     body1         -27.276
38  pm4   -0.680,-0.399,0.615      pm2   -3.4738   -3.47382/-3.47375 +y         -5.709     mantlet       -5.709
39  pm4   -0.659,-0.638,0.398      pm5   -2.1650   -2.16504/-2.16502 -z         -5.750     turret        -11.977
40  pm4   0.788,0.573,0.225        pm6   -2.6391   -2.63905/-2.63901 +y         -5.488     mantlet       -5.488
41  pm4   -0.069,0.118,0.991       pm5   -0.2513   -0.25127/-0.25124 +z         -3.785     mantlet       -3.785
42  pm4   0.194,-0.666,0.720       pm6   0.0490    0.04903/0.04910 -z           -3.992     mantlet       -3.992
43  pm4   -0.262,0.903,-0.341      pm6   -0.0362   -0.03625/-0.03618 -x         -0.645     turret        -19.154
44  pm4   -0.621,0.779,-0.089      pm6   -1.9802   -1.98019/-1.98012 -x         -2.269     turret        -29.203
45  pm4   0.376,0.822,0.428        pm6   -0.0234   -0.02339/-0.02330 +y         -2.952     mantlet       -2.952
46  pm4   -0.896,0.239,0.375       pm7   -3.4457   -3.44574/-3.44567 -x         -3.558     turret        -15.200
47  pm4   -0.954,0.265,0.138       pm6   -0.0724   -0.07242/-0.07237 +y         -3.267     turret        -37.015
48  pm4   0.990,0.128,0.067        pm6   -0.1499   -0.14990/-0.14982 +y         -1.587     mantlet       -1.587
49  pm4   0.309,-0.844,-0.439      pm6   0.0227    0.02270/0.02279 -z           -6.300     mantlet       -6.300
50  pm4   -0.263,-0.855,-0.446     pm6   0.0224    0.02239/0.02240 -z           -7.482     turret        -8.640

m5a1 gun 0, first 50 of 101 raw piece-first rays
#   aim   from (unit dir)          raw1  raw t     eng box enter/exit face      mantlet t  eng first     eng first t
1   pm    0.471,0.823,-0.317       pm2   -1.0928   -1.09284/-1.09274 +x         -5.376     mantlet       -5.376
2   pm    -0.373,0.506,0.778       pm2   -0.4935   -0.49351/-0.49344 -x         -3.094     turret1       -8.413
3   pm    -0.124,0.895,0.429       pm4   -1.4868   -1.48677/-1.48671 -x         -6.817     mantlet       -6.817
4   pm    0.609,0.656,0.446        pm2   -0.8464   -0.84641/-0.84632 +x         -3.457     mantlet       -3.457
5   pm    -0.766,0.551,0.331       pm2   -0.2402   -0.24018/-0.24014 -x         -1.485     turret        -21.155
6   pm    0.174,0.928,0.329        pm6   -5.1026   -5.10264/-5.10255 +x         -7.732     mantlet       -7.732
7   pm    -0.032,0.892,0.450       pm3   -2.2885   -2.28850/-2.28841 +z         -4.429     mantlet       -4.429
8   pm    -0.350,0.214,0.912       pm2   -0.0654   -0.06541/-0.06532 -x         -3.223     turret1       -6.399
9   pm    0.640,-0.391,0.661       pm2   0.0358    0.03578/0.03578 -z           -2.383     mantlet       -2.383
10  pm    -0.848,0.520,0.101       pm2   -0.0270   -0.02700/-0.02692 -x         -0.735     turret        -27.247
11  pm    0.843,-0.516,-0.149      pm2   0.0271    0.02711/0.02716 -z           -2.076     mantlet       -2.076
12  pm    -0.782,0.478,-0.400      pm2   -0.0293   -0.02929/-0.02928 -x         -0.716     trackright    -51.243
13  pm    -0.250,0.756,0.605       pm2   -0.0186   -0.01859/-0.01852 -x         -5.876     mantlet       -5.876
14  pm    0.294,-0.887,0.355       pm2   0.0158    0.01577/0.01580 -z           -2.110     mantlet       -2.110
15  pm    -0.313,0.944,0.104       pm2   -0.0148   -0.01483/-0.01483 -x         -3.183     turret        -10.482
16  pm    -0.307,0.929,-0.206      pm2   -0.0152   -0.01515/-0.01506 -x         -2.738     turret        -10.628
17  pm    0.279,-0.845,-0.456      pm2   0.0166    0.01657/0.01664 -z           -2.495     body2         -19.575
18  pm    -0.222,0.672,-0.707      pm2   -0.0209   -0.02089/-0.02084 -x         -2.705     trackright    -36.483
19  pm2   -0.592,0.805,-0.033      pm4   -1.1630   -1.16304/-1.16302 -x         -2.194     turret        -16.969
20  pm2   -0.728,-0.384,-0.568     pm    -0.2898   -0.28982/-0.28973 -x         -1.159     trackleft     -50.736
21  pm2   0.293,-0.937,0.191       pm4   0.0341    0.03409/0.03411 -z           -3.045     mantlet       -3.045
22  pm2   -0.147,0.470,-0.870      pm4   -0.0680   -0.06798/-0.06789 -x         -3.145     trackright    -44.402
23  pm2   -0.585,-0.634,0.506      pm3   -1.4356   -1.43561/-1.43557 -z         -2.105     turret        -9.082
24  pm2   0.122,0.607,0.785        pm5   -2.4589   -2.45888/-2.45886 +x         -6.724     mantlet       -6.724
25  pm2   0.520,0.296,-0.801       pm4   -0.5790   -0.57903/-0.57902 +x         -2.641     body1         -34.297
26  pm2   0.104,0.452,0.886        pm3   -0.9921   -0.99206/-0.99203 +x         -3.019     mantlet       -3.019
27  pm2   0.582,0.194,0.790        pm4   -0.0722   -0.07223/-0.07223 +x         -3.628     gun           -4.199
28  pm2   0.809,0.270,-0.522       pm4   -0.0520   -0.05197/-0.05190 +x         -2.381     mantlet       -2.381
29  pm2   -0.251,0.918,0.306       pm4   -0.0153   -0.01531/-0.01524 -x         -4.249     turret1       -8.841
30  pm2   0.264,-0.963,0.056       pm4   0.0145    0.01454/0.01457 -z           -3.267     mantlet       -3.267
31  pm2   -0.259,0.946,-0.195      pm4   -0.0148   -0.01480/-0.01480 -x         -2.846     turret1       -8.269
32  pm3   0.153,0.660,-0.736       pm4   -1.3629   -1.36290/-1.36287 +x         -8.791     trackright    -36.465
33  pm3   0.654,0.729,-0.201       pm4   -0.3178   -0.31778/-0.31778 +x         -2.973     mantlet       -2.973
34  pm3   0.325,0.910,-0.258       pm2   -0.7746   -0.77465/-0.77461 +z         -5.122     mantlet       -5.122
35  pm3   0.861,-0.418,-0.289      pm2   -0.6921   -0.69207/-0.69201 +x         -2.042     mantlet       -2.042
36  pm3   0.631,0.226,-0.742       pm4   -2.0697   -2.06965/-2.06957 +x         -5.995     body1         -36.213
37  pm3   0.559,-0.628,-0.541      pm2   -1.7806   -1.78059/-1.78056 -z         -3.930     shieldl1      -33.653
38  pm3   0.428,-0.441,-0.789      pm    -1.4346   -1.43462/-1.43462 +x         -3.758     trackleft     -44.313
39  pm3   0.604,-0.283,-0.745      pm    -1.7678   -1.76776/-1.76768 +x         -4.396     body1         -37.151
40  pm3   0.170,-0.761,-0.626      pm2   -1.7191   -1.71906/-1.71902 -z         -4.592     shieldl1      -28.010
41  pm4   0.516,0.444,0.732        pm5   -0.0194   -0.01937/-0.01932 +x         -1.989     mantlet       -1.989
42  pm4   -0.664,-0.572,0.482      pm5   0.0150    0.01501/0.01506 -z           -2.431     turret        -8.835
43  pm4   0.737,0.635,0.231        pm5   -0.0136   -0.01357/-0.01351 +x         -2.414     mantlet       -2.414
44  pm4   -0.748,-0.642,0.172      pm5   0.0134    0.01338/0.01338 -z           -1.962     turret        -19.967
45  pm4   -0.757,-0.653,-0.019     pm5   0.0131    0.01314/0.01321 -z           -1.851     turret        -19.615
46  pm4   0.756,0.650,-0.079       pm5   -0.0132   -0.01323/-0.01321 +x         -2.537     mantlet       -2.537
47  pm4   0.729,0.630,-0.270       pm5   -0.0137   -0.01373/-0.01363 +x         -2.715     mantlet       -2.715
48  pm4   -0.716,-0.616,-0.329     pm5   0.0139    0.01394/0.01397 -z           -1.819     body2         -35.838
49  pm4   0.617,0.532,-0.580       pm5   -0.0162   -0.01620/-0.01614 +x         -3.450     shieldr1      -39.413
50  pm4   0.149,-0.495,-0.856      pm2   -2.6638   -2.66381/-2.66378 +x         -6.623     trackleft     -44.457

m5a1_eng gun 0, first 50 of 101 raw piece-first rays
#   aim   from (unit dir)          raw1  raw t     eng box enter/exit face      mantlet t  eng first     eng first t
1   pm    0.471,0.823,-0.317       pm2   -1.0928   -1.09284/-1.09274 +x         -5.376     mantlet       -5.376
2   pm    -0.373,0.506,0.778       pm2   -0.4935   -0.49351/-0.49344 -x         -3.094     turret1       -8.413
3   pm    -0.124,0.895,0.429       pm4   -1.4868   -1.48677/-1.48671 -x         -6.817     mantlet       -6.817
4   pm    0.609,0.656,0.446        pm2   -0.8464   -0.84641/-0.84632 +x         -3.457     mantlet       -3.457
5   pm    -0.766,0.551,0.331       pm2   -0.2402   -0.24018/-0.24014 -x         -1.485     turret        -21.155
6   pm    0.174,0.928,0.329        pm6   -5.1026   -5.10264/-5.10255 +x         -7.732     mantlet       -7.732
7   pm    -0.032,0.892,0.450       pm3   -2.2885   -2.28850/-2.28841 +z         -4.429     mantlet       -4.429
8   pm    -0.350,0.214,0.912       pm2   -0.0654   -0.06541/-0.06532 -x         -3.223     turret1       -6.399
9   pm    0.640,-0.391,0.661       pm2   0.0358    0.03578/0.03578 -z           -2.383     mantlet       -2.383
10  pm    -0.848,0.520,0.101       pm2   -0.0270   -0.02700/-0.02692 -x         -0.735     turret        -27.247
11  pm    0.843,-0.516,-0.149      pm2   0.0271    0.02711/0.02716 -z           -2.076     mantlet       -2.076
12  pm    -0.782,0.478,-0.400      pm2   -0.0293   -0.02929/-0.02928 -x         -0.716     trackright    -51.243
13  pm    -0.250,0.756,0.605       pm2   -0.0186   -0.01859/-0.01852 -x         -5.876     mantlet       -5.876
14  pm    0.294,-0.887,0.355       pm2   0.0158    0.01577/0.01580 -z           -2.110     mantlet       -2.110
15  pm    -0.313,0.944,0.104       pm2   -0.0148   -0.01483/-0.01483 -x         -3.183     turret        -10.482
16  pm    -0.307,0.929,-0.206      pm2   -0.0152   -0.01515/-0.01506 -x         -2.738     turret        -10.628
17  pm    0.279,-0.845,-0.456      pm2   0.0166    0.01657/0.01664 -z           -2.495     body2         -19.575
18  pm    -0.222,0.672,-0.707      pm2   -0.0209   -0.02089/-0.02084 -x         -2.705     trackright    -36.483
19  pm2   -0.592,0.805,-0.033      pm4   -1.1630   -1.16304/-1.16302 -x         -2.194     turret        -16.969
20  pm2   -0.728,-0.384,-0.568     pm    -0.2898   -0.28982/-0.28973 -x         -1.159     trackleft     -50.736
21  pm2   0.293,-0.937,0.191       pm4   0.0341    0.03409/0.03411 -z           -3.045     mantlet       -3.045
22  pm2   -0.147,0.470,-0.870      pm4   -0.0680   -0.06798/-0.06789 -x         -3.145     trackright    -44.402
23  pm2   -0.585,-0.634,0.506      pm3   -1.4356   -1.43561/-1.43557 -z         -2.105     turret        -9.082
24  pm2   0.122,0.607,0.785        pm5   -2.4589   -2.45888/-2.45886 +x         -6.724     mantlet       -6.724
25  pm2   0.520,0.296,-0.801       pm4   -0.5790   -0.57903/-0.57902 +x         -2.641     body1         -34.297
26  pm2   0.104,0.452,0.886        pm3   -0.9921   -0.99206/-0.99203 +x         -3.019     mantlet       -3.019
27  pm2   0.582,0.194,0.790        pm4   -0.0722   -0.07223/-0.07223 +x         -3.628     gun           -4.199
28  pm2   0.809,0.270,-0.522       pm4   -0.0520   -0.05197/-0.05190 +x         -2.381     mantlet       -2.381
29  pm2   -0.251,0.918,0.306       pm4   -0.0153   -0.01531/-0.01524 -x         -4.249     turret1       -8.841
30  pm2   0.264,-0.963,0.056       pm4   0.0145    0.01454/0.01457 -z           -3.267     mantlet       -3.267
31  pm2   -0.259,0.946,-0.195      pm4   -0.0148   -0.01480/-0.01480 -x         -2.846     turret1       -8.269
32  pm3   0.153,0.660,-0.736       pm4   -1.3629   -1.36290/-1.36287 +x         -8.791     trackright    -36.465
33  pm3   0.654,0.729,-0.201       pm4   -0.3178   -0.31778/-0.31778 +x         -2.973     mantlet       -2.973
34  pm3   0.325,0.910,-0.258       pm2   -0.7746   -0.77465/-0.77461 +z         -5.122     mantlet       -5.122
35  pm3   0.861,-0.418,-0.289      pm2   -0.6921   -0.69207/-0.69201 +x         -2.042     mantlet       -2.042
36  pm3   0.631,0.226,-0.742       pm4   -2.0697   -2.06965/-2.06957 +x         -5.995     body1         -36.213
37  pm3   0.559,-0.628,-0.541      pm2   -1.7806   -1.78059/-1.78056 -z         -3.930     shieldl1      -33.653
38  pm3   0.428,-0.441,-0.789      pm    -1.4346   -1.43462/-1.43462 +x         -3.758     trackleft     -44.313
39  pm3   0.604,-0.283,-0.745      pm    -1.7678   -1.76776/-1.76768 +x         -4.396     body1         -37.151
40  pm3   0.170,-0.761,-0.626      pm2   -1.7191   -1.71906/-1.71902 -z         -4.592     shieldl1      -28.010
41  pm4   0.516,0.444,0.732        pm5   -0.0194   -0.01937/-0.01932 +x         -1.989     mantlet       -1.989
42  pm4   -0.664,-0.572,0.482      pm5   0.0150    0.01501/0.01506 -z           -2.431     turret        -8.835
43  pm4   0.737,0.635,0.231        pm5   -0.0136   -0.01357/-0.01351 +x         -2.414     mantlet       -2.414
44  pm4   -0.748,-0.642,0.172      pm5   0.0134    0.01338/0.01338 -z           -1.962     turret        -19.967
45  pm4   -0.757,-0.653,-0.019     pm5   0.0131    0.01314/0.01321 -z           -1.851     turret        -19.615
46  pm4   0.756,0.650,-0.079       pm5   -0.0132   -0.01323/-0.01321 +x         -2.537     mantlet       -2.537
47  pm4   0.729,0.630,-0.270       pm5   -0.0137   -0.01373/-0.01363 +x         -2.715     mantlet       -2.715
48  pm4   -0.716,-0.616,-0.329     pm5   0.0139    0.01394/0.01397 -z           -1.819     body2         -35.838
49  pm4   0.617,0.532,-0.580       pm5   -0.0162   -0.01620/-0.01614 +x         -3.450     shieldr1      -39.413
50  pm4   0.149,-0.495,-0.856      pm2   -2.6638   -2.66381/-2.66378 +x         -6.623     trackleft     -44.457

m8grayhound gun 0, first 50 of 820 raw piece-first rays
#   aim   from (unit dir)          raw1  raw t     eng box enter/exit face      mantlet t  eng first     eng first t
1   pm    0.290,0.374,0.881        pm7   -2.0590   -2.05902/-2.05901 +y         -5.296     mantlet       -5.296
2   pm    0.092,0.207,0.974        pm2   -0.0144   -0.01443/-0.01437 +x         -4.467     mantlet       -4.467
3   pm    0.078,0.568,0.820        pm2   -0.0171   -0.01714/-0.01708 +x         -5.335     mantlet       -5.335
4   pm    0.461,0.865,0.202        pm6   -0.0496   -0.04958/-0.04954 +y         -3.183     mantlet       -3.183
5   pm    -0.094,0.668,0.738       pm13  -5.0007   -5.00073/-5.00073 +y         -9.160     mantlet       -9.160
6   pm    -0.440,0.484,0.756       pm9   -4.8856   -4.88556/-4.88552 -x         -5.776     turret        -9.799
7   pm    -0.755,-0.204,0.623      pm2   -1.9667   -1.96669/-1.96660 -x         -2.326     turret        -11.084
8   pm    -0.170,0.892,0.418       pm23  -8.8439   -8.84386/-8.84382 +z         -11.998    mantlet       -11.998
9   pm    -0.209,-0.091,0.974      pm4   -5.0600   -5.05996/-5.05996 +y         -7.294     mantlet       -7.294
10  pm    0.865,0.293,0.407        pm7   -1.2751   -1.27512/-1.27510 +x         -2.008     mantlet       -2.008
11  pm    -0.344,0.616,0.709       pm6   -0.0227   -0.02275/-0.02273 -x         -2.869     turret1       -16.990
12  pm    -0.445,0.801,0.399       pm6   -0.0176   -0.01756/-0.01747 -x         -1.304     turret        -15.543
13  pm    0.481,-0.864,0.149       pm6   0.0162    0.01620/0.01626 -z           -3.129     mantlet       -3.129
14  pm    -0.484,0.869,-0.102      pm6   -0.0162   -0.01615/-0.01611 -x         -0.863     turret        -19.190
15  pm    0.456,-0.817,-0.353      pm6   0.0171    0.01713/0.01715 -z           -3.247     zipl1         -21.371
16  pm    0.062,0.837,0.544        pm14  -5.4211   -5.42107/-5.42105 +x         -8.496     mantlet       -8.496
17  pm2   0.660,0.628,0.412        pm8   -1.0128   -1.01282/-1.01281 +x         -1.891     mantlet       -1.891
18  pm2   0.363,0.631,0.685        pm8   -1.8426   -1.84260/-1.84254 +x         -3.021     mantlet       -3.021
19  pm2   0.450,0.432,-0.782       pm    -1.0247   -1.02470/-1.02461 +x         -3.268     body1         -28.575
20  pm2   0.729,0.684,-0.016       pm7   -1.4380   -1.43795/-1.43794 +x         -2.308     mantlet       -2.308
21  pm2   0.903,0.071,-0.424       pm    -0.5105   -0.51052/-0.51047 +x         -1.819     body1         -31.684
22  pm2   -0.469,0.617,0.632       pm3   -0.7257   -0.72570/-0.72562 -x         -1.433     turret        -8.566
23  pm2   0.371,0.439,0.819        pm7   -0.6446   -0.64462/-0.64454 +y         -4.523     mantlet       -4.523
24  pm2   0.442,0.416,0.795        pm3   -0.6704   -0.67035/-0.67026 +z         -4.234     mantlet       -4.234
25  pm2   0.340,-0.580,0.740       pm7   0.0308    0.03079/0.03085 -z           -3.403     mantlet       -3.403
26  pm2   -0.442,0.752,0.489       pm7   -0.0238   -0.02377/-0.02375 -x         -1.591     turret1       -19.146
27  pm2   -0.497,0.849,0.180       pm7   -0.0211   -0.02113/-0.02104 -x         -1.102     turret        -16.894
28  pm2   0.504,-0.861,-0.071      pm7   0.0208    0.02075/0.02082 -z           -3.096     mantlet       -3.096
29  pm2   -0.479,0.817,-0.321      pm7   -0.0219   -0.02191/-0.02187 -x         -0.874     body3         -31.442
30  pm2   0.415,-0.707,-0.572      pm7   0.0253    0.02525/0.02527 -z           -4.049     shieldl1      -28.944
31  pm2   0.943,-0.304,0.135       pm3   -0.1113   -0.11130/-0.11129 +x         -1.458     mantlet       -1.458
32  pm2   0.249,0.935,-0.252       pm20  -7.5410   -7.54097/-7.54088 +x         -9.221     body          -20.844
33  pm2   0.057,-0.955,0.290       pm3   -0.0518   -0.05182/-0.05177 -z         -1.327     mantlet       -1.327
34  pm2   0.715,-0.669,0.203       pm3   -0.0740   -0.07401/-0.07395 -z         -1.175     mantlet       -1.175
35  pm2   -0.362,-0.616,0.700      pm3   -1.7527   -1.75269/-1.75267 -z         -3.841     mantlet       -3.841
36  pm2   -0.243,0.504,-0.829      pm6   -1.5017   -1.50172/-1.50170 -y         -2.371     body1         -25.995
37  pm2   -0.282,0.602,0.747       pm14  -4.9398   -4.93975/-4.93973 +y         -8.226     turret1       -15.554
38  pm2   -0.181,0.371,0.911       pm4   -2.7018   -2.70177/-2.70176 +z         -6.746     turret1       -12.763
39  pm2   -0.736,-0.208,-0.644     pm    -0.5536   -0.55362/-0.55353 -x         -1.149     body1         -29.750
40  pm2   -0.251,-0.655,0.713      pm4   -2.7822   -2.78220/-2.78219 -z         -4.287     mantlet       -4.287
41  pm2   0.079,0.525,-0.847       pm11  -3.5222   -3.52222/-3.52215 -y         -4.682     body1         -24.704
42  pm3   0.613,0.686,-0.392       pm12  -4.7940   -4.79401/-4.79394 +x         -5.380     shieldr1      -41.688
43  pm3   0.635,0.420,-0.649       pm    -3.2689   -3.26893/-3.26891 +x         -5.194     body1         -34.692
44  pm3   -0.286,0.218,0.933       pm4   -1.1950   -1.19503/-1.19500 -x         -5.054     turret1       -11.015
45  pm3   0.464,0.318,0.827        pm9   -2.0422   -2.04219/-2.04211 +y         -3.601     mantlet       -3.601
46  pm3   0.899,-0.292,0.326       pm4   -0.5001   -0.50006/-0.49998 +x         -1.916     mantlet       -1.916
47  pm3   0.371,0.439,0.819        pm8   -0.6446   -0.64462/-0.64454 +y         -4.064     mantlet       -4.064
48  pm3   0.408,0.821,-0.401       pm20  -7.0562   -7.05623/-7.05622 +x         -8.080     shieldr1      -33.403
49  pm3   0.340,-0.580,0.740       pm8   0.0308    0.03079/0.03085 -z           -3.132     mantlet       -3.132
50  pm3   -0.442,0.752,0.489       pm8   -0.0238   -0.02377/-0.02375 -x         -1.594     turret1       -19.165



# Old plates check (2026-12-11): staghound, staghound_e1, ostwind, ostwind_ger2, m3grant

Reviewer group A, own run with the engine-rule tracer eng3.js (as eng4.js: same code plus turret traverse on bone
turret). Builder scripts (build-A\scr\oldplates.js) and logs (build-A\review\op-*.log) were not used for any
count. Read only: no mod file changed, nothing committed, nothing run in the game. One heavy job at a time.

## OP-1 staghound, staghound_e1: 18 pieces on gun_rot

Dump (fixed dump.js): 18 pieces plate_mantlet .. plate_mantlet18 on both units, all kind box on bone gun_rot,
thickness 0.1 on all six sides, blast off, component turret, tags (name) turret mantlet_plate. Mantlet:
polyhedron mantlet.vol (12 triangles) on gun_rot, 25, not holed. No holed volume and no hole volume on either
unit. Limits gun_rot -6 / 15 (def).

Containment (pose free: pieces and mantlet share gun_rot): contain.js 0 of 13068 surface points outside the
mantlet, min distance piece -> mantlet surface 0.199 m, 0 overlaps, smallest face-to-face gap 0.004 m;
tribox.js 0 mantlet triangle-box contacts. Every piece is wholly inside the mantlet on both units.

Full sphere, 10313 directions, about 20 targets per piece (336 targets, 3465168 rays per pose), engine box rule
(eTraceVolume.cpp:718-798, see R3-1):

| unit         |  gun | trav |    rays | rawFirst odd | engFirst | engNoMT | engThinOnly | engMissOfRaw |
|--------------|------|------|---------|--------------|----------|---------|-------------|--------------|
| staghound    |   -6 |    0 | 3465168 |          387 |        0 |       0 |           0 |            0 |
| staghound    |   -6 |   90 | 3465168 |          403 |        0 |       0 |           0 |            0 |
| staghound    |   -6 |  -90 | 3465168 |          467 |        0 |       0 |           0 |            0 |
| staghound    |    0 |    0 | 3465168 |          468 |        0 |       0 |           0 |            0 |
| staghound    |    0 |   90 | 3465168 |          444 |        0 |       0 |           0 |            0 |
| staghound    |    0 |  -90 | 3465168 |          348 |        0 |       0 |           0 |            0 |
| staghound    |   15 |    0 | 3465168 |          399 |        0 |       0 |           0 |            0 |
| staghound    |   15 |   90 | 3465168 |          479 |        0 |       0 |           0 |            0 |
| staghound    |   15 |  -90 | 3465168 |          432 |        0 |       0 |           0 |            0 |
| staghound_e1 |   -6 |    0 | 3465168 |          387 |        0 |       0 |           0 |            0 |
| staghound_e1 |   -6 |   90 | 3465168 |          403 |        0 |       0 |           0 |            0 |
| staghound_e1 |   -6 |  -90 | 3465168 |          467 |        0 |       0 |           0 |            0 |
| staghound_e1 |    0 |    0 | 3465168 |          468 |        0 |       0 |           0 |            0 |
| staghound_e1 |    0 |   90 | 3465168 |          444 |        0 |       0 |           0 |            0 |
| staghound_e1 |    0 |  -90 | 3465168 |          348 |        0 |       0 |           0 |            0 |
| staghound_e1 |   15 |    0 | 3465168 |          399 |        0 |       0 |           0 |            0 |
| staghound_e1 |   15 |   90 | 3465168 |          479 |        0 |       0 |           0 |            0 |
| staghound_e1 |   15 |  -90 | 3465168 |          432 |        0 |       0 |           0 |            0 |

Odd-count column (rawFirst, the review.js / BUILD.md (8) reading): 348 to 479 per pose here with 20 targets
(the builder 832 to 1005 used 40 targets, so the same rate). None is a real exposure: for every one of them
the engine reading meets the mantlet (or the turret, body, wheels ahead of it) first (engFirst 0, engNoMT 0,
engMissOfRaw 0); they are corner / edge clips of a neighbour piece with a chord of 1e-4 m or less, the same
case as R3-1 / R3-2.

Open pit 0: turret.vol and mantlet.vol are unchanged since the start commit efd0c93aa (2026-11-16, git log, no
working-tree change), so there is no cut and nothing to close.

Gun axis (axis4.js, 0.05 m grid over the mantlet silhouette along gun_rot X, rays from the front):

| unit         |  gun |  rays |   pc0 |   pc1 | pc > 1 | now-start | now-d1206  | weaker |
|--------------|------|-------|-------|-------|--------|-----------|------------|--------|
| staghound    |   -6 | 21204 | 15408 |  5796 |      0 |   0 / 0.1 | -0.1 / 0.1 |      0 |
| staghound    |    0 | 21204 | 15408 |  5796 |      0 |   0 / 0.1 | -0.1 / 0.1 |      0 |
| staghound    |   15 | 21090 | 15294 |  5796 |      0 |   0 / 0.1 | -0.1 / 0.1 |      0 |
| staghound_e1 |   -6 | 21204 | 15408 |  5796 |      0 |   0 / 0.1 | -0.1 / 0.1 |      0 |
| staghound_e1 |    0 | 21204 | 15408 |  5796 |      0 |   0 / 0.1 | -0.1 / 0.1 |      0 |
| staghound_e1 |   15 | 21090 | 15294 |  5796 |      0 |   0 / 0.1 | -0.1 / 0.1 |      0 |

pc1 = rays that cross exactly one piece, pc0 = rays over the mantlet outside the plate area; no ray crosses two
pieces. now - start (2026-11-16, no plate) is 0 or +0.1 on every ray, never lower: no front path is weaker than
the start state, and the gun-axis total differs from it by the 0.1 piece only. now - 2026-12-06 ranges -0.1 to
+0.1: the -0.1 rays are those that crossed the old turret-bone box where no piece now lies, which is the intended
removal of the exposed plate (on these rays the shell now meets what it met at the start).

Crew rays: against the start state the change only adds 0.1 pieces, all inside the mantlet, so a ray to a crew
member can only gain. Against the 2026-12-06 state a ray that crossed the old box outside the mantlet loses that
0.1 (the plate that was reached first 54050 to 276836 times per pose); that is the fix, not a weakening below
the start state.

File form: staghound.def / staghound_e1.def +18 lines, -1 (the 2026-12-11 blast-off comment, replaced by the new
dated comment; the old plate_mantlet line is kept as piece 1); staghound.mdl / staghound_e1.mdl +89, -3 (old Box /
Bone / Position lines of plate_mantlet). CRLF on every line before and after (166/166 -> 183/183, 529/529 ->
615/615, 181/181 -> 198/198, 627/627 -> 713/713). New lines ASCII, no apostrophe; dated comment with owner quote
and "Was: one 0.1 plate box 0.6 x 0.8094 x 9.2608 on the turret bone at (8.7871, 0.5065, 6.1054)" in def and mdl.

Result: staghound PASS, staghound_e1 PASS.

## OP-2 ostwind, ostwind_ger2: plate removed

- References: no live plate_mantlet line is left in ostwind.def, ostwind_ger2.def or ostwind.mdl (the 4 hits are
  comment lines: def :89 the 2026-12-06 note, def :91 and mdl :724 the 2026-12-11 removal note with "Was:", mdl
  :723 the 2026-12-06 note). The includes these defs pull in (properties/robz/volumes.inc, properties/tank.ext,
  selection, robz/crew.inc) and set/interaction_entity carry no plate_mantlet line except the generic alert
  tank.inc:371 (OP-4). Wrecks x/ostwind_xx use ostwind_xx.mdl, no plate. welberwind has its own wirbelwind.mdl
  with its own plate_mantlet (outside this check).
- .vol: the plate was an mdl {Box}, never a .vol file; nothing orphaned, nothing missing because of the removal.
  (trackleft.vol / trackright.vol are named by the mdl and not in the mod folder, before and after
  6fdc59aed alike; they come from the base game, not from this change.)
- Against 6fdc59aed^ (git diff, read only): ostwind.mdl differs only by the two plate comment lines and by later,
  unrelated blocks (mgun1 Cylinder 2026-12-11, ram 2026-12-10; ram is a contact volume, skipped by the hit trace).
  The plate block itself is gone, so every hit path through the turret area is the pre-plate path. Defs: the plate
  line is gone; other diff lines are later jobs (breech box, mgun1, engine 10, fuel tag).
- One difference that stays from 6fdc59aed: {volume "mantlet" {tags "mantlet_gun"}} (def :90). Before 6fdc59aed
  the mantlet was in the turret group; now a pierced cradle runs gun rows only and there is no turret hit box
  behind it. Geometry and armour paths are the pre-plate ones; damage routing through the cradle is not. This
  follows the owner rule of 2026-12-06 ("Just piercing the mantlet should only damage the gun") and the builder
  note that the real mount had no plate; owner call whether the open cradle should go back to the turret group.
- File form: both defs 217 -> 216 lines, mdl 792 -> 788, CRLF on every line, new comment ASCII with owner quote
  and "Was:".

Result: ostwind PASS, ostwind_ger2 PASS (note: mantlet_gun routing, above).

## OP-3 m3grant: blast off only

Diff against backups\mantlet\A\blastoff: one plate_mantlet line gets {able {blast 0}}, one dated comment line
with "Was: blast on" above it; CRLF 232/232 -> 233/233; mdl untouched. Engine reading, full sphere, 40 targets:

| unit         |  gun |    rays | rawFirst odd | engFirst | engNoMT | engThinOnly | engMissOfRaw |
|--------------|------|---------|--------------|----------|---------|-------------|--------------|
| m3grant      |  -20 |  412520 |            0 |        0 |       0 |           0 |            0 |
| m3grant      |    0 |  412520 |            0 |        0 |       0 |           0 |            0 |
| m3grant      |    9 |  412520 |            0 |        0 |       0 |           0 |            0 |

The plate is one Box on bone turret (not on gun_rot), so the count is pose dependent; 0 at -20, 0 and 9.
Result: m3grant PASS.

## OP-4 Piece names and the tank.inc alert

The engine tests {if volume "X"} against the volume tag set, whose first tag is the volume name
(modweb/keys/volume.md), with an exact match (eTags::Has = std::find, C:\dev\as64\src\gem\core\eTags.h:177-178).
In set/interaction_entity the only test on the name is the alert tank.inc:371 ({if volume "plate_mantlet" {if not
volume "turret" ...}}). Everything that changes damage keys on the tags: "mantlet_plate" (no shatter roll,
tank.inc:302) and "turret" (turret rows, component turret), which every piece carries. So pieces
plate_mantlet2..plate_mantlet18 here and on m24 / m8grayhound / m5a1 behave exactly as plate_mantlet: nothing
breaks. What they do not get is the alert: if a later edit dropped the turret tag from a piece line, a pierce of
piece 2..N would run no turret rows and print nothing (piece 1 would still alert). Today every piece line carries
"turret", so the alert would not fire for any of them anyway. Fix order (optional): make the alert test the tag,
{if volume "mantlet_plate" {if not volume "turret" ...}}, which covers every piece and the old single plates.

## OP-5 File form summary

CRLF kept on every changed file; dated comments with owner quote and "Was:" on every change; no apostrophes and
no non-ASCII on added lines; no .bak / undo / .orig / .r3pre / untracked file in btr/staghound,
tank_medium/ostwind, tank_medium/m3grant (find and git status -uall); backups are under backups\mantlet\A.

## OP-6 Result

| unit         | result | notes                                                                      |
|--------------|--------|----------------------------------------------------------------------------|
| staghound    | PASS   | 9 poses: engine plate-first 0, no-M/T 0, thin-only 0; raw odd = edge clips |
| staghound_e1 | PASS   | same                                                                       |
| ostwind      | PASS   | no plate reference left; mantlet_gun routing stays from 6fdc59aed (owner)  |
| ostwind_ger2 | PASS   | same                                                                       |
| m3grant      | PASS   | plate-first 0 at -20 / 0 / 9                                               |

Fix orders: none required. Optional: tank.inc:371 alert on the tag mantlet_plate instead of the name.

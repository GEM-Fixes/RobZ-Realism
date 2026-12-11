# Mantlet build, group C: independent alignment review - 2026-12-11

Owner rule: no 0.1 backing plate may be exposed to hits or blasts by itself. Nothing was run in the game.
Read-only on the mod. Scratch: E:/arsenal-tmp/wave28/MANTL/review-C/ (own checker tcheck.js, cache dumper dumpc.js,
text diff textdiff.js, mesh check meshc.js; results tout3/*.json, logs v-*.log).

Result: 11 models (23 defs) PASS. su152 FAIL (plate exposed at the casemate gun traverse limits).

## Method

- Targeted ray check per FASTER.md section 2, own code on the shared geometry (geo.js) and hole rule (effHits).
  Targets: 12 x 12 barycentric grid on every face of plate_mantlet (1728 points) plus a 6 x 6 grid on every new
  (cut) face of the plate-behind volume. Directions: azimuth -90..90 off the turret forward, elevation -90..90,
  5 deg steps (1297 directions): the FASTER window plus straight above / below and the side edges. Rear and
  side-rear directions not checked (turret walls cover them).
- Poses: gun_rot at 0 / min / max (def limits, else mdl). su152 also the casemate traverse bone "turret"
  (mdl limits -6 6) at -6 / 0 / +6 crossed with the three elevations (9 poses).
- Exposed = first effective hit of a ray reaching the plate is plate_mantlet. Gap = first hit is the turret on a
  cut face that reads less than its front figure. Thin path = every volume before the plate entered at <= 1 mm.
- Text: backup vs mod line diff (CRLF split, latin1) for every backed-up file; mesh check of every new .vol.

## Dump fault (REVIEW.md ADDED (4)): old and new counts

My first cache had the fault: holed sets were empty. Fixed dump (brace-matched, copied from build-A/review/dump.js)
marks holed: is2 turret, kv1 turret, kv2 turret, kv85 turret, m26_pershing body1 + turret, m26e4 body1 + turret
(none for kv1_40, kv1_41, kv8_41, kv1s, sdkfz182b, su152). Re-run on all 12 models at every pose:

| model        | plate-first old -> new | gaps old -> new | cut-face rays old -> new | note                     |
|--------------|------------------------|-----------------|--------------------------|--------------------------|
| is2          | 0 -> 0 (3 poses)       | 0 -> 0          | 251887 -> 181814         | hole_man spans now drop  |
| kv1          | 0 -> 0                 | 0 -> 0          | 159633 -> 111025         | turret entries; no new   |
| kv85         | 0 -> 0                 | 0 -> 0          | 276705 -> 197480         | exposure                 |
| kv2          | 0 -> 0                 | 0 -> 0          | 207052 -> 207052         |                          |
| m26_pershing | 0 -> 0                 | 0 -> 0          | 266705 -> 266705         | holed turret is not the  |
| m26e4        | 0 -> 0                 | 0 -> 0          | 266705 -> 266705         | plate-behind (turret1)   |
| other 6      | unchanged (not holed)  | unchanged       | unchanged                | su152 counts below       |

## Ray check per model (fixed dump; plate rays per pose 2241216, 1728 targets)

| model (defs)                  | poses (gun)   | plate-first per pose | gaps | thin path | cut tg | PASS |
|-------------------------------|---------------|----------------------|------|-----------|--------|------|
| is2 (6)                       | 0 / -3 / 20   | 0 / 0 / 0            | 0    | 0         | 576    | PASS |
| kv1 (3)                       | 0 / -10 / 15  | 0 / 0 / 0            | 0    | 0         | 360    | PASS |
| kv1_40                        | 0 / -10 / 15  | 0 / 0 / 0            | 0    | 0         | 360    | PASS |
| kv1_41                        | 0 / -10 / 15  | 0 / 0 / 0            | 0    | 0         | 360    | PASS |
| kv8_41                        | 0 / -10 / 15  | 0 / 0 / 0            | 0    | 0         | 432    | PASS |
| kv1s (3)                      | 0 / -3 / 25   | 0 / 0 / 0            | 0    | 0         | 432    | PASS |
| kv2                           | 0 / -10 / 15  | 0 / 0 / 0            | 0    | 0         | 360    | PASS |
| kv85 (2)                      | 0 / -10 / 15  | 0 / 0 / 0            | 0    | 0         | 576    | PASS |
| m26_pershing (2)              | 0 / -10 / 15  | 0 / 0 / 0            | 0    | 0         | 504    | PASS |
| m26e4 (2)                     | 0 / -10 / 15  | 0 / 0 / 0            | 0    | 0         | 504    | PASS |
| sdkfz182b                     | 0 / -7 / 15   | 0 / 0 / 0            | 0    | 0         | 504    | PASS |
| su152, traverse 0             | 0 / -5 / 18   | 0 / 0 / 0            | 0    | 0         | 576    | -    |
| su152, traverse -6            | 0 / -5 / 18   | 4 / 0 / 377          | 0    | 0         | 576    | FAIL |
| su152, traverse +6            | 0 / -5 / 18   | 12 / 1 / 534         | 0    | 0         | 576    | FAIL |

- su152 plate-first inside the strict FASTER window (az <= 75, el -20..75): traverse -6: 0 / 0 / 353;
  traverse +6: 5 / 1 / 493. Rays come from the side at azimuth 70-80 deg (el -30..+15) past the mantlet side
  edge, which the traverse swings off the casemate-fixed window. The builder checked elevation only (traverse 0),
  where my counts agree with theirs (0). Def comment su152.def:40 says "0 of 9900480 rays reach the plate first":
  true only at traverse 0.
- su152 cut faces hit first at traverse 18 / +-6: 91..434 rays, all on faces reading the body3 front 75: allowed.
- "thinFirst" rays (first hit <= 1 mm, then a real plate before the plate_mantlet) are hull bottom inner faces
  (body2 / body5 bottom 0.1, rays from below), m26e4 shield3 right 0.1, kv8_41 mantlet left (inner face) 0.1:
  existing data, never a thin path to the plate (thin path 0 everywhere).
- Mantlet bones: is2, kv1, kv2, kv85 mantlet on bone turret (fixed) with plate on turret; kv1_40, kv1_41, kv8_41,
  kv1s, m26_pershing, m26e4, sdkfz182b mantlet and plate both on gun_rot: as stated.

## Def text, names, mesh

| check                                              | result                                                     |
|----------------------------------------------------|------------------------------------------------------------|
| one plate_mantlet line per def, thickness 0.1      | PASS, 24 / 24                                              |
| {able {blast 0}} on the plate                      | PASS, 24 / 24 (dump: noBlast = plate_mantlet only)         |
| component                                          | turret on 23 defs; su152 "body" (builder change, accepted) |
| each mdl points at its new cut copy, plate block 1 | PASS, 12 / 12; all 24 new .vol files exist                 |
| old .vol still used by a live def                  | none: every def of the 12 models uses the changed mdl;     |
|                                                    | no other def names these mdls; old .vol kept for _x / _xx  |
| names lower-case, volume names mdl <-> def         | PASS                                                       |
| zero-area faces in new volumes                     | 0                                                          |
| slivers (height < 0.05)                            | kv85__turret_port tri 111 area 0.0216 h 0.006;             |
|                                                    | su152__body3_port tri 66 area 0.0033 h 0.0021 (not 0.0216  |
|                                                    | as the changes file says); kv1_40__turret2_port tris 5, 6  |
|                                                    | area 0.054 h 0.012 (not listed by the builder)             |
| open edges in cut copies (T-junctions)             | 20..41 per file (old files 0); no ray leak found (gaps 0,  |
|                                                    | thin path 0)                                               |

Slivers: all on front-side (side 1) faces of the outer turret / casemate surface, reading the full front figure,
about 54 mm2 (kv85) and 8 mm2 (su152) real size. A hit there reads the front figure; the engine merges crossings
closer than 1e-4. They do not matter for protection; clean them only if the file is rebuilt anyway.

## Values and hygiene (diff vs E:/RobZ Realism/backups/mantlet/C/)

- Values: BUILDPLAN value_change = no for all 24 rows; the diff shows no thickness / value line changed: PASS.
- Defs: +2 lines each (dated comment + plate line); su152.def +3 (extra comment for component body). mdls: one
  Polyhedron line changed, one Volume block (+ comment) added. Nothing else: PASS.
- CRLF kept (0 bare LF in all 36 files), no non-ASCII in new lines, owner quote in every dated comment, no
  apostrophes: PASS. No backup / undo files in the unit folders: PASS.
- Restored units: none built-then-restored in the mod (jagdtiger never written; pz6e_hun / pzkpfw756 not built).
- Port shares smaller than the plan 30 % (kv1_40 3.9 %, kv1_41 8.9 %, kv8_41 22.5 %, kv1s 25.6 %, kv1 26.6 %,
  su152 24.8 %) and kv2 37.2 % (plan mm box est, max 64 %): within plan limits. Changes file says back walls
  read the top / rear slot; is2, kv1, kv85, m26, m26e4 back walls actually carry side bottom (94.7 / 34 / 94.7 /
  102 / 102): no ray reaches them first, documentation only.

## Fix orders

1. su152 (kv1_41/su152.def:40-42, su152.mdl:653-668, su152__body3_port.vol, su152__plate_mantlet.vol): refit the
   window so it stays inside the mantlet silhouette at every traverse x elevation pose (turret -6 / 0 / +6 x
   gun_rot -5 / 0 / 18, plus corners between), then re-run with traverse in the checker. Pass = 0 plate-first.
   Hanging the plate on bone "turret" does not help on its own: the cut is in body3 on the fixed casemate.
   Not reachable after this third try -> restore su152.def and su152.mdl from the backup, remove the two new
   su152 .vol files from the mod, list su152 as NONE (real front figure behind the mantlet).
2. If su152 is kept, correct the ray-check sentence in su152.def:40 and su152.mdl:653 to name the traverse poses.
3. changes-mant-C.md: correct the su152 sliver area (0.0033), add the kv1_40 slivers, the back-wall sides above.

## su152 re-review after the fins (2026-12-11)

Read-only. Nothing run in the game. Fixed dump (brace-matched holed), tcheck.js with traverse, 9 poses
(bone turret -6 / 0 / +6 x gun_rot -5 / 0 / 18), 1297 directions (half sphere, 5 deg), 1728 plate points.
Fins fill_mantlet1..5: bone body, thk [75 x6], blast on, not holed, component body. Plate keeps blast 0.

| yaw | gun | plate rays | plate-first | under 20 | no mantlet/body3 | min max / sum | pit pts | pit open |
|-----|-----|------------|-------------|----------|------------------|---------------|---------|----------|
|   0 |   0 |    2241216 |           0 |        0 |                0 |       - / -   |     672 |        2 |
|   0 |  -5 |    2241216 |           0 |        0 |                0 |       - / -   |     660 |        2 |
|   0 |  18 |    2241216 |           0 |        0 |                0 |       - / -   |     684 |       77 |
|  -6 |   0 |    2241216 |           0 |        0 |                4 |    75 / 300   |     670 |      150 |
|  -6 |  -5 |    2241216 |           0 |        0 |                0 |       - / -   |     663 |      115 |
|  -6 |  18 |    2241216 |           0 |        0 |              468 |    75 / 225   |     684 |      368 |
|   6 |   0 |    2241216 |           0 |        0 |               12 |    75 / 300   |     675 |      151 |
|   6 |  -5 |    2241216 |           0 |        0 |                4 |    75 / 300   |     669 |      118 |
|   6 |  18 |    2241216 |           0 |        0 |              676 |    75 / 225   |     686 |      394 |

(first review without fins: plate-first up to 534 at yaw +6 gun 18.) Cut faces: 0 gaps at every pose.

| check                                   | result                                                            |
|-----------------------------------------|-------------------------------------------------------------------|
| 0 plate-first rays, 9 poses             | PASS (0 of 20.2 M)                                                |
| no plate ray past only faces < 20 mm    | PASS (0); rays missing mantlet and body3 meet a fin 75 first      |
| 0 open pit rays                         | FAIL as counted: 1377 rays (155 in the FASTER band) reach air in  |
|                                         | the port slots between fins with no hit; the next hit on every    |
|                                         | one is a fin 75, body3 front 75 or the gun 52, never the plate.   |
|                                         | No protection gap found; su152.def:40 "0 open pit rays" is not    |
|                                         | true by this count (pit points include the slot air).             |
| fins read 75 on every face              | PASS                                                              |
| fins closed meshes                      | PASS by parity (0 odd rays of about 33.5k per fin); exact-key     |
|                                         | open edges fin1 18, fin2-5 12 each are T-junctions, not leaks     |
| no zero-area faces                      | FAIL minor: none exactly 0, but fin1 tris 18-21 are near zero     |
|                                         | (1.3e-5 to 2.0e-5, height 0.0001-0.0002); slivers 0.0006-0.0025  |
|                                         | in fin1-5. Harmless for traces (merge 1e-4); clean on a rebuild.  |
| gun-axis total not higher               | bore ray: no volume either way (equal). Axis-parallel grid over   |
|                                         | the mantlet (29072 rays/pose): new higher on 588-2304 rays by up  |
|                                         | to +75.1 (gun -5 / 18: mantlet > body3 75 > fin 75 > plate; gun 0 |
|                                         | +0.2), lower on 4953-6720 rays by up to 74.8 (body3 75 -> port).  |
|                                         | FAIL strictly at the mantlet edge rays; bore axis PASS.           |
| su152.def:40 names the poses            | PASS (traverse -6 / 0 / +6 x elevation -5 / 0 / 18)               |
| hygiene                                 | PASS: 229 CRLF / 0 bare LF, ASCII, 0 apostrophes, no backup files |
|                                         | in kv1_41                                                         |

kv1 builder claim ("263348 rays per pose reach the plate with no mantlet or turret in front, each passes hull
armour first"): partly refuted. My count is 396074 of 2241216 per pose (gun 0 / -10 / 15, same each pose;
different sampling). First hits: body1 bottom 40 (298179), tracks 20 (91431), body1/body2 sides 90 (4174),
turret1 100.2 (2289, not hull), inventory1 0.1 (1). Thinnest path: body1 bottom 40 > inbody bottom 2 > body2
bottom 0.1 > turret1 bottom 34 (max single figure 40, sum 76.1). No such path is under 20 mm in total.

## Final check: su152 (2026-12-11, after the fin1 re-cut)

Verdict: FAIL (2 items: fin1.vol not closed; window rays along the gun axis +75 through fins). Small fix exists,
no restore needed (see end). Read-only on the mod, nothing committed, nothing run in the game.

Scope: kv1_41/su152.def is the only def on kv1_41/su152.mdl (wreck x/kv1_41_xx/su152_xx.mdl has no port, plate
or fins). Fresh dump of the mod now (fin1.vol 08:32, def 08:26), fixed dump (brace-matched holed).
Script E:/arsenal-tmp/wave28/MANTL/review-C/final.js, log final.log. Trace rules (REVIEW.md ADDED 7 and 8):
.vol polyhedra (body1-3, port, plate, fins, mantlet, gun, tracks, engine) = ePolyhedron, one hit per volume,
1e-4 merge, odd count = entry hit at the front figure (counted, own column); mdl Box (body4, body5, crew,
inventory) = eBox strict crossings. HEAD = same scene with body3 = body3_su.vol, no plate, no fins.
Poses (ADDED 5): bone turret -6 / 0 / +6 x gun_rot -5 / 0 / 18. Directions: front half sphere, 5 deg (1297).
Plate: 1728 points (12 x 12 per face) = 2241216 rays per pose. Pit: points in old body3 not in any new solid.
Front paths: 628 points (crew box grid + 196 points 1-12 behind the plate), NEW vs HEAD sum of entry figures.
Crew: 384000 rays per pose (crew box grid x 2000 full-sphere directions). Axis: bore line + rays parallel to
the gun axis, 0.1 apart, that cross the plate.

| yaw | gun | plate | odd | odd   | thin | pit air | pit  | front weaker | crew lost | bore new | window | higher |
|     |     | first | 1st | befor | only | reached | open | (via mantlet)| (via man.)| / HEAD   | rays   | (max)  |
|-----|-----|-------|-----|-------|------|---------|------|--------------|-----------|----------|--------|--------|
|  -6 |  -5 |     0 |   0 |   117 |    0 |     115 |    0 |  0 (13423)   |  0 (470)  | 170/245  |   7360 | 1575 +75.0 |
|  -6 |   0 |     0 |   0 |   114 |    0 |     150 |    0 |  0 (13423)   |  0 (470)  | 170/245  |   7305 | 1569 +0.1  |
|  -6 |  18 |     0 |   0 |   113 |    0 |     368 |    0 |  0 (13423)   |  0 (470)  | 221/296  |   7146 | 1441 +75.0 |
|   0 |  -5 |     0 |   0 |   111 |    0 |       2 |    0 |  0 (15123)   |  0 (470)  | 170/245  |   7221 |  664 +75.0 |
|   0 |   0 |     0 |   0 |   115 |    0 |       2 |    0 |  0 (15123)   |  0 (470)  | 170/245  |   7308 |  672 +75.0 |
|   0 |  18 |     0 |   0 |   110 |    0 |      77 |    0 |  0 (15123)   |  0 (470)  | 221/296  |   7046 |  632 +75.0 |
|   6 |  -5 |     0 |   0 |   162 |    0 |     118 |    0 |  0 (13060)   |  0 (470)  | 170/245  |   7359 | 1647 +75.0 |
|   6 |   0 |     0 |   0 |   152 |    0 |     151 |    0 |  0 (13060)   |  0 (470)  | 170/245  |   7305 | 1642 +0.1  |
|   6 |  18 |     0 |   0 |   162 |    0 |     394 |    0 |  0 (13060)   |  0 (470)  | 221/296  |   7147 | 1534 +75.0 |

Reading the columns:
- plate first 0 at all 9 poses (even and odd count); thin-only 0; no plate path under 20 mm. PASS.
- odd before: rays with an odd-count volume ahead of the plate (edge grazes); not a FAIL alone (ADDED 8).
- pit open = a ray reaches pit air with no hit AND the next hit beyond is thin (<= 1 mm), the plate or nothing.
  0 at every pose: every ray into the slot air meets a fin 75 or the body3 pit wall 75 next. PASS. (The 1377 of
  the last section were the "pit air reached" count, not an interior entry.)
- front weaker not via the mantlet 0; crew rays lost not via the mantlet 0 (lost via the mantlet = the 0.1 plate
  behind the mantlet, max -75, by design). PASS.
- Blast 0 on the plate (su152.def:42 {able {blast 0}}); fins blast on. PASS.
- Bore line: NEW without the plate is lower than HEAD at every pose (mantlet > plate 0.1 > body3 rear 0.1 > body2
  vs mantlet > body3 75 > body2). PASS.
- Window rays parallel to the gun axis: 632-1647 of about 7300 per pose read HEAD + 75 without the plate, e.g.
  yaw 0 gun 18: mantlet 94.7 > fill_mantlet5 75 > plate 0.1 > body3 75 > body2 vs HEAD mantlet 94.7 > body3 75 >
  body2. Cause: fins and the port walls are separate volumes, so a ray takes one hit on each. FAIL (rule: gun-axis
  total not higher than HEAD apart from the 0.1 plate).
- fin1.vol: not closed. 20 rim edges are not covered by any opposite edge (T-junction-aware edge check,
  tol 2e-4): the two 0.15 faces have different outlines (e.g. 55.6338/12.5102 vs 55.6392/12.5458, 53.5714/
  20.1484 vs 53.5398/20.1715) and the rim triangles follow only one of them. Leak test 61 odd rays of 166771
  (fin2 2, fin5 6, port 4: edge grazes). Degenerate triangles: 0 under 1e-4 height; smallest tri 17 area 0.0005,
  height 0.0003 (sliver, not degenerate). FAIL (closed).
  fins 2-5 also have one 0.002-0.004 crack at the x 56.04 z 15.16 vertex (2 uncovered edges each).
- Hygiene: su152.def 229 CRLF / 0 bare LF, su152.mdl 771 / 0; new lines ASCII, 0 apostrophes; no backup files in
  kv1_41. su152.def:40 and su152.mdl:669 name the 9 poses. PASS.

Fix (small, no restore): merge the five fins into su152__body3_port.vol as one closed shell (fin faces on sides
front / top / left / bottom, all 75; weld the near-duplicate vertices so both fin faces share one outline), drop
fill_mantlet1..5 from the def and mdl. With one hit per volume the window rays read mantlet > body3 75 > plate
0.1 = HEAD + 0.1, and fin1 / fin2-5 cracks go away. Then re-run final.js (all 9 poses). If the merge cannot pass
plate first 0 at traverse +-6: restore su152.def / su152.mdl from the backup and remove the 7 su152__*.vol files
(HEAD, no plate). The su152.def:40 count sentence must be updated with the new run either way.

## Final check 2: su152 after the fin merge (2026-12-11)

Verdict: PASS. Read-only on the mod, nothing committed, nothing run in the game.

Fresh dump of the mod now (su152.def 12:49, su152.mdl and su152__body3_port.vol 12:42), fixed dump. Same
final.js and rules as "Final check" (ePolyhedron one hit per volume with the odd-count entry hit, eBox strict
crossings; front half sphere 5 deg; HEAD = body3_su.vol, no plate). Log E:/arsenal-tmp/wave28/MANTL/review-C/
final2.log. Back wall: backwall.js (6 x 6 points on each 0.1 triangle of body3 not on the HEAD surface).

| yaw | gun | plate | odd | odd   | thin | pit air | pit  | front weaker | crew lost | bore new | window | higher |
|     |     | first | 1st | befor | only | reached | open | (via mantlet)| (via man.)| / HEAD   | rays   | / lower|
|-----|-----|-------|-----|-------|------|---------|------|--------------|-----------|----------|--------|--------|
|  -6 |  -5 |     0 |   0 |    91 |    0 |     115 |    0 |  0 (13167)   |  0 (470)  | 170/245  |   7360 | 0/5170 |
|  -6 |   0 |     0 |   0 |    88 |    0 |     150 |    0 |  0 (13167)   |  0 (470)  | 170/245  |   7305 | 0/5359 |
|  -6 |  18 |     0 |   0 |    87 |    0 |     368 |    0 |  0 (13167)   |  0 (470)  | 221/296  |   7146 | 0/5047 |
|   0 |  -5 |     0 |   0 |    70 |    0 |       2 |    0 |  0 (14739)   |  0 (470)  | 170/245  |   7221 | 0/6318 |
|   0 |   0 |     0 |   0 |    74 |    0 |       2 |    0 |  0 (14739)   |  0 (470)  | 170/245  |   7308 | 0/6514 |
|   0 |  18 |     0 |   0 |    69 |    0 |      77 |    0 |  0 (14739)   |  0 (470)  | 221/296  |   7046 | 0/6006 |
|   6 |  -5 |     0 |   0 |    97 |    0 |     118 |    0 |  0 (12813)   |  0 (470)  | 170/245  |   7359 | 0/5097 |
|   6 |   0 |     0 |   0 |    87 |    0 |     151 |    0 |  0 (12813)   |  0 (470)  | 170/245  |   7305 | 0/5281 |
|   6 |  18 |     0 |   0 |    97 |    0 |     394 |    0 |  0 (12813)   |  0 (470)  | 221/296  |   7147 | 0/4950 |

| check                                        | result                                                         |
|----------------------------------------------|----------------------------------------------------------------|
| plate first 0 (even and odd count), 9 poses  | PASS (0 of 2241216 per pose); under 20 mm 0                    |
| thin-only (faces <= 1 mm) 0                  | PASS                                                           |
| odd-count rays before the plate              | 69-97 per pose, own column, not a FAIL (ADDED 8)               |
| open pit 0                                   | PASS: every ray into the slot air meets body3 75 next          |
| gun-axis window rays higher than HEAD        | PASS: 0 per pose (was 632-1647); bore line lower than HEAD     |
| front paths weaker not via the mantlet       | PASS: 0                                                        |
| crew rays lost not via the mantlet           | PASS: 0 (470 via the mantlet = the plate, by design)           |
| blast 0 on the plate                         | PASS: su152.def:42 {able {blast 0}}                            |
| port .vol one closed shell                   | PASS: 352 tris, 0 open, 0 non-manifold, 0 unbalanced, 1 shell, |
|                                              | 0 degenerate (min height 0.0102, min area 0.0025); leak test 3 |
|                                              | odd of 168377 rays (HEAD body3_su.vol 2 of 168191: grazes)     |
| fin faces 75, back wall 0.1                  | PASS: 26 thin tris (sides right / rear), 22 not on the HEAD    |
|                                              | surface; 150499-154033 rays per pose enter body3 on them, all  |
|                                              | after both mantlet and plate_mantlet (0 other)                 |
| fill_mantlet1..5 gone                        | PASS: no volume line in def or mdl (named in comments only);   |
|                                              | no su152__fill_mantlet*.vol in the mod                         |
| values                                       | PASS: diff vs backup = 4 def lines (3 comments + plate line),  |
|                                              | mdl body3 file name, plate block, 2 comments; no value changed |
| file form                                    | PASS: def 224 CRLF / 0 bare LF, mdl 746 / 0; every dated line  |
|                                              | has the owner quote and "Was:"; ASCII, 0 apostrophes; no       |
|                                              | backup files in kv1_41 (fin copies are in backups/, outside)   |
| su152.def:40 count sentence                  | PASS: names the 9 poses; its counts match this run             |

Builder claim on edgecov.js: CONFIRMED. A collinear opposite edge lying wholly past the end of the checked edge
gave an empty interval that was still added as a gap (old script: 195 "uncovered" on the new port at tol 1e-5;
fixed script, empty intervals skipped: 0). The fix does not change the earlier fin1 verdict: the old fin1.vol
(backups/mantlet/C/su152-fins) still has 20 uncovered rim edges with the fixed script, and 28 open edges, 2 shells
and 62 leak rays of 166521 by exact-vertex count.

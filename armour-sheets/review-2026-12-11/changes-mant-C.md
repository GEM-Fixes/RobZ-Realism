# Mantlet build, group C (BUILDPLAN batch 09) - 2026-12-11

Owner: "Do as you think best for all the mantlet changes. Just make sure none of the 0.1 backing turret dummy plates
are exposed to blasts or hits by themselves". Nothing was run in the game. Nothing committed.
Sheets not drawn (owner 2026-12-11). The after sheets for all 24 defs had already been drawn before that order
(armour-sheets/review-2026-12-11/after/tank_heavy/); the defs are listed in
E:/arsenal-tmp/wave28/MANTL/build-C/sheets-owed.txt. Per row detail: build-C/shape-changes.tsv.

## What was built

Treatment for every built model: the plate-behind volume points to a new cut copy of its .vol with a box port behind
the mantlet, and a new 0.1 plate_mantlet .vol fills the port floor (0.6 deep). Def line:
{volume "plate_mantlet" {tags "turret" "mantlet_plate"} {component "turret"} {thickness 0.1} {able {blast 0}}}.
No thickness, range, shell, price or speed value was changed, so there was no cast action.

| model (defs)                                            | plate behind | plate bone     | port share | note          |
|---------------------------------------------------------|--------------|----------------|------------|---------------|
| is2.mdl (is2, is2_44, is2_elite, is2_elite_44,          | turret       | turret (fixed  | 30.0 %     |               |
|   is2_guard, is2_guard_44)                              |              |   mantlet)     |            |               |
| kv1.mdl (kv1, kv1_42, kv1_guard)                        | turret       | turret         | 26.6 %     |               |
| kv-1_1940.mdl (kv1_40)                                  | turret       | gun_rot        |  3.9 %     |               |
| kv-1_1941.mdl (kv1_41)                                  | turret       | gun_rot        |  8.9 %     | fit window    |
| kv-8_1941.mdl (kv8_41)                                  | turret       | gun_rot        | 22.5 %     |               |
| kv-1s.mdl (kv1s, kv1s_42, kv1s_guard)                   | turret       | gun_rot        | 25.6 %     | lesson 7      |
| kv2.mdl (kv2)                                           | turret       | turret         | 37.2 %     |               |
| kv-85.mdl (kv85, kv85_guard)                            | turret       | turret         | 30.0 %     | sliver tri    |
| m26_pershing.mdl (m26_pershing, m26_pershing_vet)       | turret       | gun_rot        | 30.0 %     |               |
| m26e4.mdl (m26e4, m26e4_ace)                            | turret       | gun_rot        | 30.0 %     |               |
| pz6b.mdl (sdkfz182b)                                    | turret       | gun_rot        | 30.0 %     |               |
| su152.mdl (su152)                                       | body3        | body (fixed)   | 24.8 %     | raised bottom |

- kv1_41: the mantlet is deep; a plain window opened a pit at 8.75 and 15 deg. The window is now the part of the size
  box that stays inside the mantlet at every pose (fit.js), 8.9 % of the face.
- su152 (lesson 1 deviation): the gun_rot plate was tried twice and left 66, then 1 plate-first rays at 18 deg.
  Built as the ADDED fixed alternative: plate on the casemate bone, window bottom raised from z 10.229 to 12 so it is
  only the part the mantlet covers at every elevation. Its plate is tag body, component body (casemate, no turret;
  coordinator decision).

## Checks

Reviewer checker (copied MANTB/review, full sphere about 2 deg apart, so rear directions were checked too, more
than FASTER asks), gun elevation 0 / min / max / 3 between, every built model: 0 plate-first rays, 0 open pit rays.
Plate rays per model about 9.65 to 10.15 million; partition 0 / 0 / 0; no zero-area faces.
Text check: every def has one plate line with blast 0, every mdl one plate block, cut file and bone exist (bad 0).
defcheck on the mod: 2 findings, both the flashlight lamp bone, none in these folders. avdiff (drawn before the
order): 7 differences per def, all plate_mantlet NEW rows.

Accepted as they are (lesson 7), with counts:
- kv1s at gun 0: 1979 plate cells outside the mantlet silhouette, plate-first 0.
- Back walls behind the plate read a slot no ray reaches except through the mantlet. Corrected after the
  review: the back walls of is2, kv1, kv85, m26_pershing and m26e4 carry side bottom and read the bottom figure
  (94.7 / 34 / 94.7 / 102 / 102), not top / rear. kv1s, kv2, sdkfz182b: top slot; kv1_40, kv1_41, kv8_41, su152:
  rear slot. Documentation only, no value changed.
- Sliver triangles (all on front-side faces of the outer surface, read the full front figure) [I]:
  kv85__turret_port tri 111 area 0.0216 height 0.006; su152__body3_port tri 66 area 0.0033 height 0.0021
  (corrected, was given as 0.0216); kv1_40__turret2_port tris 5 and 6 area 0.054 height 0.012 (were not listed).
  T-junction open edges (20..41 per cut file) as in the first-lot review; no ray leak found.

## su152 refit at the casemate traverse (ADDED (5), after the review)

The review found the plate hit first at the gun traverse limits (bone turret -6..+6, mdl): up to 534 rays at +6 /
gun 18, side shots at azimuth 70-80 past the mantlet edge. A window fit inside the mantlet at all poses does not
exist (the mantlet sits in front of the casemate face). Fix (ADDED (3), several volumes): five filler fins
fill_mantlet1..5 (su152__fill_mantlet1..5.vol, bone body, 0.15 thick, y -6.9 / -5.45 / -4 / -2.55 / -1.1, from the
plate front x 53.137 to the old body3 front, cut to body3_su.vol) split the port air into slots. Each reads the
body3 front figure 75 on every face, blast on; they fill only removed air, no overlap with body3 or the plate.
Ray check, fixed dump, 9 poses (traverse -6 / 0 / +6 x elevation -5 / 0 / 18), full sphere: 0 of 14850720 rays
reach the plate first. Rays entering the port slots between the fins always meet a fin (75), the casemate
front (75) or the gun next, never the plate (reviewer count 1377, none a gap). The side rays now meet a fin first
(fill_mantlet1 345 at +6, fill_mantlet5 166 at -6, 75 mm). fill_mantlet1 was re-cut after the re-review (convex
clip, no near-zero triangles; smallest now 5.2e-4, was 1.3e-5) and re-checked at the 9 poses.
su152.def:40 and su152.mdl now name the 9 poses; 5 fin lines and blocks added.

## Dump fault (ADDED (4)): re-run with holed volumes, gun 0 / min / max

My dump had the fault. Newly marked holed: turret of is2, kv1, kv2, kv85, m26_pershing, m26e4; body1 of the two
m26; body4 of jagdtiger. Re-run of the 6 affected models (old -> new, per pose): plate-first 0 -> 0, open pit
0 -> 0 everywhere. kv1 (reviewer figures): 396074 rays per pose reach the plate with no mantlet or turret in
front; the thinnest path is 40 mm in one piece (hull bottom), 76.1 mm in total; plate-first stays 0. Other 6: no holed
volume: unchanged.

## Not built

| def                          | why                                                                               |
|------------------------------|-----------------------------------------------------------------------------------|
| jagdtiger, jagdtiger_ger2    | ADDED (3) tries, 9 poses (gun_rot1 -10/0/+10 x gun_rot -7/0/15), none passed:     |
|                              | 1. port pieces in body4 (1 x 1 cells, then 4 x 4 separate slots 2.6 deep): every  |
|                              | cell fails; the mantlet sits 0.3..1.5 units in front of the casemate face, not in |
|                              | it, and at the traverse limits rays 55..89 deg off the face normal pass the gap.  |
|                              | 2. body4 is holed and hole_man (x 7..37, y -8.76..9.24, z 28..41) already opens   |
|                              | the casemate behind the mantlet, so a 0.1 box at x 8..8.6 needs no cut: 0         |
|                              | plate-first at all 9 poses, but 64..99 rays per traverse limit reach it through   |
|                              | incasemate (2 mm) only, with no mantlet and no body4; shrinking the top (z 41-1.5 |
|                              | to 36) left 1..99 per pose. Never written to the mod; real figure kept.           |
| pz6e_hun, pz6e_hun_vet       | turret1.vol is base game only; no base game copies (lesson 3)                     |
| pzkpfw756                    | plan row NONE                                                                     |

## Follow-ups (not touched)

_x / _xx files still use the old volumes: is2_x/_xx, kv1_x/_xx, kv1_41_x/_xx, kv2_x/_xx, kv85_x/_xx,
m26_pershing_x/_xx, m26e4_xx, sdkfz182b_x/_xx. The original .vol files stay in each folder for them.
Backups: E:/RobZ Realism/backups/mantlet/C/<rel>.

## su152 fin merge (final fix)

Order (final check FAIL 1 and 2): merge the five fins into su152__body3_port.vol as one closed shell, drop
fill_mantlet1..5. Done; not restored. Nothing run in the game, nothing committed.

- su152__body3_port.vol rebuilt (E:/arsenal-tmp/wave28/MANTL/build-C2/merge.js): body3_su.vol minus the comb cavity
  (plate slot x 52.5371..53.1371 over the whole window y -8.461..0.231 z 12..20.351, plus the six air slots between
  the fin bands from x 53.1371 forward), built in the body bone frame, written back in the body3 frame (the mdl
  matrix is a mirror, det -1, winding handled). Fin bands are solid parts of the same shell (a genus 5 shell: each
  fin is a bridge from the pit floor to the pit roof). Original body3_su vertices kept bit for bit.
- Sides: body3_su faces keep their side; pit walls and fin faces side 1 (front 75), fin outer faces side 3 (left
  75, from body3_su); back wall behind the plate side 5 (rear 0.1), as in the old port. Def body3 unchanged.
- Before: port 67 tris / 45 verts, 7 uncovered edges (T-junctions, tol 2e-4); fins 32 + 4 x 28 = 144 tris, fin1
  20 uncovered edges, fins 2-5 2 each at tol 1e-5. After: 352 tris, 168 verts, 528 edges, 0 open edges,
  0 non-manifold edges, 0 uncovered (edgecov tol 1e-5 and 2e-4), Euler -8 (genus 5), no zero-area or sliver
  triangle (min height 0.0102, min edge 0.036, min vertex distance 0.036), volume 3099.24.
  Inside test, 300000 points: 0 mismatches against body3_su minus cavity and 0 against old port + fins.
  Leak test (finleak.js): 3 odd of 168011 rays (old port: 2 of 167887; edge grazes within the 1e-4 merge).
- edgecov.js note: the reviewer copy counted collinear edges outside the edge span as gaps (213 on the new file);
  the build-C2 copy clips intervals to the edge. With the fix fin1 still shows its 20 edges.
- su152.def: fin comment + 5 fill_mantlet lines -> one dated comment (owner quote, Was: ...); line 40 count
  sentence updated with this run (was: the 14850720 / 1377 sentence). su152.mdl: fin comment + 5 blocks -> one
  dated comment; body3 comment phrase "with the fins below" updated (was kept in the text). CRLF 224 / 746, 0 bare
  LF, 0 apostrophes, ASCII.
- Moved (not deleted) to E:/RobZ Realism/backups/mantlet/C/su152-fins/: su152__fill_mantlet1..5.vol. Copies of
  su152.def, su152.mdl, su152__body3_port.vol before the merge: same folder, before-merge/.

Check: reviewer final.js copied to build-C2 (fresh dump with dumpc.js, holed fix), engine trace rules (ADDED 7, 8).

|yaw|gun|plate|odd|odd  |thin|pit air|pit |front weaker |crew lost|bore new|window|higher|lower|
|   |   |first|1st|befor|only|reached|open|(via mantlet)|(via man)|/ HEAD  |rays  |      |     |
|---|---|-----|---|-----|----|-------|----|-------------|---------|--------|------|------|-----|
| -6| -5|    0|  0|   91|   0|    115|   0| 0 (13167)   | 0 (470) | 170/245|  7360|     0| 5170|
| -6|  0|    0|  0|   88|   0|    150|   0| 0 (13167)   | 0 (470) | 170/245|  7305|     0| 5359|
| -6| 18|    0|  0|   87|   0|    368|   0| 0 (13167)   | 0 (470) | 221/296|  7146|     0| 5047|
|  0| -5|    0|  0|   70|   0|      2|   0| 0 (14739)   | 0 (470) | 170/245|  7221|     0| 6318|
|  0|  0|    0|  0|   74|   0|      2|   0| 0 (14739)   | 0 (470) | 170/245|  7308|     0| 6514|
|  0| 18|    0|  0|   69|   0|     77|   0| 0 (14739)   | 0 (470) | 221/296|  7046|     0| 6006|
|  6| -5|    0|  0|   97|   0|    118|   0| 0 (12813)   | 0 (470) | 170/245|  7359|     0| 5097|
|  6|  0|    0|  0|   87|   0|    151|   0| 0 (12813)   | 0 (470) | 170/245|  7305|     0| 5281|
|  6| 18|    0|  0|   97|   0|    394|   0| 0 (12813)   | 0 (470) | 221/296|  7147|     0| 4950|

- Window rays parallel to the gun axis: 0 higher than HEAD at every pose (was 632-1647 at +75). The rest read
  mantlet > body3 75 > plate 0.1 (HEAD + plate 0.1, counted equal) or, through a slot, mantlet > plate 0.1 >
  body3 0.1 (lower). Every pit-air ray meets body3 75 next. Plate blast 0 kept (su152.def plate line).
- Pass rule met at all 9 poses: plate first 0, open pit 0, thin-only 0, gun axis not above HEAD, front weaker
  not via the mantlet 0, crew lost not via the mantlet 0, blast 0 on the plate, merged vol closed.

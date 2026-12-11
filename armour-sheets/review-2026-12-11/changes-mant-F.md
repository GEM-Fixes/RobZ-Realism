# Mantlet build, group F (batches 14, 15) - 2026-12-11

Mod: robz realism mod 1.31.0. Nothing was run in the game. Nothing committed.
Backups: E:\RobZ Realism\backups\mantlet\F\<rel>. Scratch, scripts, logs: E:\arsenal-tmp\wave28\MANTL\build-F\.
Shape rows (one per piece): E:\arsenal-tmp\wave28\MANTL\build-F\shape-changes.tsv.
Sheets not drawn (owner 2026-12-11). The defs that still need a sheet are in build-F\sheets-owed.txt.

## Method

- Cut: the wall behind the mantlet gets a pit cut. The new file is <prefix>__<vol>.vol and the mdl points to it.
  The old file stays.
- Window fit (scr\fit.js): the window is sized so that, seen along the gun, the mantlet hull covers it with an
  inset at every elevation. The pit floor sits capGap below the shallowest wall surface.
- Single plate: plate_mantlet 0.1 with {able {blast 0}}, or turret_rotor 44.3 for the ROTOR units.
- Several volumes (BUILD.md ADDED (3)), for the units skipped before:
  - the window is split into a 6 x 6 cell grid
  - cells that any ray reaches first become fill_mantletN fillers; they read the real front figure on every face,
    with first tag "fill_plate" (no armour area)
  - the other cells are merged into plate_mantlet, plate_mantlet2 and so on; each is 0.1 with blast off
  - two tries per unit
- Holed walls: a plate inside a holed cut volume also gets {able {holed}}, so the hole volumes skip it just as
  they skip the wall it replaces. The hole volumes are not changed, so crew hit counts stay the same [I].
- Bone (deviation from decision 1): the plates sit on the turret bone, or the body bone for casemates, not on the
  elevating bone. ADDED (1) allows this when the cut covers only the area the mantlet covers at every elevation.
  The fit and the ray checks below show that.
- Ray check (FASTER.md):
  - targets: plate faces on a 12 x 12 grid plus corners, the cut rim and the hatch boxes
  - directions: 2600 over the whole sphere
  - poses: gun at 0 / min / max; the reviewer adds 3 elevations between
  - rear and side-rear directions are not checked separately
- Casemates (ADDED (5)): checked again on the mod files as written. The check uses traverse min / 0 / max x
  elevation min / 0 / max (9 poses, scr\livecheck.js), and the poses are named in a def comment.
- Second check: the reviewer checker (copy of MANTB\review) at 0 / min / max plus 3 between.
- No armorview, no avdiff and no PNG look (owner speed order).
- defcheck on the whole mod: 2 findings, both old flashlight findings outside this group.
- Volume-name text check (scr\volcheck.js): every def volume is in its mdl and every Polyhedron file exists.
  The only flags were there before: gun_breech has no mdl volume (m4a3e8_fury, m36, m4a3_105), and m36 / m4a3_105
  read base game vols (mantlet, tracks, shields) that are not in the mod.

## Checker fault (BUILD.md ADDED (4)): old counts = new counts

- The reviewer dump.js here had the one-line {able {holed}} fault. Every reviewer run was already given the holed
  volumes by hand (HOLED=jagdpanther body2; m36b1 turret1,body1; m4a3e8 turret).
- I re-dumped with the brace-matched parser from build-A:
  - 8 of 9 units: holed and blast flags are the same as before
  - jagdpanther: differs only because its holed line sits in jagdpanther_body.inc, read through (include ...),
    which neither dump version follows; the hand list covered it
- m4a3e8 reviewer re-run with the fixed dump and no hand list: 0 plate-first, pit open 0 at all 6 poses (same).
- The builder ray tool (scr\raytestF.js) never used dump.js. Its holed lists match a brace-matched scan of the
  defs (scr\holedscan.js).

## Review fixes (review-mant-F.md, F1 to F7, W1)

The judge is the reviewer's full-sphere checkF.js with the fixed dump (2600 directions, 60 targets, 200 pit points).
Counts are summed over the poses (turrets 6, casemates 9). Old = the reviewer's run on the built files.

| unit (defs)            | try after the review | plate-first | weak         | pit open  | axis up | result   |
|------------------------|----------------------|-------------|--------------|-----------|---------|----------|
| m4sherman, m4a2        | fill pit, window 0.7 | 0 -> 0      | 2798 -> 1527 | 1000 -> 0 | 44.3    | restored |
| m4a1, m4a1_eng         | same                 | 0 -> 0      | 200 -> 426   | 2 -> 0    | 44.3    | restored |
| m4a3e8_fury            | none (2 tries used)  | 25          | 21965        | 3971      | 167.6   | restored |
| m4a3_105               | none (2 tries used)  | 8402        | 0            | 54        | 165.4   | restored |
| m36, m36_vet           | none (2 tries used)  | 1868        | 10016        | 856       | 63.4    | restored |
| jagdpanzer_iv_l48, _ss | none (2 tries used)  | 0           | 200201       | 70736     | 75.1    | restored |
| m36b1 (W1)             | plate holed removed  | 17952 -> 0  | 0 -> 0       | 0 -> 0    | 0.1     | built    |

The rotor try also set the cut walls to the bottom slot.
Why the rotor and filler builds cannot pass (all try-e counts from build-F\rv\logs\):
- Gun axis: the turret front (69.2 on the Shermans) stays round the window, so rays that cross it at the window edge
  then pass the rotor or filler too. The total goes up by the full rotor or filler figure. A cut wall that reads
  the bottom slot does not help, because those rays enter the piece through its top or bottom face.
- Weak paths: with the pit filled, the rotor (real 44.3) is the outer face where the turret front (69.2) was. Rays
  from below the hull and from the sides at +15 and -10 reach it with no mantlet in front, so they read less.
- Fillers stack their front figure on the floor of the cut behind them (F1). The cells try does not change that.
Restore: mdl and def byte copies from the backups (18 files, checked equal). 41 new vol files moved out of the mod
to E:\arsenal-tmp\wave28\MANTL\build-F\restored\<rel> (not deleted). Staged try-e vols stay in build-F\stage.
Restored shape rows: build-F\shape-changes-restored.tsv. Their defs left sheets-owed.txt.

## Built units (after the review)

| unit (defs)                      | treatment       | cut volume | plate pieces                | front | holed |
|----------------------------------|-----------------|------------|-----------------------------|-------|-------|
| hetzer, hetzer_ss, flammpz38     | PORT            | body3      | plate_mantlet 0.1           | 53    | no    |
| jagdpanther, _ss, _vet           | PORT            | body2      | plate_mantlet 0.1           | 80    | no    |
| m36b1                            | FULL            | turret2    | plate_mantlet 0.1           | 31.7  | no    |
| m4a2_76w                         | PORT            | turret2    | plate_mantlet 0.1           | 56.4  | no    |
| m4a3e8                           | PORT            | turret2    | plate_mantlet 0.1           | 83.8  | no    |

The reviewer passed all of these except m36b1, which had warning W1. m36b1 now passes: 0 plate-first, 0 thin-only,
0 weak and 0 pit open. The gun axis rises by 0.1 at most, which is the plate itself.

Value change: the jagdpanther mantlet is 120 -> 94.7 (cast: nominal 100 mm x 0.9466), in jagdpanther_body.inc
and jagdpanther_vet.def. It follows the plan row and the DB source [V]. The GoH material could not be read at the
plate level, so cast is taken from the plan [I]. Brummbar is not in this group and was not touched.

## Not built

- m4sherman, m4a2, m4a1, m4a1_eng (ROTOR): built, then restored after the review (table above).
- m4a3e8_fury, m4a3_105, m36, m36_vet, jagdpanzer_iv_l48, _l48_ss: built with cells, then restored (table above).
- m10wolverine, _42, _eng, m4a3e2_jumbo, m4a3e2_jumbo_76, _76_vet (coordinator Q2: leave as they are):
  - Every path behind the mantlet lies in a hole span.
  - Holed pieces are never reached (m10: 0 of 3244800 rays).
  - Changing the holes would change crew hits.
- jagdpanzer_iv, _ss, _vet: body5.vol comes from the base game (rule 3). Not built, no copy.
- ho-i: the reversed turret frame has the mantlet inside the turret volume and the builder cannot cut it. Listed.
- NONE rows (no plate, no value change): hummel, m12gmc, m12gmc_vet, m3grant, m4a3_75, m4a3_zippo, m4a3c, m4a4,
  m4a4_firefly, m4a4_firefly_elite_gun, m4a4_firefly_tulip, m4a4_firefly_vet, m4a4_tulip.

## Shared files outside the group rows

- hetzer_body.inc is read by hetzer.def and hetzer_ss.def. hetzer_ger2 has its own mdl and plate and was not
  touched.
- jagdpanther_body.inc is also read by the x/jagdpanther_xx def, so the wreck reads 94.7 for the mantlet.

## Wreck folders keep the uncut turret (x follow-ups, not edited)

hetzer_x/xx, jagdpanther_x/xx, m36_x/xx (m36b1), m4a3e8_x/xx. No wreck folder was found for m4a2_76w.

## Questions

1. Rotor and filler units: they need a builder that cuts the turret front only behind the plate cells, and keeps
   the front figure on the faces that rays reach without the mantlet. Build that later, or leave these units?

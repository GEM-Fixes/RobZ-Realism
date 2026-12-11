# Mantlet build, group B (batch 08), 2026-12-11

Mod: `E:\RobZ Realism\robz realism mod 1.31.0`. Backups: `E:\RobZ Realism\backups\mantlet\B\`.
Scratch: `E:\arsenal-tmp\wave28\MANTL\build-B\` (shape-changes.tsv, sheets-owed.txt, review\out\*-B.json).
Nothing was run in the game. Nothing committed. Sheets not drawn (owner 2026-12-11, FASTER.md).
The defs that need a sheet are in sheets-owed.txt.

## Units

| unit (defs)                  | treatment | result         | mantlet old -> new                    | blast off |
|-------------------------------|-----------|----------------|---------------------------------------|-----------|
| chi-ri, chi-ri_2              | FULL      | built          | 100 -> 75.0, rolled [I]               | yes       |
| elefant, elefant_ger2         | NONE      | restored       | 123.3 -> 105.9, cast 110 x 0.9626 [V] | -         |
| ho-ri, ho-ri_1                | NONE      | value only     | 250 -> 125.0, rolled [I]              | -         |
| is1, is1_guard                | PORT      | built (retry)  | 100 kept                              | yes       |
| is122, is122_guard            | PORT      | built (retry)  | 100 kept                              | yes       |
| brummbar                      | PORT      | built (retry)  | 250 kept                              | yes       |
| centurion                     | -         | not built      | 200 (base game files)                 | -         |
| black prince, brummbar_early  | -         | not touched    | -                                     | -         |

- chi-ri: turret.vol cut behind the whole mantlet window (y -3.3337..6.0209 z 3.3828..15.4958, turret bone),
  plate_mantlet.vol (turret bone) fills the pit floor. Own mantlet thickness and armor_mantlet both 75.0.
- elefant: geometry RESTORED after the second review (body4.vol and elefant.mdl back to the pre-build files,
  plate_mantlet.vol moved to backups\mantlet\B\retired-2026-12-11, plate lines out of both defs). Values stay:
  mantlet and gun_rot1 collar 105.9. Why: no hole layout met both rules (see "Second review fixes").
- is1 family (group H method): pit cut written to new files is1__port_turret.vol and is122__port_turret.vol,
  the turret repointed in each mdl; is1\turret.vol is untouched. plate_mantlet core (0.1) and plate_ring
  (0.1 front, 94.7 elsewhere after the second review) on the mantlet bone: is122 gun_rot; is1 turret (the
  IS-1 mantlet sits on the turret bone, it does not elevate). is1 hole_man: trimmed in the first build,
  back to the original Box 30.0 at x 15.0 after the second review. is122 cap of the cut moved inside the
  mantlet (second review).
- brummbar (group E method): body6 cut only where its front lies inside the ball with 0.2 margin at all 9
  poses; closed box plate 0.4 deep at x 33.4295..33.8295 (body bone). Mantlet 250 kept.
- Cast check: no value changed in the retry; plate_ring reads the turret figure 94.7 (cast) as the turret.

## Checker fault (BUILD.md ADDED 4) and recheck

The dump read `{able {holed}}` only on one line: holed was missed on chi-ri turret, elefant body4, is1 turret
and brummbar body2/4/6. Fixed in review\dump-B.js (brace-matched blocks, copied from build-A), every unit
re-dumped and rechecked. Old counts (faulty dump) and new counts (fixed dump): 0 plate-first, 0 gaps at every
pose for chi-ri x2, elefant x2 (geometry as first built), so no unit changed result by the fault.

## Ray check (FASTER.md targeted check, review-B.js --front, fixed dump)

Directions: front hemisphere, azimuth -75..75 deg about the gun axis, elevation -20..75 deg, 5 deg steps, plus
straight from above, below and both sides. Rear directions are not checked. Targets: grid on every plate face.
Limited traverse (ADDED 5): traverse min / 0 / max x elevation min / 0 / max.

| def                 | poses                          | plate-first | gaps | other                                   |
|---------------------|--------------------------------|-------------|------|-----------------------------------------|
| chi-ri, chi-ri_2    | gun 0 / -7 / 15                | 0           | 0    | 5 plate cells outside silhouette at -7  |
| is1, is1_guard      | gun 0 / -20 / 5                | 0           | 0    | first build; see second review below    |
| is122, is122_guard  | gun 0 / -4 / 23                | 0           | 0    | first build; see second review below    |
| brummbar            | 9: trav -10/0/10 x gun -30/0/8 | 0           | 0    | fine 10313 dirs, 10 poses: 0            |

- elefant: built and checked in the first build and rework, restored after the second review (no plate).
- brummbar: pit-floor triangles behind the plate read the body6 rear slot; only reachable through the plate.

## Second review fixes (2026-12-11, judge = review-B scripts, copied to build-B\judge, fixed dump)

Gun-axis total = sum over the axis grid (compare3.js), before the build -> now. Logs: build-B\judge\final\.

| def                 | pose    | before -> first build | now (after fix) | rest                                     |
|---------------------|---------|-----------------------|-----------------|------------------------------------------|
| is1, is1_guard      | 0       | 630814 -> 845355      | 630897 (+0.1s)  | weaker 0, first changed 0, thin 0        |
|                     | -20     | 682536 -> 787884      | 682617          | 0.1 faces reached bare: 0 (full sphere)  |
|                     | 5       | 701186 -> 892523      | 701269          | crew 2114 / 652288 gain, 0 lose, 0 open  |
| is122, is122_guard  | 0       | 801031 -> 851868      | 801163 (+0.1s)  | weaker 0, axis first changed 0, thin 0   |
|                     | -4      | 858842 -> 909680      | 858974          | front first changed 3 (at 0), all gain   |
|                     | 23      | 777868 -> 830986      | 778010          | crew 6008 / 652288 gain, 0 lose, 0 open  |
| elefant x2          | 9 poses | 1473867 -> 1585379    | restored        | geometry = pre-build files               |

review-N.js full sphere (is units): 0 plate-first, 0 plate before mantlet and turret, 0 pit open at every pose.
- is1: hole_man back to Box 30.0 at x 15.0 (whole convex box, no notch, ADDED 6); plate_ring front, top and
  bottom 0.1, left, right and rear 94.7, blast off. The axis meets the ring top at elevation -20.
- is122: is122__port_turret.vol cap of the cut x 33.61 -> 29.60 (world 46.61 -> 42.60): over the plug window
  the mantlet back lies at most at 40.17 and its front at least at 43.76 for gun -4..23. plate_ring front 0.1,
  other faces 94.7, blast off.
- elefant, one try: pit floor side bytes 26 / 27 6 -> 1, plus five box hole pieces (four round the window
  from x -2.65, one behind the plate floor from x -3.2, all to x -23). shield1-only 0 at 9 poses, but the
  axis total stayed above before (e.g. 0/0: +61800 on 309 rays) and 8..30 front rays per pose got weaker
  without the mantlet. The rays that read body4 at the hole end cross the hole back plane at the same points as
  the rays that pass only shield1, so one hole layout cannot drop body4 for the first and keep it for the
  second. A full second cylinder gives the axis total = before + 0.1, but 4408..12469 shield1-only rays per
  pose. Restored per order; a gun-port path through body4 200 needs a coordinator / owner call.

## Restored, tries (earlier lot)

| unit     | try 1                            | try 2                    | retry 2026-12-11                    |
|----------|----------------------------------|--------------------------|-------------------------------------|
| is122    | gun 23: 1997 exposed, 4129 gaps  | 28, then 2, then 0 coarse| H method + inside window: pass      |
| brummbar | 9 exposed at every pose          | thinner plate: open mesh | E method (inside 0.2): pass         |

## Other checks
- defcheck: no finding on any group B unit. Names: plate_mantlet / plate_ring def 1 = mdl 1 on all 9 defs;
  every new vol file exists.
- Full-sphere review.js (ADDED 6), fixed dump, fresh re-dump from the mod, 10313 dirs: 0 plate-first, 0 open
  pit rays at every pose. Poses: gun 0 / min / max + 3 between; elefant x2 and brummbar also traverse
  min / max at gun 0 / min / max (12 poses). Logs: build-B\review\full6\.
  (That run was before the second review; the is units were re-judged after it, see above.)
- Holes: is1 and elefant hole_man are back to their original blocks; no hole piece was added in the mod.
- Comments are dated 2026-12-11, quote the owner, no apostrophes, end with "Was: <old>".
- Review fixes: chi-ri.mdl window text no longer NaN. elefant.mdl is the pre-build file again.

## x follow-up (wreck folders keep the uncut parts; not edited)
- chi-ri_xx: turret_live.vol, mantlet.vol.
- ho-ri_xx, ho-ri_1_xx: def armor_mantlet still 250.

## Open
- elefant: no plate behind the mantlet. Choice for the coordinator / owner: accept the casemate front 200 on
  about 330..780 gun-axis rays per pose (the pit kept closed), or leave it without a plate (now).
- is122: 3 front-hemisphere rays at gun 0 now hit the turret cap side before the mantlet (stronger, not weaker).
- centurion: turret.vol / mantlet.vol are base game files; mantlet 200 -> 152.4 waits for the owner.

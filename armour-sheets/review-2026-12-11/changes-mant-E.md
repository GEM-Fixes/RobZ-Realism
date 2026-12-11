# Mantlet build, group E (batch 13) - 2026-12-11

Owner: "Do as you think best for all the mantlet changes. Just make sure none of the 0.1 backing turret
dummy plates are exposed to blasts or hits by themselves". Brummbar: "brumbar at 250".

Nothing was run in the game. Nothing committed. No value changed (all rows value_change = no).
Backups: E:/RobZ Realism/backups/mantlet/E/<path in the mod>. Scratch and stage: E:/arsenal-tmp/wave28/MANTL/build-E.
Shape table: E:/arsenal-tmp/wave28/MANTL/build-E/shape-changes.tsv.

## Built units

def                  kind   mantlet        plate (bone, comp)  tags
-------------------  -----  -------------  ------------------  ----------------------
chi-he               FULL   50 -> 50       0.1 (turret, turret)  [V] geometry
chi-nu               FULL   50 -> 50       0.1 (turret, turret)  [V] geometry
chi-to               FULL   75 -> 75       0.1 (turret, turret)  [V] geometry
chi-to_2             FULL   75 -> 75       0.1 (turret, turret)  [V] same mdl as chi-to
toldi1               FULL   13 -> 13       0.1 (turret, turret)  [V] geometry
toldi1_rocket        FULL   13 -> 13       0.1 (turret, turret)  [V] geometry
toldi2               FULL   33 -> 33       0.1 (turret, turret)  [V] geometry
achilles             PORT   50.2 -> 50.2   0.1 (turret, turret)  [I] box size, [V] geometry
achilles_elite_gun   PORT   50.2 -> 50.2   0.1 (turret, turret)  [I] box size, [V] same mdl as achilles
brummbar_early       PORT   250 -> 250     0.1 (body, body)    [I] box size and component body, [V] geometry
cometa34             PORT   102 -> 102     0.1 (turret, turret)  [I] filler and box size, [V] geometry
cometa34_elite_gun   PORT   102 -> 102     0.1 (turret, turret)  [I] filler and box size, [V] same mdl as cometa34

All built units: [T] needs an in-game hit test (mantlet pierced -> turret damage; blast near the front -> none).

## Ray check per unit

Builder check: 10313 directions (2600 for the units reworked after the checker), targets on a grid inside
the plate, gun at 0 / min / max.
Per elevation: angle:exposed/realfirst/newgap. exposed = reach the 0.1 plate without passing the mantlet or
a real plate first (must be 0); realfirst = pass a hull or turret plate (real value) first; newgap = interior
points reached without meeting turret, plate or mantlet, after minus before (must be 0).

def                  rays       elev:exposed/realfirst/newgap
-------------------  ---------  ------------------------------
chi-he               280800     0:0/0/0 -10:0/0/0 12:0/0/0
chi-nu               1113804    0:0/0/0 -18:0/0/0 10:0/0/0
chi-to               280800     0:0/0/0 -8:0/0/0 20:0/0/0
chi-to_2             280800     0:0/0/0 -8:0/0/0 20:0/0/0 (= chi-to)
toldi1               3341412    0:0/0/0 -10:0/0/0 10:0/0/0
toldi1_rocket        3341412    0:0/0/0 -10:0/0/0 10:0/0/0
toldi2               3341412    0:0/0/0 -10:0/0/0 10:0/0/0
achilles             842400     0:0/0/0 -10:0/762/0 15:0/335/0
achilles_elite_gun   842400     0:0/0/0 -10:0/762/0 15:0/335/0 (= achilles)
brummbar_early       842400     0:0/0/0 -5:0/0/0 35:0/0/0
cometa34             842400     0:0/0/-3883 -10:0/0/-4013 15:0/0/-4410
cometa34_elite_gun   842400     0:0/0/-3883 -10:0/0/-4013 15:0/0/-4410 (= cometa34)

## Reviewer checker (review.js with the fixed dump, 10313 directions, gun at the poses listed)

Pass = 0 plate-first rays and 0 open pit rays at every pose. realfirst = plate reached after a real plate only.
margin = least distance (mm) from the plate edge to the mantlet outline along the gun axis.

def                  poses (deg)                             first    realfirst  pit       margin    pass
-------------------  --------------------------------------  -----    ---------  --------  --------  ----
chi-he               0 -10 12 -4.5 1 6.5                     0        0          0         20        yes
chi-nu               0 -10 12 -4.5 1 6.5                     0        0          0         25        yes
chi-to               0 -8 20 -1 6 13                         0        0          0         25        yes
chi-to_2             0 -8 20 -1 6 13                         0        0          0         25        yes
toldi1               0 -10 10 -5 0 5                         0        0          0         25        yes
toldi1_rocket        0 -10 10 -5 0 5                         0        0          0         25        yes
toldi2               0 -10 10 -5 0 5                         0        0          0         25        yes
achilles             0 -10 15                                2        4382       0         62.5      NO
achilles_elite_gun   0 -10 15                                2        4382       0         62.5      NO
brummbar_early       0 -5 35 5 15 25                         0        0          0         167.5     yes
cometa34             0 -10 15                                1        5          0         32.5      NO
cometa34_elite_gun   0 -10 15                                5        9          0         32.5      NO

## Per unit

- chi-he (FULL): had a 0.6 box plate_mantlet the rays did not reach first (turret front ahead of it); box replaced
  by the cut-out plate, frame pitched 12.4 deg, blast off added. Window kept below z -2.6 (frame): above it the
  turret front stood ahead of the mantlet and the reviewer checker found an open pit (about 4100 of 28600 rays).
cut tank_medium/chi-he/turret.vol from x 9.72 (frame pitched 12.4 deg); plate plate_mantlet.vol x 9.72..10.32 y
    -2.17..5.84 z -8.59..-0.32.
  x follow-up: x/chi-he_xx/chi-he_xx.mdl: own vols, no plate; nothing to do for a wreck.
- chi-nu (FULL): frame pitched 15.3 deg to the sloped front; window = mantlet face common to -18 / 0 / 10 deg, inset
  0.5.
cut tank_medium/chi-nu/turret.vol from x 17.45 (frame pitched 15.3 deg); plate plate_mantlet.vol x 17.45..18.05 y
    -4.30..4.90 z 1.93..11.07.
  x follow-up: x/chi-nu_xx/chi-nu_xx.mdl: own vols, no plate.
- chi-to (FULL): frame pitched 16 deg; window kept above z -3.2 (frame) after the reviewer checker: at -8 deg the
  plate bottom row stood outside the mantlet outline along the gun axis (behind the turret front 75); chi-to.mdl and
  turret.vol shared with chi-to_2 (same step).
cut tank_medium/chi-to/turret.vol from x 18.91 (frame pitched 16 deg); plate plate_mantlet.vol x 18.91..19.51 y
    -4.20..5.38 z 2.14..12.72.
  x follow-up: x/chi-to_xx/chi-to_xx.mdl: own vols, no plate.
- chi-to_2 (FULL): same chi-to.mdl, turret.vol and plate_mantlet.vol as chi-to; def line added.
cut tank_medium/chi-to/turret.vol from x 18.91 (frame pitched 16 deg); plate plate_mantlet.vol x 18.91..19.51 y
    -4.20..5.38 z 2.14..12.72.
  x follow-up: as chi-to.
- toldi1 (FULL): mantlet on its own bone (-10 / 10); window kept above z 1.5: below that the turret front is
  chamfered back and the mantlet leaves a side gap (600-ray trial without the limit: 658 exposed).
  cut tank_light/toldi1/turret.vol from x 14.40; plate plate_mantlet.vol x 14.40..15.00 y -5.30..8.28 z 1.50..7.69.
  x follow-up: x/toldi1_x/toldi1_x.mdl: own vols, no plate.
- toldi1_rocket (FULL): own mdl, shares toldi1/turret.vol and plate_mantlet.vol with toldi1 (same step).
  cut tank_light/toldi1/turret.vol from x 14.40; plate plate_mantlet.vol x 14.40..15.00 y -5.30..8.28 z 1.50..7.69.
  x follow-up: x/toldi1_x/toldi1_rocket_x.mdl: own vols, no plate.
- toldi2 (FULL): own folder; same geometry as toldi1 (window above z 1.5).
  cut tank_light/toldi2/turret.vol from x 14.40; plate plate_mantlet.vol x 14.40..15.00 y -5.30..8.28 z 1.50..7.69.
  x follow-up: x/toldi2_xx/toldi2_xx.mdl: own vols, no plate.
- achilles (PORT): box 16.0 x 8.6 units (first build 17.6 wide: 2 side rays reached the plate first at 15 deg in the
  reviewer checker) centred on the gun axis (y -0.07 z 3.99), 50 % of the face; pit 4 units deep (capGap 4): the
  front slopes back under the mantlet and grazing rays under the raised mantlet reached a shallow pit (trials capGap
  0.3 / 2: 7 / 4 leaks at 15 deg). turret1 (gun housing, front 57.15) still stands ahead of the box top above z
  5.55. Fix F1 (re-review with the fixed dump: 380458 / 362006 / 391680 plate-first and 5863 / 5778 / 5928 open pit
  rays at 0 / -10 / 15, the open-top holes hole_man and hole_ot_tur spanned the plate and the pit): hole_man cut
  back to x 5.0..15.8; hole_ot_tur cut into 5 pieces (hole_ot_tur .. hole_ot_tur5, overlap 0.2; fix F4 rebuilt them
  as clean convex pieces: old hole planes + axis cuts, closed (was a 2.6e-7 face and slivers); fix F7 also keeps
  every piece 0.06 inside the turret wall and sloped front planes (hole_ot_tur2 began 0.003 outside the front face
  and one crew ray lost the turret front 57.15), least triangle height 0.08; the engine takes one span per volume so
  a notched single hole would still span the notch) that leave the turret round the plate and pit solid. Now 0 / 0 /
  0 plate-first and 0 open pit at 0 / -10 / 15. Crew rays from above (182400 into inbody, inbody1, inturret, engine
  hole rule): open 10172 -> 10163 (9 steep rays now meet the turret front wall just above the gun window); first-hit
  changes are 1086 plate_mantlet -> turret and 430 hull / gun / mantlet -> turret (rays that passed the see-through
  front wall round the gun before). After F4 the same: open 10172 -> 10163, 0 plate-first, 0 open pit, 0 / 4375 /
  2099 rays reach the plate past turret1 or the gun only. F2 (accepted by the review, 2026-12-11): about 400000 rays
  per pose reach the plate past only the turret top 0.1 (the open-top figure); the turret part is hit first on every
  such ray and that path existed before the build (as lvt4 / m8); said in both def comments. Review round 4 (F7 /
  F8, odd crossing count = no hit from now on): hole pieces kept 0.06 inside the turret walls; turret.vol
  T-junctions repaired (76 -> 90 triangles, same solid); crew rays (615600, against the pre-build scene, odd rule):
  open 25237 -> 23801, 0 rays newly open, every first-hit change is a gain to turret; the hole_man F1 comment has
  the owner quote.
  cut tank_medium/achilles/turret.vol from x 16.28; plate plate_mantlet.vol x 16.28..16.88 y -8.07..7.93 z -0.31..8.29.
  x follow-up: x/achilles_x, x/achilles_xx: own vols, no plate.
- achilles_elite_gun (PORT): same achilles.mdl and vols as achilles; def line added.
  cut tank_medium/achilles/turret.vol from x 16.28; plate plate_mantlet.vol x 16.28..16.88 y -8.07..7.93 z -0.31..8.29.
  x follow-up: as achilles.
- brummbar_early (PORT): ball mantlet (sphere r 7.49, body bone) stays 250 (owner: brumbar at 250); plate behind it
  in body2 (front 100), component body [I]; box 4.4 x 5.5 units (220 x 275 mm): only where the body2 front lies
  inside the ball with 0.2 margin, so the ball plugs the cut (first build 9.5 x 7.12 left an open pit: about 100000
  of 546000 rays). The rest of the face behind the ball keeps body2 front 100.
cut tank_medium/brummbar_early/body2.vol from x 22.73; plate plate_mantlet.vol x 22.73..23.33 y -4.67..-0.27 z
    12.86..18.36.
  x follow-up: x/brummbar_early_xx/brummbar_xx.mdl: own vols, no plate.
- cometa34 (PORT): gap filler (fixes F3 / F6: now joined onto the flat turret front so turret.vol is ONE closed
  shell, every filler face side front 102; a second shell inside turret.vol overlapped the first and gave 5
  crossings, read by the engine as ray start inside, on 81 of 302575 reviewer crew rays; it was the separate volume
  mantlet_fill, which reached 180 mm past the mantlet on each side in front of the uncut turret front and read 102 +
  102 on 459 of 2501 gun-axis paths): a ring x 10.30..13.40 (from just behind the turret front to inside the
  mantlet) y -12.78..12.38 (between the cheek inner faces; was -16.18..15.78) z -3.95..5.17 less the tunnel y
  -9.63..9.31 z -3.26..4.09 straight behind the mantlet over the plate, so the filler closes the 1.9-unit slot above
  and beside the mantlet and never stands in front of the plate; plate box 0.6 x 18.9 x 7.3 units at x 9.51..10.11
  (window y -9.63..9.31 z -3.26..4.09). hole_man (gun opening, x -2..18) cut back to x -2.0..9.6 and fitted to the
  gun window (y -9.63..9.31 z -3.26..4.09; F1 had x -2.0..9.2, which left 0.31 of turret behind the plate and read
  102 -> 127.5 on 416 gun-axis paths). Gun-axis paths (2501, reviewer grid, against the pre-build scene): 0 higher
  (416 read mantlet + 0.1 = 102.1 where 102 before), 70 lower (204 -> 102.1, window rim rows: the gun window is
  wider than the old hole box). Review after F3 (fixed dump, full sphere, both defs): 0 plate-first, 0 open pit (of
  2191800), 0 thin rays at 0 / -10 / 15, least margin 32.5. Review round 4 (F6, odd rule): crew rays 615600 against
  the pre-build scene: open 17 -> 0, 0 newly open, every first-hit change goes to turret; gun axis 0 higher (apart
  from +0.1). Earlier crew rays from above 182400: 0 open before and after (against the F1 scene with the separate
  filler: 3427 first-hit renames, mantlet_fill -> turret / turret1..3 / body3 / mantlet, no ray opened). Tries: A
  narrow lid (exposed 15448 at 0), B wide lid (leaks 339 / 888 / 449 through the side slot), C ring to x 12.6 (83
  rays over the depressed mantlet into the tunnel at -10), D ring to x 13.4 + hole_man cut: 0 at 0 / -10 / 15.
  cut tank_medium/cometa34/turret.vol from x 9.51; plate plate_mantlet.vol x 9.51..10.11 y -9.63..9.31 z -3.26..4.09.
  x follow-up: x/cometa34_x, x/cometa34_xx: own mdl, uncut turret, no plate.
- cometa34_elite_gun (PORT): same mdl, vols and filler as cometa34; def lines the same.
  cut tank_medium/cometa34/turret.vol from x 9.51; plate plate_mantlet.vol x 9.51..10.11 y -9.63..9.31 z -3.26..4.09.
  x follow-up: as cometa34.

## Not built

- grant_m3, grant_m3r, wespe, wespe_ger2: treatment NONE in the plan; nothing to do.
- cometa34, cometa34_elite_gun: built after all (BUILD.md ADDED (3), several volumes): see their rows above.

## Checker fault and fix F1 (BUILD.md ADDED (4))

- My review/dump.js was the faulty copy: it read {able {holed}} only on one-line volume lines. Replaced with the
  brace-matched block of build-A/review/dump.js (old copy kept as review/dump.js.faulty). The 10 earlier units were
  re-checked by the group E reviewer: 8 pass unchanged; achilles x2 failed (counts in the achilles row) and are
  fixed by the hole split (F1). The comets were checked with the fixed dump only.
- Builder ray test (raytest2.js) now also takes job.holed, job.holeTrim, job.real and job.sealReal (the comet filler
  counts as a real plate). Comet counts, builder test at 0 / -10 / 15 deg: first build before (3) 218 and 102 of
  88200; now 0 / 0 / 0 exposed of 280800 per angle. Reviewer checker: see the table above.
- Crew rays from above (review/crew2.js, after build-G/review/crew.js with the engine hole rule) were recorded before
  and after each hole change: achilles open 10172 -> 10163 of 182400, cometa34 0 -> 0, no change.

## Rules from BUILD.md (ADDED 2026-12-11 and (2)) as applied

- Plate bone: every plate is on the turret bone (body for brummbar_early) with the cut limited to the face the
  mantlet covers at every elevation (the second option of the first ADDED section). The reviewer checker reads
  0 plate-first and 0 open pit at 0 / min / max and 3 elevations between for every built unit, so they were not
  rebuilt under the elevating bone. Toldi: mantlet on its own bone (limits -10 / 10).
- hole_man (chi-he, chi-nu, chi-to) and hole_tur / hole_ot_ring (achilles) are in the checker scene with their hole
  spans and let no ray reach the plate first. Changed: achilles hole_man and hole_ot_tur (fix F1), cometa34 hole_man.
- No base game file copied: every cut vol was already in the mod. No value changed, so no cast check was needed.
- Reworked after the checker (two tries at most): chi-to and chi-to_2 (plate row outside the mantlet outline at
  -8 deg), chi-he (open pit at the top), achilles and achilles_elite_gun (2 side rays at 15 deg), brummbar_early
  (open pit, about 100000 of 546000 rays). All pass on the second build.
- Wreck folders keep the uncut turret: x follow-ups listed per unit above, nothing edited.

## Shared files outside the group

None: chi-to.mdl / turret.vol (chi-to, chi-to_2), toldi1/turret.vol (toldi1, toldi1_rocket) and
achilles.mdl / turret.vol / hole vols (achilles, achilles_elite_gun) and cometa34.mdl / turret.vol (cometa34,
  cometa34_elite_gun; mantlet_fill.vol removed by fix F3) are used only by these group E defs.

## Sheets and checks

- Sheets not looked at (owner 2026-12-11): the after run already going drew them; no PNG look, no avdiff. Defs owed a
  check are in build-E/sheets-owed.txt.
- The full-sphere checker above was already run before the speed order; it covers the targeted check (front
  hemisphere, plate faces, pit rim, hatch boxes) and the rear. Rear directions read 0 as well.
- Text check: every plate_mantlet def line has {able {blast 0}}, its mdl block and vol file exist, CRLF kept.
  gun_breech (and gun / gun2 on toldi1_rocket / chi-he) are def names with no mdl volume: as before, not mantlet work.
- defcheck (as64) on the mod: 2 findings, both LAMP_GLASS_BONE_MISSING in flashlight.def; none in group E defs.

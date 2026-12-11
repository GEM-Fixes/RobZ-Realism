# Mantlet build group B: independent alignment review (2026-12-11)

Scope: chi-ri, chi-ri_2 (FULL), elefant, elefant_ger2 (PORT), ho-ri, ho-ri_1 (NONE). The is1 / is122 / brummbar
retry was not reviewed (builder still working on it). Read only on the mod. Nothing was run in the game.
Checker: first-lot reviewer scripts copied to `E:\arsenal-tmp\wave28\MANTL\review-B\`, own config (not the
builder's review-B.js): `dump-R.js` (old wall .vol from the group B backups), `review-R.js` (poses = elevation
{0, min, max} x traverse {0, min, max}), `weak.js`, `shield.js`, `newtri.js`, `volchk.js`, `tjunc.js`, `hori.js`.
Results: `review-B\out\<unit>-R.json`, `run-*.log`, `weak-*.log`.

## Result

| unit         | 1 rays | 2 def text | 3 values | 4 hygiene | 5 restore | overall               |
|--------------|--------|------------|----------|-----------|-----------|-----------------------|
| chi-ri       | PASS   | PASS       | PASS     | FAIL (a)  | n/a       | PASS after fix (a)    |
| chi-ri_2     | PASS   | PASS       | PASS     | FAIL (a)  | n/a       | PASS after fix (a)    |
| elefant      | PASS   | PASS       | PASS     | FAIL (a,b)| n/a       | PASS after fix (a, b) |
| elefant_ger2 | PASS   | PASS       | PASS     | FAIL (a,b)| n/a       | PASS after fix (a, b) |
| ho-ri        | n/a    | PASS       | PASS     | PASS      | n/a       | PASS                  |
| ho-ri_1      | n/a    | PASS       | PASS     | PASS      | n/a       | PASS                  |

(a) comment-only defect, no game effect: the new mdl comments print "window y NaN..NaN z NaN..NaN":
- `tank_heavy\chi-ri\chi-ri.mdl:761`
- `tank_heavy\elefant\elefant.mdl:569`
Fix order: replace the NaN text with the real window corners from `build-B\shape-changes.tsv` (chi-ri: y -3.3337
..6.0209, z 3.3828..15.4958, turret bone frame; elefant: y -6.192..5.891, z -2.182..2.286, body frame pitched
20.12 deg). Byte-safe node edit, CRLF kept.
(b) comment-only: the elefant / elefant_ger2 plate comment must name the 9 poses checked (see ADDED (5) below).
Ray results count only from the re-run with the fixed dump (holes live); see "Re-run" below.

## 1. Ray check (gun poses from the def; limits read from def and mdl, both agree)

Bones: chi-ri mantlet, plate and turret all on the turret bone (gun_rot -7..15 moves only the gun volumes).
elefant: gun_rot1 = traverse -7..7 (revolute, under body), gun_rot = elevation -10..25 (under gun_rot1); the
mantlet and the gun_rot1 collar ride on gun_rot, plate_mantlet, body4 and shield1 on the body bone. All 9
elevation x traverse corner poses were run for elefant and elefant_ger2 (the builder's FASTER run had none).

Full sphere, 10313 directions (about 2 deg), targets on every plate face; pit = points cut out of the old wall.

| def          | pose el/tr | targets | rays to plate | plate first | thin wall first | pit pts | pit rays | open |
|--------------|------------|---------|---------------|-------------|-----------------|---------|----------|------|
| chi-ri       | 0 / -      | 160     | 1650080       | 0           | 0               | 414     | 1076400  | 0    |
| chi-ri       | -7 / -     | 160     | 1650080       | 0           | 0               | 414     | 1076400  | 0    |
| chi-ri       | 15 / -     | 160     | 1650080       | 0           | 0               | 414     | 1076400  | 0    |
| chi-ri_2     | same three poses, same counts                                                                    |
| elefant      | 0 / 0      | 164     | 1691332       | 0           | 0               | 220     | 572000   | 0    |
| elefant      | -10 / 0    | 164     | 1691332       | 0           | 0               | 220     | 572000   | 0    |
| elefant      | 25 / 0     | 164     | 1691332       | 0           | 0               | 220     | 572000   | 0    |
| elefant      | 0 / -7     | 164     | 1691332       | 0           | 0               | 220     | 572000   | 0    |
| elefant      | -10 / -7   | 164     | 1691332       | 0           | 0               | 220     | 572000   | 0    |
| elefant      | 25 / -7    | 164     | 1691332       | 0           | 0               | 220     | 572000   | 0    |
| elefant      | 0 / 7      | 164     | 1691332       | 0           | 0               | 220     | 572000   | 0    |
| elefant      | -10 / 7    | 164     | 1691332       | 0           | 0               | 220     | 572000   | 0    |
| elefant      | 25 / 7     | 164     | 1691332       | 0           | 0               | 220     | 572000   | 0    |
| elefant_ger2 | same nine poses, same counts                                                                     |

- No-real-armour paths (weak.js, 2600 dirs, front hemisphere per FASTER.md and the rest): rays that reach the
  plate with only barrels / helpers / tracks / 0-1 mm faces before it: 0 at every pose, both units.
- Faces the cut added (newtri.js): chi-ri 20 tris, first-met only as front 75; elefant 24 tris, first-met only
  as front 200. The added bottom-slot faces (chi-ri 2 x 20, elefant 2 x 25) are met before the plate by 0 rays.
- Silhouette along the gun axis: elefant 0 plate cells outside the mantlet at all 9 poses, margins >= 95 mm
  (bottom at 25 / -7) vs 10 % inset need of about 94 mm wide / 68 mm high. chi-ri 0 at 0 and 15; 5 cells at -7
  (the mantlet does not elevate, only the view axis tilts; plate first 0): accepted, lesson 7.
- Mesh: plates closed, 12 tris, 0 zero-area (min area chi-ri 2.81, elefant 1.34). Cut walls: 0 zero-area,
  open half-edges chi-ri 22, elefant 24, all T-junctions fully covered by collinear reverse edges (gap 0).
  Partition: 0 plate cells outside the old wall, 0 plate / new wall overlap.
- First-met counts outside the front (full sphere) include highlights_mto (0 mm helper) on 41-45 rays per pose
  at elefant; each of those rays meets real armour before the plate (weak count 0). Pre-existing, not a finding.

NOTE for the coordinator (elefant, not a failure of the owner rule): of the front-hemisphere rays that reach the
plate, 11-15 % pass shield1 (80) only, without the mantlet or the gun_rot1 collar (12780 of 116440 at 0 / 0,
up to 17275 of 116276 at -10 / -7). Before the cut those rays went on into body4 front 200. The plate is never
exposed by itself, but on those paths the ball-mount shield 80 is now the whole armour. Decide: accept, or
shrink the opening to the area shield1 + mantlet overlap at every pose.

### Re-run after the dump.js fault (REVIEW.md ADDED (4)) and the casemate traverse rule (ADDED (5))
The first run used the MANTB dump.js and missed `{able {holed}}` on multi-line blocks: chi-ri `turret` and
elefant `body4` were taken as NOT holed (hole_man ignored). Re-dumped with a copy of the build-A fixed dump.js
(`review-B\dump-R2.js`): turret / body4 now holed, plate_mantlet blast off. hole_man is live in the re-run:
of the rays to the plate at 0 / 0, chi-ri 364495 of 416000 cross hole_man and 38011 have a wall hit dropped or
moved; elefant 395451 of 426400 cross it, 88872 changed. All poses were re-run; the tables above are the re-run.
Old -> new counts (plate first / open pit rays / rays reaching the plate past neither mantlet nor wall):

| def          | pose el/tr | plate first | pit open | not via mantlet or wall | old first-run results kept in |
|--------------|------------|-------------|----------|-------------------------|-------------------------------|
| chi-ri(_2)   | 0, -7, 15  | 0 -> 0      | 0 -> 0   | 0 -> 0                  | review-B\out-old\             |
| elefant(_g2) | 0 / 0      | 0 -> 0      | 0 -> 0   | 226875 -> 323787        | review-B\out-old\             |
| elefant(_g2) | -10 / 0    | 0 -> 0      | 0 -> 0   | 235173 -> 318002        |                               |
| elefant(_g2) | 25 / 0     | 0 -> 0      | 0 -> 0   | 256247 -> 359108        |                               |
| elefant(_g2) | 0 / -7     | 0 -> 0      | 0 -> 0   | 229130 -> 326498        |                               |
| elefant(_g2) | -10 / -7   | 0 -> 0      | 0 -> 0   | 238781 -> 322531        |                               |
| elefant(_g2) | 25 / -7    | 0 -> 0      | 0 -> 0   | 258271 -> 360920        |                               |
| elefant(_g2) | 0 / 7      | 0 -> 0      | 0 -> 0   | 226984 -> 323429        |                               |
| elefant(_g2) | -10 / 7    | 0 -> 0      | 0 -> 0   | 236432 -> 319440        |                               |
| elefant(_g2) | 25 / 7     | 0 -> 0      | 0 -> 0   | 256319 -> 358696        |                               |

The elefant "not via mantlet or wall" rays meet shield1 80 or the gun_rot1 collar 105.9 first (weak count 0 at
all 9 poses after the re-run: no ray reaches the plate with only barrels / helpers / 0-1 mm faces before it).
ADDED (5): elefant / elefant_ger2 were checked at all 9 traverse x elevation poses (def limits gun_rot1 -7..7,
gun_rot -10..25; mdl agrees): PASS. ho-ri / ho-ri_1 (casemate, limited traverse) are NONE: no plate_mantlet in
def or mdl, no geometry change, so no 0.1 plate exists to expose; value only.
Fix order (minor, text): the elefant / elefant_ger2 def plate comment (elefant.def:125, elefant_ger2.def same
line) names "traverse ends at min and max" only at the elevation ends; rewrite it to name the 9 poses this
review passed (traverse -7 / 0 / 7 x elevation -10 / 0 / 25), as ADDED (5) asks.

## 2. Def text
- plate_mantlet line, both defs of each pair: thickness 0.1, `{able {blast 0}}`, component turret (chi-ri) /
  body (elefant, casemate on the body bone, as stated); tags "turret"/"body" + "mantlet_plate". Effective 0.1 on
  all six sides (armordata).
- Volume names: plate_mantlet in def and mdl (lower case), mdl volume on the stated bone; no other new names.
- New .vol files only `chi-ri\plate_mantlet.vol`, `elefant\plate_mantlet.vol`; no wall .vol shared outside the
  pair (wreck mdl files do not use them).

## 3. Values (BUILDPLAN value_written; effective figures read through armordata)
| def            | volume             | plan    | effective | cast / comment                                  |
|----------------|--------------------|---------|-----------|-------------------------------------------------|
| chi-ri(_2)     | mantlet (own + t()) | 75.0   | 75 x 6    | rolled 1:1, comment present [I]                  |
| elefant(_ger2) | mantlet            | 105.9   | 105.9 x 6 | cast: nominal 110 mm x 0.9626 = 105.9            |
| elefant(_ger2) | gun_rot1 collar    | -       | 105.9 x 6 | decision list: "Elefant cradle 123.3 -> 110"     |
| ho-ri          | mantlet            | 125.0   | 125 x 6   | rolled 1:1                                       |
| ho-ri_1        | mantlet1, mantlet2 | 125.0   | 125 x 6   | rolled 1:1                                       |
Diff against `backups\mantlet\B\`: only the intended lines changed (git: 40 insertions, 10 deletions over the
10 files); turret 75, body4 200, shield1 80 unchanged.

## 4. Hygiene
CRLF on every line of all 8 text files; new lines ASCII; dated 2026-12-11 with an owner quote; no apostrophes;
no backup or stray file in the mod folders. Failure: the NaN text in the two mdl comments (see (a)).

## 5. Restored units
None of the reviewed units was restored. is1 / is122 / brummbar: out of scope here.

## x follow-up (not edited, as the builder lists): chi-ri_xx, elefant_xx keep the uncut walls; ho-ri_xx,
## ho-ri_1_xx still read armor_mantlet 250.

## 2026-12-11 second review, batch 08 retry (is1, is122, brummbar, elefant; independent, own run)
Nothing was run in the game. Read only: no mod file changed. Own scripts in E:\arsenal-tmp\wave28\MANTL\review-B\:
dump-N.js (fixed dump, holed on multi-line blocks; `--old` dumps the pre-build files from
backups\mantlet\B into cache-old\), review-N.js (full sphere, plate-first / pit / silhouette), compare.js /
compare2.js / compare3.js (before vs now on the same rays: gun-axis grid over the mantlet x 1.6 and front
hemisphere az -75..75 el -20..75; armour summed up to the interior; a hole-moved entry keeps its face figure,
eRayTrace.cpp:458-466), shield-N.js, crew.js (top-hemisphere rays to 512 points in the crew volume),
orient.js. build-B\review logs were not used. Poses: is1 gun 0/-20/5, is122 gun 0/-4/23, brummbar and elefant
traverse min/0/max x elevation min/0/max (9). Twins (is1_guard, is122_guard, elefant_ger2) share the mdl and
every armour line (diffed); elefant_ger2 full run = elefant, line for line.

### Verdicts

| def                   | verdict | plate first | pit open | thin-only | gun-axis total before -> now (sum, mm)    |
|-----------------------|---------|-------------|----------|-----------|-------------------------------------------|
| is1, is1_guard        | FAIL    | 0 (3 poses) | 0        | 0         | 0: 630814 -> 845355 (+34 %)               |
|                       |         |             |          |           | -20: 682536 -> 787884; 5: 701186->892523  |
| is122, is122_guard    | FAIL    | 0 (3 poses) | 0        | 0         | 0: 801031 -> 851868 (+6 %)                |
|                       |         |             |          |           | -4: 858842 -> 909680; 23: 777868->830986  |
| brummbar              | PASS    | 0 (9 poses) | 0        | 0         | + the 0.1 plate only (594..836 rays)      |
| elefant, elefant_ger2 | FAIL    | 0 (9 poses) | 0        | 0         | 0/0: 1473867 -> 1585379; 7 of 9 higher    |

Blast off ({able {blast 0}}) on plate_mantlet in all 9 defs; plate_ring (94.7) is not a 0.1 volume.

### (a) is1, is1_guard
- Crew rays (crew.js, 652288 rays at gun 0): 2811 changed, first hit the same on all, 2811 gain armour, 0 lose,
  0 open before / now. The builder claim "only gains, first hit unchanged" holds (count differs by sampling:
  316 of 243200 in the builder run). The claim "the dropped part holds no turret surface" [I] does not hold:
  the turret front behind the mantlet is now read after it (dbg: before mantlet > inturret > turret(moved);
  now mantlet > turret 94.7 > inturret).
- Front paths: 0 weaker at every pose. Stronger: gun axis 720..1890 rays +94.7 (turret), 375..400 rays +94.7
  (plate_ring stacked on the turret); front hemisphere 10344 rays +94.7 ring, 5447 rays +94.7 turret.
- Fails "gun-axis total not higher than before" by 15..34 %.
- Fix order: (1) restore the hole span over the turret front: hole_man back to the old box (30.0 at x 15.0) or
  convex pieces that cover the old span; (2) plate_ring must not add to the turret on one path: give it 0.1
  with blast off, or keep 94.7 only where no turret wall is read on the same ray; re-run compare: totals equal
  to before + 0.1.

### (b) is122, is122_guard
- is1\turret.vol is byte-identical to the backup and clean in git; it is used only by is1 wrecks (is1_x,
  is1_xx), which did not change. is122 uses is122__port_turret.vol; the turret is not holed.
- The turret plug sticks out in front of the mantlet: the plug box reaches x 46.61 (y -5.34..4.86,
  z 38.41..43.61); the mantlet front on the same lines is x 43.91..45.80 at gun 0 / -4 / 23. So the turret is
  now hit first on 695..767 gun-axis rays (first hit changed). The builder note "the plug front lies wholly
  inside the mantlet" does not hold.
- Front paths: 0 weaker. Stronger: plate_ring +94.7 on 536..560 gun-axis rays and 30014..35450 front rays;
  turret +94.7 on 12487..14061 front rays (the plug). Gun axis up 6 %: FAIL.
- Crew rays (326144): 3091 changed, 0 lose, first hit changed on 1155 (turret plug before the mantlet).
- Fix order: clip the plug front to the inside of the mantlet at every pose (window.inside minus 1 unit,
  along x as well, not only y / z); plate_ring as in (a)(2); re-run compare.

### (c) brummbar
- plate first 0 and "plate before mantlet and wall" 0 at all 9 poses (1650080 rays each); 0 plate cells outside
  the mantlet silhouette; margins >= 27.5 mm.
- The pit check finds no pit points (0/0): the 0.4 plate fills the cut, and its floor faces sit in the body6 rear
  slot. That the cut is closed is shown by the compare instead: 0 weaker, 0 thin-only, first hit the same on all
  gun-axis rays. Front: body6 +100 on 1..2 rays at 4 poses (stronger, not on the gun axis).
- Poses: traverse is gun_rot2 (def -10..10), elevation is gun_rot1 (def -30..8); turned about the bone Z as
  the engine does.

### (d) elefant, elefant_ger2
- Mantlet and gun_rot1 collar: 123.3 -> 105.9 (cast A1, 110 x 0.9626; quoted owner line in the def). This value
  change is kept apart below ("values held"), because it is not geometry.
- shield1 only (shield-N.js, rays to the plate passing shield1 and no mantlet, collar or body wall): 0 at all
  9 poses (front 113440..113600 rays each; 40538..43510 pass shield1 plus a body4 wall).
- plate first 0, pit open 0 of 1128400 at all 9 poses; 57..2391 rays per pose reach the plate past the collar
  (105.9) and no mantlet or wall: not thin (weak count 0).
- Open point (shot through the gun port meets body4 at x -2.85 instead of -23), values held (compare3):
  - STRONGER: gun axis 331..779 rays per pose +200 (body4 front read at the hole exit, before the casemate
    interior; before the build it was read behind the interior). Front hemisphere 1103..1225 rays per pose
    +195 on average. Gun-axis total higher at all 9 poses with values held (7 of 9 with the new values).
  - WEAKER: 230..271 rays per pose lose 175 (body4 200 -> 25). Cause: body4.vol pit-floor triangles 26 / 27
    (x -3.15..-2.26, y -3.45..3.45, z 39.70..42.14, behind the plate) carry side byte 6 (bottom 25), not 1
    (front 200). Of these, 0..11 rays per pose pass no mantlet (shield1 80 + collar 105.9 + plate + body4 25 =
    211.0, was 385.9): fails "no front path weaker except through the mantlet".
- Crew rays (326144): 4018 changed, first hit the same; 3901 lose by the 123.3 -> 105.9 value only; about 180
  lose 175 through the pit floor (side 6). The builder count "0 of 182400 changed" is not matched.
- Fix order: (1) body4.vol pit-floor side bytes 6 -> 1; (2) the gun-axis +200: keep the hole exit behind the
  casemate front only inside the mantlet / collar shadow (a second convex hole volume), or let the
  coordinator / owner accept a gun-port path through 200; (3) the def comment line 125 says "pit walls read
  the body4 front 200": correct it once (1) is done. Re-run compare3 and shield-N.

### (e) comments
- chi-ri.mdl:761 and elefant.mdl:569 / :694: real figures, 0 "NaN" in either file. Pose lines: elefant.def:125
  = elefant_ger2.def:125, they name traverse -7 / 0 / 7 x elevation -10 / 0 / 25 (9 poses). The line calls it
  a "targeted ray check" over the front hemisphere and claims the pit walls read 200 (see (d)).
- All changed files: CRLF, ASCII in new lines, no apostrophes.

## 2026-12-11 third review, group B (after the second-review fix orders; independent, own run)
Nothing was run in the game. Read only: no mod file changed. Fresh dump from the mod (dump-N.js, fixed dump) into
review-B\cache\; the second-review dump was kept as cache-r2\ and the pre-build dump as cache-old\. Twins share
the mdl and every armour line. build-B\judge logs were not used.
Trace rules (REVIEW.md ADDED 7): .vol volumes with the ePolyhedron rules (first / last crossing, 1e-4 merge,
odd count = no entry hit, applied by dropping the hit); hole_man (mdl Box) is traced as a triangle box, so edge
clips may differ from eBox::Trace; no count below depends on an edge clip of the hole (0 dummy hits came through
a hole-moved entry). Hole rule as TraceHoles; a moved entry keeps its face figure.

### Verdicts

| def                   | verdict | dummy faces exposed (rays)   | gun axis before -> now         | crew rays lose |
|-----------------------|---------|------------------------------|--------------------------------|----------------|
| is1, is1_guard        | PASS    | 0 of 1549598 x 5 poses       | +0.1 per dummy ray only        | 0 of 326144    |
| is122, is122_guard    | PASS    | 0 of 1591195..1591198 x 5    | +0.1 per dummy ray only        | 0 of 326144    |
| elefant, elefant_ger2 | PASS    | no dummy (none left)         | values only (123.3 -> 105.9)   | values only    |
| brummbar              | PASS    | unchanged since review 2     | unchanged                      | -              |

### (a) is1, is1_guard
- Mod state: hole_man is the HEAD block again (no diff in is1.mdl on it; dump: Box 30 x 11.6 x 10.8, x 16.45..46.45
  world); plate_ring {thickness 94.7 {front 0.1} {top 0.1} {bottom 0.1}} {able {blast 0}}; plate_mantlet 0.1
  blast 0. All four defs carry the same two lines.
- Key check (keychk.js): full sphere, 2600 directions to 300 points on each of plate_mantlet and plate_ring,
  gun -20 / -10 / 0 / 2.5 / 5. A ray counts as exposing when the first dummy it meets is entered through a face
  of 1 mm or less with no hit above 1 mm before it. Result 0 at every pose; least real armour before a 0.1 face:
  100 (mantlet). The plates and the mantlet ride the turret bone, so the five poses give the same scene.
- Pit with the long hole_man: 0 open (same check; every ray to a dummy passes the mantlet first).
- Odd crossing counts on rays to the dummies: 117 per pose (turret 60, plate_ring 37, plate_mantlet 23), all
  grazing rays at edges in this tracer; dropped as no entry hit, the exposed count stays 0.
- Gun axis: 630814.4 -> 630896.9 (0), 682535.5 -> 682617.2 (-20), 701186.2 -> 701268.7 (5) = 0.1 x (ring +
  plate rays), nothing else. Weaker 0, thin-only 0, first hit changed 0 (gun axis and front).
- Front hemisphere: 0 weaker; plate_ring adds 94.7 on about 1450 of 204732 oblique rays (entered by its left /
  right / rear face behind the mantlet, turret read after it). Not on the gun axis; noted, not a failure.
- Crew rays (crew.js, 326144): 1090 changed, all gain (0.1 dummies, a few ring 94.7), 0 lose, first hit the
  same.

### (b) is122, is122_guard
- Plug cap: turret bbox front now x 42.60 world (was 46.61); the mantlet front on the gun lines is x 43.91..45.80,
  so the cap is behind it. plate_ring {thickness 94.7 {front 0.1}} {able {blast 0}}.
- Key check at gun -4 / -2 / 0 / 11.5 / 23: 0 exposed at every pose (1591195..1591198 rays each); least real
  armour before a 0.1 face: 25 (turret roof). Odd counts 28..46 per pose, dropped as above.
- Gun axis: 801031.1 -> 801162.7 (0), 858842.3 -> 858973.9 (-4), 777867.8 -> 778009.9 (23) = 0.1 x dummy rays.
- The 3 front rays at gun 0 whose first hit changed (turret cap side before the mantlet): weaker is 0 on the
  front hemisphere, so they only gain. The cap adds the turret 94.7 on 1741..2001 front rays per pose (gain).
- Front hemisphere: plate_ring top / sides 94.7 add on about 21700 of 199000 rays per pose (turret read before
  it): stronger, not on the gun axis; noted, not a failure under the pass rule.
- Crew rays (326144): 3071 changed, all gain, 0 lose, first hit the same.

### (c) elefant, elefant_ger2
- git (read only): body4.vol and elefant.mdl show no change from HEAD; elefant.def and elefant_ger2.def differ
  only in the gun_rot1 and armor_mantlet lines (123.3 -> 105.9) and their comment lines. No plate_mantlet line,
  no plate_mantlet.vol in the folder, no reference left (elefant_xx defs / mdl untouched).
- compare2 (pre-build vs now, 9 poses): the only deltas are mantlet and gun_rot1 down by the value change; no
  geometry delta, first hit changed 0. Crew rays: 3992 changed, all by the value only, first hit the same.
- shield1-only rays at HEAD (headsh.js: front-hemisphere rays to the old plate spot behind the mantlet, passing
  shield1 and no mantlet, collar or hull plate before it): 4410..12470 per pose. Most go on into body4 200 (read
  at the hole_man exit, a moved entry), 280..361 mm before the hull interior. But some reach the casemate crew
  space with less than 200 before it: 0 at gun 0 and -10 with traverse 0 or 7; 2..23 at -10 / -7, 0 / -7 and
  -10 / 7; 1684..1742 at gun 25 (all three traverse poses), of which 267..414 meet only shield1 80, and the rest
  shield1 80 plus the barrel 39. That is weaker than the real vehicle (the ball mount sat in the 200 front).
  It is HEAD behaviour, the same before this build; not a finding against the build. Left for the coordinator.

### (d) brummbar
- Fresh dump byte-identical to the second-review dump: the PASS stands.

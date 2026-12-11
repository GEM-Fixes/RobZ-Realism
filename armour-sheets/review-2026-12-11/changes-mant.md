# Mantlet = turret armour: 0.1 plate behind the mantlet (batch MANTB, 2026-12-11)

Owner words this batch carries out:

- 2026-12-11: "mantlets should just have a 0.1mm plate behind it to simulate the turret armor since the mantlet was
  the actual turret armor"
- order 2: "Do as you think best for all the mantlet changes. Just make sure none of the 0.1 backing turret dummy
  plates are exposed to blasts or hits by themselves"
- order 3: "Remember that any changed numbers still need to keep the earlier applied cast numbers"
- crusaderaa2 base-game turret copy: "Ignore black prince, copy crusader aa." -> APPROVED. black_prince untouched.

Nothing was run in the game. All checks below are tool checks (ray tracing on the model volumes, armorview,
defcheck). Every in-game effect is [T].

## Order 4 (review-mant.md failed 8 of 12): what changed, 2026-12-11

The review found the 0.1 plate (pz3e: the seal 0.1 face) bared at gun elevation on the 7 gun_rot units, and a
zero-area triangle 32 in staghound / mk6. Fixes, all built from the first-change backups:

| unit                      | fix chosen                                         | result per pose            |
|---------------------------|----------------------------------------------------|----------------------------|
| churchill_mk_ix, _v_cs,   | option B: cut only the part the mantlet covers at  | 0 plate-first, 0 pit open, |
| mk4, mk4_42               | every elevation; window trimmed 112.5 mm top and   | 0 gap worse               |
|                           | bottom (try 2; try 1 = 62.5 mm top left 22 gap     |                            |
|                           | rays onto the gun at +15); plate box trimmed with  |                            |
|                           | it, stays on bone turret                           |                            |
| crusaderi, ics, ii        | option B: window trimmed 100 mm top, 50 mm bottom, | 0 / 0 / 0                  |
|                           | 25 mm sides; new plate_mantlet.vol pit floor       |                            |
| pz3e                      | seal_mantlet moved onto bone gun_rot (0.1 front    | 0 plate-first, 0 seal 0.1  |
|                           | face 0.05 units inside the mantled, 30 elsewhere,  | face first, 0 pit open     |
|                           | reaches 1.5 units behind the turret front)         |                            |
| staghound_mk3, mk6, _42   | turret vol: zero-area tri 32 dropped (89 tris)     | 0 / 0 / 0                  |
| crusaderaa2               | none (passed); stays 30                            | 0 / 0 / 0                  |
| mk4, mk4_42 values        | armor_mantlet 89 -> 82.7 (cast: nominal 89 mm x    | -                          |
|                           | 0.9290 = 82.7, same as churchill_mk_v_cs)          |                            |

Why option B and not the plate on gun_rot: a plate riding gun_rot leaves the pit back wall reachable at
elevation, and that wall would then have to read front (double armour). The gun_rot plate trial kept 508 / 3735
(churchill) and 3334 (crusader) plate-first rays. With option B the plate stays static on bone turret, the pit
side walls read front, the back wall reads a real slot and is reachable only through the plate.

Values: staghound_mk3 / mk6 / mk6_42 50.8 confirmed (rolled, nominal). crusaderaa2 30 kept (welded [I]). mk4 /
mk4_42 82.7 is the rule A1 cast figure of nominal 89 (the mod figure for this cast turret; A1 on 88.9 = 82.6).

### Ray check after order 4 (reviewer review.js, copy rev2 for mid poses)

Per pose: plate rays traced (directions x plate targets), plate-first = rays meeting a 0.1 face first, pit open
= rays entering the turret through the cut without meeting mantlet, plate or a real plate, gap worse = pit rays
thinner than the old turret (analyze.js; gun_rot units only). All 0 at every pose listed.

| unit              | rays per pose | poses (deg): min, max, 0, 3 mids        | plate-first | pit open | worse |
|-------------------|---------------|-----------------------------------------|-------------|----------|-------|
| staghound_mk3     | 1753210       | -6, 15, 0, -0.75, 4.5, 9.75             | 0           | 0        | -     |
| mk6, mk6_42       | 1753210       | -10, 10, 0, -5, 0, 5                    | 0           | 0        | -     |
| churchill_mk_ix   | 1650080       | -10, 15, 0, -3.75, 2.5, 8.75            | 0           | 0        | 0     |
| churchill_mk_v_cs | 1650080       | -10, 15, 0, -3.75, 2.5, 8.75            | 0           | 0        | 0     |
| mk4, mk4_42       | 1650080       | -10, 15, 0, -3.75, 2.5, 8.75            | 0           | 0        | 0     |
| crusaderi, ii     | 1660393       | -10, 10, 0, -5, 0, 5                    | 0           | 0        | 0     |
| crusaderics       | 1660393       | -5, 16, 0, 0.25, 5.5, 10.75             | 0           | 0        | 0     |
| crusaderaa2       | 1701645       | -15, 65, 0, 5, 25, 45                   | 0           | 0        | -     |
| pz3e              | 1650080       | -8, 22, 0, -0.5, 7, 14.5                | 0           | 0        | 0     |

- pz3e: seal 0.1 face first = 0 at all 6 poses. Rays meeting the seal (30 faces) before mantled or turret:
  73803 / 101574 / 57497 at 0 / -8 / 22, 75619 / 58356 / 49217 at the mids; they read 30 and are accepted.
- The reviewer check covers the full sphere, so it is a superset of the owner speed order (front hemisphere,
  gun at 0 / min / max): rear and side-rear directions were traced too, but the owner order only asks for the
  front, and rear results are not claimed as reviewed.
- Accepted as is (lesson 7): plate cells outside the mantlet silhouette = 0 at every pose; pit back walls read
  a real slot (top on churchill_mk_ix and crusaders, bottom on the others) and no ray reaches them except
  through the plate.
- Hatch / hole check (lesson 2): only crusaderaa2 has holes near the plate (hole_ot_tur, hole_ot_ring); the
  checker applies TraceHoles there and finds 0 plate-first. No hole_man or hatch box overlaps a turret front
  on the other units.
- Two-try rule (lesson 8): no unit still exposed after try 2; nothing restored.

### Text checks after order 4

- Sheets not drawn (owner 2026-12-11): no armorview, no avdiff for order 4. Defs owed a sheet:
  E:\arsenal-tmp\wave28\MANTB\sheets-owed.txt.
- Blast off: every plate_mantlet and the pz3e seal_mantlet block read `{able {blast 0}}` (def text check).
- defcheck on the mod after order 4: the same 2 old flashlight LAMP_GLASS_BONE_MISSING findings, none in these
  files.
- Def vs mdl volumes (scr/volcheck.js, now vs the first-change backups): the only change is plate_mantlet (and
  pz3e seal_mantlet) added on both sides, and mk6 / crusaderaa2 turret.vol now the mod copies. Mismatches that
  were already there are unchanged: gun_breech (and crusaderaa2 gun) named in the def but not in the hull mdl,
  mk4 turret_ring def-only, mdl-only shields / tracks / ram / inventory / crew, and Polyhedron files not loose
  in the mod or the game folder (mk6, churchill, crusaderaa2; read from paks [I]). Notes only, not changed.

## How it is built (all units)

- Turret .vol: a pit is cut through the turret front under the mantlet. Prism C = {x >= x0, (y,z) in window Q},
  bone frame (x forward, y left, z up, 20 units per metre). Q = mantlet outline (hull), shrunk, then clipped in so
  the pit walls stay inside the sloped turret walls.
- plate_mantlet: a slab 0.6 units deep (crusaderaa2 0.4) from x0 to xf, wholly inside the old turret, filling the
  pit floor. xf = shallowest turret front surface inside Q minus 0.3 (crusaderaa2 0.15).
- Pit walls read side 1 (front); the back wall reads a real turret slot (bottom, or top where that is the thinner
  one), because the engine charges one entry per volume.
- Def block, every plate:
  `{volume "plate_mantlet" {tags "turret" "mantlet_plate"} {component "turret"} {thickness 0.1} {able {blast 0}}}`
- The plate name matches no armour area (mantlet*, turret*), so its own 0.1 is read (armorview: own, 0.1 every side).

## Hits: full-sphere ray check

300 directions on a Fibonacci sphere x a grid of target points inside the plate (grid 20, 3 depths). A ray is
"exposed" when it enters the plate before it entered the mantlet or the turret. Engine hole rule (eRayTrace.cpp:432)
applied for holed volumes. Partition check: 25^3 points around the plate; each point inside the old turret must be
in exactly one of new turret / plate, except the pit ahead of the plate (the mantlet is there).

| unit              | rays    | exposed | overlap | gap | outside old turret |
|-------------------|---------|---------|---------|-----|--------------------|
| staghound_mk3     | 321300  | 0       | 0       | 0   | 0                  |
| mk6 / mk6_42      | 321300  | 0       | 0       | 0   | 0                  |
| churchill_mk_ix   | 396900  | 0       | 0       | 0   | 0                  |
| churchill_mk_v_cs | 396900  | 0       | 0       | 0   | 0                  |
| mk4 / mk4_42      | 396900  | 0       | 0       | 0   | 0                  |
| crusaderi/ics/ii  | 308700  | 0       | 0       | 0   | 0                  |
| crusaderaa2       | 123000  | 0       | 0       | 0   | 0                  |
| pz3e              | 396900  | 0       | 0       | 0   | 0                  |

Before this batch: no plate on staghound, mk6, crusaders, crusaderaa2, pz3e. The existing churchill / mk4 box
plates had faces on the turret top and front surfaces, and the first full-sphere runs showed rays from above
reaching them; the cut + inset now closes that (0 exposed). Old exposure count was not kept as a number.

## Blast

Mechanism: `{able {blast 0}}` on every 0.1 plate block (and on the pz3e seal). The blast wave skips any volume
without the blast able: eEffectBlastwave::CollectTargets (edamageblastwave.cpp:285, again in IsReached :216). Such a
volume takes no blast damage, shields nothing and fires no blast handler. `{able {blast 0}}` resets only that bit
(eBitsetIO.h:9-28: `{name bool}`); the model defaults (visible bullet throwing obstacle contact contact_ground
blast select, eGameEntityVolume.cpp:70-73) keep the rest, so shells still hit the plate. The turret volume itself
still takes blast as before. Def side only; no shared file needed. Not modelled by armorview [I], engine read.

## Values (cast rule A1: V = N x min(1, 0.7866 + 0.0016 N), one decimal; rolled / welded stay nominal)

| unit              | part             | was   | nominal | cast            | written | source                       |
|-------------------|------------------|-------|---------|-----------------|---------|------------------------------|
| staghound_mk3     | mantlet          | 25    | 50.8    | no [I] rolled   | 50.8    | LOOKUP 1,2,10,42 (as mk6)    |
| mk6, mk6_42       | turret front     | 0.1   | 50.8    | no, rolled      | 50.8    | 31.75+19.05, crusader_mk3    |
| churchill_mk_ix   | mantlet (area)   | 110   | 152.4   | yes, x1 capped  | 152.4   | LOOKUP 15,16,18,19           |
| churchill_mk_v_cs | mantlet (area)   | 110   | 89      | yes, x0.9290    | 82.7    | LOOKUP 17,18                 |
| crusaderii        | mantlet          | 33.1  | 49      | yes, x0.8650    | 42.4    | LOOKUP 4,5,6                 |
| crusaderaa2       | mantlet (area)   | 44.1  | 30      | no [I] welded   | 30      | LOOKUP 8,9                   |
| pz3e              | mantled          | 20    | 30      | no [I] rolled   | 30      | LOOKUP 11-14                 |
| mk4, mk4_42       | mantlet          | 89    | 89      | yes, x0.9290    | 82.7    | order 4 (as churchill_mk_v_cs)|
| crusaderi/ics     | mantlet          | kept  | -       | -               | 33.1    | unchanged by order           |
| every plate       | plate_mantlet    | -     | -       | -               | 0.1     | owner rule                   |

- churchill_mk_v_cs: 82.7 = the mod own cast figure for this plate (19 uses of "nominal 89 mm x 0.9290 = 82.7",
  this def turret front too). Rule A1 on 88.9 gives 82.6; kept 82.7 per order 3.
- crusaderii: the coordinator 41.6 was LOOKUP "~41.6"; rule A1 on 49 gives 0.8650 -> 42.4 (written).
- Churchill mantlet values set by `{armor {setting "mantlet" {thickness X}}}` in each def; it merges over the shared
  churchill_mk_vii.inc armor_mantlet t(110) (RULES 9). The shared .inc is untouched.
- None of these units is on the RULES section 3 "already ordered" list.

## Per unit (bone frame numbers, model units)

### staghound_mk3

- mantlet 25 -> 50.8 every slot; turret front 50.8 (unchanged).
- Cut: x >= 19.5829, Q 9-gon y -13.8..13.8, z -4.39..4.31. Plate x 19.5829..20.1829 (not a box: turret_75.vol
  polyhedron plate_mantlet.vol, 115.88 u3). Turret 14087.03 -> 13913.20 u3. Back wall reads bottom.
- Files: turret_75.vol (replaced), plate_mantlet.vol (new), staghound_mk3.mdl:432-437, staghound_mk3.def:37
  (note), :39-45 (values), :48-49 (plate).
- Sliver: smallest turret triangle height 0.0012 units (thin but valid; owner point).
- Order 4: zero-area triangle 32 dropped from turret_75.vol and crusader_mk6__turret.vol (90 -> 89 tris, same
  file for both, md5 9ba23b68); smallest triangle height now 0.0123 units.

### mk6, mk6_42 (crusader_mk6.mdl)

- turret front 0.1 -> 50.8 (mk6.def:89-90, mk6_42.def:89-90); mantlet 50.8 kept; plate mk6.def:102-103,
  mk6_42.def:102-103.
- Same turret geometry as staghound_mk3 (same numbers as above). New crusader_mk6__turret.vol = base-game
  tank_medium/mk6/turret.vol with the cut (derived copy of a base-game file, owner point); plate_mantlet.vol new.
- crusader_mk6.mdl:751-760 (turret repointed, plate added).

### churchill_mk_ix, churchill_mk_v_cs, mk4 / mk4_42

- Existing plate Box 0.6 x 11.2097 x 12.5855 at 20.5267 0.5415 -3.1834 kept (x 20.2267..20.8267,
  y -5.0633..6.1464, z -9.4761..3.1094). The turret vols are cut behind it: x >= 20.2267 inside that rectangle.
  churchill_mk_ix turret 22713.86 -> 22343.67 u3; back wall reads top (mk_ix), bottom (mk_v_cs, mk4).
- Files: churchill_mk_ix__turret.vol, churchill_mk_v_cs__turret.vol, mkiv__turret.vol (replaced; the wrecks keep
  their own copies in x/); churchill_mk_ix.def:14-17, churchill_mk_v_cs.def:9-12 (blast off + mantlet area),
  mk4.def:90-91, mk4_42.def:90-91 (blast off).
- churchill_mk_v_cs__turret.vol and mkiv__turret.vol come out byte-identical (same source turret).
- Order 4 (lot 1 numbers above are superseded): window trimmed 112.5 mm top and bottom so the mantlet covers it
  at -10..15: y -5.0633..6.1464, z -7.2261..0.8594, x >= 20.2267. Plate box in each mdl now
  {Box 0.6 11.2097 8.0855} at 20.5267 0.5415 -3.1834 (bone turret, dated note in the mdl). Turret
  22713.86 -> 22476.03 u3, 64 tris. mk4 / mk4_42 armor_mantlet 89 -> 82.7 (cast). Def notes added above the
  plate line.

### crusaderi, crusaderics, crusaderii (shared crusaderi/turret.vol)

- Cut x >= 15.2177, Q 11-gon, z from -1.7044 (keeps the pit off the turret floor). Plate x 15.2177..15.8177,
  31.27 u3. Turret 10652.42 -> 10565.43 u3. Back wall reads top.
- crusaderii mantlet 33.1 -> 42.4 (crusaderii.def:75 note, :77-83 values); crusaderi / ics values kept.
- Files: turret.vol (replaced), plate_mantlet.vol (new), crusaderi.mdl:788-793, crusaderics.mdl:788-793,
  crusaderii.mdl:690-695, crusaderi.def:85-86, crusaderics.def:85-86, crusaderii.def:86-87.
- Order 4 (lot 1 numbers above are superseded): turret.vol re-cut from the original with the window trimmed
  100 mm top, 50 mm bottom, 25 mm sides: y -4.16..4.06, z -0.70..2.99. New plate_mantlet.vol x 15.73..16.33,
  16.72 u3. Turret 10652.42 -> 10617.35 u3, 76 tris. Dated notes in the 3 mdl files and the 3 defs.

### crusaderaa2

- armor_mantlet 44.1 -> 30 (crusaderaa2.def:104-105); plate crusaderaa2.def:111-112 (not holed).
- Open-top: the plate sits in the sloped front wall, frame pitched 6.5 deg, x 17.115..17.515 in that frame, ahead
  of hole_ot_tur. Plate 61.25 u3. Turret 13649.04 -> 13563.45 u3. [I] tilt choice.
- New crusaderaa__turret.vol = base-game tank_medium/crusaderaa2/turret.vol with the cut. APPROVED (owner: "Ignore
  black prince, copy crusader aa."). crusaderaa.mdl:749-758 (turret repointed, plate added).

### pz3e

- mantled 20 -> 30 (pz3e.def:58-59); plate pz3e.def:67-68; seal pz3e.def:69-70.
- Cut x >= 16.2792, Q rectangle y -12.1026..12.0365, z 3.6149..10.7101. Plate is an exact box: text Box
  0.6 x 24.13913 x 7.095292 at 16.579165 -0.03304 7.1625 (x 16.2792..16.8792). Turret 10885.72 -> 10551.82 u3.
- New seal_mantlet (pz3e__seal_mantlet.vol, 14 tris, 133.96 u3, x 17.1371..19.4119): fills the wedge (0.1 to 1.4
  units) between the mantled rear face and the sloped turret front, so no ray reaches the pit past the mantled.
  Def: `{thickness 30 {front 0.1}} {able {blast 0}}`, tag turret; sides read 30 (turret front), the front face
  (on the mantled rear face) 0.1. [I] new volume.
- Order 4 (supersedes the seal bullet above): seal_mantlet rebuilt on bone gun_rot (pz3e.mdl, dated note): a
  prism (12 tris) whose 0.1 front face sits 0.05 units inside the mantled, other faces 30, reaching 1.5 units
  behind the turret front, so it covers the window opening at -8..22. Def unchanged except a note line.
- New pz3e__turret.vol from the mod pz3f/turret.vol (shared with pz3f, so pz3f untouched). pz3e.mdl:724-743.

## Checks

- armorview, one --batch run, 12 sheets: after/<kind>/<name>.png. Looked at staghound_mk3, pz3e, crusaderaa2, mk6,
  churchill_mk_ix, crusaderii; the other six share a model with one of these.
- avdiff (before = latest earlier-batch JSON, else wave28/P): only the intended rows changed: mantlet values above,
  mk6 turret front, new plate_mantlet / seal_mantlet rows. mk6 / mk6_42 highlights_mto rows show a changed rule text
  only (def line number moved by the inserted lines, 0 -> 0 mm). mk4 / mk4_42: 0 differences (blast bit and shape
  only). Plates read as interior on every sheet.
- defcheck on the mod: 2 findings, both old flashlight LAMP_GLASS_BONE_MISSING, none in these files.

## x follow-up (wrecks not changed)

- x/staghound_mk3_xx, x/churchill_mk_vii_xx (churchill_mk_v_cs_xx), x/mk4_xx keep their own turret vols; they have
  no mantlet plate and keep the full turret front. If wrecks should match, cut their own copies the same way.
- Crusader, crusaderaa2, mk6, pz3e wrecks: not checked for a mantlet window.
- Order 4 did not touch any wreck; the same list stands (x follow-up).

## Owner points

1. Back wall of each pit reads a real turret slot (bottom or top), since the engine charges one entry per volume.
2. staghound_mk3 / mk6 turret: the zero-area triangle is gone (order 4); smallest triangle now 0.0123 units.
3. Mantlets on gun_rot (churchill, crusaders, pz3e mantled): order 4 trimmed the cuts so the mantlet covers the
   pit at every elevation (0 plate-first, 0 pit open at min / max / 0 / 3 mids). In game [T].
4. pz3e seal_mantlet rides gun_rot; its 0.1 front face sits inside the mantled [I].
5. crusaderaa2 plate in a 6.5 deg pitched frame [I].
6. churchill_mk_v_cs 82.7 kept over the rule figure 82.6 (order 3).
7. mk6 crusader_mk6__turret.vol is derived from a base-game file (copy not separately approved).
8. Not run in the game: plate damage rows, blast immunity and hit reports are [T].

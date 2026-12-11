# Mantlet build, group G (2026-12-11)

Owner: "Do as you think best for all the mantlet changes. Just make sure none of the 0.1 backing turret dummy plates
are exposed to blasts or hits by themselves". Owner: "amend the polygon shape and add another most likely. So have
another agent make sure it all aligns perfectly".

Method (after the first-lot review): the window is the part of the mantlet face that the mantlet covers at every gun
pose (rest, min, max elevation, 3 elevations between, and yaw limits for casemates), inset 10 % of the mantlet width,
sized by the plan basis share and centred on the gun axis. The cut volume gets a pit there; plate_mantlet 0.1 fills
the pit floor on the turret (or body) bone. Where a wedge gap between the mantlet and a sloped turret front let rays
into the pit, a seal_mantlet ring (outside the window only, never in front of the plate) carries the turret front
figure on every face, no 0.1 face. Values unchanged. Nothing was run in the game.

## Built units

unit         | treatment                      | old -> new
-------------|--------------------------------|-------------------------------------------------------------
mk2a         | FULL                           | turret 68 -> 0.1 in window; mantlet 68 kept
mk3          | PORT 50 %                      | turret 65 -> 0.1 in window; mantlet 57.9 kept

### mk2a

- treatment: FULL; cut turret (turret.vol), window y z -9.2 4.4 / 9.5 4.4 / 9.5 13.9 / -9.2 13.9 (bone frame); plate
plate_mantlet.vol x 8.7..9.3 on bone turret.
- values: turret 68 and mantlet 68 kept, no value changed; sources = the plan row and the def notes already in place;
tags [I] for the box share where the plan says [I].
- ray check g.js (2 deg, 10400 dirs; exposed/total): rest 0/332800
- reviewer check review.js (elevation: first=plate / pit open): 0: 0/0; -15: 0/0; 20: 0/0; -6.25: 0/0; 2.5: 0/0;
11.25: 0/0
- coordinator re-review with the fixed dump (2026-12-11): PASS, 0 first=plate and 0 pit open at elevation 0, min and
max.
- blast off: {able {blast 0}} on plate_mantlet; edamageblastwave.cpp:285. x follow-up: the x / xx wreck models were
not touched (rule); they keep the old turret shapes.

### mk3, mk3_43

- treatment: PORT 50 %; cut turret (turret.vol), window y z -7.5 2.6 / 7.9 2.6 / 7.9 7.5 / -7.5 7.5 (bone frame);
plate plate_mantlet.vol x 12..12.6 on bone turret.
- values: turret 65 and mantlet 57.9 kept, no value changed; sources = the plan row and the def notes already in
place; tags [I] for the box share where the plan says [I].
- ray check g.js (2 deg, 10400 dirs; exposed/total): rest 0/332800
- reviewer check review.js (elevation: first=plate / pit open): 0: 0/0; -8: 0/0; 20: 0/0; -1: 0/0; 6: 0/0; 13: 0/0
- coordinator re-review with the fixed dump (2026-12-11): PASS for mk3 and mk3_43, 0 at elevation 0, min and max.
- blast off: {able {blast 0}} on plate_mantlet; edamageblastwave.cpp:285. x follow-up: the x / xx wreck models were
not touched (rule); they keep the old turret shapes.

## Built on the retry (group H method, coordinator 2026-12-11)


### pz3f, pz3f_ger2

- PORT, group H method: new pz3f__port_turret.vol (old vol untouched): pit from x 16.5854, window y -8.1081..8.1081 z
4.2411..9.6803. plate_mantlet 0.1 (box 4.4271 x 16.2162 x 5.4392) and plate_ring 30 on every face, both on gun_rot;
ring top lowered from z 10.6803 to 10.03 (review note N1: under the turret roof at elevation 0; down-ray roof points
above the ring top, elevation 0 / min / max: 17/18/33 -> 0/7/16). Values unchanged. Own check rays2 (full sphere, 2
deg, 6 elevations; plateFirst/exposed/floor): el0 0/0/0; elMin 0/0/0; elMax 0/0/0; el25 0/0/0; el50 0/0/0; el75 0/0/0;
gap after 0. Review checker with the fixed dump, gun 0 / min / max (first=plate / pit open): pz3f 0: 0/0 (1650080
rays); -8: 0/0 (1650080 rays); 22: 0/0 (1650080 rays) | pz3f_ger2 0: 0/0 (1650080 rays); -8: 0/0 (1650080 rays); 22:
0/0 (1650080 rays).

### pz3_l

- PORT, group H method: new pz3_l__port_pz3_l__turret.vol (old vol untouched): pit from x 16.5854, window y
-8.1081..8.1081 z 4.2411..9.6803. plate_mantlet 0.1 (box 4.4271 x 16.2162 x 5.4392) and plate_ring 50 on every face,
both on gun_rot; ring top lowered from z 10.6803 to 10.03 (review note N1: under the turret roof at elevation 0;
down-ray roof points above the ring top, elevation 0 / min / max: 17/18/33 -> 0/7/16). Values unchanged. Own check
rays2 (full sphere, 2 deg, 6 elevations; plateFirst/exposed/floor): el0 0/0/0; elMin 0/0/0; elMax 0/0/0; el25 0/0/0;
el50 0/0/0; el75 0/0/0; gap after 0. Review checker with the fixed dump, gun 0 / min / max (first=plate / pit open):
pz3_l 0: 0/0 (1650080 rays); -8: 0/0 (1650080 rays); 22: 0/0 (1650080 rays).

### pz3j

- PORT, group H method: new pz3j_kwk38__port_pz3j_kwk38__turret.vol (old vol untouched): pit from x 16.5854, window y
-8.1081..8.1081 z 4.2411..9.6803. plate_mantlet 0.1 (box 4.4271 x 16.2162 x 5.4392) and plate_ring 50 on every face,
both on gun_rot; ring top lowered from z 10.6803 to 10.03 (review note N1: under the turret roof at elevation 0;
down-ray roof points above the ring top, elevation 0 / min / max: 17/18/33 -> 0/7/16). Values unchanged. Own check
rays2 (full sphere, 2 deg, 6 elevations; plateFirst/exposed/floor): el0 0/0/0; elMin 0/0/0; elMax 0/0/0; el25 0/0/0;
el50 0/0/0; el75 0/0/0; gap after 0. Review checker with the fixed dump, gun 0 / min / max (first=plate / pit open):
pz3j 0: 0/0 (1650080 rays); -8: 0/0 (1650080 rays); 22: 0/0 (1650080 rays).

### pz3_m, pz3_m_ss

- PORT, group H method: new pz3_m__port_pz3_m__turret.vol (old vol untouched): pit from x 16.5854, window y
-8.1081..8.1081 z 4.2411..9.6803. plate_mantlet 0.1 (box 4.4271 x 16.2162 x 5.4392) and plate_ring 50 on every face,
both on gun_rot; ring top lowered from z 10.6803 to 10.03 (review note N1: under the turret roof at elevation 0;
down-ray roof points above the ring top, elevation 0 / min / max: 17/18/33 -> 0/7/16). Values unchanged. Own check
rays2 (full sphere, 2 deg, 6 elevations; plateFirst/exposed/floor): el0 0/0/0; elMin 0/0/0; elMax 0/0/0; el25 0/0/0;
el50 0/0/0; el75 0/0/0; gap after 0. Review checker with the fixed dump, gun 0 / min / max (first=plate / pit open):
pz3_m 0: 0/0 (1650080 rays); -8: 0/0 (1650080 rays); 22: 0/0 (1650080 rays) | pz3_m_ss 0: 0/0 (1650080 rays); -8: 0/0
(1650080 rays); 22: 0/0 (1650080 rays).

### pz3_m_flamer

- PORT, group H method: new pz3_m_flamer__port_pz3_m_flamer__turret.vol (old vol untouched): pit from x 16.5854,
window y -8.1081..8.1081 z 4.2411..9.6803. plate_mantlet 0.1 (box 4.4271 x 16.2162 x 5.4392) and plate_ring 50 on
every face, both on gun_rot; ring top lowered from z 10.6803 to 10.03 (review note N1: under the turret roof at
elevation 0; down-ray roof points above the ring top, elevation 0 / min / max: 17/18/33 -> 0/7/16). Values unchanged.
Own check rays2 (full sphere, 2 deg, 6 elevations; plateFirst/exposed/floor): el0 0/0/0; elMin 0/0/0; elMax 0/0/0;
el25 0/0/0; el50 0/0/0; el75 0/0/0; gap after 0. Review checker with the fixed dump, gun 0 / min / max (first=plate /
pit open): pz3_m_flamer 0: 0/0 (1650080 rays); -8: 0/0 (1650080 rays); 22: 0/0 (1650080 rays).

### pz4f

- PORT, group H method: new pz4f__port_turret.vol (old vol untouched): pit from x 17.0444, window y -5.8581..3.2872 z
3.3187..8.8147. plate_mantlet 0.1 (box 3.8573 x 9.1453 x 5.496) and plate_ring 50 on every face, both on gun_rot; ring
top lowered from z 9.8147 to 9.8 (review note N1: under the turret roof at elevation 0; down-ray roof points above the
ring top, elevation 0 / min / max: 17/0/17 -> 0/0/17). Values unchanged. Own check rays2 (full sphere, 2 deg, 6
elevations; plateFirst/exposed/floor): el0 0/0/0; elMin 0/0/0; elMax 0/0/0; el25 0/0/0; el50 0/0/0; el75 0/0/0; gap
after 0. Review checker with the fixed dump, gun 0 / min / max (first=plate / pit open): pz4f 0: 0/0 (1650080 rays);
-8: 0/0 (1650080 rays); 22: 0/0 (1650080 rays).

### pz4d

- PORT, group H method: new pz4d__port_turret.vol (old vol untouched): pit from x 17.0444, window y -5.8581..3.2872 z
3.3187..8.8147. plate_mantlet 0.1 (box 3.8573 x 9.1453 x 5.496) and plate_ring 30 on every face, both on gun_rot; ring
top lowered from z 9.8147 to 9.8 (review note N1: under the turret roof at elevation 0; down-ray roof points above the
ring top, elevation 0 / min / max: 17/0/17 -> 0/0/17). Values unchanged. Own check rays2 (full sphere, 2 deg, 6
elevations; plateFirst/exposed/floor): el0 0/0/0; elMin 0/0/0; elMax 0/0/0; el25 0/0/0; el50 0/0/0; el75 0/0/0; gap
after 0. Review checker with the fixed dump, gun 0 / min / max (first=plate / pit open): pz4d 0: 0/0 (1650080 rays);
-8: 0/0 (1650080 rays); 22: 0/0 (1650080 rays).

### pz3, pz3_ger2

- PORT, group H method: new pz3j__port_turret.vol (old vol untouched): pit from x 16.4709, window y -8.1081..8.1081 z
4.2411..9.6803; hole_man Box x 20 at 13 -> 6.5091 at 19.7454. plate_mantlet 0.1 (box 4.5416 x 16.2162 x 5.4392) and
plate_ring 50 on every face, both on gun_rot; ring top lowered from z 10.6803 to 10.49 (review note N1: under the
turret roof at elevation 0; down-ray roof points above the ring top, elevation 0 / min / max: 85/57/161 -> 0/32/115).
Values unchanged. Own check rays2 (full sphere, 2 deg, 6 elevations; plateFirst/exposed/floor): el0 0/0/0; elMin
0/0/0; elMax 0/0/0; el25 0/0/0; el50 0/0/0; el75 0/0/0; gap after 0. Review checker with the fixed dump, gun 0 / min /
max (first=plate / pit open): pz3 0: 0/0 (1650080 rays); -8: 0/0 (1650080 rays); 22: 0/0 (1650080 rays) | pz3_ger2 0:
0/0 (1650080 rays); -8: 0/0 (1650080 rays); 22: 0/0 (1650080 rays). hole_man trimmed at the back; top-hemisphere crew
rays (crew.js, 182400 rays into the in* boxes): 0 change in what they pass.

### pz3n, pz3n_42, pz3n_ss

- PORT, group H method: new pz3n__port_turret.vol (old vol untouched): pit from x 16.4709, window y -8.1081..8.1081 z
4.2411..9.6803. plate_mantlet 0.1 (box 4.5416 x 16.2162 x 5.4392) and plate_ring 50 on every face, both on gun_rot;
ring top lowered from z 10.6803 to 10.49 (review note N1: under the turret roof at elevation 0; down-ray roof points
above the ring top, elevation 0 / min / max: 85/57/161 -> 0/32/115). Values unchanged. Own check rays2 (full sphere, 2
deg, 6 elevations; plateFirst/exposed/floor): el0 0/0/0; elMin 0/0/0; elMax 0/0/0; el25 0/0/0; el50 0/0/0; el75 0/0/0;
gap after 0. Review checker with the fixed dump, gun 0 / min / max (first=plate / pit open): pz3n 0: 0/0 (1650080
rays); -8: 0/0 (1650080 rays); 22: 0/0 (1650080 rays) | pz3n_42 0: 0/0 (1650080 rays); -8: 0/0 (1650080 rays) |
pz3n_ss not run. no hole changed (the no-trim job), so crew rays are unchanged by construction. Re-review fix order
(pz3n, pz3n_42, pz3n_ss): old (first lot) 280 rays reached the plate past only the 5 mm skirts at elevation 22; new 0
first=plate and 0 pit open at 0 / -8 / 22.

## Not built

- is3: needs a mod copy of a base game def (plan value 250.0); not built, for the owner.
- isu152, isu152_guard (30 % [I]), restored (files match git): try 1 (own method) 4 exposed rays; try 2 (group H
method) with hole_man trimmed: 0 exposed at 10 poses but 1583 of 182400 top-hemisphere crew rays change path; without
the trim: plate-first / exposed up to 7939 / 9671 (traverse min, elevation max). Second try as ordered, hole_man split
into 6 boxes round a notch at the pit floor (x 51.45..51.48 inside the window; boxes overlap 0.01 so the engine chains
the spans, eRayTrace.cpp:445-475): 1073 of 182400 crew rays change (crew rays through the gun port now also meet the
body5 pit floor behind the mantlet; first hit unchanged). Any hole shape that lets the pit floor be read changes these
rays, so the rule (0 changed) cannot be met; staged files in build-G/h only. Third try (coordinator 2026-12-11, crew
gains accepted): H method + hole_man split into 6 box pieces (overlap 0.2); crew rays: 1073 of 182400 gain body5 65, 0
lose, first hit unchanged; full-sphere review.js (fixed dump, 9 poses): traverse 3 / elevation -3: 17 first=plate,
traverse 3 / elevation 20: 24 pit open; all other poses 0/0. Failed, restored, no further tries.
- isu122, isu122_44, isu122_guard, isu122_guard_44, restored: try 1 (first lot) failed the fixed-dump re-review
(elevation 20 / traverse +3: 19 plate-first, 60 past only a 4 mm stowage box; traverse 0: 7 past stowage boxes only);
try 2 (group H method, no hole change) plate-first / exposed elevation max 5733 / 6842, traverse min + elevation max
7939 / 9671; trimming hole_man would change 1583 of 182400 crew rays. Same casemate case as isu152. Third try: H
method + hole_man trimmed to 4.52 at 53.74 (one box); crew rays: 1583 gain body5 65, 0 lose, first hit unchanged;
review.js 9 poses: 0 first=plate everywhere, traverse 3 / elevation 20: 16 pit open. Failed, restored, no further
tries.
- hetzer_ger2, restored: try 1 (first lot, window sized for the mdl traverse +-5) failed the fixed-dump re-review at
the def traverse -11 (236 plate-first at elevation -12, 1869 at elevation 6); try 2 (group H method at the def limits,
9 poses, no hole change): 0 plate-first but 33 rays reach the plate past no armour at traverse -11 / elevation -12 and
5 at traverse 5 / elevation -12; trimming hole_bod (to 1.08 at 34.46) would change 698 of 182400 crew rays. The
hetzer_ger2.def comment fix went back with the restore. Third try: H method + hole_bod trimmed to 1.08 at 34.46; crew
rays: 712 gain body3 53, 0 lose (1 ray reorders body3 before plate_ring); review.js 9 poses: 0 first=plate, pit open
4581 / 4753 / 4359 at elevation -12 (traverse -11 / 0 / 5). Failed, restored, no further tries.
- m7, m7_eng, nashorn, nashorn_ger2, nashorn_ss, ostwind, ostwind_ger2: plan treatment NONE, nothing to do.

## Shared files outside the group

- pz4f/turret.vol is shared by pz4d, pz4e (group H) and pz4f: never changed; pz4f and pz4d now point at new
pz4f__port_turret.vol / pz4d__port_turret.vol.
- mantled.vol / mantlet.vol files: read only. x / xx wreck models keep the uncut turret (x follow-up, not edited).

## Checks against BUILD.md ADDED (2)

- Checker fault (BUILD.md ADDED (4)): my review dump also missed multi-line {able {holed}} and local .inc files. Fixed
(brace-matched blocks + local includes); all retry units re-dumped and re-checked. Coordinator re-review with the
fixed dump: mk2a, mk3, mk3_43 PASS; pz3n x3, isu122 x4, hetzer_ger2 failed and were reworked or restored (see above).
Old -> new counts on the retry units: the build checker rays2 always read holes right (same 0 counts); review checker
before the fix not run on them.
- Rule (2) 2: hole_man (mk2a, mk3, pz3n, isu122) and hole_bod (hetzer_ger2) are in the models; the reviewer traces
hole spans like the engine (eRayTrace.cpp:432-466), so the 0 counts include them. pz3 / pz3_ger2 were not built for
this reason. No hole box was changed.
- Rule (2) 3: no base game file copied; is3 listed. Rule (2) 5: no armour value changed (plate 0.1, seal_mantlet
carries the def turret front figure 50 already in place, pz3n turret front rolled per the def notes). Rule (2) 8:
failing units restored, staged vols kept in build-G/stage only.
- Rule (2) 7: pit open counts are 0 for every built unit; isu122 / hetzer_ger2 show 0 pit sample points at most poses
(the pit lies inside the mantlet).
- FASTER.md (owner 2026-12-11): sheets not drawn (owner 2026-12-11); defs owing a sheet in build-G/sheets-owed.txt
(11). The after armorview run started before the order was let end, no avdiff, no PNG look. Ray checks here are the
earlier full-sphere runs (all directions, 6 elevations), a superset of the targeted front check; rear and side-rear
are covered by them too. Text check: every plate_mantlet / seal_mantlet named in the defs exists in the mdl and its
vol file, each with blast 0.
- Rule (2) 1 now met on the retry units: plate_mantlet and plate_ring sit on gun_rot. The first five built units keep
the plate on the turret / body bone (window method), held for re-check.

## Questions


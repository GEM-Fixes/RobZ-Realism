# RobZ heavy HE wave 27: tune T after the final compare (2026-12-11)

Simulator only (tools/armorsim, seeded, run on the live loose tree `E:/RobZ Realism/robz realism mod 1.31.0`).
Nothing was run in the game. Nothing committed.

- Driver: `E:/arsenal-tmp/wave27/T/drive.js` (copy of worker Z's, NEW = the live tree), `probe4.js` (mine rows at
  six burst points, with an in-memory overlay of any file for before / after), `out/*.json`.
- Brief changed by the coordinator during the job: apply ONLY item 1. Items 2 and 3: nothing changed (owner
  2026-12-11: "Those differences seem acceptable", "I was referring to the blast tests"). Item 4: trace only.
- Backups (before the first change): `E:/RobZ Realism/backups/heavyhe/T/resource/set/interaction_entity/robz_mine.inc`
  and `.../interaction_entity/tank/general_scripts_defines.inc`. A diff against them shows only the edits below.
- Patch scripts (byte-safe, latin1, CRLF kept, each anchor matched once): `E:/arsenal-tmp/wave27/T/patch_mine.js`,
  `patch_gsd.js`.
- safety_pool.inc and `E:/arsenal-tmp/wave27/E/gen/gen_pool.js` were never touched (safety_pool.inc still dated
  2026-12-10 23:14, gen_pool.js 22:47; no gen_pool.before-T.js was needed).

## 1. Sd.Kfz. 251 AT mine with the burst just under the hull (APPLIED)

Target: armoured car / half-track belly knock-out 0.30 at any burst height; wheel rules unchanged.

### Cause (corrected)

The compare note blamed the rear path (robz_mine.inc:194-196 -> robz_mine_rear). That path does exist, but it
was not what knocked the 251 out under the hull. Applying that fix alone left the row at 0.77 / 0.86. The trace:

1. Burst 0.2 model units under the hull: break_armor reaches the two ammunition racks `inventory` and
   `inventory1` (3 mm, bottom 0.1 mm; volume tags explosive, op_in).
2. `tank/general_scripts_defines.inc:1698-1700` (old line numbers) `{if volume "explosive" {if rand 0.5 {call
   "explosive_broken"}}}` rolls once per rack: 1 - 0.5 x 0.5 = 0.75.
3. The 251 is in block "opened tank": `tank.inc:1947` `{on "explosive_broken" overload {call "explosion"}}`.
4. `robz_nearmiss_cap.inc:663` turns the explosion into a burn-out (`vehicle.inc:1251` robz_nx_burnout): engine
   and every part black, crew leaves (alert robz_open_dead_vehicle 0.71 to 0.74).
5. The other runs take the belly class roll 0.30. Union 0.75 + 0.25 x 0.30 = 0.83 (measured 0.77 / 0.86).

Bursts on the ground do not break the racks, so the ground rows were already 0.30.

Second fault (the one named in the brief): `robz_mine.inc` body plate -> front or back by position. On the 251
(engine in front) a burst under the rear half gave robz_mine_rear: engine black, no knock-out.

### Change

| File:line (new)          | Old                                    | New                                          |
| ------------------------ | -------------------------------------- | -------------------------------------------- |
| robz_mine.inc:195-200    | body plate: hit_side back -> mine_rear | tagged armored_car -> robz_mine_belly, else  |
|                          | (engine black), front -> mine_belly    | as before; engine volume -> mine_rear as was |
| gsd.inc:1698-1703        | rand 0.5 explosive_broken              | stuff mine: no roll, else rand 0.5           |
|   (on break_armor)       |                                        |                                              |
| gsd.inc:1766-1771        | rand 0.8 explosive_broken              | stuff mine: no roll, else rand 0.8           |
|   (on break_armor_again) |                                        |                                              |

gsd.inc = tank/general_scripts_defines.inc. Each block has a dated comment `; 2026-12-11 tune to owner target
(...)`. No new alert. Reading: a mine never
sets off the ammunition racks; the class roll of robz_mine.inc is the only knock-out of a mine (as its header
already says). All other blasts keep the 0.5 / 0.8 rack rolls.

### Measured (200 runs per point, out of action; engine black in brackets where not 0)

| Unit       | Point                  | Before        | After | Target                        | Verdict  |
| ---------- | ---------------------- | ------------- | ----- | ----------------------------- | -------- |
| sdkfz251_1 | ground under centre    | 0.33          | 0.33  | 0.30                          | met      |
| sdkfz251_1 | 0.2 u under hull       | 0.85 (0.71)   | 0.33  | 0.30                          | met      |
| sdkfz251_1 | 2 u / 5 u under hull   | 0.33          | 0.33  | 0.30                          | met      |
| sdkfz251_1 | ground, front half     | 0.33          | 0.33  | 0.30                          | met      |
| sdkfz251_1 | ground under engine    | 0.33          | 0.33  | 0.30                          | met      |
| sdkfz251_1 | ground, rear half      | 0.00 (1.00)   | 0.29  | 0.30                          | met      |
| sdkfz222   | ground / hull, any     | 0.33          | 0.33  | 0.30                          | met      |
| sdkfz222   | ground under engine    | 0.00 (1.00)   | 0.29  | 0.30 (see risk below)         | met [I]  |
| sdkfz222   | ground, rear half      | 0.00 (1.00)   | 0.29  | 0.30 (see risk below)         | met [I]  |
| t70        | belly / rear           | 0.24 / 0 (1)  | same  | light 0.30, rear engine black | met      |
| pz4h       | belly / rear           | 0.07 / 0 (1)  | same  | medium 0.10, rear engine black| met      |
| pz6e       | belly / rear           | 0.03 / 0 (1)  | same  | heavy 0.03, rear engine black | met      |
| blitz3_6   | all points             | unchanged     | same  | car rows (robz_mine_car)      | met      |

Wheel strikes (Z driver, 40 x 3 runs, before = after): 251 out 0.42, 222 out 0.67 (0.73 at 200 runs), Blitz 1.0;
the struck wheel black in 100 % of runs on all three. Unchanged, as asked.

### [I] / [T]

- [I] Risk: the Sd.Kfz. 222 has its engine at the rear in reality. With the brief's rule a mine under its rear
  belly now takes the armoured car roll 0.30 instead of "engine black, no knock-out". Only a burst that breaks
  the engine volume first still kills the engine. If the owner wants the rear rule for rear-engined armoured
  cars, a per-vehicle tag (engine front / rear) would be needed; no such tag exists now.
- [I] Anti-personnel mines (stuff mine too) also no longer roll the ammunition racks.
- [T] Game: drive a 251 over a Teller mine at the middle of the hull, 10 runs: no explosion or burn-out from the
  racks, knock-out about 3 in 10 (console alert robz_mine_ko). Same with the 222 at its rear.

## 2. 20 mm HE wears out sdkfz222 and sdkfz251_1 (NOT APPLIED)

Not applied, owner accepted the current behaviour 2026-12-11.

- Cause (from the compare, not re-traced): `safety_pool.inc` ~:1661-1667 robz_wp_cap_small caps a small shell
  only when the face rung is 15 mm or more; armoured car rungs are 10 to 16 mm (sdkfz251_1 sgf_16 sgr_8), so the
  full table runs (3 steps a hit, pool full at hit 4-5).
- Measured before (live tree, 50 runs): as the compare (sdkfz222 side, sdkfz251_1 every face out at 4/5/5).
- Proposed (if ever wanted) [I]: in gen_pool.js, for sg_c_small on a rung under 15 mm use cap 9 (never full) or
  the reduced table sg_capr; regenerate. Not measured.

## 3. Tiger front against 150 mm HE (NOT APPLIED)

Not applied, owner accepted the current behaviour 2026-12-11.

- Cause (from the compare): the straight-ahead hit meets body1; sg_c_big on the heavy front rung (90 mm) puts 7
  steps on hit 1 and 9.8 by hit 2, cap 10 (safety_pool.inc ~:985, ~:1695). Measured before: 2/2/3 (target 4/4/5).
- Proposed (if ever wanted) [I]: on rungs of 80 mm and up give sg_c_big band d/h about 3 steps a hit (4 hits to
  full); side and rear as they are. Pz IV H rows not chased (coordinator). Not measured.

## 4. Opel Blitz engine and fire from rifle-calibre and 12.7 mm ball (TRACE ONLY, nothing changed)

Measured (live tree, 50 runs x 30 hits at 50 m into the engine, petrol), same as the compare:

| Round          | Engine red hits | Engine black hits | Burns within 30 hits |
| -------------- | --------------- | ----------------- | -------------------- |
| 7.92 MG42 ball | 2/3/3           | 6/6/6             | never                |
| 12.7 M2 ball   | 1/2/2           | 2/3/3             | 78 % (middle hit 13) |
| 12.7 M2 AP     | 1/2/2           | 2/3/3             | 78 %                 |

- Engine black at 6 rifle-calibre hits: `car.inc:90-94` calls robz_car_ec_engine on every bullet pierce of the
  engine volume; count table `robz_redblack.inc:123-134` (sac_rb 1 step, sac_hmg 2; red at 3, black at 6). Wave 27
  build B, plan point 6, owner decision 7 ("red at 3 rifle rounds that reach it, black at 6"). Intended. Red
  shows at 2-3 because the old per-round break roll sac_rb 0.10 (`car.inc:65-67`) stays on top ("early luck").
- 12.7 mm burning 78 %: `car.inc:78-80` sac_hmg row `{if rand 0.05 {call "_burn"}}` per engine pierce;
  1 - 0.95^30 = 0.785. This row is from 2026-12-04 ("Fix the cars as well", calibre split of the bullet row),
  before wave 27; 1.30.10 had no fire row for non-incendiary bullets. Not a wave 27 side effect. 12.7 AP takes
  the same class (sac_hmg), hence the same 78 %.
- Left as is: the owner accepted the differences 2026-12-11.

## Not done here

- CHANGES.md, BALANCE.md and robz-open-items.md have no entry for this tune yet (left to the coordinator, who
  merges the wave 27 entries).
- Scratch note: `E:/arsenal-tmp/wave27/T/` already held files of an earlier worker T (2026-12-10, scan / fix /
  faults); none of them was overwritten. `backups/heavyhe/T/` also holds that worker's .def backups.

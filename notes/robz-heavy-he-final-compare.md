# RobZ heavy HE, mines and fragments: final compare (worker Z, wave 27)

Simulator only (armorsim, seeded). Nothing was run in the game. Nothing was changed in either mod.

- OLD = packed mod `mods/robz realism mod 1.30.10` in the game folder.
- NEW = snapshot of 2026-12-11 about 00:30 of `E:/RobZ Realism/robz realism mod 1.31.0`
  (frozen copy in `E:/arsenal-tmp/wave27/Z/snap/`, copy finished 00:18, before the armour edits of 00:40).
- NEW blasts carry the gun class tags (gc_he105, gc_he150, gc_he203) on the ammo in memory, as workers G and H did:
  the simulator reads the ammo tags of a blast, the engine reads the gun tags.
- Driver and raw data: `E:/arsenal-tmp/wave27/Z/drive.js`, `analyse.js`, `out/*.json`, casecompare in `cc/`.
- Samples: direct hits 50 runs x 10 to 20 hits; mixed 40 (NEW) / 100 (OLD) runs; near miss 60 runs x 3 bursts;
  mines 3 x 40 runs plus one 200-run pass for the facts of the runs that went out; MG 50 runs x 30 hits;
  size and mantlet 50 runs. Shares are +-7 points at 50 runs.
- Hit numbers are written 10 % / middle / 90 % of runs; `n` = not within the hits run. "h1" = share out on hit 1.
- Not run: 152 mm (dropped for time; E has it), a super heavy tank (the main mod has none, worker T).

Verdict words: **met** (inside the target), **near** (within about one hit or 10 points, or met with a caveat),
**missed** (outside the target). Verdict count: 54 met, 12 near, 4 missed (70 table rows with a target, all points).

## 1. HE direct hits

Out of action, hits 10/50/90 and share out on hit 1. Faces: front (straight ahead, centre), side (hull side),
rear (straight behind, hull), turret (straight ahead, turret).

| Unit       | Shell  | Face   | OLD hits | OLD h1 | NEW hits | NEW h1 | Target                          | Verdict |
| ---------- | ------ | ------ | -------- | ------ | -------- | ------ | ------------------------------- | ------- |
| t70        | 150 HE | front  | 1/1/1    | 100 %  | 1/1/1    | 100 %  | light: nearly always out, hit 1 | met     |
| t70        | 150 HE | side   | 1/1/1    | 100 %  | 1/1/1    | 100 %  | light: nearly always out, hit 1 | met     |
| t70        | 150 HE | rear   | 1/1/1    | 100 %  | 1/1/1    | 100 %  | light: nearly always out, hit 1 | met     |
| t70        | 150 HE | turret | 1/1/1    | 100 %  | 1/1/1    | 100 %  | light: nearly always out, hit 1 | met     |
| pz4h       | 150 HE | front  | 1/2/2    | 22 %   | 1/1/2    | 64 %   | medium: 60-70 % h1, rest 2-3    | met     |
| pz4h       | 150 HE | side   | 1/3/3    | 32 %   | 1/1/2    | 78 %   | medium: 60-70 % h1, rest 2-3    | near    |
| pz4h       | 150 HE | rear   | 1/1/1    | 100 %  | 1/1/1    | 100 %  | medium: 60-70 % h1, rest 2-3    | near    |
| pz4h       | 150 HE | turret | 1/5/n    | 14 %   | 1/2/2    | 48 %   | medium: 60-70 % h1, rest 2-3    | near    |
| pz6e       | 150 HE | front  | 1/2/3    | 14 %   | 2/2/3    | 0 %    | heavy front 4/4/5               | missed  |
| pz6e       | 150 HE | side   | 1/2/3    | 24 %   | 2/2/3    | 0 %    | heavy side 2/2/3                | met     |
| pz6e       | 150 HE | rear   | 1/3/3    | 24 %   | 2/2/3    | 0 %    | (as side)                       | met     |
| pz6e       | 150 HE | turret | 1/5/n    | 14 %   | 2/2/6    | 0 %    | turret near the side figure     | near    |
| t70        | 20 HE  | all    | n/n/n    | 0 %    | n/n/n    | 0 %    | 20 mm HE never kills by wear    | met     |
| pz4h       | 20 HE  | all    | n/n/n    | 0 %    | n/n/n    | 0 %    | 20 mm HE never kills by wear    | met     |
| pz6e       | 20 HE  | all    | n/n/n    | 0 %    | n/n/n    | 0 %    | 20 mm HE never kills by wear    | met     |
| sdkfz222   | 20 HE  | side   | n/n/n    | 0 %    | 4/5/5    | 0 %    | 20 mm HE never kills by wear    | missed  |
| sdkfz251_1 | 20 HE  | all    | n/n/n    | 0 %    | 4/5/5    | 0 %    | 20 mm HE never kills by wear    | missed  |
| pz4h       | 75 HE  | side   | n/n/n    | 0 %    | 7/8/8    | 0 %    | side hits still do wear         | met     |
| pz6e       | 75 HE  | side   | n/n/n    | 0 %    | n/n/n    | 0 %    | side hits still do wear         | near    |

Wear after each hit (sum of the step tags of every part pool, NEW, means over runs):

| Unit | Shell  | Face  | Hit 1 | Hit 2 | Hit 3 | Hit 4 | Hit 5 | Hit 6 | Note                                    |
| ---- | ------ | ----- | ----- | ----- | ----- | ----- | ----- | ----- | --------------------------------------- |
| t70  | 20 HE  | side  | 2     | 4     | 6     | 6     | 6     | 6     | cap 6 holds                             |
| pz4h | 20 HE  | side  | 2     | 4     | 6     | 6     | 6     | 6     | cap 6 holds                             |
| pz6e | 20 HE  | side  | 0     | 0     | 0     | 0     | 0     | 0     | no wear                                 |
| pz4h | 75 HE  | side  | 1     | 3     | 4     | 6     | 7     | 9     | out at hit 7-8                          |
| pz6e | 75 HE  | side  | 0     | 0     | 0     | 1     | 1     | 1     | quarter steps only: one step per 4 hits |
| pz6e | 105 HE | side  | 0     | 0     | 0     | 1     | 1     | 1     | same as 75 mm on the Tiger              |
| pz6e | 150 HE | front | 7     | 9.8   | 10    | 10    | 10    | 10    | full on hit 2-3                         |

Other direct rows (no owner figure; for reference):

| Unit       | Shell  | Face  | OLD hits | OLD h1 | NEW hits | NEW h1 | What changed                        |
| ---------- | ------ | ----- | -------- | ------ | -------- | ------ | ----------------------------------- |
| t70        | 75 HE  | side  | 5/5/5    | 0 %    | 1/1/1    | 100 %  | light side plate taken on hit 1     |
| pz4h       | 105 HE | front | 2/5/5    | 6 %    | 5/5/6    | 0 %    | slower, by wear only                |
| pz4h       | 105 HE | side  | 2/3/3    | 4 %    | 3/3/3    | 0 %    | by wear on hit 3                    |
| pz6e       | 105 HE | side  | 9/n/n    | 0 %    | 6/n/n    | 2 %    | Tiger mostly holds 105 mm           |
| pz6e       | 203 HE | front | 2/2/2    | 0 %    | 1/1/1    | 100 %  | 203 mm now takes a Tiger on hit 1   |
| sdkfz222   | 75 HE  | side  | 1/1/1    | 100 %  | 1/1/1    | 100 %  | "explodes" 78 % (cook-off, see 2.2) |
| sdkfz251_1 | 75 HE  | side  | 1/1/1    | 100 %  | 4/4/4    | 0 %    | half-track side now holds 3 hits    |
| blitz3_6   | 75 HE  | any   | 1/1/1    | 100 %  | 1/1/1    | 100 %  | explodes 100 % in both              |

### 1.1 Mixed shell sizes in one pool

Front and side, 12 hits, the order repeats. NEW pool sum after hits 1 to 4 in the last column.

| Unit | Order          | Face  | OLD hits | OLD h1 | NEW hits | NEW h1 | NEW wear 1..4    | Verdict (sizes add up) |
| ---- | -------------- | ----- | -------- | ------ | -------- | ------ | ---------------- | ---------------------- |
| t70  | 75 > 75 > 150  | front | 3/3/3    | 0 %    | 3/3/3    | 0 %    | 3, 6, 10, 10     | met                    |
| pz4h | 75 > 75 > 150  | front | 3/6/6    | 0 %    | 3/3/6    | 0 %    | 0, 1, 9.8, 9.8   | met                    |
| pz4h | 75 > 75 > 150  | side  | 3/9/9    | 0 %    | 3/3/4    | 0 %    | 1, 3, 9.7, 10    | met                    |
| pz4h | 105 > 150 > 75 | side  | 2/4/4    | 2 %    | 2/2/2    | 0 %    | 3, 9.8, 10, 10   | met                    |
| pz4h | 150 > 105 >105 | side  | 1/3/3    | 25 %   | 1/1/2    | 83 %   | 9.8, 9.9, 10, 10 | met                    |
| pz6e | 105 > 150 > 75 | front | 2/5/8    | 2 %    | 5/5/8    | 0 %    | 0, 7, 7, 7       | near                   |
| pz6e | 150 > 105 >105 | side  | 1/4/7    | 20 %   | 4/4/7    | 0 %    | 7, 7, 7, 9.8     | near                   |

On the Tiger the 105 and 75 mm hits after a 150 add almost nothing (quarter steps), so the pool waits for the next 150.

## 2. Near misses (203 and 150 mm, ground burst beside the left side)

Per burst: out of action / explodes / black parts (mean). Three bursts at the same point, 60 s apart.

| Unit       | Shell | m   | OLD b1       | NEW b1     | NEW b2      | NEW b3      | Target: b1 = 0      | Verdict |
| ---------- | ----- | --- | ------------ | ---------- | ----------- | ----------- | ------------------- | ------- |
| t70        | 203   | 1   | 100/80 %/11  | 0/0 %/1.8  | 100/0 %/12  | 100/0 %/12  | no destroy, no expl | met     |
| t70        | 203   | 10  | 0/0 %/0      | 0/0 %/0    | 0/0 %/0.6   | 0/0 %/1.2   | no destroy, no expl | met     |
| pz4h       | 203   | 1   | 100/0 %/1    | 0/0 %/11.3 | 95/0 %/20.3 | 100/0 %/22  | no destroy, no expl | met     |
| pz4h       | 203   | 5   | 0/0 %/0      | 0/0 %/5    | 0/0 %/11.3  | 2/0 %/12.7  | no destroy, no expl | met     |
| pz6e       | 203   | 1   | 0/0 %/0      | 0/0 %/7.3  | 0/0 %/7.8   | 0/0 %/8     | no destroy, no expl | met     |
| pz6e       | 203   | 5   | 100/58 %/17  | 0/0 %/6    | 0/0 %/6.7   | 0/0 %/7.2   | no destroy, no expl | met     |
| sdkfz251_1 | 203   | 1   | 100/50 %/5   | 0/0 %/5    | 100/0 %/9.8 | 100/0 %/9.9 | no destroy, no expl | met     |
| sdkfz251_1 | 203   | 10  | 100/57 %/4.8 | 0/0 %/1    | 90/0 %/8.3  | 100/0 %/9.3 | no destroy, no expl | met     |
| sdkfz251_1 | 150   | 1   | 100/0 %/1    | 0/0 %/0.5  | 52/0 %/5.8  | 82/0 %/8.3  | no destroy, no expl | met     |
| sdkfz222   | 203   | 1   | 100/80 %/5.8 | 0/0 %/5.3  | 100/62 %/9  | 100/62 %/9  | no destroy, no expl | met     |
| sdkfz222   | 203   | 10  | 100/63 %/4.9 | 0/0 %/2    | 98/72 %/8.9 | 100/73 %/9  | no destroy, no expl | met     |
| sdkfz222   | 150   | 5   | 0/0 %/0      | 0/0 %/1.1  | 92/53 %/8.5 | 98/60 %/8.9 | no destroy, no expl | met     |
| blitz3_6   | 203   | 1   | 100/100 %/9  | 100/0 %/7  | 100/0 %/7   | 100/0 %/8.6 | no destroy, no expl | near    |
| blitz3_6   | 203   | 20  | 100/0 %/0    | 100/0 %/0  | 100/0 %/0   | 100/0 %/1   | no destroy, no expl | near    |
| pak40      | 203   | 5   | 100/100 %/5  | 0/0 %/2.8  | 100/0 %/5   | 100/0 %/5   | no destroy, no expl | met     |
| lefh18     | 150   | 2.5 | 0/0 %/0      | 0/0 %/1.5  | 100/0 %/5   | 100/0 %/5   | no destroy, no expl | met     |
| marder_3h  | 203   | 5   | 100/38 %/12  | 0/0 %/0    | 100/0 %/13  | 100/0 %/13  | no destroy, no expl | met     |

- Burst 1 in NEW: dead 0 and explodes 0 on all 9 units at every distance (1 to 30 m). Blitz: "out" 100 % on burst 1
  up to 20 m but not destroyed and no black part at 20 m (soft truck, crew and tyres) [I]; OLD destroyed it.
- Burst 2 finishes light vehicles, guns and the Marder within 5 to 10 m (dead 100 %); the Pz IV only at 1 m;
  the Tiger never (black parts 6 to 8, none fatal). 150 mm at 1 m: t70, pz4h, pz6e never out in 3 bursts.
- All rows: `E:/arsenal-tmp/wave27/Z/out/near_new.json` and `near_old.json`.

### 2.1 Fragments (NEW, burst 1)

Share of runs with a report on burst 1: track (Shell Fragments: Track), gun (Shell Fragments: Gun), open crew
(Near burst report). "Both" = a fragment report and a Near Miss report on the same burst.

| Unit       | Shell | 5 m track/gun/crew | 10 m      | 20 m     | 30 m     | Both (any m) | Verdict |
| ---------- | ----- | ------------------ | --------- | -------- | -------- | ------------ | ------- |
| t70        | 203   | 0/18/37 %          | 7/17/12 % | 2/5/5 %  | 3/2/2 %  | 0 %          | met     |
| t70        | 150   | 5/12/13 %          | 3/2/13 %  | 2/0/0 %  | 0/0/0 %  | 0 %          | met     |
| pz4h       | 203   | 0/7/42 %           | 18/0/18 % | 2/0/3 %  | 2/0/2 %  | 0 %          | met     |
| pz4h       | 150   | 7/0/13 %           | 0/0/15 %  | 2/0/0 %  | 0/0/0 %  | 0 %          | met     |
| pz6e       | 203   | 8/0/42 %           | 5/0/25 %  | 2/0/3 %  | 2/0/2 %  | 0 %          | met     |
| sdkfz251_1 | 203   | 0/0/63 %           | 0/0/55 %  | 3/0/25 % | 2/0/12 % | 0 %          | met     |
| sdkfz251_1 | 150   | 7/0/60 %           | 2/0/67 %  | 2/0/7 %  | 0/0/0 %  | 0 %          | met     |
| marder_3h  | 203   | 0/18/70 %          | 20/0/48 % | 3/0/32 % | 0/0/10 % | 0 %          | met     |
| marder_3h  | 150   | 7/0/72 %           | 3/0/60 %  | 0/0/8 %  | 0/0/0 %  | 0 %          | met     |

- Long range rolls exist (2 to 3 % at 20 to 30 m) as the owner asked. Gun hits come mostly from 203 at 2.5 to 5 m.
- One burst never rolled both G's close band and H's core: "both" is 0 in all 108 NEW rows. The guard is
  robz_nearmiss.inc:97 (nm_mark adds rf_t0 rf_g0 on a core) read by robz_frag.inc:74 and :94.

### 2.2 Explain: the sdkfz222 "explodes" after burst 2 or 3

It is the slow cook-off of the burnt-out wreck, not an explosion of the vehicle. The facts of every exploding
run are the same set: crew leaves, every part destroyed, burns, fire area, tag burned, plus 1.3 to 2.1 small
blastwaves per run; no tank_die, no hull blast. The path:

1. Burst 2 inside the near-miss window on a vehicle worn by burst 1 (tag rz_nm_1): the death event is turned into a
   quiet wreck, `robz_nearmiss_cap.inc:119-125` (explosion -> rz_nm_q + robz_nx_burnout), :133-160 (mp_destroy,
   destroy_energy_overload, pool knock-out let through with rz_nm_q).
2. `vehicle.inc:1251-1303` robz_nx_burnout: crew bails, 12 s fire, components destroyed at 7 s, able exploded, then
   `{call "robz_ck_start"}` (vehicle.inc:1303).
3. `robz_cookoff.inc:209-233` robz_ck_start: the 20 mm rounds left aboard are kind c, `robz_cookoff.inc:23`:
   first event at 40 +-30 s, each with 0.5 chance of the round's own HE blast. Those blastwaves inside the 60 s
   window are what the simulator counts as "explodes".

So the share (0.52 to 0.73) is the chance that a 20 mm round pops within 60 s. The 251 and the Marder burn out the
same way but carry no c or s kind in their box, so they show 0 %. Side alerts on the 222: robz_prop_mass_under_empty
fires in 92 to 100 % of these runs (robz_cookoff.inc:304, the simulator's mass is the def mass without load [I]) and
robz_pool_ko_twice in 28 to 55 % on burst 3 (safety_pool.inc:1913-1917, a pool filling on a wreck).

## 3. AT mines

Out of action after one mine. belly_ground = burst on the ground under the centre (worker F geometry);
belly_hull = burst just under the hull bottom (worker H geometry); belly_front / belly_rear = ground under the front
half / under the engine. OLD mine blast energy is 6.1 at the hull, NEW is 40 (mine data changed), so OLD tanks show 0.

| Unit          | Strike       | OLD                | NEW  | NEW (200 runs) | Target                      | Verdict |
| ------------- | ------------ | ------------------ | ---- | -------------- | --------------------------- | ------- |
| t70           | belly ground | 0 %                | 24 % | 25 %           | light 0.30                  | met     |
| pz4h          | belly ground | 0 %                | 14 % | 7 %            | medium 0.10                 | met     |
| pz6e          | belly ground | 0 %                | 4 %  | 3 %            | heavy 0.03                  | met     |
| sdkfz251_1    | belly ground | 100 %              | 28 % | 33 %           | armoured car 0.30           | met     |
| sdkfz251_1    | belly hull   | 0 %                | 77 % | 86 %           | armoured car 0.30           | missed  |
| sdkfz222      | belly ground | 100 %              | 28 % | 33 %           | armoured car 0.30           | met     |
| blitz3_6      | belly ground | 100 %              | 42 % | 49 %           | car: 0.5 through blast_body | met     |
| t70/pz4h/pz6e | track left   | 0 %                | 0 %  | 0 %            | track black, no knock-out   | met     |
| t70/pz4h/pz6e | belly rear   | 0 %                | 0 %  | 0 %            | engine black, no knock-out  | met     |
| 251/222/blitz | under wheel  | 100 % (222, blitz) | 0 %  | 0 %            | wheel torn and black        | met     |

Track strike: the track part is black in 100 % of NEW runs (all three tanks). Under a wheel: the wheel is black in
100 % (251, 222, blitz). Rear belly on tanks: engine black 100 %, no knock-out.

### 3.1 Explain: sdkfz251_1 belly knock-out 0.25 (worker F) against 0.81 (worker H)

Both numbers are right for their burst point. The rows that fire differ by the side the script gives the burst:

- F geometry (ground under the centre): first broken plate is the body, `hit_side front` -> robz_mine_belly
  (`robz_mine.inc:155-172`): class roll 0.30 (`robz_mine.inc:111`), knock-out 28 to 33 %, alert robz_mine_ko.
- H geometry (0.35 m under the hull bottom, same x = 0): the burst point sits on the model origin; the script picks
  front or back by the position of the point (`robz_mine.inc:194-196`) and gets back in 74 % of runs. That calls
  robz_mine_rear (`robz_mine.inc:141-151`): engine destroyed, hull held, no class roll. The black engine then burns
  (burns 74 %), the burn-out destroys every part and the crew leaves (alert robz_open_dead_vehicle 71 %). The other
  26 % take the belly path with its 0.30 roll. Union: 0.77 to 0.86.
- Not double counting: robz_mine_ko and the burn-out never come in the same run (26 % + 74 % split).
  Not the wheel tear: no wheel is black in these runs, and a burst under a wheel gives 0 % knock-out.
- The fault: robz_mine.inc line 30 and 193-195 take "behind the origin" or the engine volume as the rear engine half.
  That holds for rear-engined tanks. The 251 and the 222 have the engine in front, so a burst under their middle or
  rear is read as an engine strike and a burst under the engine as a belly strike.

Proposed fix (not applied): in robz_mine_break, for units tagged armored_car (half-tracks and armoured cars) send
every body plate to robz_mine_belly and keep robz_mine_rear only for `volume "engine"`; or give a body plate within
about 0.5 m of the origin to the belly path for every class. Expected 251 belly knock-out then 0.30 at any height.

## 4. MG and light cannon into the Blitz engine (front, 50 m, 30 hits)

Engine broken (red) hits, engine destroyed (black) hits, burns (hits 10/50/90, share of runs within 30
hits). Petrol is the
Blitz as made; diesel = the same truck with fuel_diesel and ff_diesel set before the first hit.

| Fuel   | Round              | OLD broken | OLD black  | OLD burns | NEW broken | NEW black | NEW burns    |
| ------ | ------------------ | ---------- | ---------- | --------- | ---------- | --------- | ------------ |
| petrol | 7.92 ball (MG42)   | 11/11/11   | never      | never     | 2/3/3      | 6/6/6     | never        |
| petrol | 7.92 AP (MG42)     | 1/2/7      | 1/8/n 54 % | 1/2/7     | 1/3/3      | 6/6/6     | never        |
| petrol | 7.62 B-32 API (DT) | -          | -          | -         | 1/2/3      | 1/2/6     | 1/2/10 100 % |
| petrol | 12.7 ball (M2)     | 9/9/9      | never      | never     | 1/2/2      | 2/3/3     | 2/13/n 78 %  |
| petrol | 12.7 AP (M2)       | 1/2/7      | 1/8/n 54 % | 1/2/7     | 1/2/2      | 2/3/3     | 2/13/n 78 %  |
| petrol | 12.7 M8 API (M2)   | 1/2/7      | 1/8/n 54 % | 1/2/7     | 1/1/2      | 1/1/3     | 1/1/4 100 %  |
| petrol | 12.7 B-32 (DShK)   | 1/2/7      | 1/8/n 54 % | 1/2/7     | 1/1/2      | 1/1/3     | 1/1/4 100 %  |
| petrol | 14.5 (PTRD)        | 1/1/1      | 1/n/n 48 % | 1/1/2     | 1/1/1      | 1/2/2     | 1/6/19 94 %  |
| petrol | 20 AP (KwK30)      | 1/1/1      | 1/n/n 48 % | 1/1/2     | 1/1/1      | 1/1/1     | 1/1/3 100 %  |
| petrol | 20 HE (KwK30)      | never      | never      | never     | 3/3/3      | 3/3/3     | 3/3/5 100 %  |
| diesel | 7.62 B-32 API (DT) | -          | -          | -         | 1/3/3      | 2/6/6     | 2/8/n 88 %   |
| diesel | 12.7 M8 API (M2)   | 1/2/7      | 1/8/n 54 % | 1/2/7     | 1/1/2      | 1/3/3     | 1/4/10 100 % |
| diesel | 12.7 B-32 (DShK)   | 1/2/7      | 1/8/n 54 % | 1/2/7     | 1/1/2      | 1/3/3     | 1/4/10 100 % |
| diesel | all other rounds   | as petrol  | as petrol  | as petrol | as petrol  | as petrol | as petrol    |

- Fire shares (NEW, share of runs burning within 30 hits): petrol: ball 7.92 0 %, AP 7.92 0 %, 12.7 ball and AP 78 %,
  API 100 %, 14.5 94 %, 20 mm 100 %. Diesel: the same except the incendiary rounds burn later (DT API 88 % from
  100 %, middle hit 8 from 2; 12.7 API middle hit 4 from 1). Engine fire against fuel fire cannot be split from the
  facts kept; "fuel broken" comes with "burns" in every burning run [I].
- OLD had no DT B-32 row (the ammo name did not resolve in OLD).
- No owner figure for this point; the surprises are in the ranked list.

## 5. AP and blast size: damage and stun (owner question)

> "damage chances and stun chances are still all affected by penetrating shell size and type and by blast sizes yes?"

Answer, from one hit measured 1 s after: **crew and part damage yes, stun only partly.**

| Pz IV H, rear hull (penetrates) | Crew dead (mean) | Stun share | Parts broken | Parts black | Out on hit 1 |
| ------------------------------- | ---------------- | ---------- | ------------ | ----------- | ------------ |
| 37 mm AP (PaK 36)               | 1.40             | 0.56       | 1.04         | 0.66        | 40 %         |
| 45 mm APHEBC (20-K)             | 1.40             | 0.56       | 1.04         | 0.66        | 40 %         |
| 75 mm APCBC (KwK 40)            | 1.94             | 0.66       | 1.58         | 0.78        | 98 %         |
| 76 mm BR-350A APHE (F-34)       | 1.60             | 0.56       | 1.48         | 0.74        | 96 %         |
| 88 mm APCBC (KwK 36)            | 1.86             | 0.58       | 1.80         | 0.82        | 100 %        |
| 122 mm APHE / APHEBC (D-25T)    | 2.16             | 0.64       | 2.06         | 1.02        | 100 %        |

| Pz IV H, side hull | Crew dead | Stun | Parts broken | Parts black | Out h1 |
| ------------------ | --------- | ---- | ------------ | ----------- | ------ |
| 75 mm APCBC        | 1.90      | 0.42 | 1.60         | 0.10        | 76 %   |
| 88 mm APCBC        | 2.28      | 0.52 | 4.02         | 2.16        | 76 %   |
| 122 mm APHE        | 2.02      | 0.56 | 4.72         | 2.46        | 84 %   |

| Pz IV H, HE | Side: crew/stun/black | Front: crew/stun/black | 1 m: stun/black | 5 m: stun/black |
| ----------- | --------------------- | ---------------------- | --------------- | --------------- |
| 75 mm       | 0 / 0 / 1             | 0 / 0 / 0              | 0 / 0           | 0 / 0           |
| 105 mm      | 0.02 / 0.08 / 5       | 0 / 0 / 2.3            | 0 / 5           | 0.10 / 0        |
| 150 mm      | 0 / 1.00 / 5          | 0.32 / 1.00 / 2.6      | 0.02 / 5        | 0.04 / 5        |
| 203 mm      | 3.50 / 1.00 / 9.6     | 0.58 / 1.00 / 3.9      | 0.14 / 10.6     | 0.12 / 5        |

- Crew loss and part damage climb with calibre and with the HE class, both for AP and blast. 37 and 45 mm (the 45
  is an APHEBC, a small bursting charge) give the same numbers here: the shell type adds little at that size.
- Stun after an AP penetration is flat: 0.52 to 0.66 from 37 to 122 mm. Stun after a direct HE hit has a step
  between 105 (0.08) and 150 mm (1.00); a near burst stuns little (0 to 0.26 at 1 m).
- Stun in OLD (stopped or turr_jummed tags) cannot be compared row by row with NEW robz_stun; OLD showed 0.5 to 1.0.
- Verdict for the question: damage met, stun near (it does not scale with AP size).

### 5.1 casecompare A1 and X, OLD against NEW (2 seeds x 100)

Full tables: `E:/arsenal-tmp/wave27/Z/cc/A1.md`, `X.md`, `differences.md`.

| Group                   | Moved | Out OLD | NEW     | 1st plate moved | Why                                    |
| ----------------------- | ----- | ------- | ------- | --------------- | -------------------------------------- |
| t70 37 mm AP            | 12    | 19 %    | 29 %    | 10              | front ricochets (r81); side, rear more |
| t70 75 mm AP            | 12    | 55 %    | 77 %    | 9               | more black parts, burns after pierce   |
| Pz IV H 75 mm AP        | 15    | 40 %    | 64 %    | 6               | turret shots meet the mantlet first    |
| Pz IV H 88 mm AP        | 12    | 51 %    | 74 %    | 6               | as 75 mm                               |
| Tiger 88 mm AP          | 6     | 50 %    | 75 %    | 9               | as 75 mm                               |
| Tiger 88 mm APCR        | 11    | 18 %    | 58 %    | 9               | more pierce, more parts black          |
| half-track 20 / 37 AP   | 5     | 34-55 % | 67-70 % | 6               | thin plates, more fires                |
| X: Pz IV H 75 mm chains | 4     | 28 %    | 74 %    | 2               | wear and fire rows added               |
| X: Tiger 28/32 cm 3 m   | 1     | 100 %   | 0 %     | 1               | near-miss rule (H), class-by-energy    |
| X: Blitz 75 mm AP       | 1     | 100 %   | 0 %     | 1               | NEW ray found no hit (geometry) [I]    |

## 6. Mantlet: elevation jam and gun break

Hit 1 on the mantlet, read 5 s after (the jam frees after 90 s). Chain: gun broken hits over 10 hits.

| Unit | Round     | OLD jam | OLD gun brk | NEW jam | NEW gun brk | NEW gun black | NEW chain gun brk | Verdict |
| ---- | --------- | ------- | ----------- | ------- | ----------- | ------------- | ----------------- | ------- |
| pz4h | 37 mm AP  | 0       | 0.44        | 0       | 0.52        | 0             | 1/1/3             | met     |
| pz4h | 75 mm AP  | 0       | 1.00        | 0.24    | 1.00        | 0.02          | 1/1/1             | met     |
| pz4h | 88 mm AP  | 0       | 1.00        | 0.48    | 1.00        | 0.06          | 1/1/1             | met     |
| pz4h | 150 mm HE | 0       | 0           | 0       | 0.76        | 0.40          | 1/1/2             | near    |
| pz6e | 88 mm AP  | 0       | 1.00        | 0       | 1.00        | 0             | 1/1/1             | near    |
| pz6e | 150 mm HE | 0       | 0           | 0       | 0.72        | 0.30          | 1/1/2             | near    |
| t70  | 75 mm AP  | -       | -           | 0.30    | 0.34        | 0.02          | 1/1/3             | met     |
| t70  | 88 mm AP  | -       | -           | 0.32    | 0.48        | 0.04          | 1/1/2             | met     |

- Penetration jams the elevation in 14 to 48 % and breaks the gun; size helps (75 -> 88: 0.24 -> 0.48 on the Pz IV).
- HE on the mantlet breaks the gun (0.72 to 0.76 at 150 mm) but never jammed in these runs: the wear jam rolls only
  on a mantlet pool at step 5 to 9 (safety_pool.inc:1719-1720), and one 150 mm hit goes past that band.
- Tiger: the gun breaks from 88 mm AP on the mantlet but no jam: the mantlet is not pierced, the gun part is reached
  another way [I].
- The t70 has no part named mantlet in OLD; OLD rows are empty there.

## 7. Misses and surprises, ranked

1. **sdkfz251_1 mine knock-out 0.86 with the burst under the hull** (missed, 0.30 wanted). Cause: robz_mine.inc:194-196
   front/back by position, :141-151 rear path, line 30 assumes a rear engine. Tune: armoured cars take the belly
   path for every body plate; robz_mine_rear only for volume engine (section 3.1).
2. **20 mm HE wears out the 222 and the 251 in 4 to 5 hits** (missed). Cause: safety_pool.inc:1661-1667
   robz_wp_cap_small gives cap 6 only when the face rung is 15 mm or more; armoured car rungs are 10 to 16 mm
   (safety_pool.inc:984, 1023 and the def sgf_/sgr_ tags), so the full table runs, 3 steps a hit, pool full at 10.
   Tune: for sg_c_small on a rung under 15 mm use cap 9 (never full) or the reduced table sg_capr.
3. **Tiger front 2/2/3 from 150 mm** (missed, 4/4/5 wanted; worker E measured 4/4/4 at another aim point [I]).
   Cause: the straight-ahead hit meets body1 first; sg_c_big on the heavy front rung (90 mm, safety_pool.inc:985)
   puts 7 steps on hit 1 and 9.8 by hit 2, cap 10 (safety_pool.inc:1695). Tune: on rung 80 mm and up give sg_c_big
   band d/h about 3 steps (4 hits to full) and leave side and rear as they are (they meet 2/2/3).
4. **Rifle-calibre ball now kills the Blitz engine** (no target; surprise): engine broken at hit 2-3 and black at 6
   from MG42 ball, OLD broken at 11 and never black. 12.7 ball sets the truck burning in 78 %. Cause not traced in
   this job (new engine and fuel rows of wave 27, robz_fuelfire.inc) [I]. Tune: ball rounds 7.62/7.92 should only
   break (red) a truck engine, black from AP or 12.7 and up.
5. **sdkfz222 and Blitz "explode"** after a direct 75 mm HE hit (222 70 to 78 %, Blitz 100 % in both versions). 222:
   slow cook-off pops (2.2). Blitz: a script blastwave of energy 20, radius 10-25 m, from its load [I]; as in OLD.
   Tune: none for the 222 unless the owner wants no pops inside 60 s; check the Blitz load tags in game.
6. **Diesel changes only incendiary rounds** (surprise): ball and AP burn the same on diesel and petrol (12.7 ball 78 %
   both). If diesel should resist fire from non-incendiary hits too, robz_fuelfire.inc needs a diesel row for them.
7. **Stun after AP penetration does not grow with calibre** (near): 0.52 to 0.66 from 37 to 122 mm. Tune: scale the
   crew_shock time or chance by calibre class (general_scripts_defines.inc:346, robz_stun) if the owner wants it.
8. **Alert noise on wrecks**: robz_pool_ko_twice 28 to 55 % on burst 3 of the 222 (a pool fed on a destroyed
   vehicle, safety_pool.inc:1913-1917) and robz_prop_mass_under_empty on almost every cook-off in the simulator.
   Tune: skip the blast pool feed (safety_pool.inc:1788) when tagged destroyed.
9. **t70 dies to one 75 mm HE side or rear hit** (OLD 5 hits). Wear 7 on hit 1 plus a broken side plate. No owner
   figure; mention because light tanks were "nearly always out" only for 150 mm.
10. **Pz IV 150 mm side 78 % and rear 100 % on hit 1** (near): slightly over the 60-70 % band; the front is 64 %.
11. **Mantlet HE never jams** (near): the jam roll sits on pool steps 5 to 9 only.

## 8. What the simulator cannot show [T] (game checks)

- The gun class tags: the game reads them from the gun files, the simulator from the ammo (overlay above). Check in
  game that a 150 mm howitzer blast fires the gc_he150 rows (console alerts of robz_nearmiss.inc).
- Burst 1 never killing: check with a 203 mm howitzer on a 222 and a Blitz at 5 m; watch for crew bailing on the
  Blitz (the simulator calls it out of action).
- The 222 cook-off pops: count the visible pops and their timing (40 +-30 s) on a 222 finished by a second near miss.
- The 251 mine: drive a 251 over an AT mine at the middle of the hull and read which line the console shows
  (robz_mine_ko or engine destroyed). The hit side of a blast point is taken from the engine, not the simulator.
- Wheel tear and track tear pieces, the speed cut after a track strike, pathing on a torn wheel.
- Elevation jam: ik_enable gun_rot freeze and the release after 90 s; does the AI still fire.
- Fire on the Blitz: engine fire against fuel fire, and the diesel rows, with real MG fire at 50 m.
- Stun: the crew_shock time in game against the simulator's tag share.
- Multiplayer sync of all random rolls (no simulator view).

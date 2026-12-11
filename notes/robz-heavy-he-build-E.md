# RobZ heavy HE, build E: 149 mm class direct hits, side wear, merges (2026-12-10)

Owner: "very large hits 149+ with direct hits should be more consistent and cause more damage."
Plan point 1, build-order step 4 E. Nothing here ran in the game: all numbers [I], checked in armorsim S4 only [T].

## Files changed (mod resource/set/interaction_entity)

| file                                | change                                                              | lines |
|-------------------------------------|---------------------------------------------------------------------|-------|
| tank/safeties/safety_bighe.inc      | NEW: robz_bighe_direct, minimum band, sure part damage, crew roll   | 293   |
| tank.inc                            | include bighe; KO lottery off for sp_c_maximum (3 rows); fg seat    | +26   |
|                                     | kills off for sp_c_maximum; CD mantlet pierce; CD gun repair frees  |       |
|                                     | elevation jam; I fuel volume pierce                                 |       |
| tank/tank_light/medium/heavy.inc,   | ("robz_bighe_direct") after robz_pool_direct; G ("robz_frag_part")  | +6    |
| tank/tank_armoredcar.inc            | first in {on blast}; I fire_engine sac_rinc 0.20, sac_hinc 0.40     | each  |
| tank/safeties/safety_fire.inc       | I: robz_ff_fuel_mark + ffx_dsl in robz_fire_engine_pierce           | +4    |
| tank/safeties/safety_pool.inc       | regenerated (sg_c_mid, sg_capr reduced table), same line count      | 0     |

Pool generator with my changes: E:/arsenal-tmp/wave27/E/gen/gen_pool.js (CD original untouched; it must take
these changes before CD regenerates, or the side wear is lost). safety_rungs.inc: not changed.
Backups: E:/RobZ Realism/backups/heavyhe/E/resource/set/interaction_entity/ (7 files).
Patcher (byte-safe, re-runnable on a fresh copy): E:/arsenal-tmp/wave27/E/patch_e.js.

## Rules

- 149+ class by stuff: c3 shell_super, c2 size_maximum, c1 shell_maximum; HE direct hits (stuff fg) only.
- Group: turret pool if the first part met is turret, mantlet, gun, gun2 or turret drive (and the unit has a
  turret part), else body pool. Light and armoured car: out. Medium c1: out 0.65, else 6 steps; c2/c3 out.
  Heavy c1: front hold 0.3 + 2 steps 10 q; side and turret hold 0.3 + 6 steps; rear 4 steps. c2/c3 heavier.
  Super heavy c1: front 1 step 10 q, else 3 steps (not simulated).
- Sure part damage: gun (turret group), turret drive, transmission (front), track of the side (side), engine
  (rear); crew shock 12 / 15 s; one crew roll 0.25 / 0.5.
- Side wear: size_small (75-88 mm HE) that reaches the plate (band d, h, l2) is class sg_c_mid: cap 10, light
  tank and armoured car the full table, medium and up the reduced table sg_capr (d 1 step 10 q, h 1 step 3 q,
  l2 15 q). size_minimum (20-50 mm) keeps cap 6. My pick [I]: Pz IV H side 75 out at about 10 hits, T-70 front
  75 at 4-5; 20 mm HE never takes a tank out by wear.

## Alerts (con "ROBZ-ALERT ...", all in safety_bighe.inc)

| name                     | condition                                                          |
|--------------------------|--------------------------------------------------------------------|
| robz_bighe_double        | second run for one unit inside 0.05 s; second run skipped          |
| robz_bighe_class_unknown | 149+ hit on a unit with no class tag or flag; medium rule used     |
| robz_bighe_part_unknown  | first volume met fed no pool part; body pool, no part roll         |

## Simulator (armorsim S4, 3 seeds x 100 runs, 100 m, hits to out p10/p50/p90, h1 = out on hit 1)

| tank | shell | face   | old 1.30.10     | before          | after           |
|------|-------|--------|-----------------|-----------------|-----------------|
| t70  | 150   | front  | 1/1/1 h1 100    | 1/1/1 h1 100    | 1/1/1 h1 100    |
| t70  | 150   | side   | 1/1/1 h1 100    | 1/1/1 h1 100    | 1/1/1 h1 100    |
| t70  | 150   | rear   | 1/1/1 h1 100    | 1/1/1 h1 100    | 1/1/1 h1 100    |
| t70  | 150   | turret | 1/1/1 h1 100    | 1/1/1 h1 100    | 1/1/1 h1 100    |
| t70  | 152   | front  | 1/1/1 h1 100    | 1/1/1 h1 100    | 1/1/1 h1 100    |
| t70  | 152   | side   | 1/1/1 h1 100    | 1/1/1 h1 100    | 1/1/1 h1 100    |
| t70  | 152   | rear   | 1/1/1 h1 100    | 1/1/1 h1 100    | 1/1/1 h1 100    |
| t70  | 152   | turret | 1/1/1 h1 100    | 1/1/1 h1 100    | 1/1/1 h1 100    |
| pz4h | 150   | front  | 1/2/2 h1 15     | 4/5/5 h1 0      | 1/1/2 h1 67     |
| pz4h | 150   | side   | 1/3/3 h1 23     | 2/2/2 h1 0      | 1/1/2 h1 68     |
| pz4h | 150   | rear   | 1/1/1 h1 100    | 1/1/1 h1 100    | 1/1/1 h1 100    |
| pz4h | 150   | turret | 1/4/12 h1 17    | 5/7/8 h1 0      | 1/1/2 h1 61     |
| pz4h | 152   | front  | 1/2/2 h1 15     | 4/5/5 h1 0      | 1/1/2 h1 67     |
| pz4h | 152   | side   | 1/2/2 h1 23     | 2/2/2 h1 0      | 1/1/2 h1 68     |
| pz4h | 152   | rear   | 1/1/1 h1 100    | 1/1/1 h1 100    | 1/1/1 h1 100    |
| pz4h | 152   | turret | 1/4/12 h1 17    | 6/7/8 h1 0      | 1/1/2 h1 65     |
| pz6e | 150   | front  | 2/2/3 h1 9      | >/>/> h1 0      | 4/4/4 h1 0      |
| pz6e | 150   | side   | 1/2/3 h1 16     | >/>/> h1 0      | 2/2/3 h1 0      |
| pz6e | 150   | rear   | 1/3/3 h1 26     | 5/6/6 h1 0      | 2/2/2 h1 0      |
| pz6e | 150   | turret | 2/2/3 h1 9      | 11/14/15 h1 0   | 2/2/5 h1 0      |
| pz6e | 152   | front  | 2/2/3 h1 9      | 3/3/3 h1 0      | 3/3/3 h1 0      |
| pz6e | 152   | side   | 1/2/3 h1 16     | >/>/> h1 0      | 2/2/3 h1 0      |
| pz6e | 152   | rear   | 1/3/3 h1 26     | 3/3/3 h1 0      | 2/2/2 h1 0      |
| pz6e | 152   | turret | 2/2/3 h1 9      | 11/13/14 h1 0   | 2/3/5 h1 0      |
| t70  | 75    | side   | 5/5/5 h1 0      | >/>/> h1 0      | 6/7/7 h1 0      |
| t70  | 105   | side   | 1/2/2 h1 14     | 1/1/1 h1 100    | 1/1/1 h1 100    |
| pz4h | 75    | side   | >/>/> h1 0      | >/>/> h1 0      | 9/10/10 h1 0    |
| pz4h | 105   | side   | 3/3/3 h1 3      | 3/3/3 h1 0      | 3/3/3 h1 0      |
| pz6e | 75    | side   | >/>/> h1 0      | >/>/> h1 0      | >/>/> h1 0      |
| pz6e | 105   | side   | 7/>/> h1 0      | >/>/> h1 0      | >/>/> h1 0      |
| t70  | 75    | front  | 5/5/5 h1 0      | >/>/> h1 0      | 4/4/5 h1 0      |

Targets: light out on hit 1 (met); medium 150 out on hit 1 in 60-70 % (met: 61-68 %), else hit 2; heavy
front 150 4/4/5 (4/4/4), side 2/2/3 (met), turret near side (2/2/5 and 2/3/5). Pz IV H side 75: 9/10/10, T-70
front 75: 4/4/5 (owner order: clearly more hits on the medium side than on a light front).

## Deviations and flags

- CONFLICT (flag for the owner): the fuel volume pierce row of worker I (tank.inc, damage_process_pierce,
  else volume "fuel") rolls the engine fire chance of the row, against the standing rule "fuel tanks never start a
  fire" (COMMON, job nofuelfire). Merged as the coordinator ordered; one line to remove if the owner keeps the rule.
- Side wear acts on every face, not only side plates: the rule keys on the band (plate reached), so T-70 front and
  rear 75 mm HE now also wear it out (4/4/5, was never). Pz IV H front 75 (band l1) and every Tiger 75 row: no
  change (cap 6). 105 mm rows: identical before and after, except T-70 105 turret out on hit 1 51 -> 59 %
  (same 1/1/2; extra rand calls shift the seeded streams [I]).
- Tiger 152 mm front stays 3/3/3 by "hull broken" (the engine hull hit points, not the pool): faster than the
  4/4/5 target, same before and after; not a script value I can reach without touching blast values.
- Tiger turret 150 2/2/5 (p90 5: hits that meet the gun or mantlet first); near the side 2/2/3 as asked.
- Super heavy and the c2 / c3 classes (203 mm and up) are not in the simulator set: picks only [I].
- Sight: robz_mod_sight sets a tag only (no engine part), so the "gun destroyed" roll also marks the sight.
- shell_maximum rows only lose the knock-out lottery (tank.inc tests sp_c_maximum, set by stuff shell_maximum);
  a 203+ shell without the shell_maximum tag still rolls it. Not checked in the ammo files [I].
- The 1.30.10 old rows came from the first baseline run; before and after ran together from one copy of the live
  mod (other workers were changing defs and scripts during the day; earlier runs differ for that reason).
- Not done: in-game test (rule: no game start); safetygen seed not needed (no rung change).
- Request to CD: take the gen_pool.js changes (E:/arsenal-tmp/wave27/E/gen/gen_pool.js) into the CD generator.
- Request to entity.set owner: none (safety_bighe.inc is included from tank.inc).

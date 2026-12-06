# RobZ Realism 1.31: blast and penetration test, state after run 5

Date:      2026-12-06 (jobs pbrun5, run5diag)
Runs:      run 5 = run5 (batch 1), run5-b2, run5-b3, run5-b4, run5-s32, all under E:\arsenal-tmp\pbtest\<run>;
           history = run1, run2, run3, run3b..run3f, run4, run4b (same folders). 333 cases in the plan.
Exe:       as64_ed.exe test build (hit report rev 11), mirror E:\arsenal-tmp\pbtest\mirror\as64_ed.exe
Mod:       game copy = RobZ commit 51fe21cd9 (with the mantlet tag fix). The 8 wreck models fixed on 2026-12-06
           (section 6; final: obstacle block removed, mod commit 396b9aae7) are NOT in that copy.
Tool:      tools/pbtest (not committed). Run 5 records: E:\arsenal-tmp\wave23\pbrun5.records.md; this round:
           E:\arsenal-tmp\wave23\run5diag.records.md
Totals:    run 5 alone: PASS 266, OBSERVE 27, VOID 23, FAIL 42.

Owner rule 2026-12-06: "Anything that has passed each time does not need redone. Anything that passed and then
failed can be dropped for now with a note to investigate later on my orders." Applied over run1..run5:

| class                                   | cases | rerun in run 6                                  |
| --------------------------------------- | ----- | ----------------------------------------------- |
| DONE: passed every run it ran           |   237 | no                                              |
| DONE*: failed early, passed every run   |    12 | no (the early fails were test faults, fixed)    |
| since                                   |       |                                                 |
| OBS: observe case, recorded             |    13 | no (no offline expected value)                  |
| PTF: passed, then failed later          |     8 | no: table 3, investigate later on the owner's   |
|                                         |       | order                                           |
| RERUN: never passed (FAIL / VOID /      |    63 | yes: 60 never passed + S32-001..003 (crush      |
| OBSERVE only), or test changed          |       | lanes, observe grade, rerun for the new reach   |
|                                         |       | check)                                          |

VOID and NOT_RUN do not count as a run. Rerun list: E:\arsenal-tmp\wave23\run5diag\rerun-ids.txt; skip list:
skip-ids.txt in the same folder (pbtest build --case-ids / --skip-ids).

Run 6:     held back by the owner (2026-12-06), not run. 63 cases, plan E:\arsenal-tmp\pbtest\plan6
           (open items N-551).

Verdicts:  PASS = the expected value or popup was seen; FAIL = the opposite; VOID = the set-up did not happen;
           OBSERVE = chance case recorded only. Fault column: rig = the test (tool, mission, grader), mod = RobZ
           data, open = not known yet; "fixed" = changed in tools/pbtest on 2026-12-06, proof needs run 6.
Pictures:  every lane case has E:\arsenal-tmp\pbtest\<run>\<mission>\shots\<case key>_k1.png (case key
           s01_019 = S01-019). In the tables: <run>\<mission> <file>; "each case" = one per case of the range.

## 1. Per system (S01-S33)

### S01: T-34 glacis 45@60, 50mm_pak38 bullet50 apc, 20 m

DONE 44, RERUN 5

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S01-001      | DONE    | PASS every run (8 runs, run1..run5)    | each case                  | -                  |
| S01-002..018 | DONE    | PASS every run (run5-b2)               | each case                  | -                  |
| S01-019      | RERUN   | FAIL b2: hit at 64.4 deg, plan 51.7    | run5-b2\b2_04 s01_019_k1   | rig: angle grader  |
|              |         | (b2_04 hitreport 35139); pen, plates,  |                            |                    |
|              |         | eff all right                          |                            |                    |
| S01-020..025 | DONE    | PASS every run (run5-b2)               | each case                  | -                  |
| S01-026      | RERUN   | FAIL b2: 25.0 deg vs plan 21, 2 of 3   | run5-b2\b2_05 s01_026_k1   | rig: angle grader  |
|              |         | shots seen (b2_05 hitreport 44552)     |                            |                    |
| S01-027..028 | DONE    | PASS every run (run5-b2)               | each case                  | -                  |
| S01-029      | RERUN   | FAIL b2: 25.4 deg vs plan 21, 2 of 3   | run5-b2\b2_05 s01_029_k1   | rig: angle grader  |
|              |         | shots seen (b2_05 hitreport 72888)     |                            |                    |
| S01-030..034 | DONE    | PASS every run (run5-b2)               | each case                  | -                  |
| S01-035      | RERUN   | FAIL b2: 14.7 / 14.9 / 10.5 deg vs     | run5-b2\b2_06 s01_035_k1   | rig: angle grader  |
|              |         | plan 18 (b2_06 hitreport 21427)        |                            |                    |
| S01-036..046 | DONE    | PASS every run (run5-b2)               | each case                  | -                  |
| S01-047      | RERUN   | FAIL b2: 24.9 deg vs plan 21, 2 of 3   | run5-b2\b2_08 s01_047_k1   | rig: angle grader  |
|              |         | shots seen (b2_08 hitreport 10039)     |                            |                    |
| S01-048..049 | DONE    | PASS every run (run5-b2)               | each case                  | -                  |

### S02: angle sweep: 75 Pak 40 APCBC on Panther glacis turned 0 deg

DONE 6

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S02-001..006 | DONE    | PASS every run (run5-b2)               | each case                  | -                  |

### S03: ricochet: T-34 glacis vs 50 APC at 190 m

RERUN 6, DONE 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S03-001      | RERUN   | FAIL b3: bounced 11 of 22 rolls, band  | run5-b3\b3_01 s03_001_k1   | open: rerun N 45   |
|              |         | 0..3 (p 0.04); only 22 of 30 rolls     |                            |                    |
| S03-002      | DONE    | PASS every run (run5-b3)               | each case                  | -                  |
| S03-003      | RERUN   | FAIL b3: bounced 6 of 7 rolls, no p    | run5-b3\b3_01 s03_003_k1   | open: rerun N 45   |
|              |         | (armorsim: pierces)                    |                            |                    |
| S03-004      | RERUN   | FAIL b3: bounced 5 of 28, band 0..4 (p | run5-b3\b3_01 s03_004_k1   | open: rerun N 45   |
|              |         | 0.05)                                  |                            |                    |
| S03-005      | RERUN   | VOID b3: no ground roll in the 5 deg   | -                          | rig: open          |
|              |         | bin                                    |                            |                    |
| S03-006      | RERUN   | VOID b3: no ground roll in the 10 deg  | -                          | rig: open          |
|              |         | bin                                    |                            |                    |
| S03-007      | RERUN   | VOID b3: no ground roll in the 15 deg  | -                          | rig: open          |
|              |         | bin                                    |                            |                    |

### S04: T-34 glacis 45@60, 50mm_pak38 bullet50 apcr, 20 m

DONE 12

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S04-001..012 | DONE    | PASS every run (run5-b2)               | each case                  | -                  |

### S05: shatter: uncapped 75 M3 AP on pz4h body

OBS 4

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S05-001      | OBS     | OBSERVE run5-b3: recorded, shatter is  | run5-b3\b3_02 s05_001_k1   | none               |
|              |         | a script roll (robz_shatter_roll)      |                            |                    |
| S05-002      | OBS     | OBSERVE run5-b3: recorded, shatter is  | run5-b3\b3_02 s05_002_k1   | none               |
|              |         | a script roll (robz_shatter_roll)      |                            |                    |
| S05-003      | OBS     | OBSERVE run5-b3: recorded, shatter is  | run5-b3\b3_02 s05_003_k1   | none               |
|              |         | a script roll (robz_shatter_roll)      |                            |                    |
| S05-004      | OBS     | OBSERVE run5-b3: recorded, shatter is  | run5-b3\b3_02 s05_004_k1   | none               |
|              |         | a script roll (robz_shatter_roll)      |                            |                    |

### S06: HEAT: 75 KwK 40 HEAT on t34_2 flat side

DONE 2

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S06-001..002 | DONE    | PASS every run (run5-b2)               | each case                  | -                  |

### S07: HE wear: 75mm_kwk40(l48) HE on pz5g front, hits until dead

RERUN 4

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S07-001      | RERUN   | VOID b4: grader read 0 shots (pipe     | run5-b4\b4_01 s07_001_k1   | rig: fixed (FIRE)  |
|              |         | case, no shot marks)                   |                            |                    |
| S07-002      | RERUN   | VOID b4: as S07-001                    | run5-b4\b4_01 s07_002_k1   | rig: fixed (FIRE)  |
| S07-003      | RERUN   | VOID b4: as S07-001                    | run5-b4\b4_01 s07_003_k1   | rig: fixed (FIRE)  |
| S07-004      | RERUN   | VOID b4: as S07-001                    | run5-b4\b4_01 s07_004_k1   | rig: fixed (FIRE)  |

### S08: skirt: 75 Pak 40 APCBC on Panther G side (5 mm skirt first)

DONE 2

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S08-001..002 | DONE    | PASS every run (run5-b2)               | each case                  | -                  |

### S09: pz5g hull front (body1 52 mm, eff 90.7): 76mm_f34 just pierces

DONE 74, RERUN 7

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S09-001..005 | DONE    | PASS every run (run5-b3)               | each case                  | -                  |
| S09-006      | RERUN   | FAIL b3: 4.1 deg vs plan 0 (b3_03      | run5-b3\b3_03 s09_006_k1   | rig: angle grader  |
|              |         | hitreport 8561)                        |                            |                    |
| S09-007..030 | DONE    | PASS every run (run5-b3)               | each case                  | -                  |
| S09-031      | RERUN   | FAIL b3: 13.0 deg vs plan 16.4 (b3_06  | run5-b3\b3_06 s09_031_k1   | rig: angle grader  |
|              |         | hitreport 19826)                       |                            |                    |
| S09-032..035 | DONE    | PASS every run (run5-b3)               | each case                  | -                  |
| S09-036      | RERUN   | FAIL b3: 13.5 deg vs plan 10 (b3_07    | run5-b3\b3_07 s09_036_k1   | rig: angle grader  |
|              |         | hitreport 13264)                       |                            |                    |
| S09-037..049 | DONE    | PASS every run (run5-b3)               | each case                  | -                  |
| S09-050      | RERUN   | FAIL b3: 35.5 deg vs plan 0, a turret  | run5-b3\b3_09 s09_050_k1   | rig: aim           |
|              |         | front facet (b3_09 hitreport 4027)     |                            |                    |
| S09-051..052 | DONE    | PASS every run (run5-b3)               | each case                  | -                  |
| S09-053      | RERUN   | FAIL b3: 33.9 deg vs plan 0 (b3_09     | run5-b3\b3_09 s09_053_k1   | rig: angle grader  |
|              |         | hitreport 11978)                       |                            |                    |
| S09-054..059 | DONE    | PASS every run (run5-b3)               | each case                  | -                  |
| S09-060      | RERUN   | FAIL b3: 45.9 deg, eff 83.4 < pen 86:  | run5-b3\b3_10 s09_060_k1   | rig: angle grader  |
|              |         | the pierce is right (b3_10 hitreport   |                            |                    |
|              |         | 5930)                                  |                            |                    |
| S09-061      | RERUN   | FAIL b3: hit the barrel at 87.5 deg    | run5-b3\b3_10 s09_061_k1   | rig: aim           |
|              |         | (b3_10 hitreport 6947)                 |                            |                    |
| S09-062..081 | DONE    | PASS every run (run5-b3)               | each case                  | -                  |

### S10: spall on non-penetrating hits: 75 Pak 40 APCBC on crewed Tiger II body front

DONE* 1, DONE 2

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S10-001      | DONE*   | PASS since (6 runs, run3..run5);       | each case                  | -                  |
|              |         | failed before                          |                            |                    |
| S10-002..003 | DONE    | PASS every run (2 runs, run1..run2)    | each case                  | -                  |

### S11: gun hit: 75mm_kwk40(l48) bullet75 apcbc on pak40 gun

RERUN 3, DONE 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S11-001      | RERUN   | FAIL b4: 0 of 10 shots broke the gun,  | run5-b4\b4_01 s11_001_k1   | open               |
|              |         | armorsim p 1                           |                            |                    |
| S11-002      | DONE    | PASS every run (run5-b4)               | each case                  | -                  |
| S11-003      | RERUN   | FAIL b4: 5 outcomes in 4 shots,        | run5-b4\b4_02 s11_003_k1   | open               |
|              |         | armorsim p 1                           |                            |                    |
| S11-004      | RERUN   | FAIL b4: 4 of 10 broke the gun,        | run5-b4\b4_02 s11_004_k1   | open               |
|              |         | armorsim p 0                           |                            |                    |

### S12: gun blast wear (pak36 at 6 m): rep_he075 (75 mm HE every 10 s, six times)

OBS 1, RERUN 4

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S12-001      | OBS     | OBSERVE run5-b4: recorded, gun wear    | -                          | none               |
|              |         | steps: no offline reader               |                            |                    |
| S12-002      | RERUN   | VOID b4: b4_06 did not load            | -                          | mod: fixed 12-06   |
|              |         | (pak43_x.mdl, game.log 251)            |                            |                    |
| S12-003      | RERUN   | VOID b4: as S12-002                    | -                          | mod: fixed 12-06   |
| S12-004      | RERUN   | VOID b4: as S12-002                    | -                          | mod: fixed 12-06   |
| S12-005      | RERUN   | VOID b4: as S12-002                    | -                          | mod: fixed 12-06   |

### S13: track: 37 Pak 36 AP on T-34 left track

DONE 1, DONE* 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S13-001      | DONE    | PASS every run (2 runs, run4..run5)    | each case                  | -                  |
| S13-002      | DONE*   | PASS since (4 runs, run2..run5);       | each case                  | -                  |
|              |         | failed before                          |                            |                    |

### S14

Soldier bullet damage: no case built in the current plan. NOT TESTED. Plan: rifle, SMG, pistol, MG, HMG on men at 50
m: health loss histogram: rand_damage rows of human.inc have no offline reader; infantry weapons need breed names
per weapon

### S15

Helmets: no case built in the current plan (inside S14). NOT TESTED. Plan: helmet death share by class: as S14

### S16

Bleeding: no case built; owner 2026-12-06 dropped bleeding from the test (it works). Plan: bleeding start share:
bleeding is a script state with no con line

### S17: ring kills: he_037 (37 mm HE)

PTF 1, DONE 2, RERUN 10

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S17-001      | PTF     | passed, then failed: see table 3       | -                          | owner: later       |
| S17-002      | DONE    | PASS every run (run5)                  | -                          | -                  |
| S17-003      | RERUN   | FAIL run5: 4 of 10 standing dead at 3  | -                          | rig: fixed (ring)  |
|              |         | m; men in line shield                  |                            |                    |
| S17-004      | RERUN   | FAIL run5: 6 of 10 standing dead at 2  | -                          | rig: fixed (ring)  |
|              |         | m                                      |                            |                    |
| S17-005      | RERUN   | FAIL run5: 0 dead; the posts fired     | -                          | rig: fixed (VOID)  |
|              |         | before logging (b2_13 game.log 263 vs  |                            |                    |
|              |         | 284)                                   |                            |                    |
| S17-006      | RERUN   | FAIL run5: 5 of 10 prone dead at 4 m   | -                          | rig: fixed (ring)  |
| S17-007      | RERUN   | FAIL run5: 5 of 10 prone dead at 4 m   | -                          | rig: fixed (ring)  |
| S17-008      | RERUN   | FAIL run5: 0 of 10 prone dead at 3 m   | -                          | rig: fixed (ring)  |
| S17-009      | RERUN   | FAIL run5: 0 dead at 6 m, 10 at 10 m:  | -                          | rig: fixed (ring)  |
|              |         | shielding                              |                            |                    |
| S17-010      | RERUN   | FAIL run5: 0 of 10 prone dead at 2 m   | -                          | rig: fixed (ring)  |
| S17-011      | RERUN   | FAIL run5: 3 of 10 prone dead at 2 m   | -                          | rig: fixed (ring)  |
| S17-012      | DONE    | PASS every run (run5)                  | -                          | -                  |
| S17-013      | RERUN   | FAIL run5: 0 of 10 prone dead at 2 m   | -                          | rig: fixed (ring)  |

### S18: energy by distance: he_037 (37 mm HE)

DONE 11, RERUN 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S18-001..003 | DONE    | PASS every run (run5)                  | -                          | -                  |
| S18-004      | RERUN   | VOID run5: same mission as S17-005,    | -                          | rig: fixed (VOID)  |
|              |         | fired before logging                   |                            |                    |
| S18-005..012 | DONE    | PASS every run (run5)                  | -                          | -                  |

### S19: fragment ring layers: he_075 (75 mm HE (field and tank guns))

RERUN 2

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S19-001      | RERUN   | FAIL b4: 6 of 10 standing dead at 2 m  | -                          | rig: fixed (ring)  |
| S19-002      | RERUN   | FAIL b4: 5 of 10 prone dead at 4 m     | -                          | rig: fixed (ring)  |

### S20: canister lane: can_37 (Canister, 37 mm (game range 78 m = real 200 m))

OBS 5

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S20-001      | OBS     | OBSERVE run5-b4: recorded, canister    | -                          | none               |
|              |         | rings: hand table only                 |                            |                    |
| S20-002      | OBS     | OBSERVE run5-b4: recorded, canister    | -                          | none               |
|              |         | rings: hand table only                 |                            |                    |
| S20-003      | OBS     | OBSERVE run5-b4: recorded, canister    | -                          | none               |
|              |         | rings: hand table only                 |                            |                    |
| S20-004      | OBS     | OBSERVE run5-b4: recorded, canister    | -                          | none               |
|              |         | rings: hand table only                 |                            |                    |
| S20-005      | OBS     | OBSERVE run5-b4: recorded, canister    | -                          | none               |
|              |         | rings: hand table only                 |                            |                    |

### S21: APHE: 75 KwK 40 APCBC(-HE) into 30 mm side of stug3g

DONE 2

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S21-001..002 | DONE    | PASS every run (run5-b2)               | each case                  | -                  |

### S22: soft / open-top gmc at 1, 3, 6 m: he_075 (75 mm HE (field and tank guns))

DONE 12

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S22-001..012 | DONE    | PASS every run (run5-b4)               | -                          | -                  |

### S23

Buildings, walls, trees: no case built in the current plan. NOT TESTED. Plan: world row (fence, sandbag, brick,
concrete, house, trench, hedgehog, barrels): world object def names and their break distances (blast-world s8) have
no offline reader

### S24: mine at the target: mine_ap (Anti-personnel mine (S-mine))

DONE 1, RERUN 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S24-001      | DONE    | PASS every run (run5-b4)               | -                          | -                  |
| S24-002      | RERUN   | FAIL b4: BLAST2 charge 3 r 3-8, not a  | -                          | open               |
|              |         | planned layer (b4_17 hitreport 15)     |                            |                    |

### S25: hand grenade rings: gr_m24 (Stick grenade (offensive, blast type))

DONE 9, RERUN 4

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S25-001      | DONE    | PASS every run (run5-b4)               | -                          | -                  |
| S25-002      | RERUN   | FAIL b4: 3 of 6 standing dead at 2 m   | -                          | rig: fixed (ring)  |
| S25-003      | RERUN   | FAIL b4: 0 of 6 prone dead at 2 m      | -                          | rig: fixed (ring)  |
| S25-004      | RERUN   | FAIL b4: 3 of 6 standing dead at 2 m   | -                          | rig: fixed (ring)  |
| S25-005      | RERUN   | FAIL b4: 3 of 6 standing dead at 2 m   | -                          | rig: fixed (ring)  |
| S25-006..013 | DONE    | PASS every run (run5-b4)               | -                          | -                  |

### S26: rifle grenade: rg_k98 (German HE rifle grenade)

DONE 3

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S26-001..003 | DONE    | PASS every run (run5-b4)               | -                          | -                  |

### S27: launcher warhead beside a tank and a loaded rocket truck: heat_bazooka (Bazooka class rock

DONE 3, RERUN 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S27-001..002 | DONE    | PASS every run (run5-b4)               | -                          | -                  |
| S27-003      | RERUN   | VOID b4: no BLAST2 line for the case   | -                          | open               |
| S27-004      | DONE    | PASS every run (run5-b4)               | -                          | -                  |

### S28: flame / incendiary: gr_molotov (Fire bottle breaking on the ground (the real item))

OBS 3

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S28-001      | OBS     | OBSERVE run5-b4: recorded, burn kills  | -                          | none               |
|              |         | and fire starts are script rolls       |                            |                    |
| S28-002      | OBS     | OBSERVE run5-b4: recorded, burn kills  | -                          | none               |
|              |         | and fire starts are script rolls       |                            |                    |
| S28-003      | OBS     | OBSERVE run5-b4: recorded, burn kills  | -                          | none               |
|              |         | and fire starts are script rolls       |                            |                    |

### S29: ammunition fire: 75 Pak 40 APCBC on the rack zone of pz4h (fresh crewed tank per shot)

DONE 11, PTF 1, RERUN 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S29-001..002 | DONE    | PASS every run (5 runs, run1..run5)    | each case                  | -                  |
| S29-003      | DONE    | PASS every run (7 runs, run1..run5)    | each case                  | -                  |
| S29-004      | PTF     | passed, then failed: see table 3       | run5\b1_03 s29_004_k1      | owner: later       |
| S29-005..008 | DONE    | PASS every run (4 runs, run1..run5)    | -                          | -                  |
| S29-009      | RERUN   | OBSERVE in 4 runs: fire only, no blast | -                          | open: no grade     |
|              |         | layer, none seen                       |                            |                    |
| S29-010..013 | DONE    | PASS every run (4 runs, run1..run5)    | -                          | -                  |

### S30: fuel: 37mm_pak36 on the fuel volume of gmc, fires started (expect 0)

RERUN 2

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S30-001      | RERUN   | VOID b4: 0 shots read; the engine      | run5-b4\b4_02 s30_001_k1   | rig: fixed (FIRE)  |
|              |         | destroyed mark was taken for a fire    |                            |                    |
| S30-002      | RERUN   | VOID b4: as S30-001                    | run5-b4\b4_02 s30_002_k1   | rig: fixed (FIRE)  |

### S31: small arms: mg42 on gmc side at 46.7 m

DONE 15, RERUN 3

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S31-001..002 | DONE    | PASS every run (run5-b3)               | each case                  | -                  |
| S31-003      | RERUN   | VOID b3: no HIT line on a case target  | run5-b3\b3_13 s31_003_k1   | rig: open          |
| S31-004..005 | DONE    | PASS every run (run5-b3)               | each case                  | -                  |
| S31-006      | RERUN   | VOID b3: no HIT line on a case target  | run5-b3\b3_13 s31_006_k1   | rig: open          |
| S31-007..008 | DONE    | PASS every run (run5-b3)               | each case                  | -                  |
| S31-009      | RERUN   | VOID b3: no HIT line on a case target  | run5-b3\b3_14 s31_009_k1   | rig: open          |
| S31-010..018 | DONE    | PASS every run (run5-b3)               | each case                  | -                  |

### S32: crush: pz4h drives over gaz67b

RERUN 3

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S32-001      | RERUN   | OBSERVE b4, s32: no TRACK, no mark:    | -                          | rig: fixed (track) |
|              |         | motion not proven                      |                            |                    |
| S32-002      | RERUN   | OBSERVE b4, s32: as S32-001            | -                          | rig: fixed (track) |
| S32-003      | RERUN   | OBSERVE b4, s32: as S32-001            | -                          | rig: fixed (track) |

### S33: every run: ROBZ-ALERT lines (0 expected but listed trace alerts)

PTF 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| S33-001      | PTF     | passed, then failed: see table 3       | -                          | owner: later       |

## 2. Per effect (E01-E42)

### E01: MUST spall: 75 Pak 40 APCBC on Tiger II hull front (classed round, no pierce, 60 hits)

DONE* 2

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E01-001      | DONE*   | PASS since (3 runs, run3c..run5);      | each case                  | -                  |
|              |         | failed before                          |                            |                    |
| E01-002      | DONE*   | PASS since (4 runs, run2..run5);       | each case                  | -                  |
|              |         | failed before                          |                            |                    |

### E02: MUST spall knock-out: 37 Pak 36 AP on Pz IV H hull front (no pierce, rand x0.3)

RERUN 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E02-001      | RERUN   | OBSERVE in 3 runs: the chance row seen | run5\b1_04 e02_001_k1      | open: no grade     |
|              |         | 0 times                                |                            |                    |

### E03

Shell shatter: no own case; rides on S05 (OBSERVE, recorded only). NOT PROVEN.

### E04

Ammunition fire: no own case; S29-001..003 DONE ("Ammunition fire: knocked out" seen), S29-004 in table 3.

### E05

Ammunition fire outcome split (detonate / burn out): observe cells inside S29. NOT PROVEN.

### E06

UNTESTABLE: 250 s tail.

### E07: MUST engine fire (+ put out, spread): 75 Pak 40 APCBC on Pz IV H engine from behind (rzt_s

PTF 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E07-001      | PTF     | passed, then failed: see table 3       | run5\b1_04 e07_001_k1      | owner: later       |

### E08

Rides on E07 (in table 3). NOT PROVEN.

### E09: MUST electrical fire (0.03 per pierce): 88 KwK 43 APCBC on T-34 hull front

DONE 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E09-001      | DONE    | PASS every run (run1)                  | each case                  | -                  |

### E10

Rides on E07 (in table 3). NOT PROVEN.

### E11: MUST evacuated contents roll: crew bailed (rzt_bail), then 75 HE on the Pz IV H hull side

DONE* 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E11-001      | DONE*   | PASS since (3 runs, run3c..run5);      | each case                  | -                  |
|              |         | failed before                          |                            |                    |

### E12

HE armour wear knock-out: rides on S07 (RERUN, grader fixed). NOT PROVEN.

### E13: MUST fittings (+ ring, barrel, sight): 122 D-25 HE on Pz IV H turret front

DONE* 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E13-001      | DONE*   | PASS since (5 runs, run2..run5);       | each case                  | -                  |
|              |         | failed before                          |                            |                    |

### E14

Observe cell inside E13. NOT PROVEN on its own.

### E15

Observe cell inside E13. NOT PROVEN on its own.

### E16

Observe cell inside E13. NOT PROVEN on its own.

### E17

Observe cell inside E13. NOT PROVEN on its own.

### E18: MUST transmission / suspension: 122 D-25 HE on Pz IV H hull front

DONE* 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E18-001      | DONE*   | PASS since (4 runs, run3..run5);       | each case                  | -                  |
|              |         | failed before                          |                            |                    |

### E19: MUST engine destroyed: 122 D-25 HE on Pz IV H engine from behind

PTF 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E19-001      | PTF     | passed, then failed: see table 3       | run5\b1_05 e19_001_k1      | owner: later       |

### E20: MUST gun big hit: 75 Pak 40 APCBC on a crewed Pak 36 gun

DONE* 1, DONE 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E20-001      | DONE*   | PASS since (2 runs, run2..run5);       | each case                  | -                  |
|              |         | failed before                          |                            |                    |
| E20-002      | DONE    | PASS every run (3 runs, run1..run5)    | each case                  | -                  |

### E21: MUST rocket launcher break + cook-off: 37 Pak 36 AP on BM-13 launcher

DONE* 1, PTF 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E21-001      | DONE*   | PASS since (5 runs, run2..run5);       | each case                  | -                  |
|              |         | failed before                          |                            |                    |
| E21-002      | PTF     | passed, then failed: see table 3       | run5\b1_06 e21_002_k1      | owner: later       |

### E22: MUST-NOT gun blast wear: 75 HE at 40 m from a Pak 40: rep_he075 (75 mm HE every 10 s, six 

DONE 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E22-001      | DONE    | PASS every run (3 runs, run1..run5)    | -                          | -                  |

### E23: MUST-NOT near burst: 105 HE at 3 m from a closed, crewed Pz IV H: he_105 (105 mm HE (anti-

DONE 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E23-001      | DONE    | PASS every run (3 runs, run1..run5)    | -                          | -                  |

### E24: MUST burst inside (open top): 75 HE dropped from 70 deg into the Marder III bay floor (rzt

DONE 2

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E24-001      | DONE    | PASS every run (4 runs, run3..run5)    | each case                  | -                  |
| E24-002      | DONE    | PASS every run (6 runs, run1..run5)    | each case                  | -                  |

### E25: MUST fire bottle inside: molotov thrower at Marder III from 6 m

RERUN 1, DONE 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E25-001      | RERUN   | OBSERVE in 6 runs: 0 "Fire bottle      | run5\b1_06 e25_001_k1      | open               |
|              |         | broke inside" in 10 throws             |                            |                    |
| E25-002      | DONE    | PASS every run (5 runs, run2..run5)    | each case                  | -                  |

### E26: MUST-NOT car engine break: rifle bullets on GMC body (not engine)

DONE 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E26-001      | DONE    | PASS every run (3 runs, run1..run5)    | each case                  | -                  |

### E27

UNTESTABLE: switched off in car.inc.

### E28: MUST tyre flat: rifle bullets on the Kubelwagen right front wheel (rzt_shoot, wide script 

DONE* 1, DONE 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E28-001      | DONE*   | PASS since (3 runs, run3b..run5);      | each case                  | -                  |
|              |         | failed before                          |                            |                    |
| E28-002      | DONE    | PASS every run (9 runs, run1..run5)    | each case                  | -                  |

### E29

No case in the plan. Plan: bleeding from rifle hits (E29-001, E29-002): DROPPED (owner 2026-12-06): bleeding works
and is dropped from the test

### E30

No case in the plan. Plan: fragment wounds (E30-001, E30-002): DROPPED (owner 2026-12-06): bleeding works and is
dropped from the test

### E31

No case in the plan. Plan: infantry auto smoke: arming is a player button

### E32: MUST vehicle auto smoke: 50 Pak 38 APC on Pz IV G hull front (cups launcher, rzt_shoot)

PTF 2, DONE 3, RERUN 1, DONE* 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E32-001      | PTF     | passed, then failed: see table 3       | run5\b1_07 e32_001_k1      | owner: later       |
| E32-002      | DONE    | PASS every run (9 runs, run1..run5)    | each case                  | -                  |
| E32-003      | PTF     | passed, then failed: see table 3       | run5\b1_07 e32_003_k1      | owner: later       |
| E32-004      | DONE    | PASS every run (8 runs, run2..run5)    | each case                  | -                  |
| E32-005      | RERUN   | OBSERVE in 10 runs: stun row [I], no   | run5-b4\b1_08 e32_005_k1   | open: no grade     |
|              |         | Auto smoke                             |                            |                    |
| E32-006      | DONE*   | PASS since (6 runs, run3c..run5);      | each case                  | -                  |
|              |         | failed before                          |                            |                    |
| E32-007      | DONE    | PASS every run (8 runs, run3..run5-b4) | each case                  | -                  |

### E33

UNTESTABLE: depends on the AI choosing to fire.

### E34

Crash ladder: rides on S32 (RERUN with the reach check). NOT PROVEN.

### E35

No case in the plan. Plan: Karl / Thor damage: call-in unit

### E36

Hit location popups: no own case; seen on pictures (run5\b1_09 e42_001_k1 "Hit: Main gun").

### E37

Penetration popup: no own case; seen on pictures (run5\b1_09 e42_001_k1); MUST-NOT inside E01-001 (DONE*).

### E38: MUST cook-off: rifle ball on the loaded BM-13 rails from 50 m (rzt_shoot, pierce of the tu

DONE 3, RERUN 3

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E38-001..002 | DONE    | PASS every run (3 runs, run4..run5-b4) | each case                  | -                  |
| E38-003      | RERUN   | VOID b4: HIT vol gun pierced, gun      | run5-b4\b1_08 e38_003_k1   | rig: kept as left  |
|              |         | broken x4, but the BM-13 ended         |                            |                    |
|              |         | destroyed (b1_08 hitreport 28608)      |                            |                    |
| E38-004      | DONE    | PASS every run (3 runs, run4..run5-b4) | each case                  | -                  |
| E38-005      | RERUN   | VOID in 4 runs: tag rl_fired never in  | run5-b4\b1_08 e38_005_k1   | rig: fixed [T]     |
|              |         | tgtTags; entity_state tag_add showed   |                            |                    |
|              |         | no effect                              |                            |                    |
| E38-006      | RERUN   | VOID b4: the 37 HE hit also wrecked it | run5-b4\b1_09 e38_006_k1   | rig: kept as left  |
|              |         | (b1_09 hitreport 2687)                 |                            |                    |

### E39: MUST-NOT auto smoke: player-owned Pz IV G, button never pressed, 50 Pak 38 APC hull front

DONE 2, DONE* 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E39-001..002 | DONE    | PASS every run (3 runs, run4..run5-b4) | each case                  | -                  |
| E39-003      | DONE*   | PASS since (2 runs, run5..run5-b4);    | each case                  | -                  |
|              |         | failed before                          |                            |                    |

### E40: MUST-NOT hop: IS-2 ammunition explosion (event explosion, the call robz_af_detonate makes)

DONE 2

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E40-001..002 | DONE    | PASS every run (3 runs, run4..run5-b4) | each case                  | -                  |

### E41: MUST one shell_big fg row run per hit: 105 HE (bullet105 ger fg) on Pz II F hull front

DONE 1

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E41-001      | DONE    | PASS every run (3 runs, run4..run5-b2) | each case                  | -                  |

### E42: MUST mantlet rows: 122 APHEBC pierce of the King Tiger mantlet (Hit: Mantlet)

DONE 3

| case         | verdict | what was seen                          | picture                    | fault              |
| ------------ | ------- | -------------------------------------- | -------------------------- | ------------------ |
| E42-001..002 | DONE    | PASS every run (2 runs, run5..run5-b4) | each case                  | -                  |
| E42-003      | DONE    | PASS every run (2 runs, run5..run5-b2) | each case                  | -                  |

## 3. Passed then failed: investigate later on the owner's order

Owner rule 2026-12-06: a case that passed and then failed is dropped from the rerun list for now, with this note,
and investigated later on his order. Evidence: the last PASS and the last FAIL run (graded report.json of that run;
lines are hitreport.log or game.log of the mission).

| case    | last PASS                                | last FAIL                                                       |
| ------- | ---------------------------------------- | --------------------------------------------------------------- |
| E07-001 | run2 PASS ("Engine fire")                | run5 FAIL: 0 of 6 shots hit the engine (b1_04 hitreport 22368,  |
|         |                                          | 28619, 59313, 65453 ricochet off body1 at 73 deg; 36189, 45764  |
|         |                                          | gun_breech)                                                     |
| E19-001 | run4 PASS (engine deck hit, run4 b1_04   | run5 FAIL: 0 of 5 rear HE hits went to the engine pool (b1_05   |
|         | hitreport 176629)                        | hitreport 81845, 84297, 88265, 91142, 94089); P(0 in 5) about   |
|         |                                          | 0.40                                                            |
| E21-002 | run5 PASS                                | run2 FAIL (old MUST-NOT grade); run4 OBSERVE                    |
| E32-001 | run5 PASS (Auto smoke 5 s after the hit) | run4 FAIL (before rzt_mode held the AI mode)                    |
| E32-003 | run5 PASS                                | run4 FAIL; run3e FAIL (the round pierced, the crew bailed 0.5 s |
|         |                                          | later)                                                          |
| S17-001 | run5 PASS (control ring, 8 men per ring) | run2 FAIL (too few men per ring then)                           |
| S29-004 | run5 PASS (ammunition fire popup)        | run3b FAIL (old ammo path, exe 9b)                              |
| S33-001 | run5-b3, run5-s32 PASS (no alert in      | run5-b2 FAIL: robz_mantlet_gun_turret_tag on t34_2 (b2_02       |
|         | those missions)                          | game.log 348; b2_06 459, 483, 544); run5-b4 FAIL:               |
|         |                                          | robz_tear_death_no_wheel on the BM-13 wreck                     |

## 4. Seen working in game

Each passed in every run it ran (DONE / DONE*), graded from hitreport.log or game.log.

- Penetration against the shell tables and the plate figures: S01 (44 of 49 cases), S02 angle sweep, S04 APCR,
  S06 HEAT, S08 skirts and layered mantlet, S09 split tanks (74 of 81), S21 APHE burst depth.
- Spall on non-penetrating hits: S10-001, E01-001/002 ("Internal spalling").
- Track and tyre damage: S13-001/002, E28 ("Tyre flat").
- Blast layers by distance (BLAST2 eFree on the layer ramp): S18 (but S18-004), S22 soft and open-top vehicles,
  S26 rifle grenades, S29 vehicle death blasts (but S29-004 / 009), S25 AT grenades and 3 grenade rings, S24-001
  AP mine, S27 launcher warheads (but S27-003).
- Small arms on soft targets: S31 (15 of 18). Gun hit: S11-002.
- E09 electrical fire row, E21-001 launcher break.
- Kill ring control: S17-001 control ring passed in 4 runs (table 3 for its run2 fail), S17-002, S17-012.
- Script effects with popups: E11 evacuated contents, E13 fittings, E18 transmission / suspension, E20 gun big hit,
  E22 / E23 MUST-NOT near bursts, E24 burst inside an open top, E26 car engine MUST-NOT, E39 auto smoke owner
  rule, E40 no hop on destroy, E41 one shell_big fg row per hit, E42 mantlet rows.
- BM-13: E38-001 cook-off from a rifle ball, E38-002 cook-off, E38-004 MUST-NOT from a side burst.
- rzt_mode held the AI mode until the shot (run5 b1_08 SETUP was=user now=ai, STATUS mode=ai to the shot).

Pictures with readable popups:

| picture                                       | what                                                     |
| --------------------------------------------- | -------------------------------------------------------- |
| run5\b1_09\shots\e42_001_k1.png               | King Tiger: Hit: Main gun, Penetration, Main gun damaged |
| run5\b1_09\shots\e39_003_k1.png               | AI-owned Pz IV: Auto smoke, Smoke launched (1 of 6)      |
| run5\b1_08\shots\e38_002_k1.png               | BM-13 cook-off explosion                                 |
| run5-b2\b1_10\shots\e42_003_k1.png            | mantlet case (not opened)                                |
| run5-b2\b1_10\shots\e41_001_k1.png            | shell_big fg row case (not opened)                       |
| run5-b2\b2_04\shots\s01_019_k1.png            | pen lane Pz IV H (not opened)                            |

## 5. Not yet proven

- Kill rings S17 (9 cases), S19, S25 hand grenades: run 5 used 4 rays, men in line shielded each other and prone men
  were shielded. New layout (section 7) not run yet.
- 88 mm HE ring S17-005 and S18-004: the posts fired before logging was on; nothing was measured.
- HE wear hits-to-kill S07 and the HE wear knock-out E12: never graded (0 shots read).
- Gun break chance S11-001/003/004: FAIL against armorsim (p 1, 1, 0). Not diagnosed.
- Gun blast wear S12-002..005: the mission did not load (pak43_x.mdl, fixed, section 6).
- Ricochet chance S03 (plates and ground): too few rolls; ground rolls missed the angle bins.
- Fuel hits never start a fire S30: graded wrong in run 5 (engine destroyed taken for a fire).
- MG / HMG on soft targets S31-003/006/009: no HIT line on the target.
- Crush S32 and the crash ladder E34: no proof the tank moved.
- Mine S24-002 (AT mine beside the tanks): a blast layer not in the plan (charge 3, r 3-8).
- Launcher warhead S27-003: no BLAST2 line.
- BM-13 rails break E38-003/006 (the hit also wrecks the launcher) and the emptied launcher E38-005 (tag not set).
- Observe-only rows with no offline value: S05 shatter, S12-001, S20 canister, S28 flame, S29-009, E02-001, E25-001,
  E32-005.
- Table 3 (8 cases), on the owner's order.
- No case at all: S14 soldier bullet damage, S15 helmets, S23 buildings and walls; E03, E05, E08, E10, E14-E17
  ride on other cases; E06, E27, E33 untestable as planned.

## 6. Mod faults found in run 5

| fault                                 | evidence                                | state                            |
| ------------------------------------- | --------------------------------------- | -------------------------------- |
| 8 wreck models did not load: a        | run5-b4\b4_06\game.log 251-260          | FIXED 2026-12-06, final: block   |
| top-level {Obstacle "wreck"} in a     | "unexpected token" > pak43_x.mdl; the   | removed (owner: "wrecks should   |
| model whose def is a plain {entity    | reader of a plain entity has no         | just be entities, drop the       |
| {Extension}}                          | Obstacle keyword                        | obstacles"), defs stay plain     |
|                                       | (eEntitySerialize.cpp:25-64)            | entity; block added by commit    |
|                                       |                                         | 2694367f6, removed by 396b9aae7; |
|                                       |                                         | not in the game copy yet [T]     |
| mantlet keeps the turret tag on t34_2 | run5-b2 b2_02 game.log 348; b2_06 459,  | main mod fixed (6fdc59aed); the  |
| and kv1                               | 483, 544 (robz_mantlet_gun_turret_tag)  | sub-mod copies: open items N-537 |
| robz_tear_death_no_wheel false        | run5\b1_08\game.log 477 (14 lines)      | fixed: all ten wheel bones       |
| positive on the BM-13 wreck           |                                         | (c780f3d8c) [T]                  |
| robz_open_dead_vehicle, 1 line        | run5\b1_09\game.log 590                 | open, not read further           |

The 8 fixed models (all under robz realism mod 1.31.0/resource/entity/-vehicle/): cannon/x/bl45_x, bs3_x,
m2a1l_x (105mm_m2a1_x.mdl), m30_1938_x, pak43_x, pak44_x; tank_light/x/tacam_t60_x, tacam_t60_xx. A scan of all
4555 models found no other plain-entity model with an Obstacle block. No mantlet vehicle was among them.
Final state (owner 2026-12-06: "wrecks should just be entities, drop the obstacles"; mod commit 396b9aae7): the
first fix (block commented out, 58aa83682) is superseded; the block and its comments are removed, one dated owner
line stands in their place, every def using these models stays plain entity. These 8 wrecks no longer block
pathing, as before 2026-12-04. Game check [T]: b4_06 loads in run 6, the 8 wrecks spawn (open items N-546).

The former suspect "88 mm HE test charge gives no blast" (pbrun5 records, fault 3) is NOT a mod fault: the
charge fired before the runner switched logging on (run5\b2_13\game.log 263-268 before 284-289).

## 7. Test changes after run 5 (tools/pbtest, 2026-12-06, run5diag)

| change                                         | for                       | where                         |
| ---------------------------------------------- | ------------------------- | ----------------------------- |
| spread ring: all men standing, each at his own | S17 (not the control),    | plan.js ringSpread            |
| bearing, neighbours apart by both body widths, | S19, S25                  |                               |
| rings interleaved; prone only in the control   |                           |                               |
| blast case VOID when the mission's posts fired | S17-005, S18-004 and any  | lib.js parseGameLog, grade    |
| before "control> dbg_hitReport 1"              | later one                 |                               |
| shots from FIRE fired lines; kill = first      | S07 (count), S30 (zero)   | lib.js GRADERS.count / zero   |
| HEALTH2 killed or tag destroyed                |                           |                               |
| fire = target tag af_burn (no mark)            | S30                       | plan.js, lib.js tagRe         |
| 45 rounds, the first 30 rolls graded           | S03 plates                | plan.js, lib.js rollsMax      |
| rzt_track on mover and target from the mission | S32                       | build.js, runner.js, lib.js   |
| start; VOID unless within 3 m                  |                           | observe reachM                |
| rl_fired also written in the target's mission  | E38-005                   | build.js W.ent extra tags     |
| {Tags} line                                    |                           |                               |
| build --case-ids / --skip-ids (ids or a file)  | owner rule 2026-12-06     | pbtest.js, build.js           |

Not changed, owner decision wanted: the pen grader still fails a hit whose angle is more than 3 deg off the plan
(S01 / S09). Proposal: grade against the logged angle (pen, plates and eff thickness all matched), an unseen shot
is VOID, re-aim S09-050 and S09-061.

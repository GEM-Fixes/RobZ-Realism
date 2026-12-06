# RobZ Realism 1.31: blast and penetration test, batch 1 results (run1 + run2)

Date:      2026-12-06 (jobs pbbatch1, pbfix)
Runs:      run1 E:\arsenal-tmp\pbtest\run1 (regraded with the fixed plan: run1.compare2.txt)
           run2 E:\arsenal-tmp\pbtest\run2 (runner.json, report.json, results.md; rows run2.rows.txt, run2.compare.txt)
Exe:       run1 as64_ed.exe 05:43 (rev 7); run2 as64_ed.exe EditorRelease x64 06:50 (rev 8: rzt_fire ammo top-up when
           spent), engine branch robz-test-instruments, uncommitted
Mod:       run1 game copy = RobZ commit 42c3f3354; run2 game copy = RobZ commit 7ce366f62 (deploy2.done "exit 0";
           holds the E36 hit popup fix)
Tool:      tools/pbtest (not committed); test faults fixed: E:\arsenal-tmp\wave23\pbfix.records.md
Status:    batch 1 GRADED. run2: all 14 missions END, mod lists restored on instances 2 and 3, runner exit 0.
           compare run2: PASS 28, FAIL 12, VOID 11, OBSERVE 5; alerts 72 (run1 205). Open test faults in 4,
           hand check of pictures incomplete (5).

Verdicts:  PASS = wanted popup / tag / handler seen (MUST) or none seen (MUST-NOT); FAIL = the opposite;
           VOID = set-up did not happen; OBSERVE = chance case recorded only; UNTESTABLE / NOT RUN as named.
Fault:     mod = the mod's scripts or data; test = pbtest, the mission or the instrument; unclear = not settled.

## 1. Speed (run2, 2 instances, --ratio 8 --slow-window --present 0)

| missions     | game s / wall s | fps       | note                                                     |
| ------------ | --------------- | --------- | -------------------------------------------------------- |
| b1_01..b1_08 | 4.8 - 6.7       | 147 - 275 | lanes; pictures cost 22-68 s wall per mission            |
| b1_09..b1_14 | 6.4 - 7.9       | 177 - 270 | blast; run1 3.2x at 56-60 fps (present / speed not sent) |

## 2. Per effect (E01-E37)

Shots = rounds fired or bursts. Pictures: E:\arsenal-tmp\pbtest\run2\<mission>\shots\<case key>_k<shot>.png.

| ID  | verdict    | cases run2 (status, shots)            | expected vs seen (run2)                  | pictures      |
| --- | ---------- | ------------------------------------- | ---------------------------------------- | ------------- |
| E01 | FAIL       | E01-001 FAIL 16, S10-001 FAIL 10,     | MUST spall: 0 in 26 classed 50 mm APC    | b1_03 e01_001 |
|     |            | E01-002 PASS 10, S10-002/3 PASS 10/10 | hits, Tiger II; MUST-NOT track: none     | b1_01 s10_*   |
| E02 | OBSERVE    | E02-001 OBSERVE 16                    | "Knocked out" after spall: chance, none  | b1_04 e02_001 |
| E03 | NOT RUN    | no batch 1 case                       | ---------------------------------------- | ------------- |
| E04 | PASS       | S29-001..004 PASS (14 of 20 fired)    | "Ammunition fire: knocked out"           | b1_02, b1_03  |
| E05 | NOT RUN    | outcome split not graded              | ---------------------------------------- | ------------- |
| E06 | UNTESTABLE | 250 s tail                            | ---------------------------------------- | ------------- |
| E07 | PASS       | E07-001 PASS 40 (rzt_shoot at engine) | "Engine fire" seen (run1 0 in 14: test)  | b1_04 e07_001 |
| E08 | NOT RUN    | rides on E07 (put out: observe only)  | ---------------------------------------- | ------------- |
| E09 | OBSERVE    | E09-001 OBSERVE 46                    | electrical fire p 0.03: not seen         | b1_04 e09_001 |
| E10 | NOT RUN    | rides on E07                          | ---------------------------------------- | ------------- |
| E11 | UNTESTABLE | needs a bail-out set-up command (4.3) | ---------------------------------------- | ------------- |
| E12 | NOT RUN    | no batch 1 case                       | ---------------------------------------- | ------------- |
| E13 | PASS       | E13-001 PASS, 1 of 10 rounds fired    | fittings popup on the one round          | b1_04 e13_001 |
| E14 | NOT RUN    | observe cells inside E13 (1 round)    | ---------------------------------------- | ------------- |
| E15 | NOT RUN    | as E14                                | ---------------------------------------- | ------------- |
| E16 | NOT RUN    | as E14                                | ---------------------------------------- | ------------- |
| E17 | NOT RUN    | as E14                                | ---------------------------------------- | ------------- |
| E18 | FAIL       | E18-001 FAIL, 1 of 10 fired           | IS-2 HE spent after 1 round (4.1)        | b1_05 e18_001 |
| E19 | FAIL       | E19-001 FAIL, 1 of 10 fired           | as E18                                   | b1_05 e19_001 |
| E20 | PASS       | E20-001 PASS 10 (rzt_shoot), 002 PASS | "Main gun destroyed"; MUST-NOT none      | b1_05 e20_*   |
| E21 | FAIL       | E21-001 PASS 5, E21-002 FAIL 26       | MUST-NOT (rifle on BM-13) saw "Main      | b1_06 e21_*   |
|     |            |                                       | gun damaged" (run1: 001 FAIL, 002 PASS)  |               |
| E22 | PASS       | E22-001 PASS 5 bursts                 | MUST-NOT: no blast reached the gun       | ------------- |
| E23 | PASS       | E23-001 PASS 5                        | MUST-NOT, nothing seen                   | ------------- |
| E24 | PASS / OBS | E24-001 OBSERVE 5, E24-002 PASS 5     | burst inside: 0 of 5 AI throws landed    | b1_06 e24_*   |
| E25 | PASS / OBS | E25-001 OBSERVE 5, E25-002 PASS 5     | fire bottle inside: 0 of 5 throws landed | b1_06 e25_*   |
| E26 | PASS       | E26-001 PASS 30                       | MUST-NOT, nothing seen                   | b1_06 e26_001 |
| E27 | UNTESTABLE | switched off in car.inc               | ---------------------------------------- | ------------- |
| E28 | FAIL       | E28-001 FAIL 10, E28-002 PASS 10,     | MUST "Tyre flat": 0/10 (run1 0/20)       | b1_06 e28_*   |
|     |            | S13-002 PASS 5                        |                                          |               |
| E29 | FAIL       | E29-001 FAIL 10, E29-002 PASS 10      | MUST bleeding popup on man: 0 of 10      | b1_07 e29_*   |
| E30 | FAIL       | E30-001 FAIL 5, E30-002 FAIL 5        | 001 MUST bleeding 0/5; 002 MUST-NOT      | ------------- |
|     |            |                                       | saw minor 2x, bleeding 1x (shown=0)      |               |
| E31 | UNTESTABLE | arming is a player button             | ---------------------------------------- | ------------- |
| E32 | FAIL       | 001 PASS 3, 002 PASS 30, 003 FAIL 1,  | 003: no auto smoke 5 s+ after hit;       | b1_07 e32_*   |
|     |            | 004 PASS 1, 005 OBSERVE 1, 006 VOID,  | 006/007 set-up not reached (4.3)         | b1_08 e32_*   |
|     |            | 007 VOID                              |                                          |               |
| E33 | UNTESTABLE | AI fire dependent                     | ---------------------------------------- | ------------- |
| E34 | NOT RUN    | S32 drive-over not built              | ---------------------------------------- | ------------- |
| E35 | UNTESTABLE | call-in unit                          | ---------------------------------------- | ------------- |
| E36 | PASS       | every hit in b1_01..b1_07             | "Hit: ..." 1 popup line per round        | ------------- |
|     |            |                                       | cases, 2 in S10-003 / S29-001, 4 in      |               |
|     |            |                                       | E01-001 (run1 up to 7); no               |               |
|     |            |                                       | robz_hl_once_stale alert                 |               |
| E37 | PASS       | E01 / S10 notPopups                   | no "Penetration" on non-piercing hits    | ------------- |

Blast (S29-005..013, vehicle death blast): run1 regraded S29-005..008 and 010..013 PASS, S17-001 PASS;
run2 S29-010..013 PASS, S29-005..008 VOID because control S17-001 failed in b1_09 (4.4), S29-009 OBSERVE (fire
only, no layer). Blasts made by a target object dying are recorded as secondary and not graded.

## 3. Each FAIL: raw lines and class

| case    | raw reference (run2)                                  | class    | why                                   |
| ------- | ----------------------------------------------------- | -------- | ------------------------------------- |
| E01-001 | b1_03 hitreport.log: 16 HIT, 0 "Internal spalling"    | mod      | classed round on a front it does not  |
| S10-001 | b1_01 hitreport.log: 10 HIT, 0 "Internal spalling"    | (likely) | pierce, def tags present (STATUS)     |
| E18-001 | b1_05 hitreport.log FIRE timeout reason=spent, shot 1 | test     | 4.1                                   |
| E19-001 | as E18                                                | test     | 4.1                                   |
| E21-002 | b1_06/hitreport.log:5360 "Main gun damaged"           | mod      | rifle bullet damaged the BM-13 gun    |
|         |                                                       | (likely) | (MUST-NOT)                            |
| E28-001 | b1_06 hitreport.log: 10 wheel HIT, 0 Tyre flat        | mod      | also 0 of 20 in run1                  |
| E29-001 | b1_07 hitreport.log: 10 HIT on man, 0 bleeding popup  | unclear  | popup may show only for own men       |
| E30-001 | b1_13 hitreport.log: 5 bursts, 0 bleeding popup       | unclear  | as E29                                |
| E30-002 | b1_14/hitreport.log:2556, 2628 (minor), 2692          | mod      | MUST-NOT saw bleeding (shown=0); run1 |
|         | (bleeding)                                            | (likely) | the same                              |
| E32-003 | b1_07 hitreport.log: no "Auto smoke" 5 s+ after hit   | unclear  | timing of the auto smoke not settled  |
| S17-001 | b1_09 hitreport.log: ring 4 m stand 0 of 2 dead       | test     | 4.4 (run1 2 of 2)                     |
| S33-001 | b1_01 game.log robz_pierce_ko_twice (2); b1_03        | unclear  | the 4 LOADGATE alerts of run1 are     |
|         | game.log robz_open_dead_vehicle (1)                   |          | gone; these 3 remain                  |

## 4. Open test faults

1. Ammunition: the rev 8 top-up did not end `spent`: b1_02 4 timeouts reason=spent (run1 10); S29-001..004 fired
   14 of 20; IS-2 HE 1 of 10 (E13, E18, E19). The pin refills the item but the gun stays spent, likely the cocked
   state [I]. Next: clear the cocked state / call the reload path in the pin, or use rzt_shoot for these cases.
2. Traverse: b1_02 still has 1 aim_not_reached at needYaw -20.4; the towed gun arc is under 20 deg; use 15.
3. E11, E32-006/007: no set-up command. Engine commands `rzt_bail <unit>` and `rzt_part <unit> <part> <state>`,
   writing type=SETUP lines, are needed (not added in pbfix).
4. S17-001 control: the stand ring at 4 m (0.68 r_k) gave 2 of 2 in run1 and 0 of 2 in run2; 2 men per ring is too
   few for a control. Make the 4 m ring observe, or put 6 men per ring.
5. E24-001, E25-001: AI throws, none landed inside in 5: N too small for a chance case.
6. Pictures: the rzt_view camera is too far for popup text to be readable (5).

## 5. Pictures checked by hand

| picture                          | hit vehicle seen     | popup readable | note             |
| -------------------------------- | -------------------- | -------------- | ---------------- |
| run2\b1_04\shots\e07_001_k40.png | yes, Pz IV H burning | no             | wide view, above |
| run2\b1_05\shots\e20_001_k10.png | no, Pak 36 far/small | no             | debris and smoke |

Only 2 of the 8 wanted were checked. Both show a camera too far for popups; the view distance is a test fault.

## 6. Still untested

E03, E05 split, E06, E08, E10, E11, E12, E14-E17, E27, E31, E33, E34, E35; S29-005..008 in run2.

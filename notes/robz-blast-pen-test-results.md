# RobZ Realism 1.31: blast and penetration test, graded state after round 3

Date:      2026-12-06 (jobs pbround3, r3notes)
Runs:      round 3, graded: run3c  E:\arsenal-tmp\pbtest\run3c  b1_01 b1_03 b1_04 b1_06   (run3c.compare.txt)
                            run3d  E:\arsenal-tmp\pbtest\run3d  b1_01 b1_06 (arc 0.85)   (run3d.compare.txt)
                            run3f  E:\arsenal-tmp\pbtest\run3f  b1_06 (picOn, 8 s backup) (run3f.compare.txt)
           round 3, used where run3c/d/f have no case: run3b b1_05 (E21, E24, E25, E28-001; exe 9b, valid)
           history only: run1, run2 (batch 1, exe rev 7 / 8); run3 (exe 9, b1_03 void); run3b other missions
           (void); run3e (b1_06, 1.5 s picture backup, E32-003 random bail, see 5)
Exe:       as64_ed.exe test build rev 9d (EditorRelease), engine branch robz-test-instruments, uncommitted;
           mirror E:\arsenal-tmp\pbtest\mirror\as64_ed.exe
Mod:       game copy = RobZ commit 7ce366f62 (the 2026-12-06 script changes in 7 are NOT in this copy)
Tool:      tools/pbtest (not committed); round 3 test fixes: E:\arsenal-tmp\wave23\pbround3.records.md
Status:    batch 1 GRADED. Totals: run3c PASS 17, FAIL 1 (S33), OBSERVE 3; run3d PASS 9, FAIL 1 (S33),
           OBSERVE 3; run3f PASS 8, FAIL 0, OBSERVE 1 (E32-005). The one FAIL left is mod data (S33, see 6).
           Batches 2-4 not run.

Verdicts:  PASS = wanted popup / tag / handler seen (MUST) or none seen (MUST-NOT); FAIL = the opposite;
           VOID = set-up did not happen; OBSERVE = chance case recorded only; DROPPED = owner took it out;
           UNTESTABLE / NOT RUN as named.
Pictures:  E:\arsenal-tmp\pbtest\<run>\<mission>\shots\<case key>_k<shot>.png (case key e01_001 = E01-001).
           In the table: <run>\<mission> <case key>.

## 1. Per effect (E01-E37)

| ID  | verdict    | cases (run, status, shots)         | expected vs seen                         | pictures          |
| --- | ---------- | ---------------------------------- | ---------------------------------------- | ----------------- |
| E01 | PASS       | E01-001 run3c PASS 52, E01-002     | MUST spall: 4 "Internal spalling" in 52  | run3c\b1_03       |
|     |            | run3c PASS 10; S10-001 run3c PASS  | Pak 40 APCBC hits on the Tiger II front; | e01_001, e01_002  |
|     |            | 52, run3d PASS 60; S10-002/003     | S10-001 1 in 52 / 1 in 60; MUST-NOT none | run3d\b1_01 s10_* |
|     |            | OBSERVE                            |                                          |                   |
| E02 | NOT RUN    | not in the round 3 subset          | run2: OBSERVE, none                      | ----------------- |
| E03 | NOT RUN    | no batch 1 case                    | ---------------------------------------- | ----------------- |
| E04 | PASS       | S29-003 run3c PASS 15, S29-004     | "Ammunition fire: knocked out" seen      | run3c\b1_03       |
|     |            | run3c PASS 11 (run3: S29-001..004  |                                          | s29_003, s29_004  |
|     |            | PASS)                              |                                          |                   |
| E05 | NOT RUN    | outcome split not graded           | ---------------------------------------- | ----------------- |
| E06 | UNTESTABLE | 250 s tail                         | ---------------------------------------- | ----------------- |
| E07 | NOT RUN    | not in the round 3 subset          | run2: PASS ("Engine fire")               | ----------------- |
| E08 | NOT RUN    | rides on E07                       | ---------------------------------------- | ----------------- |
| E09 | NOT RUN    | not in the round 3 subset          | run2: OBSERVE (p 0.03, none)             | ----------------- |
| E10 | NOT RUN    | rides on E07                       | ---------------------------------------- | ----------------- |
| E11 | PASS       | E11-001 run3c PASS 5 (rzt_bail)    | MUST robz_fire_contents: called 3 times, | run3c\b1_04       |
|     |            |                                    | all 5 crew out after 3-4 passes          | e11_001           |
| E12 | NOT RUN    | no batch 1 case                    | ---------------------------------------- | ----------------- |
| E13 | PASS       | E13-001 run3c PASS 10 of 10 fired  | "Fittings damaged: vision blocks, ..."   | run3c\b1_04 e13   |
| E14 | NOT RUN    | observe cells inside E13           | ---------------------------------------- | ----------------- |
| E15 | NOT RUN    | as E14                             | ---------------------------------------- | ----------------- |
| E16 | NOT RUN    | as E14                             | ---------------------------------------- | ----------------- |
| E17 | NOT RUN    | as E14                             | ---------------------------------------- | ----------------- |
| E18 | PASS       | E18-001 run3c PASS 10 of 10 fired  | "Suspension damaged: torsion bars        | run3c\b1_04 e18   |
|     |            |                                    | broken"                                  |                   |
| E19 | PASS       | E19-001 run3c PASS 6 of 6 fired    | "Engine destroyed" 1                     | run3c\b1_04 e19   |
| E20 | NOT RUN    | not in the round 3 subset          | run2: PASS ("Main gun destroyed")        | ----------------- |
| E21 | OBSERVE    | E21-001 run3b PASS 5, E21-002      | 001: "Main gun damaged" 3; 002 graded on | run3b\b1_05       |
|     |            | run3b PASS 1 (old grade)           | the old MUST-NOT; now OBSERVE until the  | e21_001, e21_002  |
|     |            |                                    | launcher change is deployed (see 7)      |                   |
| E22 | NOT RUN    | outside batch 1 in round 3         | run2 PASS; handler robz_gw_ko open (5)   | ----------------- |
| E23 | NOT RUN    | not in the round 3 subset          | run2: PASS                               | ----------------- |
| E24 | PASS       | E24-001 run3b PASS 2, E24-002      | synthetic HE into the Marder III floor:  | run3b\b1_05       |
|     |            | run3b PASS 5                       | "Burst inside the fighting compartment"  | e24_001, e24_002  |
| E25 | PASS / OBS | E25-001 run3b OBSERVE 10, E25-002  | 10 throws landed, 0 "Fire bottle broke   | run3b\b1_05       |
|     |            | run3b PASS 10                      | inside the fighting compartment" (5)     | e25_001, e25_002  |
| E26 | NOT RUN    | not in the round 3 subset          | run2: PASS                               | ----------------- |
| E27 | UNTESTABLE | switched off in car.inc            | ---------------------------------------- | ----------------- |
| E28 | PASS       | E28-001 run3b PASS 10, E28-002     | "Tyre flat" 2 (window 25 s, wheel        | run3b\b1_05 e28   |
|     |            | run3c PASS 5, run3d PASS 1, run3f  | broken); MUST-NOT, solid Pak 40          | run3f\b1_06 e28   |
|     |            | PASS 10                            | wheel: none                              |                   |
| E29 | DROPPED    | E29-001, E29-002 not built         | owner 2026-12-06: "Bleeding works it can |                   |
|     |            |                                    | be dropped"                              |                   |
| E30 | DROPPED    | E30-001, E30-002 not built         | as E29                                   | ----------------- |
| E31 | UNTESTABLE | arming is a player button          | ---------------------------------------- | ----------------- |
| E32 | PASS / OBS | run3c, run3d, run3f each: 001 PASS | MUST "Auto smoke" 5.0-5.4 s after the    | run3f\b1_06       |
|     |            | 3, 002 PASS 30, 003 PASS 1, 004    | hit; 006 bail cancels; 007 body broken   | e32_001..e32_007  |
|     |            | PASS 1, 005 OBSERVE 1, 006 PASS 1, | cancels; 005 stun row [I], none seen     |                   |
|     |            | 007 PASS 1                         |                                          |                   |
| E33 | UNTESTABLE | AI fire dependent                  | ---------------------------------------- | ----------------- |
| E34 | NOT RUN    | S32 drive-over not built           | ---------------------------------------- | ----------------- |
| E35 | UNTESTABLE | call-in unit                       | ---------------------------------------- | ----------------- |
| E36 | NOT RUN    | not graded in round 3              | run2: PASS (1 "Hit: ..." popup per       |                   |
|     |            |                                    | round)                                   |                   |
| E37 | NOT RUN    | not graded in round 3              | run2: PASS (no "Penetration" on          |                   |
|     |            |                                    | non-pierce)                              |                   |

Controls: S01-001 PASS (run3c, run3d); S10-001 PASS (run3c 52, run3d 60); S10-002/003 OBSERVE by design (edge band);
S13-001 VOID (grader, see 5); S13-002 PASS (run3); S17-001 PASS (run3, 8 men per ring); S29-005..008 PASS, S29-009
OBSERVE (run3, blast layers); S33-001 FAIL (run3c, run3d; mod data, see 6), PASS in run3f (b1_06 only).

History lines (not graded here):
- run1 / run2 (batch 1, exe rev 7 / 8): run2 PASS 28, FAIL 12, VOID 11, OBSERVE 5; FAILs were test faults
  (effdiag2.records.md) except S33.
- run3 (exe 9): PASS 25, FAIL 4 (E11, E19, E32-006, S33), VOID 4; E11, E19, E32-006 fixed in run3c.
- run3b (exe 9b): only b1_05 valid; S29-004 FAIL there (old ammo path), PASS in run3c.
- run3e (exe 9d, 1.5 s picture backup): E32-003 FAIL, the round pierced and the crew bailed 0.5 s after it.

## 2. Popup texts read from pictures by hand

Each matched to the damage_report lines of the same shot (helper E:\arsenal-tmp\pbtest\patch\shotpop.js).

| picture                      | case      | text read on the picture                                  |
| ---------------------------- | --------- | --------------------------------------------------------- |
| run3\b1_01\shots\2_1.png     | S01       | Hit: Hull front / Penetration / Ammunition fire: knocked  |
|                              |           | out / Knocked out / Transmission damaged                  |
| run3\b1_01\shots\13_1.png    | S10       | Hit: Hull front / Internal spalling                       |
| run3\b1_01\shots\17_1.png    | S10       | Hit: Shield / Hit: Track right                            |
| run3\b1_02\shots\0_1.png     | S13       | Hit: Track right / Track damaged                          |
| run3\b1_04\shots\1_1.png     | E11       | Hit: Shield / Crew injured                                |
| run3\b1_04\shots\5_1.png     | E13 / E18 | Fittings damaged: vision blocks, periscopes, hatches /    |
|                              |           | Suspension damaged: torsion bars broken / Hit: Hull top / |
|                              |           | Hull destroyed                                            |
| run3b\b1_05\shots\6_1.png    | E24       | Crew injured / Burst inside the fighting compartment      |
| run3b\b1_05\shots\0_1.png    | E21       | Main gun damaged                                          |
| run3f\b1_06\shots\e32_003_k1 | E32-003   | Auto smoke / Smoke launched (1 of 6)                      |

In the log but not on the picture (gone before it): "70% Degraded From Total Damage" (2_1), "Crew injured" (5_1).
Every other popup line in this file is graded from hitreport.log, not read from a picture.

## 3. Test faults fixed in round 3

| fault                            | fix                                              | proof                          |
| -------------------------------- | ------------------------------------------------ | ------------------------------ |
| popups not readable in pictures  | rzt_view holds the camera on the target's side,  | 9 pictures, list in 2          |
|                                  | 12 m, az +35, 28 deg (HitReport.cpp:2028,        |                                |
|                                  | runner.js --view)                                |                                |
| E32 popup comes 5 s after hit    | runner picOn: picture when the SCRIPT line shows | run3f e32_003_k1               |
|                                  | (+0.5 game s), 8 s wall backup                   |                                |
| ammo "spent" after 1 round       | engine eAmmo::LoadNow when Reload cannot start   | run3d S10-001 60/60; E13       |
|                                  | (eWeaponAmmo.cpp:376, HitReport.cpp:1150-1158)   | 10/10, E18 10/10, E19 6/6      |
| no bail / part set-up            | rzt_bail, rzt_part (rev 9); bail retried every   | E11-001, E32-006, E32-007 PASS |
|                                  | 400 game ms, 8 passes, only true unboards        |                                |
|                                  | counted                                          |                                |
| E11 handler not matched          | lib.js:458 normalises `call "x"` handler names   | E11-001 PASS                   |
| aim at exactly 15 deg            | row width 2 d tan(15) x 0.85; aim fallback       | run3d 0 aim_not_reached        |
|                                  | sleeps 1.5 s                                     |                                |
| S17-001 too few men              | 16 rays, stand and crawl, 8 per ring             | run3 S17-001 PASS              |
| E24 / E25 throws missed          | E24 synthetic HE into op_in; E25 closer throw, N | run3b E24 PASS, E25 10 landed  |
|                                  | 10                                               |                                |
| E01 round without a spall class  | Pak 40 APCBC (highvel_medium), 60 hits           | run3c E01-001 4 spall          |
| E28 window closed too early      | SCRIPT window 25 s, graded on wheel broken       | run3b E28-001 PASS             |
| E32-003 target had no launcher   | Pz IV G with cups launcher, 50 Pak 38 APC on     | run3c, run3d, run3f PASS       |
|                                  | hull front                                       |                                |
| S33 same-round double knock-out  | robz_pierce_ko_twice set aside when one round    | run3c 2, run3d 3 set aside     |
|                                  | made both                                        |                                |

## 4. Verdict by class

- Mod faults proven in round 3: one, S33 (robz_mantlet_gun_turret_tag, see 6).
- Test faults left: E32-003 random bail, E25-001, S13-001 grader, popup crowding (5).

## 5. Still open

| item                   | what                                                  | next                                |
| ---------------------- | ----------------------------------------------------- | ----------------------------------- |
| E32-003 random bail    | the 50 mm APC can pierce the Pz IV G hull front and   | grade VOID when crew_out comes      |
|                        | the crew bails, which cancels the countdown by design | before the launch, or a round that  |
|                        | (run3e)                                               | does not pierce                     |
| E25-001                | 0 "Fire bottle broke inside" in 10 landed throws: the | synthetic bottle burst inside, or a |
|                        | bottle {on contact} may break on the rim              | mod-side check                      |
| E21-002                | OBSERVE until the launcher change (7) is in the game  | rerun as MUST cook-off with a       |
|                        | copy; then rifle ball on the rails must cook a loaded | piercing ball                       |
|                        | BM-13 off                                             |                                     |
| S13-001 grader         | VOID: the binomial grader counts `RZT shot` marks     | grader fix in tools/pbtest          |
|                        | that runner cases do not write                        |                                     |
| more than 4 popups     | one shot with over about 4 popups: the oldest are     | mod UI popup lifetime; not the rig; |
|                        | gone before the picture ("70% Degraded", "Crew        | log is the record                   |
|                        | injured")                                             |                                     |
| E22 robz_gw_ko         | MUST-NOT handler kept; check it is not a roll called  | before batch 2                      |
|                        | on every burst                                        |                                     |
| S33 mantlet turret tag | mod data, see 6                                       | def fix proposed, not applied       |
| batches 2-4            | not run; full plan also has 28 source failures        | after batch 1 is closed             |
|                        | (S30/S31: no mg42 / dshk shooter, no fuel volume on   |                                     |
|                        | sdkfz251_1)                                           |                                     |
| E32-005                | OBSERVE: stun row is [I], no "Auto smoke" in 1 shot   | more shots or a stun set-up         |

## 6. S33: robz_mantlet_gun_turret_tag (mod data)

- Alert from tank.inc:1199-1201 on every pz6bh mantlet hit (run3c\b1_01\game.log:1576 and on; run3d 4 more).
- Cause [V engine source + hitreport LIST]: the def block {tags "-turret mantlet_gun"} is ONE string. The engine
  reads a one-string tag list into a new set first (eTags.cpp:77-128, eTags(text, ' ')), so "-turret" removes
  nothing from the volume; only separate strings ({tags "-turret" "mantlet_gun"}) remove. The macro armor_mantlet
  (tank_unarmed.ext:552) adds turret, so the volume ends as mantlet|turret|mantlet_gun (run3c\b1_01
  hitreport.log:21).
- Effect: a mantlet pierce runs the turret branch (tank.inc:1601 is before :1622 mantlet_gun): turret damage
  counter ("50% Degraded"), turret "Penetration" text, turret explosive / destroy / break rolls and the ammo fire
  roll, as if the turret front behind it were pierced. Spall is right (gate at tank.inc:1198 tests mantlet_gun first).
- Scope: 169 mantlet volumes in 169 vehicle defs; 251 one-string blocks in 245 files.
- Proposed fix (not applied): E:\arsenal-tmp\wave23\r3notes.records.md.

## 7. Script changes made on 2026-12-06 that still need their own cases

Not in the game copy used by round 3. Must / must-not from E:\arsenal-tmp\wave23\launcherfix.records.md.

| change                                  | must                                   | must not                          |
| --------------------------------------- | -------------------------------------- | --------------------------------- |
| launcher: any round that pierces the    | loaded BM-13, 7.92 mm ball on the      | blast or HE without a pierce:     |
| tube of a loaded launcher cooks it off; | rails: pierce vol=gun, 16 events,      | rocket events; empty launcher:    |
| blast only breaks it (N-512, N-513)     | destroyed 7.5 s; Calliope 75 mm AP:    | events; SMG round: events;        |
|                                         | rack cook-off                          | game.log robz_rl_pierce_fg        |
| player vehicle auto smoke OFF by        | own tank after one press: "Auto smoke  | own tank, no press, pierced:      |
| default, AI ON (N-515)                  | ON", smoke 5 s or more after a pierce; | smoke; after a second press:      |
|                                         | AI / bot tank: smoke with no press     | smoke; robz_asv_on_off_both       |
| tanks: no upward hop on destroy (N-517) | turret and torn parts still fly;       | whole light / medium / heavy tank |
|                                         | small sideways rock at most            | hop on a big HE burst or ammo     |
|                                         |                                        | explosion                         |
| tank_light: duplicate shell_big fg row  | light tank, 105 mm HE: one shell_big   | a second spall / kill / ammo fire |
| off (N-501)                             | fg roll set in the trace               | roll set                          |

Effect on round 3 cases [I]: if an E32 target is user controlled in the test mission (as the E30 men were),
after deploy it needs the button press or an AI owner to keep its MUST. E21-002 becomes a MUST cook-off.

## 8. Still untested

E02, E03, E05 split, E06, E07-E10, E12, E14-E17, E20, E22, E23, E26, E27, E31, E33-E37 in round 3; batches 2-4.

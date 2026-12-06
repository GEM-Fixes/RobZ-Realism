# RobZ Realism 1.31: blast and penetration test, batch 1 results (run1)

Date:      2026-12-06 (job pbbatch1)
Run:       E:\arsenal-tmp\pbtest\run1 (runner.json, report.json, results.md from `pbtest compare`)
Exe:       as64_ed.exe EditorRelease x64, 2026-12-06 05:43, 17,635,840 bytes (engine branch robz-test-instruments,
           uncommitted; rzt-commands.md / hitreport-format.md revision 7)
Mod:       RobZ repo commit 42c3f3354 (2026-12-06 04:46 "open items: N-491, N-492 lines within 120 characters");
           game copy deployed by the paks deploy that ended 05:29 (deploy.done "exit 0")
Plan:      robz-blast-pen-test-plan.md section 8; effect list E:\arsenal-tmp\pbtest\effects-131.md
Status:    PARTIAL. All 14 batch 1 missions ran (END 13, MISSION_END 1 = b1_07, VOID 1 = b1_09). Rows from
           patch\effrows.js over run1\report.json (compare: PASS 18 FAIL 16 VOID 19 OBSERVE 3 NOT_RUN 275,
           alerts 205, log errors 14). Sections 3-8 still cover b1_01..b1_05 only. Faults in 3.6.

Verdicts:  PASS = the wanted popup / tag / handler seen (MUST) or none seen (MUST-NOT); FAIL = the opposite;
           VOID = the setup did not happen (no shot, no hit, chance case with nothing seen); NOT TESTABLE = no
           case can express it yet; NOT RUN = case exists but its mission is not graded in this file.
Fault tags: mod fault / test fault / unclear.

## 1. Speed and instruments

| item                        | value                                                                          |
|-----------------------------|--------------------------------------------------------------------------------|
| runner options              | --batch 1 --insts 2,3 --ratio 8 --slow-window --present 0 (2 instances)        |
| game s per wall s (PERF)    | 8.0 at the top (ratio=8.01); 7.27 for a whole mission (smoke7 b1_01)            |
| fps with r_presentInterval 0| 235-240 (was 60 with vsync; fps=60.0 in every older PERF line)                 |
| rzt_fire settle gate        | holds 32-41 quants a shot, accuracy=1 at release, errDeg 0.03-0.08             |
| S01-001 control hits        | 3 of 3 (smoke7 with the first gate, before the accuracy condition: 1 of 3)     |
| third instance              | not used: free memory 4.3-5.5 GB at the starts, runner gate needs 1.5 + 1.6 GB  |

## 2. Per effect (E01-E37)

| ID  | verdict      | cases (status, shots fired)                         | expected vs seen                                   |
|-----|--------------|-----------------------------------------------------|----------------------------------------------------|
| E01 | FAIL         | S10-001 FAIL 10, E01-001 FAIL 16, E01-002 FAIL 9,   | MUST spall popup: 0 in 26 non-piercing 37 mm hits  |
|     |              | S10-002 PASS 10, S10-003 PASS 10                    | (9 ricochet, 6 spent on E01-001); E01-002 MUST-NOT |
|     |              |                                                     | saw "Ammunition fire: knocked out" (see 3.2)       |
| E02 | VOID         | E02-001 VOID 16 (observe)                           | "Knocked out" 0 of 16; chance x0.3 after a spall   |
| E03 | NOT RUN      | no batch 1 case (shatter)                           | -                                                  |
| E04 | PASS         | S29-001..004 PASS 13/13/13/14                       | "Ammunition fire: knocked out" 8/12/4/12 lines     |
| E05 | NOT RUN      | outcome lines of S29 not graded (burn vs detonate)  | recorded in b1_02 / b1_03 hitreport only           |
| E06 | NOT TESTABLE | 250 s tail, no case                                 | -                                                  |
| E07 | FAIL         | E07-001 FAIL 14                                     | "Engine fire" 0 in 14 shots at the engine, p 0.25  |
| E08 | NOT RUN      | rides on E07 (nothing to put out)                   | -                                                  |
| E09 | PASS         | E09-001 PASS 46 (observe)                           | "Electrical fire" seen                              |
| E10 | NOT RUN      | rides on E07                                        | -                                                  |
| E11 | NOT TESTABLE | needs a bail-out first                              | -                                                  |
| E12 | NOT RUN      | no batch 1 case                                     | -                                                  |
| E13 | FAIL         | E13-001 FAIL, 1 of 10 rounds fired                  | test fault: the IS-2 had one HE round (3.3)        |
| E14 | NOT RUN      | observe inside E13 (1 shot)                         | -                                                  |
| E15 | NOT RUN      | observe inside E13 (1 shot)                         | -                                                  |
| E16 | NOT RUN      | observe inside E13 (1 shot)                         | -                                                  |
| E17 | NOT RUN      | observe inside E13 (1 shot)                         | -                                                  |
| E18 | FAIL         | E18-001 FAIL, 1 of 10 fired                         | test fault (3.3)                                   |
| E19 | FAIL         | E19-001 FAIL, 1 of 10 fired                         | test fault (3.3); engine part broken, no popup     |
| E20 | FAIL         | E20-001 FAIL 9, E20-002 PASS 10                     | MUST: gun:destroyed part seen, popup "Knocked out", |
|     |              |                                                     | no component/gun_destroyed text (unclear, 3.4)     |
| E21 | FAIL         | E21-001 FAIL 5, E21-002 PASS 30                     | MUST "Main gun damaged": 0 of 5; gun:broken seen   |
| E22 | VOID         | E22-001 VOID 5                                      | no SCRIPT / FIRE lines in b1_11 (instrument 0.6 ms)|
| E23 | PASS         | E23-001 PASS 5                                      | MUST-NOT, nothing seen                             |
| E24 | PARTIAL      | E24-001 VOID 2, E24-002 PASS 5                      | MUST burst popup: nothing seen in 2 shots          |
| E25 | VOID         | E25-001 VOID 5, E25-002 VOID 0 (no shot fired)      | fire bottle popup not seen, chance case            |
| E26 | PASS         | E26-001 PASS 30                                     | MUST-NOT, nothing seen                             |
| E27 | NOT TESTABLE | switched off in car.inc; alert robz_pierce_fuel_called not seen in b1_01-05 | - |
| E28 | FAIL         | S13-002 FAIL 10, E28-001 FAIL 10, E28-002 PASS 10   | MUST "Tyre flat": 0 of 20 (shield:broken only)     |
| E29 | FAIL         | E29-001 FAIL 10, E29-002 PASS 10                    | MUST bleeding popup: 0 of 10                       |
| E30 | FAIL         | E30-001 PASS 5, E30-002 FAIL 5                      | MUST-NOT (b1_14) saw "minor bleeding" 3x, shown=0  |
| E31 | NOT TESTABLE | arming is a player button; no rzt command raises an entity event (manual cases E31-003..005) | - |
| E32 | FAIL         | 001 PASS 3, 002 PASS 30, 003 FAIL 1, 004 VOID 0,    | 003: no HIT (firstHitT null); 004/005: no SCRIPT / |
|     |              | 005 VOID 0, 006 VOID 1, 007 VOID 0                  | FIRE lines (b1_07 MISSION_END); 006: no bail-out;  |
|     |              |                                                     | 007: no body:broken                                |
| E33 | NOT TESTABLE | jam is AI-fire dependent, no case                   | -                                                  |
| E34 | NOT RUN      | S32 drive-over not built                            | -                                                  |
| E35 | NOT TESTABLE | Karl / Thor call-in                                 | -                                                  |
| E36 | PASS (issue) | every hit in b1_01-05                               | hit popup right side and part, but 7 lines per hit |
| E37 | PASS         | E01 / S10 notPopups                                 | no "Penetration" on 37 mm front hits               |

## 3. Faults found (most important first)

### 3.1 E36 hit popup written 7 times per hit (mod fault, likely)
- One bullet_hit, 7 identical damage_report lines in the same quant, depth 1, e.g. run1\b1_01\hitreport.log
  lines 26203, 26324, 26445, 26566, 26687, 26808, 26929 (t=364277, target rzt_s10_001_t4, "Hit: Hull front").
- Script: IE/tank.inc:1018-1070, the hit location block inside the define damage_process_bullet_hit, which
  the tank expands once per stuff row; the block is guarded by `if stuff "shell"` only, not by the row's
  staff, so every expanded row that runs shows it again [I]. Picture run1\b1_01\shots\7_1.png shows one
  "Hit: Hull front" (the copies are drawn on top of each other).

### 3.2 E01-002 MUST-NOT saw an ammunition fire (test fault, likely)
- 75 Pak 40 APCBC at the left track from the side (az 90) pierces the hull side behind it; the ammunition
  fire is a legal outcome (safety_fire.inc robz_fire_pierce_body @295). The case aims too near the hull.
  Raw: run1\b1_03\hitreport.log:119255. Fix: aim the track at az 0 or use rzt_shoot bone= on a road wheel.

### 3.3 Rounds missing: "spent" timeouts (test fault)
- b1_02: 10 FIRE timeouts reason=spent; E13/E18/E19 fired 1 of 10 (IS-2 122 HE). The mission loads N rounds
  of the case item, but ammo= pinning puts rounds into the magazine with SetFilling and the box is not
  topped up; S29 fired 13 of 20. Fix: load N x 2 rounds or let rzt_fire take the round from the box.
- b1_02: 3 timeouts aim_not_reached at needYaw -29..-30 deg: the lane's outer targets are outside the gun's
  traverse (Pak). Fix: narrower lanes for towed guns.

### 3.4 E20-001 gun destroyed without its popup (unclear)
- The Pak 36 target's gun part went to destroyed and "Knocked out" showed, but no component/gun_destroyed
  text in run1\b1_05\hitreport.log for rzt_e20_001. robz_gun_bighit_hits.inc @82-102 may not run for a
  piercing kill, or the gun died through the generic path. Needs the SCRIPT trace read by hand.

### 3.5 E01 / E07 zero counts (unclear)
- E01: 0 spall popups in 26 non-piercing hits at p 0.075 per hit (P(0) about 0.13). E07: 0 engine fires in
  14 rear engine hits at p 0.25 per pierce (P(0) about 0.02 if all pierced). The trace had no sp_pend tag
  line for E01-001. E07 is the stronger signal; check safety_fire.inc robz_fire_engine_pierce @388 gates.

### 3.6 b1_06..b1_14 (rows only, pictures not checked by hand)

- b1_09 VOID: control S17-001 FAIL (kill counts out of band), so S29-005..009 are VOID (test fault or mod, unclear).
- S29-005..013 blast: 899 BLAST2 stage=target lines in b1_09 and 2284 blast lines in b1_10, but the grader
  read n=0. It reads type=BLAST; the exe writes type=BLAST2 (test fault, grader). compare also threw on a
  blast entry without fields at lib.js:282; a null guard was added there so compare could finish.
- b1_07 ended by MISSION_END with E32-003..005 open; E32-004/005 have no SCRIPT / FIRE lines.
- b1_09..b1_14 ran at about 3.2x with fps 56-60 (the 8x speed and 235 fps of b1_06..b1_08 not reached).

## 4. Controls

| case    | result                                                                               |
|---------|--------------------------------------------------------------------------------------|
| S01-001 | 3 of 3 rounds fired and hit (Tiger II 88 APCBC on T-34, 100 m), settle gate on        |
| S13-001 | 10 of 10 hit; S13-002 6 of 10                                                        |
| S10-001..003 | 7 / 7 / 5 hits of 10 (37 mm Pak 36 still has its own spread)                   |
| S33     | ROBZ-ALERT lines: b1_01 18, b1_02 44, b1_03 39, b1_04 96, b1_05 0 (see 5)            |

## 5. Log errors and alerts (b1_01..b1_05)

- game.log lines with "error": 0 in each mission.
- ROBZ-ALERT by name: robz_prop_tag_missing 55, robz_pierce_ko_twice 45, robz_nx_base_tag_missing 35,
  robz_af_step_none 35, robz_ck_box_tags_missing 18, robz_damage_counter_no_row 9 (and fewer others).

## 6. Blast inner ring numbers

Not graded in this file: the blast missions b1_09..b1_14 ran after it was written. Read results.md of the
final compare in E:\arsenal-tmp\pbtest\run1.

## 7. Still untested

- Everything in b1_06..b1_14 at the time of writing (E21, E22, E23, E24, E25, E26, E28, E29, E30, E32 and the
  S17 / S29 blast cases), the VOID reruns at --ratio 1.
- E03, E05 outcome split, E06, E08, E10, E11, E12, E14-E17, E27, E31, E33, E34, E35.

## 8. Pictures

Total size about 1.6 GB for b1_01..b1_05 (over 50 MB): left in E:\arsenal-tmp\pbtest\run1\<mission>\shots\.
Named pictures: <case key>_k<shot>.png (end of hold), automatic ones <serial>_1.png / _2.png.
Checked by hand: b1_01 7_1.png (one "Hit: Hull front" over the hit tank, as the SCRIPT text line says).

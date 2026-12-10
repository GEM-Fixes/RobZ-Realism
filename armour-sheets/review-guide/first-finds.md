# First finds from writing the guide

Seen on 2026-12-10 while the guide writers read about 50 sheets. None is confirmed. Each needs the def read
and a source for the expected value before anything is changed. Use them as worked examples of what a
finding looks like, and as a head start for the review.

Severity: big = likely wrong by a lot, small = likely wrong by a little, question = may be right.

## Tanks and self-propelled guns

| Sheet                                | What was seen                                                  | Severity |
|--------------------------------------|----------------------------------------------------------------|----------|
| tank_heavy/su152                     | body1 strip 0.1 mm in front and rear views; body4 and mantlet  | big      |
|                                      | 0.1 in top view; the crew box (1 mm) shows from outside        |          |
| tank_medium/m3grant                  | engine deck reads 40 mm in top view (the engine front value);  | big      |
|                                      | its own top value is 25, the hull roof 12.7                    |          |
| 13 sheets: elefant, elefant_ger2,    | gun_breech reads 0 mm; other tanks give it the gun figure      | big      |
| ho-ri, l35lf, su76, su76_guard,      |                                                                |          |
| grant_m3, grant_m3r, m3grant,        |                                                                |          |
| stug3f, stug3f_8, stug4g, stug4g_vet |                                                                |          |
| tank_medium/t34_0                    | stray 94.7 mm on small body1 faces                             | small    |
| tank_medium/pz4h                     | 6 skirt plates on the left, 5 on the right                     | question |
| Sherman marks                        | lower nose 44.1 on m4a4, m4a2, m4a3_75; 96.4 on m4a1; 103.5 on | question |
|                                      | m4sherman, m4a3e8: check each mark against its real hull       |          |
| tank_medium/hetzer                   | hull sides 16.4 against a book 20; may be a wanted conversion  | question |
| stug3e, bt7_35                       | thin 0.1 mm strips on outer plates: fault, or edges seen       | question |
|                                      | side-on                                                        |          |
| np_t48_en, np_t48_us                 | turret at 0 on every face; np_t48 has no turret volume         | question |

## Other vehicles and guns

| Sheet                                | What was seen                                                  | Severity |
|--------------------------------------|----------------------------------------------------------------|----------|
| marine/lcvp                          | body_rear 20 mm on every face; armoured sides read 6.4 and the | big      |
|                                      | real stern was plywood                                         |          |
| cannon/np_ml20                       | no shield volume; the real ML-20 had a shield                  | big      |
| cannon/flak38                        | four-barrel model (gun1 to gun4), like a Flakvierling;         | question |
|                                      | 2cm_flakvierling38 also exists                                 |          |
| btr/m3                               | front roller reads 15 mm; floor 6.4                            | small    |
| btr/sdkfz251_1 against the two       | floor 4 mm against 8 mm; the np_sdkfz251_10 sheets have no     | small    |
| np_sdkfz251_10 sheets                | interior parts (known: missing extension files, N-597)         |          |
| airborne/bf109g against il-2         | whole Bf 109 fuselage 5 mm, the same as the Il-2 armoured tub; | small    |
|                                      | Il-2 propeller 10 mm against 0.5; Il-2 cabin reads 0           |          |
| pak40, zis3, np_ml20                 | gun trails 7 mm, wheels 4, body 10: plate figures on soft parts| small    |
| cannon/2cm_flak38                    | limber parts 7 mm; barrel 10 mm for a 2 cm gun                 | small    |
| halftracks (3 checked)               | tracks read 20 mm                                              | question |
| btr/sdkfz222                         | body1 shows 6 and 9 mm in the rear view: left and right may    | question |
|                                      | not match                                                      |          |
| car/blitz3_6                         | shield switched off in the model                               | question |

## Shape and placement (part 6 patterns)

| Sheet                                | What was seen                                                  | Sure     |
|--------------------------------------|----------------------------------------------------------------|----------|
| cannon/type41_mountaingun            | both wheels on one side; wheelright sits on the left           | high     |
| cannon/karlthor                      | inventory box floats about 0.4 m above the rear deck, can be   | high     |
|                                      | seen and hit from outside                                      |          |
| airborne/ju-52                       | engine named in the def but not in the model                   | high     |
| cannon/flak38                        | the four guns and the shields point to the rear; shield_left   | high     |
|                                      | sits on the right (whether it matters in game: medium)         |          |
| cannon/flak38_wheeled                | shield_left and shield_right swapped                           | medium   |
| btr/np_m15a1                         | gun points to the rear; turret is one crude box over the rear  | medium   |
| btr/sdkfz301wanze                    | launcher box over the left track; gun_breech seen from outside;| medium   |
|                                      | gun_breech, turret_drive, transmission share one box           |          |
| cannon/pz_turret                     | side plates point-mirrored instead of mirrored                 | medium   |
| cannon/2cm_flakvierling38            | no barrel volumes at all                                       | medium   |
| marine/lcvp                          | no floor under the troop well; stern is one block              | medium   |
| btr/ha-to                            | turret box mid-hull away from the mortar; breech sticks out    | low      |
|                                      | behind the rear plate                                          |          |
| btr/m3a1scout                        | 2 shields on one side, 1 on the other                          | question |
| cannon/vickers                       | wheel names swapped (name only)                                | low      |
| btr/ba11                             | part name typo wheellleft3 (flagged by a scan, sheet not read) | question |
| btr/np_sdkfz251_17, cannon/          | turret off centre (flagged by a scan, sheets not read)         | question |
| 37mm_flak_36, cannon/np_m5cannon     |                                                                |          |

## About the sheet set itself

- INDEX.md header says "no sheet: 0", but its last section lists 1090 defs with no sheet (wrecks, crates,
  spawners). The header line is wrong or means something narrower.
- View captions say "tank" on every sheet, also on planes, guns and tripods.

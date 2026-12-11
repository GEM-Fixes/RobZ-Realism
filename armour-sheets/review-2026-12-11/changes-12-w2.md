# Batch 12 model fixes, wave 2 (tank_light), 2026-12-11

Owner answers 2026-12-11 (WAVE2.md A1..A11). Worker 12. Nothing was run in the game: every change is [T] until a
game test. Nothing committed. Backups: E:\RobZ Realism\backups\modelfix\12-w2\ (40 files, paths relative to the
mod). Each changed block has a dated comment. Model units: 20 per metre. Breech positions are x on bone gun_rot.
Checks: avdiff (30 defs, only intended rows), defcheck (0 findings in batch files), AFTER sheets
review-2026-12-11\after\tank_light\<name>.png looked at.
x files: not changed. A1: wreck x defs call no class macro, so need nothing unless one names gun_breech.

## 1. Fixes made

| ans   | unit           | done (old -> new)                          | source               | x-file follow-up     |
|-------|----------------|--------------------------------------------|----------------------|----------------------|
| A1    | chi-ha120      | gun_breech placed: Box 14 10 10 on gun_rot | breech.js; 120 mm    | none (wreck defs     |
|       |                | at x -13 (breech.js -7, moved back until   |                      | call no class macro) |
|       |                | hidden). Was class box                     |                      |                      |
| A1    | chi-ha47       | Box 8 6 6 at x -8 (breech.js -4)           | breech.js; 47 mm     | none                 |
| A1    | marder_3m,     | Box 10 7 7 at x -24.4                      | breech.js; 75 mm     | none                 |
|       | marder_3m_ss   | (marder_3m_body.inc). Open casemate: seen  |                      |                      |
|       |                | in all views at any shift, kept at         |                      |                      |
|       |                | breech.js                                  |                      |                      |
| A1    | matildamk1     | Box 6 5 5 at x 5 (bone x points back;      | breech.js            | none                 |
|       |                | breech.js 3)                               |                      |                      |
| A1    | mk7, mk7_43    | Box 6 5 5 at x -7 (breech.js -3)           | breech.js; 40 mm     | none                 |
| A1    | nimrod         | Box 6 5 5 at x -6.57; open top, seen from  | breech.js; 40 mm     | none                 |
|       |                | top                                        |                      |                      |
| A1    | P40            | Box 10 7 7 at x -8 (breech.js -5)          | breech.js; 75 mm     | none                 |
| A1    | pz1, pz1_ger2  | Box 6 5 5 at x -6.83; open Flak mount,     | breech.js; 20 mm     | none                 |
|       |                | seen left/right                            |                      |                      |
| A1    | pz2f           | Box 6 5 5 at x -5.15, interior             | breech.js; 20 mm     | none                 |
| A1    | pz2l           | Box 6 5 5 at x -7 (breech.js -3)           | breech.js; 20 mm     | none                 |
| A1    | pzkpfw38t_aufk | Box 6 5 5 at x -3; open turret, seen in    | breech.js            | none                 |
|       |                | all views even 7 steps back, kept at       |                      |                      |
|       |                | breech.js [I]                              |                      |                      |
| A1    | pzkpfw38t_b    | Box 6 5 5 at x -5 (breech.js -3)           | breech.js; 37 mm     | none                 |
| A1    | su76,          | Box 10 7 7 at x -8.09; open, seen top/rear | breech.js; 76 mm     | none                 |
|       | su76_guard     |                                            |                      |                      |
| A1    | t26            | Box 8 6 6 at x -4, interior                | breech.js; 45 mm     | none                 |
| A1    | t60            | Box 6 5 5 at x -3, interior                | breech.js; 20 mm     | none                 |
| A1    | t70, t70_guard | Box 8 6 6 at x -4, interior                | breech.js; 45 mm     | none                 |
| A1    | tacam_r2       | Box 10 7 7 at x -9.01, interior            | breech.js; 76 mm     | none                 |
| A1    | tacam_t60      | Box 10 7 7 at x -5; open casemate, seen in | breech.js; 76 mm     | none                 |
|       |                | all views at any shift, kept at breech.js  |                      |                      |
| A1    | zsu37          | Box 6 5 5 at x -3; open top, seen from top | breech.js; 37 mm     | none                 |
| A1    | pz1b,          | no main gun: ("robz_breech_none") added    | BREECH.md            | none                 |
|       | pz1b_ger2,     | (ss-ki via ss-ki_body.inc). gun_breech     |                      |                      |
|       | sdkfz303,      | 15/25 -> 0, no hit                         |                      |                      |
|       | ss-d, ss-ki,   |                                            |                      |                      |
|       | ss-ki_single   |                                            |                      |                      |
| A3    | su76,          | gun_breech read 0 -> 26 (the gun figure):  | gun 26               | x def: same if it    |
|       | su76_guard     | {volume "gun_breech" {thickness 26}}       |                      | reads 0              |
| A6    | mk7, mk7_43    | coax Besa: new Cylinder mgun in mk7.mdl +  | MG rule 6            | x mdl mgun if bone   |
|       |                | def mgun 6. none -> 6                      |                      |                      |
| A6    | t70, t70_guard | coax DT: Cylinder mgun in t70.mdl, 6. none | MG rule 6            | x mdl mgun if bone   |
|       |                | -> 6                                       |                      |                      |
| A6    | pz2f           | Cylinder mgun in pz2f.mdl, 6. none -> 6    | MG rule 6            | x mdl mgun if bone   |
| A6    | pz1b,          | mgun (shooter00) and mgun1 (shooter01) in  | MG rule 6            | x mdl same           |
|       | pz1b_ger2      | pz1b.mdl, 6 each. none -> 6                |                      |                      |
| A6    | pzkpfw38t_b    | hull ZB 53: mgun2 in pz38t.mdl, 6. none -> | MG rule 6            | x mdl same           |
|       |                | 6                                          |                      |                      |
| A6    | chi-ha120      | hull MG: mgun in chi-ha120.mdl, 6. none -> | MG rule 6            | x mdl same           |
|       |                | 6                                          |                      |                      |
| A6    | chi-ha47       | hull mgun and rear turret mgun3, 6 each.   | MG rule 6            | x mdl same           |
|       |                | none -> 6                                  |                      |                      |
| A6    | t26            | coax mgun1 and rear mgun2 in               | MG rule 6            | x mdl same           |
|       |                | t-26_1939.mdl, 6 each. none -> 6           |                      |                      |
| A6    | tacam_r2       | mgun1 in tacam_r2.mdl, 6. none -> 6        | MG rule 6            | x mdl same           |
| A6    | ss-d, ss-ki,   | mgun and mgun1 (side MG) in ss-d.mdl, 6    | MG rule 6            | x mdl same           |
|       | ss-ki_single   | each; def lines in ss-d.def and            |                      |                      |
|       |                | ss-ki_body.inc. none -> 6                  |                      |                      |
| A8    | mk7, mk7_43    | interior engine -> ("armor_engine" t(10)). | engine rule 10       | x def if class       |
|       |                | Was 16                                     |                      | engine               |
| A8    | pz1, pz1_ger2  | engine 12 (class) -> 10                    | engine rule 10       | same                 |
| A8    | pz1b,          | engine 5/10/10/6 -> 10 all faces (front    | engine rule 10       | same                 |
|       | pz1b_ger2      | and rear rise)                             |                      |                      |
| A8    | pz2f, pz2l     | engine 10/15/15/8 -> 10                    | engine rule 10       | same                 |
| A8    | chi-ha120,     | engine 12 -> 10                            | engine rule 10       | same                 |
|       | chi-ha47       |                                            |                      |                      |
| A8    | ss-d, ss-ki,   | engine 20 -> 10                            | engine rule 10       | same                 |
|       | ss-ki_single   |                                            |                      |                      |
| A8    | su76,          | engine 10/15/15/7 -> 10                    | engine rule 10       | same                 |
|       | su76_guard     |                                            |                      |                      |
| A8    | t60            | engine 30/15/25/10 -> 10                   | engine rule 10       | same                 |
| A8    | t70, t70_guard | engine 12 -> 10                            | engine rule 10       | same                 |
| A9    | P40            | p40.mdl "Crew" -> "crew", "Inventory" ->   | lower-case rule      | p40 x mdl same       |
|       |                | "inventory"; values 1 and 0.1 unchanged    |                      |                      |
| A9    | zsu37          | def {Volume "Fuel" -> {volume "fuel";      | lower-case rule      | none                 |
|       |                | still dead (no model volume)               |                      |                      |
| A11   | matildamk1     | main weapon is a cannon: new Cylinder gun  | barrel rule; mod 20  | x mdl gun if bone    |
|       |                | 1.6 x 5.8 on gun_rot (matildamk1.mdl); def | mm barrels 10; GoH   |                      |
|       |                | gun 10 [I], setting gun 0 for the area,    | 40 not copied        |                      |
|       |                | gun_breech kept 25                         |                      |                      |
| step7 | sdkfz303       | internal_components, turret_drive,         | BREECH step 7        | none                 |
|       |                | vertical_drive, transmission sat 0.75-1.25 |                      |                      |
|       |                | m over the hull; placed at body (0 0 6),   |                      |                      |
|       |                | now interior. 0.5 m cube is taller than    |                      |                      |
|       |                | the 0.43 m hull [I]                        |                      |                      |

## 2. Not done and why

| ans   | unit           | done (old -> new)                          | source               | x-file follow-up     |
|-------|----------------|--------------------------------------------|----------------------|----------------------|
| A2    | pzkpfw38t_b,   | ring bands W0593, W0604 done in wave 1     | -                    | -                    |
|       | t26            |                                            |                      |                      |
| A2    | pz1, pz1_ger2  | W0583/W0632 wait on W0585 (thin Flak mount | owner                | -                    |
|       |                | box)                                       |                      |                      |
| A2    | t60            | W0606: no gap measured                     | -                    | -                    |
| A4    | -              | no car units in batch 12                   | -                    | -                    |
| A6    | P40, pz2l      | coax MG: no visible barrel in the mesh     | owner                | -                    |
| A6    | pzkpfw38t_aufk, | aufk mgun, marder mgun2, chi-ha            | -                    | -                    |
|       | marder_3m,     | turret_mgun/mgun03: no mesh to measure     |                      |                      |
|       | chi-ha         |                                            |                      |                      |
| A6    | ss-d flamers,  | flamer and smoke discharger barrels not MG | owner                | -                    |
|       | smoke          | or cannon                                  |                      |                      |
| A8    | marder x2,     | engine not interior (seen from outside):   | -                    | -                    |
|       | matilda,       | kept                                       |                      |                      |
|       | nimrod, P40,   |                                            |                      |                      |
|       | 38t x2, t26,   |                                            |                      |                      |
|       | tacam x2,      |                                            |                      |                      |
|       | zsu37          |                                            |                      |                      |

## 3. Owner questions

- Breech box shows on open-top units (marder x2, aufk, tacam_t60, pz1, su76, nimrod, zsu37): accept as seen?
- Matilda I barrel 10 [I] and gun_breech kept at 25: approve?
- pz1b engine front 5 and rear 6 rose to 10 by the A8 rule: approve?
- sdkfz303 0.5 m cubes are taller than the 0.43 m hull: allow a smaller shape?
- zsu37 "fuel" def block has no model volume: add a fuel volume or drop the block?
- P40 and pz2l coax MG have no visible barrel: leave without a volume?
- ss-d flamer and smoke barrels: give them barrel volumes, and at what figure?
- pz1 W0585 (thin Flak mount box) still open; ring rows W0583/W0632 wait on it.
- Other defs outside batch 12 that use the edited mdls (mk7, t70, pz2f, pz1b, pz38t, chi-ha, t-26_1939,
  tacam_r2, ss-d, matildamk1, p40) were not checked: the new volumes need def lines there too.

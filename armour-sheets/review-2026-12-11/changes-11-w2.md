# Batch 11 model fixes, second wave - RobZ Realism 1.31.0, tank_light (2026-12-11)

Owner answers of 2026-12-11 (ANSWERS.md A1..A11). Worker 11, wave 2. 19 defs. Nothing was run in game. Nothing
committed. x files not changed (follow-ups in section 3). Shared files not touched.
Backups: E:\RobZ Realism\backups\modelfix\11-w2\ (one copy per file before its first wave 2 change).
Before json (state after wave 1): E:\arsenal-tmp\wave28\FIX\11-w2\before\. After sheets:
armour-sheets\review-2026-12-11\after\tank_light\<name>.png (overwrite the wave 1 sheets), json in
E:\arsenal-tmp\wave28\FIX\11-w2\after\. Tags: [M] measured from mesh, [R] rule, [I] my pick.

## 1. A1 gun_breech moved to the breech (all 19 defs) and A3

Form per BREECH.md: `(define "robz_breech_box" {Box ..})` before the class macro, then
`{volume "gun_breech" {Bone "gun_rot"} {Position ..}}` after it (m3stuart: in m3stuart_e_body.inc, which both
m3stuart defs include). Measured with FIX\coord\breech.js. Was: 0.5 m cube on additional_components/gun_breech at
the model origin. Values unchanged (each def keeps what it read: own line or area gun).

| Unit           | Cal    | Box (units) | Position (gun_rot) | After sheet        | Note                           |
|----------------|--------|-------------|--------------------|--------------------|--------------------------------|
| bt7a           | 76.2   | 10 7 7      | -9 -1.93 -0.05     | interior           | 0.2 m back from the rule [I]   |
| chi-ha57       | 57     | 6 5 5       | -7 0.61 0.95       | interior           | smaller size, 0.15 m back [I]  |
| grille         | 150    | 14 10 10    | -7 0.91 0.09       | seen top/rear/edge | next smaller size [I]          |
| ha-go          | 37     | 6 5 5       | -6 -0.73 0.1       | interior           |                                |
| ho-ni1         | 75     | 10 7 7      | -6.53 0.09 0.21    | interior           |                                |
| ho-ni2         | 105    | 14 10 10    | -12.64 0.1 0.19    | seen top/rear/side | open casemate [I]              |
| ho-ni_3        | 75     | 10 7 7      | -13.15 3.21 0      | interior           |                                |
| ho-ro          | 150    | 18 12 12    | -9 -0.6 4.15       | interior           |                                |
| ke-nu          | 57     | 5 6 5       | 0.92 -7 0.23       | interior           | bore on bone y; smaller [I]    |
| lvt4           | 75     | 10 7 7      | -5 0.28 0.01       | interior           | see note a                     |
| m15_contraereo | 20 x4  | 6 5 5       | -15 -0.155 0.13    | interior           | centred between 4 guns [I]     |
| m18            | 76     | 7 10 7      | 0.26 -15.85 1.83   | interior           | bore on bone y                 |
| m24            | 75     | 10 7 7      | -5 -0.42 -0.05     | interior           |                                |
| m3stuart e+eng | 37     | 6 5 5       | 3 -0.07 0.01       | interior           | lines in m3stuart_e_body.inc   |
| m5a1, m5a1_eng | 37     | 6 5 5       | -6 0.49 -0.45      | interior           |                                |
| m8             | 75     | 10 7 7      | -5 0.28 0.01       | interior           |                                |
| marder_3h      | 75     | 10 7 7      | -19.38 0.14 0.21   | seen top/rear/side | open casemate [I]              |

a. lvt4: breech.js printed +5 (its barrel axis sign came out reversed on this gun_rot); +5 put the box ahead of the
   turret front on the first trial. -5 puts it behind the trunnion, the same spot as on m8 (same turret). Worth a look
   in breech.js for other defs whose barrel reads axisLocal -1.
- Open tops (grille, ho-ni2, marder_3h): the breech sits in the open fighting compartment, so it is seen from the top
  and the open rear (and above the low side walls). Grille: a 1 cm strip above the front wall even at the smaller box.
- Every gun_breech id is now <elev bone>/gun_breech (bone found). A3: no def of this batch reads gun_breech 0 (before
  json: 15 / 20 / 25 own or area gun 26-48). Nothing to do.

## 2. A2, A6, A8, A9 (and A4, A11)

| Unit           | Ans | Done (old -> new)                                                      | Source / check       |
|----------------|-----|------------------------------------------------------------------------|----------------------|
| lvt4           | A2  | no band: after wave 1 the gap is closed (body1 top z 2.24 m = turret   | [M] json bbox        |
|                |     | bottom z 2.24 m; inturret interior)                                    |                      |
| bt7a           | A6  | new mgun cylinder r0.6 l7.4 on bone mgun (turret DT), def 6            | [M] mesh fit [I]     |
| chi-ha57       | A6  | new mgun r0.7 l9.8 on bone mgun (hull Type 97), def 6                  | [M] [I]              |
| ha-go          | A6  | new mgun1 r0.8 l8.4 (hull), mgun2 r0.8 l8.4 (turret), def 6 each       | [M] [I]              |
| ke-nu          | A6  | new mgun1, mgun2 as ha-go (same hull / MG meshes), def 6 each          | [M] [I]              |
| m24            | A6  | new mgun_coaxial r0.4 l5.4 on bone mgun_coaxial, def 6                 | [M] [I]              |
| m5a1, m5a1_eng | A6  | new mgun_coaxial r0.5 l6.2 (Matrix34, bore on bone x) in m5a1.mdl;     | [M] [I]              |
|                |     | def 6 in both defs                                                     |                      |
| marder_3h      | A6  | new mgun r1.2 l14 (Matrix34) on bone mgun (ZB 53), def 6               | [M] [I]              |
| bt7a ha-go     | A8  | interior engine box: ("armor_engine" t(13)) -> t(10)                   | interior (sheet)     |
| ke-nu          |     |                                                                        |                      |
| ho-ni1 ho-ni2  | A8  | t(25 25 17 18) -> t(10)                                                | interior             |
| m5a1 m5a1_eng  | A8  | t(25) -> t(10)                                                         | interior             |
| marder_3h      | A8  | t(15 15 15 15) -> t(10)                                                | interior             |
| lvt4           | A8  | new ("armor_engine" t(10)) after the class macro; was 25 (macro)       | interior             |
| m18            | A8  | new ("armor_engine" t(10)); was 12 (macro)                             | interior             |
| m8             | A8  | keeps 10 (already realistic). W0568 (m8 10 vs m5a1 25) closed: both 10 | -                    |
| m15, chi-ha57, | A8  | keep: engine box faces are outer plates (seen on the sheet)            | -                    |
| grille, ho-ni_3|     |                                                                        |                      |
| ho-ro, m24,    |     |                                                                        |                      |
| m3stuart       |     |                                                                        |                      |
| m15_contraereo | A9  | mdl Engine, Inventory, Crew -> engine, inventory, crew; def op_in      | values unchanged     |
|                |     | lines renamed too (W0557 part)                                         |                      |
| m3stuart e+eng | A9  | mdl volume Turret -> turret; inc block renamed (bone Turret kept)      | values unchanged     |
| -              | A4  | no car values in this batch                                            | CARVALUES.md         |
| -              | A11 | no Matilda in this batch                                               | -                    |

A6 notes: MG figure 6 mm (ANSWERS A6, same as the wave 1 ba11 mgun1 precedent). Volume name = the MG bone name.
No MG component exists in these defs (components_tank has none), so the barrels are plate only, no part [I].
Not added: lvt4 and m3stuart hull MGs (barrel held inside the body volume); m18 .50 and the m24 / m5a1 mgun3
pintle (no barrel mesh found); ho-ni1/2/3, ho-ro, grille, m8, m15 (no MG mesh).

## 3. x file follow-ups (not done)

| Unit           | x files                    | What they will need                                            |
|----------------|----------------------------|----------------------------------------------------------------|
| all 19         | _xx defs                   | none for gun_breech (no wreck def names it; grep)              |
| m15_contraereo | m15_contraereo_xx .mdl/.def| rename Engine (mdl:417) and Crew (def:41) to lower case        |
| ha-go ke-nu    | ha-go_xx, ke-nu_xx,        | engine block re-value to 10, as the living def                 |
| m5a1 marder_3h | m5a1_xx, m5a1_eng_xx,      |                                                                |
|                | marder_3h_xx               |                                                                |
| bt7a m18 lvt4  | bt7a_xx, m18_xx, lvt4_xx   | no engine block: check whether they read the living value      |
| MG barrels     | ha-go_xx ke-nu_xx m24_xx   | add the mgun* cylinder + def 6 if the wreck keeps the MG bone  |
|                | m5a1_xx marder_3h_xx       | (bt7a_xx, chi-ha57_x/_xx alike)                                |

## 4. Rows not done and why

- Mantlet rows of changes-11: mantlet job, off limits.
- Rows changes-11 left as owner questions outside A1-A11 (e.g. W0528 grille open rear) stay open.
- Grille, ho-ni2, marder_3h breech boxes not interior: open fighting compartments [I].
- A3, A4, A11: nothing in this batch. A5, A7, A10: nothing to do per WAVE2.

## 5. Checks

- avdiff before -> after (all 19): only gun_breech (GONE additional_components, NEW gun_rot), new mgun* rows at 6,
  engine 25/18/17/15/13/12 -> 10 on the 10 enclosed boxes, rename rows (same values), tank_unarmed line shifts.
  No PROBLEMS. E:\arsenal-tmp\wave28\FIX\11-w2\avdiff.txt.
- defcheck --exe as64: 2 findings, both flashlight.def (not this batch).
- armorview: 2 trial runs in scratch (trial, trial2), then the final run of all 19 into after\. Sheets looked at:
  ha-go, grille, marder_3h by eye; all 19 checked through the json (breech interior, views, values).
- Nothing run in game.

## 6. Questions for the owner

- Open-top breech boxes (grille, ho-ni2, marder_3h) are hittable from above and the open rear: keep (real) or skip?
- MG barrels have no part to damage: add an MG part (shared components_tank) or keep plate only?
- breech.js sign slip on lvt4: check other defs whose gun bone runs backwards (coordinator).

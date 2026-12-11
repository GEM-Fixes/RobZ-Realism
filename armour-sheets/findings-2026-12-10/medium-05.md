# Armour sheet findings: medium-05

List: E:\arsenal-tmp\wave27\R\lists\medium-05.txt (all under current/tank_medium/)
Sheets looked at: 34 of 34 (none could not be opened)
Date: 2026-12-10
Reviewer: wave27 reviewer medium-05 (read-only review, nothing changed)

Rules kept: no thickness was looked up anywhere. "Expected" says only what the sheet or a sister sheet suggests.
Sure = sure / likely / unsure. Severity = big / small / question (as in the guide).
Known not-faults not repeated below: plate_mantlet 0.1, inbody/inturret 2 and crew 1 and inventory 0.1 as
interior parts, 94.7 cast nose beam (su122, t34_0, t34_1, t34_2 family), 12.2 L-11 mantlet (t34_0), 68 driver
hatch / MG ball (t34_2, t34_3), 46.2 cast turret (t34_42), layered bolt-on back faces where they stay hidden.
First-finds "t34_0 stray 94.7 on small body1 faces": cleared, it is the deliberate cast nose beam.

## Summary

| Unit           | Turret gap                    | Findings | Worst finding                                          |
|----------------|-------------------------------|----------|--------------------------------------------------------|
| stug4g_vet     | no turret                     | 4        | body2 0.1 faces seen from top and below                |
| stuh42         | no turret                     | 2        | no skirt volumes (stug4g has them)                     |
| stuh42_vet     | no turret                     | 2        | no skirt volumes (stug4g has them)                     |
| su100          | no turret                     | 2        | incasemate 2 mm seen from outside                      |
| su100_guard    | no turret                     | 2        | incasemate 2 mm seen from outside                      |
| su122          | no turret                     | 2        | incasemate 2 mm seen from outside                      |
| su85           | no turret                     | 3        | incasemate 2 mm seen from outside                      |
| su85_guard     | no turret                     | 3        | incasemate 2 mm seen from outside                      |
| t34_0          | no gap                        | 0        | -                                                      |
| t34_1          | no gap                        | 1        | stowage box zipl1 on the left only                     |
| t34_2          | no gap (see finding)          | 1        | inturret 2 mm labelled from outside at turret base     |
| t34_2_ger      | no gap (see finding)          | 1        | inturret 2 mm labelled from outside at turret base     |
| t34_2_guard    | no gap (see finding)          | 1        | inturret 2 mm labelled from outside at turret base     |
| t34_3          | no gap                        | 1        | inventory reads 5 mm, not 0.1                          |
| t34_3_43       | ring volume (turret1 band)    | 1        | no mantlet volume                                      |
| t34_3_elite    | ring volume (turret1 band)    | 3        | no mantlet; engine sides 60 over 45 hull sides         |
| t34_3_fin      | ring volume (turret1 band)    | 2        | no mantlet; engine sides 60 over 45 hull sides         |
| t34_3_fin_vet  | ring volume (turret1 band)    | 2        | no mantlet; engine sides 60 over 45 hull sides         |
| t34_3_ger2     | no gap                        | 1        | no zipl1 although t34_3 has one                        |
| t34_3_guard    | no gap                        | 1        | inventory reads 5 mm, not 0.1                          |
| t34_41         | no gap                        | 1        | no mantlet volume (def sets armor_mantlet)             |
| t34_42         | no gap                        | 1        | no mantlet volume                                      |
| t34_42m        | no gap                        | 2        | engine area rear 45 over a 40 hull rear                |
| t34m           | no turret                     | 2        | mine roller one solid drum across the full width       |
| t34m_single    | no turret                     | 2        | mine roller one solid drum across the full width       |
| turan1         | no gap                        | 1        | body1 underside 0.1 seen from below and front          |
| turan1_44      | no gap                        | 2        | skirt names: 6 left, 7 right, shieldr7 on the left     |
| turan2         | no gap                        | 3        | engine box is the rear plate at 20 (turan1: 25)        |
| turan2_vet     | no gap                        | 3        | engine box is the rear plate at 20 (turan1: 25)        |
| turan3         | no gap                        | 3        | body2 0.1 band across the nose in FRONT and TOP        |
| turan3_vet     | no gap                        | 3        | body2 0.1 band across the nose in FRONT and TOP        |
| welberwind     | no gap                        | 3        | hull underside 0.1 strips; def names "gun" not in model|
| zrinyi1      | no turret                     | 2        | no mantlet or gun mount volume around the gun          |
| zrinyi2      | no turret                     | 2        | no mantlet or gun mount volume around the gun          |

Turret gap counts: ring volume 4 / uncovered gap 0 / raised, no ring 0 / no gap 18 / no turret 12.
No turreted vehicle in this list shows a visible gap between turret and hull roof. The t34_2 family is the one
doubt (finding T2-1).

## Per unit

### stug4g_vet (casemate, no turret)

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| TOP, strip casemate-engine deck| body2      | 0.1    | roof value        | likely | big      | def: "not exposed"   |
| BOTTOM, under the casemate     | body2      | 0.1    | floor value       | likely | big      | def: "not exposed"   |
| REAR, above the casemate rear  | body7      | 0.1    | hidden            | likely | small    | bolt-on back face    |
| TOP, casemate roof             | body2 top  | 30     | thinner than side?| unsure | question | def: no figure found |
| all, gun_breech                | gun_breech | 0      | gun figure        | sure   | known    | already first-finds  |

1. body2 top and bottom are set to 0.1 as inner faces, but the sheet shows them from outside: a strip between
   casemate and engine deck in TOP and the floor in BOTTOM. A shot from above or a mine/belly hit could meet
   0.1 first. Check in game: drop artillery or fire from a height at the strip; look for full penetration with
   no armour reduction.
2. body7 (bolt-on plate) sticks above the casemate roof at the rear, so its 0.1 back face is seen from behind.
   Check: shoot the rear upper edge from behind with a small gun.
3. A 30 mm roof, the same as the sides, feels thick for a casemate roof. Value question only.

### stuh42, stuh42_vet (casemate, no turret; the two sheets are identical)

| View, where                    | Volume        | Seen | Expected          | Sure   | Severity | Note                 |
|--------------------------------|---------------|------|-------------------|--------|----------|----------------------|
| LEFT, RIGHT, hull sides        | (none)        | -    | skirt plates      | unsure | question | stug4g has skirt 5+5 |
| BOTTOM, bolt-on plates         | body7, body8  | 19   | 0.1 or floor      | unsure | small    | odd value underneath |

1. The sister stug4g carries side skirts (5 left, 5 right); stuh42 has none. May be right for the model used.
   Check in game: is a skirt mesh shown on the model? If yes, it has no volume.
2. The bottom faces of the bolt-on plates read 19 mm, a value seen nowhere else on the sheet; looks like a
   leftover. Low effect.

### su100, su100_guard (casemate, no turret; identical)

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| RIGHT base; LEFT strip         | incasemate | 2      | hidden (dashed)   | likely | big      | S10, interior seen   |
| TOP, spare track on the nose   | detail1    | 0.1    | hidden            | likely | small    | tilted back face     |

1. incasemate (2 mm, interior) is drawn solid and labelled from outside in RIGHT SIDE, and a light blue strip of
   it shows at the casemate base in LEFT SIDE. It pokes out through the casemate side plates. The model box is
   {Box 26.0 36.0 15.0} at 11.0 -0.2 10.0. Check: side shot at the casemate base; a 2 mm hit would show as a
   penetration with no armour loss.
2. detail1 (spare track, tilted about 50 degrees) shows its 0.1 rear face from above. Small target.

### su122 (casemate, no turret)

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| RIGHT, casemate base           | incasemate | 2      | hidden (dashed)   | likely | big      | same as su100/su85   |
| all, stowage box               | zipl1      | 0      | 6 as on su85/100  | likely | small    | 0 on every face      |

1. Same incasemate fault as su100. Check as above.
2. zipl1 reads 0 on all faces while the same box on su85 and su100 reads 6. A slip or a deliberate soft box.

### su85, su85_guard (casemate, no turret; identical)

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| RIGHT, LEFT, casemate base     | incasemate | 2      | hidden (dashed)   | likely | big      | same as su100        |
| TOP, spare track               | detail5    | 0.1    | hidden            | likely | small    | tilted back face     |
| FRONT, nose                    | (none)     | -      | 94.7 nose beam?   | unsure | question | su122 has one        |

1. Same incasemate fault as su100.
2. detail5 0.1 back face seen from above, as detail1 on su100.
3. su122 and the T-34/76 sheets carry the 94.7 cast nose beam; su85 and su100 (same hull) do not. One of the two
   groups is inconsistent.

### t34_0

no findings (turret flush on the hull; 12.2 mantlet and 94.7 nose beam are deliberate)

### t34_1

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| LEFT, track guard stowage      | zipl1      | -      | box on both sides?| unsure | question | one side only        |

1. Only one stowage box (left). May match the model. Check the mesh in game.

### t34_2, t34_2_ger, t34_2_guard (identical)

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| LEFT, RIGHT, REAR, turret base | inturret   | 2      | hidden (dashed)   | unsure | small    | T2-1, gap doubt      |

1. T2-1: inturret (2 mm interior cylinder) is labelled from outside at the turret base in three views. A pixel
   crop shows only the outline line between turret and hull, no white gap. So either a gap under one pixel wide
   or the cylinder pokes out below the turret. Either way a low side shot at the turret ring may meet 2 mm.
   Check in game: side shots at the turret ring line; compare with t34_3, which does not show this.

### t34_3, t34_3_guard

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| interior                       | inventory  | 5      | 0.1 as elsewhere  | unsure | question | own value, def:104   |

1. inventory reads 5 mm (own value) while every other sheet in the list reads 0.1. Possibly deliberate.

### t34_3_ger2

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| side stowage                   | zipl1      | absent | as t34_3          | unsure | question | 25 vs 26 volumes     |

1. Same as t34_3 but without zipl1. Variant difference, check the mesh.

### t34_3_43

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| FRONT, turret face             | (mantlet)  | absent | mantlet volume    | likely | small    | turret2 83.8 instead |

1. No mantlet volume; the turret front (turret2 83.8) takes the hit. Simple model (no driver hatch, no nose
   beam). Turret band turret1 reaches the hull: no gap. Check: does a mantlet hit damage the gun as on t34_3?

### t34_3_fin, t34_3_fin_vet (identical, t34-85_fin.mdl)

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| FRONT, turret face             | (mantlet)  | absent | mantlet volume    | likely | small    | as t34_3_43          |
| interior, engine sides         | engine     | 60     | 45 as t34_3       | likely | small    | thicker than hull    |

1. No mantlet volume, as t34_3_43.
2. armor_engine t(30 60 45 22): engine sides 60, while the hull side in front of it is 45 and t34_3 / t34_3_43
   use 45. No comment in the def. Looks like a leftover; it adds a 60 mm layer behind the side plate.

### t34_3_elite (t34-85c.mdl)

| View, where                    | Volume       | Seen   | Expected        | Sure   | Severity | Note                 |
|--------------------------------|--------------|--------|-----------------|--------|----------|----------------------|
| FRONT, turret face             | (mantlet)    | absent | mantlet volume  | likely | small    | as t34_3_43          |
| interior, engine sides         | engine       | 60     | 45 as t34_3     | likely | small    | as t34_3_fin         |
| RIGHT, screen plates           | shieldl1-6   | 10     | shieldr names   | likely | question | S11 naming           |

1. No mantlet volume.
2. Engine sides 60, as on fin.
3. The side screens on both sides are named shieldl1-6; the right side shows "shieldl" names. Name only, unless
   some script picks screens by side.

### t34_41

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| FRONT, turret face             | (mantlet)  | absent | mantlet volume    | likely | small    | def has armor_mantlet|

1. The def sets armor_mantlet t(45) but the model has no mantlet volume; turret1-5 (45, roof 15) cover the
   front. The setting does nothing. Turret sits on the hull roof, no gap.

### t34_42

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| FRONT, turret face             | (mantlet)  | absent | mantlet volume    | likely | small    | as t34_41            |

1. No mantlet volume; turret 46.2 cast, roof 12.2. Otherwise matches t34_41.

### t34_42m (t34_42stz.mdl)

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| FRONT, turret face             | (mantlet)  | absent | mantlet volume    | likely | small    | as t34_41            |
| interior, engine area          | engine     | r45 f30| t34_42: 40, 45    | unsure | small    | rear 45 > hull 40    |

1. No mantlet volume.
2. The engine area reads front 30, top 20, sides 40, rear 45, bottom 20; on t34_41 and t34_42 it is 45/16/40/40/16.
   An engine rear of 45 behind a 40 mm hull rear, and a front of 30, feel like a different set pasted in.

### t34m, t34m_single (turretless tractor with PT-3 roller; identical)

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| FRONT, TOP, ahead of the hull  | roller     | 30     | two disc groups?  | unsure | question | one full-width drum  |
| BOTTOM, floor                  | body1-3    | 20/16/13 | one floor value? | unsure | question | three floor values  |

1. The roller is one solid cylinder across the whole front, covering the full lower hull in FRONT. The def says
   the PT-3 has two groups of discs; a shot between the groups would meet the hull, not 30 mm of roller.
   Check: frontal shot at the hull centre low, does it stop on the roller?
2. Floor reads 20, 16 and 13 on three parts; the legend also lists a 10 mm body face that no view shows.

### turan1

| View, where                    | Volume     | Seen   | Expected          | Sure   | Severity | Note                 |
|--------------------------------|------------|--------|-------------------|--------|----------|----------------------|
| BOTTOM, FRONT, sponson bottom  | body1      | 0.1    | floor value       | likely | small    | strip over the tracks|

1. body1 bottom 0.1 shows from below and as thin blue strips in FRONT under the sponsons. A low front shot or
   a mine under the track line may meet 0.1. Check: mine under the track.

### turan1_44

| View, where                    | Volume       | Seen   | Expected        | Sure   | Severity | Note                 |
|--------------------------------|--------------|--------|-----------------|--------|----------|----------------------|
| BOTTOM, FRONT, sponson bottom  | body1        | 0.1    | floor value     | likely | small    | as turan1            |
| LEFT, REAR, turret screens     | shieldl/r    | 10     | mirror names    | unsure | question | 6 left, 7 right      |

1. As turan1.
2. Screens: hull shieldl1-4 / shieldr1-4 match, but turret screens are shieldl5-6 (2) and shieldr5-7 (3), and
   shieldr7 is labelled in the LEFT SIDE view (wraps round the turret rear to the left). Name and count only;
   check that each turret side has a screen in game.

### turan2, turan2_vet (identical)

| View, where                    | Volume       | Seen   | Expected        | Sure   | Severity | Note                 |
|--------------------------------|--------------|--------|-----------------|--------|----------|----------------------|
| BOTTOM, FRONT, sponson bottom  | body1        | 0.1    | floor value     | likely | small    | as turan1            |
| REAR, centre of the rear       | engine       | 20     | 25 as turan1    | unsure | small    | engine box is rear   |
| LEFT, REAR, turret screens     | shieldl/r    | 10     | mirror names    | unsure | question | as turan1_44         |

1. As turan1.
2. On turan1 a body2 plate (25) covers the rear; on turan2 the large centre of the rear is the engine box face at
   20 mm. Hull rear and engine rear disagree within the same hull family.
3. Screen names as turan1_44.

### turan3, turan3_vet (identical)

| View, where                    | Volume       | Seen   | Expected        | Sure   | Severity | Note                 |
|--------------------------------|--------------|--------|-----------------|--------|----------|----------------------|
| FRONT band, TOP block on nose  | body2 top    | 0.1    | hidden or roof  | likely | big      | def: "inner face"    |
| BOTTOM, FRONT, undersides      | body1, body3 | 0.1    | floor value     | likely | small    | as turan1            |
| TOP, cupola roof               | kupola       | 60     | roof value      | likely | small    | one value all faces  |

1. body2 top is 0.1 "inner face (joint inside the hull)" in the def, but the sheet shows it from outside: a wide
   blue band across the full front between body1 75 and body2 75 in FRONT, and a large blue block on the nose in
   TOP. A frontal shot at that band, or any shot from above on the nose, meets 0.1 instead of 75. Worst finding
   of the list. Check in game: frontal shot at the joint between upper and lower front plates.
2. body1 and body3 bottoms 0.1 seen from below and in FRONT, as turan1.
3. kupola has {thickness 60} for every face, so its roof reads 60 from above while the turret roof is 10.

### welberwind (Wirbelwind, open flak turret on a Pz IV hull)

| View, where                    | Volume        | Seen   | Expected       | Sure   | Severity | Note                 |
|--------------------------------|---------------|--------|----------------|--------|----------|----------------------|
| BOTTOM, hull underside edges   | body2, body3  | 0.1    | floor value    | likely | small    | strips along edges   |
| legend, def                    | gun           | -      | in model       | sure   | small    | gun1-4 in the model  |
| TOP, open turret               | turret top    | 0.1    | open top       | unsure | question | likely wanted        |

1. Blue 0.1 strips along both hull bottom edges (body2, body3 bottoms) seen from below.
2. "named in this def, not in the model: gun": the model has gun1 to gun4, so a "gun" setting does nothing.
3. The open turret top reads 0.1 from above. Right for an open-topped turret; listed so the owner can confirm.
   Turret sits flush on the hull (crop checked), no gap. The mantlet (7 mm) is inside the turret as an interior
   part. Unit and folder are spelled "welberwind", model "wirbelwind" (name only).

### zrinyi1, zrinyi2 (casemate, no turret; same hull)

| View, where                    | Volume        | Seen   | Expected       | Sure   | Severity | Note                 |
|--------------------------------|---------------|--------|----------------|--------|----------|----------------------|
| FRONT, gun port                | (mantlet)     | absent | gun mount      | unsure | question | gun through 75 plate |
| FRONT, BOTTOM, casemate edges  | body2, body3  | 0.1    | hidden         | likely | small    | small slivers        |

1. No mantlet or gun mount volume around the gun; the gun box comes straight out of body2 75. A hit on the gun
   mount meets the plate or the gun barrel only.
2. Small body2 / body3 0.1 slivers at the casemate lower edge in FRONT and along the underside in BOTTOM.
   Skirts 4 left and 4 right match.

## Patterns across units

- Inner faces set to 0.1 that are in fact on the outside: stug4g_vet (body2, body7), turan1/1_44/2/2_vet/3/3_vet
  (body1 undersides, and the turan3 nose band), welberwind and zrinyi (underside strips). The def comment "inner
  face, not exposed" was written per volume without a check against the sheet. A sweep: every face set to 0.1
  as "inner" should be checked for an exposed area in the six views.
- SU-85, SU-100, SU-122 (5 sheets): incasemate 2 mm pokes through the casemate sides at the base (S10).
- Spare track boxes tilted on the hull (su100 detail1, su85 detail5) show their 0.1 back face from above.
- Simplified T-34 models have no mantlet volume: t34_3_43, t34_3_fin, t34_3_fin_vet, t34_3_elite, t34_41,
  t34_42, t34_42m (7 sheets). t34_0..t34_3 have one.
- Engine area values drift inside families: T-34-85 fin/elite sides 60 (others 45); t34_42m set differs from
  t34_41/42; turan2 engine rear forms the rear plate at 20.
- Cast nose beam 94.7 on su122 and T-34/76 1940-42, but not on su85/su100: same hull, two answers.
- Stowage and screens differ by variant (zipl1 on t34_1 left only, none on t34_3_ger2, 0 mm on su122; turan
  screen names 6/7; t34_3_elite all shieldl).

## Not covered by the guide

- Cylinder volumes take one value for all faces (kupola 60 roof). The guide does not say whether a cylinder
  cupola roof reading the side value is expected.
- Open-topped turrets (welberwind): no guidance on whether 0.1 on the open top is the wanted way to model it.
- Mine roller (t34m): no guidance on how a roller should be shaped or valued.
- A def armour setting for a volume the model lacks (t34_41 armor_mantlet, welberwind gun) is silent on the sheet
  except in the "named, not in model" line; worth a scan across all sheets.

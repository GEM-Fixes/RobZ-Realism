# Armour sheet findings: light-02

List: E:\arsenal-tmp\wave27\R\lists\light-02.txt (folder current/tank_light, marder_3m_ss to zsu37)
Sheets looked at: 32 of 32 (all opened)
Date: 2026-12-10
Reviewer: wave27 reviewer light-02 (read-only, judged from the sheets only, no thickness lookups)

Sure = sure / likely / unsure. Severity = big / small / question.
Expected = what the sheet itself suggests (neighbour faces, sister vehicles in this list), not a book value.
Source = sheet: the picture only. Each block ends with what to check in the game.

## Summary

| Unit           | Turret gap      | Findings | Worst finding                                                |
|----------------|-----------------|----------|--------------------------------------------------------------|
| marder_3m_ss   | no turret       | 3        | inventory 0.1 box drawn solid outside, right side 0.1 patch  |
| matildamk1     | no gap          | 1        | no gun volume, only gun_breech (question)                    |
| mk7            | no gap          | 2        | inturret 2 mm box seen from outside                          |
| mk7_43         | no gap          | 2        | same as mk7 (same model)                                     |
| nimrod         | no gap          | 2        | turret 28 mm on every face, twice the hull front             |
| pz1            | raised, no ring | 3        | turret raised, gap filled by inturret 6 mm seen from outside |
| pz1_ger2       | raised, no ring | 3        | same as pz1 (same model)                                     |
| pz1b           | no gap          | 1        | no gun or mantlet volume (question)                          |
| pz1b_ger2      | no gap          | 1        | same as pz1b                                                 |
| pz2f           | no gap          | 1        | zip1 6 mm box on the turret left (question)                  |
| pz2l           | no gap          | 3        | front hull roof 20 mm from above                             |
| pzkpfw38t_aufk | no gap          | 2        | turret 8 mm, plate_mantlet 0.1 seen from outside             |
| pzkpfw38t_b    | uncovered gap   | 3        | turret floats over the hull, crew box seen through the gap   |
| sdkfz303       | no turret       | 2        | interior boxes float above the body, outside it              |
| ss-d           | no turret       | 1        | fork and fork1 read 800 mm                                   |
| ss-ki          | no turret       | 1        | same as ss-d                                                 |
| ss-ki_single   | no turret       | 1        | same as ss-d                                                 |
| su76           | no turret       | 3        | engine box sticks out past the right hull side               |
| su76_guard     | no turret       | 3        | same as su76 (same model)                                    |
| t26            | uncovered gap   | 2        | turret floats about 5 cm above the hull, nothing in the gap  |
| t60            | raised, no ring | 4        | turret raised, hole_tur seen under it; gun_breech outside    |
| t70            | no gap          | 1        | hull front deck 35 mm from above (question)                  |
| t70_guard      | no gap          | 1        | same as t70                                                  |
| tacam_r2       | no turret       | 3        | 0.1 mm strip on the rear hull                                |
| tacam_t60      | no turret       | 4        | open slot between the gun shields at the front               |
| toldi1         | no gap          | 2        | body1 reads 0.1 at the turret front edge and lower edges     |
| toldi1_rocket  | no gap          | 3        | same as toldi1, plus no gun volume                           |
| toldi2         | no gap          | 3        | body1 0.1 at the front edge, mantlet 33 against turret 13    |
| wespe          | no turret       | 3        | detail13 7.5 mm patch in the middle of the 30 mm nose        |
| wespe_ger2     | no turret       | 3        | same as wespe (same model)                                   |
| zis_30         | no gap          | 3        | engine reads 15 mm, twice the 7 mm hull around it            |
| zsu37          | no gap          | 3        | hull front 35 mm against 15 mm sides and 8 to 15 mm turret   |

Turret gap counts: ring volume 0, uncovered gap 2 (pzkpfw38t_b, t26), raised no ring 3 (pz1, pz1_ger2, t60),
no gap 16, no turret 11.

## marder_3m_ss

| Sheet        | Volume          | Face              | Seen      | Expected | Source | Sure   | Severity | Note       |
|--------------|-----------------|-------------------|-----------|----------|--------|--------|----------|------------|
| marder_3m_ss | inventory       | FRONT, RIGHT      | 0.1 solid | inside   | sheet  | likely | big      | S10        |
| marder_3m_ss | body1_vol01     | RIGHT, compart.   | 0.1 patch | as LEFT  | sheet  | likely | big      | L/R differ |
| marder_3m_ss | body2-6,9,body1 | REAR,FRONT,BOTTOM | 0.1       | plate    | sheet  | unsure | question | open top?  |

1. The inventory box (0.1 mm) is drawn solid in FRONT and RIGHT and is not in the INTERIOR PARTS table, so a shot can
   meet it from outside. Check: fire at the front and right of the fighting compartment and see what the hit reads.
2. body1_vol01 shows a large 0.1 mm area on the right side of the fighting compartment; on the left only a thin
   top strip reads 0.1. Left and right should match. Check: side shots on both sides at the same height.
3. More 0.1 faces: body4 (REAR, RIGHT), body2, body5, body6 (REAR upper), body9 and body3 (FRONT), body1 (BOTTOM
   front-left). Some may be the open top of the compartment, the rest look like faces at 0.1 on real plate.
   Check: rear and lower front shots.

## matildamk1

| Sheet      | Volume     | Face | Seen | Expected    | Source | Sure   | Severity | Note    |
|------------|------------|------|------|-------------|--------|--------|----------|---------|
| matildamk1 | gun (none) | all  | none | gun volume? | sheet  | unsure | question | MG tank |

1. No gun volume at all, only gun_breech 25 mm inside. Maybe right for a machine-gun tank, but every other tank in the
   list has one. Check: whether the gun can be knocked out by a hit on the barrel.

## mk7, mk7_43 (same model, same findings)

| Sheet       | Volume   | Face             | Seen       | Expected       | Source | Sure   | Severity | Note       |
|-------------|----------|------------------|------------|----------------|--------|--------|----------|------------|
| mk7, mk7_43 | inturret | LEFT, RIGHT, TOP | 2 mm faces | dashed, inside | sheet  | likely | small    | S10        |
| mk7, mk7_43 | body3,   | FRONT            | 14 next to | one figure     | sheet  | unsure | question | side faces |
|             | turret   |                  | 16         |                |        |        |          | side-on?   |

1. inturret (2 mm) is named on LEFT, RIGHT and TOP ("not labelled: inturret") and is not in the INTERIOR PARTS table,
   so it has faces seen from outside. Check: top and side shots on the turret.
2. FRONT shows body3 14 beside 16 and turret 14 beside 16. Could be side faces seen at an angle. Check the .json.

## nimrod

| Sheet  | Volume | Face      | Seen  | Expected            | Source | Sure   | Severity | Note           |
|--------|--------|-----------|-------|---------------------|--------|--------|----------|----------------|
| nimrod | turret | all sides | 28 mm | below hull front 13 | sheet  | likely | big      | open AA turret |
| nimrod | gun    | all       | 21 mm | -                   | sheet  | unsure | question | -              |

1. The open-top turret reads 28 mm on front, sides and rear alike, about twice the hull front (13). An open ring
   turret thicker than the hull front feels off. Check: a light gun against the turret side and the hull front.
2. gun 21 mm is a thick barrel figure next to a 13 mm hull. Small; compare with other 40 mm guns.

## pz1, pz1_ger2 (same model, same findings)

| Sheet    | Volume     | Face         | Seen        | Expected       | Source | Sure   | Severity | Note       |
|----------|------------|--------------|-------------|----------------|--------|--------|----------|------------|
| pz1 pair | inturret   | turret base  | 6 mm solid  | ring/hull roof | sheet  | likely | big      | S10, gap   |
| pz1 pair | gun_breech | TOP,L,R,REAR | 15 mm solid | dashed, inside | sheet  | likely | small    | S10        |
| pz1 pair | turret     | all          | 6 to 8 mm   | near hull 13   | sheet  | likely | small    | vs pz1b 13 |

1. The turret is raised above the hull; the gap under it is filled by the inturret box (6 mm), drawn solid and not
   in the INTERIOR PARTS table. No turret ring volume. Check: a shot into the turret base from the side.
2. gun_breech (15 mm) shows solid in TOP, LEFT, RIGHT and REAR and is not in the interior table. Check: top shot.
3. Turret 6 to 8 mm against hull 13 and against pz1b turret 13 to 15. Feels thin. The sheet also notes fuel is
   switched off in the model (Volume line 480).

## pz1b, pz1b_ger2 (same model)

| Sheet           | Volume       | Face | Seen      | Expected       | Source | Sure   | Severity | Note    |
|-----------------|--------------|------|-----------|----------------|--------|--------|----------|---------|
| pz1b, pz1b_ger2 | gun, mantlet | -    | no volume | like pz1       | sheet  | unsure | question | pz1 has |
|                 |              |      |           | (gun, shields) |        |        |          | gun 10  |

1. No gun or mantlet volume, while pz1 has gun 10 and shields 6. Check: whether the MGs can be knocked out.

## pz2f

| Sheet | Volume | Face        | Seen     | Expected | Source | Sure   | Severity | Note            |
|-------|--------|-------------|----------|----------|--------|--------|----------|-----------------|
| pz2f  | zip1   | turret left | 6 mm box | ?        | sheet  | unsure | question | cupola/stowage? |

1. zip1 is a 6 mm box on the left of the turret. If it is stowage it is fine, if it overlaps the turret side it
   would take side shots first. Check: side shot at the turret left.

## pz2l

| Sheet | Volume           | Face       | Seen  | Expected   | Source | Sure   | Severity | Note |
|-------|------------------|------------|-------|------------|--------|--------|----------|------|
| pz2l  | body1            | TOP, front | 20 mm | roof, thin | sheet  | unsure | question | P3   |
| pz2l  | body3            | BOTTOM     | 20 mm | floor 5.5  | sheet  | unsure | question | -    |
| pz2l  | filterl, filterr | all        | 10 mm | soft part  | sheet  | likely | small    | P13  |

1. The front hull roof reads 20 mm from above, the same as the hull sides, over a broad area. Check: plunging shot.
2. The rear belly area reads 20 mm against a 5.5 mm floor. Check: mine or HE under the rear.
3. Air filters read 10 mm. Plate figure on a soft part.

## pzkpfw38t_aufk

| Sheet    | Volume        | Face            | Seen   | Expected       | Source | Sure   | Severity | Note      |
|----------|---------------|-----------------|--------|----------------|--------|--------|----------|-----------|
| 38t_aufk | turret        | side,rear,roof  | 8 mm   | near 38t_b 15  | sheet  | likely | small    | sister 15 |
| 38t_aufk | plate_mantlet | L, R, TOP, REAR | 0.1 mm | dashed, inside | sheet  | likely | big      | S10       |

1. Turret 8 mm on sides, rear and roof against superstructure sides 30 and against pzkpfw38t_b turret sides 15.
2. plate_mantlet 0.1 mm is labelled as an outer face in four views and is not in the interior table, so it is
   exposed at the turret top and front. Check: top and side shots on the turret front.

## pzkpfw38t_b

| Sheet       | Volume        | Face         | Seen       | Expected       | Source | Sure   | Severity | Note      |
|-------------|---------------|--------------|------------|----------------|--------|--------|----------|-----------|
| pzkpfw38t_b | turret / body | 4 side views | 5-6 cm gap | ring/no gap    | sheet  | sure   | big      | uncovered |
| pzkpfw38t_b | crew          | via the gap  | 1 mm solid | dashed, inside | sheet  | sure   | big      | S10       |
| pzkpfw38t_b | cupola        | above turret | small gap? | sits on turret | sheet  | unsure | question | -         |

1. The turret floats about 5 to 6 cm above the hull in all four side views. No turret ring volume. A shot into the
   gap meets nothing. Check: flat shot from the side at the turret base.
2. The crew box (1 mm) is drawn solid, missing from the interior table, and seen through the gap.
3. The cupola may sit slightly above the turret roof.

## sdkfz303

| Sheet    | Volume      | Face      | Seen            | Expected    | Source | Sure   | Severity | Note    |
|----------|-------------|-----------|-----------------|-------------|--------|--------|----------|---------|
| sdkfz303 | i1-i4 boxes | all views | 0.4-0.5 m above | inside body | sheet  | sure   | big      | S3, S10 |
| sdkfz303 | body        | TOP       | 10 mm           | <= front 5  | sheet  | likely | small    | -       |

1. The interior boxes (gun_breech 15 and the damage boxes) float about 0.4 to 0.5 m above the Goliath body, outside
   it, drawn solid in every view. Check: a shot passing just above the Goliath.
2. Top 10 mm is thicker than front and sides (5). Roof thicker than front feels off.

## ss-d, ss-ki, ss-ki_single (same model)

| Sheet       | Volume      | Face | Seen   | Expected  | Source | Sure   | Severity | Note       |
|-------------|-------------|------|--------|-----------|--------|--------|----------|------------|
| ss-d family | fork, fork1 | all  | 800 mm | soft tool | sheet  | likely | big      | P13, maybe |
|             |             |      |        |           |        |        |          | on purpose |

1. The front tool (fork, fork1) reads 800 mm on every face, hangs low at the front and is also seen from the rear
   under the hull. It stops any shot that meets it. fork2 and fork3 read 0. If it is a deliberate shield for the
   mine clearer, note it; otherwise it is a typing slip. Check: a low frontal shot and a low rear shot.

## su76, su76_guard (same model)

| Sheet     | Volume      | Face             | Seen        | Expected     | Source | Sure   | Severity | Note |
|-----------|-------------|------------------|-------------|--------------|--------|--------|----------|------|
| su76 pair | engine      | FRONT,TOP,BOTTOM | past R side | inside hull  | sheet  | likely | big      | S2   |
| su76 pair | body2       | TOP, BOTTOM      | 15 mm       | floor near 7 | sheet  | unsure | question | -    |
| su76 pair | body5, 8, 9 | REAR casemate    | 15 mm       | <= sides 10  | sheet  | unsure | question | -    |

1. The engine box sticks out past the right hull side: a cyan box in FRONT and a blue strip over the right track in
   TOP and BOTTOM. Shots at the right track may hit the engine first. Check: right-side shot at track height.
2. body2 reads 15 over the open compartment floor against the front floor at 7.
3. Casemate rear 15 is thicker than its sides (body3, body4 at 10). A thin 7 mm strip sits at the bottom of FRONT.
   gun_breech 0 is already known (P8). No inbody, crew or inventory interior boxes are listed.

## t26

| Sheet | Volume         | Face         | Seen       | Expected    | Source | Sure   | Severity | Note      |
|-------|----------------|--------------|------------|-------------|--------|--------|----------|-----------|
| t26   | turret / body1 | 4 side views | about 5 cm | ring/no gap | sheet  | sure   | big      | uncovered |
| t26   | body1          | BOTTOM edge  | 0.1 mm     | plate value | sheet  | unsure | question | edge?     |

1. The turret sits about 5 cm above body1 with a white gap in all four side views and no turret ring volume.
   Check: flat side shot at the turret base.
2. body1 shows a 0.1 mm edge from below.

## t60

| Sheet | Volume         | Face              | Seen         | Expected       | Source | Sure   | Severity | Note   |
|-------|----------------|-------------------|--------------|----------------|--------|--------|----------|--------|
| t60   | turret         | LEFT, RIGHT, REAR | raised, grey | ring/no gap    | sheet  | likely | big      | raised |
| t60   | gun_breech     | FRONT, RIGHT, TOP | 15 mm solid  | dashed, inside | sheet  | likely | small    | S10    |
| t60   | gun (def name) | -                 | not in model | gun1/gun2 used | sheet  | likely | small    | name   |
| t60   | engine, turret | FRONT/REAR        | 30/25, t 15  | <= hull 20/15  | sheet  | unsure | question | -      |

1. The turret is raised slightly; grey hole_tur and highlights_mto strips show under its base in LEFT, RIGHT and
   REAR. No turret ring volume, so a shot there meets nothing. Check: side shot at the turret base.
2. gun_breech (15 mm) drawn solid in three views, not in the interior table.
3. The def names "gun" but the model has gun1 and gun2 ("named in this def, not in the model: gun").
4. The engine reads front 30 and rear 25, above hull front 20 and rear 15. Turret 15 is below hull front 20.

## t70, t70_guard (same model)

| Sheet          | Volume | Face       | Seen  | Expected  | Source | Sure   | Severity | Note    |
|----------------|--------|------------|-------|-----------|--------|--------|----------|---------|
| t70, t70_guard | body1  | TOP, front | 35 mm | roof thin | sheet  | unsure | question | glacis? |

1. The front hull reads 35 mm from above over a wide area. May be the sloped glacis seen from above. Check the .json.

## tacam_r2

| Sheet    | Volume    | Face             | Seen      | Expected    | Source | Sure   | Severity | Note |
|----------|-----------|------------------|-----------|-------------|--------|--------|----------|------|
| tacam_r2 | body      | REAR, lower left | 0.1 strip | plate value | sheet  | likely | small    | P4   |
| tacam_r2 | hull      | REAR             | 17 mm     | < front 17  | sheet  | unsure | question | open |
| tacam_r2 | track box | LEFT, RIGHT      | over hull | track only  | sheet  | unsure | question | S9   |

1. body reads 0.1 mm on a strip at the lower left of the rear; hull and body show 0.1 edge strips in TOP and BOTTOM.
2. The open casemate reads 17 mm all round, rear equal to front. Feels off for an open-topped conversion.
3. The track boxes cover the hull side (same as tacam_t60, known S9).

## tacam_t60

| Sheet     | Volume       | Face          | Seen       | Expected    | Source | Sure   | Severity | Note      |
|-----------|--------------|---------------|------------|-------------|--------|--------|----------|-----------|
| tacam_t60 | shieldr1, l1 | FRONT, at gun | 0.4 m slot | shield      | sheet  | likely | big      | S4        |
| tacam_t60 | shields      | REAR          | 15 mm      | -           | sheet  | unsure | question | from back |
| tacam_t60 | engine, body | F/BOTTOM/REAR | 0.1 strips | plate value | sheet  | unsure | question | edges?    |
| tacam_t60 | body         | FRONT lower,  | 10 / 10    | t60 20 / 15 | sheet  | likely | small    | sister    |
|           |              | REAR          |            |             |        |        |          |           |

1. A slot about 0.4 m wide between shieldr1 and shieldl1 around the gun shows only grey hole_open, so a frontal shot
   goes into the compartment. Check: frontal shot at the gun.
2. The shields read 15 mm from behind as well.
3. 0.1 strips: engine in FRONT and BOTTOM, body in REAR and TOP.
4. Lower front 10 and rear 10 against the t60 hull 20 and 15, same chassis. Front deck reads 20 from above.

## toldi1

| Sheet  | Volume | Face                    | Seen   | Expected    | Source | Sure   | Severity | Note  |
|--------|--------|-------------------------|--------|-------------|--------|--------|----------|-------|
| toldi1 | body1  | FRONT top, LEFT, RIGHT, | 0.1 mm | plate value | sheet  | likely | small    | P4    |
|        |        | BOTTOM lower edge       |        |             |        |        |          |       |
| toldi1 | body2  | REAR, TOP, LEFT         | 0.1 mm | plate value | sheet  | unsure | question | edge? |

1. body1 reads 0.1 mm at the front edge next to the turret (FRONT, top) and along the lower edge in LEFT, RIGHT
   and BOTTOM. The legend groups 0.1 with inventory. Check: frontal shot just below the turret front.
2. body2 reads 0.1 at the lower rear and in TOP ("not labelled: body2 0.1"). Check: rear shot low on the hull.

## toldi1_rocket

| Sheet         | Volume     | Face             | Seen   | Expected    | Source | Sure   | Severity | Note      |
|---------------|------------|------------------|--------|-------------|--------|--------|----------|-----------|
| toldi1_rocket | body1      | F, sides, BOTTOM | 0.1 mm | plate value | sheet  | likely | small    | as toldi1 |
| toldi1_rocket | body2      | REAR, TOP        | 0.1 mm | plate value | sheet  | unsure | question | as toldi1 |
| toldi1_rocket | gun (none) | -                | none   | launcher?   | sheet  | unsure | question | -         |

1. and 2. Same 0.1 faces as toldi1. Also body1 reads 0.1 on LEFT at the turret rear top.
3. No gun volume; gun_breech 15 comes from the shared area gun. If the launcher should be hittable, it has no
   volume. Check: hits on the launcher.

## toldi2

| Sheet  | Volume         | Face             | Seen     | Expected    | Source | Sure   | Severity | Note  |
|--------|----------------|------------------|----------|-------------|--------|--------|----------|-------|
| toldi2 | body1          | FRONT top, BOTT. | 0.1 mm   | plate value | sheet  | likely | small    | P4    |
| toldi2 | body2          | REAR top, TOP    | 0.1 mm   | plate value | sheet  | unsure | question | edge? |
| toldi2 | mantlet,turret | FRONT            | 33 vs 13 | closer      | sheet  | unsure | question | -     |

1. body1 reads 0.1 at the front edge beside the gun (as toldi1) and in BOTTOM.
2. body2 reads 0.1 at the top of the REAR view and in TOP.
3. The mantlet and turret front read 33 mm while the turret sides beside it read 13; toldi1 has 13 all round.
   May be an added plate on the upgraded turret. Check: a shot at the turret front just beside the mantlet.

## wespe, wespe_ger2 (same model, same findings)

| Sheet      | Volume   | Face        | Seen   | Expected   | Source | Sure   | Severity | Note      |
|------------|----------|-------------|--------|------------|--------|--------|----------|-----------|
| wespe pair | detail13 | FRONT, nose | 7.5 mm | as nose 30 | sheet  | likely | big      | thin face |
| wespe pair | mantlet  | REAR        | 15 mm  | front 10   | sheet  | unsure | question | -         |
| wespe pair | gun      | all         | 34 mm  | barrel     | sheet  | unsure | question | -         |

1. detail13 (7.5 mm, green) is a large patch in the middle of the lower nose, with body2 30 mm around it. A frontal
   shot in the middle of the nose meets 7.5 mm first. Check: frontal shot at the lower nose centre.
2. The mantlet reads 15 mm seen from the rear, 10 mm from the front.
3. gun and gun_breech read 34 mm, far above the 10 mm casemate. Check how a barrel hit acts.

## zis_30

| Sheet  | Volume   | Face             | Seen       | Expected       | Source | Sure   | Severity | Note  |
|--------|----------|------------------|------------|----------------|--------|--------|----------|-------|
| zis_30 | engine   | REAR, BOTTOM     | 15 mm      | near hull 7    | sheet  | likely | small    | -     |
| zis_30 | ot_floor | TOP, LEFT, RIGHT | 1 mm solid | inside / floor | sheet  | unsure | question | S10?  |
| zis_30 | body1    | FRONT, BOTTOM    | 0.1 mm     | plate value    | sheet  | unsure | question | edge? |

1. The engine reads 15 mm (REAR, BOTTOM front) on a tractor whose hull reads 7 and whose gun mount reads 8 to 10.
2. ot_floor (1 mm, blue strips) is seen from outside in TOP, LEFT and RIGHT; only ot_floor2 is in the interior
   table. A 1 mm part seen from outside takes side shots first. Check: side shot at deck height.
3. body1 reads 0.1 at the lower front and below.

## zsu37

| Sheet | Volume          | Face       | Seen       | Expected        | Source | Sure   | Severity | Note   |
|-------|-----------------|------------|------------|-----------------|--------|--------|----------|--------|
| zsu37 | body2           | FRONT, TOP | 35 mm      | near sides 15   | sheet  | unsure | question | t70 35 |
| zsu37 | turret1..8      | all        | 8 and 15   | one figure each | sheet  | unsure | question | L/R    |
| zsu37 | Fuel (def name) | -          | not in mdl | volume          | sheet  | likely | small    | name   |

1. The hull front reads 35 mm against 15 mm sides, 10 mm rear and 8 to 15 mm turret plates. t70 (same chassis
   family) also shows 35 at the front, so it may be right. Check against the t70 hull.
2. The open turret plates read 8 on some views and 15 on others (turret1 15 in FRONT, 8 in LEFT/BOTTOM; turret8 15
   and 8). May be the plane-group rule; left and right plates do not obviously match. Check the .json.
3. "named in this def, not in the model: Fuel" - the fuel tank cannot be hit.

## Patterns across units

- Outer faces at 0.1 mm on real plate (P4): marder_3m_ss, t26, tacam_r2, tacam_t60, toldi1, toldi1_rocket, toldi2,
  zis_30. On the Toldi family body1 and body2 read 0.1 on the same edges in all three sheets.
- Inside parts drawn solid and not in the interior table (S10): marder_3m_ss inventory, mk7 inturret, pz1
  inturret and gun_breech, 38t_aufk plate_mantlet, 38t_b crew, sdkfz303 interior boxes, t60 gun_breech,
  zis_30 ot_floor. This is the most common fault in this list.
- Raised or floating turrets with no ring volume: pzkpfw38t_b and t26 (clear gap), pz1 and t60 (small gap or
  filled by an interior box). No vehicle in this list has a turret ring volume except the open-top hole_ring
  cases (nimrod, zsu37), which are no-hit holes.
- Sister vehicles that differ: pz1 turret 6-8 against pz1b 13-15; 38t_aufk turret 8 against 38t_b 15; tacam_t60
  lower hull 10 against t60 20.
- Variant pairs share one model: mk7/mk7_43, pz1/pz1_ger2, pz1b/pz1b_ger2, ss-d family, su76 pair, t70 pair,
  wespe pair. A fix to one model fixes both sheets.

## Not covered by the guide

- Huge values on tools (ss-d family fork 800 mm). The guide covers plate figures on soft parts but not a figure
  far above any real armour; it may be an intended shot stopper.
- Open-top vehicles where the turret is a ring of single plates (zsu37, nimrod): the guide does not say how such
  plates should read from inside versus outside.
- Interior boxes filling a turret gap (pz1 inturret): they close the hole but with a 6 mm face; the guide does not
  say whether this counts as a ring volume.

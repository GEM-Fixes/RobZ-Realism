# Armour sheet findings: medium-03

List: medium-03 (E:\arsenal-tmp\wave27\R\lists\medium-03.txt)
Sheets looked at: 34 of 34 (all opened, none missing)
Date: 2026-12-10
Reviewer: review agent, read only. No thickness looked up; values are judged against the sheet itself and
its sister sheets only.

Sure = sure / likely / unsure. Severity = big / small / question (as in the guide).
Sheets that draw the same model with the same values share one block; the block names every sheet.

## Summary

| Unit                   | Turret gap                    | Finds | Worst finding                              |
|------------------------|-------------------------------|-------|--------------------------------------------|
| m4a3m_eng              | no turret                     | 2     | gun_breech 25 mm, vehicle has no gun       |
| m4a3m_eng_single       | no turret                     | 2     | same as m4a3m_eng                          |
| m4a4                   | no gap                        | 3     | slot under mantlet seen from the side      |
| m4a4_firefly           | no gap                        | 3     | radio box rear 56.4 > turret rear 44.3     |
| m4a4_firefly_elite_gun | no gap                        | 3     | same as m4a4_firefly                       |
| m4a4_firefly_tulip     | no gap                        | 3     | body3 0.1 mm corner seen from above        |
| m4a4_firefly_vet       | no gap                        | 3     | same as m4a4_firefly                       |
| m4a4_tulip             | no gap                        | 3     | same as m4a4                               |
| m4sherman              | uncovered gap                 | 4     | wedge gap under rear of turret, no ring    |
| m7                     | no turret                     | 3     | body3 0.1 mm corner seen from above        |
| m7518                  | no turret                     | 4     | Crew/Inventory drawn solid at front seam   |
| m7_eng                 | no turret                     | 3     | same as m7                                 |
| m9053                  | no gap (open gun compartment) | 5     | Crew 1 mm box outside the hull             |
| m9053_vet              | no gap (open gun compartment) | 5     | same as m9053                              |
| mk2a                   | ring volume                   | 3     | engine deck reads 55 mm from above         |
| mk3                    | uncovered gap                 | 4     | ring area = inside boxes + body1 0.1       |
| mk3_43                 | uncovered gap                 | 4     | same as mk3                                |
| mk4                    | raised, no ring               | 3     | open slot under turret, front and rear     |
| mk4_42                 | raised, no ring               | 3     | same as mk4                                |
| mk6                    | ring volume (box2/box3 6 mm)  | 4     | long 0.1 mm strips on both belly edges     |
| mk6_42                 | ring volume (box2/box3 6 mm)  | 4     | same as mk6                                |
| nashorn                | no turret (open casemate)     | 3     | 0.1 mm band across the top, rear view      |
| nashorn_ger2           | no turret (open casemate)     | 3     | same as nashorn                            |
| nashorn_ss             | no turret (open casemate)     | 3     | same as nashorn                            |
| ostwind                | no gap (open turret)          | 3     | detail13 6 mm box over right hull side     |
| ostwind_ger2           | no gap (open turret)          | 3     | same as ostwind                            |
| ot34_2                 | no gap                        | 2     | turret roof reads 70 mm from above         |
| ot_t34_3               | no gap                        | 1     | lower hull body4 68 > glacis 45            |
| panther5g_hungarian    | no gap                        | 0     | no findings                                |
| pz3                    | no gap                        | 3     | hull rear 50 mm, as thick as the front     |
| pz3_ger2               | no gap                        | 3     | same as pz3                                |
| pz3_l                  | no gap                        | 4     | hull rear 50; no crew/inventory parts      |
| pz3_m                  | no gap                        | 3     | hull rear 50; no crew/inventory parts      |
| pz3_m_flamer           | no gap                        | 4     | hull rear 50; front 80 against pz3_m 50    |

Turret gap count (34 sheets): ring volume 3, uncovered gap 3, raised no ring 2, no gap 16, no turret 10.

## Per unit

Each finding: volume | where | seen | what is wrong | sure | severity, then "check:" what to try in game.

### m4a3m_eng, m4a3m_eng_single (same model m4a3m.mdl, no turret)

1. body1..body3 | TOP, nose | 44.1 / 32.3 / 15.9 | nose faces read front figures from above | unsure | small
   check: shell from above onto the nose.
2. gun_breech | interior | 25 mm | breech part on a vehicle with no gun | likely | question
   check: none needed; def tidy-up.
Roof closed (body2/body3 19.5); roller and supports look sane.

### m4a4, m4a4_tulip (same values)

1. mantlet / body | LEFT, RIGHT, under the gun | slot about 15 cm | open slot under the mantlet seen side-on;
   the front is closed by the glacis, may be a real overhang | unsure | question
   check: flat side shot just under the mantlet.
2. mantlet | FRONT | 44.3 | mantlet thinner than turret1 front 82.7 | unsure | question
   check: AP on mantlet against AP on turret face.
3. shield* | fenders | 5 mm | the Firefly has 10 mm on the same parts | unsure | question
   check: compare the defs.

### m4a4_firefly, m4a4_firefly_elite_gun, m4a4_firefly_vet (same model and values)

1. body1 | TOP, front-left corner | 0.1 mm | visible 0.1 face (P4) | likely | small
   check: shell from above onto that corner.
2. zip1 | turret rear radio box | rear 56.4, front 0.1 | stowage-named box thicker than the turret rear 44.3
   | unsure | question
   check: hit the turret rear through the box.
3. inventory2 | interior | 0.1 with right face 25 | one 25 face on a 0.1 box, looks left over | likely | small
   check: def near line 140.

### m4a4_firefly_tulip (other model, 19 volumes)

1. body3 | TOP, front corner | 0.1 mm | visible 0.1 face (P4) | likely | small
   check: shell from above.
2. engine / crew | interior | - | outside engine box + 1 mm crew box, while the firefly uses body armour +
   inner engine (two styles on one tank) | sure | question
   check: engine hit from the rear on both sheets.
3. zip1, plate1, plate2, highlights_mto | whole sheet | missing | no radio box, no appliques, no MTO part,
   unlike the base firefly | likely | question
   check: compare with m4a4_firefly.

### m4sherman (old m4.mdl, 17 volumes)

1. turret / body | LEFT and RIGHT, under the turret rear half | wedge gap 5-10 cm | hull roof is one slope, a
   gap opens under the turret rear; no ring volume | likely | big
   check: flat side shot into the gap.
2. (none) | interior | - | no inventory, crew or inbody box: no ammo or crew zone | likely | question
   check: penetrate the hull; does it ever brew up.
3. body2..body4 | FRONT, nose | 103.5 | nose figure; known Sherman-mark question (first-finds) | unsure | question
   check: as first-finds.
4. turret | whole | - | crude shape, no cupola | sure | small
   check: shot at cupola height.

### m7, m7_eng (open top, no turret)

1. body3 | TOP, front-right corner | 0.1 mm | visible 0.1 face (P4) | likely | small
   check: shell from above.
2. mantlet | gun shield | 12.7 on m7, 13 on m7_eng | sister sheets differ by 0.3 mm | sure | small
   check: def values.
3. body1 | LEFT, RIGHT, rear corners | 38.1 sliver | side figure on a thin rear sliver | unsure | question
   check: none.
The open compartment (body5/body6 0.1 from above) is the open top: false alarm, not counted.

### m7518 (14 volumes, casemate)

1. Crew, Inventory | FRONT, seam between body2 (50) and body1 (30) | 1 / 0.1 | capitalised names are not
   treated as inside parts and show solid through a seam (S10) | likely | big
   check: front shot at the seam.
2. body2 | BOTTOM, strip | 0.1 mm | visible 0.1 face (P4) | likely | small
   check: shot from below.
3. trackleft / trackright | LEFT, RIGHT | full-height boxes | tracks cover the whole hull side | likely | small
   check: side shot reads track or hull.
4. (none) | gun | missing | no mantlet or gun shield volume | likely | small
   check: shot at the gun opening.

### m9053, m9053_vet (rear open gun compartment named "turret")

1. Crew | FRONT, LEFT, RIGHT, TOP, on the deck | 1 mm | crew box sits outside the hull and is hit first
   from four sides (S10) | sure | big
   check: MG fire at the deck.
2. Engine | LEFT, RIGHT, REAR | 32 mm | outside engine box thicker than hull sides 25 and compartment 10
   | likely | small
   check: side shot at the engine.
3. turret | BOTTOM, compartment floor | 0.1 mm | floor reads 0.1 from below | likely | small
   check: mine or shot from below.
4. body2 | RIGHT, sliver | 0.1 mm | visible 0.1 face (P4) | likely | small
   check: none.
5. gun_breech | interior | 15 | breech 15 against gun 40 | unsure | question
   check: none.
Compartment sits flush on the hull: no gap.

### mk2a (Matilda-like)

1. body3 | TOP, whole engine deck | 55 mm | deck reads a front/side figure from above; the same volume reads
   16.4 further forward (P3) | likely | big
   check: shell from above onto the engine deck.
2. shield3 | TOP, front | 0.1 mm | visible 0.1 face (P4) | likely | small
   check: none.
3. shield1 / shield2 | TOP, front track guards | 25 mm | thick figure on track guards | unsure | question
   check: none.
Turret ring volume turret1 (53 mm band) covers the base: no gap.

### mk3, mk3_43 (Valentine, same values)

1. inbody, inturret, body1 | LEFT, RIGHT, TOP, round the turret ring | 2 / 0.1 | the band round the turret
   base is inside boxes drawn solid (only inbody1 is in the INTERIOR table) plus body1 0.1: the ring area is
   uncovered | sure | big
   check: flat side shot at the turret ring.
2. turret | REAR, RIGHT | 0.1 mm | turret faces at 0.1 visible (P4) | likely | small
   check: turret rear shot.
3. zipr1 | RIGHT only | 4 mm | box on one side only | unsure | question
   check: none.
4. body3 | BOTTOM, nose strip | 60 mm | nose figure seen from below | unsure | small
   check: none.
mk3_43 has the same values as mk3; whether the later mark should differ is a question (not counted).

### mk4, mk4_42 (Churchill, same values)

1. turret / body | FRONT, REAR, under the turret | slot 6-15 cm | turret raised, no ring volume; open slot
   front and rear, sides hidden by the track tops | likely | big
   check: front shot into the slot.
2. turret | BOTTOM, hull/track seam | 26.6 | turret underside visible from below | likely | small
   check: none.
3. body2 | FRONT, band | 38 mm | thin band between body1 89 and body3 76.2 | unsure | question
   check: front shot on the band.
Outside engine + 1 mm crew box (second style; see patterns).

### mk6, mk6_42 (Crusader, same values)

1. body6 / body7 | BOTTOM, both belly edges | 0.1 mm | long visible 0.1 strips, nearly full length | likely
   | small
   check: shot from below.
2. box2 / box3 | under the turret, all sides | 6 mm | the ring band is thinner than the hull sides 14 and the
   turret 23.5 | unsure | question
   check: side shot at the ring band.
3. turret | REAR, TOP | 29.7 | turret rear thicker than turret front and sides 23.5 | likely | small
   check: rear against front shot.
4. body2 | FRONT, two upper corners | 9 / 20 | same volume reads 9 on one side and 20 on the other
   | unsure | question
   check: shots on both front corners.

### nashorn, nashorn_ger2, nashorn_ss (same model and values)

1. body3 | REAR, band across the top | 0.1 mm | open-roof face shows as a full-width band from behind
   | unsure | question
   check: high rear shot.
2. body4 | BOTTOM, strip | 0.1 mm | visible 0.1 face (P4) | likely | small
   check: none.
3. body5 | TOP, front | 30 mm | glacis figure read from above (P3) | unsure | small
   check: none.
Gun shield is named turret; the 0.1 roof from above is the open top (false alarm).

### ostwind, ostwind_ger2 (same values)

1. detail13 | RIGHT, mid hull side | 6 mm | large box over the 30 mm hull side, right side only, hit before
   the plate | unsure | question
   check: right side shot through the box.
2. body2 / body3 | BOTTOM, both belly edges | 0.1 mm | visible 0.1 strips (P4) | likely | small
   check: none.
3. body2 | TOP, front edge | 80 mm | front plate figure read from above (P3) | unsure | small
   check: none.
Open turret top 0.1 is the open roof (false alarm). Turret sits flush.

### ot34_2

1. turret1 | TOP, most of the turret roof | 70 mm | turret roof reads the turret front figure (P3) | likely
   | big
   check: shell from above onto the turret.
2. turret2 | LEFT, RIGHT, REAR of the turret | 20 mm | turret sides and rear 20 against front 70 feels far
   too thin; ot_t34_3 turret sides read 45-68 | likely | big
   check: side shot on the turret.
Turret sits on a turret1 base band: no gap.

### ot_t34_3

1. body4 | FRONT, lower hull | 68 mm | lower front thicker than glacis body1/body2 45 | unsure | question
   check: lower front shot.

### panther5g_hungarian

no findings

### pz3, pz3_ger2 (same values)

1. body1 / body3 | REAR, hull rear | 50 mm | rear as thick as the front and thicker than the sides 30; the
   engine area rear is also 50 | likely | big
   check: rear shot.
2. mantlet | FRONT | 30 mm | mantlet thinner than the turret front 50 | unsure | question
   check: shot on the mantlet.
3. detail16 | FRONT, lower nose | 10 mm | large box over the 50 mm nose, hit first | unsure | question
   check: low front shot.

### pz3_l

1. body1 / body2 | REAR, hull rear | 50 mm | rear as thick as the front (as pz3) | likely | big
   check: rear shot.
2. (none) | interior | - | no crew, inbody or inventory box: no ammo zone | likely | question
   check: penetrate the hull; does it ever brew up.
3. shield* | FRONT, spaced plates | 20 mm | left l8, l9 against right r7, r8, r9 | unsure | question
   check: none.
4. detail16 | FRONT, lower nose | 10 mm | large box over the nose (as pz3) | unsure | question
   check: low front shot.

### pz3_m

1. body1 / body2 | REAR, hull rear | 50 mm | rear as thick as the front (as pz3) | likely | big
   check: rear shot.
2. (none) | interior | - | no crew, inbody or inventory box: no ammo zone | likely | question
   check: penetrate the hull; does it ever brew up.
3. shield* | skirts | 5 mm | 8 skirt plates on the left, 9 on the right | unsure | question
   check: none.

### pz3_m_flamer

1. body1 / body2 | REAR, hull rear | 50 mm | rear as thick as the front (as pz3) | likely | big
   check: rear shot.
2. (none) | interior | - | no crew, inbody or inventory box: no ammo zone | likely | question
   check: none.
3. body2 | FRONT | 80 mm | front 80 against 50 on pz3_m, same hull | unsure | question
   check: front shot.
4. shield* | skirts | 5 mm | 8 skirt plates on the left, 9 on the right (as pz3_m) | unsure | question
   check: none.

## Patterns across units

- Visible 0.1 mm strips (P4) on outer edges, most often the belly edges: firefly, firefly_tulip, m7, m7518,
  m9053, mk2a, mk3, mk6, nashorn, ostwind. Probably volume edges whose plane group takes a 0.1 face's side.
- Inside parts drawn as outside: m7518 (Crew, Inventory with capitals), m9053 (Crew on the deck), mk3
  (inbody/inturret round the ring). Capitalised names are not in the INTERIOR table and are drawn solid.
- Two armour styles side by side: outside engine box + 1 mm crew box (firefly_tulip, m4sherman, mk4, m9053)
  against body armour + inner engine (most others).
- Front figures read from above (P3): mk2a engine deck 55, ot34_2 turret roof 70, ostwind body2 80,
  nashorn body5 30.
- Hull rear 50 mm on every Pz III sheet (5 sheets); the engine area rear is also 50 there.
- pz3_l, pz3_m, pz3_m_flamer and m4sherman have no crew, inbody or inventory parts: likely no ammo explosion.
- Turret gaps: only m4sherman, mk3 (+43) and mk4 (+42) show real gaps; mk2a and mk6 have ring bands.
- Left/right part counts differ: pz3_l spaced plates, pz3_m skirts (as pz4h in first-finds).

## Not covered by the guide

- Capitalised part names (Crew, Inventory, Engine) on old models: the guide's interior list is lower case.
  Does the engine also treat them as inside? Worth one test.
- A ring band much thinner than both hull and turret (mk6 box2/box3 6 mm): the guide does not say what
  thickness a ring volume should have.
- Large outside stowage boxes (detail13, detail16, zip1) in front of real plates: the guide does not say
  whether the first box hit decides the shot.

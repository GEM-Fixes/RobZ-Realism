# Armour sheet review: btr-02

List: btr-02 (E:\arsenal-tmp\wave27\R\lists\btr-02.txt)
Sheets looked at: 29 of 29 (all opened, none missing)
Date: 2026-12-10
Reviewer note: review only. No game file, sheet, tool or note was changed. No thickness was looked up; every
"feels off" below comes from the sheet itself or from a sister vehicle on this list.

Severity: big = likely wrong by a lot, small = likely wrong by a little, question = may be right.
Sure: sure / likely / unsure. Shape findings name the guide pattern (S1 to S11).

## Summary

| Unit               | Turret gap             | Findings | Worst finding                                           |
|--------------------|------------------------|----------|---------------------------------------------------------|
| np_m15a1           | none, open mount       | 5        | gun points to the rear (S1)                             |
| np_m5              | no turret              | 3        | inventory 2 mm seen through the open bay                |
| np_sdkfz231        | no gap                 | 4        | engine volume at the front; only 3 wheels a side        |
| np_sdkfz234_1      | no gap                 | 2        | engine deck 10 mm over a broad area                     |
| np_sdkfz234_3      | no turret              | 2        | 5 mm roof over an open fighting bay                     |
| np_sdkfz234_4      | no gap, open mount     | 1        | bay_floor 1 mm seen from below                          |
| np_sdkfz250_1      | no turret              | 3        | 0.1 mm faces on the front plates                        |
| np_sdkfz250_10     | no turret              | 4        | no gun shield volume for the 3.7 cm gun                 |
| np_sdkfz250_7      | no turret              | 1        | no volume for the mortar                                |
| np_sdkfz250_9      | no gap                 | 3        | 10 mm interior column under the turret                  |
| np_sdkfz251_1      | no turret              | 3        | 0.1 mm rear, firewall and belly faces                   |
| np_sdkfz251_10     | none, open mount       | 3        | shield 15 mm, thicker than the hull front 10            |
| np_sdkfz251_16     | no turret              | 2        | 0.1 mm rear and belly faces                             |
| np_sdkfz251_17     | none, open mount       | 2        | mount looks off centre                                  |
| np_sdkfz251_1_late | no turret              | 3        | same as np_sdkfz251_1                                   |
| np_sdkfz251_1w     | no turret              | 2        | rack supports sup1-6 read 15 mm                         |
| np_sdkfz251_4      | no turret              | 3        | same as np_sdkfz251_1                                   |
| np_sdkfz251_9      | no turret              | 2        | shield and mantlet 14.5, thicker than the hull          |
| np_sdkfz8_flak     | none, open mount       | 2        | body 14.5 mm on every face incl. floor and flatbed      |
| np_t15             | none, open mount       | 3        | turret4 rear face 15.9 mm                               |
| np_t19             | none, open mount       | 2        | 0.1 mm faces (family pattern)                           |
| np_t48             | none, open mount       | 4        | shield top reads 10 mm over a broad area                |
| np_t48_en          | none, open mount       | 3        | turret (gun shield) 0 mm on every face                  |
| np_t48_us          | none, open mount       | 3        | turret (gun shield) 0 mm on every face                  |
| panhard_rom        | no gap                 | 3        | crew 1 mm box shows outside at the turret top           |
| sdkfz222           | no gap                 | 1        | body1 6 and 9 mm side by side in the rear view          |
| sdkfz223           | no gap                 | 1        | body1 6 and 9 mm side by side in the rear view          |
| sdkfz232           | no gap                 | 3        | hull front 10 mm, sides 15 mm                           |
| sdkfz234           | no gap                 | 1        | gun reads 80.6 / 40.3 mm, turret front 30               |

Turret gap counts: ring volume 0, uncovered gap 0, raised with no ring 0, no gap (turret sits flush) 9,
open mount with no ring (pedestal or shield on an open bay) 9, no turret 11. Total 29.

Findings: 74 in all.
- 0.1 mm faces on outer plates (plane group?): 20
- volume 0 mm on every face although armour: 2
- shape (S1 turned, S2 wrong place, S3 floating, S9 crude, off centre): 13
- missing part (S6): 3
- holes / thin inner part seen from outside (gap): 5
- interior part odd or seen from outside (S10): 5
- values that feel off: 26

## Per unit

Each finding: where | volume | what is wrong | sure | severity | what to check in game.

### np_m15a1 (btr/m3 family, open AA mount)
- F1 | turret, gun | the gun points to the rear of the vehicle (S1, also in first-finds) | likely | big |
  check: spawn, look at which way the barrels point at rest and where shots leave from.
- F2 | turret | the mount is one crude box that overhangs the rear of the hull (S9) | likely | small |
  check: shoot past the rear overhang; hits there land on the turret, not on air.
- F3 | turret top | reads 6.4 mm in TOP over an open mount (hole_tur no-hit above it) | unsure | question |
  check: fire down from above into the mount; does the shot stop on the top face?
- F4 | body2 rear corners, body1 front top edge | 0.1 mm on outer plates (family pattern, plane group?) | likely |
  small | check: shoot the lower rear corners and the top edge of the front plate.
- F5 | roll (front roller) | 15 mm box floats ahead of the nose with a gap (S3) | likely | small |
  check: front shot low on the nose; does it meet the roller before the hull?

### np_m5 (btr/m3 family)
- F1 | body2, body1 | 0.1 mm faces at the rear corners and front top edge (family pattern) | likely | small |
  check: as np_m15a1 F4.
- F2 | roll | front roller floats ahead of the nose (S3) | likely | small | check: as np_m15a1 F5.
- F3 | inventory | 2 mm interior box shows in TOP through the open bay (S10, open top) | unsure | question |
  check: shell from above into the bay; it should meet the floor, not a 2 mm box first.

### np_sdkfz231 (8-wheel armoured car)
- F1 | engine | engine volume sits at the front: LEFT shows engine at the front, TOP has the engine region
  at the front. The 8-rad cars carry the engine at the rear (S2) | likely | big |
  check: rear shot that should hit the engine; front shot that should hit the driver.
- F2 | wheelleft1-3, wheelright1-3 | only 3 wheels a side drawn on an 8-wheeler (S6) | unsure | question |
  check: shoot the missing wheel station; does it read as hull?
- F3 | body2 front top, body2 rear left, body3 front lower left, engine top and bottom | 0.1 mm on outer
  faces | likely | small | check: shots on those spots; plane group?
- F4 | wheels | 0.5 mm here, 2 mm on the 234 family on this list; one of the two looks off | unsure |
  question | check: which figure is the mod norm (0.5 per the guide).

### np_sdkfz234_1
- F1 | engine deck (body) | reads 10 mm over a broad area in TOP, same as the turret sides; a deck on these cars
  is thin | unsure | question | check: shot from above on the rear deck.
- F2 | wheels | 2 mm, against the 0.5 mm mod norm for armoured car wheels (also 234_3, 234_4, sdkfz234) | likely
  | small | check: which value the wheels should carry.

### np_sdkfz234_3
- F1 | body top | the open fighting bay reads 5 mm over its whole area in TOP; an open bay should show 0.1 or
  no hit (guide P11) | likely | small | check: shell from above into the open bay.
- F2 | bay_floor | 1 mm bay floor shows in BOTTOM as strips between hull faces: a belly gap where a shot meets
  only 1 mm | unsure | question | check: shot from below at those strips.

### np_sdkfz234_4
- F1 | bay_floor | 1 mm bay floor shows in BOTTOM (as 234_3 F2) | unsure | question |
  check: shot from below.

### np_sdkfz250_1
- F1 | body3 front lower left, body front top left | 0.1 mm on the front plates | likely | small |
  check: frontal shots on those spots; plane group?
- F2 | engine sides | a 14.5 mm patch on the side faces of the engine area: looks like the front value read on
  a side face (plane group?) | likely | small | check: side shot at the engine compartment.
- F3 | track boxes | the track boxes cover much of the lower hull side, so side shots meet 20 mm track before
  the hull (S9) | unsure | question | check: low side shot at the hull.

### np_sdkfz250_10
- F1 to F3 | as np_sdkfz250_1 F1 to F3 | same model faults | likely | small | check: as 250_1.
- F4 | (none) | no gun shield volume; the 3.7 cm gun on this car has a shield, gun alone reads 19 mm (S6) |
  likely | big | check: frontal shot at the gun crew area; does it pass straight to the crew?

### np_sdkfz250_7 (mortar carrier)
- F1 | (none) | no volume for the mortar; only bay_floor inside | unsure | question |
  check: whether the mortar can be knocked out by a hit at all.

### np_sdkfz250_9
- F1 | turret rear upper | reads 0.1 mm in REAR; the top is open (fine), the rear plate is not | likely | small |
  check: rear shot at the turret.
- F2 | turret1 (interior) | a 10 mm all-sides column runs from the turret down to the hull floor inside: acts
  as hidden armour for side and top shots | likely | small | check: side shot through the hull centre.
- F3 | body front upper | 8 mm, against 10 mm on 250_1 and 250_7 (same hull) | unsure | question |
  check: compare the front upper plate on the three cars.

### np_sdkfz251_1 (same model as np_sdkfz251_1_late and np_sdkfz251_4)
- F1 | body2 rear lower right, engine rear face (firewall seen through the open bay), body2 / engine at the
  front belly | 0.1 mm faces | likely | small | check: rear and belly shots; plane group?
- F2 | body floor | reads 8 mm, the same as the sides; the guide notes sdkfz251_1 floor 4 | likely | small |
  check: belly shot / mine.
- F3 | bay_floor | 1 mm strips show in BOTTOM between hull faces | unsure | question | check: shot from below.

### np_sdkfz251_1_late
- F1 to F3 | same as np_sdkfz251_1 | same model | likely | small | check: as 251_1.

### np_sdkfz251_4
- F1 to F3 | same as np_sdkfz251_1 | same model | likely | small | check: as 251_1.

### np_sdkfz251_10
- F1 | turret (Pak 36 shield) | 15 mm on every face, thicker than the upper hull front 10; a gun shield thicker
  than the hull feels off | likely | small | check: frontal shot at the shield vs the hull.
- F2 | body2 / engine | 0.1 mm rear and belly faces (as 251_1 F1) | likely | small | check: as 251_1.
- F3 | body floor | 8 mm (as 251_1 F2) | likely | small | check: as 251_1.

### np_sdkfz251_16
- F1 | body2 / engine | 0.1 mm rear and belly faces (as 251_1 F1) | likely | small | check: as 251_1.
- F2 | body floor | 8 mm (as 251_1 F2) | likely | small | check: as 251_1.

### np_sdkfz251_17
- F1 | turret (2 cm Flak mount) | looks slightly off centre in FRONT (also flagged by a scan in first-finds) |
  unsure | question | check: aim at the mount centre from the front.
- F2 | stand (interior) | 10 mm on all sides (robz/volumes.inc:62); a pedestal inside the bay as a 10 mm block
  shields the crew from side shots | unsure | question | check: side shot through the bay.

### np_sdkfz251_1w
- F1 | sup1 to sup6 | rack supports read 15 mm and cover parts of the 8 mm hull side: plate figure on a soft
  add-on | likely | small | check: side shot through a support vs beside it.
- F2 | body2 / engine | 0.1 mm rear and belly faces (as 251_1 F1) | likely | small | check: as 251_1.

### np_sdkfz251_9
- F1 | mantlet, shield | both 14.5 mm on every face, thicker than the upper hull | unsure | question |
  check: frontal shot at the shield vs the hull.
- F2 | body2 / engine | 0.1 mm rear and belly faces (as 251_1 F1) | likely | small | check: as 251_1.

### np_sdkfz8_flak
- F1 | body | 14.5 mm on every face, including the whole BOTTOM and the flat bed: floor and bed as thick as the
  cab front (guide P5) | likely | big | check: shot from below and from above into the bed.
- F2 | engine hood | 5 mm, against the armoured cab 14.5 just behind it | unsure | question |
  check: frontal shot at the hood vs the cab.

### np_t15 (btr/m3 family)
- F1 | turret0 to turret6, sticky | turret parts sit above the open bay with the no-hit sticky in the gap;
  turret4 reads 15.9 on its rear face too, the only plate figure on that face | unsure | question |
  check: rear shot at the mount.
- F2 | body2, body1 | 0.1 mm family faces (as np_m15a1 F4) | likely | small | check: as m15a1.
- F3 | roll | front roller floats (S3) | likely | small | check: as m15a1.

### np_t19 (btr/m3 family)
- F1 | body2, body1 | 0.1 mm family faces | likely | small | check: as m15a1.
- F2 | roll | front roller floats (S3) | likely | small | check: as m15a1.

### np_t48 (btr/m3 family)
- F1 | turret (shield) | its top face reads 10 mm over a broad area in TOP on an open mount (guide P11) | unsure |
  question | check: shell from above into the mount.
- F2 | body2, body1 | 0.1 mm family faces | likely | small | check: as m15a1.
- F3 | roll | front roller floats (S3) | likely | small | check: as m15a1.
- F4 | inventory | 2 mm box seen in TOP through the open bay (as np_m5 F3) | unsure | question | check: as m5.

### np_t48_en
- F1 | turret (gun shield) | 0 mm on every face; np_t48 (same model t48.mdl) gives it 10 mm. Every shot
  passes the shield | sure | big | check: frontal shot at the shield.
- F2 | body2, body1 | 0.1 mm family faces | likely | small | check: as m15a1.
- F3 | roll | front roller floats (S3) | likely | small | check: as m15a1.

### np_t48_us
- F1 | turret (gun shield) | 0 mm on every face (as np_t48_en F1) | sure | big | check: frontal shot at shield.
- F2 | body2, body1 | 0.1 mm family faces | likely | small | check: as m15a1.
- F3 | roll | front roller floats (S3) | likely | small | check: as m15a1.

### panhard_rom
- F1 | crew | the 1 mm crew box shows solid from outside at the turret top in FRONT, LEFT, RIGHT and REAR, and is
  not in the interior table (S10) | sure | big | check: shot at the turret top edge; does it meet 1 mm first?
- F2 | body1 rear upper left | 0.1 mm in REAR | likely | small | check: rear shot there.
- F3 | body2, turret | 0.1 mm faces in BOTTOM | likely | small | check: shot from below; plane group?

### sdkfz222
- F1 | body1 | reads 6 mm and 9 mm side by side in REAR: left and right may not match (first-finds, still there)
  | unsure | question | check: rear shots left and right of the centre line.

### sdkfz223
- F1 | body1 | same as sdkfz222 F1 (same layout) | unsure | question | check: as 222.

### sdkfz232
- F1 | body1, engine | hull front reads 10 mm in FRONT, the hull sides 15 mm (dark red in both side views):
  front thinner than the sides (guide P2) | likely | small | check: front vs side shot at the hull.
- F2 | turret | the turret roof reads 15 mm in TOP, as thick as the turret front | unsure | question |
  check: shot from above at the turret.
- F3 | engine, body1 | the belly reads 15 mm in BOTTOM over half the floor: side value on the floor (plane
  group?) | likely | small | check: shot from below / mine.

### sdkfz234 (Puma)
- F1 | gun (mantlet area) | reads 80.6 mm and 40.3 mm, against turret front 30; looks like a slip or an angle
  multiplier | unsure | question | check: frontal shot at the gun mantlet vs the turret face.

## Patterns across units

- m3 family (np_m15a1, np_m5, np_t15, np_t19, np_t48, np_t48_en, np_t48_us): body2 0.1 mm at the lower rear
  corners, body1 0.1 on the front top edge, front roller floating ahead of the nose. One fix on the shared model
  would clear all seven.
- sdkfz251 family (251_1, 251_1_late, 251_4, 251_10, 251_16, 251_1w, 251_9): body2 / engine 0.1 at the rear and
  front belly, engine firewall 0.1 seen through the open bay, floor 8 mm as thick as the sides.
- Open bays on halftracks and the 234 cars: bay_floor 1 mm shows from below as strips, and interior boxes
  (inventory) show from above. Probably harmless, but worth one shot test.
- Gun shields often read thicker than the hull they sit on (251_10 15 vs 10, 251_9 14.5 vs 10), while the t48
  shield reads 0 on two of three variants. Shields look unchecked as a group.
- Wheels: 0.5 mm on sdkfz231/222/223/232, 2 mm on the whole 234 family.
- No interior table on most np_ sheets (np_m3 family, np_sdkfz231, np_sdkfz234_x, np_sdkfz250_x, np_sdkfz251_x).
- No turret on this list has a turret ring volume, but none showed a visible gap either: the closed turrets
  sit flush on the roof, and the rest are open mounts.

## Not covered by the guide

- Open mounts on open bays (AA trucks, halftrack guns): the guide's turret ring question does not fit them.
  I marked them "none, open mount".
- Interior blocks that act as armour (250_9 turret1, 251_17 stand): the guide covers interior parts seen from
  outside, not big interior blocks with plate figures.
- 0.1 mm faces seen only because the bay is open (engine firewall seen from the rear): fault or fine?

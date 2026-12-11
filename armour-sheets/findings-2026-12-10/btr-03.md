# Armour sheet findings: btr-03

List:            btr-03 (E:\arsenal-tmp\wave27\R\lists\btr-03.txt)
Sheets looked at: 29 of 29 (all opened; none missing)
Date:            2026-12-10
Reviewer:        review subagent, read-only (no file other than this one written)

Severity: big = likely wrong by a lot, small = likely wrong by a little, question = may be right.
Sure:     sure / likely / unsure.
Kinds used in the counts: G = turret or mount gap, S = shape or placement (S1 to S11, holes, overlaps),
M = missing part or missing table, V = value feels off, O = other (names).
No plate thickness was looked up anywhere; every "feels off" comes from the sheet itself or a sister sheet.

## Summary

| Unit                      | Turret gap        | Findings | Worst finding                                        |
|---------------------------|-------------------|----------|------------------------------------------------------|
| sdkfz234_1                | no gap            |        3 | large 0.1 mm hull roof area around the open turret   |
| sdkfz234_3                | no turret         |        1 | floor 8 mm equals the hull sides                     |
| sdkfz234_4                | no turret         |        1 | floor 8 mm equals the hull sides                     |
| sdkfz234_ger2             | no gap            |        4 | gun reads 80.6 / 40.3 over the mantlet, turret 30    |
| sdkfz250_1                | no turret         |        1 | floor 8 mm equals the hull sides                     |
| sdkfz250_11               | no turret         |        2 | mantlet 25 mm, thicker than hull front 14.5          |
| sdkfz250_1_single         | no turret         |        1 | same as sdkfz250_1                                   |
| sdkfz251_1                | no turret         |        3 | inbody 2 mm box shows outside the hull               |
| sdkfz251_1_late           | no turret         |        3 | same as sdkfz251_1                                   |
| sdkfz251_1_late_single    | no turret         |        3 | same as sdkfz251_1                                   |
| sdkfz251_1_late_ss        | no turret         |        3 | same as sdkfz251_1                                   |
| sdkfz251_1_single         | no turret         |        3 | same as sdkfz251_1                                   |
| sdkfz251_1_stuka          | no turret         |        3 | rocket racks act as 5 mm spaced plates on both sides |
| sdkfz301wanze             | no turret         |        4 | launcher and breech 25 mm, thicker than any hull face|
| sdkfz4                    | raised, no ring   |        3 | launcher box floats about 0.5 m over the roof        |
| sdkfz7                    | no turret         |        1 | wheel volume names carry "_volume"                   |
| sdkfz7_2                  | no turret         |        2 | cab 14.5 mm on roof and floor too                    |
| sdkfz8                    | no turret         |        3 | inventory box drawn solid outside at the rear        |
| staghound                 | raised, no ring   |        6 | open wedge under the turret rear; mantlet plate out  |
| staghound_e1              | raised, no ring   |        7 | gun2: 19 mm slab the width of the car over the turret|
| staghound_mk3             | raised, no ring   |        4 | open wedge under the turret rear                     |
| steyr_rso                 | no turret         |        3 | gun_breech 25 mm box on the open cargo bed           |
| t20                       | no turret         |        3 | gun_breech 25 mm box outside at the rear bench       |
| t20_fin                   | no turret         |        3 | same as t20                                          |
| type93scout               | no gap            |        0 | no findings                                          |
| universal_carrier         | no turret         |        5 | inventory and inbody1 boxes outside the hull         |
| universal_carrier_ptrs    | no turret         |        5 | same as universal_carrier (sheet identical)          |
| wasp                      | no turret         |        3 | engine 25 mm box sticks out at the rear, outer volume|
| zgkw303f                  | raised, no ring   |        4 | gun box 5 mm floats far above the turret             |

Totals: 87 findings. G 5, S 26, M 6, V 48, O 2.
Turret gap: ring volume 0, uncovered gap 0, raised with no ring 5 (three Staghounds, sdkfz4 launcher,
zgkw303f gun), no gap 3 (sdkfz234_1, sdkfz234_ger2, type93scout), no turret 21.
Note: "raised, no ring" on all five means a shot through the gap meets nothing, so in effect it is also an
uncovered gap. None of the 29 sheets has a turret ring volume.

## Findings per unit

### sdkfz234_1

| Sheet      | Volume      | Face   | Seen      | Expected           | Source | Sure     | Severity | Note        |
|------------|-------------|--------|-----------|--------------------|--------|----------|----------|-------------|
| sdkfz234_1 | body, body1 | top    | 0.1       | roof plate or open | -      | unsure   | question | V. TOP view |
|            |             |        |           |                    |        |          |          | 0.1 area is |
|            |             |        |           |                    |        |          |          | larger than |
|            |             |        |           |                    |        |          |          | the open    |
|            |             |        |           |                    |        |          |          | turret ring |
| sdkfz234_1 | body (floor)| bottom | 8         | thinner than sides | other sheet: whole 234 | unsure | question | V |
| sdkfz234_1 | crew        | -      | in def, not in model | a shape, or drop the name | - | likely | small | M |

- Where: hull roof around the 2 cm open turret. Check in game: drop a mortar or HE round on the deck beside
  the turret; it should not pass to the crew as if the roof were open.
- Floor 8 mm equals the sides on the whole 234 family (see patterns). Check: a mine under the hull.
- "crew" is named in the def but the model has no shape for it, so it can never be hit. Check: the def.

### sdkfz234_3

| Sheet      | Volume      | Face   | Seen | Expected           | Source             | Sure   | Severity | Note |
|------------|-------------|--------|------|--------------------|--------------------|--------|----------|------|
| sdkfz234_3 | body (floor)| bottom | 8    | thinner than sides | other sheet: 234_1 | unsure | question | V    |

- Same family floor question as sdkfz234_1. Open top, shield1 14.5 and rear look fine.

### sdkfz234_4

| Sheet      | Volume      | Face   | Seen | Expected           | Source             | Sure   | Severity | Note |
|------------|-------------|--------|------|--------------------|--------------------|--------|----------|------|
| sdkfz234_4 | body (floor)| bottom | 8    | thinner than sides | other sheet: 234_1 | unsure | question | V    |

- Same family floor question. The open rear (shield1 / body3 0.1) is right for an open PaK mount.

### sdkfz234_ger2

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note|
|---|---|---|---|---|---|---|---|---|
| sdkfz234_ger2 | (table) | - | no interior table | table as on 234_1 | other sheet: 234_1 | likely | small | M |
| sdkfz234_ger2 | engine | top, rear | 10, 15 | at most roof 5, sides 8 | - | likely | small | V |
| sdkfz234_ger2 | engine | rear vs side | rear 15 | rear not above sides 8 | - | unsure | question | V |
| sdkfz234_ger2 | gun | front | 80.6, 40.3 | near turret front 30 | - | likely | big | V |

- Where: the whole sheet has no INTERIOR PARTS table, while its 234 sisters have one. The engine is an outer
  volume: the engine deck reads 10 against a hull roof of 5, and the rear 15 is above the side 8.
  Check in game: an HE or MG burst on the engine deck from above.
- The gun volume over the Saukopf mantlet reads 80.6 and 40.3, far above the turret front 30, and no mantlet
  volume is drawn. Looks like a gun-block figure or slip. Check: a 37 to 50 mm AP shot at the mantlet from
  ahead at 300 m; it should not bounce off where the turret front would be pierced.

### sdkfz250_1

| Sheet      | Volume       | Face   | Seen | Expected           | Source | Sure   | Severity | Note |
|------------|--------------|--------|------|--------------------|--------|--------|----------|------|
| sdkfz250_1 | body1 (floor)| bottom | 8    | thinner than sides | -      | unsure | question | V    |

- The floor covers the whole belly at 8, the same as the sides 8. sdkfz251_1 floor reads 4. Check: mine.

### sdkfz250_11

| Sheet       | Volume       | Face   | Seen | Expected               | Source | Sure   | Severity | Note |
|-------------|--------------|--------|------|------------------------|--------|--------|----------|------|
| sdkfz250_11 | mantlet      | all    | 25   | gun shield, near front | -      | unsure | question | V    |
| sdkfz250_11 | body1 (floor)| bottom | 8 | thinner than sides | other sheet: sdkfz250_1 | unsure | question | V |

- The sPzB 41 mantlet reads 25 on every face (also from the rear), above the hull front 14.5. A small gun
  shield thicker than the hull front feels off. Check: rifle-calibre AP into the shield from the front.

### sdkfz250_1_single

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| sdkfz250_1_single | body1 (floor)| bottom | 8 | thinner than sides | other sheet: sdkfz250_1 | unsure | question | V |

- Sheet identical to sdkfz250_1.

### sdkfz251_1

| Sheet      | Volume       | Face          | Seen          | Expected            | Source | Sure   | Severity | Note |
|------------|--------------|---------------|---------------|---------------------|--------|--------|----------|------|
| sdkfz251_1 | inbody       | front, bottom | solid, 2      | inside the hull     | -      | likely | small    | S10  |
| sdkfz251_1 | body (floor) | front, rear   | 4 strip       | nose / rear plate   | -      | unsure | question | V    |
| sdkfz251_1 | body2, body3 | bottom        | 0.1 strips    | belly figure        | -      | unsure | question | V    |

- inbody (2 mm, tag op_in in sdkfz251_1_body.inc:15, Volume "inbody" in sdkfz251_d.mdl:737) is drawn solid
  and labelled in the FRONT view (lower right) and the BOTTOM view. Only inbody1 is in the interior table,
  so inbody pokes out of the hull. Check: a rifle round at the lower front corner; it should meet body,
  not the 2 mm crew box.
- The floor box "body 4" shows as a strip under the nose in FRONT and under the rear plate in REAR, so the
  lowest band of the front and rear reads 4. Check: a low AT round at the front lower plate.
- BOTTOM view: body2 and body3 show 0.1 strips near the front, purple corners. Check: mine under the nose.

### sdkfz251_1_late, sdkfz251_1_late_single, sdkfz251_1_late_ss, sdkfz251_1_single

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note|
|---|---|---|---|---|---|---|---|---|
| sdkfz251_1_late | 3 rows of 251_1 | as 251_1 | same | same | other sheet: sdkfz251_1 | likely | small | S,V |
| sdkfz251_1_late_single | 3 rows of 251_1 | as 251_1 | same | same | other sheet: sdkfz251_1 | likely | small | S,V |
| sdkfz251_1_late_ss | 3 rows of 251_1 | as 251_1 | same | same | other sheet: sdkfz251_1 | likely | small | S,V |
| sdkfz251_1_single | 3 rows of 251_1 | as 251_1 | same | same | other sheet: sdkfz251_1 | likely | small | S,V |

- Each of these four has the same 3 findings as sdkfz251_1 (all use sdkfz251_d.mdl, the sheets are the
  same). Early and late defs sharing one model is not a fault by itself.

### sdkfz251_1_stuka

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| sdkfz251_1_stuka | inbody | bottom | solid, 2 | inside the hull | other sheet: sdkfz251_1 | likely | small | S10 |
| sdkfz251_1_stuka | body | front, rear | 4 strip | nose plate | other sheet: sdkfz251_1 | unsure | question | V |
| sdkfz251_1_stuka | gun1 to gun6 | sides | 5, large | thin frames, small | - | likely | small | S9 |

- The rocket racks gun1 to gun6 are large solid 5 mm boxes angled along both hull sides. They act as a
  spaced plate in front of the hull side. Check: an MG burst or small AT round at the side through a rack.

### sdkfz301wanze

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| sdkfz301wanze | gun, gun_breech | - | over left track, outside | on the mount | first-finds | likely | small | S10 |
| sdkfz301wanze | gun, gun_breech | all | 25 | thin tube rack | - | likely | small | V |
| sdkfz301wanze | trackleft/right | sides | whole lower side | track belt only | - | unsure | question | S9 |
| sdkfz301wanze | body1 | front, top | 0.1 | plate or open space | - | unsure | question | V |

- First-finds already lists the launcher over the left track, gun_breech seen from outside and one box shared
  by gun_breech, turret_drive and transmission; not repeated beyond the first row.
- New: the launcher and its breech read 25, thicker than every hull face (front body3 20). A tube rack
  should not stop more than the hull. Check: an AT round at the launcher from the side.
- Track boxes cover the whole lower hull side at 20, so a side shot meets 20 before the hull.
- body1 reads 0.1 in FRONT and TOP. Check whether this is the open crew space or a missing plate.

### sdkfz4

| Sheet  | Volume        | Face          | Seen          | Expected              | Source | Sure   | Severity | Note |
|--------|---------------|---------------|---------------|-----------------------|--------|--------|----------|------|
| sdkfz4 | gun, turret   | side, front   | gap ~0.5 m    | launcher on the roof  | -      | likely | small    | G, S |
| sdkfz4 | turret        | all           | 10            | not above body 8      | -      | unsure | question | V    |
| sdkfz4 | body          | front/side/rear | 8 all round | front thickest        | -      | unsure | question | V    |

- The launcher box "gun 3" sits about 0.5 m above the roof on a small "turret 10" pedestal: raised, no ring.
  A shot through the gap meets nothing. Check: shots at roof height between launcher and cab.
- The pedestal (10) is thicker than the hull (8); the hull reads 8 on front, sides and rear alike.

### sdkfz7

| Sheet  | Volume                         | Face | Seen          | Expected      | Source | Sure   | Severity | Note |
|--------|--------------------------------|------|---------------|---------------|--------|--------|----------|------|
| sdkfz7 | wheelleft1_volume and siblings | -    | name suffix   | wheelleft1    | -      | unsure | question | O    |

- Wheel volumes carry a "_volume" suffix. If any script or damage rule matches wheel names exactly, these
  wheels may not take wheel damage. Check: shoot a wheel and see whether it shows as damaged. Values (2 mm,
  glass 0.1, wheels 0.5) look right for a soft tractor; tracks 20 are under patterns.

### sdkfz7_2

| Sheet    | Volume       | Face              | Seen  | Expected                  | Source | Sure   | Severity | Note |
|----------|--------------|-------------------|-------|---------------------------|--------|--------|----------|------|
| sdkfz7_2 | body1 (cab)  | sides, top, bottom| 14.5  | roof and floor thinner    | -      | likely | small    | V    |
| sdkfz7_2 | engine       | outer faces       | 4     | inside the hood           | -      | unsure | question | S    |

- The cab reads 14.5 on sides, roof and floor alike, while the engine hood front is body 8 and the bay
  sides 4. A roof equal to the cab front feels off. Check: HE from above on the cab.
- The engine is an outer volume (4 mm) rather than an interior part. The gun points to the rear (travel
  position); not a fault by itself, check a photo. Open pedestal (turret 8), no turret ring expected.

### sdkfz8

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| sdkfz8 | body2, 3, 4 (cab)| front, sides, top | 14.5 | roof thinner (P3) | - | likely | small | V |
| sdkfz8 | body1 | front | 14 | 14.5 like the rest? | - | unsure | small | V |
| sdkfz8 | inventory | left, right, rear, bottom | solid, 2 | inside, or a locker | - | likely | small | S10 |

- Cab roof equals the cab front. body1 at 14 next to 14.5 looks like a typing slip.
- The inventory 2 mm box is drawn solid at the rear and is not in the interior table: it sits outside the
  hull. Check: a rifle round at the rear; it should not meet a 2 mm box ahead of the body.

### staghound

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| staghound | turret, body | left, right | wedge gap | ring or flush seat | - | sure | small | G |
| staghound | plate_mantlet | left, right, top | solid 0.1 | inside the turret | - | likely | small | S10 |
| staghound | turret | rear (top) | 0.1 strip | turret rear figure | - | unsure | question | V |
| staghound | (table), engine | belly | no table; engine outer, belly 0.1 | table | - | likely | small | M |
| staghound | body | front upper | 19 right, 8 left | left equals right | - | likely | small | V |
| staghound | mantlet | front | 25 | not below turret front 38.6 | - | unsure | question | V |

- Turret is raised with no ring: a white wedge under the turret rear in both side views, about 0.1 to
  0.15 m high at the rear, small at the front. Check: an AT round at turret-ring height from the side rear.
- plate_mantlet (0.1) is drawn solid in LEFT, RIGHT and TOP, so it sits outside the turret front and is
  seen first. 0.1 is right for plate_mantlet only when it is hidden. Check: a front turret shot.
- No INTERIOR PARTS table at all; the engine is an outer volume (sides 19, rear 10, belly 0.1 not labelled).
- FRONT view: body 19 on the tank-right upper side against body 8 on the tank-left. Possible plane-group
  mismatch. Check: the same shot on both front corners.
- Mantlet 25 below the turret front 38.6 (sides 26.8, roof 13).

### staghound_e1

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| staghound_e1 | (6) | as staghound| as staghound | as staghound | other sheet: staghound | likely | small | G,S,V,M|
| staghound_e1 | gun2 | top, sides | 19, slab full car width | rails, small, thin | - | likely | big | S8 S9 |

- All six staghound findings apply.
- gun2 (19 mm) is a huge flat, tilted slab about the full width of the car, floating above the turret
  (TOP view). It acts as a 19 mm roof over the whole middle of the car, so top shots and HE from above meet
  19 mm first. Probably rocket rails. Check: HE or a mortar round on the engine deck; it should not stop
  on the slab.

### staghound_mk3

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| staghound_mk3 | turret | left | wedge gap ~10 cm | ring or flush seat | - | likely | small | G |
| staghound_mk3 | turret | rear, sides | rear 29.7, sides 23.5 | rear not above sides | - | unsure | question | V |
| staghound_mk3 | turret | - | 50.8 in legend, no face shows it | visible front | - | unsure | question | V |
| staghound_mk3 | (table), engine | belly | no table; belly 0.1 | table | other sheet: staghound | likely | small | M |

- Raised turret with no ring; the wedge is small (about 10 cm, LEFT view). The turret underside (23.5)
  shows in BOTTOM: it overhangs the hull side.
- Turret 50.8 is listed but hidden in every view (behind mantlet 25?); needs the .json to read.

### steyr_rso

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| steyr_rso | gun_breech | left, right, rear| solid, 25 | none on a truck | - | sure | small | S10 |
| steyr_rso | trackleft/right | sides | 20, ~1 m high box | track belt only | - | likely | small | S8 S9 |
| steyr_rso | shield | - | canvas named shield, 1 | a name skirt rules skip | - | unsure | question | O |

- An unarmed tracked truck carries the tank damage boxes (tank_unarmed.ext), and gun_breech 25 sits solid
  on the open cargo bed. Check: a rifle round into the bed; it should not stop on 25 mm.
- Track boxes cover the whole lower half of the side, so side shots meet 20 mm on a soft vehicle.
- The canvas cover is named "shield" (1 mm); any skirt or shield script may act on it.

### t20

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| t20 | gun_breech | left, right, top | solid, 25 | inside, or none | - | sure | small | S10 |
| t20 | inventory | left, right (top rear)| solid, 12 | inside, thin | - | likely | small | S10 |
| t20 | body1, body3, body6 | front lower, top | 0.1 strips | hull 10 | - | unsure | question | V |

- gun_breech 25 sits solid at the rear bench. inventory 12 is a solid orange block on top at the rear,
  thicker than the hull 10. Check: rifle and small AT rounds at the rear top.
- body1 0.1 strip at the lower front (FRONT, BOTTOM) and 0.1 patches at the front upper corners; body3 and
  body6 0.1 in TOP. Check: a rifle round at the lower front.

### t20_fin

| Sheet   | Volume                       | Face   | Seen    | Expected | Source           | Sure   | Severity | Note  |
|---------|------------------------------|--------|---------|----------|------------------|--------|----------|-------|
| t20_fin | gun_breech, inventory, body# | as t20 | as t20  | as t20   | other sheet: t20 | likely | small    | S10,V |

- Sheet identical to t20; same 3 findings.

### type93scout

no findings

### universal_carrier

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| universal_carrier | inventory | left, right, rear, top | solid, 3 | inside, or locker | - | likely | small | S10 |
| universal_carrier | inbody1 | front, right, bottom | labelled, 2 | inside the hull | - | likely | small | S10 |
| universal_carrier | engine, gun_breech | all | 25 | not above hull 10 | - | likely | small | V |
| universal_carrier | body, body2, body3 | top, bottom, front | 0.1 | plate or open space | - | unsure | question | V |
| universal_carrier | body1 | top | 7, whole middle | open crew bay | - | unsure | question | V |

- The inventory box (green, 3 mm) is drawn solid at the rear in four views: outside the hull. inbody1 (2) is
  labelled from outside in FRONT, RIGHT and BOTTOM, so it pokes out at the front corner.
- engine and gun_breech read 25 from the tank_unarmed area values; gun_breech on an unarmed carrier, and
  both thicker than the 10 mm hull.
- TOP: body, body2, body3 read 0.1 over the front and driver area (open top: likely right), but BOTTOM also
  shows 0.1 strips along the sides, and FRONT and REAR show 0.1 strips at the top edge.
- TOP: body1 7 covers the whole middle as a lid over what should be the open crew bay. Check: a mortar round
  into the bay; it should reach the crew.

### universal_carrier_ptrs

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| universal_carrier_ptrs | (5) | as carrier | same | same | other sheet: universal_carrier | likely | small | S10, V |

- Same model and the same sheet as universal_carrier; the same 5 findings.

### wasp

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| wasp | engine, gun_breech | left, right, rear, top | solid, 25 | inside the hull | - | likely | small | S10 |
| wasp | engine, gun_breech | all | 25 | not above hull 10 | other sheet: universal_carrier | likely | small | V |
| wasp | body | top | 7, whole bay| open crew bay | other sheet: universal_carrier | unsure | question | V |

- engine and gun_breech are not in the interior table: they are outer volumes. The engine block (25) sticks
  out at the rear left in LEFT, RIGHT, REAR and TOP; gun_breech (25) shows in TOP over the left track.
  Check: a rifle round at the rear; it should not stop on 25 mm.
- TOP: body 7 covers the whole crew bay as a lid, as on universal_carrier.

### zgkw303f

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| zgkw303f | gun, turret | front, sides, rear | gap ~0.5 m | gun on its mount | - | likely | small | G S8 |
| zgkw303f | body# | all | 20 all round | front thickest, floor thinner | - | unsure | question | V |
| zgkw303f | (table), engine | - | no interior table; engine 15 outer | interior parts | - | likely | small | M |
| zgkw303f | inventory | left, right, rear | solid, 0.2 | inside the hull | - | likely | small | S10 |

- The gun box (5 mm, wide green slab over the rear) floats about 0.5 m above the small turret (15) with
  nothing between: raised, no ring. It also acts as a 5 mm roof over the rear. Check: HE from above.
- Every body face reads 20, floor and roof included; the engine reads 15, below the body front.
- No INTERIOR PARTS table. inventory (0.2) is drawn solid on both sides and the rear: outside the hull.

## Patterns across units

1. Tracks read 20 mm everywhere and on most tracked sheets are full-height boxes that cover the whole lower
   hull side (sdkfz301wanze, steyr_rso, t20, t20_fin, universal_carrier, universal_carrier_ptrs, wasp,
   sdkfz7, sdkfz250 family, zgkw303f). Mod-wide value, reported once here; on soft vehicles it makes the
   lower side the thickest face.
2. tank_unarmed damage boxes on unarmed vehicles: gun_breech 25 mm (and engine 25) drawn from outside on
   steyr_rso, t20, t20_fin, universal_carrier, universal_carrier_ptrs, wasp, sdkfz301wanze. Same source
   (tank_unarmed.ext area values), so one fix may cover all.
3. Small boxes outside the hull (S10): inventory on sdkfz8, t20, universal_carrier(_ptrs), zgkw303f;
   inbody on the sdkfz251 family; inbody1 on the carriers; plate_mantlet on staghound(_e1).
4. No INTERIOR PARTS table and the engine as an outer volume: sdkfz234_ger2, staghound, staghound_e1,
   staghound_mk3, zgkw303f (wasp has a table but engine and gun_breech outside it).
5. Turret seat: none of the 29 has a turret ring volume. The three Staghounds show an open wedge under the
   turret rear; sdkfz4 and zgkw303f have a launcher or gun box floating over a small pedestal.
6. Floors equal to the sides: sdkfz234 family (8) and sdkfz250 family (8), against 4 on sdkfz251.
7. 0.1 mm strips on outer edges of thin hulls: sdkfz251 family, t20, universal_carrier, sdkfz301wanze.
8. Identical sheets: the five sdkfz251_1 variants, t20 / t20_fin, universal_carrier / _ptrs,
   sdkfz250_1 / _single. One check covers each group.

## Not covered by the guide

- Wheel volume names with a "_volume" suffix (sdkfz7): the guide covers swapped names and typos, not
  suffixes that may stop name-matched rules.
- A canvas cover named "shield" (steyr_rso): the guide does not say whether names alone drive skirt rules.
- Big flat launcher or rail boxes acting as a roof (staghound_e1 gun2, zgkw303f gun): part 6 covers
  oversized parts, but not the case where a weapon box becomes the effective roof plate.
- Faces hidden in every view (staghound_mk3 turret 50.8) cannot be judged without the .json files.

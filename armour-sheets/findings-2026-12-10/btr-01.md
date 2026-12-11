# Armour sheet findings: btr-01

List: btr-01 (E:\arsenal-tmp\wave27\R\lists\btr-01.txt)
Sheets looked at: 29 of 29 (all opened, none missing)
Date: 2026-12-10
Reviewer: review agent, wave 27 (read only; no game file, sheet, tool or note changed)

Sure = sure / likely / unsure. Severity = big / small / question. Source is always "sheet" (no thickness looked up).
Identical sheets (pixel compare of the six views): m3 = m3_single = m3_rus = m3_rus_single, m3_eng = m3_eng_single,
m3_usa = m3_usa_single (the three M3 pairs differ only in .inc file paths); mk2daimler = _43 = _lj;
ho-ha3mgun = ho-ha3mgun_single; m2halftrack = m4halftrack (different .mdl, same picture).

## Summary

| Unit                 | Turret gap        | Findings | Worst finding                                              |
|----------------------|-------------------|----------|------------------------------------------------------------|
| ab41                 | no gap            | 2        | hull reads 15 on front, sides and rear alike               |
| ba11                 | no gap            | 3        | hull 13 all round; 0.1 turret edge                         |
| ba64                 | no gap            | 1        | no gun volume                                              |
| csaba39m             | no gap            | 2        | engine strip sticks out of the rear                        |
| csaba40m             | no gap            | 2        | engine strip sticks out of the rear; no gun volume         |
| gun_carrier_3_inch   | no turret         | 5        | no gun, barrel or shield volume on a 3-inch gun carrier    |
| ha-to                | no turret         | 5        | turret box mid-hull away from the mortar                   |
| ho-ha3mgun           | no turret         | 3        | fuel and inbody boxes solid outside the hull               |
| ho-ha3mgun_single    | no turret         | 3        | same as ho-ha3mgun                                         |
| humber               | no gap            | 2        | interior engine 15 thicker than every hull plate           |
| lancia1ZM            | raised, no ring   | 4        | turret raised over the roof, open slot, no ring volume     |
| m16                  | no gap (open)     | 3        | 0.1 band across the full rear                              |
| m20                  | raised, no ring   | 1        | MG ring plate raised 0.3 m on a no-hit post                |
| m2halftrack          | no turret         | 3        | no interior parts at all (no engine, crew, fuel)           |
| m2halftrack_2        | no turret         | 3        | bay roof "shield" 0.3 mm; 0.1 front and rear faces         |
| m3                   | no turret         | 3        | roll 15 mm floats 0.4 m ahead of the hull                  |
| m3_eng               | no turret         | 3        | same as m3                                                 |
| m3_eng_single        | no turret         | 3        | same as m3                                                 |
| m3_rus               | no turret         | 3        | same as m3                                                 |
| m3_rus_single        | no turret         | 3        | same as m3                                                 |
| m3_single            | no turret         | 3        | same as m3                                                 |
| m3_usa               | no turret         | 3        | same as m3                                                 |
| m3_usa_single        | no turret         | 3        | same as m3                                                 |
| m3a1scout            | no turret         | 4        | fuel box 1 mm solid from above; 2 shields left, 1 right    |
| m4halftrack          | no turret         | 3        | no mortar volume; no interior parts                        |
| m8grayhound          | no gap            | 2        | open turret reads 6.4 from above (raised ring plate)       |
| mk2daimler           | no gap            | 3        | inturret and inbody solid outside                          |
| mk2daimler_43        | no gap            | 3        | same as mk2daimler                                         |
| mk2daimler_lj        | no gap            | 3        | same as mk2daimler                                         |

Turret gap count: ring volume 0, uncovered gap 0, raised with no ring 2 (lancia1ZM, m20), no gap 11, no turret 16.

## Findings per unit

Each block: table in the template shape, then one note line per row (what is wrong, what to check in game).

### ab41

| Sheet | Volume     | Face                 | Seen        | Expected          | Source | Sure   | Severity |
|-------|------------|----------------------|-------------|-------------------|--------|--------|----------|
| ab41  | body#      | FRONT, SIDES, REAR   | 15 all round| front > sides     | sheet  | likely | small    |
| ab41  | turret     | RIGHT SIDE, REAR     | 0.1         | turret figure     | sheet  | unsure | question |

1. Hull is 15 front, 15 sides, 15 rear (engine 10 and 15). Front no thicker than sides or rear. Game: shoot side and
   front with the same gun at the same range; both should not behave the same if the front is meant thicker.
2. "turret 0.1" labels on the turret floor or lower edge seen side-on. Likely turret floor (fine) but check a low
   side shot into the turret lower edge does not read 0.1.

### ba11

| Sheet | Volume      | Face                 | Seen        | Expected          | Source | Sure   | Severity |
|-------|-------------|----------------------|-------------|-------------------|--------|--------|----------|
| ba11  | body#       | FRONT, SIDES, REAR   | 13 all round| front > sides     | sheet  | likely | small    |
| ba11  | turret      | LEFT, RIGHT top edge | 0.1         | 6 (as TOP)        | sheet  | unsure | question |
| ba11  | wheellleft3 | name                 | 3 l's       | wheelleft3        | sheet  | sure   | small    |

1. Hull 13 on front, sides and rear alike; floor 6. Same check as ab41.
2. Turret top corner reads 0.1 in the side views while TOP shows turret 6; body4 0.1 is in TOP's "not labelled"
   line. Check a side shot at the turret top edge.
3. Name typo (known first-find). Check any script or damage scheme that names wheelleft3.
Also: mantlet 13 equals the turret; crew named in the def but not in the model.

### ba64

| Sheet | Volume | Face | Seen      | Expected       | Source | Sure   | Severity |
|-------|--------|------|-----------|----------------|--------|--------|----------|
| ba64  | gun    | all  | no volume | gun / MG body  | sheet  | unsure | question |

1. No gun volume on the turret MG. May be on purpose for an MG car. Open turret top 0.1 and hull values look fine.

### csaba39m

| Sheet    | Volume | Face             | Seen          | Expected       | Source | Sure   | Severity |
|----------|--------|------------------|---------------|----------------|--------|--------|----------|
| csaba39m | engine | REAR, BOTTOM     | 9, outside    | inside hull    | sheet  | likely | small    |
| csaba39m | turret | TOP              | roof 10       | roof < sides   | sheet  | unsure | question |

1. Engine is a thin solid 9 mm strip that sticks out behind the rear plate and shows from below. A rear shot meets
   the engine before the hull. Check a rear hit damages the engine without passing body first.
2. Turret roof 10 equals turret sides and rear (front 13). Roof normally thinner.

### csaba40m

| Sheet    | Volume | Face         | Seen       | Expected      | Source | Sure   | Severity |
|----------|--------|--------------|------------|---------------|--------|--------|----------|
| csaba40m | engine | REAR, BOTTOM | 9, outside | inside hull   | sheet  | likely | small    |
| csaba40m | gun    | all          | no volume  | as 39m (10)   | sheet  | unsure | question |

1. Same engine strip as csaba39m.
2. No gun volume; 39m has gun 10. Fine if 40m is the MG-only command car; else missing.

### gun_carrier_3_inch

| Sheet       | Volume     | Face            | Seen        | Expected        | Source | Sure   | Severity |
|-------------|------------|-----------------|-------------|-----------------|--------|--------|----------|
| gun_carrier | gun/shield | all             | no volume   | gun + shield    | sheet  | likely | big      |
| gun_carrier | gun_breech | TOP             | 25 solid    | interior only   | sheet  | likely | small    |
| gun_carrier | engine     | REAR, TOP, RIGHT| 25 outside  | inside, < hull? | sheet  | likely | small    |
| gun_carrier | body       | TOP, open bay   | 7           | 0.1             | sheet  | likely | small    |
| gun_carrier | body#      | FRONT, SIDES    | 10 all round| front > sides   | sheet  | unsure | question |

1. No gun, barrel or gun shield volume on a 3-inch gun carrier. Shots at the gun pass to the hull or meet nothing;
   the gun cannot be knocked out by a hit. Check in game: shoot the gun, see if it is ever damaged.
2. gun_breech (25) shows solid from above and is not in the INTERIOR PARTS table (S10). Known pattern: shares one
   box with turret_drive and transmission.
3. Engine 25 is an outer box at the rear, thicker than the 10 mm hull; a rear shot meets 25 mm engine first.
4. Open compartment reads body 7 from above instead of 0.1 (P11). Check a top hit (mortar, plane) into the bay.
5. Hull 10 front, sides, rear and floor alike.

### ha-to

| Sheet | Volume     | Face            | Seen          | Expected        | Source | Sure   | Severity |
|-------|------------|-----------------|---------------|-----------------|--------|--------|----------|
| ha-to | turret     | TOP, SIDES      | box mid-hull  | at the mortar   | sheet  | likely | small    |
| ha-to | gun        | REAR, SIDES     | breech behind | inside the hull | sheet  | likely | small    |
| ha-to | body1      | TOP, rear-left  | 0.1           | body figure     | sheet  | unsure | question |
| ha-to | ot_floor   | TOP             | 1 solid       | interior only   | sheet  | likely | small    |
| ha-to | body#      | FRONT, SIDES    | 12 all round  | front > sides   | sheet  | unsure | question |

1. "turret 10" box stands mid-hull, apart from the mortar (known first-find).
2. Mortar barrel (30 mm cylinder) breech end sticks out behind the rear plate (known first-find).
3. body1 face at the rear-left corner reads 0.1 from above.
4. ot_floor 1 mm shows over the bay from above and is not in the table: top shots read 1 mm.
5. Hull 12 all round. Legend also has a hidden engine 15 next to engine 8: two engine figures, check which applies.

### ho-ha3mgun and ho-ha3mgun_single (identical)

| Sheet     | Volume       | Face                    | Seen     | Expected      | Source | Sure   | Severity |
|-----------|--------------|-------------------------|----------|---------------|--------|--------|----------|
| ho-ha3mgun| fuel         | FRONT, REAR, TOP, BOTTOM| 1 solid  | interior only | sheet  | likely | big      |
| ho-ha3mgun| inbody       | TOP, RIGHT              | 2 solid  | interior only | sheet  | likely | small    |
| ho-ha3mgun| body1,2,5    | BOTTOM strips           | 0.1      | floor figure  | sheet  | likely | small    |

1. fuel (1 mm) is drawn solid from four sides: it pokes out of the skin, a shot can hit the fuel first (S10).
   Check a front or rear hit sets fire with no hull hit.
2. inbody (2 mm) shows solid outside; the table only lists inbody1 (S10).
3. 0.1 strips on the underside (P4; may be plane-group edges). Check a belly hit (mine) on those strips.
Also: no gun volumes for the three MGs (question); doors mix 6 and 8 mm.

### humber

| Sheet  | Volume | Face             | Seen         | Expected      | Source | Sure   | Severity |
|--------|--------|------------------|--------------|---------------|--------|--------|----------|
| humber | body1  | FRONT, SIDES     | 10 all round | front > sides | sheet  | likely | small    |
| humber | engine | interior         | 15           | < hull?       | sheet  | unsure | question |

1. Hull 10 front, sides and rear alike (roof 8, floor 4). Turret values (14/12/8) look sane.
2. Interior engine 15 is thicker than any hull plate. Check an engine hit after a side penetration.

### lancia1ZM

| Sheet     | Volume  | Face            | Seen             | Expected         | Source | Sure   | Severity |
|-----------|---------|-----------------|------------------|------------------|--------|--------|----------|
| lancia1ZM | turret  | all side views  | raised, gap      | seated or ring   | sheet  | likely | big      |
| lancia1ZM | gun     | all             | no volume        | gun / MG body    | sheet  | unsure | question |
| lancia1ZM | fuel    | BOTTOM, SIDES   | 2 solid outside  | interior only    | sheet  | likely | small    |
| lancia1ZM | detail1 | RIGHT SIDE      | 10, round part   | soft part, low   | sheet  | unsure | question |

1. Turret is a flat cylinder raised a few cm above the hull roof: a white slot shows in all four side views and no
   ring volume fills it. A level shot through the slot meets nothing. Check: shoot the turret base level from the
   side and see if it passes through.
2. No gun volume.
3. fuel (2 mm) solid under and outside the hull (S10).
4. detail1 (spare wheel?) carries a 10 mm plate figure (P13).
Also: hull 9 all round incl. floor; engine is an outer box; front wheels drawn as thin discs.

### m16

| Sheet | Volume | Face                | Seen          | Expected        | Source | Sure   | Severity |
|-------|--------|---------------------|---------------|-----------------|--------|--------|----------|
| m16   | body1  | REAR, TOP, BOTTOM   | 0.1 band      | 6.4             | sheet  | likely | small    |
| m16   | gun    | FRONT, TOP          | one 11 bar    | 4 barrels       | sheet  | likely | small    |
| m16   | bumper | FRONT               | 10            | 0 (as m2)       | sheet  | likely | small    |

1. A 0.1 band runs across the full rear width, upper and lower (P4; may be plane group). Check a rear hit there.
2. The quad mount gun is one 11 mm bar across the whole width standing for four barrels (S9 crude).
3. bumper 10, thicker than the 6.4 hull; m2halftrack bumper reads 0 (P13).
Quad mount "turret 6.4" box sits in the open bay with no ring: counted as open mount, no gap.

### m20

| Sheet | Volume   | Face            | Seen                | Expected        | Source | Sure   | Severity |
|-------|----------|-----------------|---------------------|-----------------|--------|--------|----------|
| m20   | turret1  | LEFT, RIGHT     | 6.4 plate, raised   | ring mount      | sheet  | unsure | question |

1. turret1 is a thin 6.4 ring plate raised about 0.3 m above the hull on a no-hit hole_tur, no ring volume. For an
   open MG ring this may be right, but the plate reads 6.4 from above and below. Check a top shot into the bay.
Also: no gun (MG); crew named, not in the model; values otherwise look sane.

### m2halftrack

| Sheet       | Volume    | Face         | Seen          | Expected          | Source | Sure   | Severity |
|-------------|-----------|--------------|---------------|-------------------|--------|--------|----------|
| m2halftrack | (interior)| table        | none          | engine, crew...   | sheet  | likely | big      |
| m2halftrack | body2     | REAR, low    | 0.1 band      | 6.4               | sheet  | likely | small    |
| m2halftrack | inventory | TOP          | 2 solid       | interior only     | sheet  | unsure | small    |

1. No INTERIOR PARTS table at all: no engine, crew, inbody or fuel. The m3 sheets have one. Check the engine can be
   knocked out by a hit at all.
2. 0.1 band at the lower rear between the tracks (P4).
3. inventory 2 mm solid from above.
Also: body2 0.1 strip behind the cab (open cab, likely fine); bumper reads 0.

### m2halftrack_2

| Sheet         | Volume  | Face           | Seen          | Expected        | Source | Sure   | Severity |
|---------------|---------|----------------|---------------|-----------------|--------|--------|----------|
| m2halftrack_2 | shield  | TOP, BOTTOM    | 0.3 canvas box| name / place    | sheet  | unsure | question |
| m2halftrack_2 | body1/2 | FRONT, REAR    | 0.1           | 6.4             | sheet  | likely | small    |
| m2halftrack_2 | interior| table          | inventory only| engine, crew... | sheet  | likely | small    |

1. Bay covered by a box named "shield" at 0.3 mm (canvas top?), also seen from below. Name and use look off.
2. body1 0.1 in FRONT; body2 0.1 rear band (P4).
3. Interior table has only inventory; no engine, crew or ot_floor (m2halftrack has ot_floor).

### m3 family: m3, m3_single, m3_rus, m3_rus_single, m3_eng, m3_eng_single, m3_usa, m3_usa_single (identical)

| Sheet | Volume     | Face            | Seen             | Expected         | Source | Sure   | Severity |
|-------|------------|-----------------|------------------|------------------|--------|--------|----------|
| m3 x8 | roll       | LEFT, RIGHT, TOP| 15, floats ahead | at bumper, soft  | sheet  | likely | small    |
| m3 x8 | body1      | REAR, BOTTOM    | 0.1 band         | 6.4              | sheet  | likely | small    |
| m3 x8 | inventory# | interior        | 5 on one side    | ?                | sheet  | unsure | question |

1. roll (front roller) reads 15 mm and floats about 0.4 m ahead of the hull with a white gap (S3 + P13; known 15).
   Check the roller position on the model and whether a front shot hits it first.
2. 0.1 band at the lower rear, also body1 0.1 in BOTTOM and body2/body5 0.1 in TOP over the open bay (bay fine).
3. inventory 5 mm left only, inventory1 5 mm right only, 0.1 elsewhere: odd figures for a stowage box.
Also: floor 6.4 (known); no bumper volume unlike m2; the 8 sheets are identical, which looks fine.

### m3a1scout

| Sheet     | Volume       | Face          | Seen            | Expected        | Source | Sure   | Severity |
|-----------|--------------|---------------|-----------------|-----------------|--------|--------|----------|
| m3a1scout | fuel         | TOP           | 1 solid         | interior only   | sheet  | likely | small    |
| m3a1scout | shieldl#/r#  | sides         | l1,l2 / r3      | equal count     | sheet  | unsure | question |
| m3a1scout | body#,engine | FRONT, SIDES  | 6.4 all round   | front > sides   | sheet  | unsure | question |
| m3a1scout | body2        | TOP, open bay | 6.4 floor seen  | 0.1 / thin floor| sheet  | unsure | question |

1. fuel (1 mm, legend with ot_floor) is drawn solid blue in TOP and is not in the INTERIOR PARTS table (S10).
2. Shields: shieldl1 and shieldl2 on the left, only shieldr3 on the right (known first-find); numbering skips r1, r2.
3. Hull, doors and engine read 6.4 on every face; front plate no thicker than sides. Shields 12.
4. Open bay: from above a shot meets the body2 floor at 6.4, same as the sides; floor not thinner.
Also: window1 and window2 read 0 (windscreen, likely fine); ram is no hit (fine).

### m4halftrack

| Sheet       | Volume    | Face       | Seen       | Expected         | Source | Sure   | Severity |
|-------------|-----------|------------|------------|------------------|--------|--------|----------|
| m4halftrack | gun       | all        | no volume  | mortar volume    | sheet  | unsure | question |
| m4halftrack | (interior)| table      | none       | engine, crew...  | sheet  | likely | big      |
| m4halftrack | body2     | REAR, low  | 0.1 band   | 6.4              | sheet  | likely | small    |

1. Picture is the same as m2halftrack (m4.mdl): no mortar or gun volume for a mortar carrier.
2. Same missing interior table as m2halftrack.
3. Same 0.1 rear band.

### m8grayhound

| Sheet       | Volume  | Face             | Seen           | Expected         | Source | Sure   | Severity |
|-------------|---------|------------------|----------------|------------------|--------|--------|----------|
| m8grayhound | turret1 | TOP              | 6.4 over open  | 0.1 open top     | sheet  | likely | small    |
| m8grayhound | turret  | FRONT,SIDES,REAR | 19.1 all round | front > sides    | sheet  | unsure | question |

1. A 6.4 ring plate (turret1) sits raised above the open turret and covers it from above, so the open turret reads
   6.4 from the top, not 0.1 (P11). Check a top hit (mortar, grenade) into the turret.
2. Turret 19.1 on front, sides and rear alike. Mantlet 25.4, hull values look sane.
Turret itself sits flush on the hull: counted as no gap.

### mk2daimler, mk2daimler_43, mk2daimler_lj (identical)

| Sheet      | Volume          | Face                  | Seen         | Expected       | Source | Sure   | Severity |
|------------|-----------------|-----------------------|--------------|----------------|--------|--------|----------|
| mk2daimler | inturret,inbody | LEFT, TOP, FRONT, RGT | 2 solid      | interior only  | sheet  | likely | small    |
| mk2daimler | body#           | FRONT, SIDES, REAR    | 14 all round | front > sides  | sheet  | likely | small    |
| mk2daimler | detail1         | SIDE                  | 6, cylinder  | soft part, low | sheet  | unsure | question |

1. inturret and inbody (2 mm) show solid outside and are not in the INTERIOR PARTS table (S10). A shot can meet the
   crew box first. Check a side hit kills crew with no hull hit.
2. Hull 14 front, sides and rear alike; roof and floor 8. Turret 16/14/10/4 looks sane.
3. detail1 big cylinder on the side (spare wheel?) at 6 mm (P13).
Also: _43 and _lj are pixel-identical to the base; fine if the marks share armour.

## Patterns across units

- Armoured cars read the same figure on front, sides and rear: ab41 15, ba11 13, humber 10, lancia 9,
  mk2daimler 14, gun carrier 10, ha-to 12, m3a1scout 6.4. Looks like one value per hull, not per face.
- Interior boxes drawn solid outside the skin (S10): fuel (ho-ha, lancia, m3a1scout), inbody/inturret (ho-ha,
  mk2daimler), gun_breech (gun carrier), ot_floor (ha-to), inventory (m2halftrack).
- 0.1 bands on outer faces of the US halftracks (m2, m2_2, m3 x8, m4, m16): lower rear band on every one; likely a
  plane-group effect of one shared hull model. One fix may cover all.
- Soft parts with plate figures: m16 bumper 10, m3 roll 15, spare wheels on lancia (10) and mk2daimler (6),
  gun carrier engine 25 outside.
- Wheels read 2 mm on most cars against the 0.5 norm (mild, mod-wide); halftrack tracks 20 (known, mod-wide).
- Open tops covered by a raised plate (m8 turret1, m20 turret1, m2_2 "shield") so the top reads above 0.1.
- Engines as outer boxes at the rear (csaba, gun carrier, lancia, ab41): rear shots meet engine before the hull.
- Missing weapon volumes: gun carrier (3-inch gun and shield), m4 (mortar), ba64, csaba40m, lancia, ho-ha, m20.
- crew named in the def but not in the model on ba11, ba64, m20, m8: crew cannot be hit by volume.

## Not covered by the guide

- Variants that are pixel-identical (m3 x8, mk2daimler x3, ho-ha x2, m2 = m4): the guide does not say whether a
  later mark should differ; listed as question only.
- A halftrack with no INTERIOR PARTS table at all (m2halftrack, m4halftrack) is not a named pattern.
- Two engine figures in one legend (ha-to 8 and hidden 15).

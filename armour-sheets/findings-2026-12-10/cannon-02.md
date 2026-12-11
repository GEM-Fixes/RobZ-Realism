# Armour sheet findings: cannon-02

List:            cannon-02 (E:\arsenal-tmp\wave27\R\lists\cannon-02.txt)
Sheets checked:  32 of 32, all opened and read (current/cannon/, drawn 2026-12-09)
Date:            2026-12-10
Reviewer:        review agent, wave 27
Rules:           review only; nothing changed; no thickness looked up; values judged against the sheet,
                 sister sheets in this list and the guide's rough figures only.

Sure = sure / likely / unsure. Severity = big / small / question (as the guide uses them).
Source column: "sheet" = seen on the sheet; "sister" = compared with a sister sheet in this list;
"guide" = the rough figure in review-guide part 3; "first-find" = already listed in first-finds.md.

## Summary

None of these 32 units is a turreted tank. Karlthor has a turret that sits flush on its hull (no gap).
All others are gun carriages, mounts or launchers: "no turret" (their "turret" volume is a cradle or pedestal).

| Unit               | Turret gap | Findings | Worst finding in a few words                                  |
|--------------------|------------|----------|---------------------------------------------------------------|
| bs3_guard          | no turret  | 1        | gun2 (cradle cylinder) at the 44 mm barrel figure             |
| cannone7527        | no turret  | 2        | wheels 1 mm, unlike the rest of the list                      |
| cannone9053        | no turret  | 3        | no shield volume; pedestal one tall solid box                 |
| d1                 | no turret  | 0        | no findings                                                   |
| degtyarev_stan     | no turret  | 1        | MG itself has no volume                                       |
| degtyarev_stan_fix | no turret  | 2        | no shield, base copy has a 6 mm shield                        |
| dshk_stan          | no turret  | 2        | MG has no volume; shield 4 against 8 on dshk_stank            |
| dshk_stank         | no turret  | 2        | barrel volume named "barrel", not "gun"                       |
| dshk_zenit         | no turret  | 3        | no MG volume; tripod legs 7 mm                                |
| elite_resita       | no turret  | 1        | wheels 0.5 against 4 on other guns                            |
| flak18             | no turret  | 3        | shield_front a deep solid wedge; bogies huge solid boxes      |
| flak18a            | no turret  | 3        | wedge shield; wheels float with no outrigger arms             |
| flak36a            | no turret  | 3        | same as flak18a                                               |
| flak36a_fin        | no turret  | 3        | same as flak18a                                               |
| flak36a_vet        | no turret  | 3        | same as flak18a                                               |
| flak37             | no turret  | 3        | same as flak18                                                |
| flak38             | no turret  | 3        | guns and shields face the rear; shield sides swapped          |
| flak38_wheeled     | no turret  | 3        | shield_left / shield_right swapped                            |
| flak41             | no turret  | 2        | wedge shield; gun drawn at about 45 degrees at rest           |
| k18                | no turret  | 2        | "turret" a 3.9 x 2.3 m 7 mm wall; no carriage, wheels, trails |
| k61                | no turret  | 1        | wheel names swapped left/right                                |
| k61_fix            | no turret  | 1        | wheel names swapped left/right                                |
| karlthor           | no gap     | 3        | gun 192 mm on all faces; floating solid inventory box         |
| land_mattress      | no turret  | 1        | trails body1/body2 at 10 mm                                   |
| lefh18             | no turret  | 1        | gun1 to gun3 (cradle cylinders) at the 34 mm barrel figure    |
| lefh18_ger2        | no turret  | 1        | same as lefh18                                                |
| longtom_155mm      | no turret  | 2        | limber floats between open trails (mixed travel/firing pose)  |
| longtom_155mm_vet  | no turret  | 2        | same as longtom_155mm                                         |
| m114               | no turret  | 1        | visor switched off in the model                               |
| m114_vet           | no turret  | 1        | same as m114                                                  |
| m115               | no turret  | 2        | same layout fault as longtom_155mm                            |
| m115_vet           | no turret  | 2        | same as m115                                                  |

Turret gap counts: ring volume 0, uncovered gap 0, raised with no ring 0, no gap 1 (karlthor), no turret 31.

## Findings per unit

Not repeated per unit: the shared pattern trails 7 / wheels 4 / body 10 on soft parts (first-finds, P13). It
applies to every towed gun here; only departures from it are listed.

### bs3_guard

| Volume | Face      | Seen  | Expected       | Source | Sure   | Severity | Note                          |
|--------|-----------|-------|----------------|--------|--------|----------|-------------------------------|
| gun2   | all views | 44 mm | soft (5-10)?   | sheet  | unsure | question | cylinder under the barrel     |

1. gun2 is a second long cylinder below the barrel (recuperator or cradle by its place). It reads 44 mm, the
   same barrel-wall figure as gun. A shot from below or the side meets 44 mm on a recoil cylinder.
   Check: is gun2 meant to share the barrel figure? In game, shoot the lower barrel from the side with a small
   gun and see whether it stops at gun2.

### cannone7527

| Volume  | Face      | Seen  | Expected        | Source        | Sure   | Severity | Note                     |
|---------|-----------|-------|-----------------|---------------|--------|----------|--------------------------|
| wheel*  | all views | 1 mm  | 4 (or 0.5)      | sister, guide | likely | question | third wheel figure       |
| body    | all views | 10 mm | 7 (trail)       | guide         | unsure | small    | box trail named body     |

1. Wheels read 1 mm. Other towed guns in this list use 4 or 0.5; 1 is a third figure seen nowhere else.
   Check: wheel value in the def; decide one wheel figure for the family.
2. The single box trail is the volume "body" at 10 mm, so the trail reads 10 against 7 on split trails.
   Check: whether the trail should be its own stand volume at 7.

### cannone9053

| Volume       | Face      | Seen      | Expected    | Source | Sure   | Severity | Note                       |
|--------------|-----------|-----------|-------------|--------|--------|----------|----------------------------|
| (shield)     | -         | none      | shield?     | sheet  | unsure | question | no shield volume           |
| turret       | all views | 7 mm      | -           | sheet  | likely | question | pedestal one 1.5 m box     |
| body3, body4 | all views | 10 mm     | 7 or less   | sheet  | likely | small    | bogies as solid boxes      |

1. No shield volume. Check whether the real gun carried a shield; if the model shows one, it cannot be hit.
2. The turret (pedestal) is one solid box about 1.5 m high and 0.9 m long (S9 crude). Shots that should pass
   beside a slim pedestal stop on 7 mm.
3. The bogies body3 and body4 are solid triangle and box shapes at 10 mm; they block shots at ground level
   across their whole outline. Wheels on them 0.5.
   Check in game: low shots across the bogies; HE near the pedestal.

### d1

no findings (shield 10, gun 52, gun_rot cradle 7, body 10, wheels 4, trails 7: the shared pattern only)

### degtyarev_stan

| Volume | Face | Seen | Expected | Source | Sure   | Severity | Note                    |
|--------|------|------|----------|--------|--------|----------|-------------------------|
| (gun)  | -    | none | gun vol. | sheet  | likely | question | MG itself cannot be hit |

1. No gun or barrel volume (S6). Shield 6, legs body1-3 at 3, body 3. A shot at the gun meets nothing, so the
   MG cannot be knocked out by a hit. Check: whether other MG mounts in the mod carry a gun volume; shoot the
   MG in game and see whether it takes damage.

### degtyarev_stan_fix

| Volume   | Face | Seen | Expected  | Source | Sure   | Severity | Note                        |
|----------|------|------|-----------|--------|--------|----------|-----------------------------|
| (shield) | -    | none | 6 mm      | sister | likely | question | base copy has a 6 mm shield |
| (gun)    | -    | none | gun vol.  | sheet  | likely | question | as degtyarev_stan           |

1. The _fix copy has no shield while degtyarev_stan has one at 6 mm. Only 5 volumes against 6.
   Check: whether the fixed (emplaced) version is meant to lose its shield, or the model lost it.
2. No gun volume, as on the base copy.

### dshk_stan

| Volume | Face      | Seen   | Expected   | Source | Sure   | Severity | Note                        |
|--------|-----------|--------|------------|--------|--------|----------|-----------------------------|
| (gun)  | -         | none   | gun vol.   | sheet  | likely | question | MG cannot be hit (S6)       |
| shield | all views | 4 mm   | 8 mm       | sister | unsure | question | dshk_stank shield reads 8   |

1. No gun or barrel volume. Check as degtyarev_stan.
2. Same DShK wheeled mount as dshk_stank, yet shield 4 against 8 and wheels 0.5 against 3. Left and right
   variants of one mount should match unless the shield differs in the model.
   Check: both defs side by side.

### dshk_stank

| Volume | Face      | Seen  | Expected | Source | Sure   | Severity | Note                            |
|--------|-----------|-------|----------|--------|--------|----------|---------------------------------|
| barrel | all views | 11 mm | name gun | sheet  | unsure | question | "barrel" not tested as gun      |
| wheel* | all views | 3 mm  | 0.5 / 4  | sister | unsure | question | differs from dshk_stan (0.5)    |

1. The barrel volume is named "barrel". Scripts test "gun" by name and the gun* class covers gun#; "barrel"
   may get neither the gun damage scripts nor the gun class value. Check: hit the barrel in game and see
   whether the MG is damaged; read the interaction script for "barrel".
2. Wheels 3, a figure used nowhere else in the list; see dshk_stan.

### dshk_zenit

| Volume    | Face      | Seen | Expected   | Source | Sure   | Severity | Note                        |
|-----------|-----------|------|------------|--------|--------|----------|-----------------------------|
| (gun)     | -         | none | gun vol.   | sheet  | likely | question | MG cannot be hit            |
| stan1-3   | all views | 7 mm | 5 or less  | guide  | likely | small    | tripod legs at trail value  |
| body      | side      | 3 mm | -          | sheet  | unsure | small    | floats a few cm above legs  |

1. No gun volume (S6); also no shield, which may be right for an AA tripod.
2. Tripod legs stan1 to stan3 read 7 mm; the guide gives 5 mm or less for MG mount legs.
3. The body box sits a few cm above the apex of the legs (S3, small). Check in the model viewer.

### elite_resita

| Volume | Face      | Seen   | Expected | Source | Sure   | Severity | Note                       |
|--------|-----------|--------|----------|--------|--------|----------|----------------------------|
| wheel* | all views | 0.5 mm | 4        | sister | unsure | small    | wheel figure split in list |

1. Wheels 0.5 against 4 on bs3, d1, lefh18, k61. Six shield parts at 6, gun 33: fine to the eye.
   Check: one wheel figure for towed guns (see patterns).

### flak18 and flak37 (same model flak18.mdl, identical sheets)

| Volume       | Face        | Seen  | Expected     | Source       | Sure   | Severity | Note                       |
|--------------|-------------|-------|--------------|--------------|--------|----------|----------------------------|
| shield_front | LEFT, RIGHT | 10 mm | thin plate   | sheet        | likely | question | wedge 0.5 m deep at base   |
| shield_front | name        | -     | shield       | guide part 5 | unsure | question | truck canvas name          |
| body3, body4 | all views   | 10 mm | -            | sheet        | likely | small    | 1.3 x 2.6 m solid bogies   |

1. The shield is a solid triangular wedge in side view, about 0.5 m thick at the base, not a plate (S9).
   A shot from the side or above meets shield faces across a deep block where a real shield is a thin sheet.
   Check: side shots at the gun crew position; does the wedge stop them?
2. The name shield_front is listed in guide part 5 as a truck canvas cover name. Check whether the gun shield
   scripts and class value apply to it on a gun.
3. The bogies body3 and body4 are large solid 10 mm boxes (S9 crude); they block all low shots across 2.6 m.
   Turret pedestal 7 also a large box; gun 39, wheels 0.5.

### flak18a, flak36a, flak36a_fin, flak36a_vet (same model flak36a.mdl, identical sheets)

| Volume       | Face        | Seen   | Expected   | Source | Sure   | Severity | Note                        |
|--------------|-------------|--------|------------|--------|--------|----------|-----------------------------|
| shield_front | LEFT, RIGHT | 10 mm  | thin plate | sheet  | likely | question | same wedge as flak18        |
| wheel*       | TOP         | 0.5 mm | -          | sheet  | unsure | question | wheels float, no arms       |
| i1 inventory | all         | 0 mm   | 0.2-5?     | sheet  | unsure | question | 0 on every face (INDEX)     |

1. Same wedge shield as flak18 (see there).
2. The four wheel boxes stand apart from the round platform (body2) at the corners with no outrigger arm
   volumes between (S3/S6). Shots between platform and wheel meet nothing where the arms are.
3. Inventory i1 reads 0 on every face. Interior part, so it may be intended; other guns give 0.2 to 5.

### flak38

| Volume                   | Face      | Seen        | Expected     | Source     | Sure | Severity | Note           |
|--------------------------|-----------|-------------|--------------|------------|------|----------|----------------|
| gun1-4, shield_*         | TOP, side | to the rear | to the front | first-find | sure | big      | S1 turned      |
| shield_left/shield_right | TOP       | swapped     | -            | first-find | sure | question | S7 mirror      |
| gun1-4                   | all views | 7 mm        | 10 mm        | sister     | unsure | small  | wheeled has 10 |

1. Confirmed: the four guns gun1 to gun4 and both shields point to the rear, and shield_left sits on the
   right. Front shots meet the gun body first; rear shots meet the shields. Check in game which way the
   shields face against a frontal shot.
2. The four-barrel model (Flakvierling-like) also confirmed from first-finds.
3. The 2 cm barrels read 7 here and 10 on flak38_wheeled: one weapon, two figures.

### flak38_wheeled

| Volume                   | Face      | Seen    | Expected  | Source     | Sure   | Severity | Note                   |
|--------------------------|-----------|---------|-----------|------------|--------|----------|------------------------|
| shield_left/shield_right | FRONT     | swapped | -         | first-find | likely | question | S7 mirror              |
| body                     | all views | 10 mm   | soft      | sheet      | unsure | small    | trailer as hull volume |
| turret_repair            | all views | 7 mm    | -         | sheet      | unsure | small    | big box                |

1. Confirmed: in FRONT (picture left = tank right) shield_left is drawn on picture left, so the names are
   swapped. Shields 4.5, gun 10.
2. The trailer/platform is one large hull-like body at 10 mm; turret_repair is a big 7 mm box. Wheels 0.5.

### flak41

| Volume       | Face        | Seen   | Expected   | Source | Sure   | Severity | Note                       |
|--------------|-------------|--------|------------|--------|--------|----------|----------------------------|
| shield_front | LEFT, RIGHT | 10 mm  | thin plate | sheet  | likely | question | same wedge as flak18       |
| gun          | LEFT, RIGHT | 39 mm  | level      | sheet  | unsure | question | about 45 deg at rest       |

1. Same wedge shield as the 88 mm family.
2. The gun is drawn elevated about 45 degrees in the rest pose (volumes span 5.1 m high). The sheet shows only
   5 volumes and no wheels (deployed). Check whether the game aims from this pose (barrel hit area differs).

### k18

| Volume  | Face      | Seen | Expected       | Source | Sure   | Severity | Note                          |
|---------|-----------|------|----------------|--------|--------|----------|-------------------------------|
| turret  | FRONT     | 7 mm | small cradle   | sheet  | likely | big      | 3.9 m wide x 2.3 m high slab  |
| (many)  | -         | none | carriage parts | sheet  | likely | big      | no body, wheels, trails       |

1. "turret" is a vertical slab about 3.9 m wide, 2.3 m high and 0.3 m deep. In FRONT it is a 4 m wide 7 mm
   wall; no part of a K18 is that wide (S8 oversize, S9). It stops every frontal shot across the whole front.
2. Only 4 volumes: turret, turret1 (a 1.9 m box behind), gun_rot 7, gun 59. No body, no wheels, no trails,
   no shield (S6). Shots at the carriage meet the slab or nothing.
   Check: the model's volume list; in game, frontal shots well left and right of the gun.

### k61 and k61_fix (identical figures)

| Volume                    | Face | Seen    | Expected | Source | Sure   | Severity | Note      |
|---------------------------|------|---------|----------|--------|--------|----------|-----------|
| wheelr1-2 / wheell1-2     | TOP  | swapped | -        | sheet  | likely | small    | name only |

1. In TOP (tank left side up) wheelr1 and wheelr2 sit on the left and wheell1/wheell2 on the right. Names
   swapped (like cannon/vickers in first-finds). Matters only if a script reads side from the name.
   k61_fix lists "+8 names of shared property files" against +4 on k61 (curiosity, not a finding).

### karlthor

| Volume       | Face      | Seen   | Expected      | Source     | Sure   | Severity | Note                        |
|--------------|-----------|--------|---------------|------------|--------|----------|-----------------------------|
| gun          | all views | 192 mm | about 50-65?  | sister     | likely | big      | far above every other gun   |
| inventory    | REAR, TOP | 8 mm   | interior      | first-find | sure   | big      | floats 0.4 m, solid, S3/S10 |
| turret       | all views | 30 mm  | <= body?      | sheet      | unsure | question | body only 15                |

1. gun reads 192 mm on all faces. The 155 mm guns in this list read 53 to 65; 192 is thicker than most tank
   plates and makes the barrel nearly immune. Looks like a typing slip or a calibre-scaled figure gone too far.
   Check: the def value; a hit on the barrel with a heavy AT gun.
2. Confirmed: the inventory box floats about 0.4 m above the rear deck, is drawn solid and is missing from the
   INTERIOR table, so it can be hit from outside.
3. Turret 30 against body 15 and tracks 30: the turret is twice the hull. May be right for a mortar carrier,
   but feels off. Turret sits flush on the hull: no gap. 0 mm parts (internal_components, turret_drive,
   vertical_drive, transmission) are normal.

### land_mattress

| Volume       | Face      | Seen  | Expected | Source | Sure   | Severity | Note             |
|--------------|-----------|-------|----------|--------|--------|----------|------------------|
| body1, body2 | all views | 10 mm | 7        | guide  | unsure | small    | trails at body   |

1. The trail legs are body1/body2 at 10 against the 7 norm. gun 2 (launcher frame), turret 7 (interior),
   turret_repair 7, wheels 0.5: fine to the eye.

### lefh18 and lefh18_ger2 (identical)

| Volume      | Face      | Seen  | Expected     | Source | Sure   | Severity | Note                       |
|-------------|-----------|-------|--------------|--------|--------|----------|----------------------------|
| gun1-gun3   | all views | 34 mm | soft (5-10)? | sheet  | unsure | question | cradle/recoil cylinders    |

1. gun, gun1, gun2 and gun3 all read 34 mm. Three of them are cradle and recuperator cylinders by their place,
   so all of them stop shots like the barrel. Same question as bs3_guard gun2.

### longtom_155mm and longtom_155mm_vet (identical, 155mm_longtom.mdl)

| Volume                     | Face | Seen     | Expected      | Source | Sure   | Severity | Note                   |
|----------------------------|------|----------|---------------|--------|--------|----------|------------------------|
| pivot_back, wheel*3        | TOP  | floating | -             | sheet  | likely | question | limber between trails  |
| i1 inventory               | all  | 0 mm     | 0.2-5?        | sheet  | unsure | question | 0 on every face        |

1. The trails are spread open (firing pose), yet the rear limber pivot_back (7) with wheelleft3/wheelright3
   (0.5) sits between the trail ends, joined to nothing in plan (S3; travel and firing pose mixed). A shot
   between trails meets the limber.
2. Inventory 0 on every face (INDEX); interior part, may be intended. No shield (may be right).

### m114 and m114_vet (identical)

| Volume | Face | Seen          | Expected | Source | Sure   | Severity | Note                     |
|--------|------|---------------|----------|--------|--------|----------|--------------------------|
| visor  | -    | switched off  | -        | sheet  | unsure | question | bone line 150, not drawn |

1. The sheet says "switched off in the model: visor (bone line 150)". If the visor is a shield part it cannot
   be hit. Check what the visor is in the model. Otherwise shields 5 (left/right on the right sides), gun 50,
   body 10, trails 7, wheels 0.5: fine to the eye.

### m115 and m115_vet (identical, m115.mdl)

| Volume              | Face | Seen     | Expected | Source | Sure   | Severity | Note                  |
|---------------------|------|----------|----------|--------|--------|----------|-----------------------|
| pivot_back, wheel*3 | TOP  | floating | -        | sheet  | likely | question | as longtom            |
| i1 inventory        | all  | 0 mm     | 0.2-5?   | sheet  | unsure | question | 0 on every face       |

1. Same layout as longtom_155mm: open trails with the limber between them. gun 65 against longtom 53, which
   suits the bigger calibre.

## Patterns across units

- Wheel figure is not one rule: 4 (bs3, d1, lefh18, k61), 0.5 (elite_resita, cannone9053, flak family,
  longtom, m114, m115), 1 (cannone7527), 3 (dshk_stank).
- MG mounts with no gun volume: degtyarev_stan, degtyarev_stan_fix, dshk_stan, dshk_zenit. dshk_stank has one
  but names it "barrel".
- Sister copies that differ: dshk_stan / dshk_stank (shield 4 against 8, wheels 0.5 against 3);
  degtyarev_stan / _fix (shield present / missing); flak38 / flak38_wheeled (2 cm barrel 7 against 10).
- 88 mm family (flak18, flak37, flak18a, flak36a*, flak41): the shield is a deep wedge named shield_front.
- Cradle and recoil cylinders named gun# carry the barrel-wall figure (bs3_guard gun2, lefh18 gun1-3).
- Trails modelled as body volumes at 10 instead of stand volumes at 7 (cannone7527, land_mattress).
- Inventory 0 on every face on flak36a family, longtom and m115 (interior, likely harmless).
- Left/right swaps: flak38, flak38_wheeled (shields), k61 (wheel names).
- Big crude boxes for pedestals and bogies (cannone9053, flak18/37, k18).

## Not covered by the guide

- How to fill the turret-gap column for towed guns and mounts (used "no turret" for cradle volumes).
- A volume named "barrel" rather than gun: whether scripts and class values reach it.
- shield_front used as a gun shield name on AA guns (guide lists it as a truck cover name).
- Mixed poses: trails open while the limber is drawn; gun drawn elevated at rest (flak41).
- Whether cradle/recuperator cylinders should carry the barrel figure.

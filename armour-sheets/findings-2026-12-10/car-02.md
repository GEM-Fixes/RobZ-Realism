# Armour sheet findings: car-02

List: car-02 (E:\arsenal-tmp\wave27\R\lists\car-02.txt)
Sheets looked at: 28 of 28 (all opened)
Date: 2026-12-10
Reviewer: review agent, read-only. Nothing was changed. No thickness was looked up; values are judged against
the guide norms, the sheet itself and sister vehicles in this list.

Sure = sure / likely / unsure. Severity = big / small / question.

## Summary

None of the 28 units is a turreted armoured vehicle. fiataa35, gazaaa4m and isuzutx40_aa carry an open AA mount
on the truck bed (turret/gun_rot volumes 2 to 6 mm); there is no ring and none is expected, so they count as
"no turret" for the gap question.

| Unit           | Turret gap | Findings | Worst finding                                                  |
|----------------|------------|----------|----------------------------------------------------------------|
| fiat626_art    | no turret  | 0        | -                                                              |
| fiat626_inf    | no turret  | 0        | -                                                              |
| fiataa35       | no turret  | 2        | no engine volume at all                                        |
| gaz67          | no turret  | 2        | body 4 / engine 6 / wheels 2, sister gaz67b reads 1.5/1.5/0.5  |
| gaz67b         | no turret  | 0        | -                                                              |
| gazaaa4m       | no turret  | 3        | inventory box seen solid in the open bed                       |
| gmc            | no turret  | 0        | -                                                              |
| gmc_art        | no turret  | 0        | -                                                              |
| gmc_cckw       | no turret  | 3        | same truck as gmc but body 4 / engine 6 / wheels 2             |
| gmc_eng        | no turret  | 1        | inventory 1 mm against 0.2 elsewhere                           |
| gmc_fuel       | no turret  | 2        | same truck as gmc but body 4 / engine 6 / wheels 2             |
| gmc_inf        | no turret  | 0        | -                                                              |
| guzzi-sa500    | no turret  | 2        | sidecar body but no sidecar wheel volume                       |
| hd             | no turret  | 2        | Harley def uses the BMW R12 model                              |
| horch          | no turret  | 2        | body 4 / engine 6 outer / wheels 2                             |
| isuzutx40      | no turret  | 0        | -                                                              |
| isuzutx40_aa   | no turret  | 2        | inventory box seen solid in the open bed                       |
| isuzutx40_eng  | no turret  | 1        | inventory 1 mm seen solid in the open bed                      |
| isuzutx40_inf  | no turret  | 0        | -                                                              |
| isuzutx40_mort | no turret  | 1        | inventory box seen solid in the open bed                       |
| isuzutx40art   | no turret  | 0        | -                                                              |
| k50_tractor    | no turret  | 3        | gun_breech 15 mm drawn outside on a tractor with no gun        |
| kfz15          | no turret  | 1        | body 4 / engine 6 / wheels 2, kfz15_gun reads 2/1.5/0.5        |
| kfz15_gun      | no turret  | 1        | no gun volume despite the name                                 |
| kubel          | no turret  | 2        | body 4 / wheels 2 / engine 6 outer, kubel_mgun reads 1.5/0.5   |
| kubel_mgun     | no turret  | 1        | no MG volume despite the name                                  |
| kubel_mgun_34  | no turret  | 1        | no MG volume despite the name                                  |
| m72            | no turret  | 1        | wheels 2 against the 0.5 norm                                  |

Total findings: 33.

## Background for the value findings

resource/properties/car.ext sets class areas (owner decision 59.1 b, tagged [I] there): body 4 (line 167),
engine 6 (193), wheels 2 (215), cabin 1.5 (237), body_back 2 (143), fuel 2 (278). Defs that write their own
"area" lines (for example gmc.def, kubel_mgun_34.def:99) read body 2 or 1.5, engine 1.5, wheels 0.5. Defs without
them fall back to 4 / 6 / 2. That splits this list into two families, sometimes for the same real vehicle.
The guide (part 3) says car body 3 mm or less, wheels 0.5. Which family is meant is a question for the owner.

## Per unit

### fiat626_art, fiat626_inf
no findings (canvas 0.3, see patterns)

### fiataa35

| Sheet         | Volume    | Face          | Seen        | Expected        | Source       | Sure   | Severity | Note |
|---------------|-----------|---------------|-------------|-----------------|--------------|--------|----------|------|
| car/fiataa35  | (engine)  | all           | no volume   | engine box      | sister trucks| likely | big      | A    |
| car/fiataa35  | inventory | FRONT, RIGHT  | 0.2, solid  | interior        | guide S10    | likely | small    | B    |

A: legend has no engine and there is no interior table. Every other truck here has one. Check in game: shoot the
   bonnet with an MG; the engine should take damage; if nothing happens the volume is missing.
B: thin plate on the front wall of the cargo box, seen from outside above the cab. Check: does a shot at the bed
   front hit "inventory" first.

### gaz67

| Sheet      | Volume      | Face  | Seen          | Expected           | Source        | Sure   | Severity | Note |
|------------|-------------|-------|---------------|--------------------|---------------|--------|----------|------|
| car/gaz67  | body, body1 | all   | 4 mm          | 1.5 like gaz67b    | sister gaz67b | sure   | question | C    |
| car/gaz67  | engine      | outer | 6 mm hood box | interior 1.5       | sister gaz67b | likely | small    | D    |

C: same jeep; gaz67b reads body 1.5, wheels 0.5, engine 1.5 interior. gaz67 reads 4 / 2 / 6 (car.ext fallback).
   Check: rifle shots at both jeeps side by side; one stops rounds the other does not.
D: engine drawn as the outer bonnet at 6 mm, thicker than the body around it. Check: rifle at the bonnet.

### gaz67b
no findings

### gazaaa4m

| Sheet        | Volume    | Face           | Seen              | Expected      | Source    | Sure   | Severity | Note |
|--------------|-----------|----------------|-------------------|---------------|-----------|--------|----------|------|
| car/gazaaa4m | inventory | TOP,LEFT,RIGHT | 0.2, solid in bed | interior      | guide S10 | likely | small    | E    |
| car/gazaaa4m | shield    | all            | no hit, big box   | shield, none? | sheet     | unsure | question | F    |
| car/gazaaa4m | glass     | -              | listed interior   | outer 0.1     | sister    | unsure | question | G    |

E: box seen from above in the open bed and as strips under the bed from the sides. Check: shot into the bed.
F: a large grey box round the quad Maxim mount reads "no hit". If the mount has a shield it reads nothing.
G: glass is in the interior table (i1), inside the cab; on other trucks it is the outer windscreen. Minor.

### gmc, gmc_art, gmc_inf
no findings (reference sheets: body 2, cabin 1.5, wheels 0.5, glass 0.1, interiors present)

### gmc_cckw

| Sheet          | Volume       | Face  | Seen          | Expected         | Source     | Sure   | Severity | Note |
|----------------|--------------|-------|---------------|------------------|------------|--------|----------|------|
| car/gmc_cckw   | body, body1  | all   | 4 mm          | 2 like gmc       | sister gmc | sure   | big      | H    |
| car/gmc_cckw   | engine       | outer | 6 mm          | interior 1.5     | sister gmc | likely | small    | H    |
| car/gmc_cckw   | shield_front | all   | 1 mm (canvas) | 0.5 canvas norm  | guide      | unsure | question | I    |

H: same CCKW truck as gmc, but reads body 4, engine 6 outer, wheels 2 (car.ext fallback). Glass and inventory
   are interior here. Check: MG burst at both trucks; gmc_cckw should not shrug off what gmc does not.
I: canvas front cover at 1 mm, others read 0.3. Minor.

### gmc_eng

| Sheet        | Volume    | Face | Seen | Expected | Source          | Sure   | Severity | Note |
|--------------|-----------|------|------|----------|-----------------|--------|----------|------|
| car/gmc_eng  | inventory | all  | 1 mm | 0.2      | sister trucks   | unsure | question | J    |

J: own value at gmc_eng.def:111; all other inventory boxes in this list read 0.2. May be on purpose (tool load).

### gmc_fuel

| Sheet         | Volume          | Face  | Seen          | Expected      | Source     | Sure   | Severity | Note |
|---------------|-----------------|-------|---------------|---------------|------------|--------|----------|------|
| car/gmc_fuel  | body, body-1..5 | all   | 4 mm          | 2 like gmc    | sister gmc | sure   | big      | K    |
| car/gmc_fuel  | body-4, body-5  | REAR  | big 4 mm block| tank 2 / thin | sheet      | likely | small    | L    |

K: same truck as gmc, car.ext fallback values (body 4, engine 6 outer, wheels 2, cabin 1.5).
L: the rear is two large body blocks at 4 mm; the tank itself (bodyback) is 2. No inbody, inventory or engine
   interior. A fuel truck reading thicker at the rear than its tank feels off. Check: MG at the tank rear.

### guzzi-sa500

| Sheet             | Volume  | Face  | Seen      | Expected     | Source       | Sure   | Severity | Note |
|-------------------|---------|-------|-----------|--------------|--------------|--------|----------|------|
| car/guzzi-sa500   | (wheel) | RIGHT | none      | sidecar wheel| hd, m72      | likely | small    | M    |
| car/guzzi-sa500   | wheel#  | all   | 2 mm      | 0.5          | guide norm   | likely | small    | N    |

M: sidecar body box sits on the right, but no third wheel; hd and m72 have wheel3. No frame volume besides the
   engine between the wheels.
N: car.ext wheel fallback; see patterns.

### hd

| Sheet   | Volume | Face | Seen               | Expected        | Source     | Sure   | Severity | Note |
|---------|--------|------|--------------------|-----------------|------------|--------|----------|------|
| car/hd  | model  | -    | moto/bmw-r12.mdl   | a Harley model? | header     | unsure | question | O    |
| car/hd  | wheel# | all  | 2 mm               | 0.5             | guide norm | likely | small    | N    |

O: the Harley-Davidson def points at the BMW R12 model, the same as m72. Volumes and values are identical to m72.
   May be a deliberate stand-in.

### horch

| Sheet      | Volume | Face  | Seen          | Expected         | Source          | Sure   | Severity | Note |
|------------|--------|-------|---------------|------------------|-----------------|--------|----------|------|
| car/horch  | body   | all   | 4 mm          | 2 like kfz15_gun | sister kfz15_gun| likely | question | P    |
| car/horch  | engine | outer | 6 mm hood box | interior 1.5     | sister kfz15_gun| likely | small    | D    |

P: car.ext fallback values (body 4, wheels 2). Horch is the Kfz.15 class car; kfz15_gun reads 2 / 1.5 / 0.5.

### isuzutx40, isuzutx40_inf, isuzutx40art
no findings (canvas 0.3, see patterns)

### isuzutx40_aa

| Sheet             | Volume    | Face | Seen              | Expected     | Source    | Sure   | Severity | Note |
|-------------------|-----------|------|-------------------|--------------|-----------|--------|----------|------|
| car/isuzutx40_aa  | inventory | TOP  | 0.2, solid in bed | interior     | guide S10 | likely | small    | E    |
| car/isuzutx40_aa  | gun       | -    | points rear       | ahead?       | sheet     | unsure | question | Q    |

Q: gun (10 mm) points over the tailgate; may be the travel position. fiataa35's gun points forward.

### isuzutx40_eng

| Sheet              | Volume    | Face | Seen              | Expected     | Source    | Sure   | Severity | Note |
|--------------------|-----------|------|-------------------|--------------|-----------|--------|----------|------|
| car/isuzutx40_eng  | inventory | TOP  | 1 mm, solid in bed| interior 0.2 | guide S10 | likely | small    | E, J |

### isuzutx40_mort

| Sheet               | Volume    | Face | Seen              | Expected | Source    | Sure   | Severity | Note |
|---------------------|-----------|------|-------------------|----------|-----------|--------|----------|------|
| car/isuzutx40_mort  | inventory | TOP  | 0.2, solid in bed | interior | guide S10 | likely | small    | E    |

### k50_tractor

| Sheet           | Volume     | Face      | Seen               | Expected      | Source    | Sure   | Severity | Note |
|-----------------|------------|-----------|--------------------|---------------|-----------|--------|----------|------|
| car/k50_tractor | gun_breech | TOP, REAR | 15 mm, solid out   | no such part  | S10, S11  | sure   | big      | R    |
| car/k50_tractor | engine     | SIDES     | 1.5, whole top half| engine bay    | sheet     | likely | small    | S    |
| car/k50_tractor | (cab)      | -         | no volume          | cab / driver  | sheet     | unsure | question | T    |

R: a 15 mm breech plate on the outside of a tractor with no gun: a left-over from a donor. It is the thickest
   face on the sheet and stops rifle and MG fire on top and rear. Check: MG at the rear deck.
S: the engine box covers the whole upper hull; any shot above the tracks is an engine hit.
T: tank damage boxes (internal_components etc.) read 0 as meant; tracks 20 is the mod-wide track value.

### kfz15

| Sheet      | Volume            | Face | Seen        | Expected          | Source          | Sure | Severity | Note |
|------------|-------------------|------|-------------|-------------------|-----------------|------|----------|------|
| car/kfz15  | body, body1, body2| all  | 4 / 6 / 2   | 2 / 1.5 / 0.5     | sister kfz15_gun| sure | question | U    |

U: same shape as kfz15_gun but car.ext fallback values (engine 6 interior via car.ext:193, wheels 2).

### kfz15_gun

| Sheet          | Volume | Face | Seen      | Expected   | Source | Sure   | Severity | Note |
|----------------|--------|------|-----------|------------|--------|--------|----------|------|
| car/kfz15_gun  | (gun)  | -    | no volume | gun or MG? | name   | unsure | question | V    |

V: the name says gun, the sheet has no gun or mount. May be a gun tower (tows a gun), in which case it is fine.

### kubel

| Sheet      | Volume  | Face  | Seen             | Expected          | Source            | Sure   | Severity | Note |
|------------|---------|-------|------------------|-------------------|-------------------|--------|----------|------|
| car/kubel  | body    | all   | 4 mm, wheels 2   | 1.5 / 0.5         | sister kubel_mgun | sure   | question | W    |
| car/kubel  | engine  | REAR  | 6 mm outer box   | interior 1.5      | sister kubel_mgun | likely | small    | W    |

W: kubel_mgun on the same body reads body 1.5, wheels 0.5, engine 1.5 interior, with inbody and inventory.
   kubel has none of the interiors and a 6 mm outer engine block at the rear.

### kubel_mgun, kubel_mgun_34

| Sheet              | Volume | Face | Seen      | Expected  | Source | Sure   | Severity | Note |
|--------------------|--------|------|-----------|-----------|--------|--------|----------|------|
| car/kubel_mgun     | (gun)  | -    | no volume | MG mount  | name   | unsure | question | X    |
| car/kubel_mgun_34  | (gun)  | -    | no volume | MG mount  | name   | unsure | question | X    |

X: no MG or mount volume. Fine if the MG is a crew weapon with no volume by design.

### m72

| Sheet    | Volume | Face | Seen | Expected | Source     | Sure   | Severity | Note |
|----------|--------|------|------|----------|------------|--------|----------|------|
| car/m72  | wheel# | all  | 2 mm | 0.5      | guide norm | likely | small    | N    |

## Patterns across units

1. Two value families (11 findings). Defs without their own area lines fall back to car.ext 4 / 6 / 2 with an
   outer 6 mm engine: gaz67, gmc_cckw, gmc_fuel, horch, kfz15, kubel, and wheels 2 on guzzi-sa500, hd, m72.
   Defs with area lines read 2 or 1.5 / 1.5 / 0.5. Sister pairs disagree: gmc vs gmc_cckw and gmc_fuel,
   gaz67 vs gaz67b, kfz15 vs kfz15_gun, kubel vs kubel_mgun. The guide's "body 3 mm or less" conflicts with
   car.ext's owner-set 4 mm ([I]). One owner answer settles all of them.
2. Inventory boxes drawn solid in open truck beds (S10): gazaaa4m, isuzutx40_aa, isuzutx40_eng, isuzutx40_mort,
   and on the bed wall of fiataa35. In an open bed there is no outer plate, so the box is the first thing hit.
3. Engine as an outer box at 6 mm on the fallback cars (gaz67, gmc_cckw, horch, kubel): the bonnet reads
   thicker than the body.
4. Missing parts: fiataa35 engine, guzzi-sa500 sidecar wheel, gun/MG on kfz15_gun and both kubel_mgun.
5. Canvas reads 0.3 on fiat626, isuzutx40 and kubel against the guide norm 0.5, and 1 mm on gmc_cckw. Small.

## Not covered by the guide

- Open AA mounts on trucks (turret/gun_rot 2 to 6 mm, no shield): the turret gap question does not fit them.
- Inventory in an open bed: S10 assumes a closed hull; it is unclear whether solid inventory there is wrong.
- The car.ext class areas vs the guide's car norms: the guide does not mention the 4 / 6 / 2 fallback.
- Motorcycles: no norm for frame or rider coverage.

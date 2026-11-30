# RobZ: real HE ranges against men, from modern studies and modern weapons

| field     | value                                                                                       |
| --------- | ------------------------------------------------------------------------------------------- |
| date      | 2026-11-29                                                                                  |
| scope     | modern open sources (manuals, range safety, humanitarian munition studies, injury research) |
|           | used to fill the gaps the two wartime hunts left: sure-kill ring, killed share by distance, |
|           | posture factor, fall-off, blast-only lethality; and how each figure carries back to WW2     |
| owner say | 2026-11-29: "you can extrapolate from modern studies and modern weapons"                    |
| builds on | robz-blast-real-ranges-west.md, robz-blast-real-ranges-east.md (not repeated here)          |
| status    | research only; nothing in the mod changed; not checked by a second reader                   |
| order     | sections 1-7 as asked; 8 not found / refused; 9 sources; 10 "What this gives the WW2 table" |

Tags on every figure:
  [S]  read in a primary source by me in this job (page or table given)
  [S2] read by me in a secondary source that quotes or cites the primary (both named)
  [W]  my own working; method given next to it
  [?]  from memory, or seen only in a search-engine summary; not read in a page
Source numbers in round brackets, e.g. (3), point to section 9.

Main finds in one line each:
- Modern manuals keep the wartime split: "kill" rings are small (grenade 5 m, 40 mm 5 m), "casualty" rings are
  2 to 25 times larger, and the same manual can give two different numbers for one ring (40 mm: 5 m and 130 m).
- The US risk estimate distances (RED) give two tail points per round (10 % and 0.1 % incapacitation) for a
  PRONE man with helmet, 5-minute assault criterion; but they include delivery error, so they are wide.
- Open humanitarian studies (ARES / GICHD, after the Norwegian FFI) give lethal areas per calibre and one full
  curve of incapacitation against distance (122 mm rocket). That curve is exactly P = exp(-r^2 / R^2) with
  pi R^2 = lethal area: the same "coordinate law" the east note found in Soviet texts.
- The 1944 British AORG posture ratios are quoted on a public page: standing 1, lying 1/3, open fire trench
  1/15 to 1/50, crouching in trench 1/25 to 1/100. This is the first posture factor with numbers.
- Killed share per hit (TNO, NATO 79 J paper): a 79 J hit kills 2.8 %, a 300 J hit 37 %, averaged over body.

------------------------------------------------------------------------------------------------------------

## 1. Definitions as the modern manuals use them

"Means" column: DEAD = killed; OUT = out of action (incapacitated, may live); HIT = struck, no outcome.

| term                         | modern meaning (one line)                                      | means | tag, src   |
| ---------------------------- | -------------------------------------------------------------- | ----- | ---------- |
| killing radius (grenade)     | M67 "Killing Radius 5 meters"; no definition printed           | DEAD? | S (1)      |
| effective casualty-producing | M67 15 m, MK3A2 2 m "(in open areas)"; no definition printed   | OUT   | S (1)      |
| radius (ECR)                 | in the 2009 manual; older TM 5-223C: 50 % of exposed men       |       | S2 (west)  |
| kill radius (40 mm)          | M406 / M433 "kill radius of 5 meters"                          | DEAD? | S (2)      |
| casualty radius (40 mm)      | same page: "casualties within a 130-meter radius"; p. 5-x of   | OUT / | S (2)      |
|                              | the same manual: "casualty radius of the HE round is 5 m"      | HIT   |            |
| bursting radius (mortar)     | 120 mm M120 "Bursting radius (meters) 70"; no definition       | ?     | S (3) T5-1 |
| lethal area / MAE            | expected casualties = target density x lethal area; area       | OUT   | S2 (4)(5)  |
|                              | "in which a weapon's effects lead to incapacitation"           |       |            |
| lethal radius (ARES use)     | radius of a circle with area equal to the lethal area          | OUT   | S2 (4)     |
| probability of               | US: man "physically unable to function in an assault within    | OUT   | S (6)(7)   |
| incapacitation (PI)          | a five-minute period"; prone, winter clothing and helmet       |       |            |
| K-S criteria                 | Defence 30 s, Assault 30 s, Assault 5 min, Supply 12 h         | OUT   | S2 (west)  |
|                              | (BRL 1269; parameter values classified in the open copy)       |       |            |
| P(I/H), P(incap. given hit)  | 1 - exp[-a (m v^1.5 - b)^n] per K-S; not printed with values   | OUT   | S2 (west)  |
|                              | in any modern open source opened here                          |       |            |
| risk estimate distance (RED) | "minimum distance friendly troops can approach ... without     | OUT   | S (6)(7)   |
|                              | suffering appreciable casualties of 0.1 percent PI or higher"; |       |            |
|                              | tables give 10 % PI and 0.1 % PI; combat use only              |       |            |
| RED, what it holds           | "takes into account the bursting radius ... and the            | OUT   | S (6)(7)   |
|                              | characteristics of the delivery system" (delivery error IN)    |       |            |
| minimum safe distance (MSD)  | training distance; risk from the point of impact "negligible"  | -     | S2 (4)     |
| hazardous fragment distance  | where hazardous fragments (79 J, 58 ft-lb) fall to 1 per       | HIT   | S2 (5)(8)  |
| (HFD)                        | 55.7 m2 (600 ft2): about 1 % chance of being struck            |       |            |
| hazardous fragment classes   | US DOE: 15-79 J "serious injury"; 79 J+ "severe injury or      | OUT   | S2 (5)(8)  |
|                              | death"                                                         |       |            |
| 79 J criterion today         | TNO: "hazardous" may mean lethal or non-lethal; lethal         | HIT   | S (9)      |
|                              | injuries occur well below 79 J                                 |       |            |
| Soviet radius (1987)         | fragments "have the energy needed to strike living force       | OUT   | S (10) p5  |
|                              | within a radius of up to" X m: a REACH ring, not a 50 % ring   | reach |            |
| DM51 "letaler Radius"        | "ca. 10 Meter"; no definition                                  | DEAD? | S (11)     |

Reading [I]: no modern open source defines "killing radius" with a probability. Used next to an ECR it marks
the ring where death is common; the M67 pair (5 / 15 m) and the 40 mm pair (5 / 130 m) show that the
"casualty" ring can be anything from a 50 % ring to a safety ring. Only lethal area, PI and RED have a stated
probability, and all three count men OUT, not dead.

------------------------------------------------------------------------------------------------------------

## 2. Figures per round

"WW2" column: Y = the same design (or the same shell family) was a WW2 round, so the modern figure applies
to it directly, filler noted; - = modern round only, carry back with section 7.

### 2.1 Hand grenades

| round        | filler          | stated figure                        | meaning              | WW2 | tag, src     |
| ------------ | --------------- | ------------------------------------ | -------------------- | --- | ------------ |
| M67 (US)     | 6.5 oz Comp B   | killing radius 5 m; ECR 15 m;        | DEAD? / OUT / reach  | -   | S (1) T A-1  |
|              | (0.18 kg); 14oz | fragments "as far as 230 meters"     |                      |     |              |
| MK3A2 (US,   | 8 oz TNT (0.23) | ECR 2 m in open areas; fragments and | OUT / reach          | -   | S (1)        |
| offensive)   |                 | fuze bits to 200 m                   |                      |     |              |
| M61 / M26    | -               | 5 m kill, 15 m casualty              | as M67               | -   | ? (search)   |
| RGD-5        | -               | lethal fragment energy up to 25 m;   | reach                | -   | S (10) p5,7  |
|              |                 | throw 40-50 m; 310 g                 |                      |     |              |
| RG-42        | -               | up to 25 m; throw 30-40 m; 420 g     | reach                | Y   | S (10) p14   |
| F-1          | -               | up to 200 m; throw 35-45 m; 600 g    | reach (single frags) | Y   | S (10) p5,22 |
| RGN / RGO    | -               | not printed in the 1987 manual pages | -                    | -   | S (10) p17   |
|              |                 | opened (classes only: RGN offensive, |                      |     |              |
|              |                 | RGO defensive)                       |                      |     |              |
| DM51         | 5,700 steel     | "letaler Radius ca. 10 Meter"        | DEAD?                | -   | S (11)       |
|              | balls in sleeve |                                      |                      |     |              |
| L109, others | -               | none found                           | -                    | -   | -            |

### 2.2 40 mm grenades and small HE

| round            | stated figure                                          | meaning       | tag, src        |
| ---------------- | ------------------------------------------------------ | ------------- | --------------- |
| M406 HE          | arms 14-27 m; "casualties within a 130-meter radius";  | reach / DEAD? | S (2) p3-8      |
|                  | "kill radius of 5 meters"                              |               |                 |
| M433 HEDP        | same 130 m / 5 m; 5 cm steel at 150 m                  | reach / DEAD? | S (2) p3-8      |
| M203 HE, sensing | "casualty radius of the HE round is 5 meters"          | OUT (50 %?)   | S (2) ch4       |
| M433 range       | Area A and B 165 m; other 40 mm HE 130 m               | safety        | S (12) T5-1     |
| 40 mm HE general | "hazardous fragmentation ... up to 165m"               | safety        | S (12)          |
| M433 (FAS)       | "causes casualties within a 5-meter radius"            | OUT           | S (13)          |
| VOG-25 / VOG-17  | 6 m "lethal" (also 7 m, 6-9 m in other pages)          | ?             | ? (search only) |
| 20 / 25 / 30 mm  | none with a meaning; one brochure table lists "1.35 m" | -             | ? (search only) |

### 2.3 Mortars

| round               | filler, weight          | stated figure                        | meaning   | WW2 | tag, src    |
| ------------------- | ----------------------- | ------------------------------------ | --------- | --- | ----------- |
| 60 mm (generic)     | 200-400 g HE; 2 kg      | lethal area 150 m2                   | OUT (LA)  | -   | S2 (4) T2.8 |
| 81/82 mm (generic)  | 750-900 g HE; 4 kg      | lethal area 250 m2                   | OUT (LA)  | Y   | S2 (4) T2.8 |
| 81 mm M821          | ~1.5 lb RDX/TNT;        | (filler only)                        | -         | -   | S (3) T4-2  |
|                     | ductile cast iron       |                                      |           |     |             |
| 82 mm O-832 class   | 0.40 kg; 3.1 kg         | (filler only; Soviet WW2 design,     | -         | Y   | S2 (5) T9   |
|                     |                         | still made, e.g. VO-832DU)           |           |     |             |
| 120 mm (generic)    | 2.5 kg HE; 10-15 kg     | lethal area 650 m2                   | OUT (LA)  | Y   | S2 (4) T2.8 |
| 120 mm M120 mortar  | M933/M934 30.2 lb       | bursting radius 70 m                 | ?         | -   | S (3) T5-1  |
| 120 mm Markale 1994 | PD fuze, 60-65 deg fall | lethal area 290-380 m2 (ICTY est.)   | OUT (LA)  | Y   | S2 (5)      |
| 240 mm (generic)    | 32 kg HE                | lethal area 1800 m2                  | OUT (LA)  | -   | S2 (4) T2.8 |
| 60 mm M224          | -                       | RED 10 % PI 60/65/65; 0.1 % PI       | OUT prone | -   | S (6) T3-3  |
|                     |                         | 100/150/175 (1/3, 2/3, max range)    |           |     |             |
| 81 mm               | -                       | RED 10 % 75/80/80; 0.1 % 165/185/230 | OUT prone | -   | S (6) T3-3  |
| 120 mm              | -                       | RED 10 % 100/100/100; 0.1 % 150/300/ | OUT prone | -   | S (6) T3-3  |
|                     |                         | 400                                  |           |     |             |
| 60 / 81 / 120 mm    | -                       | MSD 250 / 350 / 600 m                | safety    | -   | S2 (4) T1.1 |

The 2017 Ranger Handbook gives 0.1 % PI only, standing and prone (m, 1/3 / 2/3 / max range) [S] (7) T3-3:
60 mm standing 115/125/145, prone 115/120/145; 81 mm standing 170/195/195, prone 160/190/185; 120 mm standing
280/395/430, prone 260/365/410.

### 2.4 Gun and howitzer shells

| round               | filler / weight  | stated figure                           | meaning    | WW2 | tag, src     |
| ------------------- | ---------------- | --------------------------------------- | ---------- | --- | ------------ |
| 105 mm (generic)    | 2 kg; 18 kg      | lethal area 495 m2 (2017 report)        | OUT (LA)   | Y   | S2 (14) T1.1 |
| 105 mm M1 Comp B    | WW2 shell; WW2   | RED 0.1 % PI standing 290 [a]/300/455,  | OUT        | Y   | S (7) T3-3   |
| / M760              | filler TNT       | prone 270/285/430                       |            |     |              |
| 105 mm howitzer     | -                | RED 10 % 85/85/90; 0.1 % 175/200/275    | OUT prone  | Y   | S (6) T3-3   |
| 105 mm              | -                | MSD 550 m                               | safety     | Y   | S2 (4) T1.1  |
| 122 mm (generic)    | 3.6 kg; 27 kg    | lethal area 500 m2 (2015), 550 m2       | OUT (LA)   | Y   | S2 (4)(14)   |
|                     |                  | (2017); ~1000 fragments                 |            |     |              |
| 152 mm (generic)    | 6.25 kg; 40 kg   | lethal area 605 m2 (2017); ~3000 frags  | OUT (LA)   | Y   | S2 (14) T1.1 |
| 155 mm (generic)    | 11 kg [b]; 40 kg | lethal area 800 m2 (2015), 665 (2017)   | OUT (LA)   | Y   | S2 (4)(14)   |
| 155 mm M107 Comp B  | WW2 shell; WW2   | RED 0.1 % PI standing 300/460/695,      | OUT        | Y   | S (7) T3-3   |
| / M795              | filler TNT       | prone 285/440/665                       |            |     |              |
| 155 mm howitzer     | -                | RED 10 % 100/100/125; 0.1 % 200/280/450 | OUT prone  | Y   | S (6) T3-3   |
| 152/155 mm (M107)   | -                | RED 10 % 125 m; 0.1 % 450 m             | OUT prone  | Y   | S2 (5) T10   |
| 155 mm "typical HE" | -                | frag death 0-25 m; injury 25-40 m;      | DEAD / HIT | Y   | S2 (5) T8    |
|                     |                  | possible injury 40-550 m; blast death   |            |     |              |
|                     |                  | and eardrum 0-15 m (Champion 2009)      |            |     |              |
| field art., general | -                | blast ~10 m; lethal fragmentation       | ?          | -   | S2 (4)       |
|                     |                  | 50-150 m; wounding 100-300 m            |            |     |              |
| 120 mm tank HE      | -                | RED 0.1 % 250 m, 10 % 90 m (estimated)  | OUT        | -   | S2 (5) T10   |
| 76/85/100/125 mm    | -                | none found in modern open sources       | -          | -   | -            |

[a] printed "29m / 952 ft": 952 ft = 290 m. [b] 11 kg is the table value; M107 holds about 6.6-7 kg [?].
The WW2 122 mm OF-462 and 152 mm OF-540 are the standard rounds behind the Soviet-side "generic" 122 / 152 mm
rows [I]; the 2017 report does not name the shell, so treat the link as likely, not proven.

### 2.5 Rockets

| round              | filler           | LA m2, PD / air     | other                                   | tag, src     |
| ------------------ | ---------------- | ------------------- | --------------------------------------- | ------------ |
| 107 mm (spin)      | 1.3 kg           | 450 / 550           | error single fire 80 x 130 m            | S2 (4) T2.9  |
| 122 mm (fin)       | 6.4 kg           | 700 / 850           | error 160 x 300 m                       | S2 (4) T2.10 |
| 122 mm 9M22        | 6.4 kg TGAF-5;   | 700 (circle r 15 m) | PI 96 % at 3 m, 85 % 6 m, 64 % 10 m,    | S2 (5) T6    |
|                    | 3,920 pre-formed |                     | 36 % 15 m, 17 % 20 m (Dullum 2010)      |              |
|                    | frags 2.4-2.9 g  |                     |                                         |              |
| 122 mm rocket      | -                | -                   | RED 0.1 % 500 m, 10 % 150 m (estimated) | S2 (5) T10   |
| 160 / 220 mm       | 9 / 52 kg        | 1050 / 1700 (PD)    | -                                       | S2 (4) T2.10 |
| 240 / 300 mm       | 42 / 75 kg       | 1500 / 2400 (PD)    | -                                       | S2 (4) T2.10 |
| 132 mm (M-13, WW2) | -                | none found          | carry back from the 122 mm, section 7   | -            |

------------------------------------------------------------------------------------------------------------

## 3. Fall-off with distance

### 3.1 The one published curve: 122 mm 9M22 rocket (Dullum 2010, via GICHD 2017 Table 6) [S2] (5)

| distance                    | 3 m  | 6 m  | 10 m | 15 m | 20 m |
| --------------------------- | ---- | ---- | ---- | ---- | ---- |
| PI                          | 96 % | 85 % | 64 % | 36 % | 17 % |
| exp(-r2/R2), R = 14.9 m [W] | 96   | 85   | 64   | 36   | 17   |

[W] The table is P = exp(-r^2 / R^2) to the percent, with pi R^2 = 700 m2 = the stated lethal area. So the
modern Norwegian practice (FFI) uses the same Gaussian "coordinate law" as the Soviet texts (east note 5.1).
Consequences of that law [W]: 50 % ring r50 = 0.833 R; 90 % ring 0.32 R; 10 % ring 1.52 R; 1 % ring 2.15 R.
The same source's figure for the 122 mm (standing adult, hit probability) falls steeply from 100 % at the burst
to near 0 by about 50-60 m [S2] (5) Fig. 17 (read off the chart, no table).

### 3.2 Tail points: RED tables (two points per round; prone, helmet, 5-minute assault) [S] (6)

| round  | 10 % PI (m) | 0.1 % PI (m) | ratio 0.1 % / 10 % [W] |
| ------ | ----------- | ------------ | ---------------------- |
| 60 mm  | 60-65       | 100-175      | 1.7-2.7                |
| 81 mm  | 75-80       | 165-230      | 2.2-2.9                |
| 120 mm | 100         | 150-400      | 1.5-4.0                |
| 105 mm | 85-90       | 175-275      | 2.1-3.1                |
| 155 mm | 100-125     | 200-450      | 2.0-3.6                |

These are NOT single-burst rings: they hold aiming and delivery error (they grow with range: the 1/3-range
column is the closest to the burst alone) [S] (6)(7). They are the far tail for a volley, not a ring for one
shell. Use them only as an upper bound for "a man can still be hit here".

### 3.3 Hazardous fragment distance against charge (1 hazardous fragment per 55.7 m2) [S2] (5) T5

| NEQ kg TNT | 0.45 | 0.91 | 1.36 | 2.27 | 4.54 | 11.35 | 22.7 | 45.4 | 113.5 |
| ---------- | ---- | ---- | ---- | ---- | ---- | ----- | ---- | ---- | ----- |
| HFD m      | 87   | 104  | 113  | 126  | 142  | 164   | 180  | 197  | 304   |

[W] HFD grows about as NEQ^0.17 here (87 to 197 m over a 100-fold charge). At the HFD the chance of a
hazardous hit is about 1 %, and the chance that hit kills is 2.8 % or more (section 4), so death there is
about 0.03 % to 1 % [S] (9).

### 3.4 Fragment speed loss (simple drag law) [W]

v(r) = v0 exp(-r / L), L = 2 m / (Cd rho A); energy falls as exp(-2 r / L). Steel cube, mean presented area
1.5 s^2, Cd 1.2, air 1.225 kg/m3 (my assumptions): L = 36 m x (m / 1 g)^(1/3).

| fragment | L (m) | reach of 79 J if v0 = 1000 m/s | same, v0 = 1500 m/s |
| -------- | ----- | ------------------------------ | ------------------- |
| 0.2 g    | 21    | 2.5 m                          | 10 m                |
| 0.5 g    | 29    | 16 m                           | 28 m                |
| 1 g      | 36    | 33 m                           | 47 m                |
| 2 g      | 45    | 58 m                           | 76 m                |
| 5 g      | 62    | 106 m                          | 131 m               |

Initial speeds: 122 mm 9M22 fragments 2.4-2.9 g; small torso fragment likely fatal above 600 m/s; primary
fragments up to 2500 m/s [S2] (5). Gurney check for the WW2 105 mm M1 (2.2 kg TNT, ~13 kg steel): about
950 m/s [W]; the wartime 3000 ft/s (914 m/s) agrees [S2] (16).

### 3.5 Lethal area against filler mass [W]

Fit to the generic lethal areas in 2.3-2.5 (power law LA = a x C^n, C = filler kg):
- mortars 60 -> 240 mm: n = 0.53; 81 -> 120 mm: n = 0.84
- rockets 1.3 -> 200 kg: n = 0.48
- shells 105 -> 155 mm (2017 set): n = 0.2-0.3; the 2015 set (122 mm 500, 155 mm 800): n = 0.4-0.5
- British wartime rule, men crouching in slit trenches: effect ~ sqrt(filler) [S2] (16)
Working rule [W]: LA ~ C^0.5, so radius ~ C^0.25; a shell of twice the filler reaches about 19 % further.

------------------------------------------------------------------------------------------------------------

## 4. Killed share

| item                                        | figure                                         | tag, src      |
| ------------------------------------------- | ---------------------------------------------- | ------------- |
| chance one hit kills, 79 J, body-averaged   | 2.8 % (head 20, thorax 5, abdomen 0.1,         | S (9) T2      |
| (Swiss blunt model; US model drops limbs)   | limbs 0.01 %)                                  |               |
| same, 300 J                                 | 37 % (head 99.9, thorax 70, abdomen 50,        | S (9) T2      |
|                                             | limbs 10 %)                                    |               |
| steel fragments under 3-10 g at 79 J        | penetration lethality a little above blunt     | S (9)         |
| small fragment in the torso                 | "likely to prove fatal" above 600 m/s          | S2 (5)        |
| case fatality rate (share of all hit who    | WW2 19.1 %, Vietnam 15.8 %, Iraq/Afg. 9.4 %    | ? (search;    |
| die), US                                    | (body armour and medicine together)            | page refused) |
| wounding cause, US hospital data            | explosion WW2 73 %, Korea 69, Vietnam 65,      | S2 (15) T3-4  |
| (Owens 2008)                                | OIF/OEF 81 %                                   |               |
| wound region, US hospital data (Owens 2008) | thorax WW2 14 %, Korea 10, Vietnam 13, OIF/OEF | S2 (15) T3-2  |
| (KIA not included)                          | 6 %; head and neck 21 / 21 / 16 / 30 %         |               |
| open-air bombings vs enclosed (Israel)      | deaths 8 % open, 49 % enclosed                 | S2 (5) T7     |
| 155 mm, distance bands (Champion 2009)      | fragment death to 25 m, injury 25-40 m         | S2 (5) T8     |

Body armour, and how to correct to a helmet-only WW2 man:
- [S2] (15) Thorax wounds fell by about half (14 -> 6 %) and the authors credit "thoracic protection".
- [W] Rule: a modern armoured killed share is about half the helmet-only share (the case-fatality fall 19 ->
  9 % also holds better medicine, so armour alone gives less than half; I take x 1.5 to x 2 back to WW2).
- [I] Better: do not correct modern figures at all; use the WW2 helmet-only shares from the west note
  (Bougainville: mortar 0.12, artillery 0.11, grenade 0.06 of men hit died) [S] (west 2.2), and use the modern
  per-hit figures above only for the SHAPE by distance (more and faster hits near the burst).

Killed share by distance [W]: with hits per man N(r) and a chance c that one hit kills, P(out) = 1 - exp(-N),
P(dead) = 1 - exp(-c N). Calibration: c = 0.10 for shells and mortars and c = 0.05 for grenades gives killed
shares at the 50 % ring of 0.13 and 0.07, matching Bougainville; inside 1/3 of the 50 % ring most men are
dead, past it almost all of the hit live. This matches where the dead lay at Bougainville (80-86 % of deaths
inside 9 m; all grenade deaths inside 2.7 m) [S] (west 2.3).

------------------------------------------------------------------------------------------------------------

## 5. Posture and cover

| factor                                 | figure                                                    | tag, src      |
| -------------------------------------- | --------------------------------------------------------- | ------------- |
| relative casualty risk, ground burst,  | standing 1; lying 1/3; firing from open fire trench       | S2 (16)       |
| average ground (AORG Report 179, 1944) | 1/15-1/50; crouching in open fire trench 1/25-1/100       |               |
| natural ground against a flat field    | about 5 x the protection to a prone man                   | S2 (16)       |
| RED, prone against standing (0.1 % PI) | 0.92-1.00 (60 mm 1.00/0.96/1.00; 81 mm 0.94/0.97/0.95;    | S (7) T3-3    |
|                                        | 120 mm 0.93/0.92/0.95; 105 mm 0.93/0.95/0.95; 155 mm      | W ratios      |
|                                        | 0.95/0.96/0.96)                                           |               |
| US modelling target                    | prone soldier, 0.5 m2 presented                           | S2 (5)        |
| presented areas                        | standing 0.5, assault 0.37, prone 0.1 m2 (Zecevic 2008)   | ? (search;    |
|                                        |                                                           | page refused) |
| mean presented area, all postures      | 4.2 sq ft; vital organs 43 % front, 36 % back             | S2 (16)       |
| VT (proximity) against ground burst    | 1.2-2.5 x as effective against dug-in men (post-war       | S2 (16)       |
|                                        | trials); war data "as much as 10 times" (target unstated) |               |
| air burst against PD, rockets          | lethal area x 1.06-1.22 (107 mm 1.22, 122 mm 1.21,        | S2 (4) T2.10  |
|                                        | 160 mm 1.14, 240 mm 1.13, 610 mm 1.06)                    | W ratios      |
| best burst height                      | 5-10 ft against men in the open; ~30 ft against trenches  | S2 (16)       |
| angle of fall                          | steeper fall = larger lethal area; best height ~2 m at    | S2 (5)        |
|                                        | 45-90 deg fall (FFI trials, Jacobsen & Stromsoe 1968)     |               |
| cast iron against forged steel bomb    | about 3 x the fragments (same trials, prone targets)      | S2 (5)        |
| buildings                              | brick / stone / concrete give much more protection than   | S2 (5)        |
|                                        | light structures (words only)                             |               |

Reading [I]: the RED ratio near 1 is a tail effect (one stray fragment at 200-400 m comes in from the side
or from above, whatever the posture) plus delivery error; it does not mean prone men gain nothing. Near the
burst the AORG 1/3 is the number to use. Soft ground and delay fuzes: modern sources give words only; the
Soviet crater-depth figures in the east note (76 mm halves at 35 cm crater, nil at 45 cm) stay the best data.

------------------------------------------------------------------------------------------------------------

## 6. Blast alone

### 6.1 Criteria

| item                                       | figure                                                 | tag, src       |
| ------------------------------------------ | ------------------------------------------------------ | -------------- |
| Bowen 1968 and Glasstone thresholds        | see west note section 3.1                              | S (west)       |
| Bass 2008 pulmonary curves (incident       | 50 % survival: about 720 kPa at 1 ms, 440 at 2 ms,     | S (17) slide 5 |
| pressure against scaled duration; read off | 340 at 3 ms, 250 at 5 ms, 180 at 10 ms, 100 at 100 ms; | read off chart |
| the chart, +-15 %)                         | 1 % survival ~1400 kPa at 1 ms; 99 % survival ~370 kPa |                |
|                                            | at 1 ms; injury threshold just below 99 % survival     |                |
| curve form                                 | P = P* (1 + a T^-b) (Bowen form, also Bass 2008)       | S (17)         |
| head (brain) blast lethality               | needs higher pressure than lung lethality              | S (17)         |
| Mk 82 bomb (89 kg HE)                      | 117 kPa at 16 m, 34 kPa at 31 m                        | S2 (5)         |

### 6.2 Worked distances [W]

Method: Kinney-Graham free-air Ps(Z) and td(Z); surface burst as 1.8 x charge; sea level; 70 kg man so scaled
duration = td; Bass 2008 curves as read above, log-log interpolated, extrapolated with the first slope below
1 ms. Outermost radius where the level is met. Eardrum: 35 kPa (threshold) and 120 kPa (about 50 %; Glasstone
15-20 psi) [S] (west 3.1).

| TNT kg | 99 % dead | 50 % dead | 1 % dead | lung injury | eardrum thr / 50 % | td at 50 % ring |
| ------ | --------- | --------- | -------- | ----------- | ------------------ | --------------- |
| 0.05   | 0.15 (x)  | 0.18 (x)  | 0.45 (x) | 0.5 (x)     | 2.0 / 1.1          | 0.06 ms         |
| 0.2    | 0.27 (x)  | 0.31 (x)  | 0.9 (x)  | 1.0         | 3.2 / 1.8          | 0.07 ms         |
| 0.7    | 0.45      | 1.0       | 1.7      | 1.8         | 4.9 / 2.7          | 0.45 ms         |
| 2      | 0.7       | 1.8       | 2.8      | 3.0         | 7.0 / 3.9          | 1.0 ms          |
| 7      | 1.2       | 3.4       | 5.0      | 5.2         | 10.6 / 5.9         | 2.0 ms          |

(x) duration under 1 ms: outside the Bass chart, extrapolated; contact range anyway.
Prone: Bass plots incident pressure, which is the same for a prone man; the Bowen-type rule in the west note
(standing side-on takes Ps + q, prone head-on takes Ps) gives prone radii about 0.75 x standing [S2] (west).
These Bass-based rings are 2-5 x wider than the Bowen-based rings in the west note for 0.7-7 kg, because Bass
gives much lower tolerance at 1-2 ms than Bowen's duration term. The west note's line "Bass suggests men
tolerate short pulses better" does not match the slide I read; one of the two needs a check of the paper.
Either way blast kills only inside about 1 m (grenade, 75 mm), 2 m (105 mm) and 3.5 m (155 mm); fragments set
every ring past that.

------------------------------------------------------------------------------------------------------------

## 7. Carrying a modern figure back to a WW2 round (all rules [W] unless tagged)

1. Same design: 105 mm M1, 155 mm M107, 81/82 mm bombs of the O-832 family, 120 mm Soviet bomb, 122 mm
   OF-462, 152 mm OF-540, F-1 and RG-42 grenades: use the modern figure, then correct the filler only.
2. Filler: Comp B (modern M1 / M107) to TNT (WW2): Gurney energy lower, fragment speed about 0.9 x, energy
   about 0.8 x. With the drag law (3.4) that pulls a 79 J ring in by about 0.1 L (3-6 m for 1-5 g fragments);
   lethal area about 0.85-0.9 x. Amatol 50/50 and 60/40 (British, Soviet substitute fills): treat as TNT
   x 0.9 in fragment speed [?]: no source opened for amatol Gurney values.
3. Filler mass: lethal area ~ C^0.5, radius ~ C^0.25 (3.5).
4. Steel: WW2 shells carried 7-10 % HE by weight (25-pdr 7.0 %, 4.5 in 6.9 %, 5.5 in 10 %); modern 155 mm
   15.8 % (M107) to 26 % (FH70) [S2] (16). Thicker walls give fewer, heavier fragments: longer reach of single
   fragments, smaller lethal area. Cast iron bombs give about 3 x the fragments of forged steel [S2] (5).
   Rule: a WW2 shell of the same calibre and filler-percent class takes the modern generic lethal area; a WW2
   shell with half the filler share takes x 0.7 (C^0.5).
5. Fuze: WW2 superquick = modern PD; WW2 delay = lose most of the fragment effect if the crater is deep
   (east note); VT = x 1.2-2.5 against dug-in men [S2] (16); air burst vs PD x 1.1-1.2 for men in the open
   (rocket table) [S2] (4).
6. Posture: modern lethal areas and PI rings are for an "unprotected adult" (ARES) or a prone soldier (US
   RED, US modelling); the 122 mm curve is for a standing adult. Rule: treat the generic lethal areas as
   standing-in-the-open values and use the AORG 1/3 for prone (risk), giving radii x 0.64-0.69.
7. Protection: WW2 men had helmets only, no armour: use WW2 killed shares (section 4), not modern ones.
8. British wartime calibre equivalence (25-pdr = 1, men crouching in slit trenches) [S2] (16): 76.2 mm OF-350
   0.9; 105 mm M1 1.7; 10.5 cm Gr38 1.3; 122 mm OF-462 2.2; 15 cm Gr42 2.8; 152 mm OF-540 3.8; 155 mm M107 2.9.
   Rule: lethal area of a WW2 shell = 155 mm generic (665-800 m2) x (its factor / 2.9). Gives 76 mm 205-250,
   105 mm M1 390-470, 122 mm 505-605, 152 mm OF-540 870-1050 m2.

------------------------------------------------------------------------------------------------------------

## 8. Not found, refused, not read

Refused or not reachable (left alone, not worked around):
- marines.mil (MCWP 3-15.2 mortars, MCTP 3-01D): HTTP 403. apps.dtic.mil: 403 (archive.org DTIC_ copies used
  instead, as in the west note). irp.fas.org ATP 3-09.32 and ATTP 3-21.90: HTTP 202 with empty body (bot
  wall). journal.fi (Finnish 155 mm prone-soldier paper): bot check page. publications.ffi.no (Dullum FFI
  reports 07/02345, 06/02672): TLS handshake refused. nature.com (case fatality feature): login redirect.
  nejm.org, emerald.com (Brady 155 mm), yadda.icm.edu.pl (Zecevic 2008), army.mod.uk: HTTP 403.
- bulletpicker.com FM 23-30 (1988, 2000): 404.
Not found:
- The current ATP 3-09.32 RED table (a flashcard site's 2022 numbers seen only in a search summary).
- A stated sure-kill ring (near 100 % dead) for any round; a killed share by distance from a modern source.
- Modern figures for 20 / 25 / 30 mm HE, 76 / 85 / 100 / 125 mm HE, 107 mm and 132 mm rockets beyond lethal area.
- RGN / RGO radii (the 1987 manual pages opened carry none), L109 radius, VOG-25 from a primary source.
- Crouching / kneeling and foxhole factors from a modern source; soft-ground factor in numbers.
- GICHD annex C (mortar lethal area against angle of fall): separate file, not located.
- Bass 2008 coefficients (only the chart); K-S parameter values (classified in the open copy).
- The modern 155 mm generic 11 kg warhead figure does not match the M107 (6.6-7 kg) [?]; not resolved.

------------------------------------------------------------------------------------------------------------

## 9. Sources

1.  FM 3-23.30 Grenades and Pyrotechnic Signals (Oct 2009), Table A-1 (M67), MK3A2 table, p1-x and 2-x
    https://archive.org/download/MManuals/Fm3-23-30_2009GrenadesAndPyrotechnicSignals.pdf
2.  FM 3-22.31 40-mm Grenade Launcher M203 (Feb 2003), p3-8 and ch4 (sensing)
    https://archive.org/download/MManuals/UsArmy40mmGrenadeLauncherM2032003.pdf
3.  FM 3-22.90 Mortars (Dec 2007), Tables 4-2, 5-1, 5-3  https://irp.fas.org/doddir/army/fm3-22-90.pdf
4.  Cross, Dullum, Jenzen-Jones, Explosive Weapons in Populated Areas, ARES 2015 (Tables 1.1, 2.6, 2.8, 2.9,
    2.10; quotes DA 2007 = FM 3-09.32, Dullum 2010, Ness & Williams 2011)
    https://www.icrc.org/en/download/file/23603/aresweb-generic.pdf
5.  GICHD, Explosive Weapon Effects, final report, Feb 2017 (Tables 5-10, p49-56, p77-84, p96)
    https://medbox.org/index.php/dl/5e148832db60a2044c2d49c6
6.  SH 21-76 Ranger Handbook (2011), para 3-5 and Table 3-3 (RED 10 % and 0.1 % PI)
    https://archive.org/details/sh-21-76-ranger-handbook-2011
7.  TC 3-21.76 Ranger Handbook (26 Apr 2017), p3-4 to 3-6, Table 3-3 (0.1 % PI standing / prone)
    https://archive.org/details/tc-3-21.76-ranger-handbook-2017
8.  ARES, Indirect Fire (ICRC 2017), Table 4.2 (HFD) and notes 85-86
    https://www.icrc.org/en/download/file/36109/ares-icrc-report-indirect-fire.pdf
9.  van der Voort, van der Pol, van Duijnhoven, Wullink (TNO / Dutch MoD), Comparison of the NATO 79J
    hazardous fragment with contemporary blunt impact and penetration injury models, 2025, Table 2
https://www.denix.osd.mil/ddes/denix-files/sites/32/2026/04/25IESSE-0029-Comparison-of-79-J-hazardous-fragment_REV1.pdf
10. "Nastavlenie po strelkovomu delu. Ruchnye granaty", Voenizdat 1987, p5, p7, p14, p17, p22 (page images
    read; the text layer has no Cyrillic). Folder https://ukr.bulletpicker.com/pdf/ (Cyrillic file name)
11. Bundeswehr, Handgranate DM51, technical data
    https://www.bundeswehr.de/de/ausruestung-technik-bundeswehr/ausruestung-bewaffnung/handgranate-dm51
12. DA PAM 385-63 Range Safety, revision draft ("dated xxx"), para on 40 mm, Table 5-1
    https://home.army.mil/westpoint/download_file/875/663
13. FAS Military Analysis Network, 40-mm ammunition page  https://man.fas.org/dod-101/sys/land/m433.htm
14. Dullum, Fulmer, Jenzen-Jones, Lincoln-Jones, Palacio, Indirect Fire, ARES for ICRC 2017, Tables 1.1-1.5
    (same file as 8)
15. National Research Council, Review of DoD Test Protocols for Combat Helmets (2014), ch3, Tables 3-2 and
    3-4 (from Owens et al. 2008)  https://www.nationalacademies.org/read/18621/chapter/5
16. britishartillery.co.uk, "Weight of fire" page (N. F. Evans), quoting AORG Report 179 (1944) and post-war
    trials; hobby site, figures read as S2  https://britishartillery.co.uk/wt_of_fire.htm
17. Bass, Rafaels et al., Brain vs. pulmonary blast injury tolerance and the effect of ballistic protective
    vests (slides, Duke / UVA), slide 5 chart from Bass et al. J Trauma 2008
    https://archive.org/download/DTIC_ADA532219/DTIC_ADA532219.pdf
west. robz-blast-real-ranges-west.md; east. robz-blast-real-ranges-east.md (earlier notes; cited by section)
Downloads and text extracts: E:\arsenal-tmp\wave11\modern\ (one folder per download, d01-d29).

------------------------------------------------------------------------------------------------------------

## 10. What this gives the WW2 table

Model [W] (method in sections 3 and 4): r50 = 0.833 sqrt(LA / pi) (the 122 mm curve law); hits per man
N(r) = 0.693 (r50 / r)^k with k = 2.5 for shells, 3 for bombs and grenades (fall-off from Wound Ballistics
1962 Table 19, west 5.1); P(out) = 1 - exp(-N); P(dead) = 1 - exp(-c N), c = 0.10 (0.05 grenade). Blast
(6.2) added where it reaches further. Standing man, open flat ground, impact fuze, helmet only.
Rings in m. Columns: sure kill = 95 % dead; half killed = 50 % dead; half out = 50 % out of action;
wound 20% = wounding likely, 20 % out of action; thin tail = 1 % out of action; kill share = killed share.

| round              | LA m2 used   | sure kill | half killed | half out | wound 20% | thin tail | prone  | kill share |
| ------------------ | ------------ | --------- | ----------- | -------- | --------- | --------- | ------ | ---------- |
| hand grenade       | 60-130 [W]   | 1 [W]     | 1.5 [W]     | 4.5 [W]  | 6.5 [W]   | 18 [W]    | 0.69   | 0.06 [S]   |
| (M24 / F-1 / Mk 2) |              |           |             |          |           |           | [S2+W] |            |
| 81 / 82 mm bomb    | 250 [S2]     | 2 [W]     | 3.5 [W]     | 7.5 [W]  | 11 [W]    | 30 [W]    | 0.69   | 0.12 [S]   |
|                    |              |           |             |          |           |           | [S2+W] |            |
| 75 / 76 mm shell   | 230-320 [W]  | 2 [W]     | 3 [W]       | 8 [W]    | 12 [W]    | 40 [W]    | 0.64   | 0.11 [S]   |
|                    |              |           |             |          |           |           | [S2+W] |            |
| 105 mm shell       | 450-550 [S2] | 2.5 [W]   | 4 [W]       | 10.5 [W] | 16.5 [W]  | 57 [W]    | 0.64   | 0.11 [S]   |
|                    |              |           |             |          |           |           | [S2+W] |            |
| 122 mm shell       | 500-600 [S2] | 2.5 [W]   | 4.5 [W]     | 11 [W]   | 17 [W]    | 59 [W]    | 0.64   | 0.11 [S]   |
|                    |              |           |             |          |           |           | [S2+W] |            |
| 152 / 155 mm shell | 600-800 [S2] | 3 [W]     | 5 [W]       | 12.5 [W] | 20 [W]    | 68 [W]    | 0.64   | 0.11 [S]   |
|                    |              |           |             |          |           |           | [S2+W] |            |

Notes on the table:
- Ranges for the LA spread (low / high LA): grenade sure 0.8-1.2, half out 3.6-5.4, tail 15-22; 81 mm half
  out 6.6-8.1, tail 27-33; 75 mm half out 7.1-8.4, tail 39-46; 105 mm half out 10.0-11.0; 122 mm 10.5-11.5;
  152/155 mm half out 11.5-13.3, tail 63-72 [W].
- Lethal areas: 81 mm, 105, 122, 152/155 from the generic modern tables (4)(14); 75 mm from the British
  equivalence (7.8) and 105 mm scaling; grenade has no modern lethal area: chosen so that half out falls
  between Bougainville (most grenade casualties inside 3 yd) and the M67's 15 m ECR. The grenade row is the
  weakest.
- Sure kill for 152/155 mm is set by blast as much as by fragments (Bass 50 % dead at 3.4 m for 7 kg).
- Prone factor: multiply every radius by it (it is the AORG 1/3 risk turned into radius with the same k).
  For the thin tail use 0.95 instead (RED prone / standing) [S].
- Killed share: of all men put out of action by the round, the share who die; from Bougainville (helmet
  only, west note). Near the burst it is higher (model: 13 % at the half-out ring, most of the men inside the
  half-killed ring), far out lower (about c, i.e. 5-10 %).
- Checks: the 122 mm rocket curve (S2) is met within 3 points by this model at 10-20 m; the RED 10 % rings
  (60-125 m, prone, with delivery error) are well outside every single-burst ring here, as they should be;
  the HFD (87-200 m) lies beyond every thin-tail ring.

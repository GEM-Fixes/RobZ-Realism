# RobZ: real HE ranges against infantry, US and British / Commonwealth sources

Date:    2026-11-29
Scope:   how far HE rounds kill and wound men, from US and British / Commonwealth sources (manuals, ordnance
         guides, wound ballistics, BRL reports, operational research). Soviet, German, Japanese, Italian and
         Finnish sources are covered by a separate note; Japanese data appears here only where a US source
         measured it (Bougainville, panel tests), and only to show the shape of the fall-off.
Made by: a research job for the blast rework (robz-blast-redesign-spec.md). Nothing in the mod was changed.
         Not checked by a second reader.

Tags on every figure:
  [S]  stated in a source opened in this job (page given where known)
  [S2] a secondary source quoting a primary one
  [W]  worked out in this job; the method is given next to it
  [?]  not confirmed (memory, garbled scan, or unsourced)
  [I]  a judgement drawn from the figures, not a figure

Units: m unless said; 1 yd = 0.914 m; 1 ft = 0.305 m; 1 lb = 0.454 kg; 1 ft-lb = 1.356 J.

------------------------------------------------------------------------------------------------------------

## 1. Definitions, and what "casualty" means

The key point: no US or British wartime source gives a "sure kill" radius. Every stated ring is a CASUALTY
ring, and a casualty means "out of the fight now", not dead. The share of the hit who die is low (section 2).

| term                          | meaning in the source                                         | source         | tag |
|-------------------------------|---------------------------------------------------------------|----------------|-----|
| area covered effectively      | ground where a standing man has at least a 50 % chance to     | FM 6-40 (1945) | S   |
|                               | become a casualty; roughly an ellipse, long axis across the   | p12-13         |     |
|                               | line of fire; quick (superquick) fuze, ground burst           |                |     |
| effective radius of large     | reach of the big fragments that still cause casualties; a     | FM 101-10      | S   |
| fragments                     | safety figure, not a 50 % ring                                | (1941) par 191 |     |
| effective casualty radius     | radius in which 50 % of exposed personnel become casualties   | TM 5-223C      | S   |
| (ECR)                         |                                                               | FM 23-30 later | S   |
| danger area / danger zone     | fragments may still cause casualties; men are "relatively     | TM 5-223C      | S   |
|                               | safe" outside it; a safety distance                           |                |     |
| bursting radius               | used loosely for the ECR or for the visible burst; no fixed   | FM 7-5, FM     | S   |
|                               | probability attached                                          | 17-20, FM 23-30|     |
| effective casualty, 58 ft-lb  | a fragment hit of at least 58 ft-lb (79 J) is a casualty;     | Ord. Field     | S   |
|                               | "incapacitation and not necessarily death"                    | Guide v2 p452  |     |
| lethal area = MAE             | expected casualties / target density (area in m2); a man at   | Meyers BRL TN  | S   |
| (mean area of effectiveness)  | the edge of an equal-area disc is NOT at 50 %; it is an       | 1510 (1963)    |     |
|                               | integral of P(incapacitation) over the ground                 |                |     |
| P(incapacitation)             | 1 - exp(-expected incapacitating hits) (Poisson)              | Meyers 1963;   | S   |
|                               |                                                               | Al Ameri 2022  | S   |
| incapacitated (K-S, 1965)     | unable to do a set task (assault, defence, supply, reserve)   | BRL 1269       | S   |
|                               | at a set time after wounding (30 s ... 5 days); levels 25 /   |                |     |
|                               | 50 / 75 / 100 %; 100 % = total loss of ability to fight       |                |     |
| direct hit (mortar, interwar) | a 3-inch Stokes bomb within 10 yd counts as a direct hit      | US interwar    | S   |
|                               |                                                               | mortar manual  |     |
| wounded / killed (medical)    | killed in action, died of wounds, wounded in action; counts   | Wound Ball.    | S   |
|                               | of men hit, by wound cause                                    | 1962; Borden   |     |

Posture, terrain and burst behind the stated rings:
- FM 6-40 (1945): standing man, open ground, quick fuze; side spray in a band of 15-20 deg; fragments that go
  downward are the most effective [S].
- Wound Ballistics (1962) p110: the most dangerous sector has up to 6 times the average fragment density [S].
- Prone men and men in holes are not given a separate ring in any US wartime manual opened here [S: absence].

------------------------------------------------------------------------------------------------------------

## 2. Casualty criteria and real wound outcomes

### 2.1 Criteria

| criterion                  | value                                                     | source                | tag |
|----------------------------|-----------------------------------------------------------|-----------------------|-----|
| Rohne (1906)               | 8 m-kg (about 79 J) puts a man out of the fight           | NATO 79 J paper       | S2  |
| US WWII 58 ft-lb           | 58 ft-lb = 79 J; "arbitrary or empirical"; backed by      | Wound Ball. 1962 p111 | S   |
|                            | Gurney,                                                   |                       |     |
|                            | BRL 498 (31 Oct 1944)                                     |                       |     |
| older US test              | fragment perforates a 1-inch pine board                   | 75 mm panel test 1938 | S   |
| TM 9-1900 wording          | a fragment of "?0 foot-pounds" disables personnel (OCR    | TM 9-1900 p140        | ?   |
|                            | lost                                                      |                       |     |
|                            | the first digit; 58 or 50)                                |                       |     |
| mass for 58 ft-lb          | 26.1 gr (1.69 g) at 1000 ft/s; 6.5 gr (0.42 g) at 2000;   | Wound Ball. 1962 p111 | S   |
|                            | 2.9 gr (0.19 g) at 3000                                   |                       |     |
| Borden on 58 ft-lb         | origin "shrouded in mystery", validity dubious (horse     | Borden ch2            | S   |
|                            | tests)                                                    |                       |     |
| Kokinakis-Sperrazza (1965) | P = 1 - exp[-a (m v^1.5 - b)^n]; P = 0 when m v^1.5 = b   | BRL 1269              | S   |
| K-S cases                  | 1 Defence 30 s; 2 Assault 30 s; 3 Assault 5 min (also     | BRL 1269              | S   |
|                            | stands                                                    |                       |     |
|                            | for Defence 5 min / 30 min / 12 h); 4 Supply 12 h         |                       |     |
| K-S use                    | artillery judged with case 3; rifles and grenades with    | BRL 1269              | S   |
|                            | case 1                                                    |                       |     |
| K-S parameter values       | classified in the open text; a remembered D30s set        | -                     | ?   |
|                            | a 0.88771e-3, b 31400, n 0.45106 (grains, ft/s)           |                       |     |
| Allen-Sperrazza (BRL 996)  | the same form, from 0.85 gr spheres and 2 / 16 gr cubes   | BRL 1269 (cites 996)  | S2  |
| NATO debris standard       | 1 hazardous fragment (79 J) per 56 m2                     | NATO 79 J paper       | S2  |
| British criteria           | none found (see section 6)                                | -                     | -   |

### 2.2 Real outcomes: share killed among men hit

| data set                                 | killed / hit                                 | source               | tag |
|------------------------------------------|----------------------------------------------|----------------------|-----|
| Bougainville 1944, mortar fragments      | 87 of 698 = 0.12 (mortars = 38 % of all      | Borden Table 2-5     | S   |
|                                          | casualties)                                  |                      |     |
| Bougainville, hand grenade               | 14 of 224 = 0.06                             | Borden Table 2-5     | S   |
| Bougainville, artillery                  | 21 of 193 = 0.11                             | Borden Table 2-5     | S   |
| Bougainville, rifle / machine gun        | 0.32 / 0.58                                  | Borden Table 2-5     | S   |
| one hand grenade                         | injures 6-8 men; lethality 0.06              | Borden Table 2-1     | S   |
| fragments in general (WWII)              | 10-20 % of those hit die; bullets 33 %       | Smith and Bellamy    | S   |
| British Normandy (garbled table)         | shell 0.26, mortar 0.18, grenade 0.14, bomb  | Borden Table 2-6     | ?   |
|                                          | 0.24,                                        |                      |     |
|                                          | mine 0.19, gunshot 0.39 (row reading         |                      |     |
|                                          | uncertain)                                   |                      |     |
| German Eastern Front (for contrast)      | fatal: mortar 8 %, artillery 19 %, bullet 30 | Borden ch2           | S2  |
|                                          | %                                            |                      |     |
| 21 Army Group battalion medical officers | mortars caused over 70 % of all casualties   | Copp, counter-mortar | S   |

### 2.3 Real outcomes by distance (Bougainville; Japanese weapons, US men; 799 fragment casualties)

Wound Ballistics (1962) Table 105 [S]. Share of the dead and share of all casualties found in each band.

| distance from burst | mortar: dead | mortar: all cas. | artillery: dead | artillery: all cas. |
|---------------------|--------------|------------------|-----------------|---------------------|
| 0-10 yd (0-9 m)     | 79.4 %       | 66.7 %           | 86.0 %          | 59.6 %              |
| 10-20 yd (9-18 m)   | 8.2 %        | 18.3 %           | 9.3 %           | 18.2 %              |
| 20-50 yd (18-46 m)  | 11.0 %       | 11.2 %           | 4.7 %           | 12.9 %              |
| over 50 yd (46 m+)  | 1.4 %        | 3.8 %            | 0               | 9.7 %               |

Hand grenades (Table 106) [S]: every death was within 0-3 yd (0-2.7 m); casualties 67.6 % at 0-3 yd, 7.3 % at
3-5 yd, 25.1 % beyond 5 yd. Tree bursts were 11.5 % of 900 bursts [S].

Reading [I]: deaths sit almost all inside 9 m for mortar and gun shells and inside 3 m for grenades; wounds
spread to 18 m and beyond, with a thin tail past 46 m. These are counts, not probabilities: they say where the
killed men were, not what share of men at that distance died.

------------------------------------------------------------------------------------------------------------

## 3. Blast alone: lethal radii by charge

### 3.1 Criteria

| criterion                                 | value                                            | source          | tag |
|-------------------------------------------|--------------------------------------------------|-----------------|-----|
| Bowen 1968, 50 % lethality, long duration | 61.5 psi (424 kPa) reflected, 70 kg man, 14.7    | Bowen DASA 2113 | S   |
|                                           | psi ambient                                      |                 |     |
| Bowen duration term                       | P50 = 61.5 psi x (1 + 6.76 T^-1.064), T scaled   | Bowen 1968      | S   |
|                                           | ms                                               |                 |     |
| Bowen probit slope                        | c = 0.1788 (log-normal)                          | Bowen 1968      | S   |
| Bowen lung damage threshold               | 1/5 of the 50 % lethal pressure                  | Bowen 1968      | S   |
| Bowen body axis                           | along the wave: incident = reflected; across:    | Bowen 1968      | S   |
|                                           | incident +                                       |                 |     |
|                                           | dynamic = reflected                              |                 |     |
| Bowen example                             | 1 lb charge: lung threshold about 2 ft from the  | Bowen 1968      | S   |
|                                           | chest                                            |                 |     |
| Glasstone-Dolan, duration 0.1 s or more   | lung threshold 12 psi (8-15); severe 25 (20-30)  | Glasstone 1977  | S   |
|                                           | lethal threshold 40 (30-50); 50 % 62 (50-75);    | Table 12.38     |     |
|                                           | ~100 % 92                                        |                 |     |
| Glasstone-Dolan eardrum                   | threshold 5 psi; 50 % rupture 15-20 psi (over 20 | Glasstone 1977  | S   |
|                                           | years                                            |                 |     |
|                                           | old), 30-35 psi (under 20)                       |                 |     |

### 3.2 Worked table [W]

Method: Kinney-Graham free-air side-on overpressure Ps(Z) and positive duration td(Z); surface burst taken as
1.8 x charge; sea level. Standing man (side-on to the wave): Ps + q, with dynamic pressure q = 2.5 Ps^2 /
(7 Pa + Ps). Prone man, head or feet to the burst: Ps. Bowen P50 with the duration term; 99 % = P50 x 1.515,
1 % = P50 x 0.660 (probit c 0.1788, z 2.326). Lung threshold = P50 / 5. Eardrum: 5 psi and 17.5 psi. The
radius given is the outermost one where the level is met (scan from 30 m inwards). TNT equivalent.

| TNT kg | stand 99 % | stand 50 % | stand 1 % | lung thr. | prone 99 / 50 / 1 % | eardrum thr. / 50 % |
|--------|------------|------------|-----------|-----------|---------------------|---------------------|
| 0.05   | 0.13       | 0.14       | 0.15      | 0.20      | 0.10 / 0.11 / 0.12  | 2.1 / 1.2           |
| 0.1    | 0.17       | 0.19       | 0.20      | 0.63      | 0.13 / 0.14 / 0.16  | 2.6 / 1.5           |
| 0.2    | 0.23       | 0.25       | 0.27      | 0.92      | 0.17 / 0.19 / 0.21  | 3.3 / 1.9           |
| 0.5    | 0.33       | 0.36       | 0.39      | 1.46      | 0.25 / 0.28 / 0.30  | 4.4 / 2.6           |
| 1      | 0.43       | 0.47       | 0.52      | 2.04      | 0.33 / 0.37 / 0.40  | 5.6 / 3.3           |
| 2      | 0.57       | 0.63       | 0.69      | 2.82      | 0.44 / 0.49 / 0.53  | 7.0 / 4.2           |
| 5      | 0.83       | 0.92       | 2.42      | 4.27      | 0.64 / 0.71 / 0.77  | 9.5 / 5.6           |
| 10     | 1.11       | 2.62       | 3.40      | 5.79      | 0.85 / 0.94 / 1.03  | 12.0 / 7.1          |

Check values, 1 kg surface burst [W]: 1 m 1528 kPa / 0.40 ms; 2 m 328 kPa / 1.18 ms; 3 m 128 kPa;
5 m 42 kPa / 2.62 ms.

Cautions:
- Kinney-Graham durations close to the charge (Z 0.3-1 m/kg^(1/3)) are very short and have a dip; the jumps
  at 5-10 kg (stand 50 % and 1 %) come from that fit, not from physics. Read the 5-10 kg rows as about
  1.0-1.3 m for the 50 % ring [I].
- Bowen assumes a man against a reflecting surface or a long pulse; shell blast is a short pulse. Later work
  (Bass et al. 2008) suggests men tolerate short pulses better, so these radii are if anything large [I].
- Shell casings take part of the energy; a cased charge gives less blast than the same bare charge [I].

Reading [I]: blast alone kills only within about 0.5 m for charges up to 2 kg (grenades to 105 mm), and within
about 1-1.3 m for 5-10 kg (155 mm, 8 inch). Fragments set every ring that matters for infantry. Eardrums and
concussion reach a few metres.

------------------------------------------------------------------------------------------------------------

## 4. Per-round table

"Stated figure" is what a source says about the ring; "none found" means no US or British source with a ring
was reached. Filler and weight are given only where a source was opened; other figures are [?].

| round          | filler kg       | round kg        | stated figure   | definition      | posture   | source          |
|----------------|-----------------|-----------------|-----------------|-----------------|-----------|-----------------|
| Mk II hand     | ~0.05 TNT [?]   | 0.60 (21 oz)[S] | 30 yd (27)      | casualty radius | not given | FM 23-30 (1942) |
| grenade        |                 |                 | "radius", use   |                 |           | [S]             |
|                |                 | ~0.57 (20oz)[S] | "casualty";     | (safety-like)   |           | TM 9-1904 p117  |
|                |                 |                 | fragments to    |                 |           | [S]             |
|                |                 |                 | 500 yd+         |                 |           |                 |
| Mk II          |                 |                 | 10 yd (9)       | effective       | not given | small-he note   |
| (secondary)    |                 |                 | "quite          |                 |           | [S2]            |
|                |                 |                 | effective"      |                 |           |                 |
| Mk 3A2         | 0.23 TNT [?]    | -               | 2 m             | ECR, in the     | open      | FM 23-30 later  |
| offensive      |                 |                 |                 | open            |           | [S]             |
| M26 (post-war, | 0.16 Comp B [?] | -               | 10 m            | bursting radius | -         | FM 23-30 later  |
| compare)       |                 |                 |                 |                 |           | [S]             |
| No. 36 Mills   | ~0.07 [?]       | ~0.77 [?]       | 20-35 yd        | danger area     | -         | small-he note   |
|                |                 |                 |                 |                 |           | [?]             |
| rifle grenades | -               | -               | none found      | -               | -         | -               |
| 60 mm M49A2    | 0.15 (0.34 lb)  | 1.33 (2.94 lb)  | about 15 yd     | effective       | not given | FM 7-5 (1940)   |
| (US)           | [S]             |                 | (14); fragments | radius          |           | p205 [S]        |
|                | flake TNT       | [S]             | carry much      | of burst        |           | FM 17-20, FM    |
|                |                 |                 | further         |                 |           | 1-26 [S]        |
| 81 mm M43      | 0.55 (1.22 lb)  | 3.20 (7.05 lb)  | 25 yd (23) "80% | unclear         | -         | small-he note   |
| light          | [S]             |                 | frag radius"    |                 |           | [S2]            |
|                |                 | [S]             | effect as a 75  | in words        | -         | FM 1-26 [S]     |
|                |                 |                 | mm shell        |                 |           |                 |
| 81 mm heavy    | 2.03 (4.48 lb)  | 6.85 (15.1 lb)  | as a 105 mm     | in words        | -         | TM 9-1904 p142  |
| (early)        | [S]             |                 | (M45 / M56      |                 |           | [S];            |
|                |                 |                 | heavy)          |                 |           |                 |
|                |                 | [S]             |                 |                 |           | small-he note   |
|                |                 |                 |                 |                 |           | [S2]            |
| 81 mm WP       | -               | -               | 10 yd (9)       | bursting radius | -         | FM 17-27 (1942) |
|                |                 |                 |                 |                 |           | [S]             |
| 3-inch Stokes  | -               | -               | within 10 yd =  | direct hit      | -         | US mortar       |
| (interwar)     |                 |                 | direct hit      |                 |           | manual [S]      |
| 4.2 inch       | -               | -               | none read       | -               | -         | -               |
| chemical (HE)  |                 |                 | (AD0121957      |                 |           |                 |
|                |                 |                 | downloaded,     |                 |           |                 |
|                |                 |                 | not read)       |                 |           |                 |
| British 2 inch | -               | ~1.0 [?]        | none found      | -               | -         | -               |
| mortar         |                 |                 |                 |                 |           |                 |
| British 3 inch | -               | ~4.5 [?]        | none found      | -               | -         | -               |
| mortar         |                 |                 |                 |                 |           |                 |
| 37 mm M63 (US) | 0.039 (0.085    | 0.73 (1.61 lb)  | none found; 99  | kill chance     | open      | TM 9-1904 p173  |
|                | lb)             |                 | % 0, 66 % 0-1,  |                 |           | [S];            |
|                | flaked TNT [S]  | [S]             | 33 % 2-3 (hobby | rings           |           | wwiitanks [S2]  |
|                |                 |                 | site)           |                 |           |                 |
| 40 mm Bofors   | ~0.09 [?]       | ~0.9 [?]        | 99 % 2, 66 % 5, | kill chance     | open      | wwiitanks [S2]  |
| HE             |                 |                 | 33 % 13         | rings           |           |                 |
| 57 mm / 6-pdr  | -               | -               | none found      | -               | -         | -               |
| HE             |                 |                 |                 |                 |           |                 |
| 75 mm M48 (US) | 0.68 (1.49 lb)  | 6.62 (14.6 lb)  | about 400       | fragment count  | -         | TM 9-1904 p205  |
|                | TNT             |                 | effective       |                 |           | [S]             |
|                |                 |                 | fragments       |                 |           |                 |
|                | [S]             | [S]             | 10 x 30 yd (9 x | 50 % standing   | standing  | FM 6-40 (1945)  |
|                |                 |                 | 27)             |                 |           | [S]             |
|                |                 |                 | 5 x 30 yd;      | burst; safety   | -         | FM 101-10       |
|                |                 |                 | large frags 150 |                 |           | (1941) [S]      |
|                |                 |                 | yd              |                 |           |                 |
|                |                 |                 | 1-in-100 hit    | danger zone     | 2 sq ft   | Wound Ball.     |
|                |                 |                 | chance at ~100  |                 |           | p110 [S]        |
|                |                 |                 | ft              |                 |           |                 |
|                |                 |                 | (30 m)          |                 | exposed   |                 |
| 75 mm Mk I     | 0.74 (1.64 lb)  | -               | none            | -               | -         | TM 9-1904 p209  |
| (French type)  | [S]             |                 |                 |                 |           | [S]             |
| 76 mm / 3 inch | 0.39 (0.86 lb)  | ~5.8 (12.8 lb)  | 370 effective   | density,        | -         | TM 9-1904 p224  |
| M42A1          | TNT             |                 | fragments at 80 | uniform         |           | [S];            |
|                |                 |                 | ft,             |                 |           |                 |
|                | [S]; Mk IX 0.41 | [S]             | 244 at 200 ft   | sphere          |           | Wound Ball. T19 |
|                |                 |                 | (see section 5) |                 |           | [S]             |
|                | (0.91 lb) [S]   |                 |                 |                 |           |                 |
| 17-pdr HE      | -               | -               | none found      | -               | -         | -               |
| 25-pdr HE      | ~0.8 [?]        | ~11.3 [?]       | none found      | -               | -         | -               |
| 90 mm M71      | ~0.95 [?]       | ~10.6 [?]       | about 30 yd     | AA context      | -         | Ord. Field      |
|                |                 |                 | (27) effective  |                 |           | Guide v2        |
|                |                 |                 | bursting        |                 |           | p345 [S]; WB    |
|                |                 |                 | radius; 427     |                 |           | T19 [S]         |
|                |                 |                 | eff. frags      |                 |           |                 |
|                |                 |                 | at 80 ft        |                 |           |                 |
| 105 mm M1      | 2.18 [S2]       | ~15 [S2]        | 15 x 50 yd (14  | 50 % standing   | standing  | FM 6-40 (1945)  |
|                |                 |                 | x 46)           |                 |           | [S]             |
|                | (metal 12.8     |                 | 9 x 40 yd;      | burst; safety   | -         | FM 101-10       |
|                | [S2])           |                 | large frags 300 |                 |           | (1941) [S]      |
|                |                 |                 | yd              |                 |           |                 |
|                |                 |                 | 1-in-100 hit at | danger zone     | 2 sq ft   | Wound Ball.     |
|                |                 |                 | 100-150 ft      |                 |           | p110 [S]        |
|                |                 |                 | 99 % 4, 66 % 8, | kill chance     | open      | wwiitanks [S2]  |
|                |                 |                 | 33 % 20         | rings           |           |                 |
|                |                 |                 | lethal area     | MAE             | -         | spec: Zecevic   |
|                |                 |                 | ~500 m2 (r      |                 |           | [S2]            |
|                |                 |                 | 12.6)           |                 |           |                 |
| 4.5 inch (US)  | -               | -               | 16 x 55 yd      | 50 % standing   | standing  | FM 6-40 (1945)  |
|                |                 |                 | (estimated)     |                 |           | [S]             |
| British 4.5 /  | -               | -               | none found      | -               | -         | -               |
| 5.5 inch       |                 |                 |                 |                 |           |                 |
| 155 mm M107    | 6.86 [S2]       | ~43 [S2]        | 18 x 60 yd (16  | 50 % standing   | standing  | FM 6-40 (1945)  |
|                |                 |                 | x 55)           |                 |           | [S]             |
|                | (metal 36.3     |                 | 9 x 70 yd;      | burst; safety   | -         | FM 101-10       |
|                | [S2])           |                 | large frags 550 |                 |           | (1941) [S]      |
|                |                 |                 | yd              |                 |           |                 |
|                |                 |                 | lethal area     | MAE             | -         | spec: Peck [S2] |
|                |                 |                 | ~1015 m2 (r 18) |                 |           |                 |
| 8 inch         | -               | -               | 20 x 80 yd (18  | 50 % standing   | standing  | FM 6-40 (1945)  |
|                |                 |                 | x 73)           |                 |           | [S]             |
| 240 mm         | -               | -               | 25 x 100 yd     | 50 % standing   | standing  | FM 6-40 (1945)  |
|                |                 |                 | (estimated)     |                 |           | [S]             |
| 20 mm HE       | -               | -               | none found      | -               | -         | -               |

Notes on the table:
- The FM 6-40 ellipse is depth (along the line of fire) x width. An equal-area circle has radius sqrt(d x w)/2:
  75 mm 8.7 m, 105 mm 12.6 m, 155 mm 15.0 m, 8 inch 18.3 m [W]. The 105 mm figure matches the 500 m2 lethal
  area in the spec (r 12.6) closely [I].
- FM 6-40 (1939/40) gives 30 yd as the effective width of one 75 mm burst; barrage tables space 75 mm at
  15 yd and 105 mm at 20 yd when a close sheaf is wanted [S].

------------------------------------------------------------------------------------------------------------

## 5. Fall-off curves and posture factors

### 5.1 Fragment density against distance (Wound Ballistics 1962, Table 19 [S], scan partly garbled)

Effective fragments (58 ft-lb or more) and density per sq ft, uniform sphere assumed by the source.

| round       | at 80 ft (24 m)   | at 200 ft (61 m)  | fall-off exponent k [W] |
|-------------|-------------------|-------------------|-------------------------|
| 3-inch HE   | 370 (0.0046)      | 244 (0.0005)      | 2.42                    |
| 90 mm       | 427 (0.0053)      | 319 (0.0006)      | 2.38                    |
| 81 mm (a)   | 459 (0.0057)      | 169 (0.0003)      | 3.21                    |
| 81 mm (b)   | 614 (0.0076)      | 112 (0.0002)      | 3.97                    |

k = ln(density ratio) / ln(2.5). The source's own words: the wound factor falls off "something more than the
square of the distance" [S]. Lightest effective fragment for the 3-inch at 80 ft: about 29 gr (1.9 g) at about
943 ft/s [S]. 75 mm M48 side-spray panels (1938): hit density falls about 55 % from the 15 ft to the 120 ft
panel; fragment speeds about 27xx ft/s (perforating) and 3430 ft/s (penetrating) [S].

### 5.2 Worked casualty radii from those densities [W]

Method: N = A x d80 x F x (80 ft / r)^k; P(casualty) = 1 - exp(-N). A = presented area: standing 4.2 sq ft
(as the Wound Ballistics panel tables use), prone 1.0 sq ft (my assumption for a ground burst). F = 1 for the
sphere average, F = 3 for the side spray (half the source's "up to 6 times"). P is the chance of at least one
58 ft-lb hit: a casualty, not a death. Radii in m. Valid only as a shape; the near range (under 5 m) is an
extrapolation.

| round     | posture  | spray | 99 % | 50 % | 10 % | 1 %  |
|-----------|----------|-------|------|------|------|------|
| 3-inch HE | standing | avg   | 2.5  | 5.6  | 12.1 | 31.9 |
| 3-inch HE | standing | side  | 4.0  | 8.8  | 19.1 | 50.3 |
| 3-inch HE | prone    | avg   | 1.4  | 3.1  | 6.7  | 17.7 |
| 3-inch HE | prone    | side  | 2.2  | 4.8  | 10.5 | 27.8 |
| 90 mm     | standing | avg   | 2.6  | 5.7  | 12.7 | 34.1 |
| 90 mm     | standing | side  | 4.1  | 9.1  | 20.1 | 54.1 |
| 90 mm     | prone    | side  | 2.2  | 5.0  | 11.0 | 29.6 |
| 81 mm (a) | standing | avg   | 4.7  | 8.6  | 15.4 | 31.9 |
| 81 mm (a) | standing | side  | 6.7  | 12.0 | 21.6 | 45.0 |
| 81 mm (a) | prone    | avg   | 3.0  | 5.5  | 9.8  | 20.4 |
| 81 mm (b) | standing | avg   | 7.0  | 11.2 | 18.0 | 32.6 |
| 81 mm (b) | prone    | avg   | 4.9  | 7.8  | 12.6 | 22.7 |

Check against the stated rings [I]: the standing 50 % radii (6-12 m) fit the FM 6-40 ellipses (75 mm half-width
14 m, equal-area 8.7 m) and the 60 mm "15 yd". The 1 % radii (30-50 m) fit the Wound Ballistics danger zone of
about 30 m (100 ft) for the 75 mm and the Bougainville tail past 46 m.

### 5.3 Posture and burst type

| factor                               | finding                                                        | tag |
|--------------------------------------|----------------------------------------------------------------|-----|
| prone against standing               | no US / British wartime number found; worked above: prone      | W   |
|                                      | radii about 0.55-0.7 x standing for the same P                 |     |
| foxhole / slit trench                | no number found; FM 5-15 says holes give protection from       | S   |
|                                      | fragments (in words)                                           |     |
| downward fragments                   | the most effective part of a ground burst (FM 6-40)            | S   |
| side spray                           | 15-20 deg band carries most fragments; up to 6 x average       | S   |
| tree bursts                          | 11.5 % of bursts at Bougainville                               | S   |
| air burst against ground burst       | no factor found in the sources opened                          | -   |
| delay fuze                           | used against targets in cover; fragmentation reduced (words)   | S   |
|                                      | (TM 9-1904 p146)                                               |     |

------------------------------------------------------------------------------------------------------------

## 6. What could not be found

- A stated sure-kill (near 100 %) radius for any US or British round. No such figure exists in the wartime
  manuals opened; every ring is a casualty ring.
- British data: the 1936 Text Book of Ammunition (in the local corpus) was not searched for ranges; no ORS /
  AORG lethal areas; no figures for the No. 36, 2 inch, 3 inch, 6-pdr, 17-pdr, 25-pdr, 4.5 inch, 5.5 inch.
  The Copp 21 Army Group OR papers give only the mortar share of casualties (over 70 %).
- Beebe and DeBakey (1952) not reached. BRL Terminal Ballistic Data (1945) vols. cited by others, not reached.
  TM 9-1907 (1948) not reached.
- 20 mm, 40 mm, 57 mm, 76 mm, 4.2 inch rings: none from a primary source.
- Air burst against ground burst factor; prone factor from a source.
- Kokinakis-Sperrazza parameter values (classified in the open copy).
- Access: apps.dtic.mil refused automated fetches (403). It was not worked around; DTIC reports were read from
  archive.org's own DTIC_* items (separate public copies). The Borden chapter host no longer resolves (DNS), so
  its Wayback copy was used; nothing else used Wayback.
- Scans: FM 6-40 (1945) radius-of-large-fragments column partly illegible (105 mm, 4.5 inch, 8 inch, 240 mm);
  Wound Ballistics Table 19 and Borden Table 2-6 are garbled in the OCR.

------------------------------------------------------------------------------------------------------------

## 7. Sources

1.  FM 6-40 Field Artillery Gunnery (1945), p12-13  https://archive.org/details/Fm6-401945
2.  FM 6-40 (1939 / 1940) and FM 101-10 (1941) par 191; local corpus, archive.org scans
3.  TM 5-223C (mines; ECR and danger-area definitions); local corpus
4.  Ordnance Field Guide vol. 2 (1944), p345, p452-453; local corpus
5.  FM 23-30 Hand and Rifle Grenades (1942), local corpus; later FM 23-30 via bulletpicker.com
6.  FM 7-5 (1940) p205; FM 1-26 (1944); FM 17-20 (1942); FM 17-27 (1942); local corpus
7.  TM 9-1904 Ammunition Inspection Guide (1944), p117, p139, p142, p146, p153, p173, p205, p209, p224
    https://archive.org/details/TM9-1904
8.  TM 9-1900 Ammunition, General  https://archive.org/details/TM9-1900-nsia
9.  Wound Ballistics (Medical Dept., US Army, 1962), p110-111, Tables 4, 5, 19, 105, 106
    https://archive.org/details/DTIC_ADA291697
10. Kokinakis and Sperrazza, BRL Report 1269 (1965)  https://archive.org/details/DTIC_AD0359774
11. Bowen, Fletcher and Richmond, DASA 2113 (1968)  https://archive.org/details/DTIC_AD0693105
12. Richmond and White (1962)  https://archive.org/details/DTIC_AD0293875
13. Meyers, BRL TN 1510 (1963)  https://archive.org/details/DTIC_AD0612041
14. 75 mm shell M48 (T3) panel and pit tests (1938)  https://archive.org/details/DTIC_AD0702233
15. Glasstone and Dolan, The Effects of Nuclear Weapons (1977), Table 12.38
    https://archive.org/details/DTIC_ADA087568
16. Bellamy and Zajtchuk (eds.), Conventional Warfare: Ballistic, Blast and Burn Injuries (Borden Institute
    1991), ch1-2; Wayback copy (original host dead)
17. Smith and Bellamy, AMMA journal article on wartime wound causes (PDF)
18. NATO 79 J criterion paper, 25IESSE-0029 (denix.osd.mil)
19. Al Ameri and Elek (2022), lethal area of fragmenting projectiles (open-access journal)
20. Copp, Counter-mortar operational research in 21 Army Group; Operational research and 21 Army Group
    https://terrycopp.com/wp-content/uploads/2017/05/counter-mortar-operational-research-in-the-21-army-group.pdf
    https://terrycopp.com/wp-content/uploads/2017/05/operation-research-and-21-army-group.pdf
21. Bougainville wound report (1944)  https://archive.org/details/46921110R (downloaded, used via source 9)
22. WWII Vehicle and Gun Database  https://wwiitanks.co.uk/FORM-Gun_Data.php?I=12 (hobby site, method unstated)
23. robz-small-he-research.md and robz-blast-redesign-spec.md (earlier notes; their figures marked S2 here)

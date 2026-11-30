# RobZ: real HE ranges against men, Soviet / German / Japanese / Italian / Finnish sources

| field     | value                                                                                           |
|-----------|-------------------------------------------------------------------------------------------------|
| date      | 2026-11-29                                                                                      |
| scope     | sure-kill, 50 % and wounding ranges of HE rounds against men, with each source's definitions    |
| sources   | Soviet, German, Japanese, Italian, Finnish (plus US/UK wartime reports ON those armies' rounds) |
| not here  | US and British own rounds (covered by the other researcher)                                     |
| status    | research only; nothing in the mod changed; not checked by a second reader                       |
| builds on | robz-small-he-research.md, robz-fragment-inputs.md, robz-blast-redesign-spec.md (sec. 11-13)    |

Tags: [S] stated in a source opened in this job; [S2] stated in a secondary source that quotes or cites it;
[W] worked out here (method shown); [?] not confirmed (seen without a source, or from memory).
Source numbers in brackets, e.g. (1), point to section 7.
Table column "src" holds the tag, then the source number ("S2 26" = [S2], source 26). In that column "F" marks
a forum or hobby-site figure, to be read as [?]; "-" means no figure was stated.

Main finds in one line each:
- The 1947 Soviet ammunition textbook (Tretyakov) was opened in full: lethal fragment = 10 kgm (98 J) and
  4-5 g, effective area = mean density 0.5 lethal hits, tables of areas for 45-152 mm shells and 50-120 mm
  bombs, a table of German Splitterwirkung figures, fragment counts, and a blast pressure formula.
- The 1945 Soviet Artillery Academy grenade textbook was opened: "radius of lethal action" and "radius of
  fragment fly-out" for every Soviet grenade, the German M24 and M39, Japanese and Czech grenades.
- The 90 % / 50 % zone definitions are confirmed only through secondary quotes (1953 "Artilleriya").
- Nothing in any eastern source gives a share KILLED: every zone counts men "put out of action".

------------------------------------------------------------------------------------------------------------

## 1. Soviet definitions and criteria

### 1.1 The lethal fragment ("uboynyy oskolok")

| item                        | figure / words                                                          | src  |
|-----------------------------|-------------------------------------------------------------------------|------|
| definition                  | fragments "able to put a living target out of action" (vyvesti iz       | S 1  |
|                             | stroya) or to hit vital parts of an aircraft                            |      |
| energy at impact, man       | 10 kgm (= 98 J) and mass not under 4-5 g; "based on experience so far"  | S 1  |
| specific energy, man        | about 15 kgm/cm2 at a fragment mass of not under 4-5 g (war experience) | S 1  |
| same, grenade textbook      | specific energy at impact not under 15 kgm/cm2 (mv^2/2 per unit area)   | S 2  |
| proving-ground rule         | count as lethal all fragments that pierce a wooden shield one inch      | S 1  |
|                             | thick, plus 50 % of those that stick in it (historic rule, p. 27)       |      |
| foreign figures (1947 book) | France 5 kgm light wound, 10.32 kgm mortal wound; Germany 8 kgm wound,  | S 1  |
|                             | 2 kgm contusion; "armies do not yet agree" on the minimum               |      |
| optimum shell fragmentation | 50-55 fragments of 4-5 g and up per kg of shell metal                   | S 1  |
| later Soviet practice       | about 5 g after the war, from about 1 g in the 1960s (a blog reading    | S2 9 |
|                             | of the 1953 "Artilleriya")                                              |      |
| radius of lethal action     | "ubojnyj interval": distance at which a fragment still has lethal       | S 1  |
| (radius porazheniya)        | energy; depends on fragment speed, mass and shape                       |      |
| initial fragment speed      | roughly constant, 500 to 1000 m/s for different shells                  | S 1  |
| density of hits             | "plotnost porazheniya" = number of lethal fragments per 1 m2            | S 1  |

### 1.2 Zones

| term (ASCII)                         | definition as stated                                               | src     |
|--------------------------------------|--------------------------------------------------------------------|---------|
| ploshchad deystvitelnogo porazheniya | area round the burst with mean density of hits ("plotnost          | S 1     |
| (area of effective destruction),1947 | porazheniya") equal to 0.5; drawn as a rectangle, long side across |         |
|                                      | the line of fire; depth 1/7 to 1/2 of the width                    |         |
| tables 26 and 44 of the same book    | headed "areas abundantly hit by fragments" (obilno porazhaemye);   | S 1     |
|                                      | the book says German and Soviet figures differ mainly in where     |         |
|                                      | they draw that border                                              |         |
| zona sploshnogo porazheniya          | "at least 90 % of targets hit"; for 152 mm OF-530: "probability    | S2 9,10 |
| (continuous destruction)             | of a fragment hitting a standing figure 90 %" (rostovaya figura)   |         |
| zona deystvitelnogo porazheniya      | "at least 50 % of targets hit"; 152 mm: probability of a fragment  | S2 9,10 |
| (effective destruction)              | hitting a standing figure 50 %                                     |         |
| privedennaya zona porazheniya (PZP)  | reduced zone: the area inside which a hit is taken as certain      | S 11    |
| (reduced zone)                       | (G about 1) and outside as nil, equal in area to the real spread;  |         |
|                                      | method by Milgram and Erokhin, used in Soviet manuals              |         |
| three-step law (modern)              | R1: G >= 0.95; R0.5: G >= 0.5; R0: no target surely hit; G(r)      | S 11    |
|                                      | piecewise linear between them                                      |         |
| Rsp / Rep / Rp / Rro (hobby article) | continuous >= 70 %, effective 50 %, outer 20 %, fly-out ~0 %;      | F 12    |
|                                      | target a standing man 1.8 x 0.6 m; NOT the official thresholds     |         |
| radius razleta oskolkov              | fly-out radius: how far single fragments still go (grenades: to    | S 2     |
|                                      | 200 m); a safety figure, not a casualty figure                     |         |

Burst conditions stated with the zones:
- Fuze set to instantaneous (oskolochnoe) action, burst on impact; the rectangles are for impact bursts [S] (1).
- Angle of fall matters: at small angles most fragments fly to the sides, the nose and base sprays fly
  forward and back; steeper fall gives more depth [S] (1). German table (sec. 2) splits at 25 degrees.
- Crater depth matters: 76 mm best at 15-20 cm crater; at 35 cm the fragment effect halves; at 45 cm it is
  "nil" (typical of delay fuzes at falls over 30 degrees). For 122 mm the matching depths are 25, 45 and
  75 cm. Soft ground worse, stony ground better (stone splinters add) [S] (1).
- About half the fragments of a 122 mm impact burst go into the sky or the ground [S2] (13).
- Shell sprays: nose about 20 %, side wall about 70 %, base about 10 % of fragments [S] (1).

------------------------------------------------------------------------------------------------------------

## 2. German definitions and criteria

| item                                | figure / words                                                  | src  |
|-------------------------------------|-----------------------------------------------------------------|------|
| German wound criterion              | 8 kgm (about 78 J) wound; 2 kgm (about 20 J) contusion          | S2 1 |
|                                     | (as quoted in the Soviet 1947 textbook; German original unread) |      |
| "wirksamer Splitter" board test     | not found                                                       | ? -  |
| Splitterwirkung table (German data) | metres to the sides / forward / back, by angle of fall and fuze | S2 1 |
|                                     | (Soviet table 27 "po nemetskim dannym"; German leaflet unread)  |      |
| D 498 "Splitterwirkung der          | German leaflet on fragment effect of HE shells; page refused    | - 14 |
| Sprenggranaten"                     | the fetch (HTTP 401); not read                                  |      |

Table 27 of (1), German data, metres. Fuze "instant" = Aufschlag, burst on impact; "delay" = burst after a
ricochet at up to 10 m height; "time" = time fuze, burst at up to 10 m.

| shell      | fall angle | fuze    | sides | forward | back | note                                |
|------------|------------|---------|-------|---------|------|-------------------------------------|
| 7.5 cm HE  | under 25   | instant | 20    | 6       | 3    |                                     |
| 7.5 cm HE  | over 25    | instant | 20    | 10      | 5    |                                     |
| 7.5 cm HE  | -          | delay   | 12    | 10      | 5    | after ricochet                      |
| 10.5 cm HE | under 25   | instant | 30    | 10      | -    | de.wikipedia leFH 18: 10 fwd, 30-35 |
| 10.5 cm HE | over 25    | instant | 40    | 10      | -    | sides [S2, uncited] (15)            |
| 10.5 cm HE | -          | delay   | 30-40 | 10-15   | -    |                                     |
| 10.5 cm HE | -          | time    | 30-40 | 0-15    | -    |                                     |
| 14.9 cm HE | under 25   | instant | 50    | 20      | 6    | de.wikipedia sFH 18: 15 fwd, 40-50  |
| 14.9 cm HE | over 25    | instant | 60    | 23      | 7    | sides, 3 back [S2, uncited] (16)    |
| 14.9 cm HE | -          | delay   | 50-60 | 26      | 0    |                                     |
| 14.9 cm HE | -          | time    | 50-60 | 26      | 0    |                                     |
| 21 cm HE   | under 25   | instant | 80    | 30      | -    |                                     |
| 21 cm HE   | over 25    | instant | 50    | 75      | -    |                                     |
| 21 cm HE   | -          | time    | 90    | 80      | -    |                                     |

- "Sides" is not said to be per side or total; the Soviet table 26 (frontage 30 m for the 76 mm) is a total
  width, and the German 20 m for 7.5 cm sits below it, so German "sides" is most likely per side [I].
- The German figures are much wider than the Soviet effective areas of the same calibre (7.5 cm: 20 to the
  side and 6-10 forward against Soviet 76 mm 30 x 5 total): the book says the German border is drawn
  further out ("abundantly hit" defined differently) [S] (1).

Allied intelligence on German rounds:

| round                      | figure                               | what it is called        | src   |
|----------------------------|--------------------------------------|--------------------------|-------|
| Stielhandgranate 24        | 12 to 14 yd (11-13 m)                | "effective blast radius" | S 17  |
| Stielhandgranate 24        | filler 6 oz (170 g), total 1 lb 5 oz | -                        | S 17  |
| Eihandgranate 39           | 16 yd (14.6 m)                       | effective blast radius   | S2 18 |
| Eihandgranate 39           | total 12 oz; "high proportion of a   | -                        | S 19  |
|                            | low-grade high explosive"            |                          |       |
| 2 cm AA shell              | 33-43 ft along flight, 10-23 ft side | "area of burst"          | S 20  |
| 3.7 cm AA shell            | 33-66 ft along flight, 36 ft side    | "area of burst"          | S 20  |
| 8.8 cm AA shell            | 39 ft along flight, 98 ft side       | "area of burst"          | S 20  |
| 5 cm and 8 cm mortar bombs | no radius in MIS Special Series 14   | -                        | S 21  |

The AA figures are air bursts, no definition given, "from a reliable source".

------------------------------------------------------------------------------------------------------------

## 3. What "hit", "wounded" and "lethal" mean; shares killed

- Soviet "porazhenie" (destruction) of a man = a hit by at least one lethal fragment, and the lethal
  fragment is defined by putting a man "out of action" (vyvod iz stroya), not by killing him [S] (1).
  So the 90 % zone is "90 % of standing figures get at least one lethal hit", i.e. out of action (killed or
  wounded), not 90 % dead.
- The 1945 grenade textbook's "radius ubojnogo deystviya oskolkov" (radius of lethal action of fragments)
  uses the same lethal-fragment sense: wounding counts [S] (2). Its "radius razleta" is the fly-out
  (safety) distance [S] (2).
- The effective area of 1947 is a fragment density (0.5 lethal hits per m2 mean) [S] (1). [W] If a standing
  man presents 0.5-0.9 m2, the expected lethal hits at the border are 0.25-0.45 and the chance of at least
  one (Poisson, 1 - e^-n) 22-36 %; if the 0.5 is meant per target figure, 39 %. Either way the border is
  near the later "50 %" border, as the 1953 definition says.
- Hit area: the 1953 definitions use a standing figure ("rostovaya figura") [S2] (9). Kneeling and prone
  shares in a blog model: one fragment in the figure 65 % kneeling, 34 % prone at the same spot [F] (9).
- Shares KILLED among those hit, or killed to wounded: not stated in any eastern source opened. Not found.
- German: 8 kgm "wound", 2 kgm "contusion" [S2] (1); the US reports give only "effective" or "blast" radii,
  undefined [S] (17, 18).

------------------------------------------------------------------------------------------------------------

## 4. Per-round table

Columns: filler and body in kg; "stated" as given; "def" = the source's own term; posture as stated.
Equivalent-circle radius r_eq = sqrt(area / pi) [W] is given for rectangles so they can be set against the
mod's radii; it is NOT a stated figure.

### 4.1 Hand grenades and grenade-like rounds

| round                  | filler kg | total kg | stated figure                 | def (own term)              | src   |
|------------------------|-----------|----------|-------------------------------|-----------------------------|-------|
| offensive grenades     | -         | -        | 5-10 m                        | radius of destruction       | S 2   |
| (class, Soviet 1945)   |           |          |                               | (porazheniya oskolkami)     |       |
| defensive grenades     | -         | -        | 25-30 m                       | fly-out radius of LETHAL    | S 2   |
| (class, Soviet 1945)   |           |          |                               | fragments                   |       |
| F-1                    | 0.05-0.06 | 0.60     | 20-25 m                       | radius of lethal action     | S 2   |
| F-1                    |           |          | up to 200 m                   | fly-out, single large frags | S 2   |
| F-1                    |           |          | 7 m                           | "continuous destruction"    | ? 22  |
| F-1                    |           |          | 15 yd (13.7 m)                | lethal radius (US 1946)     | S2 23 |
| F-1                    |           |          | "no more than 5 m"            | hobby calculation           | F 12  |
| RGD-33 without jacket  | 0.14      | 0.50     | up to 5 m                     | radius of lethal action     | S 2   |
| RGD-33 without jacket  |           |          | up to 25 m                    | fly-out of single fragments | S 2   |
| RGD-33 with jacket     | 0.14      | 0.75     | up to 25 m                    | radius of lethal action     | S 2   |
| RGD-33 with jacket     |           |          | up to 100 m                   | fly-out of single fragments | S 2   |
| RG-41                  | 0.15      | 0.44     | 5 m / 15-20 m                 | lethal action / fly-out     | S 2   |
| RG-42                  | 0.11-0.12 | 0.40     | 5 m / 15-20 m                 | lethal action / fly-out     | S 2   |
| Stielhandgranate 24    | 0.18      | 0.50     | up to 5 m / up to 15 m        | lethal action / fly-out     | S 2   |
| Stielhandgranate 24    | 0.17      | 0.60     | 12-14 yd (11-13 m)            | effective blast radius (US) | S 17  |
| Eihandgranate 39       | 0.11      | 0.24     | up to 5 m / up to 15 m        | lethal action / fly-out     | S 2   |
| Eihandgranate 39       |           |          | 16 yd (14.6 m)                | effective blast radius (US) | S2 18 |
| German grenade 30      | 0.03      | 0.25     | none stated                   | (rifle / hand, 30 mm)       | S 2   |
| Japanese Type 91       | 0.054     | 0.52     | none stated                   | (hand and 50 mm discharger) | S 2   |
| Japanese Type 97       | 0.055     | 0.45     | none stated                   | -                           | S 2   |
| Japanese stick grenade | 0.05      | 0.56     | up to 15 m                    | radius of lethal action     | S 2   |
| (defensive, with grip) |           |          |                               |                             |       |
| Japanese 50 mm         | -         | 0.9      | 30 ft (9.1 m)                 | effective bursting radius   | S2 18 |
| discharger HE shell    |           |          |                               | (US bulletin 1943)          |       |
| Czech "MM" (used by    | 0.09      | 0.31     | 10-15 m                       | fly-out of single fragments | S 2   |
| Italy and Germany)     |           |          |                               |                             |       |
| Italian OTO / Breda    | -         | OTO 0.15 | none stated                   | -                           | S 2   |
| Italian OTO            |           |          | 4 m casualty; SRCM 10 m / 6 m | uncited web pages           | F 24  |
| Finnish egg m/32       | 0.06      | 0.56     | "15-20 m?" (site asks)        | effective range             | F 25  |
| Finnish stick m/32     | 0.20      | 0.48     | 10 m                          | effective range             | F 25  |
| F-1 (Finnish table)    | 0.05      | 0.57     | 7-20 m; 200 m large fragments | effective / dangerous       | F 25  |
| RGD-33 (Finnish table) | 0.135     | 0.5/0.75 | 10 m bare; 15-30 m jacket     | effective range             | F 25  |

### 4.2 Mortar bombs

| round                | filler kg | total kg | stated figure                  | def                           | src   |
|----------------------|-----------|----------|--------------------------------|-------------------------------|-------|
| Soviet 50 mm bomb    | -         | -        | 15-20 front x 6-8 deep         | effective area (density 0.5)  | S 1   |
| Soviet 82 mm O-832   | 0.40      | 3.1      | 25-30 front x 10-15 deep       | effective area (density 0.5)  | S 1   |
| Soviet 82 mm O-832   | 0.40      | 3.1      | 30 wide x 20 deep              | zone of destructive action,   | S2 26 |
|                      |           |          |                                | standing ("rostovye") targets |       |
| Soviet 82 mm         |           |          | 6 m continuous, 18 m effective | forum, no source              | F 27  |
| Soviet 120 mm OF-843 | -         | 15.9     | 50-60 front x 20-25 deep       | effective area, fuze instant  | S 1   |
| Soviet 120 mm OF-843 |           |          | "up to 30 m"                   | radius of destruction         | S2 13 |
| German 8 cm Wgr 34   | 0.53      | 3.5      | none found                     | -                             | - 21  |
| German 5 cm Wgr 36   | -         | 0.9      | none found                     | -                             | - 21  |
| German 12 cm         | -         | -        | none found                     | -                             | - -   |
| German 8 cm bouncing | -         | -        | described (air burst aim),     | Soviet 1947 text              | S 1   |
| bomb (Wgr 39)        |           |          | "did not see wide use"         |                               |       |

Filler and weight of the 82 mm: 82 mm mortar manual (1976, for the 1937, 1941 and 1943 mortars), appendix 1:
frag bomb 3.1 kg, bursting charge 0.4 kg [S] (26).
Equal-area circle radius r_eq = sqrt(front x deep / pi) [W]: 50 mm 5.4-7.1 m; 82 mm effective area 8.9-12.0 m;
82 mm 30 x 20 zone 13.8 m; 120 mm 17.8-21.9 m.

### 4.3 Gun and howitzer shells (fuze instant, impact burst unless said)

Soviet table 26 of (1): "areas abundantly hit", border = mean density 0.5 lethal hits.

| round                    | filler kg  | body kg [W] | frags >1 g | frags >4 g | stated area m | r_eq m [W] | src |
|--------------------------|------------|-------------|------------|------------|---------------|------------|-----|
| 37 mm frag (Soviet)      | -          | -           | 63         | 29         | -             | -          | S 1 |
| 37 mm frag-tracer (Ger.) | -          | -           | 79         | 11         | -             | -          | S 1 |
| 45 mm O-240 (frag)       | -          | 1.2-2.1     | 190-320    | 80-107     | 15 x 2        | 3.1        | S 1 |
| 50 mm frag (German)      | -          | 1.6         | 230        | 118        | -             | -          | S 1 |
| 57 mm frag               | -          | -           | -          | -          | 20 x 3        | 4.4        | S 1 |
| 76 mm OF (OF-350)        | 0.62 (a)   | 5.1         | 845        | 320        | 30 x 5        | 6.9        | S 1 |
| 107 mm OF                | -          | 14.6        | 1050       | 570        | 35 x 7        | 8.8        | S 1 |
| 122 mm OF (OF-462)       | 3.6-3.8(b) | 20          | 1400       | 590-895    | 40 x 8        | 10.1       | S 1 |
| 152 mm OF (OF-530)       | -          | 33          | 1850-2100  | 1050-1280  | 50 x 10       | 12.6       | S 1 |

body kg [W] = (fragments over 4 g) / (fragments over 4 g per kg of shell metal), table 25 of (1).
(a) robz-fragment-inputs.md (6.2 kg shell, 0.621 kg filler). (b) valka / War Thunder pages, 3.67 kg [S2].

The same book, ricochet bursts at the best height (table 29 of (1)): 45 mm 10 x 2 at 0.5-2 m; 76 mm 20 x 3 at
1.5-3 m; 107 mm 25 x 3 at 2-5 m; 122 mm 35 x 4 at 2-5 m; 152 mm 50 x 6 at 3-6 m [S].

Zones with the 90 % / 50 % definitions (all secondary):

| round              | continuous (90 %) | r_eq [W] | effective (50 %) | r_eq [W] | lethal frags     | src    |
|--------------------|-------------------|----------|------------------|----------|------------------|--------|
| 76 mm OF-350       | 8 x 5             | 3.6      | 30 x 15          | 12.0     | 600-800 over 1 g | S2? 13 |
| 76 mm OF-350       | -                 | -        | "about 15 m"     | -        | about 870        | S2? 28 |
|                    |                   |          | effective radius |          |                  |        |
| 107 mm OF-420      | 14 x 6            | 5.2      | 40 x 20          | 16.0     | -                | S2 29  |
| 152 mm OF-530 (RGM | 20 x 10           | 8.0      | 70 x 30          | 25.9     | -                | S2 9   |
| fuze, instant)     |                   |          |                  |          |                  |        |
| 152 mm OF-540      | -                 | -        | 50 x 10 (postwar | 12.6     | -                | S2 9   |
|                    |                   |          | 5 g criterion)   |          |                  |        |

- 76 mm rows: the web pages give no source (13) or no footnote (28); "S2?" = treat as weak.
- 107 mm: ru.wikipedia cites Shunkov, "Oruzhie Krasnoy armii", 1999 (29).
- 152 mm: a blog citing "Artilleriya", ed. Chistyakov, 1953 (9).
- German 7.5 cm (Sprgr 34), 10.5 cm, 15 cm: see the German table in section 2. 8.8 cm, 3.7 cm, 2 cm ground
  use: none found (AA air-burst only, section 2). 85 mm O-365: none found.

------------------------------------------------------------------------------------------------------------

## 5. Fall-off rules, posture factors, blast-only radii

### 5.1 Fall-off with distance

- Soviet classic: hit density falls with distance because the number of fragments per m2 falls with the
  sphere area (1/r^2) and fragments lose speed until under 10 kgm; the "ubojnyj interval" is where a
  fragment drops below lethal energy [S] (1). No formula for density versus distance was printed in (1).
- Reduced zone (PZP): treat the spread as G = 1 inside an equal-area zone and 0 outside (Milgram, Sarkisyan;
  Milgram and Erokhin method used in Soviet manuals) [S] (11).
- Three-step piecewise-linear law: G >= 0.95 to R1, linear down through G = 0.5 at R0.5, to 0 at R0
  [S] (11). This is exactly the "sure zone, then rings of falling chance" the mod plans.
- The coordinate law of destruction ("koordinatnyj zakon porazheniya") in the exponential form
  G(r) = exp(-r^2 / R^2) is the usual textbook form [?] (memory; the 2025 article mentions the law and
  several approximations as close to each other, without printing that form) (11).
- [W] Read together, the Soviet pairs give a ratio of effective (50 %) to continuous (90 %) frontage of
  2.9-3.75 (76 mm 30/8, 107 mm 40/14 = 2.9, 152 mm 70/20 = 3.5), and of areas 9-11. So the 50 % border is
  about 3 x the 90 % border in radius.

### 5.2 Posture and shelter

- No Soviet or German posture factor table was found in the sources opened.
- Blog model on the 1953 data: chance of at least one fragment in the figure at the same spot 65 % kneeling,
  34 % prone; a full-profile trench is hit only by a burst in or at the trench [F] (9).
- Grenade textbook: defensive grenades must be thrown from cover, because lethal fragments reach 25-30 m [S] (2).

### 5.3 Blast only (fugasnoe deystvie, Luftstoss)

- Formula (12) of (1): peak air-blast pressure p_m = 120 (w^(1/3) / R)^2.6, p_m in atm, w = charge kg,
  R = m [S] (1). The same page: blast radius of small and medium calibres is "much smaller than the radius
  of effective fragment destruction" [S] (1).
- [W] Check against the usual free-air curve: at R / w^(1/3) = 2 the formula gives 20 atm, the Sadovsky
  form [?] gives about 2 atm; at 6 it gives 1.1 against about 0.25 atm. Formula (12) is far higher than the
  free-air figures; it was used for aircraft structures and should not be used for men.
- Sadovsky (free air, kgf/cm2): dp = 0.84 Z^-1 + 2.7 Z^-2 + 7 Z^-3, Z = R / q^(1/3) (q TNT kg; ground
  burst q x 2) [?] (memory; no source page opened in this job).
- Lethal overpressure thresholds for men: no Soviet threshold for short HE pulses found. Civil-defence books
  give thresholds for long nuclear pulses only (a page opened lists zones of building damage 10-50 kPa) [S]
  (30); those do not apply to shell blast.
- [W] Using Sadovsky with a high threshold (lung lethality from short pulses in the order of 5-10 atm [?]):
  Z of about 0.9-1.2, so a pure-blast lethal radius of about 1 x q^(1/3): F-1 0.4 m, M24 0.55 m, 82 mm
  0.75 m, 76 mm 0.85 m, 122 mm 1.5 m. Blast alone is a contact-range killer for all these rounds.

------------------------------------------------------------------------------------------------------------

## 6. Not found

- The wartime Soviet "Spravochnik ofitsera nazemnoy artillerii", "Kurs artillerii" ammunition volume and the
  1949 manual "Boepripasy k 76-mm orudiyam" (cited by ru.wikipedia, p. 132): not online in readable form.
- Primary text of the 90 % / 50 % definitions (Chistyakov 1953): only blog quotes.
- German primary: the D 498 leaflet (refused, HTTP 401), any H.Dv. 481 sheet with Splitterwirkung, the
  German "wirksamer Splitter" definition or board test, any 5 / 8 / 12 cm Wurfgranate figure, 2 cm Sprgr
  ground effect.
- Japanese: no radius for Type 91, 97, 99 grenades in TM-E 30-480 (grenade chapter) or the Soviet 1945 book;
  no figure for 70 / 75 mm guns or 81 / 90 mm mortars.
- Italian: TM-E 30-420 (1943) and the British Handbook of Enemy Ammunition (part 8) were searched in full
  text: no radius figures.
- Finnish: no primary; only a hobby site.
- Posture factors (Soviet norms for troops in trenches), shares killed among men hit, killed-to-wounded
  ratios from fragments: none.
- The 82 mm 1976 manual sentence "30 m wide, 20 m deep for standing targets" was seen in a search snippet of
  that document; the page itself was not located in the scan (S2).

------------------------------------------------------------------------------------------------------------

## 7. Sources

Kinds: P primary (manual, textbook, wartime report), S secondary citing one, F forum, blog or hobby site.
Numbers 3 to 8 are not used. Two Soviet books sit on ukr.bulletpicker.com under Cyrillic file names; the
names are given in transliteration (the folder is https://ukr.bulletpicker.com/pdf/).

1  (P) Tretyakov G. M., "Boepripasy artillerii", 2nd ed., Voenizdat, Moscow 1947 (1st ed. 1940).
       Lethal fragment p. 107; formula (12) and fragmentation p. 136-137 (table 25); fragment sprays and
       effective area p. 139-141 (tables 26, 27); table 29 p. 143; mortar bombs p. 222-223 (table 44);
       board rule p. 27. File "Boepripasy Artillerii (1947).pdf" in the folder above.
2  (P) "Ruchnye granaty", textbook for the Artillery Academy, 1945 (author's name on the signature marks:
       Katugin [?]). Classes p. 26; RGD-33 p. 33; F-1 p. 37; RG-41 p. 38; RG-42 p. 41; M24 p. 58; M39 p. 61;
       Japanese p. 78-81; Italian p. 86-87; Czech p. 89. File "Ruchnye gnaty (1945).pdf" (sic) in the folder.
9  (F) afirsov, LiveJournal blog, on "Artilleriya", ed. Chistyakov, 1953.
       https://afirsov.livejournal.com/272139.html
10 (S) search-engine summary quoting the same 152 mm zones; see (9).
11 (S) Buravlev A. I., zone approach to hit assessment, "Vooruzhenie i ekonomika" 2025 no. 2(72), p. 25-36.
       https://viek.ru/72/vie_25_2(72)-025-036.pdf
12 (F) weaponland.ru, "Raschet porazhayushchikh vozmozhnostey oskolochnykh min i granat" (hobby article).
       https://weaponland.ru/publ/raschet_porazhajushhikh_vozmozhnostej_oskolochnykh_min_i_granat/12-1-0-1126
13 (F) don1942.ru, "Artilleriyskoe usilenie", 2018 (no sources given).
       https://don1942.ru/klyatve-ostalis-verny/item/klatva-4-3
14 (-) D 498 "Splitterwirkung der Sprenggranaten" (page refused the fetch, HTTP 401; not read).
       http://michaelhiske.de/Wehrmacht/Heer/D_HEER/D0498/498.HTM
15 (S) de.wikipedia, 10,5-cm-leichte Feldhaubitze 18 (Splitterwirkung sentence has no footnote).
16 (S) de.wikipedia, 15-cm-schwere Feldhaubitze 18 (Splitterwirkung sentence has no footnote).
17 (P) MIS Special Series No. 14, German Infantry Weapons, 25 May 1943, Stielhandgranate 24.
       https://lonesentry.com/manuals/german-infantry-weapons/stielhandgranate.html
18 (P) as quoted in robz-small-he-research.md (US Bulletin No. 59, 1944; US Intelligence Bulletin May 1943,
       grenade dischargers).
19 (P) MIS Special Series No. 14, egg hand grenade.
       https://lonesentry.com/manuals/german-infantry-weapons/egg-hand-grenade-eierhandgranate.html
20 (P) Tactical and Technical Trends No. 40, 16 Dec 1943, "Area Burst of German AA Shells".
       https://lonesentry.com/articles/ttt/area-burst-german-shells.html
21 (P) MIS Special Series No. 14, mortar ammunition, 8 cm and 5 cm mortar pages.
       https://lonesentry.com/manuals/german-infantry-weapons/mortar-ammunition.html
22 (?) ru.wikipedia F-1 (7 m sentence uncited), via robz-small-he-research.md.
23 (P) US Intelligence Bulletin June 1946, via robz-small-he-research.md.
24 (F) comandosupremo.com and en.wikipedia Breda Mod. 35 (search summaries; uncited).
25 (F) jaegerplatoon.net, Hand grenades and rifle grenades part 2 (Finnish hobby site, own tables).
       https://jaegerplatoon.net/GRENADES2.htm
26 (P) "Rukovodstvo po boevoy rabote podrazdeleniy 82-mm minometov", Voenizdat 1976 (covers the 1937, 1941
       and 1943 mortars), appendix 1 p. 137-138 [S]; the zone sentence only from a search snippet [S2].
       http://militera.lib.ru/manuals/0/pdf/ruk_minomet-82mm.pdf
27 (F) forum and blog pages quoted in a search summary (82 mm 6 / 18 m; 120 mm 25 / 60 m).
28 (S) ru.wikipedia, 76-mm divizionnaya pushka obr. 1942 (ZiS-3) (no footnote on the sentence).
29 (S) ru.wikipedia, 107-mm divizionnaya pushka obr. 1940 (M-60), citing Shunkov V. N., "Oruzhie Krasnoy
       armii", Minsk 1999.
30 (S) MChS, "Grazhdanskaya oborona", textbook, 2014.
       https://barsovo-r86.gosweb.gosuslugi.ru/netcat_files/userfiles/GO_i_ChS/2024/02/8/grazdanskaa-oborona-ucebnik.pdf
-  (P) TM-E 30-480 Handbook on Japanese Military Forces, 1944, grenade chapter (no radii).
       https://lonesentry.com/manuals/handbook-japanese-military/japanese-grenades.html
-  (P) TM-E 30-420 Handbook on Italian Military Forces, 1943 (full text searched, no radii).
       https://ia800404.us.archive.org/6/items/TME30-420/TME30-420.pdf
-  (P) Handbook of Enemy Ammunition, part 8 (full text searched, no radii).
       https://www.bulletpicker.com/pdf/Handbook-of-Enemy-Ammunition-08.pdf

Scratch copies of the downloaded books and their text extracts: E:\arsenal-tmp\wave11\east\.

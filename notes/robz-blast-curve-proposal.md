# RobZ: HE blast against men, real figures against the game, and a curve proposal

Later check of every explosive, rockets included, with one rule for all (2026-12-24): notes/robz-blast-realism-check.md.

| field      | value                                                                                       |
|------------|---------------------------------------------------------------------------------------------|
| date       | 2026-11-29; section 7 (option E) and the modern-file cells 2026-11-30                       |
| scope      | HE rounds against soldiers: what the real ranges mean, per-round table real against game,   |
|            | an R50 rule from filler and metal, three options for the fall-off, a pick                   |
| status     | notes only; no game file, no tool changed; nothing run in the game                          |
| builds on  | robz-blast-real-ranges-west.md, robz-blast-real-ranges-east.md, robz-blast-units.md,        |
|            | robz-open-items.md Q-58, Q-60, N-50; game data shell/.presets, robz/weapon.inc, the grenade |
|            | and mortar files; filler and metal kg from tools/blastscale/rules/robz.seed.inc             |
| arithmetic | E:\arsenal-tmp\wave11\curve\curve.js (node; prints every number below, draws the charts)    |
| charts     | E:\arsenal-tmp\wave11\curve\chart-grenade.png, chart-75mm.png, chart-152mm.png              |
| option E   | section 7: curve-e2.js, gen7.js and chart-e-*.png in the same folder                        |
| why sizes  | chart-e-why-sizes.png: today kill radius and real R against filler (section 7.5)            |
| option F   | section 8: curve-f.js, chart-f-*.png; F-long chosen, kill rule 8.6.1, cover 8.9             |

Tags: [S] stated in a source (as the source notes tag it), [S2] secondary, [W] worked out here (method
given), [?] not confirmed, [I] a judgement. The cells once marked "(modern file)" are filled from
robz-blast-real-ranges-modern.md (2026-11-30).

Correction 2026-11-30 (section 7.1): the "real R50" figures of sections 3 and 4 are lethal-area radii R
(the radius of a disc with the lethal area), not 50 % rings. The real R50 is 0.833 x those figures.
Sections 3-6 are kept as written; section 7 uses the corrected sizes.

The man in every game figure: a German grenadier, line breed L2-L4, 150 HP, AI-controlled, standing in
the open (robz-blast-units.md section 3 [V]).

------------------------------------------------------------------------------------------------------------

## 1. What the real terms mean, and what they can mean in the game

| real term                   | meaning in the sources                                       | can mean in game        |
|-----------------------------|--------------------------------------------------------------|-------------------------|
| casualty                    | out of the fight now (wounded or dead); 58 ft-lb = 79 J hit  | dead or health loss     |
|                             | (US), 10 kgm = 98 J and 4-5 g (Soviet) [S]                   |                         |
| killed share among men hit  | 0.06 grenade, 0.11-0.12 mortar and artillery (Bougainville); | dead                    |
|                             | 10-20 % of fragment casualties die (WWII) [S]                |                         |
| sure / continuous zone      | Soviet "sploshnoe": at least 90 % of standing figures take a | near-sure kill ring     |
| (zona sploshnogo)           | lethal fragment: 90 % CASUALTY, not 90 % dead [S2]           |                         |
| effective radius / area,    | at least 50 % chance a standing man becomes a casualty       | R50 of this note        |
| ECR, zona deystvitelnogo    | (FM 6-40, TM 5-223C; Soviet 1953) [S], [S2]                  |                         |
| Soviet 1947 effective area  | border at a mean density of 0.5 lethal hits per m2; about    | R50 x 0.75 [W]          |
|                             | a 22-39 % casualty border [W in east notes]                  |                         |
| danger area, fly-out radius | single fragments may still hurt; a safety distance [S]       | end of any health loss  |
| lethal area (MAE)           | expected casualties / target density; equal-area, not a      | equal-kill disc (sec 5) |
|                             | 50 % ring [S]                                                |                         |
| sure kill (near 100 % dead) | NO wartime source states one, west or east [S: absence]      | a choice, not a figure  |

Reading [I]: every stated ring counts men out of action. In the game a man is either dead or fights on
with less health; "out of action" has no other form than death (or a long bleed). So a real casualty can
be read as a game death (generous) or as death for some and health loss for the rest (closer). Blast
alone kills only within 0.2-1.3 m for these charges [W, west 3.2]; fragments set every ring that matters.

------------------------------------------------------------------------------------------------------------

## 2. One real curve, read at different heights

Expected fragment hits on a standing man n(r) = ln2 x (R50 / r)^k, k = 2.4 (west 5.1: 2.4 for the 3-inch
and 90 mm, 3.2-4.0 for the 81 mm [W]). Chance of at least one hit (= casualty) 1 - exp(-n). Chance of at
least two hits 1 - exp(-n)(1 + n). Checked with k 2.0 and 3.2: the rings below move by under 10 %.

| chance                | casualty (>= 1 hit), r / R50 | two hits, r / R50              |
|-----------------------|------------------------------|--------------------------------|
| 99 %                  | 0.45                         | 0.39                           |
| 90 %                  | 0.61                         | 0.49                           |
| 50 %                  | 1.00                         | 0.69                           |
| 10 %                  | 2.2                          | 1.12                           |
| 1 %                   | 5.8                          | 1.90                           |
| equal-kill disc / R50 | 1.84                         | 0.83 (0.83-0.84 for k 2.0-3.2) |

Checks against sources [I]: Soviet continuous (90 %) to effective (50 %) frontage is 2.9-3.75 [W, east
5.1]; the curve gives 1.6 in radius for the casualty line. The Soviet pairs are rectangles drawn
differently, so the gap is partly drawing; the curve's 90 % ring is the weaker link. The 1 % ring at
5.8 R50 (75 mm 51 m) fits the US 1-in-100 hit chance at 30 m for a 2 sq ft target and the Bougainville
tail past 46 m [S]. Bougainville deaths (79-86 % within 9 m) fit the two-hit line for 75-105 mm (50 % at
6-9 m) better than the one-hit line [I].

------------------------------------------------------------------------------------------------------------

## 3. Per-round table: real against game

Columns: f = filler kg, m = metal kg (from the blastscale seed rows; their tags are in the seed). R50 =
real 50 % casualty radius, standing man, ground burst, as taken here; "adj" = a Soviet table-26 figure
divided by 0.75 to put it on the US 50 % border (75/76 mm 6.9 vs 8.7 and 107/105 mm 8.8 vs 12.6 give
0.79 and 0.70 [W]); "rule" = no stated figure, from the rule of section 4 [W]. 99 / 10 / 1 % = the
casualty curve of section 2 [W, a fit, not a source]. Game: today's sure kill radius (any layer E above
0.59, or 200 x summed E at or over 150 HP) and the end of any health loss (outer edge of the last layer),
computed from the layers [I, not run].

| group               | round             | f     | m     | R50 m       | src | 99/10/1 % m [W] | game kill / end m |
|---------------------|-------------------|-------|-------|-------------|-----|-----------------|-------------------|
| hand grenade, def.  | F-1, Mk 2, Mills, | 0.06  | 0.54  | 6.0 (4-14)  | 1   | 2.7 / 13 / 35   | 6.1 / 8.0         |
|                     | M61, Type 97      |       |       |             |     |                 |                   |
| hand grenade, stick | M24               | 0.165 | 0.25  | 4.0 (3-13)  | 2   | 1.8 / 8.8 / 23  | 3.9 / 8.5         |
| hand grenade, egg   | M39               | 0.112 | 0.118 | 3.5 (3-15)  | 3   | 1.6 / 7.7 / 20  | 3.5 / 7.5         |
| hand grenade, off.  | OTO 35, Breda 35  | 0.05  | 0.15  | 2.5         | 4   | 1.1 / 5.5 / 15  | 4.2 / 6.0         |
| mortar 50 mm        | Wgr 36, RM-40     | 0.1   | 0.85  | 6.0 (5-9)   | 5   | 2.7 / 13 / 35   | 3.6 / 5.6         |
| mortar 60 mm        | M49A2             | 0.15  | 1.18  | 8.0 (6-14)  | 6   | 3.6 / 18 / 47   | 4.0 / 6.2         |
| mortar 81 / 82 mm   | O-832, Wgr 34,    | 0.41  | 2.74  | 10 (9-14)   | 7   | 4.5 / 22 / 58   | 5.5 / 8.7         |
|                     | M43 light         |       |       |             |     |                 |                   |
| mortar 81 mm heavy  | M56               | 1.95  | 2.93  | 12.6        | 8   | 5.7 / 28 / 74   | inline, not read  |
| mortar 120 mm       | OF-843, Gr 42     | 2.79  | 13.0  | 19 (18-30)  | 9   | 8.6 / 42 / 111  | 11.1 / 15.3       |
| 20 mm               | 2 cm Sprgr        | 0.01  | 0.1   | 1.6 rule    | 10  | 0.7 / 3.6 / 9.5 | 0.1 / 2.5         |
| 37 mm               | 37 mm HE          | 0.075 | 0.585 | 3.3 rule    | 11  | 1.5 / 7.2 / 19  | 3.3 / 5.8         |
| 45 mm               | O-240             | 0.1   | 2.0   | 4.2 adj     | 12  | 1.9 / 9.1 / 24  | 3.4 / 6.0         |
| 50 mm               | 5 cm Sprgr 38     | 0.166 | 1.71  | 4.8 rule    | 13  | 2.2 / 11 / 28   | 3.7 / 6.5         |
| 57 mm               | 57 mm frag        | 0.2   | 3.55  | 5.9 adj     | 14  | 2.7 / 13 / 34   | 3.6 / 6.4         |
| 75 / 76 mm          | 75 mm M48         | 0.676 | 5.94  | 8.7 (7-12)  | 15  | 4.0 / 19 / 51   | 6.0 / 9.4         |
| 75 / 76 mm          | 76 mm OF-350      | 0.621 | 5.6   | 9.3 adj     | 15  | 4.2 / 20 / 54   | 6.2 / 9.7         |
| 85 / 88 / 90 mm     | 88 mm Sprgr       | 0.825 | 10.5  | 9.6 rule    | 16  | 4.3 / 21 / 56   | 7.4 / 12.6        |
| 105 / 107 mm        | 105 mm M1         | 2.09  | 12.9  | 12.6 (9-16) | 17  | 5.7 / 28 / 74   | 10.8 / 15.0       |
| 122 mm              | OF-462            | 3.6   | 21.9  | 13.5 adj    | 18  | 6.2 / 30 / 79   | 11.3 / 15.6       |
| 150 / 152 / 155 mm  | 152 mm OF-530,    | 6.95, | 33.1, | 15 (13-26)  | 19  | 6.8 / 33 / 88   | 17.9 / 24.7       |
|                     | 155 mm M107       | 6.86  | 36.1  |             |     |                 |                   |
| larger              | 203 mm M106       | 16.7  | 74.0  | 18.3        | 20  | 8.3 / 40 / 107  | 25.8 / 37.2       |
| larger              | 240 mm            | n/a   | n/a   | 22.9 W      | 21  | n/a             | n/a               |
| rocket              | M-13 (BM-13)      | 4.9   | 16.5  | 12.6 rule   | 22  | 5.7 / 28 / 74   | rocket presets,   |
|                     |                   |       |       |             |     |                 | not read          |

Sources per row (src column; tags as in the west and east notes):

| src | stated figures (m) and tags                                                                         |
|-----|-----------------------------------------------------------------------------------------------------|
| 1   | Mk II 10 yd (9) "quite effective" S2; F-1 15 yd (13.7) lethal radius, US 1946 S2; F-1 20-25 "radius |
|     | of lethal action" S (Soviet 1945; a reach); F-1 7 continuous ?; Bougainville: all grenade deaths    |
|     | inside 2.7 S; modern M67 killing radius 5 / ECR 15 S (no chance stated; modern 2.1)                 |
| 2   | M24 "up to 5" lethal action S (Soviet 1945); 12-14 yd (11-13) "effective blast radius" S (US 1943)  |
| 3   | M39 "up to 5" S; 16 yd (14.6) effective blast radius S2 (US)                                        |
| 4   | OTO 4 casualty F (read as ?); Soviet offensive class 5-10 S                                         |
| 5   | Soviet 50 mm 15-20 x 6-8 -> r_eq 5.4-7.1 S; Japanese 50 mm discharger 30 ft (9.1) S2                |
| 6   | M49A2 "about 15 yd" (14) effective radius of burst S; equal-area of such a half-width 8.7 W         |
| 7   | O-832 25-30 x 10-15 -> 8.9-12.0 S; 30 x 20 -> 13.8 S2; US 81 light "effect as a 75 mm" S; west 5.2  |
|     | standing 8.6-11.2 W                                                                                 |
| 8   | US 81 mm heavy "as a 105 mm" S (words only)                                                         |
| 9   | OF-843 50-60 x 20-25 -> 17.8-21.9 S; "up to 30" S2                                                  |
| 10  | none for the ground (German 2 cm AA air-burst area only S)                                          |
| 11  | hobby site 33 % at 2-3 F; 40 mm Bofors 33 % at 13 F; modern 20-30 mm: none found (modern 2.2, 8)    |
| 12  | O-240 15 x 2 -> 3.1 S (density 0.5 border; adj 4.2)                                                 |
| 13  | none (118 fragments over 4 g S)                                                                     |
| 14  | 57 mm 20 x 3 -> 4.4 S (adj 5.9)                                                                     |
| 15  | FM 6-40 75 mm 10 x 30 yd -> 8.7 S; Soviet 76 mm 30 x 5 -> 6.9 S (adj 9.3); 30 x 15 -> 12.0 S2?;     |
|     | German 7.5 cm 20 to the side, 6-10 forward S2                                                       |
| 16  | none on the ground; 90 mm worked 5.7-9.1 W (west 5.2); 90 mm 30 yd AA bursting radius S (not used)  |
| 17  | FM 6-40 105 mm 15 x 50 yd -> 12.6 S; MAE 500 m2 S2; Soviet 107 mm 35 x 7 -> 8.8 S, 40 x 20 -> 16 S2 |
| 18  | OF-462 40 x 8 -> 10.1 S (adj 13.5)                                                                  |
| 19  | Soviet 152 mm 50 x 10 -> 12.6 S (adj 16.9); 1953 70 x 30 -> 25.9 S2; FM 6-40 155 mm 18 x 60 yd ->   |
|     | 15.0 S; MAE 1015 m2 -> 18 S2; modern LA 152 mm 605, 155 mm 665-800 m2 S2 -> R 13.9-16.0 (mod 2.4)  |
| 20  | FM 6-40 8 inch 20 x 80 yd -> 18.3 S                                                                 |
| 21  | FM 6-40 240 mm 25 x 100 yd (estimated) S -> equal-area 22.9 W                                       |
| 22  | none for the M-13; modern 122 mm 9M22 LA 700 m2 -> R 14.9, full curve S2 (modern 2.5, 3.1)          |

Which figure was taken where sources disagree, and why [I]:
- Grenades: the US "effective blast radius" (11-15 m) and the Soviet "radius of lethal action" for the
  F-1 (20-25 m) are reaches, not 50 % rings: the same Soviet book gives M24, M39, RG-42 "up to 5 m" and
  the F-1 its 20-25 m because the F-1 throws heavy fragments far. Bougainville put every grenade death
  inside 2.7 m and two thirds of grenade casualties inside 2.7 m [S]. The F-1 class takes 6 m (between
  the Soviet 5-7 m and the Mk II "quite effective" 9 m); stick and egg take 3.5-4 m.
- 75 mm: FM 6-40 (8.7) because it is the one figure defined as a 50 % casualty for a standing man.
- 152 / 155 mm: FM 6-40 155 mm (15.0) for the class; the Soviet 12.6 adjusted is 16.9, the 1953 25.9 is
  a different drawing (S2). The modern lethal areas (152 mm 605, 155 mm 665-800 m2) give R 13.9-16.0 and
  back the 15.0 as a lethal-area radius (section 7.1); the "50 m lethal" [?] is not in the modern file,
  whose 155 mm fragment-death band is 0-25 m (Champion 2009 [S2]).
- Mortars sit high for their metal (steep fall, thin wall, all-round spray): 81 / 82 mm 10 m against
  the 75 mm shell 8.7 with half the metal; 120 mm 19 m against the 122 mm shell 13.5.

What today does, in one look [I]: the game's sure-kill radius is NOT a steady share of R50. It is
0.5-0.6 x R50 for every mortar, 0.6-0.9 for 57-122 mm guns, about 1.0 for the hand grenades, 1.7 for the
Italian offensive grenades, 1.1-1.4 for 150 mm and up. (The brief's "about 0.8" used the cube-root fit
7.8 x f^(1/3); the layers themselves give the 75 mm 6.0 m, not 6.9; the 105 mm 10.8, not 10.1.)

------------------------------------------------------------------------------------------------------------

## 4. R50 rule for a round with no stated figure

Fitted to the 18 stated rounds of section 3 (Soviet table-26 figures adjusted by 1 / 0.75), least squares
on ln R50 [W]:

    R50 = 4.70 x f^0.08 x m^0.31 x K_kind     (m, f in kg; K: shell 1, mortar 1.73, hand grenade 1.55)

rms misfit 12 %. The same fit with the filler held at the cube root (today's law) gives
R50 = 9.5 x f^(1/3) x m^-0.02, rms misfit 19 %: once filler is in at the cube root, metal adds nothing,
and it misses the defensive grenade by 45 % and the 203 mm by 23 %.

| round             | R50 taken | rule | misfit % |     | round         | R50 taken | rule | misfit % |
|-------------------|-----------|------|----------|-----|---------------|-----------|------|----------|
| F-1 class         | 6.0       | 4.9  | -19      |     | 45 mm O-240   | 4.2 adj   | 4.9  | +18      |
| M24               | 4.0       | 4.2  | +4       |     | 57 mm         | 5.9 adj   | 6.2  | +4       |
| M39               | 3.5       | 3.2  | -9       |     | 75 mm M48     | 8.7       | 7.9  | -9       |
| OTO / Breda       | 2.5       | 3.2  | +30      |     | 76 mm OF-350  | 9.3 adj   | 7.7  | -17      |
| mortar 50 mm      | 6.0       | 6.5  | +8       |     | 105 mm M1     | 12.6      | 10.9 | -13      |
| mortar 60 mm      | 8.0       | 7.4  | -7       |     | 122 mm OF-462 | 13.5 adj  | 13.4 | -1       |
| mortar 81 / 82 mm | 10.0      | 10.4 | +4       |     | 152 mm OF-530 | 16.9 adj  | 16.0 | -5       |
| mortar 81 heavy   | 12.6      | 11.9 | -6       |     | 155 mm M107   | 15.0      | 16.5 | +10      |
| mortar 120 mm     | 19.0      | 19.4 | +2       |     | 203 mm M106   | 18.3      | 22.0 | +20      |

What this says against the owner's intent ("filler sets the size about as today, more metal makes the
chance rings larger") [I]: the real 50 % ring is set by the metal (number of fragments), with the filler
nearly out (0.08). Physics agrees: R50 grows as fragments^(1/k), fragments grow with metal, so about
m^0.42 for k 2.4; the fit's 0.31 is a little lower because heavy shells break into heavier pieces. The
filler does set the inner, near-certain ring (blast plus fast fragments) and the reach of single
fragments. So the owner's split holds if "size" means the sure ring and "rings" means R50 and beyond.
The mortar factor 1.73 is above the 1.29 of Q-58: real mortar bombs reach further than the mod's open
rule allows. The grenade factor 1.55 rests on weak grenade figures.

------------------------------------------------------------------------------------------------------------

## 5. Three options

Common to all three: survivors lose health as a wound. One hit = half the pool (75 HP); mean loss of a
survivor at distance r = 0.5 x n / (1 + n) of the pool (B's own wound part), used for C outside its
disc (with today's 200 x E loss where that is larger); A uses 0.5 x min(1, n). Engine stance factors
multiply the distance: squat 1.15, crawl 1.25, cover 1.5, crawl prepared 1.75, cover prepared 2.0
(robz-blast-units.md [V]). Real prone: radius 0.55-0.7 x standing for the same chance [W, west 5.2],
i.e. a factor of 1.4-1.8. Source (AORG 1944 [S2], modern file 5): lying 1/3 of the risk, open fire trench
1/15-1/50 (section 7.6).

- A, the owner's words read literally: the real R50 is the sure-kill ring; outside it the kill chance is
  2 x the casualty chance (so it starts at 100 % at R50 and falls with the real shape: 20 % at 2.2 R50).
- B, one curve: kill = two or more hits, 1 - exp(-n)(1 + n); one hit = a wound. 99 % at 0.39 R50, 50 %
  at 0.69, 10 % at 1.12, 1 % at 1.9.
- C, today's sure-kill disc kept, chance rings outside it with B's two-hit chance.

Ladders, chance of a kill p and health lost by a survivor h (share of 150 HP). Rungs at 0.25 ... 3 x R50.
"real" = casualty chance (out of action), not death.

F-1 hand grenade, R50 6.0 m [W]; today kill 6.1, end 8.0:

| r m  | today p / h | real p | A p / h | B p / h  | C p / h |
|------|-------------|--------|---------|----------|---------|
| 1.5  | 100 / -     | 100    | 100 / - | 100 / 48 | 100 / - |
| 2.4  | 100 / -     | 100    | 100 / - | 99 / 43  | 100 / - |
| 3.3  | 100 / -     | 95     | 100 / - | 79 / 37  | 100 / - |
| 4.2  | 100 / -     | 80     | 100 / - | 49 / 31  | 100 / - |
| 5.1  | 100 / -     | 64     | 100 / - | 27 / 25  | 100 / - |
| 6.0  | 100 / -     | 50     | 100 / - | 15 / 20  | 100 / - |
| 7.5  | 0 / 21      | 33     | 67 / 20 | 6 / 14   | 6 / 21  |
| 9.0  | 0 / 0       | 23     | 46 / 13 | 3 / 10   | 3 / 10  |
| 12.0 | 0 / 0       | 12     | 25 / 7  | 1 / 6    | 1 / 6   |
| 18.0 | 0 / 0       | 5      | 10 / 2  | 0 / 2    | 0 / 2   |

75 mm HE (M48), R50 8.7 m [S]; today (fg_minimum 3.5) kill 6.0, end 9.4:

| r m  | today p / h | real p | A p / h | B p / h  | C p / h |
|------|-------------|--------|---------|----------|---------|
| 2.2  | 100 / -     | 100    | 100 / - | 100 / 48 | 100 / - |
| 3.5  | 100 / -     | 100    | 100 / - | 99 / 43  | 100 / - |
| 4.8  | 100 / -     | 95     | 100 / - | 79 / 37  | 100 / - |
| 6.1  | 0 / 87      | 80     | 100 / - | 49 / 31  | 49 / 87 |
| 7.4  | 0 / 25      | 64     | 100 / - | 27 / 25  | 27 / 25 |
| 8.7  | 0 / 13      | 50     | 100 / - | 15 / 20  | 15 / 20 |
| 10.9 | 0 / 0       | 33     | 67 / 20 | 6 / 14   | 6 / 14  |
| 13.0 | 0 / 0       | 23     | 46 / 13 | 3 / 10   | 3 / 10  |
| 17.4 | 0 / 0       | 12     | 25 / 7  | 1 / 6    | 1 / 6   |
| 26.1 | 0 / 0       | 5      | 10 / 2  | 0 / 2    | 0 / 2   |

152 mm HE (OF-530), R50 15.0 m (class figure, FM 6-40 155 mm [S]); today (fg_heavy 14) kill 17.9, end 24.7:

| r m  | today p / h | real p | A p / h | B p / h  | C p / h |
|------|-------------|--------|---------|----------|---------|
| 3.8  | 100 / -     | 100    | 100 / - | 100 / 48 | 100 / - |
| 6.0  | 100 / -     | 100    | 100 / - | 99 / 43  | 100 / - |
| 8.3  | 100 / -     | 95     | 100 / - | 79 / 37  | 100 / - |
| 10.5 | 100 / -     | 80     | 100 / - | 49 / 31  | 100 / - |
| 12.8 | 100 / -     | 64     | 100 / - | 27 / 25  | 100 / - |
| 15.0 | 100 / -     | 50     | 100 / - | 15 / 20  | 100 / - |
| 18.8 | 0 / 70      | 33     | 67 / 20 | 6 / 14   | 6 / 70  |
| 22.5 | 0 / 13      | 23     | 46 / 13 | 3 / 10   | 3 / 13  |
| 30.0 | 0 / 0       | 12     | 25 / 7  | 1 / 6    | 1 / 6   |
| 45.0 | 0 / 0       | 5      | 10 / 2  | 0 / 2    | 0 / 2   |

Equal-kill disc (radius of a solid disc with the same expected kills), standing, m [W]:

| round  | today | A    | B    | C    | real casualty disc | B prone (x1.25) | today prone |
|--------|-------|------|------|------|--------------------|-----------------|-------------|
| F-1    | 6.1   | 15.1 | 5.0  | 6.5  | 11.2               | 4.0             | 4.9         |
| 75 mm  | 6.0   | 21.5 | 7.2  | 7.6  | 15.9               | 5.8             | 4.8         |
| 152 mm | 17.9  | 36.0 | 12.4 | 18.5 | 26.7               | 9.9             | 14.3        |

### 5.A The owner's words read literally

- Kills: 2.64 x R50 equal-kill disc: 4 to 13 times today's kills by area (75 mm 21.5 m against 6.0).
  It reads a 50 % casualty ring as 100 % dead and then adds a tail; no source supports a sure-kill ring
  at R50 (the 99 % casualty ring is at 0.45 R50, and most of those men live).
- Player sees: a wide clean-kill disc (75 mm 8.7 m, 152 mm 15 m) and a long tail of random deaths out to
  2-3 R50 (26 m, 45 m). Squads die whole to one shell.
- Prone and cover: the factors cut every ring by 1.25-2.0; still far more kills than today.
- Engine sketch: a kill layer with E above 0.59 to R50 (stacked, as today's 1.2 / 1.5 layer, longer),
  plus one long fading layer out to about 3 R50 with a chance ladder read from the strength received
  (N-50 c); the engine's own 200 x E carries the wound part.
- Cost (N-50 d): ladder class, but with the widest reach (3 R50: 75 mm 26 m, 152 mm 45 m), so the
  highest search cost of the three; about 3-8 x today in a crowd [I].

### 5.B One curve, two hits kill

- Kills: 0.83 x R50. Against today: grenade 5.0 / 6.1 (fewer), 75 mm 7.2 / 6.0 (+44 % by area), 105 mm
  10.4 / 10.8 (same), 152 mm 12.4 / 17.9 (-52 %), mortars 81 mm 8.3 / 5.5 (+2.3 x). To keep today's kills
  round by round instead, set the game R50 = today's kill radius / 0.83 (75 mm 7.2, 152 mm 21.6): the
  shape stays real, the size stays today's.
- Player sees: no hard edge. Men near the burst die (99 % inside 0.39 R50: 75 mm 3.4 m), the next ring
  is a coin toss, wounded men stagger out of a wide ring, and a lucky fragment kills one man now and
  then out to 1.5-2 R50. Survivors carry wounds, so a second shell finishes more of them.
- Prone and cover: x1.25 crawl cuts kills to 64 %; real prone cuts more (radius 0.55-0.7, kills 30-50 %),
  so the crawl factor could rise to 1.5 for this layer [I] (AORG lying 1/3: f 1.73 under the bell, 7.6).
- Engine sketch: keep the anti-tank / core layer (E high, short); replace the 1.2 / 1.5 and 0.1 layers
  by ONE fading man layer, E0 about 0.25 flat to 0.39 R50, linear to 0 at 2 R50 (75 mm 17 m). The
  engine's 200 x E gives the wound (50 HP at the start, falling to 0) with no script; a blast_hit ladder
  of 8-10 rungs on the received E (E is linear in distance, so each rung is a distance) rolls the kill
  chance: rungs at 0.39 / 0.49 / 0.58 / 0.69 / 0.8 / 0.95 / 1.12 / 1.4 / 1.9 R50 with 99 / 90 / 70 / 50 /
  35 / 20 / 10 / 4 / 1 %. E0 must stay under 0.59 or the mod's flat 200 HP step (human.inc) fires;
  either keep E0 below it or give this layer its own handler. Stance moves the man outward as today.
- Cost (N-50 d): the ladder class, about 1.5-2 x today (two layers instead of four, a wider reach:
  75 mm 17 m against 9.4 m) [I].

### 5.C Today's disc kept, chance rings outside

- Kills: today's plus a little: grenade 6.5 / 6.1, 75 mm 7.6 / 6.0, 152 mm 18.5 / 17.9.
- Player sees: today's hard edge, then a thin chance of death beyond it (first ring 49 % for the 75 mm,
  6 % for the 152 mm, because today's 152 mm disc already sits past its real 50 % ring). The mismatch of
  section 3 stays: mortars still kill too close, the 152 mm too far, the Italian grenades too far.
- Prone and cover: as today for the disc, as B outside.
- Engine sketch: today's four layers kept, plus either three stacked chance rings (the old plan, Q-60
  option 2) or one ladder layer outside the disc.
- Cost (N-50 d): today + 3 rings about 4-5 x; today + 1 ladder layer about 2-2.5 x [I].

### 5.D Which to take

Take B [I]. It is the only option where one number per round (R50, from section 3 or the rule) sets
every ring, it matches what the sources measure (casualties) while keeping deaths for the close rings
(Bougainville: most deaths inside 9 m), it has no hard edge, and it is the cheapest to run. On size,
the owner has a free choice inside B: real R50 (75 mm and mortars kill more, 150 mm+ fewer, the
spread between calibres follows reality) or today-matched R50 (kills as today per round, real shape).
I would take the real R50 for guns and mortars and keep today's hand-grenade sizes (their real figures
are the weakest). A is not advised: it turns casualty rings into death rings and multiplies kills by
4-13. C keeps today's errors per calibre and costs more.

Prove in the test range first, before any file changes [T]:
1. A blast_hit handler can read the received energy of one named layer and roll a chance (the canister
   "chance discs" suggest yes) and the roll is the same on every machine (no desync).
2. The engine's 200 x E health loss on an AI man and the 125 x table x 7 on a player's man for a weak
   long layer: measured health lost at 4-5 marked distances.
3. Stance factors apply to the long layer the same way (prone man at r behaves as standing at 1.25 r).
4. Frame time: 8 guns for 60 s, today's layers against the B layer (N-50 d).
5. That E below 0.59 on the long layer never trips the flat 200 HP step, and that walls still shadow it.

------------------------------------------------------------------------------------------------------------

## 6. What stays unknown

- A sure-kill (near 100 % dead) radius: no wartime or modern source states one (modern file 8); the M67
  "killing radius 5 m" [S] has no chance attached. The two-hit rule for death is a choice that fits
  Bougainville, not a source.
- Killed share by distance: no source; the modern file models it (c = 0.10 per hit, 0.05 grenades) [W] and
  gives per-hit chances (79 J 2.8 %, 300 J 37 % [S]); WW2 killed share 0.06-0.12 of men hit [S].
- Prone and trench factors: AORG 1944 [S2] lying 1/3, open trench 1/15-1/50 (section 7.6); none west or east.
- 20, 37, 50 mm, 85 / 88 / 90 mm on the ground: no stated ring, rule figures only; modern sources none
  either (modern file 8). Rockets: only the 122 mm 9M22 (section 7.2).
- The 90 % ring: the Soviet pairs put it at a third of R50, the curve at 0.6; the drawings differ.
- Grenade R50: 3-14 m across sources; 6 m (F-1 class) and 3.5-4 m (stick, egg) are judgements.
- German primary figures (D 498 refused the fetch); British figures: none.
- k: 2.4 for shells, 3.2-4.0 for the 81 mm (a steeper fall-off would shorten the tail of mortars).
- Game side, not run: every "today" radius here is computed from the layers (robz-blast-units.md method);
  the 81 mm heavy and the rockets were not read; player-controlled men die a little farther out (75 mm
  6.5 m against 6.0 m, Q-60).

------------------------------------------------------------------------------------------------------------

## 7. Option E, owner direction 2026-11-29

Owner, verbatim: "Try to match the real out of action ranges with blast waves and damage zones. So that would
be the real chance of deaths and then what you would approximate a damager curve to and passed the out of
action. Give me the new charts". And: "Also remember that blasts still need to use for non contact over
pressure and for shrapnel perforation of armored thins".

Claude's reading [I]: the real out-of-action chance becomes the chance of death. Rings at 99 / 90 / 75 / 50 /
25 / 10 / 5 / 1 % are the damage zones. A man is killed by one roll per ring; a spared man loses 150 HP x P.
Near-miss overpressure and fragment perforation of thin armour must keep working.

Arithmetic: E:\arsenal-tmp\wave11\curve\curve-e2.js (node; output curve-e2-out.txt, curve-e2-out.json),
tables by gen7.js. Charts in the same folder: chart-e-grenade.png, chart-e-81mm-mortar.png, chart-e-75mm.png,
chart-e-105mm.png, chart-e-152mm.png, chart-e-overview.png, chart-e-check-9m22.png. Every figure is
computed from the layers and the law; nothing was run in the game.

### 7.1 Sizes: lethal-area radius R, not R50

The check asked for: are the FM 6-40 "equal-area" radii 50 % rings? They are not [W]:
- FM 6-40 105 mm 12.6 m; modern lethal area 495 m2 [S2] gives sqrt(495 / pi) = 12.55 m. 155 mm 15.0 m; 665-800
  m2 gives 14.5-16.0 m. So the FM figure is the radius R of a disc with the lethal area.
- Under the 9M22 law (7.2) P = exp(-(r/R)^2), pi R^2 is the lethal area exactly and R50 = 0.833 R.
- Soviet figures: the raw Soviet equal-area radii sit at 0.79-0.84 of the FM figure for the same class (76 mm
  6.9 against 8.7, 152 mm 12.6 against 15.0), which is the 0.833 above. So the raw Soviet figure is the R50
  ring and the 1 / 0.75 adjustment of sections 3 and 4 had carried it onto R. Both sets agree [W]. Caveat:
  the Soviet zone counts men hit, not men out of action [I].
- Result: the coordinator's reading is confirmed. Every value in the "real R50" column of section 3 and the
  section 4 rule is R. Real R50 = 0.833 x that value (75 mm 7.2, 105 mm 10.5, 152/155 mm 12.5).
- R per round in 7.4: modern lethal areas where the modern file gives one (60 mm 150 m2, 81/82 mm 250,
  120 mm 650, 105 mm 495, 122 mm 500-550), FM 6-40 for 75 mm and 152/155 mm (the class spans 13.9 m from
  605 m2 to 18.3 m from the British equivalence, modern file 7.8), British equivalence for the 76 mm (8.5),
  section 3 values for the rest (grenades, small calibres, 88, 203 mm).

### 7.2 The law: bell near, thin power tail

P(r) = exp(-(r/R)^2) out to the 10 % ring (1.517 R); past it P = 0.1 x (1.517 R / r)^2.5. Why [W]:
- The bell meets all five 9M22 points to the percent (96 / 85 / 64 / 36 / 17 % at 3-20 m, R 14.93). The old
  power law (k 2.4, R50 = 0.833 R) gives 100 / 98 / 69 / 36 / 20: 13 points high at 6 m.
- The bell alone dies too fast: its 1 % ring is 2.15 R (9M22 32 m). The same source's hit chart reaches
  50-60 m and the hazardous fragment distance is 87-200 m (modern file 3.1, 3.3). A tail with k 2.5 (the
  modern file's section 10 fall-off, Wound Ballistics) joins at the 10 % ring and puts the 1 % ring at
  3.81 R (9M22 57 m).
- RED points (10 % at 150 m, 0.1 % at 500 m) lie above the curve; they hold delivery error and are volley
  upper bounds, so they do not bind. See chart-e-check-9m22.png.

| ring, chance of death | 99 %  | 90 %  | 75 %  | 50 %  | 25 %  | 10 %  | 5 %   | 1 %   |
|-----------------------|-------|-------|-------|-------|-------|-------|-------|-------|
| distance / R          | 0.100 | 0.325 | 0.536 | 0.833 | 1.177 | 1.517 | 2.002 | 3.812 |

Kill chance of each zone (area-weighted mean of P): sure 100 %, 99-90 % 94.4, 90-75 % 82.3, 75-50 % 61.7,
50-25 % 36.1, 25-10 % 16.4, 10-5 % 7.0, 5-1 % 2.1 %.

Equal-kill disc (out of action = dead): bell alone 1.000 R; this law cut at the 1 % ring 1.114 R; uncut
1.328 R. The earlier "2.0 x R50" was the uncut k 2.4 law; under this law it is 1.34 R50 cut, 1.59 R50 uncut.

### 7.3 Layers by role on one energy scale

Engine facts that set the design [V]: a blastwave layer has only energy and area, no tag or filter
(src game/damage/edamageblastwave.cpp:94-119); each layer fires blast_hit on each entity it reaches; an AI
man loses 200 x E per layer in the engine; armour is wounded when 5 x E >= its threshold; human.inc steps
are flat 200 / 250 / 300 HP above E 0.59 / 0.79 / 0.99 and a gib above 3.5 (robz-blast-units.md).

So the roles cannot be split by tag. They are split by ENERGY BAND, with steep edges (0.05 m) so a strong
layer never fades through a weaker layer's band:

| layer  | E                     | reaches to                 | on a man                | on vehicles                 |
|--------|-----------------------|----------------------------|-------------------------|-----------------------------|
| AT     | today's (filler x     | today's (0.2-2.5 m)        | inside the core anyway  | contact plate role, tank    |
|        | 0.8-1.15, or v)       |                            |                         | contusion E > 4: unchanged  |
| core   | 3.6 flat, 0.05 m edge | max(99 % ring, blast-alone | E > 3.5: gib, sure kill | near-miss overpressure: car |
|        |                       | 50 % ring, modern 6.2)     |                         | E > 2 blows; 5E = 18 mm     |
| plate  | 0.3 flat, 0.05 m edge | min(today's 6 mm radius,   | engine 60 HP; band      | 5E 1.5: cabin v1, aircraft  |
|        |                       | 0.894 R: 150 P >= 67)      | 0.25-0.35 gets no roll  | cabin; 6 mm note below      |
| ladder | E0 0.045-0.059 at the | the 1 % ring, 3.81 R       | kill roll and health    | 5E <= 0.3: under every      |
|        | core, linear to 0     |                            | rungs (band 0-0.06)     | plate threshold and car.inc |
|        |                       |                            |                         | E > 0.5 (body break)        |

- The long weak layer (ladder) does nothing to any vehicle: its 5E stays at 0.3 or less, under the lowest
  blast threshold in the mod (truck cabin v1) and under car.inc's E > 0.5 body break [W from section 3 of
  robz-blast-units.md].
- 6 mm plate: today the 1.2 / 1.5 man layers are what wound halftrack bodies (armor_btr v6, 5E >= 6), trucks
  (v5), towed guns (v3-v7) out to 2-22 m. One shared scale means a layer strong enough for 6 mm (E 1.2) puts
  240 HP into every AI man inside it, so today's 6 mm ring IS today's kill ring. E keeps the reach (plate
  layer to today's 6 mm radius, capped at 0.894 R) but at E 0.3, so it wounds 6 mm classes only if their
  BLAST thresholds are cut to 1/4 (v6 -> v1.5, v5 -> v1.25, v3-v7 -> v0.75-1.75) [I][T]. Without that cut,
  thin plate is wounded only inside the core (0.2-4.5 m).
- The plate layer is left out where today has no 6 mm ring: F-1, OTO, 20-57 mm keep AT (if any), core and
  ladder only.
- Rejected: fitting the health curve with engine damage alone (no script). Under the old law it took 3
  layers for 9.4 % misfit, at E 0.37 to 1.4 R50 and E 0.22 to 2.3 R50: both put 5E over 1 and would wound
  truck cabins out to 2.3 R50 (75 mm about 20 m).

Count and cost: 4 layers (AT, core, plate, ladder), the same as today's fg / fg_medium / fg_heavy /
fg_maximum, one more than fg_minimum; 3 for fg_minimum_low (as today); grenades 2-3 against 1-2 today.
The script side is one blast_hit ladder of 64 rungs (65 where one is split at the plate edge) on the
ladder energy: worst health misfit 8.7-11 % (16 rungs: 42 %, 40 rungs: 18 %); kill totals are exact by
construction (ring means). The reach grows:
the ladder ends at the 1 % ring, x2.5 to x18 today's blast area (table 7.4b); frame cost not measured [T].

Why end at the 1 % ring and not at 2 HP: the roll still counts there (2.1 % of men in the last zone die)
while the health part falls under 2 HP past the 1.3 % ring, where the ladder's own engine damage covers it
and the script adds nothing.

Energy ladder, 105 mm (one rung per zone; the handler rolls the zone's kill chance when the received E is
in the band; a spared man then loses "script adds" on top of the engine's 200 x E):

| ring m      | chance band | E on ladder | kill % | want HP | engine HP | script adds |
|-------------|-------------|-------------|--------|---------|-----------|-------------|
| 1.9 - 4.1   | 99 - 90 %   | > 0.0557    | 93.8   | 143     | 71        | 71          |
| 4.1 - 6.8   | 90 - 75 %   | > 0.0523    | 82.3   | 126     | 71        | 55          |
| 6.8 - 10.5  | 75 - 50 %   | > 0.0476    | 61.7   | 96      | 70        | 26          |
| 10.5 - 14.8 | 50 - 25 %   | > 0.0421    | 36.1   | 56      | 9         | 47          |
| 14.8 - 19.1 | 25 - 10 %   | > 0.0366    | 16.4   | 25      | 8         | 17          |
| 19.1 - 25.2 | 10 - 5 %    | > 0.0289    | 7.0    | 11      | 7         | 4           |
| 25.2 - 48.0 | 5 - 1 %     | > 0.0000    | 2.1    | 3       | 3         | 0           |

(The 105 mm plate layer adds 60 HP inside 9.0 m; past the 50 % ring only the ladder's engine damage is left,
so the script adds more there. 64-rung lists for every round: curve-e2-out.txt.)

### 7.4 Per-round tables

7.4a Sizes and total kills. R = lethal-area radius (7.1), R50 = 0.833 R. "kill now" = today's sure-kill
radius from the layers. "disc" = equal-kill disc (radius of a disc where all die that kills as many men):
E = this law cut at the 1 % ring (1.114 R); bell = the bell alone (R itself, the coordinator's reading);
old = the old reading (section 3 value taken as R50, k 2.4, cut at 1 %: 1.546 x value). "area" = disc area
against today's kill area.

| round            | R    | R50  | rings m: 99/90/75/50/25/10/5/1 %     | kill now | disc E/bell/old | area E/bell/old |
|------------------|------|------|--------------------------------------|----------|-----------------|-----------------|
| F-1 / Mk 2 class | 6.0  | 5.0  | 0.6/1.9/3.2/5.0/7.1/9.1/12.0/22.9    | 6.1      | 6.7/6.0/9.3     | 1.19/0.96/2.29  |
| M24 stick        | 4.0  | 3.3  | 0.4/1.3/2.1/3.3/4.7/6.1/8.0/15.2     | 3.9      | 4.5/4.0/6.2     | 1.28/1.03/2.47  |
| M39 egg          | 3.5  | 2.9  | 0.4/1.1/1.9/2.9/4.1/5.3/7.0/13.3     | 3.5      | 3.9/3.5/5.4     | 1.25/1.01/2.40  |
| OTO / Breda 35   | 2.5  | 2.1  | 0.3/0.8/1.3/2.1/2.9/3.8/5.0/9.5      | 4.2      | 2.8/2.5/3.9     | 0.43/0.35/0.83  |
| mortar 50 mm     | 6.0  | 5.0  | 0.6/1.9/3.2/5.0/7.1/9.1/12.0/22.9    | 3.6      | 6.7/6.0/9.3     | 3.50/2.82/6.75  |
| mortar 60 mm     | 6.9  | 5.7  | 0.7/2.2/3.7/5.7/8.1/10.5/13.8/26.3   | 4.0      | 7.7/6.9/10.7    | 3.75/3.02/7.22  |
| mortar 81/82 mm  | 8.9  | 7.4  | 0.9/2.9/4.8/7.4/10.5/13.5/17.8/33.9  | 5.5      | 9.9/8.9/13.8    | 3.18/2.57/6.14  |
| mortar 120 mm    | 14.4 | 12.0 | 1.4/4.7/7.7/12.0/17.0/21.9/28.8/54.9 | 11.1     | 16.0/14.4/22.3  | 2.08/1.68/4.00  |
| 20 mm            | 1.6  | 1.3  | 0.2/0.5/0.9/1.3/1.9/2.4/3.2/6.1      | 0.1      | 1.8/1.6/2.5     | 188/151/362     |
| 37 mm            | 3.3  | 2.7  | 0.3/1.1/1.8/2.7/3.9/5.0/6.6/12.6     | 3.3      | 3.7/3.3/5.1     | 1.26/1.02/2.43  |
| 45 mm            | 4.2  | 3.5  | 0.4/1.4/2.3/3.5/4.9/6.4/8.4/16.0     | 3.4      | 4.7/4.2/6.5     | 1.91/1.54/3.68  |
| 50 mm            | 4.8  | 4.0  | 0.5/1.6/2.6/4.0/5.7/7.3/9.6/18.3     | 3.7      | 5.3/4.8/7.4     | 2.13/1.72/4.10  |
| 57 mm            | 5.9  | 4.9  | 0.6/1.9/3.2/4.9/6.9/9.0/11.8/22.5    | 3.6      | 6.6/5.9/9.1     | 3.31/2.67/6.38  |
| 75 mm M48        | 8.7  | 7.2  | 0.9/2.8/4.7/7.2/10.2/13.2/17.4/33.2  | 6.0      | 9.7/8.7/13.5    | 2.62/2.12/5.06  |
| 76 mm OF-350     | 8.5  | 7.1  | 0.9/2.8/4.6/7.1/10.0/12.9/17.0/32.4  | 6.2      | 9.5/8.5/13.1    | 2.34/1.89/4.51  |
| 88 mm Sprgr      | 9.6  | 8.0  | 1.0/3.1/5.1/8.0/11.3/14.6/19.2/36.6  | 7.4      | 10.7/9.6/14.8   | 2.10/1.69/4.04  |
| 105 mm M1        | 12.6 | 10.5 | 1.3/4.1/6.8/10.5/14.8/19.1/25.2/48.0 | 10.8     | 14.0/12.6/19.5  | 1.68/1.35/3.23  |
| 122 mm OF-462    | 13.0 | 10.8 | 1.3/4.2/7.0/10.8/15.3/19.7/26.0/49.6 | 11.3     | 14.5/13.0/20.1  | 1.64/1.32/3.16  |
| 152/155 mm       | 15.0 | 12.5 | 1.5/4.9/8.0/12.5/17.7/22.8/30.0/57.2 | 17.9     | 16.7/15.0/23.2  | 0.87/0.70/1.68  |
| 203 mm M106      | 18.3 | 15.2 | 1.8/5.9/9.8/15.2/21.5/27.8/36.6/69.8 | 25.8     | 20.4/18.3/28.3  | 0.63/0.50/1.20  |

7.4b Vehicle roles and reach, m. "overpr." = outermost ring where one layer has E > 2 (car.inc blows the
body): now = today's layers, E = the core, real = blast-alone 50 % dead ring for the filler (modern file 6.2
[W], used as the stand-in; no vehicle figure exists). "6 mm plate" = 5E >= 6 (armor_btr v6): now / E (E
needs the 1/4 thresholds of 7.3). "cabin now" = 5E >= 1 today (truck cabin v1). "ladder E0, end" = the
ladder's energy at the core edge and its end (the 1 % ring). "reach area x" = (ladder end / today's last
layer end)^2.

| round            | overpr. now/E/real | 6 mm plate now/E | cabin now | ladder E0, end m | end now | reach area x |
|------------------|--------------------|------------------|-----------|------------------|---------|--------------|
| F-1 / Mk 2 class | none/0.6/0.2       | none/none        | 7.4       | 0.059, 22.9      | 8.0     | x8.2         |
| M24 stick        | none/0.4/0.3       | 2.2/2.2          | 6.5       | 0.059, 15.2      | 8.5     | x3.2         |
| M39 egg          | none/0.4/0.2       | 2.0/2.0          | 5.7       | 0.059, 13.3      | 7.5     | x3.2         |
| OTO / Breda 35   | none/0.3/0.2       | none/none        | 5.4       | 0.059, 9.5       | 6.0     | x2.5         |
| mortar 50 mm     | none/0.6/0.3       | 2.5/2.5          | 4.2       | 0.059, 22.9      | 5.6     | x16.7        |
| mortar 60 mm     | none/0.7/0.3       | 2.8/2.8          | 4.7       | 0.059, 26.3      | 6.2     | x18.0        |
| mortar 81/82 mm  | none/0.9/0.7       | 3.9/3.9          | 6.6       | 0.059, 33.9      | 8.7     | x15.2        |
| mortar 120 mm    | 0.5/1.6/1.6        | 9.2/9.2          | 12.3      | 0.059, 54.9      | 15.3    | x12.8        |
| 20 mm            | none/0.2/0.1       | none/none        | 1.5       | 0.059, 6.1       | 2.5     | x6.0         |
| 37 mm            | none/0.3/0.2       | none/none        | 4.2       | 0.059, 12.6      | 5.8     | x4.7         |
| 45 mm            | none/0.4/0.3       | none/none        | 4.3       | 0.059, 16.0      | 6.0     | x7.1         |
| 50 mm            | none/0.5/0.3       | none/none        | 4.7       | 0.059, 18.3      | 6.5     | x7.9         |
| 57 mm            | none/0.6/0.3       | none/none        | 4.6       | 0.059, 22.5      | 6.4     | x12.3        |
| 75 mm M48        | none/1.0/1.0       | 4.2/4.2          | 7.1       | 0.059, 33.2      | 9.4     | x12.6        |
| 76 mm OF-350     | none/1.0/1.0       | 4.4/4.4          | 7.3       | 0.059, 32.4      | 9.7     | x11.2        |
| 88 mm Sprgr      | 1.7/1.1/1.1        | 5.2/5.2          | 8.7       | 0.059, 36.6      | 12.6    | x8.4         |
| 105 mm M1        | 2.7/1.9/1.9        | 9.0/9.0          | 12.0      | 0.058, 48.0      | 15.0    | x10.3        |
| 122 mm OF-462    | 2.7/2.4/2.4        | 9.4/9.4          | 12.6      | 0.058, 49.6      | 15.6    | x10.1        |
| 152/155 mm       | 5.6/3.1/3.1        | 14.8/13.4        | 19.9      | 0.046, 57.2      | 24.7    | x5.4         |
| 203 mm M106      | 12.1/4.5/4.5       | 22.0/16.4        | 28.2      | 0.045, 69.8      | 37.2    | x3.5         |

Reading the tables [W]:
- Overpressure: E's core lands on the real blast-alone ring by construction where blast sets it (75 mm and
  up). Today has no E > 2 ring for grenades, mortars to 81 mm and guns to 76 mm; for 152 mm (5.6 m) and
  203 mm (12.1 m) today's ring is 1.8-2.7 x the real blast ring.
- 6 mm plate: E keeps today's reach (placeholder, see 7.7); 152 and 203 mm are capped at 0.894 R (13.4 and
  16.4 m against 14.8 and 22.0) so the plate layer never gives a man more than the curve wants.
- Truck cabins today are wounded out to 1.5-28 m by the fading man layers (E >= 0.2); under E only the plate layer
  reaches them.

### 7.5 Total kills both ways, and the coordinator's ratios

Area against today (7.4a), E law / bell alone:
- 152/155 mm 0.87 / 0.70 with R 15. "About the same" holds only for the British-equivalence R (16.6-18.3 m:
  bell 0.86-1.04, E 1.07-1.30); with the modern 605 m2 (R 13.9) it is 0.75 / 0.60 [W].
- 105 mm 1.68 / 1.35: the coordinator's 1.35 is confirmed for the bell; the tail adds a quarter more.
- 75 mm 2.62 / 2.12 and 81/82 mm 3.18 / 2.57: "about 2 x" holds for the 75 mm bell; the 81 mm with the
  modern 250 m2 is 2.6 x, not 2.
- Mortars 50-60 mm 2.8-3.8 x, small guns 1.0-3.3 x, grenades 1.0-1.3 x (OTO 0.35-0.43 x: today's Italian
  ring is too wide), 203 mm 0.5-0.6 x, 20 mm far above (today kills only to 0.1 m).
- The old reading (section 3 figures as R50) doubles every bell figure (x 2.4 by area); it is withdrawn.
The law is not settled between the bell alone and the bell with a tail: the tail adds 24 % of kills by
area (1.114^2) for a ladder that runs 1.8 x further out (3.81 R against 2.15 R).
Both are listed; E as drawn uses the tail.

Why mid calibres gain [W] (chart-e-why-sizes.png, log-log; numbers printed by curve-e2.js):
- Slopes against filler kg, shells 37-203 mm: today's kill radius ~ filler^0.38, real R ~ filler^0.30
  (all rounds but 20 mm: 0.34 / 0.31; mortars 0.45 / 0.34). Real R grows a little faster than a fourth
  root (0.25) but slower than today. There is also a level gap: today = 0.6-0.9 x real for 45-122 mm and
  the mortars; the two lines cross near 150 mm, where the fg_heavy / fg_maximum presets sit.
- The gain splits into a size part (R / today)^2 and a tail part 1.24 (1.114^2), the same for every round.
  R / today: 37 mm 1.01, 45 mm 1.24, 50 mm 1.31, 57 mm 1.63, 75 mm 1.45, 76 mm 1.37, 88 mm 1.30, 105 mm
  1.16, 122 mm 1.15, 152 mm 0.84, 203 mm 0.71; mortars 50 / 60 / 81 / 120 mm 1.68 / 1.74 / 1.60 / 1.29.
  So 75 mm = size 2.12 x tail 1.24 = 2.62; 81 mm 2.57 x 1.24 = 3.18; 57 mm 2.67 x 1.24 = 3.31.
- How solid each mid-calibre R is: 75 mm solid (FM 6-40 8.7 m [S]; British equivalence 205-250 m2 gives
  8.1-8.9 m); 105 mm solid (FM and lethal area 495 m2); 122 mm fair (lethal area 500-550 m2); 76 mm one
  source (British equivalence, 8.5 m); 45 / 57 mm Soviet figures adjusted [I]; 50 and 88 mm from the rule
  only (88 mm 9.6 m, weak) [I]. The 57 mm gain (3.3 x) is the least backed.
- 81/82 mm: with the wartime round at 0.85-0.9 of the modern 250 m2 (212-225 m2) R is 8.2-8.5 m, size
  2.2-2.3 x, E total 2.7-2.9 x (not 3.2).
So mid calibres gain mostly because today's rings are small for their filler (size part 1.3-2.7 x); the
tail adds the same 24 % to every round; the law itself does not favour mid calibres.

Repeated shelling [W]: a spared man at P has lost 150 x P. A second burst on the same spot kills for sure
wherever P >= 0.5 (inside the 50 % ring, 0.833 R) because the second loss finishes him. Two bursts on the
same men: equal-kill disc 1.428 R, against 1.114 R for one burst and 1.404 R for two independent rolls; so
carried wounds add only 2 % in radius over two clean rolls. Today a second burst adds nothing inside the
kill ring and the health loss outside it is small, so E rewards repeated fire more than today.

### 7.6 Posture: real against the engine stance factors

The engine multiplies the distance by f; under the bell the kill area falls as 1 / f^2 [W]:
squat 1.15 -> 0.76, crawl 1.25 -> 0.64, cover 1.5 -> 0.44, crawl prepared 1.75 -> 0.33, cover prepared
2.0 -> 0.25.
Real (AORG 1944 [S2], modern file 5): lying 1/3 of the standing risk -> f 1.73 (today's crawl prepared,
not plain crawl); firing from an open trench 1/15-1/50 -> f 3.9-7.1; crouching in a trench 1/25-1/100 ->
f 5-10. The engine's 2.0 at most gives 1/4: a man in a trench takes 4-25 x the real risk unless walls and
the trench volume shadow him [I][T]. Far tail: prone and standing alike (RED ratio 0.92-1.00 [S]).

### 7.7 Test-range list for E [T]

1. A human blast_hit handler can read E to 3-4 decimals and tell the bands 0-0.06 / 0.25-0.35 / >= 3.5
   apart; the roll gives the same result on every machine (no desync).
2. Engine health loss for an AI man (200 x E) and a player's man (125 x table x 7) at E 0.02-0.3.
3. A 0.05 m edge behaves as a step; stance factors act on all four layers alike.
4. The ladder (E <= 0.06) leaves trucks, cabins, halftracks, gun shields, aircraft untouched.
5. The plate layer (E 0.3) wounds cabins; with thresholds at 1/4, halftrack bodies and towed guns.
6. Frame time: 8 x 105 mm for 60 s, ladder to 48 m against today's 15 m (N-50 d).
7. The 10 % bleed in human.inc fires per event: 3-4 events per man raise the bleed chance to 27-34 %.
8. Walls shadow the ladder layer as they do today's layers.

### 7.8 Cells that wait or stay unknown

- Fragment perforation of thin plate by calibre and distance: none in the three range notes (only the 1938
  "1-inch pine board" panel test, west). E keeps today's 6 mm radius as a placeholder [I]; no figure made up.
- Overpressure that wrecks a vehicle: none; the man's blast-alone 50 % ring stands in [I].
- Grenade R: no modern lethal area for one round; the modern file's 60-130 m2 (R 4.4-6.4) holds the F-1's
  6 m; stick and egg stay judgements.
- 152/155 mm R: 13.9-18.3 m across sources, the widest spread; kills against today 0.6-1.3 x.
- Rockets: only the 122 mm 9M22 curve; the 132 mm M-13 has no figure.
- Killed share: E treats out of action as dead on the owner's word; the real killed share is about 11-13 %
  of men hit (Bougainville, modern file 4), so E kills about 8 x the men the war records show killed and
  as many as it shows put out of action [W].

------------------------------------------------------------------------------------------------------------

## 8. Option F: half of today's sure kill kept, a real-shaped roll beyond (2026-11-30)

The owner, 2026-11-30: closer to now while staying real; half of today's sure-kill range stays a sure kill for
gameplay; the blast macros may be reworked. Design by the coordinator, checked here [W]. Arithmetic:
E:\arsenal-tmp\wave11\curve\curve-f.js (node; f-base.js + f-main.js + f-extra.js + f-a.js + f-tab.js + f-fl.js);
charts chart-f-grenade.png, chart-f-81mm-mortar.png, chart-f-75mm.png, chart-f-105mm.png, chart-f-152mm.png and
chart-f-overview.png in the same folder. Notes only; nothing run in the game.

Decision, owner 2026-11-30: "A", F-long (8.8) is the chosen fall-off.
- Charts: F-long at w 0.5 is the thick purple curve, F-long at w 0 (today's kill total) is purple dashed, and plain
  F at w 0.5 is the thin red comparison. The overview's thick bars are F-long; the thin bars are plain F.
- Tables: the headline tables are 8.8a (k and rings) and 8.8b (chance and kill shares), F-long at w 0.5. The 8.3
  tables are plain F. They stay as the comparison and as the source of c, T and the kill totals, which F-long
  shares with F at the same w.
- Kill rule, owner 2026-11-30: the core and every ladder roll that comes up kill a man outright at any health.
  See 8.6.1.

### 8.1 The law

- T = today's sure-kill radius from the layers (the black box of the charts); R = real lethal-area radius (7.1).
  For every round the box has no holes, so T is also today's kill-total radius (to 0.01 m).
- Core c = T / 2: chance of death 1 for r <= c.
- Beyond c: P = exp(-(r^2 - c^2) / s), cut to 0 at the 1 % ring r1 = sqrt(c^2 + s ln 100). No thin tail.
- Kill total pi K^2 with K^2 = T^(2(1-w)) x R^(2w): w 0 keeps today's total, w 1 is the real total, w 0.5 gives
  today x R / T.
- With the cut the law kills pi (c^2 + 0.99 s), so s = (K^2 - c^2) / 0.99. With s = K^2 - c^2 (the design as sent)
  the totals fall short by 1 % of s; small, but the tables use the corrected s.
- A man the roll spares loses 150 x P (as in E).
- Ring of chance p: r = sqrt(c^2 - s ln p).

### 8.2 Checks of the design [W]

- K > c holds for every round and every w (closest: OTO at w 1, K 2.5 m against c 2.1 m).
- The coordinator's ring figures agree to 0.2 m. The 81 mm figures sent (2.8 / 5.9 / 9.8 / 13.6 m, 1.5 x)
  are for the wartime R 8.2-8.5 m (0.85-0.9 of 250 m2: 1.48-1.52 x). The table's R 8.9 m gives 6.1 / 10.2 / 14.2
  and 1.60 x.
- The w choice does not matter where R is about T: grenades and 37 mm (kills 0.96-1.03 x at any w). There F changes
  only the shape: half the sure kill, and a roll beyond it.
- 20 mm: T is 0.13 m, so the core means nothing. w 0.5 gives 12 x today's kills, from a rule-only R 1.6 m, all
  inside 1.0 m.
- OTO: w 0.5 cuts kills to 0.59 x (today's Italian ring is wider than the real 2.5 m).

### 8.3 Tables per round

8.3a Rings, m. T = today's sure-kill radius, R = real lethal-area radius, c = T / 2 (the same for every w).

| round            |    T |    R |    c | w 0: 50 / 10 / 1 % | w 0.5: 50 / 10 / 1 % | w 1: 50 / 10 / 1 % |
|------------------|------|------|------|--------------------|----------------------|--------------------|
| F-1 / Mk 2 class |  6.1 |  6.0 |  3.1 | 5.4 / 8.7 / 11.8   | 5.3 / 8.5 / 11.7     | 5.3 / 8.4 / 11.5   |
| M24 stick        |  3.9 |  4.0 |  2.0 | 3.5 / 5.6 / 7.6    | 3.5 / 5.6 / 7.7      | 3.5 / 5.7 / 7.8    |
| M39 egg          |  3.5 |  3.5 |  1.7 | 3.1 / 4.9 / 6.7    | 3.1 / 4.9 / 6.8      | 3.1 / 4.9 / 6.8    |
| OTO / Breda 35   |  4.2 |  2.5 |  2.1 | 3.7 / 6.0 / 8.2    | 3.0 / 4.3 / 5.7      | 2.4 / 2.9 / 3.6    |
| mortar 50 mm     |  3.6 |  6.0 |  1.8 | 3.1 / 5.0 / 6.9    | 4.0 / 6.8 / 9.4      | 5.1 / 8.9 / 12.5   |
| mortar 60 mm     |  4.0 |  6.9 |  2.0 | 3.5 / 5.6 / 7.7    | 4.5 / 7.6 / 10.6     | 5.9 / 10.3 / 14.4  |
| mortar 81/82 mm  |  5.5 |  8.9 |  2.8 | 4.9 / 7.8 / 10.7   | 6.1 / 10.2 / 14.2    | 7.6 / 13.2 / 18.4  |
| mortar 120 mm    | 11.1 | 14.4 |  5.6 | 9.8 / 15.7 / 21.5  | 11.0 / 18.2 / 25.1   | 12.4 / 21.0 / 29.2 |
| 20 mm            |  0.1 |  1.6 |  0.1 | 0.1 / 0.2 / 0.3    | 0.4 / 0.7 / 1.0      | 1.3 / 2.4 / 3.4    |
| 37 mm            |  3.3 |  3.3 |  1.6 | 2.9 / 4.6 / 6.3    | 2.9 / 4.6 / 6.4      | 2.9 / 4.7 / 6.4    |
| 45 mm            |  3.4 |  4.2 |  1.7 | 3.0 / 4.8 / 6.5    | 3.3 / 5.4 / 7.5      | 3.6 / 6.1 / 8.5    |
| 50 mm            |  3.7 |  4.8 |  1.8 | 3.2 / 5.2 / 7.1    | 3.6 / 6.0 / 8.3      | 4.1 / 7.0 / 9.7    |
| 57 mm            |  3.6 |  5.9 |  1.8 | 3.2 / 5.1 / 7.0    | 4.0 / 6.7 / 9.3      | 5.0 / 8.8 / 12.3   |
| 75 mm M48        |  6.0 |  8.7 |  3.0 | 5.3 / 8.4 / 11.6   | 6.3 / 10.4 / 14.5    | 7.5 / 12.8 / 17.9  |
| 76 mm OF-350     |  6.2 |  8.5 |  3.1 | 5.4 / 8.7 / 12.0   | 6.3 / 10.5 / 14.5    | 7.3 / 12.5 / 17.4  |
| 88 mm Sprgr      |  7.4 |  9.6 |  3.7 | 6.5 / 10.4 / 14.3  | 7.3 / 12.1 / 16.7    | 8.3 / 14.0 / 19.5  |
| 105 mm M1        | 10.8 | 12.6 |  5.4 | 9.5 / 15.3 / 21.0  | 10.2 / 16.7 / 23.0   | 11.0 / 18.2 / 25.1 |
| 122 mm OF-462    | 11.3 | 13.0 |  5.7 | 10.0 / 16.0 / 21.9 | 10.6 / 17.3 / 23.8   | 11.3 / 18.7 / 25.9 |
| 152/155 mm       | 17.9 | 15.0 |  9.0 | 15.8 / 25.3 / 34.6 | 14.6 / 22.8 / 30.9   | 13.5 / 20.4 / 27.5 |
| 203 mm M106      | 25.8 | 18.3 | 12.9 | 22.7 / 36.4 / 49.9 | 19.5 / 29.6 / 39.9   | 16.9 / 23.6 / 30.8 |

8.3b Kills against today, and where F at w 0.5 leaves the real figures. "real P at c" = the real chance of
death (E law) at F's core edge, where F says 100 %; "c / 99 %" = F's core against the real 99 % ring (0.1 R);
the ring ratios are F against the real ring of the same chance (E law); "1 % / bell" = F's 1 % ring against the
bell-alone 1 % ring (2.146 R).

| round            | kills x today w 0 / .5 / 1 | real P at c | c / 99 % | 50 % | 10 % | 1 % / bell |
|------------------|----------------------------|-------------|----------|------|------|------------|
| F-1 / Mk 2 class | 1.00 / 0.98 / 0.96         |        77 % |      5.1 | 1.07 | 0.94 |       0.91 |
| M24 stick        | 1.00 / 1.02 / 1.03         |        79 % |      4.9 | 1.05 | 0.92 |       0.90 |
| M39 egg          | 1.00 / 1.00 / 1.01         |        78 % |      5.0 | 1.06 | 0.93 |       0.90 |
| OTO / Breda 35   | 1.00 / 0.59 / 0.35         |        49 % |      8.4 | 1.42 | 1.14 |       1.07 |
| mortar 50 mm     | 1.00 / 1.68 / 2.82         |        92 % |      3.0 | 0.80 | 0.74 |       0.73 |
| mortar 60 mm     | 1.00 / 1.74 / 3.02         |        92 % |      2.9 | 0.79 | 0.73 |       0.72 |
| mortar 81/82 mm  | 1.00 / 1.60 / 2.57         |        91 % |      3.1 | 0.82 | 0.76 |       0.74 |
| mortar 120 mm    | 1.00 / 1.29 / 1.68         |        86 % |      3.9 | 0.92 | 0.83 |       0.81 |
| 20 mm            | 1.00 / 12.31 / 151.48      |       100 % |      0.4 | 0.29 | 0.28 |       0.28 |
| 37 mm            | 1.00 / 1.01 / 1.02         |        78 % |      4.9 | 1.05 | 0.93 |       0.90 |
| 45 mm            | 1.00 / 1.24 / 1.54         |        85 % |      4.0 | 0.94 | 0.85 |       0.83 |
| 50 mm            | 1.00 / 1.31 / 1.72         |        86 % |      3.8 | 0.91 | 0.83 |       0.81 |
| 57 mm            | 1.00 / 1.63 / 2.67         |        91 % |      3.0 | 0.81 | 0.75 |       0.74 |
| 75 mm M48        | 1.00 / 1.45 / 2.12         |        89 % |      3.4 | 0.86 | 0.79 |       0.78 |
| 76 mm OF-350     | 1.00 / 1.37 / 1.89         |        88 % |      3.6 | 0.89 | 0.81 |       0.79 |
| 88 mm Sprgr      | 1.00 / 1.30 / 1.69         |        86 % |      3.8 | 0.92 | 0.83 |       0.81 |
| 105 mm M1        | 1.00 / 1.16 / 1.35         |        83 % |      4.3 | 0.97 | 0.87 |       0.85 |
| 122 mm OF-462    | 1.00 / 1.15 / 1.32         |        83 % |      4.3 | 0.98 | 0.88 |       0.85 |
| 152/155 mm       | 1.00 / 0.84 / 0.70         |        70 % |      6.0 | 1.17 | 1.00 |       0.96 |
| 203 mm M106      | 1.00 / 0.71 / 0.50         |        61 % |      7.0 | 1.28 | 1.07 |       1.01 |

8.3c Reach (outermost radius any layer touches a man), m, and the reach area of F (w 0.5) against today and E.

| round            | today |    E |    F | F / today | F / E |
|------------------|-------|------|------|-----------|-------|
| F-1 / Mk 2 class |   8.0 | 22.9 | 11.7 |      2.14 |  0.26 |
| M24 stick        |   8.5 | 15.2 |  7.7 |      0.82 |  0.25 |
| M39 egg          |   7.5 | 13.3 |  6.8 |      0.81 |  0.26 |
| OTO / Breda 35   |   6.0 |  9.5 |  5.7 |      0.91 |  0.36 |
| mortar 50 mm     |   5.6 | 22.9 |  9.4 |      2.81 |  0.17 |
| mortar 60 mm     |   6.2 | 26.3 | 10.6 |      2.94 |  0.16 |
| mortar 81/82 mm  |   8.7 | 33.9 | 14.2 |      2.67 |  0.18 |
| mortar 120 mm    |  15.3 | 54.9 | 25.1 |      2.69 |  0.21 |
| 20 mm            |   2.5 |  6.1 |  1.0 |      0.15 |  0.03 |
| 37 mm            |   5.8 | 12.6 |  6.4 |      1.20 |  0.26 |
| 45 mm            |   6.0 | 16.0 |  7.5 |      1.55 |  0.22 |
| 50 mm            |   6.5 | 18.3 |  8.3 |      1.65 |  0.21 |
| 57 mm            |   6.4 | 22.5 |  9.3 |      2.13 |  0.17 |
| 75 mm M48        |   9.4 | 33.2 | 14.5 |      2.40 |  0.19 |
| 76 mm OF-350     |   9.7 | 32.4 | 14.5 |      2.24 |  0.20 |
| 88 mm Sprgr      |  12.6 | 36.6 | 16.7 |      1.76 |  0.21 |
| 105 mm M1        |  15.0 | 48.0 | 23.0 |      2.36 |  0.23 |
| 122 mm OF-462    |  15.6 | 49.6 | 23.8 |      2.33 |  0.23 |
| 152/155 mm       |  24.7 | 57.2 | 30.9 |      1.57 |  0.29 |
| 203 mm M106      |  37.2 | 69.8 | 39.9 |      1.15 |  0.33 |

### 8.4 Where F leaves the real figures (w 0.5) [W]

Core:
- The core is wider than the real 99 % ring for every round except 20 mm: 2.9-8.4 x (8.3b), not only for big
  rounds.
- In chance terms the real chance at the core edge is:
  - 83-92 % for the mortars and 45-122 mm (close to F's 100 %);
  - 77-79 % for the grenades and 37 mm;
  - 70 % for 152 mm, 61 % for 203 mm and 49 % for OTO.
- So the owner's half costs the most realism for 152/155 mm, 203 mm and the OTO. For 152 mm the core is 9.0 m,
  against a real 99 % ring of 1.5 m and E's core of 3.1 m.

Middle and far rings (no tail):
- Mortars and 45-122 mm: the 50 % ring is 0.79-0.98 of real and the 10 % ring 0.73-0.88 of real.
- Grenades and 37 mm: 50 % ring 1.05-1.07 of real, 10 % ring 0.92-0.94.
- 152 / 203 mm: 50 % ring 1.17 / 1.28 of real, 10 % ring 1.00 / 1.07.
- The 1 % ring is 0.72-0.85 of the bell-alone 1 % ring for the mortars and 45-122 mm, 0.90-0.91 for the grenades
  and 37 mm, and 0.96-1.07 for 152 / 203 mm and OTO. Against E's tailed 1 % ring (3.81 R) it is 0.40-0.60
  everywhere.

### 8.5 Reach and frame cost [W]

- Reach area of F (w 0.5) against E: 0.16-0.36 x. The frame cost drops 3-6 x against E (8.3c).
- Against today the reach area rises for most rounds, not falls:
  - mortars 2.7-2.9 x;
  - 37-122 mm 1.2-2.4 x;
  - F-1 2.1 x, 152 mm 1.6 x, 203 mm 1.15 x;
  - only the stick and egg grenades (0.8 x), OTO (0.9 x) and 20 mm (0.15 x) shrink.
- On top of that F adds one ladder layer unless the flat 0.1 ring goes (8.6 c).
- Frame cost not measured [T].

### 8.6 Macro rework, as a plan only (no file changed)

Engine readings the plan rests on:
- R1 [V] code read: a man's health loss from a blast is the scripted action `health_damage_blast`, which the mod
  calls inside human.inc `{on blast_hit}`:
  - eHealthDamageBlast in src game/interaction/eIA_Actor.cpp:681-705, registered at :1329, run by
    eHealthDamage::Execute :133;
  - the "200 x E" is its GetDamage (:704); the player branch is 125 x table (:698-701);
  - the flat 200 / 250 / 300 HP steps are the mod's own ("health_damage" c(N)) calls in the same handler.
  - So an event for which the handler calls neither takes no health. The game has not shown this yet [T].
- R2 [V] code read: blast_hit fires once per entity per layer, before the armour step
  (src game/damage/edamageblastwave.cpp:320-329). Its value is that layer's E at the man and its source is the
  weapon or ammo; a layer carries no tag.
- R3 [I]: no other path takes a man's health from a blast. The armour step after blast_hit (:332-353) wounds
  armour areas; human volumes have only pierceAbsorb (human.ext:39-48). Whether a wound on a human area lowers
  health was not traced [T].
- R4 [V] code read: the stance and cover factor scales the distance for every layer (GetShieldFactor :368-389),
  so a ladder layer gets the same stance handling as today's layers.

Files and macros:
1. Senders: shell/.presets (fg_minimum_low, fg_minimum, fg, fg_medium, fg_medium_v3, fg_heavy, fg_maximum,
   :121-251), robz/weapon.inc:33, and the grenade and mortar ammo files.
   - Keep every vehicle-facing layer as it is today: the AT layer, the 3.6 ring, the 1.2-1.5 fragment ramp, the
     fg_heavy 0.2 v ring and the fg_maximum 0.45 v layer.
   - Swap the flat 0.1 outer ring for one ladder layer: E0 flat out to c, then linear to 0 at the 1 % ring. The
     0.1 ring's only roles are 20 HP on a man plus windows and a bleed roll; its 5E 0.5 is under every vehicle
     threshold in robz-blast-units.md section 3 [I].
   - The macro takes c and r1 per round, from 8.3a, written later by a generator.
   - Each converted round gets one stuff tag naming its ladder table group (8.6 c), for example blast_f_a /
     blast_f_b / blast_f_c. Tags only, no flag names.
2. set/interaction_entity/human.inc, the dispatcher {on blast_hit overload}:
   - A blast from stuff tagged blast_f_* goes to a new handler "blast_hit_f".
   - Everything else goes to "blast_hit_main" unchanged: mines, bombs, c4, kamikaze, vehicle explosions,
     unconverted or other mods' ammo, and the canister ring codes.
3. "blast_hit_f" by energy band:
   - E above E0: a vehicle-facing layer. No health, no flat step, no bleed roll.
   - E = E0 (core): the man is killed outright at any health (8.6.1).
   - 0 < E < E0 (ladder): look up the rung in the group's table. Roll the ring-mean kill chance; if it comes up,
     the same outright kill (8.6.1); else take 150 P with ("health_damage" c(N)). The 10 % bleed roll goes here
     only, once per blast.
   - kill_flags as today.
4. Vehicle class thresholds (tank_unarmed.ext, armoredcar.ext, car.ext, cannon_armor.ext, moto.ext) and the
   car.inc / tank.inc / cannon.inc blast_hit energy tests: no change. The ladder's 5E stays at 0.03 or below, under
   all of them.
   - windows.inc has no energy test, so windows break out to F's 1 % ring [I].

Answers:
- (a) Yes [V code R1, R2; T in game]: the core is the ladder's flat part.
  - The handler kills on that band, so no layer has to carry energy that kills a man.
  - Vehicles see today's layers: AT, the overpressure E > 2 radius and the 6 mm plate ring are all unchanged.
  - The one difference is the flat 0.1 ring, which the ladder replaces [I]. Keeping it costs one more layer.
- (b) Between c and T today's layers put E 1.1-1.5 on a man at c, falling to 0.60-0.62 just inside T (75 mm,
  105 mm, 152 mm, F-1; plus 0.1).
  - If the handler applied them: 120-300 HP from 200 x E, plus a flat step of 200-300. Certain death.
  - The handler stops this by calling neither health_damage_blast nor the steps for E above E0 (R1). This is
    possible in script [V code, T game].
  - The thin-class thresholds need not drop: question 43.4 falls away under F.
  - The catch: no layer has a tag, so the outer edge of a fragment ramp passes through the ladder band, and a man
    there reads as on a ladder rung. With E0 0.06 that band is 0.10-0.37 m wide, and 0.5-0.6 m for the stick and
    egg grenades. With E0 0.006 it is ten times narrower.
  - The cost of E0 0.006: the outermost of 32 rungs is 3.5e-4 wide in E, so the handler must read E to 1e-4 [T].
    The canister build already tests codes at 0.0001-0.0002 and 0.00104 (file read, not run).
- (c) Layers and rungs:
  - Layers: today's count, with the 0.1 ring swapped for the ladder. F-1 2; M24 and M39 3; 50 / 60 mm mortars 2;
    fg_minimum_low, fg_minimum and fg_medium_v3 3; fg, fg_medium, fg_heavy and fg_maximum 4; 20 mm 3 (it has no
    0.1 ring).
  - Rungs: 32 plus the core band, with worst health misfit 8-11 %. 48 rungs give 6-8 %, 64 give 4-6 %.
  - The shape of the roll depends on a = c / r1 (0.19-0.37), so one table cannot serve every round: one table at
    a 0.27 misfits by up to 14 % and shifts kills by -7 to +5 %. Three tables cut the shape error to 4 % or less:
    - group a 0.18-0.235: mortars, 45-88 mm;
    - group a 0.235-0.30: grenades, 37 mm, 105-155 mm;
    - group a 0.30-0.38: OTO, 203 mm.
  - The handler then holds 3 x 33 bands. A nested half-split keeps it to about 6 tests per event [I].
- (d) Alerts the handler needs (ROBZ-ALERT, names in robz-script-alerts.md style; con line only):
  - robz_blast_f_band_gap: E fits no band (the final else; free).
  - robz_blast_f_two_ladder: a second ladder event on the same man in one blast, the ramp-fringe case (one test;
    the first-event marker is handler logic, not alert cost).
  - robz_blast_f_no_group: stuff tagged blast_f with no group tag (final else; free).
  - robz_blast_f_core_alive: the core band was applied and the man is alive 0.1 s later (one timer).
  - robz_blast_f_player: a player-controlled man took the F path; the health_damage amounts are untested there
    (one test).
  - Static check S (before release): every ammo that uses an fg_* preset carries a blast_f group tag, and every
    rung amount is 150 or less.


### 8.6.1 Kill rule: outright kill at any health (owner, 2026-11-30)

The owner: the core and the chance rungs "need to kill any infantry at any health". So the core band, and every
rung roll that comes up, must kill the man outright in the handler (heroes, veterans, breeds above 150 HP, full
or part health). It must not be a damage figure sized for 150 HP. Engine lines are from src (C:\dev\as64\src),
code read [V]; mod lines are from human.inc of robz realism mod 1.31.0. Nothing run in the game.

Two ways a script can kill a man outright:

| way                               | engine path                                                                |
|-----------------------------------|----------------------------------------------------------------------------|
| K1 ("health_damage" c(100000)),   | eHealthDamageCount, "health_damage_count" (eIA_Actor.cpp:779-791, :1330),  |
| robz/interaction.inc:31-35        | run by eHealthDamage::Execute :133-245; the "die" effect then calls the    |
|                                   | {on "die"} handler, human.inc:969                                          |
| K2 {call "die"}, as today's       | {on "die"} human.inc:969 -> die_with_blood :1003 -> die_without_blood ->   |
| vehicle contact (human.inc:85-87) | {die} :1020 -> eAction_Die (eIA_Actor.cpp:1266-1273, registered :1327)     |

Both end in the same place: {die} -> eVitalityExtender::Kill (eActorVitality.cpp:286-322) -> Die :640.
- Death animation, scream, blood, throw-off from vehicles: the same {on "die"} chain for both [V file read].
- Item drop: not traced; both reach the same Kill(), so it is the same for both [I, T].
- Kill credit and score: Kill() sends the kill event (SendKillEvent :679-684). Its source comes from
  eDamageSource::SetCurrent (eInflictor.cpp:131-144): the hit in progress (g_damageSource), else the man's last
  recorded attacker (m_lastDamage). So K1 and K2 credit the same shooter when they run inside the blast handler
  [V code: Update sets g_damageSource to the blast source around HitTarget, edamageblastwave.cpp:236-239].

Where they differ:

| check                                  | K1 health_damage_count 100000               | K2 {call "die"}              |
|----------------------------------------|---------------------------------------------|------------------------------|
| impregnable (mission units, any level) | no damage: CanHarm eScenePlayer.cpp:131-133 | only full IMPREGNABLE: :1267 |
| friendly fire off, ally hit            | no damage: CanHarm :134-139                 | dies anyway (no check)       |
| AI-vs-AI difficulty factor 0x11        | applied (:151-155); no effect at 100000     | not applied                  |
| OnDamage (hit reaction, under fire)    | yes, :189                                   | no                           |
| health stats event                     | yes, SetHealth :340-352                     | at death only                |

Pick: K1, ("health_damage" c(100000)), the macro of robz/interaction.inc:31-35. Its effects
{"" "hit" "damage" "die" "die"} put "die" in both the KILLED and the THROWN slots (order eIA_Actor.cpp:119-125,
read :261-264). So the huge figure kills even when the THROWN branch fires instead (:226-229, ratio above 6).
- K1 keeps today's rules: impregnable mission units and allies with friendly fire off are not killed, as with
  today's blast health loss.
- K2 would kill allies in the core with friendly fire off, which is a change from today. Use it only if the owner
  wants that.
- Largest human pool found: 600 % of the 100 HP base (human.ext:5-8). That is body_level_7_charge,
  breed/breed_soldier.inc:768; 550 % at :755; level 7 line 400 %, hardy 450 % (:15-22). Veterancy adds up to
  +0.50 health (breed/mp/robz_vet.inc:37-42), about 900 HP if it multiplies [I].
  - 100000 is over 100 times that.
  - Today's fixed "kill" figures do not reach it. canister_kill 500 (human.inc {on "canister_kill"}), axe 500
    (:116) and stab 1000 (:94) leave a 600-900 HP charge soldier alive [W]. This is an open item for the canister
    build.

Guards that stay in force with K1:
- Impregnable or mission-protected: no damage, so no kill (CanHarm eScenePlayer.cpp:131).
- Already dead or dying:
  - killed needs health > 0 (eIA_Actor.cpp:191);
  - Kill() returns on IsDead (eActorVitality.cpp:311);
  - {on "die"} does its work under `if not dead` (human.inc:972).
- Personage units (single-player heroes with the "personage" able): Kill() knocks them out and starts bleeding
  instead of killing (eActorVitality.cpp:290-309), and does nothing if they are already out (:294-296). This holds
  for both ways. RobZ multiplayer heroes are breeds and are not personages [I].
- A man in a vehicle or at a gun: the {on "die"} branches decide how he dies (human.inc:974-997):
  - car driver and commander: thrown off and killed;
  - ship guns, ladder or tower: thrown off;
  - gun crew: die_with_blood;
  - other vehicles: throw_off_from_vehicle.
  Whether a blast_hit reaches a man inside a closed vehicle at all was not traced [T].
- A senseless man still dies; only the blood decals are skipped (human.inc:1004) [V file read].

Health loss of a spared man: it stays 150 x P whatever his pool.
- A 300 HP man spared at a 50 % rung loses 75 and keeps 225.
- A man already down to 60 HP dies at any rung of 40 % or more even when the roll spares him (150 x 0.4 = 60),
  so for hurt men the real chance is above P [W].

Cover and the 100 % rung: the handler sees E only, never the distance (R2), and cover scales the distance (R4).
- The core band and the "100 %" rung are the same energy band, one test, so they cannot give different results.
- A man in cover inside c whose scaled distance is still within c reads E0 and dies outright.
- If cover pushes his scaled distance past c, he reads a lower E and gets that rung's roll: an outright kill if
  it comes up, else 150 x P. That is the same as a standing man at that farther distance; cover helps only by
  moving him out along the curve [W; T in game].

Alert change: robz_blast_f_core_alive (8.6 d) should also fire when a rung roll came up and the man is alive
0.1 s later. A living man there is a personage, an impregnable man or a friendly-fire ally (expected), or a
fault.

### 8.7 Is fragmentation under-represented? (owner, 2026-11-30) [W]

Yes for the small and mid rounds in F, in the far half. The coordinator's reading holds, checked at 75 mm:
- at 10 m: real bell 27 %, F (w 0.5) 12 %, F (w 0) 3.5 %, today 0, F-long 14 %;
- at 15 m: bell 5 %, F 0, F-long 3 %.
For 152 mm and up, and for the OTO, F already reaches the real rings.

The kill shares (8.8b) show why: the bell puts 47-72 % of its kills beyond T for the mortars and 45-122 mm; F puts
34-52 % there. F's core holds 15-22 % of its kills, against the bell's 8-17 % inside c.

### 8.8 Variant F-long ("long skirt")

Same c and the same kill total as F at the same w. Beyond c, P = 100^(-(u / u1)^k), with u = r^2 - c^2 and
u1 = r1^2 - c^2. That form puts the 1 % ring at r1 = 2.146 R (the bell-alone 1 % ring). k is solved so the cut
law keeps the total.
- Where F's own 1 % ring already reaches 2.146 R, no k <= 1 exists, so k = 1 is kept and F-long equals F
  (marked "1 *"): OTO and 203 mm. 20 mm is also kept at F (T 0.13 m; the solve gives k 0.11, a needle).
- The coordinator's hand figures for 75 mm (k about 0.64, rings 5.2 / 11.1 / 18.7 m) agree: k 0.65 and
  5.2 / 11.2 / 18.7 m.

What F-long does: with the total fixed, a longer skirt has to be paid for in the middle. At T the chance falls,
for example 75 mm 54 % to 41 % against a real 62 %; 81 mm 58 % to 42 % against 68 %. So F-long matches the real
far rings but moves further from real between c and T. The kill share beyond T rises from 44 % to 52 % at 75 mm
(bell 62 %).
- To raise the far half without that cost, the total has to rise: w toward 1 (F at w 1, 75 mm: 50 / 10 / 1 % at
  7.5 / 12.8 / 17.9 m, 2.1 x today's kills).
- F-long needs 32 rungs for 9 % worst misfit (64 for 5 %). Its shape depends on both a and k, so it needs more
  handler table groups than F [I].

8.8a F-long at w 0.5: k and rings (same core c and kill total as F; 1 % ring at the bell 1 % ring 2.146 R).

| round            |    k | F-long 50 / 10 / 1 % | F 50 / 10 / 1 %      | bell 50 / 10 / 1 %   |
|------------------|------|----------------------|----------------------|----------------------|
| F-1 / Mk 2 class | 0.84 | 5.1 / 8.8 / 12.9     | 5.3 / 8.5 / 11.7     | 5.0 / 9.1 / 12.9     |
| M24 stick        | 0.82 | 3.3 / 5.8 / 8.6      | 3.5 / 5.6 / 7.7      | 3.3 / 6.1 / 8.6      |
| M39 egg          | 0.83 | 2.9 / 5.1 / 7.5      | 3.1 / 4.9 / 6.8      | 2.9 / 5.3 / 7.5      |
| OTO / Breda 35   |  1 * | as F                 | 3.0 / 4.3 / 5.7      | 2.1 / 3.8 / 5.4      |
| mortar 50 mm     | 0.59 | 3.1 / 7.3 / 12.9     | 4.0 / 6.8 / 9.4      | 5.0 / 9.1 / 12.9     |
| mortar 60 mm     | 0.58 | 3.5 / 8.3 / 14.8     | 4.5 / 7.6 / 10.6     | 5.7 / 10.5 / 14.8    |
| mortar 81/82 mm  | 0.61 | 4.9 / 11.1 / 19.1    | 6.1 / 10.2 / 14.2    | 7.4 / 13.5 / 19.1    |
| mortar 120 mm    | 0.70 | 9.6 / 19.4 / 30.9    | 11.0 / 18.2 / 25.1   | 12.0 / 21.8 / 30.9   |
| 20 mm            |  1 * | as F                 | 0.4 / 0.7 / 1.0      | 1.3 / 2.4 / 3.4      |
| 37 mm            | 0.82 | 2.7 / 4.8 / 7.1      | 2.9 / 4.6 / 6.4      | 2.7 / 5.0 / 7.1      |
| 45 mm            | 0.72 | 2.9 / 5.7 / 9.0      | 3.3 / 5.4 / 7.5      | 3.5 / 6.4 / 9.0      |
| 50 mm            | 0.70 | 3.2 / 6.4 / 10.3     | 3.6 / 6.0 / 8.3      | 4.0 / 7.3 / 10.3     |
| 57 mm            | 0.60 | 3.2 / 7.3 / 12.7     | 4.0 / 6.7 / 9.3      | 4.9 / 9.0 / 12.7     |
| 75 mm M48        | 0.65 | 5.2 / 11.2 / 18.7    | 6.3 / 10.4 / 14.5    | 7.2 / 13.2 / 18.7    |
| 76 mm OF-350     | 0.68 | 5.4 / 11.2 / 18.2    | 6.3 / 10.5 / 14.5    | 7.1 / 12.9 / 18.2    |
| 88 mm Sprgr      | 0.70 | 6.4 / 12.9 / 20.6    | 7.3 / 12.1 / 16.7    | 8.0 / 14.6 / 20.6    |
| 105 mm M1        | 0.75 | 9.3 / 17.6 / 27.0    | 10.2 / 16.7 / 23.0   | 10.5 / 19.1 / 27.0   |
| 122 mm OF-462    | 0.76 | 9.7 / 18.2 / 27.9    | 10.6 / 17.3 / 23.8   | 10.8 / 19.7 / 27.9   |
| 152/155 mm       | 0.93 | 14.3 / 23.1 / 32.2   | 14.6 / 22.8 / 30.9   | 12.5 / 22.8 / 32.2   |
| 203 mm M106      |  1 * | as F                 | 19.5 / 29.6 / 39.9   | 15.2 / 27.8 / 39.3   |

8.8b Chance of death, %, at 0.5 T / T / 1.5 T / 2 T / 3 T (today: 100 inside T, 0 beyond), and the share of each
curve's kills inside the core c, between c and T, and beyond T, %. Bell = exp(-(r/R)^2) alone; F and F-long at w 0.5.

| round            | bell: chance at 0.5/1/1.5/2/3 T | F: chance              | F-long: chance         |
|------------------|---------------------------------|------------------------|------------------------|
| F-1 / Mk 2 class | 77 / 35 / 10 / 2 / 0            | 100 / 36 / 7 / 0 / 0   | 100 / 34 / 8 / 1 / 0   |
| M24 stick        | 79 / 38 / 11 / 2 / 0            | 100 / 38 / 8 / 0 / 0   | 100 / 35 / 9 / 2 / 0   |
| M39 egg          | 78 / 37 / 11 / 2 / 0            | 100 / 37 / 7 / 0 / 0   | 100 / 34 / 9 / 2 / 0   |
| OTO / Breda 35   | 49 / 6 / 0 / 0 / 0              | 100 / 11 / 0 / 0 / 0   | 100 / 11 / 0 / 0 / 0   |
| mortar 50 mm     | 92 / 70 / 45 / 24 / 4           | 100 / 60 / 25 / 8 / 0  | 100 / 43 / 22 / 11 / 3 |
| mortar 60 mm     | 92 / 72 / 48 / 27 / 5           | 100 / 61 / 27 / 8 / 0  | 100 / 43 / 22 / 11 / 3 |
| mortar 81/82 mm  | 91 / 68 / 42 / 21 / 3           | 100 / 58 / 23 / 6 / 0  | 100 / 42 / 21 / 10 / 2 |
| mortar 120 mm    | 86 / 55 / 26 / 9 / 0            | 100 / 49 / 15 / 3 / 0  | 100 / 40 / 16 / 6 / 0  |
| 20 mm            | 100 / 99 / 99 / 97 / 94         | 100 / 94 / 85 / 73 / 49 | 100 / 94 / 85 / 73 / 49 |
| 37 mm            | 78 / 37 / 11 / 2 / 0            | 100 / 38 / 7 / 0 / 0   | 100 / 34 / 9 / 2 / 0   |
| 45 mm            | 85 / 52 / 23 / 7 / 0            | 100 / 47 / 14 / 2 / 0  | 100 / 39 / 15 / 5 / 0  |
| 50 mm            | 86 / 56 / 27 / 10 / 1           | 100 / 50 / 16 / 3 / 0  | 100 / 40 / 16 / 6 / 0  |
| 57 mm            | 91 / 69 / 43 / 23 / 4           | 100 / 59 / 24 / 7 / 0  | 100 / 42 / 21 / 10 / 2 |
| 75 mm M48        | 89 / 62 / 35 / 15 / 1           | 100 / 54 / 19 / 5 / 0  | 100 / 41 / 19 / 8 / 1  |
| 76 mm OF-350     | 88 / 59 / 30 / 12 / 1           | 100 / 52 / 17 / 4 / 0  | 100 / 41 / 18 / 7 / 0  |
| 88 mm Sprgr      | 86 / 55 / 26 / 9 / 0            | 100 / 49 / 15 / 3 / 0  | 100 / 40 / 16 / 6 / 0  |
| 105 mm M1        | 83 / 48 / 19 / 5 / 0            | 100 / 44 / 11 / 2 / 0  | 100 / 38 / 13 / 4 / 0  |
| 122 mm OF-462    | 83 / 47 / 18 / 5 / 0            | 100 / 44 / 11 / 2 / 0  | 100 / 38 / 13 / 4 / 0  |
| 152/155 mm       | 70 / 24 / 4 / 0 / 0             | 100 / 28 / 3 / 0 / 0   | 100 / 28 / 4 / 0 / 0   |
| 203 mm M106      | 61 / 14 / 1 / 0 / 0             | 100 / 20 / 1 / 0 / 0   | 100 / 20 / 1 / 0 / 0   |

| round            | kill share core / c to T / past T: bell | F            | F-long       |
|------------------|-----------------------------------------|--------------|--------------|
| F-1 / Mk 2 class | 23 / 42 / 35                            | 25 / 48 / 27 | 25 / 44 / 30 |
| M24 stick        | 21 / 40 / 38                            | 25 / 47 / 28 | 25 / 43 / 32 |
| M39 egg          | 22 / 41 / 37                            | 25 / 48 / 28 | 25 / 44 / 32 |
| OTO / Breda 35   | 51 / 43 / 6                             | 42 / 52 / 6  | 42 / 52 / 6  |
| mortar 50 mm     | 8 / 21 / 70                             | 15 / 35 / 51 | 15 / 27 / 59 |
| mortar 60 mm     | 8 / 20 / 72                             | 14 / 34 / 52 | 14 / 26 / 60 |
| mortar 81/82 mm  | 9 / 23 / 68                             | 16 / 36 / 48 | 16 / 28 / 56 |
| mortar 120 mm    | 14 / 31 / 55                            | 19 / 41 / 39 | 19 / 35 / 46 |
| 20 mm            | 0 / 0 / 99                              | 2 / 6 / 92   | 2 / 6 / 92   |
| 37 mm            | 22 / 41 / 37                            | 25 / 47 / 28 | 25 / 43 / 32 |
| 45 mm            | 15 / 33 / 52                            | 20 / 42 / 37 | 20 / 36 / 44 |
| 50 mm            | 14 / 31 / 56                            | 19 / 41 / 40 | 19 / 34 / 47 |
| 57 mm            | 9 / 22 / 69                             | 15 / 35 / 49 | 15 / 27 / 57 |
| 75 mm M48        | 11 / 26 / 62                            | 17 / 38 / 44 | 17 / 31 / 52 |
| 76 mm OF-350     | 12 / 29 / 59                            | 18 / 40 / 42 | 18 / 33 / 49 |
| 88 mm Sprgr      | 14 / 31 / 55                            | 19 / 41 / 39 | 19 / 35 / 46 |
| 105 mm M1        | 17 / 35 / 48                            | 22 / 44 / 34 | 22 / 38 / 40 |
| 122 mm OF-462    | 17 / 36 / 47                            | 22 / 44 / 34 | 22 / 39 / 39 |
| 152/155 mm       | 30 / 46 / 24                            | 30 / 51 / 19 | 30 / 49 / 21 |
| 203 mm M106      | 39 / 47 / 14                            | 35 / 52 / 12 | 35 / 52 / 12 |

What fragmentation does that none of the curves (today, bell, E, F, F-long) carries:
- Wounding without death beyond the health loss: real fragment wounds put men out of action for days with no
  death, and the killed share is only about 11-13 % of men hit (7.8). The curves treat out of action as death and
  give survivors only a health loss; no slowed, bleeding or disabled state follows from the distance [S2 / I].
- Fragments against thin plate and gun crews beyond today's plate ring: under F the ladder (5E 0.03 or less)
  reaches no plate, and gun shields, open crews in halftracks and cabins are hit only by today's layers. Real
  fragments perforate thin plate and hit crews well past the 6 mm ring, but there are no figures (7.8) [I].
- Sideways spray of a flat-trajectory shell against the round pattern of a mortar bomb: a shell landing at a low
  angle throws most fragments to the sides in a butterfly pattern and few forward or back, while a near-vertical
  mortar bomb gives a round pattern. Every curve here is round; the engine's layers are round too
  (edamageblastwave.cpp, distance only) [S2 / V].
- Shadowing by ground and bodies: real fragments are stopped by the first man or a fold of the ground.
  - Correction 2026-11-30, from the code read in 8.9: the engine does block a ray with terrain, and men's own
    volumes stand on the rays. How much a man shields the man behind him is still open [T].

### 8.9 Cover and shielding under F-long (owner question, 2026-11-30)

The owner: "How will the kill checks handle objects being in the way that would normally save a unit from said
shrapnel kills? Blast handles this but doesn't do percent checks".

Short answer:
- The roll runs only when blast_hit reaches the man, so the engine's own shielding decides first, layer by layer.
- The ladder layer is weak, so it breaks nothing. Cover that today's strong layers break still stands in its way.
- Under F as planned, a man behind such cover inside c can come out alive where today he dies. 8.9.6 gives the
  ways to fix this.

Engine lines: src game/damage/edamageblastwave.cpp unless named, code read [V]; mod lines: robz realism mod 1.31.0.

8.9.1 How a layer is judged [V code read]
- Each `damage blastwave` block is its own effect. In Start() (:134-212) it collects every able-blast volume in
  its sphere (:272-302) and casts one ray from the burst to the nearest point of each (:148-151).
  - The volumes on each ray are sorted nearest first (:161-173). Each takes power - absorbed (:177-178), and
    absorbed grows by what that volume keeps (:194).
  - What a volume keeps is set by ePenetration::ApplyBlast (game/entity/eGameEntityArmor.cpp:171-192):
    - below its blast threshold, or pierced but not broken: it keeps everything, and nothing passes behind it;
    - broken (damage >= integrity): it keeps the share integrity / damage and passes the rest;
    - a volume its owner cannot be harmed on (CanHarm false: impregnable, or an ally of the shooter with
      friendly fire off) keeps everything (:173-176).
- All of this is worked out at the burst instant. The break itself, and every {on blast} / {on blast_hit}
  script, happens later, when the front arrives at d / 15 m/s (:70-74, :201-206, Update :228-243,
  HitTarget :304-353).
  - So a fence that a strong layer breaks has already been judged as standing when the ladder layer of the same
    burst cast its rays. This holds if both layers start in the same tick, and the start order was not traced
    [I, T].
  - A script that removes cover (a hedge at E > 0.75, a crown at E > 0.75, delete_after_blast at E > 0.8) acts
    only on arrival. It helps the next burst, never the layer that triggered it.
- 8.9.1a Answer to point 1: an unbroken able-blast volume blocks the ladder completely, so light cover gives full
  protection from the roll [V code]. The ladder's 5E is 0.03 or less (8.6), below any armour threshold it would
  have to break.
  - Exception [I]: a volume with no armour thickness gets threshold 0 and durability 0.001
    (eGameEntityArmor.cpp:218-247, 249-278), so it breaks at once and keeps about 0.001 of energy.
  - A crown or hedge with no armour area passes nearly everything, but takes a fixed bite. That bite could eat
    the outer rungs (E about 1e-4) whole. GetThickness for such volumes was not read [T].
- Light-cover thresholds in the mod scripts, all {on blast} or {on blast_hit}, so applied on arrival (E is the
  layer value, min_energy is strictly greater):

| object                         | threshold and effect                             | where               |
|--------------------------------|--------------------------------------------------|---------------------|
| tree                           | crown: stir; other volume E > 2: start_fall      | flora.inc:58-64     |
| crown fall                     | E > 0.75                                         | flora.inc:209-210   |
| delete_after_blast (flora)     | E > 0.8: hide                                    | flora.inc:279-283   |
| cabbage and the like           | E > 1: impulse                                   | flora.inc:310-312   |
| hedge_bush                     | E > 0.75: body volume loses blast; E > 2: delete | special.inc:112-118 |
| hedge_bump                     | E > 7: delete                                    | special.inc:100-102 |
| sandbag heap                   | E > 2.5 stage 1, E > 5 stage 2                   | special.inc:125-131 |
| construction parts (fences...) | E > 0.1 dust; breaks by break_armor (armour)     | parts.inc:39-60     |

  The engine armour thresholds of fences and crates sit in their entity files and were not read [T].

8.9.2 Point 2, layer order and time. Each layer judges its rays at its own Start(). The front reaches a volume at
d / 15 m/s, and breaks and scripts run then. Several blastwave blocks of one preset most likely start in the same
tick, in the order written [I]: that start code is in the effect system and was not read. If they do, the order
does not matter: every layer of the burst sees the cover as it stood before the burst [V for per-layer Start
judging].

8.9.3 Point 3, best ray. Each able-blast volume of the man is its own target. Its energy is the best over every
ray that crosses it (:182), aimed at it or at another volume.
- Blocked volumes drop out (:198). blast_hit fires once per entity, on the first of its volumes the front reaches
  (:320-329, sort :206 and :482-484).
- So a man with one volume showing over a low wall gets blast_hit with that volume's energy: full energy for that
  distance [V].
- Soldier volumes: human.ext names head, body, foot1l, foot1r, foot2l and foot2r in its armour areas
  (properties/human.ext:37-49). Blast is on for every volume by default (game/entity/eGameEntityVolume.cpp:70-73).
  The model's own volume list was not read, so the full count is [T].

8.9.4 Point 4, men and terrain.
- Terrain: before the volume trace, each ray gets a ground test from the burst to the target point plus one unit
  up (:152-159). If the ground is in the way, that ray is skipped for everyone. So a ridge, a crater rim or a trench
  cut into the terrain blocks fully [V]. Trench objects (trench.inc) are entities and shield by their volumes.
- Men: soldiers' volumes are able-blast and sit on the rays like any other volume [V].
  - A man of the shooter's own side, with friendly fire off, keeps everything (ApplyBlast :173-176), so he fully
    shields an enemy behind him from that shooter's blast [V code].
  - Any other man shields by his armour area. human.ext gives only pierceAbsorb, so the blast threshold and
    durability fall back to the thickness defaults (eGameEntityArmor.cpp:218-278). How much he lets through was
    not worked out [I, T].
- Stance and cover multiply the distance (:282, :368-389): x1.15 squat, x1.25 crawl, x1.5 cover, x1.75 crawl
  prepared, x2.0 cover prepared (difficulty_generic.inc:17-21, per robz-blast-units.md).

8.9.5 Point 5, buildings and vehicles. blast_hit needs an able-blast volume, an owner that is not inactive, and
not IMPREGNABLE (IsReached :214-226).
- In a building: the walls stand on the ray, so he is hit only if a wall breaks or a ray finds an opening [V for
  the ray rule].
- Crew inside a closed vehicle: whether they are in the entity tree with able-blast volumes was not traced
  [I, T]. Today the vehicle scripts (car.inc, tank.inc) decide crew deaths.
- Exposed gun crews are ordinary targets.

8.9.6 Point 6, what script and data can do:

| way                    | what it does                                       | trade                               |
|------------------------|----------------------------------------------------|-------------------------------------|
| W1 accept              | Light cover blocks the ladder, so it saves a man   | A man behind a hedge inside c lives |
|                        | beyond and inside c.                               | where today he dies. A cover buff.  |
| W2 strong-layer        | The handler also reads today's strong layers. They | Needs a per-preset E -> distance    |
| fallback in the        | pass any cover they would break (judged at Start). | table and a first-event marker (8.6 |
| handler                | A man who got a strong hit and no ladder hit is    | d alert). Most script work.         |
|                        | rolled from the strong E.                          |                                     |
| W3 delay the ladder    | The ladder starts after the strong layer reaches   | The kill comes 1-2 s after the bang |
| layer                  | the cover (r1 / 15 s, up to about 2 s), so it sees | and men may move meanwhile. A delay |
|                        | broken or disabled cover.                          | on a blastwave block is unproven.   |
| W4 lower light-cover   | Light cover breaks at the ladder's 5E of 0.03 and  | Every burst breaks it out to the    |
| armour                 | passes the ladder at Start. Engine armour only;    | 1 % ring: much more destruction and |
|                        | scripted disables do not help.                     | frame cost.                         |
| W5 ladder band above   | Raise E0 into a band above the light-cover armour  | Breaks thin plate and glass, so it  |
| light cover, below     | threshold and below every vehicle class (robz-     | collides with 8.6 (b). The vehicle  |
| every vehicle          | blast-units.md section 3).                         | margin may not exist.               |

Advised [I]: W1 to start, plus W2 if the owner wants today's "a hedge does not save you" inside c.

To prove on the test range: run with dbg_blast on, which prints each volume's energy and thickness (:354-364).
- A man behind a hedge, a fence, a crate and a sandbag at 0.5 c, c and 1.5 c: see whether the ladder line
  reaches him.
- Whether the strong layers and the ladder start in the same tick.
- How much a man shields the man behind him.
- A man in a trench and behind a terrain fold.
- Crew in an open and a closed vehicle.
- The ladder's outer rungs behind a crown, to check the 0.001 bite.

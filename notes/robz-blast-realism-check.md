# Blast of every explosive: is it realistic, and one rule for all

**State: PROPOSAL, nothing built.** Date 2026-12-24. Mod values were read at RobZ commit 725b7a375, engine rules at AS64 (as2) commit
f3973046 (1.3.0). Everything is calculated from the files; nothing was run in the game.
Marks: [V] read in a file, [S] stated in a source, [F] fitted to stated figures, [E] estimate or judgement.
Every round, 211 rows: notes/robz-blast-all-explosives.tsv. Rockets as weapons: notes/robz-rocket-launcher-strength.md.
Builds on robz-blast-curve-proposal.md (section 8), robz-blast-real-ranges-west / -east / -modern.md, robz-near-miss-realism.md.

## 1. Result

**Partly realistic.** Three things are right, three are not.

| Part | Judgement |
|---|---|
| Size against explosive | Right. The kill radius grows with the cube root of the explosive, about 6 to 11 m x kg^(1/3), hand grenades more |
| Near misses on vehicles | Right in kind since 2026-12-22: chances for tracks, tyres and parts, no sure wreck, thick plates protect |
| Walls, ground, posture | Right in kind: ground and walls stop a blast, lying and cover shorten its reach |
| **Falling chance to kill** | **Wrong. Every man inside a sharp edge dies, nobody outside it does. In reality the chance falls slowly: 75 mm at 6 m about 60 %, at 10 m 27 %, at 15 m 5 %** |
| **Steel is not counted** | **Wrong. In the open, fragments kill, not blast. The mod sizes a round by its explosive alone, so mortars and guns up to 100 mm are too weak and most rounds from 150 mm up too strong** |
| **Hand-written large rounds** | **Out of line. The 28 cm, BM-31, Type 4, Sturmtiger, Petard, Karl, 21 cm Italian and bomb rounds have a strong centre twice as wide as shells with the same explosive** |

The realistic curve was already designed and chosen on 2026-11-30 (F-long, curve proposal 8.8). It was built only in the blast test
range sub-mod and never run or moved into the mod. That is the main reason why the first two faults still stand.

## 2. How it works today

- A burst is 2 to 5 waves. Each has full energy to an inner radius and falls in a straight line to 0 at an outer radius (as2
  `edamageblastwave.cpp`) [V].
- A man over energy 0.59 loses 200 HP or more and dies (`human.inc`, blast_hit_main) [V]. "Sure kill now" below is that radius. Outside
  it he loses some health and can bleed.
- Posture multiplies the distance: 1.15 crouching, 1.25 lying, 1.5 in cover, 1.75 to 2.0 when prepared [V]. In reality the risk of a man
  lying down is 1/3 and in an open trench 1/15 to 1/50 [S1]. The game gives 1/1.6 lying and at best 1/4, but ground and trench walls
  also block the wave itself.
- Vehicles: since 2026-12-22 the near miss rule takes over (`robz_nearmiss.inc`, `robz_nearmiss_cap.inc`). A plate or track that a near
  burst breaks is mended at once, and one chance table for each size class decides instead [V]. A direct hit has its own rules.
- Rockets have no rule of their own. A rocket and a shell with the same explosive get about the same radius.

## 3. Real figures

### 3.1 Blast and fragments apart

- Fragments decide the reach in the open. The effective radius of fragments is larger than that of blast [S2]. For 155 mm: death by blast to
  about 15 m at most, by fragments to 25 m, injury to 40 m and further [S3]; these are the widest figures found, and blast alone kills
  half of the men only to about 2 m by the lung curves (robz-blast-real-ranges-modern.md 6.2).
- Published areas in which a man is put out of action [S2], as the radius R of a circle with that area:

| Round | Explosive kg | Area m2 | R m |
|---|---|---|---|
| 60 / 81 / 120 mm mortar | 0.3 / 0.8 / 2.5 | 150 / 250 / 650 | 6.9 / 8.9 / 14.4 |
| 105 / 122 / 152 / 155 mm shell | 2 / 3.6 / 6.25 / 6.9 (table: 11) | 495 / 550 / 605 / 665 | 12.6 / 13.2 / 13.9 / 14.5 |
| 107 / 122 / 220 / 300 mm rocket | 1.3 / 6.4 / 52 / 75 | 450 / 700 / 1700 / 2400 | 12.0 / 14.9 / 23.3 / 27.6 |

- The chance by distance is published for one round, the 122 mm rocket [S3]: 96 % at 3 m, 85 % at 6, 64 % at 10, 36 % at 15, 17 % at 20.
  It fits P = exp(-(r/R)^2) to the percent.
- British wartime comparison of shells [S1], 25-pounder = 1: 76 mm 0.9, 105 mm US 1.7, 122 mm 2.2, 15 cm 2.8, 155 mm 2.9, 152 mm 3.8,
  203 mm 3.5 to 4.6. The 203 mm has 8 times the explosive of the 105 mm and only 2 to 2.7 times the effect.

### 3.2 Rockets: thin walls

- US intelligence on the German rockets: "The walls of the rocket yield little fragmentation, and the effect is chiefly blast" [S4].
- A thin case takes less from the blast. By Fisher's formula, blast charge = explosive x (0.2 + 0.8 / (1 + steel / explosive)) [S5]:
  155 mm shell 32 %, Land Mattress 39 %, 28 cm rocket 79 % of the explosive [E for the steel of the rockets].
- So a rocket should have a somewhat wider sure zone from blast and no more reach than a shell with the same explosive. The 28 cm rocket
  is the clearest case: 50 kg of explosive, but only about 18 kg of steel around it. Blast alone kills half of the men to about 7 m.
- M-13 (BM-13): fragment radius 8 to 10 m, single fragments to 25 or 30 m [S6].
- **The mod does not reflect any of this.** For the medium rockets it makes little difference, for the 28 cm rocket a lot.

### 3.3 Vehicles

- 155 mm shells within about 30 m usually damaged road wheels and tracks of tanks, often sights and machine guns, in US firing tests of
  1988 and 2003 [S7]. That supports chances over a wide zone, which the near miss rule has.
- By blast alone a tank must be very close: about 1.3 m for a 500 lb bomb (table in robz-heavy-he-and-mine-sources.md, report not
  named). Scaled with the cube root that is 0.3 m x kg^(1/3).

## 4. The rounds against the real figures

R = real radius: at this distance 37 % of standing men are put out of action, and the area of the circle equals the real total. "Kill area
now" compares the game's sure kill circle with that total: 100 % = as many men as in reality. "Half way" is the change in kills under the
rule of section 6. Blast alone: distance at which blast kills half of the men (Kinney-Graham pressure, Bass 2008 lung curve, Fisher's
formula for the case) [F]. Error of a fitted R up to about 16 %; steel of rocket warheads is estimated [E].

| Round | Explosive kg | Steel kg | Sure kill now m | Blast alone m | R m | Kill area now, real = 100 % | Half way, x now |
|---|---|---|---|---|---|---|---|
| **Hand grenades** | | | | | | | |
| F-1 | 0.06 | 0.54 | 6.1 | 0.1 | 6.0 S | 104 % | 0.98 |
| Mk 2 | 0.05 | 0.54 | 5.9 | 0.1 | 6.0 S | 97 % | 1.01 |
| M24 stick grenade | 0.17 | 0.25 | 3.4 | 0.2 | 4.0 S | 71 % | 1.19 |
| M39 egg grenade | 0.11 | 0.12 | 3.0 | 0.2 | 3.5 S | 74 % | 1.16 |
| OTO 35 | 0.04 | 0.17 | 3.0 | 0.1 | 2.5 S | 146 % | 0.83 |
| **Mortars** | | | | | | | |
| 50 mm | 0.12 | 0.80 | 3.6 | 0.2 | 6.0 F | 35 % | 1.68 |
| 60 mm | 0.15 | 1.2 | 4.0 | 0.2 | 6.8 F | 34 % | 1.71 |
| 82 mm | 0.41 | 2.7 | 5.6 | 0.3 | 8.9 S | 39 % | 1.60 |
| 8 cm | 0.50 | 3.0 | 5.8 | 0.3 | 8.9 S | 43 % | 1.52 |
| 81 mm heavy bomb | 1.9 | 2.9 | 9.2 | 1.2 | 9.0 F | 104 % | 0.98 |
| 4.2 inch | 3.6 | 7.5 | 11.8 | 1.6 | 12.2 F | 94 % | 1.03 |
| 120 mm | 2.8 | 13.0 | 11.1 | 1.2 | 14.4 S | 60 % | 1.29 |
| 150 mm | 4.1 | 21.5 | 14.3 | 1.4 | 17.0 F | 71 % | 1.19 |
| **Guns and howitzers** | | | | | | | |
| 37 mm | 0.07 | 0.58 | 3.3 | 0.1 | 3.6 F | 85 % | 1.09 |
| 45 mm | 0.10 | 2.0 | 3.4 | 0.1 | 4.2 S | 65 % | 1.24 |
| 50 mm | 0.17 | 1.7 | 3.7 | 0.2 | 5.0 F | 54 % | 1.36 |
| 57 mm | 0.20 | 3.5 | 3.6 | 0.2 | 5.9 S | 37 % | 1.63 |
| 75 mm US | 0.68 | 5.9 | 6.0 | 0.3 | 8.7 S | 47 % | 1.46 |
| 76 mm Soviet | 0.62 | 5.6 | 5.9 | 0.3 | 7.7 F | 59 % | 1.30 |
| 88 mm | 0.82 | 8.4 | 7.4 | 0.3 | 8.7 F | 72 % | 1.18 |
| 105 mm US | 2.1 | 12.9 | 10.8 | 0.9 | 12.6 S | 74 % | 1.16 |
| 10.5 cm German | 1.5 | 13.5 | 10.3 | 0.4 | 10.4 F | 97 % | 1.01 |
| 122 mm | 3.7 | 21.8 | 11.8 | 1.3 | 13.2 S | 80 % | 1.12 |
| 128 mm | 3.1 | 22.9 | 11.5 | 1.2 | 12.9 F | 79 % | 1.12 |
| 15 cm sFH 18 | 4.3 | 39.1 | 14.8 | 1.4 | 15.1 F | 96 % | 1.02 |
| 15 cm sIG 33 | 8.3 | 29.6 | 21.7 | 2.2 | 15.8 F | 188 % | 0.73 |
| 152 mm | 6.2 | 37.3 | 17.9 | 1.8 | 13.9 S | 166 % | 0.78 |
| 155 mm US | 6.4 | 36.5 | 17.9 | 1.8 | 15.0 S | 143 % | 0.84 |
| 183 mm | 12.6 | 78.5 | 21.6 | 2.5 | 20.4 F | 112 % | 0.95 |
| 203 mm US | 16.7 | 74.0 | 25.8 | 3.1 | 18.3 S | 199 % | 0.71 |
| 21 cm | 17.4 | 95.6 | 27.5 | 3.0 | 22.3 F | 152 % | 0.81 |
| 280 mm | 58.7 | 227 | 39.1 | 5.6 | 31.8 F | 151 % | 0.81 |
| 290 mm Petard | 12.7 | 5.4 | 18.8 | 3.9 | 16.8 F | 125 % | 0.89 |
| 60 cm Karl, light shell | 220 | 1480 | 49.4 | 9.3 | 56.5 F | 76 % | 1.14 |
| **Rockets** | | | | | | | |
| BM-8, 82 mm | 0.64 | 2.5 | 6.0 | 0.3 | 9.4 F | 40 % | 1.58 |
| 8 cm R-Vielfachwerfer | 0.60 | 2.5 | 5.8 | 0.3 | 9.3 F | 38 % | 1.62 |
| Calliope, 4.5 inch | 2.3 | 7.0 | 9.3 | 1.2 | 12.1 F | 59 % | 1.30 |
| Land Mattress | 3.2 | 10.0 | 11.1 | 1.4 | 12.9 F | 74 % | 1.16 |
| 15 cm Nebelwerfer 41 | 2.5 | 10.0 | 12.1 | 1.2 | 12.3 F | 96 % | 1.02 |
| BM-13, 132 mm | 4.9 | 17.0 | 14.3 | 1.7 | 14.0 F | 105 % | 0.98 |
| Tulip, 60 lb | 5.5 | 21.4 | 12.9 | 1.8 | 14.3 F | 81 % | 1.11 |
| Type 4, 20 cm | 16.2 | 30.0 | 20.6 | 3.5 | 17.6 F | 136 % | 0.86 |
| BM-31, 300 mm | 28.9 | 25.0 | 25.1 | 5.2 | 19.7 F | 162 % | 0.79 |
| 28 cm, Stuka zu Fuss | 49.9 | 18.0 | 30.1 | 7.4 | 21.9 F | 189 % | 0.73 |
| 38 cm Sturmtiger | 125 | 220 | 40.9 | 9.0 | 26.1 F | 244 % | 0.64 |
| **Bombs** | | | | | | | |
| 500 lb bomb | 120 | 107 | 40.4 | 9.7 | 25.9 F | 242 % | 0.64 |

Not in the table:

- **Rounds with no real figure:** 20 to 40 mm anti-aircraft shells kill only to 0.1 to 0.3 m, in reality to 1.5 to 3.5 m [F]. These guns fire
  fast and the round also hits directly, so this is worth care, not a simple raise.
- **Grenade bundles:** 5 x M24 11.1 m and 3 x RG-42 8.2 m, in reality about 5 to 6 m [E]. No. 73 grenade 0.4 m with 1.6 kg of
  explosive, blast alone 1.5 m: far too small. Lunge mine 8 m with 3 kg, blast alone 2 m: too wide.
- **Charges:** satchel 3.5 m, Geballte Ladung 4.0 m, blast alone 1.8 and 2.2 m. Plausible with thrown stones and splinters [E].
- **Hollow charges** have a flat 2.2 to 5 m whatever their size. Not judged.

### Where the numbers are weak

- "Out of action" is not "dead". Of the men hit, about 11 to 13 % were killed in the surveys quoted in the older notes. The game has no
  third state, so out of action counts as killed here, as decided on 2026-11-30.
- The modern mortar and rocket figures are for rounds with more or better fragments than the wartime ones. The rockets were therefore
  reduced by 8 % [E], the mortars were not.
- The published areas are marked as general estimates by their own authors [S2]. Hand grenades and 37 to 57 mm rest on old Soviet and US tables.
- 203 mm: British figures give R 18 to 21 m, the US manual 18.3 m.

## 5. Chance to be killed by distance

Standing man in the open, percent: **today / real / half-way rule**.

| Round | 3 m | 6 m | 10 m | 15 m | 20 m | 30 m |
|---|---|---|---|---|---|---|
| 81/82 mm mortar bomb | 100 / 89 / 93 | 0 / 63 / 40 | 0 / 28 / 14 | 0 / 6 / 3 | 0 / 1 / 1 | 0 / 0 / 0 |
| 75 mm shell | 100 / 89 / 98 | 0 / 62 / 41 | 0 / 27 / 14 | 0 / 5 / 3 | 0 / 1 / 1 | 0 / 0 / 0 |
| 105 mm shell | 100 / 94 / 100 | 100 / 80 / 87 | 100 / 53 / 44 | 0 / 24 / 17 | 0 / 8 / 6 | 0 / 0 / 0 |
| 155 mm shell | 100 / 96 / 100 | 100 / 85 / 100 | 100 / 64 / 88 | 100 / 37 / 45 | 0 / 17 / 19 | 0 / 2 / 2 |
| 203 mm shell | 100 / 97 / 100 | 100 / 90 / 100 | 100 / 74 / 100 | 100 / 51 / 83 | 100 / 30 / 47 | 0 / 7 / 9 |
| Land Mattress | 100 / 95 / 100 | 100 / 80 / 89 | 100 / 55 / 46 | 0 / 26 / 18 | 0 / 9 / 6 | 0 / 0 / 1 |
| BM-13 | 100 / 96 / 100 | 100 / 83 / 100 | 100 / 60 / 66 | 0 / 32 / 30 | 0 / 13 / 11 | 0 / 1 / 1 |
| 28 cm rocket | 100 / 98 / 100 | 100 / 93 / 100 | 100 / 81 / 100 | 100 / 63 / 100 | 100 / 43 / 67 | 100 / 15 / 21 |

### Vehicles: chance that one near burst breaks the near track of a medium tank, percent today

| Round | 0.8 m | 1.5 m | 2 m | 3 m | 5 m | 7.5 m | 10 m | 14 m |
|---|---|---|---|---|---|---|---|---|
| 105 mm shell | 45 | 26 | 26 | 16 | 2 | 2 | 0 | 0 |
| 150 / 152 mm shell | 50 | 45 | 34 | 34 | 34 | 5 | 5 | 5 |
| 203 mm shell | 75 | 68 | 68 | 62 | 62 | 62 | 52 | 8 |
| Calliope | 16 | 16 | 16 | 2 | 2 | 0 | 0 | 0 |
| Land Mattress | 16 | 16 | 16 | 2 | 2 | 2 | 0 | 0 |
| 15 cm Nebelwerfer | 34 | 34 | 34 | 5 | 5 | 5 | 0 | 0 |
| BM-13 | 34 | 34 | 34 | 34 | 34 | 5 | 5 | 0 |
| Type 4, 20 cm | 75 | 75 | 75 | 75 | 72 | 52 | 8 | 8 |
| BM-31 | 75 | 75 | 75 | 75 | 72 | 62 | 52 | 8 |
| 28 cm | 75 | 75 | 75 | 75 | 75 | 75 | 62 | 52 |
| Sturmtiger | 75 | 75 | 75 | 75 | 75 | 75 | 75 | 62 |

- The 203 mm shell reaches the top row (75 %) only within 0.9 m, the 28 cm rocket within 7.8 m, although it has only 3 times the explosive.
- Strong centre of shells, 105 to 210 mm: 0.7 to 1.05 m x kg^(1/3). Hand-written rounds: 2.05 to 2.16 m x kg^(1/3).
- The outer zone of shells is 2.9 to 5.2 m x kg^(1/3), of the BM-13 3.2, but of the Land Mattress, Calliope and 15 cm Nebelwerfer only 1.8 to 1.9
  and of the 120 mm mortar 0.3. These are too small against vehicles.

## 6. One rule for all explosives

### Men

1. **Sure kill** to half of today's radius (decided 2026-11-30), but never less than the radius where blast alone kills half.
2. **Beyond it a falling chance**, one roll for each man and burst, out to the real 1 % distance (2.1 x R): the curve F-long.
3. **Size from explosive and steel**, f and m in kg:
   - shells R = 5.8 x f^0.15 x m^0.20
   - mortar bombs R = 6.4 x m^0.32
   - rockets R = 10.3 x f^0.19
   - hand grenades: stated values, 2.5 to 6 m
4. **Total kills half way** between today and the real figure (K^2 = today's radius x R). This is one number for each round and can be
   moved toward real or toward today later without a new design.

### Vehicles

5. **Strong centre 0.95 m x kg^(1/3)** for every round, **outer zone 3.5 to 4.5 m x kg^(1/3)**. Shells from 105 mm up have this already. Only
   the hand-written rounds and the medium rockets change:

| Round | Strong centre now m | By the rule m | Outer zone now m | By the rule m |
|---|---|---|---|---|
| Type 4, 20 cm | 5.3 | 2.4 | 9.9 | 9 to 11 |
| BM-31 | 6.3 | 2.9 | 11.9 | 11 to 14 |
| 28 cm | 7.8 | 3.5 | 14.4 | 13 to 17 |
| Petard | 4.8 | 2.2 | 8.9 | 8 to 10 |
| 21 cm Italian | 5.3 | 2.4 | 9.4 | 9 to 11 |
| 500 lb bomb | 10.3 | 4.7 | 19.4 | 17 to 22 |
| Sturmtiger | 10.8 | 4.8 | 19.9 | 17 to 22 |
| BM-13 | none | 1.6 | 5.5 | 6 to 8 |
| Land Mattress | none | 1.4 | 2.7 | 5 to 7 |
| Calliope | none | 1.3 | 2.6 | 5 to 6 |
| 15 cm Nebelwerfer | none | 1.3 | 2.6 | 5 to 6 |

6. The near miss chances, direct hits, mines and charges stay as they are.

### What changes most in play

- A soldier 7 m from an 82 mm bomb is no longer safe because he stands outside a line, and one 5 m from it can live.
- Kills by mortars of 50 to 82 mm rise by 50 to 70 %, by 75 and 76 mm guns by 30 to 45 %, by the 120 mm mortar by 30 %, by 105 mm by about 15 %.
- Kills by 152 and 155 mm fall by 15 to 22 %, by 203 mm and the 15 cm sIG 33 by about 30 %, by the 28 cm rocket by about 30 %.
- Most hand grenades, the 122 mm and the BM-13 change by 20 % at most.
- Rounds that gain should be watched in the price formula, above all the light mortars.

### What it needs

- The build of 2026-11-30 (`robz blast test range/build/blast_f/`) covers 174 rounds with one shared table of 32 steps. It is older than the
  bleeding, near miss and rocket work in `human.inc` and in the rounds, so it has to be written again on the present files.
- New against that build: own R values for rockets (there each took the row of the nearest shell or mortar), the sure zone from blast, and
  section 6 rule 5.
- **Save and load:** one tag of 0.05 s on a man, nothing else is stored. **Multiplayer:** the roll is a script roll like the ones in use.
  **Two bursts within 0.05 s** on one man count as one. **Speed:** the weak wave reaches further, 2.7 to 2.9 times the area for mortars and
  1.2 to 2.4 times for guns; the frame time was never measured. **Cover:** light cover that the burst destroys keeps saving nobody (decided 2026-11-30).
- One game run in the test range before a release: does the roll come once for each man, does the wave order hold, frame time in a barrage.

## 7. AS64 pull request 488 (energy falling with the cube, penetration apart from damage)

Read at b1b8e224a: https://github.com/Pannoniae/as2/pull/488. Open, in conflict with main at the time of reading.

- **Men: not needed.** Fragments do not fall with the cube of the distance, and the script roll can draw any curve already.
- **Vehicles: more realistic in the near zone.** Pressure does fall about with the cube there. One wave could replace the two or three
  layers of a round, and `penetration` could stop a man-killing layer from wearing plates.
- **Cost:** the original game and older AS64 stop with an error on the new keys, so every changed round would need a second copy in `as64/`.
  The aim marker and grenade logic use the second radius, so each round needs a sensible one.
- **Recommendation:** do not wait for it. Fitting the present layers to the cube root rule gives nearly the same result in every version of the game.

## 8. Back to the rockets

| Rocket | Against men, real = 100 % | Against vehicles | Judgement of the blast |
|---|---|---|---|
| Land Mattress | 74 % | weaker than a 105 mm shell | **Not too strong. Slightly weak for 3.18 kg** |
| Calliope | 59 % | weaker than a 105 mm shell | Weak |
| BM-8 and 8 cm | about 40 % | small | Weak, like the 8 cm mortar bombs |
| 15 cm Nebelwerfer 41 | 96 % | small outer zone | Right |
| BM-13 | 105 % | like a 150 mm shell | Right |
| Type 4, 20 cm | 136 % | strong centre twice too wide | A little strong |
| BM-31 | 162 % | strong centre twice too wide | Too strong |
| 28 cm (Nebelwerfer, Stuka zu Fuss, sWG 41) | 189 % | strong centre twice too wide | **Too strong, the clearest outlier** |

The four points of robz-rocket-launcher-strength.md:

1. **Land Mattress reload 330 to 480 s: still holds.** Its blast is not the reason; it reloads twice as fast as the real one.
2. **BM-13 centre 2 to 6 m to 1 to 3 m: withdrawn.** It rested on tracks broken directly by the blast. Since 2026-12-22 the near miss rule
   replaces that, and there the wide centre gives the BM-13 the same reach as a 150 mm shell, as it should.
3. **Stuka zu Fuss of Kampfgruppe Ost: done** (725b7a375).
4. **8 cm Raketen-Vielfachwerfer 938 to 813 MP: still holds.** It has the effect of the BM-8-48.

## 9. Sources

- S1: British figures by calibre, posture and filler, a hobby site that quotes AORG Report 179 (1944): https://britishartillery.co.uk/wt_of_fire.htm
- S2: ARES for the ICRC, Indirect Fire, 2017, tables 1.1, 1.2, 1.5: https://www.icrc.org/en/download/file/36109/ares-icrc-report-indirect-fire.pdf and ARES,
  Explosive Weapons in Populated Areas: https://www.icrc.org/en/download/file/23603/aresweb-generic.pdf
- S3: GICHD, Explosive Weapon Effects, 2017, tables 6 and 8: https://medbox.org/index.php/dl/5e148832db60a2044c2d49c6
- S4: US Intelligence Bulletin on German rockets: https://lonesentry.com/articles/rocket/index.html (it gives 55 lb of explosive for the 28 cm rocket; the
  mod, Gates of Hell and other sources give 50 kg)
- S5: Fisher's formula, quoted in Hutchinson, Central European Journal of Energetic Materials 2010, who finds it good only for thin cases:
  https://yadda.icm.edu.pl/baztech/element/bwmeta1.element.baztech-article-BAT1-0038-0006/c/httpwww_wydawnictwa_ipo_waw_plcejem2-2010fullhutchinson.pdf
- S6: M-13 rocket: https://en.missilery.info/node/13291
- S7: US tests of 155 mm shells against armour, short summary: https://www.strategypage.com/htmw/htmurph/articles/20030905.aspx
- Explosive and steel masses: notes/robz-shell-masses.tsv, robz-fragment-inputs.md, robz-filler-audit-*.md.

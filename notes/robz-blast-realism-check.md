# Blast of every explosive: is it realistic, and one rule for all

**State: the rule of section 6 is BUILT on a branch, not merged and not run in the game (section 10).** Sections 1 to 8 describe the mod before it. Date 2026-12-24. Mod values were read at RobZ commit 725b7a375, engine rules at AS64 (as2) commit
f3973046 (1.3.0). Everything is calculated from the files; nothing was run in the game.
Marks: [V] read in a file, [S] stated in a source, [F] fitted to stated figures, [E] estimate or judgement.
**Corrected 2026-12-24, later the same day (chance rings, section 2.1).** The first version was wrong in three places:
1. **It left out the chance rings of the fragments.** It said that a man outside the sharp edge only "loses some health and can bleed", and its
   tables and its rule counted nothing there. In fact each burst rolls a fragment wound of 45, 37 or 30 % in three rings outside the edge.
2. **It counted only the script's kill line (energy over 0.59).** The waves of a burst add up, and a soldier in a player's hands loses more
   health from a weak wave than a computer-run one. The true edge is 0 to 2 m wider (15 cm Nebelwerfer 14.2 m, not 12.1 m).
3. **It therefore judged the light mortars and small guns too harshly**, and the large rounds too mildly. Sections 1, 2, 4, 5, 6 and 8 are redone.

Every round, 211 rows: notes/robz-blast-all-explosives.tsv. Rockets as weapons: notes/robz-rocket-launcher-strength.md.
Builds on robz-blast-curve-proposal.md (section 8), robz-blast-real-ranges-west / -east / -modern.md, robz-near-miss-realism.md.

## 1. Result

**Partly realistic. The chance rings work, but they wound and do not kill.**

| Part | Judgement |
|---|---|
| Size against explosive | Right. The kill radius grows with the cube root of the explosive, about 6 to 11 m x kg^(1/3), hand grenades more |
| Near misses on vehicles | Right in kind since 2026-12-22: chance rings for tracks, tyres, guns and parts, no sure wreck, thick plates protect |
| Walls, ground, posture | Right in kind: ground and walls stop a blast, lying and cover shorten its reach |
| How often fragments hit a man outside the edge | About right up to 105 mm: 30 to 45 %, in reality 25 to 60 % over the same distance. It ends with the outer wave, too early |
| **What such a hit does** | **Too little. In reality it puts the man out of action. Here 78 % of the wounds cost about 5 of 150 health and 22 % about 27, if he keeps still** |
| **Computer-run soldiers** | **They get no fragment roll at all. For them the edge is really sharp** |
| **Steel is not counted** | **Wrong. In the open, fragments kill, not blast. The mod sizes a round by its explosive alone. Mortars of 50 to 82 mm reach about 55 to 70 % of the real effect with the rings counted (35 to 50 % without), most rounds from 150 mm up 130 to 280 %** |
| **Hand-written large rounds** | **Out of line. The 28 cm, BM-31, Type 4, Sturmtiger, Petard, Karl, 21 cm Italian and bomb rounds have a strong centre twice as wide as shells with the same explosive** |

The rings that kill by chance out to the real distance (F-long, curve proposal 8.8) were chosen on 2026-11-30, built only in the blast test
range sub-mod, and never moved into the mod. With the wound rings already there, a much smaller change does most of that work (section 6).

## 2. How it works today

- A burst is 2 to 5 waves. Each has full energy to an inner radius and falls in a straight line to 0 at an outer radius (as2
  `edamageblastwave.cpp`) [V].
- A man over energy 0.59 loses 200 HP or more from the script (`human.inc`, blast_hit_main) [V]. Below that each wave takes health by its
  energy E, and the waves of one burst add up: a computer-run man loses 200 x E, a man in a player's hands more (E 0.1: 35, E 0.3: 90 HP;
  `eIA_Actor.cpp` eHealthDamageBlast x 7 from `difficulty_generic.inc`) [V]. A line soldier has 150 HP (100 to 200 by level).
  "Sure kill" below is the distance at which a standing man with 150 HP dies from one burst.
- Outside it he loses 125 to 35 HP (player) or 100 to 20 HP (computer), and the fragment rings roll (2.1). So in the outer ring the fifth burst
  kills a player's man and the eighth a computer-run one, without any roll.
- Posture multiplies the distance: 1.15 crouching, 1.25 lying, 1.5 in cover, 1.75 to 2.0 when prepared [V]. In reality the risk of a man
  lying down is 1/3 and in an open trench 1/15 to 1/50 [S1]. The game gives 1/1.6 lying and at best 1/4, but ground and trench walls
  also block the wave itself.
- Vehicles: since 2026-12-22 the near miss rule takes over (`robz_nearmiss.inc`, `robz_nearmiss_cap.inc`). A plate or track that a near
  burst breaks is mended at once, and one chance table for each size class decides instead [V]. A direct hit has its own rules.
- Rockets have no rule of their own. A rocket and a shell with the same explosive get about the same radius.

### 2.1 The chance rings: do they work?

Traced in the scripts of e04a3e9b5 and the engine code, not from older notes. **Soldiers: yes, for player-owned men, as wounds only.
Vehicles: yes. Rings that kill: only for canister and shrapnel, and those rounds are not in the main mod.**

| Ring | Where in the files | Rounds | Chance | Effect |
|---|---|---|---|---|
| Near, energy 0.3 to 0.59 | `human.inc` blast_hit_main, frag_roll | every burst with a wave | 45 % | wound |
| Middle, 0.1 to 0.3 | same | same | 37 % | wound |
| Far, up to 0.1 | same | same, as far as the last wave reaches | 30 % | wound |
| Vehicles | `robz_frag.inc`, `robz_nearmiss.inc`, `robz_nearmiss_cap.inc` | every burst | 1 to 75 % by size, distance and part | track, tyres, gun, wheels, open crew |
| Canister and shrapnel | `human.inc` canister_ring | 37, 45, 75, 76, 105 mm | 5 to 95 % | kill |

- **The wound:** 22 % are bleeding (7 HP at once, then 10 HP every 5 s), 78 % minor bleeding (2.5 HP every 5 s, the third one turns into
  bleeding). It stops after 10 s of keeping still without firing, or with a bandage. So a man who keeps still loses about 27 or 5 HP.
- **It comes on top of the wave and after it:** all waves of a burst mark the man, one roll follows 0.05 s later at the nearest ring. A man
  whom the wave killed gets no roll.
- **Who gets it:** `user_control` is true for every soldier owned by a human player, selected or not (`eActor::IsPlayerControlled`, brain
  mode "user", set when the unit is handed to the player) [V]. Computer-run men (bots, mission enemies) and men in vehicles get none. That is
  written so on purpose: computer-run men never bleed in this mod.
- **Every version and every player:** `human.inc` is one file for the original game, Classic and Enhanced; `as64/` has no copy. The brain mode and the
  roll are part of the simulation that runs alike on every machine, so no player sees another result. Running script timers are written into saved games.
- **Nothing blocks it:** every shell, grenade, mine or bomb has a source and goes to blast_hit_main; the tags are set and cleared in the same handler.
  With friendly fire off, own bursts take no health by the wave, but the roll and the bleeding still come [I].
- **Canister and shrapnel** moved to the sub-mod "robz shrapnel canister" on 2026-12-04. Without it nothing in the mod starts a ring that kills.
- **Not seen in a game yet** [T]: the wound rings were added on 2026-12-04 and no log shows them. Smallest test: ten player-owned soldiers at 8 m
  from one 8 cm mortar bomb of the test range. Expected: none dies, each loses about 53 HP, and about three print `robz_bleed`.

## 3. Real figures

### 3.1 Blast and fragments apart

- Fragments decide the reach in the open. The effective radius of fragments is larger than that of blast [S2]. For 155 mm: death by blast to
  about 15 m at most, by fragments to 25 m, injury to 40 m and further [S3]; these are the widest figures found, and blast alone kills
  half of the men only to about 2 m by the lung curves (robz-blast-real-ranges-modern.md 6.2).
- Published areas in which a man is put out of action [S2], as the radius R of a circle with that area:

| Round | Explosive kg | Steel kg | Sure kill now m | Last wave m | Blast alone m | R m | Killed, % | Killed or wounded, % |
|---|---|---|---|---|---|---|---|---|
| **Hand grenades** | | | | | | | | |
| F-1 | 0.06 | 0.54 | 6.1 / 6.1 | 8.0 | 0.1 | 6.0 S | 104 / 104 | 133 |
| Mk 2 | 0.05 | 0.54 | 5.9 / 5.9 | 7.8 | 0.1 | 6.0 S | 98 / 98 | 126 |
| M24 stick grenade | 0.17 | 0.25 | 3.9 / 4.3 | 8.5 | 0.2 | 4.0 S | 97 / 116 | 239 |
| M39 egg grenade | 0.11 | 0.12 | 3.5 / 3.8 | 7.5 | 0.2 | 3.5 S | 100 / 119 | 243 |
| OTO 35 | 0.04 | 0.17 | 3.8 / 4.3 | 8.5 | 0.1 | 2.5 S | 230 / 290 | 607 |
| **Mortars** | | | | | | | | |
| 50 mm | 0.12 | 0.80 | 3.6 / 3.9 | 5.6 | 0.2 | 6.0 F | 35 / 41 | 56 |
| 60 mm | 0.15 | 1.2 | 4.0 / 4.3 | 6.2 | 0.2 | 6.8 F | 34 / 40 | 54 |
| 82 mm | 0.41 | 2.7 | 5.6 / 6.0 | 8.7 | 0.3 | 8.9 S | 39 / 46 | 62 |
| 8 cm | 0.50 | 3.0 | 5.8 / 6.3 | 9.1 | 0.3 | 8.9 S | 43 / 50 | 68 |
| 81 mm heavy bomb | 1.9 | 2.9 | 9.2 / 9.8 | 13.4 | 1.2 | 9.0 F | 104 / 118 | 151 |
| 4.2 inch | 3.6 | 7.5 | 11.8 / 12.3 | 16.2 | 1.6 | 12.2 F | 94 / 103 | 128 |
| 120 mm | 2.8 | 13.0 | 11.1 / 11.7 | 15.3 | 1.2 | 14.4 S | 60 / 66 | 81 |
| 150 mm | 4.1 | 21.5 | 14.3 / 15.0 | 19.8 | 1.4 | 17.0 F | 71 / 78 | 97 |
| **Guns and howitzers** | | | | | | | | |
| 37 mm | 0.07 | 0.58 | 3.3 / 3.7 | 5.8 | 0.1 | 3.6 F | 85 / 106 | 159 |
| 45 mm | 0.10 | 2.0 | 3.4 / 3.8 | 6.0 | 0.1 | 4.2 S | 65 / 82 | 122 |
| 50 mm | 0.17 | 1.7 | 3.7 / 4.1 | 6.5 | 0.2 | 5.0 F | 54 / 68 | 102 |
| 57 mm | 0.20 | 3.5 | 3.6 / 4.0 | 6.4 | 0.2 | 5.9 S | 37 / 47 | 70 |
| 75 mm US | 0.68 | 5.9 | 6.0 / 6.5 | 9.4 | 0.3 | 8.7 S | 47 / 55 | 75 |
| 76 mm Soviet | 0.62 | 5.6 | 5.9 / 6.4 | 9.2 | 0.3 | 7.7 F | 59 / 69 | 94 |
| 88 mm | 0.82 | 8.4 | 7.4 / 8.0 | 12.6 | 0.3 | 8.7 F | 72 / 84 | 125 |
| 105 mm US | 2.1 | 12.9 | 10.8 / 11.4 | 15.0 | 0.9 | 12.6 S | 74 / 81 | 101 |
| 10.5 cm German | 1.5 | 13.5 | 10.3 / 10.8 | 14.2 | 0.4 | 10.4 F | 97 / 107 | 132 |
| 122 mm | 3.7 | 21.8 | 11.8 / 12.3 | 16.2 | 1.3 | 13.2 S | 80 / 87 | 108 |
| 128 mm | 3.1 | 22.9 | 11.5 / 12.1 | 15.9 | 1.2 | 12.9 F | 79 / 87 | 107 |
| 15 cm sFH 18 | 4.3 | 39.1 | 14.8 / 15.5 | 20.4 | 1.4 | 15.1 F | 96 / 105 | 130 |
| 15 cm sIG 33 | 8.3 | 29.6 | 21.7 / 22.7 | 29.9 | 2.2 | 15.8 F | 189 / 207 | 256 |
| 152 mm | 6.2 | 37.3 | 17.9 / 18.8 | 24.7 | 1.8 | 13.9 S | 166 / 182 | 226 |
| 155 mm US | 6.4 | 36.5 | 17.9 / 18.8 | 24.7 | 1.8 | 15.0 S | 143 / 157 | 194 |
| 183 mm | 12.6 | 78.5 | 21.6 / 22.5 | 31.2 | 2.5 | 20.4 F | 112 / 121 | 157 |
| 203 mm US | 16.7 | 74.0 | 25.8 / 26.8 | 37.2 | 3.1 | 18.3 S | 199 / 215 | 278 |
| 21 cm | 17.4 | 95.6 | 27.5 / 28.6 | 39.6 | 3.0 | 22.3 F | 152 / 164 | 212 |
| 280 mm | 58.7 | 227 | 39.1 / 40.7 | 56.4 | 5.6 | 31.8 F | 151 / 163 | 211 |
| 290 mm Petard | 12.7 | 5.4 | 18.8 / 18.8 | 22.0 | 3.9 | 16.8 F | 125 / 125 | 143 |
| 60 cm Karl, light shell | 220 | 1480 | 49.4 / 51.7 | 65.5 | 9.3 | 56.5 F | 76 / 84 | 101 |
| **Rockets** | | | | | | | | |
| BM-8, 82 mm | 0.64 | 2.5 | 6.0 / 6.5 | 9.4 | 0.3 | 9.4 F | 40 / 47 | 64 |
| 8 cm R-Vielfachwerfer | 0.60 | 2.5 | 5.8 / 6.2 | 9.0 | 0.3 | 9.3 F | 38 / 45 | 61 |
| Calliope, 4.5 inch | 2.3 | 7.0 | 9.3 / 10.1 | 14.2 | 1.2 | 12.1 F | 59 / 69 | 92 |
| Land Mattress | 3.2 | 10.0 | 11.1 / 12.0 | 16.9 | 1.4 | 12.9 F | 74 / 87 | 116 |
| 15 cm Nebelwerfer 41 | 2.5 | 10.0 | 14.2 / 14.9 | 18.0 | 1.2 | 12.3 F | 133 / 147 | 172 |
| BM-13, 132 mm | 4.9 | 17.0 | 14.3 / 15.3 | 21.8 | 1.7 | 14.0 F | 105 / 119 | 160 |
| Tulip, 60 lb | 5.5 | 21.4 | 12.9 / 12.9 | 16.0 | 1.8 | 14.3 F | 81 / 81 | 99 |
| Type 4, 20 cm | 16.2 | 30.0 | 20.6 / 21.5 | 27.5 | 3.5 | 17.6 F | 136 / 149 | 180 |
| BM-31, 300 mm | 28.9 | 25.0 | 25.1 / 26.2 | 33.5 | 5.2 | 19.7 F | 162 / 177 | 213 |
| 28 cm, Stuka zu Fuss | 49.9 | 18.0 | 30.1 / 31.5 | 40.0 | 7.4 | 21.9 F | 189 / 207 | 249 |
| 38 cm Sturmtiger | 125 | 220 | 40.9 / 42.8 | 54.5 | 9.0 | 26.1 F | 244 / 268 | 323 |
| **Bombs** | | | | | | | | |
| 500 lb bomb | 120 | 107 | 40.4 / 42.3 | 53.5 | 9.7 | 25.9 F | 242 / 266 | 318 |

Not in the table:

- **Rounds with no real figure:** 20 to 40 mm anti-aircraft shells kill only to 0.1 to 0.3 m, in reality to 1.5 to 3.5 m [F]. These guns fire
  fast and the round also hits directly, so this is worth care, not a simple raise.
- **Grenade bundles:** 5 x M24 11.1 m and 3 x RG-42 8.2 m, in reality about 5 to 6 m [E]. No. 73 grenade 0.4 m with 1.6 kg of
  explosive, blast alone 1.5 m: far too small. Lunge mine 8 m with 3 kg, blast alone 2 m: too wide.
- **Charges:** satchel 3.5 m, Geballte Ladung 4.0 m, blast alone 1.8 and 2.2 m. Plausible with thrown stones and splinters [E].
- **Hollow charges** have a flat 2.2 to 5 m whatever their size. Not judged.

### Where the numbers are weak

- "Out of action" is not "dead". Of the men hit, about 11 to 13 % were killed in the surveys quoted in the older notes. The game has no
  real state for that, so out of action counts as killed here, as decided on 2026-11-30. A wounded man of the rings keeps fighting: the truth lies
  between the last two columns.
- The modern mortar and rocket figures are for rounds with more or better fragments than the wartime ones. The rockets were therefore
  reduced by 8 % [E], the mortars were not.
- The published areas are marked as general estimates by their own authors [S2]. Hand grenades and 37 to 57 mm rest on old Soviet and US tables.
- 203 mm: British figures give R 18 to 21 m, the US manual 18.3 m.

## 5. Chance to be killed or wounded by distance

Standing player's man in the open with 150 HP, one burst, percent: **killed / wounded in a fragment ring / real, out of action**.
A computer-run man: the same with 0 in the middle, and an edge 0 to 1.4 m closer.

| Round | 3 m | 6 m | 8 m | 10 m | 15 m | 20 m | 25 m | 30 m |
|---|---|---|---|---|---|---|---|---|
| 81/82 mm mortar bomb | 100 / 0 / 89 | 100 / 0 / 63 | 0 / 30 / 45 | 0 / 0 / 28 | 0 / 0 / 6 | 0 / 0 / 1 | 0 / 0 / 0 | 0 / 0 / 0 |
| 75 mm shell | 100 / 0 / 89 | 100 / 0 / 62 | 0 / 30 / 43 | 0 / 0 / 27 | 0 / 0 / 5 | 0 / 0 / 1 | 0 / 0 / 0 | 0 / 0 / 0 |
| 105 mm shell | 100 / 0 / 94 | 100 / 0 / 80 | 100 / 0 / 67 | 100 / 0 / 53 | 0 / 0 / 24 | 0 / 0 / 8 | 0 / 0 / 2 | 0 / 0 / 0 |
| 155 mm shell | 100 / 0 / 96 | 100 / 0 / 85 | 100 / 0 / 75 | 100 / 0 / 64 | 100 / 0 / 37 | 0 / 37 / 17 | 0 / 0 / 6 | 0 / 0 / 2 |
| 203 mm shell | 100 / 0 / 97 | 100 / 0 / 90 | 100 / 0 / 83 | 100 / 0 / 74 | 100 / 0 / 51 | 100 / 0 / 30 | 100 / 0 / 15 | 0 / 30 / 7 |
| Land Mattress | 100 / 0 / 95 | 100 / 0 / 80 | 100 / 0 / 68 | 100 / 0 / 55 | 0 / 30 / 26 | 0 / 0 / 9 | 0 / 0 / 2 | 0 / 0 / 0 |
| BM-13 | 100 / 0 / 96 | 100 / 0 / 83 | 100 / 0 / 72 | 100 / 0 / 60 | 100 / 0 / 32 | 0 / 30 / 13 | 0 / 0 / 4 | 0 / 0 / 1 |
| 28 cm rocket | 100 / 0 / 98 | 100 / 0 / 93 | 100 / 0 / 88 | 100 / 0 / 81 | 100 / 0 / 63 | 100 / 0 / 43 | 100 / 0 / 27 | 100 / 0 / 15 |

Where the rings lie, in metres, with the health that the wave itself takes there from a player's man:

| Round | Near, 45 % | Middle, 37 % | Far, 30 % |
|---|---|---|---|
| 81/82 mm mortar bomb | 6.3 to 6.6 (150 to 126 HP) | 6.6 to 7.2 (125 to 70 HP) | 7.2 to 9.1 (69 to 35 HP) |
| 75 mm shell | 6.5 to 6.8 (150 to 125 HP) | 6.8 to 7.4 (125 to 71 HP) | 7.4 to 9.4 (70 to 35 HP) |
| 105 mm shell | 11.4 to 11.7 (149 to 126 HP) | 11.7 to 12.3 (125 to 70 HP) | 12.3 to 14.9 (69 to 35 HP) |
| 155 mm shell | 18.8 to 19.4 (150 to 126 HP) | 19.4 to 20.4 (125 to 70 HP) | 20.4 to 24.7 (70 to 35 HP) |
| 203 mm shell | 26.9 to 27.6 (150 to 126 HP) | 27.6 to 28.8 (125 to 71 HP) | 28.8 to 37.2 (70 to 35 HP) |
| Land Mattress | 12.0 to 12.7 (150 to 126 HP) | 12.7 to 13.8 (125 to 71 HP) | 13.8 to 16.9 (70 to 35 HP) |
| BM-13 | 15.3 to 16.0 (150 to 126 HP) | 16.0 to 17.1 (125 to 71 HP) | 17.1 to 21.9 (70 to 35 HP) |
| 28 cm rocket | 31.5 to 32.5 (150 to 126 HP) | 32.5 to 34.2 (125 to 70 HP) | 34.2 to 40.0 (70 to 35 HP) |
| F-1 hand grenade | 6.1 to 7.0 (139 to 91 HP) | 7.0 to 7.7 (90 to 35 HP) | 7.7 to 8.0 (34 to 1 HP) |
| 120 mm mortar bomb | 11.7 to 12.0 (150 to 126 HP) | 12.0 to 12.7 (125 to 71 HP) | 12.7 to 15.3 (69 to 35 HP) |

- The near and middle rings are narrow, 0.7 to 3 m together, because the waves fall steeply. Most wounds come from the far ring.
- **The rings kill only later, and only sometimes.** A man who keeps still or gets a bandage survives nearly every ring wound. If he fights on
  without one, the heavier bleeding (22 % of the wounds) can kill him in a little over a minute.
- The far ring ends at once with the last wave. In reality the chance falls slowly past it: an 8 cm bomb still stops 28 % of the men at 10 m.
- For large rounds the rings begin where the real chance is already low (155 mm: 37 % at 20 m, in reality 17 %). There they add to an effect
  that is too large already.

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

- This table is the near miss rule. The fragment ring for vehicles (`robz_frag.inc`) comes on top farther out: 1 to 12 % for a track, 1 to 10 % for
  wheels, more for an open crew, by size of the round.
- The 203 mm shell reaches the top row (75 %) only within 0.9 m, the 28 cm rocket within 7.8 m, although it has only 3 times the explosive.
- Strong centre of shells, 105 to 210 mm: 0.7 to 1.05 m x kg^(1/3). Hand-written rounds: 2.05 to 2.16 m x kg^(1/3).
- The outer zone of shells is 2.9 to 5.2 m x kg^(1/3), of the BM-13 3.2, but of the Land Mattress, Calliope and 15 cm Nebelwerfer only 1.8 to 1.9
  and of the 120 mm mortar 0.3. These are too small against vehicles.

## 6. One rule for all explosives

### Men: what is left of the rule

The first version asked for a new weak wave and a new curve for every round. **With the rings counted that is not needed.** What is left:

1. **Half of the fragment hits in the rings kill, the other half wound as now.** One line in frag_wound, no new wave and no new roll.
2. **Computer-run men get the same roll for the killing half.** Their men still do not bleed. Without this only a player's men gain a risk.
3. **Rounds that are too strong get shorter waves**, by the factor in the table. This is still needed: the rings make them stronger, not weaker.
4. **Aim, as before:** kills half way between today and the real figure (sure kill now of a computer-run man x R).

| Round | Killed now, % of real | With 1 and 2 | Aim | Waves x |
|---|---|---|---|---|
| 60 mm | 34 | 43 | 58 | 1 |
| 8 cm | 43 | 54 | 66 | 1 |
| 120 mm | 60 | 69 | 77 | 1 |
| 75 mm US | 47 | 59 | 69 | 1 |
| 88 mm | 72 | 95 | 85 | 1 |
| 105 mm US | 74 | 85 | 86 | 1 |
| 15 cm sIG 33 | 189 | 217 | 137 | 0.80 |
| 152 mm | 166 | 191 | 129 | 0.82 |
| 155 mm US | 143 | 164 | 119 | 0.85 |
| 203 mm US | 199 | 234 | 141 | 0.78 |
| 21 cm | 152 | 178 | 123 | 0.83 |
| Calliope, 4.5 inch | 59 | 73 | 77 | 1 |
| Land Mattress | 74 | 91 | 86 | 1 |
| 15 cm Nebelwerfer 41 | 133 | 148 | 115 | 0.88 |
| BM-13, 132 mm | 105 | 128 | 102 | 0.89 |
| BM-31, 300 mm | 162 | 184 | 127 | 0.83 |
| 28 cm, Stuka zu Fuss | 189 | 214 | 137 | 0.80 |
| 38 cm Sturmtiger | 244 | 277 | 156 | 0.75 |
| 500 lb bomb | 242 | 274 | 156 | 0.75 |

- Up to 105 mm the two script lines alone come close to the aim. Light mortars stay about 10 to 15 points under it. That is accepted here.
- **What this gives up against F-long:** the chance still ends with the last wave, and it is the same for every round in a ring. **What it saves:** no
  weak wave with 1.2 to 2.9 times the area, so no cost in frame time, and no change to 174 rounds.
- **Hand grenades** already kill as in reality. They keep the wound only; the script tells them apart by the tag of the thrown round.
- For the large rounds the real figure from explosive and steel stays the measure: shells R = 5.8 x f^0.15 x m^0.20, mortar bombs R = 6.4 x m^0.32,
  rockets R = 10.3 x f^0.19 (f explosive, m steel, kg).
- Repairing the rings is not needed, because they are not broken.

### Vehicles

5. **Unchanged by the correction: strong centre 0.95 m x kg^(1/3)** for every round, **outer zone 3.5 to 4.5 m x kg^(1/3)**. Shells from 105 mm up have this already. Only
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

- Between the sure edge and the last wave a burst kills 15 to 23 % of the men, also of the computer's side. Today it kills none there.
- Kills by mortars of 50 to 82 mm rise by about 20 to 25 % for both sides, by 75 to 105 mm guns by 15 to 30 %.
- Kills by 152 and 155 mm fall by about 20 %, by 203 mm, the 15 cm sIG 33 and the 28 cm rocket by about 30 %.

### What it needs

- `human.inc` (frag_roll, frag_wound, the user_control test), the waves of about 30 large rounds, the vehicle centres of the hand-written ones.
- **Save and load, multiplayer:** the roll, its tag of 0.05 s and its timer exist already. Two bursts within 0.05 s on one man count as one.
- **Alternative:** F-long as chosen on 2026-11-30, if the slow fall of the chance past the last wave is wanted.
- One game run in the test range before a release: the count of section 2.1 with killed men added.

## 7. AS64 pull request 488 (energy falling with the cube, penetration apart from damage)

Read at b1b8e224a: https://github.com/Pannoniae/as2/pull/488. Open, in conflict with main at the time of reading.

- **Men: not needed.** Fragments do not fall with the cube of the distance, and the fragment roll sets the chance already.
- **Vehicles: more realistic in the near zone.** Pressure does fall about with the cube there. One wave could replace the two or three
  layers of a round, and `penetration` could stop a man-killing layer from wearing plates.
- **Cost:** the original game and older AS64 stop with an error on the new keys, so every changed round would need a second copy in `as64/`.
  The aim marker and grenade logic use the second radius, so each round needs a sensible one.
- **Recommendation:** do not wait for it. Fitting the present layers to the cube root rule gives nearly the same result in every version of the game.

## 8. Back to the rockets

| Rocket | Killed (computer-run / player's man), real = 100 % | Against vehicles | Judgement of the blast |
|---|---|---|---|
| Land Mattress | 74 / 87 %, with wounds 116 % | weaker than a 105 mm shell | **Not too strong. About right for 3.18 kg** |
| Calliope | 59 / 69 %, with wounds 92 % | weaker than a 105 mm shell | A little weak |
| BM-8 and 8 cm | 40 / 47 %, with wounds 64 % | small | Weak, like the 8 cm mortar bombs, but less than first written |
| 15 cm Nebelwerfer 41 | 133 / 147 %, with wounds 172 % | small outer zone | **Somewhat strong. The first version said right, because it did not add the waves up** |
| BM-13 | 105 / 119 %, with wounds 160 % | like a 150 mm shell | Right, at the upper end |
| Type 4, 20 cm | 136 / 149 %, with wounds 180 % | strong centre twice too wide | Too strong |
| BM-31 | 162 / 177 %, with wounds 213 % | strong centre twice too wide | Too strong |
| 28 cm (Nebelwerfer, Stuka zu Fuss, sWG 41) | 189 / 207 %, with wounds 249 % | strong centre twice too wide | **Too strong, the clearest outlier** |

The four points of robz-rocket-launcher-strength.md:

1. **Land Mattress reload 330 to 480 s: still holds, pull request 9.** Its blast is not the reason; it reloads twice as fast as the real one.
2. **BM-13 centre 2 to 6 m to 1 to 3 m: withdrawn.** It rested on tracks broken directly by the blast. Since 2026-12-22 the near miss rule
   replaces that, and there the wide centre gives the BM-13 the same reach as a 150 mm shell, as it should.
3. **Stuka zu Fuss of Kampfgruppe Ost: done** (725b7a375).
4. **8 cm Raketen-Vielfachwerfer 938 to 813 MP: still holds.** It has the effect of the BM-8-48.

## 10. Built 2026-12-24: half of the ring hits kill, large rounds shorter

**State: BUILT on the branch `blast-rings-kill-large-rounds-shorter`, NOT merged, NOT run in the game.** Base: main e25c9d516.

### Soldiers (`human.inc`)

- For each man and burst one draw decides whether the fragment hits of that burst are deadly (half) or wounds (half). Then the ring chance is
  rolled as before. A man in the rings is killed with 22, 18 or 15 % and, if he belongs to a player, wounded with 22, 18 or 15 %.
- Computer-run men get the deadly half. They still never bleed.
- The one place to tune: the 0.5 in `frag_kill_roll`.
- **No deadly roll** for hand grenades and thrown charges, which kill as in reality already, and for blasts without a round (muzzle blast,
  burning ammunition, script blasts). Those wound a player's man as before.

**Why computer-run men were left out:** neither cost nor sync. The rings came with the bleeding, and bleeding is for a player's men only, because
only they are told to bandage or keep still [I]. It is a design rule that version 1.30.10 had already, not a mistake.

### Large rounds

- The waves that decide over men (energy 1.5, 1.2, 1, 0.5 and 0.1) keep their energy and reach less far. New defines `fg_heavy_reach`,
  `fg_maximum_reach`, `fg_rocket_heavy_reach` and `fg_rocket_medium_reach` take the factor as second value. The old defines stay for other callers.
- 15 cm sFH 18, 21 cm Italian (waves) and Karl stay: 6 % or less, or already under the real figure.

| Factor on the waves against men | Rounds |
|---|---|
| 0.91 | bullet152.eng.fg, bullet290 |
| 0.90 | bullet183 |
| 0.89 | katusha |
| 0.88 | bullet150.fg, bullet155.fg, bullet155_fra.fg, nebel41.fg |
| 0.87 | bullet149_ita.fg, bullet170.ger.fg, bullet203, 20cm_rocket |
| 0.86 | bullet150.jap.fg |
| 0.85 | bullet155.us.fg |
| 0.83 | bullet210, bullet280.f674, m31 |
| 0.82 | bullet152.rus.fg, bullet152.rusd.fg, bullet152.rusl.fg, bullet280.f674k |
| 0.80 | bullet150.gers.fg, nebel.fg |
| 0.78 | bullet203.us |
| 0.77 | 30cm_rocket |
| 0.75 | sturmtiger, air_bomb_500lb, air_bombju87, air_new_bomb |

- The strong centre is now 0.95 m x kg^(1/3) for the 20 cm Type 4, BM-31, 28 cm, Petard, 21 cm Italian, Sturmtiger and the three 250 kg class bombs.
  The second wave, which breaks light vehicles and buildings farther out, is unchanged.
- The 15 cook-off rows that copy these rounds (`robz_cookoff_gen.inc`) got the same values by hand. The generator needs the game's own files
  and was not run here; it should give the same rows from the round files.

### Men killed by one burst, before and after

One man on every 10 x 10 m, 150 HP. Computer-run / player's man. Lying = distance x 1.25, in cover = x 1.5; what the cover itself stops comes on
top. Real = out of action, standing in the open.

| Round | Real | Open, before | Open, after | Lying, before | Lying, after | Cover, before | Cover, after |
|---|---|---|---|---|---|---|---|
| 8 cm mortar bomb | 2.5 | 1.1 / 1.2 | 1.3 / 1.5 | 0.7 / 0.8 | 0.9 / 0.9 | 0.5 / 0.6 | 0.6 / 0.7 |
| 120 mm mortar bomb | 6.5 | 3.9 / 4.3 | 4.5 / 4.8 | 2.5 / 2.7 | 2.9 / 3.1 | 1.7 / 1.9 | 2.0 / 2.1 |
| 75 mm shell | 2.4 | 1.1 / 1.3 | 1.4 / 1.5 | 0.7 / 0.8 | 0.9 / 1.0 | 0.5 / 0.6 | 0.6 / 0.7 |
| 88 mm shell | 2.4 | 1.7 / 2.0 | 2.3 / 2.5 | 1.1 / 1.3 | 1.4 / 1.6 | 0.8 / 0.9 | 1.0 / 1.1 |
| 105 mm shell | 5.0 | 3.7 / 4.1 | 4.3 / 4.5 | 2.4 / 2.6 | 2.7 / 2.9 | 1.6 / 1.8 | 1.9 / 2.0 |
| 15 cm sIG 33 | 7.8 | 14.8 / 16.2 | 10.9 / 11.6 | 9.5 / 10.4 | 7.0 / 7.4 | 6.6 / 7.2 | 4.8 / 5.2 |
| 152 mm shell | 6.1 | 10.1 / 11.1 | 7.8 / 8.3 | 6.4 / 7.1 | 5.0 / 5.3 | 4.5 / 4.9 | 3.5 / 3.7 |
| 155 mm shell | 7.1 | 10.1 / 11.1 | 8.4 / 8.9 | 6.4 / 7.1 | 5.4 / 5.7 | 4.5 / 4.9 | 3.7 / 4.0 |
| 203 mm shell | 10.5 | 20.9 / 22.6 | 15.0 / 15.8 | 13.4 / 14.5 | 9.6 / 10.1 | 9.3 / 10.1 | 6.7 / 7.0 |
| Calliope | 4.6 | 2.7 / 3.2 | 3.3 / 3.7 | 1.7 / 2.0 | 2.1 / 2.4 | 1.2 / 1.4 | 1.5 / 1.6 |
| Land Mattress | 5.2 | 3.9 / 4.5 | 4.8 / 5.3 | 2.5 / 2.9 | 3.0 / 3.4 | 1.7 / 2.0 | 2.1 / 2.3 |
| 15 cm Nebelwerfer | 4.7 | 6.3 / 7.0 | 5.4 / 5.8 | 4.0 / 4.5 | 3.4 / 3.7 | 2.8 / 3.1 | 2.4 / 2.6 |
| BM-13 | 6.1 | 6.5 / 7.3 | 6.2 / 6.8 | 4.1 / 4.7 | 4.0 / 4.3 | 2.9 / 3.3 | 2.8 / 3.0 |
| BM-31 | 12.2 | 19.7 / 21.6 | 15.4 / 16.4 | 12.6 / 13.8 | 9.9 / 10.5 | 8.8 / 9.6 | 6.9 / 7.3 |
| 28 cm, Stuka zu Fuss | 15.1 | 28.4 / 31.2 | 20.6 / 22.0 | 18.2 / 19.9 | 13.2 / 14.0 | 12.6 / 13.8 | 9.2 / 9.8 |
| Sturmtiger | 21.5 | 52.5 / 57.5 | 33.4 / 35.6 | 33.6 / 36.8 | 21.4 / 22.8 | 23.3 / 25.5 | 14.9 / 15.8 |
| 500 lb bomb | 21.1 | 51.2 / 56.1 | 32.5 / 34.6 | 32.8 / 35.9 | 20.8 / 22.2 | 22.7 / 25.0 | 14.4 / 15.4 |

Near track of a medium tank broken by one near burst, percent, before / after:

| Round | 0.8 m | 1.5 m | 2 m | 3 m | 5 m | 7.5 m | 10 m | 14 m | 20 m |
|---|---|---|---|---|---|---|---|---|---|
| Type 4, 20 cm | 75 / 75 | 75 / 75 | 75 / 72 | 75 / 62 | 72 / 62 | 52 / 52 | 8 / 8 | 8 / 8 | 0 / 0 |
| BM-31 | 75 / 75 | 75 / 75 | 75 / 75 | 75 / 62 | 72 / 62 | 62 / 62 | 52 / 52 | 8 / 8 | 8 / 0 |
| 28 cm | 75 / 75 | 75 / 75 | 75 / 75 | 75 / 75 | 75 / 62 | 75 / 62 | 62 / 62 | 52 / 52 | 8 / 8 |
| Sturmtiger | 75 / 75 | 75 / 75 | 75 / 75 | 75 / 75 | 75 / 62 | 75 / 62 | 75 / 62 | 62 / 62 | 8 / 8 |
| 500 lb bomb | 75 / 75 | 75 / 75 | 75 / 75 | 75 / 75 | 75 / 62 | 75 / 62 | 75 / 62 | 62 / 62 | 8 / 8 |
| 203 mm shell, unchanged centre | 75 / 75 | 68 / 68 | 68 / 68 | 62 / 62 | 62 / 62 | 62 / 62 | 52 / 52 | 8 / 8 | 8 / 0 |

### Traced for side effects

| Point | Result |
|---|---|
| Cost | One tag, one timer of 0.05 s and at most two draws for each man in the outer waves of a burst. The large rounds reach 9 to 25 % less far, so they touch fewer men and objects than before |
| Same on every machine | The draws use the random numbers of the simulation, in the step in which the wave reaches the man. No machine sees another result |
| Replays | A replay recorded with the older files does not match any more, as after every change of values |
| Saved games | Tags and running timers are both saved. A save made during a fight with the older files can shift script timers once, as after every script change |
| Original game, Classic, Enhanced | One file for all, only conditions and actions that the mod uses already. No round and no soldier script has a copy in `as64/` |
| Own artillery | The deadly hit falls while the source of the blast is known. So with friendly fire off own rounds kill nobody through the rings, and with it on the kill counts for the gun. Own rounds can still wound with friendly fire off, as before |
| Trenches, houses | Ground, trench walls and house walls stop the wave before it reaches the man. No wave, no roll |
| Lying, cover | The wave counts as 1.25 to 2 times farther away, so the rings are shorter too |
| Vehicles | Men in vehicles get no roll. Open vehicles have their own crew rolls, unchanged |
| Medics, bandages | Unchanged. There are fewer wounded and more dead |
| Scripts that count wounded men | None found. The bleeding tags are read only in `human.inc` |
| Men with much health | A man with more than 500 HP left survives the hit, as with canister |
| Aim marker, computer's choice of targets | Both read the largest radius of a round. The marker of the changed rounds is smaller, and computer-run guns may fire a little closer to their own men |
| Prices | Unchanged. The 15 cm sIG 33, 152 and 203 mm, 28 cm, BM-31 and Sturmtiger lose 15 to 35 % of their effect against men and may be too dear now |
| Blast test range sub-mod | Its own copies of `human.inc` and these rounds are older and override the new ones while it is on |

### Checked, not checked

- The script text itself was run outside the game, 20,000 men for each case: near, middle and far ring, grenade, muzzle blast, man in a vehicle, own fire
  with friendly fire off, 600 HP. Kills 22 / 18 / 15 % as planned, no tag left behind, no alert.
- The changed round files were read back: 30 rounds changed, each with the planned waves, the other 329 as before. `as64twin.js --sync`: 457 pairs, 0 faults.
- **Smallest game test:** ten computer-run and ten player's soldiers standing 8 m from one 8 cm mortar bomb, five bursts, new men each time. Expected of 50 men on
  each side: about 7 killed at once on both sides (3 to 12), and about 7 of the player's bleeding. Before: none killed, none of the computer's hurt by fragments.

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

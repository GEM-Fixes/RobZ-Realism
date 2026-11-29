# RobZ Realism 1.31.0: blast, filler and rounds: proposed changes, questions, system design

Date: 2026-11-29. Status: proposals only. Nothing in this list is applied except section 0. Nothing was run in the game.
Sources (same folder): robz-filler-audit-other.md, -guns-small.md, -guns-large.md, -grenades.md,
robz-blast-structure.md, -units.md, -world.md, robz-rounds-audit-axis.md, -allies.md. Each row there has file:line,
the reference and a tag ([V] read in a file, [I] inferred, [T] needs a game run).
Paths below are under `resource/set/stuff/` unless they start with another folder.

Contents
  0. Already applied (not committed)
  1. Questions for the owner
  2. Filler values: rockets and large charges
  3. Filler values: gun shells up to 76 mm
  4. Filler values: large guns and mortars
  5. Grenades, charges, mines
  6. Blast macros and tiers
  7. Units taking blast
  8. World objects taking blast
  9. Rounds: missing
 10. Rounds: wrong
 11. Does the system make sense, and broad design changes


## 0. Already applied (loose tree, not committed)

| ID  | What                         | Where                      | Before          | After                         |
|-----|------------------------------|----------------------------|-----------------|-------------------------------|
| A1  | Calliope rocket = M8A3       | reactive/calliope.ammo     | 5.0             | 5.9                           |
| A2  | Ha-To filler 50 kg           | reactive/30cm_rocket.ammo  | 35 and 16       | 40 and 18                     |
| A3  | Ha-To real velocity, range   | reactive/t4_30cm.weapon    | speed 100, g 3.84 | speed 62.469, g 1.49959, range 265 kept |
| A4  | Ha-To is a heavy mortar      | weapon, ammo, 4 text keys  | rocket sound, smoke trail, "rocket" names | mortar sound, no trail, "mortar" names |


## 1. Questions for the owner

| ID  | Question                                                                                      | Options                                                        |
|-----|-----------------------------------------------------------------------------------------------|----------------------------------------------------------------|
| Q1  | Goliath (Sd.Kfz. 303, 100 kg): blast is 30 and 15, below the 50 kg rockets                    | 47 and 18.6 (between the author's 50 and 125 kg points) / 80 (straight 0.8 per kg) / keep |
| Q2  | "Nebelwerfer 42": which launcher is the unit?                                                 | 21 cm NbW 42 (then give it the 21 cm rocket, nebel42.ammo) / 28/32 cm NbW 41 (then speed from 145 m/s, not 320) |
| Q3  | Sturmtiger 38 cm (125 kg): rule above 50 kg                                                   | 100 (straight) / 54 (cube root) / keep 50                      |
| Q4  | US 76 mm M42A1: two files, 2.0 and 3.0, for the same 0.39 kg shell                            | one value for both: 2.9 by the fitted line / 2.0 by the author's table |
| Q5  | Large AP shells with a bursting charge: no class split above 76 mm                            | add the split as Gates of Hell has it up to 105 mm / leave     |
| Q6  | Ha-To bomb mass 60 (real about 170 kg); mass only affects carried load                        | 170 / keep                                                     |
| Q7  | Ha-To firing effect: start smoke as the 15 cm mortar truck                                    | cannon muzzle blast as the Karl / keep                         |
| Q8  | 2-pounder HE and Littlejohn: commented out by the author on four units                        | restore / keep out                                             |
| Q9  | Prototypes as units (Ho-Ri, Chi-To, Turan III, Zrinyi I) and captured Soviet APCR             | keep / mark / remove                                           |
| Q10 | Rounds given to year sets before their issue date (section 10, rows W6-W10)                   | fix the early year sets / only care about 1944-45              |
| Q11 | Marginal filler rows (11 to 12 % out: BL 4.5 inch, leFH 18)                                   | fix / leave                                                    |
| Q12 | Design choices found on the way (section 11, "choices that are yours")                        | per item                                                       |
| Q13 | Commit and push: RobZ repo (15 changed files, 10 new notes), tools repo (1 file)              | yes / not yet                                                  |


## 2. Filler values: rockets and large charges

| ID  | Projectile                 | Where                              | Now  | Proposed                      | Why                                         |
|-----|----------------------------|------------------------------------|------|-------------------------------|---------------------------------------------|
| R1  | 8 cm R-Sprgr               | reactive/8cm_wurfgranate.ammo:14   | 5.0 (`fg_rocket_medium`) | 3.2 (`fg_minimum`) | 0.6 kg; the file is a copy of the Calliope  |
| R2  | Tulip, RP-3 60 lb          | reactive/tulip.ammo:15             | 9    | 13.1                          | 5.45 kg; below the M-13 with 4.9 kg         |
| R3  | 32 cm Flamm                | reactive/nebel.incendiary.ammo:15  | 25   | small burster value only      | 39.8 kg is oil, not explosive               |
| R4  | Type 4 20 cm rocket        | reactive/20cm_rocket.ammo:15       | 25   | 13                            | 16.2 kg                                     |
| R5  | M18 57 mm recoilless HE    | bazooka/m18recoilless.fg.ammo:9    | 1    | 2.9                           | 1 is far under the reference in the audit note |
| R6  | Goliath                    | reactive/goliath.ammo:10,14        | 30, 15 | see Q1                      |                                             |
| R7  | Sturmtiger                 | reactive/sturmtiger.ammo:15        | 50   | see Q3                        |                                             |
| R8  | "Nebelwerfer 42"           | reactive/nebel42.weapon:3,11       |      | see Q2                        |                                             |
| R9  | Off-map 240 mm strike      | bombing files                      | 16   | check against the 210 mm (28) | no reference found; looks low               |
| R10 | Orphan files               | reactive/nebel42.ammo, panzerwerfer42.ammo | | delete or wire up (Q2)  | no weapon fires them                        |


## 3. Filler values: gun shells up to 76 mm

Wrong macro tier (value stays, macro changes):

| ID  | File (shell/)                                              | Now  | Proposed                           |
|-----|------------------------------------------------------------|------|------------------------------------|
| S1  | bullet20x105b_hun.fg, bullet25_fra.fg                      | `fg` | `fg_minimum_low`                   |
| S2  | bullet37_fin.fg, bullet37_ita.fg, bullet40_hun.fg, bullet47_ita.fg | `fg` | `fg_minimum_low`           |
| S3  | bullet75_hun.fg, bullet75_ita.fg, bullet76_rus.fg          | `fg` | `fg_minimum`                       |
| S4  | bullet76.us.fg                                             | `fg_minimum_low` 3.0 | `fg_minimum` (value: Q4) |

Wrong value:

| ID  | Shell                              | File (shell/)                              | Now | Proposed      |
|-----|------------------------------------|--------------------------------------------|-----|---------------|
| S5  | 76 mm Soviet HE, artillery file    | bullet76.rus.fg.art                        | 3.8 | 3.4           |
| S6  | US 3 inch M42A1                    | bullet76.us3inch.fg                        | 2.0 | Q4            |
| S7  | 5 cm Sprgr 38                      | bullet50.ger.fg, bullet50.gerl.fg, bullet50.fg | 2.2 | 2.5       |
| S8  | 47 mm Type 1                       | bullet47.jap.fg, bullet47.fg               | 2.1 | 2.5           |
| S9  | 75 mm Japanese, low velocity       | bullet75.japl.fg                           | 3.5 | 3.1           |
| S10 | Stielgranate 41                    | bullet37.ger.heat.ammo:9                   | 1.2 | about 6.5     |
| S11 | 75 mm M8 HEAT                      | bullet75.usm8.heat                         | 3.5 | 3.1 [I]       |
| S12 | 7.5 cm Gr.38 Hl/B                  | bullet75.ger/gerlg/gerp/gers.heatb         | 3.5 | 3.9 [I]       |

Class and missing:

| ID  | What                                             | File (shell/)                          | Proposed                              |
|-----|--------------------------------------------------|----------------------------------------|---------------------------------------|
| S13 | 57 mm APCBC tagged as a filled shell             | bullet57.us-eng.us.apcbc               | solid shot tag                        |
| S14 | Hungarian 75 mm APCR tagged shell_medium         | bullet75_hun.apcr                      | the APCR class of its calibre         |
| S15 | 20 mm AA guns with AP only                       | bullet20_ita/_hun/_pol.zenite.ammo     | add an HE round (also rounds row M6)  |

On purpose, leave: bullet75.gerl.fg (Panther extra blast).


## 4. Filler values: large guns and mortars

| ID  | Projectile                     | Where                                           | Now  | Proposed                | Why                                         |
|-----|--------------------------------|-------------------------------------------------|------|-------------------------|---------------------------------------------|
| L1  | 85 mm OF-365                   | shell/bullet85.rus.fg.ammo:6                    | 4.5  | 5.2                     | 0.78 kg; the author's own table says 5.2    |
| L2  | 15 cm sFH 18 Gr 19             | shell/bullet150.ger.fg.ammo:6                   | 12   | 10.7                    | 4.29 kg; the author's 5.1 kg is the error   |
| L3  | 15 cm Type 89 gun              | shell/bullet150.jap.fg.ammo:6 (shared)          | 11.9 | own file with 14.2      | 6.285 kg; howitzers keep 11.9               |
| L4  | 210 mm Italian howitzer        | shell/bullet210_ita.ammo:16,21                  | 16   | 24.7, add the near layer | 15.7 kg; custom block lacks the anti-tank layer |
| L5  | 120 mm Soviet mortar F-843     | reactive/mortar120/mortar120.rus.fg.ammo:11     | 7.7  | 6.9                     | 2.789 kg; the author's 3.9 kg is too high   |
| L6  | BL 4.5 inch gun                | shell/bullet114.eng.fg.ammo:8                   | 6.8  | 6.1 (Q11)               | 1.8 kg                                      |
| L7  | 10.5 cm leFH 18, K 18, StuH 42 | shell/bullet105.ger.fg.ammo:6                   | 6.5  | 5.9 (Q11)               | 1.38 kg; +10 % against Gates of Hell's 1.474 |
| L8  | Finnish 114 mm howitzer        | shell/bullet114_fin.fg.ammo:8                   | `fg_heavy` | `fg_medium`       | wrong tier                                  |
| L9  | 122 mm BP-460A HEAT            | shell/bullet122.rus.heat.ammo:8                 | 7.5  | 6.0                     | copies the HE value                         |
| L10 | 120 mm Japanese HEAT           | shell/bullet120.jap.heat.ammo:8                 | 7.3  | 6.5                     | copies the HE value                         |
| L11 | Small mortars                  | mortar50.eng, mortar50.ger, mortar60.us         | raw  | order by filler: 0.3 / 0.1 / 0.15 kg | 60 mm above the 2 inch, le GrW 36 equal to it |
| L12 | Large AP with a burster        | all large AP files                              |      | Q5                      |                                             |

On purpose, leave: 120 mm OF-843A value 4.0 (but see M1 in section 6). Watch: 152 mm OF-530 is 8.5 % low.


## 5. Grenades, charges, mines

| ID  | Item                     | Where (grenade/ unless said)                  | Now        | Proposed                  | Why                                   |
|-----|--------------------------|-----------------------------------------------|------------|---------------------------|---------------------------------------|
| G1  | OTO Mod. 35              | 01 grenade_ap/oto_mod35.grenade:16            | 1.3        | 1.0                       | 36 g; copy of the M24                 |
| G2  | Breda Mod. 35            | breda35.grenade:16                            | 1.3        | 1.0                       | 63 g; copy of the M24                 |
| G3  | Hungarian 36M, 42M       | hungarian_36m/42m.grenade:15                  | 1.3        | 1.1                       | 85 g; copy of the M24                 |
| G4  | Kasapanos 2 kg           | kasapanos_2kg.grenade:1                       | 5.0        | 20                        | inherits the RPG-40                   |
| G5  | Kasapanos 4 kg           | kasapanos_4kg.grenade:7                       | 20         | 40                        | charges are about 10 per kg           |
| G6  | No. 73                   | n73at.grenade                                 | 5.0        | about 16                  | 1.6 kg blast grenade, not a shaped charge |
| G7  | Type 3 AT grenade        | type3at.grenade:15, type3at_a                 | 16 and 5.0 | one value (5.0)           | two models of one grenade             |
| G8  | Hafthohlladung           | 02 grenade_at/hohlladung.grenade:4            | 4.0        | above 5.0                 | 1.5 kg                                |
| G9  | Lunge mine               | bazooka/boom.ammo:11                          | 1          | 30                        | 3 kg                                  |
| G10 | RG-42 bundle of three    | rg42x3.grenade:9                              | 5.0        | about 2                   | 0.33 kg; equal to the 1.155 kg bundle |
| G11 | Anti-tank mine           | base game explosive/antitank.mine:11          | 6.1        | 28 to 55, in a mod copy   | weaker than 2 kg of dynamite          |
| G12 | Orphans                  | grenade kasapanos, mine_antitank_jap, dynamite_clockwork | | delete or leave        | no breed carries them                 |


## 6. Blast macros and tiers

| ID  | What                                    | Where                                               | Proposed                                                       |
|-----|-----------------------------------------|-----------------------------------------------------|----------------------------------------------------------------|
| M1  | Anti-tank layer lost                    | reactive/mortar120/mortar120.rus.hefg.ammo:12       | `{damage add blastwave`; then recheck the 12-17 m ring (kills to 14 m from 1.58 kg) |
| M2  | Heavy shells in a low tier              | shell/bullet100.rus.fg (2.16 kg), bullet95*.fg (1.7 kg) | move to `fg_medium` with the value for their mass          |
| M3  | Crew fatigue steps one tier high        | set/interaction_entity/tank/safeties/blast_safety.inc:37-187 | set each `min_energy` to the real energy of its tier (75 mm = 3.2, 150 mm = 11.5); `>` on 14 misses the value 14 |
| M4  | Dead layers                             | shell/.presets:267-336, :360-398; bullet75.gerl.fg  | delete the 0 to 0 layers                                       |
| M5  | Design tables behind the data           | reactive/.presets:4-36, shell/.presets:69-116       | add a dated line under each table (the tables are copies of the author's notes) |
| M6  | Old comments                            | properties/construction_generic.inc:58-116          | correct "2-3 hits by 75mm" and "57mm fg protection"            |
| M7  | Weak middle of `fg_heavy`               | shell/.presets:196-217                              | add a 3.6 ring at 3 to 3.5 m, or scale the ring (see 11)       |
| M8  | Cliff between `fg_heavy` and `fg_maximum` | shell/.presets:196-246                            | see 11                                                         |
(S1 to S4 and L8 are tier faults too and are listed above.)


## 7. Units taking blast

| ID  | What                                             | Where                                                   | Proposed                                          |
|-----|--------------------------------------------------|---------------------------------------------------------|---------------------------------------------------|
| U1  | Armoured-car crews are never stunned             | set/interaction_entity/tank/tank_armoredcar.inc:1447    | remove the `##`, or note that it is on purpose    |
| U2  | Player-controlled soldiers above about 330 health barely die | set/interaction_entity/human.inc:718-724    | scale the flat 300/250/200 hits by max health [T] |
| U3  | Light carriers weaker than halftracks            | properties/tank_unarmed.ext:927                         | move the 8 carriers to `armor_btr`                |
| U4  | About 20 towed guns and MGs in the wrong class   | properties/cannon_armor.ext:59-74                       | class by calibre                                  |
| U5  | Unused or half-disabled classes                  | `armor_spa_medium`, `armor_car_v2`                      | delete or finish                                  |


## 8. World objects taking blast

| ID  | What                                             | Where                                           | Proposed                                              |
|-----|--------------------------------------------------|-------------------------------------------------|-------------------------------------------------------|
| W1  | Default class below the house and heavy classes  | properties/construction_generic.inc:69-91       | `armor_medium` body threshold 2.5 -> 6                |
| W2  | Adjustable classes not rescaled                  | properties/construction_generic.inc:154-238     | rescale fence, post, sandbag, wire to the new ladder  |
| W3  | Sandbags on two sets of numbers                  | sandbag2*, bags*, dot_sandbags                  | all on `armor_sandbag`                                |
| W4  | One bunker ruin on the default class             | dot2_v_ruin                                     | 6 and 20 as its peers                                 |
| W5  | Multi-part break never runs                      | set/interaction_entity parts.inc:49             | test about 15, not 350 [T]                            |
| W6  | Trench damage steps one tier low                 | set/interaction_entity fortify.inc:6-57         | steps 4 / 7 / 12 / 23                                 |
| W7  | New mines cannot be cleared by shelling          | mine_antipersonnel_ger, 12 grenade_mine_*       | add the mine blast class [T]                          |
| W8  | cover_skirmisher never breaks                    | its def                                         | add the break handler of its peers                    |
| W9  | Explosive barrel breaks from energy 0.2          | set/interaction_entity explosive.inc:750-821    | give it a blast class                                 |


## 9. Rounds: missing (saw service, absent)

| ID  | Weapon                         | Round                         | Units                                                        | Note                                   |
|-----|--------------------------------|-------------------------------|--------------------------------------------------------------|----------------------------------------|
| N1  | 75 mm M3, QF 75                | M61 capped AP                 | Cromwell IV, Churchill VII, Crocodile, Staghound III, British M4A1, Guards M4A2 | file exists, M4A4 uses it |
| N2  | 76 mm M1                       | M62 capped AP                 | British M4A1 76, Guards M4A2 76                              | commented out on one unit              |
| N3  | 37 mm M3, M5, M6               | M2 canister                   | M5A1, M3 Stuart, M8, Staghound, towed 37 mm, Dodge           | file is an empty shell                 |
| N4  | 95 mm close-support howitzer   | smoke                         | Cromwell VI, VIII, Churchill V                               |                                        |
| N5  | 2-pounder                      | HE Mk II, Littlejohn          | Daimler, Tetrarch, 2-pounder tanks                           | Q8                                     |
| N6  | Italian 20 mm Breda, Scotti    | HE                            | 20mm_breda_1935, fiataa35, m15_contraereo                    | same as S15                            |
| N7  | Italian 47/32, 47/40           | EP hollow charge              | as423                                                        |                                        |
| N8  | Italian 75/18                  | EP hollow charge              | m7518                                                        |                                        |
| N9  | Italian 75/34                  | EP hollow charge              | p40                                                          |                                        |
| N10 | BT-42 114 mm                   | HEAT (500 delivered in 1944)  | bt42                                                         |                                        |
| N11 | sIG 33 on the Grille           | I Gr 39 Hl/A HEAT             | grille, sdkfz138_1                                           | file exists, units do not load it      |
| N12 | 15 cm sFH 18                   | Gr 39 Hl/A HEAT               | sfh18, sfh18_ger2, hummel                                    | use in 1944-45 not confirmed           |


## 10. Rounds: wrong

| ID  | Weapon                             | Where                                           | What is wrong                                            | Proposed                         |
|-----|------------------------------------|-------------------------------------------------|----------------------------------------------------------|----------------------------------|
| X1  | 155 mm howitzer M1                 | m114.def:40, m114_vet.def:40                    | carries the Long Tom's M112 AP                           | remove                           |
| X2  | "Nebelwerfer 42"                   | reactive/nebel42.weapon                         | speed and rocket do not belong together                  | Q2                               |
| X3  | Nimrod 40 mm                       | shell/bullet40_hun.zenite.heat.ammo             | HEAT for an AA gun, mortar bomb model                    | remove (not confirmed by a source) |
| X4  | 37 mm PaK 36 and tank guns         | filling `bullet37 ger`                          | also matches the 37 mm Flak HE round                     | tighter filling tag              |
| X5  | 20 mm Flak 38 quad, Type 2 20 mm, Type 2 57 mm, Type 1 47 mm | weapon fillings       | no nation tag: any nation's round fits                   | add the nation tag               |
| X6  | Brixia as an infantry weapon       | ammo/brixia45.fg.ammo:2-3                       | copy of the rifle anti-tank grenade; no soldier carries it | fix or delete                  |
| X7  | PaK 36, 1940 and 1941 sets         | pak36 defs                                      | Stielgranate 41 before 1942                              | Q10                              |
| X8  | ZiS-3, 1942 set                    | zis3_42.def:42                                  | BP-350M HEAT before May 1943                             | Q10                              |
| X9  | KV-1, KV-1S, 1942 sets             | kv1.def:138, kv1s.def:68                        | BR-350P APCR before April 1943                           | Q10                              |
| X10 | IS-2, ISU-122, 1944 sets           | is2*.def:133, isu122*.def:120                   | BR-471B is from early 1945                               | Q10                              |
| X11 | M-30, 1941-42 sets                 | m30_1938.def:51                                 | BP-460A HEAT is a 1943 round                             | Q10                              |

Doubtful rows (36) stay in the two rounds notes; none is proposed as a change.


## 11. Does the system make sense, and broad design changes

### What the system is
- Sending side: one macro per size tier. Each takes a hand-set "filler value" and builds three or four linear layers:
  a core (energy grows with the value, radius fixed), a middle ring (fixed, or scaled only in `fg_maximum`), a fragment
  ring (energy fixed at 1.2 or 1.5, radius grows with the value) and a weak outer ring.
- Receiving side: fixed points. Armour and world parts have a threshold and a durability; soldiers lose fixed health
  at fixed energy steps; scripts (crew fatigue, trenches, part breaking) test fixed energy steps named after calibres.
- The cube root is not in the macros. It sits in the hand conversion from kg to the value, one line per tier, written
  down only as examples in the author's tables.

### Verdict
The idea is sound and fits the engine: a linear ramp can only be bent into a cube law by stacking layers, and breaking
things at fixed points is what the engine does. Against soldiers it works: the kill radius follows the cube root of
the filler within 15 % for the middle tiers. As a system it is fragile, for four reasons:
1. The value means something different in each tier, and the kg-to-value rule exists only in comments. A copied file
   or a wrong tier gives a wrong blast with nothing to catch it. Most of sections 2 to 6 are this one fault.
2. Hard targets do not scale. The middle ring is fixed inside a tier, so 20 to 100 mm shells are equal against
   halftracks and houses, a 150 mm is weaker than a 105 mm between 2 and 5.5 m, and the step from `fg_heavy` to
   `fg_maximum` is a cliff (a medium tank roof breaks at 1.2 m, then at 7.8 m).
3. The two sides are not tied together. Three scripts carry their own energy steps with calibre labels, and all three
   have drifted one tier away from what the shells now produce. The world classes were lowered in part only, so
   concrete walls are softer than wooden fences.
4. There are four unconnected energy scales for a charge in contact: shells (per-tier lines), rockets (0.8 per kg at
   the top), charges (10 per kg), thrown anti-tank grenades (flat 5.0). The same kilogram gives 0.8, 5 or 10.

### Broad changes, in the order I would do them
1. One source of truth, generated. A rules file with one row per projectile (real filler kg, explosive, kind: gun
   shell, mortar bomb, rocket, grenade, charge, HEAT) and a small tool that writes the values, the way
   `range_scale.rules.inc` and tools/rangescale already do for ranges. The tool does the cube root (the game's macros
   can only add, multiply and divide), picks the tier, and a check command lists every file that departs. The filler
   audit then becomes a command, not a week of reading.
2. Scale every ring, not only the outer one. Give the middle ring in `fg`, `fg_medium` and `fg_heavy` a radius that
   grows with the value, as `fg_maximum` already does, and choose the factors so that each effect radius is continuous
   across the tier seams. With that the tiers can stay (they are convenient) but stop being steps.
3. Name the fixed points once. One include with named energies (kills a man, breaks a wheel, breaks a light roof, a
   medium roof, a brick wall, a concrete wall ...) used by the armour classes, the world classes and the three
   scripts. The generator from step 1 can then print, per projectile, the distance at which each fixed point is
   reached, which is the table to tune and to test in the game.
4. One material ladder for the world. Glass, wood, sandbag, brick, concrete, bunker in rising order, each class
   derived from it, so a change to the default cannot leave the fences behind again.
5. Separate blast from fragments. Hard-target damage should follow the filler; the soldier-kill ring should follow
   the case (a thick shell throws more fragments than a thin rocket or a mine with the same filler). The author's own
   note says rockets should do less, yet rockets now beat guns on tank roofs and the `_v3` mortars have almost no
   hard-target ring. Two inputs per row (filler, kind) with one factor per kind would make this deliberate.
6. One contact-charge curve. Put charges, anti-tank grenades, mines, the Goliath, the Sturmtiger and the Karl on the
   same energy-against-kg curve as the shells, with the cube root above 50 kg. This answers Q1 and Q3 by rule.
7. Soldiers by share of health, not flat steps. The flat 300/250/200 hits make every soldier from 150 to 300 health
   die at the same distance and make soldiers above about 330 nearly immune when player-controlled.
8. A blast test range. One test map with rows of targets (soldiers by health, each vehicle class, each wall class) at
   marked distances, and one shell per tier fired at it. Every number in these notes is computed; none has been seen
   in the game.

### Choices that are yours (the design is consistent, you may want it otherwise)
- Turrets are weaker than bodies on medium and heavy tanks; 80 mm heavy tank sides cannot be wounded by any shell
  up to 203 mm; the same crew stun steps apply to light, medium and heavy tanks.
- Open self-propelled guns are split over two classes (Wespe and Marder light; Nashorn, Hummel, M7, M12 heavy).
- F1, Mk 2 and M61 grenades kill at about twice the cube law, above any 20 to 76 mm shell.
- HEAT shells take the HE value of their gun instead of their own filler.
- Trees fall to a 75 mm only on a direct hit; a fuel barrel's blast breaks default parts to about 17 m; one direct
  75 mm hit just breaks a heavy-class part (20.1 against 20); grenades chip default concrete in three or more hits.
- Aircraft and trains have no armour areas; soft-skins are destroyed by script (energy above 2), not by armour.
- Only one part of a structure can break per blast (an engine lock of one second).

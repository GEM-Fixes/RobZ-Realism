# RobZ blast system - the sending side: tiers (groupings) and layers (zones)

Date     : 2026-11-29
Mod      : RobZ Realism 1.31.0 (E:\RobZ Realism\robz realism mod 1.31.0\resource)
Scope    : every blast macro, every stuff file with a blast (420 files: mod + vanilla-only live files),
           checked against the engine and the receivers. Part "structure" of the blast review.
Method   : read the engine (C:\dev\as64\src), the macros and the receivers; node scripts in
           E:\arsenal-tmp\blast\structure\ resolve every file's layers and compute effect radii.
           Read-only. Nothing changed. NOT RUN IN THE GAME: every radius below is computed [I]
           from [V] data and the [V] engine model; anything that needs a game run is tagged [T].
Paths    : stuff paths are relative to resource\set\stuff\, other data paths to resource\,
           engine paths to C:\dev\as64\src\.
Tags     : [V] read in a file, [I] inferred / computed, [T] needs a game run.

----------------------------------------------------------------------------------------------------

## 1. What I found in one screen

- The engine treats each `damage blastwave` layer as its own wave. Thresholds are tested per layer,
  and damage fractions add across layers [V]. So a ring that stays under a threshold adds nothing,
  however many rings stack on it.
- Against soldiers the tiers follow the cube law well. The kill radius fits r = 8.0 kg^(1/3) with a
  free exponent of 0.39. Gaps over 15 %: fg_minimum_low is 15 % short on average (down to -33 %);
  fg_heavy is +21 % and fg_maximum +27 % (both too big); the 60 cm shells are +62/+76 % [I].
- Against hard targets the tiers are steps, not a cube law. Fixed rings decide the radius:
  3.6@1.5-2 in fg and 3.6@2.5-3 in fg_medium. So a 20 mm and a 100 mm fg shell break a BTR or a
  house at the same 1.6-1.7 m [I].
- The biggest seam is fg_heavy -> fg_maximum. Against an MT roof (20 mm) the radius goes from
  1.1-1.3 m to 7.8 m, and against an HT roof (30 mm) from 0.7-1.3 m to 7.8 m. The mass step is
  only 1.5x (8.3 -> 12.6 kg). The cause is fg_maximum's middle layer 0.45v@0.3v-0.5v [I].
- Several anti-tank layers can never reach the threshold their label names:
  - fg_minimum_low's AT layer cannot break a light tank's roof or any track;
  - fg / fg_medium never reach a heavy roof;
  - the 75 mm values miss the ">5 ;75" fatigue tier, and no fg shell reaches ">7.5 ;85";
  - the "direct hit" tiers (>14, >24) are out of reach of the macros that are meant to reach
    them [V/I].
- Faults with a clear fix:
  - mortar120.rus.hefg: a plain `damage blastwave` replaces its AT layer with a 1@12-17 ring
    (kill 14 m from 1.58 kg) [V].
  - ap-family / apcr first layers are dead (area 0 0, or replaced) [V].
  - bullet76.us and bullet76.us3inch: the same M42A1 shell sits in two tiers [V].
  - 100 mm rus fg (2.16 kg) sits in fg, under a 1.38 kg 105 mm in fg_medium [V].
  - the mortar fg_medium_v3 macro keeps the kill ring of fg_medium but drops the hard ring
    (-70 % against guns of the same mass) [V].
  - the fg_heavy "anti-apc" ring is fixed at 5.5-6 m and is under the frag ring for v<7.5 [V].
  - design tables differ from the data in four places (30 cm, M-31, 28 cm, 240 mm) [V].
- Fine: every layer falls off monotonically (no energy gaps), no macro is missing, the frag ring
  scales with (v+5) in every tier, and the HE kill radii keep their order inside each tier.

----------------------------------------------------------------------------------------------------

## 2. Engine model (what one layer does)

| step                | rule                                                                      | where                                           | tag |
|---------------------|---------------------------------------------------------------------------|-------------------------------------------------|-----|
| one layer           | each `damage blastwave` block is a separate eEffectBlastwave             | game/damage/edamageblastwave.cpp                | [V] |
| falloff             | E flat for d<r0, linear to 0 at r1, 0 beyond; r0=r1 -> flat to r          | game/damage/edamageblastwave.cpp:262-270        | [V] |
| dead layer          | {area 0 0}: d>0 gives 0, d=0 gives 0/0                                    | same                                            | [I] |
| distance            | d = ray distance to the entry point of the volume                         | edamageblastwave.cpp:166-177                    | [V] |
| best ray            | a target's energy = maximum over all rays                                 | edamageblastwave.cpp:182                        | [V] |
| shielding           | volumes on a ray nearest first; each takes power-absorbed; an unbroken    | edamageblastwave.cpp:174-195;                   | [V] |
|                     | able-blast volume blocks all behind it, a broken one passes integrity/dmg | game/entity/eGameEntityArmor.cpp:171-192        |     |
| who takes part      | only volumes with `able blast`                                            | edamageblastwave.cpp:216, 285                   | [V] |
| infantry shield     | shield factor multiplies d                                                | edamageblastwave.cpp:368-389                    | [V] |
| speed               | wave front 15 m/s                                                         | edamageblastwave.cpp:70                         | [V] |
| events              | `blast_hit` once per entity per layer; `blast` once per part              | edamageblastwave.cpp:304-331                    | [V] |
| armour energy       | armour sees 5E (g_energyperblastwave = 5)                                 | game/damage/edamage.cpp:17,24,48                | [V] |
| threshold           | value, else koef*thickness, else 2/3 thickness; passes if A >= threshold  | eGameEntityArmor.cpp:178, 218-247               | [V] |
| damage              | fraction = A/durability; adds across layers and hits; part breaks at 1    | eGameEntityArmor.cpp:201-207, 249-278           | [V] |
| AI soldier          | HP loss = 200E (energyPerHealth 0.025)                                    | eIA_Actor.cpp:693-705; edamage.cpp:25           | [V] |
| player soldier      | HP loss = 125*PF(E); PF 0:0 .2:.08 .5:.15 1:.2 3:.3 10:.5 100:.7          | edamage.cpp:137-150                             | [V] |
| mod, per layer      | 10 % bleed at any E; flat 300/250/200 HP at E>0.99/>0.79/>0.59;           | set/interaction_entity/human.inc:712-753        | [V] |
|                     | gib at E>3.5; health_damage_blast                                         |                                                 |     |
| soldier health      | 100 (perk health sets 1.10 / 1.25)                                        | properties/human.ext:6                          | [V] |

What this means for the sending side [I]:
- The kill radius is set by the frag ring: E >= 1 (more than 0.99) gives 300 HP flat. In practice
  the kill radius is where the frag ring falls below 1.0 (or 0.79 / 0.59 for perked men).
- Hard targets need one layer that passes the threshold on its own. Wide weak rings never add.
- Each extra layer adds one more 10 % bleed roll and one more `blast_hit`. The 0.1 rings exist
  only for that, plus 20 HP to AI soldiers.

----------------------------------------------------------------------------------------------------

## 3. The macros (zones), v = argument

E@r0-r1 = energy, flat to r0, zero at r1. Files: S = shell/.presets, R = reactive/.presets,
W = properties/robz/weapon.inc (included), M81 = reactive/mortar81/.presets.

| macro            | at       | AT / core layer   | fixed ring        | frag ring (kill)       | outer ring          | used by                       |
|------------------|----------|-------------------|-------------------|------------------------|---------------------|-------------------------------|
| fg_minimum_low   | S:121    | 0.8v@0.1-0.2      | -                 | 1.0@0.4(v+4)-0.8(v+4)  | 0.1@(v+4)           | 20-57 mm, 76.us               |
| fg_minimum       | W:33     | 1.15v@0.1-0.2     | -                 | 1.2@0.5(v+5)-0.9(v+5)  | 0.1@1.1(v+5)        | 75 mm, 81/82 mortars, bm8     |
| fg_minimum+      | M81:6    | 1.15v@0.25-0.35   | -                 | 1.35@0.6(v+5)-(v+5)    | 0.1@1.2(v+5)        | mortar81.us heavy             |
| fg               | S:144    | 1.15v@0.4-0.5     | 3.6@1.5-2         | 1.2@0.5(v+5)-0.9(v+5)  | 0.1@1.2(v+5)        | 85-100 mm, some 37-47 mm      |
| fg_v3            | W:53     | 1.15v@0.4-0.5     | -                 | 1.2@0.5(v+5)-0.9(v+5)  | 0.1@1.1(v+5)        | mortar90                      |
| fg_v2            | R:41     | 1.15v@0.4-0.5     | -                 | 1.2@0.5(v+5)-0.9(v+5)  | 0.1@1.2(v+5)        | none (no call)                |
| fg_medium        | S:170    | 1.15v@0.8-1.0     | 3.6@2.5-3         | 1.5@0.7(v+5)-1.1(v+5)  | 0.1@1.3(v+5)        | 105-128 mm                    |
| fg_medium_v2     | R:61     | 1.15v@0.8-1.0     | -                 | 1.5@0.7(v+5)-1.1(v+5)  | 0.1@1.3(v+5)        | mortar150                     |
| fg_medium_v3     | W:13     | 1.15v@0.4-0.5     | -                 | 1.5@0.7(v+5)-1.1(v+5)  | 0.1@1.3(v+5)        | 107/120 mortars               |
| fg_heavy         | S:196    | v@0-2             | 0.2v@5.5-6 "apc"  | 1.5@0.7(v+5)-1.1(v+5)  | 0.1@1.3(v+5)        | 114_fin, 149-170 mm           |
| fg_heavy_v2      | R:81     | v@1-2             | 0.2v@5.5-6        | 1.5@0.65(v+5)-1.0(v+5) | 0.1@1.2(v+5)        | none (no call)                |
| fg_maximum       | S:225    | v@0-2.5           | 0.45v@0.3v-0.5v   | 1.5@0.65(v+5)-0.95(v+5)| 0.1@1.2(v+5)        | 183-280 mm                    |
| fg_rocket_medium | R:105    | 1.2v@1-3          | -                 | 1.2@0.6(v+5)-1.1(v+5)  | 0.1@1.3(v+5)        | 8 cm, calliope, nebel41, lm   |
| fg_rocket_heavy  | R:124    | v@2-6             | -                 | 1.2@0.65(v+5)-1.05(v+5)| 0.1@1.3(v+5)        | katusha                       |
| heat_dmg         | S:251    | v@0.1-0.2         | -                 | 1.2@0.4(v+5)-0.8(v+5)  | -                   | all HEAT shells               |
| ap/us/rus/ger/jap| S:267-336| 2v@0-0 (dead)     | -                 | 1.2@1.5v-3v            | -                   | AP, APHE, APCBC               |
| *_apcr           | S:360-398| v@0-0, replaced   | -                 | 1@1.3v-2.8v            | -                   | APCR / HVAP                   |
| apcr             | S:402    | -                 | -                 | 1@1.3v-2.8v            | -                   | vanilla apcr                  |
| *_he             | S        | (empty)           |                   |                        |                     |                               |

Near copies [V]:
- fg_v2 (R:41) and fg_v3 (W:53) are fg without the 3.6 ring; they differ only in the outer ring
  (1.2 against 1.1).
- fg_medium_v3 (W:13) is fg_medium with fg's AT ring (0.4-0.5) and without the 3.6 ring.
  fg_medium_v2 (R:61) is fg_medium without the 3.6 ring.
- fg_heavy_v2 (R:81) is fg_heavy with r0=1. It has copies in mortar81/.presets:28,
  mortar107/.presets:8 and mortar120/.presets:8, all with no call.
- mortar50/60 .presets hold fg_minimum_v2, fg_v4, fg_medium_v4 and fg_heavy_v3, all with no call.
  The mortar50/60 files use inline blocks instead.
- Inline extra rings: bullet95.eng.fg and bullet95.fg have 3.2@4-5, bullet100.rus.fg has 3.3@4-5,
  nebel41.fg.ammo:14-21 has 1@10-15 and 0.5@14-18.

Design tables: S:69-116 (gun and 150 mm+ tables), S:219-220 (fg_maximum note), R:4-36 (mortar and
rocket tables).

----------------------------------------------------------------------------------------------------

## 4. The receivers (fixed points, class values only)

A = armour units = 5E. "E needed" = threshold/5 for one layer to pass; "1-hit E" = durability/5.

| receiver                      | threshold A | durability A | E needed | 1-hit E | where                                         | tag |
|-------------------------------|-------------|--------------|----------|---------|-----------------------------------------------|-----|
| car body / wheel / cabin      | 5 / 10 / 1  | 10 / 10 / 10 | 1 / 2    | 2       | properties/car.ext:124-245                    | [V] |
| BTR body / wheel              | 6 / 10      | 20 / 10      | 1.2 / 2  | 4 / 2   | properties/armoredcar.ext:144-235             | [V] |
| gun light / med / heavy / mort| 3/6/7/3     | 10/15/20/8   | 0.6-1.4  | 1.6-4   | properties/cannon_armor.ext:21-75             | [V] |
| track light / med / heavy     | 15/18/20    | 15/22.5/30   | 3/3.6/4  | 3/4.5/6 | properties/tank_unarmed.ext:586-670, 888-989  | [V] |
| engine light / med / heavy    | 12/27.5/60  | 12/37.5/80   | 2.4/5.5/12| 2.4/7.5/16 | same (thr koef x thickness, my thickness [I]) | [I] |
| LT roof 10 mm                 | 10          | 10           | 2        | 2       | armor_light thr 1, dur 1                      | [I] |
| MT roof 20 mm                 | 22          | 30           | 4.4      | 6       | armor_medium thr 1.1, dur 1.5                 | [I] |
| HT roof 30 mm                 | 45          | 60           | 9        | 12      | armor_heavy thr 1.5, dur 2 (vanilla thr 0.8)  | [I] |
| MT side 40 mm                 | 44          | 60           | 8.8      | 12      | armor_medium                                  | [I] |
| house wood / brick            | 6 / 6       | 15 / 20      | 1.2      | 3 / 4   | properties/construction_generic.inc:58-116,156| [V] |
| sandbag / hedgehog / big      | 4/20/40     | 15/30/60     | 0.8/4/8  |         | construction_generic.inc                      | [V] |
| tank contusion                | E>4/>6/>8   |              |          |         | set/interaction_entity/tank.inc:1356          | [V] |

Armour fatigue tiers, set/interaction_entity/tank/safeties/blast_safety.inc (strict min_energy) [V]:

| line | min_energy | label            | macro values that pass it                                     |
|------|------------|------------------|---------------------------------------------------------------|
| 187  | > 4        | 50mm             | fg_minimum 75 mm (4.03), not the 50 mm (low, AT 1.76)         |
| 149  | > 5        | 75               | fg 85 mm (5.2) and up; not any 75 mm (4.03)                   |
| 116  | > 7.5      | 85               | no fg shell (max 7.475); fg_medium 122 (8.625) and up         |
| 88   | > 8.5      | 122              | 122 (8.625) only; 128 (8.28) and 120 jap (8.395) miss         |
| 60   | > 14       | 155 direct hit   | fg_heavy 14 never (v@0-2: E<14 for d>0); 17/18 only           |
| 37   | > 24       | 203 direct hit   | fg_maximum 24.1 only inside 0.01 m; 26+ yes                   |

The comments in construction_generic.inc ("57mm fg protection", "will broke down after 2-3 hits by
75mm fg") were written for vanilla's threshold 10 and durability 25/40. With the mod's 6/15, one
75 mm fg hit (AT 4.03 -> A 20) breaks a wood house in one hit [V data, I effect].

----------------------------------------------------------------------------------------------------

## 5. Zones: radii by macro at the values actually used

Radii in metres, computed [I] (E:\arsenal-tmp\blast\structure\seams.txt). killP/killA = player/AI
soldier killed (100 HP); LT/MT/HT = roof 10/20/30 mm broken by one shell; trkM = medium track;
btr = BTR body; house = wooden house. "-" = never.

| macro            | v    | killP | killA | gib  | btr  | trkM | LT   | MT   | HT   | house |
|------------------|------|-------|-------|------|------|------|------|------|------|-------|
| fg_minimum_low   | 1.8  | 3.27  | 3.71  | -    | -    | -    | -    | -    | -    | -     |
| fg_minimum_low   | 3.0  | 3.94  | 4.48  | -    | -    | -    | 0.11 | -    | -    | -     |
| fg_minimum       | 2.0  | 4.92  | 5.36  | -    | -    | -    | 0.11 | -    | -    | 0.12  |
| fg_minimum       | 4.0  | 6.33  | 6.90  | 0.12 | 0.13 | 0.10 | 0.15 | -    | -    | 0.16  |
| fg               | 0.8  | 4.07  | 4.44  | 1.51 | 1.61 | -    | 1.72 | -    | -    | 1.74  |
| fg               | 6.5  | 8.08  | 8.81  | 1.51 | 1.61 | 0.45 | 1.72 | 0.41 | -    | 1.74  |
| fg_v3 (mortar90) | 5.7  | 7.52  | 8.20  | 0.44 | 0.45 | 0.40 | 0.46 | 0.40 | -    | 0.47  |
| fg_medium        | 6.0  | 10.36 | 10.92 | 2.51 | 2.65 | 0.82 | 2.72 | 0.82 | -    | 2.79  |
| fg_medium        | 7.5  | 11.78 | 12.41 | 2.51 | 2.65 | 0.86 | 2.72 | 0.86 | -    | 2.79  |
| fg_medium_v3     | 6.8  | 11.12 | 11.72 | 0.45 | 0.46 | 0.42 | 0.47 | 0.42 | -    | 0.48  |
| fg_medium_v3     | 8.1  | 12.34 | 13.01 | 0.46 | 0.47 | 0.43 | 0.47 | 0.43 | -    | 0.48  |
| fg_heavy         | 6.5  | 10.84 | 11.42 | 0.92 | 1.63 | 0.61 | 1.38 | 0.15 | -    | 1.63  |
| fg_heavy         | 12   | 16.02 | 16.88 | 1.41 | 1.79 | 1.24 | 5.58 | 0.99 | 0.00 | 5.68  |
| fg_heavy         | 18   | 21.68 | 22.84 | 5.51 | 5.65 | 1.59 | 5.72 | 1.33 | 0.66 | 5.79  |
| fg_maximum       | 21   | 21.63 | 22.61 | 8.94 | 9.38 | 8.50 | 9.61 | 7.83 | 7.83 | 9.83  |
| fg_maximum       | 42   | 39.10 | 40.88 | 19.44| 19.88| 18.99| 20.11| 18.33| 18.33| 20.33 |
| fg_rocket_medium | 5    | 8.54  | 9.33  | 1.83 | 2.06 | 1.49 | 2.33 | 0.99 | -    | 2.40  |
| fg_rocket_medium | 8    | 11.10 | 12.13 | 2.27 | 2.41 | 2.06 | 2.58 | 1.74 | -    | 2.62  |
| fg_rocket_heavy  | 11.8 | 14.33 | 15.40 | 4.81 | 5.05 | 4.47 | 5.32 | 3.96 | -    | 5.38  |
| heat_dmg         | 3.5  | 5.12  | 5.38  | -    | 0.12 | -    | 0.14 | -    | -    | 0.14  |
| heat_dmg         | 18   | 13.87 | 14.56 | 0.18 | 0.18 | 0.17 | 0.18 | 0.16 | 0.16 | 0.18  |

Which layer decides what (I removed each layer in turn) [I]:
- Kill and wound radius: always the frag ring, plus the 0.1 ring for AI kill (+20 HP).
- Car, BTR, house, light track, LT roof:
  - fg / fg_medium: the fixed 3.6 ring;
  - fg_heavy: the 0.2v "apc" ring once 0.2v >= 2;
  - fg_maximum: the 0.45v ring;
  - every other macro: the AT core layer.
- MT / HT roof and heavy track: the AT core layer only; for fg_maximum, the 0.45v ring.
- Dead in some members: fg's AT layer for v<3.13 (under the 3.6 ring); fg_maximum's v@0-2.5 core
  at v=42 (under the 0.45v ring).

### 5.1 Cube law against the real filler masses

Fit over the 97 projectile HE files with a known filler mass (no grenades, charges, HEAT or
custom specials): kill radius (player) r = 7.97 kg^(1/3), free exponent 0.39. This is close to
the cube law (0.33) [I] (E:\arsenal-tmp\blast\structure\tiers.txt, cube.txt).

| group                         | mass kg     | mean dev | range      | verdict                         |
|-------------------------------|-------------|----------|------------|---------------------------------|
| fg_minimum_low                | 0.04-0.39   | -15 %    | -32..+21 % | too small; 50/47/57 mm -19..-29,|
|                               |             |          |            | 76.us -33                       |
| fg_minimum                    | 0.39-1.58   | -8 %     | -20..+51 % | fine (the +51 is 120 hefg)      |
| fg                            | 0.07-2.16   | -1 %     | -22..+49 % | fine on average; +47 40_hun,    |
|                               |             |          |            | +30 37_fin (wrong tier)         |
| fg_medium (+v2, v3)           | 1.38-4.07   | +5 %     | -10..+22 % | fine; 105.ger / 105_hun +18..21 |
| fg_rocket_medium / _heavy     | 0.6-4.9     | +5 %     | -12..+27 % | fine; 8cm_wurfgranate +25       |
| fg_heavy                      | 2-8.28      | +21 %    | +8..+34 %  | too big; 150/170 gers +32       |
| fg_maximum                    | 12.6-58.7   | +27 %    | +16..+39 % | too big                         |
| 60 cm light/heavy, Sturmtiger | 135-289     | +62..76, |            | too big (custom blocks)         |
|                               |             | +34 %    |            |                                 |
| too small, custom             |             |          |            | m31 -19, 210_ita -28, nebel42   |
|                               |             |          |            | -22, mortar50.eng -39, 100.rus  |
|                               |             |          |            | fg -23, 95.eng -20              |
| grenades (mass [I])           | 0.06-0.17   |          |            | F1/Mk1/M61 +90..120, M24 -24    |

Hard-target radii have a free exponent of 0.75-1.3. They are steps by tier, not a cube root:
fg_minimum's ring is 0.1-0.2 m (-88 % against the fit), and inside fg or fg_medium every shell has
the same radius [I].

### 5.2 Seams at the tier boundaries (one mass, each side's own line)

Each side's value comes from the author's tier line (filler audit notes) at the boundary mass [I]:

| mass   | low side -> high side           | killP          | btr / house   | MT roof      | HT roof     |
|--------|---------------------------------|----------------|---------------|--------------|-------------|
| 0.3    | fg_minimum_low 3.19 -> fg_min   | 4.05 -> 5.42   | - -> 0.14     | -            | -           |
|        | 2.72                            | (+34 %)        |               |              |             |
| 0.75   | fg_minimum 3.65 -> fg 5.16      | 6.08 -> 7.14   | 0.13 -> 1.61  | -            | -           |
|        |                                 |                | (12x)         |              |             |
| 1.5    | fg 6.75 -> fg_medium 5.82       | 8.26 -> 10.19  | 1.61 -> 2.65  | 0.42 -> 0.82 | -           |
|        |                                 | (+23 %)        |               |              |             |
| 4.5    | fg_medium 8.2 -> fg_heavy 11.05 | 12.44 -> 15.12 | 2.65 -> 1.78  | 0.87 -> 0.91 | -           |
|        |                                 |                | (BTR down,    |              |             |
|        |                                 |                | house 5.66)   |              |             |
| 10.5   | fg_heavy 21.4 -> fg_max 18.6    | 24.85 -> 19.60 | 5.70 -> 8.16  | 1.62 -> 6.61 | 1.43 -> 6.61|
|        |                                 | (inversion)    |               | (4x)         | (4.6x)      |

- At 1.5 kg the value goes down (6.75 -> 5.82) while the radii go up. At 10.5 kg the value goes
  down and the kill radius goes down (-21 %) while the hard radii jump 4-5x. The value lines
  overlap at the top two tiers [I].
- fg -> fg_medium is a clean step. fg_medium -> fg_heavy makes the house radius jump from 2.8 to
  5.7 m while the BTR radius falls, because the 0.2v ring is under the BTR durability [I].

### 5.3 Inside the macros

- fg_minimum_low: the AT layer 0.8v is at most 1.92 (A <= 9.6). It cannot reach a LT roof (10),
  any track (15+) or the gun area (15). It only works on cars, BTRs and gun shields. Its frag ring
  of 1.0 is the weakest of all, so one 0.99 roll under perks [V] decides the kill radius [I].
- fg_minimum: the 75 mm value 4.03 gives E 4.6 at 0.1-0.2 m. That is enough for an LT roof and
  medium track thresholds, but under the MT roof (4.4 needs A 22, ok only to 0.1 m) and short of
  breaking an MT track in one hit (needs 4.5) [I].
- fg and fg_medium: the core layer tops out at 7.475 and 8.6. It never reaches a heavy roof
  (E 9). For every v the fixed 3.6 ring decides the light / soft radius, so a 37 mm and a 100 mm
  fg are equal against BTRs and houses [I].
- fg_heavy: the "anti-apc" ring 0.2v@5.5-6 (S:196) has a fixed radius while fg_maximum scales its
  ring with v. For v<7.5 it is under the 1.5 frag ring (114_fin 6.5: dead for soldiers). For v>=10
  it breaks LT roofs at 5.6 m, and for v>=15 light tracks at 5.6 m, which is more than "apc" [I].
  The core v@0-2 (r0=0) means "> 14 ;155 direct hit" can never fire for v=14 [I/T].
- fg_maximum: the middle ring 0.45v@0.3v-0.5v is at 6.3-10.5 m for 21 and 12.6-21 m for 42. It
  breaks HT roofs out to 7.8-18 m. This is the main driver of the seam [I].
- heat_dmg: the HEAT values copy the HE values of the same gun (105: 6.5, 150 gers: 18,
  152 rusl: 14) [V]. The kill radius of HEAT is 35-40 % smaller than the HE of the same gun,
  which fits a smaller filler; but the value is not derived from the HEAT filler mass (design
  question).
- ap family: 2v@0-0 is dead in every AP shell (S:267-336) [V]. The 1.2@1.5v-3v ring gives a
  kill radius of 1.5v-ish (100 mm APHE 1.1: 1.65-3.3 m) [I].
- *_apcr: the second plain `damage blastwave` replaces the v@0-0 layer (DMG-13, KEY-17). Only
  1@1.3v-2.8v is left, which is harmless because the first was dead anyway [V].
- No macro has a gap. Every layer is non-increasing in d, so the sum is monotonic (fine) [I].

----------------------------------------------------------------------------------------------------

## 6. Groupings: order problems found in the files

| finding                                                                  | where                                      | tag |
|--------------------------------------------------------------------------|--------------------------------------------|-----|
| same M42A1 76 mm HE (0.39 kg): fg_minimum_low 3 (kill 3.94) and          | shell/bullet76.us.fg.ammo,                 | [V] |
| fg_minimum 2 (kill 4.92)                                                 | shell/bullet76.us3inch.fg.ammo             |     |
| 100 mm rus fg 2.16 kg in fg 6.5 (kill 8.08) under 105.ger 1.38 kg in     | shell/bullet100.rus.fg.ammo                | [V] |
| fg_medium 6.5 (10.84); 95.eng 1.7 kg fg 6 (7.73) the same                | shell/bullet95.eng.fg.ammo                 |     |
| mortar120.rus.hefg: `("fg_minimum" args 4.0)` then plain                 | reactive/mortar120/mortar120.rus.hefg.ammo | [V] |
| `damage blastwave` 1@12-17 replaces the AT layer; kill 14.05 m from      | :11-14                                     |     |
| 1.58 kg, more than any 120-152 mm shell below fg_heavy                   |                                            |     |
| mortars in fg_medium_v3: same kill radius as fg_medium guns, hard radius | reactive/mortar107, mortar120              | [V] |
| 0.42-0.48 m against 2.5-2.8 m for 105-122 guns of the same or less mass  |                                            |     |
| 8 cm Wurfgranate 0.6 kg (rocket_medium 5) beats every 85-100 mm gun and  | reactive/8cm_wurfgranate.ammo              | [I] |
| every 105-122 mm on MT roof (0.99 m against 0.41/0.86)                   |                                            |     |
| katusha 4.9 kg: MT roof 3.96 m, 152.eng fg_heavy 4.9 kg: 0.98 m          | reactive/katusha.ammo                      | [I] |
| fg minors in the wrong tier: 40_hun (fg 1.9, +47 %), 37_fin (fg 1.8,     | shell/bullet40_hun.fg, bullet37_fin.fg,    | [V] |
| +30 %), 47_ita (fg 2.2); other 37-47 mm are fg_minimum_low               | bullet47_ita.fg                            |     |
| 114_fin 2 kg in fg_heavy 6.5 while 114.eng 1.8 kg is fg_medium 6.8       | shell/bullet114_fin.fg.ammo                | [V] |
| design tables against data: 30 cm table 35/16 but the file has 40/18;    | R:4-36; reactive/30cm_rocket.ammo:16-29,   | [V] |
| M-31 file radii bigger than its row; 28 cm frag 25-35 against the table  | m31.ammo:15-28; S:69-116                   |     |
| 20-30; table 240 mm (34) has no shell, only the off-map strike (16)      |                                            |     |
| bullet75.gerl.fg extra layer 1.5@0-0 is dead                             | shell/bullet75.gerl.fg.ammo                | [V] |
| m61 / mk1 / F1 grenades (about 0.06 kg [I]) kill to 5.9-6.9 m, more than | grenade/01 grenade_ap/*.grenade            | [I] |
| every 20-76 mm gun HE (3.3-5.0 m)                                        |                                            |     |
| nebel42 10.2 kg (15@1-2, kill 13.6) and tulip 5.45 kg (kill 12.9) are    | reactive/nebel42.ammo, tulip.ammo          | [I] |
| under 150 mm fg_heavy 4.3 kg (16.0)                                      |                                            |     |
| bullet290 12 kg (17.1) under 170 mm 7.33 kg (20.7); m31 28.9 kg (20.1)   | shell/bullet290.ammo, reactive/m31.ammo    | [I] |
| under 203 mm 15.4 kg (24.2); nebel.fg 50 kg (30.1) under 280 mm 33.6     | reactive/nebel.fg.ammo                     |     |
| kg (35.8)                                                                |                                            |     |

The full table of every file follows in the appendix.

----------------------------------------------------------------------------------------------------

## 7. Faults, design questions, fine

### 7.1 Faults (against the design's own rules)

| #  | what                                    | where                                   | why wrong                                    | fix (one line)                                 | tag |
|----|-----------------------------------------|-----------------------------------------|----------------------------------------------|------------------------------------------------|-----|
| F1 | plain blastwave replaces the AT layer   | reactive/mortar120/mortar120.rus.hefg   | replace not add (DMG-13); AT gone, kill 14 m | use `damage add blastwave`, or drop the ring   | [V] |
|    |                                         | .ammo:12                                | from 1.58 kg                                 |                                                |     |
| F2 | one shell in two tiers                  | shell/bullet76.us.fg vs                 | same M42A1 0.39 kg, kill 3.94 vs 4.92        | put both on one macro and value                | [V] |
|    |                                         | bullet76.us3inch.fg                     |                                              |                                                |     |
| F3 | 100 mm 2.16 kg / 95 mm 1.7 kg in fg     | shell/bullet100.rus.fg, bullet95*.fg    | heavier than 105 mm 1.38 kg in fg_medium but | move to fg_medium per the S:69-116 lines       | [V] |
|    |                                         |                                         | 25 % smaller kill radius                     |                                                |     |
| F4 | wrong-tier minors                       | shell/bullet40_hun.fg, bullet37_fin.fg, | fg for 0.07-0.23 kg; others of that size are | move to fg_minimum_low                         | [V] |
|    |                                         | bullet47_ita.fg                         | fg_minimum_low (+30..47 %)                   |                                                |     |
| F5 | 114_fin in fg_heavy                     | shell/bullet114_fin.fg.ammo             | 2 kg; 114.eng 1.8 kg is fg_medium; its "apc" | fg_medium 6.8 like 114.eng                     | [V] |
|    |                                         |                                         | ring is dead under the frag ring             |                                                |     |
| F6 | fatigue labels missed                   | set/interaction_entity/tank/safeties/   | 75 mm (4.03) is not >5, 85 tier >7.5 has no  | lower the min_energy steps to the macro values | [V] |
|    |                                         | blast_safety.inc:37-187                 | fg, 128/120 miss >8.5, >14 never for v=14    | (4.0, 5.1, 7.4, 8.2, 13.9, 24)                 |     |
| F7 | dead layers                             | S:267-336 (2v@0-0), S:360-398 (replaced | no effect; adds confusion                    | delete the dead lines                          | [V] |
|    |                                         | v@0-0), bullet75.gerl.fg 1.5@0-0        |                                              |                                                |     |
| F8 | design tables differ from the data      | R:4-36, S:69-116 vs 30cm_rocket:16-29,  | 30 cm 35/16 vs 40/18; m31 radii; 28 cm frag; | update the tables (or the files)               | [V] |
|    |                                         | m31:15-28, 280 file                     | 240 mm row without a shell                   |                                                |     |
| F9 | house comments obsolete                 | properties/construction_generic.inc     | "2-3 hits by 75mm" now one hit (dur 15)      | update the comment or the durability           | [V] |
|    |                                         | 58-116                                  |                                              |                                                |     |

### 7.2 Design questions (the rules do not say; owner decides)

- Should the hard-target radius scale with mass (now steps: fg / fg_medium fixed 3.6 rings)?
- fg_heavy -> fg_maximum: is the 4-5x jump on MT/HT roofs at 8 -> 12.6 kg intended? An option is
  a 0.45v ring that starts smaller, for example 0.2v-0.35v.
- fg_heavy and fg_maximum are 20-27 % over the cube law, and the 60 cm shells are 60-75 % over.
  Is that intended for heavy calibres?
- fg_minimum_low is 15-33 % under. Raise the frag ring to 1.2 like fg_minimum?
- Should mortars keep gun-level hard radii? fg_medium_v3 drops the 3.6 ring; fg_v3 and mortar90
  do the same.
- Rockets (fg_rocket_medium, katusha) get a 1-3 / 2-6 m core and beat guns of the same mass on
  roofs. Is that intended (thin case, more filler per kg)?
- Should the HEAT value come from the HEAT filler mass instead of copying the HE value?
- Should the fg_heavy "anti-apc" ring scale like fg_maximum's, rather than stay fixed at 5.5-6 m?
- Grenades F1 / Mk1 / M61 kill about 2x the cube law. Is that a gameplay choice?
- The 0.1 rings exist for the bleed roll and +20 HP for AI only. Is the player / AI difference
  intended?

### 7.3 Fine

- Every macro resolves; no missing call in 420 files [V scan].
- Every layer falls off monotonically, so there are no energy gaps [I].
- The kill radius order inside each tier follows the value order [I].
- fg, fg_medium, fg_rocket_* and the mortar tiers sit within 15 % of the cube law on average [I].
- The _apcr replace only removes a layer that was dead already [V].

### 7.4 Not verified

- Not run in the game. Every radius is computed from the engine model; shielding, best-ray and
  ground hits are not modelled [T].
- Tank roof and side thicknesses are representative (10/20/30/40 mm), not per unit [I].
- Grenade and charge filler masses are my own estimates [I].
- The perk effect on the 0.99 / 0.79 / 0.59 flat-damage steps is not tested [T].
- Whether a {area 0 0} layer at d=0 (direct hit) does anything (0/0) [T].

----------------------------------------------------------------------------------------------------

## Appendix A. Every file with a blast (220+ groups, same layers on one row)

Sorted by player kill radius. Columns: macro, value, killP, killA, LT roof, MT roof, HT roof, medium
track, BTR body, house (m, "-" = never), files with the real filler kg.
Source: E:\arsenal-tmp\blast\structure\appendix.txt (radii.tsv has one row per file).

```
macro              value   killP  killA  LTtop  MTtop  HTtop  trkM   btr    house  files (kg real filler, [van] = vanilla-only live file)
inline             0.5     -      0.49   -      -      -      -      -      -      ammo/dshk_belt, ammo/m1garand_grenade.wp, bazooka/bazooka.wp, bazooka/m18recoilless.wp
inline             0.25    -      -      -      -      -      -      -      -      shell/bullet20_hun.zenite, shell/bullet20_ita.zenite, shell/bullet20_pol.zenite, shell/bullet25.zenite [van]
inline             0.5     -      3      -      -      -      -      -      -      shell/bullet40_hun.zenite
inline             0.25    -      -      -      -      -      -      -      -      ammo/shotgun [van]
inline             0.4     -      -      -      -      -      -      -      -      shell/bullet20.airplane [van]
inline             0.2     -      -      -      -      -      -      -      -      shell/bullet20.zenite [van]
inline             0.4     -      -      -      -      -      -      -      -      shell/bullet40.zenite [van]
inline             0.8     0.12   0.16   -      -      -      -      -      -      ammo/ptr.fg, shell/bullet20.eng.zenite.fg, shell/bullet20.ger.zenite.fg, shell/bullet20.jap.zenite.fg, shell/bullet20.rus.zenite.fg, shell/bullet20.zenite.fg
inline             0.8     0.12   0.16   -      -      -      -      -      -      shell/bullet25.zenite.fg, shell/bullet28.fg
inline             1.1     0.26   0.3    -      -      -      -      -      -      shell/bullet30.ger.zenite.fg
inline             1.2     0.3    0.34   -      -      -      -      -      -      shell/bullet37.ger.zenite.fg, shell/bullet37.rus.zenite.fg, shell/bullet37.us.zenite.fg, shell/bullet37.zenite.fg
inline             1.2     0.3    0.34   -      -      -      -      -      -      shell/bullet40.us.zenite.fg, shell/bullet40.zenite.fg, shell/bullet40_hun.zenite.fg
ap                 0.18    0.4    0.42   -      -      -      -      -      -      shell/bullet20x105b_hun.ap
ap                 0.22    0.49   0.52   -      -      -      -      -      -      shell/bullet25_fra.ap
ger_apcr           0.27    0.51   0.55   -      -      -      -      -      -      shell/bullet37.ger.apcr
apcr               0.27    0.51   0.55   -      -      -      -      -      -      shell/bullet37_fin.apcr, shell/bullet40_hun.apcr, shell/bullet37.apcr [van], shell/bullet40.apcr [van]
ger                0.24    0.54   0.56   -      -      -      -      -      -      shell/bullet28.apcr
ap                 0.27    0.61   0.64   -      -      -      -      -      -      shell/bullet37.ap, shell/bullet37_fin.ap, shell/bullet37_ita.ap, shell/bullet40_hun.ap, shell/bullet28.ap [van], shell/bullet40.ap [van]
ger                0.27    0.61   0.64   -      -      -      -      -      -      shell/bullet37.ger.ap, shell/bullet37.ger.apcbc
jap                0.27    0.61   0.64   -      -      -      -      -      -      shell/bullet37.jap.aphe
us                 0.27    0.61   0.64   -      -      -      -      -      -      shell/bullet37.us.ap, shell/bullet40.eng.ap, shell/bullet40.eng.apcbc
rus_apcr           0.35    0.67   0.71   -      -      -      -      -      -      shell/bullet45.rus.apcr
apcr               0.35    0.67   0.71   -      -      -      -      -      -      shell/bullet45.apcr [van], shell/bullet47.apcr [van]
ger_apcr           0.4     0.76   0.81   -      -      -      -      -      -      shell/bullet50.ger.apcr, shell/bullet50.gerl.apcr
apcr               0.4     0.76   0.81   -      -      -      -      -      -      shell/bullet50.apcr [van]
rus                0.35    0.79   0.83   -      -      -      -      -      -      shell/bullet45.rus.aphebc
jap                0.35    0.79   0.83   -      -      -      -      -      -      shell/bullet47.jap.aphe
ap                 0.35    0.79   0.83   -      -      -      -      -      -      shell/bullet45.ap [van]
ap                 0.4     0.9    0.94   -      -      -      -      -      -      shell/bullet47_ita.ap, shell/bullet47.ap [van], shell/bullet50.ap [van]
ger                0.4     0.9    0.94   -      -      -      -      -      -      shell/bullet50.ger.apc, shell/bullet50.gerl.apc
jap                0.4     0.9    0.94   -      -      -      -      -      -      shell/bullet57.jap.aphe
rus_apcr           0.5     0.95   1.02   -      -      -      -      -      -      shell/bullet57.rus.apcr
us_apcr            0.5     0.95   1.02   -      -      -      -      -      -      shell/bullet57.us-eng.eng.apcr, shell/bullet57.us-eng.eng.apds
apcr               0.5     0.95   1.02   -      -      -      -      -      -      shell/bullet57.apcr [van]
rus                0.5     1.13   1.18   -      -      -      -      -      -      shell/bullet57.rus.aphebc
us                 0.5     1.13   1.18   -      -      -      -      -      -      shell/bullet57.us-eng.eng.ap, shell/bullet57.us-eng.eng.apc, shell/bullet57.us-eng.eng.apcbc, shell/bullet57.us-eng.us.ap, shell/bullet57.us-eng.us.apcbc
ap                 0.5     1.13   1.18   -      -      -      -      -      -      shell/bullet57.ap [van]
ger_apcr           0.78    1.49   1.59   -      -      -      -      -      -      shell/bullet75.ger.apcr, shell/bullet75.gerp.apcr
apcr               0.78    1.49   1.59   -      -      -      -      -      -      shell/bullet75_hun.apcr, shell/bullet75.apcr [van]
us_apcr            0.8     1.53   1.63   -      -      -      -      -      -      shell/bullet76.eng.apds, shell/bullet76.us.hvap, shell/bullet76.us3inch.hvap, shell/bullet77.eng.apds
rus_apcr           0.8     1.53   1.63   -      -      -      -      -      -      shell/bullet76.rus.apcr
apcr               0.8     1.53   1.63   -      -      -      -      -      -      shell/bullet76.apcr [van], shell/bullet77.apcr [van]
ger_apcr           0.86    1.64   1.76   -      -      -      -      -      -      shell/bullet75.gerl.apcr
rus_apcr           0.86    1.64   1.76   -      -      -      -      -      -      shell/bullet85.rus.apcr
apcr               0.86    1.64   1.76   -      -      -      -      -      -      shell/bullet85.apcr [van]
ger_apcr           0.9     1.72   1.84   -      -      -      -      -      -      shell/bullet88.ger.apcr, shell/bullet88.gerl.apcr
apcr               0.9     1.72   1.84   -      -      -      -      -      -      shell/bullet88.apcr [van], shell/bullet89.apcr [van]
ger                0.78    1.76   1.85   -      -      -      -      -      -      shell/bullet75.ger.apcbc, shell/bullet75.gerp.apcbc, shell/bullet75.gers.apc
jap                0.78    1.76   1.85   -      -      -      -      -      -      shell/bullet75.jap.aphe, shell/bullet75.jap.aphe2, shell/bullet75.japl.aphe, shell/bullet75.japl.aphe2, shell/bullet75.japl.aphe3, shell/bullet75.japs.aphe
us                 0.78    1.76   1.85   -      -      -      -      -      -      shell/bullet75.us.ap, shell/bullet75.us.apcbc, shell/bullet75.us.eng.apcbc
ap                 0.78    1.76   1.85   -      -      -      -      -      -      shell/bullet75_hun.ap, shell/bullet75_ita.ap, shell/bullet75.ap [van]
us                 0.8     1.8    1.89   -      -      -      -      -      -      shell/bullet76.eng.ap, shell/bullet76.eng.apc, shell/bullet76.eng.apcbc, shell/bullet76.us.ap, shell/bullet76.us.apcbc, shell/bullet76.us3inch.ap, shell/bullet76.us3inch.apcbc, shell/bullet77.eng.apcbc
rus                0.8     1.8    1.89   -      -      -      -      -      -      shell/bullet76.rus.br350a, shell/bullet76.rus.br350b, shell/bullet76.rus.br350sp
ap                 0.8     1.8    1.89   -      -      -      -      -      -      shell/bullet76_rus.ap, shell/bullet76_rus.apbc, shell/bullet76.ap [van], shell/bullet77.ap [van]
inline             3       1.8    1.83   1.33   -      -      -      -      0.99   bombing/artillery_explosion.small [van]
us_apcr            0.95    1.81   1.94   -      -      -      -      -      -      shell/bullet90.us.hvap, shell/bullet90.usl.hvap, shell/bullet94.eng.apds
apcr               0.95    1.81   1.94   -      -      -      -      -      -      shell/bullet90.apcr [van], shell/bullet93.apcr [van]
apcr               1       1.91   2.04   -      -      -      -      -      -      shell/bullet95.apcr [van]
ger                0.86    1.94   2.04   -      -      -      -      -      -      shell/bullet75.gerl.apcbc
rus                0.86    1.94   2.04   -      -      -      -      -      -      shell/bullet85.rus.aphe, shell/bullet85.rus.aphebc
ap                 0.86    1.94   2.04   -      -      -      -      -      -      shell/bullet85.ap [van]
us                 0.9     2.03   2.13   -      -      -      -      -      -      shell/bullet88.eng.ap
ger                0.9     2.03   2.13   -      -      -      -      -      -      shell/bullet88.ger.apcbc, shell/bullet88.gerl.apcbc
jap                0.9     2.03   2.13   -      -      -      -      -      -      shell/bullet88.jap.aphe
ap                 0.9     2.03   2.13   -      -      -      -      -      -      shell/bullet88.ap [van], shell/bullet89.ap [van]
apcr               1.1     2.1    2.25   -      -      -      -      -      -      shell/bullet100.apcr [van], shell/bullet105.apcr [van]
us                 0.95    2.14   2.25   -      -      -      -      -      -      shell/bullet90.us.apcbc, shell/bullet90.usl.apcbc
ap                 0.95    2.14   2.25   -      -      -      -      -      -      shell/bullet90_ita.ap, shell/bullet90.ap [van]
inline             1       2.23   2.5    -      -      -      -      -      -      bazooka/rpg_ammo.pattern, bazooka/panzerfaust60 [van]
us                 1       2.26   2.37   -      -      -      -      -      -      shell/bullet94.eng.ap, shell/bullet94.eng.apcbc
ap                 1       2.26   2.37   -      -      -      -      -      -      shell/bullet93.ap [van], shell/bullet95.ap [van]
rus                1.1     2.48   2.61   -      -      -      -      -      -      shell/bullet100.rus.aphe, shell/bullet100.rus.aphebc
ger                1.1     2.48   2.61   -      -      -      -      -      -      shell/bullet105.ger.apc
jap                1.1     2.48   2.61   -      -      -      -      -      -      shell/bullet105.japl.aphe
ap                 1.1     2.48   2.61   -      -      -      -      -      -      shell/bullet100.ap [van], shell/bullet105.ap [van]
inline             1       2.61   2.75   -      -      -      -      -      -      bazooka/piatrocket
apcr               1.37    2.62   2.8    -      -      -      -      -      -      shell/bullet120.apcr [van], shell/bullet122.apcr [van]
apcr               1.4     2.68   2.87   -      -      -      -      -      -      shell/bullet128.apcr [van]
inline             1       2.82   3      -      -      -      -      -      -      ammo/rifle_grenade_at, bazooka/bazooka, bazooka/m18recoilless, bazooka/panzerfaust, bazooka/type_4
inline             1.2     3.01   3.98   -      -      -      -      -      -      grenade/01 grenade_ap/m39 (0.112)
inline             1.5     3.03   3.33   -      -      -      -      -      -      explosive/antipersonnel [van]
rus                1.37    3.09   3.25   -      -      -      -      -      -      shell/bullet122.rusl.aphe, shell/bullet122.rusl.aphebc
ap                 1.37    3.09   3.25   -      -      -      -      -      -      shell/bullet120.ap [van], shell/bullet122.ap [van]
ger                1.4     3.16   3.32   -      -      -      -      -      -      shell/bullet128.ger.apc, shell/bullet128.ger.apcbc
ap                 1.4     3.16   3.32   -      -      -      -      -      -      shell/bullet128.ap [van]
inline             1.2     3.27   3.66   -      -      -      -      -      -      reactive/mortar50/mortar50.eng.fg (0.3), reactive/mortar50/mortar50.fg, reactive/mortar50/mortar50.ger.fg (0.1), reactive/mortar60/mortar60.fg
fg_minimum_low     1.8     3.27   3.71   -      -      -      -      -      -      shell/bullet37.fg, shell/bullet37.ger.fg (0.075), shell/bullet37.jap.fg, shell/bullet37.us.fg (0.039)
fg_minimum_low     1.9     3.32   3.77   -      -      -      -      -      -      shell/bullet40.fg (0.074)
inline             1.3     3.36   4.5    -      -      -      -      -      -      grenade/01 grenade_ap/breda35, grenade/01 grenade_ap/hungarian_36m, grenade/01 grenade_ap/hungarian_42m, grenade/01 grenade_ap/oto_mod35
inline             1.3     3.36   4.33   -      -      -      -      -      -      grenade/01 grenade_ap/m24 (0.165)
fg_minimum_low     2       3.38   3.84   -      -      -      -      -      -      shell/bullet45.fg, shell/bullet45.rus.fg (0.1)
ap                 1.5     3.39   3.56   -      -      -      -      -      -      shell/bullet150.ap [van]
fg_minimum_low     2.1     3.44   3.9    -      -      -      -      -      -      shell/bullet47.fg, shell/bullet47.jap.fg (0.18)
rus                1.53    3.46   3.63   -      -      -      -      -      -      shell/bullet152.rus.ap, shell/bullet152.rusl.aphebc
fg_minimum_low     2.2     3.49   3.96   -      -      -      -      -      -      shell/bullet50.fg, shell/bullet50.ger.fg (0.166), shell/bullet50.gerl.fg (0.166)
fg_minimum_low     2.4     3.6    4.09   -      -      -      -      -      -      shell/bullet57.fg, shell/bullet57.jap.fg (0.25), shell/bullet57.rus.fg (0.2), shell/bullet57.us-eng.eng.fg (0.22), shell/bullet57.us-eng.us.fg (0.17)
inline             5       3.76   3.8    3.2    -      -      2.2    2.4    2.8    bombing/outburst_small_nc [van]
inline             1       3.82   4      -      -      -      -      -      -      ammo/brixia45.fg, ammo/k98_grenade.ap, ammo/k98_grenade.ap2, ammo/k98_grenade.ap3, ammo/m1garand_grenade.ap, bazooka/panzershreck
fg_minimum_low     3       3.94   4.48   0.11   -      -      -      -      -      shell/bullet76.us.fg (0.39)
inline             50      3.98   3.98   3.94   3.82   3.64   3.86   3.88   3.91   explosive/dynamite_clockwork [van]
inline             1.2     4.02   4.5    -      -      -      -      -      -      bombing/mortar_explosion_60, reactive/mortar60/mortar60.us.fg (0.15)
fg                 0.8     4.07   4.44   1.72   -      -      -      1.61   1.74   shell/bullet20x105b_hun.fg
fg                 0.9     4.14   4.52   1.72   -      -      -      1.61   1.74   shell/bullet25_fra.fg
inline             1       4.23   4.5    -      -      -      -      -      -      ammo/k98_grenade.fg, reactive/(broken)brixia45.fg, reactive/5cm_grenade.fg (0.25), reactive/5cm_grenade_brixia.fg
inline             6.1     4.23   4.5    0.5    0.5    -      0.5    0.5    0.5    explosive/antitank [van]
inline             1       4.46   5      -      -      -      -      -      -      missile/missile_ammo.pattern
heat_dmg           2.4     4.46   4.68   0.11   -      -      -      -      0.12   shell/bullet57.jap.heat (0.303)
inline             1.5     4.52   4.75   -      -      -      -      -      -      explosive/s_mine.antipersonnel
inline             1       4.53   5.1    -      -      -      -      -      -      grenade/01 grenade_ap/type99
inline             1       4.58   5.2    -      -      -      -      -      -      grenade/grenade_ap.pattern
inline             1       4.73   5      -      -      -      -      -      -      ammo/dummy_grenade
inline             1       4.73   5.3    -      -      -      -      -      -      grenade/01 grenade_ap/type97 (0.065)
fg                 1.8     4.78   5.21   1.72   -      -      -      1.61   1.74   shell/bullet37_fin.fg (0.095), shell/bullet37_ita.fg
inline             2       4.82   5      1.99   -      -      -      -      -      bombing/mortar_explosion, reactive/mortar.fg [van]
fg                 1.9     4.85   5.29   1.72   -      -      -      1.61   1.74   shell/bullet40_hun.fg (0.068)
fg_minimum         2       4.92   5.36   0.11   -      -      -      -      0.12   shell/bullet76.us3inch.fg (0.39)
inline             1       4.93   5.25   -      -      -      -      -      -      bazooka/m18recoilless.fg (0.27)
inline             2       4.96   5.3    2.5    -      -      -      -      -      reactive/mortar76/mortar76.fg
inline             1.2     5.01   5.16   -      -      -      -      -      -      shell/bullet37.ger.heat (2.42), shell/bullet40_hun.zenite.heat, shell/bullet50.gerl.heat
fg                 2.2     5.06   5.52   1.72   -      -      -      1.61   1.74   shell/bullet47_ita.fg (0.23)
heat_dmg           3.5     5.12   5.38   0.14   -      -      -      0.12   0.14   shell/bullet75.ger.heatb (0.894), shell/bullet75.ger.heatc (0.536), shell/bullet75.gerlg.heat, shell/bullet75.gerlg.heata, shell/bullet75.gerlg.heatb, shell/bullet75.gerlg.heatc, shell/bullet75.gerp.heatb, shell/bullet75.gerp.heatc, shell/bullet75.gers.heat, shell/bullet75.gers.heata, shell/bullet75.gers.heatb, shell/bullet75.gers.heatc, shell/bullet75.japs.heat, shell/bullet75.usm8.heat (0.4788), shell/bullet76.rus.heat (0.699)
inline             20      5.23   5.5    0.39   0.39   0.39   0.39   0.39   0.39   grenade/kasapanos_4kg (4)
inline             2       5.32   5.5    2.5    -      -      -      -      -      reactive/mortar81/mortar81.fg
inline             4       5.52   5.75   1.99   -      -      -      0.59   0.67   grenade/02 grenade_at/hohlladung
fg_minimum         2.9     5.55   6.05   0.14   -      -      -      0.11   0.14   reactive/mortar81/mortar82.rus.fg (0.41)
fg_minimum         3       5.62   6.13   0.14   -      -      -      0.11   0.14   shell/bullet76.eng.fg (0.48), shell/bullet77.eng.fg
fg_minimum         3.1     5.69   6.21   0.14   -      -      -      0.12   0.14   reactive/mortar81/mortar81.eng.fg (0.55)
fg_minimum         3.2     5.76   6.28   0.14   -      -      -      0.12   0.15   shell/bullet75.gerl.fg (0.546)
fg_minimum         3.25    5.8    6.32   0.14   -      -      -      0.12   0.15   reactive/mortar81/mortar81.us.fg.light (0.55)
fg_minimum         3.3     5.83   6.36   0.14   -      -      -      0.12   0.15   reactive/mortar81/mortar81.ger.fg (0.503)
inline             1.1     5.92   6.2    -      -      -      -      -      -      ammo/m1garand_grenade.fg
inline             1.1     5.92   6.52   -      -      -      -      -      -      grenade/01 grenade_ap/m61 (0.057)
inline             50      5.95   6      5.84   5.52   5.04   5.64   5.68   5.76   explosive/mine_antitank_jap [van]
fg_minimum         3.5     5.97   6.51   0.15   -      -      -      0.13   0.15   reactive/bm8 (0.64), shell/bullet75.fg, shell/bullet75.ger.fg (0.619), shell/bullet75.gerlg.fg, shell/bullet75.gerp.fg, shell/bullet75.gers.fg, shell/bullet75.jap.fg (0.81), shell/bullet75.japl.fg (0.49), shell/bullet75.japs.fg (0.81), shell/bullet75.us.fg.art (0.676), shell/bullet75.usm8.fg.art (0.676)
fg                 3.5     5.97   6.51   1.72   -      -      0.41   1.61   1.74   shell/bullet75_hun.fg (0.68), shell/bullet75_ita.fg
inline             1.2     6.03   6.33   -      -      -      -      -      -      reactive/mortar120/mortar120.rus.inc
inline             1.1     6.12   6.4    -      -      -      -      -      -      grenade/01 grenade_ap/f1 (0.06)
fg_minimum         3.8     6.18   6.74   0.15   -      -      -      0.13   0.15   shell/bullet76.engs.fg, shell/bullet76.rus.fg.art (0.621), shell/bullet77.fg
fg                 3.8     6.18   6.74   1.72   -      -      0.41   1.61   1.74   shell/bullet76_rus.fg (0.621), shell/bullet76.fg [van]
inline             5       6.23   6.5    1.99   -      -      0.21   0.31   0.35   grenade/02 grenade_at/breda42at, grenade/02 grenade_at/kasapanos, grenade/02 grenade_at/n73at, grenade/02 grenade_at/pwm1, grenade/02 grenade_at/rpg40, grenade/02 grenade_at/rpg43, grenade/02 grenade_at/type99at, grenade/grenade_at.pattern, grenade/kasapanos_2kg, grenade/02 grenade_at/type3at_a [van]
inline             1       6.23   6.5    -      -      -      -      -      -      shell/bullet150.jap.wp, shell/bullet155.us.wp
heat_dmg           5.5     6.33   6.65   0.16   -      -      0.11   0.14   0.16   shell/bullet88.ger.heat (1.43), shell/bullet88.gerl.heat (1.43)
heat_dmg           6       6.63   6.96   0.16   0.1    -      0.12   0.15   0.17   shell/bullet95.eng.heat (2)
fg                 4.5     6.68   7.28   1.72   -      -      0.43   1.61   1.74   shell/bullet85.fg, shell/bullet85.rus.fg (0.78)
inline             11      6.83   6.86   6.45   5.36   -      5.77   5.9    6.18   bombing/air_bomb.small [van], bombing/air_bomb.stuff [van]
inline             1.1     6.85   7.18   -      -      -      -      -      -      ammo/rifle_grenade
inline             1.1     6.85   7.54   -      -      -      -      -      -      grenade/01 grenade_ap/mk1 (0.057)
heat_dmg           6.5     6.93   7.28   0.16   0.1    -      0.13   0.15   0.17   shell/bullet105.ger.heat (2.359), shell/bullet105.jap.heat (2), shell/bullet105.us.heat (1.768), shell/bullet105_hun.heat (2.3)
fg                 5.2     7.17   7.82   1.72   -      -      0.43   1.61   1.74   shell/bullet90_ita.fg (0.896)
fg                 5.3     7.24   7.89   1.72   0.4    -      0.44   1.61   1.74   shell/bullet88.eng.fg (0.825)
fg                 5.5     7.38   8.05   1.72   0.4    -      0.44   1.61   1.74   shell/bullet88.fg, shell/bullet88.ger.fg (0.825), shell/bullet88.jap.fg (0.9)
heat_dmg           7.3     7.42   7.79   0.17   0.11   -      0.13   0.16   0.17   shell/bullet120.jap.heat (2.4)
fg_v3              5.7     7.52   8.2    0.46   0.4    -      0.43   0.45   0.47   reactive/mortar90/mortar90.fg (1)
heat_dmg           7.5     7.54   7.91   0.17   0.12   -      0.14   0.16   0.17   shell/bullet122.rus.heat (1.682)
fg                 5.8     7.59   8.28   1.72   0.41   -      0.44   1.61   1.74   shell/bullet88.gerl.fg (0.928), shell/bullet90.fg, shell/bullet90.us.fg (0.925), shell/bullet90.usl.fg (0.925), shell/bullet93.fg, shell/bullet94.eng.fg (0.9)
fg                 6       7.73   8.43   4.37   0.41   -      0.44   4.12   4.43   shell/bullet95.eng.fg (1.7), shell/bullet95.fg
inline             15      7.76   7.8    7.2    5.6    3.2    6.2    6.4    6.8    missile/buzoganyveto215
inline             1       8      8      -      -      -      -      -      -      bazooka/boom
fg                 6.5     8.08   8.81   4.39   0.41   -      0.45   4.15   4.45   shell/bullet100.rus.fg (2.16), shell/bullet100.fg [van]
inline             4       8.11   8.25   6      -      -      -      3      4.5    bazooka/uber_bazooka [van]
inline             5       8.23   8.8    4      -      -      0.43   0.63   0.7    grenade/02 grenade_at/rg42x3
fg_rocket_medium   5       8.54   9.33   2.33   0.99   -      1.49   2.06   2.4    reactive/8cm_wurfgranate (0.6)
inline             2       9.11   9.25   7      -      -      -      -      -      reactive/mortar120/mortar120.fg, reactive/mortar120/mortar120.wgr42
fg_minimum+        6.2     9.24   9.87   0.32   0.26   -      0.28   0.31   0.32   reactive/mortar81/mortar81.us.fg.heavy (1.95)
fg_rocket_medium   5.9     9.31   10.17  2.43   1.3    -      1.72   2.2    2.49   reactive/calliope (2.31)
inline             16      9.64   10     1.43   1.31   1.12   1.35   1.37   1.4    grenade/02 grenade_at/type3at [van]
inline             14      9.74   9.78   9.14   7.42   4.85   8.07   8.28   8.71   bombing/outburst_nc [van]
inline             20      9.87   10.5   6.7    6.1    5.2    6.32   6.4    6.55   bombing/air_bomb_il2 [van]
fg_medium          6       10.36  10.92  4.33   0.82   -      0.89   4.16   4.5    shell/bullet89.fg
inline             10      10.42  10.66  1.79   1.39   -      1.54   1.74   1.84   reactive/panzerwerfer42, reactive/nebel41 [van]
fg_medium          6.5     10.84  11.42  4.42   0.83   -      0.9    4.28   4.57   shell/bullet105.ger.fg (1.38), shell/bullet105.jap.fg (2.3), shell/bullet105.japl.fg (2.3), shell/bullet105.us.fg (2.09), shell/bullet105_hun.fg (1.474), shell/bullet105.fg [van]
fg_heavy           6.5     10.84  11.42  1.38   0.15   -      0.61   1.63   1.63   shell/bullet114_fin.fg (2)
inline             5       11.05  12     4      -      -      0.43   0.63   0.7    grenade/02 grenade_at/m24x5
fg_rocket_medium   8       11.1   12.13  2.58   1.74   -      2.06   2.41   2.62   reactive/lm_ammo (3.18)
fg_medium_v3       6.8     11.12  11.72  0.47   0.42   -      0.44   0.46   0.48   reactive/mortar120/mortar120.ger.fg (2.789)
fg_medium          6.8     11.12  11.72  2.72   0.84   -      0.9    2.65   2.79   shell/bullet114.eng.fg (1.8)
fg_medium          7       11.31  11.92  4.41   0.85   -      0.91   4.26   4.55   shell/bullet120.fg [van]
fg_medium          7       11.31  11.92  4.42   0.85   -      0.91   4.28   4.57   shell/bullet122.fg [van]
heat_dmg           14      11.46  12.03  0.18   0.15   0.11   0.16   0.17   0.18   shell/bullet152.rusl.heat
fg_medium          7.2     11.5   12.11  4.44   0.85   -      2.5    4.3    4.58   shell/bullet128.ger.fg (3.083)
fg_medium          7.3     11.59  12.21  4.42   0.85   -      0.91   4.28   4.57   shell/bullet120.jap.fg (3.83)
inline             15      11.72  11.76  11.06  9.2    6.4    9.9    10.13  10.6   bombing/artillery_explosion [van], bombing/artillery_explosion_flaer [van]
fg_medium_v3       7.5     11.78  12.41  0.47   0.43   -      0.44   0.47   0.48   reactive/mortar107/mortar107.us.fg (3.64)
fg_medium          7.5     11.78  12.41  4.42   0.86   -      0.91   4.28   4.57   shell/bullet122.rus.fg (4.048), shell/bullet122.rusl.fg (3.605)
fg_medium          7.5     11.78  12.41  4.44   0.86   -      2.5    4.3    4.58   shell/bullet128.fg [van]
fg_medium_v3       7.7     11.97  12.61  0.47   0.43   -      0.44   0.47   0.48   reactive/mortar120/mortar120.rus.fg (2.789)
inline             20      12.05  12.5   4.8    4.4    3.8    4.55   4.6    4.7    explosive/dynamite
inline             20      12.05  12.5   5.8    5.4    4.8    5.55   5.6    5.7    grenade/01 grenade_ap/satchel
fg_rocket_medium   6.5     12.05  14.92  2.48   1.46   -      1.84   2.28   2.53   reactive/nebel41.fg (2.5)
fg_medium_v2       7.9     12.16  12.81  0.95   0.86   -      0.9    0.94   0.96   reactive/mortar150.fg (4.07)
fg_medium_v3       8.1     12.34  13.01  0.47   0.43   -      0.45   0.47   0.48   reactive/mortar107/mortar107.eng.fg (3.64)
inline             9       12.85  13.33  2.16   1.49   -      1.74   2.08   2.25   reactive/tulip (5.45)
inline             15      13.64  14     1.86   1.59   1.19   1.69   1.83   1.89   reactive/nebel42 (10.17)
heat_dmg           18      13.87  14.56  0.18   0.16   0.13   0.17   0.18   0.18   shell/bullet150.gers.heat
fg_minimum         4       14.05  14.5   -      -      -      -      -      -      reactive/mortar120/mortar120.rus.hefg (1.58)
fg_rocket_heavy    11.8    14.33  15.4   5.32   3.96   -      4.47   5.05   5.38   reactive/katusha (4.9)
inline             16      14.46  15     11.37  10.12  8.25   10.59  10.75  11.06  shell/bullet210_ita (15.7), shell/bullet305 [van]
inline             25      14.83  14.86  14.44  13.32  11.64  13.74  13.88  14.16  bombing/air_bomb [van]
inline             25      15.05  15.5   7.48   6.45   4.9    6.83   7.27   7.53   reactive/nebel.incendiary
fg_heavy           11.8    15.83  16.68  5.57   0.98   -      1.23   1.79   5.68   shell/bullet152.eng.fg (4.9)
fg_heavy           11.9    15.93  16.78  5.57   0.99   -      1.24   1.79   5.68   shell/bullet150.jap.fg (5)
fg_heavy           12      16.02  16.88  5.58   0.99   0      1.24   1.79   5.68   shell/bullet150.ger.fg (4.29)
inline             30      17.05  17.5   7.66   7      6      7.25   7.33   7.5    explosive/dynamite_ladung (3)
inline             25      17.05  17.5   11     9      1.63   9.75   10     10.5   shell/bullet290 (12)
inline             25      17.64  17.99  12     2.78   2.06   2.96   3.32   3.35   reactive/arl [van]
fg_heavy           14      17.91  18.87  5.64   1.14   0.28   1.35   5.55   5.73   shell/bullet149_ita.fg (6.327), shell/bullet150.fg, shell/bullet152.rus.fg (6.95), shell/bullet152.rusd.fg, shell/bullet152.rusl.fg (6.25), shell/bullet155.fg, shell/bullet155.us.fg (6.86), shell/bullet155_fra.fg (6.6), shell/bullet152.fg [van]
inline             16      19.63  19.99  12.37  11.12  9.25   11.59  12.21  12.53  bombing/artillery_explosion_240
inline             23      20.08  21.66  11.2   9.6    6.04   10.2   10.88  11.28  reactive/m31 (28.9)
fg_heavy           17      20.73  21.85  5.7    1.29   0.58   1.47   5.63   5.77   shell/bullet170.ger.fg (7.33)
fg_maximum         21      21.63  22.61  9.61   7.83   1.42   8.5    9.38   9.83   shell/bullet183 (12.64)
fg_heavy           18      21.68  22.84  5.72   1.33   0.66   1.59   5.65   5.79   shell/bullet150.gers.fg (8.28)
inline             20      22.42  22.66  18.66  3.4    2.8    3.55   3.88   16     reactive/swg41 [van]
inline             25      23.95  25.41  11.68  10.05  7.6    10.66  11.35  11.76  reactive/20cm_rocket (16.2)
fg_maximum         24.1    24.21  25.31  11.16  9.38   1.56   10.05  10.93  11.38  shell/bullet203 (15.36)
fg_maximum         26      25.79  26.96  12.11  10.33  1.63   11     11.88  12.33  shell/bullet203.us (16.66)
fg_maximum         28      27.45  28.7   13.11  11.33  8.66   12     12.88  13.33  shell/bullet210 (17.35)
inline             90      29.99  29.99  29.99  15     15     15     29.99  29.99  shell/bullet600 [van]
inline             40      30.08  31.66  14.22  12.66  10.33  13.25  13.91  14.3   reactive/nebel.fg (50)
inline             30      31.06  32.33  19.33  17.99  16     18.49  19.16  19.49  reactive/goliath (100)
inline             40      31.08  32.66  16.22  14.66  12.33  15.25  15.91  16.3   reactive/30cm_rocket
inline             15      31.99  31.99  22.33  20.99  18.99  21.49  22.16  22.49  bombing/artillery_explosion_mega
fg_maximum         38      35.77  37.4   18.11  16.33  13.66  17     17.88  18.33  shell/bullet280.f674k (33.6)
fg_maximum         42      39.1   40.88  20.11  18.33  15.66  18.99  19.88  20.33  shell/bullet280.f674 (58.7)
inline             50      54.1   56     24.04  22.14  19.28  22.85  23.8   24.28  reactive/sturmtiger (125)
inline             60      79.09  80.99  29.19  27.59  25.19  28.19  28.99  29.39  shell/bullet600.60cm_light (220)
inline             65      94.09  95.99  37.19  35.59  33.19  36.19  36.99  37.39  shell/bullet600.60cm_heavy (289)
```

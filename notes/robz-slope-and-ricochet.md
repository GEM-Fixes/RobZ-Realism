# RobZ Realism: slope and ricochet

Owner, 2026-12-04: "Fix the auto ricochet angles to be more realistic?"
Owner, 2026-12-04 (scope change): "leave the slope table alone for now"

Built: the ricochet side (bounce chance, bounce direction, speed and penetration kept after a bounce).
NOT built, proposal only: the slope table (OvermatchDamping), section 4.
Open items: notes/robz-open-items.md N-182. Records: E:\arsenal-tmp\wave23\ricochet\ (survey.md, ricochet.records.md).
Tags: [V] read in engine code or data, [I] inferred, [H] historical source, [T] needs a game test.
Nothing in this note has run in the game.

## 1. How the engine decides (AS64 code, C:\dev\as64\src)

1. Slope test first, no dice: effective thickness
   eff = ((1/cos(obliquity) - 1) x clamp(thickness / calibre x OvermatchDamping(obliquity), 0.2, 1.0) + 1) x thickness.
   Pass if penetration >= eff. (eBullet.cpp:843-866, eGameEntityArmor.cpp:280-288) [V]
   - obliquity = angle from the plate normal (0 = square on). The engine never goes above line of sight (t / cos).
   - 0.2 and 1.0 are console variables (g_bulletOvermatchMin / Max), not mod data. [V]
2. Only a shot that FAILED can bounce. There is no ricochet roll before the test. (eBullet.cpp:560-632, 913-916) [V]
3. Bounce chance: material table, keyed by the GRAZING angle = 90 - obliquity (0 = skims the plate). Past the last
   point of the table, or a roll above the chance: no bounce, the shell ends on the plate. [V]
4. Bounce direction: material {angle in out}, out = grazing angle the shell leaves at; out above in is capped at in
   (limits KEY-04); no table = leaves along the surface. Near square-on hits (obliquity under 37 deg) scatter. [V]
5. Speed after a bounce: (0.9 - 0.2 x sin(grazing)) x material velocityDumping. [V]
6. Penetration kept after a bounce: gun RicochetEnergyDamping(grazing) if the gun or the ammo block has one, else the
   speed figure of step 5 (machine guns, rifles, autocannons). [V]
7. Per ammo: OvermatchDamping and RicochetEnergyDamping can be set per ammo ({parameters "tag"} blocks). A block must
   come AFTER the default line, or the default copies over it. (eStuffWeapon.cpp:253-295) [V]
8. No bounce at all: guns with DisableRicochet, ammo tagged fg (HE) or no_ricochet (HEAT, smoke, WP). [V]
9. Ground: the terrain material picks the table: ground, grass, mud, puddle = "ground"; road, country road, rock, ice,
   bridges = "rock"; sand, snow, swamp = "sand"; water types = "water" (vanilla terrains.set). A round crossing a
   water surface never bounces off it (it goes on hidden). [V]

## 2. Real behaviour [H]

| shell | slope effect | glances off a plate it cannot pierce |
|---|---|---|
| plain AP | a little better than capped up to about 45 deg | above about 60-65 deg obliquity |
| APC / APCBC | above line of sight from 30 deg, rises with T/D | above about 65-70 deg |
| APCR / HVAP / APDS | worst on slope (60 deg about 3.3 x at T/D 1) | above about 55-60 deg, core shatters |
| overmatching shot | T/D under about 0.5: falls toward line of sight | critical angle rises toward 70-80 deg |
| HEAT | line of sight only | fuze or nose fails at grazing hits |
| HE | bursts on the plate | - |
| small-arms AP | strong slope effect | above about 45-55 deg |

Ground and water: shells and bullets ricochet off firm ground at angles of fall under about 10-15 deg, rarely to
20 deg; on soft ground less; water critical angle about 6-8 deg; hard surfaces (concrete, rock, roads) skip rounds
up to about 20-30 deg, leaving flatter than they came in; soft ground throws them out steeper.

Sources:
- Bird and Livingston, WWII Ballistics: Armor and Gunnery (2001): slope effect = a x (T/D)^b by angle and shell type;
  shatter and ricochet of AP, APC, APCBC, APCR and APDS. The table itself could not be fetched; the curve here is
  fitted to figures quoted from it: APCBC 30 deg T/D 1 = 1.27, AP 1.22; AP(BC) 60 deg T/D 1.01 = 2.69; b(60) about
  0.245; uncapped AP not 4.0 before about 68 deg [H approx].
- US and British firing trials as quoted there; US First Army Panther firings, Isigny, 1944 (failed 76 mm shots on the
  55 deg glacis mostly glanced off).
- DTIC AD0310022, Ballistic Summary Part I: limit velocity against plate thickness and obliquity (1946).
- US Army FM 6-40, Field Artillery Cannon Gunnery: ricochet fire needs a flat angle of fall and firm ground.
- Haag, Shooting Incident Reconstruction: critical angles of bullets on water, soil and hard surfaces.
- War Thunder figures looked at last, reference only, not used.

## 3. Built tables (2026-12-04)

### Steel bounce chance (set/material.set "steel"), grazing angle in deg

| grazing | obliquity | before | after | kept before | kept after | kept APCR etc |
|---|---|---|---|---|---|---|
|  5 | 85 | 1.00 | 1.00 | 0.95 | 0.78 | 0.40 |
| 10 | 80 | 1.00 | 1.00 | 0.90 | 0.65 | 0.30 |
| 15 | 75 | 1.00 | 1.00 | 0.85 | 0.57 | 0.22 |
| 20 | 70 | 0.93 | 0.97 | 0.80 | 0.50 | 0.15 |
| 25 | 65 | 0.87 | 0.90 | 0.78 | 0.42 | 0.11 |
| 30 | 60 | 0.80 | 0.75 | 0.75 | 0.35 | 0.08 |
| 35 | 55 | 0.72 | 0.55 | 0.63 | 0.28 | 0.06 |
| 40 | 50 | 0.63 | 0.35 | 0.52 | 0.22 | 0.04 |
| 45 | 45 | 0.55 | 0.20 | 0.40 | 0.15 | 0.02 |
| 50 | 40 | 0.40 | 0.12 | 0.27 | 0.12 | 0.01 |
| 60 | 30 | 0.10 | 0.05 | 0.00 | 0.05 | 0.00 |
| 70 | 20 | 0.03 | 0.02 | 0.00 | 0.02 | 0.00 |
| 80 | 10 | 0.00 | 0.00 | 0.00 | 0.00 | 0.00 |

Steel bounce direction (angle 1-1, 10-5, 30-15, 45-30, 90-90), velocityDumping 0.6 and gravityScale 1.2: unchanged.
Penetration kept: gun.pattern, gun2.pattern, gun_art.pattern, gun2_art.pattern default RicochetEnergyDamping
0 0.9, 10 0.65, 20 0.5, 30 0.35, 45 0.15, 60 0.05, 75 0, 90 0 (was 0 1, 20 0.8, 30 0.75, 45 0.4, 60 0) [I: speed kept
to the power 1.4 times a yaw loss]; new blocks "apcr", "hvap", "apds" after it: 0 0.5, 10 0.3, 20 0.15, 30 0.08,
45 0.02, 60 0, 90 0 [I].

### Other materials, bounce chance by grazing angle

| material | before | after |
|---|---|---|
| concrete | 0 1, 15 .8, 30 .5, 45 .2, 60 0 | 0 1, 10 .9, 15 .75, 20 .55, 30 .25, 40 .08, 50 0, 90 0 |
| rock | 0 1, 15 .6, 30 .3, 45 .1, 60 .05, 75 0 | as concrete |
| ice | 0 1, 3 .4, 5 .3, 7 .2, 10 .15, 30 .1, 45 .04, 50 0 | 0 1, 5 .9, 10 .75, 15 .55, 20 .35, 30 .1, 40 0, 90 0 |
| ground | 0 1, 3 .7, 5 .5, 7 .3, 10 .15, 30 .13, 45 .1, 60 .05 | 0 1, 3 .9, 5 .8, 8 .6, 10 .45, 12 .3, 15 .15, |
| | | 20 .05, 25 0, 90 0 |
| water | 0 1, 3 .9, 5 .8, 7 .65, 10 .35, 15 .1, 30 .05, 45 0 | 0 1, 3 .95, 5 .8, 7 .5, 9 .2, 12 .05, 15 0, 90 0 |
| water | velocityDumping 0.2 | 0.5 [I] |
| wood | 0 1, 5 .5, 45 .2, 90 0 | 0 1, 5 .6, 10 .35, 20 .1, 30 .03, 45 0, 90 0 |
| sand | none (never bounced) | 0 1, 3 .6, 6 .3, 10 .1, 15 0, 90 0; angle out = in; |
| | | velocityDumping 0.3, gravityScale 2 |

Unchanged: steelball, glass, straw, flesh, fabric, misc; velocityDumping of steel, concrete, wood, ice, rock, ground;
the heavy guns 122mm_a19s, 128mm_l61, 128mm_pak44 keep their own RicochetEnergyDamping (0 1, 15 .9, 30 .8, 45 .5,
60 .2, 75 0), set at their default level, so it also covers their ammo blocks.

### Check plates: failed shots (level shot; grazing = 90 - plate obliquity)

| plate, shot                               | grazing | bounce chance before -> after | kept before -> after |
|-------------------------------------------|---------|-------------------------------|----------------------|
| T-34 glacis 60 deg, 50 mm Pak 38 APC      | 30      | 0.80 -> 0.75                  | 0.75 -> 0.35         |
| Panther glacis 55 deg, 76 mm M1 APCBC     | 35      | 0.72 -> 0.55                  | 0.63 -> 0.28         |
| Panther glacis 55 deg, 85 mm BR-365K      | 35      | 0.72 -> 0.55                  | 0.63 -> 0.28         |
| Sherman glacis 56 deg, a failed shot      | 34      | 0.73 -> 0.59                  | 0.66 -> 0.30         |
| Panther glacis 55 deg, a failed APCR      | 35      | 0.72 -> 0.55                  | 0.63 -> 0.06         |
| KV-1 front 30 deg, 50 mm Pak 38 APC       | 60      | 0.10 -> 0.05                  | 0.00 -> 0.05         |
| Pz IV H glacis 10 deg, 76 mm BR-350B      | 80      | 0.00 -> 0.00                  | -                    |

Pass or fail of every shot is unchanged (the slope rule was not touched). A shot that fails now more often ends on
the plate between 40 and 55 deg obliquity, and a bounced shot hits the next plate (turret ring, hull roof, a tank
behind) far weaker.

## 4. Slope rule: comparison and proposal (NOT BUILT, owner: "leave the slope table alone for now")

Effective thickness multiplier, engine today (OvermatchDamping 0 1, 30 1.1, 55 1.15, 60 1.45, 70 4, 90 6) against
the real curve [H approx]:

| angle | T/D | LOS  | engine | APCBC | AP   | APCR | engine vs APCBC |
|-------|-----|------|--------|-------|------|------|-----------------|
| 30    | 0.5 | 1.15 | 1.09   | 1.20  | 1.17 | 1.25 | -10 %           |
| 30    | 1.0 | 1.15 | 1.15   | 1.25  | 1.22 | 1.30 | -8 %            |
| 30    | 1.5 | 1.15 | 1.15   | 1.28  | 1.25 | 1.33 | -10 %           |
| 45    | 0.5 | 1.41 | 1.23   | 1.55  | 1.49 | 1.75 | -20 %           |
| 45    | 1.0 | 1.41 | 1.41   | 1.68  | 1.62 | 1.90 | -16 %           |
| 45    | 1.5 | 1.41 | 1.41   | 1.76  | 1.70 | 1.99 | -20 %           |
| 55    | 0.5 | 1.74 | 1.43   | 1.92  | 1.87 | 2.35 | -25 %           |
| 55    | 1.0 | 1.74 | 1.74   | 2.20  | 2.15 | 2.70 | -21 %           |
| 55    | 1.5 | 1.74 | 1.74   | 2.39  | 2.33 | 2.93 | -27 %           |
| 60    | 0.5 | 2.00 | 1.72   | 2.27  | 2.24 | 2.78 | -24 %           |
| 60    | 1.0 | 2.00 | 2.00   | 2.69  | 2.65 | 3.30 | -26 %           |
| 60    | 1.5 | 2.00 | 2.00   | 2.97  | 2.93 | 3.64 | -33 %           |
| 65    | 0.5 | 2.37 | 2.37   | 2.76  | 2.80 | 3.54 | -14 %           |
| 65    | 1.0 | 2.37 | 2.37   | 3.35  | 3.40 | 4.30 | -29 %           |
| 65    | 1.5 | 2.37 | 2.37   | 3.75  | 3.81 | 4.82 | -37 %           |
| 70    | 0.5 | 2.92 | 2.92   | 3.57  | 3.74 | 4.71 | -18 %           |
| 70    | 1.0 | 2.92 | 2.92   | 4.40  | 4.60 | 5.80 | -34 %           |
| 70    | 1.5 | 2.92 | 2.92   | 4.97  | 5.19 | 6.55 | -41 %           |

The review finding "sloped plate undervalued by 20-35 %" holds at 45-65 deg. The jump at 60-70 deg in
OvermatchDamping only brings thin plates up to line of sight; it does not make shots bounce by itself.

Check plates (penetration = mod table at100, mm):

| plate                 | shot                     | T/D  | engine eff | real eff | pen | engine | real |
|-----------------------|--------------------------|------|------------|----------|-----|--------|------|
| T-34 glacis 45 @ 60   | 50 Pak 38 APC            | 0.90 | 90         | 118      | 79  | fail   | fail |
| T-34 glacis 45 @ 60   | 50 Pak 38 APCR           | 0.90 | 90         | 145      | 108 | pass   | fail |
| T-34 glacis 45 @ 60   | 75 KwK 40 L/48 APC       | 0.60 | 84         | 107      | 123 | pass   | pass |
| T-34 glacis 45 @ 60   | 75 KwK 40 L/48 APCR      | 0.60 | 84         | 131      | 154 | pass   | pass |
| Panther glacis 80 @ 55| 76 M1 APCBC              | 1.05 | 139        | 178      | 115 | fail   | fail |
| Panther glacis 80 @ 55| 76 M1 HVAP (208, see N-182) | 1.05 | 139     | 218      | 208 | pass   | fail |
| Panther glacis 80 @ 55| 85 D-5T BR-365K          | 0.94 | 139        | 174      | 123 | fail   | fail |
| Panther glacis 80 @ 55| 85 D-5T APCR             | 0.94 | 139        | 213      | 145 | pass   | fail |
| Sherman glacis 51 @ 56| 75 KwK 40 L/48 APC       | 0.68 | 84         | 108      | 123 | pass   | pass |
| Sherman glacis 63 @ 47| 75 KwK 40 L/48 APC       | 0.84 | 91         | 110      | 123 | pass   | pass |
| Pz IV H glacis 80 @ 10| 76 F-34 BR-350B          | 1.05 | 81         | 82       | 79  | fail   | fail |
| Pz IV H glacis 80 @ 10| 75 M3 APCBC              | 1.07 | 81         | 82       | 81  | fail   | fail |
| Tiger front 100 @ 10  | 85 ZiS-S-53 BR-365K      | 1.18 | 102        | 102      | 123 | pass   | pass |
| Tiger front 100 @ 10  | 76 M1 APCBC              | 1.32 | 102        | 102      | 115 | pass   | pass |
| T-34 turret 52 @ 30   | 75 KwK 40 L/48 APC       | 0.69 | 58         | 64       | 123 | pass   | pass |
| Sherman turret 76 @ 30| 75 Pak 40 APCBC          | 1.01 | 88         | 95       | 133 | pass   | pass |
| KV-1 front 75 @ 30    | 50 Pak 38 APC            | 1.50 | 87         | 96       | 79  | fail   | fail |
| Panther side 40 @ 40  | 76 F-34 BR-350B          | 0.53 | 47         | 58       | 79  | pass   | pass |
| Pz IV side 30, 45 off | 57 ZiS-2 BR-271          | 0.53 | 37         | 47       | 106 | pass   | pass |
| Tiger front 100 @ 10  | 90 M3 APC                | 1.11 | 102        | 102      | 159 | pass   | pass |

Four APCR / HVAP matchups pass in the game but would fail on the real curve: a slope-rule gap, not a ricochet one.

Proposal when the owner wants it: OvermatchDamping high enough that the factor is 1 from about 20 deg for T/D 0.5 and
up (pure line of sight), keeping the thin-plate cut only under T/D 0.4; HEAT blocks pure line of sight. Cost: APCR
stays as good on slope as APCBC, and every shell stays 15-35 % under the real curve at 45-65 deg. Closing that gap
needs the engine (per-ammo slope factor, overmatch maximum above 1): notes/robz-as64-engine-ideas.md item 10.

## 5. What the engine cannot express

- Bounce chance by shell type or calibre (the table is per material): APCR glancing off earlier and overmatching
  shots biting are not in the chance table; only the energy kept after a bounce is per ammo.
- Any slope multiplier above line of sight, and one that rises with T/D.
- HEAT fuze failure at grazing hits (HEAT carries no_ricochet: it always works on the plate).
- A bounce off the water surface itself.
- Different ground hardness inside one terrain material (firm and soft earth share "ground").

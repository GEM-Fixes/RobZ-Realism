# RobZ Realism 1.31.0: penetration and range scaling, the simple version

What this is : a short plain explanation of how distances are scaled, per weapon class.
Written      : 2026-12-11, read from the mod files. Nothing here was run in the game for this page.
Sources      : resource/set/stuff/gun/.presets (lines 77 to 132), the small-arms .pattern files,
               the bazooka weapon files, notes/robz-weapon-scales.md (the full range rules).
Tags         : [V] read in the mod files, [I] inferred.

---------------------------------------------------------------------------------------------------

## 1. The one rule to remember

Only DISTANCE is scaled.

- Armour thickness and penetration are written in real millimetres, 1 to 1.            [V]
- What changes is how far away a real distance sits in the game.

---------------------------------------------------------------------------------------------------

## 2. Penetration by class

### 2.1 Cannons (tank guns, AT guns, AA guns)

The real fight from 0 to 2,000 m is squeezed into 250 game metres, about 8 to 1.
The squeeze is uneven: close distances get more game metres than far ones.

| Real distance | Game distance | Real m per game m in that stretch |
|--------------:|--------------:|----------------------------------:|
|         100 m |          20 m |                                 5 |
|         500 m |         100 m |                                 5 |
|       1,000 m |         170 m |                                 7 |
|       1,500 m |         215 m |                                11 |
|       2,000 m |         250 m |                                14 |

- Stretched up close : an even squeeze would put real 500 m at game 62.5 m. RobZ puts it at
                       game 100 m, so a shell keeps its close-range penetration for longer.   [V]
- Reason in the file : "changed the scale to simulate close range tank combat where
                       penetration remains high at shorter distances".                       [V]
- Cut-off            : each table ends at the gun's own range; 5 m past it penetration is 0.
                       A gun with range 170 never uses the far part of the table.            [V]
- Autocannons        : 20 mm and similar use the same points, but the table ends early,
                       at about game 160 m.                                                  [V]
- Example            : 88 mm KwK 36 AP = 162 / 151 / 138 / 126 mm at game 20 / 100 / 170 / 215 m,
                       table ends at its range of 230 m.                                     [V]

The real distances behind the five table points are a reading of the file comments and the
88 mm values, not a sourced statement.                                                       [I]

### 2.2 Small arms (pistol, SMG, rifle, MG, AT rifle)

A different line is used:    game m = 45 + real m / 6                                       [V]

| Game distance | Real distance | What happens                                  |
|--------------:|--------------:|-----------------------------------------------|
|     0 to 47 m |          10 m | full penetration, flat (all of it point blank) |
|          62 m |         100 m | fall-off starts, 6 real m per game m          |
|          95 m |         300 m |                                               |
|         128 m |         500 m |                                               |
|         160 m |         690 m | last value                                    |
|    from 165 m |             - | every bullet is 0 mm                          |

- The 165 m cut is on purpose: nothing damages armour from far away.                         [V]
- Example: rifle and MG ball 6.1 mm up close, 4.6 mm at game 95 m, 3 mm at game 160 m.       [V]

### 2.3 HEAT shells and AT launchers

No fall-off at all. Penetration is the same from 0 m to the weapon's range, then 0 just past it. [V]

| Weapon            | Penetration | Up to game range |
|-------------------|------------:|-----------------:|
| Faustpatrone      |      140 mm |             30 m |
| Panzerfaust 30    |      200 mm |             30 m |
| Panzerfaust 60    |      200 mm |             45 m |
| Panzerfaust 100   |      200 mm |             60 m |
| Bazooka           |      100 mm |             75 m |
| Panzerschreck     |      160 mm |             75 m |
| M18 recoilless    |       76 mm |             90 m |
| Raketenwerfer 43  |      160 mm |            120 m |

---------------------------------------------------------------------------------------------------

## 3. Ranges as a whole

Outside artillery, a game range is the EFFECTIVE range against the weapon's usual target,
picked from fixed tiers. Only artillery is scaled from the real maximum range.

| Class                                   | Game range                         | How it is set                                              |
|-----------------------------------------|------------------------------------|------------------------------------------------------------|
| Howitzers, barrage mode of field/AA guns | real max range / 30                | shell at 1/3 real speed, gravity fitted to reach it at 45 deg |
| Infantry guns (barrage)                 | real max range / 15                | real speed, 45 deg fit                                     |
| Heavy mortars                           | 226 m + 12 m per real km           | a line: longer real range, slightly longer game range      |
| Rocket artillery                        | 204 m + 15 m per real km           | 1/3 real speed                                             |
| High-velocity tank and AT guns          | 170 / 190 / 200 / 230 / 250 m      | tiers by calibre and velocity, +10 veteran, +20 elite      |
| Low-velocity guns, direct howitzers     | 180 to 210 m                       | tiers                                                      |
| AA guns and autocannons                 | 110 to 180 m                       | tiers                                                      |
| Light mortars                           | 100 to 150 m                       | band                                                       |
| Small arms                              | 55 to 150 m (table below)          | tiers by class                                             |
| AT launchers                            | 30 to 90 m                         | tiers                                                      |
| Grenades                                | 6 to 30 m thrown, 95 m rifle grenade | per item                                                 |
| Flamethrowers                           | 35 to 40 m portable, 70 to 75 m vehicle | about real                                            |

Small-arms tiers:

| Class           | Game range |
|-----------------|-----------:|
| Pistol          |       55 m |
| SMG             |       70 m |
| Assault rifle   |       90 m |
| Carbine         |       95 m |
| Rifle           |      100 m |
| Automatic rifle |      120 m |
| AT rifle        |      120 m |
| LMG             |      130 m |
| Sniper          |      140 m |
| Mounted MG      |      150 m |

---------------------------------------------------------------------------------------------------

## 4. The short version

The shorter a weapon's real reach, the closer it is to real scale:

| Weapon kind                  | Rough scale (game to real) |
|------------------------------|---------------------------:|
| Flamethrowers, hand grenades |                     1 to 1 |
| Small arms                   |                     1 to 5 |
| Tank and AT guns             |                     1 to 8 |
| Infantry guns (barrage)      |                    1 to 15 |
| Howitzers and barrage guns   |                    1 to 30 |

For the exceptions per weapon and the tool commands, see notes/robz-weapon-scales.md.

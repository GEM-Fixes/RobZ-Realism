# RobZ: gun aim chain audit and vehicle quirks (2026-11-28)

Static audit of every weapon place on the vehicles, cannons, MG tripods and mortars in `resource/entity/-vehicle`, with the Panther G (`tank_medium/pz5g`) as the reference. Nothing was run in the game. Two mod changes followed the audit: the gravity of 19 direct barrage weapons, so that max range is reached at 45 degrees (Finding 5), and a launch below 45 degrees for the units that would hit the sky box, 18 howitzer files and 2 direct barrage guns (Finding 2b). The tables show the mod after both. Tags: [V] read or measured from the files, [I] inferred, [T] needs a test in the game.

- Aim chain table: `robz-gunaxis.tsv` (1196 weapon places of 562 defs), vanilla baseline `robz-gunaxis-vanilla.tsv` (496 places). Tool: `node tools/gunaxis/gunaxis.js` in the tools repo.
- Quirk table: `robz-vehicle-quirks.tsv` (findings above cosmetic from the existing checkers and a structure comparison).
- Origin words: `mod` = the path is not in the game, `changed` = the game has the path with other bytes, `same` = identical to the game. Written as def / mdl.

## How the engine decides to fire [V read]

- The shot leaves along the X axis of the aim bone (the place's `{foresight}`, else the weapon pattern's default foresight): `eWeaponAimer.cpp:450`, `:536-560`.
- A weapon is ready only while the angle between that axis and the wanted launch direction is below the weapon's `AimingTolerance` (degrees): `eWeaponAimer.cpp:222`. The joints (turret, `gun_rot`) are turned inside their limits to get there.
- For an automatic attack the engine also traces a trial shot and wants it to hit the target or pass within 0.5 m of the aim point: `eWeaponAimer.cpp:603-665`, `:724-781`. An automatic target is kept only when that trial shot is on target, otherwise it is dropped; a forced aim skips the trial shot: `eActorBrainState.cpp:322`, `:335`, `:364`. That is why a gun can refuse to fire by itself and still fire on a forced order. That attack-ground and barrage use the forced path is [I].
- A shell that rises above 204.8 m of world height is removed with no explosion: `eSceneClipper.cpp:136-143`, `eBullet.cpp:548-554`.

## Finding 1: the gun aiming tolerance is 0.1 degrees [V]

`set/stuff/gun/gun.pattern`, `gun2.pattern`, `gun_art.pattern` and `gun2_art.pattern` all set `{AimingTolerance 0.1}`. The game's own `gun.pattern` sets 2. The value is in the first commit of this repository, so it is RobZ's own, not a recent edit. 505 weapon places inherit 0.1 (vanilla: 168 places at 2).

Effect [I]: the gate is 20 times tighter than the game's. A gun whose joints stop even 0.1 degrees short of the launch direction (a limit reached, a hull on a slope, a leaning pivot that needs several solve passes) is never ready, so it does not fire by itself. In the static simulation every gun still reaches 0 residual on flat ground inside its limits, so this is the first thing to test in the game [T]: one gun pattern at 0.5 or 1 and the same engagement again.

## Finding 2: max range against the 45 degree range [V geometry, T in game]

Owner rule (2026-11-28): a gun's max range is its scaled range at a 45 degree launch, reached by the gun's elevation plus tilt of the whole unit. Short elevation limits are the real ones and are by design (the Shermans are confirmed): the player parks on a slope. So a limit that does not reach the range on level ground is not a fault here; a range that is not the 45 degree range is.

Range at 45 degrees = speed x speed / (9.81 x gravity), from the launch speed and gravity the engine uses for the weapon (`eWeaponAimers.cpp:197`). Howitzers with adaptive aim meet the rule by the engine itself: it launches at 45 degrees at max range and picks the speed (`eWeaponAimers.cpp:240-262`). The rule therefore decides only the direct-aim barrage guns. The gravity of the direct barrage guns was fitted on 2026-11-28 (Finding 5). By the owner's decision of the same day 20 howitzer places launch below 45 degrees at max range on purpose (Finding 2b); they are not in the table below.

### Range is not the 45 degree range: 4 places

"Reach" is the longest range the limits allow on level ground. "Speed for the rule" is the factor on the launch speed that makes the 45 degree range equal the range. "Tilt under the rule" is the whole-unit tilt the far end of the range then needs (45 minus the upper limit). Arc top is over the gun.

| Unit(s) | Place | Weapon | Limits (deg) | Range (m) | Reach (m) | Range at 45 (m) | Range / 45 | Elevation needed now | Tilt now | Speed for the rule | Tilt under the rule | Arc top now / under the rule (m) | Vanilla |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| tank_heavy/churchill_avre | gun | 290mm_mortar | 0 .. 60 | 80 | 80 | 286.7 | 28% | 8.1 | 0 | x0.528 | 0 | 2.8 / 20 | same |
| cannon/pak44 | gun1_2 | 128mm_pak44_2 | -7.07 .. 44.93 | 800 | 800 | 903.9 | 89% | 31.13 | 0 | x0.941 | 0.1 | 120.8 / 200 | no such place |
| tank_heavy/jagdtiger, tank_heavy/jagdtiger/jagdtiger_ger2 | gun1_2 | 128mm_pak44_2 | -7 .. 15 | 800 | 456 | 903.9 | 89% | 31.13 | 16.13 | x0.941 | 30 | 120.8 / 200 | no such place |

- `128mm_pak44_2` (pak44, jagdtiger) reaches its 800 m at 31.1 degrees, on purpose: at 45 its worst spread roll goes over the shell ceiling (Finding 2b). `75mm_type90_2` is treated the same way (43.4 degrees); it is within the tolerance of this table and not listed.
- `290mm_mortar` on the `churchill_avre` is a spigot mortar fired direct at 80 m, not a barrage gun; it was left alone.
- Under the rule the far end of the range needs 45 degrees, so the tilt a unit needs is 45 minus its upper limit: about 29 degrees for a Sherman, 34 for the ZiS-3. A tilt above 20 degrees is marked steep in the tool (my assumption for what a slope can give).

### Range meets the rule, limits need tilt (by design): 43 places

| Unit(s) | Place | Weapon | Aim | Limits (deg) | Range (m) | Reach (m) | Elevation needed | Tilt needed | Vanilla |
|---|---|---|---|---|---|---|---|---|---|
| tank_medium/m4a1_76w, tank_medium/m4a1_76w_eng | gun1_2 | 76mm_m1a2_2 | direct | -14 .. 10 | 450 | 157.5 | 44.09 | 34.09 (steep) | no such place |
| cannon/zis3, cannon/zis3/zis3_41, cannon/zis3/zis3_42, cannon/zis3/zis3_guard | gun1_2 | 76mm_zis3_2 | direct | -15 .. 10 | 440 | 149.6 | 44.08 | 34.08 (steep) | no such place |
| tank_light/lvt4 | gun1_2 | 75mm_m2_2 | direct | -8 .. 15 | 310 | 161.2 | 44.47 | 29.47 (steep) | no such place |
| tank_medium/m10wolverine, tank_medium/m10wolverine/m10wolverine_42, tank_medium/m10wolverine/m10wolverine_eng | gun1_2 | 76mm_m7_2 | direct | -10 .. 15 | 450 | 229.5 | 44.09 | 29.09 (steep) | no such place |
| tank_medium/m4a2/m4a2_76w, tank_medium/m4a3e8 | gun1_2 | 76mm_m1a2_2 | direct | -10 .. 15 | 450 | 229.5 | 44.09 | 29.09 (steep) | no such place |
| tank_medium/m36, tank_medium/m36/m36_vet, tank_medium/m4a3_75/m36b1 | gun1_2 | 90mm_m3_m36_2 | direct | -10 .. 15 | 580 | 295.8 | 43.9 | 28.9 (steep) | no such place |
| tank_medium/m4a3e8_fury | gun1_2 | 76mm_m1a2_2 | direct | -11.63 .. 15.37 | 450 | 234 | 44.09 | 28.72 (steep) | no such place |
| tank_medium/m4/m4sherman, tank_medium/m4a1, tank_medium/m4a1_eng, tank_medium/m4a2 +3 more | gun1_2 | 75mm_m3_2 | direct | -10 .. 15 | 340 | 173.4 | 43.54 | 28.54 (steep) | no such place |
| tank_heavy/kv1_41/su152 | gun1_2 | 152mm_ml20a_2 | direct | -4.44 .. 18.56 | 580 | 353.8 | 44.48 | 25.92 (steep) | no such place |
| tank_heavy/isu152, tank_heavy/isu152/isu152_guard | gun1_2 | 152mm_ml20a_2 | direct | -3 .. 20 | 580 | 371.2 | 44.48 | 24.48 (steep) | no such place |
| tank_light/m18 | gun1_2 | 76mm_m1a2_2 | direct | -10 .. 20 | 450 | 292.5 | 44.09 | 24.09 (steep) | no such place |
| tank_medium/m4a3_105 | gun1_2 | 105mm_m4a3_2 | direct | -10 .. 20 | 380 | 247 | 43.56 | 23.56 (steep) | no such place |
| tank_medium/m4a3_zippo | gun1_2 | 75mm_m3_2 | direct | -10 .. 23 | 340 | 248.2 | 43.54 | 20.54 (steep) | no such place |
| cannon/skoda_75mm_gebirgskanone | gun1_2 | skoda_75mm_gebirgskanone_2 | adaptive | -15 .. 25 | 250 | 137.5 | 45 | 20 | no such place |
| tank_light/su76, tank_light/su76/su76_guard | gun1_2 | 76mm_zis3_2 | direct | -2.9 .. 25.1 | 440 | 338.8 | 44.08 | 18.97 | no such place |
| tank_medium/su122 | gun1_2 | 122mm_m30s_2 | direct | -3 .. 25 | 390 | 300.3 | 43.58 | 18.58 | no such place |
| cannon/m37/m43 | gun1_2 | 76mm_m43_2 | adaptive | -8 .. 28 | 265 | 164.3 | 45 | 17 | no such place |
| cannon/resita/elite_resita, cannon/resita | gun1_2 | 75mm_dt_2_elite | direct | -5 .. 37 | 440 | 422.4 | 44.08 | 7.08 | no such place |
| cannon/type41_mountaingun | gun1_2 | 75mm_type41_2 | direct | -18.5 .. 39.5 | 300 | 294 | 44.33 | 4.83 | no such place |
| cannon/m8_howitzer, tank_light/m8 | gun1_2 | 75mm_m2_2 | direct | -7 .. 40 | 310 | 303.8 | 44.47 | 4.47 | no such place |
| tank_medium/hummel | gun | 150mm_sfh18 | adaptive | -3 .. 42 | 440 | 409.2 | 45 | 3 | same |
| tank_medium/sdkfz138_1 | gun | 150mm_sig33a | adaptive | -3 .. 42 | 280 | 260.4 | 45 | 3 | same |
| btr/sdkfz8 | gun1_2 | 88mm_flak37_2 | direct | -3 .. 42 | 490 | 485.1 | 44.41 | 2.41 | no such place |
| cannon/t90_75m | gun1_2 | 75mm_type90_2 | direct | -8 .. 43 | 500 | 495 | 43.39 | 0.39 | no such place |

All arc weapons with every value: `robz-gunaxis-arty.tsv`.

## Finding 2b: long arcs, spread and the shell ceiling; launch lowered for the units that hit it [V read, T in game]

The engine removes a shell that rises above 204.8 m of world height (4096 units), with no explosion. World height counts from the map's zero, not from the ground under the gun.

**Map ground.** World height is the stored cell height, with no scale (`eHeightmap.cpp:162`). Over 334 maps (208 of the mod, 126 of the game) the highest ground is 11.75 m in the median, 25.75 m at the 90th percentile and 100.5 m at most. Table: `robz-map-heights.tsv`.

**Spread, not the aimed arc, is what hits the sky.** An aimed shot's spread point is solved again at the fixed launch speed, and of the two solutions the one nearest the gun's direction is taken, the high one first (`eWeaponShooterBullet.cpp:367-425`). At a 45 degree launch both are equally near. So part of the rolls leave at 54 to 55 degrees and top out about 30% higher than a quarter of the range. Long Tom at 760 m: aimed top 190 m, worst roll 247.6 m over the gun.

**Design values (my assumption, the owner did not set them).** Ground under the gun up to 40 m, plus 5 m of safety. 40 m covers the highest ground of every map but five: `3v3_mud` 100.5 m, `3v3_vapi` 83.05 m, `3v3_alexandria` 70 m, `8v8_sand_and_steel_v3` 45.85 m, `6v6_transylvanian pass` 42.35 m. Scan: `node tools/gunaxis/gunaxis.js <mod> --game <dir> --exe mowas_2 --ground 40 --sky-safety 5`.

**Before the change** 20 places lost shells on the worst roll at these values (8 of them already on ground at height 0). All are howitzers with adaptive aim. After the change: 0.

**Owner decision (2026-11-28): "launch angle below 45 degrees only for sky box hitting units".** Gravity cannot do it: at a 45 degree launch the top of the arc is a quarter of the range whatever the gravity and the speed. So these units, and only these, reach their max range below 45 degrees. No max range was changed.

**Howitzers.** For these guns the file's `{speed 450}` is not used. The engine launches at 45 degrees x distance / default aim range and picks the speed that reaches the target (`eWeaponAimers.cpp:238-257`). So the value that sets the indirect launch speed is the default aim range. `{range R R}` became `{range A R}` in 18 weapon files: max range stays R, the far shots leave below 45 degrees and a little faster, and the high solution is never the nearer one.

| Unit(s) | Weapon | Max range (m) | Default aim range (m) | Launch angle at max range (deg) | Launch speed at max range (m/s) | Aimed arc top (m) | Worst roll top (m) | Margin (m) |
|---|---|---|---|---|---|---|---|---|
| cannon/longtom_155mm/longtom_155mm_vet | 155mm_longtom_vet | 790 | 790 -> 1105 | 45 -> 32.17 | 196.8 -> 207.3 | 197.5 -> 124.2 | 256.7 -> 157.3 | -98.9 -> 0.6 |
| cannon/longtom_155mm | 155mm_longtom | 760 | 760 -> 1040 | 45 -> 32.88 | 193.1 -> 202.2 | 190 -> 122.8 | 247.6 -> 157.5 | -89.8 -> 0.4 |
| cannon/morser18/17cm_kanone | 170mm_kanone_18 | 760 | 760 -> 1040 | 45 -> 32.88 | 193.1 -> 202.2 | 190 -> 122.8 | 247.5 -> 157.5 | -89.8 -> 0.2 |
| tank_medium/m149, tank_medium/m149/m149_vet | 149mm_obice, 149mm_obice_vet | 710 | 710 -> 945 | 45 -> 33.81 | 186.6 -> 194.1 | 177.5 -> 118.9 | 232.5 -> 156.4 | -74.5 -> 1.6 |
| cannon/155gpf/type_89 | 150mm_type_89 | 670 | 670 -> 870 | 45 -> 34.66 | 181.3 -> 187.4 | 167.5 -> 115.8 | 220.4 -> 157.8 | -62.1 -> 0.6 |
| tank_medium/m12gmc, tank_medium/m12gmc/m12gmc_vet | 155mm_m12, 155mm_m12_vet | 650 | 650 -> 840 | 45 -> 34.82 | 178.6 -> 184.4 | 162.5 -> 113 | 214 -> 156.5 | -56.3 -> 1.1 |
| cannon/203b4 | 203mm_gun | 600 | 600 -> 770 | 45 -> 35.06 | 171.6 -> 176.9 | 150 -> 105.3 | 198.8 -> 152.4 | -40.9 -> 5.6 |
| cannon/bl45 | 114mm_bl45 | 600 | 600 -> 770 | 45 -> 35.06 | 171.6 -> 176.9 | 150 -> 105.3 | 199.1 -> 152 | -40.6 -> 6.5 |
| cannon/bl72 | 183mm_bl72 | 600 | 600 -> 770 | 45 -> 35.06 | 171.6 -> 176.9 | 150 -> 105.3 | 198.8 -> 152.5 | -40.9 -> 5.4 |
| cannon/np_ml20 | 152mm_ml20 | 580 | 580 -> 740 | 45 -> 35.27 | 168.7 -> 173.7 | 145 -> 102.6 | 192.9 -> 155.8 | -34.5 -> 2.6 |
| cannon/longtom_155mm/m115, cannon/longtom_155mm/m115_vet | 203mm_m115, 203mm_m115_vet | 560 | 560 -> 630 | 45 -> 40 | 165.7 -> 167 | 140 -> 117.5 | 186.5 -> 144.7 | -28.6 -> 13.1 |
| cannon/morser18 | 210mm_mrs18 | 560 | 560 -> 630 | 45 -> 40 | 165.7 -> 167 | 140 -> 117.5 | 186.4 -> 144.7 | -28.7 -> 13 |
| cannon/obice14940, cannon/obice210 | 210mm_gun | 560 | 560 -> 630 | 45 -> 40 | 165.7 -> 167 | 140 -> 117.5 | 186.7 -> 145.5 | -28.4 -> 12.9 |
| cannon/155gpf | 155mm_gpf | 500 | 500 -> 565 | 45 -> 39.82 | 156.6 -> 157.9 | 125 -> 104.2 | 168.3 -> 130 | -9.9 -> 28.4 |
| cannon/m114, cannon/m114/m114_vet | 155mm_m114, 155mm_m114_vet | 500 | 500 -> 565 | 45 -> 39.82 | 156.6 -> 157.9 | 125 -> 104.2 | 168.2 -> 130 | -9.9 -> 28.3 |

"Margin" is the room under the ceiling for the worst roll at ground 40 m with 5 m of safety; negative = shell lost.

Side effects [I]:
- The arc is flatter at every distance, by the factor R / A (Long Tom: 0.73). Shells land at 32 to 40 degrees instead of 45, clear less cover on the way and fly a shorter time.
- These 20 places no longer meet the 45 degree rule, on purpose. At these ranges the rule and the ceiling cannot both hold: at a 45 degree launch the top is a quarter of the range whatever the speed.
- Per-ammo lines `{parameters "<tag>" {aimRange R}}` keep the old aim range for everything else that reads it: range marks, AI range, damage falloff (`eWeapon.cpp:252-258`, `eIA_Actor.cpp:557`, `eVehicleBrain.cpp:127`). The mod already uses this form in `reactive/81mm_m1.weapon`. With no shell loaded the AI reads the new value.
- The 560 m and 500 m guns were set to 40 degrees, not to the 44 degrees that just fits, because the high solution comes back when the target stands lower than the gun.

**Direct barrage guns.** Two would go over the ceiling if their gravity were fitted to 45 degrees. They got the largest gravity, which is the largest launch angle, whose worst spread roll stays under the ceiling at the design values (found by trying values with the scan):

| Weapon | Units | Max range (m) | Gravity old -> new (45 degree fit) | Launch angle at max range old -> new (deg) | Aimed arc top (m) | Worst roll top (m) | Margin (m) |
|---|---|---|---|---|---|---|---|
| `128mm_pak44_2` | pak44,jagdtiger,jagdtiger_ger2 | 800 | 8 -> 9.51 (10.74) | 24.1 -> 31.13 | 120.8 | 158.2 | 0.2 |
| `75mm_type90_2` | t90_75m | 500 | 10 -> 10.25 (10.26) | 38.5 -> 43.39 | 118.2 | 125.1 | 33.9 |

`128mm_pak44_2` sits at the edge on purpose (margin 0.2 m beyond the 5 m of safety). The jagdtiger's gun lifts to 15 degrees, so its far end needs a tilt of about 16.1 degrees (was 9).

Not covered: a gun on ground above 40 m, a target much higher than the gun, the five maps above. Nothing was run in the game [T].

Every changed line is marked `SKYFIX` in its file (the two direct guns: one `{gravity}` line each). Revert list: `robz-skyfix-revert.md`. Table: `robz-skyfix.tsv`.

## Finding 3: tilted aim chains [V geometry]

Measured in the joint frames. Cone = angle of the shot axis out of the plane the elevation joint sweeps (elevation cannot remove it, the turret must). Lean = elevation axis against the yaw axis (0 is square). Yaw tilt = yaw axis against model up. Pitch = shot axis against the elevation joint's zero. Barrel = visible barrel mesh against the shot axis. The Panther G is 0 on all of them. The flag is raised above 0.3 degrees (vanilla 95th percentile of cone is 0.34).

On flat ground every one of these still turns onto its target in the simulation, so tilt alone does not explain a gun that will not fire [I]. With the 0.1 degree tolerance a tilted chain has the least margin on a slope or while the hull turns, so these are the units to look at first [T].

### Not in the game: 63 places

| Unit(s) | def / mdl | Place | Weapon | Cone | Lean | Yaw tilt | Pitch | Barrel | Tolerance |
|---|---|---|---|---|---|---|---|---|---|
| tank_heavy/kv2 | changed / changed | mgun3 | dt | 0 | 0 | 10 | 0 | - | 1 |
| tank_heavy/pzkpfw756 | mod / mod | mgun3 | dt | 0 | 0 | 10 | 0 | - | 1 |
| tank_light/toldi1/toldi1_rocket | mod / mod | gun | weapon buzoganyveto | 0 | 0 | 8.659 | 0 | - | - |
| tank_medium/crusaderi | mod / mod | mgun1 | besa | 2.344 | 0.321 | 7.848 | -3.503 | - | 1 |
| tank_medium/crusaderi/crusaderics | mod / mod | mgun1 | besa | 2.344 | 0.321 | 7.848 | -3.503 | - | 1 |
| cannon/bl72 | mod / mod | gun | 183mm_bl72 | 0.059 | 0 | 6.676 | 0.15 | - | 0.1 |
| cannon/bl72 | mod / mod | gun1_2 | 183mm_bl72_2 | 0.059 | 0 | 6.676 | 0.15 | - | 0.1 |
| cannon/longtom_155mm, cannon/longtom_155mm/longtom_155mm_vet | mod / mod | gun | 155mm_longtom | 0.059 | 0 | 6.676 | 0.15 | 2.12 | 0.1 |
| cannon/longtom_155mm, cannon/longtom_155mm/longtom_155mm_vet | mod / mod | gun1_2 | 155mm_longtom_2 | 0.059 | 0 | 6.676 | 0.15 | 2.12 | 0.1 |
| cannon/longtom_155mm/m115, cannon/longtom_155mm/m115_vet | mod / mod | gun | 203mm_m115 | 0.059 | 0 | 6.676 | 0.15 | 3.45 | 0.1 |
| cannon/longtom_155mm/m115, cannon/longtom_155mm/m115_vet | mod / mod | gun1_2 | 203mm_m115_2 | 0.059 | 0 | 6.676 | 0.15 | 3.45 | 0.1 |
| cannon/37mm_flak_36 | mod / mod | gun | 37mm_flak_36 | 6.245 | 0 | 0 | -6.036 | 0.4 | 0.1 |
| cannon/37mm_flak_36/37mm_flak_36_fix | mod / mod | gun | 37mm_flak_36 | 6.245 | 0 | 0 | -6.036 | 0.4 | 0.1 |
| tank_medium/pz3/pz3_l | mod / mod | gun | 50mm_kwk39 | 0 | -5 | 0 | 0 | 0.02 | 0.1 |
| tank_medium/pz3/pz3_l | mod / mod | mgun2 | mg34_optic | 0 | -5 | 0 | 0 | 0.08 | 1 |
| tank_medium/pz3/pz3j | mod / mod | gun | 50mm_kwk38 | 0 | -5 | 0 | 0 | 0.05 | 0.1 |
| tank_medium/pz3/pz3j | mod / mod | mgun2 | mg34_optic | 0 | -5 | 0 | 0 | 0.08 | 1 |
| tank_medium/pz3f, tank_medium/pz3f/pz3f_ger2 | changed / changed | gun | 50mm_kwk38 | 0 | -5 | 0 | 0 | 0.05 | 0.1 |
| tank_medium/pz3f, tank_medium/pz3f/pz3f_ger2 | changed / changed | mgun2 | mg34_optic | 0 | -5 | 0 | 0 | 0.08 | 1 |
| tank_medium/pz3n/pz3_m, tank_medium/pz3n/pz3_m_ss | mod / mod | gun | 50mm_kwk39 | 0 | -5 | 0 | 0 | 0.02 | 0.1 |
| tank_medium/pz3n/pz3_m, tank_medium/pz3n/pz3_m_ss | mod / mod | mgun2 | mg34_optic | 0 | -5 | 0 | 0 | 0.08 | 1 |
| tank_medium/pz3n/pz3_m_flamer | mod / mod | flamer1 | flamer_t_ger | 0 | -5 | 0 | 0 | 0.06 | 3 |
| tank_medium/pz3n/pz3_m_flamer | mod / mod | mgun2 | mg34_optic | 0 | -5 | 0 | 0 | 0.08 | 1 |
| cannon/type96_150mm | changed / changed | gun1_2 | 150mm_type96_2 | 2.386 | -0.004 | 0 | -2.399 | 1.71 | 0.1 |
| tank_light/bt5 | mod / mod | gun | 45mm_20k | 0.083 | 0.847 | 1.119 | -0.033 | 0.05 | 0.1 |
| cannon/dshk_stank | mod / mod | gun | 12,7mm_dshk | 0.945 | 0.188 | 0 | 0 | - | 1 |
| cannon/dshk_zenit | mod / mod | gun | 12,7mm_dshk | 0.945 | 0.188 | 0 | 0 | - | 1 |
| cannon/np_52k, cannon/np_52k/np_52k_43, cannon/np_52k/np_52k_43_guard | mod / mod | gun | 85mm_52k | 0.851 | 0.014 | 0.676 | -0.828 | 0.44 | 0.1 |
| cannon/cannone9053 | mod / mod | gun | 90mm_m90_53 | 0.819 | 0 | 0 | -0.006 | 1.6 | 0.1 |
| cannon/cannone9053 | mod / mod | gun_indirect | 90mm_m90_53 | 0.819 | 0 | 0 | -0.006 | 1.6 | 0.1 |
| btr/staghound/staghound_e1 | mod / mod | mgun | weapon tulip1 | 0.621 | 0.444 | 0 | 0.323 | - | - |
| tank_heavy/kv1_41/su152 | mod / mod | gun | 152mm_ml20a | 0.569 | 0.17 | 0.001 | 0.562 | 1.01 | 0.1 |
| tank_heavy/kv1_41/su152 | mod / mod | gun1_2 | 152mm_ml20a_2 | 0.569 | 0.17 | 0.001 | 0.562 | 1.01 | 0.1 |
| btr/np_sdkfz250_11/np_sdkfz250_1 | mod / mod | mgun1 | mg34 | 0.201 | 0.522 | 0 | -179.998 | - | 1 |
| btr/np_sdkfz250_11/np_sdkfz250_10 | mod / mod | mgun | mg34 | 0.201 | 0.522 | 0 | -179.998 | - | 1 |
| btr/np_sdkfz234_4 | mod / mod | gun | 75mm_pak40 | 0 | 0 | 0.5 | 0 | 1.07 | 0.1 |
| cannon/bl45 | mod / mod | gun | 114mm_bl45 | 0 | 0 | 0.476 | 0 | 0.34 | 0.1 |
| cannon/bl45 | mod / mod | gun1_2 | 114mm_bl45_2 | 0 | 0 | 0.476 | 0 | 0.34 | 0.1 |
| tank_medium/m4a3e8_fury | mod / mod | gun | 76mm_m1a2_fury | 0.462 | 0 | 0 | -0.626 | 0.13 | 0.1 |
| tank_medium/m4a3e8_fury | mod / mod | gun1_2 | 76mm_m1a2_2 | 0.462 | 0 | 0 | -0.626 | 0.13 | 0.1 |
| tank_heavy/kv1_41/kv8_41 | mod / mod | gun | 45mm_20k | 0.001 | -0.451 | 0 | 0 | 0.05 | 0.1 |
| tank_heavy/kv1_41/kv8_41 | mod / mod | mgun2 | flamer_t_rus | 0 | -0.451 | 0 | 0 | - | 3 |
| btr/m2halftrack/m4halftrack | mod / mod | mgun | browning_m19 | 0.45 | 0 | 0.032 | 0 | - | 1 |
| btr/m3/np_t15 | mod / mod | gun | 75mm_m1897a4 | 0.044 | 0.273 | 0.321 | 0.027 | 1.09 | 0.1 |
| btr/np_sdkfz250_11/np_sdkfz250_10 | mod / mod | gun | 37mm_pak35 | 0.002 | -0.316 | 0 | -0.271 | 0.54 | 0.1 |
| btr/np_sdkfz251_1/np_sdkfz251_10 | mod / mod | gun | 37mm_pak35 | 0.002 | -0.316 | 0 | -0.271 | 0.54 | 0.1 |
| car/np_sdkfz251_1/np_sdkfz251_10 | mod / mod | gun | 37mm_pak35 | 0.002 | -0.316 | 0 | -0.271 | 0.54 | 0.1 |
| cannon/np_ml20 | mod / mod | gun | 152mm_ml20 | 0.315 | 0 | 0 | 39.28 | 0.98 | 0.1 |
| cannon/np_ml20 | mod / mod | gun1_2 | 152mm_ml20_2 | 0.315 | 0 | 0 | 39.28 | 0.98 | 0.1 |
| btr/np_sdkfz251_1/np_sdkfz251_1w | mod / mod | gun | weapon nebel | 0.305 | -0.137 | - | 89.494 | - | - |
| car/np_sdkfz251_1/np_sdkfz251_1w | mod / mod | gun | weapon nebel | 0.305 | -0.137 | - | 89.494 | - | - |
| car/np_sdkfz251_1/np_sdkfz251_1w | mod / mod | gun2 | weapon nebel2 | 0.305 | -0.137 | - | 89.494 | - | - |
| car/np_sdkfz251_1/np_sdkfz251_1w | mod / mod | gun3 | weapon nebel3 | 0.305 | -0.137 | - | 89.494 | - | - |

### Same tilt as the game's own model: 41 places

| Unit(s) | Place | Cone | Lean | Yaw tilt | Pitch |
|---|---|---|---|---|---|
| tank_light/ss-d, tank_light/ss-d/ss-ki, tank_light/ss-d/ss-ki_single | flamer2 | 15 | 0 | 0 | 0 |
| cannon/type2_20mm | gun | 0 | 0 | 10.052 | 0 |
| btr/ba11 | gun | 0 | 10 | 0 | 0 |
| btr/ba11 | mgun2 | 0 | 10 | 0 | 0 |
| cannon/flak38_wheeled | gun | 0 | 0 | 10 | 0 |
| tank_heavy/kv1, tank_heavy/kv1/kv1_guard | mgun3 | 0 | 0 | 10 | 0 |
| tank_light/ss-d | flamer4 | 10 | 0 | 0 | 180 |
| cannon/qf6/m1_57mm, cannon/qf6, cannon/qf6/qf6_42, cannon/qf6/qf6_43 | gun | 0 | 0 | 5 | -90 |
| tank_light/ss-d | flamer3 | 5 | 0 | 0 | 180 |
| tank_light/ss-d, tank_light/ss-d/ss-ki, tank_light/ss-d/ss-ki_single | flamer5 | 5 | 0 | 0 | 0 |
| tank_medium/pz3, tank_medium/pz3/pz3_ger2 | gun | 0 | -5 | 0 | 0 |
| tank_medium/pz3, tank_medium/pz3/pz3_ger2 | mgun2 | 0 | -5 | 0 | 0 |
| tank_medium/pz3n, tank_medium/pz3n/pz3n_42, tank_medium/pz3n/pz3n_ss | gun | 0 | -5 | 0 | 0 |
| tank_medium/pz3n, tank_medium/pz3n/pz3n_42, tank_medium/pz3n/pz3n_ss | mgun2 | 0 | -5 | 0 | 0 |
| btr/sdkfz7_2 | gun | 3.957 | 0 | 0 | 3.976 |
| cannon/type96_150mm | gun | 2.386 | -0.004 | 0 | -2.399 |
| tank_heavy/brummbar | gun | 0 | 1.736 | 1.3 | -2.6 |
| tank_medium/hetzer_ger2 | gun | 0 | 1.736 | 1.3 | -2.6 |
| tank_light/pz2f | mgun | 0 | -1.5 | 0 | 0 |
| cannon/oerlikon | gun | 0 | 0 | 1.078 | 0 |
| cannon/61k/k61 | gun | 0.819 | 0 | 0 | -0.004 |
| cannon/flak18 | gun | 0.819 | 0 | 0 | -0.004 |
| cannon/vickers | gun | 0.819 | 0 | 0 | 0.565 |
| tank_heavy/brummbar | mgun | 0.011 | -0.643 | 0 | 0.746 |
| tank_medium/ho-i | gun | 0 | 0 | 0.551 | -179.449 |
| tank_medium/m19 | gun | 0.336 | 0 | 0 | -0.366 |
| btr/sdkfz250_11 | gun | 0.309 | 0 | 0.193 | -0.006 |

Round values (5, 10) on vanilla models look like the mount's design, not an error [I].

## Finding 4: aim bone missing or taken from the wrong place [V]

The place names a foresight bone the model does not have. With no aim bone the weapon never fires (`eWeaponAimer.cpp:544-555`).

| Unit | def / mdl | Place | Weapon | Missing bone | Vanilla |
|---|---|---|---|---|---|
| btr/ho-ha3mgun | changed / changed | mgun2 | type99_mg | foresight5 | same fault |
| btr/ho-ha3mgun | changed / changed | mgun3 | type99_mg | foresight6 | same fault |
| btr/ho-ha3mgun/ho-ha3mgun_single | mod / changed | mgun2 | type99_mg | foresight5 | same fault |
| btr/ho-ha3mgun/ho-ha3mgun_single | mod / changed | mgun3 | type99_mg | foresight6 | same fault |
| btr/m2halftrack | mod / mod | mgun1 | browning_m19 | foresight4 | - |
| btr/m2halftrack | mod / mod | mgun2 | browning_m19 | foresight5 | - |
| car/as423 | mod / mod | mgun1 | breda_38 | foresight4 | - |
| car/dodgewc55 | changed / changed | mgun2 | vickers_k | foresight5 | same fault |
| marine/lcvp | changed / same | mgun1 | browning_m1919a4 | foresight4 | same fault |
| marine/lcvp | changed / same | mgun2 | browning_m1919a4 | foresight5 | same fault |
| tank_light/pzkpfw38t_aufk | mod / mod | mgun | mg42_optic | foresight3 | - |
| tank_medium/m4a2/m4a2_76w | mod / mod | mgun1 | browning_m19 | foresight4 | - |

A further 34 places (MG stands, tripods, AA MGs such as the IS-2 DShK) name no foresight and fall to the pattern default `Foresight3`, which the vehicle model lacks. Vanilla shows the same pattern on 23 places and those MGs work, so the bone most likely comes from the MG item's own model [I]. They are in the table, not listed here.

Foresight found outside the place's link bone, so the place aims with another weapon's chain (`eWeaponAimer.cpp:545-555`):

| Unit(s) | def / mdl | Place | Weapon | Bone used |
|---|---|---|---|---|
| btr/m8grayhound | changed / changed | mgun2 | browning_m19_optic | foresight4 |
| btr/np_sdkfz250_11/np_sdkfz250_1 | mod / mod | mgun1 | mg34 | foresight4 |
| btr/np_sdkfz250_11/np_sdkfz250_10 | mod / mod | mgun | mg34 | foresight3 |
| btr/np_sdkfz251_1, car/np_sdkfz251_1 | mod / mod | mgun1 | mg34 | foresight4 |
| btr/np_sdkfz251_1/np_sdkfz251_10, car/np_sdkfz251_1/np_sdkfz251_10 | mod / mod | mgun | mg34 | foresight3 |
| btr/np_sdkfz251_1/np_sdkfz251_16, car/np_sdkfz251_1/np_sdkfz251_16 | mod / mod | mgun3 | mg34 | foresight6 |
| btr/np_sdkfz251_1/np_sdkfz251_1_late | mod / mod | mgun1 | mg34 | foresight4 |
| btr/np_sdkfz251_1/np_sdkfz251_4 | mod / mod | mgun1 | mg34 | foresight4 |
| btr/np_sdkfz251_9 | mod / mod | mgun | mg34 | foresight3 |
| car/np_sdkfz251_1/np_sdkfz251_1_late_single | mod / mod | mgun1 | mg34 | foresight4 |
| car/np_sdkfz251_1/np_sdkfz251_hun | mod / mod | mgun1 | mg34 | foresight4 |
| tank_light/l35lf | mod / mod | flamer1 | l335f_flame | foresight4 |

## The 17 cm Kanone on the Moerser model [V files, T in game]

`17cm_kanone.def` and `morser18.def` use the same `morser.mdl` and differ only in ammo, the two weapons and the two joint speeds. The aim chain itself is square (cone, lean and yaw tilt 0, matrices orthonormal) and the mirrored `basis` bone solves exactly. Three small things are not in line. Each is too small to see at short range and shows as drift at long range, which fits the owner's report. The 21 cm has the same three; it fires at 560 m, the 17 cm at 760 m.

| # | What | Size | At 760 m | Fix (not applied) |
|---|---|---|---|---|
| 1 | The `gun` bone holds a yaw of 0.00115 rad (0.066 deg) that `foresight1`, `fx_210invers` and `visor` undo. The barrel mesh points 0.066 deg left of the shot line. | 0.066 deg | 0.87 m to the side (0.64 m at 560 m) | `gun` rotation to X(1,0,0) Y(0,0,-1) Z(0,1,0), its children to identity, then re-key `recoil.anm` and `gun_r.anm` |
| 2 | `{SpreadYadjust 0.5}` in `range_heavy_howitzer` (`set/stuff/gun/.presets`) lifts every shot by 0.5 deg. All 40 weapons on the `range_*_howitzer` presets have it; the game's own howitzers too. | 0.5 deg | lands 7.2 m long at 200 m, 4.1 m long at 560 m, 0.15 m short at 760 m | set `SpreadYadjust 0` in the presets (changes all 40 weapons) |
| 3 | `recoil.anm` slides `gun_stand` (the parent of the elevation bone) 0.635 m straight back and `gun` 0.568 m along the bore. With the gun raised the two do not cancel: the cradle sits off the bore line during recoil. | 0.45 m at 45 deg, 0.35 m at 33 deg, 0.07 m at 6 deg | seen as a jump of the barrel, gone at the end of the animation | remove the `gun_stand` track from `recoil.anm` |

State 2026-11-28: cause 2 is fixed (`SpreadYadjust` 0 in the five presets, BALANCE.md section 0t, undo tag spreadtilt-20261128, not run in the game). Causes 1 and 3 are not applied.

What each cause does to the shell: only cause 2 moves the point of impact. Cause 1 does not: the aim bone `foresight1` undoes the yaw of `gun`, and the trial shots of tools/gunaxis land with a miss of 0 at 20, 380 and 760 m; the 0.87 m is where the barrel mesh points, not where the shell goes (0.066 deg is 8 mm over a 7 m barrel). Cause 3 is seen only while the recoil animation plays, after the shell has left.

The figures of cause 2 in the table are from before the sky box workaround. With the far shots at 32.9 deg the old offset was, on flat ground [computed]: 5.8 m long at 760 m, 10 m long at 380 m (21 cm: 1.6 m at 560 m, 5.8 m at 280 m).

State 2026-11-28, later: cause 1 is fixed too (BALANCE.md section 0u, undo tag gunline-20261128, not run in the game). The sentence above that cause 1 is not applied is out of date. Measured on `gun.ply` with circle fits of the tube rings: front tube 0.0659 deg (+-0.0001) off the shot line in yaw before, 0.0001 after; pitch 0.007 (+-0.0075). The gap does not change with elevation (the elevation axis is square to the shot line). The `barrelDeg` field of tools/gunaxis (1.51, now 1.49) is a fitting artefact: its fit takes in the recuperator and the breech.

### What else separates cursor, barrel and shell (engine read 2026-11-28, sizes computed, not run in the game)

The owner sees the difference between where the mouse aims and where the gun points. Apart from the 0.066 deg above there is no fixed offset in the chain. What the engine does:

| What | Between | Size for the 17 cm | Code | Data key |
|---|---|---|---|---|
| Random spread: a point in a disk around the target, square to the arrival direction; the shell is launched through it, the barrel stays on the aim line | shell and barrel | typical 3 deg, worst 4.6 deg at 760 m (3.8 at 380 m) | game/entity/eWeaponShooterBullet.cpp:361-425 | radius table of `accuracy_howitzer` (22 m at 380 m, 26.5 m at 760 m), `zeroing_3` (x1 down to x0.6 after about 15 shots) |
| The disk on the ground is stretched along the range by 1 / sin(descent angle). The sky box workaround flattened the shots | shell and aim point | 3.5 times at 380 m, 1.84 times at 760 m (1.41 at 45 deg) | :389 | `{range 1040 760}` |
| Joint speed: the barrel lags the cursor; `{RestoreIKAfterAim}` puts the gun back to rest after aiming | barrel and cursor | carriage 5.7 deg/s, elevation 2.0 deg/s: about 16 s from rest to 32.9 deg | gem/anim/eBoneIK.cpp:439 | def `{bone "basis" {speed 0.002}}`, `gun_rot` 0.0007 |
| Fire gate: fires when the barrel is within the tolerance and RelaxationTime has run; the residual does not reach the shell | barrel and cursor | 0.1 deg, 1.3 m at 760 m | game/entity/eWeaponAimer.cpp:164-181 | `AimingTolerance 0.1`, `RelaxationTime 2` |
| Cursor pick in direct control: first hit of the camera ray (ground, tree, house, unit) | cursor and ground point | depends on the map | game/eGameControl.cpp:599-654 | none |
| `hit.anm` rolls `stand` by up to 0.87 deg for 11 frames | barrel and cursor | up to 0.5 deg sideways at 32.9 deg elevation | gem/anim/eBone.cpp:653-661 | the animation |

Ruled out in the code: a second pitch formula (barrel and shell share one solve, 45 deg x distance / the first `range` value; `{parameters "fg" {aimRange 760}}` does not reach it), the mirrored `basis` bone, a slope under the gun, a turn tolerance of the carriage. Needs a game run: while a burst is pending an AI range probe may overwrite the aim point (eWeaponAimer.cpp:703-705).

### The green aim dot in direct control (engine read 2026-11-28, not run in the game)

Owner, 2026-11-28: "when I'm aiming stationary the green dot for where the gun aims and the white dot where my mouse is are off".

- The dot is the ground hit of a trial shot: `eAimState::Update` (game/entity/eAimState.cpp:99) calls `eBulletShooter::Shoot` (game/entity/eWeaponShooterBullet.cpp:264-278), which traces from the aim bone's position along the aim bone's world X axis at the aimer's launch speed and gravity; the trace is the exact parabola (game/entity/eAimTrace.cpp:150-154), cast in chords that stray at most 0.1 m. The dot is drawn at the 0.15 s average of that point (game/control/eGC_Manual.cpp:494-510). No spread and no `SpreadYadjust` enter it. The weapon is the one of the current place (game/entity/eActorWeaponry.cpp:159).
- The aim solve for `aimtype adaptive` (game/entity/eWeaponAimers.cpp:234-258) takes the same origin, picks the pitch 45 deg x distance / first `range` value and solves the speed in closed form (`SolveThrow`, :713), with exact trigonometry (gem/math/eFastMath.h). The joints move at their speed and snap onto the solution (gem/anim/eBoneIK.cpp:537-548).
- So once the joints have arrived the dot is on the aim point: the code and the model leave no fixed offset [V code, T game]. A gap that stays while the mouse holds still is not explained by what was read. A gap that closes slowly is the joint speed: `gun_rot` 2.0 deg/s needs 16 s from rest to 32.9 deg, the yaw is paced to arrive together with it (ik_syncJoints, eBoneIK.cpp:268-290), and `{RestoreIKAfterAim}` puts the gun back to rest after aiming.
- A shot fired while the barrel is more than 1 deg off the solve flies along the barrel, to the green dot (eWeaponShooterBullet.cpp:326-340); within 1 deg it is solved through the aim point.
- To see it in the game: console variable `v_aimTraces` draws the trial path (eAimState.cpp:114).

Also on the shared model, short lived: `hit.anm` leans `stand` by 0.87 deg, `body_r.anm` and `gun_r.anm` start 2.9 and 3.9 deg off, and `gun_rot1` hangs on `gun_stand` and does not follow the elevation.

The earlier figure of a barrel 1.5 deg off the shot line was an artefact of fitting the barrel mesh and is withdrawn.

Other models, same check: `longtom_155mm`, `m115` and `bl72` carry a pitch of 0.21 deg and a cone of 0.059 deg (0.79 m at 760 m); `203b4` and `280br5` 0.70 deg; `m8_howitzer` 0.20 deg; `grille` 0.18 deg; `type41` 0.50 deg. `sfh18` and the Panther G are clean.

Since the sky box workaround the 17 cm fires its far shots at 32.9 deg instead of 45 (Finding 2b), so cause 3 is 0.35 m at max range.

## Other aim chain rows

| Flag | Unit(s) | Place | Detail | Vanilla |
|---|---|---|---|---|
| trial shot misses | tank_heavy/churchill_crocodile | flamer1 flame_thrower_tank | residual 2.399 deg, miss 0.83 m at 70 m | not in the game |
| trial shot misses | tank_medium/hetzer/flammpz38 | flamer1 flamer_t_ger | residual 1.836 deg, miss 2.04 m at 70 m | not in the game |
| trial shot misses | tank_medium/t34_3/ot_t34_3 | mgun1 flamer_t_rus | residual 8.277 deg, miss 9.06 m at 70 m | not in the game |
| scaled or skewed bone | btr/universal_carrier/wasp | flamer1 flamer_t_uk | mgun:scale 1.000/1.800/1.800 | not in the game |
| scaled or skewed bone | cannon/bredam31_stan/bredam31 | mgun hotchkiss_132 | turret:scale 1.000/1.000/0.800,body:scale 1.000/1.000/1.250 | not in the game |
| scaled or skewed bone | tank_heavy/churchill_mk_vii/churchill_mk_ix | gun 57mm_oqf | foresight1:mirrored,gun:mirrored+scale 1.000/0.760/0.760,turret:mirrored | not in the game |
| scaled or skewed bone | tank_light/matildamk1 | mgun17 1xsmokegun | foresight20:scale 0.586/1.000/1.000+skew 0.3462,smoke_dispenser:scale 2.290/1.000/1.000+skew 0.9651 | not in the game |
| scaled or skewed bone | tank_light/matildamk1 | mgun18 1xsmokegun | foresight21:scale 0.586/1.000/1.000+skew 0.3462,smoke_dispenser:scale 2.290/1.000/1.000+skew 0.9651 | not in the game |
| scaled or skewed bone | tank_light/toldi1/toldi1_rocket | gun weapon buzoganyveto | 215_base_rot:scale 0.996/1.000/0.996 | not in the game |
| scaled or skewed bone | tank_medium/grant_m3, tank_medium/grant_m3/grant_m3r | mgun browning_m19 | mgun:skew 0.0967 | same |
| scaled or skewed bone | tank_medium/grant_m3, tank_medium/grant_m3/grant_m3r | mgun2 browning_m19_optic | mgun01:skew 0.0967 | same |
| scaled or skewed bone | tank_medium/grant_m3, tank_medium/grant_m3/grant_m3r | mgun1 browning_m19 | foresight4:skew 0.0967 | same |
| barrel mesh off the shot line | btr/csaba39m | mgun1 gebauer_optic | 8.76 deg | not in the game |
| barrel mesh off the shot line | btr/csaba40m | mgun1 gebauer | 8.76 deg | not in the game |
| barrel mesh off the shot line | cannon/155mm_mle1917 | gun 155mm_c17s | 5.32 deg | not in the game |
| barrel mesh off the shot line | cannon/75mm_leig18 | gun 75mm_leig18 | 7.47 deg | not in the game |
| barrel mesh off the shot line | cannon/75mm_leig18 | gun1_2 75mm_leig18_2 | 7.47 deg | not in the game |
| barrel mesh off the shot line | cannon/pak38, cannon/pak38/pak38_elite, cannon/pak38/pak38_ger2 | gun 50mm_pak38 | 44.52 deg | same |
| barrel mesh off the shot line | cannon/pak44 | gun 128mm_pak44 | 45.37 deg | not in the game |
| barrel mesh off the shot line | cannon/pak44 | gun1_2 128mm_pak44_2 | 45.37 deg | not in the game |
| barrel mesh off the shot line | cannon/pak47 | gun 47mm_type1 | 44.52 deg | same |
| barrel mesh off the shot line | cannon/vickers_mgun | mgun vickers_mgun | 90 deg | same |
| barrel mesh off the shot line | mg_tripods/maxim_1910_30 | mgun rus_maxim_1910_30 | 44.52 deg | not in the game |
| barrel mesh off the shot line | tank_heavy/ho-ri_1 | mgun type97_mg | 5.88 deg | same |
| barrel mesh off the shot line | tank_light/ss-d, tank_light/ss-d/ss-ki, tank_light/ss-d/ss-ki_single | flamer2 flame_thrower_ssd | 10 deg | same |
| barrel mesh off the shot line | tank_light/tacam_t60 | gun 76mm_zis3 | 44.71 deg | not in the game |
| barrel mesh off the shot line | tank_medium/m4a2/m4a2_76w | gun 76mm_m1a2 | 44.52 deg | not in the game |
| barrel mesh off the shot line | tank_medium/m4a2/m4a2_76w | gun1_2 76mm_m1a2_2 | 44.52 deg | not in the game |
| barrel mesh off the shot line | tank_medium/m4a3e2_jumbo_76, tank_medium/m4a3e2_jumbo_76/m4a3e2_jumbo_76_vet | gun 76mm_m1a2 | 44.52 deg | same |
| barrel mesh off the shot line | tank_medium/m4a3e8 | gun 76mm_m1a2 | 44.52 deg | same |
| barrel mesh off the shot line | tank_medium/m4a3e8 | gun1_2 76mm_m1a2_2 | 44.52 deg | not in the game |
| barrel mesh off the shot line | tank_medium/zrinyi1 | gun 75mm_43m | 44.71 deg | not in the game |
| barrel mesh off the shot line | tank_medium/zrinyi2 | gun 105mm_40_43m | 44.68 deg | not in the game |

Flame throwers and smoke launchers are not judged by the 45 degree rule. 15 flame thrower places need more elevation than their limits give to reach their range on level ground (car/np_sdkfz251_1/np_sdkfz251_16, tank_light/ss-d, tank_light/ss-d/ss-ki, tank_light/ss-d/ss-ki_single, tank_medium/hetzer/flammpz38, tank_medium/t34_3/ot_t34_3): flammenwerfer_14 36 of 40 m, flame_thrower_ssd 34.4 of 40 m, flame_thrower_ssd 34 of 40 m, flame_thrower_ssd 33.2 of 40 m, flame_thrower_ssd 32.8 of 40 m, flamer_t_ger 70 of 70 m, flamer_t_rus 44.1 of 70 m.

The barrel check repeats 44.5 degrees on several unrelated cannons that share meshes: treat those rows as a weakness of the mesh axis fit, not as a fault [I].

## The Hetzer

| Unit | Place | Weapon | Joints (elevation / yaw) | Lean | Yaw tilt | Pitch | Limits | Range | Result |
|---|---|---|---|---|---|---|---|---|---|
| tank_medium/hetzer/flammpz38 | flamer1 | flamer_t_ger | gun_rot / gun_rot1 | 0 | 0 | 0 | -8 .. 11 | 70 | GA_PROBE_MISS,GA_NEEDS_TILT |
| tank_medium/hetzer | gun | 75mm_pak39 | gun_rot / gun_rot1 | 0 | 0 | 0 | -8 .. 11 | 200 | clean |
| tank_medium/hetzer/hetzer_ss | gun | 75mm_pak39 | gun_rot / gun_rot1 | 0 | 0 | 0 | -8 .. 11 | 200 | clean |
| tank_medium/hetzer_ger2 | gun | 75mm_pak39_vet | gun_rot1 / gun_rot2 | 1.736 | 1.3 | -2.6 | -5.14 .. 12.86 | 210 | GA_TILT |

`hetzer` and `hetzer_ss` are square and reach every simulated target inside the traverse. `hetzer_ger2` (the game's own model) has a 1.7 degree lean and a 1.3 degree yaw tilt and still reaches them. What the static check cannot see, and what a casemate gun meets most: the hull turning to bring the target into the narrow arc while the 0.1 degree gate waits, the trial shot hitting the unit's own hull, and slopes [I]. Test the Hetzer first when the tolerance is tried [T].

## Vehicle quirks against the Panther G

4784 findings from the existing checkers (donorfit, firecheck, refcheck, binhdr, movlint) and a structure comparison, of which 2378 are above cosmetic. Severities are inferred, nothing was run [I]. "Vanilla rate" is how often the game's own vehicles show the same finding; a high rate means the game lives with it. The table lists the kinds that are rare in vanilla (under 5%).

| Finding | Checker | Effect | Rows | Unit folders | In mod-only defs | Vanilla rate |
|---|---|---|---|---|---|---|
| DF_BONE_MISSING | donorfit | silent no-effect | 279 | 136 | 139 | 1.9% (19/1008) |
| DF_VOLUME_MISSING | donorfit | silent no-effect | 277 | 89 | 157 | 1.3% (13/1008) |
| WARN_ANM_BONE_MISSING | binhdr | silent no-effect | 163 | 64 | 145 | 1.5% (12/810) |
| WARN_BOARDER_BASE_UNKNOWN | refcheck | silent no-effect | 109 | 18 | 34 | 1.6% (16/1008) |
| DF_VISOR | donorfit | silent no-effect | 77 | 40 | 47 | 4.5% (45/1008) |
| DF_LINKBONE_MISSING | donorfit | silent no-effect | 65 | 45 | 36 | 3.9% (39/1008) |
| WARN_FILLING_GUN | donorfit | silent no-effect | 56 | 23 | 33 | 0.0% (0/1008) |
| DF_GUN_BASIS | donorfit | silent no-effect | 54 | 33 | 32 | 3.1% (31/1008) |
| DUP_BONE | census | silent no-effect | 36 | 32 | 33 | 0.1% (1/810) |
| FC_AIM_BONE | firecheck | silent no-effect | 29 | 17 | 15 | 1.5% (15/1008) |
| DF_AIM | donorfit | silent no-effect | 24 | 13 | 11 | 1.7% (17/1008) |
| ENTITY_REDEFINITION | refcheck | silent no-effect | 24 | 13 | 24 | 0.0% (0/1008) |
| DF_DOOR_MISSING | donorfit | silent no-effect | 23 | 16 | 7 | 1.9% (19/1008) |
| DF_CREW_PLACE_MISSING | donorfit | silent no-effect | 16 | 14 | 4 | 0.0% (0/1008) |
| REF_ITEM_UNKNOWN | refcheck | silent no-effect | 16 | 6 | 16 | 0.0% (0/1008) |
| FC_PLACE_AIM | firecheck | silent no-effect | 15 | 11 | 10 | 0.6% (6/1008) |
| DF_PIVOT | donorfit | silent no-effect | 11 | 3 | 11 | 0.4% (4/1008) |
| MOV_PIVOT_MISSING | movlint | silent no-effect | 10 | 3 | 10 | 0.5% (4/810) |
| DF_FORESIGHT_MISSING | donorfit | silent no-effect | 7 | 6 | 4 | 0.4% (4/1008) |
| DF_SHOOTER | donorfit | silent no-effect | 5 | 4 | 4 | 0.2% (2/1008) |
| DF_CREW_EXT | donorfit | silent no-effect | 5 | 3 | 3 | 0.2% (2/1008) |
| DF_CREW_SEATS | donorfit | silent no-effect | 5 | 3 | 3 | 0.3% (3/1008) |
| DF_FOLDER | donorfit | silent no-effect | 5 | 4 | 5 | 0.0% (0/1008) |
| MTX_SCALED | census | wrong look | 136 | 104 | 131 | 1.0% (8/810) |
| MTX_MIRRORED | census | wrong look | 83 | 61 | 56 | 1.0% (8/810) |
| MTX_SKEW | census | wrong look | 48 | 42 | 41 | 0.1% (1/810) |
| LACKS_WHEELS | census | wrong look | 13 | 12 | 13 | 1.1% (1/90) |
| SIZE_OUTLIER | census(scene) | wrong look | 10 | 10 | 10 | 0.0% (0/89) |
| POLY_MISSES_MESH | census | wrong look | 9 | 8 | 6 | 1.6% (13/810) |

Units with the most serious findings (from the census; one line each):

- `btr/m3`: t19 place `gun1_2` has no bone; m5's MG names a crew place "gunner" that does not exist; t15 visor bone missing; m5 has duplicate headlight bones.
- `car/np_sdkfz251_1`: a `{bone "turret"}` block for a bone the model lacks, a gun place with no bone, empty LinkBone names, no `pivot_back`, entity defined twice.
- `btr/m2halftrack`: `foresight4` and `foresight5` absent, so both MGs never fire; duplicate bones in `m4.mdl`; crew link bones missing.
- `tank_light/l35lf`: no turret or gun bones; the flamer's crew "commander" has no place.
- MG stands (`degtyarev_stan`, `browning_stan`, `mg42_stan`, `mg34_tower`, `bredasafat77_stan`): pattern-default foresight absent and a plain (non-turning) base.
- `marine/lcvp`: `foresight4` missing; doors and link bones of place15 and place16 missing.
- `tank_heavy/churchill_mk_vii`: mk_ix MG crew has no place; kangaroo has no gun or `gun_rot`.
- `cannon/2cm_flakvierling38`: four barrels but no `shooter00..` bones; plain base.
- `cannon/maxson`: gun place with no bone; plain base.
- `tank_heavy/kv85`: armour volumes turret1 to turret3 absent; rider seats and doors emit9, emit10 missing.
- `btr/sdkfz234_1`: MG aim bone missing; the gun's crew place is missing.
- `tank_light/ho-ni_3`: armour volumes engine1, engine2 absent; door emit3 missing.
- `tank_light/wespe`: armour volumes body7 to body9 absent; door emit2 missing.
- `tank_light/x/m3stuart_early_xx`: turret and `gun_rot` are plain bones, so the turret cannot turn.
- Not used by any def: `btr/lancia1zm/ff1.mdl` has `{limits}` on the plain bone `mgun3` (a crash if a def ever uses it); `btr/x/sdkfz222.mdl` names .vol and .anm files that do not exist.

## Finding 5: barrage guns against real range and muzzle velocity, per case [V files, sources vary]

Owner rule (2026-11-28): a barrage gun's range is its real max range at the game scale, reached at 45 degrees, and every weapon carries its real muzzle velocity. Checked for 67 weapons against published figures. The mod's scale is about 1/30 (median 1/29.8 for the howitzers, 1/30.2 for the direct barrage guns). Full table with sources: `robz-barrage-real.tsv`. Gravity was fitted on 2026-11-28 (table below); nothing else was changed.

What is off, by kind:
- **Direct barrage guns (`gun1_2`): gravity.** Range and muzzle velocity are already the real ones at 1/30. The range is reached at 25 to 30 degrees instead of 45 because the weapon's gravity is too low. The fitting value, with the real velocity and the 0.33 low arc factor kept, is a higher gravity (for example `76mm_zis3_2` 10 -> 11.67, `75mm_m3_2` 6 -> 7.00, `88mm_flak36_2` 12 -> 15.23).
- **A few ranges** are not real x 1/30: `150mm_sig33_2` 280 (157), `75mm_leig18_2` 250 (118), `76mm_m43_2` 265 (140), `150mm_type38_2` 290 (240), `75mm_type41_2` 300 (234), `75mm_dt_2` 440 (390), `155mm_gpf` 500 (650), `210mm_gun` on the 149 mm obice14940 560 (790).
- **A few velocities** are not the real ones: `76mm_m7_2` 800 (853), `skoda_75mm_gebirgskanone_2` 210 (349), the leIG 18 and Skoda base guns 380 (leIG real 210), `75mm_dt_2` copies the ZiS-3.
- **Howitzers with adaptive aim** all carry `speed 450`. The engine does not use it, so it changes nothing in play; the real values are in the table.
- **Capped by the shell ceiling:** `170mm_kanone_18` (real / 30 = 987 m), `149mm_obice` (790 m) and `128mm_pak44_2` (800 m at 45 degrees tops out at 200 m). These cannot have both the real range and a 45 degree launch.

### Gravity fitted (2026-11-28, owner: "They should reach their max range at 45 degrees. You are only adjusting gravity")

Gravity = launch speed x launch speed / (9.81 x max range), with the file's own speed and range, rounded down to 0.01 so the 45 degree range never falls below the max range. One line per weapon file, marked `GRAVFIT`; revert list: `robz-gravfit-revert.md`.

| Weapon | Units | Launch speed (m/s) | Max range (m) | Gravity old -> new | Range at 45 old -> new (m) | Worst roll top (m) | Margin at 40 m + 5 m (m) |
|---|---|---|---|---|---|---|---|
| `152mm_ml20a_2` | isu152,su152 | 216.15 | 580 | 8 -> 8.21 | 595.3 -> 580.1 | 144.8 | 13.2 |
| `152mm_ml20a_2_vet` | isu152_guard | 216.15 | 580 | 8 -> 8.21 | 595.3 -> 580.1 | 144.8 | 13.2 |
| `90mm_m3_m36_2` | m36,m36b1 | 270.6 | 580 | 10 -> 12.86 | 746.4 -> 580.4 | 144.7 | 12.8 |
| `90mm_m3_m36_2_vet` | m36_vet | 270.6 | 580 | 10 -> 12.86 | 746.4 -> 580.4 | 144.7 | 12.9 |
| `88mm_flak36_2` | np_sdkfz8_flak,flak36a,flak36a_fin | 270.6 | 490 | 12 -> 15.23 | 622 -> 490.1 | 122.3 | 34.8 |
| `88mm_flak37_2` | sdkfz8 | 270.6 | 490 | 12 -> 15.23 | 622 -> 490.1 | 122.3 | 34.9 |
| `88mm_flak18_2` | flak18a | 270.6 | 490 | 12 -> 15.23 | 622 -> 490.1 | 122.2 | 35.7 |
| `88mm_flak36_2_vet` | flak36a_vet | 270.6 | 490 | 12 -> 15.23 | 622 -> 490.1 | 122.2 | 35.7 |
| `76mm_m1a2_2` | m18,m4a1_76w,m4a1_76w_eng,m4a2_76w,m4a3e8,m4a3e8_fury | 264 | 450 | 12 -> 15.78 | 592 -> 450.2 | 112.3 | 45.2 |
| `76mm_m7_2` | m10wolverine,m10wolverine_42,m10wolverine_eng | 264 | 450 | 12 -> 15.78 | 592 -> 450.2 | 112.3 | 45.4 |
| `75mm_dt_2_elite` | elite_resita | 224.4 | 440 | 10 -> 11.66 | 513.3 -> 440.2 | 153.4 | 5.5 |
| `75mm_dt_2` | resita | 224.4 | 440 | 10 -> 11.66 | 513.3 -> 440.2 | 153.4 | 5.5 |
| `76mm_zis3_2` | zis3,zis3_41,zis3_42,su76 | 224.4 | 440 | 10 -> 11.66 | 513.3 -> 440.2 | 153.4 | 5.5 |
| `76mm_zis3_2_vet` | zis3_guard,su76_guard | 224.4 | 440 | 10 -> 11.66 | 513.3 -> 440.2 | 153.4 | 5.5 |
| `122mm_m30s_2` | su122 | 169.95 | 390 | 8 -> 7.54 | 368 -> 390.5 | 97.5 | 60.9 |
| `105mm_m4a3_2` | m4a3_105 | 155.76 | 380 | 6 -> 6.5 | 412.2 -> 380.5 | 94.9 | 62.8 |
| `75mm_m3_2` | m4sherman,m4a1,m4a1_eng,m4a2,m4a3_75,m4a3_zippo,m4a4,m4a4_tulip | 152.79 | 340 | 6 -> 6.99 | 396.6 -> 340.4 | 84.8 | 72.7 |
| `75mm_m2_2` | m8_howitzer,lvt4,m8 | 125.4 | 310 | 5 -> 5.17 | 320.6 -> 310.1 | 111.2 | 47.9 |
| `75mm_type41_2` | type41_mountaingun | 143.55 | 300 | 5 -> 7 | 420.1 -> 300.1 | 108 | 50.9 |

- Fitted below 45 degrees: `128mm_pak44_2` gravity 8 -> 9.51, max range at 31.13 degrees (the 45 degree fit would be 10.74); `75mm_type90_2` gravity 10 -> 10.25, max range at 43.39 degrees (the 45 degree fit would be 10.26). At 45 degrees their worst spread roll would go over the shell ceiling (Finding 2b).
- Not fitted: `290mm_mortar` (spigot mortar fired direct at 80 m, not a barrage gun).
- The fit uses the file's speed. Where that is not the real velocity (`76mm_m7_2` 800 against 853) the table below gives the value for the real one.
- The far end of the range now needs 45 degrees. The tilt of the whole unit is 45 minus its upper elevation limit: about 29 degrees for a Sherman, 34 for the ZiS-3 on its carriage. A target that stands higher than the gun at max range is out of reach.

### Against real data, per weapon

| Weapon | Unit(s) | Aim | Real gun | Real velocity (m/s) | File speed | Gravity | Real max range (m) | File range (m) | Scale | What is off | Value that would fit | Note |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 105mm_l31 | lefh18,wespe | adaptive | 10.5cm leFH 18 | 470 | range_medium_howitzer speed 450 | 5 | 10675 | 350 | 1/30.5 | MV | MV 450->470 (adaptive: engine ignores it) |  |
| 105mm_m2a1 | m2a1l,m7,np_t19 | adaptive | 105mm M2A1 | 472 | range_medium_howitzer speed 450 | 5 | 11270 | 380 | 1/29.7 | MV | MV 450->472 (adaptive: engine ignores it) |  |
| 105mm_m2a1_vet | m2a1l_vet | adaptive | 105mm M2A1 | 472 | range_medium_howitzer_us_vet speed 450 | 5 | 11270 | 380 | 1/29.7 | MV | MV 450->472 (adaptive: engine ignores it) |  |
| 105mm_type91 | t91_105m,ho-ni2 | adaptive | Type 91 10cm howitzer | 545 | range_medium_howitzer speed 450 | 5 | 10770 | 360 | 1/29.9 | MV | MV 450->545 (adaptive: engine ignores it) |  |
| 114mm_bl45 | bl45 | adaptive | BL 4.5in Medium Field Gun | 686 | range_medium_howitzer speed 450 | 5 | 18750 | 600 | 1/31.3 | MV | MV 450->686 (adaptive: engine ignores it) |  |
| 122mm_m30 | m30_1938 | adaptive | 122mm M-30 | 515 | range_medium_howitzer speed 450 | 5 | 11800 | 390 | 1/30.3 | MV | MV 450->515 (adaptive: engine ignores it) |  |
| 150mm_sfh18 | sfh18,hummel | adaptive | 15cm sFH 18 | 520 | range_heavy_howitzer speed 450 | 5 | 13250 | 440 | 1/30.1 | MV | MV 450->520 (adaptive: engine ignores it) |  |
| 152mm_bl6 | bl6 | adaptive | BL 6in 26cwt howitzer | 429 | range_heavy_howitzer speed 450 | 5 | 10430 | 350 | 1/29.8 | MV | MV 450->429 (adaptive: engine ignores it) |  |
| 152mm_d1 | d1 | adaptive | 152mm D-1 | 508 | range_heavy_howitzer speed 450 | 5 | 12400 | 410 | 1/30.2 | MV | MV 450->508 (adaptive: engine ignores it) |  |
| 152mm_ml20 | np_ml20 | adaptive | 152mm ML-20 | 655 | range_heavy_howitzer speed 450 | 5 | 17230 | 580 | 1/29.7 | MV | MV 450->655 (adaptive: engine ignores it) |  |
| 155mm_longtom | longtom_155mm | adaptive | 155mm Gun M1 Long Tom | 853 | range_heavy_howitzer speed 450 | 5 | 23220 | 760 | 1/30.6 | MV | MV 450->853 (adaptive: engine ignores it) |  |
| 155mm_longtom_vet | longtom_155mm_vet | adaptive | 155mm Gun M1 Long Tom | 853 | range_heavy_howitzer_us_vet speed 450 | 5 | 23220 | 790 | 1/29.4 | MV | MV 450->853 (adaptive: engine ignores it) |  |
| 155mm_m114 | m114 | adaptive | 155mm M1/M114 howitzer | 563 | range_heavy_howitzer speed 450 | 5 | 14955 | 500 | 1/29.9 | MV | MV 450->563 (adaptive: engine ignores it) |  |
| 155mm_m114_vet | m114_vet | adaptive | 155mm M1/M114 howitzer | 563 | range_heavy_howitzer_us_vet speed 450 | 5 | 14955 | 500 | 1/29.9 | MV | MV 450->563 (adaptive: engine ignores it) |  |
| 155mm_m12 | m12gmc | adaptive | 155mm M1918 (GPF) on M12 | 735 | range_heavy_howitzer speed 450 | 5 | 18375 | 650 | 1/28.3 | MV | MV 450->735 (adaptive: engine ignores it) |  |
| 155mm_m12_vet | m12gmc_vet | adaptive | 155mm M1918 (GPF) on M12 | 735 | range_heavy_howitzer_us_vet speed 450 | 5 | 18375 | 650 | 1/28.3 | MV | MV 450->735 (adaptive: engine ignores it) |  |
| 183mm_bl72 | bl72 | adaptive | BL 7.2in howitzer | 518-594 | range_heavy_howitzer speed 450 | 5 | 15500-17990 | 600 | 1/27.9 | MV | MV 450->556 (adaptive: engine ignores it) |  |
| 203mm_gun | 203b4 | adaptive | 203mm B-4 | 607 | range_heavy_howitzer speed 450 | 5 | 17890 | 600 | 1/29.8 | MV | MV 450->607 (adaptive: engine ignores it) |  |
| 203mm_m115 | m115 | adaptive | 8in M1/M115 howitzer | 587 | range_heavy_howitzer speed 450 | 5 | 16800 | 560 | 1/30.0 | MV | MV 450->587 (adaptive: engine ignores it) |  |
| 203mm_m115_vet | m115_vet | adaptive | 8in M1/M115 howitzer | 587 | range_heavy_howitzer_us_vet speed 450 | 5 | 16800 | 560 | 1/30.0 | MV | MV 450->587 (adaptive: engine ignores it) |  |
| 210mm_mrs18 | morser18 | adaptive | 21cm Mrs 18 | 565 | range_heavy_howitzer speed 450 | 5 | 16700 | 560 | 1/29.8 | MV | MV 450->565 (adaptive: engine ignores it) |  |
| 280mm_gun | 280br5 | adaptive | 280mm BR-5 mortar | 356 | range_heavy_howitzer + speed 420 | 5 | 10650 | 370 | 1/28.8 | MV | MV 420->356 (adaptive: engine ignores it) |  |
| 88mm_oqfmk2 | pdr25 | adaptive | QF 25-pdr Mk II | 532 | range_medium_howitzer speed 450 | 5 | 12253 | 410 | 1/29.9 | MV | MV 450->532 (adaptive: engine ignores it) |  |
| 88mm_oqfmk2_vet | pdr25_vet | adaptive | QF 25-pdr Mk II | 532 | range_medium_howitzer speed 450 | 5 | 12253 | 410 | 1/29.9 | MV | MV 450->532 (adaptive: engine ignores it) |  |
| skoda_75mm_gebirgskanone_2 | skoda_75mm_gebirgskanone | adaptive | Skoda 75mm M.15 mountain gun | 349 | range_medium_howitzer + speed s(210) | 6 | 7000-8250 | 250 | 1/30.5 | MV | MV 210->349 (adaptive: engine ignores it) | base gun speed 380 copied from 75mm M2 |
| 149mm_obice | m149 (Semovente 149/40) | adaptive | Cannone da 149/40 | 800 | range_heavy_howitzer speed 450 | 5 | 23700 | 710 | 1/33.4 | RANGE,MV,CAPPED | range 710->790; MV 450->800 (adaptive: engine ignores it) | real/30 = 790; near the ~810 ceiling |
| 149mm_obice_vet | m149_vet | adaptive | Cannone da 149/40 | 800 | range_heavy_howitzer speed 450 | 5 | 23700 | 710 | 1/33.4 | RANGE,MV,CAPPED | range 710->790; MV 450->800 (adaptive: engine ignores it) | real/30 = 790; near the ~810 ceiling |
| 170mm_kanone_18 | 17cm_kanone | adaptive | 17cm K 18 | 925 | range_heavy_howitzer speed 450 | 5 | 29600 | 760 | 1/38.9 | RANGE,MV,CAPPED | range 760->987; MV 450->925 (adaptive: engine ignores it) | real/30 = 987; near the ~810 ceiling |
| 150mm_type_89 | type_89 | adaptive | Type 89 15cm cannon | 735 | range_heavy_howitzer speed 450 | 5 | 18100 | 670 | 1/27.0 | RANGE,MV | range 670->603; MV 450->735 (adaptive: engine ignores it) |  |
| 155mm_gpf | 155gpf | adaptive | 155mm GPF | 735 | range_heavy_howitzer speed 450 | 5 | 19500 | 500 | 1/39.0 | RANGE,MV | range 500->650; MV 450->735 (adaptive: engine ignores it) |  |
| 210mm_gun@obice14940 | obice14940 | adaptive | Cannone da 149/40 (unit uses the 210mm weapon) | 800 | range_heavy_howitzer speed 450 | 5 | 23700 | 560 | 1/42.3 | RANGE,MV | range 560->790; MV 450->800 (adaptive: engine ignores it) | unit is Cannone 149/40 but carries the 210mm weapon (560) |
| 210mm_gun@obice210 | obice210 | adaptive | Obice da 210/22 | 560 | range_heavy_howitzer speed 450 | 5 | 15407 | 560 | 1/27.5 | RANGE,MV | range 560->514; MV 450->560 (adaptive: engine ignores it) |  |
| 150mm_sig33_2 | 15_cm_sig33 | adaptive | 15cm sIG 33 | 240 | range_heavy_howitzer + speed s(240) | 5 | 4700 | 280 | 1/16.8 | RANGE | range 280->157 |  |
| 150mm_sig33a | grille,sdkfz138_1 | adaptive | 15cm sIG 33 | 240 | range_heavy_howitzer + speed s(240) | 5 | 4700 | 280 | 1/16.8 | RANGE | range 280->157 |  |
| 150mm_type38_2 | ho-ro | adaptive | Type 38 15cm howitzer | 290 | range_heavy_howitzer + speed 290 | 5 | 7200 | 290 | 1/24.8 | RANGE | range 290->240 |  |
| 600mm_gun | karlthor | adaptive | 60cm Karl-Geraet 040 | 220 heavy/283 light | range_heavy_howitzer + speed 283 | 5 | 4320 heavy/6640 light | 310 | 1/21.4 | RANGE | range 310->221 | scale vs light shell; heavy shell 1/14 |
| 75mm_leig18_2 | 75mm_leig18 | adaptive | 7.5cm leIG 18 | 210 (charge 5; 212 some) | range_medium_howitzer + speed s(210) | 6 | 3550 | 250 | 1/14.2 | RANGE | range 250->118 | base gun speed 380 copied from 75mm M2 |
| 76mm_m43_2 | m43 | adaptive | 76mm regimental gun M1943 | 262 | range_medium_howitzer + speed s(262) | 6 | 4200 | 265 | 1/15.8 | RANGE | range 265->140 |  |
| 128mm_pak44_2 | pak44,jagdtiger | direct | 12.8cm PaK 44 (Jagdtiger +15) | 880 HE (750 other refs) | range_arty_lowarc + speed_lowarc mps(880) = 0.33x | 8 | 24410 | 800 | 1/30.5 | GRAVITY_OR_FACTOR,CAPPED | gravity 8->10.75 or factor 0.33->0.285 (range 800 at 45 deg, MV 880) | range45 1075, range = 74%; current arc: 45-deg range >819, apex >204.8 m; barrage mps 880 vs base fg 750; sources split 750/880 |
| 76mm_m1a2_2 | m18,M4 76mm Shermans | direct | 76mm M1 HE M42A1 (Sherman +25) | 823 (2700 ft/s) | range_arty_lowarc + speed_lowarc mps(800) = 0.33x + gravity 12 | 12 | 13400 (14650 yd) | 450 | 1/29.8 | GRAVITY_OR_FACTOR,ELEV_RANGE | gravity 12->16.71 or factor 0.33->0.280 (range 450 at 45 deg, MV 823) | range45 592, range = 76%; [I] gravity 12 puts 450 at 24.7 deg = Sherman 76 mount +25; the range itself = real 45-deg range /30 |
| 105mm_m4a3_2 | m4a3_105 | direct | 105mm M4 howitzer (Sherman mount +35) | 472 | range_arty_lowarc_low + speed_lowarc mps(472) = 0.33x | 6 | 11160 | 380 | 1/29.4 | GRAVITY_OR_FACTOR | gravity 6->6.51 or factor 0.33->0.317 (range 380 at 45 deg, MV 472) | range45 412, range = 92% |
| 122mm_m30s_2 | su122 | direct | 122mm M-30S (SU-122, +25 elev) | 515 | range_arty_lowarc + speed_lowarc mps(515) = 0.33x | 8 | 11800 | 390 | 1/30.3 | GRAVITY_OR_FACTOR | gravity 8->7.55 or factor 0.33->0.340 (range 390 at 45 deg, MV 515) | range45 368, range = 106%; range45 368 < 390: last 6% unreachable even at 45 |
| 75mm_m3_2 | M4 75mm Shermans (8) | direct | 75mm M3 tank gun HE M48 normal charge | 463 (1520 ft/s; super 604) | range_arty_lowarc_low + speed_lowarc mps(463) = 0.33x | 6 | 10424 (11400 yd; super 12802) | 340 | 1/30.7 | GRAVITY_OR_FACTOR | gravity 6->7.00 or factor 0.33->0.306 (range 340 at 45 deg, MV 463) | range45 397, range = 86% |
| 76mm_zis3_2 | zis3,zis3_41,zis3_42,su76 | direct | 76mm ZiS-3 OF-350 | 680 | range_arty_lowarc_low + speed_lowarc mps(680) = 0.33x + gravity 10 | 10 | 13290 | 440 | 1/30.2 | GRAVITY_OR_FACTOR | gravity 10->11.67 or factor 0.33->0.306 (range 440 at 45 deg, MV 680) | range45 513, range = 86% |
| 76mm_zis3_2_vet | zis3_guard,su76_guard | direct | 76mm ZiS-3 | 680 | inherits 76mm_zis3_2 | 10 | 13290 | 440 | 1/30.2 | GRAVITY_OR_FACTOR | gravity 10->11.67 or factor 0.33->0.306 (range 440 at 45 deg, MV 680) | range45 513, range = 86% |
| 88mm_flak18_2 | flak18a | direct | 8.8cm Flak 18 | 820 HE | range_arty_lowarc + speed_lowarc mps(820) = 0.33x + gravity 12 | 12 | 14860 | 490 | 1/30.3 | GRAVITY_OR_FACTOR | gravity 12->15.23 or factor 0.33->0.293 (range 490 at 45 deg, MV 820) | range45 622, range = 79% |
| 88mm_flak36_2 | flak36a,flak36a_fin,np_sdkfz8_flak | direct | 8.8cm Flak 36 | 820 HE | range_arty_lowarc + speed_lowarc mps(820) = 0.33x + gravity 12 | 12 | 14860 | 490 | 1/30.3 | GRAVITY_OR_FACTOR | gravity 12->15.23 or factor 0.33->0.293 (range 490 at 45 deg, MV 820) | range45 622, range = 79% |
| 88mm_flak36_2_vet | flak36a_vet | direct | 8.8cm Flak 36 | 820 | inherits 88mm_flak36_2 | 12 | 14860 | 490 | 1/30.3 | GRAVITY_OR_FACTOR | gravity 12->15.23 or factor 0.33->0.293 (range 490 at 45 deg, MV 820) | range45 622, range = 79% |
| 88mm_flak37_2 | sdkfz8 | direct | 8.8cm Flak 37 | 820 | inherits 88mm_flak36_2 | 12 | 14860 | 490 | 1/30.3 | GRAVITY_OR_FACTOR | gravity 12->15.23 or factor 0.33->0.293 (range 490 at 45 deg, MV 820) | range45 622, range = 79% |
| 90mm_m3_m36_2 | m36,m36b1 | direct | 90mm M3 HE M71 (M36 +20) | 823 (2700 ft/s) | range_arty_lowarc + speed_lowarc mps(820) = 0.33x + gravity 10 | 10 | 17880 (19560 yd) | 580 | 1/30.8 | GRAVITY_OR_FACTOR | gravity 10->12.96 or factor 0.33->0.290 (range 580 at 45 deg, MV 823) | range45 746, range = 78% |
| 90mm_m3_m36_2_vet | m36_vet | direct | 90mm M3 | 823 | inherits 90mm_m3_m36_2 | 10 | 17880 | 580 | 1/30.8 | GRAVITY_OR_FACTOR | gravity 10->12.96 or factor 0.33->0.290 (range 580 at 45 deg, MV 823) | range45 746, range = 78% |
| 75mm_dt_2 | resita | direct | 75mm Resita M1943 | HE not found; AP one-thousand-thirty | range_arty_lowarc_low + speed_lowarc mps(680) = 0.33x + gravity 10 | 10 | 11400-12000 | 440 | 1/26.6 | RANGE,GRAVITY_OR_FACTOR | range 440->390; gravity 10->13.16 or factor 0.33->0.288 (range 390 at 45 deg, MV 680) | range45 513, range = 86%; mps(680) and range 440 copied from zis3_2; Resita HE MV unsourced |
| 75mm_dt_2_elite | elite_resita | direct | 75mm Resita M1943 | HE not found; AP one-thousand-thirty | inherits 75mm_dt_2 | 10 | 11400-12000 | 440 | 1/26.6 | RANGE,GRAVITY_OR_FACTOR | range 440->390; gravity 10->13.16 or factor 0.33->0.288 (range 390 at 45 deg, MV 680) | range45 513, range = 86%; mps(680) and range 440 copied from zis3_2; Resita HE MV unsourced |
| 75mm_type41_2 | type41_mountaingun | direct | Type 41 75mm mountain gun | 435 | range_arty_lowarc_low + speed_lowarc mps(435) = 0.33x + gravity 5 | 5 | 7022 | 300 | 1/23.4 | RANGE,GRAVITY_OR_FACTOR | range 300->234; gravity 5->8.98 or factor 0.33->0.246 (range 234 at 45 deg, MV 435) | range45 420, range = 71% |
| 76mm_m7_2 | m10wolverine (3) | direct | 3in M7 (M5 ballistics) HE M42A1 (M10 +19.5) | 853 (2800 ft/s; 823 some) | range_arty_lowarc + speed_lowarc mps(800) = 0.33x + gravity 12 | 12 | 14700 | 450 | 1/32.7 | RANGE,MV,GRAVITY_OR_FACTOR | range 450->490; MV 800->853; gravity 12->16.48 or factor 0.33->0.282 (range 490 at 45 deg, MV 853) | range45 592, range = 76% |

Not sourced: the Resita HE velocity, the 290 mm Petard, the Type 97 90 mm mortar, ranges at the vehicles' own elevation limits. The 105 mm M4 and Type 91 figures are from memory.

## Finding 6: shots that leave more than 2 degrees off the aim [V read, T in game]

The owner saw shots leave more than 2 degrees away from where the gun aimed. The engine allows that in these ways:
- **Spread near 45 degrees.** The spread point is solved again at the fixed launch speed. Near 45 degrees a few metres of range offset become several degrees of pitch (10 m at 760 m is about 4.6 degrees), and the high solution can be taken (Finding 2b). This is the largest one for the long howitzers. The lower launch of Finding 2b removes the high pick for the 18 changed howitzer files.
- **`{burst {noaiming}}`.** All howitzer presets have it. Later shots of a burst fire from the frozen pose while the target is in range, without the aim check (`eWeaponShooterBullet.cpp:509-514`, `eWeaponAimer.cpp:74`).
- **The aim check is skipped** for later shots of any burst (`eWeaponShooterBullet.cpp:91-93`) and for a manual aim.
- **`SpreadYadjust`** tilts every shot up by a fixed angle (0.5 degrees on the howitzer presets); `SpreadXYRatio` stretches the pattern.
- **No solution** for the spread point: the shot is a plain cone around the gun's direction.
- **Launch point.** The shot can start from a `shooterNN` bone that is not the aim bone (`eWeaponShooterBullet.cpp:518-541`).
- The aiming tolerance itself is not the cause in RobZ: the gun patterns use 0.1 degrees (Finding 1). The engine default is 10 and the game's `gun.pattern` uses 2.

Which of these the owner saw needs the unit and the range [T].

## Not covered, not verified

- Nothing was run in the game. Every "never fires" or "lands short" statement is from geometry and the engine code [T].
- Flat ground and a level unit only: no slopes, no target above or below the gun, no moving target lead, no hull turn, no trial shot against the unit's own hull. The tables use ground at 40 m and 5 m of safety for the shell ceiling.
- The worst spread roll is modelled from the engine code, not measured: difficulty factor taken as 1, burst spread path and per-ammo blocks not modelled.
- The 45 degree rule was checked only on weapons with a real arc (barrage `_2` guns, howitzers, mortars). Flat main guns (range about 250 m against a 45 degree range of many km) are left out: 415 places.
- Which elevation limits are historical was not checked against sources. The 20 degree mark for a steep tilt is an assumption.
- Ranges are the weapon's default `{range}`; per-ammo range blocks are not read (the 18 changed files pin the per-ammo aim range to the old value).
- MGs filled from an inventory item are listed as held and not analysed. Hand weapons in `entity/inventory` were not audited.
- The mod's `1.pat` was probably not applied by the quirk census.
- Checker limits met in the census: donorfit could not judge 243 defs (variant defs with no `{game_entity}`, or a model only in the game paks); firecheck reads the def's own text, not its includes; the unit size checker judged no unit and was replaced by a simple size comparison.


### Green dot against the mouse on the 17 cm: open (2026-11-28, code read, not run in the game)

Owner: with the mouse held still in direct control the green aim dot and the white dot at the mouse are apart, seen at very long range; "it is something in the way the model is set up". Not found. No file of the mod was changed for this. State of the search, so it is not done twice:

How the model differs from the other cannons (read from the files):
- `basis` is the only yaw joint and has no limits. Same in 5 other cannon models: 75mm_leig18, 76mm_m1909, land_mattress, skoda_75mm_gebirgskanone, type4_200mm. 203b4 and 280br5 have `basis {limits 0 0}`; every other cannon has a revolute `turret`.
- Both defs have no `rotate_ik_Limit` in the extender, so the engine takes the limits off `basis` in fire mode (game/entity/eCannonExtender.cpp:582): the whole carriage, wheels and trail included, turns under the aim like a turntable at 5.7 deg/s. 80 cannon defs have `rotate_ik_Limit 0` (carriage locked, the crew turns the gun).
- The extender has no move workers, so the mode cannot be switched by order (eCannonExtender.cpp:414).
- `turret` and `stand` are plain bones. The aim bone `foresight1` sits about 150 units (7.5 m) from the yaw axis.
- The howitzer place has `{RestoreIKAfterAim}` and no `{Rotate}`; the direct place `gun1_2` has `{rotate}`. Both places drive the same two joints; the mode script enables one.

Read in the engine and found exact, so not the cause by the code:
- The aim direction is taken from the aim bone itself (game/entity/eWeaponAimers.cpp:197-262), so the 7.5 m lever and the 0.25 m bore offset give no parallax once the joints have arrived. The launch speed is solved for the exact curve through the aim point.
- The joint solve uses the current local matrix of every bone between the joints (gem/anim/eBoneIK.cpp:142-160): an animation pose or a tilt of the carriage is inside the solve. The ground tilt is on the unit, above `basis`.
- The trial shot behind the dot (game/entity/eAimTrace.cpp): no spread; the 50 m ceiling skip stays on the true curve; landing good to centimetres at 20 ms steps.
- Not involved: the hold-back copy of the model (soldiers only), `ResetIdleAims` (never called), `m_flightTime` (set, never read), point blank (under 4 m), `{noaiming}` (over 30 gun files have it), the joint pacing `ik_syncJoints`.

Still open, each needs the game: which way the dot is off (sideways or short/long), in which fire mode, how far, whether the 21 cm shows it, whether it stays on flat ground. Edge case found: on the direct place, once `basis` has turned past half a circle from rest the engine asks the chassis to turn (aim state 7, game/entity/eWeaponAimer.cpp:246) and the chassis of this unit turns slowly (`loco_nomove`, TurnTime 120: about 3 deg/s, inferred).
Test that would settle the model question: a copy of the unit with the usual setup (`turret` as the traverse joint, `rotate_ik_Limit 0`). If the gap is gone there, it is the root yaw joint.

Owner retest 2026-11-28 (packed copy in the game): "Seems to be fixed now with the 17cm." So the gap between the green dot and the mouse is gone with the three changes in place:
- far shots at 32.9 degrees in place of 45 (`{range 1040 760}`, undo tag skyfix-20261128);
- `SpreadYadjust` 0 in the howitzer presets (undo tag spreadtilt-20261128);
- the `gun` bone squared (undo tag gunline-20261128).
Which of the three did it is not established: they went into the game together. The search state above stays as a record; the "still open" list is closed unless the gap comes back.

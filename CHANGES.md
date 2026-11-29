Last updated: 2026-11-28

This file is a short summary of all work on RobZ Realism 1.31.0 since the import of the original mod; it is kept up to date with every change to the mod.

# RobZ Realism 1.31.0: changes

Baseline: the imported mod (git "Start (part N/28)"). Covered: 2026-11-16 to 2026-11-19, up to commit 2566d233a, plus the not yet committed work of 2026-11-19 evening (small shovel for every breed, 60 mm call-in price).
Every balance and gameplay value is listed in BALANCE.md. Nothing has been tested in the game yet.

## Small shovel: name, mass and model (2026-11-28, loose tree only, not run in the game)
- Owner: "replace the small_shovel entity with this model, localize it, set mass to 1kg."
- The small shovel now has a name in the inventory, "Small shovel", with a second tooltip line ("Infantry entrenching tool, 1 kg. Digs a shallow scrape to lie in."). Before, the game had no text for it and showed the raw key.
- It weighs 1 kg instead of 16 kg; each of the 844 breed files that carries it is 15 kg lighter. No price changed (the shovel is free).
- Model: the shovel is now a spade on its own, the model `inf_spade_rus` of GodnyMod (author Igetfer), in place of the vanilla shovel-and-sandbags kit. The item now points at the `small_shovel` entity and the entity at the item, so the model shows in the inventory, on the ground and in the hand. The eight files of the old kit copy were removed from the entity folder.
- Every value and file: BALANCE.md section 0z. Undo tag shovel-20261128.

## Gun elevation at the real limits of the gun on its mount (2026-11-28, loose tree only, not run in the game)
- Owner: "Yes, all four". Only elevation limits changed; ranges, speeds, gravity and traverse are as they were.
- M7 Priest (both entities): barrel -5/+50 -> -5/+35 (Mount M4); the aim bone `foresight1`, which added +-15 deg to the shot, fixed at 0. Shot -20/+65 -> -5/+35.
- Grille SdKfz 138/1: -3/+42 -> 0/+73. Grille Ausf. M (`tank_light/grille`, not one of the four, same vehicle and gun; owner: "Keep it"): -5/+60 -> 0/+73.
- 76 mm M1943: -8/+28 -> -8/+25. Skoda 75 mm M.15: -15/+25 -> -10/+50 (the first line had the wrong sign and was corrected the same day).
- Reach: the M7 howitzer mode no longer reaches 380 m without 8.7 deg of hull tilt (about 357 m on flat ground); M1943 about 203 of 265 m. The SdKfz 138/1 and the Skoda now reach their file range.
- Every value: BALANCE.md section 0y; sources: notes/robz-elevation-history.md. Undo tag elevhist-20261128.

## Every adaptive-aim weapon now on direct aim (2026-11-28, loose tree only, not run in the game)
- Owner: "make all of the adaptive aim howitzers direct"; infantry guns and the Type 4 30 cm mortar: "Yes they should be direct as well".
- 34 howitzer files: direct aim, `speed` 0.33 x the real muzzle velocity, `gravity` fitted so the range is reached at 45 deg (as the barrage group); seven sky box guns reach their range at 32.9 to 35.3 deg. Range unchanged.
- 6 infantry gun files: direct aim, speed 1 x real muzzle velocity kept, gravity fitted to 45 deg. Type 4 30 cm mortar: new group `mortar_direct`, range 265 and speed 100 kept.
- Rules: groups `howitzer` and `infantry_gun` on direct aim, new group `mortar_direct`, macros regenerated; the five howitzer presets now `{aimtype direct}`. Adaptive-aim files left: 0.
- Five units cannot elevate to the 43.71 deg the full range needs (worst: Skoda 75 mm, 250 -> about 192 m; 76 mm M43, 265 -> about 220 m), computed.
- Every value: BALANCE.md section 0x. Undo tag howdirect-20261128.

## Rocket artillery at one third of the real muzzle velocity (2026-11-28, loose tree only, not run in the game)
- Owner: "the rocket artillery feels really fast" and "Okay set them to 1/3 for the rocket artillery". Now in line with the barrage mode of the field guns (0.33 x real muzzle velocity).
- 19 rocket launcher files: `speed` 0.33 x the real muzzle velocity (47.85 to 117.15 m/s, was 145 to 355); `gravity` multiplied by 0.33 squared, so range, launch angle and the top of the arc stay and the flight takes about 3 times as long (Katyusha at 330 m: 1.18 -> 3.58 s, computed).
- Rules: group `rocket` `speed_scale` 1 -> 0.33; `scale_rocket` regenerated. AT launchers not changed.
- Every value: BALANCE.md section 0w. Undo tag rocketthird-20261128.

## Cannons hold a fixed traverse arc (2026-11-28, loose tree only, not run in the game)
- Rule (owner): no cannon turns in place on its own; each holds a fixed arc, set up like its related guns.
- 20 defs changed, traverse only: 21 cm Moerser 18 and 17 cm Kanone 18 (+-10 deg), 25-pdr and veteran (+-10 deg), Land Mattress (+-30 deg), Nebelwerfer 42 and sWG 41 (+-27 deg), Type 4 20 cm and elite (+-30 deg), Brixia 45 mm mortar (+-25 deg, every mode); carriage locked, own turret arc kept: Nebelwerfer 41 (2 defs), Raketenwerfer 43, Solothurn, 37 mm Bofors AT; carriage locked, mount keeps 360 deg or its model arc: 40 mm Bofors, 3.7 cm Flak 36, Breda 35, 2 cm Flak 38 on wheels, Type 98/2.
- Moerser, 17 cm and Land Mattress also got `{Rotate}` on the place `gun`, so the crew re-lays past the arc by itself as on the related guns.
- Still turning in place in single player and coop: 76 cannons whose lock is multiplayer only, as in the stock game. Owner decision 2026-11-28: the lock stays multiplayer only.
- Table in BALANCE.md (0v); survey and engine reading in notes/robz-cannon-traverse.md. Undo tag cannonarc-20261128.
- Second pass, same day (undo tag cannonarc2-20261128): owner "Make the model changes required. Light mortars can rotate 360." Seven models got a new vertical bone `traverse` above the carriage, so the carriage stays still in multiplayer and only the gun or launch frame turns: 21 cm Moerser 18 and 17 cm Kanone 18 (+-10 deg), 7.5 cm leIG 18 (+-12), Type 41 mountain gun (+-15), 76 mm M1909 (+-12, had no traverse before), Land Mattress (+-30), Nebelwerfer 42 (+-27), sWG 41 (+-27). Six animations re-based so their motion is unchanged; no mesh edited.
- Brixia 45 mm mortar: the +-25 deg lock of the first pass was taken out again (360 deg).
- Not changed: Skoda 75 mm Gebirgskanone (needs a mesh split) and Type 4 20 cm (needs two animations rebuilt); both keep their arc on the whole carriage. Open owner call: sWG 41, the real frame had no traverse.

## Hero cards: named after their titles, price lines above the squad heroes (2026-11-28, loose tree only, not run in the game)
- Rename: 161 of 171 hero cards are now `<title>_hero(<side>)`, e.g. `hero_tiger_ace(ger_ss)` -> `tiger_ace_hero(ger_ss)`, `hero1(usa)` -> `paradropped_m8_howitzer_hero(usa)`. The 31 Banzai cards share one title: `banzai_hero(jap)`, `banzai_2_hero(jap)` to `banzai_31_hero(jap)`. 10 cards named after an entity model are left.
- With the names: the text keys in `localization/desc/mod/hero` and `localization/info/mod/hero`, 591 picture files (moved, none copied), the Banzai pattern in `price_model.inc`, card names in comments. No value of a card changed. Undo tag heronames-20261128.
- Price lines: 84 `;{price {rule hero_squad} ...}` comment lines above the squad-based hero cards in the vehicles files (member sum from the breed prices; the cost stays in special points and is not compared). 19 lines carry a note on what is missing: breeds without a file, a breed without a price, vehicles outside the sum, member slots with count 0. Comments only. Undo tag heroprice-20261128.
- Full lists: notes/robz-hero-names.md.

## Buy card pictures: renamed cards find their picture again (2026-11-28, loose tree only, not run in the game by the tools)
- Fault: the cards renamed to `<name>(<side>)` (and `hero_...`) asked for a picture under the new name; the pictures were still under the old names, so 138 cards showed the stub picture. Seen by the owner in the SS hero menu.
- Fix: 582 picture files added to `interface/scene/unit_icon/` under the new card names for 147 cards (390 files copied inside the mod, 192 from the stock game). Old files kept. No card value changed.
- 9 of the 147 showed the stub before the rename too: a picture made for them sat under a name the card never used.
- 13 cards still have no picture; they had none before either. Full lists: notes/robz-card-pictures.md.
- Undo tag cardicons-20261128.

## 17 cm Kanone and 21 cm Moerser: barrel tube in line with the shot (2026-11-28, not run in the game)
- `entity/-vehicle/cannon/morser18/morser.mdl`: the `gun` bone held a yaw of 0.066 deg that its child bones undid, so the front tube pointed 0.87 m to the side of the shot line at 760 m. The bone is square now; the shot line and the volumes did not move. `recoil.anm` and `gun_r.anm` re-keyed to match. BALANCE.md section 0u.
- Undo tag gunline-20261128.

## Howitzer presets: the fixed upward tilt of every shot removed (2026-11-28, not run in the game)
- `set/stuff/gun/.presets`: `SpreadYadjust` 0.5 -> 0 in the five `range_*_howitzer` presets (38 weapons). The key tilted every shot up by 0.5 degrees on top of the aim solution, so shells landed long (17 cm Kanone: about 6 m at 760 m, about 10 m at 380 m). BALANCE.md section 0t.
- The random spread is unchanged.
- Undo tag spreadtilt-20261128.

## Rockets and launchers at their real muzzle velocity, three weapon fixes, PIAT arc (2026-11-28, not run in the game)
- Owner order: fix the three off weapons, drop the unused, give rockets their real muzzle velocity and adjust gravity to keep the scale, lower the PIAT arc by half the difference to the bazooka. Every value: BALANCE.md section 0r.
- 19 rocket launcher files: `speed` is the real muzzle velocity (145 to 355 m/s, was 100, 60 or 200); `gravity` multiplied by (new speed / old speed) squared, so range, launch angle and the top of the arc stay and only the flight time gets shorter. calliope and nebel were first put on the group gravity 3.
- 5 anti-tank launcher files the same way: bazooka 105 -> 81 (bazooka_m9 and doublebazooka follow), Panzerschreck 130 -> 110, Raketenwerfer 43 130 -> 140, Type 4 120 -> 160, Faustpatrone 30 -> 28.
- PIAT: new file `set/stuff/bazooka/piatrocket.weapon` (the mod had none, the stock file was used): gravity 2.5 -> 1.5246, launch angle at 75 m 9.29 -> 5.60 degrees.
- Zrinyi II gun `105mm_40_43m`: range 220 240 -> 190 190, speed 835 -> 448, damage values of the StuH 42 in place of those of the 10.5 cm K 18.
- Dropped: `nebel2.weapon`, `nebel3.weapon` (no unit fires them; undo tag unused-20261128).
- Rules: group `rocket` in `range_scale.rules.inc` now reads speed = real muzzle velocity, gravity = the arc of speed 100 with gravity 3 (`scale_rocket` takes the real range and the velocity). Tool: tools/rangescale, gravity mode `arc`.
- Undo tag rocketmv-20261128.

## Weapon scales by class, scale groups and scale macros (2026-11-28, not run in the game)
- Every weapon file (635, now 633) was put in a class and compared with real data: notes/robz-weapon-scales.md (13 groups, how each sets its range, speed and gravity, and every exception with its reason), data in notes/robz-weapon-scales-real.tsv.
- The groups are now a file in the mod that anyone can edit: `resource/properties/robz/range_scale.rules.inc` (no game exe reads it). Tool: tools/rangescale (`groups`, `calc`, `check`, `set`, `apply`, `doc`, `undo`), also as a card in the ARSENAL GUI and as MCP tools.
- New macros in `resource/properties/robz/range_scale.inc` (generated from the rules, included by the gun and reactive `.presets`): `("scale_barrage" real_m(13290) mps(680))` gives range, speed and the gravity that reaches the range at 45 degrees; `scale_howitzer`, `scale_infantry_gun`, `scale_mortar_heavy`, `scale_rocket` take the real max range.
- No weapon value changed, so BALANCE.md has no new entry. No weapon file calls the new macros yet. MACROS.md was made again.
- Two barrage files that no unit used were dropped from the mod (owner: drop the unused): `set/stuff/gun/90mm_m90_53_2` and `set/stuff/gun/155mm_long`. Undo tag unused-20261128.
- README.md (the Workshop page text) has a new block "Range scales": artillery 1/30 of the real max range at 45 degrees, tank and anti-tank guns about 1/8 of the real effective direct fire range, mortars about 1/10, rockets about 1/15, small arms and launchers by class.
- Four weapons are off their group rule and not changed yet (raketenwerfer43, 105mm_40_43m, calliope, nebel); proposed fixes are in notes/robz-weapon-scales.md.
- Undo tag rangescale-20261128 (the two `.presets` lines are marked `RANGESCALE`).
- Wording (owner, 2026-11-28): outside artillery a game range stands for the effective range against the weapon's typical target, not its maximum range. The group titles in `range_scale.rules.inc`, the Range scales block of README.md and notes/robz-weapon-scales.md say this now. No weapon value changed.
- Real data read from sources for 105mm_40_43m (448 m/s, 10.4 km; the file carries the values of the 10.5 cm K 18), calliope (M8 rocket, 3.7 to 4.2 km, 270 m/s) and nebel (28/32 cm rocket, 1.9 to 2.2 km, 145 m/s): notes/robz-weapon-scales.md, section State. The fixes are proposed there, not applied.

## Launch below 45 degrees for the units that hit the sky box (2026-11-28, not run in the game)
- Owner decision: "launch angle below 45 degrees only for sky box hitting units". The engine removes a shell above 204.8 m of world height, and gravity cannot lower an arc launched at 45 degrees (its top is a quarter of the range).
- Cause of the lost shells: near a 45 degree launch part of the spread rolls leave at 54 to 55 degrees and top out about 30% higher than the aimed arc. 20 howitzer places lost shells on the worst roll with the gun on ground up to 40 m (8 of them on ground at height 0).
- Howitzers: 18 weapon files in `set/stuff/gun` got a larger default aim range (`{range A R}`, max range unchanged), from the Long Tom (760 -> 1040) down to the 155 mm M114 (500 -> 565). The engine then fires the far shots at 32 to 40 degrees instead of 45. Per-ammo lines keep the old aim range for range marks, AI and damage falloff.
- Direct barrage guns: 128mm_pak44_2 gravity 8 -> 9.51 (max range at 31.13 degrees), 75mm_type90_2 gravity 10 -> 10.25 (max range at 43.39 degrees). This is the largest launch angle that keeps the worst roll under the ceiling.
- After the change the rescan finds no place that loses a shell. Five maps have ground above 40 m and are not covered.
- Every changed line is marked `SKYFIX`; revert list: notes/robz-skyfix-revert.md; values: BALANCE.md topic 0s; undo tag skyfix-20261128.

## Gravity of the direct barrage guns (2026-11-28, not run in the game)
- Owner ruling: a gun reaches its max range at 45 degrees, max ranges do not increase, only gravity is adjusted.
- 19 direct barrage weapons (`gun1_2`) got a fitted gravity, one marked line per file (`GRAVFIT`): for example ZiS-3 10 -> 11.66, Sherman 75 mm 6 -> 6.99, 88 mm Flak 12 -> 15.23, su122 8 -> 7.54. Range and launch speed are unchanged. Values: BALANCE.md topic 0g; revert list: notes/robz-gravfit-revert.md; undo tag gravfit-20261128.
- Two more guns would go over the shell ceiling at 45 degrees and were fitted below it (entry above).

## Gun aim chain audit and vehicle quirks (2026-11-28, audit only, not run in the game)
- Every weapon place on the vehicles, cannons, MG tripods and mortars (1196 places of 562 defs) was measured against the Panther G: aim bone, joints, tilt, limits, range. List: notes/robz-gunaxis.md, tables notes/robz-gunaxis.tsv, notes/robz-gunaxis-arty.tsv and notes/robz-vehicle-quirks.tsv.
- Owner rule (2026-11-28): max range is the scaled range at a 45 degree launch, reached by gun elevation plus tilt of the whole unit; short elevation limits are historical and by design. Against that rule: 41 places, mostly the `gun1_2` barrage guns, have a range of 71 to 92% of their 45 degree range (su122: 106%); 39 arc places and 15 flame throwers need tilt or cannot reach their range on level ground (by design for the guns).
- Shell ceiling: the engine removes a shell above 204.8 m of world height. The aimed arcs of the Long Tom (760 and 790 m) and the 17 cm Kanone (760 m) topped out 5 to 13 m under it on ground at height 0; with spread they went over it (entries above).
- Also found: all four gun patterns use an aiming tolerance of 0.1 degrees (the game uses 2); 63 places have a tilted aim chain the game does not have; 12 MG places name a foresight bone the model lacks; 15 places take their foresight from another weapon. The 17 cm Kanone shares its model with the 21 cm; three small things are out of line on it (a 0.066 degree yaw between barrel and shot line = 0.87 m at 760 m, a fixed 0.5 degree upward spread tilt on all howitzer presets, and a recoil animation that moves the cradle off the bore). They show only as drift at long range. Not fixed.
- Barrage guns against real data: range and muzzle velocity mostly are the real ones at a scale of 1/30; what is off for the direct barrage guns is gravity (range reached at 25 to 30 degrees, not 45). A few ranges and velocities differ. Per case: note, Finding 5, and notes/robz-barrage-real.tsv. Gravity was fitted (entry above); the ranges and velocities were not changed.
- Shots more than 2 degrees off the aim: causes are in the note, Finding 6.
- The gravity fit and the lower launch for the sky box units were applied (entries above). Other choices are in the note.

## Owner rulings of 2026-11-28: prices, veteran rifles, sequences, year folders (not committed, not run in the game)
- Price model: Panzerfaust add-on prices quartered; StG 44 family in carbines high; MG 42 in MG high; FG 42 in a new high auto rifle tier (owner confirmed); 7 new veteran rifles and the 1940-43 officers added. The model file is read by no game exe.
- Card rules in the model: scalings per card (ger2 elite Jaeger and elite Fallschirmjaeger 0.8, mechanized Gebirgsjaeger 0.9 with the Sd.Kfz. 250 add-on at the 251 price, Soviet partisans 0.88, sappers 1.2), buy sequences as percent of buy 1, one-man multipliers unchanged.
- New macros card_price / card_price_bare (units/_macros.inc): a card's pricing inputs inside (mod "price" ...), for the GUI and a later engine function. Three sample lines (elites_para, storm_mech_ost, smgsv4). No gameplay change intended; both exes must skip them [T].
- Veteran rifles: every bolt-action main weapon on a breed that starts at rank 2, 3 or 5, or has rifle skill 6 or higher, is the veteran rifle (17 + 48 breeds). 7 new veteran rifles. Each veteran rifle has one bolt class. svt40_s_vet made faster than its base.
- SS: the 7 breeds that had a free rank 1 (table ss, start 1) moved to the standard or elite table; higher start ranks kept.
- Infantry buy sequences: all 7 are now 5 buys of buy 1's squad, discount averaged over the 5. 9 new cards. The Type 89 discharger section is a stand-alone card. Texts and bot lists updated.
- 1940-43 officer cards cost 0 (were 200).
- soldiers.set: 21 duplicate price rows removed (first of each pair); prices unchanged.
- Year folders pilot: mp/ger/grenadier_stg_43 moved to mp/ger/43/; mp/ger/jager_rifle copied into mp/ger/42/ and mp/ger/43/ from a shared body. The full move is planned, not applied.
- Every value is in BALANCE.md, topic 0.

## Veteran and elite vehicles and cannons (2026-11-19)
- 16 veteran and elite tanks and cannons now follow the owner's rules: faster reload, start and turn, better gears, turret speeds.
- 13 gun files changed and 3 new vet / elite guns were added.
- Elite cannons have their own, harder-to-see vision terms and turn macros.

## Sniper rifles (2026-11-19)
- mosin_s bolt cycle 2.8 s -> 1.4 s.
- m1903a4_vet is now built on the real Springfield instead of a generic pattern (it had the Mosin model and no sound).

## Price model, small shovels and the 60 mm call-in (2026-11-19)
- A price model file and price comment lines were added for the price calculator. The game does not read the model file.
- Owner rules in the model: throwable CP a fifth of before, small shovel free, Panzerfaust charged by the chance of carrying it, Panzerfaust 100 in the high tier, fg42_sc an auto rifle, m3_carbine a special carbine. The 60 mm call-in keeps CP 5 (the earlier change to 2 is withdrawn).
- Every priced breed now carries exactly one small shovel: 800 breeds got one, and two Sturmgrenadier breeds that listed it twice now carry one. The shovel is free, so no price changed.
- One real price change: the 60 mm mortar call-in radioman (usa_devil_brigade_radio) now costs 20 MP instead of 75, as on the owner's sheet.
- Hero (SP) cards no longer get a computed MP comment line.

## Soldier breeds (2026-11-18 / 2026-11-19)
- All MP breeds (about 1200) were remapped to the owner's rules: skills, health and stamina by role and level, crew ladders, charge troops, leaders and assistants.
- 1159 breeds changed values. A second pass levelled squads, moved tank gun skill to crews, set stamina regeneration and split the Kaukopartio flamer.
- Kit bugs were fixed: wrong pistol ammo, wrong rifle on a Japanese MG assistant, odd ammo counts.
- Grenade items now use one naming form ("grenade X").

## Bug fixes in cards, vehicles and props (2026-11-17 / 2026-11-18)
- Squad cards: broken members removed, wrong breed names fixed, Japanese 1944-45 rifle squads use the Type 99 MG team.
- Price rows: two breeds that had no price got one; bogus rows removed.
- Vehicles: Fiat 35 trucks and crate8 supply boxes now resupply; wrong MG ammo and grenade names in some vehicle boxes fixed; Nimrod driver boarding fixed.
- 23 jungle and palm trees got their missing include back.
- Game presets: the super_persh unit limit now uses the right separator.
- SDK auto fixes changed the ricochet tables of ground, ice and water and the environment of three maps.

## Cleanup and file structure (2026-11-17 to 2026-11-19, no value change)
- Text files were reformatted and repeated blocks moved into shared macros (breeds, kits, guns, volumes, squad cards).
- Vet and elite guns now inherit from their base gun with `{from}`.
- Squad cards got unique names with the side in brackets; the bot scripts follow the new names.
- Each step was checked against a full macro expansion: no value changed.

## Localization (2026-11-16 to 2026-11-18)
- README added. Localization files split into smaller files and many texts fixed.
- Some card titles fixed, for example "Guards Bazooka team".

## Open
- Gravity fit and lower launch for the sky box units: not run in the game; to check, fire a ZiS-3 barrage at max range from a slope, and a Long Tom at max range from high ground while watching for lost shells. Open owner points for the guns: the few ranges and velocities off the real values, the three 17 cm fixes, ground height to design for (40 m used).
- Nothing of 2026-11-28 has been loaded in the game: starting the game from the tools was switched off. Open owner points: percent-list rule for sequences, 1940-43 officer cooldown and CP, type89_section cost, knee mortar first buy 40 against model 20, em3_vet priced below em3, split of shared card files per year.
- Nothing is verified in the game yet.
- Some effects are not determined (ricochet tables, map look, unit limit, two old prices, bolt tags). See BALANCE.md, "Not determined".
- One paratrooper breed (usa_elite_101st_para4) has a full kit, so its new shovel may be dropped in the game; this needs a test.
- The 60 mm call-in radioman still has CP 2 in the game, while the model says 5.

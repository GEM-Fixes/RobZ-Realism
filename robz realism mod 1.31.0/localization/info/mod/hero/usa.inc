; info.lng mod part: info/squad/* keys of cards under the hero button "Choose your special unit!", side usa
; 2026-12-10 owner: "Break the year copies up", "Max pen at max of its gun range" - card split, and howitzer texts: range of the gun, pen of its direct-fire weapon; rewritten by tools/carddesc
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- button hero, group h1 --
; [new] card "red_ball_express_hero(usa)" cost 1 lvl 1 | soldiers vehicle_supporter x6 | vehicles gmc_art, gmc_inf, ammo_box_us_special | tags all 42 43 44 45 hero | units/usa/vehicles_43-45.set:122
; carddesc v1 e2fbe3d2 2026-12-10
{"red_ball_express_hero(usa)" "Brings: GMC CCKW Heavy Ammo Truck, GMC CCKW Infantry Ammo Truck, Special-Shell Ammunition Crate (USA)\n GMC CCKW Heavy Ammo Truck: Supply truck, unarmoured, crew 2 | tows guns, resupplies ammunition nearby\n GMC CCKW Infantry Ammo Truck: Supply truck, unarmoured, crew 2, riders 10 | tows guns, resupplies ammunition nearby\n Special-Shell Ammunition Crate (USA): Ammunition crate, crew 2 | resupplies ammunition nearby"}
; -- button hero, group h2 --
; [new] card "heavy_rifle_squad_hero(usa)" cost 2 lvl 1 | soldiers usa_squadleader, usa_rifle x3, usa_rifle_grenadier x3, usa_mgun x2, usa_mgun_asst x2, usa_bazooker | tags infantry all inf_only 39 40 41 42 43 44 45 | units/usa/vehicles_43-45.set:124
; carddesc v1 30ce574b 2026-12-10
{"heavy_rifle_squad_hero(usa)" "Men 12 | Skill 3 (leader 4)\n Rifles: M1 Garand x9, M1 Garand w/ M7 Grenade Launcher x3, M1918 B.A.R. x2\n SMGs: Thompson M1A1\n AT: Bazooka M1A1 (8 rockets), M9A1 Anti-tank grenade (HEAT) ~3\n Grenades: Mk2 grenade x8, M2A1 Frag grenade ~18\n Smoke: ~4 | Tools: Small shovel x12, Shovel and bags x10\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
{"heavy_rifle_squad_43_hero(usa)" "Men 12 | Skill 3 (leader 4)\n Rifles: M1 Garand x9, M1 Garand w/ M7 Grenade Launcher x3, M1918 B.A.R. x2\n SMGs: Thompson M1A1\n AT: Bazooka M1A1 (8 rockets), M9A1 Anti-tank grenade (HEAT) ~3\n Grenades: Mk2 grenade x8, M2A1 Frag grenade ~18\n Smoke: ~4 | Tools: Small shovel x12, Shovel and bags x10\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- button hero, group h2561 --
; [new] card "marine_nightfighters_hero(usa)" cost 2 lvl 1 | soldiers usa_nightfighter_leader x3, usa_nightfighter_carbine x6 | tags infantry all inf_only 39 40 41 42 43 44 45 | units/usa/vehicles_43-45.set:126
; carddesc v1 3d330229 2026-12-10
{"marine_nightfighters_hero(usa)" "Men 9 | Skill 6 (3 leaders 7)\n Snipers: M2 Carbine w/ Nightfighting Scope x9\n Grenades: Mk2 grenade x9 | Smoke: 18\n Tools: Small shovel x9 | Builds: shovel scrape"}
; -- button hero, group h1654 --
; [new] card "paradropped_m8_howitzer_hero(usa)" cost 2 lvl 1 | soldiers usa_82ndairborne_carbine x2 | vehicles airborne_spawner_m8_howitzer | tags all 42 43 44 45 hero | units/usa/vehicles_43-45.set:128
; carddesc v1 26208e38 2026-12-10
{"paradropped_m8_howitzer_hero(usa)" "Brings: Airborne spawner m8 howitzer, 2 men\n Drop zone\n Men 2 | Skill 5\n Weapons: M1A1 Carbine x2"}
; -- button hero, group h1222 --
; [new] card "paradropped_m1_57mm_at_gun_hero(usa)" cost 3 lvl 1 | soldiers usa_82ndairborne_carbine x2 | vehicles airborne_spawner_m1_57mm | tags all 42 43 44 45 hero | units/usa/vehicles_43-45.set:131
; carddesc v1 a17011cd 2026-12-10
{"paradropped_m1_57mm_at_gun_hero(usa)" "Brings: Airborne spawner m1 57mm, 2 men\n Drop zone\n Men 2 | Skill 5\n Weapons: M1A1 Carbine x2"}
; -- button hero, group h3 --
; [new] card "m4a3r2_croc_hero(usa)" cost 4 lvl 1 | soldiers tankman x4, tankman2 | vehicles m4a3_zippo | tags all 44 45 hero flamethrower | units/usa/vehicles_43-45.set:133 | copy of m4a3_zippo (with crew)
; carddesc v1 b3e445b5 2026-12-10
{"m4a3r2_croc_hero(usa)" "Brings: M4A3R2 'Crocodile'\n Flame tank, heavy armour | Crew 5 | Riders 4\n Gun: 75mm M3 | range 190 m | pen 70 mm at 190 m (AP)\n Rounds: AP 38, HE 55, Smoke 10\n MGs: hull .30 cal M1919, roof .50 cal M2HB\n Flamer: Tank Flamethrower\n Notes: side skirts"}
; -- button hero, group h7 --
; [new] card "support_weapon_platoon_hero(usa)" cost 8 lvl 1 | soldiers vehicle_supporter x10 | vehicles 81mm_brandt_usa x2, m1_57mm x2, 30_browning_m1919a4 | tags all 42 43 44 45 hero | units/usa/vehicles_43-45.set:135
; carddesc v1 feed2860 2026-12-10
{"support_weapon_platoon_hero(usa)" "Brings: 2 x M1 81mm Mortar, 2 x M1 AT Gun, .30 cal M1919A4 Browning M2 Tripod\n M1 81mm Mortar: Medium mortar, crew 2 | M1 81mm mortar, range 265 m | HE 6, Smoke 12 | needs a tow\n M1 AT Gun: Medium AT gun, crew 2 | 57mm M1, range 190 m, pen 140 mm at 190 m (APCR) | AP 5, APCR 4, HE 5 | needs a tow\n .30 cal M1919A4 Browning M2 Tripod: Machine gun, crew 2 | MGs: .30 cal M1919A4 mounted"}
{"support_weapon_platoon_43_hero(usa)" "Brings: 2 x M1 81mm Mortar, 2 x M1 AT Gun, .30 cal M1919A4 Browning M2 Tripod\n M1 81mm Mortar: Medium mortar, crew 2 | M1 81mm mortar, range 265 m | HE 6, Smoke 12 | needs a tow\n M1 AT Gun: Medium AT gun, crew 2 | 57mm M1, range 190 m, pen 81 mm at 190 m (AP) | AP 14 | needs a tow\n .30 cal M1919A4 Browning M2 Tripod: Machine gun, crew 2 | MGs: .30 cal M1919A4 mounted"}
; -- button hero, group h5516 --
; [new] card "mechanized_marine_raiders_hero(usa)" cost 7 lvl 1 | soldiers tankman x6, tankman2 x2, usa_raiderchad x2, usa_raider x6, usa_raidergren x2, usa_raiderbar x6, usa_raiderasst x6, usa_raiderdemo x2 | vehicles lvt4 x2 | tags all 44 45 hero | units/usa/vehicles_43-45.set:137
; carddesc v1 1e90a6f3 2026-12-10
{"mechanized_marine_raiders_hero(usa)" "Brings: 2 x LVT(A)-4, 24 men\n Each: amtrac, light armour | Crew 4 | Riders 8\n Gun: 75mm M2 | range 180 m | pen 91 mm at 180 m (HEAT)\n Rounds: HEAT 5, HE 30, Smoke 10\n MGs: coaxial .30 cal M1919, hull .30 cal M1919, roof .50 cal M2HB\n Notes: open top, amphibious\n Men 24 | Skill 5 (leader 6, 1 man 6)\n Weapons: M1 Garand x14, M1918 B.A.R. x6, Thompson M1A1 w/ 50-round drum x2\n AT: Dynamite x14, M9A1 Anti-tank grenade (HEAT) ~2"}
; -- button hero, group h8 --
; [new] card "sherman_battlegroup_hero(usa)" cost 7 lvl 1 | soldiers tankman x20, tankman2 x5 | vehicles m4a3_75 x3, m4a3e8 x2 | tags all 44 45 hero | units/usa/vehicles_43-45.set:139
; carddesc v1 16908936 2026-12-10
{"sherman_battlegroup_hero(usa)" "Brings: 3 x M4A3 Sherman, 2 x M4A3E8(76)W Sherman\n M4A3 Sherman: Tank, heavy armour, crew 5, riders 4 | 75mm M3, range 190 m, pen 70 mm at 190 m (AP) | AP 38, HE 55, Smoke 10 | MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .50 cal M2HB | side skirts\n M4A3E8(76)W Sherman: Tank, heavy armour, crew 5, riders 4 | 76mm M1A2, range 200 m, pen 156 mm at 200 m (APCR) | AP 28, APCR 2, HE 36, Smoke 4 | MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .50 cal M2HB | side skirts"}
; -- button hero, group h88 --
; [new] card "m4a3e8_76_w_fury_hero(usa)" cost 8 lvl 1 | soldiers elite_tankman x4, elite_tankman2 | vehicles m4a3e8_fury | tags all 44 45 hero | units/usa/vehicles_43-45.set:140 | copy of m4a3e8_fury (with crew)
; carddesc v1 dc159c6d 2026-12-10
{"m4a3e8_76_w_fury_hero(usa)" "Brings: M4A3E8(76)W Sherman 'Fury'\n Tank, heavy armour | Crew 5 | Riders 4\n Gun: 76mm M1A2 | range 220 m | pen 144 mm at 220 m (APCR)\n Rounds: AP 26, APCR 4, HE 36, Smoke 4\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .50 cal M2HB\n Notes: side skirts"}
; -- button hero, group h10 --
; [new] card "veteran_m4a3e2_76_w_jumbo_hero(usa)" cost 10 lvl 1 | soldiers vet_tankman2, elite_101st_para3_asst, vet_tankman x4, vehicle_supporter x6 | vehicles m4a3e2_jumbo_76_vet, np_willys50 x2, np_willysat | tags all 45 hero | units/usa/vehicles_43-45.set:141
; carddesc v1 b7a94774 2026-12-10
{"veteran_m4a3e2_76_w_jumbo_hero(usa)" "Brings: M4A3E2(76)W Jumbo [Veteran], 2 x Willys MB Armored .50 cal M2HB, Willys AT, 1 men\n M4A3E2(76)W Jumbo [Veteran]: Assault tank, heavy armour, crew 5, riders 4 | 76mm M1A2, range 210 m, pen 150 mm at 210 m (APCR) | AP 38, APCR 8, HE 25 | MGs: coaxial browning_an_m2, hull .30 cal M1919, roof .50 cal M2HB, roof .30 cal M1919 | side skirts\n Willys MB Armored .50 cal M2HB: Car, unarmoured, crew 2 | MGs: main .50 cal M2HB | tows guns | side skirts\n Willys AT: Car, unarmoured, crew 2 | 2x Bazooka M1A1 | tows guns | side skirts\n Men 1 | Skill 6\n Weapons: M1 Garand"}
; -- button hero, group h111 --
; [new] card "veteran_90mm_gmc_m36_slugger_hero(usa)" cost 12 lvl 1 | soldiers vet_tankman x4, vet_tankman2 | vehicles m36_vet | tags all 44 45 hero | units/usa/vehicles_43-45.set:142 | copy of m36_vet (with crew)
; carddesc v1 ceb0c040 2026-12-10
{"veteran_90mm_gmc_m36_slugger_hero(usa)" "Brings: 90mm GMC M36 'Jackson' [Veteran]\n Heavy tank destroyer, medium armour | Crew 5 | Riders 4\n Gun: 90mm M3 | range 240 m | pen 200 mm at 240 m (APCR)\n Rounds: AP 32, APCR 4, HE 11\n MGs: roof .50 cal M2HB\n Notes: open top"}
{"veteran_90mm_gmc_m36_slugger_44_hero(usa)" "Brings: 90mm GMC M36 'Jackson' [Veteran]\n Heavy tank destroyer, medium armour | Crew 5 | Riders 4\n Gun: 90mm M3 | range 240 m | pen 130 mm at 240 m (AP)\n Rounds: AP 36, HE 11\n MGs: roof .50 cal M2HB\n Notes: open top"}
; -- button hero, group h9 --
; [new] card "two_m7_priest_artillery_tanks_hero(usa)" cost 14 lvl 1 | soldiers tankman x8, tankman2 | vehicles m7 x2 | tags all artillery 42 43 44 45 hero | units/usa/vehicles_43-45.set:144
; carddesc v1 8efda2e9 2026-12-10
{"two_m7_priest_artillery_tanks_hero(usa)" "Brings: 2 x M7 Priest\n Each: medium self-propelled howitzer, medium armour | Crew 4\n Gun: 105mm M2A1 | range 380 m | pen 115 mm at 380 m (HEAT)\n Rounds: HEAT 4, HE 12, Smoke 6\n MGs: roof .50 cal M2HB\n Notes: open top, no turret"}
; -- button hero, group h11 --
; [new] card "veteran_m26_pershing_hero(usa)" cost 14 lvl 1 | soldiers vet_tankman x4, vet_tankman2 | vehicles m26_pershing_vet | tags all 45 hero | units/usa/vehicles_43-45.set:146 | copy of m26_pershing_vet (with crew)
; carddesc v1 e0e0ef6e 2026-12-10
{"veteran_m26_pershing_hero(usa)" "Brings: M26 Pershing [Veteran]\n Tank, heavy armour | Crew 5 | Riders 4\n Gun: 90mm M3 | range 240 m | pen 200 mm at 240 m (APCR)\n Rounds: AP 43, APCR 6, HE 25\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .50 cal M2HB\n Notes: side skirts"}
; -- button hero, group sp --
; [new] card "super_pershing_hero(usa)" cost 18 lvl 1 | soldiers tankman x4, tankman2 | vehicles m26e4 | tags all 45 hero heavy super_persh | units/usa/vehicles_43-45.set:147 | copy of m26e4 (with crew)
; carddesc v1 f9e1d488 2026-12-10
{"super_pershing_hero(usa)" "Brings: M26E4 'Super Pershing'\n Tank, heavy armour | Crew 5 | Riders 4\n Gun: 90mm M15 | range 250 m | pen 231 mm at 250 m (APCR)\n Rounds: AP 45, APCR 4, HE 25\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .50 cal M2HB\n Notes: side skirts"}
; -- button hero, group h13 --
; [new] card "one_veteran_155mm_gmc_m12_hero(usa)" cost 12 lvl 1 | soldiers tankman x2, tankman2 | vehicles m12gmc_vet | tags all 42 43 44 45 hero artillery | units/usa/vehicles_43-45.set:151 | copy of m12gmc_vet (with crew)
; carddesc v1 b55bfa32 2026-12-10
{"one_veteran_155mm_gmc_m12_hero(usa)" "Brings: 155mm Gun Motor Carriage M12 [Veteran]\n Heavy self-propelled howitzer, medium armour | Crew 2\n Gun: 155mm M12 | range 650 m | direct fire to 210 m, pen 149 mm at 210 m (AP)\n Rounds: AP 2, HE 6, Smoke 6\n Notes: open top"}
; ==== 2026-12-26 owner: "Do the buy menus and their parts", "Add the sp buy cards to the other years": cards of the 1941 to 1945 buy menus ====
; -- group h_ammunition_supply_column --
; [new] card "ammunition_supply_column_hero(usa)" cost 1.0 lvl 1 | soldiers vehicle_supporter x6 | vehicles gmc_art, gmc_inf, ammo_box_us_special | tags usa hero 42 | units/usa/vehicles_42.set:94
; carddesc v1 e2fbe3d2 2026-12-26
{"ammunition_supply_column_hero(usa)" "Brings: GMC CCKW Heavy Ammo Truck, GMC CCKW Infantry Ammo Truck, Special-Shell Ammunition Crate (USA)\n GMC CCKW Heavy Ammo Truck: Supply truck, unarmoured, crew 2 | tows guns, resupplies ammunition nearby\n GMC CCKW Infantry Ammo Truck: Supply truck, unarmoured, crew 2, riders 10 | tows guns, resupplies ammunition nearby\n Special-Shell Ammunition Crate (USA): Ammunition crate, crew 2 | resupplies ammunition nearby"}
; -- group h_marine_scout_snipers --
; [new] card "marine_scout_snipers_hero(usa)" cost 1.0 lvl 1 | soldiers marine_sniper x2, marine_03 x2 | tags frontline_cp infantry usa hero 42 | units/usa/vehicles_42.set:98
; carddesc v1 160f1361 2026-12-26
{"marine_scout_snipers_hero(usa)" "Men 4 | Skill 4\n Rifles: M1903A4 Springfield w/ M73 Scope x2, M1903A3 Springfield x2\n Grenades: Mk2 grenade x8 | Smoke: 4\n Tools: Shovel and bags x2\n Builds: foxhole (shallow, deep), breastwork"}
; -- group h_marine_garand_squad --
; [new] card "marine_garand_squad_hero(usa)" cost 2.0 lvl 1 | soldiers usa_marine_rifle x8, usa_marine_bar x2, usa_marine_barassist x2 | tags frontline_cp infantry usa hero 42 | units/usa/vehicles_42.set:102
; carddesc v1 7f63be89 2026-12-26
{"marine_garand_squad_hero(usa)" "Men 12 | Skill 4\n Rifles: M1 Garand x10, M1918 B.A.R. x2 | AT: Dynamite x8\n Grenades: Mk2 grenade x24 | Smoke: 16\n Tools: Shovel and bags x12, Small shovel x12\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- group h_bataan_carrier_section --
; [new] card "bataan_carrier_section_hero(usa)" cost 2.0 lvl 1 | soldiers vehicle_supporter x4 | vehicles universal_carrier, universal_carrier | tags usa hero 42 | units/usa/vehicles_42.set:105
; carddesc v1 270a52af 2026-12-26
{"bataan_carrier_section_hero(usa)" "Brings: 2 x Universal Carrier\n Each: troop carrier, light armour | Crew 2 | Riders 2\n MGs: hull Bren\n Does: tows guns\n Notes: open top"}
; -- group h_paradropped_m8_howitzer --
; [new] card "paradropped_m8_howitzer_42_hero(usa)" cost 2.0 lvl 1 | soldiers eliteb x2 | vehicles airborne_spawner_m8_howitzer | tags usa hero 42 | units/usa/vehicles_42.set:108
; carddesc v1 bd23d782 2026-12-26
{"paradropped_m8_howitzer_42_hero(usa)" "Brings: Dropzone with M8 howitzer, 2 men\n Drop-zone\n Drops: M8 howitzer\n Men 2 | Skill 5\n Weapons: M1 Garand x2"}
; -- group h_engineer_flamethrower_sq --
; [new] card "engineer_flamethrower_squad_hero(usa)" cost 2.0 lvl 1 | soldiers usa_engineer_squadleader, flamer x2, flamer2_m1 x2, usa_engineer x4, bazooker, bazooker2 | tags frontline_cp infantry usa hero 42 | units/usa/vehicles_42.set:112
; carddesc v1 5ce5ebe0 2026-12-26
{"engineer_flamethrower_squad_hero(usa)" "Men 11 | Skill 3 (leader 4)\n Rifles: M1 Garand x9 | Flame: M2 Flamethrower x2\n AT: Bazooka M1A1 (8 rockets), AT mine x4\n Grenades: Mk2 grenade x16, Satchel charge x8 | Smoke: ~5\n Mines: AP mine x16\n Tools: Shovel and bags x2, Small shovel x5, Trench shovel x8\n Builds: foxhole (shallow, deep, big), long trench, breastwork, shovel scrape"}
; -- group h_dual_m6_37mm_gmc --
; [new] card "dual_m6_37mm_gmc_hero(usa)" cost 3.0 lvl 1 | soldiers vehicle_supporter x8 | vehicles dodgewc55, dodgewc55 | tags usa hero 42 | units/usa/vehicles_42.set:115
; carddesc v1 582593db 2026-12-26
{"dual_m6_37mm_gmc_hero(usa)" "Brings: 2 x Dodge WC-55\n Each: car, unarmoured | Crew 4\n Gun: 37mm M6 | range 180 m | pen 57 mm at 180 m (AP)\n Rounds: AP 25, HE 60\n MGs: main Vickers K (VGO)\n Does: tows guns"}
; -- group h_marine_special_weapons_s --
; [new] card "marine_special_weapons_section_hero(usa)" cost 4.0 lvl 1 | soldiers vehicle_supporter x8 | vehicles np_t15, m3cannon, m3cannon | tags usa hero 42 | units/usa/vehicles_42.set:118
; carddesc v1 88d49218 2026-12-26
{"marine_special_weapons_section_hero(usa)" "Brings: T15 75mm GMC, 2 x M3 AT Gun\n T15 75mm GMC: Armoured vehicle, light armour, crew 4 | 75mm M1897A4, range 190 m, pen 70 mm at 190 m (AP) | AP 35, HE 24 | tows guns | open top\n M3 AT Gun: Light AT gun, crew 2 | 37mm M3, range 180 m, pen 57 mm at 180 m (AP) | AP 6, HE 5 | needs a tow"}
; -- group h_m3_stuart_platoon --
; [new] card "m3_stuart_platoon_hero(usa)" cost 5.0 lvl 1 | soldiers tankman x9, tankman2_th x3 | vehicles m3stuart_early, m3stuart_early, m3stuart_early | tags usa hero 42 | units/usa/vehicles_42.set:121
; carddesc v1 99dfed95 2026-12-26
{"m3_stuart_platoon_hero(usa)" "Brings: 3 x M3 Stuart\n Each: tank, medium armour | Crew 4\n Gun: 37mm M6 | range 180 m | pen 57 mm at 180 m (AP)\n Rounds: AP 70, HE 32\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919 x2"}
; -- group h_philippine_155mm_gpf_gun --
; [new] card "philippine_155mm_gpf_gun_hero(usa)" cost 6.0 lvl 1 | soldiers vehicle_supporter x2 | vehicles 155gpf | tags usa hero 42 | units/usa/vehicles_42.set:124
; carddesc v1 c4db8a2d 2026-12-26
{"philippine_155mm_gpf_gun_hero(usa)" "Brings: 155mm GPF\n Heavy field gun | Crew 2\n Gun: 155mm Howitzer | range 500 m\n Rounds: HE 6\n Notes: needs a tow"}
; -- group h_marine_raider_platoon --
; [new] card "marine_raider_platoon_hero(usa)" cost 6.0 lvl 1 | soldiers usa_raider x3, usa_raider_smg x9, usa_raiderbar x9, usa_raiderasst x9 | tags frontline_cp infantry usa hero 42 | units/usa/vehicles_42.set:128
; carddesc v1 8bc132c4 2026-12-26
{"marine_raider_platoon_hero(usa)" "Men 30 | Skill 5\n Rifles: M1 Garand x12, M1918 B.A.R. x9\n SMGs: Thompson M1A1 x9 | AT: Dynamite x3\n Grenades: Mk2 grenade x60 | Smoke: ~60\n Tools: Small shovel x30 | Builds: shovel scrape"}
; -- group h_support_weapon_platoon --
; [new] card "support_weapon_platoon_42_hero(usa)" cost 7.0 lvl 1 | soldiers vehicle_supporter x10 | vehicles 81mm_brandt_usa, 81mm_brandt_usa, m3cannon, m3cannon, 30_browning_m1919a4 | tags usa hero 42 | units/usa/vehicles_42.set:131
; carddesc v1 b6a6dc89 2026-12-26
{"support_weapon_platoon_42_hero(usa)" "Brings: 2 x M1 81mm Mortar, 2 x M3 AT Gun, .30 cal M1919A4 Browning M2 Tripod\n M1 81mm Mortar: Medium mortar, crew 2 | M1 81mm mortar, range 265 m | HE 6, Smoke 12 | needs a tow\n M3 AT Gun: Light AT gun, crew 2 | 37mm M3, range 180 m, pen 57 mm at 180 m (AP) | AP 6, HE 5 | needs a tow\n .30 cal M1919A4 Browning M2 Tripod: Machine gun, crew 2 | MGs: .30 cal M1919A4 mounted"}
; -- group h_m3_lee_platoon --
; [new] card "m3_lee_platoon_hero(usa)" cost 7.0 lvl 1 | soldiers tankman x12, tankman2_th x3 | vehicles grant_m3, grant_m3, grant_m3 | tags usa medium hero 42 | units/usa/vehicles_42.set:134
; carddesc v1 31ce056d 2026-12-26
{"m3_lee_platoon_hero(usa)" "Brings: 3 x M3 Lee\n Each: self-propelled gun, medium armour | Crew 5 | Riders 4\n Gun: 75mm M3 | range 190 m | pen 69 mm at 190 m (AP)\n Rounds: AP 50, HE 27\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .30 cal M1919\n 2nd gun: 37mm M5 | AP 30, HE 27\n Notes: no turret"}
; -- group h_two_105mm_howitzers_with --
; [new] card "two_105mm_howitzers_with_tractors_hero(usa)" cost 8.0 lvl 1 | soldiers vehicle_supporter x8 | vehicles m2a1l, m2a1l, m3_usa, m3_usa | tags usa artillery hero 42 | units/usa/vehicles_42.set:137
; carddesc v1 bd22930c 2026-12-26
{"two_105mm_howitzers_with_tractors_hero(usa)" "Brings: 2 x M2A1 L towed by 2 x M3A1\n M2A1 L: Medium field howitzer, crew 2 | 105mm M2A1, range 380 m, pen 115 mm at 380 m (HEAT) | HEAT 4, HE 8, Smoke 8 | needs a tow\n M3A1: Armoured vehicle, light armour, crew 2 | MGs: main .50 cal M2HB | tows guns, resupplies ammunition nearby | open top"}
; -- group h_sherman_battlegroup --
; [new] card "sherman_battlegroup_42_hero(usa)" cost 15.0 lvl 1 | soldiers tankman x20, tankman2_th x5 | vehicles m4a1, m4a1, m4a1, m4a1, m4a1 | tags usa hero 42 | units/usa/vehicles_42.set:140
; carddesc v1 b2d100f5 2026-12-26
{"sherman_battlegroup_42_hero(usa)" "Brings: 5 x M4A1 Sherman\n Each: tank, heavy armour | Crew 5 | Riders 4\n Gun: 75mm M3 | range 190 m | pen 70 mm at 190 m (AP)\n Rounds: AP 37, HE 44, Smoke 6\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .50 cal M2HB\n Notes: side skirts"}
; -- group h_two_m7_priest_artillery_ --
; [new] card "two_m7_priest_artillery_tanks_42_hero(usa)" cost 16.0 lvl 1 | soldiers tankman x6, tankman2_th x2 | vehicles m7, m7 | tags usa artillery hero 42 | units/usa/vehicles_42.set:143
; carddesc v1 8efda2e9 2026-12-26
{"two_m7_priest_artillery_tanks_42_hero(usa)" "Brings: 2 x M7 Priest\n Each: medium self-propelled howitzer, medium armour | Crew 4\n Gun: 105mm M2A1 | range 380 m | pen 115 mm at 380 m (HEAT)\n Rounds: HEAT 4, HE 12, Smoke 6\n MGs: roof .50 cal M2HB\n Notes: open top, no turret"}
; -- group h_veteran_ranger_snipers --
; [new] card "veteran_ranger_snipers_hero(usa)" cost 1.0 lvl 1 | soldiers usa_ranger_sniper x2, usa_ranger_garand | tags frontline_cp infantry usa hero 43 | units/usa/vehicles_43-45.set:144
; carddesc v1 57d805d4 2026-12-26
{"veteran_ranger_snipers_hero(usa)" "Men 3 | Skill 6\n Rifles: M1903A4 Springfield w/ M73 Scope [Veteran] x2, M1 Garand\n AT: Dynamite x2 | Grenades: Mk2 grenade x6\n Smoke: ~2 | Tools: Small shovel x3\n Builds: shovel scrape"}
; -- group h_m18_section --
; [new] card "m18_section_hero(usa)" cost 2.0 lvl 1 | soldiers usa_squadleader, usa_m18 x2, usa_m18_ldr x2, usa_rifle | tags frontline_cp infantry usa hero y45 | units/usa/vehicles_43-45.set:150
; carddesc v1 3175d8ac 2026-12-26
{"m18_section_hero(usa)" "Men 6 | Skill 3 (leader 4)\n Rifles: M1 Carbine x2, M1 Garand x3 | SMGs: Thompson M1A1\n AT: M18 Recoilless Rifle x2 | Grenades: Mk2 grenade x8\n Smoke: ~4 | Tools: Small shovel x6, Shovel and bags\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- group h_marine_pillbox_assault_s --
; [new] card "marine_pillbox_assault_squad_hero(usa)" cost 3.0 lvl 1 | soldiers usa_marine_rifle, usa_marine_flam x3, usa_raider_smg x3, usa_raider_dem_t x4, usa_marine_bar x2, usa_marine_barassist x2 | tags frontline_cp infantry usa hero 43 | units/usa/vehicles_43-45.set:160
; carddesc v1 e47b03c5 2026-12-26
{"marine_pillbox_assault_squad_hero(usa)" "Men 15 | Skill 4 (7 men 5)\n Rifles: M1 Garand x3, M1918 B.A.R. x2\n SMGs: Thompson M1A1 x7 | Flame: M2 Flamethrower x3\n AT: Dynamite x13 | Grenades: Mk2 grenade x24\n Smoke: ~16 | Tools: Shovel and bags x5, Small shovel x15\n Special: Fuel x72\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- group h_captured_italian_field_g --
; [new] card "captured_italian_field_guns_hero(usa)" cost 3.0 lvl 1 | soldiers usa_ranger_garand x4 | vehicles cannone7527, cannone7527 | tags usa hero 43 | units/usa/vehicles_43-45.set:163
; carddesc v1 d8b2281d 2026-12-26
{"captured_italian_field_guns_hero(usa)" "Brings: 2 x Cannone Da 75/27, 4 men\n Each: field gun\n Gun: 7.5cm Ansaldo L/27 | range 180 m | pen 57 mm at 180 m (AP)\n Rounds: AP 10, HE 35\n Notes: needs a tow\n Men 4 | Skill 6\n Weapons: M1 Garand x4"}
; -- group h_dual_m4a2_sherman --
; [new] card "dual_m4a2_sherman_hero(usa)" cost 4.0 lvl 1 | soldiers tankman x8, tankman2_th x2 | vehicles m4a2, m4a2 | tags usa medium hero 43 | units/usa/vehicles_43-45.set:166
; carddesc v1 f02d63a4 2026-12-26
{"dual_m4a2_sherman_hero(usa)" "Brings: 2 x M4A2 Sherman 'Emcha'\n Each: tank, medium armour | Crew 5 | Riders 4\n Gun: 75mm M3 | range 190 m | pen 70 mm at 190 m (AP)\n Rounds: AP 52, HE 45\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .50 cal M2HB\n Notes: side skirts"}
; -- group h_early_3_inch_gun_m5 --
; [new] card "early_3_inch_gun_m5_hero(usa)" cost 4.0 lvl 1 | soldiers vehicle_supporter x4 | vehicles gmc, np_m5cannon_43 | tags usa hero 43 | units/usa/vehicles_43-45.set:169
; carddesc v1 4fab2d1b 2026-12-26
{"early_3_inch_gun_m5_hero(usa)" "Brings: M5 AT Gun towed by GMC CCKW\n GMC CCKW: Truck, unarmoured, crew 2, riders 10 | tows guns, resupplies ammunition nearby\n M5 AT Gun: Heavy AT gun, crew 2 | 76mm M5, range 200 m, pen 156 mm at 200 m (APCR) | AP 9, APCR 4, HE 5 | needs a tow"}
; -- group h_ranger_cannon_company --
; [new] card "ranger_cannon_company_hero(usa)" cost 4.0 lvl 1 | soldiers vehicle_supporter x8 | vehicles np_t15, np_t15 | tags usa hero 43 | units/usa/vehicles_43-45.set:172
; carddesc v1 8aff48b2 2026-12-26
{"ranger_cannon_company_hero(usa)" "Brings: 2 x T15 75mm GMC\n Each: armoured vehicle, light armour | Crew 4\n Gun: 75mm M1897A4 | range 190 m | pen 70 mm at 190 m (AP)\n Rounds: AP 35, HE 24\n Does: tows guns\n Notes: open top"}
; -- group h_dual_m10_wolverine --
; [new] card "dual_m10_wolverine_hero(usa)" cost 5.0 lvl 1 | soldiers tankman x8, tankman2_th x2 | vehicles m10wolverine_42, m10wolverine_42 | tags usa medium hero 43 | units/usa/vehicles_43-45.set:175
; carddesc v1 f63699e6 2026-12-26
{"dual_m10_wolverine_hero(usa)" "Brings: 2 x 76mm GMC M10 'Wolverine'\n Each: medium tank destroyer, medium armour | Crew 5 | Riders 4\n Gun: 76mm M7 | range 200 m | pen 97 mm at 200 m (AP)\n Rounds: AP 40, HE 13\n MGs: roof .50 cal M2HB\n Notes: open top"}
; -- group h_m3_lee_platoon --
; [new] card "m3_lee_platoon_43_hero(usa)" cost 5.0 lvl 1 | soldiers tankman x12, tankman2_th x3 | vehicles grant_m3, grant_m3, grant_m3 | tags usa medium hero 43 | units/usa/vehicles_43-45.set:178
; carddesc v1 31ce056d 2026-12-26
{"m3_lee_platoon_43_hero(usa)" "Brings: 3 x M3 Lee\n Each: self-propelled gun, medium armour | Crew 5 | Riders 4\n Gun: 75mm M3 | range 190 m | pen 69 mm at 190 m (AP)\n Rounds: AP 50, HE 27\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .30 cal M1919\n 2nd gun: 37mm M5 | AP 30, HE 27\n Notes: no turret"}
; -- group h_marine_raider_platoon --
; [new] card "marine_raider_platoon_43_hero(usa)" cost 5.0 lvl 1 | soldiers usa_raiderchad x2, usa_raider x6, usa_raidergren x2, usa_raiderbar x6, usa_raiderasst x6, usa_raider_dem_t x2 | tags frontline_cp infantry usa hero 43 | units/usa/vehicles_43-45.set:182
; carddesc v1 60002e63 2026-12-26
{"marine_raider_platoon_43_hero(usa)" "Men 24 | Skill 5 (2 leaders 6)\n Rifles: M1 Garand x14, M1 Garand w/ M7 Grenade Launcher x2, M1918 B.A.R. x6\n SMGs: Thompson M1A1 w/ 50-round drum x2, Thompson M1A1 x2\n AT: Dynamite x14, M9A1 Anti-tank grenade (HEAT) x2\n Grenades: Mk2 grenade x44, M2A1 Frag grenade x10\n Smoke: ~45 | Tools: Small shovel x24, Shovel and bags x2\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- group h_usaaf_thunderbolt_airstr --
; [new] card "usaaf_thunderbolt_airstrike_hero(usa)" cost 4.0 lvl 1 | soldiers usa_radio_air | tags frontline_cp infantry usa hero y44 y45 | units/usa/vehicles_43-45.set:192
; carddesc v1 2080a637 2026-12-26
{"usaaf_thunderbolt_airstrike_hero(usa)" "Men 1 | Skill 3\n Rifles: M1 Carbine\n Arms: RP-3 Rocket Airstrike signal gun\n Tools: Small shovel | Builds: shovel scrape"}
; -- group h_dual_m18_hellcat --
; [new] card "dual_m18_hellcat_hero(usa)" cost 5.0 lvl 1 | soldiers tankman x8, tankman2 x2 | vehicles m18, m18 | tags usa medium hero y44 | units/usa/vehicles_43-45.set:195
; carddesc v1 bd37a938 2026-12-26
{"dual_m18_hellcat_hero(usa)" "Brings: 2 x 76mm GMC M18 'Hellcat'\n Each: light tank destroyer, light armour | Crew 5 | Riders 2\n Gun: 76mm M1A2 | range 200 m | pen 156 mm at 200 m (APCR)\n Rounds: AP 28, APCR 4, HE 13\n MGs: roof .50 cal M2HB\n Notes: open top"}
; -- group h_sherman_battlegroup --
; [new] card "sherman_battlegroup_43_hero(usa)" cost 9.0 lvl 1 | soldiers tankman x18, tankman2_th x5 | vehicles m4a1, m4a1, m4a1, m5a1, m5a1 | tags usa hero 43 | units/usa/vehicles_43-45.set:200
; carddesc v1 331cf1c2 2026-12-26
{"sherman_battlegroup_43_hero(usa)" "Brings: 3 x M4A1 Sherman, 2 x M5A1 Stuart\n M4A1 Sherman: Tank, heavy armour, crew 5, riders 4 | 75mm M3, range 190 m, pen 70 mm at 190 m (AP) | AP 37, HE 44, Smoke 6 | MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .50 cal M2HB | side skirts\n M5A1 Stuart: Tank, heavy armour, crew 4, riders 2 | 37mm M6, range 180 m, pen 57 mm at 180 m (AP) | AP 78, HE 68 | MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .30 cal M1919"}
; -- group h_two_4_2_inch_mortars --
; [new] card "two_4_2_inch_mortars_hero(usa)" cost 9.0 lvl 1 | soldiers vehicle_supporter x8 | vehicles 4_2_inch_mortar_m_2, 4_2_inch_mortar_m_2, gmc, gmc | tags usa mortar hero 43 | units/usa/vehicles_43-45.set:203
; carddesc v1 14857096 2026-12-26
{"two_4_2_inch_mortars_hero(usa)" "Brings: 2 x M2 4.2-inch Mortar towed by 2 x GMC CCKW\n M2 4.2-inch Mortar: Mortar, crew 2 | 4.2-inch M2, range 280 m | HE 6, Smoke 12 | needs a tow\n GMC CCKW: Truck, unarmoured, crew 2, riders 10 | tows guns, resupplies ammunition nearby"}
; -- group h_two_long_tom_guns --
; [new] card "two_long_tom_guns_hero(usa)" cost 11.0 lvl 1 | soldiers vehicle_supporter x8 | vehicles longtom_155mm, longtom_155mm, m4a3m, m4a3m | tags usa artillery heavyart hero 43 | units/usa/vehicles_43-45.set:206
; carddesc v1 c0e7726f 2026-12-26
{"two_long_tom_guns_hero(usa)" "Brings: 2 x Long Tom towed by 2 x M4A3M\n Long Tom: Heavy field howitzer, crew 2 | 155mm Long tom, range 760 m, pen 60 mm at 760 m (AP) | AP 3, HE 6, Smoke 6 | needs a tow\n M4A3M: Minesweeper prime mover, medium armour, crew 2, riders 4 | MGs: roof .50 cal M2HB | tows heavy guns"}
; -- group h_two_m7_priest_artillery_ --
; [new] card "two_m7_priest_artillery_tanks_43_hero(usa)" cost 18.0 lvl 1 | soldiers tankman x6, tankman2_th x2 | vehicles m7, m7 | tags usa artillery hero 43 | units/usa/vehicles_43-45.set:209
; carddesc v1 8efda2e9 2026-12-26
{"two_m7_priest_artillery_tanks_43_hero(usa)" "Brings: 2 x M7 Priest\n Each: medium self-propelled howitzer, medium armour | Crew 4\n Gun: 105mm M2A1 | range 380 m | pen 115 mm at 380 m (HEAT)\n Rounds: HEAT 4, HE 12, Smoke 6\n MGs: roof .50 cal M2HB\n Notes: open top, no turret"}
; ==== 2026-12-27 owner: "Add them all where they make sense to replace another/ can fill out": more special points cards of the 1941 to 1945 buy menus ====
; -- group h_omaha_boat_section --
; [new] card "omaha_boat_section_hero(usa)" cost 6.0 lvl 1 | soldiers vehicle_supporter, usa_rifle x12, usa_sl_m1, usa_mgun x2, usa_mgun_asst x2, usa_bazooker x2, usa_bazookerassist x2, usa_flamer, usa_flamerassist, usa_engineer x5 | vehicles 60mm_brandt_usa | tags usa hero y44 | units/usa/vehicles_43-45.set:234
; carddesc v1 75b09186 2026-12-27
{"omaha_boat_section_hero(usa)" "Brings: M2 60mm Mortar, 28 men\n Light mortar | Crew 1\n Gun: M2 60mm mortar | range 245 m\n Rounds: HE 6, Smoke 6\n Notes: needs a tow\n Men 28 | Skill 3 (leader 4)\n Weapons: M1 Garand x24, M1918 B.A.R. x2, M2 Flamethrower, M3 Grease Gun\n AT: AT mine x5, Bazooka M1A1 x2"}
; -- group h_rangers_with_captured_mg --
; [new] card "rangers_with_captured_mg_42_hero(usa)" cost 4.0 lvl 1 | soldiers vehicle_supporter x2, usa_ranger_sgt, usa_ranger_bar, usa_ranger_garand x7, usa_ranger_grenadier, usa_ranger_mg, usa_ranger_mgassist | vehicles mg42_lafette | tags usa hero y44 | units/usa/vehicles_43-45.set:209
; carddesc v1 1fcd54b4 2026-12-27
{"rangers_with_captured_mg_42_hero(usa)" "Brings: MG 42 Lafette, 12 men\n Machine gun | Crew 2\n MGs: main MG 42 mounted (optic)\n Men 12 | Skill 6\n Weapons: M1 Garand x9, M1 Carbine, M1918 B.A.R., M1 Garand w/ M7 Grenade Launcher, .30 cal M1919 A6\n AT: Dynamite, M9A1 Anti-tank grenade (HEAT)"}
; -- group h_castle_hill --
; [new] card "castle_hill_hero(usa)" cost 5.0 lvl 1 | soldiers usa_ranger_sgt, usa_ranger_bar, usa_ranger_garand x7, usa_ranger_grenadier, usa_ranger_mg, usa_ranger_mgassist, usa_radioman_155 | tags frontline_cp infantry usa hero y44 | units/usa/vehicles_43-45.set:219
; carddesc v1 afce78e3 2026-12-27
{"castle_hill_hero(usa)" "Men 13 | Skill 6 (1 man 3)\n Rifles: M1 Carbine, M1918 B.A.R., M1 Garand x9, M1 Garand w/ M7 Grenade Launcher\n SMGs: M3 Grease Gun | MGs: .30 cal M1919 A6\n Arms: 155mm Artillery signal gun\n AT: Dynamite, M9A1 Anti-tank grenade (HEAT)\n Grenades: Mk2 grenade x22, M2A1 Frag grenade x5\n Smoke: ~20 | Tools: Small shovel x13, Shovel and bags\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- group h_captured_flak_36_w_sdkfz --
; [new] card "captured_flak_36_w_sdkfz_8_hero(usa)" cost 5.0 lvl 1 | soldiers vehicle_supporter x4 | vehicles np_sdkfz8, flak36a | tags usa medium artillery hero y44 | units/usa/vehicles_43-45.set:222
; carddesc v1 af14de9e 2026-12-27
{"captured_flak_36_w_sdkfz_8_hero(usa)" "Brings: 88mm FlaK 36 towed by SdKfz 8\n SdKfz 8: Prime mover, unarmoured, crew 2, riders 6 | tows guns | open top\n 88mm FlaK 36: Heavy AA/AT gun, crew 2 | 88mm FlaK 36, range 230 m | AP 9, HEAT 5, HE 6 | needs a tow"}
; -- group h_hedgerow_team --
; [new] card "hedgerow_team_hero(usa)" cost 4.0 lvl 1 | soldiers tankman x4, tankman2, usa_squadleader, usa_rifle x5, usa_rifle_grenadier x3, usa_mgun, usa_mgun_asst, usa_rifle_at, usa_engineer_squadleader, usa_engineer_grenadier x2, usa_engineer_at, usa_engineer_flamer, usa_engineer x4, usa_engineer2, usa_engineer3, usa_engineer4 | vehicles m4a1 | tags usa medium hero y44 | units/usa/vehicles_43-45.set:212
; carddesc v1 116c9144 2026-12-27
{"hedgerow_team_hero(usa)" "Brings: M4A1 Sherman, 24 men\n Tank, heavy armour | Crew 5 | Riders 4\n Gun: 75mm M3 | range 190 m | pen 70 mm at 190 m (AP)\n Rounds: AP 37, HE 44, Smoke 6\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .50 cal M2HB\n Notes: side skirts\n Men 24 | Skill 3 (2 leaders 4)\n Weapons: M1 Garand x21, M1 Garand w/ M7 Grenade Launcher x5, Thompson M1A1, M1918 B.A.R., M2 Flamethrower\n AT: AT mine x9, M9A1 Anti-tank grenade (HEAT) ~6, Bazooka M1A1 ~1"}
; -- group h_m3_stuart_igorot_riders --
; [new] card "m3_stuart_igorot_riders_hero(usa)" cost 4.0 lvl 1 | soldiers tankman x6, tankman2_th x2, marine_03 x9, mgun | vehicles m3stuart_early, m3stuart_early | tags usa hero 42 | units/usa/vehicles_42.set:121
; carddesc v1 cdee8aa0 2026-12-27
{"m3_stuart_igorot_riders_hero(usa)" "Brings: 2 x M3 Stuart, 10 men\n Each: tank, medium armour | Crew 4\n Gun: 37mm M6 | range 180 m | pen 57 mm at 180 m (AP)\n Rounds: AP 70, HE 32\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919 x2\n Men 10 | Skill 4 (1 man 3)\n Weapons: M1903A3 Springfield x9, M1918 B.A.R."}
; -- group h_parkers_crossroads --
; [new] card "parkers_crossroads_hero(usa)" cost 5.0 lvl 1 | soldiers vehicle_supporter x5 | vehicles m2a1l, m16 | tags usa artillery hero y44 | units/usa/vehicles_43-45.set:225
; carddesc v1 b2f5f0d1 2026-12-27
{"parkers_crossroads_hero(usa)" "Brings: M2A1 L towed by M16 MGMC\n M2A1 L: Medium field howitzer, crew 2 | 105mm M2A1, range 380 m, pen 115 mm at 380 m (HEAT) | HEAT 4, HE 8, Smoke 8 | needs a tow\n M16 MGMC: Armoured vehicle, light armour, crew 3 | MGs: roof 4x .50 cal | tows guns | open top"}
; -- group h_marine_rocket_truck --
; [new] card "marine_rocket_truck_hero(usa)" cost 6.0 lvl 1 | soldiers vehicle_supporter x2 | vehicles bm8-48 | tags usa artillery heavyart rocket hero y44 y45 | units/usa/vehicles_43-45.set:237
; carddesc v1 12fa87e9 2026-12-27
{"marine_rocket_truck_hero(usa)" "Brings: BM-8-48\n Rocket artillery, unarmoured | Crew 2\n Gun: 82mm BM-8 rockets | range 295 m\n Rounds: HE 96\n Does: tows guns"}
; -- group h_tommy_gun_volunteers --
; [new] card "tommy_gun_volunteers_hero(usa)" cost 1.0 lvl 1 | soldiers usa_squadleader x7 | tags frontline_cp infantry usa hero y44 | units/usa/vehicles_43-45.set:157
; carddesc v1 0330ba35 2026-12-27
{"tommy_gun_volunteers_hero(usa)" "Men 7 | Skill 4\n SMGs: Thompson M1A1 x7 | Grenades: Mk2 grenade x14\n Smoke: ~14 | Tools: Small shovel x7\n Builds: shovel scrape"}
; -- group h_thomas_gun_platoon --
; [new] card "thomas_gun_platoon_hero(usa)" cost 5.0 lvl 1 | soldiers vehicle_supporter x8 | vehicles m3_usa, np_m5cannon, m3_usa, np_m5cannon | tags usa medium hero y44 | units/usa/vehicles_43-45.set:228
; carddesc v1 0ba674f5 2026-12-27
{"thomas_gun_platoon_hero(usa)" "Brings: 2 x M5 AT Gun towed by 2 x M3A1\n M3A1: Armoured vehicle, light armour, crew 2 | MGs: main .50 cal M2HB | tows guns, resupplies ammunition nearby | open top\n M5 AT Gun: Heavy AT gun, crew 2 | 76mm M5, range 200 m, pen 156 mm at 200 m (APCR) | AP 9, APCR 4, HE 5 | needs a tow"}
; -- group h_volunteer_fifth_platoon --
; [new] card "volunteer_fifth_platoon_hero(usa)" cost 7.0 lvl 1 | soldiers usa_squadleader x5, usa_rifle x35, usa_rifle_grenadier x5, usa_mgun x5, usa_mgun_asst x5, usa_rifle_at x5 | tags frontline_cp infantry usa hero y45 | units/usa/vehicles_43-45.set:244
; carddesc v1 934f3231 2026-12-27
{"volunteer_fifth_platoon_hero(usa)" "Men 60 | Skill 3 (5 leaders 4)\n Rifles: M1 Garand x50, M1 Garand w/ M7 Grenade Launcher x5, M1918 B.A.R. x5\n SMGs: Thompson M1A1 x5\n AT: Bazooka M1A1 ~2 (40 rockets), M9A1 Anti-tank grenade (HEAT) x5\n Grenades: Mk2 grenade x80, M2A1 Frag grenade x25\n Smoke: ~21 | Tools: Small shovel x60, Shovel and bags x50\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- group h_m4a3_105_platoon --
; [new] card "m4a3_105_platoon_hero(usa)" cost 9.0 lvl 1 | soldiers tankman x12, tankman2 x3 | vehicles m4a3_105, m4a3_105, m4a3_105 | tags usa medium hero y44 | units/usa/vehicles_43-45.set:269
; carddesc v1 7d0be6f6 2026-12-27
{"m4a3_105_platoon_hero(usa)" "Brings: 3 x M4A3(105) Sherman\n Each: medium self-propelled gun, heavy armour | Crew 5 | Riders 4\n Gun: 105mm M4 | range 190 m | pen 115 mm at 190 m (HEAT)\n Rounds: HEAT 6, HE 50, Smoke 10\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .50 cal M2HB\n Notes: side skirts"}
; -- group h_british_crocodile --
; [new] card "british_crocodile_hero(usa)" cost 6.0 lvl 1 | soldiers tankman x3, tankman2 | vehicles churchill_crocodile | tags heavy flamethrower hero y44 usa | units/usa/vehicles_43-45.set:240
; carddesc v1 1538601c 2026-12-27
{"british_crocodile_hero(usa)" "Brings: Churchill Crocodile\n Flame tank, heavy armour | Crew 4 | Riders 4\n Gun: 75mm QF Mk.V | range 190 m | pen 69 mm at 190 m (AP)\n Rounds: AP 30, HE 54\n MGs: coaxial B.E.S.A. (optic)\n Flamer: Tank Flamethrower\n Notes: side skirts"}
; -- group h_dual_captured_type_91_10 --
; [new] card "dual_captured_type_91_105mm_hero(usa)" cost 5.0 lvl 1 | soldiers vehicle_supporter x4 | vehicles t91_105m, t91_105m | tags usa artillery hero y45 | units/usa/vehicles_43-45.set:231
; carddesc v1 2f491133 2026-12-27
{"dual_captured_type_91_105mm_hero(usa)" "Brings: 2 x 105mm Type 91\n Each: medium field howitzer | Crew 2\n Gun: 105mm Type 91 | range 360 m | direct fire to 190 m, pen 120 mm at 190 m (HEAT)\n Rounds: HEAT 4, HE 8\n Notes: needs a tow"}
; -- group h_abbey_roadblock --
; [new] card "abbey_roadblock_hero(usa)" cost 3.0 lvl 1 | soldiers vehicle_supporter x6 | vehicles np_m5cannon, browning_30cal, browning_30cal | tags usa medium hero y44 | units/usa/vehicles_43-45.set:199
; carddesc v1 7073031a 2026-12-27
{"abbey_roadblock_hero(usa)" "Brings: M5 AT Gun, 2 x .30 cal M1919 Browning 1917 Tripod\n M5 AT Gun: Heavy AT gun, crew 2 | 76mm M5, range 200 m, pen 156 mm at 200 m (APCR) | AP 9, APCR 4, HE 5 | needs a tow\n .30 cal M1919 Browning 1917 Tripod: Machine gun, crew 2 | MGs: .30 cal M1919 mounted"}
; -- group h_thionville_raiders --
; [new] card "thionville_raiders_hero(usa)" cost 2.0 lvl 1 | soldiers tankman x2, tankman2, vehicle_supporter x6 | vehicles m8grayhound, np_willysmb, np_willysmb | tags usa hero y44 | units/usa/vehicles_43-45.set:191
; carddesc v1 95a0d136 2026-12-27
{"thionville_raiders_hero(usa)" "Brings: M8 Greyhound, 2 x Willys MB .30 cal M1919\n M8 Greyhound: Armoured vehicle, light armour, crew 3 | 37mm M6, range 180 m, pen 57 mm at 180 m (AP) | AP 40, HE 40 | MGs: coaxial .30 cal M1919 (optic), roof .50 cal M2HB | tows guns | open top, side skirts\n Willys MB .30 cal M1919: Car, unarmoured, crew 3 | MGs: main .30 cal M1919 | tows guns"}
; -- group h_naval_battalion_platoon --
; [new] card "naval_battalion_platoon_hero(usa)" cost 4.0 lvl 1 | soldiers vehicle_supporter x2, marine_03 x27, mgun x3 | vehicles 30_browning_m1919a4 | tags usa hero 42 | units/usa/vehicles_42.set:124
; carddesc v1 8c5a5092 2026-12-27
{"naval_battalion_platoon_hero(usa)" "Brings: .30 cal M1919A4 Browning M2 Tripod, 30 men\n Machine gun | Crew 2\n MGs: .30 cal M1919A4 mounted\n Men 30 | Skill 4 (3 men 3)\n Weapons: M1903A3 Springfield x27, M1918 B.A.R. x3"}
; -- group h_captured_stug_iii --
; [new] card "captured_stug_iii_hero(usa)" cost 4.0 lvl 1 | soldiers tankman2, tankman x3 | vehicles stug3g | tags medium hero y44 usa | units/usa/vehicles_43-45.set:215
; carddesc v1 d7f84907 2026-12-27
{"captured_stug_iii_hero(usa)" "Brings: StuG III Ausf. G\n Medium tank destroyer, heavy armour | Crew 4 | Riders 4\n Gun: 75mm StuK 40 L/48 | range 200 m\n Rounds: AP 26, HEAT 5, HE 22\n MGs: coaxial MG 34 (optic), roof MG 42\n Notes: no turret, side skirts"}

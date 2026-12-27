; info.lng mod part: info/squad/* keys of cards under the hero button "Choose your special unit!", side eng
; 2026-12-10 owner: "Break the year copies up", "Max pen at max of its gun range" - card split, and howitzer texts: range of the gun, pen of its direct-fire weapon; rewritten by tools/carddesc
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- button hero, group h1 --
; [new] card "royal_engineers_hero(eng)" cost 1 lvl 1 | soldiers eng_saper2 x6 | vehicles dodge | tags all hero 41 42 43 44 45 | units/eng/vehicles_43-44.set:131
; carddesc v1 cc627f26 2026-12-10
{"royal_engineers_hero(eng)" "Brings: Dodge WC-56, 6 men\n Car, unarmoured | Riders 4\n Does: tows guns\n Men 6 | Skill 3\n Weapons: Sten Mk.II x6 | AT: Dynamite x12"}
; -- button hero, group h10 --
; [new] card "9th_division_squad_hero(eng)" cost 2 lvl 1 | soldiers eng_anzac_sl, eng_anzac_mg x2, eng_anzac_mg_assist x2, eng_anzac_smg x2, eng_anzac_rifle, eng_anzac_at_rifle, eng_anzac_rifle_grenadier, eng_anzac_smg_thompson x2 | tags all hero 44 45 | units/eng/vehicles_43-44.set:133
; carddesc v1 b545f26f 2026-12-11
{"9th_division_squad_hero(eng)" "Men 12 | Skill 4 (leader 5)\n Rifles: Lee-Enfield No.1 Mk.III* x5\n SMGs: Thompson M1A1 w/ 50-round drum x3, Owen Gun x2\n MGs: Bren x2\n Mortars: Lee-Enfield No.1 Mk.III* w/ Grenade Cup Discharger\n AT: Boys .55 Mk.I, AT grenade N73 x14, AT mine x8\n Grenades: Mills bomb No.36 x32, Rifle grenade ~6\n Smoke: 18 | Tools: Small shovel x12, Shovel and bags x6\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- button hero, group h2 --
; [new] card "universal_carrier_wasp_hero(eng)" cost 2 lvl 1 | soldiers vehicle_supporter x2, eng_saper1 | vehicles wasp | tags all hero 41 42 43 44 45 flamethrower | units/eng/vehicles_43-44.set:135
; carddesc v1 e36ff406 2026-12-10
{"universal_carrier_wasp_hero(eng)" "Brings: Universal Carrier 'Wasp'\n Armoured vehicle, light armour | Crew 2\n Flamer: Flamethrower\n Does: tows guns\n Notes: open top"}
; -- button hero, group h_skink --
; [new] card "skink_hero(eng)" cost 3 lvl 1 | soldiers tankman x3, tankman2 | vehicles skink | tags all hero 44 45 | units/eng/vehicles_43-44.set | 2026-12-11 Skink added
; written by hand in the carddesc form (no marker line): 2026-12-11 Skink added
{"skink_hero(eng)" "Brings: Skink AA\n AA tank, medium armour | Crew 4 | Riders 4\n Gun: 20mm Polsten x4 | range 160 m | pen 19 mm at 160 m (AP)\n Rounds: AP 960, HE 960\n MGs: hull .30 cal M1919\n\nOne of only three Skink anti-aircraft tanks ever completed: a Grizzly hull with four 20mm Polsten cannons in a cast turret. There are few enemy aircraft left in the sky, but its storm of 20mm shells tears through infantry, trucks and light armour alike."}
; -- button hero, group h23 --
; [new] card "cromwell_mk_vi_hero(eng)" cost 4 lvl 1 | soldiers tankman x3, tankman2 | vehicles cromwell_mk_vi | tags all hero 44 45 | units/eng/vehicles_43-44.set:154 | copy of cromwell_mk_vi (with crew)
; carddesc v1 22e5e85f 2026-12-10
{"cromwell_mk_vi_hero(eng)" "Brings: Cruiser Mk.VIII Cromwell VI CS\n Medium self-propelled gun, heavy armour | Crew 4 | Riders 4\n Gun: 95mm OQF | range 190 m | pen 110 mm at 190 m (HEAT)\n Rounds: HEAT 6, HE 27, Smoke 27\n MGs: coaxial B.E.S.A. (optic), hull B.E.S.A.\n Notes: side skirts"}
; -- button hero, group h7 --
; [new] card "churchill_avre_hero(eng)" cost 4 lvl 1 | soldiers tankman x3, vet_tankman2 | vehicles churchill_avre | tags all hero 44 45 | units/eng/vehicles_43-44.set:156 | copy of churchill_avre (with crew)
; carddesc v1 c9c29967 2026-12-10
{"churchill_avre_hero(eng)" "Brings: Churchill AVRE\n Super heavy self-propelled gun, heavy armour | Crew 4 | Riders 4\n Gun: 290mm Spigot mortar | range 80 m | pen 400 mm at 80 m (AP)\n Rounds: AP 31\n MGs: coaxial B.E.S.A. (optic), hull B.E.S.A.\n Notes: side skirts"}
; -- button hero, group h4 --
; [new] card "churchill_crocodile_hero(eng)" cost 5 lvl 1 | soldiers tankman x3, vet_tankman2 | vehicles churchill_crocodile | tags all hero 44 45 flamethrower | units/eng/vehicles_43-44.set:160 | copy of churchill_crocodile (with crew)
; carddesc v1 1538601c 2026-12-10
{"churchill_crocodile_hero(eng)" "Brings: Churchill Crocodile\n Flame tank, heavy armour | Crew 4 | Riders 4\n Gun: 75mm QF Mk.V | range 190 m | pen 69 mm at 190 m (AP)\n Rounds: AP 30, HE 54\n MGs: coaxial B.E.S.A. (optic)\n Flamer: Tank Flamethrower\n Notes: side skirts"}
; -- button hero, group h6 --
; [new] card "royal_artillery_hero(eng)" cost 3 lvl 1 | soldiers vehicle_supporter x4 | vehicles m3_eng, pdr25_vet | tags all hero artillery 40 41 42 43 44 45 | units/eng/vehicles_43-44.set:164
; carddesc v1 88876f74 2026-12-10
{"royal_artillery_hero(eng)" "Brings: QF 25-pdr [Veteran] towed by M5A1\n M5A1: Half-track, light armour, crew 2 | MGs: main .50 cal M2HB | tows guns, resupplies ammunition nearby | open top\n QF 25-pdr [Veteran]: Gun, crew 2 | 88mm OQF Mk. II, range 410 m, direct fire to 180 m, pen 66 mm at 180 m (AP) | AP 6, HE 12 | needs a tow"}
; -- button hero, group h9 --
; [new] card "veteran_m4a4_firefly_hero(eng)" cost 9 lvl 1 | soldiers vet_tankman x4, vet_tankman2 | vehicles m4a4_firefly_tulip | tags all hero 44 45 | units/eng/vehicles_43-44.set:166 | copy of m4a4_firefly_tulip (with crew)
; carddesc v1 4e1f6569 2026-12-10
{"veteran_m4a4_firefly_hero(eng)" "Brings: Sherman VC Firefly Tulip [Veteran]\n Tank, medium armour | Crew 5 | Riders 4\n Gun: 76mm Mk.IV | range 240 m | pen 199 mm at 240 m (APCR)\n Rounds: AP 45, APCR 4, HE 32\n MGs: coaxial .30 cal M1919 (optic)\n Rockets: 93mm Tulip rockets | HE 6\n Notes: side skirts"}
; -- button hero, group h5 --
; [new] card "m4a4_tulip_hero(eng)" cost 3.0 | units/eng/vehicles_43-44.set:140 | card commented out
{"m4a4_tulip_hero(eng)" "The M4A4 Tulip has rails on each side of the turret for two 3 inch rockets with 60 pound warheads. It can deal devastating damage and heavy casualties."}
; -- button hero, group h1 --
; [new] card "canadian_scout_sniper_hero(eng)" cost 1.0 | units/eng/vehicles_45.set:147 | card commented out
{"canadian_scout_sniper_hero(eng)" "The Saboteur is a British commando who specializes in infiltration and sabotage behind enemy lines. Move low and slow and use his extra stealth to eliminate key enemy assets."}
; [new] card "black_watch_hero(eng)" cost 1.0 | units/eng/vehicles_45.set:148 | card commented out
{"black_watch_hero(eng)" "The Canadian Black Watch is a veteran combat battalion, famous for the Battle of the Scheldt where it suffered horrendous losses. A fearsome addition to any Commonwealth army."}
; -- button hero, group h2 --
; [new] card "royal_commandos_hero(eng)" cost 3.0 | units/eng/vehicles_45.set:150 | card commented out
{"royal_commandos_hero(eng)" "The Royal Commandos are the Commonwealth's most experienced commandos, arriving in a half-track fast enough to spearhead an attack. Their mines stop the enemy retaking lost ground."}
; -- button hero, group h3 --
; [new] card "radio_operator_hero(eng)" cost 4.0 | units/eng/vehicles_45.set:151 | card commented out
{"radio_operator_hero(eng)" "The Radio Operator calls in precise artillery strikes with signal flares, answered at once by a trained observer in the rear. He is valuable, so keep him out of harm's way."}
; ==== 2026-12-26 owner: "Do the buy menus and their parts", "Add the sp buy cards to the other years": cards of the 1941 to 1945 buy menus ====
; -- group h_royal_engineers --
; [new] card "royal_engineers_41_hero(eng)" cost 1.0 lvl 1 | soldiers saper2_smle x3, saper3_smle x3 | vehicles dodge | tags hero 41 eng | units/eng/vehicles_41.set:91
; carddesc v1 08721cc6 2026-12-26
{"royal_engineers_41_hero(eng)" "Brings: Dodge WC-56, 6 men\n Car, unarmoured | Riders 4\n Does: tows guns\n Men 6 | Skill 3\n Weapons: Lee-Enfield No.1 Mk.III* x6\n AT: AT mine x18, Dynamite x6"}
; -- group h_sniper_pair --
; [new] card "sniper_pair_hero(eng)" cost 1.0 lvl 1 | soldiers eng_sniper x2 | tags frontline_cp infantry eng hero 41 | units/eng/vehicles_41.set:95
; carddesc v1 e06b808f 2026-12-26
{"sniper_pair_hero(eng)" "Men 2 | Skill 6\n Rifles: Lee-Enfield No.1 Mk.III* (T) [Veteran] x2\n Tools: Small shovel x2 | Builds: shovel scrape"}
; -- group h_9th_division_squad --
; [new] card "9th_division_squad_41_hero(eng)" cost 2.0 lvl 1 | soldiers eng_anzac_sl, eng_anzac_mg x2, eng_anzac_mg_assist x2, eng_anzac_rifle x3, eng_anzac_at_rifle, eng_anzac_rifle_grenadier, eng_anzac_smg_thompson x2 | tags frontline_cp infantry eng hero 41 | units/eng/vehicles_41.set:99
; carddesc v1 0922f79a 2026-12-26
{"9th_division_squad_41_hero(eng)" "Men 12 | Skill 4 (leader 5)\n Rifles: Lee-Enfield No.1 Mk.III* x7, Boys .55 Mk.I, Lee-Enfield No.1 Mk.III* w/ Grenade Cup Discharger\n SMGs: Thompson M1A1 w/ 50-round drum x3 | MGs: Bren x2\n AT: AT grenade N73 x12, AT mine x8\n Grenades: Mills bomb No.36 x28, Rifle grenade x6\n Smoke: 18 | Tools: Small shovel x12, Shovel and bags x8\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- group h_captured_breda --
; [new] card "captured_breda_hero(eng)" cost 2.0 lvl 1 | soldiers veh_supp_smle x4 | vehicles 20mm_breda_1935, 20mm_breda_1935 | tags eng hero 41 | units/eng/vehicles_41.set:102
; carddesc v1 673861e5 2026-12-26
{"captured_breda_hero(eng)" "Brings: 2 x Breda M35\n Each: AA gun | Crew 2\n Gun: 2cm Breda M35 L/65 | range 160 m | pen 14 mm at 160 m (AP)\n Rounds: AP 75, HE 75\n Notes: needs a tow"}
; -- group h_bush_artillery --
; [new] card "bush_artillery_hero(eng)" cost 3.0 lvl 1 | soldiers veh_supp_smle x6 | vehicles cannone7527, cannone7527, ammo_box_axm_art | tags eng hero 41 | units/eng/vehicles_41.set:105
; carddesc v1 4aa2e1c4 2026-12-26
{"bush_artillery_hero(eng)" "Brings: 2 x Cannone Da 75/27, Heavy Ammo\n Cannone Da 75/27: Field gun, crew 2 | 7.5cm Ansaldo L/27, range 180 m, pen 57 mm at 180 m (AP) | AP 10, HE 35 | needs a tow\n Heavy Ammo: Ammunition crate, crew 2 | resupplies ammunition nearby"}
; -- group h_lrdg_patrol --
; [new] card "lrdg_patrol_hero(eng)" cost 3.0 lvl 1 | soldiers eng_anzac_sl, eng_anzac_rifle x2, eng_anzac_mg | vehicles dodgewc55, dodgewc55 | tags eng hero 41 | units/eng/vehicles_41.set:108
; carddesc v1 7f4d5103 2026-12-26
{"lrdg_patrol_hero(eng)" "Brings: 2 x Dodge WC-55, 4 men\n Each: car, unarmoured\n Gun: 37mm M6 | range 180 m | pen 57 mm at 180 m (AP)\n Rounds: AP 25, HE 60\n MGs: main Vickers K (VGO)\n Does: tows guns\n Men 4 | Skill 4 (leader 5)\n Weapons: Lee-Enfield No.1 Mk.III* x2, Thompson M1A1 w/ 50-round drum, Bren\n AT: AT grenade N73 x4, AT mine x3"}
; -- group h_commando_troop --
; [new] card "commando_troop_hero(eng)" cost 5.0 lvl 1 | soldiers eng_comm_cpl_th x3, eng_commando_bren x6, eng_commando_bren_assist x6, eng_commando_carbine x15 | tags frontline_cp infantry eng hero 41 | units/eng/vehicles_41.set:112
; carddesc v1 a0abb4fd 2026-12-26
{"commando_troop_hero(eng)" "Men 30 | Skill 6 (3 leaders 7)\n Rifles: Lee-Enfield No.1 Mk.III* [Veteran] x21\n SMGs: Thompson M1A1 x3 | MGs: Bren x6\n AT: AT grenade N73 x30, AT mine x15\n Grenades: Mills bomb No.36 x60 | Smoke: ~29\n Tools: Small shovel x30, Shovel and bags x6\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- group h_m3_stuart_troop --
; [new] card "m3_stuart_troop_hero(eng)" cost 5.0 lvl 1 | soldiers tankman x9, tkman2_rev x3 | vehicles m3stuart_eng, m3stuart_eng, m3stuart_eng | tags eng hero 41 | units/eng/vehicles_41.set:115
; carddesc v1 01ef0c21 2026-12-26
{"m3_stuart_troop_hero(eng)" "Brings: 3 x Stuart I\n Each: tank, medium armour | Crew 4\n Gun: 37mm M6 | range 180 m | pen 57 mm at 180 m (AP)\n Rounds: AP 70, HE 32\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919 x2"}
; -- group h_veteran_matilda --
; [new] card "veteran_matilda_hero(eng)" cost 5.0 lvl 1 | soldiers tankman x3, tkman2_rev | vehicles mk2a | tags medium hero 41 eng | units/eng/vehicles_41.set:118
; carddesc v1 324af30f 2026-12-26
{"veteran_matilda_hero(eng)" "Brings: Matilda Mk.IIA\n Tank, heavy armour | Crew 4 | Riders 4\n Gun: 40mm QF 2pdr | range 170 m | pen 46 mm at 170 m (AP)\n Rounds: AP 93\n MGs: coaxial B.E.S.A. (optic)"}
; -- group h_2_pdr_platoon --
; [new] card "2_pounder_anti_tank_platoon(eng)" cost 6.0 lvl 1 | soldiers veh_supp_smle x12 | vehicles bedford, qf2_40, bedford, qf2_40, bedford, qf2_40 | tags eng hero 41 | units/eng/vehicles_41.set:121
; carddesc v1 ff5e4b45 2026-12-26
{"2_pounder_anti_tank_platoon(eng)" "Brings: 3 x QF 2-pdr towed by 3 x Bedford OYD\n Bedford OYD: Supply truck, unarmoured, crew 2, riders 10 | tows guns, resupplies ammunition nearby\n QF 2-pdr: Gun, crew 2 | 40mm QF 2pdr, range 170 m, pen 46 mm at 170 m (AP) | AP 5 | needs a tow"}
; -- group h_jock_column --
; [new] card "jock_column_hero(eng)" cost 6.0 lvl 1 | soldiers veh_supp_smle x6, eng_inf42_sl, eng_mgun, eng_boys_rfl, eng_rifleman x5, tankman x3, tkman2_rev | vehicles bedford, bedford, pdr25, humber | tags eng artillery hero 41 | units/eng/vehicles_41.set:124
; carddesc v1 6cc4194d 2026-12-26
{"jock_column_hero(eng)" "Brings: 2 x Bedford OYD, QF 25-pdr, Humber Mk.II, 8 men\n Bedford OYD: Supply truck, unarmoured, crew 2, riders 10 | tows guns, resupplies ammunition nearby\n QF 25-pdr: Medium field howitzer, crew 2 | 88mm OQF Mk. II, range 410 m | HE 12, Smoke 12 | needs a tow\n Humber Mk.II: Armoured car, light armour, crew 4, riders 4 | 15mm B.E.S.A. | MGs: coaxial B.E.S.A. (optic) | tows guns\n Men 8 | Skill 4 (leader 5)\n Weapons: Lee-Enfield No.1 Mk.III* x6, Thompson M1A1, Bren, Boys .55 Mk.I\n AT: AT grenade N73 ~1"}
; -- group h_royal_artillery --
; [new] card "royal_artillery_41_hero(eng)" cost 7.0 lvl 1 | soldiers veh_supp_smle x8 | vehicles bedford, pdr25_vet, bedford, pdr25_vet | tags eng artillery hero 41 | units/eng/vehicles_41.set:127
; carddesc v1 55d63299 2026-12-26
{"royal_artillery_41_hero(eng)" "Brings: 2 x QF 25-pdr [Veteran] towed by 2 x Bedford OYD\n Bedford OYD: Supply truck, unarmoured, crew 2, riders 10 | tows guns, resupplies ammunition nearby\n QF 25-pdr [Veteran]: Gun, crew 2 | 88mm OQF Mk. II, range 410 m, direct fire to 180 m, pen 66 mm at 180 m (AP) | AP 6, HE 12 | needs a tow"}
; -- group h_crusader_squadron --
; [new] card "crusader_squadron_hero(eng)" cost 8.0 lvl 1 | soldiers tankman x12, tkman2_rev x4 | vehicles crusaderi, crusaderi, crusaderi, crusaderics | tags eng hero 41 | units/eng/vehicles_41.set:130
; carddesc v1 13fb501e 2026-12-26
{"crusader_squadron_hero(eng)" "Brings: 3 x Crusader Mk.I, Crusader Mk.I CS\n Crusader Mk.I: Tank, medium armour, crew 4, riders 4 | 40mm QF 2pdr, range 170 m, pen 46 mm at 170 m (AP) | AP 75 | MGs: coaxial B.E.S.A. (optic), hull B.E.S.A. | side skirts\n Crusader Mk.I CS: Tank, medium armour, crew 4, riders 4 | 76mm QF 3-inch, range 180 m | HE 30 | MGs: coaxial B.E.S.A. (optic), hull B.E.S.A. | side skirts"}
; -- group h_two_bl6_howitzers --
; [new] card "two_bl6_howitzers_hero(eng)" cost 8.0 lvl 1 | soldiers veh_supp_smle x4 | vehicles bl6, bl6 | tags eng artillery heavy heavyart hero 41 | units/eng/vehicles_41.set:133
; carddesc v1 52ac5148 2026-12-26
{"two_bl6_howitzers_hero(eng)" "Brings: 2 x BL 6\' 26 cwt\n Each: heavy field howitzer | Crew 2\n Gun: 152mm BL 6-inch | range 350 m\n Rounds: HE 6\n Notes: needs a tow"}
; -- group h_matilda_squadron --
; [new] card "matilda_squadron_hero(eng)" cost 16.0 lvl 1 | soldiers tankman x15, tkman2_rev x5 | vehicles mk2a, mk2a, mk2a, mk2a, mk2a | tags eng medium hero 41 | units/eng/vehicles_41.set:136
; carddesc v1 d8b125cc 2026-12-26
{"matilda_squadron_hero(eng)" "Brings: 5 x Matilda Mk.IIA\n Each: tank, heavy armour | Crew 4 | Riders 4\n Gun: 40mm QF 2pdr | range 170 m | pen 46 mm at 170 m (AP)\n Rounds: AP 93\n MGs: coaxial B.E.S.A. (optic)"}
; -- group h_royal_engineers --
; [new] card "royal_engineers_42_hero(eng)" cost 1.0 lvl 1 | soldiers saper2 x3, saper3 x3 | vehicles dodge | tags hero 42 eng | units/eng/vehicles_42.set:107
; carddesc v1 f4cbf386 2026-12-26
{"royal_engineers_42_hero(eng)" "Brings: Dodge WC-56, 6 men\n Car, unarmoured | Riders 4\n Does: tows guns\n Men 6 | Skill 3\n Weapons: Sten Mk.II x6\n AT: AT mine x18, Dynamite x6"}
; -- group h_desert_supply_column --
; [new] card "desert_supply_column_hero(eng)" cost 1.0 lvl 1 | soldiers vehicle_supporter x4 | vehicles bedford_art, bedford_inf | tags eng hero 42 | units/eng/vehicles_42.set:110
; carddesc v1 21473b71 2026-12-26
{"desert_supply_column_hero(eng)" "Brings: Bedford OYD Heavy Ammo Truck, Bedford OYD Infantry Ammo Truck\n Bedford OYD Heavy Ammo Truck: Supply truck, unarmoured, crew 2 | tows guns, resupplies ammunition nearby\n Bedford OYD Infantry Ammo Truck: Supply truck, unarmoured, crew 2, riders 10 | tows guns, resupplies ammunition nearby"}
; -- group h_captured_breda --
; [new] card "captured_breda_42_hero(eng)" cost 2.0 lvl 1 | soldiers vehicle_supporter x4 | vehicles 20mm_breda_1935, 20mm_breda_1935 | tags eng hero 42 | units/eng/vehicles_42.set:117
; carddesc v1 673861e5 2026-12-26
{"captured_breda_42_hero(eng)" "Brings: 2 x Breda M35\n Each: AA gun | Crew 2\n Gun: 2cm Breda M35 L/65 | range 160 m | pen 14 mm at 160 m (AP)\n Rounds: AP 75, HE 75\n Notes: needs a tow"}
; -- group h_sas_jeep_raiders --
; [new] card "sas_jeep_raiders_hero(eng)" cost 4.0 lvl 1 | soldiers sas_cpl_th, eng_sas_rifle1 x4, sas_2ic_th | vehicles np_willysmb_en, np_willysmb_en, np_willysmb_en | tags eng hero 42 | units/eng/vehicles_42.set:128
; carddesc v1 fb8ae7af 2026-12-26
{"sas_jeep_raiders_hero(eng)" "Brings: 3 x Willys MB .30 cal M1919, 6 men\n Each: car, unarmoured | Riders 2\n MGs: main .30 cal M1919\n Does: tows guns\n Men 6 | Skill 7\n Weapons: Lee-Enfield No.1 Mk.III* [Veteran] x4, Thompson M1A1 x2\n AT: AT grenade N73 x6, Dynamite x4"}
; -- group h_highland_rifle_platoon --
; [new] card "highland_rifle_platoon_hero(eng)" cost 5.0 lvl 1 | soldiers eng_sl_scot_th x3, eng_rifle_scot x21, eng_mgun_scot x3, eng_mgun_assist_scot x3, eng_boys_rfl, eng_light_mortar | tags frontline_cp infantry eng hero 42 | units/eng/vehicles_42.set:132
; carddesc v1 ee803862 2026-12-26
{"highland_rifle_platoon_hero(eng)" "Men 32 | Skill 1-6\n Rifles: Lee-Enfield No.1 Mk.III* x25, Boys .55 Mk.I\n SMGs: Thompson M1A1 x3 | MGs: Bren x3\n Mortars: 2-inch Mk.II | AT: AT grenade N73 x4\n Grenades: Mills bomb No.36 x32 | Smoke: 6\n Tools: Small shovel x32, Shovel and bags x27\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- group h_two_6_pounders --
; [new] card "two_6_pounders_hero(eng)" cost 5.0 lvl 1 | soldiers vehicle_supporter x8 | vehicles bedford, qf6_42, bedford, qf6_42 | tags eng hero 42 | units/eng/vehicles_42.set:135
; carddesc v1 9648f50b 2026-12-26
{"two_6_pounders_hero(eng)" "Brings: 2 x QF 6-pdr towed by 2 x Bedford OYD\n Bedford OYD: Supply truck, unarmoured, crew 2, riders 10 | tows guns, resupplies ammunition nearby\n QF 6-pdr: Medium AT gun, crew 2 | 57mm QF 6pdr, range 190 m, pen 81 mm at 190 m (AP) | AP 5, HE 5 | needs a tow"}
; -- group h_m3_lee_pair --
; [new] card "m3_lee_pair_hero(eng)" cost 5.0 lvl 1 | soldiers tankman x8, tankman2 x2 | vehicles grant_m3, grant_m3 | tags eng medium hero 42 | units/eng/vehicles_42.set:138
; carddesc v1 b0bc2e59 2026-12-26
{"m3_lee_pair_hero(eng)" "Brings: 2 x M3 Lee\n Each: self-propelled gun, medium armour | Crew 5 | Riders 4\n Gun: 75mm M3 | range 190 m | pen 69 mm at 190 m (AP)\n Rounds: AP 50, HE 27\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .30 cal M1919\n 2nd gun: 37mm M5 | AP 30, HE 27\n Notes: no turret"}
; -- group h_veteran_sherman_ii --
; [new] card "veteran_sherman_ii_hero(eng)" cost 5.0 lvl 1 | soldiers tankman x4, tankman2 | vehicles m4a1_eng | tags medium hero 42 eng | units/eng/vehicles_42.set:141
; carddesc v1 4ce324a5 2026-12-26
{"veteran_sherman_ii_hero(eng)" "Brings: Sherman II\n Tank, heavy armour | Crew 5 | Riders 4\n Gun: 75mm M3 | range 190 m | pen 70 mm at 190 m (AP)\n Rounds: AP 37, HE 50\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919\n Notes: side skirts"}
; -- group h_royal_artillery --
; [new] card "royal_artillery_42_hero(eng)" cost 7.0 lvl 1 | soldiers vehicle_supporter x8 | vehicles bedford, pdr25_vet, bedford, pdr25_vet | tags eng artillery hero 42 | units/eng/vehicles_42.set:144
; carddesc v1 55d63299 2026-12-26
{"royal_artillery_42_hero(eng)" "Brings: 2 x QF 25-pdr [Veteran] towed by 2 x Bedford OYD\n Bedford OYD: Supply truck, unarmoured, crew 2, riders 10 | tows guns, resupplies ammunition nearby\n QF 25-pdr [Veteran]: Gun, crew 2 | 88mm OQF Mk. II, range 410 m, direct fire to 180 m, pen 66 mm at 180 m (AP) | AP 6, HE 12 | needs a tow"}
; -- group h_kingforce_churchills --
; [new] card "kingforce_churchills_hero(eng)" cost 8.0 lvl 1 | soldiers tankman x6, tankman2 x2 | vehicles mk4_42, mk4_42 | tags eng hero 42 | units/eng/vehicles_42.set:147
; carddesc v1 6ca3dd02 2026-12-26
{"kingforce_churchills_hero(eng)" "Brings: 2 x Churchill Mk.IV\n Each: tank, heavy armour | Crew 4 | Riders 4\n Gun: 57mm QF 6pdr | range 190 m | pen 81 mm at 190 m (AP)\n Rounds: AP 48, HE 36\n MGs: coaxial B.E.S.A. (optic), hull B.E.S.A.\n Notes: side skirts"}
; -- group h_sherman_ii_troop --
; [new] card "sherman_ii_troop_hero(eng)" cost 9.0 lvl 1 | soldiers tankman x12, tankman2 x3 | vehicles m4a1_eng, m4a1_eng, m4a1_eng | tags eng medium hero 42 | units/eng/vehicles_42.set:150
; carddesc v1 74cb35f6 2026-12-26
{"sherman_ii_troop_hero(eng)" "Brings: 3 x Sherman II\n Each: tank, heavy armour | Crew 5 | Riders 4\n Gun: 75mm M3 | range 190 m | pen 70 mm at 190 m (AP)\n Rounds: AP 37, HE 50\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919\n Notes: side skirts"}
; -- group h_crusader_iii_squadron --
; [new] card "crusader_iii_squadron_hero(eng)" cost 10.0 lvl 1 | soldiers tankman x15, tankman2 x5 | vehicles mk6_42, mk6_42, mk6_42, crusaderics, crusaderics | tags eng hero 42 | units/eng/vehicles_42.set:153
; carddesc v1 7171b5b6 2026-12-26
{"crusader_iii_squadron_hero(eng)" "Brings: 3 x Crusader Mk.III, 2 x Crusader Mk.I CS\n Crusader Mk.III: Tank, medium armour, crew 4, riders 4 | 57mm QF 6pdr, range 190 m, pen 81 mm at 190 m (AP) | AP 37, HE 28 | MGs: coaxial B.E.S.A. (optic) | side skirts\n Crusader Mk.I CS: Tank, medium armour, crew 4, riders 4 | 76mm QF 3-inch, range 180 m | HE 30 | MGs: coaxial B.E.S.A. (optic), hull B.E.S.A. | side skirts"}
; -- group h_medium_battery --
; [new] card "medium_battery_hero(eng)" cost 15.0 lvl 1 | soldiers vehicle_supporter x8 | vehicles bl45, bl45, bl6, bl6 | tags eng artillery heavy heavyart hero 42 | units/eng/vehicles_42.set:156
; carddesc v1 58609180 2026-12-26
{"medium_battery_hero(eng)" "Brings: 2 x BL 4.5 inch Medium Gun, 2 x BL 6\' 26 cwt\n BL 4.5 inch Medium Gun: Field gun, crew 2 | BL 4.5 inch, range 600 m | HE 8 | needs a tow\n BL 6\' 26 cwt: Heavy field howitzer, crew 2 | 152mm BL 6-inch, range 350 m | HE 6 | needs a tow"}
; -- group h_two_m7_priest --
; [new] card "two_m7_priest_hero(eng)" cost 16.0 lvl 1 | soldiers tankman x6, tankman2 x2 | vehicles m7_eng, m7_eng | tags eng artillery hero 42 | units/eng/vehicles_42.set:159
; carddesc v1 e7996bc5 2026-12-26
{"two_m7_priest_hero(eng)" "Brings: 2 x M7 Priest\n Each: medium self-propelled howitzer, medium armour | Crew 4\n Gun: 105mm M2A1 | range 380 m\n Rounds: HE 12, Smoke 6\n MGs: roof .50 cal M2HB\n Notes: open top, no turret"}
; -- group h_sniper_jeep --
; [new] card "sniper_jeep_hero(eng)" cost 1.0 lvl 1 | soldiers eng_sniper x2 | vehicles willysmb_eng | tags eng hero 43 | units/eng/vehicles_43-44.set:166
; carddesc v1 451c09f1 2026-12-26
{"sniper_jeep_hero(eng)" "Brings: Willys MB, 2 men\n Car, unarmoured\n MGs: main .30 cal M1919\n Does: tows guns\n Men 2 | Skill 6\n Weapons: Lee-Enfield No.1 Mk.III* (T) [Veteran] x2"}
; -- group h_airlanding_6_pdr --
; [new] card "airlanding_6_pdr_hero(eng)" cost 3.0 lvl 1 | soldiers vehicle_supporter x4 | vehicles np_willysmb_en, qf6_43 | tags eng hero 43 | units/eng/vehicles_43-44.set:191
; carddesc v1 8c52250f 2026-12-26
{"airlanding_6_pdr_hero(eng)" "Brings: QF 6-pdr towed by Willys MB .30 cal M1919\n Willys MB .30 cal M1919: Car, unarmoured, crew 2, riders 2 | MGs: main .30 cal M1919 | tows guns\n QF 6-pdr: Medium AT gun, crew 2 | 57mm QF 6pdr, range 190 m, pen 110 mm at 190 m (APCR) | AP 6, APCR 4, HE 5 | needs a tow"}
; -- group h_universal_carrier_wasp --
; [new] card "universal_carrier_wasp_43_hero(eng)" cost 3.0 lvl 1 | soldiers vehicle_supporter x2 | vehicles wasp | tags eng flamethrower hero 43 | units/eng/vehicles_43-44.set:194
; carddesc v1 e36ff406 2026-12-26
{"universal_carrier_wasp_43_hero(eng)" "Brings: Universal Carrier 'Wasp'\n Armoured vehicle, light armour | Crew 2\n Flamer: Flamethrower\n Does: tows guns\n Notes: open top"}
; -- group h_two_75mm_pack_howitzers --
; [new] card "two_75mm_pack_howitzers_hero(eng)" cost 5.0 lvl 1 | soldiers vehicle_supporter x8 | vehicles np_willysmb_en, m8_howitzer, np_willysmb_en, m8_howitzer | tags eng artillery hero 43 | units/eng/vehicles_43-44.set:197
; carddesc v1 1e3c311c 2026-12-26
{"two_75mm_pack_howitzers_hero(eng)" "Brings: 2 x M8 towed by 2 x Willys MB .30 cal M1919\n Willys MB .30 cal M1919: Car, unarmoured, crew 2, riders 2 | MGs: main .30 cal M1919 | tows guns\n M8: Light howitzer, crew 2 | 75mm M2, range 180 m, pen 91 mm at 180 m (HEAT) | HEAT 3, HE 6, Smoke 6 | needs a tow"}
; -- group h_churchill_avre --
; [new] card "churchill_avre_43_hero(eng)" cost 5.0 lvl 1 | soldiers tankman x3, tankman2 | vehicles churchill_avre | tags hero 43 eng | units/eng/vehicles_43-44.set:200
; carddesc v1 c9c29967 2026-12-26
{"churchill_avre_43_hero(eng)" "Brings: Churchill AVRE\n Super heavy self-propelled gun, heavy armour | Crew 4 | Riders 4\n Gun: 290mm Spigot mortar | range 80 m | pen 400 mm at 80 m (AP)\n Rounds: AP 31\n MGs: coaxial B.E.S.A. (optic), hull B.E.S.A.\n Notes: side skirts"}
; -- group h_raf_hawker_typhoon_airst --
; [new] card "raf_hawker_typhoon_airstrike_forward_air_controller_43_hero(eng)" cost 6.0 lvl 1 | soldiers eng_radioman_airstrike | tags frontline_cp infantry eng hero 43 | units/eng/vehicles_43-44.set:204
; carddesc v1 e21b8a40 2026-12-26
{"raf_hawker_typhoon_airstrike_forward_air_controller_43_hero(eng)" "Men 1 | Skill 3\n SMGs: Sten Mk.II | Arms: RP-3 Rocket Airstrike signal gun\n Tools: Small shovel | Builds: shovel scrape"}
; -- group h_paratrooper_platoon --
; [new] card "paratrooper_platoon_43_hero(eng)" cost 7.0 lvl 1 | soldiers eng_para_cpl_mk2 x4, eng_para_sic_mk2 x3, eng_paratrooper_bren x4, eng_paratrooper_carbine x17, eng_paratroopr_em2 x3, eng_para_mor_mk2 x3 | tags frontline_cp infantry eng hero 43 | units/eng/vehicles_43-44.set:208
; carddesc v1 ee92b8dc 2026-12-26
{"paratrooper_platoon_43_hero(eng)" "Men 34 | Skill 6 (7 leaders 7)\n Rifles: Lee-Enfield No.1 Mk.III* [Veteran] x17, Lee-Enfield No.1 Mk.III* (T) [Veteran] x3\n SMGs: Sten Mk.II x10 | MGs: Bren x4\n Mortars: 2-inch Mk.II x3 | AT: AT grenade N73 x34\n Grenades: Mills bomb No.36 x68 | Smoke: ~40\n Tools: Small shovel x34 | Builds: shovel scrape"}
; -- group h_two_17_pounders --
; [new] card "two_17_pounders_hero(eng)" cost 9.0 lvl 1 | soldiers vehicle_supporter x8 | vehicles m3_eng_single, qf17_43, m3_eng_single, qf17_43 | tags eng medium hero 43 | units/eng/vehicles_43-44.set:211
; carddesc v1 7657e678 2026-12-26
{"two_17_pounders_hero(eng)" "Brings: 2 x QF 17-pdr towed by 2 x M5A1\n M5A1: Armoured vehicle, light armour, crew 2 | MGs: main .50 cal M2HB | tows guns, resupplies ammunition nearby | open top\n QF 17-pdr: Heavy AT gun, crew 2 | 76mm Mk.IV, range 230 m, pen 113 mm at 230 m (AP) | AP 5, HE 5 | needs a tow"}
; -- group h_sherman_battlegroup --
; [new] card "sherman_battlegroup_hero(eng)" cost 9.0 lvl 1 | soldiers tankman x20, tankman2 x5 | vehicles m4a4, m4a4, m4a4, m4a1_eng, m4a1_eng | tags eng medium hero 43 | units/eng/vehicles_43-44.set:214
; carddesc v1 567408ca 2026-12-26
{"sherman_battlegroup_hero(eng)" "Brings: 3 x Sherman V, 2 x Sherman II\n Sherman V: Tank, medium armour, crew 5, riders 4 | 75mm M3, range 190 m, pen 70 mm at 190 m (AP) | AP 38, HE 58 | MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919 | side skirts\n Sherman II: Tank, heavy armour, crew 5, riders 4 | 75mm M3, range 190 m, pen 70 mm at 190 m (AP) | AP 37, HE 50 | MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919 | side skirts"}
; -- group h_three_churchill_mk_iv --
; [new] card "three_churchill_mk_iv_hero(eng)" cost 10.0 lvl 1 | soldiers tankman x9, tankman2 x3 | vehicles mk4_42, mk4_42, mk4_42 | tags eng medium hero 43 | units/eng/vehicles_43-44.set:217
; carddesc v1 5bcb6336 2026-12-26
{"three_churchill_mk_iv_hero(eng)" "Brings: 3 x Churchill Mk.IV\n Each: tank, heavy armour | Crew 4 | Riders 4\n Gun: 57mm QF 6pdr | range 190 m | pen 81 mm at 190 m (AP)\n Rounds: AP 48, HE 36\n MGs: coaxial B.E.S.A. (optic), hull B.E.S.A.\n Notes: side skirts"}
; -- group h_bl_7_2_inch --
; [new] card "bl_7_2_inch_hero(eng)" cost 10.0 lvl 1 | soldiers vehicle_supporter x2, tankman, tankman2 | vehicles bl72, m4a3m_eng_single | tags eng artillery heavy heavyart hero 43 | units/eng/vehicles_43-44.set:236
; carddesc v1 e9cb3904 2026-12-26
{"bl_7_2_inch_hero(eng)" "Brings: BL 7.2-inch Howitzer towed by M4A3M\n BL 7.2-inch Howitzer: Super-heavy field howitzer, crew 2 | 183mm BL 7.2 inch, range 600 m, pen 400 mm at 600 m (AP) | AP 2 | needs a tow\n M4A3M: Tank, medium armour, crew 2, riders 4 | MGs: roof .50 cal M2HB | tows heavy guns"}
; -- group h_two_long_toms --
; [new] card "two_long_toms_hero(eng)" cost 14.0 lvl 1 | soldiers vehicle_supporter x8 | vehicles longtom_155mm, longtom_155mm, m4a3m, m4a3m | tags eng artillery heavy heavyart medium hero 43 | units/eng/vehicles_43-44.set:239
; carddesc v1 c0e7726f 2026-12-26
{"two_long_toms_hero(eng)" "Brings: 2 x Long Tom towed by 2 x M4A3M\n Long Tom: Heavy field howitzer, crew 2 | 155mm Long tom, range 760 m, pen 60 mm at 760 m (AP) | AP 3, HE 6, Smoke 6 | needs a tow\n M4A3M: Minesweeper prime mover, medium armour, crew 2, riders 4 | MGs: roof .50 cal M2HB | tows heavy guns"}
; -- group h_two_m7_priest --
; [new] card "two_m7_priest_43_hero(eng)" cost 18.0 lvl 1 | soldiers tankman x6, tankman2 x2 | vehicles m7_eng, m7_eng | tags eng artillery hero 43 | units/eng/vehicles_43-44.set:242
; carddesc v1 e7996bc5 2026-12-26
{"two_m7_priest_43_hero(eng)" "Brings: 2 x M7 Priest\n Each: medium self-propelled howitzer, medium armour | Crew 4\n Gun: 105mm M2A1 | range 380 m\n Rounds: HE 12, Smoke 6\n MGs: roof .50 cal M2HB\n Notes: open top, no turret"}
; -- group h_staghound_mk_iii --
; [new] card "staghound_mk_iii_45_hero(eng)" cost 3.0 lvl 1 | soldiers tankman x3, tankman2 | vehicles staghound_e1 | tags hero 45 eng | units/eng/vehicles_45.set:155
; carddesc v1 cc80b902 2026-12-26
{"staghound_mk_iii_45_hero(eng)" "Brings: Staghound T17E1 'Tulip'\n Armoured vehicle, medium armour | Crew 4\n Gun: 37mm M6 | range 180 m | pen 57 mm at 180 m (AP)\n Rounds: AP 40, HE 40, Rockets 8\n MGs: main 93mm Tulip rockets, coaxial .30 cal M1919 (optic), hull .30 cal M1919\n Does: tows guns"}
; -- group h_captured_panther_cuckoo --
; [new] card "captured_panther_cuckoo_hero(eng)" cost 12.0 lvl 1 | soldiers tankman x4, tankman2 | vehicles pz5g | tags heavy hero 45 eng | units/eng/vehicles_45.set:185
; carddesc v1 bb7a9260 2026-12-26
{"captured_panther_cuckoo_hero(eng)" "Brings: PzKpfw V Panther Ausf. G\n Medium tank, heavy armour | Crew 5 | Riders 4\n Gun: 75mm KwK 42 L/70 | range 230 m | pen 159 mm at 230 m (APCR)\n Rounds: AP 36, APCR 4, HE 41\n MGs: coaxial MG 34 (optic), hull MG 34 (optic), roof MG 42\n Notes: side skirts"}
; ==== 2026-12-27 owner: "Add them all where they make sense to replace another/ can fill out": more special points cards of the 1941 to 1945 buy menus ====
; -- group h_operation_tombola --
; [new] card "operation_tombola_hero(eng)" cost 5.0 lvl 1 | soldiers eng_sas_cpl, eng_sas_2ic, eng_sas_bran_assist, eng_sas_at_rifle, eng_sas_bren2 x2, eng_sas_bren2_assist x2, eng_sas_rifle1, eng_sas_at_rifle_assist, eng_paratrooper_carbine x2, rus/rus_partisan_rifle x9, rus/rus_partisan_smg x12, rus/rus_partisan_mp38 x6, rus/rus_partisan_at x3, rus/rus_partisan_mg x3 | vehicles airborne_spawner, airborne_spawner_m8_howitzer | tags eng hero 45 | units/eng/vehicles_45.set:184
; carddesc v1 2216ee1c 2026-12-27
{"operation_tombola_hero(eng)" "Brings: Dropzone, Dropzone with M8 howitzer, 45 men\n Dropzone: Drop-zone\n Dropzone with M8 howitzer: Drop-zone | Drops: M8 howitzer\n Men 45 | Skill 1 (10 men 7, 2 men 6)\n Weapons: PPSh-41 x12, Mosin-Nagant 1891/30 x9, MP 38 x6, Lee-Enfield No.1 Mk.III* [Veteran] x6, Sten Mk.V x4\n AT: AT grenade N73 x8, Panzerfaust 30 x3, Dynamite x2"}
; -- group h_captured_m11_39_troop --
; [new] card "captured_m11_39_troop_hero(eng)" cost 4.0 lvl 1 | soldiers tankman x6, tkman2_rev x3 | vehicles m1139, m1139, m1139 | tags eng medium hero 41 | units/eng/vehicles_41.set:118
; carddesc v1 2d46fe61 2026-12-27
{"captured_m11_39_troop_hero(eng)" "Brings: 3 x Carro Armato M11/39\n Each: tank, medium armour | Crew 3\n Gun: 3.7cm Vickers-Terni L/40 | range 180 m | pen 34 mm at 180 m (AP)\n Rounds: AP 41, HE 42\n MGs: main 2 x Breda modello 38"}
; -- group h_nijmegen_assault_group --
; [new] card "nijmegen_assault_group_hero(eng)" cost 5.0 lvl 1 | soldiers tankman x4, tankman2, usa/usa_elite_sgt x2, usa/usa_82ndairborne_carbine x4, usa/usa_82ndairborne_sniper x2, usa/usa_82ndairborne_rifle x6, usa/usa_elite_grenadier x2, usa/usa_82ndairborne_bar x2, usa/usa_82ndairborne_barassist x2, usa/usa_82ndairborne_mg x2, usa/usa_82ndairborne_mgassist x2 | vehicles m4a4 | tags eng medium hero y44 | units/eng/vehicles_43-44.set:252
; carddesc v1 1661cea2 2026-12-27
{"nijmegen_assault_group_hero(eng)" "Brings: Sherman V, 24 men\n Tank, medium armour | Crew 5 | Riders 4\n Gun: 75mm M3 | range 190 m | pen 70 mm at 190 m (AP)\n Rounds: AP 38, HE 58\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919\n Notes: side skirts\n Men 24 | Skill 5 (2 leaders 6)\n Weapons: M1 Garand x10, M1A1 Carbine x8, Thompson M1A1 x2, M1903A4 Springfield w/ M73 Scope x2, M1 Garand w/ M7 Grenade Launcher x2\n AT: M9A1 Anti-tank grenade (HEAT) x2"}
; -- group h_salamaua_raiders --
; [new] card "salamaua_raiders_hero(eng)" cost 3.0 lvl 1 | soldiers eng_anzac_sl x2, eng_anzac_smg_thompson x4, eng_anzac_mg x2, eng_anzac_rifle x6, eng_pioneer_1trench x4 | tags frontline_cp infantry eng hero 42 | units/eng/vehicles_42.set:135
; carddesc v1 2467f4dc 2026-12-27
{"salamaua_raiders_hero(eng)" "Men 18 | Skill 4 (2 leaders 5)\n Rifles: Lee-Enfield No.1 Mk.III* x10\n SMGs: Thompson M1A1 w/ 50-round drum x6 | MGs: Bren x2\n AT: AT grenade N73 x18, AT mine x20\n Grenades: Mills bomb No.36 x48, Satchel charge x8\n Smoke: 26\n Tools: Small shovel x18, Shovel and bags x16, Trench shovel x4\n Builds: foxhole (shallow, deep, big), long trench, breastwork, shovel scrape"}
; -- group h_paradropped_field_gun --
; [new] card "paradropped_field_gun_hero(eng)" cost 3.0 lvl 1 | soldiers eng_paratrooper_carbine x2 | vehicles airborne_spawner_m8_howitzer | tags eng hero 43 | units/eng/vehicles_43-44.set:201
; carddesc v1 34eb29c8 2026-12-27
{"paradropped_field_gun_hero(eng)" "Brings: Dropzone with M8 howitzer, 2 men\n Drop-zone\n Drops: M8 howitzer\n Men 2 | Skill 6\n Weapons: Lee-Enfield No.1 Mk.III* [Veteran] x2\n AT: AT grenade N73 x2"}
; -- group h_bridge_demolition_half_t --
; [new] card "bridge_demolition_half_troop_hero(eng)" cost 3.0 lvl 1 | soldiers tankman x2, tankman2, vehicle_supporter x5, eng_at_miner x4 | vehicles mk2daimler_43, m3_eng_single, willysmb_eng | tags eng hero y44 | units/eng/vehicles_43-44.set:233
; carddesc v1 630dab67 2026-12-27
{"bridge_demolition_half_troop_hero(eng)" "Brings: Daimler AC Mk.I, M5A1, Willys MB, 4 men\n Daimler AC Mk.I: Armoured car, light armour, crew 3 | 40mm QF 2pdr, range 170 m, pen 57 mm at 170 m (AP) | AP 34, HE 18 | MGs: coaxial B.E.S.A. (optic) | tows guns\n M5A1: Armoured vehicle, light armour, crew 2 | MGs: main .50 cal M2HB | tows guns, resupplies ammunition nearby | open top\n Willys MB: Car, unarmoured, crew 3 | MGs: main .30 cal M1919 | tows guns\n Men 4 | Skill 3\n Weapons: Sten Mk.II x4\n AT: AT mine x36"}
; -- group h_south_pacific_scouts --
; [new] card "south_pacific_scouts_hero(eng)" cost 2.0 lvl 1 | soldiers eng_anzac_sl x2, eng_anzac_smg x4, eng_anzac_rifle x10, eng_anzac_mg x2 | tags frontline_cp infantry eng hero 43 | units/eng/vehicles_43-44.set:185
; carddesc v1 fa49bcb9 2026-12-27
{"south_pacific_scouts_hero(eng)" "Men 18 | Skill 4 (2 leaders 5)\n Rifles: Lee-Enfield No.1 Mk.III* x10\n SMGs: Thompson M1A1 w/ 50-round drum x2, Owen Gun x4\n MGs: Bren x2 | AT: AT grenade N73 x22, AT mine x16\n Grenades: Mills bomb No.36 x48 | Smoke: 34\n Tools: Small shovel x18, Shovel and bags x12\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- group h_tennis_court_tank --
; [new] card "tennis_court_tank_hero(eng)" cost 3.0 lvl 1 | soldiers tankman x4, tankman2, eng_squadleader, eng_squadleader_asst, eng_rifleman_smoke x4, eng_rifle_grenadier, eng_mgun, eng_mgun_asst, eng_piat_rifle | vehicles grant_m3 | tags eng medium hero y44 | units/eng/vehicles_43-44.set:236
; carddesc v1 c42a927c 2026-12-27
{"tennis_court_tank_hero(eng)" "Brings: M3 Lee, 10 men\n Self-propelled gun, medium armour | Crew 5 | Riders 4\n Gun: 75mm M3 | range 190 m | pen 69 mm at 190 m (AP)\n Rounds: AP 50, HE 27\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919, roof .30 cal M1919\n 2nd gun: 37mm M5 | AP 30, HE 27\n Notes: no turret\n Men 10 | Skill 4 (2 leaders 5)\n Weapons: Lee-Enfield No.1 Mk.III* x8, Sten Mk.V, Lee-Enfield No.1 Mk.III* w/ Grenade Cup Discharger, Bren\n AT: AT grenade N73 ~6, P.I.A.T. Mk.I"}
; -- group h_catalina_gun_crews --
; [new] card "catalina_gun_crews_hero(eng)" cost 2.0 lvl 1 | soldiers vehicle_supporter x4 | vehicles browning_m2hb, browning_m2hb | tags eng hero 42 | units/eng/vehicles_42.set:120
; carddesc v1 1ba1f9e1 2026-12-27
{"catalina_gun_crews_hero(eng)" "Brings: 2 x .50 cal M2HB Browning 1917 Tripod\n Each: machine gun | Crew 2\n MGs: .50 cal M2HB"}
; -- group h_dalforce_volunteers --
; [new] card "dalforce_volunteers_hero(eng)" cost 3.0 lvl 1 | soldiers usa/shotgun x24, rus/rus_partisan_rifle x16 | tags frontline_cp infantry eng hero 42 | units/eng/vehicles_42.set:139
; carddesc v1 1835bfa7 2026-12-27
{"dalforce_volunteers_hero(eng)" "Men 40 | Skill 3 (16 men 1)\n Rifles: M12 Shotgun x24, Mosin-Nagant 1891/30 x16\n Grenades: Mk2 grenade x48, Incendiary Mixture ~4\n Smoke: 24 | Tools: Small shovel x16\n Builds: shovel scrape"}
; -- group h_andersons_column --
; [new] card "andersons_column_hero(eng)" cost 4.0 lvl 1 | soldiers vehicle_supporter x4, aus_sl x3, aus_2ic x3, aus_rifle x18, aus_bren x3, aus_bren_asst x3 | vehicles universal_carrier, qf2_40 | tags eng hero 42 | units/eng/vehicles_42.set:145
; carddesc v1 0228c6b1 2026-12-27
{"andersons_column_hero(eng)" "Brings: QF 2-pdr towed by Universal Carrier, 30 men\n Universal Carrier: Troop carrier, light armour, crew 2, riders 2 | MGs: hull Bren | tows guns | open top\n QF 2-pdr: Gun, crew 2 | 40mm QF 2pdr, range 170 m, pen 46 mm at 170 m (AP) | AP 5 | needs a tow\n Men 30 | Skill 4 (3 leaders 5)\n Weapons: Lee-Enfield No.1 Mk.III* x24, Thompson M1A1 x3, Bren x3"}
; -- group h_kasserine_rearguard --
; [new] card "kasserine_rearguard_hero(eng)" cost 4.0 lvl 1 | soldiers tankman x9, tankman2 x3 | vehicles mk3_43, mk3_43, mk6_42 | tags eng hero 43 | units/eng/vehicles_43-44.set:204
; carddesc v1 3407f2ff 2026-12-27
{"kasserine_rearguard_hero(eng)" "Brings: 2 x Valentine Mk.III, Crusader Mk.III\n Valentine Mk.III: Tank, heavy armour, crew 4, riders 4 | 40mm QF 2pdr, range 170 m, pen 57 mm at 170 m (AP) | AP 61 | MGs: coaxial B.E.S.A. (optic)\n Crusader Mk.III: Tank, medium armour, crew 4, riders 4 | 57mm QF 6pdr, range 190 m, pen 81 mm at 190 m (AP) | AP 37, HE 28 | MGs: coaxial B.E.S.A. (optic) | side skirts"}
; -- group h_falluja_column --
; [new] card "falluja_column_hero(eng)" cost 3.0 lvl 1 | soldiers veh_supp_smle x2, sqldr_40_th x2, rifle_40 x16, mgun_40 x2 | vehicles m8_howitzer | tags eng artillery hero 41 | units/eng/vehicles_41.set:111
; carddesc v1 50a37cb2 2026-12-27
{"falluja_column_hero(eng)" "Brings: M8, 20 men\n Light howitzer | Crew 2\n Gun: 75mm M2 | range 180 m | pen 91 mm at 180 m (HEAT)\n Rounds: HEAT 3, HE 6, Smoke 6\n Notes: needs a tow\n Men 20 | Skill 3 (2 leaders 4)\n Weapons: Lee-Enfield No.1 Mk.III* x16, Thompson M1A1 x2, Bren x2\n AT: AT grenade N73 x2"}
; -- group h_commandos_and_sherman --
; [new] card "commandos_and_sherman_hero(eng)" cost 3.0 lvl 1 | soldiers tankman x4, tankman2, eng_commando_cpl_smg, eng_commando_sl, eng_commando_smg x2, eng_commando_carbine x2, eng_commando_bren x2, eng_commando_bren_assist x2 | vehicles m4a4 | tags eng medium hero 45 | units/eng/vehicles_45.set:172
; carddesc v1 ad5907d7 2026-12-27
{"commandos_and_sherman_hero(eng)" "Brings: Sherman V, 10 men\n Tank, medium armour | Crew 5 | Riders 4\n Gun: 75mm M3 | range 190 m | pen 70 mm at 190 m (AP)\n Rounds: AP 38, HE 58\n MGs: coaxial .30 cal M1919 (optic), hull .30 cal M1919\n Notes: side skirts\n Men 10 | Skill 6 (2 leaders 7)\n Weapons: Sten Mk.V x4, Lee-Enfield No.1 Mk.III* [Veteran] x4, Bren x2\n AT: AT grenade N73 x10, AT mine x4"}
; -- group h_dual_captured_47mm_at_gu --
; [new] card "dual_captured_47mm_at_gun_hero(eng)" cost 2.0 lvl 1 | soldiers vehicle_supporter x4 | vehicles pak47, pak47 | tags eng hero 42 | units/eng/vehicles_42.set:123
; carddesc v1 a1154095 2026-12-27
{"dual_captured_47mm_at_gun_hero(eng)" "Brings: 2 x 47mm Type 1\n Each: light AT gun | Crew 2\n Gun: 47mm Type 1 | range 180 m | pen 48 mm at 180 m (AP)\n Rounds: AP 5, HE 5\n Notes: needs a tow"}
; -- group h_hughesiliers --
; [new] card "hughesiliers_hero(eng)" cost 3.0 lvl 1 | soldiers veh_supp_smle x27, mgun_40 x3 | tags frontline_cp infantry eng hero 41 | units/eng/vehicles_41.set:115
; carddesc v1 48dbade0 2026-12-27
{"hughesiliers_hero(eng)" "Men 30 | Skill 4 (3 men 3)\n Rifles: Lee-Enfield No.1 Mk.III* x27 | MGs: Bren x3\n Tools: Shovel and bags x3\n Builds: foxhole (shallow, deep), breastwork"}
; -- group h_hill_levies --
; [new] card "hill_levies_hero(eng)" cost 3.0 lvl 1 | soldiers gurk_2ic x3, veh_supp_smle x21, ind_bren x3 | tags frontline_cp infantry eng hero y44 | units/eng/vehicles_43-44.set:240
; carddesc v1 1e323a5b 2026-12-27
{"hill_levies_hero(eng)" "Men 27 | Skill 4 (3 leaders 5)\n Rifles: Lee-Enfield No.1 Mk.III* x24 | MGs: Bren x3\n Grenades: Mills bomb No.36 x6 | Smoke: 3\n Tools: Shovel and bags x3\n Builds: foxhole (shallow, deep), breastwork"}

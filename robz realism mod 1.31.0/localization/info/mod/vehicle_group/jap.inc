; info.lng mod part: info/squad/* keys of cards that group several entities (vehicles with soldiers, copies of units), side jap
; 2026-12-10 owner: "Break the year copies up", "Max pen at max of its gun range" - card split, and howitzer texts: range of the gun, pen of its direct-fire weapon; rewritten by tools/carddesc
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- button squad1, group squad_5 --
; [new] card "elites_drop(jap)" cost 304 lvl 1 | soldiers jap_teishin_type2rifle x4, jap_teishin_type2rifle_apminer x3, jap_teishin_mg x2, jap_teishin_type100_44_apminer x4, teishin_type97_atr, teishin_type97_atr_asst | vehicles airborne_spawner | tags infantry all inf_only 44 45 only-one | units/jap/squads_44-45.set:38
; 2026-12-11 owner: "Make sure the teishin at rifle single buy has one guy with at rifle the other is to be an assists"; "The teishin at should be 1 gunner 3 assts"; "The teishin at squad should also have a similar layout they should also get explosive atr rounds scaled appropriatly if they do not have": AT rifle team 1 gunner + 3 assistants, counts from carddesc plan. Was: Brings: Dropzone, 15 men\n Drop-zone\n Men 15 | Skill 7 (1 man 6)\n Weapons: Type 2 TERA x7, Type 100-44 SMG x4, Type 99 LMG x2\n AT: Type 97 Automatic Cannon, Type 3 AT grenade x16
; carddesc v1 9de292ad 2026-12-23
{"elites_drop(jap)" "Brings: Dropzone, 15 men\n Drop-zone\n Men 15 | Skill 7\n Weapons: Type 2 TERA x5, Type 100-44 SMG x4, Type 99 LMG x2\n AT: Type 97 Automatic Cannon, Type 3 AT grenade x18"}
; -- button v2, group c7 --
; [new] card "t90_75m_towed" cost 340 lvl 1 | soldiers vehicle_supporter x4 | vehicles ho-ha3mgun, t90_75m | tags all canonn heavycan 42 43 44 45 | units/jap/vehicles_all.set:34
; carddesc v1 34c46add 2026-12-10
{"t90_75m_towed" "Brings: 75mm Type 90 towed by Ho-Ha\n Ho-Ha: Armoured vehicle, light armour, crew 2 | MGs: main Type 99 LMG, left Type 99 LMG, right Type 99 LMG | tows guns, resupplies ammunition nearby | open top\n 75mm Type 90: Heavy AT gun, crew 2 | 75mm Type 90, range 200 m, pen 78 mm at 200 m (AP) | AP 5, HE 5 | needs a tow"}
; -- button v2, group c8 --
; [new] card "t4_75mm_towed" cost 700 lvl 1 | soldiers vehicle_supporter x4 | vehicles ss-ki, type4_75mm | tags all cannon heavycan 44 45 | units/jap/vehicles_all.set:36
; carddesc v1 0cd24fb3 2026-12-10
{"t4_75mm_towed" "Brings: 75mm Type 4 towed by SS-Ki\n SS-Ki: Flame prime mover, medium armour, crew 5, riders 4 | MGs: hull Type 97 MG, right Type 97 MG | Flamer: Tank Flamethrower x3 | tows heavy guns\n 75mm Type 4: AA gun, crew 2 | 75mm Type 5, range 230 m, pen 84 mm at 230 m (AP) | AP 5, HE 5 | needs a tow"}
; -- button v22, group c14 --
; [new] card "type4_200mm_towed" cost 670 lvl 1 | soldiers vehicle_supporter x4 | vehicles ho-ha3mgun, type4_200mm | tags all cannon mortar artillery heavycan 43 44 45 | units/jap/vehicles_all.set:47
; carddesc v1 a1efce41 2026-12-10
{"type4_200mm_towed" "Brings: 200mm Type 4 towed by Ho-Ha\n Ho-Ha: Armoured vehicle, light armour, crew 2 | MGs: main Type 99 LMG, left Type 99 LMG, right Type 99 LMG | tows guns, resupplies ammunition nearby | open top\n 200mm Type 4: Rocket artillery, crew 2 | 200mm Type 4 rocket, range 255 m | HE 2 | needs a tow"}
; -- button v22, group c9 --
; [new] card "t91_105mm_towed" cost 520 lvl 1 | soldiers vehicle_supporter x4 | vehicles ho-ha3mgun, t91_105m | tags all artillery 42 43 44 45 | units/jap/vehicles_all.set:50
; carddesc v1 244c85f4 2026-12-10
{"t91_105mm_towed" "Brings: 105mm Type 91 towed by Ho-Ha\n Ho-Ha: Armoured vehicle, light armour, crew 2 | MGs: main Type 99 LMG, left Type 99 LMG, right Type 99 LMG | tows guns, resupplies ammunition nearby | open top\n 105mm Type 91: Medium field howitzer, crew 2 | 105mm Type 91, range 360 m, direct fire to 190 m, pen 120 mm at 190 m (HEAT) | HEAT 4, HE 8 | needs a tow"}
; -- button v22, group c10 --
; [new] card "type_89_towed" cost 880 lvl 1 | soldiers vehicle_supporter x4 | vehicles ss-ki, type_89 | tags all artillery heavyart 42 43 44 45 | units/jap/vehicles_all.set:54
; carddesc v1 b974bc33 2026-12-10
{"type_89_towed" "Brings: SS-Ki, 150mm Type 89\n SS-Ki: Flame prime mover, medium armour, crew 5, riders 4 | MGs: hull Type 97 MG, right Type 97 MG | Flamer: Tank Flamethrower x3 | tows heavy guns\n 150mm Type 89: Gun, crew 2 | 150mm Type 89, range 670 m | HE 6 | needs a tow"}
; -- button v3, group d2 --
; [new] card "ha-go_seq(jap)" cost 160 lvl 1 | soldiers tankman x2, tankman2 | vehicles ha-go | tags all light 42 43 44 45 | units/jap/vehicles_all.set:63 | copy of ha-go (with crew)
; carddesc v1 1a817f9e 2026-12-10
{"ha-go_seq(jap)" "Brings: Ha-Go\n Flame tank, light armour | Crew 3 | Riders 2\n Gun: 37mm Type 38 | range 170 m | pen 17 mm at 170 m (AP)\n Rounds: AP 68, HE 50\n MGs: hull Type 97 MG, rear Type 97 MG"}
; [new] card "ha-go_seqx2(jap)" cost 240 lvl 1 | soldiers tankman x4, tankman2 x2 | vehicles ha-go x2 | tags all light 42 43 44 45 | units/jap/vehicles_all.set:64
; carddesc v1 1513b1e8 2026-12-10
{"ha-go_seqx2(jap)" "Brings: 2 x Ha-Go\n Each: flame tank, light armour | Crew 3 | Riders 2\n Gun: 37mm Type 38 | range 170 m | pen 17 mm at 170 m (AP)\n Rounds: AP 68, HE 50\n MGs: hull Type 97 MG, rear Type 97 MG"}
; ==== 2026-12-26 owner: "Do the buy menus and their parts", "Add the sp buy cards to the other years": cards of the 1941 to 1945 buy menus ====
; -- button squad1, group squad_drop --
; [new] card "elites_42_drop_42(jap)" cost 318 lvl 1 | soldiers te_r38_y42 x9, te_t96_y42 x2, te_smg_y42 x4 | vehicles airborne_spawner | tags frontline_cp infantry jap only-one 42 | units/jap/squads_42-43.set:94
; carddesc v1 a0552879 2026-12-26
{"elites_42_drop_42(jap)" "Brings: Dropzone, 15 men\n Drop-zone\n Men 15 | Skill 7\n Weapons: Type 38 Arisaka [Veteran] x9, Type 100 SMG x4, Type 96 LMG x2"}

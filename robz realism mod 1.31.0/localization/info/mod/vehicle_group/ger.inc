; info.lng mod part: info/squad/* keys of cards that group several entities (vehicles with soldiers, copies of units), side ger
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- button squad1, group squad_22 --
; [new] card "sturmgrens_44_mech(ger)" cost 223 lvl 1 | soldiers vehicle_supporter x2, ger_squadleader_sg44, ger_sturmgren_sl_asst, ger_sturmgren_sg44 x4, ger_sturmgren_sg44_pzfst x2 | vehicles np_sdkfz251_1_late | tags infantry all inf_only 44 45 | units/ger/squads_44.set:22
; carddesc v1 0cc86a0a 2026-12-10
{"sturmgrens_44_mech(ger)" "Brings: SdKfz 251/1, 8 men\n Armoured vehicle, light armour | Crew 2\n MGs: main MG 34 x2\n Does: tows guns, resupplies ammunition nearby\n Notes: open top\n Men 8 | Skill 4 (2 leaders 5)\n Weapons: StG 44 x8\n AT: Panzerfaust 60 ~1, Panzerfaust 100 ~1"}
; -- button squad1, group squad_34 --
; [new] card "pzgren_mech(ger)" cost 276 lvl 1 | soldiers vehicle_supporter, ger_pzgren_sl, ger_pzgren2ic, ger_pzgren_stg_panzerfaust, ger_pzgren_g43, ger_pzgren_smg_panzerfaust, ger_pzgren_mg42 x2, ger_pzgren_mg42assist x2 | vehicles np_sdkfz251_1_late | tags infantry all inf_only 44 45 | units/ger/squads_44.set:50
; carddesc v1 f752e5e9 2026-12-10
{"pzgren_mech(ger)" "Brings: SdKfz 251/1, 9 men\n Armoured vehicle, light armour | Crew 1\n MGs: main MG 34 x2\n Does: tows guns, resupplies ammunition nearby\n Notes: open top\n Men 9 | Skill 5 (leader 6, 2 men 3)\n Weapons: Karabiner 98k x3, StG 44 x2, MG 42 x2\n AT: Panzerfaust 60 x2"}
; -- button squad1, group squad_5 --
; [new] card "elites_44_drop(ger)" cost 423 lvl 1 | soldiers ger_fallschirm_sl, ger_fallschirm_sl_asst_fg_44, ger_fallschirm_sniper, ger_fallschirm_grenadier x2, ger_fallschirm_pzfst_stg, ger_fallschirm_mg x2, ger_fallschirm_mg_asst x2 | vehicles airborne_spawner | tags infantry all inf_only 44 45 only-one | units/ger/squads_44.set:81
; carddesc v1 5a8ea7f8 2026-12-23
{"elites_44_drop(ger)" "Brings: Dropzone, 10 men\n Drop-zone\n Men 10 | Skill 7\n Weapons: Karabiner 98k [Veteran] x4, Karabiner 98k Gewehrgranatgerat x2, MG 42 w/ 250-round Belt x2\n AT: Panzerfaust 30 x2, Panzerwurfmine x2, Gew.Pz.Gr.40 Gross ~2"}
; -- button v22, group c6 --
; [new] card "sgrw_34_ger" cost 320 lvl 1 | soldiers vehicle_supporter x2 | vehicles sgrw_34 | tags all 39 40 41 42 43 44 45 mortar | units/ger/vehicles_44.set:64 | {info sgrw_34}; also under ger_ss/v22, ger_ss/v2, axis_minor/v2, ger/v2; cards sgrw_34_ger, sgrw_34_ss(ger_ss), sgrw_34; copy of sgrw_34 (with crew)
; carddesc v1 0e0ba2cd 2026-12-10
{"sgrw_34" "Brings: 81mm GrW 34\n Medium mortar | Crew 2\n Gun: 81mm GrW 34 | range 255 m\n Rounds: HE 6, Smoke 6\n Notes: needs a tow"}
; -- button v22, group c7 --
; [new] card "sgrw_42_ger" cost 670 lvl 1 | soldiers vehicle_supporter x2 | vehicles sgrw_42 | tags all 42 43 44 45 mortar | units/ger/vehicles_44.set:65 | {info sgrw_42}; also under ger_ss/v22, ger_ss/v2, axis_minor/v2, ger/v2; cards sgrw_42_ger, sgrw_42_ss(ger_ss), sgrw_42; copy of sgrw_42 (with crew)
; carddesc v1 95ce1d8e 2026-12-10
{"sgrw_42" "Brings: 120mm sGrW 42\n Heavy mortar | Crew 2\n Gun: 120mm sGrW 42 | range 300 m\n Rounds: HE 6, Smoke 6\n Notes: needs a tow"}
; -- button squad1, group squad_mech_pzgren --
; [new] card "pzgren_mech_41(ger)" cost 252 lvl 1 | soldiers vehicle_supporter, sturmovik_sl_40, sturmovik_sl_asst, sturmovik2_41 x3, sturmovik4, sturmovik6_39 x2, sturmovik6b x2 | vehicles np_sdkfz251_1 | tags infantry 41 | units/ger/squads_41.set:46
; carddesc v1 25ac10f4 2026-12-26
{"pzgren_mech_41(ger)" "Brings: SdKfz 251/1, 11 men\n Armoured vehicle, light armour | Crew 1\n MGs: main MG 34 x2\n Does: tows guns, resupplies ammunition nearby\n Notes: open top\n Men 11 | Skill 5 (2 leaders 6)\n Weapons: Karabiner 98k x8, MG 34 x2, MP 40"}
; [new] card "pzgren_mech_42(ger)" cost 272 lvl 1 | soldiers vehicle_supporter, sturmovik_sl_40, sturmovik_sl_asst, sturmovik2_41 x3, sturmovik4, sturmovik6 x2, sturmovik6b x2 | vehicles np_sdkfz251_1 | tags infantry 42 | units/ger/squads_42.set:53
; carddesc v1 9666efaa 2026-12-26
{"pzgren_mech_42(ger)" "Brings: SdKfz 251/1, 11 men\n Armoured vehicle, light armour | Crew 1\n MGs: main MG 34 x2\n Does: tows guns, resupplies ammunition nearby\n Notes: open top\n Men 11 | Skill 5 (2 leaders 6)\n Weapons: Karabiner 98k x8, MG 42 x2, MP 40"}
; [new] card "pzgren_mech_43(ger)" cost 272 lvl 1 | soldiers vehicle_supporter, sturmovik_sl_40, sturmovik_sl_asst, sturmovik2 x3, sturmovik4, sturmovik6 x2, sturmovik6b x2 | vehicles np_sdkfz251_1 | tags infantry 43 | units/ger/squads_43.set:53
; carddesc v1 8a0a9b94 2026-12-26
{"pzgren_mech_43(ger)" "Brings: SdKfz 251/1, 9 men\n Armoured vehicle, light armour | Crew 1\n MGs: main MG 34 x2\n Does: tows guns, resupplies ammunition nearby\n Notes: open top\n Men 9 | Skill 5 (2 leaders 6)\n Weapons: Karabiner 98k x4, MG 42 x2, MP 40, G41(W)\n AT: RPzB 54 'Panzerschreck', Hafthohlladung AT grenade"}
; -- button squad1, group squad_mot --
; [new] card "krad_rifles(ger)" cost 183 lvl 1 | soldiers krad_sl, krad_smg, krad_rifle x10 | vehicles r12_34 x2, kubel x2 | tags 41 42 43 | units/ger/squads_41.set:50 | also units/ger/squads_42.set, units/ger/squads_43.set
; carddesc v1 6d62b451 2026-12-26
{"krad_rifles(ger)" "Brings: 2 x BMW R12 'MG-34', 2 x Kubel VW82, 12 men\n BMW R12 'MG-34': Motorcycle, unarmoured, riders 1 | MGs: main MG 34\n Kubel VW82: Car, unarmoured, riders 4\n Men 12 | Skill 5 (leader 6)\n Weapons: Karabiner 98k x11, MP 40"}
; ==== 2026-12-26 owner: "Do the buy menus and their parts", "Add the sp buy cards to the other years": cards of the 1941 to 1945 buy menus ====
; -- button squad1, group squad_mot_schutzen --
; [new] card "schutzen_truck(ger)" cost 215 lvl 1 | soldiers sturmovik_sl_40, sturmovik_sl_asst, sturmovik4 x5, sturmovik6_39 x2, sturmovik6b x2, vehicle_supporter | vehicles blitz3_6 | tags frontline_cp infantry ger 41 | units/ger/squads_41.set:50
; carddesc v1 16ac06b2 2026-12-26
{"schutzen_truck(ger)" "Brings: Opel Blitz 3.6, 11 men\n Truck, unarmoured | Crew 1 | Riders 10\n Does: tows guns, resupplies ammunition nearby\n Men 11 | Skill 5 (2 leaders 6)\n Weapons: Karabiner 98k x8, MG 34 x2, MP 40"}
; -- button squad2, group soldier_heavy_machine_gun_grou --
; [new] card "hmg_group(ger)" cost 189 lvl 1 | soldiers vehicle_supporter x2, grenadier_smg, grenadier_mg_asst x3 | vehicles mg34_lafette | tags frontline_cp infantry ger inf_only 41 | units/ger/squads_41.set:124
; carddesc v1 717b883f 2026-12-26
{"hmg_group(ger)" "Brings: MG 34 Lafette, 4 men\n Machine gun | Crew 2\n MGs: main MG 34 mounted (optic)\n Men 4 | Skill 4\n Weapons: Karabiner 98k x3, MP 40"}
; -- button squad1, group squad_mech_armoured --
; [new] card "armoured_reconnaissance(ger)" cost 308 lvl 1 | soldiers vehicle_supporter x2, sturmovik_sl_40, sturmovik4 x5, sturmovik6 x2, sturmovik6b x2 | vehicles np_sdkfz250_1, np_sdkfz250_1 | tags frontline_cp infantry ger 42 | units/ger/squads_42.set:73
; carddesc v1 e611151c 2026-12-26
{"armoured_reconnaissance(ger)" "Brings: 2 x SdKfz 250/1, 10 men\n Each: armoured vehicle, light armour | Crew 1 | Riders 3\n MGs: main MG 34, rear MG 34\n Does: tows guns\n Notes: open top\n Men 10 | Skill 5 (leader 6)\n Weapons: Karabiner 98k x7, MG 42 x2, MP 40"}
; -- button squad1, group squad_mot_motorized --
; [new] card "motorized_panzergrenadier(ger)" cost 303 lvl 1 | soldiers sturmovik_sl_40, stm_sa41, stm_rgren, sturmovik5, sturmovik4 x3, sturmovik6 x2, sturmovik6b x2, vehicle_supporter | vehicles blitz3_6 | tags frontline_cp infantry ger 43 | units/ger/squads_43.set:61
; carddesc v1 b9d2a430 2026-12-26
{"motorized_panzergrenadier(ger)" "Brings: Opel Blitz 3.6, 11 men\n Truck, unarmoured | Crew 1 | Riders 10\n Does: tows guns, resupplies ammunition nearby\n Men 11 | Skill 5 (2 leaders 6)\n Weapons: Karabiner 98k x6, MG 42 x2, MP 40, G41(W), Karabiner 98k Gewehrgranatgerat\n AT: Gew.Pz.Gr.40 Gross, RPzB 54 'Panzerschreck', Hafthohlladung AT grenade"}
; -- button squad1, group squad_mot_volkswagen --
; [new] card "volkswagen_recon(ger)" cost 219 lvl 1 | soldiers vehicle_supporter x4, sturmovik_sl_40, sturmovik4 x3, sturmovik6 x2, sturmovik6b x2 | vehicles kubel, kubel, kubel, kubel | tags frontline_cp infantry ger 43 | units/ger/squads_43.set:73
; carddesc v1 1080ce13 2026-12-26
{"volkswagen_recon(ger)" "Brings: 4 x Kubel VW82, 8 men\n Each: car, unarmoured | Crew 1 | Riders 4\n Men 8 | Skill 5 (leader 6)\n Weapons: Karabiner 98k x5, MG 42 x2, MP 40"}
; -- button squad1, group squad_mech_armoured --
; [new] card "armoured_pioneer(ger)" cost 327 lvl 1 | soldiers vehicle_supporter x2, ger_pzgren_pio_sl, ger_pzgren_pio_mg x2, ger_pzgren_pio_mg_asst x2, pio_charge x4, ger_pzgren_pio2 x2, ger_pzgren_pio3 x2 | vehicles np_sdkfz251_1, np_sdkfz251_1 | tags frontline_cp infantry ger 43 | units/ger/squads_43.set:85
; carddesc v1 c5423345 2026-12-26
{"armoured_pioneer(ger)" "Brings: 2 x SdKfz 251/1, 13 men\n Each: armoured vehicle, light armour | Crew 1\n MGs: main MG 34 x2\n Does: tows guns, resupplies ammunition nearby\n Notes: open top\n Men 13 | Skill 4 (leader 5)\n Weapons: Karabiner 98k x10, MG 42 x2, MP 40\n AT: Geballte Ladung 3kg x16, AT mine x16, Hafthohlladung AT grenade"}
; -- button squad2, group soldier_heavy_machine_gun_grou --
; [new] card "hmg_group_43(ger)" cost 219 lvl 1 | soldiers vehicle_supporter x2, grenadier_smg, grenadier_mg_asst x3 | vehicles mg42_lafette | tags frontline_cp infantry ger inf_only 43 | units/ger/squads_43.set:174
; carddesc v1 8e915d07 2026-12-26
{"hmg_group_43(ger)" "Brings: MG 42 Lafette, 4 men\n Machine gun | Crew 2\n MGs: main MG 42 mounted (optic)\n Men 4 | Skill 4\n Weapons: Karabiner 98k x3, MP 40"}
; -- button squad1, group squad_mech_sturm --
; [new] card "sturmgrens_44_mech_44(ger)" cost 204 lvl 1 | soldiers vehicle_supporter x2, ger_squadleader_sg44, ger_sturmgren_sl_asst, ger_sturmgren_sg44 x6 | vehicles np_sdkfz251_1_late | tags frontline_cp infantry ger inf_only y44 | units/ger/squads_44.set:94
; carddesc v1 8cfb48a2 2026-12-26
{"sturmgrens_44_mech_44(ger)" "Brings: SdKfz 251/1, 8 men\n Armoured vehicle, light armour | Crew 2\n MGs: main MG 34 x2\n Does: tows guns, resupplies ammunition nearby\n Notes: open top\n Men 8 | Skill 4 (2 leaders 5)\n Weapons: StG 44 x8\n AT: Panzerfaust 60 ~2"}
; -- button squad1, group squad_mot_motorized --
; [new] card "motorized_panzergrenadier_44(ger)" cost 261 lvl 1 | soldiers sturmovik_sl_40, ger_pzgren_g43, pg_rgren, pg_pzf60, ger_pzgren_rifle x3, ger_pzgren_mg42 x2, ger_pzgren_mg42assist x2, vehicle_supporter | vehicles blitz3_6 | tags frontline_cp infantry ger inf_only y44 | units/ger/squads_44.set:131
; carddesc v1 00568438 2026-12-26
{"motorized_panzergrenadier_44(ger)" "Brings: Opel Blitz 3.6, 11 men\n Truck, unarmoured | Crew 1 | Riders 10\n Does: tows guns, resupplies ammunition nearby\n Men 11 | Skill 5 (leader 6)\n Weapons: Karabiner 98k x7, MG 42 x2, MP 40, G43, Karabiner 98k Gewehrgranatgerat\n AT: Gew.Pz.Gr.40 Gross, Panzerfaust 60"}
; -- button squad1, group squad_mech_armoured --
; [new] card "armoured_reconnaissance_44(ger)" cost 313 lvl 1 | soldiers vehicle_supporter x2, sturmovik_sl_40, ger_pzgren_rifle x3, pg_pzf60 x2, ger_pzgren_mg42 x2, ger_pzgren_mg42assist x2 | vehicles np_sdkfz250_1, np_sdkfz250_1 | tags frontline_cp infantry ger inf_only y44 y45 | units/ger/squads_44.set:138
; carddesc v1 20640c83 2026-12-26
{"armoured_reconnaissance_44(ger)" "Brings: 2 x SdKfz 250/1, 10 men\n Each: armoured vehicle, light armour | Crew 1 | Riders 3\n MGs: main MG 34, rear MG 34\n Does: tows guns\n Notes: open top\n Men 10 | Skill 5 (leader 6)\n Weapons: Karabiner 98k x7, MG 42 x2, MP 40\n AT: Panzerfaust 60 x2"}
; -- button squad1, group squad_mot_volkswagen --
; [new] card "volkswagen_recon_44(ger)" cost 169 lvl 1 | soldiers vehicle_supporter x3, ger_squadleader_mp40, ger_pzgren_g43 x2, ger_pzgren_mg42, ger_pzgren_mg42assist, ger_pzgren_rifle x3 | vehicles kubel, kubel, kubel | tags frontline_cp infantry ger inf_only y44 y45 | units/ger/squads_44.set:142
; carddesc v1 dae8a4f5 2026-12-26
{"volkswagen_recon_44(ger)" "Brings: 3 x Kubel VW82, 8 men\n Each: car, unarmoured | Crew 1 | Riders 4\n Men 8 | Skill 5\n Weapons: Karabiner 98k x4, G43 x2, MP 40, MG 42"}
; -- button squad2, group soldier_heavy_machine_gun_grou --
; [new] card "hmg_group_45(ger)" cost 219 lvl 1 | soldiers vehicle_supporter x2, ger_grenadier_smg, ger_grenadier_mg_asst x3 | vehicles mg42_lafette | tags frontline_cp infantry ger inf_only y45 | units/ger/squads_44.set:260
; carddesc v1 8e915d07 2026-12-26
{"hmg_group_45(ger)" "Brings: MG 42 Lafette, 4 men\n Machine gun | Crew 2\n MGs: main MG 42 mounted (optic)\n Men 4 | Skill 4\n Weapons: Karabiner 98k x3, MP 40"}
; [new] card "hmg_group_44(ger)" cost 189 lvl 1 | soldiers vehicle_supporter x2, ger_grenadier_smg, ger_grenadier_mg_asst x3 | vehicles mg42_lafette | tags frontline_cp infantry ger inf_only y44 | units/ger/squads_44.set:263
; carddesc v1 8e915d07 2026-12-26
{"hmg_group_44(ger)" "Brings: MG 42 Lafette, 4 men\n Machine gun | Crew 2\n MGs: main MG 42 mounted (optic)\n Men 4 | Skill 4\n Weapons: Karabiner 98k x3, MP 40"}

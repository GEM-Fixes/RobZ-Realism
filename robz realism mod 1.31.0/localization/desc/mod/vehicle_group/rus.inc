; desc.lng mod part: desc/squad/* keys of cards that group several entities (vehicles with soldiers, copies of units), side rus
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- button squad1, group squad_2 --
; [new] card "smgs_mot(rus)" cost 137 lvl 1 | soldiers rus_squadleader2_43, rus_smg2_43, rus_smg2 x8, 604 | vehicles zis5 | tags infantry all inf_only 43 44 45 | units/rus/squads_43-45.set:14
{"smgs_mot(rus)" "Motorized SMG Squad"}
; [new] card "riflemans_rifle_mot(rus)" cost 167 lvl 1 | soldiers rus_squadleader_smg, rus_smg, rus_rifle_sa, rus_rifle x6, rus_mgun, rus_mgun_asst, 607 | vehicles zis5 | tags infantry all inf_only 43 44 45 | units/rus/squads_43-45.set:33
{"riflemans_rifle_mot(rus)" "Motorized Rifle Squad"}
; -- button squad1, group squad_3 --
; [new] card "shock_assault_mech(rus)" cost 196 lvl 1 | soldiers rus_shock_sl_smg, rus_shock_smg x3, rus_shock_smg2 x2, rus_shock_smg3 x2, rus_shock_flame, 606 | vehicles m3 | tags infantry all inf_only 42 43 44 45 | units/rus/squads_43-45.set:39
{"shock_assault_mech(rus)" "Mechanized Shock SMG"}
; -- button squad1, group squad_55 --
; [new] card "paras_drop(rus)" cost 316 lvl 1 | soldiers rus_para_sl, rus_para_smg3 x2, rus_para_sa x2, rus_para_rifle x2, rus_para_mg x2, rus_para_mg_asst x2, 9007 | vehicles airborne_spawner | tags infantry all inf_only 44 45 only-one | units/rus/squads_43-45.set:52
{"paras_drop(rus)" "Paradropped Paratrooper Squad"}
; -- button v2, group c3 --
; [new] card "maxim_1910_30_seq(rus)" cost 120 lvl 1 | soldiers vehicle_supporter x2 | vehicles maxim_1910_30 | tags all 44 45 | units/rus/vehicles_44-45.set:28 | copy of maxim_1910_30 (with crew)
{"maxim_1910_30_seq(rus)" "<c(FF5733)>Maxim 1910 HMG"}
; [new] card "maxim_1910_30_seqx2(rus)" cost 180 lvl 1 | soldiers vehicle_supporter x4 | vehicles maxim_1910_30 x2 | tags all 44 45 | units/rus/vehicles_44-45.set:29
{"maxim_1910_30_seqx2(rus)" "<c(00ff04)>2x Maxim 1910 HMG"}
; -- button v2, group c10 --
; [new] card "zis3_seq(rus)" cost 255 lvl 1 | soldiers vehicle_supporter x2 | vehicles zis3 | tags artillery all 44 45 | units/rus/vehicles_44-45.set:37 | copy of zis3 (with crew)
{"zis3_seq(rus)" "<c(FF5733)>ZiS-3"}
; [new] card "zis3_seqx2(rus)" cost 382 lvl 1 | soldiers vehicle_supporter x4 | vehicles zis3 x2 | tags artillery all 44 45 | units/rus/vehicles_44-45.set:38
{"zis3_seqx2(rus)" "<c(00ff04)>2x ZiS-3"}
; [new] card "zis3_towed" cost 352 lvl 1 | soldiers vehicle_supporter x4 | vehicles m3_rus, zis3 | tags artillery all 43 44 45 | units/rus/vehicles_44-45.set:39
{"zis3_towed" "ZiS 3 W/ M3"}
; -- button v2, group c11 --
; [new] card "zis2_towed" cost 422 lvl 1 | soldiers vehicle_supporter x4 | vehicles m3_rus, zis2 | tags all medium 44 45 | units/rus/vehicles_44-45.set:42
{"zis2_towed" "ZiS 2 W/ M3"}
; -- button v2, group c12 --
; [new] card "np_52k_43_towed" cost 550 lvl 1 | soldiers vehicle_supporter x4 | vehicles t34m, np_52k_43 | tags medium 43 44 45 | units/rus/vehicles_44-45.set:44
{"np_52k_43_towed" "52k W/ T34M"}
; -- button v2, group c13 --
; [new] card "bs3_towed" cost 875 lvl 1 | soldiers vehicle_supporter x4 | vehicles t34m, bs3 | tags all heavy 44 45 | units/rus/vehicles_44-45.set:45
{"bs3_towed" "BS3 W/ T34M"}
; -- button v22, group c7 --
; [new] card "bm_37_seq(rus)" cost 350 lvl 1 | soldiers vehicle_supporter x2 | vehicles bm_37 | tags all 44 45 mortar | units/rus/vehicles_44-45.set:54 | copy of bm_37 (with crew)
{"bm_37_seq(rus)" "<c(FF5733)>BM-37 82mm Mortar"}
; [new] card "bm_37_seqx2(rus)" cost 525 lvl 1 | soldiers vehicle_supporter x4 | vehicles bm_37 x2 | tags all 44 45 mortar | units/rus/vehicles_44-45.set:55
{"bm_37_seqx2(rus)" "<c(00ff04)>2x BM-37 82mm Mortar"}
; -- button v22, group c15 --
; [new] card "m30_1938_towed" cost 597 lvl 1 | soldiers vehicle_supporter x4 | vehicles m3_rus, m30_1938 | tags artillery 43 44 45 | units/rus/vehicles_44-45.set:60
{"m30_1938_towed" "M30 M1938 W/ M3"}
; -- button v22, group c16 --
; [new] card "d1_towed" cost 875 lvl 1 | soldiers vehicle_supporter x4 | vehicles t34m, d1 | tags artillery heavyart heavy 43 44 45 | units/rus/vehicles_44-45.set:62
{"d1_towed" "D1 W/ T34M"}
; -- button v22, group c22 --
; [new] card "np_ml20_towed" cost 1025 lvl 1 | soldiers vehicle_supporter x4 | vehicles t34m, np_ml20 | tags artillery heavyart heavy 43 44 45 | units/rus/vehicles_44-45.set:64
{"np_ml20_towed" "ML20 W/ T34M"}
; -- button v4, group e4 --
; [new] card "t34_2_seq(rus)" cost 350 lvl 1 | soldiers tankman x3, tankman2 | vehicles t34_2 | tags all medium 44 45 | units/rus/vehicles_44-45.set:92 | copy of t34_2 (with crew)
{"t34_2_seq(rus)" "<c(FF5733)>T-34-76 1943"}
; [new] card "t34_2_seqx2(rus)" cost 525 lvl 1 | soldiers tankman x6, tankman2 x2 | vehicles t34_2 x2 | tags all medium 44 45 | units/rus/vehicles_44-45.set:93
{"t34_2_seqx2(rus)" "<c(00ff04)>T-34-76 1943"}
; -- button v4, group e6 --
; [new] card "t34_3_seq(rus)" cost 625 lvl 1 | soldiers tankman x3, tankman2 | vehicles t34_3 | tags all medium 44 45 | units/rus/vehicles_44-45.set:99 | copy of t34_3 (with crew)
{"t34_3_seq(rus)" "<c(FF5733)>T-34-85 1944"}
; [new] card "t34_3_seqx2(rus)" cost 937 lvl 1 | soldiers tankman x6, tankman2 x2 | vehicles t34_3 x2 | tags all medium 44 45 | units/rus/vehicles_44-45.set:100
{"t34_3_seqx2(rus)" "<c(00ff04)>2x T-34-85 1944"}
; -- 2026-12-22 units added to the 1944-45 lists (BALANCE.md 0zzzzzzzzZ), written by hand --
; [new] card "k61(rus)" cost 250 lvl 1 | soldiers vehicle_supporter x2 | vehicles k61 | tags all medium 44 45 | units/rus/vehicles_44-45.set:36
{"k61(rus)" "61-K"}
; [new] card "61k_towed_rus" cost 347 lvl 1 | soldiers vehicle_supporter x4 | vehicles m3_rus, k61 | tags all medium 44 45 | units/rus/vehicles_44-45.set:37
{"61k_towed_rus" "61-K M1939 W/ M3"}
; [new] card "np_t48(rus)" cost 375 lvl 1 | soldiers vehicle_supporter x4 | vehicles np_t48 | tags all 44 45 | units/rus/vehicles_44-45.set:87
{"np_t48(rus)" "SU-57"}
; [new] card "m16(rus)" cost 250 lvl 1 | soldiers vehicle_supporter x3 | vehicles m16 | tags all 45 | units/rus/vehicles_44-45.set:89
{"m16(rus)" "M17 MGMC"}
; [new] card "m4a2(rus)" cost 350 lvl 1 | soldiers tankman x4, tankman2 | vehicles m4a2 | tags all medium 44 45 | units/rus/vehicles_44-45.set:102
{"m4a2(rus)" "M4A2 Sherman 'Emcha'"}
; [new] card "m4a2_76w(rus)" cost 450 lvl 1 | soldiers tankman x4, tankman2 | vehicles m4a2_76w | tags all medium 44 45 | units/rus/vehicles_44-45.set:103
{"m4a2_76w(rus)" "M4A2(76)W Sherman 'Emcha'"}
; [new] card "mk3_43(rus)" cost 220 lvl 1 | soldiers tankman x3, tankman2 | vehicles mk3_43 | tags all 44 45 | units/rus/vehicles_44-45.set:104
{"mk3_43(rus)" "Valentine Mk.III"}
; [new] card "m10wolverine(rus)" cost 450 lvl 1 | soldiers tankman x4, tankman2 | vehicles m10wolverine | tags all medium 44 45 | units/rus/vehicles_44-45.set:133
{"m10wolverine(rus)" "76mm GMC M10"}
; -- button v4, group e4 --
; [new] card "t34_2_riders(rus)" cost 419 lvl 1 | soldiers tankman x3, tankman2, rus_shock_smg x4 | vehicles t34_2 | tags medium 43 | units/rus/vehicles_43.set:84
{"t34_2_riders(rus)" "T-34-76 1943 with Riders"}
; -- button v4, group e6 --
; [new] card "t34_3_riders(rus)" cost 674 lvl 1 | soldiers tankman x3, tankman2, rus_shock_smg x4 | vehicles t34_3 | tags all medium 44 45 | units/rus/vehicles_44-45.set:119
{"t34_3_riders(rus)" "T-34-85 1944 with Riders"}
; -- 2026-12-24 missing years and copies from other armies (BALANCE.md 0zzzzzzzzz9), written by hand --
; [new] card "mk2a(rus)" cost 550/400/280 | mk2a ( mp/rus/tankman:3 mp/rus/tankman2:1 ) | years 41 42 43
{"mk2a(rus)" "Matilda Mk.IIA"}
; [new] card "mk3(rus)" cost 370 | mk3 ( mp/rus/tankman:3 mp/rus/tankman2:1 ) | years 42
{"mk3(rus)" "Valentine Mk.III"}
; [new] card "m3stuart_early(rus)" cost 280/250 | m3stuart_early ( mp/rus/tankman:3 mp/rus/tankman2:1 ) | years 42 43
{"m3stuart_early(rus)" "M3 Stuart"}
; [new] card "universal_carrier(rus)" cost 125 | universal_carrier ( mp/rus/vehicle_supporter:2 ) | years 42 43 44 45
{"universal_carrier(rus)" "Universal Carrier"}
; [new] card "bofors(rus)" cost 250 | bofors ( mp/rus/vehicle_supporter:2 ) | years 44 45
{"bofors(rus)" "40mm Bofors"}
; ==== 2026-12-26 owner: "Do the buy menus and their parts", "Add the sp buy cards to the other years": cards of the 1941 to 1945 buy menus ====
; -- button squad1, group squad_mot_motorized --
; [new] card "motorized_rifle_svt_40(rus)" cost 109 lvl 1 | soldiers sl_sa_41, rifle_sa x5, smg_41, mgun_41 | vehicles zis5 | tags frontline_cp infantry rus inf_only 42 | units/rus/squads_41-42.set:61
{"motorized_rifle_svt_40(rus)" "Motorized Rifle Squad 1942 W/ SVT-40"}
; -- button squad1, group squad_mot --
; [new] card "riflemans_rifle_mot_44(rus)" cost 133 lvl 1 | soldiers rus_squadleader_smg, rus_smg x2, rus_rifle_sa, rus_rifle x5, rus_mgun, rus_mgun_asst | vehicles zis5 | tags frontline_cp infantry rus inf_only y44 y45 | units/rus/squads_43-45.set:89
{"riflemans_rifle_mot_44(rus)" "Motorized Rifle Squad"}
; -- button squad1, group squad_mech_shock --
; [new] card "shock_assault_mech_43(rus)" cost 260 lvl 1 | soldiers rus_shock_sl_smg, rus_shock_smg x3, rus_shock_smg2 x2, rus_shock_smg3 x2, shock_flame_r3 | vehicles m3 | tags frontline_cp infantry rus inf_only 43 y44 y45 | units/rus/squads_43-45.set:125
{"shock_assault_mech_43(rus)" "Mechanized Shock SMG"}
; -- button squad1, group squad_55 --
; [new] card "paras_drop_44(rus)" cost 284 lvl 1 | soldiers rus_para_sl, rus_para_smg3 x2, rus_para_sa x2, rus_para_rifle x2, rus_para_dp x2, rus_para_dp_asst x2 | vehicles airborne_spawner | tags frontline_cp infantry rus inf_only only-one y44 y45 | units/rus/squads_43-45.set:160
{"paras_drop_44(rus)" "Paradropped Paratrooper Squad"}
; [new] card "paras_drop_43(rus)" cost 242 lvl 1 | soldiers rus_para_sl, rus_para_smg3 x3, rus_para_rifle x5, rus_para_dp, rus_para_dp_asst | vehicles airborne_spawner | tags frontline_cp infantry rus inf_only only-one 43 | units/rus/squads_43-45.set:168
{"paras_drop_43(rus)" "Paradropped Paratrooper Squad"}

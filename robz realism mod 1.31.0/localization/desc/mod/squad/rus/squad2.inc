; desc.lng mod part: desc/squad/* keys of infantry cards, side rus, button squad2 "Specialized soldiers"
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- group soldier_1 --
; [changed] card "riflemans2(rus)" cost 9 lvl 1 | soldiers rus_rifle | tags infantry all inf_only 39 40 41 42 43 44 45 | units/rus/squads_43-45.set:76
{"riflemans2(rus)" "Mosin Rifleman"}
; -- group soldier_sa --
; [new] card "rifle_sa(rus)" cost 13 lvl 1 | soldiers rus_rifle_sa | tags infantry all inf_only 40 41 42 43 44 45 | units/rus/squads_43-45.set:78
{"rifle_sa(rus)" "SVT-40 Rifleman"}
; -- group soldier_2 --
; [changed] card "smgs2(rus)" cost 12 lvl 1 | soldiers rus_smg | tags infantry all inf_only 41 42 43 44 45 | units/rus/squads_43-45.set:80
{"smgs2(rus)" "PPSh-41 SMG"}
; -- group soldier_4 --
; [changed] card "at_rifles(rus)" cost 70 lvl 1 | soldiers rus_at_rifle, rus_at_rifleassist | tags infantry all inf_only 41 42 43 44 45 | units/rus/squads_43-45.set:84
{"at_rifles(rus)" "PTRD AT-Rifle Team"}
; [new] card "at_riflesv2(rus)" cost 63 lvl 1 | soldiers rus_at_rifle, rus_at_rifleassist | tags infantry all inf_only 41 42 43 44 45 | units/rus/squads_43-45.set:85
{"at_riflesv2(rus)" "<c(00ff04)>PTRD AT-Rifle Team"}
; [new] card "at_riflesv3(rus)" cost 63 lvl 1 | soldiers rus_at_rifle, rus_at_rifleassist | tags infantry all inf_only 41 42 43 44 45 | units/rus/squads_43-45.set | added 2026-11-28
{"at_riflesv3(rus)" "<c(00ff04)>PTRD AT-Rifle Team"}
; [new] card "at_riflesv4(rus)" cost 56 lvl 1 | soldiers rus_at_rifle, rus_at_rifleassist | tags infantry all inf_only 41 42 43 44 45 | units/rus/squads_43-45.set | added 2026-11-28
{"at_riflesv4(rus)" "<c(00ff04)>PTRD AT-Rifle Team"}
; [new] card "at_riflesv5(rus)" cost 49 lvl 1 | soldiers rus_at_rifle, rus_at_rifleassist | tags infantry all inf_only 41 42 43 44 45 | units/rus/squads_43-45.set | added 2026-11-28
{"at_riflesv5(rus)" "<c(00ff04)>PTRD AT-Rifle Team"}
; -- group soldier_5 --
; [changed] card "bazookers(rus)" cost 47 lvl 1 | soldiers rus_bazooker, rus_bazookerassist | tags infantry all inf_only 42 43 44 45 | units/rus/squads_43-45.set:87
{"bazookers(rus)" "Bazooka Team"}
; -- group soldier_6 --
; [changed] card "mgs2(rus)" cost 45 lvl 1 | soldiers rus_mgun, rus_mgun_asst | tags infantry all inf_only 43 44 45 | units/rus/squads_43-45.set:91
{"mgs2(rus)" "DP-27 Machine Gun Team"}
; -- group squad_4 --
; [new] card "elite3(rus)" cost 61 lvl 1 | soldiers rus_marine_mg, rus_marine_rifle x2 | tags infantry all inf_only 42 43 44 45 | units/rus/squads_43-45.set:95
{"elite3(rus)" "Marine DP-27 MG Team"}
; -- group soldier_8 --
; [changed] card "flamers(rus)" cost 78 lvl 1 | soldiers rus_flamer, rus_flamerassist | tags infantry all flamer inf_only 39 40 41 42 43 44 45 flamethrower | units/rus/squads_43-45.set:99
{"flamers(rus)" "Flamethrower Team"}
; -- group soldier_9 --
; [changed] card "snipers(rus)" cost 180 lvl 1 | soldiers rus_sniper_mosin x2 | tags infantry all sniper inf_only 39 40 41 42 43 44 45 | units/rus/squads_43-45.set:101
{"snipers(rus)" "Mosin Sniper Team"}
; [new] card "snipers3(rus)" cost 180 lvl 1 | soldiers rus_sniper_svtscoped x2 | tags infantry all sniper inf_only 40 41 42 43 44 45 | units/rus/squads_43-45.set:102
{"snipers3(rus)" "SVT-40 Sniper Team"}
; -- group soldier_10 --
; [new] card "officers_40(rus)" cost 0 lvl 1 | soldiers rus_officer x4 | tags infantry all officer inf_only 39 40 41 42 43 44 45 | units/rus/squads_43-45.set:105
{"officers_40(rus)" "Officer"}
; -- group radio_1 --
; [new] card "radioman_mortar(rus)" cost 200 lvl 1 | soldiers rus_radioman_mortar | tags infantry all mortar 39 40 41 42 43 44 45 | units/rus/squads_43-45.set:107
{"radioman_mortar(rus)" "Radioman Mortar Call-In"}
; -- group soldier_6 --
; [new] card "mgs2_41(rus)" cost 36 lvl 1 | soldiers mgun_41 | tags infantry 39 40 41 42 | units/rus/squads_41-42.set:76
{"mgs2_41(rus)" "DP-27 Machine Gun Team"}
; -- group squad_4 --
; [new] card "elite3_40(rus)" cost 67 lvl 1 | soldiers elite3_40, elite_40 x2 | tags infantry 40 41 | units/rus/squads_41-42.set:79
{"elite3_40(rus)" "Marine DP-27 MG Team"}
; [new] card "elite6(rus)" cost 78 | units/rus/squads_41-42.set:82 | card commented out
{"elite6(rus)" "Guards Rifle DP-27 MG Team"}
; ==== 2026-12-26 owner: "Do the buy menus and their parts", "Add the sp buy cards to the other years": cards of the 1941 to 1945 buy menus ====
; -- group soldier_2 --
; [new] card "smgs2_41(rus)" cost 10 lvl 1 | soldiers smg_ppd_41 | tags frontline_cp infantry rus inf_only 41 | units/rus/squads_41-42.set:133
{"smgs2_41(rus)" "PPD-40 SMG"}
; -- group soldier_4 --
; [new] card "ptrd_at_rifle(rus)" cost 222 lvl 1 | soldiers squadleader_41, at_rifle x3, at_rifle_asst_41 x3 | tags frontline_cp infantry rus inf_only 42 | units/rus/squads_41-42.set:147
{"ptrd_at_rifle(rus)" "PTRD AT-Rifle Squad"}
; -- group soldier_8 --
; [new] card "flamers_41(rus)" cost 48 lvl 1 | soldiers flamer_roks2, rifle_41 | tags frontline_cp infantry rus flamethrower inf_only 41 | units/rus/squads_41-42.set:164
{"flamers_41(rus)" "Flamethrower Team"}
; -- group radio_1 --
; [new] card "radioman_mortar_41(rus)" cost 250 lvl 1 | soldiers radio_mortar_ppd | tags frontline_cp infantry rus mortar 41 | units/rus/squads_41-42.set:192
{"radioman_mortar_41(rus)" "Radioman Mortar Call-In"}
; -- group squad_7 --
; [new] card "ap_miners_41(rus)" cost 100 lvl 20 | soldiers ap_miner_rfl_41 x4 | tags frontline_cp infantry rus inf_only engineers mines 41 | units/rus/squads_41-42.set:195
{"ap_miners_41(rus)" "Combat Engineers (AP Mines)"}
; -- group squad_8 --
; [new] card "at_miners_41(rus)" cost 150 lvl 25 | soldiers at_miner_rfl_41 x4 | tags frontline_cp infantry rus inf_only engineers mines 41 | units/rus/squads_41-42.set:198
{"at_miners_41(rus)" "Combat Engineers (AT Mines)"}
; -- group squad_9 --
; [new] card "sappers_41(rus)" cost 50 lvl 1 | soldiers saper_rifle_41 x2 | tags frontline_cp infantry rus inf_only engineers 41 | units/rus/squads_41-42.set:201
{"sappers_41(rus)" "Mine Disposal Experts"}
; -- group soldier_3 --
; [new] card "vehic_supporter_41_41(rus)" cost 40 lvl 1 | soldiers crew_rifle_41 x2 | tags frontline_cp infantry rus 41 | units/rus/squads_41-42.set:204
{"vehic_supporter_41_41(rus)" "Support Crew"}
; [new] card "tankmans_41(rus)" cost 70 lvl 1 | soldiers tankman2_ppd_41, tankman_41 x4 | tags frontline_cp infantry rus inf_only tankmans 41 | units/rus/squads_41-42.set:207
{"tankmans_41(rus)" "Tank Crew"}
; [new] card "elite_tankmans_41(rus)" cost 120 lvl 1 | soldiers vet_tankman2_ppd, vet_tankman_nag x4 | tags frontline_cp infantry rus inf_only tankmans 41 | units/rus/squads_41-42.set:210
{"elite_tankmans_41(rus)" "Veteran Tank Crew"}
; -- group soldier_4 --
; [new] card "at_rifles_43(rus)" cost 69 lvl 1 | soldiers rus_at_rifle, rus_at_rfl_asst | tags frontline_cp infantry rus inf_only 43 y44 y45 | units/rus/squads_43-45.set:221
{"at_rifles_43(rus)" "PTRD AT-Rifle Team"}
; [new] card "at_riflesv2_43(rus)" cost 60 lvl 1 | soldiers rus_at_rifle, rus_at_rfl_asst | tags frontline_cp infantry rus inf_only 43 y44 y45 | units/rus/squads_43-45.set:224
{"at_riflesv2_43(rus)" "<c(00ff04)>PTRD AT-Rifle Team"}
; [new] card "at_riflesv3_43(rus)" cost 51 lvl 1 | soldiers rus_at_rifle, rus_at_rfl_asst | tags frontline_cp infantry rus inf_only 43 y44 y45 | units/rus/squads_43-45.set:227
{"at_riflesv3_43(rus)" "<c(00ff04)>PTRD AT-Rifle Team"}
; [new] card "at_riflesv4_43(rus)" cost 43 lvl 1 | soldiers rus_at_rifle, rus_at_rfl_asst | tags frontline_cp infantry rus inf_only 43 y44 y45 | units/rus/squads_43-45.set:230
{"at_riflesv4_43(rus)" "<c(00ff04)>PTRD AT-Rifle Team"}
; [new] card "at_riflesv5_43(rus)" cost 34 lvl 1 | soldiers rus_at_rifle, rus_at_rfl_asst | tags frontline_cp infantry rus inf_only 43 y44 y45 | units/rus/squads_43-45.set:233
{"at_riflesv5_43(rus)" "<c(00ff04)>PTRD AT-Rifle Team"}
; [new] card "ptrd_at_rifle_43(rus)" cost 222 lvl 1 | soldiers rus_sl_rifle, rus_at_rifle x3, rus_at_rfl_asst x3 | tags frontline_cp infantry rus inf_only 43 y44 y45 | units/rus/squads_43-45.set:236
{"ptrd_at_rifle_43(rus)" "PTRD AT-Rifle Squad"}
; -- group soldier_5 --
; [new] card "bazookers_44(rus)" cost 79 lvl 1 | soldiers rus_pzschreck, rus_pzschreck_as | tags frontline_cp infantry rus inf_only y44 y45 | units/rus/squads_43-45.set:239
{"bazookers_44(rus)" "Captured Panzerschreck Team"}
; -- group soldier_captured_panzerfaust_t --
; [new] card "captured_panzerfaust_team(rus)" cost 29 lvl 1 | soldiers rus_pzf_smg, rus_pzf_rifle | tags frontline_cp infantry rus inf_only y44 y45 | units/rus/squads_43-45.set:242
{"captured_panzerfaust_team(rus)" "Captured Panzerfaust Team"}
; -- group soldier_8 --
; [new] card "flamers_43(rus)" cost 49 lvl 1 | soldiers flamer_roks3, rus_flamerassist | tags frontline_cp infantry rus flamer inf_only 43 y44 y45 | units/rus/squads_43-45.set:271
{"flamers_43(rus)" "Flamethrower Team"}
; -- group squad_7 --
; [new] card "ap_miners_sb(rus)" cost 100 lvl 20 | soldiers rus_ap_miner x4 | tags frontline_cp infantry rus inf_only engineers mines 43 y44 y45 | units/rus/squads_43-45.set:292
{"ap_miners_sb(rus)" "Combat Engineers (AP Mines)"}
; -- group squad_8 --
; [new] card "at_miners_sb(rus)" cost 150 lvl 25 | soldiers rus_at_miner x4 | tags frontline_cp infantry rus inf_only engineers mines 43 y44 y45 | units/rus/squads_43-45.set:295
{"at_miners_sb(rus)" "Combat Engineers (AT Mines)"}
; -- group squad_9 --
; [new] card "sappers_sb(rus)" cost 70 lvl 1 | soldiers rus_saper x2 | tags frontline_cp infantry rus inf_only engineers 43 y44 y45 | units/rus/squads_43-45.set:298
{"sappers_sb(rus)" "Mine Disposal Experts"}
; -- group soldier_3 --
; [new] card "vehic_supporter_sb(rus)" cost 25 lvl 1 | soldiers vehicle_supporter_single x2 | tags frontline_cp infantry rus inf_only 43 y44 y45 | units/rus/squads_43-45.set:301
{"vehic_supporter_sb(rus)" "Support Crew"}
; [new] card "tankmans_sb(rus)" cost 70 lvl 1 | soldiers rus_tankman2_single, rus_tankman_single x4 | tags frontline_cp infantry rus inf_only tankmans 43 y44 y45 | units/rus/squads_43-45.set:304
{"tankmans_sb(rus)" "Tank Crew"}
; [new] card "elite_tankmans_sb(rus)" cost 100 lvl 1 | soldiers rus_vet_tankman2_single | tags frontline_cp infantry rus inf_only tankmans 43 y44 y45 | units/rus/squads_43-45.set:307
{"elite_tankmans_sb(rus)" "Veteran Tank Crew"}

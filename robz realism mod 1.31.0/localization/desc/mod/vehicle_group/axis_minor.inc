; desc.lng mod part: desc/squad/* keys of cards that group several entities (vehicles with soldiers, copies of units), side axis_minor
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- button v2, group c11 --
; [new] card "pak43_towed_hun" cost 850 lvl 1 | soldiers axm_hun_vehicle_supporter x3 | vehicles k50_tractor, pak43 | tags heavy 44 | units/axis_minor/vehicles.set:46
{"pak43_towed_hun" "PaK 43 W/ SdKfz 8"}
; -- button squad1, group squad_7 --
; [new] card "Motorized_Hungarian_Rifles(axis_minor)" cost 111 lvl 1 | soldiers axm_hun_squadleader_smg, axm_hun_rifle x3, axm_hun_smg_danuvia x3, axm_hun_smg_ppsh, axm_hun_rifle3 x2 | vehicles botond | tags infantry all inf_only 44 45 | units/axis_minor/squads.set:16
{"motorized_hungarian_rifles(axis_minor)" "Motorized Hungarian Rifles"}
; -- button squad1, group squad_mot --
; [new] card "bersaglieri_motorcycle(axis_minor)" cost 162 lvl 1 | soldiers axm_ita_bersaglieri_rifle x3, axm_ita_bersaglieri_smg x4, axm_ita_bersaglieri_mgun_assist x3, axm_ita_bersaglieri_mgun | vehicles guzzi-sa500 x7 | tags all hero 44 45 | units/axis_minor/squads.set:29
{"bersaglieri_motorcycle(axis_minor)" "Motorcycle Bersaglieri"}
; -- button squad1, group squad_11 --
; [new] card "Bersaglieri_Mot(axis_minor)" cost 198 lvl 1 | soldiers axm_ita_vehicle_supporter x2, axm_ita_bersaglieri_rifle x3, axm_ita_bersaglieri_mgun_assist, axm_ita_bersaglieri_smg x4, axm_bersaglieri_mgun x2 | vehicles fiat35 | tags infantry all inf_only 44 45 | units/axis_minor/squads.set:31
{"bersaglieri_mot(axis_minor)" "Motorized Bersaglieri"}
; -- 2026-12-22 units added to the 1944-45 lists (BALANCE.md 0zzzzzzzzZ), written by hand --
; [new] card "np_pak40(axis_minor)" cost 400 lvl 1 | soldiers axm_fin_vehicle_supporter x2 | vehicles np_pak40 | tags 44 medium | units/axis_minor/vehicles.set:41
{"np_pak40(axis_minor)" "75mm PaK 40"}
; [new] card "pz4h(axis_minor)" cost 550 lvl 1 | soldiers axm_hun_tankman x4, axm_hun_tankcommander | vehicles pz4h | tags 44 45 medium | units/axis_minor/vehicles.set:101
{"pz4h(axis_minor)" "PzKpfw IV Ausf. H"}
; [new] card "stug3g(axis_minor)" cost 600 lvl 1 | soldiers axm_fin_tank_commander, axm_fin_tankman x3 | vehicles stug3g | tags 44 medium | units/axis_minor/vehicles.set:112
{"stug3g(axis_minor)" "StuG III Ausf. G"}
; [new] card "hetzer(axis_minor)" cost 650 lvl 1 | soldiers axm_hun_tankcommander, axm_hun_tankman x3 | vehicles hetzer | tags 44 45 medium | units/axis_minor/vehicles.set:113
{"hetzer(axis_minor)" "Jagdpanzer 38(t) Hetzer"}
; -- button v2, group c5 --
; [new] card "maxim_fin(axis_minor)" cost 130 lvl 1 | soldiers axm_fin_vehicle_supporter x2 | vehicles maxim_1910_30 | tags 41 42 43 44 45 | units/axis_minor/vehicles.set:24
{"maxim_fin(axis_minor)" "Maxim 1910 HMG, Finnish crew"}
; -- 2026-12-24 missing years and copies from other armies (BALANCE.md 0zzzzzzzzz9), written by hand --
; [new] card "np_sdkfz251_1_rom(axis_minor)" cost 140 | np_sdkfz251_1 ( mp/axis_minor/axm_rom_vehicle_supporter:1 mp/axis_minor/axm_rom_vehicle_supporter:1 ) | years 42
{"np_sdkfz251_1_rom(axis_minor)" "SdKfz 251/1 (Romania)"}
; [new] card "np_sdkfz251_1_late_rom(axis_minor)" cost 140 | np_sdkfz251_1_late ( mp/axis_minor/axm_rom_vehicle_supporter:1 mp/axis_minor/axm_rom_vehicle_supporter:1 ) | years 44 45
{"np_sdkfz251_1_late_rom(axis_minor)" "SdKfz 251/1 (Romania)"}
; [new] card "sfh18_towed_fin" cost 750 | t20 ( mp/axis_minor/axm_fin_vehicle_supporter:2 ) sfh18 ( mp/axis_minor/axm_fin_vehicle_supporter:2 ) | years 41 42 43 44
{"sfh18_towed_fin" "15cm sFH 18 W/ T-20 (Finland)"}
; [new] card "lefh18_towed_fin" cost 490 | t20 ( mp/axis_minor/axm_fin_vehicle_supporter:2 ) lefh18 ( mp/axis_minor/axm_fin_vehicle_supporter:2 ) | years 44
{"lefh18_towed_fin" "10.5cm leFH 18 M W/ T-20 (Finland)"}
; [new] card "lefh18_towed_hun" cost 590 | k50_tractor ( mp/axis_minor/axm_hun_vehicle_supporter:1 ) lefh18 ( mp/axis_minor/axm_hun_vehicle_supporter:2 ) | years 42
{"lefh18_towed_hun" "10.5cm leFH 18 M W/ Hanomag K50 (Hungary)"}
; [new] card "pz4h_rom(axis_minor)" cost 550 | pz4h ( mp/axis_minor/axm_rom_tankman:4 mp/axis_minor/axm_rom_tankcommander:1 ) | years 44 45
{"pz4h_rom(axis_minor)" "PzKpfw IV Ausf. H (Romania)"}
; [new] card "pz4g_42_rom(axis_minor)" cost 630 | pz4g_42 ( mp/axis_minor/axm_rom_tankman:4 mp/axis_minor/axm_rom_tankcommander:1 ) | years 42
{"pz4g_42_rom(axis_minor)" "PzKpfw IV Ausf. G (Romania)"}
; [new] card "pz4f_hun(axis_minor)" cost 585 | pz4f ( mp/axis_minor/axm_hun_tankman:4 mp/axis_minor/axm_hun_tankcommander:1 ) | years 42
{"pz4f_hun(axis_minor)" "PzKpfw IV Ausf. F2 (Hungary)"}
; [new] card "stug3g_rom(axis_minor)" cost 600 | stug3g ( mp/axis_minor/axm_rom_tankcommander:1 mp/axis_minor/axm_rom_tankman:3 ) | years 44 45
{"stug3g_rom(axis_minor)" "StuG III Ausf. G (Romania)"}
; [new] card "stug3g_hun(axis_minor)" cost 600 | stug3g ( mp/axis_minor/axm_hun_tankcommander:1 mp/axis_minor/axm_hun_tankman:3 ) | years 44
{"stug3g_hun(axis_minor)" "StuG III Ausf. G (Hungary)"}
; ==== 2026-12-26 owner: "Do the buy menus and their parts", "Add the sp buy cards to the other years": cards of the 1941 to 1945 buy menus ====
; -- button squad1, group squad_7 --
; [new] card "Motorized_Hungarian_Rifles_42(axis_minor)" cost 117 lvl 1 | soldiers axm_hun_inf_squadleader_41, axm_hun_inf_mgun, axm_hun_inf_mgun_assist, axm_hun_smg_danuvia, axm_hun_rifle x6 | vehicles botond | tags frontline_cp infantry axis_minor inf_only 42 43 | units/axis_minor/squads.set:112
{"Motorized_Hungarian_Rifles_42(axis_minor)" "Motorized Hungarian Rifles"}
; [new] card "Motorized_Hungarian_Rifles_44(axis_minor)" cost 119 lvl 1 | soldiers axm_hun_squadleader_smg, axm_hun_inf_mgun, axm_hun_inf_mgun_assist, axm_hun_smg_danuvia x2, axm_hun_rifle x3, axm_hun_rifle3 x2 | vehicles botond | tags frontline_cp infantry axis_minor inf_only y44 y45 | units/axis_minor/squads.set:119
{"Motorized_Hungarian_Rifles_44(axis_minor)" "Motorized Hungarian Rifles"}
; -- button squad1, group squad_mot --
; [new] card "bersaglieri_motorcycle_42(axis_minor)" cost 162 lvl 1 | soldiers axm_ita_bersaglieri_rifle x3, axm_ita_bersaglieri_smg x4, axm_ita_bersaglieri_mgun, axm_ita_bersaglieri_mgun_assist x3 | vehicles guzzi-sa500, guzzi-sa500, guzzi-sa500, guzzi-sa500, guzzi-sa500, guzzi-sa500, guzzi-sa500 | tags frontline_cp infantry axis_minor hero 42 43 y44 y45 | units/axis_minor/squads.set:155
{"bersaglieri_motorcycle_42(axis_minor)" "Italian Motorcycle Bersaglieri"}
; -- button squad1, group squad_11 --
; [new] card "Bersaglieri_Mot_41(axis_minor)" cost 177 lvl 1 | soldiers axm_ita_vehicle_supporter x2, axm_ita_ber_sl, axm_ita_bersaglieri_mgun x2, axm_ita_bersaglieri_mgun_assist x2, axm_ita_bersaglieri_rifle x5 | vehicles fiat35 | tags frontline_cp infantry axis_minor inf_only 41 42 | units/axis_minor/squads.set:159
{"Bersaglieri_Mot_41(axis_minor)" "Italian Motorized Bersaglieri"}
; [new] card "Bersaglieri_Mot_43(axis_minor)" cost 165 lvl 1 | soldiers axm_ita_vehicle_supporter x2, axm_ita_ber_sl_b, axm_ita_bersaglieri_smg x2, axm_ita_bersaglieri_mgun, axm_ita_bersaglieri_mgun_assist, axm_ita_bersaglieri_rifle x5 | vehicles fiat35 | tags frontline_cp infantry axis_minor inf_only 43 | units/axis_minor/squads.set:163
{"Bersaglieri_Mot_43(axis_minor)" "Italian Motorized Bersaglieri"}
; -- button squad2, group soldier_hun_20mm --
; [new] card "hun_20mm(axis_minor)" cost 120 lvl 1 | soldiers axm_hun_inf_rifle x3 | vehicles solothurn_hun | tags frontline_cp infantry axis_minor inf_only 41 42 43 y44 | units/axis_minor/squads.set:267
{"hun_20mm(axis_minor)" "Hungarian 36M 20mm AT-Rifle Team"}

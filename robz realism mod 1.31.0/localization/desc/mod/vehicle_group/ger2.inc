; desc.lng mod part: desc/squad/* keys of cards that group several entities (vehicles with soldiers, copies of units), side ger2
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- button squad1, group squad_7 --
; [new] card "storm_mech_ost(ger2)" cost 182 lvl 12 | soldiers ost_jager_sa x3, ost_jager_stg, ost_jager_smg x2 | vehicles sdkfz250_1 | tags all 44 45 inf_only | units/ger2/squads.set:21
{"storm_mech_ost(ger2)" "Mechanized Gebirgsjäger"}
; -- button v2, group c3 --
; [new] card "2cm_flak38_ger2" cost 200 lvl 1 | soldiers vehicle_supporter x2 | vehicles 2cm_flak38 | tags all 44 45 | units/ger2/vehicles_all.set:29 | copy of 2cm_flak38 (with crew)
{"2cm_flak38_ger2" "20mm FlaK 38"}
; -- button v2, group c4 --
; [new] card "37mm_flak_36_ger2" cost 250 lvl 1 | soldiers vehicle_supporter x2 | vehicles 37mm_flak_36 | tags all 44 45 | units/ger2/vehicles_all.set:31 | copy of 37mm_flak_36 (with crew)
{"37mm_flak_36_ger2" "37mm FlaK 36"}
; [new] card "37mm_flak_36_towed_ger2" cost 325 lvl 1 | soldiers vehicle_supporter x4 | vehicles sdkfz251_1_late, 37mm_flak_36 | tags 44 | units/ger2/vehicles_all.set:32
{"37mm_flak_36_towed_ger2" "3.7cm Flak 36 W/ SdKfz 251"}
; -- button v2, group c10 --
; [new] card "how_pak3" cost 545 lvl 1 | soldiers vehicle_supporter x4 | vehicles sdkfz251_1_late, pak40_ger2 | tags all 44 45 cannon heavycan | units/ger2/vehicles_all.set:40
{"how_pak3" "Veteran PaK 40 W/ SdKfz 251"}
; -- button v2, group c11 --
; [new] card "flak36a_vet_towed_ger2" cost 990 lvl 1 | soldiers vehicle_supporter x4 | vehicles np_sdkfz8, flak36a_vet | tags artillery all heavy 44 45 | units/ger2/vehicles_all.set:42
{"flak36a_vet_towed_ger2" "Veteran 88mm FlaK 36 W/ SdKfz 8"}
; -- button v2, group c111 --
; [new] card "pak43_vet_towed_ger2" cost 1040 lvl 1 | soldiers vehicle_supporter x4 | vehicles np_sdkfz8, pak43_vet | tags all heavy 44 45 | units/ger2/vehicles_all.set:44
{"pak43_vet_towed_ger2" "Veteran PaK 43 W/ SdKfz 8"}
; -- button v22, group c12 --
; [new] card "lefh18_towed_ger2" cost 490 lvl 1 | soldiers vehicle_supporter x4 | vehicles np_sdkfz8, lefh18_ger2 | tags all 44 45 artillery | units/ger2/vehicles_all.set:56
{"lefh18_towed_ger2" "10.5cm leFH 18 M W/ SdKfz 8"}
; -- button v22, group c13 --
; [new] card "sfh18_towed_ger2" cost 790 lvl 1 | soldiers vehicle_supporter x4 | vehicles np_sdkfz8, sfh18_ger2 | tags all 44 45 artillery heavyart | units/ger2/vehicles_all.set:58
{"sfh18_towed_ger2" "15cm sFH 18 W/ SdKfz 8"}
; -- 2026-12-22 units added to the 1944-45 lists (BALANCE.md 0zzzzzzzzZ), written by hand --
; [new] card "stug4g(ger2)" cost 750 lvl 1 | soldiers tankman2, tankman x3 | vehicles stug4g | tags medium all 44 45 | units/ger2/vehicles_all.set:109
{"stug4g(ger2)" "StuG IV Ausf. G"}
; [new] card "pz5a(ger2)" cost 1425 lvl 1 | soldiers tankman x4, tankman2 | vehicles pz5a | tags all 44 45 heavy | units/ger2/vehicles_all.set:130
{"pz5a(ger2)" "PzKpfw V Panther Ausf. A"}
; -- 2026-12-24 missing years and copies from other armies (BALANCE.md 0zzzzzzzzz9), written by hand --
; [new] card "np_sdkfz251_1_late(ger2)" cost 140 | np_sdkfz251_1_late ( mp/ger2/vehicle_supporter:2 ) | years 44 45
{"np_sdkfz251_1_late(ger2)" "SdKfz 251/1"}
; [new] card "2cm_flakvierling38(ger2)" cost 250 | 2cm_flakvierling38 ( mp/ger2/vehicle_supporter:4 ) | years 44 45
{"2cm_flakvierling38(ger2)" "20mm Flakvierling 38"}
; [new] card "75mm_leig18(ger2)" cost 310 | 75mm_leig18 ( mp/ger2/vehicle_supporter:2 ) | years 44 45
{"75mm_leig18(ger2)" "75mm LeIG 18"}
; [new] card "15_cm_sig33(ger2)" cost 750 | 15_cm_sig33 ( mp/ger2/vehicle_supporter:2 ) | years 44 45
{"15_cm_sig33(ger2)" "150mm SIG 33"}
; [new] card "welberwind(ger2)" cost 250 | welberwind ( mp/ger2/tankman:3 mp/ger2/tankman2:1 ) | years 44 45
{"welberwind(ger2)" "Flakpanzer IV 'Wirbelwind'"}
; [new] card "np_sdkfz251_17(ger2)" cost 220 | np_sdkfz251_17 ( mp/ger2/vehicle_supporter:3 ) | years 44 45
{"np_sdkfz251_17(ger2)" "SdKfz 251/17"}
; [new] card "np_sdkfz251_9(ger2)" cost 280 | np_sdkfz251_9 ( mp/ger2/vehicle_supporter:3 ) | years 44 45
{"np_sdkfz251_9(ger2)" "SdKfz 251/9"}
; [new] card "jagdpanzer_iv_l48(ger2)" cost 675 | jagdpanzer_iv_l48 ( mp/ger2/tankman:3 mp/ger2/tankman2:1 ) | years 44 45
{"jagdpanzer_iv_l48(ger2)" "Jagdpanzer IV L/48"}
; [new] card "jagdpanzer_iv(ger2)" cost 1200 | jagdpanzer_iv ( mp/ger2/tankman:3 mp/ger2/tankman2:1 ) | years 44 45
{"jagdpanzer_iv(ger2)" "Jagdpanzer IV L/70"}
; ==== 2026-12-26 owner: "Do the buy menus and their parts", "Add the sp buy cards to the other years": cards of the 1941 to 1945 buy menus ====
; -- button squad2, group squad_7 --
; [new] card "storm_mech_ost_44(ger2)" cost 141 lvl 12 | soldiers ost_jager_sa x3, ost_jager_stg, ost_jager_smg40 x2 | vehicles sdkfz250_1 | tags frontline_cp infantry ger2 inf_only y44 y45 | units/ger2/squads.set:146
{"storm_mech_ost_44(ger2)" "Light Half-track Reconnaissance Group"}

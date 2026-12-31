; desc.lng mod part: desc/squad/* keys of cards that group several entities (vehicles with soldiers, copies of units), side rus_guard
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- button v2, group c10 --
; [new] card "zis3_towed_guard" cost 402 lvl 1 | soldiers vehicle_supporter x4 | vehicles m3_rus, zis3_guard | tags artillery all 43 44 45 | units/rus_guard/vehicles_43-45.set:34
{"zis3_towed_guard" "Veteran ZiS 3 W/ M3"}
; -- button v2, group c11 --
; [new] card "zis2_towed_guard" cost 472 lvl 1 | soldiers vehicle_supporter x4 | vehicles m3_rus, zis2_guard | tags all medium 43 44 45 | units/rus_guard/vehicles_43-45.set:36
{"zis2_towed_guard" "Veteran ZiS 2 W/ M3"}
; zis2_towed_guard_43: unit or card of its years, 2026-12-30 year split, owner: "Check shells by year for every unit and split where needed"
{"zis2_towed_guard_43" "Veteran ZiS 2 W/ M3"}
; -- button v2, group c12 --
; [new] card "np_52k_43_towed_guard" cost 650 lvl 1 | soldiers vehicle_supporter x4 | vehicles t34m, np_52k_43_guard | tags medium 43 44 45 | units/rus_guard/vehicles_43-45.set:38
{"np_52k_43_towed_guard" "Veteran 52k W/ T34M"}
; -- button v2, group c13 --
; [new] card "bs3_towed_guard" cost 1000 lvl 1 | soldiers vehicle_supporter x4 | vehicles t34m, bs3_guard | tags all heavy 44 45 | units/rus_guard/vehicles_43-45.set:39
{"bs3_towed_guard" "Veteran BS3 W/ T34M"}
; -- button v2, group c14 --
; [new] card "61k_towed_guard" cost 347 lvl 1 | soldiers vehicle_supporter x4 | vehicles m3_rus, k61 | tags medium 43 44 45 | units/rus_guard/vehicles_43-45.set:42
{"61k_towed_guard" "61-K M1939 W/ M3"}
; -- button v22, group c15 --
; [new] card "m30_1938_towed_guard" cost 597 lvl 1 | soldiers vehicle_supporter x4 | vehicles m3_rus, m30_1938 | tags artillery 43 44 45 | units/rus_guard/vehicles_43-45.set:53
{"m30_1938_towed_guard" "M30 M1938 W/ M3"}
; -- button v22, group c16 --
; [new] card "d1_towed_guard" cost 875 lvl 1 | soldiers vehicle_supporter x4 | vehicles t34m, d1 | tags artillery heavyart heavy 43 44 45 | units/rus_guard/vehicles_43-45.set:55
{"d1_towed_guard" "D1 W/ T34M"}
; -- button v22, group c22 --
; [new] card "np_ml20_towed_guard" cost 1025 lvl 1 | soldiers vehicle_supporter x4 | vehicles t34m, np_ml20 | tags artillery heavyart heavy 43 44 45 | units/rus_guard/vehicles_43-45.set:57
{"np_ml20_towed_guard" "ML20 W/ T34M"}
; -- button v22, group c17 --
; [new] card "203b4_guard(rus_guard)" cost 1300 lvl 1 | soldiers vehicle_supporter x2 | vehicles 203b4 | tags all artillery heavyart heavy 43 44 45 | units/rus_guard/vehicles_43-45.set:59 | copy of 203b4 (with crew)
{"203b4_guard(rus_guard)" "203mm B-4"}
; -- 2026-12-22 units added to the 1944-45 lists (BALANCE.md 0zzzzzzzzZ), written by hand --
; [new] card "np_t48(rus_guard)" cost 425 lvl 1 | soldiers vehicle_supporter x4 | vehicles np_t48 | tags all 44 45 | units/rus_guard/vehicles_43-45.set:74
{"np_t48(rus_guard)" "SU-57"}
; [new] card "mk4(rus_guard)" cost 650 lvl 1 | soldiers tankman x3, tankman2 | vehicles mk4 | tags all medium 44 | units/rus_guard/vehicles_43-45.set:82
{"mk4(rus_guard)" "Churchill Mk.IV"}
; [new] card "t34_3_43(rus_guard)" cost 720 lvl 1 | soldiers tankman x3, tankman2 | vehicles t34_3_43 | tags all medium 44 45 | units/rus_guard/vehicles_43-45.set:88
{"t34_3_43(rus_guard)" "T-34-85 1943"}
; -- button v4, group e3 --
; [new] card "t34_2_riders(rus_guard)" cost 499 lvl 1 | soldiers tankman x3, tankman2, guards_shock_smg3 x4 | vehicles t34_2_guard | tags all medium 43 44 45 | units/rus_guard/vehicles_43-45.set:90
{"t34_2_riders(rus_guard)" "T-34-76 Mod. 1943 [Veteran] with Riders"}
; -- button v4, group e4 --
; [new] card "t34_3_riders(rus_guard)" cost 819 lvl 1 | soldiers tankman x3, tankman2, guards_shock_smg3 x4 | vehicles t34_3_guard | tags all medium 44 45 | units/rus_guard/vehicles_43-45.set:95
{"t34_3_riders(rus_guard)" "T-34-85 [Veteran] with Riders"}
; -- 2026-12-24 missing years and copies from other armies (BALANCE.md 0zzzzzzzzz9), written by hand --
; [new] card "mk4_42(rus_guard)" cost 650 | mk4_42 ( mp/rus_guard/tankman:3 mp/rus_guard/tankman2:1 ) | years 43
{"mk4_42(rus_guard)" "Churchill Mk.IV"}
; [new] card "su152(rus_guard)" cost 900 | su152 ( mp/rus_guard/tankman:3 mp/rus_guard/tankman2:1 ) | years 43
{"su152(rus_guard)" "SU-152"}
; [new] card "universal_carrier(rus_guard)" cost 125 | universal_carrier ( mp/rus_guard/vehicle_supporter:2 ) | years 43 44 45
{"universal_carrier(rus_guard)" "Universal Carrier"}

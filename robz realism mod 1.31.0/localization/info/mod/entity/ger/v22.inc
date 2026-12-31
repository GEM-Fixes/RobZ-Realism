; info.lng mod part: info/entity/* keys of vehicle/gun cards, side ger, button v22 "Artillery"
; 2026-12-10 owner: "Break the year copies up", "Max pen at max of its gun range" - card split, and howitzer texts: range of the gun, pen of its direct-fire weapon; rewritten by tools/carddesc
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- group c6 --
; [new] card "sgrw_34_ger" cost 320 lvl 1 | soldiers vehicle_supporter x2 | vehicles sgrw_34 | tags all 39 40 41 42 43 44 45 mortar | units/ger/vehicles_44.set:64 | {info sgrw_34}; also under ger_ss/v22, ger_ss/v2, axis_minor/v2, ger/v2; cards sgrw_34_ger, sgrw_34_ss(ger_ss), sgrw_34; copy of sgrw_34 (with crew)
; carddesc v1 e9144e90 2026-12-10
{"sgrw_34" "Medium mortar | Crew 2\n Gun: 81mm GrW 34 | range 255 m\n Rounds: HE 6, Smoke 6\n Notes: needs a tow"}
; -- group c7 --
; [new] card "sgrw_42_ger" cost 670 lvl 1 | soldiers vehicle_supporter x2 | vehicles sgrw_42 | tags all 42 43 44 45 mortar | units/ger/vehicles_44.set:65 | {info sgrw_42}; also under ger_ss/v22, ger_ss/v2, axis_minor/v2, ger/v2; cards sgrw_42_ger, sgrw_42_ss(ger_ss), sgrw_42; copy of sgrw_42 (with crew)
; carddesc v1 eaee0324 2026-12-10
{"sgrw_42" "Heavy mortar | Crew 2\n Gun: 120mm sGrW 42 | range 300 m\n Rounds: HE 6, Smoke 6\n Notes: needs a tow"}
; -- group d3 --
; [new] card "np_sdkfz250_7" cost 430 lvl 1 | soldiers vehicle_supporter x4 | tags 44 mortar 45 43 42 41 | units/ger/vehicles_44.set:67 | also under ger_ss/v22; cards np_sdkfz250_7, np_sdkfz250_7_ss(ger_ss)
; carddesc v1 d3a6aab5 2026-12-10
{"np_sdkfz250_7" "Self-propelled mortar, light armour | Crew 5\n Gun: 81mm GrW 34 | range 255 m\n Rounds: HE 41\n Does: tows guns\n Notes: open top"}
; -- group cc12 --
; [new] card "grille" cost 1040 lvl 1 | soldiers tankman x4, tankman2 | tags artillery 44 45 43 | units/ger/vehicles_44.set:77
; carddesc v1 6396df7f 2026-12-10
{"grille" "Self-propelled artillery, light armour | Crew 5\n Gun: 150mm siG33 L/11 | range 280 m | direct fire to 190 m, pen 185 mm at 190 m (HEAT)\n Rounds: HEAT 3, HE 4, Smoke 4\n Notes: open top, no turret"}
; 2026-12-30 year split, owner: "Check shells by year for every unit and split where needed"
{"grille_42" "Self-propelled artillery, light armour | Crew 5\n Gun: 150mm siG33 L/11 | range 280 m | direct fire to 190 m\n Rounds: HE 7, Smoke 4\n Notes: open top, no turret"}
; -- group cc5 --
; [new] card "nebelwerfer41" cost 450 lvl 1 | soldiers vehicle_supporter x2 | tags artillery rocket 44 45 43 42 41 | units/ger/vehicles_44.set:80 | also under ger_ss/v22; cards nebelwerfer41, nebelwerfer41_ss(ger_ss)
; carddesc v1 93c3a514 2026-12-10
{"nebelwerfer41" "Rocket artillery | Crew 2\n Gun: 150mm Nebelwerfer 41 rockets | range 310 m\n Rounds: HE 12, Smoke 12\n Notes: needs a tow"}
; -- group cc6 --
; [changed] card "nebelwerfer42" cost 1300 lvl 1 | soldiers vehicle_supporter x2 | tags artillery heavyart rocket 44 45 43 42 | units/ger/vehicles_44.set:83 | also under ger_ss/v22; cards nebelwerfer42, nebelwerfer42_ss(ger_ss) | 2026-11-29 owner: the 28/32 cm Nebelwerfer 41 (was the vanilla text of a 300mm launcher of June 1944); key name historical
; carddesc v1 c06e0d56 2026-12-10
{"nebelwerfer42" "Rocket artillery | Crew 2\n Gun: 28/32 cm Nebelwerfer 41 rockets | range 230 m\n Rounds: HE 12, Incendiary 12\n Notes: needs a tow"}
; -- group cc7 --
; [new] card "np_sdkfz251_1w" cost 1500 lvl 1 | soldiers vehicle_supporter x3 | tags artillery heavyart rocket 44 45 43 42 41 | units/ger/vehicles_44.set:86 | also under ger_ss/v22; cards np_sdkfz251_1w, np_sdkfz251_1w_ss(ger_ss)
; carddesc v1 1599524d 2026-12-10
{"np_sdkfz251_1w" "Rocket artillery, light armour | Crew 3\n Gun: 280/320mm Wurfrahmen 40 | range 230 m\n Rounds: HE 12, Incendiary 12\n MGs: main MG 34\n Does: tows guns\n Notes: open top"}
; -- group cc1 --
; [new] card "flak18a" cost 600 lvl 1 | soldiers vehicle_supporter x2 | tags artillery 45 43 42 41 | units/vehicles_x.set:200 | also under ger_ss/v22; cards flak18a, flak18a_ss(ger_ss)
; carddesc v1 a4eced77 2026-12-10
{"flak18a" "Gun | Crew 2\n Gun: 88mm FlaK 18 | range 230 m | pen 115 mm at 230 m (AP)\n Rounds: AP 5, HE 6\n Notes: needs a tow"}
; -- group cc4 --
; [new] card "morser18(ger)" cost 1150 lvl 1 | soldiers vehicle_supporter x2 | vehicles morser18 | tags artillery heavyart heavy 45 43 42 41 | units/ger/vehicles_45.set:68 | {info morser18}; also under ger_ss/v22; cards morser18(ger), morser18(ger_ss); copy of morser18 (with crew)
{"morser18" "The 210mm Morser 18 is a German heavy howitzer with a dual-recoil system. If, and it is a big if, its shell hits the target, nothing in the path of its shockwave survives."}

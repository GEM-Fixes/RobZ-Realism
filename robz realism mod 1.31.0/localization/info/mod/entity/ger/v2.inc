; info.lng mod part: info/entity/* keys of vehicle/gun cards, side ger, button v2 "Support weapons"
; 2026-12-10 owner: "Break the year copies up" - card split: year text keys and the texts of changed cards in this file rewritten by tools/carddesc
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- group c3 --
; [new] card "2cm_flak38" cost 200 lvl 1 | soldiers vehicle_supporter x2 | tags 44 45 43 42 41 | units/ger/vehicles_44.set:32
; [new] card "pak36_41" cost 125 lvl 1 | soldiers vehicle_supporter x2 | tags 41 | units/ger/vehicles_41.set:34 | copy of pak36 (rounds-axis X7, 2026-11-29)
; carddesc v1 671dfd2e 2026-12-10
{"pak36_41" "Light AT gun | Crew 2\n Gun: 37mm PaK 36 | range 170 m | pen 40 mm at 170 m (AP)\n Rounds: AP 11, APCR 5, HE 5\n Notes: needs a tow"}
{"pak36_41_foreign" "Light AT gun | Crew 2\n Gun: 37mm PaK 36 | range 170 m | pen 40 mm at 170 m (AP)\n Rounds: AP 16, HE 5\n Notes: needs a tow"}
; carddesc v1 04d659b5 2026-12-10
{"2cm_flak38" "AA gun | Crew 2\n Gun: 20mm FlaK 38 | range 160 m | pen 24 mm at 160 m (AP)\n Rounds: AP 90, APCR 60, HE 90\n Notes: needs a tow"}
{"2cm_flak38_foreign" "AA gun | Crew 2\n Gun: 20mm FlaK 38 | range 160 m | pen 24 mm at 160 m (AP)\n Rounds: AP 150, HE 90\n Notes: needs a tow"}
; -- group c4 --
; [new] card "2cm_flakvierling38" cost 250 lvl 1 | soldiers vehicle_supporter x4 | tags 44 45 43 42 41 | units/ger/vehicles_44.set:34
; carddesc v1 b2307cea 2026-12-10
{"2cm_flakvierling38" "AA gun | Crew 4\n Gun: 20mm FlaK 38 | range 160 m | pen 24 mm at 160 m (AP)\n Rounds: AP 160, APCR 80, HE 160\n Notes: needs a tow"}
; -- group c5 --
; [new] card "37mm_flak_36" cost 250 lvl 1 | soldiers vehicle_supporter x2 | tags 44 45 43 42 41 | units/ger/vehicles_44.set:37
; carddesc v1 dd36e589 2026-12-10
{"37mm_flak_36" "AA gun | Crew 2\n Gun: 37mm FlaK 36 | range 170 m | pen 40 mm at 170 m (AP)\n Rounds: AP 80, HE 80\n Notes: needs a tow"}
; -- group c133 --
; [new] card "15_cm_sig33" cost 750 lvl 1 | soldiers vehicle_supporter x2 | tags artillery 44 45 43 42 41 | units/ger/vehicles_44.set:53
; carddesc v1 5b92d063 2026-12-10
{"15_cm_sig33" "Gun | Crew 2\n Gun: 150mm siG33 L/11 | range 190 m | pen 185 mm at 190 m (HEAT)\n Rounds: HEAT 6, HE 6, Smoke 6\n Notes: needs a tow"}
; 2026-12-30 year split, owner: "Check shells by year for every unit and split where needed"
{"15_cm_sig33_41" "Gun | Crew 2\n Gun: 150mm siG33 L/11 | range 190 m\n Rounds: HE 12, Smoke 6\n Notes: needs a tow"}
; -- group c14 --
; [new] card "stuh42" cost 600 lvl 1 | soldiers tankman x4, tankman2 | tags medium 44 45 43 | units/ger/vehicles_44.set:56 | also under ger_ss/v2; cards stuh42, stuh42_ss(ger_ss)
; carddesc v1 d85ada4a 2026-12-10
{"stuh42" "Medium self-propelled gun, heavy armour | Crew 4 | Riders 4\n Gun: 105mm StuH 42 | range 190 m | pen 115 mm at 190 m (HEAT)\n Rounds: AP 12, HEAT 6, HE 13, Smoke 4\n MGs: roof MG 42\n Notes: no turret, side skirts"}
; -- group c17 --
; [new] card "sig33b" cost 850 lvl 1 | soldiers tankman2, tankman x4 | tags medium 44 43 42 | units/ger/vehicles_44.set:57
; carddesc v1 b096a8b4 2026-12-10
{"sig33b" "Medium self-propelled gun, heavy armour | Crew 5\n Gun: 150mm siG33 L/11 | range 190 m | pen 185 mm at 190 m (HEAT)\n Rounds: HEAT 6, HE 20, Smoke 4\n MGs: hull MG 34 (optic)\n Notes: no turret"}
; 2026-12-30 year split, owner: "Check shells by year for every unit and split where needed"
{"sig33b_42" "Medium self-propelled gun, heavy armour | Crew 5\n Gun: 150mm siG33 L/11 | range 190 m\n Rounds: HE 26, Smoke 4\n MGs: hull MG 34 (optic)\n Notes: no turret"}
; -- group c15 --
; [new] card "brummbar_early" cost 1050 lvl 1 | soldiers tankman x3, tankman2 | tags medium 44 45 43 | units/ger/vehicles_44.set:58 | also under ger_ss/v2; cards brummbar_early, brummbar_ss(ger_ss)
; carddesc v1 40201b27 2026-12-10
{"brummbar_early" "Self-propelled gun, heavy armour | Crew 5 | Riders 4\n Gun: 150mm StuH 43 L/12 | range 190 m | pen 185 mm at 190 m (HEAT)\n Rounds: HEAT 4, HE 27, Smoke 6\n Notes: no turret, side skirts"}
; -- group c1 --
; [new] card "mg34_lafette" cost 150 lvl 1 | soldiers vehicle_supporter x2 | tags 45 43 42 41 | units/vehicles_x.set:38 | also under ger_ss/v2; cards mg34_lafette, mg34_lafette_ss
; carddesc v1 aae51b44 2026-12-10
{"mg34_lafette" "Machine gun | Crew 2\n MGs: main MG 34 mounted (optic)"}
; -- group c13 --
; [new] card "75mm_leig18" cost 320 lvl 1 | soldiers vehicle_supporter x2 | tags artillery 45 43 42 41 | units/vehicles_x.set:40
; carddesc v1 8e421671 2026-12-10
{"75mm_leig18" "Infantry support gun | Crew 2\n Gun: 75mm LeIG 18 | range 180 m | pen 52 mm at 180 m (HEAT)\n Rounds: HEAT 5, HE 6\n Notes: needs a tow"}
; -- group c11 --
; [new] card "pak43" cost 850 lvl 1 | soldiers vehicle_supporter x2 | tags heavy 45 43 | units/vehicles_x.set:198 | also under ger_ss/v2; cards pak43, pak43_ss(ger_ss)
; carddesc v1 58ddb8ba 2026-12-10
{"pak43" "Super heavy AT gun | Crew 2\n Gun: 88mm PaK 43 | range 250 m | pen 176 mm at 250 m (AP)\n Rounds: AP 3, HE 3\n Notes: needs a tow"}
; [new] card "pak44" cost 950 lvl 1 | soldiers vehicle_supporter x2 | tags artillery heavy 45 | units/vehicles_x.set:199 | also under ger_ss/v2; cards pak44, pak44_ss(ger_ss)
; carddesc v1 fdebeeb0 2026-12-10
{"pak44" "Super-heavy AT gun | Crew 2\n Gun: 128mm PaK 44 | range 260 m | pen 204 mm at 260 m (AP)\n Rounds: AP 3, HE 4\n Notes: needs a tow"}
; -- group c12 --
; [new] card "how_aa(ger)" cost 700 lvl 1 | soldiers vehicle_supporter x2 | vehicles flak36a | tags medium 45 43 | units/ger/vehicles_45.set:55 | {info flak36a}; also under ger_ss/v2; cards how_aa(ger), how_aa(ger_ss), how_aa_2(ger); copy of flak36a (with crew)
{"flak36a" "The 88mm FlaK 36 is an all-round anti-aircraft gun whose high muzzle velocity and large calibre also make it an excellent long-range anti-tank gun. It has APCBC, HE, APCR and HEAT ammo."}
{"flak36a_foreign" "The 88mm FlaK 36 is an all-round anti-aircraft gun whose high muzzle velocity and large calibre also make it an excellent long-range anti-tank gun. It has APCBC, HE, APCR and HEAT ammo."}

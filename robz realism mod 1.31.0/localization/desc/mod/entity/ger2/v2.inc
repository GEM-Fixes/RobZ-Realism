; desc.lng mod part: desc/entity/* keys of vehicle/gun cards, side ger2, button v2 "Support weapons"
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- group c9 --
; [changed] card "pak38_ger2" cost 230 lvl 1 | soldiers vehicle_supporter x2 | tags all 40 41 42 43 44 45 | units/ger2/vehicles_all.set:35
{"pak38_ger2" "PaK 38 [Veteran]"}
; -- group c10 --
; [changed] card "pak40_ger2" cost 470 lvl 1 | soldiers vehicle_supporter x2 | tags all medium 42 43 44 45 | units/ger2/vehicles_all.set:37 | cards pak40_ger2, how_pak3
{"pak40_ger2" "PaK 40 [Veteran]"}
; -- group c11 --
; [new] card "flak36a_vet_towed_ger2" cost 990 lvl 1 | soldiers vehicle_supporter x4 | vehicles np_sdkfz8, flak36a_vet | tags artillery all heavy 44 45 | units/ger2/vehicles_all.set:42 | in {content} of card "flak36a_vet_towed_ger2"
{"flak36a_vet" "88mm FlaK 36 [Veteran]"}
; -- group c111 --
; [new] card "pak43_vet_towed_ger2" cost 1040 lvl 1 | soldiers vehicle_supporter x4 | vehicles np_sdkfz8, pak43_vet | tags all heavy 44 45 | units/ger2/vehicles_all.set:44 | in {content} of card "pak43_vet_towed_ger2"
{"pak43_vet" "88mm PaK 43 [Veteran]"}
; -- group c144 --
; [new] card "stuh42_vet" cost 700 lvl 1 | soldiers tankman x4, tankman2 | tags all medium 44 45 | units/ger2/vehicles_all.set:46
{"stuh42_vet" "StuH 42 [Veteran]"}
; -- 2026-11-29 names added (audit F2): entities of the ger2 MG lafette cards; wording from the ger and ger_ss twins --
; [new] 2026-11-29 name added (audit F2) | entity of card "mg34_lafette_ger2" | units/ger2/vehicles_all.set:26 | wording from mg34_lafette (entity/ger/v2.inc)
{"mg34_lafette_ger2" "MG 34 Lafette"}
; [new] 2026-11-29 name added (audit F2) | entity of card "mg42_lafette_ger2" | units/ger2/vehicles_all.set:27 | wording from mg42_lafette (entity/ger_ss/v2.inc)
{"mg42_lafette_ger2" "MG 42 Lafette"}

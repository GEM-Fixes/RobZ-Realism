; desc.lng mod part: desc/entity/* keys of vehicle/gun cards, side jap, button v22 "Artillery"
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- group c3 --
; [new] card "type97mortar" cost 390 lvl 1 | soldiers vehicle_supporter x2 | tags all cannon mortar 42 43 44 45 | units/jap/vehicles_all.set:42
{"type97mortar" "Type 97 Mortar"}
; -- group c10 --
; [new] card "type_89_towed" cost 880 lvl 1 | soldiers vehicle_supporter x4 | vehicles ss-ki, type_89 | tags all artillery heavyart 42 43 44 45 | units/jap/vehicles_all.set:54 | in {content} of card "type_89_towed"
{"type_89" "150mm Type 89"}
; -- case standardized: moved here from the vanilla part (a lngsplit re-split puts these in buy-list order) --
; [changed] card "isuzutx40_mort" cost 470 lvl 1 | soldiers vehicle_supporter x3 | tags all 42 43 44 45 mortar | units/jap/vehicles_all.set:43
{"isuzutx40_mort" "Isuzu Mortar"}

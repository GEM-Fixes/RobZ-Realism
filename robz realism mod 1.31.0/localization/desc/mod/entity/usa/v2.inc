; desc.lng mod part: desc/entity/* keys of vehicle/gun cards, side usa, button v2 "Support weapons"
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- group c1 --
; [new] card "browning_30cal" cost 110 lvl 1 | soldiers vehicle_supporter x2 | tags all 42 43 44 45 | units/usa/vehicles_43-45.set:31
{"browning_30cal" ".30 cal M1919 Browning 1917 Tripod"}
; [new] card "browning_m2hb" cost 150 lvl 1 | soldiers vehicle_supporter x2 | tags all 42 43 44 45 | units/usa/vehicles_43-45.set:32
{"browning_m2hb" ".50 cal M2HB Browning 1917 Tripod"}
; -- group c7 --
; [changed] card "bofors" cost 250 lvl 1 | soldiers vehicle_supporter x2 | tags all 42 43 44 45 | units/usa/vehicles_43-45.set:36 | cards bofors, how_aa(usa), bofors_towed
{"bofors" "40mm Bofors"}
; -- group c6 --
; [new] card "np_m5cannon" cost 400 lvl 1 | soldiers vehicle_supporter x2 | tags all medium 44 45 | units/usa/vehicles_43-45.set:42 | cards np_m5cannon, np_m5cannon_towed
{"np_m5cannon" "M5 AT Gun"}
; -- group c1 --
; [new] card "50_browning_m2hb" cost 180 lvl 1 | soldiers vehicle_supporter x2 | tags all 42 43 44 45 | units/vehicles_x.set:19 | cards 50_browning_m2hb, 50_browning_m2hb_seq(usa), 50_browning_m2hb_seqx2(usa)
{"50_browning_m2hb" ".50 cal M2HB Browning M2 Tripod"}
; -- case standardized: moved here from the vanilla part (a lngsplit re-split puts these in buy-list order) --
; [changed] card "m3cannon" cost 150 lvl 1 | soldiers vehicle_supporter x2 | tags all 42 43 44 45 inf_only | units/usa/vehicles_43-45.set:39
{"m3cannon" "M3 AT Gun"}

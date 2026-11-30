; desc.lng mod part: desc/entity/* keys of vehicle/gun cards, side axis_minor, button v2 "Support weapons"
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- group c2 --
; [new] card "bredaM31" cost 100 lvl 1 | soldiers axm_ita_vehicle_supporter x2 | tags 44 | units/axis_minor/vehicles.set:20
{"bredam31" "Bredam 31"}
; -- group c6 --
; [new] card "Brixia45_seq" cost 100 lvl 1 | soldiers axm_ita_vehicle_supporter x2 | vehicles brixia45 | tags all medium 44 45 | units/axis_minor/vehicles.set:25 | in {content} of card "Brixia45_seq"; cards Brixia45_seq, Brixia45_seqx2, Brixia45_seqx3; copy of brixia45 (with crew)
{"brixia45" "45mm Brixia Modello 35"}
; -- group c7 --
; [new] card "22" cost 170 lvl 1 | soldiers axm_ita_vehicle_supporter x2 | tags all 44 mortar | units/axis_minor/vehicles.set:30
{"22" "Cannone-Mitragliera Da 20/77"}
; -- group c8 --
; [new] card "37mm_bofors" cost 180 lvl 1 | soldiers axm_fin_vehicle_supporter x2 | tags 44 | units/axis_minor/vehicles.set:32
{"37mm_bofors" "Bofors"}
; -- group c13 --
; [new] card "cannone9053" cost 750 lvl 1 | soldiers axm_ita_vehicle_supporter x3 | vehicles k50_tractor, cannone9053 | tags 44 | units/axis_minor/vehicles.set:39 | in {content} of card "cannone9053"; cards cannone9053, pak43_towed_hun, obice14940, obice210
{"k50_tractor" "Hanomag K50"}
; [new] card "cannone9053" cost 750 lvl 1 | soldiers axm_ita_vehicle_supporter x3 | vehicles k50_tractor, cannone9053 | tags 44 | units/axis_minor/vehicles.set:39 | in {content} of card "cannone9053"
{"cannone9053" "Cannone Da 90/53"}
; -- group c7 --
; [new] card "skoda_75mm_gebirgskanone" cost 320 lvl 1 | soldiers axm_ita_vehicle_supporter x2 | tags all 44 mortar | units/axis_minor/vehicles.set:41
{"skoda_75mm_gebirgskanone" "75mm Gebirgskanone"}
; -- group c90 --
; [new] card "flak36a_fin" cost 700 lvl 1 | soldiers axm_fin_vehicle_supporter x4 | vehicles t20, flak36a_fin | tags 44 | units/axis_minor/vehicles.set:45 | in {content} of card "flak36a_fin"
{"flak36a_fin" "88mm FlaK 36"}
; -- group c12 --
; [new] card "155mm_mle1917" cost 650 lvl 1 | soldiers axm_fin_vehicle_supporter x4 | vehicles t20, 155mm_mle1917 | tags 44 | units/axis_minor/vehicles.set:48 | in {content} of card "155mm_mle1917"
{"155mm_mle1917" "155mm Mle 1917"}
; -- group c11 --
; [new] card "obice14940" cost 750 lvl 1 | soldiers axm_ita_vehicle_supporter x3 | vehicles k50_tractor, obice14940 | tags 44 | units/axis_minor/vehicles.set:49 | in {content} of card "obice14940"
{"obice14940" "Obice Da 149/40"}
; -- group c14 --
; [new] card "obice210" cost 900 lvl 1 | soldiers axm_ita_vehicle_supporter x3 | vehicles k50_tractor, obice210 | tags 44 | units/axis_minor/vehicles.set:50 | in {content} of card "obice210"
{"obice210" "Obice Da 210/35"}
; -- group c15 --
; [new] card "m149" cost 1100 lvl 1 | soldiers axm_ita_tankman x3, axm_ita_tankcommander | tags 44 medium | units/axis_minor/vehicles.set:51
{"m149" "Semovente Da 149/40"}
; -- case standardized: moved here from the vanilla part (a lngsplit re-split puts these in buy-list order) --
; [changed] card "flak36a_fin" cost 700 lvl 1 | soldiers axm_fin_vehicle_supporter x4 | vehicles t20, flak36a_fin | tags 44 | units/axis_minor/vehicles.set:45 | in {content} of card "flak36a_fin"; cards flak36a_fin, 155mm_mle1917
{"t20" "T20 'Komsomolets' Tractor"}

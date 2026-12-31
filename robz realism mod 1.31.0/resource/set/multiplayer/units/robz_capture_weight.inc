; robz_capture_weight.inc - RobZ Realism: capture weight (cw) of cannons, cars and armoured cars
; ===============================================================================================================
; 2026-12-05 owner: "Make sure cannons, cars, and armored cars have capture weight"
; Job scorecap, notes/robz-score-and-capture.md, BALANCE.md 0zzzzzq, open item N-245. All values [E], need a game test [T].
;
; What cw is: the weight a unit adds to a flag zone while it stands in it (engine mp_mappointcapture.cpp:315-350).
;   weight = zone falloff (1 at the centre, 0 at the edge) x the cw of the buy card named as the unit.
;   A vehicle or gun counts only with a crew member at a station and not destroyed; an empty one counts nothing;
;   men inside a vehicle add nothing, only the vehicle counts. Soldiers: cw = cp per man (0.2 to 5), tankman 1.
;   Before this file these units had cw 0: they could hold no flag at all.
;
; Read last in every era list (units_41 .. units_45.set, after vehicles_x.set): each line below merges into the card
; of the same name and sets only its cw. Tanks keep cw 0, ammo boxes, airdrop and off-map spawners keep their values.
; Units that already had a cw above 0 are left as they are and are not listed here (scorecheck --check --verbose).
; Names here must be all lower case, whatever the card list writes. The game keeps card names in lower case and looks
; a repeated name up exactly as typed: a capital letter makes a second, empty card, and that one hides the real card.
; 2026-12-22 owner: "The lancia car is definitely missing in game". Lancia1ZM -> lancia1zm, bredaM31 -> bredam31.
; Check: node build/scorecheck/scorecheck.js --check (fails on a cannon, car or armoured car with cw 0).
; ===============================================================================================================

; ----- class values ---------------------------------------------------------------------------------------------
(define "robz_cw_cannon"          {cw 2})     ; towed guns, AA guns, mortars, rocket launchers, MG on tripod (folders cannon, mortars, mg_tripods): the cw 2 the mod already gives 55 guns
(define "robz_cw_armoured_car"    {cw 2})     ; armoured cars, scout cars, half-tracks, carriers (folder btr, armored_car prop)
(define "robz_cw_car"             {cw 1})     ; cars, trucks, tractors, gun trucks (folder car, car.ext trucks in btr): one man worth
(define "robz_cw_motorcycle"      {cw 0.5})   ; motorcycles (folder car/moto, guzzi)

; ----- cannon: cw 2, 68 units ---------------------------------------------------------------------------------------
{"155mm_mle1917"                       ("robz_cw_cannon")}
{"17cm_kanone"                         ("robz_cw_cannon")}
{"203b4"                               ("robz_cw_cannon")}
{"22"                                  ("robz_cw_cannon")}
{"30_browning_m1919a4"                 ("robz_cw_cannon")}
{"37mm_bofors"                         ("robz_cw_cannon")}
{"50_browning_m2hb"                    ("robz_cw_cannon")}
{"75mm_leig18"                         ("robz_cw_cannon")}
{"bl45"                                ("robz_cw_cannon")}
{"bl6"                                 ("robz_cw_cannon")}
{"bl72"                                ("robz_cw_cannon")}
{"bofors"                              ("robz_cw_cannon")}
{"bredam31"                            ("robz_cw_cannon")}
{"bredasafat77_stan"                   ("robz_cw_cannon")}
{"brixia45"                            ("robz_cw_cannon")}
{"cannone9053"                         ("robz_cw_cannon")}
{"d1"                                  ("robz_cw_cannon")}
{"flak18a"                             ("robz_cw_cannon")}
{"flak36a"                             ("robz_cw_cannon")}
{"flak36a_fin"                         ("robz_cw_cannon")}
{"flak36a_vet"                         ("robz_cw_cannon")}
{"k61"                                 ("robz_cw_cannon")}
{"karlthor"                            ("robz_cw_cannon")}
{"land_mattress"                       ("robz_cw_cannon")}
{"lefh18"                              ("robz_cw_cannon")}
{"lefh18_ger2"                         ("robz_cw_cannon")}
{"longtom_155mm"                       ("robz_cw_cannon")}
{"longtom_155mm_vet"                   ("robz_cw_cannon")}
{"m114"                                ("robz_cw_cannon")}
{"m114_vet"                            ("robz_cw_cannon")}
{"m115"                                ("robz_cw_cannon")}
{"m115_vet"                            ("robz_cw_cannon")}
{"m2a1l"                               ("robz_cw_cannon")}
{"m2a1l_vet"                           ("robz_cw_cannon")}
{"m30_1938"                            ("robz_cw_cannon")}
{"m30_1938_41"                         ("robz_cw_cannon")}
{"mg34_lafette"                        ("robz_cw_cannon")}
{"mg42_lafette"                        ("robz_cw_cannon")}
{"mg42_lafette_vet"                    ("robz_cw_cannon")}
{"morser18"                            ("robz_cw_cannon")}
{"nebelwerfer41_2"                     ("robz_cw_cannon")}
{"np_ml20"                             ("robz_cw_cannon")}
{"obice14940"                          ("robz_cw_cannon")}
{"obice210"                            ("robz_cw_cannon")}
{"pak36_ger2"                          ("robz_cw_cannon")}
{"pak38_elite"                         ("robz_cw_cannon")}
{"pak38_ger2"                          ("robz_cw_cannon")}
{"pak40_ger2"                          ("robz_cw_cannon")}
{"pdr25"                               ("robz_cw_cannon")}
{"pdr25_vet"                           ("robz_cw_cannon")}
{"pm_38_vet"                           ("robz_cw_cannon")}
{"raketenwerfer"                       ("robz_cw_cannon")}
{"44m_buzoganyveto"                    ("robz_cw_cannon")}
{"sfh18"                               ("robz_cw_cannon")}
{"sfh18_ger2"                          ("robz_cw_cannon")}
{"sgrw_34"                             ("robz_cw_cannon")}
{"sgrw_42"                             ("robz_cw_cannon")}
{"skoda_75mm_gebirgskanone"            ("robz_cw_cannon")}
{"swg41"                               ("robz_cw_cannon")}
{"t91_105m"                            ("robz_cw_cannon")}
{"t91_105m_41"                         ("robz_cw_cannon")}
{"type4_200mm"                         ("robz_cw_cannon")}
{"type4_200mm_elite"                   ("robz_cw_cannon")}
{"type4_75mm"                          ("robz_cw_cannon")}
{"type4_75mm_elite"                    ("robz_cw_cannon")}
{"type96_150mm"                        ("robz_cw_cannon")}
{"type_89"                             ("robz_cw_cannon")}
{"type_97_150mm"                       ("robz_cw_cannon")}
{"vickers"                             ("robz_cw_cannon")}
{"vickers_41"                          ("robz_cw_cannon")}
{"vickers_44"                          ("robz_cw_cannon")}
{"zb53_stan"                           ("robz_cw_cannon")}

; ----- armoured car: cw 2, 74 units ---------------------------------------------------------------------------------
{"lancia1zm"                           ("robz_cw_armoured_car")}
{"ab41"                                ("robz_cw_armoured_car")}
{"ba11"                                ("robz_cw_armoured_car")}
{"ba64"                                ("robz_cw_armoured_car")}
{"csaba39m"                            ("robz_cw_armoured_car")}
{"csaba40m"                            ("robz_cw_armoured_car")}
{"gun_carrier_3_inch"                  ("robz_cw_armoured_car")}
{"ha-to"                               ("robz_cw_armoured_car")}
{"ho-ha3mgun"                          ("robz_cw_armoured_car")}
{"ho-ha3mgun_single"                   ("robz_cw_armoured_car")}
{"humber"                              ("robz_cw_armoured_car")}
{"m16"                                 ("robz_cw_armoured_car")}
{"m20"                                 ("robz_cw_armoured_car")}
{"m2halftrack"                         ("robz_cw_armoured_car")}
{"m3"                                  ("robz_cw_armoured_car")}
{"m3_eng"                              ("robz_cw_armoured_car")}
{"m3_eng_single"                       ("robz_cw_armoured_car")}
{"m3_rus"                              ("robz_cw_armoured_car")}
{"m3_rus_single"                       ("robz_cw_armoured_car")}
{"m3_usa"                              ("robz_cw_armoured_car")}
{"m3_usa_single"                       ("robz_cw_armoured_car")}
{"m3a1scout"                           ("robz_cw_armoured_car")}
{"m4halftrack"                         ("robz_cw_armoured_car")}
{"m8grayhound"                         ("robz_cw_armoured_car")}
{"mk2daimler"                          ("robz_cw_armoured_car")}
{"mk2daimler_43"                       ("robz_cw_armoured_car")}
{"mk2daimler_lj"                       ("robz_cw_armoured_car")}
{"np_m15a1"                            ("robz_cw_armoured_car")}
{"np_sdkfz231"                         ("robz_cw_armoured_car")}
{"np_sdkfz234_1"                       ("robz_cw_armoured_car")}
{"np_sdkfz234_3"                       ("robz_cw_armoured_car")}
{"np_sdkfz234_4"                       ("robz_cw_armoured_car")}
{"np_sdkfz250_1"                       ("robz_cw_armoured_car")}
{"np_sdkfz250_10"                      ("robz_cw_armoured_car")}
{"np_sdkfz250_7"                       ("robz_cw_armoured_car")}
{"np_sdkfz250_9"                       ("robz_cw_armoured_car")}
{"np_sdkfz251_1"                       ("robz_cw_armoured_car")}
{"np_sdkfz251_10"                      ("robz_cw_armoured_car")}
{"np_sdkfz251_16"                      ("robz_cw_armoured_car")}
{"np_sdkfz251_17"                      ("robz_cw_armoured_car")}
{"np_sdkfz251_1_late"                  ("robz_cw_armoured_car")}
{"np_sdkfz251_1w"                      ("robz_cw_armoured_car")}
{"np_sdkfz251_9"                       ("robz_cw_armoured_car")}
{"np_sdkfz8_flak"                      ("robz_cw_armoured_car")}
{"np_t15"                              ("robz_cw_armoured_car")}
{"np_t15_42"                           ("robz_cw_armoured_car")}
{"np_t19"                              ("robz_cw_armoured_car")}
{"np_t48"                              ("robz_cw_armoured_car")}
{"np_t48_43"                           ("robz_cw_armoured_car")}
{"panhard_rom"                         ("robz_cw_armoured_car")}
{"sdkfz222"                            ("robz_cw_armoured_car")}
{"sdkfz223"                            ("robz_cw_armoured_car")}
{"sdkfz234"                            ("robz_cw_armoured_car")}
{"sdkfz234_1"                          ("robz_cw_armoured_car")}
{"sdkfz234_3"                          ("robz_cw_armoured_car")}
{"sdkfz234_4"                          ("robz_cw_armoured_car")}
{"sdkfz234_ger2"                       ("robz_cw_armoured_car")}
{"sdkfz250_1"                          ("robz_cw_armoured_car")}
{"sdkfz250_11"                         ("robz_cw_armoured_car")}
{"sdkfz250_1_single"                   ("robz_cw_armoured_car")}
{"sdkfz251_1"                          ("robz_cw_armoured_car")}
{"sdkfz251_1_late"                     ("robz_cw_armoured_car")}
{"sdkfz251_1_late_ss"                  ("robz_cw_armoured_car")}
{"sdkfz251_1_stuka"                    ("robz_cw_armoured_car")}
{"sdkfz4"                              ("robz_cw_armoured_car")}
{"sdkfz7_2"                            ("robz_cw_armoured_car")}
{"sdkfz8"                              ("robz_cw_armoured_car")}
{"staghound"                           ("robz_cw_armoured_car")}
{"staghound_e1"                        ("robz_cw_armoured_car")}
{"staghound_mk3"                       ("robz_cw_armoured_car")}
{"steyr_rso"                           ("robz_cw_armoured_car")}
{"t20"                                 ("robz_cw_armoured_car")}
{"t20_fin"                             ("robz_cw_armoured_car")}
{"type93scout"                         ("robz_cw_armoured_car")}
{"universal_carrier"                   ("robz_cw_armoured_car")}
{"universal_carrier_ptrs"              ("robz_cw_armoured_car")}
{"wasp"                                ("robz_cw_armoured_car")}

; ----- car: cw 1, 50 units ------------------------------------------------------------------------------------------
{"3ro"                                 ("robz_cw_car")}
{"as423"                               ("robz_cw_car")}
{"bedford"                             ("robz_cw_car")}
{"bedford_art"                         ("robz_cw_car")}
{"bedford_eng"                         ("robz_cw_car")}
{"bedford_inf"                         ("robz_cw_car")}
{"blitz3_6"                            ("robz_cw_car")}
{"blitz3_6_ger2"                       ("robz_cw_car")}
{"blitz3_6art"                         ("robz_cw_car")}
{"blitz3_6art_ger2"                    ("robz_cw_car")}
{"blitz3_6eng"                         ("robz_cw_car")}
{"blitz3_6eng_ger2"                    ("robz_cw_car")}
{"blitz3_6inf"                         ("robz_cw_car")}
{"bm13"                                ("robz_cw_car")}
{"bm8-48"                              ("robz_cw_car")}
{"botond"                              ("robz_cw_car")}
{"dodge"                               ("robz_cw_car")}
{"dodgewc55"                           ("robz_cw_car")}
{"fiat35"                              ("robz_cw_car")}
{"fiat35_eng"                          ("robz_cw_car")}
{"fiat626_art"                         ("robz_cw_car")}
{"fiat626_inf"                         ("robz_cw_car")}
{"fiataa35"                            ("robz_cw_car")}
{"gaz67"                               ("robz_cw_car")}
{"gaz67b"                              ("robz_cw_car")}
{"gazaaa4m"                            ("robz_cw_car")}
{"gaz_aaa_dshk"                        ("robz_cw_car")}
{"gmc"                                 ("robz_cw_car")}
{"gmc_art"                             ("robz_cw_car")}
{"gmc_eng"                             ("robz_cw_car")}
{"gmc_inf"                             ("robz_cw_car")}
{"isuzutx40"                           ("robz_cw_car")}
{"isuzutx40_inf"                       ("robz_cw_car")}
{"isuzutx40_aa"                        ("robz_cw_car")}
{"isuzutx40_eng"                       ("robz_cw_car")}
{"isuzutx40_mort"                      ("robz_cw_car")}
{"k50_tractor"                         ("robz_cw_car")}
{"kfz15_gun"                           ("robz_cw_car")}
{"kubel_mgun"                          ("robz_cw_car")}
{"kubel_mgun_34"                       ("robz_cw_car")}
{"kubel"                               ("robz_cw_car")}
{"np_sdkfz251_1_late_single"           ("robz_cw_car")}
{"np_sdkfz8"                           ("robz_cw_car")}
{"np_sdkfz8_single"                    ("robz_cw_car")}
{"np_willys50"                         ("robz_cw_car")}
{"np_willysat"                         ("robz_cw_car")}
{"np_willysmb"                         ("robz_cw_car")}
{"np_willysmb_en"                      ("robz_cw_car")}
{"np_willysmb_50"                      ("robz_cw_car")}
{"schwimmwagen"                        ("robz_cw_car")}
{"willysmb_eng"                        ("robz_cw_car")}
{"zgkw303f"                            ("robz_cw_car")}
{"zis5"                                ("robz_cw_car")}
{"zis5art"                             ("robz_cw_car")}
{"zis5eng"                             ("robz_cw_car")}

; ----- motorcycle: cw 0.5, 6 units ----------------------------------------------------------------------------------
{"guzzi-sa500"                         ("robz_cw_motorcycle")}
{"m72"                                 ("robz_cw_motorcycle")}
{"r12"                                 ("robz_cw_motorcycle")}
{"r12_34"                              ("robz_cw_motorcycle")}
{"r12_ger2"                            ("robz_cw_motorcycle")}
{"type97"                              ("robz_cw_motorcycle")}

; 2026-12-28 AS64's own trenches: the Trench Engineers of every army, and the Royal Engineers who dig (2 special points)
(mod "as64_trenches"
	(include "/set/multiplayer/units/fw3_diggers.inc")
)

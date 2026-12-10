; info.lng mod part: info/squad/* keys of cards that group several entities (vehicles with soldiers, copies of units), side ger
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- button squad1, group squad_22 --
; [new] card "sturmgrens_44_mech(ger)" cost 223 lvl 1 | soldiers vehicle_supporter x2, ger_squadleader_sg44, ger_sturmgren_sl_asst, ger_sturmgren_sg44 x4, ger_sturmgren_sg44_pzfst x2 | vehicles np_sdkfz251_1_late | tags infantry all inf_only 44 45 | units/ger/squads_44.set:22
; carddesc v1 0cc86a0a 2026-12-10
{"sturmgrens_44_mech(ger)" "Brings: SdKfz 251/1, 8 men\n Armoured vehicle, light armour | Crew 2\n MGs: main MG 34 x2\n Does: tows guns, resupplies ammunition nearby\n Notes: open top\n Men 8 | Skill 4 (2 leaders 5)\n Weapons: StG 44 x8\n AT: Panzerfaust 60 ~1, Panzerfaust 100 ~1"}
; -- button squad1, group squad_34 --
; [new] card "pzgren_mech(ger)" cost 276 lvl 1 | soldiers vehicle_supporter, ger_pzgren_sl, ger_pzgren2ic, ger_pzgren_stg_panzerfaust, ger_pzgren_g43, ger_pzgren_smg_panzerfaust, ger_pzgren_mg42 x2, ger_pzgren_mg42assist x2 | vehicles np_sdkfz251_1_late | tags infantry all inf_only 44 45 | units/ger/squads_44.set:50
; carddesc v1 f752e5e9 2026-12-10
{"pzgren_mech(ger)" "Brings: SdKfz 251/1, 9 men\n Armoured vehicle, light armour | Crew 1\n MGs: main MG 34 x2\n Does: tows guns, resupplies ammunition nearby\n Notes: open top\n Men 9 | Skill 5 (leader 6, 2 men 3)\n Weapons: Karabiner 98k x3, StG 44 x2, MG 42 x2\n AT: Panzerfaust 60 x2"}
; -- button squad1, group squad_5 --
; [new] card "elites_44_drop(ger)" cost 423 lvl 1 | soldiers ger_fallschirm_sl, ger_fallschirm_sl_asst_fg_44, ger_fallschirm_sniper, ger_fallschirm_grenadier x2, ger_fallschirm_pzfst_stg, ger_fallschirm_mg x2, ger_fallschirm_mg_asst x2 | vehicles airborne_spawner | tags infantry all inf_only 44 45 only-one | units/ger/squads_44.set:81
; carddesc v1 86cd501d 2026-12-10
{"elites_44_drop(ger)" "Brings: Dropzone, 10 men\n Drop-zone\n Men 10 | Skill 7 (3 men 6)\n Weapons: Karabiner 98k [Veteran] x4, Karabiner 98k Gewehrgranatgerat x2, MG 42 w/ 250-round Belt x2\n AT: Panzerfaust 30 x2, Panzerwurfmine x2, Gew.Pz.Gr.40 Gross ~2"}
; -- button v22, group c6 --
; [new] card "sgrw_34_ger" cost 320 lvl 1 | soldiers vehicle_supporter x2 | vehicles sgrw_34 | tags all 39 40 41 42 43 44 45 mortar | units/ger/vehicles_44.set:64 | {info sgrw_34}; also under ger_ss/v22, ger_ss/v2, axis_minor/v2, ger/v2; cards sgrw_34_ger, sgrw_34_ss(ger_ss), sgrw_34; copy of sgrw_34 (with crew)
; carddesc v1 0e0ba2cd 2026-12-10
{"sgrw_34" "Brings: 81mm GrW 34\n Medium mortar | Crew 2\n Gun: 81mm GrW 34 | range 255 m\n Rounds: HE 6, Smoke 6\n Notes: needs a tow"}
; -- button v22, group c7 --
; [new] card "sgrw_42_ger" cost 670 lvl 1 | soldiers vehicle_supporter x2 | vehicles sgrw_42 | tags all 42 43 44 45 mortar | units/ger/vehicles_44.set:65 | {info sgrw_42}; also under ger_ss/v22, ger_ss/v2, axis_minor/v2, ger/v2; cards sgrw_42_ger, sgrw_42_ss(ger_ss), sgrw_42; copy of sgrw_42 (with crew)
; carddesc v1 95ce1d8e 2026-12-10
{"sgrw_42" "Brings: 120mm sGrW 42\n Heavy mortar | Crew 2\n Gun: 120mm sGrW 42 | range 300 m\n Rounds: HE 6, Smoke 6\n Notes: needs a tow"}

; desc.lng mod part: desc/squad/* keys of infantry cards, side ger2, button squad1 "Infantry squads"
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- group squad_1 --
; [changed] card "home_guards(ger2)" cost 56 lvl 1 | soldiers ost_recon_sl, ost_recon_pzfst, ost_recon_mg | tags infantry all 44 45 inf_only | units/ger2/squads.set:4
{"home_guards(ger2)" "Leichte Aufklärung"}
; [new] card "home_guards2(ger2)" cost 119 lvl 1 | soldiers ost_recon_sl_stg, ost_recon_sa, ost_recon_pzfst, ost_recon_rifle, ost_recon_mg x2 | tags infantry all 44 45 inf_only | units/ger2/squads.set:6
{"home_guards2(ger2)" "Schwere Aufklärung"}
; -- group squad_2 --
; [changed] card "smgs(ger2)" cost 179 lvl 1 | soldiers ost_squadleader2, ost_sl_asst, ost_smg2, ost_stg, ost_smg3 x2, ost_rifle_pzfst, ost_mgun, ost_mgun_asst | tags infantry all 44 45 inf_only | units/ger2/squads.set:9
{"smgs(ger2)" "Veteran Sturmjäger Squad"}
; -- group squad_3 --
; [changed] card "riflemans(ger2)" cost 176 lvl 1 | soldiers ost_squadleader, ost_sl_asst, ost_stg, ost_rifle2, ost_rifle_pzfst x2, ost_rifle_grenadier, ost_mgun, ost_mgun_asst | tags infantry all 44 45 inf_only | units/ger2/squads.set:11
{"riflemans(ger2)" "Veteran Jäger Squad"}
; -- group squad_4 --
; [changed] card "elites(ger2)" cost 207 lvl 1 | soldiers ost_jager_sl_stg, ost_jager_sl_stg_asst, ost_jager_stg, ost_jager_smg x3, ost_jager_sa, ost_jager_pzfst, ost_jager_mg, ost_jager_mg_asst | tags infantry all 44 45 inf_only 44 45 | units/ger2/squads.set:15
{"elites(ger2)" "Crack Jäger Squad"}
; -- group squad_6 --
; [changed] card "stormtroopers(ger2)" cost 315 lvl 8 | soldiers ost_pzgren_sl, ost_pzgren_slassist, ost_pzgren_sg44_pzfuast, ost_pzgren_smg_pzfaust x2, ost_pzgren_pzfaust_rifle x2, ost_pzgren_g43scope, ost_pzgren_mg34, ost_pzgren_mgassist | tags infantry all 44 45 inf_only | units/ger2/squads.set:17
{"stormtroopers(ger2)" "Elite Jäger Squad"}
; [new] card "elites_para(ger2)" cost 374 lvl 1 | soldiers ost_fallschirm_sl, ost_fallschirm_sl_asst_fg_44, ost_fallschirm_sniper, ost_fallschirm_grenadier x2, ost_fallschirm_pzfst_fg, ost_fallschirm_mg x2, ost_fallschirm_mg_asst x2 | tags infantry all inf_only 44 45 | units/ger2/squads.set:19
{"elites_para(ger2)" "Elite Fallschirmjäger Squad"}
; -- case standardized: moved here from the vanilla part (a lngsplit re-split puts these in buy-list order) --
; [changed] card "ap_miners(ger2)" cost 150 lvl 11 | soldiers ost_ap_miner x4 | tags infantry all 44 45 inf_only engineers mines | units/ger2/squads.set:27
{"ap_miners(ger2)" "Combat Engineers (AP Mines)"}
; [changed] card "at_miners(ger2)" cost 200 lvl 14 | soldiers ost_at_miner x4 | tags infantry all 44 45 inf_only engineers mines | units/ger2/squads.set:29
{"at_miners(ger2)" "Combat Engineers (AT Mines)"}
; [changed] card "sappers(ger2)" cost 100 lvl 1 | soldiers ost_saper x2 | tags infantry all 44 45 inf_only engineers | units/ger2/squads.set:31
{"sappers(ger2)" "Mine Disposal Experts"}

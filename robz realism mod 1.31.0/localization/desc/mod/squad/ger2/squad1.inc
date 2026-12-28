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
; -- group squad_11 --
; [new] card "pioneers(ger2)" cost 217 lvl 1 | soldiers ost_pio_sl, ost_pio1 x2, ost_pio2, ost_pio3, ost_pio_flamer, ost_pio_mg, ost_pio_mg_asst, ost_pio_at | tags infantry all 44 45 inf_only | units/ger2/squads.set:26
{"pioneers(ger2)" "Pioneer Squad"}
; -- group squad_12 --
; [new] card "volksgrens(ger2)" cost 104 lvl 1 | soldiers ost_volksgren_sl_smg, ost_volksgren_sl_asst, ost_volksgren_mg, ost_volksgren_mg_asst, ost_volksgren_rifle, ost_volksgren_pzfst x2, ost_volksgren_grenadier | tags infantry all 44 45 inf_only | units/ger2/squads.set:30
{"volksgrens(ger2)" "Volksgrenadier Squad"}
; [new] card "volksgrens_sturm(ger2)" cost 114 lvl 1 | soldiers ost_volksgren_sl_stg, ost_volksgren_sl_asst, ost_volksgren_stg44 x3, ost_volksgren_pzfst2 x2, ost_volksgren_smg, ost_volksgren_sa | tags infantry all 44 45 inf_only | units/ger2/squads.set:33
{"volksgrens_sturm(ger2)" "Volksgrenadier Assault Squad"}
; ==== 2026-12-26 owner: "Do the buy menus and their parts", "Add the sp buy cards to the other years": cards of the 1941 to 1945 buy menus ====
; -- group squad_volkssturm --
; [new] card "volkssturm(ger2)" cost 72 lvl 1 | soldiers ost_volks_fp30 x6, ost_volks_pf30 x4 | tags frontline_cp infantry ger2 inf_only y44 y45 | units/ger2/squads.set:24
{"volkssturm(ger2)" "Volkssturm Squad"}
; -- group squad_2 --
; [new] card "smgs_45(ger2)" cost 187 lvl 1 | soldiers ost_squadleader2, ost_sl_asst, ost_smg, ost_stg, ost_smg3 x2, ost_rifle_pzfst, ost_mgun, ost_mgun_asst | tags frontline_cp infantry ger2 inf_only y45 | units/ger2/squads.set:28
{"smgs_45(ger2)" "Veteran Sturmjäger Squad"}
; -- group squad_eastern_battalion --
; [new] card "ost_battalion(ger2)" cost 84 lvl 1 | soldiers ost_recon_sl, ost_support x9 | tags frontline_cp infantry ger2 inf_only y44 | units/ger2/squads.set:35
{"ost_battalion(ger2)" "Eastern Battalion Squad"}
; -- group squad_kosaken_44 --
; [new] card "kosaken_44(ger2)" cost 94 lvl 1 | soldiers ost_kos_sl x2, ost_kos_smg, ost_kos_rifle x4, ost_kos_mg, ost_kos_mg_asst | tags frontline_cp infantry ger2 inf_only y44 | units/ger2/squads.set:39
{"kosaken_44(ger2)" "Kosaken Squad"}
; -- group squad_2 --
; [new] card "smgs_44(ger2)" cost 187 lvl 1 | soldiers ost_squadleader2, ost_sl_asst, ost_smg, ost_stg, ost_smg3 x2, ost_rifle_pf60, ost_mgun, ost_mgun_asst | tags frontline_cp infantry ger2 inf_only y44 | units/ger2/squads.set:43
{"smgs_44(ger2)" "Veteran Sturmjäger Squad"}
; -- group squad_3 --
; [new] card "riflemans_44(ger2)" cost 194 lvl 1 | soldiers ost_squadleader, ost_sl_asst, ost_stg, ost_rifle2, ost_rifle_pf60 x2, ost_rifle_grenadier, ost_mgun, ost_mgun_asst | tags frontline_cp infantry ger2 inf_only y44 | units/ger2/squads.set:47
{"riflemans_44(ger2)" "Veteran Jäger Squad"}
; -- group squad_12 --
; [new] card "volksgrens_44(ger2)" cost 104 lvl 1 | soldiers ost_volksgren_sl_smg, ost_volksgren_sl_asst, ost_volksgren_mg, ost_volksgren_mg_asst, ost_volksgren_rifle, ost_vg_pf60 x2, ost_volksgren_grenadier | tags frontline_cp infantry ger2 inf_only y44 | units/ger2/squads.set:54
{"volksgrens_44(ger2)" "Volksgrenadier Squad"}
; [new] card "volksgrens_sturm_44(ger2)" cost 105 lvl 1 | soldiers ost_volksgren_sl_stg, ost_volksgren_stg44 x7 | tags frontline_cp infantry ger2 inf_only y44 | units/ger2/squads.set:58
{"volksgrens_sturm_44(ger2)" "Volksgrenadier Assault Squad"}
; [new] card "volksgrenadier_fusilier(ger2)" cost 132 lvl 1 | soldiers ost_volksgren_sl_stg, ost_volksgren_stg44 x4, ost_volksgren_mg, ost_volksgren_grenadier x3 | tags frontline_cp infantry ger2 inf_only y44 y45 | units/ger2/squads.set:62
{"volksgrenadier_fusilier(ger2)" "Volksgrenadier Fusilier Squad"}
; -- group squad_4 --
; [new] card "elites_44(ger2)" cost 182 lvl 1 | soldiers ost_jager_sl_stg, ost_jager_sl_stg_asst, ost_jager_stg, ost_jager_smg40 x3, ost_jager_sa, ost_jager_pf60, ost_jager_mg, ost_jager_mg_asst | tags frontline_cp infantry ger2 inf_only y44 | units/ger2/squads.set:66
{"elites_44(ger2)" "Crack Jäger Squad"}
; -- group squad_6 --
; [new] card "stormtroopers_44(ger2)" cost 232 lvl 8 | soldiers ost_pzgren_sl, ost_pz_asst_pf60, ost_pz_stg_pf60, ost_pz_smg40 x2, ost_pz_k98_pf60 x2, ost_pzgren_g43scope, ost_pzgren_mg34, ost_pzgren_mgassist | tags frontline_cp infantry ger2 inf_only y44 | units/ger2/squads.set:70
{"stormtroopers_44(ger2)" "Elite Jäger Squad"}
; [new] card "elites_para_44(ger2)" cost 391 lvl 1 | soldiers ost_fallschirm_sl, ost_fj_asst_pf60, ost_fallschirm_sniper, ost_fallschirm_grenadier x2, ost_fj_fg_pf60, ost_fallschirm_mg x2, ost_fallschirm_mg_asst x2 | tags frontline_cp infantry ger2 inf_only y44 | units/ger2/squads.set:74
{"elites_para_44(ger2)" "Elite Fallschirmjäger Squad"}
; -- group squad_4 --
; [new] card "elites_45(ger2)" cost 182 lvl 1 | soldiers ost_jager_sl_stg, ost_jager_sl_stg_asst, ost_jager_stg, ost_jager_smg40 x3, ost_jager_sa, ost_jager_pzfst, ost_jager_mg, ost_jager_mg_asst | tags frontline_cp infantry ger2 inf_only y45 | units/ger2/squads.set:85
{"elites_45(ger2)" "Crack Jäger Squad"}
; -- group squad_6 --
; [new] card "stormtroopers_45(ger2)" cost 237 lvl 8 | soldiers ost_pzgren_sl, ost_pzgren_slassist, ost_pzgren_sg44_pzfuast, ost_pz_smg40 x2, ost_pzgren_pzfaust_rifle x2, ost_pzgren_g43scope, ost_pzgren_mg34, ost_pzgren_mgassist | tags frontline_cp infantry ger2 inf_only y45 | units/ger2/squads.set:89
{"stormtroopers_45(ger2)" "Elite Jäger Squad"}

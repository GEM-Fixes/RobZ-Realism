; desc.lng mod part: desc/squad/* keys of infantry cards, side eng, button squad1 "Infantry squads"
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- group squad_2 --
; [changed] card "smgs(eng)" cost 147 lvl 1 | soldiers eng_squadleader2, eng_squadleader_asst, eng_rifleman x3, eng_smg x3, eng_mgun, eng_mgun_asst | tags infantry all inf_only 42 43 44 45 | units/eng/squads_42-45.set:4
{"smgs(eng)" "Assault Section"}
; [new] card "pioneers(eng)" cost 306 lvl 1 | soldiers eng_pioneer_sl, eng_pioneer_flamer, eng_pioneer_mg, eng_pioneer_at, eng_pioneer_ap_miner, eng_pioneer_at_miner, eng_pioneer_1trench x4, eng_pioneer_minedisposal, eng_pioneer_3trench | tags infantry all inf_only 43 44 45 | units/eng/squads_42-45.set:6
{"pioneers(eng)" "Pioneer Section"}
; -- group squad_3 --
; [new] card "riflemans_can(eng)" cost 147 lvl 1 | soldiers eng_squadleader_can, eng_rifleman_canada x7, eng_mg_canada, eng_mg_assist_canada | tags infantry all inf_only 40 41 42 43 44 45 | units/eng/squads_42-45.set:10
{"riflemans_can(eng)" "Canadian Rifle Section"}
; [changed] card "riflemans(eng)" cost 163 lvl 1 | soldiers eng_squadleader, eng_squadleader_asst, eng_rifleman_smoke x4, eng_rifle_grenadier, eng_mgun, eng_mgun_asst, eng_rifle_piat | tags infantry all inf_only 42 43 44 45 | units/eng/squads_42-45.set:11
{"riflemans(eng)" "Rifle Section"}
; [new] card "riflemans_at(eng)" cost 184 lvl 1 | soldiers eng_squadleader, eng_squadleader_asst, eng_rifleman_smoke x5, eng_bazooker, eng_mgun, eng_mgun_asst | tags infantry all inf_only 43 44 45 | units/eng/squads_42-45.set:12
{"riflemans_at(eng)" "Rifle Section W/ PIAT"}
; [new] card "riflemans_scot(eng)" cost 175 lvl 1 | soldiers eng_squadleader_scot, eng_rifle_scot x7, eng_mgun_scot, eng_mgun_assist_scot | tags infantry all inf_only 40 41 42 43 44 45 | units/eng/squads_42-45.set:13
{"riflemans_scot(eng)" "Highlanders Rifle Section"}
; -- group squad_5 --
; [new] card "elites_40(eng)" cost 215 lvl 1 | soldiers eng_commando_cpl_smg, eng_commando_silencesmg x3, eng_commando_silence_carbine x4, eng_commando_bren x2 | tags infantry 40 41 42 | units/eng/squads_42-45.set:19
{"elites_40(eng)" "Commando Section"}
; [changed] card "elites(eng)" cost 215 lvl 1 | soldiers eng_commando_cpl_smg, eng_commando_sl, eng_commando_smg x2, eng_commando_carbine x2, eng_commando_bren x2, eng_commando_bren_assist x2 | tags infantry all inf_only 43 44 45 | units/eng/squads_42-45.set:21
{"elites(eng)" "Commando Section"}
; [new] card "paratroopers(eng)" cost 237 lvl 1 | soldiers eng_paratrooper_cpl_smg, eng_paratrooper_sic, eng_paratrooper_bren x3, eng_paratrooper_carbine x2, eng_paratrooper_smg x2, eng_paratrooper_lightmortar | tags infantry all inf_only 40 41 42 43 44 45 | units/eng/squads_42-45.set:25
{"paratroopers(eng)" "Paratrooper Section"}
; [changed] card "stormtroopers(eng)" cost 302 lvl 1 | soldiers eng_sas_cpl, eng_sas_2ic, eng_sas_bran_assist, eng_sas_at_rifle, eng_sas_bren2 x2, eng_sas_bren2_assist x2, eng_sas_rifle1 x2 | tags infantry all inf_only 43 44 45 41 42 | units/eng/squads_42-45.set:27
{"stormtroopers(eng)" "SAS Section"}
; -- group soldier_3 --
; [new] card "vehic_supporter(eng)" cost 25 lvl 1 | soldiers vehicle_supporter_single x2 | tags infantry all inf_only 42 43 44 45 | units/eng/squads_42-45.set:43
{"vehic_supporter(eng)" "Support Crew"}
; [new] card "elite_tankmans(eng)" cost 100 lvl 1 | soldiers eng_vet_tankman2_single | tags infantry all inf_only tankmans 39 40 41 42 43 44 45 | units/eng/squads_42-45.set:47
{"elite_tankmans(eng)" "Veteran Tank Crew"}
; -- group squad_2 --
; [new] card "smgs_40(eng)" cost 111 lvl 1 | soldiers squadleader2_40, rifle2_40 x5, smg2_40 x4 | tags infantry 40 41 | units/eng/squads_40-41.set:5
{"smgs_40(eng)" "Assault Section W/ Thompsons"}
; -- group squad_3 --
; [new] card "riflemans_40(eng)" cost 140 lvl 1 | soldiers squadleader_40, rifle_40 x8, mgun_40 | tags infantry 40 41 | units/eng/squads_40-41.set:9
{"riflemans_40(eng)" "Rifle Section"}
; -- group soldier_3 --
; [new] card "vehic_supporter_40(eng)" cost 40 lvl 1 | soldiers vehicle_supporter_40 x2 | tags infantry 39 40 41 | units/eng/squads_40-41.set:34
{"vehic_supporter_40(eng)" "Support Crew"}
; -- case standardized: moved here from the vanilla part (a lngsplit re-split puts these in buy-list order) --
; [changed] card "tankmans(eng)" cost 70 lvl 1 | soldiers eng_tankman2_single, eng_tankman_single x4 | tags infantry all inf_only tankmans 39 40 41 42 43 44 45 | units/eng/squads_42-45.set:45
{"tankmans(eng)" "Tank Crew"}
; [changed] card "ap_miners(eng)" cost 100 lvl 20 | soldiers eng_ap_miner x4 | tags infantry all inf_only engineers mines 39 40 41 42 43 44 45 | units/eng/squads_42-45.set:35
{"ap_miners(eng)" "Combat Engineers (AP Mines)"}
; [changed] card "at_miners(eng)" cost 150 lvl 25 | soldiers eng_at_miner x4 | tags infantry all inf_only engineers mines 39 40 41 42 43 44 45 | units/eng/squads_42-45.set:37
{"at_miners(eng)" "Combat Engineers (AT Mines)"}
; [changed] card "sappers(eng)" cost 70 lvl 1 | soldiers eng_saper x2 | tags infantry all inf_only engineers 39 40 41 42 43 44 45 | units/eng/squads_42-45.set:39
{"sappers(eng)" "Mine Disposal Experts"}
; -- group squad_3 --
; [new] card "riflemans_42(eng)" cost 139 lvl 1 | soldiers eng_inf42_sl, eng_inf42_2ic, eng_rifleman x6, eng_mgun, eng_mgun_asst | tags infantry 42 | units/eng/squads_42-45.set:22
{"riflemans_42(eng)" "Rifle Section 1942"}
; [new] card "riflemans_aus(eng)" cost 138 lvl 1 | soldiers aus_sl, aus_2ic, aus_rifle x6, aus_bren, aus_bren_asst | tags infantry 41 42 43 | units/eng/squads_40-41.set:34 | also units/eng/squads_42-45.set
{"riflemans_aus(eng)" "Australian Rifle Section"}
; [new] card "riflemans_nz(eng)" cost 157 lvl 1 | soldiers nz_sl, nz_2ic, nz_rifle x6, nz_bren, nz_bren_asst | tags infantry 41 42 43 | units/eng/squads_40-41.set:31 | also units/eng/squads_42-45.set
{"riflemans_nz(eng)" "28th Maori Battalion Section"}
; [new] card "riflemans_ind(eng)" cost 138 lvl 1 | soldiers ind_sl, ind_2ic, ind_rifle x6, ind_bren, ind_bren_asst | tags infantry 41 42 43 | units/eng/squads_40-41.set:28 | also units/eng/squads_42-45.set
{"riflemans_ind(eng)" "Indian Rifle Section"}
; [new] card "riflemans_gurkha(eng)" cost 157 lvl 1 | soldiers gurk_sl, gurk_2ic, gurk_rifle x6, gurk_bren, gurk_bren_asst | tags infantry 41 42 43 | units/eng/squads_40-41.set:25 | also units/eng/squads_42-45.set
{"riflemans_gurkha(eng)" "Gurkha Rifle Section"}
; [new] card "riflemans_ffl(eng)" cost 138 lvl 1 | soldiers ffl_sl, ffl_2ic, ffl_rifle x6, ffl_bren, ffl_bren_asst | tags infantry 42 43 | units/eng/squads_42-45.set:32
{"riflemans_ffl(eng)" "Free French Section"}
; -- group squad_5 --
; [new] card "airlanding(eng)" cost 131 lvl 1 | soldiers airl_sl, airl_2ic, airl_bren, airl_bren_asst, airl_rifle x4 | tags infantry all inf_only 43 44 45 | units/eng/squads_42-45.set:64
{"airlanding(eng)" "Airlanding Section"}
; -- group squad_3 --
; [new] card "riflemans_pol(eng)" cost 136 lvl 1 | soldiers pol_sl, pol_2ic, pol_rifle x6, pol_bren, pol_bren_asst | tags infantry all inf_only 44 45 | units/eng/squads_42-45.set:35
{"riflemans_pol(eng)" "Polish Rifle Section"}
; -- group squad_5 --
; [new] card "paratroopers_pol(eng)" cost 190 lvl 1 | soldiers polpara_sl, polpara_sic, polpara_bren x2, polpara_smg x2, polpara_rifle x4 | tags infantry all inf_only 44 45 | units/eng/squads_42-45.set:70
{"paratroopers_pol(eng)" "Polish Parachute Section"}
; ==== 2026-12-26 owner: "Do the buy menus and their parts", "Add the sp buy cards to the other years": cards of the 1941 to 1945 buy menus ====
; -- group squad_2 --
; [new] card "pioneers_41(eng)" cost 194 lvl 1 | soldiers eng_pio_sl_th, eng_pioneer_mg, eng_mgun_asst, eng_boys_rfl, eng_pioneer_ap_miner, eng_pioneer_at_miner, eng_pioneer_1trench x4, eng_pioneer_minedisposal, eng_pioneer_3trench | tags frontline_cp infantry eng inf_only 41 | units/eng/squads_40-41.set:17
{"pioneers_41(eng)" "Royal Engineers Field Section"}
; [new] card "battalion_pioneer(eng)" cost 132 lvl 1 | soldiers eng_pioneer_sl x2, eng_pioneer_1trench x6, eng_pioneer_at_miner, eng_pioneer_minedisposal | tags frontline_cp infantry eng inf_only 41 | units/eng/squads_40-41.set:21
{"battalion_pioneer(eng)" "Battalion Pioneer Section"}
; -- group squad_carrier_foot --
; [new] card "carrier_section(eng)" cost 192 lvl 1 | soldiers squadleader_40, rifle_40 x3, mgun_40 x3, eng_boys_rfl, eng_light_mortar | tags frontline_cp infantry eng inf_only 41 | units/eng/squads_40-41.set:50
{"carrier_section(eng)" "Carrier Section on Foot"}
; -- group squad_2 --
; [new] card "pioneers_44(eng)" cost 250 lvl 1 | soldiers eng_pio_sl_mk2, eng_pioneer_flamer, eng_pioneer_mg, eng_pioneer_at, eng_pioneer_ap_miner, eng_pioneer_at_miner, eng_pioneer_1trench x4, eng_pioneer_minedisposal, eng_pioneer_3trench | tags frontline_cp infantry eng inf_only y44 y45 | units/eng/squads_42-45.set:16
{"pioneers_44(eng)" "Pioneer Section"}
; [new] card "smgs_42(eng)" cost 138 lvl 1 | soldiers eng_sl_mk2, eng_squadleader_asst, eng_rifleman x3, eng_smg x3, eng_mgun, eng_mgun_asst | tags frontline_cp infantry eng inf_only 42 43 | units/eng/squads_42-45.set:20
{"smgs_42(eng)" "Assault Section"}
; [new] card "pioneers_43(eng)" cost 222 lvl 1 | soldiers eng_pio_sl_mk2, eng_pioneer_mg, eng_pioneer_at, eng_pioneer_ap_miner, eng_pioneer_at_miner, eng_pioneer_1trench x5, eng_pioneer_minedisposal, eng_pioneer_3trench | tags frontline_cp infantry eng inf_only 43 | units/eng/squads_42-45.set:24
{"pioneers_43(eng)" "Pioneer Section"}
; [new] card "assault_pioneers(eng)" cost 129 lvl 1 | soldiers eng_pioneer_sl x2, eng_pioneer_1trench x4, eng_pioneer_ap_miner, eng_pioneer_minedisposal, eng_smg x2 | tags frontline_cp infantry eng inf_only 43 y44 y45 | units/eng/squads_42-45.set:28
{"assault_pioneers(eng)" "Assault Pioneer Section"}
; -- group squad_airborne_engineer --
; [new] card "airborne_engineer(eng)" cost 222 lvl 1 | soldiers eng_paratrooper_cpl_smg, eng_paratrooper_sic, eng_paratrooper_bren, eng_paratrooper_carbine, eng_pioneer_at, eng_paraeng_chg x5, eng_paraeng_ap, eng_paraeng_det | tags frontline_cp infantry eng inf_only y44 y45 | units/eng/squads_42-45.set:32
{"airborne_engineer(eng)" "Airborne Engineer Section"}
; -- group squad_3 --
; [new] card "riflemans_can_42(eng)" cost 130 lvl 1 | soldiers eng_sl_can_mk2, eng_rifleman_canada x7, eng_mg_canada, eng_mg_assist_canada | tags frontline_cp infantry eng inf_only 42 43 y44 y45 | units/eng/squads_42-45.set:44
{"riflemans_can_42(eng)" "Canadian Rifle Section"}
; [new] card "riflemans_44(eng)" cost 191 lvl 1 | soldiers eng_squadleader, eng_squadleader_asst, eng_rifleman_smoke x4, eng_rifle_grenadier, eng_mgun, eng_mgun_asst, eng_piat_rifle | tags frontline_cp infantry eng inf_only y44 y45 | units/eng/squads_42-45.set:48
{"riflemans_44(eng)" "Rifle Section"}
; [new] card "riflemans_scot_44(eng)" cost 154 lvl 1 | soldiers eng_sl_scot_mk2, eng_rifle_scot x7, eng_mgun_scot, eng_mgun_assist_scot | tags frontline_cp infantry eng inf_only y44 y45 | units/eng/squads_42-45.set:67
{"riflemans_scot_44(eng)" "Highlanders Rifle Section"}
; [new] card "riflemans_42b(eng)" cost 153 lvl 1 | soldiers eng_inf42_sl, eng_inf42_2ic, eng_rifle_grenadier, eng_rifleman x5, eng_mgun, eng_mgun_asst | tags frontline_cp infantry eng inf_only 42 | units/eng/squads_42-45.set:71
{"riflemans_42b(eng)" "Rifle Section"}
; [new] card "riflemans_43(eng)" cost 191 lvl 1 | soldiers eng_sl_mk2, eng_squadleader_asst, eng_rifleman_smoke x4, eng_rifle_grenadier, eng_mgun, eng_mgun_asst, eng_piat_rifle | tags frontline_cp infantry eng inf_only 43 | units/eng/squads_42-45.set:75
{"riflemans_43(eng)" "Rifle Section"}
; [new] card "desert_rifle(eng)" cost 141 lvl 1 | soldiers eng_inf42_sl, eng_rifle_grenadier, eng_rifleman x5, eng_mgun, eng_mgun_asst | tags frontline_cp infantry eng inf_only 42 43 | units/eng/squads_42-45.set:79
{"desert_rifle(eng)" "Desert Rifle Section"}
; [new] card "riflemans_at_43(eng)" cost 178 lvl 1 | soldiers eng_sl_mk2, eng_squadleader_asst, eng_rifleman_smoke x5, eng_bazooker, eng_mgun, eng_mgun_asst | tags frontline_cp infantry eng inf_only 43 | units/eng/squads_42-45.set:83
{"riflemans_at_43(eng)" "Rifle Section W/ PIAT"}
; [new] card "riflemans_scot_41(eng)" cost 157 lvl 1 | soldiers eng_sl_scot_th, eng_rifle_scot x7, eng_mgun_scot, eng_mgun_assist_scot | tags frontline_cp infantry eng all inf_only 40 42 43 | units/eng/squads_42-45.set:87
{"riflemans_scot_41(eng)" "Highlanders Rifle Section"}
; [new] card "australian_jungle_rifle(eng)" cost 153 lvl 1 | soldiers anzac_sl_owen, eng_anzac_smg, eng_anzac_rifle x7, eng_anzac_mg, eng_anzac_mg_assist | tags frontline_cp infantry eng inf_only 43 y44 y45 | units/eng/squads_42-45.set:91
{"australian_jungle_rifle(eng)" "Australian Jungle Rifle Section"}
; -- group squad_recon_assault --
; [new] card "reconnaissance_assault(eng)" cost 116 lvl 1 | soldiers eng_sl_mk2, eng_squadleader_asst, eng_rifleman x4, eng_mgun, eng_smg | tags frontline_cp infantry eng inf_only y44 y45 | units/eng/squads_42-45.set:106
{"reconnaissance_assault(eng)" "Reconnaissance Assault Section"}
; -- group squad_carrier --
; [new] card "desert_carrier_section(eng)" cost 210 lvl 1 | soldiers eng_squadleader_asst, eng_rifleman_smoke x2, eng_mgun x3, eng_boys_rfl x3 | tags frontline_cp infantry eng inf_only 42 43 | units/eng/squads_42-45.set:127
{"desert_carrier_section(eng)" "Desert Carrier Section on Foot"}
; [new] card "carrier_section_43(eng)" cost 269 lvl 1 | soldiers eng_squadleader_asst, eng_rifleman_smoke x2, eng_mgun x3, eng_piat_rifle, eng_light_mortar, eng_rifleman x4 | tags frontline_cp infantry eng inf_only 43 y44 y45 | units/eng/squads_42-45.set:131
{"carrier_section_43(eng)" "Carrier Section on Foot"}
; -- group squad_5 --
; [new] card "elites_43(eng)" cost 204 lvl 1 | soldiers eng_comm_cpl_th, eng_comm_sl_th, eng_comm_smg_th x2, eng_commando_carbine x2, eng_commando_bren x2, eng_commando_bren_assist x2 | tags frontline_cp infantry eng inf_only 43 | units/eng/squads_42-45.set:135
{"elites_43(eng)" "Commando Section"}
; [new] card "airlanding_43(eng)" cost 131 lvl 1 | soldiers airl_sl_mk2, airl_2ic_mk2, airl_rifle x4, airl_bren, airl_bren_asst | tags frontline_cp infantry eng inf_only 43 | units/eng/squads_42-45.set:139
{"airlanding_43(eng)" "Airlanding Section"}
; [new] card "paratroopers_42(eng)" cost 234 lvl 1 | soldiers eng_para_cpl_mk2, eng_para_sic_mk2, eng_paratrooper_bren x3, eng_para_mor_r, eng_paratrooper_carbine x4 | tags frontline_cp infantry eng inf_only 42 43 | units/eng/squads_42-45.set:151
{"paratroopers_42(eng)" "Paratrooper Section"}
; [new] card "stormtroopers_43(eng)" cost 261 lvl 1 | soldiers sas_cpl_mk2, sas_2ic_mk2, sas_piat_mk2, sas_boys_mk2, eng_sas_bren2 x2, eng_sas_bren2_assist x2, eng_sas_rifle1, eng_sas_at_rifle_assist | tags frontline_cp infantry eng inf_only 43 | units/eng/squads_42-45.set:155
{"stormtroopers_43(eng)" "SAS Section"}
; [new] card "stormtroopers_42(eng)" cost 225 lvl 1 | soldiers sas_cpl_th, sas_2ic_th, sas_boys_th, eng_sas_bren2 x2, eng_sas_bren2_assist x2, eng_sas_rifle1 x2, eng_sas_at_rifle_assist | tags frontline_cp infantry eng inf_only 42 | units/eng/squads_42-45.set:159
{"stormtroopers_42(eng)" "SAS Section"}

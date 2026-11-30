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

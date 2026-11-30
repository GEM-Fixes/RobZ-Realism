; desc.lng mod part: desc/squad/* keys of infantry cards, side usa, button squad1 "Infantry squads"
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- group squad_2 --
; [changed] card "smgs(usa)" cost 163 lvl 1 | soldiers usa_armor_squadleader, usa_armor_rifle x10, usa_armor_rifle_grenadier, 04 | tags infantry all inf_only 39 40 41 42 43 44 45 | units/usa/squads_43-45.set:4
{"smgs(usa)" "Armored Rifle Squad"}
; -- group squad_3 --
; [changed] card "riflemans(usa)" cost 171 lvl 1 | soldiers usa_squadleader, usa_rifle x7, usa_rifle_grenadier, usa_mgun, usa_mgun_asst, usa_rifle_at | tags infantry all inf_only 39 40 41 42 43 44 45 | units/usa/squads_43-45.set:8
{"riflemans(usa)" "Rifle Squad"}
; [new] card "riflemans_bar(usa)" cost 190 lvl 1 | soldiers usa_squadleader, usa_rifle x4, usa_rifle_grenadier x2, usa_mgun x2, usa_mgun_asst x2, usa_bazooker | tags infantry all inf_only 39 40 41 42 43 44 45 | units/usa/squads_43-45.set:10
{"riflemans_bar(usa)" "Rifle Squad W/ 2x BARs"}
; [new] card "riflemans_assault(usa)" cost 176 lvl 1 | soldiers usa_squadleader, usa_rifle x5, usa_rifle_grenadier x3, usa_mgun, usa_mgun_asst, usa_rifle_at | tags infantry all inf_only 39 40 41 42 43 44 45 | units/usa/squads_43-45.set:12
{"riflemans_assault(usa)" "Assault Rifle Squad"}
; -- group squad_31 --
; [new] card "engineers(usa)" cost 271 lvl 1 | soldiers usa_engineer_squadleader, usa_engineer_grenadier x2, usa_engineer_at, usa_engineer_flamer, usa_engineer x4, usa_engineer2, usa_engineer3, usa_engineer4 | tags infantry all inf_only 39 40 41 42 43 44 45 | units/usa/squads_43-45.set:16
{"engineers(usa)" "Combat Engineer Squad"}
; -- group squad_6 --
; [new] card "specialinf(usa)" cost 211 lvl 1 | soldiers usa_marine_sgt, usa_marine_rifle x4, usa_marine_grenadier, usa_marine_bar x3, usa_marine_barassist x3, usa_marine_shotgun | tags infantry all inf_only 42 43 44 45 | units/usa/squads_43-45.set:20
{"specialinf(usa)" "US Marine Squad"}
; -- group squad_5 --
; [changed] card "elites(usa)" cost 288 lvl 1 | soldiers usa_elite_sgt, usa_82ndairborne_carbine x2, usa_82ndairborne_sniper, usa_82ndairborne_rifle x3, usa_elite_grenadier, usa_82ndairborne_bar, usa_82ndairborne_barassist, usa_82ndairborne_mg, usa_82ndairborne_mgassist | tags infantry all inf_only 42 43 44 45 | units/usa/squads_43-45.set:24
{"elites(usa)" "Airborne Squad"}
; [new] card "elites_101st(usa)" cost 352 lvl 5 | soldiers usa_elite_101st_para_sgt, usa_elite_101st_para, usa_elite_101st_parab x2, usa_elite_101st_para_grenadier, usa_elite_101st_para3 x2, usa_elite_101st_para3_asst x2, usa_elite_101st_para3b, usa_elite_101st_para3b_asst, usa_elite_101st_para4 | tags infantry all inf_only 44 45 | units/usa/squads_43-45.set:29
{"elites_101st(usa)" "101st Airborne Squad"}
; [new] card "paramarines(usa)" cost 278 lvl 1 | soldiers usa_paramarine_sgt, usa_paramarine2, usa_paramarine, usa_paramarineb x3, usa_paramarine_grenadier, usa_paramarine3 x2, usa_paramarine3_asst x2, usa_paramarine_boys | tags infantry all inf_only 42 43 44 | units/usa/squads_43-45.set:34
{"paramarines(usa)" "Paramarine Squad"}
; [changed] card "stormtroopers(usa)" cost 269 lvl 1 | soldiers usa_ranger_sgt, usa_ranger_springfield, usa_ranger_bar x2, usa_ranger_barassist x2, usa_ranger_bazooka, usa_ranger_garand x2, usa_ranger_grenadier, usa_ranger_springfield2 x2 | tags infantry all inf_only 42 43 44 45 | units/usa/squads_43-45.set:39
{"stormtroopers(usa)" "Ranger Squad"}
; [new] card "stormtroopers_assault(usa)" cost 286 lvl 1 | soldiers usa_ranger_sgt, usa_ranger_carbine x2, usa_ranger_bar, usa_ranger_garand x5, usa_ranger_grenadier, usa_ranger_mg, usa_ranger_mgassist | tags infantry all inf_only 43 44 45 | units/usa/squads_43-45.set:40
{"stormtroopers_assault(usa)" "Ranger Assault Squad"}
; [new] card "stormtroopers_heavy(usa)" cost 356 lvl 1 | soldiers usa_ranger_sgt, usa_ranger_springfield x2, usa_ranger_bar x2, usa_ranger_bazooka x2, usa_ranger_garand x2, usa_ranger_grenadier, usa_ranger_springfield2, usa_ranger_sniper | tags infantry all inf_only 43 44 45 | units/usa/squads_43-45.set:41
{"stormtroopers_heavy(usa)" "Ranger Heavy Squad"}
; [new] card "devils_brigade(usa)" cost 261 lvl 10 | soldiers usa_devil_brigade_sl, usa_devil_brigade_demo x3, usa_devil_brigade_radio, usa_devil_brigade_grenadier x2, usa_devil_brigade_mg, usa_devil_brigade_rifle x4 | tags infantry all inf_only 42 43 44 | units/usa/squads_43-45.set:45
{"devils_brigade(usa)" "Devil's Brigade Squad"}
; -- group soldier_3 --
; [new] card "vehic_supporter(usa)" cost 25 lvl 1 | soldiers vehicle_supporter_single x2 | tags infantry all inf_only 39 40 41 42 43 44 45 | units/usa/squads_43-45.set:63
{"vehic_supporter(usa)" "Support Crew"}
; [new] card "elite_tankmans(usa)" cost 100 lvl 1 | soldiers usa_vet_tankman2_single | tags infantry all inf_only tankmans 39 40 41 42 43 44 45 | units/usa/squads_43-45.set:67
{"elite_tankmans(usa)" "Veteran Tank Crew"}
; -- case standardized: moved here from the vanilla part (a lngsplit re-split puts these in buy-list order) --
; [changed] card "tankmans(usa)" cost 70 lvl 1 | soldiers usa_tankman2_single, usa_tankman_single x4 | tags infantry all inf_only tankmans 39 40 41 42 43 44 45 | units/usa/squads_43-45.set:65
{"tankmans(usa)" "Tank Crew"}
; [changed] card "ap_miners(usa)" cost 100 lvl 20 | soldiers usa_ap_miner x4 | tags infantry all inf_only engineers mines 39 40 41 42 43 44 45 | units/usa/squads_43-45.set:55
{"ap_miners(usa)" "Combat Engineers (AP Mines)"}
; [changed] card "at_miners(usa)" cost 150 lvl 25 | soldiers usa_at_miner x4 | tags infantry all inf_only engineers mines 39 40 41 42 43 44 45 | units/usa/squads_43-45.set:57
{"at_miners(usa)" "Combat Engineers (AT Mines)"}
; [changed] card "sappers(usa)" cost 70 lvl 1 | soldiers usa_saper x2 | tags infantry all inf_only engineers 39 40 41 42 43 44 45 | units/usa/squads_43-45.set:59
{"sappers(usa)" "Mine Disposal Experts"}

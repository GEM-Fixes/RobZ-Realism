; info.lng mod part: info/squad/* keys of infantry cards, side ger2, button squad2 "Specialized soldiers"
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- group soldier_1 --
; [new] card "riflemans2(ger2)" cost 16 lvl 1 | soldiers ost_rifle_single | tags infantry all 44 45 inf_only single | units/ger2/squads.set:37
; carddesc v1 7491810c 2026-12-10
{"riflemans2(ger2)" "Men 1 | Skill 5, start rank 2\n Rifles: Karabiner 98k [Veteran]\n Grenades: M24 grenade x2, M24x5 bundle grenade 25%\n Tools: Shovel and bags, Small shovel\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- group soldier_2 --
; [new] card "smgs2(ger2)" cost 16 lvl 1 | soldiers ost_smg | tags infantry all 44 45 inf_only single | units/ger2/squads.set:39
; carddesc v1 088d8f5a 2026-12-10
{"smgs2(ger2)" "Men 1 | Skill 5, start rank 2\n SMGs: MP 40 | AT: Panzerfaust 30 25%\n Grenades: M24 grenade x2, M24x5 bundle grenade 25%\n Tools: Small shovel | Builds: shovel scrape"}
; -- group soldier_3 --
; [new] card "tankmans(ger2)" cost 125 lvl 1 | soldiers ost_tankman2, ost_tankman x4 | tags infantry all 44 45 inf_only tankmans | units/ger2/squads.set:41
; carddesc v1 94413d46 2026-12-10
{"tankmans(ger2)" "Men 5 | Skill 4\n SMGs: MP 40 | Tools: Small shovel x5\n Builds: shovel scrape"}
; -- group soldier_4 --
; [new] card "at_rifles(ger2)" cost 104 lvl 1 | soldiers ost_at_rifle, ost_at_rifleassist | tags infantry all 44 45 inf_only | units/ger2/squads.set:43
; carddesc v1 5aa07406 2026-12-11
{"at_rifles(ger2)" "Men 2 | Skill 5\n SMGs: MP 40 | AT: PzB 39, Hafthohlladung AT grenade x2\n Grenades: M24 grenade x2 | Smoke: 1\n Tools: Small shovel x2 | Builds: shovel scrape"}
; -- group soldier_5 --
; [new] card "bazookers(ger2)" cost 78 lvl 1 | soldiers ost_panzerfaust x2 | tags infantry all 44 45 inf_only | units/ger2/squads.set:46
; carddesc v1 877ed744 2026-12-10
{"bazookers(ger2)" "Men 2 | Skill 4\n Rifles: Karabiner 98k x2\n AT: Panzerfaust 60 x4, Hafthohlladung AT grenade x2\n Grenades: M24 grenade x4 | Smoke: 2\n Tools: Small shovel x2 | Builds: shovel scrape"}
; -- group soldier_8 --
; [new] card "flamers(ger2)" cost 81 lvl 3 | soldiers ost_flamer, ost_flamerassist | tags infantry all 44 45 flamer inf_only | units/ger2/squads.set:57
; carddesc v1 5c465637 2026-12-10
{"flamers(ger2)" "Men 2 | Skill 4\n SMGs: MP 40 | Flame: Flammenwerfer 35\n Grenades: M24 grenade x2, M24x5 bundle grenade | Smoke: 1\n Tools: Small shovel x2 | Builds: shovel scrape"}
; -- group soldier_9 --
; [new] card "snipers(ger2)" cost 109 lvl 8 | soldiers ost_sniper | tags infantry all 44 45 sniper_only inf_only | units/ger2/squads.set:59
; carddesc v1 67dd1145 2026-12-10
{"snipers(ger2)" "Men 1 | Skill 7\n Snipers: Karabiner 98k w/ ZF-39 Scope [Veteran]\n Tools: Camouflage kit x3, Small shovel\n Builds: camouflage, shovel scrape"}
; -- group soldier_10 --
; [new] card "officers(ger2)" cost 0 lvl 1 | soldiers ost_officer x4 | tags infantry all officer inf_only 39 40 41 42 43 44 45 | units/ger2/squads.set:61
; carddesc v1 6f947416 2026-12-10
{"officers(ger2)" "Men 4 | Skill 5\n Arms: Luger P08 x4 | Tools: Small shovel x4\n Builds: shovel scrape | Special: Binocular x4"}
; ==== 2026-12-26 owner: "Do the buy menus and their parts", "Add the sp buy cards to the other years": cards of the 1941 to 1945 buy menus ====
; -- group squad_1 --
; [new] card "home_guards_sb(ger2)" cost 62 lvl 1 | soldiers ost_recon_sl, ost_recon_pzfst, ost_recon_mg | tags frontline_cp infantry ger2 inf_only y45 | units/ger2/squads.set:134
; carddesc v1 45dc242e 2026-12-26
{"home_guards_sb(ger2)" "Men 3 | Skill 3 (leader 4)\n Rifles: Karabiner 98k | SMGs: MP 40\n MGs: MG 42 | Arms: Walther P38\n AT: Panzerfaust 100 25% | Grenades: M24 grenade x4\n Smoke: 2 | Tools: Small shovel x3, MG barrel case\n Builds: shovel scrape"}
; [new] card "home_guards2_sb(ger2)" cost 132 lvl 1 | soldiers ost_recon_sl_stg, ost_recon_sa, ost_recon_pzfst, ost_recon_rifle, ost_recon_mg x2 | tags frontline_cp infantry ger2 inf_only y45 | units/ger2/squads.set:137
; carddesc v1 82272c06 2026-12-26
{"home_guards2_sb(ger2)" "Men 6 | Skill 3 (leader 4)\n Rifles: G43, Karabiner 98k x2 | SMGs: StG 44\n MGs: MG 42 x2\n AT: Panzerfaust 60 25%, Panzerfaust 100 25%, Panzerfaust 30 25%\n Grenades: M24 grenade x8, M24x5 bundle grenade 25%\n Smoke: 2 | Tools: Small shovel x6, MG barrel case x2\n Builds: shovel scrape"}
; [new] card "home_guards_44(ger2)" cost 62 lvl 1 | soldiers ost_recon_sl, ost_recon_pf60, ost_recon_mg | tags frontline_cp infantry ger2 inf_only y44 | units/ger2/squads.set:140
; carddesc v1 92bbc5d7 2026-12-26
{"home_guards_44(ger2)" "Men 3 | Skill 3 (leader 4)\n Rifles: Karabiner 98k | SMGs: MP 40\n MGs: MG 42 | Arms: Walther P38\n AT: Panzerfaust 60 25% | Grenades: M24 grenade x4\n Smoke: 2 | Tools: Small shovel x3, MG barrel case\n Builds: shovel scrape"}
; [new] card "home_guards2_44(ger2)" cost 131 lvl 1 | soldiers ost_recon_sl_stg, ost_recon_sa, ost_recon_pf60, ost_recon_rifle, ost_recon_mg x2 | tags frontline_cp infantry ger2 inf_only y44 | units/ger2/squads.set:143
; carddesc v1 c02b9cd1 2026-12-26
{"home_guards2_44(ger2)" "Men 6 | Skill 3 (leader 4)\n Rifles: G43, Karabiner 98k x2 | SMGs: StG 44\n MGs: MG 42 x2 | AT: Panzerfaust 60 ~1, Panzerfaust 30 25%\n Grenades: M24 grenade x8, M24x5 bundle grenade 25%\n Smoke: 2 | Tools: Small shovel x6, MG barrel case x2\n Builds: shovel scrape"}
; -- group soldier_5 --
; [new] card "volkssturm_anti_tank_team(ger2)" cost 43 lvl 1 | soldiers ost_volks_2pf30 x5 | tags frontline_cp infantry ger2 inf_only y44 y45 | units/ger2/squads.set:157
; carddesc v1 e07a2e0e 2026-12-26
{"volkssturm_anti_tank_team(ger2)" "Men 5 | Skill 1\n Rifles: Karabiner 98k x5 | AT: Panzerfaust 30 x10\n Tools: Small shovel x5 | Builds: shovel scrape"}
; -- group soldier_55 --
; [new] card "panzerschreck_half(ger2)" cost 291 lvl 1 | soldiers ost_rifle_single, ost_panzershreck x3, ost_panzershreckassist x3 | tags frontline_cp infantry ger2 inf_only y44 y45 | units/ger2/squads.set:162
; carddesc v1 99222a46 2026-12-26
{"panzerschreck_half(ger2)" "Men 7 | Skill 5\n Rifles: Karabiner 98k [Veteran], Karabiner 98k x3\n AT: RPzB 54 'Panzerschreck' x3 (21 rockets), Hafthohlladung AT grenade x6\n Grenades: M24 grenade x8, M24x5 bundle grenade 25%\n Smoke: 3 | Tools: Shovel and bags, Small shovel x7\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- group soldier_5 --
; [new] card "stormtroopers2_44(ger2)" cost 43 lvl 14 | soldiers ost_pz_g43_pf60, ost_pz_k98_pf60 | tags frontline_cp infantry ger2 inf_only y44 | units/ger2/squads.set:168
; carddesc v1 2da0da09 2026-12-26
{"stormtroopers2_44(ger2)" "Men 2 | Skill 8, start rank 2\n Rifles: G43, Karabiner 98k [Veteran]\n AT: Panzerfaust 60 x4 | Grenades: M24 grenade x4\n Tools: Small shovel x2 | Builds: shovel scrape"}
; -- group soldier_rifle_grenadier_team --
; [new] card "rifle_grenadier_team(ger2)" cost 90 lvl 1 | soldiers ost_rifle_grenadier x3 | tags frontline_cp infantry ger2 inf_only y44 y45 | units/ger2/squads.set:179
; carddesc v1 b2b938bd 2026-12-26
{"rifle_grenadier_team(ger2)" "Men 3 | Skill 5, start rank 2\n Rifles: Karabiner 98k x3, Karabiner 98k Gewehrgranatgerat x3\n AT: Gew.Pz.Gr.40 Gross x3 | Grenades: Gew.Spr.Gr. x21\n Tools: Shovel and bags x3, Small shovel x3\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- group squad_8 --
; [new] card "ap_miners_sb(ger2)" cost 150 lvl 11 | soldiers ost_ap_miner x4 | tags frontline_cp infantry ger2 inf_only engineers mines y44 y45 | units/ger2/squads.set:185
; carddesc v1 99c709d5 2026-12-26
{"ap_miners_sb(ger2)" "Men 4 | Skill 4\n SMGs: MP 40 x4 | AT: Hafthohlladung AT grenade x4\n Mines: S-mine (AP) x80\n Tools: Barbed wire x4, Small shovel x4\n Builds: shovel scrape"}
; -- group squad_9 --
; [new] card "at_miners_sb(ger2)" cost 200 lvl 14 | soldiers ost_at_miner x4 | tags frontline_cp infantry ger2 inf_only engineers mines y44 y45 | units/ger2/squads.set:188
; carddesc v1 c424f457 2026-12-26
{"at_miners_sb(ger2)" "Men 4 | Skill 4\n SMGs: MP 40 x4\n AT: AT mine x28, Hafthohlladung AT grenade x4\n Tools: Hedgehog x4, Small shovel x4\n Builds: shovel scrape"}
; -- group squad_10 --
; [new] card "sappers_sb(ger2)" cost 105 lvl 1 | soldiers ost_saper x2 | tags frontline_cp infantry ger2 inf_only engineers y44 y45 | units/ger2/squads.set:191
; carddesc v1 940518ac 2026-12-26
{"sappers_sb(ger2)" "Men 2 | Skill 4\n SMGs: MP 40 x2\n AT: Geballte Ladung 3kg x4, Hafthohlladung AT grenade x2\n Mines: Mine Detector x2\n Tools: Trench shovel x2, Small shovel x2\n Builds: big foxhole, long trench, shovel scrape"}

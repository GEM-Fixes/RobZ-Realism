; Trench Engineers for AS64's own trenches: a team of two beside each "Mine Disposal Experts", 100 MP, with 1 trench shovel and 8 Shovel and
; bags per man, no mine detector and no explosives; one card per year in which that team differs. Read only by an AS64 that has the trenches
; (robz_capture_weight.inc). The last four lines: the Royal Engineers' special points
; cards, 2 points, with men who dig, and the Guards' Sapper Squad, whose first four riflemen dig.

{"mp/eng/fw3_saper3_smle" {tags "level_236 eng soldier"} {cp 0.58} {score 13.5} {basic} {breed} {cw 0.58}}
{"mp/eng/fw3_saper3" {tags "saper eng mine infantry man"} {cp 0.58} {score 13.5} {basic} {breed} {cw 0.58}}
{"mp/eng/fw3_saper2_smle" {tags "level_236 eng soldier"} {cp 0.58} {score 13.5} {basic} {breed} {cw 0.58}}
{"mp/eng/fw3_saper2" {tags "saper eng mine infantry man"} {cp 0.58} {score 13.5} {basic} {breed} {cw 0.58}}
{"mp/eng/fw3_eng_saper2" {tags "level_236 eng soldier"} {cp 0.58} {score 13.5} {basic} {breed} {cw 0.58}}
{"mp/axis_minor/fw3_axm_hun_sapper" {tags "level_779 axis_minor soldier"} {cp 0.58} {score 15.5} {basic} {breed} {cw 0.58}}
{"mp/axis_minor/fw3_axm_rom_minedisposal" {tags "level_230 axis_minor soldier"} {cp 0.58} {score 14.5} {basic} {breed} {cw 0.58}}
{"mp/axis_minor/fw3_axm_rom_sapper41" {tags "level_784 axis_minor soldier"} {cp 0.58} {score 11.5} {basic} {breed} {cw 0.58}}
{"mp/eng/fw3_eng_saper" {tags "level_236 eng soldier"} {cp 0.58} {score 13.5} {basic} {breed} {cw 0.58}}
{"mp/eng/fw3_saper_smle" {tags "level_236 eng soldier"} {cp 0.58} {score 13.5} {basic} {breed} {cw 0.58}}
{"mp/ger/fw3_ger_saper" {tags "level_237 ger soldier"} {cp 1.01} {score 14.7} {basic} {breed} {cw 1.01}}
{"mp/ger/fw3_saper" {tags "saper ger mine infantry man"} {cp 1.01} {score 14.7} {basic} {breed} {cw 1.01}}
{"mp/ger/fw3_saper_41" {tags "level_754 ger soldier"} {cp 0.99} {score 14.6} {basic} {breed} {cw 0.99}}
{"mp/ger2/fw3_ost_saper" {tags "level_237 ger2 soldier"} {cp 1.01} {score 14.7} {basic} {breed} {cw 1.01}}
{"mp/ger_ss/fw3_saper" {tags "saper ger_ss mine infantry man"} {cp 1.01} {score 14.7} {basic} {breed} {cw 1.01}}
{"mp/ger_ss/fw3_saper_41" {tags "level_754 ger_ss soldier"} {cp 0.99} {score 14.6} {basic} {breed} {cw 0.99}}
{"mp/ger_ss/fw3_ss_saper" {tags "level_237 ger_ss soldier"} {cp 1.01} {score 14.7} {basic} {breed} {cw 1.01}}
{"mp/jap/fw3_eng_det38" {tags "level_234 jap soldier"} {cp 0.4} {score 10.5} {basic} {breed} {cw 0.4}}
{"mp/jap/fw3_jap_saper" {tags "level_234 jap soldier"} {cp 0.4} {score 10.5} {basic} {breed} {cw 0.4}}
{"mp/rus/fw3_rus_saper" {tags "level_238 rus soldier"} {cp 0.4} {score 11.5} {basic} {breed} {cw 0.4}}
{"mp/rus/fw3_saper" {tags "saper rus mine infantry man"} {cp 0.4} {score 11.5} {basic} {breed} {cw 0.4}}
{"mp/rus/fw3_saper_rifle_41" {tags "level_234 rus soldier"} {cp 0.4} {score 10.5} {basic} {breed} {cw 0.4}}
{"mp/usa/fw3_saper_m1" {tags "level_787 usa soldier"} {cp 0.68} {score 15.5} {basic} {breed} {cw 0.68}}
{"mp/usa/fw3_usa_saper" {tags "level_230 usa soldier"} {cp 0.58} {score 14.5} {basic} {breed} {cw 0.58}}
{"mp/rus_guard/fw3_guard_sapper_rifle1" {tags "level_4 rus_guard soldier"} {cp 0.6} {score 9.0} {basic} {breed} {cw 0.6}}
{"mp/rus_guard/fw3_guard_sapper_rifle2" {tags "level_4 rus_guard soldier"} {cp 0.6} {score 9.0} {basic} {breed} {cw 0.6}}
{"mp/rus_guard/fw3_guard_sapper_rifle3" {tags "level_4 rus_guard soldier"} {cp 0.6} {score 9.0} {basic} {breed} {cw 0.6}}
{"mp/rus_guard/fw3_guard_sapper_rifle4" {tags "level_4 rus_guard soldier"} {cp 0.6} {score 9.0} {basic} {breed} {cw 0.6}}

{"fw3_diggers(axis_minor)" {charge 0} {content "mp/axis_minor/fw3_axm_rom_minedisposal:2"} {tags "frontline_cp infantry axis_minor inf_only engineers sf"} {group "squad_15"} {button "squad1"} {level 1} {cost 100} {fore 0.0}}
{"fw3_diggers(eng)" {charge 0} {content "mp/eng/fw3_eng_saper:2"} {tags "frontline_cp infantry eng inf_only engineers sf"} {group "squad_9"} {button "squad1"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers(ger)" {charge 0} {content "mp/ger/fw3_ger_saper:2"} {tags "frontline_cp infantry ger inf_only engineers sf"} {group "squad_9"} {button "squad1"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers(ger2)" {charge 0} {content "mp/ger2/fw3_ost_saper:2"} {tags "frontline_cp infantry ger2 inf_only engineers sf"} {group "squad_10"} {button "squad1"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers(ger_ss)" {charge 0} {content "mp/ger_ss/fw3_ss_saper:2"} {tags "frontline_cp infantry ger_ss inf_only engineers sf"} {group "squad_9"} {button "squad1"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers(jap)" {charge 0} {content "mp/jap/fw3_jap_saper:2"} {tags "frontline_cp infantry jap inf_only engineers sf"} {group "squad_9"} {button "squad1"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers(rus)" {charge 0} {content "mp/rus/fw3_rus_saper:2"} {tags "frontline_cp infantry rus inf_only engineers sf"} {group "squad_9"} {button "squad1"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers(usa)" {charge 0} {content "mp/usa/fw3_usa_saper:2"} {tags "frontline_cp infantry usa inf_only engineers sf"} {group "squad_9"} {button "squad1"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_41(axis_minor)" {charge 0} {content "mp/axis_minor/fw3_axm_rom_sapper41:2"} {tags "frontline_cp infantry axis_minor inf_only engineers 41 42"} {group "squad_15"} {button "squad2"} {level 1} {cost 100} {fore 0.0}}
{"fw3_diggers_41(eng)" {charge 0} {content "mp/eng/fw3_saper_smle:2"} {tags "frontline_cp infantry eng inf_only engineers 41"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_41(ger)" {charge 0} {content "mp/ger/fw3_saper_41:2"} {tags "frontline_cp infantry ger inf_only engineers 41"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_41(ger_ss)" {charge 0} {content "mp/ger_ss/fw3_saper_41:2"} {tags "frontline_cp infantry ger_ss inf_only engineers 41"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_41(jap)" {charge 0} {content "mp/jap/fw3_eng_det38:2"} {tags "frontline_cp infantry jap inf_only engineers 41 42 43 y44 y45"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_41(rus)" {charge 0} {content "mp/rus/fw3_saper_rifle_41:2"} {tags "frontline_cp infantry rus inf_only engineers 41"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_42(eng)" {charge 0} {content "mp/eng/fw3_eng_saper:2"} {tags "frontline_cp infantry eng inf_only engineers 42 43 y44 y45"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_42(ger)" {charge 0} {content "mp/ger/fw3_saper:2"} {tags "frontline_cp infantry ger inf_only engineers 42 43"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_42(ger_ss)" {charge 0} {content "mp/ger_ss/fw3_saper:2"} {tags "frontline_cp infantry ger_ss inf_only engineers 42 43"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_42(rus)" {charge 0} {content "mp/rus/fw3_saper:1 mp/rus/fw3_saper_rifle_41:1"} {tags "frontline_cp infantry rus inf_only engineers 42"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_42(usa)" {charge 0} {content "mp/usa/fw3_saper_m1:2"} {tags "frontline_cp infantry usa inf_only engineers 42 43"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_43(axis_minor)" {charge 0} {content "mp/axis_minor/fw3_axm_rom_minedisposal:2"} {tags "frontline_cp infantry axis_minor inf_only engineers 43 y44"} {group "squad_15"} {button "squad2"} {level 1} {cost 100} {fore 0.0}}
{"fw3_diggers_43(rus)" {charge 0} {content "mp/rus/fw3_rus_saper:2"} {tags "frontline_cp infantry rus inf_only engineers 43 y44 y45"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_44(ger)" {charge 0} {content "mp/ger/fw3_ger_saper:2"} {tags "frontline_cp infantry ger inf_only engineers y44 y45"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_44(ger2)" {charge 0} {content "mp/ger2/fw3_ost_saper:2"} {tags "frontline_cp infantry ger2 inf_only engineers y44 y45"} {group "squad_10"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_44(ger_ss)" {charge 0} {content "mp/ger_ss/fw3_ss_saper:2"} {tags "frontline_cp infantry ger_ss inf_only engineers y44 y45"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_44(usa)" {charge 0} {content "mp/usa/fw3_usa_saper:2"} {tags "frontline_cp infantry usa inf_only engineers y44 y45"} {group "squad_9"} {button "squad2"} {level 1} {cost 100} {fore 0}}
{"fw3_diggers_45(axis_minor)" {charge 0} {content "mp/axis_minor/fw3_axm_hun_sapper:2"} {tags "frontline_cp infantry axis_minor inf_only engineers y45"} {group "squad_15"} {button "squad2"} {level 1} {cost 100} {fore 0.0}}
{"royal_engineers_41_hero(eng)" {content "dodge ( mp/eng/fw3_saper2_smle:3 mp/eng/fw3_saper3_smle:3 )"} {cost 2}}
{"royal_engineers_42_hero(eng)" {content "dodge ( mp/eng/fw3_saper2:3 mp/eng/fw3_saper3:3 )"} {cost 2}}
{"royal_engineers_hero(eng)" {content "dodge ( mp/eng/fw3_eng_saper2:6 )"} {cost 2}}
{"sapper_squad(rus_guard)" {content "mp/rus_guard/guard_sapper_sl mp/rus_guard/guard_sapper_smg mp/rus_guard/guard_sapper_smg2 mp/rus_guard/fw3_guard_sapper_rifle1 mp/rus_guard/fw3_guard_sapper_rifle2 mp/rus_guard/fw3_guard_sapper_rifle3 mp/rus_guard/fw3_guard_sapper_rifle4 mp/rus_guard/guard_sapper_rifle5"}}

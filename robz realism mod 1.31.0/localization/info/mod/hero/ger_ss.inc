; info.lng mod part: info/squad/* keys of cards under the hero button "Choose your special unit!", side ger_ss
; 2026-12-10 owner: "Break the year copies up", "Max pen at max of its gun range" - card split, and howitzer texts: range of the gun, pen of its direct-fire weapon; rewritten by tools/carddesc
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- button hero, group h0 --
; [new] card "veteran_sniper_hero(ger_ss)" cost 1 lvl 1 | soldiers ss_vet_sniper | tags all hero 41 42 43 44 45 sniper_h_ss | units/ger_ss/vehicles_44.set:161
; carddesc v1 67dd1145 2026-12-10
{"veteran_sniper_hero(ger_ss)" "Men 1 | Skill 7\n Snipers: Karabiner 98k w/ ZF-39 Scope [Veteran]\n Tools: Camouflage kit x3, Small shovel\n Builds: camouflage, shovel scrape"}
; -- button hero, group h3 --
; [new] card "mechanized_20mm_flak_38_hero(ger_ss)" cost 2 lvl 1 | soldiers ss_support x4 | vehicles sdkfz251_1, 2cm_flak38 | tags all hero 41 42 43 44 45 | units/ger_ss/vehicles_44.set:166
; carddesc v1 fd4eb9cd 2026-12-10
{"mechanized_20mm_flak_38_hero(ger_ss)" "Brings: 20mm FlaK 38 towed by SdKfz 251/1\n SdKfz 251/1: Armoured vehicle, light armour, crew 4, riders 8 | MGs: main MG 42 | tows guns, resupplies ammunition nearby | open top\n 20mm FlaK 38: AA gun | 20mm FlaK 38, range 160 m, pen 24 mm at 160 m (AP) | AP 90, APCR 60, HE 90 | needs a tow"}
; -- button hero, group h99 --
; [new] card "mechanized_veteran_panzergrenadiers_das_reich_hero(ger_ss)" cost 3 lvl 1 | soldiers dr_pzgren_sl, dr_pzgren_sl_asst, dr_pzgren_pzfst_stg, dr_pzgren_sa, dr_pzgren_pzfst60_sa, dr_pzgren_pzfst, dr_pzgren_rifle, dr_pzgren_mg x2, dr_pzgren_mg_asst x2 | vehicles np_sdkfz251_1_late | tags all hero 44 45 | units/ger_ss/vehicles_44.set:168
; carddesc v1 6ec8fcba 2026-12-10
{"mechanized_veteran_panzergrenadiers_das_reich_hero(ger_ss)" "Brings: SdKfz 251/1, 11 men\n Armoured vehicle, light armour\n MGs: main MG 34 x2\n Does: tows guns, resupplies ammunition nearby\n Notes: open top\n Men 11 | Skill 7 (leader 8, 2 men 5), start rank 3\n Weapons: Karabiner 98k [Veteran] x4, G43 x2, MG 42 w/ 250-round Belt x2\n AT: Panzerfaust 100 x2, Panzerfaust 60"}
; -- button hero, group h12 --
; [new] card "dual_lefh_18_howitzers_w_sdkfz_8s_hero(ger_ss)" cost 5 lvl 1 | soldiers ss_support x8 | vehicles np_sdkfz8 x2, lefh18 x2 | tags all hero artillery 39 40 41 42 43 44 45 | units/ger_ss/vehicles_44.set:170
; carddesc v1 b467a028 2026-12-10
{"dual_lefh_18_howitzers_w_sdkfz_8s_hero(ger_ss)" "Brings: 2 x 105mm leFH 18M towed by 2 x SdKfz 8\n SdKfz 8: Prime mover, unarmoured, crew 2, riders 6 | tows guns | open top\n 105mm leFH 18M: Medium field howitzer, crew 2 | 105mm L31, range 350 m, direct fire to 190 m, pen 115 mm at 190 m (HEAT) | HEAT 3, HE 8, Smoke 4 | needs a tow"}
; -- button hero, group h10 --
; [new] card "dual_hetzers_hero(ger_ss)" cost 7 lvl 1 | soldiers tankman2 x2, tankman x6 | vehicles hetzer x2 | tags all hero 44 45 | units/ger_ss/vehicles_44.set:172
; carddesc v1 dd99b351 2026-12-10
{"dual_hetzers_hero(ger_ss)" "Brings: 2 x Jagdpanzer 38(t) Hetzer\n Each: medium tank destroyer, heavy armour | Crew 4\n Gun: 75mm PaK 39 L/48 | range 200 m | pen 116 mm at 200 m (APCR)\n Rounds: AP 18, APCR 4, HEAT 5, HE 13\n MGs: roof MG 42\n Notes: no turret"}
; -- button hero, group h11 --
; [new] card "mechanized_75mm_pak_40_platoon_hero(ger_ss)" cost 8 lvl 1 | soldiers ss_support x12 | vehicles np_sdkfz8 x3, np_pak40 x3 | tags all hero 42 43 44 45 | units/ger_ss/vehicles_44.set:174
; carddesc v1 f5a3ce12 2026-12-10
{"mechanized_75mm_pak_40_platoon_hero(ger_ss)" "Brings: 3 x 75mm PaK 40 towed by 3 x SdKfz 8\n SdKfz 8: Prime mover, unarmoured, crew 2, riders 6 | tows guns | open top\n 75mm PaK 40: Heavy AT gun, crew 2 | 75mm PaK 40, range 200 m, pen 129 mm at 200 m (APCR) | AP 5, APCR 4, HEAT 5, HE 5 | needs a tow"}
; -- button hero, group h13 --
; [new] card "sturmpanzer_iv_stupa_early_hero(ger_ss)" cost 9 lvl 1 | soldiers tankman x3, tankman2 | vehicles brummbar_early | tags all hero 44 45 | units/ger_ss/vehicles_44.set:176 | copy of brummbar_early (with crew)
; carddesc v1 5021ec2c 2026-12-10
{"sturmpanzer_iv_stupa_early_hero(ger_ss)" "Brings: Sturmpanzer IV 'Stupa' (Early)\n Self-propelled gun, heavy armour | Crew 4 | Riders 4\n Gun: 150mm StuH 43 L/12 | range 190 m | pen 185 mm at 190 m (HEAT)\n Rounds: HEAT 4, HE 27, Smoke 6\n Notes: no turret, side skirts"}
; -- button hero, group h1232 --
; [new] card "17cm_kanone_counter_battery_gun_sdkfz_8_hero(ger_ss)" cost 10 lvl 1 | soldiers ss_support x4 | vehicles np_sdkfz8, 17cm_kanone | tags all hero artillery 44 45 | units/ger_ss/vehicles_44.set:178
; carddesc v1 3ed08797 2026-12-10
{"17cm_kanone_counter_battery_gun_sdkfz_8_hero(ger_ss)" "Brings: 17cm Kanone 18 towed by SdKfz 8\n SdKfz 8: Prime mover, unarmoured, crew 2, riders 6 | tows guns | open top\n 17cm Kanone 18: Heavy field howitzer, crew 2 | 17 cm Kanone 18, range 760 m | HE 3 | needs a tow"}
; -- button hero, group h8 --
; [new] card "sdkfz_251_1_wurfrahmen_40_stuka_zu_fuss_hero(ger_ss)" cost 16 lvl 1 | soldiers ss_support x3, tankman2 | vehicles np_sdkfz251_1w | tags all hero artillery rocket 41 42 43 44 45 | units/ger_ss/vehicles_44.set:180
; carddesc v1 38fa8113 2026-12-10
{"sdkfz_251_1_wurfrahmen_40_stuka_zu_fuss_hero(ger_ss)" "Brings: SdKfz 251/1 Wurfrahmen 40 'Stuka Zu Fuss'\n Rocket artillery, light armour | Crew 3\n Gun: 280/320mm Wurfrahmen 40 | range 230 m\n Rounds: HE 12, Incendiary 12\n MGs: main MG 34\n Does: tows guns\n Notes: open top"}
; -- button hero, group h14 --
; [new] card "tiger_ace_hero(ger_ss)" cost 16 lvl 1 | soldiers elite_tankman x4, elite_tankman2 | vehicles pz6e_ace | tags all hero 44 45 | units/ger_ss/vehicles_44.set:182 | copy of pz6e_ace (with crew)
; carddesc v1 273485fa 2026-12-10
{"tiger_ace_hero(ger_ss)" "Brings: PzKpfw VI Tiger Ausf. E 'Tiger Ace'\n Tank, heavy armour | Crew 5 | Riders 4\n Gun: 88mm KwK 36 | range 250 m | pen 143 mm at 250 m (APCR)\n Rounds: AP 40, APCR 6, HEAT 5, HE 40\n MGs: coaxial MG 34 (optic), hull MG 34 (optic), roof MG 42\n Notes: side skirts"}
; -- button hero, group h15 --
; [new] card "veteran_jagdpanzer_v_jagdpanther_hero(ger_ss)" cost 18 lvl 1 | soldiers vet_tankman x3, vet_tankman2 | vehicles jagdpanther_vet | tags all hero 44 45 | units/ger_ss/vehicles_44.set:184 | copy of jagdpanther_vet (with crew)
; carddesc v1 80f9d451 2026-12-10
{"veteran_jagdpanzer_v_jagdpanther_hero(ger_ss)" "Brings: Jagdpanzer V Jagdpanther [Veteran]\n Heavy tank destroyer, heavy armour | Crew 4 | Riders 4\n Gun: 88mm PaK 43 | range 250 m | pen 213 mm at 250 m (APCR)\n Rounds: AP 24, APCR 5, HEAT 5, HE 22\n MGs: hull MG 34 (optic)\n Notes: no turret, side skirts"}

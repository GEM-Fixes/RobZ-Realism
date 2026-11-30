# RobZ Realism 1.31.0: hero card names and hero squad price lines

What this file is: the rule by which every hero buy card was renamed after its English title, the full list old name -> new name, and the price commentary lines put above the squad-based hero cards with what each one is missing.

- Date: 2026-11-28
- Owner order: "rename all of the heros to their localization with a hero addendum. Update related files. Also you can apply the breed price commentary to squad based heros with a note if they are missing something. They are located under vehicles."
- State: done in the loose tree only. Not packed, not run in the game.
- Undo tags: heronames-20261128 (the rename), heroprice-20261128 (the price lines).

Sections:
1. The naming rule
2. What was changed
3. Every renamed card, by army (161)
4. Hero cards left as they are (10)
5. Price lines above squad-based hero cards (84 lines)
6. What the price lines say is missing (19 lines)
7. How to check and how to undo

## 1. The naming rule

New card name = `<title in lower case, words joined by _>_hero(<side>)`.

| step             | rule                                                                         | example                                                                       |
|------------------|------------------------------------------------------------------------------|-------------------------------------------------------------------------------|
| title            | the English text the game shows on the card                                  | "Tiger Ace"                                                                   |
| letters          | lower case, accents dropped, `&` becomes `and`                               | "Dual LeFH 18 howitzers w/ Sd.Kfz. 8s" -> `dual_lefh_18_howitzers_w_sdkfz_8s` |
| dots             | a dot between two digits becomes `_`, other dots and apostrophes are dropped | "Sd.Kfz. 251/16" -> `sdkfz_251_16`                                            |
| other signs      | every other run of signs or blanks becomes one `_`                           | "Stuka zu Fuss" -> `stuka_zu_fuss`                                            |
| ending           | `_hero` is added (my reading of "hero addendum": at the end, not in front)   | `tiger_ace_hero`                                                              |
| side             | the `(side)` part is kept, the macros add it                                 | `tiger_ace_hero(ger_ss)`                                                      |
| same title twice | the first card keeps the name, the next get `_2`, `_3` ... before `_hero`    | `banzai_hero(jap)`, `banzai_2_hero(jap)`                                      |
| no title         | the old name without a leading `hero_`, plus `_hero`                         | `m8drop_hero(usa)`                                                            |

A hero card is a card with `button(hero)`. A card named after an entity model is not renamed: the game finds its info text and its tech panel through that name (section 4).

## 2. What was changed

| what        | count           | where                                                                                                    |
|-------------|-----------------|----------------------------------------------------------------------------------------------------------|
| hero cards  | 171             | `set/multiplayer/units/**` (the vehicles files of each army)                                             |
| renamed     | 161             | of these 31 numbered (same title) and 2 without a title                                                  |
| left        | 10              | named after an entity model                                                                              |
| text keys   | 27 files        | `localization/desc/mod/hero/*.inc` (names) and `localization/info/mod/hero/*.inc` (info texts)           |
| pictures    | 591 files moved | `interface/scene/unit_icon/`: `<old name>_00..03.tga` -> `<new name>_00..03.tga`; none copied, none lost |
| price model | 1 line          | `price_model.inc`: the pattern of the Banzai chain is now `^banzai_([0-9]+_)?hero$`                      |
| comments    | 13 files        | card names inside comments (`_macros.inc`, `desc/mod/human/*.inc`, `desc/vanilla/entity.inc`)            |

No price, cooldown, content or text of a card was changed: only names. No bot file, game mode file or map names a hero card. The tools repo follows: `tools/cardrename` has the mode `--hero-names title`, `tools/pricecalc/rules/robz.rules.inc` has the new Banzai pattern.

Three unit files that nothing includes were renamed too so they do not keep stale names: `eng/vehicles_40.set`, `ger/vehicles_40.set`, `rus_guard/vehicles_43.set`.

## 3. Every renamed card, by army (161)

### USA (`usa`): 17 cards

| title on the card             | new card name                             | old card name              | note                            |
|-------------------------------|-------------------------------------------|----------------------------|---------------------------------|
| Red Ball Express              | `red_ball_express_hero(usa)`              | `hero_log(usa)`            |                                 |
| Heavy Rifle squad             | `heavy_rifle_squad_hero(usa)`             | `hero_usa_rifles(usa)`     |                                 |
| Marine Nightfighters          | `marine_nightfighters_hero(usa)`          | `hero_usa_m3_carbine(usa)` |                                 |
| Paradropped M8 Howitzer       | `paradropped_m8_howitzer_hero(usa)`       | `hero1(usa)`               |                                 |
| Paradropped M1 57mm AT Gun    | `paradropped_m1_57mm_at_gun_hero(usa)`    | `hero_m1_57mm_drop(usa)`   |                                 |
| M4A3R2 Croc                   | `m4a3r2_croc_hero(usa)`                   | `hero4(usa)`               |                                 |
| Support weapon platoon        | `support_weapon_platoon_hero(usa)`        | `hero10(usa)`              |                                 |
| Mechanized Marine Raiders     | `mechanized_marine_raiders_hero(usa)`     | `hero_raiders(usa)`        |                                 |
| Sherman Battlegroup           | `sherman_battlegroup_hero(usa)`           | `hero7(usa)`               |                                 |
| M4A3E8(76)W Fury              | `m4a3e8_76_w_fury_hero(usa)`              | `hero_fury_hero(usa)`      |                                 |
| Veteran M4A3E2(76)W Jumbo     | `veteran_m4a3e2_76_w_jumbo_hero(usa)`     | `hero8(usa)`               |                                 |
| Veteran 90mm GMC M36 Slugger  | `veteran_90mm_gmc_m36_slugger_hero(usa)`  | `hero_m36(usa)`            |                                 |
| Two M7 Priest artillery tanks | `two_m7_priest_artillery_tanks_hero(usa)` | `hero_m7_hero(usa)`        |                                 |
| Veteran M26 Pershing          | `veteran_m26_pershing_hero(usa)`          | `hero_pershing_hero(usa)`  |                                 |
| Super Pershing                | `super_pershing_hero(usa)`                | `hero9(usa)`               |                                 |
| One Veteran 155mm GMC M12     | `one_veteran_155mm_gmc_m12_hero(usa)`     | `hero_m12(usa)`            |                                 |
| (no title)                    | `m8drop_hero(usa)`                        | `m8drop`                   | no title, card is commented out |

### Commonwealth (`eng`): 18 cards

| title on the card                                     | new card name                                                   | old card name            | note                            |
|-------------------------------------------------------|-----------------------------------------------------------------|--------------------------|---------------------------------|
| Royal Engineers                                       | `royal_engineers_hero(eng)`                                     | `hero2(eng)`             |                                 |
| 9th Division Squad                                    | `9th_division_squad_hero(eng)`                                  | `hero3(eng)`             |                                 |
| Universal Carrier 'Wasp'                              | `universal_carrier_wasp_hero(eng)`                              | `hero_wasp(eng)`         |                                 |
| Staghound Mk III                                      | `staghound_mk_iii_hero(eng)`                                    | `hero_staghound_e1(eng)` |                                 |
| Cromwell Mk. VI                                       | `cromwell_mk_vi_hero(eng)`                                      | `heronew2(eng)`          |                                 |
| Churchill AVRE                                        | `churchill_avre_hero(eng)`                                      | `hero8(eng)`             |                                 |
| RAF Hawker Typhoon airstrike 'Forward Air Controller' | `raf_hawker_typhoon_airstrike_forward_air_controller_hero(eng)` | `hero_airstrike(eng)`    |                                 |
| Churchill Crocodile                                   | `churchill_crocodile_hero(eng)`                                 | `hero6(eng)`             |                                 |
| Paratrooper platoon                                   | `paratrooper_platoon_hero(eng)`                                 | `hero_eng_para(eng)`     |                                 |
| Royal Artillery                                       | `royal_artillery_hero(eng)`                                     | `hero7(eng)`             |                                 |
| Veteran M4A4 Firefly                                  | `veteran_m4a4_firefly_hero(eng)`                                | `hero_firefly(eng)`      |                                 |
| Three Heavy Infantry Tanks                            | `three_heavy_infantry_tanks_hero(eng)`                          | `hero_churchill(eng)`    |                                 |
| M4A4 Tulip                                            | `m4a4_tulip_hero(eng)`                                          | `heronew3(eng)`          |                                 |
| (no title)                                            | `25_lb_smoke_8x3_hero(eng)`                                     | `25_lb_smoke_8x3`        | no title, card is commented out |
| Canadian Scout Sniper                                 | `canadian_scout_sniper_hero(eng)`                               | `hero1(eng)`             |                                 |
| Black Watch                                           | `black_watch_hero(eng)`                                         | `heronew1(eng)`          |                                 |
| Royal Commandos                                       | `royal_commandos_hero(eng)`                                     | `hero4(eng)`             |                                 |
| Radio Operator                                        | `radio_operator_hero(eng)`                                      | `hero5(eng)`             |                                 |

### Soviet Union (`rus`): 13 cards

| title on the card                 | new card name                                | old card name              | note |
|-----------------------------------|----------------------------------------------|----------------------------|------|
| Veteran Sniper                    | `veteran_sniper_hero(rus)`                   | `hero3(rus)`               |      |
| PTR Anti Tank Detachment          | `ptr_anti_tank_detachment_hero(rus)`         | `hero_at_squad(rus)`       |      |
| Rifle Platoon                     | `rifle_platoon_hero(rus)`                    | `hero5(rus)`               |      |
| Stalin's Gamble                   | `stalins_gamble_hero(rus)`                   | `hero_stalins_gamble(rus)` |      |
| T-34-76 Platoon                   | `t_34_76_platoon_hero(rus)`                  | `hero_t34platoon(rus)`     |      |
| T-34-85                           | `t_34_85_hero(rus)`                          | `hero_t34(rus)`            |      |
| Stalin's Organ                    | `stalins_organ_hero(rus)`                    | `hero_orgel(rus)`          |      |
| BS-3 w/ T34M                      | `bs_3_w_t34m_hero(rus)`                      | `heronew2(rus)`            |      |
| Dual OT-34s w/ Tank Riders        | `dual_ot_34s_w_tank_riders_hero(rus)`        | `hero7(rus)`               |      |
| ISU-122                           | `isu_122_hero(rus)`                          | `hero_isu152(rus)`         |      |
| Dual D-1 152mm Artillery w/ T34Ms | `dual_d_1_152mm_artillery_w_t34ms_hero(rus)` | `hero_d1(rus)`             |      |
| Dual IS-1 Heavy Tanks             | `dual_is_1_heavy_tanks_hero(rus)`            | `hero_is1(rus)`            |      |
| Stalin's Sledgehammers            | `stalins_sledgehammers_hero(rus)`            | `hero9(rus)`               |      |

### Soviet Guards (`rus_guard`): 12 cards

| title on the card                  | new card name                                        | old card name                          | note |
|------------------------------------|------------------------------------------------------|----------------------------------------|------|
| Guards Recon squad                 | `guards_recon_squad_hero(rus_guard)`                 | `hero_guard_recon(rus_guard)`          |      |
| Lend Lease APC                     | `lend_lease_apc_hero(rus_guard)`                     | `hero_guard_lend_lease_apc(rus_guard)` |      |
| Guards Elite sniper team           | `guards_elite_sniper_team_hero(rus_guard)`           | `hero_guard1(rus_guard)`               |      |
| SG-43 MG platoon                   | `sg_43_mg_platoon_hero(rus_guard)`                   | `hero_guard_sg43(rus_guard)`           |      |
| Mechanized Guards squads           | `mechanized_guards_squads_hero(rus_guard)`           | `hero_guard_mech(rus_guard)`           |      |
| Lend-Lease M4A2(76W) Shermans      | `lend_lease_m4a2_76w_shermans_hero(rus_guard)`       | `hero_guard_m4_76(rus_guard)`          |      |
| Elite T-34-85                      | `elite_t_34_85_hero(rus_guard)`                      | `hero_guard_t34_3(rus_guard)`          |      |
| Defensive weapons platoon          | `defensive_weapons_platoon_hero(rus_guard)`          | `hero_guard_defensive(rus_guard)`      |      |
| Dual KV-85 unit                    | `dual_kv_85_unit_hero(rus_guard)`                    | `hero_guard_kv85(rus_guard)`           |      |
| Veteran 120mm PM-38 mortar platoon | `veteran_120mm_pm_38_mortar_platoon_hero(rus_guard)` | `hero_guard_pm38(rus_guard)`           |      |
| BM-31-12 heavy rocket artillery    | `bm_31_12_heavy_rocket_artillery_hero(rus_guard)`    | `hero_guard_bm31(rus_guard)`           |      |
| Elite IS-2                         | `elite_is_2_hero(rus_guard)`                         | `hero_guard_is2(rus_guard)`            |      |

### Germany (Heer, west) (`ger`): 17 cards

| title on the card            | new card name                            | old card name            | note |
|------------------------------|------------------------------------------|--------------------------|------|
| Veteran MG42 Lafette         | `veteran_mg42_lafette_hero(ger)`         | `hero_mg42(ger)`         |      |
| Goliath                      | `goliath_hero(ger)`                      | `hero3(ger)`             |      |
| Volksgrenadier Sturm platoon | `volksgrenadier_sturm_platoon_hero(ger)` | `hero_ger_volks(ger)`    |      |
| Marder III Ausf. M           | `marder_iii_ausf_m_hero(ger)`            | `heronew2(ger)`          |      |
| StuH 42                      | `stuh_42_hero(ger)`                      | `hero6(ger)`             |      |
| Dual PzKpfw IV.H             | `dual_pzkpfw_ivh_hero(ger)`              | `hero10(ger)`            |      |
| Two FlaK-18 Artillery guns   | `two_flak_18_artillery_guns_hero(ger)`   | `hero_flak18_hero(ger)`  |      |
| PaK 44 w/ Sd.Kfz. 8          | `pak_44_w_sdkfz_8_hero(ger)`             | `heronew3(ger)`          |      |
| Sturmkampfgruppe             | `sturmkampfgruppe_hero(ger)`             | `hero7(ger)`             |      |
| Veteran Tiger                | `veteran_tiger_hero(ger)`                | `hero8(ger)`             |      |
| Veteran Panther              | `veteran_panther_hero(ger)`              | `hero_panther_hero(ger)` |      |
| Sturmtiger                   | `sturmtiger_hero(ger)`                   | `hero9(ger)`             |      |
| Tiger II Ace                 | `tiger_ii_ace_hero(ger)`                 | `hero_tiger2_ace(ger)`   |      |
| Panzerfaust Squad            | `panzerfaust_squad_hero(ger)`            | `heronew1(ger)`          |      |
| Brandenburger                | `brandenburger_hero(ger)`                | `hero2(ger)`             |      |
| fallschirmjäger              | `fallschirmjager_hero(ger)`              | `hero4(ger)`             |      |
| Radio Operator               | `radio_operator_hero(ger)`               | `hero5(ger)`             |      |

### Germany (Heer, east) (`ger2`): 14 cards

| title on the card                               | new card name                                           | old card name                  | note |
|-------------------------------------------------|---------------------------------------------------------|--------------------------------|------|
| Panzerschreck Squad                             | `panzerschreck_squad_hero(ger2)`                        | `hero2_ost(ger2)`              |      |
| 88mm Raketenwerfer 43                           | `88mm_raketenwerfer_43_hero(ger2)`                      | `hero_ost_raketenwerfer(ger2)` |      |
| Strafbataillon                                  | `strafbataillon_hero(ger2)`                             | `hero4_ost(ger2)`              |      |
| Veteran Officer                                 | `veteran_officer_hero(ger2)`                            | `hero1_ost(ger2)`              |      |
| Radio Operator                                  | `radio_operator_hero(ger2)`                             | `hero7_ost(ger2)`              |      |
| Stosstrupp                                      | `stosstrupp_hero(ger2)`                                 | `hero5_ost(ger2)`              |      |
| SdKfz 234/3                                     | `sdkfz_234_3_hero(ger2)`                                | `hero3_ost(ger2)`              |      |
| SdKfz 234/4                                     | `sdkfz_234_4_hero(ger2)`                                | `hero6_ost(ger2)`              |      |
| Beutepanzer T-34/85                             | `beutepanzer_t_34_85_hero(ger2)`                        | `hero8_ost(ger2)`              |      |
| StuG III Ausf. G Ace                            | `stug_iii_ausf_g_ace_hero(ger2)`                        | `hero_ost_stug(ger2)`          |      |
| SdKfz 8 Flak 37                                 | `sdkfz_8_flak_37_hero(ger2)`                            | `hero10_ost(ger2)`             |      |
| Sturmpanzer IV 'Brummbär' Late production       | `sturmpanzer_iv_brummbar_late_production_hero(ger2)`    | `hero11_ost(ger2)`             |      |
| Schweres Wurfgerät 41                           | `schweres_wurfgerat_41_hero(ger2)`                      | `hero9_ost(ger2)`              |      |
| Panzerjäger Tiger Ausf. B 'Jagdtiger' [Veteran] | `panzerjager_tiger_ausf_b_jagdtiger_veteran_hero(ger2)` | `hero12_ost(ger2)`             |      |

### Waffen-SS (`ger_ss`): 14 cards

| title on the card                               | new card name                                                | old card name                 | note |
|-------------------------------------------------|--------------------------------------------------------------|-------------------------------|------|
| Veteran sniper                                  | `veteran_sniper_hero(ger_ss)`                                | `hero_ss_sniper(ger_ss)`      |      |
| SS-Grenadiers with Grosse Panzergranate 61      | `ss_grenadiers_with_grosse_panzergranate_61_hero(ger_ss)`    | `hero_ss_grenadier(ger_ss)`   |      |
| SdKfz 251/16 flammpanzerwagen                   | `sdkfz_251_16_flammpanzerwagen_hero(ger_ss)`                 | `hero_ss_sdkfz251_16(ger_ss)` |      |
| Mechanized 20mm FlaK 38                         | `mechanized_20mm_flak_38_hero(ger_ss)`                       | `hero_ss_2cmflak(ger_ss)`     |      |
| Mechanized Veteran Panzergrenadiers 'Das Reich' | `mechanized_veteran_panzergrenadiers_das_reich_hero(ger_ss)` | `hero_ss_das_reich(ger_ss)`   |      |
| Dual LeFH 18 howitzers w/ Sd.Kfz. 8s            | `dual_lefh_18_howitzers_w_sdkfz_8s_hero(ger_ss)`             | `hero_ss_lefh18(ger_ss)`      |      |
| Dual Hetzers                                    | `dual_hetzers_hero(ger_ss)`                                  | `hero_ss_hetzers(ger_ss)`     |      |
| Mechanized 75mm PaK 40 platoon                  | `mechanized_75mm_pak_40_platoon_hero(ger_ss)`                | `hero_ss_pak40(ger_ss)`       |      |
| Sturmpanzer IV 'Stupa' (early)                  | `sturmpanzer_iv_stupa_early_hero(ger_ss)`                    | `hero_ss_brummbar(ger_ss)`    |      |
| 17cm Kanone Counter Battery Gun Sd.Kfz. 8       | `17cm_kanone_counter_battery_gun_sdkfz_8_hero(ger_ss)`       | `hero_ss_17cm_kanone(ger_ss)` |      |
| SdKfz 251/1 Wurfrahmen 40 'stuka zu fuss'       | `sdkfz_251_1_wurfrahmen_40_stuka_zu_fuss_hero(ger_ss)`       | `hero_ss_stuka(ger_ss)`       |      |
| Tiger Ace                                       | `tiger_ace_hero(ger_ss)`                                     | `hero_tiger_ace(ger_ss)`      |      |
| Panther Ace                                     | `panther_ace_hero(ger_ss)`                                   | `hero_ss_panther_ace(ger_ss)` |      |
| Veteran Jagdpanzer V Jagdpanther                | `veteran_jagdpanzer_v_jagdpanther_hero(ger_ss)`              | `hero_ss_jagdpanther(ger_ss)` |      |

### Japan (`jap`): 47 cards

| title on the card                 | new card name                                 | old card name              | note                 |
|-----------------------------------|-----------------------------------------------|----------------------------|----------------------|
| AT-Riflegrenade Squad             | `at_riflegrenade_squad_hero(jap)`             | `hero1(jap)`               |                      |
| Kamikaze!                         | `kamikaze_hero(jap)`                          | `hero2(jap)`               |                      |
| Banzai                            | `banzai_hero(jap)`                            | `hero_banzai_1(jap)`       | same title, numbered |
| Banzai                            | `banzai_2_hero(jap)`                          | `hero_banzai_2(jap)`       | same title, numbered |
| Banzai                            | `banzai_3_hero(jap)`                          | `hero_banzai_3(jap)`       | same title, numbered |
| Banzai                            | `banzai_4_hero(jap)`                          | `hero_banzai_4(jap)`       | same title, numbered |
| Banzai                            | `banzai_5_hero(jap)`                          | `hero_banzai_5(jap)`       | same title, numbered |
| Banzai                            | `banzai_6_hero(jap)`                          | `hero_banzai_6(jap)`       | same title, numbered |
| Banzai                            | `banzai_7_hero(jap)`                          | `hero_banzai_7(jap)`       | same title, numbered |
| Banzai                            | `banzai_8_hero(jap)`                          | `hero_banzai_8(jap)`       | same title, numbered |
| Banzai                            | `banzai_9_hero(jap)`                          | `hero_banzai_9(jap)`       | same title, numbered |
| Banzai                            | `banzai_10_hero(jap)`                         | `hero_banzai_10(jap)`      | same title, numbered |
| Banzai                            | `banzai_11_hero(jap)`                         | `hero_banzai_11(jap)`      | same title, numbered |
| Banzai                            | `banzai_12_hero(jap)`                         | `hero_banzai_12(jap)`      | same title, numbered |
| Banzai                            | `banzai_13_hero(jap)`                         | `hero_banzai_13(jap)`      | same title, numbered |
| Banzai                            | `banzai_14_hero(jap)`                         | `hero_banzai_14(jap)`      | same title, numbered |
| Banzai                            | `banzai_15_hero(jap)`                         | `hero_banzai_15(jap)`      | same title, numbered |
| Banzai                            | `banzai_16_hero(jap)`                         | `hero_banzai_16(jap)`      | same title, numbered |
| Banzai                            | `banzai_17_hero(jap)`                         | `hero_banzai_17(jap)`      | same title, numbered |
| Banzai                            | `banzai_18_hero(jap)`                         | `hero_banzai_18(jap)`      | same title, numbered |
| Banzai                            | `banzai_19_hero(jap)`                         | `hero_banzai_19(jap)`      | same title, numbered |
| Banzai                            | `banzai_20_hero(jap)`                         | `hero_banzai_20(jap)`      | same title, numbered |
| Banzai                            | `banzai_21_hero(jap)`                         | `hero_banzai_21(jap)`      | same title, numbered |
| Banzai                            | `banzai_22_hero(jap)`                         | `hero_banzai_22(jap)`      | same title, numbered |
| Banzai                            | `banzai_23_hero(jap)`                         | `hero_banzai_23(jap)`      | same title, numbered |
| Banzai                            | `banzai_24_hero(jap)`                         | `hero_banzai_24(jap)`      | same title, numbered |
| Banzai                            | `banzai_25_hero(jap)`                         | `hero_banzai_25(jap)`      | same title, numbered |
| Banzai                            | `banzai_26_hero(jap)`                         | `hero_banzai_26(jap)`      | same title, numbered |
| Banzai                            | `banzai_27_hero(jap)`                         | `hero_banzai_27(jap)`      | same title, numbered |
| Banzai                            | `banzai_28_hero(jap)`                         | `hero_banzai_28(jap)`      | same title, numbered |
| Banzai                            | `banzai_29_hero(jap)`                         | `hero_banzai_29(jap)`      | same title, numbered |
| Banzai                            | `banzai_30_hero(jap)`                         | `hero_banzai_30(jap)`      | same title, numbered |
| Banzai                            | `banzai_31_hero(jap)`                         | `hero_banzai_31(jap)`      | same title, numbered |
| Otsu-gata Koho                    | `otsu_gata_koho_hero(jap)`                    | `hero_otsu-gata_koho(jap)` |                      |
| Ki-gata Koho                      | `ki_gata_koho_hero(jap)`                      | `hero_ki-gata_koho(jap)`   |                      |
| Rikugun-shōshō                    | `rikugun_shosho_hero(jap)`                    | `hero_super_officer(jap)`  |                      |
| SS-Bo-Gata Flame Tank             | `ss_bo_gata_flame_tank_hero(jap)`             | `heronew1(jap)`            |                      |
| Imperial Guard defensive squad    | `imperial_guard_defensive_squad_hero(jap)`    | `hero_jap_guard(jap)`      |                      |
| Type 97 Mortar                    | `type_97_mortar_hero(jap)`                    | `heronew3(jap)`            |                      |
| Pack Artillery Detachment         | `pack_artillery_detachment_hero(jap)`         | `hero_dual_type41(jap)`    |                      |
| Ho-Ni 3                           | `ho_ni_3_hero(jap)`                           | `heronew2(jap)`            |                      |
| Marine Tank                       | `marine_tank_hero(jap)`                       | `hero8(jap)`               |                      |
| Medium Tank Platoon               | `medium_tank_platoon_hero(jap)`               | `hero6(jap)`               |                      |
| Elite 200mm Rocket                | `elite_200mm_rocket_hero(jap)`                | `hero7(jap)`               |                      |
| Chi-Ri with experimental ammo     | `chi_ri_with_experimental_ammo_hero(jap)`     | `hero_chi_to(jap)`         |                      |
| 2x Elite Type 4 75mm AA gun crews | `2x_elite_type_4_75mm_aa_gun_crews_hero(jap)` | `hero_elite_aa(jap)`       |                      |
| Ho-Ri 1                           | `ho_ri_1_hero(jap)`                           | `hero9(jap)`               |                      |

### Axis minors (`axis_minor`): 9 cards

| title on the card     | new card name                            | old card name                            | note |
|-----------------------|------------------------------------------|------------------------------------------|------|
| Veteran Sissi         | `veteran_sissi_hero(axis_minor)`         | `hero_sissisp(axis_minor)`               |      |
| The White Death       | `the_white_death_hero(axis_minor)`       | `hero_white_death(axis_minor)`           |      |
| Elite Resita          | `elite_resita_hero(axis_minor)`          | `hero_elite_resita(axis_minor)`          |      |
| Hungarian Recon       | `hungarian_recon_hero(axis_minor)`       | `hero_recon_in_force(axis_minor)`        |      |
| Hungarian Mobile Unit | `hungarian_mobile_unit_hero(axis_minor)` | `hero_hungarian_mobile_unit(axis_minor)` |      |
| Static Defence        | `static_defence_hero(axis_minor)`        | `hero_guard_the_flanks(axis_minor)`      |      |
| Veteran m9053         | `veteran_m9053_hero(axis_minor)`         | `hero_vet_td(axis_minor)`                |      |
| m149                  | `m149_hero(axis_minor)`                  | `hero_big_gun(axis_minor)`               |      |
| Hungarian Tiger Ace   | `hungarian_tiger_ace_hero(axis_minor)`   | `hero_tiger_ace_hun(axis_minor)`         |      |

## 4. Hero cards left as they are (10)

Each is named after an entity model. With another name the info button would lose the tech panel and switch to the squad text.

| card            | side       |
|-----------------|------------|
| `toldi1_rocket` | (none)     |
| `karlthor`      | axis_minor |
| `smoke_seq1`    | eng        |
| `smoke_seq2`    | eng        |
| `smoke_seq3`    | eng        |
| `smoke_seq4`    | eng        |
| `smoke_seq5`    | eng        |
| `smoke_seq6`    | eng        |
| `pak38_elite`   | ger        |
| `kblitz`        | ger        |

## 5. Price lines above squad-based hero cards (84 lines)

A hero card is paid in special points, so its `cost()` is never compared with the manpower sum. The line shows what the soldiers of the card are worth by the breed prices:

`;{price {rule hero_squad} {paid "sp"} {cost 3} {add "251"} {add_price 50} {members 365.2} {note "..."}}`

| part                       | meaning                                                                                             |
|----------------------------|-----------------------------------------------------------------------------------------------------|
| `{rule hero_squad}`        | a hero card that holds a squad                                                                      |
| `{paid "sp"}`              | the resource the card is paid with (special points)                                                 |
| `{cost N}`                 | the card's present cost in that resource                                                            |
| `{add "id"} {add_price A}` | a transport of the card that the price model knows, and its manpower price (only when there is one) |
| `{members S}`              | sum of breed manpower price x count over the soldiers, plus the add-on price                        |
| `{note "..."}`             | what the sum does not cover (only when something is missing; section 6)                             |

Squad-based means: the card has soldiers and either no vehicle, or a `squad...` macro, or at least one soldier who is not vehicle crew (crew is told by the breed name: tankman, tank commander, crew, driver, gunner, pilot, support). A tank with its crew or a gun with its tow gets no line. This test goes by names and is not checked in the game.

| army                 | lines | with a note |
|----------------------|-------|-------------|
| USA                  | 7     | 3           |
| Commonwealth         | 8     | 1           |
| Soviet Union         | 10    | 6           |
| Soviet Guards        | 3     | 1           |
| Germany (Heer, west) | 2     | 2           |
| Germany (Heer, east) | 5     | 1           |
| Waffen-SS            | 8     | 1           |
| Japan                | 37    | 2           |
| Axis minors          | 4     | 2           |
| all                  | 84    | 19          |

84 lines stand above 68 different cards (a card listed in several year files has a line in each). The 31 Banzai cards each have one; steps 2 to 31 of that chain cost 0.

## 6. What the price lines say is missing (19 lines)

Kinds of note: "no breed file" = the card names a breed that has no file, so the game cannot spawn that soldier; "no price row" = the breed exists but has no price; "vehicle not in the sum" = the card brings a vehicle the price model has no add-on price for; "member count 0" = a member slot with the count 0 (no soldier comes).

| card                                                      | file : line                            | members sum             | cost (points) | what is missing                                                                                                                                                                                                                                                                                                                                                                                          |
|-----------------------------------------------------------|----------------------------------------|-------------------------|---------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| `elite_resita_hero(axis_minor)`                           | axis_minor/vehicles.set : 129          | 24                      | 3             | vehicle not in the sum: elite_resita; member count 0: axm_ita_bersaglieri_rifle, axm_ita_bersaglieri_mgun_assist, axm_ita_bersaglieri_smg, axm_bersaglieri_mgun                                                                                                                                                                                                                                          |
| `hungarian_mobile_unit_hero(axis_minor)`                  | axis_minor/vehicles.set : 135          | 366.6                   | 12            | vehicle not in the sum: turan3 x2, botond x2                                                                                                                                                                                                                                                                                                                                                             |
| `paratrooper_platoon_hero(eng)`                           | eng/vehicles_45.set : 140 (now 141)    | 666.36 (not recomputed) | 6 (now 7)     | at the time: no breed file, not in the sum: eng/para5; corrected 2026-11-29 (cardfix pass2, owner "27.1 go with 34 men, increase its price by 1"): para5 dropped, card now para_cpl:4 para_2ic:3 para2:4 para4:20 para_mortar:3 = 34 men, every breed has a file, card cost(7) on line 142; the price line above it still says {cost 6} and the old sum until pricecalc runs again                       |
| `volksgrenadier_sturm_platoon_hero(ger)`                  | ger/vehicles_44.set : 158              | 377.19 (not recomputed) | 3             | at the time: no breed file, not in the sum: ger/volksgren_at, ger/volksgren_at2; corrected 2026-11-29 (cardfix pass2, owner "its multiple volks grens plus a pznershreck"): the two dead slots replaced by ger_panzerschreck:1 ger_panzerschreckassist:1 (both have price rows); cost 3 unchanged; sum stale until pricecalc runs again                                                                  |
| `sturmkampfgruppe_hero(ger)`                              | ger/vehicles_44.set : 170              | 471.5                   | 6             | vehicle not in the sum: nebelwerfer41_2 x2 (still true 2026-11-29); corrected 2026-11-29 (cardfix): member n9 ger_pzgren_pio_at now has a count (:1) and define v229 reads %n9, so the card now spawns 2 pio_at (1 per halftrack); whether the 471.5 sum included them is not checked; cost 6 unchanged                                                                                                  |
| `beutepanzer_t_34_85_hero(ger2)`                          | ger2/vehicles_all.set : 142            | 12                      | 4             | at the time: no breed file, not in the sum: ger2/ost_rifle; vehicle not in the sum: t34_3_ger2; corrected 2026-11-29 (cardfix pass2, owner "they should be tank crew"): ost_rifle:4 dropped, card now t34_3_ger2 + tankman:3 tankman2:1; "vehicle not in the sum: t34_3_ger2" still true; cost 4 unchanged                                                                                               |
| `ss_grenadiers_with_grosse_panzergranate_61_hero(ger_ss)` | ger_ss/vehicles_44.set : 165           | 197.57                  | 2             | member count 0: ss_grenadier_sa (still true 2026-11-29)                                                                                                                                                                                                                                                                                                                                                  |
| `at_riflegrenade_squad_hero(jap)`                         | jap/vehicles_all.set : 98              | 72.4 (not recomputed)   | 1             | at the time: no breed file, not in the sum: jap/jap__type99_at; corrected 2026-11-29 (cardfix pass2, owner "it should just be rifle men, riflegrenadiers, and the rifle grenadier assts. I dont know the specifics"): card now jap_rifle_grenadier:4 jap_rifle_grenadier_asst:4 jap_rifle:4 = 12 men; jap_rifle_grenadier_asst is a new breed with no price row yet (soldiers.set:346); cost 1 unchanged |
| `imperial_guard_defensive_squad_hero(jap)`                | jap/vehicles_all.set : 183             | 332.85                  | 3             | no price row: jap/elite_ig1h (still true 2026-11-29: the multiplayer set-up audit added its roster entry, soldiers.set:1155 level_55, but no price row); corrected 2026-11-29 (cardfix): the card's unset c2 slot (mp/jap/3002) removed, same men spawn (line 184); cost 3 unchanged                                                                                                                     |
| `veteran_sniper_hero(rus)`                                | rus/vehicles_43.set : 98               | 140                     | 1             | member count 0: tankman2 (still true 2026-11-29)                                                                                                                                                                                                                                                                                                                                                         |
| `veteran_sniper_hero(rus)`                                | rus/vehicles_44-45.set : 122 (now 124) | 140                     | 1             | member count 0: tankman2 (still true 2026-11-29)                                                                                                                                                                                                                                                                                                                                                         |
| `ptr_anti_tank_detachment_hero(rus)`                      | rus/vehicles_44-45.set : 125 (now 127) | 44.25 (not recomputed)  | 1             | at the time: no breed file, not in the sum: rus/rus_at_rifle_ptrs; corrected 2026-11-29 (cardfix pass2, owner "it should be one with a ptrs, 2 with a ptrd, and 3 assistants"): breed rus_at_rifle_ptrs made (PTRS), card now rus_at_rifle:2 rus_at_rifleassist:3 rus_at_rifle_ptrs:1 = 6 men; the new breed has no price row yet (soldiers.set:473); cost 1 unchanged                                   |
| `dual_ot_34s_w_tank_riders_hero(rus)`                     | rus/vehicles_44-45.set : 141           | 97.68                   | 5             | vehicle not in the sum: ot34_2 x2                                                                                                                                                                                                                                                                                                                                                                        |
| `guards_elite_sniper_team_hero(rus_guard)`                | rus_guard/vehicles_43-45.set : 106     | 145                     | 3             | member count 0: tankman2                                                                                                                                                                                                                                                                                                                                                                                 |
| `veteran_sniper_hero(rus)`                                | rus_guard/vehicles_43.set : 90         | 140                     | 1             | member count 0: tankman2                                                                                                                                                                                                                                                                                                                                                                                 |
| `rifle_platoon_hero(rus)`                                 | rus_guard/vehicles_43.set : 93         | 0                       | 2             | no breed file, not in the sum: rus/penal_rifle, rus/penal_smg                                                                                                                                                                                                                                                                                                                                            |
| `paradropped_m8_howitzer_hero(usa)`                       | usa/vehicles_42.set : 76               | 32.86                   | 2             | vehicle not in the sum: m8_howitzer                                                                                                                                                                                                                                                                                                                                                                      |
| `mechanized_marine_raiders_hero(usa)`                     | usa/vehicles_43-45.set : 141           | 499.06                  | 7             | vehicle not in the sum: lvt4 x2                                                                                                                                                                                                                                                                                                                                                                          |
| `veteran_m4a3e2_76_w_jumbo_hero(usa)`                     | usa/vehicles_43-45.set : 146           | 74                      | 10            | no breed file, not in the sum: usa/elite_101st_para3_asst; vehicle not in the sum: m4a3e2_jumbo_76_vet, np_willys50 x2, np_willysat; member count 0: vehicle_supporter                                                                                                                                                                                                                                   |

## 7. How to check and how to undo

- In the game: every hero card should show its name, its info text and its picture as before; only the internal name changed.
- Rename again or check: `node tools/cardrename/cardrename.js plan <mod> --game <game> --exe as64 --hero-names title` must answer 0 cards to rename.
- Price lines: `node tools/pricecalc/pricecalc.js check <mod> --hero-only --rules tools/pricecalc/rules/robz.rules.inc --game <game> --undo heroprice-20261128` answered 0 findings (the data under the comments is unchanged).
- Undo the price lines first (`pricecalc undo <mod> --undo heroprice-20261128`), then the rename: put back the files of `robz realism mod 1.31.0.arsenal-undo/heronames-20261128/` and move the pictures back by its list `pictures-renamed.tsv`.

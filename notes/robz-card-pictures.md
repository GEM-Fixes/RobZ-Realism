# RobZ Realism 1.31.0: buy card pictures

What this file is: the rule the game uses to find the picture of a buy card, why 138 cards showed the stub picture after the cards were renamed, and the full list of what was added to fix it.

- Date: 2026-11-28
- State: files added in the loose tree only. Not packed and not in the game's mods folder (owner: no repack needed). Not run in the game by the tools.
- Undo tag: cardicons-20261128 (a list of the added files; undo = delete them).
- Later the same day the hero cards were renamed after their titles (notes/robz-hero-names.md) and their pictures moved with them. The column "card name now" in section 4 gives the name of today.

Sections:
1. The rule
2. What went wrong
3. What was done
4. Cards that got a picture (147)
5. Cards that still have no picture (13)
6. How to check again

## 1. The rule

The game shows the picture `interface/scene/unit_icon/<card name>` on a buy card (engine: `game/gui/eUnitSpawnButton.cpp:364`).

- `<card name>` is the first word of the card entry in `set/multiplayer/units/**`, with the `(side)` part when the card has one. The brackets are part of the file name.
- A picture is either four frames `<card name>_00.tga` to `_03.tga` (normal, hover, pressed, off) or one file `<card name>.ebm`.
- Upper and lower case do not matter.
- When no such file exists the game shows `unit_icon/stub` and writes no error to the log.

## 2. What went wrong

The loose tree builds most cards through the `_sided` macros of `set/multiplayer/units/_macros.inc`, which name a card `<name>(<side>)`, and the hero cards also got the prefix `hero_`. The pictures stayed under the old names, so the game asked for files that were not there.

| old card name (picture was found) | new card name (picture was missing) |
|-----------------------------------|-------------------------------------|
| `tiger_ace`                       | `hero_tiger_ace(ger_ss)`            |
| `hero_ss_hetzers`                 | `hero_ss_hetzers(ger_ss)`           |
| `hero1_usa` (stock game picture)  | `hero1(usa)`                        |
| `hero_usa_log`                    | `hero_log(usa)`                     |
| `banzai_1(jap)`                   | `hero_banzai_1(jap)`                |

It was not the packing: the loose tree had the same fault. It showed up when the packed copy replaced the older copy in the mods folder, which still had the old card names.

## 3. What was done

Every buy card of the loose tree (1308) was paired with its card in the older copy (the copy that was in the mods folder until 2026-11-28). Where the new card had no picture, the old picture files were copied to the new card name. Nothing was renamed or removed: the old files stay.

How a card was paired (column "paired by" in section 4):

| paired by    | meaning                                                                                                                     | cards | files |
|--------------|-----------------------------------------------------------------------------------------------------------------------------|-------|-------|
| name         | an old card of a fitting name had a picture; the closest name wins (`hero_m36(usa)` is `hero_usa_m36`, not the plain `m36`) | 130   | 520   |
| content      | no old card of a fitting name; the old card with the same content under the same button and group had a picture             | 8     | 26    |
| picture name | the old card showed the stub too, but a picture made for it sat under a name the card never used (with or without `(side)`) | 9     | 36    |

The count:

|                                                             | cards | files |
|-------------------------------------------------------------|-------|-------|
| picture found before the fix                                | 1148  |       |
| picture added: copied inside the mod                        | 99    | 390   |
| picture added: copied from the stock game (`interface.pak`) | 48    | 192   |
| still no picture                                            | 13    |       |
| all buy cards                                               | 1308  | 582   |

All files went to `resource/interface/scene/unit_icon/` (3018 -> 3600 files). No card text, price or content was changed.

## 4. Cards that got a picture (147)

Columns: the menu button the card sits under (the `button` value of the card entry), the new card name, the picture it was copied from, where that picture was found, how the card was paired (section 3).

### USA (`usa`): 17 cards

| button | card (name at the time of the fix) | picture copied from     | found in   | paired by    | card name now                             |
|--------|------------------------------------|-------------------------|------------|--------------|-------------------------------------------|
| hero   | `hero_fury_hero(usa)`              | `fury_hero`             | the mod    | name         | `m4a3e8_76_w_fury_hero(usa)`              |
| hero   | `hero_log(usa)`                    | `hero_usa_log`          | the mod    | name         | `red_ball_express_hero(usa)`              |
| hero   | `hero_m1_57mm_drop(usa)`           | `hero_usa_m1_57mm_drop` | the mod    | name         | `paradropped_m1_57mm_at_gun_hero(usa)`    |
| hero   | `hero_m7_hero(usa)`                | `m7_hero`               | the mod    | name         | `two_m7_priest_artillery_tanks_hero(usa)` |
| hero   | `hero_m12(usa)`                    | `hero_usa_m12`          | the mod    | name         | `one_veteran_155mm_gmc_m12_hero(usa)`     |
| hero   | `hero_m36(usa)`                    | `hero_usa_m36`          | the mod    | name         | `veteran_90mm_gmc_m36_slugger_hero(usa)`  |
| hero   | `hero_pershing_hero(usa)`          | `pershing_hero`         | the mod    | name         | `veteran_m26_pershing_hero(usa)`          |
| hero   | `hero_raiders(usa)`                | `hero_usa_raiders`      | the mod    | name         | `mechanized_marine_raiders_hero(usa)`     |
| hero   | `hero1(usa)`                       | `hero1_usa`             | stock game | name         | `paradropped_m8_howitzer_hero(usa)`       |
| hero   | `hero4(usa)`                       | `hero4_usa`             | stock game | name         | `m4a3r2_croc_hero(usa)`                   |
| hero   | `hero7(usa)`                       | `hero7_usa`             | stock game | name         | `sherman_battlegroup_hero(usa)`           |
| hero   | `hero8(usa)`                       | `hero8_usa`             | stock game | name         | `veteran_m4a3e2_76_w_jumbo_hero(usa)`     |
| hero   | `hero9(usa)`                       | `hero9_usa`             | stock game | name         | `super_pershing_hero(usa)`                |
| hero   | `hero10(usa)`                      | `hero10_usa`            | the mod    | name         | `support_weapon_platoon_hero(usa)`        |
| squad1 | `storm_mech(usa)`                  | `storm_mech_usa`        | stock game | name         | same                                      |
| v22    | `longtom_155mm(usa)`               | `longtom_155mm`         | the mod    | picture name | same                                      |
| v22    | `m115(usa)`                        | `m115`                  | the mod    | picture name | same                                      |

### Commonwealth (`eng`): 10 cards

| button | card (name at the time of the fix) | picture copied from       | found in   | paired by    | card name now                          |
|--------|------------------------------------|---------------------------|------------|--------------|----------------------------------------|
| hero   | `hero_churchill(eng)`              | `hero_eng_churchill(eng)` | the mod    | picture name | `three_heavy_infantry_tanks_hero(eng)` |
| hero   | `hero_firefly(eng)`                | `hero_firefly_eng`        | the mod    | name         | `veteran_m4a4_firefly_hero(eng)`       |
| hero   | `hero_staghound_e1(eng)`           | `hero_staghound_e1`       | the mod    | name         | `staghound_mk_iii_hero(eng)`           |
| hero   | `hero_wasp(eng)`                   | `hero_eng_wasp(eng)`      | the mod    | picture name | `universal_carrier_wasp_hero(eng)`     |
| hero   | `hero2(eng)`                       | `hero2_eng`               | stock game | name         | `royal_engineers_hero(eng)`            |
| hero   | `hero3(eng)`                       | `hero3_eng`               | stock game | name         | `9th_division_squad_hero(eng)`         |
| hero   | `hero6(eng)`                       | `hero6_eng`               | stock game | name         | `churchill_crocodile_hero(eng)`        |
| hero   | `hero7(eng)`                       | `hero7_eng`               | stock game | name         | `royal_artillery_hero(eng)`            |
| hero   | `hero8(eng)`                       | `hero8_eng`               | stock game | name         | `churchill_avre_hero(eng)`             |
| hero   | `heronew2(eng)`                    | `heronew2_eng`            | stock game | name         | `cromwell_mk_vi_hero(eng)`             |

### Soviet Union (`rus`): 17 cards

| button | card (name at the time of the fix) | picture copied from   | found in   | paired by    | card name now                                |
|--------|------------------------------------|-----------------------|------------|--------------|----------------------------------------------|
| hero   | `hero_at_squad(rus)`               | `hero_rus_at_squad`   | the mod    | name         | `ptr_anti_tank_detachment_hero(rus)`         |
| hero   | `hero_d1(rus)`                     | `hero_rus_d1(rus)`    | the mod    | picture name | `dual_d_1_152mm_artillery_w_t34ms_hero(rus)` |
| hero   | `hero_is1(rus)`                    | `hero_rus_is1(rus)`   | the mod    | picture name | `dual_is_1_heavy_tanks_hero(rus)`            |
| hero   | `hero_isu152(rus)`                 | `hero_rus_isu152`     | the mod    | name         | `isu_122_hero(rus)`                          |
| hero   | `hero_orgel(rus)`                  | `hero_orgel`          | the mod    | name         | `stalins_organ_hero(rus)`                    |
| hero   | `hero_stalins_gamble(rus)`         | `hero_stalins_gamble` | the mod    | name         | `stalins_gamble_hero(rus)`                   |
| hero   | `hero_t34(rus)`                    | `hero_rus_t34(rus)`   | the mod    | picture name | `t_34_85_hero(rus)`                          |
| hero   | `hero_t34platoon(rus)`             | `hero_t34platoon`     | the mod    | name         | `t_34_76_platoon_hero(rus)`                  |
| hero   | `hero3(rus)`                       | `hero3_rus`           | stock game | name         | `veteran_sniper_hero(rus)`                   |
| hero   | `hero5(rus)`                       | `hero5_rus`           | stock game | name         | `rifle_platoon_hero(rus)`                    |
| hero   | `hero7(rus)`                       | `hero7_rus`           | stock game | name         | `dual_ot_34s_w_tank_riders_hero(rus)`        |
| hero   | `hero9(rus)`                       | `hero9_rus`           | the mod    | name         | `stalins_sledgehammers_hero(rus)`            |
| hero   | `heronew2(rus)`                    | `heronew2_rus`        | stock game | name         | `bs_3_w_t34m_hero(rus)`                      |
| squad2 | `at_riflesv3(rus)`                 | `at_rifles(rus)`      | stock game | content      | same                                         |
| squad2 | `at_riflesv4(rus)`                 | `at_rifles(rus)`      | stock game | content      | same                                         |
| squad2 | `at_riflesv5(rus)`                 | `at_rifles(rus)`      | stock game | content      | same                                         |
| v22    | `np_ml20(rus)`                     | `np_ml20`             | the mod    | picture name | same                                         |

### Soviet Guards (`rus_guard`): 2 cards

| button | card (name at the time of the fix)     | picture copied from         | found in | paired by | card name now                    |
|--------|----------------------------------------|-----------------------------|----------|-----------|----------------------------------|
| hero   | `hero_guard_lend_lease_apc(rus_guard)` | `hero_guard_lend_lease_apc` | the mod  | name      | `lend_lease_apc_hero(rus_guard)` |
| v1     | `t34m_guard(rus_guard)`                | `t34m_guard`                | the mod  | name      | same                             |

### Germany (Heer, west) (`ger`): 14 cards

| button | card (name at the time of the fix) | picture copied from   | found in   | paired by | card name now                          |
|--------|------------------------------------|-----------------------|------------|-----------|----------------------------------------|
| hero   | `hero_flak18_hero(ger)`            | `flak18_hero`         | the mod    | name      | `two_flak_18_artillery_guns_hero(ger)` |
| hero   | `hero_mg42(ger)`                   | `hero_mg42_ger`       | the mod    | name      | `veteran_mg42_lafette_hero(ger)`       |
| hero   | `hero_panther_hero(ger)`           | `panther_hero`        | the mod    | name      | `veteran_panther_hero(ger)`            |
| hero   | `hero_tiger2_ace(ger)`             | `hero_ger_tiger2_ace` | the mod    | name      | `tiger_ii_ace_hero(ger)`               |
| hero   | `hero3(ger)`                       | `hero3_ger`           | stock game | name      | `goliath_hero(ger)`                    |
| hero   | `hero6(ger)`                       | `hero6_ger`           | stock game | name      | `stuh_42_hero(ger)`                    |
| hero   | `hero7(ger)`                       | `hero7_ger`           | stock game | name      | `sturmkampfgruppe_hero(ger)`           |
| hero   | `hero8(ger)`                       | `hero8_ger`           | stock game | name      | `veteran_tiger_hero(ger)`              |
| hero   | `hero9(ger)`                       | `hero9_ger`           | stock game | name      | `sturmtiger_hero(ger)`                 |
| hero   | `hero10(ger)`                      | `hero10_ger`          | the mod    | name      | `dual_pzkpfw_ivh_hero(ger)`            |
| hero   | `heronew2(ger)`                    | `heronew2_ger`        | stock game | name      | `marder_iii_ausf_m_hero(ger)`          |
| hero   | `heronew3(ger)`                    | `heronew3_ger`        | stock game | name      | `pak_44_w_sdkfz_8_hero(ger)`           |
| v2     | `75mm_leig18_seq(ger)`             | `75mm_leig18_seq`     | the mod    | name      | same                                   |
| v2     | `75mm_leig18_seq2(ger)`            | `75mm_leig18_seq2`    | the mod    | name      | same                                   |

### Germany (Heer, east) (`ger2`): 14 cards

| button | card (name at the time of the fix) | picture copied from | found in   | paired by | card name now                                           |
|--------|------------------------------------|---------------------|------------|-----------|---------------------------------------------------------|
| hero   | `hero_ost_stug(ger2)`              | `hero_ost_stug`     | the mod    | name      | `stug_iii_ausf_g_ace_hero(ger2)`                        |
| hero   | `hero1_ost(ger2)`                  | `hero1_ost`         | stock game | name      | `veteran_officer_hero(ger2)`                            |
| hero   | `hero2_ost(ger2)`                  | `hero2_ost`         | stock game | name      | `panzerschreck_squad_hero(ger2)`                        |
| hero   | `hero3_ost(ger2)`                  | `hero3_ost`         | stock game | name      | `sdkfz_234_3_hero(ger2)`                                |
| hero   | `hero4_ost(ger2)`                  | `hero4_ost`         | stock game | name      | `strafbataillon_hero(ger2)`                             |
| hero   | `hero5_ost(ger2)`                  | `hero5_ost`         | stock game | name      | `stosstrupp_hero(ger2)`                                 |
| hero   | `hero6_ost(ger2)`                  | `hero6_ost`         | stock game | name      | `sdkfz_234_4_hero(ger2)`                                |
| hero   | `hero7_ost(ger2)`                  | `hero7_ost`         | stock game | name      | `radio_operator_hero(ger2)`                             |
| hero   | `hero8_ost(ger2)`                  | `hero8_ost`         | stock game | name      | `beutepanzer_t_34_85_hero(ger2)`                        |
| hero   | `hero9_ost(ger2)`                  | `hero9_ost`         | stock game | name      | `schweres_wurfgerat_41_hero(ger2)`                      |
| hero   | `hero10_ost(ger2)`                 | `hero10_ost`        | stock game | name      | `sdkfz_8_flak_37_hero(ger2)`                            |
| hero   | `hero11_ost(ger2)`                 | `hero11_ost`        | stock game | name      | `sturmpanzer_iv_brummbar_late_production_hero(ger2)`    |
| hero   | `hero12_ost(ger2)`                 | `hero12_ost`        | stock game | name      | `panzerjager_tiger_ausf_b_jagdtiger_veteran_hero(ger2)` |
| squad1 | `storm_mech_ost(ger2)`             | `storm_mech_ost`    | stock game | name      | same                                                    |

### Waffen-SS (`ger_ss`): 13 cards

| button | card (name at the time of the fix) | picture copied from   | found in | paired by    | card name now                                                |
|--------|------------------------------------|-----------------------|----------|--------------|--------------------------------------------------------------|
| hero   | `hero_ss_2cmflak(ger_ss)`          | `hero_ss_2cmflak`     | the mod  | name         | `mechanized_20mm_flak_38_hero(ger_ss)`                       |
| hero   | `hero_ss_17cm_kanone(ger_ss)`      | `hero_ss_17cm_kanone` | the mod  | name         | `17cm_kanone_counter_battery_gun_sdkfz_8_hero(ger_ss)`       |
| hero   | `hero_ss_brummbar(ger_ss)`         | `hero_ss_brummbar`    | the mod  | name         | `sturmpanzer_iv_stupa_early_hero(ger_ss)`                    |
| hero   | `hero_ss_das_reich(ger_ss)`        | `hero_ss_das_reich`   | the mod  | name         | `mechanized_veteran_panzergrenadiers_das_reich_hero(ger_ss)` |
| hero   | `hero_ss_hetzers(ger_ss)`          | `hero_ss_hetzers`     | the mod  | name         | `dual_hetzers_hero(ger_ss)`                                  |
| hero   | `hero_ss_jagdpanther(ger_ss)`      | `hero_ss_jagdpanther` | the mod  | name         | `veteran_jagdpanzer_v_jagdpanther_hero(ger_ss)`              |
| hero   | `hero_ss_lefh18(ger_ss)`           | `hero_ss_lefh18`      | the mod  | name         | `dual_lefh_18_howitzers_w_sdkfz_8s_hero(ger_ss)`             |
| hero   | `hero_ss_pak40(ger_ss)`            | `hero_ss_pak40`       | the mod  | name         | `mechanized_75mm_pak_40_platoon_hero(ger_ss)`                |
| hero   | `hero_ss_panther_ace(ger_ss)`      | `hero_ss_panther_ace` | the mod  | name         | `panther_ace_hero(ger_ss)`                                   |
| hero   | `hero_ss_stuka(ger_ss)`            | `hero_ss_stuka`       | the mod  | name         | `sdkfz_251_1_wurfrahmen_40_stuka_zu_fuss_hero(ger_ss)`       |
| hero   | `hero_tiger_ace(ger_ss)`           | `tiger_ace`           | the mod  | name         | `tiger_ace_hero(ger_ss)`                                     |
| v22    | `morser18(ger_ss)`                 | `morser18`            | the mod  | picture name | same                                                         |
| v22    | `zgkw303f_ss(ger_ss)`              | `zgkw303f_ss`         | the mod  | name         | same                                                         |

### Japan (`jap`): 51 cards

| button | card (name at the time of the fix) | picture copied from    | found in   | paired by | card name now                                 |
|--------|------------------------------------|------------------------|------------|-----------|-----------------------------------------------|
| hero   | `hero_banzai_1(jap)`               | `banzai_1(jap)`        | the mod    | name      | `banzai_hero(jap)`                            |
| hero   | `hero_banzai_2(jap)`               | `banzai_2(jap)`        | the mod    | name      | `banzai_2_hero(jap)`                          |
| hero   | `hero_banzai_3(jap)`               | `banzai_3(jap)`        | the mod    | name      | `banzai_3_hero(jap)`                          |
| hero   | `hero_banzai_4(jap)`               | `banzai_4(jap)`        | the mod    | name      | `banzai_4_hero(jap)`                          |
| hero   | `hero_banzai_5(jap)`               | `banzai_5(jap)`        | the mod    | name      | `banzai_5_hero(jap)`                          |
| hero   | `hero_banzai_6(jap)`               | `banzai_6(jap)`        | the mod    | name      | `banzai_6_hero(jap)`                          |
| hero   | `hero_banzai_7(jap)`               | `banzai_7(jap)`        | the mod    | name      | `banzai_7_hero(jap)`                          |
| hero   | `hero_banzai_8(jap)`               | `banzai_8(jap)`        | the mod    | name      | `banzai_8_hero(jap)`                          |
| hero   | `hero_banzai_9(jap)`               | `banzai_9(jap)`        | the mod    | name      | `banzai_9_hero(jap)`                          |
| hero   | `hero_banzai_10(jap)`              | `banzai_10(jap)`       | the mod    | name      | `banzai_10_hero(jap)`                         |
| hero   | `hero_banzai_11(jap)`              | `banzai_11(jap)`       | the mod    | name      | `banzai_11_hero(jap)`                         |
| hero   | `hero_banzai_12(jap)`              | `banzai_12(jap)`       | the mod    | name      | `banzai_12_hero(jap)`                         |
| hero   | `hero_banzai_13(jap)`              | `banzai_13(jap)`       | the mod    | name      | `banzai_13_hero(jap)`                         |
| hero   | `hero_banzai_14(jap)`              | `banzai_14(jap)`       | the mod    | name      | `banzai_14_hero(jap)`                         |
| hero   | `hero_banzai_15(jap)`              | `banzai_15(jap)`       | the mod    | name      | `banzai_15_hero(jap)`                         |
| hero   | `hero_banzai_16(jap)`              | `banzai_16(jap)`       | the mod    | name      | `banzai_16_hero(jap)`                         |
| hero   | `hero_banzai_17(jap)`              | `banzai_17(jap)`       | the mod    | name      | `banzai_17_hero(jap)`                         |
| hero   | `hero_banzai_18(jap)`              | `banzai_18(jap)`       | the mod    | name      | `banzai_18_hero(jap)`                         |
| hero   | `hero_banzai_19(jap)`              | `banzai_19(jap)`       | the mod    | name      | `banzai_19_hero(jap)`                         |
| hero   | `hero_banzai_20(jap)`              | `banzai_20(jap)`       | the mod    | name      | `banzai_20_hero(jap)`                         |
| hero   | `hero_banzai_21(jap)`              | `banzai_21(jap)`       | the mod    | name      | `banzai_21_hero(jap)`                         |
| hero   | `hero_banzai_22(jap)`              | `banzai_22(jap)`       | the mod    | name      | `banzai_22_hero(jap)`                         |
| hero   | `hero_banzai_23(jap)`              | `banzai_23(jap)`       | the mod    | name      | `banzai_23_hero(jap)`                         |
| hero   | `hero_banzai_24(jap)`              | `banzai_24(jap)`       | the mod    | name      | `banzai_24_hero(jap)`                         |
| hero   | `hero_banzai_25(jap)`              | `banzai_25(jap)`       | the mod    | name      | `banzai_25_hero(jap)`                         |
| hero   | `hero_banzai_26(jap)`              | `banzai_26(jap)`       | the mod    | name      | `banzai_26_hero(jap)`                         |
| hero   | `hero_banzai_27(jap)`              | `banzai_27(jap)`       | the mod    | name      | `banzai_27_hero(jap)`                         |
| hero   | `hero_banzai_28(jap)`              | `banzai_28(jap)`       | the mod    | name      | `banzai_28_hero(jap)`                         |
| hero   | `hero_banzai_29(jap)`              | `banzai_29(jap)`       | the mod    | name      | `banzai_29_hero(jap)`                         |
| hero   | `hero_banzai_30(jap)`              | `banzai_30(jap)`       | the mod    | name      | `banzai_30_hero(jap)`                         |
| hero   | `hero_banzai_31(jap)`              | `banzai_31(jap)`       | the mod    | name      | `banzai_31_hero(jap)`                         |
| hero   | `hero_chi_to(jap)`                 | `hero_jap_chi_to`      | the mod    | name      | `chi_ri_with_experimental_ammo_hero(jap)`     |
| hero   | `hero_dual_type41(jap)`            | `hero_dual_type41`     | the mod    | name      | `pack_artillery_detachment_hero(jap)`         |
| hero   | `hero_elite_aa(jap)`               | `hero_jap_elite_aa`    | the mod    | name      | `2x_elite_type_4_75mm_aa_gun_crews_hero(jap)` |
| hero   | `hero_ki-gata_koho(jap)`           | `ki-gata_koho`         | the mod    | name      | `ki_gata_koho_hero(jap)`                      |
| hero   | `hero_otsu-gata_koho(jap)`         | `otsu-gata_koho`       | the mod    | name      | `otsu_gata_koho_hero(jap)`                    |
| hero   | `hero_super_officer(jap)`          | `super_officer_jap`    | the mod    | name      | `rikugun_shosho_hero(jap)`                    |
| hero   | `hero1(jap)`                       | `hero1_jap`            | stock game | name      | `at_riflegrenade_squad_hero(jap)`             |
| hero   | `hero2(jap)`                       | `hero2_jap`            | stock game | name      | `kamikaze_hero(jap)`                          |
| hero   | `hero6(jap)`                       | `hero6_jap`            | stock game | name      | `medium_tank_platoon_hero(jap)`               |
| hero   | `hero7(jap)`                       | `hero7_jap`            | stock game | name      | `elite_200mm_rocket_hero(jap)`                |
| hero   | `hero8(jap)`                       | `hero8_jap`            | stock game | name      | `marine_tank_hero(jap)`                       |
| hero   | `hero9(jap)`                       | `hero9_jap`            | stock game | name      | `ho_ri_1_hero(jap)`                           |
| hero   | `heronew1(jap)`                    | `heronew1_jap`         | stock game | name      | `ss_bo_gata_flame_tank_hero(jap)`             |
| hero   | `heronew2(jap)`                    | `heronew2_jap`         | stock game | name      | `ho_ni_3_hero(jap)`                           |
| hero   | `heronew3(jap)`                    | `heronew3_jap`         | stock game | name      | `type_97_mortar_hero(jap)`                    |
| squad1 | `riflemans_t96_5(jap)`             | `riflemans_t96(jap)`   | the mod    | content   | same                                          |
| squad1 | `type89_section(jap)`              | `riflemans_t96_4(jap)` | the mod    | content   | same                                          |
| squad2 | `type89mortarinfx3(jap)`           | `type89mortarinf(jap)` | the mod    | content   | same                                          |
| squad2 | `type89mortarinfx4(jap)`           | `type89mortarinf(jap)` | the mod    | content   | same                                          |
| squad2 | `type89mortarinfx5(jap)`           | `type89mortarinf(jap)` | the mod    | content   | same                                          |

### Axis minors (`axis_minor`): 9 cards

| button | card (name at the time of the fix)       | picture copied from        | found in | paired by | card name now                            |
|--------|------------------------------------------|----------------------------|----------|-----------|------------------------------------------|
| hero   | `hero_big_gun(axis_minor)`               | `big_gun`                  | the mod  | name      | `m149_hero(axis_minor)`                  |
| hero   | `hero_elite_resita(axis_minor)`          | `Elite_Resita(axis_minor)` | the mod  | name      | `elite_resita_hero(axis_minor)`          |
| hero   | `hero_guard_the_flanks(axis_minor)`      | `guard_the_flanks`         | the mod  | name      | `static_defence_hero(axis_minor)`        |
| hero   | `hero_hungarian_mobile_unit(axis_minor)` | `hungarian_mobile_unit`    | the mod  | name      | `hungarian_mobile_unit_hero(axis_minor)` |
| hero   | `hero_recon_in_force(axis_minor)`        | `Recon_in_Force`           | the mod  | name      | `hungarian_recon_hero(axis_minor)`       |
| hero   | `hero_sissisp(axis_minor)`               | `SissiSP(axis_minor)`      | the mod  | name      | `veteran_sissi_hero(axis_minor)`         |
| hero   | `hero_tiger_ace_hun(axis_minor)`         | `tiger_ace_hun`            | the mod  | name      | `hungarian_tiger_ace_hero(axis_minor)`   |
| hero   | `hero_vet_td(axis_minor)`                | `vet_td`                   | the mod  | name      | `veteran_m9053_hero(axis_minor)`         |
| hero   | `hero_white_death(axis_minor)`           | `white_death(axis_minor)`  | the mod  | name      | `the_white_death_hero(axis_minor)`       |

## 5. Cards that still have no picture (13)

These showed the stub picture in the older copy too and no picture made for them was found, so they are not part of this fault. Each needs a picture drawn or picked by the owner; the file name to use is the card name in the table.

| side       | button | card (= file name to use) | card name in the older copy |
|------------|--------|---------------------------|-----------------------------|
| axis_minor | v1     | `botond`                  | `botond`                    |
| eng        | v22    | `long_tom(eng)`           | `long_tom(eng)`             |
| eng        | v4     | `cromwell_mk_iv`          | `cromwell_mk_iv`            |
| ger        | squad2 | `elite3_42(ger)`          | `elite3_42(ger)`            |
| ger        | v2     | `how_aa_2(ger)`           | `how_aa_2(ger)`             |
| ger_ss     | v2     | `pak43_ss(ger_ss)`        | `pak43_ss`                  |
| ger_ss     | v2     | `how_aa(ger_ss)`          | `how_aa(ger_ss)`            |
| ger_ss     | v22    | `flak18a_ss(ger_ss)`      | `flak18a_ss`                |
| ger_ss     | v22    | `how_b(ger_ss)`           | `how_b(ger_ss)`             |
| ger_ss     | v22    | `how_a(ger_ss)`           | `how_a(ger_ss)`             |
| ger2       | v2     | `how_pak3`                | `how_pak3`                  |
| jap        | squad1 | `riflemans_5(jap)`        | new card                    |
| rus        | squad2 | `elite3_40(rus)`          | `elite3_40(rus)`            |

## 6. How to check again

- In the game: open each army's buy menus, the hero menu first; no card should show the picture with the word STUB except the 13 of section 5.
- By file: a card `X` needs `unit_icon/X_00.tga` (or `X.ebm`) in the mod or in the stock game.
- `tools/cardrename` copies the picture when it renames a card itself; cards renamed another way need the copy made by hand or by the same pairing as here.
- 2026-12-22: pak43_ss(ger_ss) and flak18a_ss(ger_ss) of section 5 now have a picture (.ebm onto pak43 and flak18a), as do botond and the Japanese _42_2 to _42_5 squads.

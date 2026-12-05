# RobZ Realism: helmets and gear in the entity manager

Job gearcheck, wave 23, 2026-12-04. Nothing here has been run in the game [T].

Owner: "Make sure 'gear' and 'helmets' are all properly setup and in the entity manager."
Owner, narrowed: "the helmets and gears only need to be all setup under a group in the entity manager".

## What the entity manager is here

- The entity manager is the game's file resource/set/entitymanager.set (engine eEntityManager, loaded at start)
  [V eEntityManager.cpp FindGroup]. It keeps a count of loose entities on the map per group and removes the
  oldest when a group is over its limit. It is not an editor list.
- A dropped item (helmet, gear, gun) is a "stuff" entity. The engine puts it in the FIRST stuff group whose
  {tag "..."} words are all among the item's tags [V eEntityManager.cpp:338-388]. An item in no group is never
  counted and never removed.
- An item's tags = the words of its file name under set/stuff (split at dots) + every {tag} inherited through
  {from} + its own {tag} lines [V eStuffs.cpp LoadStuff/ReadStuff, eStuff.cpp CopyFrom and FIELD_END].
  The folder name does not count.
- The mod already has one group for this: "equip" (limit 10, remove dissolve), tags field_glass, head, body.
  Helmets and caps get "head" from set/stuff/head/headgear.pattern (base game); most gear gets "body" from
  set/stuff/body/buffetterie.pattern or its own {tag}. No second scheme was made: both stay in "equip".
- Not stuff, so not in scope: humanskin "gear" folders (for example entity/humanskin/00_jap_ija/jap_armyts_gear)
  are parts of a uniform skin; they are never a loose item [I].

## Result

- 222 helmets and caps (165 in the mod: set/stuff/head and set/stuff/-equipment/head, 57 base game ones the mod
  keeps from gamelogic.pak): all already in "equip" by the head tag.
- 42 gear items (38 set/stuff/body, 4 set/stuff/packs): 36 already in "equip" by the body tag; 6 were in no group:
  - body/garpun, body/jelet_mac_gop_dark: tags "itemin1hand armor", no body tag.
  - packs/ita_pack1, ita_pack2, med_backpack, mg_backpack: tags "itemin1hand capacity keepEntity" from
    packs/packs.pattern, no body tag.
- Fix: resource/set/entitymanager.set, group "equip", two lines added (each with a dated comment):
  {tag "itemin1hand armor"} and {tag "capacity keepEntity"}. Checked over every stuff file (mod + base): these two
  catch exactly those 6 items and nothing else; no item tag was changed. Braces balanced, CRLF kept.
- Now 264 of 264 helmet and gear items sit in "equip".
- Shovel: body/us_haversack_shovel was already in "equip"; untouched.

## Left for the owner

- Packs in "equip" are now removed like any dropped helmet once more than 10 equip items lie on the map (oldest
  first, dissolve). A dropped pack still holding ammunition can go with them [I]. If packs should stay longer,
  give them their own group instead (for example a "packs" stuff group with a higher limit placed before "equip").
- 189 helmet, cap and gear entity folders under resource/entity/inventory/-equipment have a .def but no set/stuff
  item names them, and no breed or skin uses them (spot check of 6 with ripgrep [V], the rest by stuff {entity}
  only [I]). They are art only, never an item, so no entity manager group can hold them. Making them items
  means new set/stuff files (new content): not done. List (folder under entity/inventory/-equipment/):
  head (177):
    8_kaska_soldat_ruminia, beret_commando1, beret_sas2, budionovka, bul/fieldcap_m43, cap2_ger, cap2_grc,
    cap3_grc, cap4_grc, cap4_rus, cap_dutch_officer, cap_fra2, cap_ger_sidecap_lw, cap_grc, cap_ita_navy,
    cap_jap_snlf, cap_nkr, cap_pol_fieldcap43, cap_rus_radiohead, cap_sailor_jap, cap_usa_navy, cha_helmet,
    cha_oficer_cap29, dutch_knil/fieldcap1_knil, dutch_knil/fieldcap2_knil, dutch_knil/fieldcap3_knil,
    dutch_knil/helmet1_knil_flap, dutch_knil/helmet2_knil, dutch_knil/helmet2_knil_flap, eng/cap_eng_general,
    eng/cap_eng_keffiyeh, eng/cap_eng_pilot, eng/cap_eng_slouch, eng/helmet_eng_pilot, fieldcap1_chn,
    fieldcap1_hun, fieldcap2_chn, fieldcap2_ger, fieldcap2_nkr, fieldcap2_rus, fieldcap2_rus, fieldcap3_chn,
    fieldcap3_rus, fieldcap_chn, fieldcap_fin, fieldcap_ger_tank, fieldcap_nkr, fieldcap_rus_39,
    fra/cap_fra_beret_commando, fra/cap_fra_beret_tank, fra/cap_fra_beret_tank_officer, fra/cap_fra_chechia,
    fra/cap_fra_chechia_cover, fra/cap_fra_kepi_legion, fra/cap_fra_kepi_officer_colonial,
    fra/cap_fra_kepi_officer_hussars, fra/cap_fra_kepi_officer_legion, fra/cap_fra_kepi_officer_moroccan,
    fra/cap_fra_marine, fra/cap_fra_marine_officer, fra/cap_fra_radiohead, fra/cap_fra_sidecap,
    fra/cap_fra_sidecap_chasseur, fra/cap_fra_sidecap_chasseur_officer, fra/cap_fra_sidecap_colonial,
    fra/cap_fra_sidecap_officer, fra/cap_fra_sidecap_spahi, fra/helmet_fra_cover, fra/helmet_fra_goumier,
    fra/helmet_fra_m1, fra/helmet_fra_m1_2, fra/helmet_fra_m1_colonial, fra/helmet_fra_m26,
    fra/helmet_fra_m26_chasseur, fra/helmet_fra_m26_colonial, fra/helmet_fra_m26_ffl, fra/helmet_fra_m26_moroccan,
    fra/helmet_fra_m35_inf, fra/helmet_fra_m35_tank, fra/helmet_fra_mkii, fra/helmet_fra_pith,
    fra/helmet_fra_pith2, ger/cap_ger_m43_lw, ger/cap_ger_sc, ger/cap_ger_sql, ger/cap_ger_ss_ushanka,
    ger/fieldcap_ger_volkssturm, ger/head/helmet_ger_m40_ss2, ger/helmet_ger_m40_clean, ger/helmet_ger_m40_lw,
    ger/helmet_ger_medic, ger/helmet_ger_pilot, ger/mask_ger_afr, ger/mask_ger_sniper, helmet1_dutch,
    helmet1_fra_medic, helmet1_grc, helmet4_fin, helmet5_eng, helmet_airborne_usa2, helmet_eng_navy, helmet_fra,
    helmet_fra1, helmet_fra2, helmet_ger_ss2, helmet_pilot_rus, helmet_pilot_rus2, helmet_pilot_su, helmet_pol_43,
    helmet_rus_36, helmet_rus_ssh36, helmet_sov, helmet_sov_m, helmet_usa_marine, ita/cap_ita_alpini,
    ita/cap_ita_basco_mas, ita/cap_ita_bustina, ita/cap_ita_bustina_afr, ita/cap_ita_bus_officer,
    ita/cap_ita_bus_officer_afr, jap_radiohat, legion_cap1, navy_pilot_helmet, other/cap_civilian_hat,
    other/cigarette, other/glasses, other/sunglasses, pilothelmet_eng, pol/cap_pol_beret,
    pol/cap_pol_beret_officer, pol/cap_pol_fieldcap, pol/cap_pol_officer, pol/cap_pol_radiohead,
    pol/cap_pol_sidecap, pol/helmet_pol_pilot, pol/helmet_pol_tank, pol/helmet_pol_wz15, pol/helmet_pol_wz16,
    pol/helmet_pol_wz31, pol_fieldcap_wz37, pol_fieldcap_wz37radio, pol_helmet_adriana, pol_helmet_m16,
    pol_helmet_wz31, pol_rogatywka_wz36, pol_tank_helmet, radiocap_hun, radioman_hat1, radioman_hat2,
    rus/cap_rus_bud, rus/cap_rus_ushanka, rus/cap_rus_ushanka_down, rus/helmet_rus_para_goggles2,
    rus/helmet_rus_tank_goggles, rus/helmet_rus_tank_goggles2, snlf_helmet, tankhelmet_sov, usa/cap_usa_general,
    usa/cap_usa_jeepcap, usa/cap_usa_pilot, usa/cap_usa_radiohead, usa/cap_usa_usmc_radiohead,
    usa/helmet_usa_506th, usa/helmet_usa_506th_camo, usa/helmet_usa_506th_camo_nco,
    usa/helmet_usa_506th_camo_officer, usa/helmet_usa_506th_nco, usa/helmet_usa_506th_officer,
    usa/helmet_usa_clean, usa/helmet_usa_marine, usa/helmet_usa_medic, usa/helmet_usa_nco, usa/helmet_usa_net,
    usa/helmet_usa_officer, usa/helmet_usa_pilot, usa/helmet_usa_ranger_officer, winterhat_nkr
  body (12):
    ammobags, ammo_holster, bandoliers, body_armor_br02, dutch_gear, fra/fr_backpack, pol_knapsack, sovet-ammo,
    sovet-ammo2, tortoise_armor, usa/us_gasmask_bag, usa/us_musette
- Nothing was run in the game [T]. Test: drop 11 or more helmets and a pack (kill soldiers); the oldest should
  dissolve once 10 are on the ground; game.log clean on load (entitymanager.set reads the two new tag lines).

## Table

Breeds = how many breed files (mod over base) name the item. Group = entitymanager.set group after this job.
"defined" mod+base = the mod file replaces a base game file of the same name.

| kind   | item                         | folder          | defined  | breeds | group | before -> now |
|--------|------------------------------|-----------------|----------|--------|-------|------------------------------|
| gear   | ammo_ger                     | body            | mod      | 0      | equip | equip already |
| gear   | ammo_ger_rifle               | body            | mod      | 0      | equip | equip already |
| gear   | ammo_ger_smg                 | body            | mod      | 0      | equip | equip already |
| gear   | ammo_ger2                    | body            | mod      | 6      | equip | equip already |
| gear   | ammo_ger3                    | body            | mod      | 99     | equip | equip already |
| gear   | ammo_ger4                    | body            | mod      | 0      | equip | equip already |
| gear   | ammo_mg                      | body            | mod      | 0      | equip | equip already |
| gear   | ammo_pz                      | body            | mod      | 0      | equip | equip already |
| gear   | ammo_rus                     | body            | mod      | 42     | equip | equip already |
| gear   | ammo_us                      | body            | mod      | 5      | equip | equip already |
| gear   | ammo_us2                     | body            | mod      | 24     | equip | equip already |
| gear   | bandoliers                   | body            | mod      | 0      | equip | equip already |
| gear   | barrel_case                  | body            | mod      | 50     | equip | equip already |
| gear   | body_armor                   | body            | mod+base | 35     | equip | equip already |
| gear   | body_armor_br                | body            | mod      | 0      | equip | equip already |
| gear   | body_armor_fj                | body            | mod      | 0      | equip | equip already |
| gear   | dfr_gear2                    | body            | mod      | 0      | equip | equip already |
| gear   | franz-ammo1                  | body            | mod      | 0      | equip | equip already |
| gear   | garpun                       | body            | mod      | 2      | equip | none -> equip (fixed) |
| gear   | gebirgsjaeger_rucksack       | body            | mod      | 0      | equip | equip already |
| gear   | ger-rifle-ammo1              | body            | mod      | 0      | equip | equip already |
| gear   | ger-rifle-ammo2              | body            | mod      | 0      | equip | equip already |
| gear   | jelet_mac_gop_dark           | body            | mod      | 1      | equip | none -> equip (fixed) |
| gear   | kamikaze_bomb                | body            | mod+base | 1      | equip | equip already |
| gear   | medsumka                     | body            | mod      | 0      | equip | equip already |
| gear   | mgun_ammo                    | body            | mod      | 5      | equip | equip already |
| gear   | mochila_urss                 | body            | mod      | 15     | equip | equip already |
| gear   | ru_backpack_m1938            | body            | mod      | 0      | equip | equip already |
| gear   | ru_backpack_meshok           | body            | mod      | 18     | equip | equip already |
| gear   | ru_backpack_meshok2          | body            | mod      | 9      | equip | equip already |
| gear   | ru_roll                      | body            | mod      | 6      | equip | equip already |
| gear   | rzgruz_pnr_soldier           | body            | mod      | 0      | equip | equip already |
| gear   | sovet_ammo1                  | body            | mod      | 3      | equip | equip already |
| gear   | sovet-mesh                   | body            | mod      | 6      | equip | equip already |
| gear   | soviet_pack                  | body            | mod      | 16     | equip | equip already |
| gear   | us_haversack                 | body            | mod      | 0      | equip | equip already |
| gear   | us_haversack_shovel          | body            | mod      | 15     | equip | equip (shovel, untouched) |
| gear   | us_marine_haversack          | body            | mod      | 7      | equip | equip already |
| gear   | ita_pack1                    | packs           | mod      | 4      | equip | none -> equip (fixed) |
| gear   | ita_pack2                    | packs           | mod      | 0      | equip | none -> equip (fixed) |
| gear   | med_backpack                 | packs           | mod      | 0      | equip | none -> equip (fixed) |
| gear   | mg_backpack                  | packs           | mod      | 1      | equip | none -> equip (fixed) |
| helmet | fieldcap_ger_heer            | -equipment/head | mod      | 13     | equip | equip already |
| helmet | fieldcap_ger_heer_off        | -equipment/head | mod      | 0      | equip | equip already |
| helmet | helmet_ger_m38               | -equipment/head | mod      | 0      | equip | equip already |
| helmet | helmet_ger_m40               | -equipment/head | mod      | 68     | equip | equip already |
| helmet | helmet_ger_m40_fge           | -equipment/head | mod      | 23     | equip | equip already |
| helmet | helmet_ger_m40_grass         | -equipment/head | mod      | 15     | equip | equip already |
| helmet | helmet_ger_m40_ss            | -equipment/head | mod      | 23     | equip | equip already |
| helmet | helmet_ger_m40_wint          | -equipment/head | mod      | 0      | equip | equip already |
| helmet | helmet_ger_m40_wint2         | -equipment/head | mod      | 0      | equip | equip already |
| helmet | helmet_ger_m40_wire          | -equipment/head | mod      | 0      | equip | equip already |
| helmet | waffen_fieldcap              | -equipment/head | mod      | 4      | equip | equip already |
| helmet | waffen_fieldcap_camo         | -equipment/head | mod      | 5      | equip | equip already |
| helmet | waffen_fieldcap_off          | -equipment/head | mod      | 0      | equip | equip already |
| helmet | waffen_fieldcap_totenkopf    | -equipment/head | mod      | 3      | equip | equip already |
| helmet | waffen_helmet_camo           | -equipment/head | mod      | 69     | equip | equip already |
| helmet | waffen_helmet_lssah          | -equipment/head | mod      | 21     | equip | equip already |
| helmet | waffen_helmet_pe             | -equipment/head | mod      | 13     | equip | equip already |
| helmet | waffen_helmet_totenkopf      | -equipment/head | mod      | 28     | equip | equip already |
| helmet | 7_oficer_summer_ruminia      | head            | mod      | 0      | equip | equip already |
| helmet | 8_kaska_soldat_ruminia       | head            | mod      | 10     | equip | equip already |
| helmet | 9_beret_tankist_ruminia      | head            | mod      | 5      | equip | equip already |
| helmet | beret_commando               | head            | mod+base | 2      | equip | equip already |
| helmet | beret_eng                    | head            | base     | 1      | equip | equip already |
| helmet | beret_eng_comm               | head            | mod      | 6      | equip | equip already |
| helmet | beret_eng_para               | head            | mod      | 2      | equip | equip already |
| helmet | beret_eng_sas                | head            | mod      | 2      | equip | equip already |
| helmet | beret_eng1                   | head            | base     | 9      | equip | equip already |
| helmet | beret_eng2                   | head            | base     | 1      | equip | equip already |
| helmet | beret_sas                    | head            | base     | 4      | equip | equip already |
| helmet | cap_bul                      | head            | mod      | 0      | equip | equip already |
| helmet | cap_eng                      | head            | base     | 2      | equip | equip already |
| helmet | cap_eng_afr                  | head            | base     | 1      | equip | equip already |
| helmet | cap_eng_com                  | head            | mod      | 7      | equip | equip already |
| helmet | cap_eng_fs                   | head            | mod      | 0      | equip | equip already |
| helmet | cap_eng_off                  | head            | mod      | 2      | equip | equip already |
| helmet | cap_eng_radiohead            | head            | mod      | 1      | equip | equip already |
| helmet | cap_eng_tamoshanter          | head            | mod      | 7      | equip | equip already |
| helmet | cap_fin_m36                  | head            | mod      | 8      | equip | equip already |
| helmet | cap_fin_m36_officer          | head            | mod      | 2      | equip | equip already |
| helmet | cap_fin_m36_radiohead        | head            | mod      | 0      | equip | equip already |
| helmet | cap_fin_m36_tank             | head            | mod      | 1      | equip | equip already |
| helmet | cap_fin_m36_tank_officer     | head            | mod      | 1      | equip | equip already |
| helmet | cap_fin_officer              | head            | mod      | 1      | equip | equip already |
| helmet | cap_ger_off                  | head            | mod      | 6      | equip | equip already |
| helmet | cap_jap_off                  | head            | base     | 0      | equip | equip already |
| helmet | cap_jap_touka                | head            | mod      | 0      | equip | equip already |
| helmet | cap_rus_partisan             | head            | mod      | 4      | equip | equip already |
| helmet | cap_rus_partisan2            | head            | mod      | 5      | equip | equip already |
| helmet | cap1_ger                     | head            | base     | 4      | equip | equip already |
| helmet | cap1_jap                     | head            | base     | 1      | equip | equip already |
| helmet | cap1_rus                     | head            | base     | 7      | equip | equip already |
| helmet | cap1_usa                     | head            | base     | 4      | equip | equip already |
| helmet | cap2_bul                     | head            | mod      | 1      | equip | equip already |
| helmet | cap2_rus                     | head            | base     | 12     | equip | equip already |
| helmet | cap3_rus                     | head            | base     | 4      | equip | equip already |
| helmet | cook_cap                     | head            | base     | 0      | equip | equip already |
| helmet | extra_headcrab               | head            | base     | 0      | equip | equip already |
| helmet | fieldcap_eng                 | head            | base     | 11     | equip | equip already |
| helmet | fieldcap_ger                 | head            | base     | 13     | equip | equip already |
| helmet | fieldcap_ger_geb             | head            | mod      | 16     | equip | equip already |
| helmet | fieldcap_ger_heer            | head            | mod      | 13     | equip | equip already |
| helmet | fieldcap_ger_heer_off        | head            | mod      | 0      | equip | equip already |
| helmet | fieldcap_hun                 | head            | mod      | 1      | equip | equip already |
| helmet | fieldcap_jap                 | head            | base     | 0      | equip | equip already |
| helmet | fieldcap_rus                 | head            | base     | 23     | equip | equip already |
| helmet | fieldcap1_fin                | head            | mod      | 0      | equip | equip already |
| helmet | fieldcap1_ger                | head            | base     | 8      | equip | equip already |
| helmet | fieldcap1_jap                | head            | base     | 2      | equip | equip already |
| helmet | fieldcap1_rus                | head            | base     | 17     | equip | equip already |
| helmet | fieldcap2_fin                | head            | mod      | 0      | equip | equip already |
| helmet | fieldcap2_ger                | head            | base     | 3      | equip | equip already |
| helmet | fieldcap2_hun                | head            | mod      | 0      | equip | equip already |
| helmet | fieldcap3_ger                | head            | base     | 10     | equip | equip already |
| helmet | fieldcap3_hun                | head            | mod      | 8      | equip | equip already |
| helmet | hachimaki_1                  | head            | mod      | 1      | equip | equip already |
| helmet | hachimaki_2                  | head            | mod      | 0      | equip | equip already |
| helmet | helm_eich                    | head            | mod      | 0      | equip | equip already |
| helmet | helmet_airborne_usa          | head            | base     | 3      | equip | equip already |
| helmet | helmet_airborne_usa1         | head            | mod      | 0      | equip | equip already |
| helmet | helmet_eng_1                 | head            | mod      | 0      | equip | equip already |
| helmet | helmet_eng_2                 | head            | mod      | 0      | equip | equip already |
| helmet | helmet_eng_3                 | head            | mod      | 0      | equip | equip already |
| helmet | helmet_eng_cover             | head            | mod      | 0      | equip | equip already |
| helmet | helmet_eng_medic             | head            | mod      | 0      | equip | equip already |
| helmet | helmet_eng_mk3               | head            | mod      | 0      | equip | equip already |
| helmet | helmet_eng_mk3b              | head            | mod      | 0      | equip | equip already |
| helmet | helmet_eng_mk3c              | head            | mod      | 2      | equip | equip already |
| helmet | helmet_eng_para_camo         | head            | mod      | 26     | equip | equip already |
| helmet | helmet_fin_m16               | head            | mod      | 9      | equip | equip already |
| helmet | helmet_fin_m38               | head            | mod      | 1      | equip | equip already |
| helmet | helmet_fin_m40               | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ger_afr               | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ger_gray_ss           | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ger_m38_cover         | head            | mod      | 42     | equip | equip already |
| helmet | helmet_ger_m40_camo          | head            | mod      | 4      | equip | equip already |
| helmet | helmet_ger_m40_camo_foliage  | head            | mod      | 8      | equip | equip already |
| helmet | helmet_ger_m40_medic         | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ger_oak_leaf_b_autumn | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ger_platane_autumn    | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ger_sniper            | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ger_ss                | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ger_sturm             | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ger_w1                | head            | mod      | 0      | equip | equip already |
| helmet | helmet_heer_camo             | head            | mod      | 81     | equip | equip already |
| helmet | helmet_heer_camo_mix         | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ita_m33               | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ita_m33_afr           | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ita_m33_alpini        | head            | mod      | 7      | equip | equip already |
| helmet | helmet_ita_m33_bersaglieri   | head            | mod      | 5      | equip | equip already |
| helmet | helmet_ita_m33_clean         | head            | mod      | 1      | equip | equip already |
| helmet | helmet_ita_m33_mas           | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ita_m33_medic         | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ita_para              | head            | mod      | 5      | equip | equip already |
| helmet | helmet_ita_pith              | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ita_pith_bersaglieri  | head            | mod      | 0      | equip | equip already |
| helmet | helmet_ita_tank              | head            | mod      | 6      | equip | equip already |
| helmet | helmet_jap                   | head            | base     | 1      | equip | equip already |
| helmet | helmet_japmc                 | head            | mod      | 2      | equip | equip already |
| helmet | helmet_japmc1                | head            | mod      | 0      | equip | equip already |
| helmet | helmet_japmc2                | head            | mod      | 0      | equip | equip already |
| helmet | helmet_japmc2_net            | head            | mod      | 0      | equip | equip already |
| helmet | helmet_japmc3                | head            | mod      | 0      | equip | equip already |
| helmet | helmet_japmc4                | head            | mod      | 0      | equip | equip already |
| helmet | helmet_japmc5                | head            | mod      | 0      | equip | equip already |
| helmet | helmet_japmc6                | head            | mod      | 4      | equip | equip already |
| helmet | helmet_japmc7                | head            | mod      | 0      | equip | equip already |
| helmet | helmet_japmc8                | head            | mod      | 4      | equip | equip already |
| helmet | helmet_japmc9                | head            | mod      | 4      | equip | equip already |
| helmet | helmet_lw_splitter           | head            | mod      | 0      | equip | equip already |
| helmet | helmet_marine_usa            | head            | base     | 34     | equip | equip already |
| helmet | helmet_novice                | head            | base     | 19     | equip | equip already |
| helmet | helmet_paratrooper           | head            | base     | 5      | equip | equip already |
| helmet | helmet_paratrooper_w         | head            | mod      | 0      | equip | equip already |
| helmet | helmet_rus_para_goggles      | head            | mod      | 6      | equip | equip already |
| helmet | helmet_rus_pilot             | head            | mod      | 0      | equip | equip already |
| helmet | helmet_rus_ssh40_cover_camo  | head            | mod      | 30     | equip | equip already |
| helmet | helmet_sniper_fin            | head            | mod      | 1      | equip | equip already |
| helmet | helmet_usa_para              | head            | mod      | 21     | equip | equip already |
| helmet | helmet_usa_para_nco          | head            | mod      | 3      | equip | equip already |
| helmet | helmet_usa_ranger            | head            | mod      | 21     | equip | equip already |
| helmet | helmet_usa_ranger_nco        | head            | mod      | 2      | equip | equip already |
| helmet | helmet_usa_w                 | head            | base     | 1      | equip | equip already |
| helmet | helmet1_bul                  | head            | mod      | 11     | equip | equip already |
| helmet | helmet1_eng                  | head            | base     | 6      | equip | equip already |
| helmet | helmet1_eng_w                | head            | base     | 1      | equip | equip already |
| helmet | helmet1_fin                  | head            | mod      | 0      | equip | equip already |
| helmet | helmet1_ger                  | head            | base     | 7      | equip | equip already |
| helmet | helmet1_hun                  | head            | mod      | 12     | equip | equip already |
| helmet | helmet1_jap                  | head            | base     | 3      | equip | equip already |
| helmet | helmet1_jap_w                | head            | base     | 1      | equip | equip already |
| helmet | helmet1_rus                  | head            | base     | 66     | equip | equip already |
| helmet | helmet1_rus_w                | head            | base     | 1      | equip | equip already |
| helmet | helmet1_usa                  | head            | base     | 5      | equip | equip already |
| helmet | helmet2_bul                  | head            | mod      | 0      | equip | equip already |
| helmet | helmet2_eng                  | head            | base     | 62     | equip | equip already |
| helmet | helmet2_ger                  | head            | base     | 2      | equip | equip already |
| helmet | helmet2_hun                  | head            | mod      | 0      | equip | equip already |
| helmet | helmet2_jap                  | head            | base     | 3      | equip | equip already |
| helmet | helmet2_rus                  | head            | base     | 2      | equip | equip already |
| helmet | helmet2_usa                  | head            | base     | 4      | equip | equip already |
| helmet | helmet3_fin                  | head            | mod      | 0      | equip | equip already |
| helmet | helmet3_ger                  | head            | base     | 1      | equip | equip already |
| helmet | helmet3_hun                  | head            | mod      | 0      | equip | equip already |
| helmet | helmet3_jap                  | head            | base     | 0      | equip | equip already |
| helmet | helmet4_eng                  | head            | mod      | 0      | equip | equip already |
| helmet | helmet4_ger                  | head            | base     | 10     | equip | equip already |
| helmet | helmet4_usa                  | head            | base     | 36     | equip | equip already |
| helmet | helmet5_fin                  | head            | mod      | 0      | equip | equip already |
| helmet | helmet5_ger                  | head            | base     | 4      | equip | equip already |
| helmet | helmet6_ger                  | head            | mod+base | 1      | equip | equip already |
| helmet | jap_army_helmet_para         | head            | mod      | 12     | equip | equip already |
| helmet | jap_army_helmet1             | head            | mod      | 0      | equip | equip already |
| helmet | jap_army_helmet1_hatimaki    | head            | mod      | 1      | equip | equip already |
| helmet | jap_army_helmet10            | head            | mod      | 0      | equip | equip already |
| helmet | jap_army_helmet10_hatimaki   | head            | mod      | 0      | equip | equip already |
| helmet | jap_army_helmet11            | head            | mod      | 10     | equip | equip already |
| helmet | jap_army_helmet11_hatimaki   | head            | mod      | 0      | equip | equip already |
| helmet | jap_army_helmet12_sf         | head            | mod      | 0      | equip | equip already |
| helmet | jap_army_helmet2             | head            | mod      | 2      | equip | equip already |
| helmet | jap_army_helmet2_net         | head            | mod      | 12     | equip | equip already |
| helmet | jap_army_helmet3             | head            | mod      | 6      | equip | equip already |
| helmet | jap_army_helmet3_hatimaki    | head            | mod      | 0      | equip | equip already |
| helmet | jap_army_helmet4             | head            | mod      | 24     | equip | equip already |
| helmet | jap_army_helmet4_hatimaki    | head            | mod      | 0      | equip | equip already |
| helmet | jap_army_helmet5             | head            | mod      | 8      | equip | equip already |
| helmet | jap_army_helmet5_hatimaki    | head            | mod      | 0      | equip | equip already |
| helmet | jap_army_helmet6             | head            | mod      | 23     | equip | equip already |
| helmet | jap_army_helmet6_hatimaki    | head            | mod      | 1      | equip | equip already |
| helmet | jap_army_helmet7             | head            | mod      | 4      | equip | equip already |
| helmet | jap_army_helmet7_hatimaki    | head            | mod      | 0      | equip | equip already |
| helmet | jap_army_helmet8             | head            | mod      | 2      | equip | equip already |
| helmet | jap_army_helmet8_hatimaki    | head            | mod      | 0      | equip | equip already |
| helmet | jap_army_helmet9             | head            | mod      | 4      | equip | equip already |
| helmet | jap_army_helmet9_hatimaki    | head            | mod      | 0      | equip | equip already |
| helmet | japarmy_cap_goggles          | head            | mod      | 0      | equip | equip already |
| helmet | japarmy_cap_hohei_nanpou1    | head            | mod      | 0      | equip | equip already |
| helmet | japarmy_cap_hohei_nanpou2    | head            | mod      | 0      | equip | equip already |
| helmet | japarmy_cap_hohei1           | head            | mod      | 0      | equip | equip already |
| helmet | japarmy_cap_hohei2           | head            | mod      | 10     | equip | equip already |
| helmet | japarmy_cap_igcap1           | head            | mod      | 3      | equip | equip already |
| helmet | japarmy_cap_igcap2           | head            | mod      | 0      | equip | equip already |
| helmet | japarmy_cap_radiohat         | head            | mod      | 0      | equip | equip already |
| helmet | japarmy_officer_cap1         | head            | mod      | 3      | equip | equip already |
| helmet | japarmy_officer_cap2         | head            | mod      | 0      | equip | equip already |
| helmet | jappilot_cap                 | head            | mod      | 0      | equip | equip already |
| helmet | radioman_hat                 | head            | base     | 17     | equip | equip already |
| helmet | rw_cap                       | head            | base     | 12     | equip | equip already |
| helmet | snlf_cap1                    | head            | mod      | 0      | equip | equip already |
| helmet | snlf_cap2                    | head            | mod      | 0      | equip | equip already |
| helmet | snlf_officer_cap             | head            | mod      | 0      | equip | equip already |
| helmet | snlf_tropical                | head            | mod      | 0      | equip | equip already |
| helmet | tank_cap1_ger                | head            | base     | 14     | equip | equip already |
| helmet | tank_cap2_ger                | head            | base     | 7      | equip | equip already |
| helmet | tank_cap2_ss                 | head            | mod      | 5      | equip | equip already |
| helmet | tankhelmet_jap               | head            | base     | 0      | equip | equip already |
| helmet | tankhelmet_jap_old           | head            | mod      | 4      | equip | equip already |
| helmet | tankhelmet_rus               | head            | base     | 10     | equip | equip already |
| helmet | tankhelmet_usa               | head            | base     | 9      | equip | equip already |
| helmet | tankhelmet2_hun              | head            | mod      | 0      | equip | equip already |
| helmet | usmc-cap1                    | head            | base     | 6      | equip | equip already |
| helmet | warden_furcap                | head            | mod+base | 0      | equip | equip already |
| helmet | winterhat                    | head            | base     | 10     | equip | equip already |

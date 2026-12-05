# RobZ single-player missions: unit models, ammunition loads and texture variants

Date: 2026-12-05 (wave 23, job spmissions). Status: data changed, nothing loaded in the game yet [T].

Owner 2026-12-05: "Update the unit models and ammo loads in singleplayer missions so they arent broken. You can drop
the unsupported from the mission locals", then: "for the single player things the tex mods may have broken too".

## 1. What was checked

- The 51 single-player missions the mod ships: resource/map/single/<campaign>/<mission>/0.mi (50 skirmish missions
  and the tutorial), plus the two base-game files the tutorial includes (skirmish_units(tutorial).mi and
  skirmish_script(tutorial).mi). The map files of these missions come from the base paks and were not changed.
- Every reference, resolved with the mod laid over the base game: {Entity} names (any .def), {Human} breeds
  (set/breed/<path>.set), inventory {item} tags (stuff lookup by tags), weapon fillings, {item 0x..} links,
  LastItem, Skin, Weapon, helper entities, with_item.
  References: 279359 before, 279290 after (69 ammunition lines out).
- Ammunition kind: every shell and machine gun item in a vehicle or gun inventory against the weapons of that unit
  (def {weapon} lines, includes, {from} chain of the weapon, plus a mission weapon on the unit). An item fits when
  its tags hold every tag of the weapon {filling}.
- Texture variants: every {TexMod} line (12237 before the texture fix, 12233 after) against the unit it sits on
  now. Engine rule [V code read: gem/render/eViewTexMod.cpp:114-168, gem/anim/eSkeletonTexMod.cpp:149]: the
  variant must be one of the "<texture>#<variant>" pictures of the model textures, else the engine clears it and
  the default skin shows, with no message. A per-texture entry {"<texture>" "<variant>"} is dropped when the model
  does not use that texture. Soldiers: skin from the mission {Skin} or the breed skin.
- Scripts (scratch, not shipped): E:/arsenal-tmp/wave23/spmissions/ scan.js (references), wrongkind.js and plan.js
  (ammunition), texcheck.js (texture variants), fix.js and fix2.js (the edits), fix-log.json (every edit).
- The texture check is a file read, not the engine: on the base-game copies of the missions it flags 21 of 7892
  lines (barricades, fuel drums, a worker), so a few findings below may be read gaps [I].

## 2. Rules used

- Renamed breed (same name with a side prefix, e.g. mp/ger/volksgren_rifle -> mp/ger/ger_volksgren_rifle): current
  name [I, name match]. No such breed exists in the base game or in the mod git history: leftovers of an older
  RobZ.
- Breed or entity with no current copy: closest current unit of the same army and role, by the mission date where
  the breed is split by year [I]. Nothing was invented; every target exists in the mod.
- Ammunition line no weapon of the unit takes: the unit def item of the same round class (AP family, APCR, HE,
  HEAT, smoke, MG). Count = def count minus what the inventory already holds of that item; 0 or less = line out.
  A round class the def does not have for that gun (for example APCR for a 75 mm Sherman) = line out, the load
  follows the def. A plain "bulletNN ap" = the def AP item with the largest count. Valid lines were not touched,
  valid custom counts kept. Cell positions kept [T: a bigger item may not fit its old cell].
- Unit def itself broken (its own default items are not taken by its weapons) or the MG is a mission item: line
  left as it is, listed in 6.
- Every changed line ends with "; 2026-12-05 owner: ..." and the old value; a line taken out becomes a comment
  that names the old item (braces left out). Byte-safe edits (latin1, line ends kept, exact anchors).

## 3. Breeds (243 soldiers in 24 missions)

| old breed                      | now                                | how      | n  | missions            |
|--------------------------------|------------------------------------|----------|----|---------------------|
| eng/para5                      | eng/eng_paratroopr_em2             | role [I] | 1  | 00b_eng-falaise     |
| eng/rifle_grenadier            | eng/eng_rifle_grenadier            | name     | 6  | 01_eng-battleaxe +3 |
| ger/fallschirm_fgsc_42         | ger/fallschirm_fg_42               | role [I] | 1  | 02_usa-carentan     |
| ger/fallschirm_fgsc_43         | ger/fallschirm_fg_43               | role [I] | 1  | 02b_ger-namur       |
| ger/fallschirm_pzfst           | ger/ger_fallschirm_rifle           | role [I] | 1  | 02_usa-carentan     |
| ger/fallschirm_pzfst_stg       | ger/ger_fallschirm_pzfst_stg       | name     | 2  | 02b_usa-bastogne    |
| ger/fallschirm_sl              | ger/ger_fallschirm_sl              | name     | 4  | 02_usa-carentan +3  |
| ger/fallschirm_smg_40          | ger/fallschirm_sl_asst_smg         | role [I] | 4  | 02b_eng-husky       |
| ger/fallschirm_stg             | ger/ger_fallschirm_pzfst_stg       | role [I] | 18 | 02b_usa-bastogne +3 |
| ger/gebirgsjager1              | ger/gebirgsjager_sa                | role [I] | 2  | 05_rus-debrecen     |
| ger/gebirgsjager1              | ger/gebirgsjager_sa_41             | role [I] | 2  | 02b_rus-sevastopol  |
| ger/gebirgsjager_sl_asst_stg   | ger/ger_gebirgsjager_sl_asst_stg   | name     | 1  | 02_usa-carentan     |
| ger/gebirgsjager_sl_stg        | ger/ger_gebirgsjager_sl_stg        | name     | 1  | 02_usa-carentan     |
| ger/grenadier_pzfst            | ger/ger_grenadier_pzfst            | name     | 1  | 01_rus-smolensk     |
| ger/grenadier_stg              | ger/ger_grenadier_stg              | name     | 1  | 00b_usa-hurtgen     |
| ger/mgun2                      | ger/grenadier_mg_39                | role [I] | 16 | 01_eng-battleaxe    |
| ger/sniper2_early              | ger/ger_sniper_vet                 | role [I] | 1  | 02b_ger-namur       |
| ger/sturmovik2_39              | ger/sturmovik2                     | role [I] | 13 | 01b_usa-bocage +1   |
| ger/sturmovik2_39              | ger/sturmovik2_41                  | role [I] | 6  | 02_eng-torch        |
| ger/sturmovik4b_41             | ger/sturmovik2_41                  | role [I] | 1  | 00b_ger-gazala      |
| ger/sturmovik_40               | ger/sturmovik5b                    | role [I] | 16 | 01b_usa-bocage +6   |
| ger/sturmovik_sl               | ger/sturmovik_sl_40                | role [I] | 2  | 02_usa-carentan +1  |
| ger/volksgren_mg               | ger/ger_volksgren_mg               | name     | 3  | 01_usa-overlord +1  |
| ger/volksgren_mg_asst2         | ger/ger_volksgren_mg_asst2         | name     | 1  | 02_usa-carentan     |
| ger/volksgren_pzfst2           | ger/ger_volksgren_pzfst2           | name     | 2  | 01_usa-overlord +1  |
| ger/volksgren_rifle            | ger/ger_volksgren_rifle            | name     | 31 | 00b_usa-hurtgen +4  |
| ger/volksgren_sa               | ger/ger_volksgren_sa               | name     | 4  | 01_usa-overlord +1  |
| ger/volksgren_sl_asst          | ger/ger_volksgren_sl_asst          | name     | 1  | 01_usa-overlord     |
| ger/volksgren_sl_stg           | ger/ger_volksgren_sl_stg           | name     | 2  | 01_usa-overlord +1  |
| ger/volksgren_smg              | ger/ger_volksgren_smg              | name     | 14 | 00b_usa-hurtgen +2  |
| ger/volksgren_stg44            | ger/ger_volksgren_stg44            | name     | 2  | 02_usa-carentan +1  |
| ger_ss/fallschirm_fgsc_43      | ger/fallschirm_fg_43               | role [I] | 4  | 02b_ger-namur       |
| jap/elite_takasago_smg2        | jap/jap_elite_takasago_smg2        | name     | 2  | 04_usa-philippines  |
| rus/elite5b                    | rus/elite_40                       | role [I] | 11 | 01_jap-khalkhingol  |
| rus/sturmovik3_42              | rus/sturmovik4b                    | role [I] | 2  | 02_rus-koenigsberg  |
| rus_guard/sniper               | rus_guard/guard_sniper_mosin       | role [I] | 1  | 01_rus-smolensk     |
| rus_guard/sniper3              | rus_guard/guard_sniper_svtscope    | role [I] | 4  | 00b_rus-iskra +3    |
| usa/elite3b_asst               | usa/usa_elite_101st_para3b_asst    | role [I] | 1  | 05_usa-avalanche    |
| usa/elite_101st_para           | usa/usa_elite_101st_para           | name     | 26 | 01_usa-overlord +1  |
| usa/elite_101st_para2          | usa/usa_elite_101st_para_sgt       | role [I] | 7  | 02_usa-carentan     |
| usa/elite_101st_para3          | usa/usa_elite_101st_para3          | name     | 1  | 02_usa-carentan     |
| usa/elite_101st_para3b         | usa/usa_elite_101st_para3b         | name     | 2  | 01_usa-overlord +1  |
| usa/elite_101st_para4          | usa/usa_elite_101st_para4          | name     | 1  | 02_usa-carentan     |
| usa/elite_101st_para_grenadier | usa/usa_elite_101st_para_grenadier | name     | 1  | 02_usa-carentan     |
| usa/elite_101st_para_sgt       | usa/usa_elite_101st_para_sgt       | name     | 1  | 02_usa-carentan     |
| usa/elite_101st_parab          | usa/usa_elite_101st_parab          | name     | 8  | 01_usa-overlord +1  |
| usa/radioman_155               | usa/usa_radioman_155               | name     | 1  | 04_usa-philippines  |
| usa/radioman_240               | usa/usa_radioman_240               | name     | 1  | 02_usa-carentan     |
| usa/rifle_grenadier            | usa/usa_rifle_grenadier            | name     | 3  | 01_usa-overlord +1  |
| usa/sturmovik_sniper           | usa/usa_ranger_sniper              | role [I] | 5  | 00b_usa-hurtgen +4  |

## 4. Vehicles, crew places, reinforcement pictures and texts

- cruisermk1 and cruisermk3 (removed, "[removed - unit not in 1.30.10]" in set/multiplayer/units/eng/vehicles_40,
  41, 45.set) -> crusaderi [I]: the British 2-pounder cruiser tank of 1941. 01_eng-battleaxe (0x802c, 0xe002),
  04_eng-tobruk (0xc054, 0xc0ad), 01b_jap-burma (0xe800, 0x8801, enemy tanks; a Stuart would be the historical
  pick there, see the records).
- Crusader I has no place "gunner4": the three crew links to it go to "seat1" (battleaxe 0xa024, tobruk 0xc0ab,
  burma 0xb001).
- Reinforcement pictures {image cruisermk1 / cruisermk3} -> {image crusaderi} (battleaxe 2, tobruk 2).
- Mission texts (localization/mission/single/03_eng-skirmish/01_eng-battleaxe.lng reinf_14, reinf_15;
  04_eng-tobruk.lng reinf_13, reinf_14): "Mk.I Cruiser" and "Mk.III Cruiser" -> "Crusader Mk.I", comment above each.
  Both reinforcement slots keep their score (500 and 600 points).

## 5. Item names (5 lines)

| mission             | line  | unit     | old                         | now                             |
|---------------------|-------|----------|-----------------------------|---------------------------------|
| 04_usa-philippines  | 17981 | chi-ha47 | bullet47 jap ap ammo 30     | bullet47 jap aphe ammo 30       |
| 01b_jap-burma       | 4301  | chi-ha47 | bullet47 jap ap ammo 30     | bullet47 jap aphe ammo 30       |
| 01b_jap-burma       | 5046  | chi-ha47 | bullet47 jap ap ammo 30     | bullet47 jap aphe ammo 30       |
| 03_ger-marketgarden | 16212 | pz4h     | bullet75 ger heat ammo 5    | bullet75 ger heatc ammo 5       |
| 00b_ger-gazala      | 21669 | helper   | mg_mauzer belt ammo (typo)  | mg_mauser belt ammo             |

The chi-ha47 lines keep 30: with the aphe 44 already there the AP load is 74, the def total.

## 6. Ammunition (370 wrong-kind lines: 273 replaced, 69 out, 28 left)

| unit            | old item                | now                         | count | lines |
|-----------------|-------------------------|-----------------------------|-------|-------|
| achilles        | bullet76 ap ammo        | bullet76 eng apcbc ammo     | 27    | 2     |
| achilles        | bullet76 apcr ammo      | bullet76 eng apds ammo      | 4     | 2     |
| chi-to          | bullet75 ap ammo        | bullet75 japl aphe ammo     | 30    | 1     |
| chi-to          | bullet75 apcr ammo      | dropped                     | -     | 1     |
| chi-to          | bullet75 fg ammo        | bullet75 japl fg ammo       | 32    | 1     |
| chi-to          | mgun ammo               | type99_mag ammo             | 600   | 1     |
| degtyarev_stan  | mgun ammo               | rus_mg_belt ammo            | 800   | 2     |
| gaz67b          | dt29_mag ammo           | dropped                     | -     | 1     |
| gaz67b          | dt29_mag ammo           | rus_mg_belt ammo            | 1300  | 1     |
| ho-ha3mgun      | type100_mag ammo        | dropped                     | -     | 3     |
| kubel_mgun      | mgun ammo               | mg_mauser belt ammo         | 700   | 1     |
| lvt4            | bullet75 fg ammo        | bullet75 usm8 fg ammo       | 30    | 4     |
| lvt4            | bullet75 us fg art ammo | bullet75 usm8 fg ammo       | 30    | 4     |
| lvt4            | mgun ammo               | springfield_belt ammo       | 200   | 4     |
| m10wolverine    | bullet76 ap ammo        | bullet76 us3inch apcbc ammo | 36    | 6     |
| m10wolverine    | bullet76 apcr ammo      | bullet76 us3inch hvap ammo  | 4     | 6     |
| m10wolverine    | bullet76 eng fg ammo    | bullet76 us3inch fg ammo    | 13    | 6     |
| m10wolverine    | bullet76 us ap ammo     | bullet76 us3inch apcbc ammo | 36    | 2     |
| m10wolverine    | bullet76 us apcbc ammo  | dropped                     | -     | 2     |
| m10wolverine    | bullet76 us fg ammo     | bullet76 us3inch fg ammo    | 13    | 2     |
| m10wolverine    | bullet76 us hvap ammo   | bullet76 us3inch hvap ammo  | 4     | 1     |
| m10wolverine    | mgun ammo               | dropped                     | -     | 6     |
| m18             | bullet76 ap ammo        | bullet76 us apcbc ammo      | 28    | 2     |
| m18             | bullet76 apcr ammo      | bullet76 us hvap ammo       | 4     | 2     |
| m18             | bullet76 eng fg ammo    | bullet76 us fg ammo         | 13    | 2     |
| m26_pershing    | bullet90 ap ammo        | bullet90 us apcbc ammo      | 45    | 1     |
| m26_pershing    | bullet90 apcr ammo      | bullet90 us hvap ammo       | 4     | 1     |
| m26_pershing    | bullet90 fg ammo        | bullet90 us fg ammo         | 25    | 1     |
| m26_pershing    | mgun ammo               | springfield_belt ammo       | 500   | 1     |
| m26e4           | bullet90 ap ammo        | bullet90 usl apcbc ammo     | 45    | 1     |
| m26e4           | bullet90 apcr ammo      | bullet90 usl hvap ammo      | 4     | 1     |
| m26e4           | bullet90 fg ammo        | bullet90 usl fg ammo        | 25    | 1     |
| m26e4           | mgun ammo               | springfield_belt ammo       | 500   | 1     |
| m3              | rus_mg_belt ammo        | dropped                     | -     | 4     |
| m36             | bullet90 ap ammo        | bullet90 us apcbc ammo      | 32    | 1     |
| m36             | bullet90 apcr ammo      | bullet90 us hvap ammo       | 4     | 1     |
| m36             | bullet90 fg ammo        | bullet90 us fg ammo         | 11    | 1     |
| m3_eng          | mgun ammo               | dropped                     | -     | 3     |
| m3_eng          | springfield_belt ammo   | dropped                     | -     | 6     |
| m3_usa          | mgun ammo               | dropped                     | -     | 3     |
| m3_usa          | springfield_belt ammo   | dropped                     | -     | 4     |
| m3_usa          | springfield_belt ammo   | hmgun ammo                  | 200   | 1     |
| m4a3_105        | bullet105 fg ammo       | bullet105 us fg ammo        | 50    | 1     |
| m4a3_105        | mgun ammo               | springfield_belt ammo       | 450   | 1     |
| m4a3_75         | bullet75 ap ammo        | bullet75 us apcbc ammo      | 28    | 10    |
| m4a3_75         | bullet75 apcr ammo      | dropped                     | -     | 10    |
| m4a3_75         | bullet75 fg ammo        | bullet75 us fg ammo         | 55    | 10    |
| m4a3_75         | mgun ammo               | springfield_belt ammo       | 450   | 10    |
| m4a3e2_jumbo    | bullet75 ap ammo        | bullet75 us apcbc ammo      | 27    | 2     |
| m4a3e2_jumbo    | bullet75 apcr ammo      | dropped                     | -     | 2     |
| m4a3e2_jumbo    | bullet75 fg ammo        | bullet75 us fg ammo         | 40    | 2     |
| m4a3e2_jumbo    | mgun ammo               | springfield_belt ammo       | 450   | 2     |
| m4a3e2_jumbo_76 | bullet76 ap ammo        | bullet76 us apcbc ammo      | 32    | 1     |
| m4a3e2_jumbo_76 | bullet76 apcr ammo      | bullet76 us hvap ammo       | 4     | 1     |
| m4a3e2_jumbo_76 | bullet76 eng fg ammo    | bullet76 us fg ammo         | 25    | 1     |
| m4a3e2_jumbo_76 | mg_mauser belt ammo     | springfield_belt ammo       | 450   | 1     |
| m4a3e2_jumbo_76 | mgun ammo               | springfield_belt ammo       | 450   | 1     |
| m4a3e8          | bullet76 ap ammo        | bullet76 us apcbc ammo      | 28    | 4     |
| m4a3e8          | bullet76 apcr ammo      | bullet76 us hvap ammo       | 2     | 4     |
| m4a3e8          | bullet76 eng fg ammo    | bullet76 us fg ammo         | 36    | 4     |
| m4a3e8          | mgun ammo               | springfield_belt ammo       | 600   | 4     |
| m4a4            | bullet75 ap ammo        | bullet75 us eng apcbc ammo  | 38    | 2     |
| m4a4            | bullet75 apcr ammo      | dropped                     | -     | 2     |
| m4a4            | bullet75 fg ammo        | bullet75 us fg ammo         | 58    | 2     |
| m4a4            | hmgun ammo              | dropped                     | -     | 3     |
| m4a4            | hmgun ammo              | springfield_belt ammo       | 2350  | 2     |
| m4a4            | mgun ammo               | dropped                     | -     | 2     |
| m4a4_firefly    | bullet76 apcr ammo      | bullet76 eng apds ammo      | 4     | 1     |
| m4a4_firefly    | hmgun ammo              | dropped                     | -     | 5     |
| m4a4_firefly    | hmgun ammo              | springfield_belt ammo       | 500   | 2     |
| m4a4_tulip      | hmgun ammo              | springfield_belt ammo       | 350   | 1     |
| m7              | bullet105 fg ammo       | bullet105 us fg ammo        | 12    | 4     |
| m7_eng          | bullet105 fg ammo       | bullet105 us fg ammo        | 12    | 3     |
| m8              | bullet75 fg ammo        | bullet75 usm8 fg ammo       | 30    | 4     |
| m8              | bullet75 us fg art ammo | bullet75 usm8 fg ammo       | 30    | 2     |
| m8grayhound     | bullet37 ap ammo        | bullet37 us ap ammo         | 40    | 3     |
| m8grayhound     | bullet37 apcr ammo      | dropped                     | -     | 3     |
| m8grayhound     | bullet37 fg ammo        | bullet37 us fg ammo         | 40    | 3     |
| m8grayhound     | mgun ammo               | springfield_belt ammo       | 300   | 3     |
| np_m5cannon     | bullet76 us ap ammo     | bullet76 us3inch ap ammo    | 4     | 1     |
| np_m5cannon     | bullet76 us apcbc ammo  | bullet76 us3inch apcbc ammo | 5     | 1     |
| np_m5cannon     | bullet76 us fg ammo     | bullet76 us3inch fg ammo    | 5     | 1     |
| np_m5cannon     | bullet76 us hvap ammo   | bullet76 us3inch hvap ammo  | 4     | 1     |
| pz4h            | bullet75 ap ammo        | bullet75 ger apcbc ammo     | 39    | 9     |
| pz4h            | bullet75 apcr ammo      | bullet75 ger apcr ammo      | 2     | 9     |
| pz4h            | bullet75 fg ammo        | bullet75 ger fg ammo        | 40    | 9     |
| pz4h            | mgun ammo               | mg_mauser belt ammo         | 950   | 9     |
| pz5g            | bullet75 ap ammo        | bullet75 gerl apcbc ammo    | 37    | 7     |
| pz5g            | bullet75 apcr ammo      | bullet75 gerl apcr ammo     | 4     | 7     |
| pz5g            | bullet75 fg ammo        | bullet75 gerl fg ammo       | 41    | 7     |
| pz5g            | mgun ammo               | mg_mauser belt ammo         | 850   | 6     |
| pz6bh           | bullet88 ap ammo        | bullet88 gerl apcbc ammo    | 40    | 3     |
| pz6bh           | bullet88 apcr ammo      | dropped                     | -     | 3     |
| pz6bh           | bullet88 eng fg ammo    | bullet88 gerl fg ammo       | 40    | 3     |
| pz6bh           | bullet88 ger apcbc ammo | bullet88 gerl apcbc ammo    | 40    | 1     |
| pz6bh           | bullet88 ger apcr ammo  | dropped                     | -     | 1     |
| pz6bh           | bullet88 ger fg ammo    | bullet88 gerl fg ammo       | 40    | 1     |
| pz6bh           | mgun ammo               | mg_mauser belt ammo         | 3550  | 2     |
| pz6e            | bullet88 ap ammo        | bullet88 ger apcbc ammo     | 43    | 3     |
| pz6e            | bullet88 apcr ammo      | bullet88 ger apcr ammo      | 2     | 3     |
| pz6e            | bullet88 eng fg ammo    | bullet88 ger fg ammo        | 41    | 3     |
| pz6e            | mgun ammo               | mg_mauser belt ammo         | 1750  | 2     |
| r12             | mgun ammo               | mg_mauser drum ammo         | 500   | 1     |
| sdkfz223        | mgun ammo               | mg_mauser belt ammo         | 850   | 4     |
| sdkfz251_1      | mgun ammo               | mg_mauser drum ammo         | 2500  | 5     |
| stug3g          | bullet75 ap ammo        | bullet75 ger apcbc ammo     | 24    | 2     |
| stug3g          | bullet75 apcr ammo      | bullet75 ger apcr ammo      | 2     | 2     |
| stug3g          | bullet75 fg ammo        | bullet75 ger fg ammo        | 22    | 2     |
| stug3g          | mgun ammo               | mg_mauser belt ammo         | 700   | 2     |
| stuh42          | bullet105 apcr ammo     | dropped                     | -     | 1     |
| stuh42          | bullet105 fg ammo       | bullet105 ger fg ammo       | 14    | 1     |
| type93scout     | type97_mag ammo         | dropped                     | -     | 2     |
| type97          | type97_mag ammo         | dropped                     | -     | 2     |
| veteran_tiger   | bullet88 ap ammo        | bullet88 ger apcbc ammo     | 50    | 2     |
| veteran_tiger   | bullet88 apcr ammo      | bullet88 ger apcr ammo      | 10    | 2     |
| veteran_tiger   | bullet88 eng fg ammo    | bullet88 ger fg ammo        | 27    | 2     |
| veteran_tiger   | mgun ammo               | mg_mauser belt ammo         | 1750  | 2     |
| willysmb        | mgun ammo               | springfield_belt ammo       | 200   | 2     |
| willysmb_eng    | mgun ammo               | springfield_belt ammo       | 1200  | 1     |

Left as they are (def broken or MG is a mission item; listed, not changed):

| unit              | item                        | lines | missions                                       |
|-------------------|-----------------------------|-------|------------------------------------------------|
| a6m_m21_86        | bullet20 eng zenite ap ammo | 8     | 02b_jap-guinea                                 |
| a6m_m21_86        | hmgun ammo                  | 1     | 02b_jap-guinea                                 |
| bf109g            | bullet20 eng zenite ap ammo | 2     | 02b_ger-namur                                  |
| flak38            | bullet20 eng zenite ap ammo | 2     | 07_usa-normandy                                |
| humber            | mg_mauser belt red ammo     | 3     | 00b_eng-falaise 01b_jap-burma 02_jap-singapore |
| m4a3m             | mgun ammo                   | 1     | 06_ger-battleforcaen                           |
| p-51mustang       | bullet20 eng zenite ap ammo | 2     | 01_usa-overlord                                |
| pg1               | mgun ammo                   | 3     | 07_usa-normandy 07_eng-narvik 07_rus-balaton   |
| sdkfz232          | bullet20 eng zenite ap ammo | 4     | 07_eng-narvik                                  |
| universal_carrier | bren_mag ammo               | 2     | 01b_eng-elalamein 05_eng-scheldt               |

Also not changed: the base-game tutorial file skirmish_units(tutorial).mi has 10 such lines (chi-ha47 generic
47 mm and MG ammo, lvt4, type97, willysmb). The mod does not ship that file.

## 7. Texture variants (TexMod)

- Lines: 12233 after the fix; 6207 fit, 5983 name a variant the unit does not have, 42 name a texture the model
  does not use, 1 a variant picture that is missing.
- Fixed (16 lines): the 4 TexMod lines of the replaced cruisers ("d" and "d1"; crusaderi has only variant "1") are
  out, default skin [I]; 12 face entries {"/texture/common/humanskin/face" "N"} -> "faceN" (the RobZ face pictures
  are now face#faceN; namur 10, carentan 1, ardennes 1) [I].
- 5970 of the 6026 findings are on soldiers whose breed is a base-game breed that the mod no longer overrides
  (mp/ger/rifle, mp/eng/rifle, mp/ger/smg, mp/rus/rifle ...): 7665 soldiers on 93 such breeds in the mod missions.
  The missions give them RobZ variants (heer_splitter, face1 to face40, gertest...), so they were made for RobZ
  skins; today these soldiers show the vanilla model and skin. Not changed: a breed remap is the fix, not
  dropping the lines (see the question in the records and N-239).
- Left, listed (not clearly broken by the mod or possibly a read gap): see the table.

| unit (skin)                      | variant             | finding         | n  | missions                         |
|----------------------------------|---------------------|-----------------|----|----------------------------------|
| barricade_cobl* (17 kinds)       | 1                   | no such variant | 17 | 02_rus-koenigsberg, vanilla too  |
| fuel                             | win                 | no such variant | 1  | 06_rus-tarnopol                  |
| fuel                             | win1                | no such variant | 1  | 06_rus-tarnopol                  |
| m3stuart_eng                     | jap                 | no such variant | 1  | 01b_jap-burma                    |
| pz6h                             | pz6e_2=4 pz6h_3=4   | picture missing | 1  | 02b_eng-husky                    |
| eng/oficer (eng-officer)         | d                   | no such variant | 1  | 07_ger-crete                     |
| ger/sturmovik2 (ger-smock2-g43)  | 3                   | no such variant | 3  | 02b_ger-namur                    |
| ger/sturmovik6 (ger-smock2-mgun) | 3                   | no such variant | 1  | 00b_rus-iskra                    |
| usa/ap_miner (us_mgun)           | face22              | no such variant | 1  | 04_usa-philippines               |
| usa/ap_miner (us_mgun)           | face4               | no such variant | 1  | 04_usa-philippines               |
| usa/at_miner (us_mgun)           | face19              | no such variant | 1  | 04_usa-philippines               |
| usa/at_miner (us_mgun)           | face2               | no such variant | 1  | 04_usa-philippines               |
| usa/shotgun (us_mgun)            | face19              | no such variant | 1  | 04_usa-philippines               |
| usa/tankman (usa-tank-pvt)       | tanker helmet m38=1 | texture unused  | 20 | 02b_usa-bastogne 03_usa-ardennes |
| usa/tankman2 (usa-tank-sgt)      | tanker helmet m38=1 | texture unused  | 5  | 03_usa-ardennes                  |

## 8. Per mission

brd breeds, veh vehicles / links / pictures / texts, itm item names, am+ ammunition replaced, am- out, am= left,
tex TexMod lines, bad not fitting, base of those on base-game breeds, fix texture fixes.

| mission                | brd | veh | itm | am+ | am- | am= | tex | bad | base | fix |
|------------------------|-----|-----|-----|-----|-----|-----|-----|-----|------|-----|
| 00_tutorial            | 0   | 0   | 0   | 0   | 0   | 0   | 13  | 0   | 0    | 0   |
| 00b_eng-falaise        | 1   | 0   | 0   | 0   | 3   | 1   | 256 | 185 | 185  | 0   |
| 00b_ger-gazala         | 2   | 0   | 1   | 0   | 0   | 0   | 120 | 45  | 45   | 0   |
| 00b_jap-marianaislands | 0   | 0   | 0   | 4   | 0   | 0   | 155 | 7   | 7    | 0   |
| 00b_rus-iskra          | 1   | 0   | 0   | 0   | 0   | 0   | 305 | 204 | 203  | 0   |
| 00b_usa-hurtgen        | 5   | 0   | 0   | 2   | 1   | 0   | 275 | 137 | 137  | 0   |
| 01_eng-battleaxe       | 19  | 5   | 0   | 0   | 0   | 0   | 491 | 256 | 256  | 2   |
| 01_ger-caen            | 0   | 0   | 0   | 1   | 1   | 0   | 242 | 168 | 168  | 0   |
| 01_jap-khalkhingol     | 11  | 0   | 0   | 0   | 2   | 0   | 194 | 149 | 149  | 0   |
| 01_rus-smolensk        | 4   | 0   | 0   | 0   | 1   | 0   | 433 | 324 | 324  | 0   |
| 01_usa-overlord        | 17  | 0   | 0   | 1   | 0   | 2   | 375 | 214 | 214  | 0   |
| 01b_eng-elalamein      | 0   | 0   | 0   | 0   | 0   | 1   | 72  | 7   | 7    | 0   |
| 01b_ger-pomerania      | 0   | 0   | 0   | 0   | 0   | 0   | 119 | 33  | 33   | 0   |
| 01b_jap-burma          | 0   | 3   | 2   | 0   | 0   | 1   | 29  | 11  | 10   | 0   |
| 01b_rus-leningrad      | 0   | 0   | 0   | 0   | 0   | 0   | 124 | 31  | 31   | 0   |
| 01b_usa-bocage         | 4   | 0   | 0   | 2   | 0   | 0   | 100 | 7   | 7    | 0   |
| 02_eng-torch           | 11  | 0   | 0   | 0   | 0   | 0   | 445 | 208 | 208  | 0   |
| 02_ger-sthilaire       | 0   | 0   | 0   | 3   | 2   | 0   | 238 | 21  | 21   | 0   |
| 02_jap-singapore       | 0   | 0   | 0   | 0   | 1   | 1   | 198 | 160 | 160  | 0   |
| 02_rus-koenigsberg     | 3   | 0   | 0   | 0   | 1   | 0   | 579 | 361 | 344  | 0   |
| 02_usa-carentan        | 74  | 0   | 0   | 0   | 0   | 0   | 358 | 122 | 122  | 1   |
| 02b_eng-husky          | 6   | 0   | 0   | 2   | 1   | 0   | 194 | 77  | 76   | 0   |
| 02b_ger-namur          | 17  | 0   | 0   | 3   | 3   | 2   | 170 | 68  | 65   | 10  |
| 02b_jap-guinea         | 0   | 0   | 0   | 2   | 2   | 9   | 97  | 16  | 16   | 0   |
| 02b_rus-sevastopol     | 3   | 0   | 0   | 0   | 0   | 0   | 173 | 100 | 100  | 0   |
| 02b_usa-bastogne       | 7   | 0   | 0   | 8   | 1   | 0   | 210 | 96  | 95   | 0   |
| 03_eng-arnhem          | 20  | 0   | 0   | 0   | 2   | 0   | 362 | 248 | 248  | 0   |
| lng texts (2 files)    | 0   | 4   | 0   | 0   | 0   | 0   | 0   | 0   | 0    | 0   |
| 03_ger-marketgarden    | 0   | 0   | 1   | 0   | 3   | 0   | 267 | 209 | 209  | 0   |
| 03_jap-iwojima         | 0   | 0   | 0   | 3   | 2   | 0   | 211 | 6   | 6    | 0   |
| 03_rus-manchuria       | 1   | 0   | 0   | 0   | 1   | 0   | 151 | 103 | 103  | 0   |
| 03_usa-ardennes        | 3   | 0   | 0   | 4   | 0   | 0   | 509 | 252 | 228  | 1   |
| 04_eng-tobruk          | 6   | 5   | 0   | 0   | 0   | 0   | 265 | 166 | 166  | 2   |
| 04_ger-seelowheights   | 21  | 0   | 0   | 0   | 0   | 0   | 381 | 193 | 193  | 0   |
| 04_jap-okinawa         | 0   | 0   | 0   | 0   | 1   | 0   | 181 | 11  | 11   | 0   |
| 04_rus-kursk           | 0   | 0   | 0   | 0   | 1   | 0   | 356 | 302 | 302  | 0   |
| 04_usa-philippines     | 4   | 0   | 1   | 0   | 1   | 0   | 196 | 8   | 3    | 0   |
| 05_eng-scheldt         | 0   | 0   | 0   | 0   | 0   | 1   | 244 | 189 | 189  | 0   |
| 05_ger-kharkov         | 0   | 0   | 0   | 1   | 0   | 0   | 285 | 117 | 117  | 0   |
| 05_jap-peleliu         | 0   | 0   | 0   | 0   | 2   | 0   | 139 | 3   | 3    | 0   |
| 05_rus-debrecen        | 2   | 0   | 0   | 0   | 0   | 0   | 177 | 123 | 123  | 0   |
| 05_usa-avalanche       | 1   | 0   | 0   | 0   | 0   | 0   | 221 | 116 | 116  | 0   |
| 06_eng-wadiakarit      | 0   | 0   | 0   | 35  | 0   | 0   | 195 | 68  | 68   | 0   |
| 06_ger-battleforcaen   | 0   | 0   | 0   | 97  | 15  | 1   | 102 | 6   | 6    | 0   |
| 06_jap-huon            | 0   | 0   | 0   | 20  | 7   | 0   | 38  | 4   | 4    | 0   |
| 06_rus-tarnopol        | 0   | 0   | 0   | 0   | 0   | 0   | 203 | 66  | 64   | 0   |
| 06_usa-dison           | 0   | 0   | 0   | 67  | 9   | 0   | 255 | 42  | 42   | 0   |
| 07_eng-narvik          | 0   | 0   | 0   | 2   | 1   | 5   | 401 | 245 | 245  | 0   |
| 07_ger-crete           | 0   | 0   | 0   | 3   | 3   | 0   | 336 | 176 | 175  | 0   |
| 07_jap-carolineislands | 0   | 0   | 0   | 4   | 1   | 0   | 158 | 12  | 12   | 0   |
| 07_rus-balaton         | 0   | 0   | 0   | 5   | 1   | 1   | 260 | 157 | 157  | 0   |
| 07_usa-normandy        | 0   | 0   | 0   | 4   | 0   | 3   | 375 | 197 | 197  | 0   |

## 9. "Mission locals"

- The only mission-local files are the 0.mi files and localization/mission/single/**/<mission>.lng (English only;
  no other language folders ship). The .lng files hold no unit or item entries except the two cruiser names.
- Read as: drop the unsupported units and items from the mission files themselves. Done that way: unsupported
  ammunition lines are out (69), unsupported texture variants of the replaced cruisers are out (4). No unit had to
  be dropped: every missing unit got a current one. Nothing deleted, no file removed.
- Also found: 7 mission text keys the .mi uses that its .lng does not define (reinf_arty_hint in 06_rus-tarnopol,
  06_jap-huon and others; shows as a raw key) and about 571 .lng keys no .mi names (mostly keys the engine reads
  itself: date, name, place, outro_*, mission_option*). Not changed.

## 10. Checks after

- Reference scan: 0 unresolved (before: 243 breeds, 6 entities, 5 items).
- Wrong-kind ammunition: 38 left = the 28 above + 10 in the base tutorial file.
- Brace balance: every changed file balanced, end depth 0 before and after in all 53 files.
- Mission lint (tools/milint, as64): 183 findings before and after, the same findings.

## 11. Load first in the game [T]

1. 02_usa-carentan (74 breed fixes, faces) 2. 01_usa-overlord 3. 04_ger-seelowheights 4. 03_eng-arnhem
5. 01_eng-battleaxe (crusaderi, seat1 link, reinforcement 14 / 15) 6. 04_eng-tobruk 7. 01b_jap-burma
8. 02b_ger-namur (texture face entries) 9. 06_ger-battleforcaen (97 ammunition lines) 10. 06_usa-dison.
In each: soldiers spawn with a RobZ look, tanks fire every round type, no "unknown item" or texture lines in
game.log, reinforcement names and pictures right.

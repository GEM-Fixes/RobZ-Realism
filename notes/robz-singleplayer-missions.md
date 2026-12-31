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
| humber            | mg_besa belt red ammo (1)   | 3     | 00b_eng-falaise 01b_jap-burma 02_jap-singapore |
| m4a3m             | mgun ammo                   | 1     | 06_ger-battleforcaen                           |
| p-51mustang       | bullet20 eng zenite ap ammo | 2     | 01_usa-overlord                                |
| pg1               | mgun ammo                   | 3     | 07_usa-normandy 07_eng-narvik 07_rus-balaton   |
| sdkfz232          | bullet20 eng zenite ap ammo | 4     | 07_eng-narvik                                  |
| universal_carrier | bren_mag ammo               | 2     | 01b_eng-elalamein 05_eng-scheldt               |

(1) "mg_mauser belt red" until 2026-12-30.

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

## 12. Single-only units and breed swaps (job singleonly, 2026-12-05)

Owner 2026-12-05: "bring the missing breeds and vehicles into their own folders for 'single only' and update them all
to the robz standards. If there is a direct swap do it", then "Token efficiency and it being relatively bug free is
desired over accuracy". Rules: notes/robz-single-only-guidelines.md. Scripts: build/singleonly/ (roles.js, gen.js,
apply.js, verify.js; README there). Everything [T]: nothing run in the game.

Counts:
- 93 base-game breeds in the missions (7665 soldiers): 64 direct swaps (7396 soldiers), 23 single-only breeds
  (169 soldiers), 6 special mission characters left (special/hint, special/narrator_*; 100 soldiers).
- Soldiers moved: 7565 in the 50 missions + 81 in the tutorial units file = 7646 lines.
- TexMod lines that do not fit: 6026 before, 141 after (5970 on base breeds before, 0 after). The 141 left are the
  table in part 7 plus soldiers whose new skin lacks one face / gertest variant [I].
- Checks after: 0 unresolved (233637 references, items included), braces balanced in all 52 files, milint 153
  before / 153 after (same findings; 153 is the count today, other jobs changed it from 183), refcheck / defcheck /
  sdllint: no finding on a new or changed line, no "single_only" in multiplayer sets, scripts or bot files.

Single-only breeds: resource/set/breed/mp/<army>/single_only/<base name>.set (eng, ger, jap, rus, usa), each folder
with a veterancy_generic.inc forwarder as mp/ger/42/. Each file = the text of the named RobZ breed (skin, armour,
perks, veterancy, kit with current item names) with the base breed icon; header names the base breed, the clone and
both kits. Values inherited [I]. Single only because: no buy card, no set/multiplayer unit set, no bot list names
them (verify.js checks it on every run).

Role table (roles.js; target by mission year, main one first; full table build/singleonly/roles.md):

| base breed          | n    | action | now (main year first)                             | role                     |
|---------------------|------|--------|---------------------------------------------------|--------------------------|
| ger/rifle           | 2225 | swap   | grenadier_rifle                                   | line bolt                |
| eng/rifle           | 871  | swap   | eng_rifleman                                      | line bolt                |
| ger/smg             | 744  | swap   | grenadier_smg                                     | line smg                 |
| rus/rifle           | 602  | swap   | rifle3                                            | line bolt                |
| ger/rifle2          | 348  | swap   | grenadier_rifle                                   | line bolt                |
| eng/smg             | 252  | swap   | eng_smg                                           | line smg                 |
| ger/elite           | 215  | swap   | fallschirm_rifle                                  | elite bolt               |
| ger/smg2            | 210  | swap   | grenadier_smg                                     | line smg                 |
| ger/mgun            | 199  | swap   | grenadier_mg                                      | line mg                  |
| rus/smg             | 193  | swap   | smg2                                              | line smg                 |
| rus/rifle2          | 124  | swap   | rifle3                                            | line bolt                |
| eng/mgun            | 122  | swap   | eng_mgun, mgun_40                                 | line mg                  |
| eng/elite           | 112  | swap   | elite_cpl, elite_40                               | elite smg                |
| eng/rifle2          | 103  | swap   | eng_rifleman, rifle_40                            | line bolt                |
| ger/squadleader2    | 91   | swap   | ger_squadleader_sg44                              | leader assault           |
| ger/sturmovik       | 84   | swap   | ger_pzgren_sl                                     | elite assault            |
| ger/elite2          | 73   | swap   | gd_pzgren_sa_scope                                | elite sniper             |
| eng/smg2            | 66   | swap   | eng_smg, smg_40                                   | line smg                 |
| eng/elite5          | 65   | swap   | elite2                                            | elite bolt               |
| ger/elite4          | 63   | swap   | sturmovik4                                        | elite bolt               |
| usa/elite2          | 53   | swap   | elite_sgt                                         | elite smg                |
| special/hint        | 50   | keep   | left (mission character)                          | mission character        |
| rus/elite4          | 40   | swap   | rus_para_sl                                       | elite smg                |
| usa/elite4          | 39   | swap   | elite4_sgt                                        | elite smg                |
| ger/sturmovik3      | 38   | swap   | ger_pzgren_smg_panzerfaust                        | elite smg+AT             |
| rus/sturmovik       | 38   | swap   | rus_para_smg3                                     | elite smg                |
| ger/elite5          | 33   | swap   | ger_pzgren_panzerfaust                            | elite bolt+AT            |
| eng/squadleader     | 33   | swap   | eng_squadleader                                   | leader smg               |
| rus/mgun            | 29   | swap   | rus_mgun                                          | line mg                  |
| rus/squadleader2    | 27   | swap   | rus_squadleader_smg, rus_squadleader2_43          | leader smg               |
| eng/squadleader2    | 26   | swap   | eng_squadleader_asst, squadleader2_40             | leader bolt              |
| ger/elite3          | 25   | swap   | fallschirm_fg_43, fallschirm_fg_42                | elite assault            |
| eng/elite4          | 24   | swap   | elite_cpl                                         | elite smg                |
| ger/elite6          | 22   | swap   | sturmovik6                                        | elite mg                 |
| eng/bazooker        | 22   | swap   | eng_bazooker                                      | spec:bazooker smg+AT     |
| jap/medic           | 20   | single | single_only/medic (clone elite)                   | spec:medics bolt         |
| usa/medic           | 17   | single | single_only/medic (clone usa_ranger_springfield2) | spec:medics bolt         |
| jap/bazooker        | 17   | swap   | jap_type4_atassist                                | spec:bazooker smg+AT     |
| eng/medic           | 17   | single | single_only/medic (clone elite2)                  | spec:medics bolt         |
| rus/squadleader     | 16   | swap   | rus_sapper_sl                                     | leader smg               |
| eng/smg3            | 16   | swap   | eng_smg                                           | line smg                 |
| ger/medic           | 15   | single | single_only/medic (clone bazooker2)               | spec:medics bolt         |
| rus/medic           | 15   | single | single_only/medic (clone elite)                   | spec:medics bolt         |
| jap/bazooker2       | 15   | swap   | smg                                               | line smg                 |
| eng/sturmovik4b     | 14   | swap   | sturmovik6b                                       | elite bolt               |
| rus/sturmovik2      | 13   | swap   | rus_para_mg                                       | elite mg                 |
| jap/home_guard      | 12   | single | single_only/home_guard (clone elite)              | militia bolt             |
| usa/sturmovik3      | 12   | swap   | sturmovik                                         | elite semi               |
| eng/bazooker2       | 11   | swap   | eng_bazooker_assist                               | line smg                 |
| special/narrator_usa | 10   | keep   | left (mission character)                          | mission character        |
| special/narrator_ger | 10   | keep   | left (mission character)                          | mission character        |
| rus/sturmovik3      | 10   | single | single_only/sturmovik3 (clone elite2)             | elite semi+AT            |
| special/narrator_eng | 10   | keep   | left (mission character)                          | mission character        |
| special/narrator_rus | 10   | keep   | left (mission character)                          | mission character        |
| special/narrator_jap | 10   | keep   | left (mission character)                          | mission character        |
| rus/elite6          | 9    | swap   | elite3                                            | elite mg                 |
| jap/home_guard2     | 8    | single | single_only/home_guard2 (clone smg)               | militia smg              |
| ger/sturmovik4b     | 7    | swap   | sturmovik2                                        | elite semi               |
| ger/home_guard      | 6    | single | single_only/home_guard (clone bazooker2)          | militia bolt             |
| rus/elite5          | 6    | single | single_only/elite5 (clone rus_partisan_at)        | elite bolt+AT            |
| usa/home_guard      | 6    | single | single_only/home_guard (clone usa_ranger_springfi | militia bolt             |
| usa/scout           | 5    | single | single_only/scout (clone oficer)                  | sniper pistol            |
| eng/elite6          | 5    | swap   | elite3                                            | elite mg                 |
| ger/home_guard2     | 5    | single | single_only/home_guard2 (clone saper)             | militia smg              |
| ger/sniper2         | 4    | single | single_only/sniper2 (clone sturmovik2)            | sniper semi              |
| eng/sturmovik5b     | 4    | swap   | sturmovik                                         | elite smg                |
| ger/radioman        | 4    | swap   | radioman_mortar                                   | spec:radioman smg        |
| eng/elite_at        | 4    | swap   | sturmovik3                                        | elite smg+AT             |
| rus/sturmovik4b     | 4    | swap   | rus_para_sa                                       | elite semi               |
| usa/home_guard2     | 4    | single | single_only/home_guard2 (clone smg)               | militia smg              |
| jap/elite_at        | 4    | swap   | elite_ig4                                         | elite smg+AT             |
| jap/radioman        | 3    | single | single_only/radioman (clone smg)                  | spec:radioman smg        |
| usa/scout2          | 3    | single | single_only/scout2 (clone oficer)                 | sniper pistol+AT         |
| usa/sturmovik4b     | 3    | swap   | sturmovik                                         | elite semi               |
| eng/sturmovik4c     | 3    | swap   | para4                                             | elite bolt               |
| eng/scout           | 3    | single | single_only/scout (clone oficer)                  | sniper pistol            |
| rus/radioman        | 3    | swap   | radioman_mortar                                   | spec:radioman smg        |
| ger/elite_at        | 3    | swap   | ger_pzgren_smg_panzerfaust                        | elite smg+AT             |
| eng/sturmovik5      | 3    | swap   | sturmovik3                                        | elite smg+AT             |
| rus/scout           | 3    | single | single_only/scout (clone sniper)                  | sniper pistol            |
| rus/elite_at        | 3    | single | single_only/elite_at (clone smg2)                 | elite smg+AT             |
| usa/radioman        | 2    | swap   | radioman_mortar                                   | spec:radioman smg        |
| eng/radioman        | 2    | swap   | eng_radioman_airstrike                            | spec:radioman smg        |
| rus/sturmovik4      | 2    | swap   | rus_para_rifle                                    | elite bolt               |
| rus/sturmovik6b     | 2    | swap   | elite                                             | elite bolt               |
| jap/sturmovik5      | 2    | swap   | jap_snlf_at2                                      | elite smg+AT             |
| jap/sturmovik4b     | 2    | swap   | sturmovik4                                        | elite bolt               |
| jap/bazooker3       | 2    | single | single_only/bazooker3 (clone ki_at_stick)         | spec:bazooker3 bolt+AT   |
| usa/elite_at        | 1    | single | single_only/elite_at (clone usa_raiderchad)       | elite smg+AT             |
| rus/sturmovik5b     | 1    | swap   | rus_para_sl                                       | elite smg                |
| rus/sturmovik5      | 1    | single | single_only/sturmovik5 (clone smg2)               | elite smg+AT             |
| rus/sturmovik6      | 1    | swap   | elite3                                            | elite mg                 |
| jap/sturmovik5b     | 1    | swap   | jap_snlf_atassist                                 | elite smg                |
Stand-ins of part 3 (18 breeds) and the cruisers re-checked: the old names exist nowhere (base or mod), so no direct
swap exists; the stand-ins are current RobZ breeds of the same army and role and stay. crusaderi stays; the Burma
Stuart switch is an entity swap, which part 4 of the guidelines does not do (saved seats and crew links).

Ammunition (the 28 lines of part 6 and the 10 tutorial lines), counts kept:

| unit              | old item                    | now                         | why                         |
|-------------------|-----------------------------|-----------------------------|-----------------------------|
| a6m_m21_86        | bullet20 eng zenite ap, hmg | dshk_belt ammo (9 lines)    | its gun is dshk             |
| bf109g, p-51      | bullet20 eng zenite ap      | bullet20 airplane ammo (4)  | 20mm_mg151 filling          |
| flak38, sdkfz232  | bullet20 eng zenite ap      | bullet20 ger zenite ap (6)  | 20mm flak38 / kwk30 filling |
| humber            | mg_besa belt red (1)        | comment (3)                 | no gun takes it             |
| m4a3m             | mgun ammo                   | hmgun ammo (1)              | browning takes hmgun        |
| pg1               | mgun ammo                   | rus_mg_belt ammo (3)        | ds takes rus_mg_belt        |
| universal_carrier | bren_mag ammo               | not changed (2)             | the bren item takes it      |
| tutorial (10)     | generic 47 mm / 75 mm / MG  | def items; apcr out (1)     | lvt4 hmgun line kept        |

- sdkfz232.def (mod file, in no multiplayer set): own load was "ammo bullet20 zenite" 1350 and "ammo mgun" 700,
  which neither gun takes; now the sdkfz222 load (20 mm ger AP 80, APCR 40, HE 80; MG 34 belt 400 + AP 300) [I] and
  gun filling "ammo bullet20 ger zenite". Multiplayer effect: none.
- Tutorial: the mod now ships resource/map/single/06_bonus/00_tutorial/skirmish_units(tutorial).mi, the base file
  with 9 ammunition lines fixed and 81 soldiers moved; a mod file at the same path is read before the pak copy [I].
- reinf_arty_hint: added to the 5 mod .lng files whose mission uses it ("Call in an artillery strike on the marked
  area."): 06_usa-dison, 06_ger-battleforcaen, 06_eng-wadiakarit, 06_rus-tarnopol, 06_jap-huon.

Left (vehicles, guns, planes): base-game defs the missions use, kept as they are (guideline part 4: an entity swap
breaks saved seats, crew links and animation states; a RobZ-standard copy was not built in this job):

| group  | units                                                    | needs for a RobZ single_only def            |
|--------|----------------------------------------------------------|---------------------------------------------|
| planes | a6m_m21_86 (+_xx), bf109g, p-51mustang, il-2, ju-87,     | RobZ air weapons and loads, crash class,    |
|        | ju-52, hamilcar                                          | wear tags; most fly scripted runs only      |
| guns   | flak37, flak38, flak41, k61_fix, oerlikon_fix,           | RobZ shells (rangescale), crew, wear and    |
|        | dshk_stan, m5, k18, mk10, 120mm_l50, searchlight2        | crash class, selbox; mod twins exist for    |
|        |                                                          | k61, oerlikon, dshk_stank, np_m5cannon,     |
|        |                                                          | 2cm_flakvierling38_fix, flak18              |
| mortar | bm37, m1mortar, ml3, sgrw42, type94                      | RobZ mortar rounds and ranges, no explode   |
| boats  | pg1, s100_k, ya5_k, destroyer_k, adn_destroyer, lci(l),  | weapons and loads only (pg1 done in the     |
|        | armor_barge cs1 / cs2, air-bag                           | missions)                                   |
| train  | steam_locomotive, tendor, cistern, platform(_can)        | nothing (props)                             |

Load first in the game [T]: 01_usa-overlord, 02_usa-carentan, 02_eng-torch, 04_rus-kursk (soldiers spawn with RobZ
looks and mission faces), 02b_jap-guinea (A6M fires), 07_eng-narvik (sdkfz232, pg1), the tutorial (units file
loads, ammunition in the Chi-Ha and LVT), 06_rus-tarnopol (artillery hint text). game.log: no unknown breed, item
or texture lines.

## 13. Vehicles, guns, planes, boats and old breed kits (job spvehicles, 2026-12-05)

Owner 2026-12-05:
"For fixing the single player missions I mean updating the vehicles to robz standards from what they were
if a direct swap was not possible. Same with the old breeds and just updating their weapons", then "And inventory".
This answers Set 194 (N-244 OPEN 1): swap where a twin exists, a single-only def otherwise.
Rules: robz-single-only-guidelines.md parts 8 and 9. Scripts: build/singleonly/vehicles.js (new), gen.js (KIT table),
verify.js (part 6), ammofit.js, places.js. Everything [T]: nothing has run in the game.

Counts (distinct mission entity names): a 287 RobZ units left; b 11 swapped to a twin; c 9 single-only copies; n 17
named and left (ju-87, transports, ship props, trains, searchlight2, a wreck). 153 entity lines renamed in 37 mission
files (90 to twins, 63 to single-only units), 6 crew links moved (k18 places), 2 inventory lines mapped, 10 dropped,
0 TexMod lines changed (every twin has the variants). 25 new defs: 9 units + 16 wreck stages (<name>_single_x/_xx).
verify: VERIFY OK (0 unresolved, 369 links to the renamed units valid, 213 shells fit, TexMod not fitting 141 = 141).
milint 153 findings before and after, same list.

### 13.1 Twins (class b)

| base         | RobZ twin              | n  | note                                                                 |
|--------------|------------------------|----|----------------------------------------------------------------------|
| flak38       | 2cm_flakvierling38_fix | 16 | same weapon 20mm_flak38_x4 [V]                                       |
| sgrw42       | sgrw_42                | 13 | 06_rus-tarnopol: mortar81 and plain mortar fg -> mortar120 ger fg    |
| m5           | np_m5cannon            | 11 |                                                                      |
| m1mortar     | 81mm_brandt_usa        | 10 |                                                                      |
| k61_fix      | k61                    | 9  |                                                                      |
| flak37       | flak18                 | 8  | same Flak18.mdl [V]                                                  |
| oerlikon_fix | oerlikon               | 6  |                                                                      |
| k18          | 17cm_kanone            | 5  | links commander1 -> driver1, commander2 -> driver2 [I]               |
| dshk_stan    | dshk_stank             | 5  |                                                                      |
| bm37         | bm_37                  | 4  |                                                                      |
| ml3          | ml_3_inch_mk_ii        | 3  |                                                                      |
The five base mortars are one def text on one wheeled model; the name says which mortar the mission meant [I].

### 13.2 Single-only units (class c), resource/entity/-vehicle/single_only/<name>_single/

| base        | n  | donor    | changes                                                                          |
|-------------|----|----------|----------------------------------------------------------------------------------|
| p-51mustang | 14 | -        | bullet20 zenite -> bullet20 airplane (20mm_mg151 takes it), count kept [I]       |
| mk10        | 14 | oerlikon | 20mm_mk10 -> 20mm_oerlikon [H same gun]; donor load ap 80 + fg 80; robz_gun_g2;  |
|             |    |          | oerlikon armour areas [E]                                                        |
| flak41      | 8  | flak18   | 88mm_flak41 -> 88mm_flak36 [E]; donor load (apcbc 50, fg 50, apcr 4, heat 5);    |
|             |    |          | robz_gun_g3 by def mass 7800 (real about 11 t = g4) [I]; armour, he_load, gate   |
| a6m_m21_86  | 8  | -        | bullet20 zenite -> ammo dshk_belt (its gun is the RobZ dshk); ammo ptr dropped   |
| bf109g      | 5  | -        | bullet20 zenite -> bullet20 airplane                                             |
| il-2        | 5  | -        | bullet20 zenite -> bullet20 airplane                                             |
| 120mm_l50   | 4  | bl45     | 120mm_l50 -> 114mm_bl45, nearest British calibre [E]; donor load fg 8 (was 50);  |
|             |    |          | robz_gun_g3; bl45 armour, he_load, gate tags                                     |
| pg1         | 4  | -        | ammo mgun 600 -> ammo rus_mg_belt (ds on the user mount)                         |
| ju-52       | 1  | -        | ammo mgun -> ammo mg_mauser belt (two RobZ mg34)                                 |
Model, meshes, includes: base files by absolute path, nothing copied. Placer, crew, volumes, mass kept. The donor
armour areas name volumes turret* gun* shield* wheel* body*; a base model may lack some names (then unused) [I].
Mission lines of these units: name changed, saved state kept (same model and places). Inventories: a6m ptr lines (10,
02b_jap-guinea) became comments; a springfield_belt on pg1 in 07_ger-crete left (the boat gun is not readable) [I].

### 13.3 Old breeds: weapons and inventory (KIT table in gen.js)

| single-only breed     | was (clone kit)                 | now                                                  |
|-----------------------|---------------------------------|------------------------------------------------------|
| jap medic, home_guard | rifle_type2rifle_vet            | rifle_type99rifle                                    |
| rus sturmovik3        | rifle_svt40                     | kit_rifle sks / sks_clip 60 [E], bazooka + 7 rockets |
| jap home_guard2       | smg_type100smg                  | kit_smg mp28 / mp28_mag 180                          |
| rus elite5            | kit_rifle mauzer 30, pzf 30     | rifle_mosin, ptrd + ammo ptr 25 (rus_at_rifle)       |
| usa scout2            | pistol_colt_21                  | colt kept (hdm no RobZ item), bazooka + 7            |
| ger home_guard2       | smg_mp40                        | kit_smg mp3008 / mp40_mag 192                        |
| ger sniper2           | kit_loaded g43                  | rifle_g41                                            |
| usa home_guard2       | smg_thompson                    | smg_m3a                                              |
| eng scout             | pistol_webley                   | webley kept (welrod no RobZ item), sten_v_silencer   |
| rus scout             | kit_rifle mosin_s 120           | smg_ppsh, pistol_nagan [I nagan_pb]                  |
| rus elite_at, stur.5  | smg_ppsh                        | ppsh kept, bazooka + 7                               |
| jap bazooker3         | lunge_mine + rifle_type99rifle  | rifle kept, kit_rifle type99rifle_at / 6 grenades    |
| usa elite_at          | thompson_50 drum                | kept, bazooka + 7                                    |
Unchanged (same real weapon already): usa medic / home_guard (m1903_vet), eng medic (em3_vet), ger medic / home_guard
(rifle_mauzer), rus medic (rifle_mosin); usa scout (hdm, no RobZ item), jap radioman (type100smg; flaergun none).
Inventory ("And inventory"): grenades, bandages, tools = the clone breed (nearest RobZ breed of the same role and
army, part 12), kept; the earlier job already took the whole clone text (skin, armour, perks, veterancy, kit), only
the base icon kept. Mission soldier inventories: checked, none changed (14246 weapons already RobZ items; 3
panzerfaust60 resolve to base stuff; base-only headgear, morphine, matchbox, flare ammunition, b33r, type99rifle_s 2
and generic shells in 01b missions left as they are) [I].

### 13.4 Load first in the game [T]

07_eng-narvik (flak41, 120mm_l50, mk10, pg1, k18 single and twin), 00_tutorial (mk10 x 8), 07_usa-normandy (k18 links,
pg1, bf109g), 04_jap-okinawa (m1mortar, m5), 06_rus-tarnopol (sgrw_42 load). game.log: no unknown entity, place or
item lines; planes fly and fire; single-only guns break and wreck (_x / _xx).

## 14. In place: original breeds and units back, updated where they stand (job spinplace, 2026-12-05)

Owner 2026-12-05: "Put all the breeds you swapped back in and update told breeds weapons and inventory in place.
Same with tanks but update their relevant info" ("told" = the old), then "Single only weapon performance you can look
up". The readings are the coordinator's (guidelines parts 10 and 11). This part REPLACES the swap approach of parts 12
and 13 for the missions (open items N-249 replaces N-244 / N-247). Scripts: build/singleonly/weapon.js, inplace.js;
apply.js and vehicles.js now refuse to run without --legacy. Everything [T]: nothing was run in the game.

### 14.1 Counts

| what                                                                 | n            |
|----------------------------------------------------------------------|--------------|
| soldier lines back to the old breed (apply.js comments; tutorial in)  | 7646         |
| entity lines back to the old unit name / crew links back to old place| 153 / 6      |
| mission files changed (51 reversal, 2 of them also the flak41 rounds) | 51           |
| mission ammunition lines moved to the rounds of a weapon.js gun       | 7 (flak41)   |
| breeds updated in place (mod file at the base path; 64 swap + 23 single)| 87         |
| breeds left alone (special/hint, narrator_*: unarmed)                | 6            |
| units updated in place (mod def at the base def path)                | 20           |
| new weapon / shell files (weapon.js)                                 | 2 + 1        |
| soldiers on breeds that did not exist (spmissions fix, part 3): kept | 243          |
| files now unreferenced (single_only breeds / vehicle files), on disk | 28 / 25      |

Kept: the part 3 breed fixes (243 soldiers, table in part 3); cruisermk1 / cruisermk3 -> crusaderi (no .mdl for
them in the base game or the mod); the ammunition lines of the earlier jobs (the in-place units carry the same RobZ
guns). Path check first: no mod file existed at any of the 93 base breed paths and no multiplayer, bot or script
file names them; no in-place unit path was a RobZ file.

### 14.2 Breeds in place

Text = the base breed (skin, name, portrait, perks, health, armour, veterancy, includes); only {inventory} is RobZ:
base weapons as the RobZ kit line (WMAP in inplace.js, macros written out), grenades / bandages / tools / squad
ammunition of the nearest RobZ breed (swap target or clone) without its own weapons and the items only they fire,
old lines as "; was" comments. verify.js part 7: every in-place breed equals its base file token for token outside
{inventory} (87 / 87). hdm and welrod are RobZ weapons (own files and magazines): kit_pistol with 2 spare
magazines [E]; flaergun (base strike-call flare, one fixed blast where it lands) -> the RobZ radioman line
mortar_flaergun + 5 flares [I]. Items no weapon of the breed fires are squad ammunition kept from the RobZ breed
(MG drums / magazines 19, AT rounds 4, rifle clips 1), as the RobZ breeds carry them. milint: 153 findings before
and after (same codes).

### 14.3 Units in place

| unit         | gun now                       | load now                         | donor of armour, crash, tags |
|--------------|-------------------------------|----------------------------------|------------------------------|
| k61_fix      | base gun = the donor gun      | donor load                       | k61                          |
| oerlikon_fix | base gun = the donor gun      | donor load                       | oerlikon                     |
| dshk_stan    | 12,7mm_dshk                   | donor load                       | dshk_stank                   |
| m5           | 76mm_m5 apcbc                 | us3inch ap/apcbc/fg/hvap         | np_m5cannon                  |
| flak38       | 20mm_flak38_x4                | donor load                       | 2cm_flakvierling38_fix       |
| flak37       | 88mm_flak36                   | bullet88 ger                     | flak18                       |
| k18          | 170mm_Kanone_18 (was 203mm)   | donor load                       | 17cm_kanone                  |
| 4 mortars    | the RobZ mortar of the donor  | donor rounds (was fg 120)        | sgrw_42 bm_37 81mm_brandt_usa|
|              | (mortar.inc written out)      |                                  | ml_3_inch_mk_ii              |
| flak41       | 88mm_flak41 (weapon.js)       | bullet88 gerl apcbc 50, fg 50    | flak18                       |
| mk10         | 20mm_oerlikon (same gun)      | donor load                       | oerlikon                     |
| 120mm_l50    | 120mm_l50 (weapon.js)         | bullet120 l50 fg 16              | bl45                         |
| p-51mustang bf109g il-2 | base guns          | 20 mm item -> bullet20 airplane  | -                            |
| a6m_m21_86   | base guns                     | 20 mm -> dshk_belt, ammo ptr out | -                            |
| ju-52 / pg1  | base guns                     | mgun -> mg_mauser belt / rus_mg_belt | -                        |

Model, placer, crew, volumes, mass and chassis stay the base ones (by reference); every changed line has the owner
comment. These defs also apply where multiplayer maps of the mod place the unit: dshk_stan (4v4_stanlingrad_2), m5
(3v3_malmedy), flak38 (2), flak37 (1), sgrw42 (3), bm37 (3), ml3 (2), flak41 (4v4_stanlingrad_2), p-51mustang (2),
bf109g (3). The base 88mm_u_boat deck gun (no mod map places it) shares 88mm_flak41 and loads "ammo bullet88 fg"
on its weapon line: may not reload [T].

### 14.4 Single-only weapons from real figures (weapon.js, guidelines part 11)

| weapon / item     | source                   | real figures [H]                  | RobZ values                   |
|-------------------|--------------------------|-----------------------------------|-------------------------------|
| 88mm_flak41       | wwiitanks.co.uk gun data | Pzgr 39/1 9.4 kg 980 m/s; 0 deg   | damage_215 212 / 196 / 178 /  |
| (8.8 cm Flak 41)  | I=155; Wikipedia 8.8 cm  | mm 212 (100 m) 200 (400) 185      | 161 / 146 [I lines between    |
|                   | Flak 18/36/37/41         | (800) 171 (1200) 158 (1600) 146   | points]; range 250; speed     |
|                   |                          | (2000); HE 0.87 kg; 20-25 rpm     | 980; reload 7.4 s [E]; gerl   |
| 120mm_l50         | navweaps.com             | 12 cm L/50 Bofors M1924 class:    | direct; range 600 (650 held   |
| (twin 12 cm L/50) | WNSweden_47-50_m1924     | HE 24 kg, 3.83 kg TNT, 900 m/s,   | at the bl45 sky-box cap) [E]; |
|                   | (base files do not name  | 10 rpm, 19,500 m at 30 deg        | speed 297; gravity 14.97098;  |
|                   | the gun)                 |                                   | reload 5.6 s [E]; 2 per fill  |
| bullet120.l50.fg  | same                     | 24 kg, 3.83 kg TNT, 8.8 kg charge | fg_medium 7.7; mass 40.8 [E]  |

Not built: plane weapons 20mm_mg151, arl_il2, arl_mustang, bomb_dropper, bomb_dropper_il2 (base-only, planes of the
missions; open item). bf109g and il-2 carry the base "ammo katusha" no gun of theirs fires (base data, kept).

### 14.5 Checks

verify.js: VERIFY OK (52 missions, 233627 refs, 0 unresolved, braces 0, isolation 0, crew links 369 / 0 bad, shells
256 / 0 bad, in-place breeds 87 / 0 bad, units 20 / 0 bad; 2 base lines listed: ammo katusha on bf109g / il-2).
TexMod: 6026 lines do not fit; 5970 of them are on the in-place breeds (base skins, the same 5970 the spmissions job
found before any swap: mostly face variants that only the mod's common face texture has, and heer_splitter /
gertest camo); the other 56 are within the 141 bound. inplace.js and weapon.js --check: 0 files left (rerun safe).

## 15. The mod "Vanilla Skirmish Missions for RobZ" merged in (job spintegrate, 2026-12-05)

Owner 2026-12-05: "Integrate this mod that fixes them. F:\SteamLibrary\steamapps\common\Men of War Assault Squad
2\mods\vanilla skirmish missions for robz  Then update any weapons and vehicles to robz standards.  Fix any other edge
errors  Fix flak 41 weight". Owner exception to the "other mods are reference only, no file copies" rule, for this
one mod only. Script: build/singleonly/integrate.js (rerun safe, --check). Everything [T]: nothing run in the game.

### 15.1 What the mod is

- Name "Vanilla Skirmish Missions for RobZ", author bro918, Steam Workshop 2299577549 (mod.info FileId). mod.info:
  "Edited all vanilla skirmish campaigns to play nicely with RobZ. No blue spiders + more ammo across the board.
  Made with RobZ 1.28.1", game 3.262.1 to 3.266.6, "Not compatible with Origin". todo.txt: Pomerania lone Soviet
  fixed, mines added to the starting ammunition trucks; ideas only (bleed, tree pathing, jam chance, wreck limits).
- 131 files: mod.info, todo.txt, 50 skirmish missions (resource/map/single/<campaign>/<mission>/0.mi, LF line
  ends; no tutorial, no other mission file) and 81 breeds (resource/set/breed/mp/<side>/*.set: usa 22, rus 14, eng
  14, jap 10, ger 10, ger_ss 5, rus_guard 2, ger2 2). No entities, textures, sounds, .lng or scripts.
- Against the base game: the missions are editor resaves with RobZ loaded (thousands of lines each: stamina /
  weaponry state blocks, TexMod lines the editor dropped, some soldiers on RobZ breeds, more ammunition, some units
  removed). The breeds are RobZ 1.28.1 breed texts (old {perks} form, no macros) with its own inventories.
- Against the RobZ tree: 10 missions equal or nearly equal the RobZ 1.31.0 start copy (dison, normandy, pomerania,
  koenigsberg, burma, singapore, guinea, iwojima, huon, caroline: the mod did not change them, or only took out one
  empty supply box); 40 differ by 900 to 3350 lines. Of the 81 breeds: 54 are RobZ files already (36 RobZ breeds at
  base paths, 18 RobZ-only paths: the 1.31 text is newer, kept), 7 are spinplace in-place breeds (kept), 18 RobZ lacks
  (16 RobZ 1.28.1 breeds since renamed or removed, 2 base paths ger2/ap_miner, ger2/at_miner).

### 15.2 Merge rules (integrate.js)

- Missions: 3-way merge per file (git merge-file): base = the RobZ 1.31.0 start copy (git 71c7d1db6), ours = the
  RobZ file before this job, theirs = the mod file (line ends made CRLF as the RobZ copy). Where both changed the
  same lines the mod wins (it solves the same point its own way); every other RobZ change stays: the spmissions
  ammunition and breed fixes, the spinplace flak41 rounds, the shared include line. 238 conflict hunks, all to the
  mod (mostly the 243-breed fixes where the mod chose its own RobZ breed, e.g. usa/elite_101st_para ->
  usa_paramarineb). One marker comment per merged file (42 files; 8 came out equal).
- Breeds: the 18 RobZ lacks copied at the same path, mod bytes and line ends; the 61 both have stay RobZ.
- After the merge, by rule (owner comment on each line): 24 lines of RobZ items renamed after 1.28.1 (ptr fg ->
  ptr_fg; mosin_clip mosin54r mosin_rifle fg -> sniper_clip mosin_fg; mauser_clip ... fg -> sniper_clip mauser_fg);
  2 flak41 lines to the gerl rounds its gun fires; 7 wrong-kind lines the mod brought in out (m24 hmgun ap 5, pz1
  bullet20 eng zenite ap 1, flak41 bullet88 ger apcr 1); 3 p-51mustang lines to its new load; 2 entity blocks
  (para_ammo_empty 0x8136 in dison and huon) back from the RobZ copy: the mod took them out but kept their Link /
  Tags / Inventory lines.
- Files now unreferenced by any mission: 16 of the 18 copied breeds (only ger/grenadier_pzfst, 14 soldiers, and
  usa/elite_101st_para_grenadier, 1, are used); kept by the rule "bring in what RobZ lacks". The 87 in-place breeds
  and 20 in-place units are all still used (7581 soldiers: the mod kept most base breed names). The 53 single_only
  files stay unreferenced as before.

### 15.3 Per mission

mod = lines the mod has that the RobZ start copy lacks; conflicts = hunks both changed (mod taken); TexMod = lines
before -> after.

| mission                | mod  | conflicts | merged | fixes after                  | TexMod    |
|------------------------|------|-----------|--------|------------------------------|-----------|
| 00b_usa-hurtgen        | 2161 | 4         | yes    | -                            | 275 -> 63 |
| 01_usa-overlord        | 2736 | 15        | yes    | p-51 load 3, out 3           | 375 -> 86 |
| 01b_usa-bocage         | 995  | 5         | yes    | -                            | 100 -> 47 |
| 02_usa-carentan        | 3349 | 80        | yes    | -                            | 358 -> 115|
| 02b_usa-bastogne       | 1397 | 6         | yes    | -                            | 210 -> 45 |
| 03_usa-ardennes        | 2440 | 2         | yes    | out 1                        | 509 -> 210|
| 04_usa-philippines     | 2920 | 2         | yes    | -                            | 196 -> 40 |
| 05_usa-avalanche       | 2012 | 1         | yes    | -                            | 221 -> 41 |
| 06_usa-dison           | 0    | 0         | yes    | supply box block back        | 255       |
| 07_usa-normandy        | 0    | 0         | equal  | -                            | 375       |
| 00b_ger-gazala         | 2147 | 2         | yes    | -                            | 120 -> 71 |
| 01_ger-caen            | 2447 | 0         | yes    | -                            | 242 -> 187|
| 01b_ger-pomerania      | 0    | 0         | equal  | -                            | 119       |
| 02_ger-sthilaire       | 2704 | 0         | yes    | -                            | 238 -> 61 |
| 02b_ger-namur          | 1410 | 27        | yes    | renamed 2                    | 170 -> 94 |
| 03_ger-marketgarden    | 2523 | 0         | yes    | -                            | 267 -> 194|
| 04_ger-seelowheights   | 2890 | 11        | yes    | -                            | 381 -> 47 |
| 05_ger-kharkov         | 1531 | 0         | yes    | -                            | 285 -> 176|
| 06_ger-battleforcaen   | 1341 | 0         | yes    | flak41 2, out 2              | 102 -> 73 |
| 07_ger-crete           | 2370 | 0         | yes    | -                            | 336 -> 194|
| 00b_eng-falaise        | 2185 | 1         | yes    | -                            | 256 -> 51 |
| 01_eng-battleaxe       | 3180 | 19        | yes    | -                            | 493 -> 184|
| 01b_eng-elalamein      | 954  | 0         | yes    | -                            | 72 -> 59  |
| 02_eng-torch           | 2827 | 9         | yes    | -                            | 445 -> 176|
| 02b_eng-husky          | 1565 | 6         | yes    | -                            | 194 -> 38 |
| 03_eng-arnhem          | 2755 | 18        | yes    | -                            | 362 -> 74 |
| 04_eng-tobruk          | 2816 | 8         | yes    | -                            | 267 -> 161|
| 05_eng-scheldt         | 1663 | 0         | yes    | -                            | 244 -> 41 |
| 06_eng-wadiakarit      | 1230 | 0         | yes    | -                            | 195 -> 140|
| 07_eng-narvik          | 2405 | 0         | yes    | -                            | 401 -> 114|
| 00b_rus-iskra          | 2188 | 1         | yes    | renamed 2, out 1             | 305 -> 236|
| 01_rus-smolensk        | 3274 | 4         | yes    | renamed 2                    | 433 -> 55 |
| 01b_rus-leningrad      | 901  | 0         | yes    | -                            | 124 -> 87 |
| 02_rus-koenigsberg     | 0    | 0         | equal  | -                            | 579       |
| 02b_rus-sevastopol     | 1485 | 3         | yes    | renamed 2                    | 173 -> 24 |
| 03_rus-manchuria       | 2968 | 1         | yes    | renamed 2                    | 151 -> 45 |
| 04_rus-kursk           | 2675 | 0         | yes    | renamed 2                    | 356 -> 30 |
| 05_rus-debrecen        | 1663 | 2         | yes    | -                            | 177 -> 37 |
| 06_rus-tarnopol        | 1183 | 0         | yes    | -                            | 203 -> 136|
| 07_rus-balaton         | 2465 | 0         | yes    | -                            | 260 -> 49 |
| 00b_jap-marianaislands | 2081 | 0         | yes    | renamed 6                    | 155 -> 30 |
| 01_jap-khalkhingol     | 2753 | 11        | yes    | renamed 6                    | 194 -> 34 |
| 01b_jap-burma          | 0    | 0         | equal  | -                            | 29        |
| 02_jap-singapore       | 0    | 0         | equal  | -                            | 198       |
| 02b_jap-guinea         | 0    | 0         | equal  | -                            | 97        |
| 03_jap-iwojima         | 0    | 0         | equal  | -                            | 211       |
| 04_jap-okinawa         | 3109 | 0         | yes    | -                            | 181 -> 29 |
| 05_jap-peleliu         | 1727 | 0         | yes    | -                            | 139 -> 36 |
| 06_jap-huon            | 0    | 0         | yes    | supply box block back        | 38        |
| 07_jap-carolineislands | 0    | 0         | equal  | -                            | 158       |

What the mod fixes that RobZ still had wrong: soldiers on RobZ breeds in places, 4600 TexMod lines the editor
dropped (most of the 5970 misfits), more ammunition, the Pomerania lone Soviet, mines in starting trucks. What RobZ
has that the mod lacks (kept): the ammunition kind fixes, the 243 breed fixes where the mod did not touch the line,
the in-place breeds and units, the shared include, the tutorial.

### 15.4 Weapons and units to RobZ standards (integrate.js FILES / DEFS)

Sources [H]: W1 Wikipedia "MG 151 cannon"; W2 "North American P-51 Mustang"; W3 "RS-82 (rocket family)"; W4 "High
Velocity Aircraft Rocket"; W5 de.wikipedia "8,8-cm-Flak 41".

| item / unit           | src | real                                | RobZ now                                   |
|-----------------------|-----|-------------------------------------|--------------------------------------------|
| 20mm_mg151 (bf109g,   | W1  | 600-750 rpm; 705 m/s AP, 805 mine;  | speed 705, rate 700, damage_100 24 / 17 /  |
| il-2), in place       |     | AP 10-12 mm at 300 m, 60 deg        | 12 / 8 / 6 at 20-250 [E]                   |
| p-51mustang guns      | W2  | six .50 AN/M2, 1880 rounds          | browning_an_m2, ammo hmgun 1880            |
| arl_rs82.ammo (new)   | W3  | 6.8 kg, 0.45 kg explosive           | size_small, fg_rocket_medium 1.6, mass 6.8 |
| arl_hvar.ammo (new)   | W4  | 61 kg, 3.4 kg TNT / Comp B          | shell_verybig, fg_rocket_medium 8.4, 61 kg |
| arl_il2, arl_mustang  | -   | base launchers, in place            | fill arl_rs82 / arl_hvar; base speed kept  |
| il-2 load             | W3  | 8 RS-82                             | ammo katusha 8 -> arl_rs82 8               |
| bf109g load           | -   | no rocket launcher on the def       | ammo katusha 8 commented out               |
| air_bombju87,         | -   | -                                   | {from "air_bomb"}, own entity; base blast  |
| air_bomb_500lb,       |     |                                     | kept [E]                                   |
| air_new_bomb (new)    |     |                                     |                                            |
| flak41, in place      | W5  | 8000 kg firing, 11,200 kg travelling| mass 7800 -> 11200, robz_gun_g3 -> g4      |

Rocket filler value = 0.6 + 2.3 x filler kg, a fit of the RobZ rocket lines (calliope, nebel41, Land Mattress,
katusha) [I]. Weight convention: RobZ gun defs carry the travelling weight (flak18 / flak37 7800 kg; the Flak 36 is
about 5 t in firing position and 7.4 t travelling), so the Flak 41 takes 11,200 kg; over 8000 kg = robz_gun_g4 by
the inplace.js crash rule. This answers Set 199 (N-249 OPEN 7, flak 41 weight): closed.
Left base: bomb_dropper, bomb_dropper_il2, air_bomb, air_bomb_il2 (bomb blast on the base values; no RobZ bomb
scale exists yet), a6m_m21_86 and ju-52 guns (RobZ dshk / mg34 already), the il-2 cannon (real ShVAK / VYa, MG 151
class figures used [E]). The 18 copied breeds are RobZ 1.28.1 kits: every item resolves, taken as RobZ [I].

### 15.5 Checks

verify.js (part 8 new): VERIFY OK; missions 52, references 233823 with 0 unresolved, braces 0 bad, intMerged 42,
intFiles 26, intBad 0, in-place breeds 87 / units 20 with 0 bad. integrate.js --check: 0 files (rerun safe).
TexMod 6026 -> 1584 lines not fitting (5970 -> 1535 on in-place breeds); no misfit variant is missing from every
picture of the game and the mod, so none was dropped (each could fit a RobZ skin: an owner choice, N-249 OPEN 1).
Wrong-kind ammunition (integrate.js reading: every inventory item of a placed unit against its def guns): 179 left,
all present in the RobZ copy before this job (mostly .50 belts on US tanks whose roof gun the reading misses, and
type99 / arisaka / mg_mauser crew supply), plus 1 m3stuart_early Thompson magazine (crew supply). milint over the
mod: 153 before, 153 after (a middle run had 155: the dison / huon dangling id 0x8136, fixed by putting the
block back).
Text keys: 2 mission text keys have no .lng line (officer_capture1 in kharkov, officer_enemy_coastbattery in
crete); both are base game gaps, not from the mod: left.

## 16. Remaining mission issues fixed (job spremain, 2026-12-05)

Owner 2026-12-05: "Fix the remaining mission issues". Script: build/singleonly/remain.js (new, rerun safe,
--check, named alerts robz_rem_*), run after integrate.js; verify.js part 9 checks it. All built here is [T]: not
run in the game. The flak41 mass 11200 and class g4 are untouched (owner: "ignore the 41 comment").

### 16.1 Wrong-kind ammunition: a reader gap, nothing wrong in the missions

The 179 (+1) readings of part 15.5 came from the reader, not the missions. (a) Guns a unit carries as inventory
items were not counted: the .50 "browning" on the US tank roofs, mg42 / mg34 on hetzer and stuh42, type99_mg on
the Japanese tanks, crew rifles and smgs (174 lines). (b) Guns put into an inventory as entity ids
({item 0x8042 {user "mgun"}}: browningm2, browningm1919a4 on pg1, the springfield belt fits it) were not counted.
ammofit.js now has fillsAll (def guns + carried guns) and mission() (+ the id guns); integrate.js reads fillsAll.
Result: 3182 ammunition lines, 0 wrong, 4 rifle clips carried as supply (ho-ha3mgun arisaka7-7_clip:
khalkhingol 2, singapore, okinawa; kept). No item line changed.

### 16.2 TexMod lines the engine clears

Engine rule (texfit.js, engine code read [V]): a variant that is on no texture of the unit model is cleared and the default skin shows, so
commenting such a line out keeps the look the player sees. texfit.js reader gaps fixed first: (a) entries for worn
equipment pictures (helmet m38#1, brtish_afrc_col#d under entity/inventory/-equipment) fit (29 lines, OK_EQUIP);
(b) a comment on a CRLF line was not stripped (. stops at \r), so a commented entry still read.
Rules, counts (1555 lines in 34 missions):
  variant under another name on the unit skin -> mapped ............................ 0 (none found; case already
                                                                                         handled)
  single-line variant on no texture of the unit -> commented out ................... 1549 (608 eng_t2, 646
                                                                                         ger_t2, rest ger_com,
                                                                                         rus_t2, m3stuart_eng,
                                                                                         fuel, barricade_cobl*)
  block where nothing applies (skin textures the model does not use) -> block out .. 5
  entry whose variant picture is missing (pz6h_3#4, husky) -> entry line out ........ 1
Left that the engine would clear: 0 (verify: 4115 TexMod lines, all fit).

### 16.3 Text keys, planes, bombs, Il-2 cannon

- officer_capture1 (kharkov) and officer_enemy_coastbattery (crete): English texts [E] in the neighbouring style,
  each with a dated comment line; the base game lacks both keys too.
- bf109g: base line {item "ammo air_bomb_il2" 2} out (no bomb dropper; no mission gives it a bomb run: namur clears
  its inventory to bullet20, normandy / tobruk / narvik / balaton place it airborne without bombs). The katusha
  lines were handled in part 15; pg1 springfield belt fits its mission gun (16.1).
- Bombs on the RobZ cubic rule (BALANCE.md, 28 cm block 50 kg: 40 @3-8, 18 @8-15, 1.2 @25-35, 0.1 @40;
  f = (kg/50)^(1/3)), filler group shell_maximum, outer ring 0.1 at 55 / 53.5 / 55 m:
  | item           | real bomb                          | filler kg | f     | blast layers                           |
  |----------------|------------------------------------|-----------|-------|----------------------------------------|
  | air_bombju87   | SC 250 [H] (Wikipedia)             | 130       | 1.375 | 55@4-11, 24.8@11-20.5, 1.2@34.5-48     |
  | air_bomb_500lb | AN-M64 500 lb GP [K] recalled      | 120       | 1.339 | 53.6@4-10.5, 24.1@10.5-20, 1.2@33.5-47 |
  | air_new_bomb   | no mission uses it; SC 250 [E]     | 130       | 1.375 | as air_bombju87                        |
  Mass 250 / 227 / 250. Was {from "air_bomb"} with the base blast (25 @8-15).
- Il-2 cannon: new gun/23mm_vya, VYa-23 [H] (Wikipedia "Volkov-Yartsev VYa-23": 600-650 rpm, 905 m/s, 25 mm RHA at
  400 m): speed 905, rate 600, damage 32 at 100 m (25 at 400 m on the MG 151/20 falloff ratios [E]); il-2.def
  weapon 20mm_mg151 -> 23mm_vya. The il-2 missions are 1943-45, when the Il-2 carried the VYa-23.

### 16.4 milint and log findings

milint 153 -> 133. Fixed: 20 WARN_MI_ZONE_REF lines, zone "mission_inf" (defined nowhere) -> "mission_inf_act"
(normandy, crete, narvik, balaton, caroline; each defines mission_inf_act and the same trigger selects the pursuers
there) [I]. Left in single missions: 5 WARN_MI_TASK_REF "all_flags" (bastogne, namur, husky, sevastopol, guinea):
the "exit_flag: fail" trigger fails an undefined task, so only that action does nothing; owner choice (16.6). The
other 128 findings are in multiplayer maps / game sets (other jobs): MAP_MODE_UNDEFINED 1, MAP_NO_MODE 1,
WARN_MAP_MODE_FLAGS 55, WARN_MI_LINK_REF 32, INCLUDE_MISSING 2, WARN_MI_WAYPOINT_REF 3, WARN_MI_NEAR_DISTANCE 6,
WARN_MI_ZONE_REF 4, WARN_MI_POSE_AT_START 2, MAP_CAPTURE_CLIPS 13, WARN_MI_ENTITY_DUP 2, WARN_MI_TASK_REF 2,
MAP_WATER_PASSABLE 1, WARN_MI_ACTOR_STATE_ALL 1, WARN_MIS_UNIT_LEVEL_OFF 3.
Log "Unknown props : emit_on_sink blast_check": properties/tank_unarmed.ext line 139 had one string where the base
has "emit_on_sink" (RobZ start commit, blast_check read nowhere): set to {props "tank" "turret" "emit_on_sink"}, so
the base sink script runs again for unarmed vehicles [T]. Volume "bone ''" lines (32): model / def matters of
other jobs, listed only.
Unit defs named in the notes (a6m_m21_86, bf109g, p-51mustang, flak38, humber, pg1, m4a3m, universal_carrier):
every weapon and item resolves; the 2cm_flak38 / m4a3m rows of robz-structure-scheme-audit.md are damage picture
matters, not mission faults. 9 def-level lines on RobZ multiplayer defs read wrong kind, all crew / passenger
supply (m10wolverine, black_prince ammo mgun; m3_usa springfield_belt x2; type94 mortar fg; m3_eng british303_belt;
m3 rus_mg_belt x2; zsu37 bullet37 zenite): kept.

### 16.5 Checks

remain.js run 1: 48 writes to 45 files (36 missions, 2 .lng, 2 defs, tank_unarmed.ext, 3 bombs, new
23mm_vya); run 2: 0 files. integrate.js --check: 0. verify.js: VERIFY OK, part 9 wkLines 3182, wkBad 0, wkSupply 4, texLeft 0,
remBad 0. Load first in the game [T]: 02b_rus-sevastopol (il-2 VYa-23), a Ju 87 mission (SC 250 blast), a US air
strike (500 lb), 05_ger-kharkov and 07_ger-crete (the two texts), any mission with an unarmed vehicle sinking
(emit_on_sink); read game.log for Unknown props and stuff lines.

### 16.6 Owner decisions (my pick)

- air_new_bomb on SC 250 figures [E] (no mission uses it): keep.
- AN-M64 filler 120 kg is recalled [K]: check against a manual when one is at hand.
- Ju 87 centre bomb as SC 250 (not SC 500): SC 250.
- VYa-23 for every il-2 (missions 1943-45): keep.
- all_flags task refs: "exit_flag: fail" could fail extraction_flag instead; my pick leave (behaviour change).
- ho-ha arisaka clips and the 9 def supply lines: keep.
- multiplayer milint findings, volume bone log lines: other jobs.

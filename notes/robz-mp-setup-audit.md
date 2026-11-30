# RobZ Realism 1.31.0 - multiplayer set-up and name text audit

Read-only audit, 2026-11-29 (snapshot of the mod tree read at 21:26 EST; other jobs were editing the mod
at the same time, every fault row below was re-read from a fresh run just before this note was written).
Nothing in the mod was changed. Scripts and full tables: E:\arsenal-tmp\wave9\mpaudit\ (audit.js, gen_note.js,
*.tsv). Tags: [V] read in engine code or data, [I] inferred, not run in game.

Owner question: "check that no entity is missing its file that sets it up for multiplayer cw and such and
that they all have localizations".

## 1. What sets a unit up for multiplayer, and what each entry does

The game reads one unit list per match: the units_41 / units_42 / units_43 / units_44-45 / units_45 file in
resource/set/multiplayer/units/, picked by {apply "..."} in games/presets_*.inc (the mod's common.set is an
empty {units}) [V mp_unit.cpp:212-232, data]. Each list includes soldiers.set, squads.set, vehicles.set,
_macros.inc, the army card files and vehicles_x.set. units_41/42/43/45 also include years_soldiers.set and
years_compat.set; units_44-45 does NOT [V data]. So an entry that sits only in years_soldiers.set is missing
in a 1944-45 match.

Every {"name" ...} block in that list is a "unit card" [V mp_unit.cpp:47-75]. There are two kinds:

| kind         | example                                   | what it is                                       |
|--------------|-------------------------------------------|--------------------------------------------------|
| buy card     | ("squad_5" side(ger) name(grenadiers_40)) | a button in the buy menu; {content} = who spawns |
| roster entry | {"mp/ger/ger_officer" ("level_0_v2" ...)} | the set-up of ONE soldier breed or ONE entity    |

The roster entry is "the file that sets it up for multiplayer". It is found by name: a soldier by his breed
name (mp/<side>/<breed>), a vehicle or gun by its entity name (GetUnitCard, mp_unit.cpp:131-141) [V].
A vehicle card that spawns its own entity ({content "* ( ... )"}, the unit_vehicle_supporters type) is
itself the roster entry of that vehicle [V mp_unit.cpp:161-170]. Other vehicles (sequence, towed and hero
cards) take their entry from vehicles_x.set or from a "*" card of the same name.

"cw and such" are the fields of a roster entry. The soldier macros (level_N_v2, vet_N, ap_miner ...) write
{tags} {cp} {score} {basic} {breed} {cw}; the vehicle macro "extra" (sc(...) cw(...) cp(...)) writes
{score} {tags} {cw} {cp}:

| field   | what the game does with it                                             | when the entry is missing      |
|---------|------------------------------------------------------------------------|--------------------------------|
| cw      | capture weight: how much the unit counts when taking a flag            | 1.0 is used [V]                |
|         | (mp_mappointcapture.cpp:342)                                           |                                |
| cp      | command points: summed into the card's CP cost and the army's CP in    | counts 0 in the card's CP cost |
|         | use (mp_unit.cpp:185-195, mp_gameunitmanager.cpp:90-98, mp_player:299) | and the "is not a mp_unit!"    |
|         |                                                                        | warning goes to game.log [V]   |
| score   | points the enemy gets for killing it, shown on the score hint          | no points for the kill [V]     |
|         | (mp_game_combat.cpp:28-47, 140-150)                                    |                                |
| basic   | the entry survives when a preset re-applies a unit list (ApplyUnitSets) | may be dropped on re-apply [I] |
| breed   | marks the entry as a soldier (description path of the card)            | no player-visible effect [I]   |
| tags    | text tags (level_N side soldier)                                       | -                              |

A missing roster entry never crashes and never stops the card from being bought: spawning needs only the
breed file set/breed/<name>.set or the entity .def [V cardfix reader-faults.md, mp_player.cpp:200-205].
A card member with NO breed file and no entity spawns nobody, and the game.log shows "Can't preload the
'mp/...' entity" [V game.log 2026-11-28].

Name text (localization). The mod ships one language: localization/*.lng (English). Its desc.lng replaces
the base game's desc.lng completely (same path; the vanilla texts are copied into desc/vanilla/*.inc).
The base game itself has only localization.pak (English); as64/core/localization holds AS64 menu texts only.
So there is one language part to check, and a key counts only if the mod's own desc.lng tree has it [V].

| text            | key                                   | where shown, and what a missing key shows                |
|-----------------|---------------------------------------|----------------------------------------------------------|
| soldier         | desc/human/mp/<side>/<breed>          | unit panel line under the soldier's own name: the RAW KEY |
|                 | (desc/mod/human/<side>.inc)           | "desc/human/mp/ger/..." (eGC_PanelHuman.cpp:226) [V];    |
|                 |                                       | unit info window: empty name (ui_viewentity.cpp:279) [V]  |
| vehicle / gun   | desc/entity/<entity>                  | hover and panel name of the vehicle: empty               |
|                 |                                       | (eUnitDescription.cpp:41) [V]                            |
| buy card name   | desc/entity/<card>, else desc/squad/<card> | buy button and tooltip: RAW KEY "desc/squad/<card>"  |
|                 |                                       | (mp_unit.cpp:77-96) [V]                                  |
| buy card info   | info/squad/<card> or info/entity/<card> | no info button on that card (eUnitSpawnButton.cpp:233) |

No soldier breed in the mod is a hero breed, so every soldier with a missing key shows the raw key [V data].
Key case does not matter (eTag lower-cases) [V eTags.h].

## 2. How it was checked

- Each of the five unit lists was expanded the way the engine does (tools/lib/sdlx.js: defines, includes,
  %param replacement; (mod "price") blocks skipped as the retail exe does). 1806 / 1977 / 2226 / 2073 / 2364
  unit cards.
- A card is "buyable" in a year when its {tags} hold a tag of that year's {unitset} filter (41, 42, 43,
  44|45|sf, 45; mp_unit_filter.cpp:39-94). The fault lists below count only buyable cards.
- Each card's {content} was split like the engine (spaces; tokens starting "(" or ")" skipped; "*" = the
  card itself; name:count). Breed file = set/breed/<name>.set in the mod or the base gamelogic.pak; entity =
  a .def of that name in the mod or the base entity paks.
- Names were looked up in the mod's desc.lng and info.lng trees with their includes (tools/lib/lnginc.js).

## 3. Summary

| check                                                      | count  | fault list |
|------------------------------------------------------------|--------|------------|
| breed files under set/breed/mp/** (mod)                    | 1192   |            |
| - used by a card                                           | 1148   |            |
| - used, no name line                                       | 147    | F1         |
| - used, no roster entry in a year where a card has them    | 12     | F3         |
| - not used by any card (no fault)                          | 44     | 6.3        |
| buyable cards (any year)                                   | 1224   |            |
| - card name text missing                                   | 0      |            |
| - card info text missing (no info button)                  | 590    | 6.4        |
| card members with no breed file and no entity              | 0      | F6         |
| vehicles / guns used by buyable cards with no .def         | 0      |            |
| - no name line                                             | 7      | F2         |
| - no roster entry in a year where a card has them          | 10     | F4         |
| card member written with capitals (CP total misses it)     | 4      | F5         |
| roster lines with a field missing (cw, cp, score, ...)     | 0      | 5.         |
| cards with a ")" glued so a group may stay open            | 15     | 7.         |
| leftover roster entries (breed gone)                       | 5      | 8.         |
| leftover name lines (breed, entity or card gone)           | 395    | 8.         |

## 4. Fault lists, most serious first

Years: 41 = units_41 ... 44-45 = units_44-45. "first card" is the first buyable card that has the unit,
"+N" = N more cards (all in faults.tsv); "at" = card line in resource/set/multiplayer/units/ (.set dropped).

### F6 card members with no file (0)

None left. The five names another reader reported (jap__type99_at, ost_rifle, para5, volksgren_at,
volksgren_at2) are no longer in any card: today's card job replaced them, and they now appear only in
comments (the ;{price ... {note ...}} lines above jap/vehicles_all.set:99, ger2/vehicles_all.set:143,
eng/vehicles_45.set:142, ger/vehicles_44.set:159, and the "e.g." lines _macros.inc:1850 and :2185).
Neither the mod nor the base game has a breed file for any of the five [V].

F1 is the fault the owner remembers: the soldier panel shows "desc/human/mp/<side>/<breed>". 128 of the 147
are only in the 1941-1943 year lists (cards ported from 1.28.6 that use the old breed names, e.g.
fallschirm_mg where the 1944-45 cards use ger_fallschirm_mg). 19 are in a 1944-45 or 1945 list; look at
these first:
- eng/vehicles_45.set:142 paratrooper_platoon_hero(eng), changed today, now uses para_cpl, para_2ic, para2,
  para4, para_mortar: all five have no name line (they also have none in the 1941 paratroopers cards).
- eng/vehicles_43-44.set:168 paratrooper_platoon_hero(eng): eng_paratroopr_em2.
- ger_ss/vehicles_45.set:127/129 (two 1945 SS hero cards): grenadier_mg, grenadier_mg_asst, grenadier_pzfst,
  grenadier_rifle_grenadier, grenadier_sa, grenadier_sl, grenadier_stg, sniper2.
- ger/squads_44.set:219 ger_pzgren_mg34assist; jap/squads_44-45.set jap_snlf_mg_type99, light_mortar_asst,
  mgun_ammo; axis_minor/squads.set:50 axm_rom_vet_tankcommander_single (no roster entry either, F3).
None of the 147 keys exists anywhere: not in the mod, not in localization/_dropped/desc.inc, not in the
base game desc.lng, not in the mod's git history (checked for two of them) [V].

What the player sees, per list:
- F1 soldier, no name line: unit panel shows "desc/human/mp/<side>/<breed>" under his name; info window
  shows no name. Buying and fighting work.
- F2 vehicle or gun, no name line: empty name on hover and in the unit panel. 84_smoke_off_map and the two
  airborne_spawner entities are off-map helpers, so the player rarely sees them; the MG lafettes and
  m149_vet are real guns on the field. The buy cards themselves have their names.
- F3 soldier, no roster entry in that year: he spawns and fights, but killing him gives no score, his CP
  is not counted in the card cost or army CP, his capture weight is 1.0 (peers: crew 1.0, SS
  vehicle_supporter 0.25), and game.log gets "<name> is not a mp_unit!" while he lives [V code, not run].
  "*" = no entry in any year list; the others have one only in years_soldiers.set, which units_44-45 does
  not include.
- F4 vehicle or gun, no roster entry in that year: it spawns, but destroying it gives no score, it adds 0 CP
  to the card's CP cost, and it captures with weight 1.0 where its peers have 0 or 2 [V code; whether a
  vehicle is in the capture count at all is [I]].
- F5 member written with capitals in {content}: the roster entry exists (lower case) and is found in play,
  but the card's CP and score totals look the name up exactly as written (eUnits::Find, mp_unit.cpp:107)
  and miss it, so the card costs less CP than its parts [I, code read].

### F1 soldiers with no name line (147)

| soldier (set/breed/mp/...)                  | years       | first card                  | at                     |
|---------------------------------------------|-------------|-----------------------------|------------------------|
| axis_minor/axm_rom_vet_tankcommander_single | 44-45,45    | vet_tankcrew(axis_minor)    | axis_minor/squads:50   |
| eng/elite_40                                | 41          | elites_40(eng)              | eng/squads_40-41:20    |
| eng/elite_cpl                               | 41          | elites_40(eng)              | eng/squads_40-41:20    |
| eng/elite2_40                               | 41          | elites_40(eng)              | eng/squads_40-41:20    |
| eng/eng_paratroopr_em2                      | 43,44-45    | paratrooper_platoon_her~    | eng/vehicles_43-44:168 |
| eng/mgun_scot                               | 41          | riflemans_scot(eng)         | eng/squads_40-41:15    |
| eng/para                                    | 41          | paratroopers(eng) +1        | eng/squads_40-41:25    |
| eng/para_2ic                                | 41,45       | paratroopers(eng) +2        | eng/squads_40-41:25    |
| eng/para_cpl                                | 41,45       | paratroopers(eng) +2        | eng/squads_40-41:25    |
| eng/para_mortar                             | 41,45       | paratroopers(eng) +2        | eng/squads_40-41:25    |
| eng/para2                                   | 41,45       | paratroopers(eng) +2        | eng/squads_40-41:25    |
| eng/para4                                   | 41,45       | paratroopers(eng) +2        | eng/squads_40-41:25    |
| eng/rifle_scot                              | 41          | riflemans_scot(eng)         | eng/squads_40-41:15    |
| eng/squadleader_can                         | 41          | riflemans_can(eng)          | eng/squads_40-41:13    |
| eng/squadleader_scot                        | 41          | riflemans_scot(eng)         | eng/squads_40-41:15    |
| eng/sturmovik_cpl                           | 41          | stormtroopers(eng)          | eng/squads_40-41:27    |
| ger_ss/ap_miner                             | 41,42,43    | ap_miners(ger_ss)           | ger/squads_41:63       |
| ger_ss/at_miner                             | 41,42,43    | at_miners(ger_ss)           | ger/squads_41:68       |
| ger_ss/at_rifle                             | 41,42,43    | at_rifles(ger_ss)           | ger/squads_41:118      |
| ger_ss/at_rifle2                            | 41,42,43    | at_rifles(ger_ss)           | ger/squads_41:118      |
| ger_ss/bazooker                             | 43          | bazookers(ger_ss)           | ger/squads_43:132      |
| ger_ss/bazooker2                            | 43          | bazookers(ger_ss)           | ger/squads_43:132      |
| ger_ss/flamer                               | 41,42,43    | flamers(ger_ss)             | ger/squads_41:144      |
| ger_ss/flamer2                              | 41,42,43    | flamers(ger_ss)             | ger/squads_41:144      |
| ger_ss/gebirgs_mg                           | 42,43       | gebirgs_42(ger_ss) +1       | ger/squads_42:21       |
| ger_ss/gebirgs_mg_asst                      | 42,43       | gebirgs_42(ger_ss) +1       | ger/squads_42:21       |
| ger_ss/gebirgs_rifle                        | 42,43       | gebirgs_42(ger_ss) +1       | ger/squads_42:21       |
| ger_ss/gebirgs_sl                           | 42,43       | gebirgs_42(ger_ss) +1       | ger/squads_42:21       |
| ger_ss/gebirgs_sl_asst                      | 42,43       | gebirgs_42(ger_ss) +1       | ger/squads_42:21       |
| ger_ss/gebirgs_smg                          | 43          | gebirgs_43(ger_ss)          | ger/squads_43:21       |
| ger_ss/grenadier_mg                         | 42,43,45    | grenadiers_42(ger_ss) +3    | ger/squads_42:18       |
| ger_ss/grenadier_mg_39                      | 41,42,43    | grenadiers_41(ger_ss) +1    | ger/squads_41:20       |
| ger_ss/grenadier_mg_asst                    | 41,42,43,45 | grenadiers_41(ger_ss) +5    | ger/squads_41:20       |
| ger_ss/grenadier_pzfst                      | 45          | ss_grenadiers_with_gros~    | ger_ss/vehicles_45:129 |
| ger_ss/grenadier_rifle                      | 41,42,43    | grenadiers_41(ger_ss) +3    | ger/squads_41:20       |
| ger_ss/grenadier_rifle_grenadier            | 42,43,45    | grenadiers_42(ger_ss) +2    | ger/squads_42:18       |
| ger_ss/grenadier_sa                         | 43,45       | grenadiers_43(ger_ss) +2    | ger/squads_43:18       |
| ger_ss/grenadier_sl                         | 41,42,43,45 | grenadiers_41(ger_ss) +3    | ger/squads_41:20       |
| ger_ss/grenadier_smg                        | 41,42,43    | smgs2_40(ger_ss)            | ger/squads_41:109      |
| ger_ss/grenadier_stg                        | 45          | ss_grenadiers_with_gros~    | ger_ss/vehicles_45:129 |
| ger_ss/lssah_pzgren_at                      | 43          | lssah_pzgrens_43(ger_ss)    | ger/squads_43:52       |
| ger_ss/lssah_pzgren_at2                     | 43          | lssah_pzgrens_43(ger_ss)    | ger/squads_43:52       |
| ger_ss/lssah_pzgren_mg                      | 42,43       | lssah_pzgrens_42(ger_ss) +2 | ger/squads_42:47       |
| ger_ss/lssah_pzgren_mg_39                   | 41,42,43    | lssah_pzgrens_41(ger_ss) +1 | ger/squads_41:43       |
| ger_ss/lssah_pzgren_mg_asst                 | 41,42,43    | lssah_pzgrens_41(ger_ss) +4 | ger/squads_41:43       |
| ger_ss/lssah_pzgren_sl_asst_sa              | 43          | lssah_pzgrens_43(ger_ss)    | ger/squads_43:52       |
| ger_ss/oficer                               | 41,42,43    | officers(ger_ss)            | ger/squads_41:154      |
| ger_ss/pzgren_mg                            | 42,43       | pzgrens_42(ger_ss) +1       | ger/squads_42:37       |
| ger_ss/pzgren_mg_asst                       | 41,42,43    | pzgrens_41(ger_ss) +2       | ger/squads_41:33       |
| ger_ss/saper                                | 41,42,43    | sappers(ger_ss)             | ger/squads_41:73       |
| ger_ss/sniper                               | 41,42,43    | snipers(ger_ss)             | ger/squads_41:149      |
| ger_ss/sniper2                              | 43,45       | veteran_sniper_hero(ger~    | ger_ss/vehicles_43:128 |
| ger_ss/sniper3                              | 43          | sniper3(ger_ss)             | ger/squads_43:192      |
| ger_ss/ssvt_mg                              | 41,42,43    | ssvts_41(ger_ss)            | ger/squads_41:6        |
| ger_ss/ssvt_mg_asst                         | 41,42,43    | ssvts_41(ger_ss)            | ger/squads_41:6        |
| ger_ss/ssvt_rifle                           | 41,42,43    | ssvts_41(ger_ss)            | ger/squads_41:6        |
| ger_ss/ssvt_sl                              | 41,42,43    | ssvts_41(ger_ss)            | ger/squads_41:6        |
| ger_ss/ssvt_sl_asst                         | 41,42,43    | ssvts_41(ger_ss)            | ger/squads_41:6        |
| ger_ss/tk_pzgren_mg                         | 42,43       | tk_pzgrens_42(ger_ss) +2    | ger/squads_42:42       |
| ger_ss/tk_pzgren_mg_39                      | 41,42,43    | tk_pzgrens_41(ger_ss) +1    | ger/squads_41:38       |
| ger_ss/tk_pzgren_mg_asst                    | 41,42,43    | tk_pzgrens_41(ger_ss) +4    | ger/squads_41:38       |
| ger_ss/tk_pzgren_rifle                      | 41,42,43    | tk_pzgrens_41(ger_ss) +2    | ger/squads_41:38       |
| ger_ss/tk_pzgren_sa                         | 43          | tk_pzgrens_43(ger_ss)       | ger/squads_43:47       |
| ger_ss/tk_pzgren_sl                         | 41,42,43    | tk_pzgrens_41(ger_ss) +2    | ger/squads_41:38       |
| ger_ss/tk_pzgren_sl_asst                    | 41,42,43    | tk_pzgrens_41(ger_ss) +2    | ger/squads_41:38       |
| ger/fallschirm_fg_43                        | 43          | elites_43(ger) +2           | ger/squads_43:60       |
| ger/fallschirm_grenadier                    | 42,43       | elites_42(ger) +3           | ger/squads_42:55       |
| ger/fallschirm_mg                           | 42,43       | elites_42(ger) +4           | ger/squads_42:55       |
| ger/fallschirm_mg_39                        | 41,42,43    | elites_41(ger) +2           | ger/squads_41:51       |
| ger/fallschirm_mg_asst                      | 43          | elites_43(ger) +1           | ger/squads_43:60       |
| ger/fallschirm_mg_asst_39                   | 41,42,43    | elites_41(ger) +5           | ger/squads_41:51       |
| ger/fallschirm_rifle                        | 43          | elite3(ger)                 | ger/squads_43:154      |
| ger/fallschirm_sl_asst_smg                  | 41          | elites_41(ger) +1           | ger/squads_41:51       |
| ger/fallschirm_sniper                       | 41,42,43    | elites_41(ger) +5           | ger/squads_41:51       |
| ger/fusilier_mg                             | 42,43       | fusiliers_42(ger) +1        | ger/squads_42:24       |
| ger/fusilier_mg_asst                        | 41,42,43    | fusiliers_40(ger) +2        | ger/squads_41:23       |
| ger/fusilier_sa                             | 43          | fusiliers_43(ger)           | ger/squads_43:24       |
| ger/fusilier_sl                             | 41,42,43    | fusiliers_40(ger) +2        | ger/squads_41:23       |
| ger/fusilier_sl_asst                        | 41,42,43    | fusiliers_40(ger) +2        | ger/squads_41:23       |
| ger/gd_pzgren_mg                            | 43          | grenadiers_elite_43(ger) +1 | ger/squads_43:37       |
| ger/gd_pzgren_mg_asst                       | 43          | grenadiers_elite_43(ger) +1 | ger/squads_43:37       |
| ger/gd_pzgren_sa_scope                      | 43          | grenadiers_elite_43(ger)    | ger/squads_43:37       |
| ger/gebirgsjager_mg                         | 42,43       | gebirgsjager_42(ger) +1     | ger/squads_42:52       |
| ger/gebirgsjager_mg_asst                    | 41,42,43    | gebirgsjager_41(ger) +2     | ger/squads_41:48       |
| ger/gebirgsjager_smg                        | 43          | gebirgsjager_43(ger)        | ger/squads_43:57       |
| ger/ger_pzgren_mg34assist                   | 44-45,45    | stormtrooper6_39(ger)       | ger/squads_44:219      |
| ger/grenadier_mg                            | 42,43       | grenadiers_42(ger) +2       | ger/squads_42:15       |
| ger/grenadier_mg_39                         | 41,42,43    | grenadiers_40(ger) +1       | ger/squads_41:17       |
| ger/grenadier_mg_asst                       | 41,42,43    | grenadiers_40(ger) +4       | ger/squads_41:17       |
| ger/grenadier_rifle                         | 41,42,43    | grenadiers_40(ger) +3       | ger/squads_41:17       |
| ger/grenadier_rifle_grenadier               | 42,43       | grenadiers_42(ger) +1       | ger/squads_42:15       |
| ger/grenadier_sa                            | 43          | grenadiers_43(ger) +1       | ger/squads_43:15       |
| ger/grenadier_smg                           | 41,42,43    | smgs2_40(ger)               | ger/squads_41:111      |
| ger/jager_mg                                | 42,43       | jagers_42(ger) +1           | ger/squads_42:27       |
| ger/jager_mg_asst                           | 42,43       | jagers_42(ger) +1           | ger/squads_42:27       |
| ger/jager_sa                                | 43          | jagers_43(ger)              | ger/squads_43:27       |
| ger/jager_smg                               | 43          | jagers_43(ger)              | ger/squads_43:27       |
| ger/radioman_mortar                         | 41,42,43    | radioman_mortar(ger)        | ger/squads_41:160      |
| ger/sniper3                                 | 43          | sniper3(ger)                | ger/squads_43:188      |
| ger/sturmovik_sl_asst                       | 41,42,43    | stormtroopers_41(ger) +2    | ger/squads_41:28       |
| ger/sturmovik6_39                           | 41,42,43    | stormtroopers_41(ger) +1    | ger/squads_41:28       |
| jap/charger_rifle                           | 42,43       | home_guards_42(jap)         | jap/squads_42-43:6     |
| jap/charger_smg                             | 42,43       | home_guards_42(jap)         | jap/squads_42-43:6     |
| jap/elite_ig1                               | 42,43       | elites_ig_42(jap) +1        | jap/squads_42-43:24    |
| jap/elite_ig1b                              | 42,43       | elites_ig_42(jap)           | jap/squads_42-43:24    |
| jap/elite_ig2                               | 42,43       | elites_ig_42(jap) +1        | jap/squads_42-43:24    |
| jap/elite_ig4                               | 42,43       | elites_ig_42(jap)           | jap/squads_42-43:24    |
| jap/elite_takasago_lmg                      | 42,43       | elites_42_takasago(jap) +1  | jap/squads_42-43:29    |
| jap/elite_takasago_rifle                    | 42,43       | elites_42_takasago(jap)     | jap/squads_42-43:29    |
| jap/elite_takasago_rifle2                   | 42,43       | elites_42_takasago(jap) +1  | jap/squads_42-43:29    |
| jap/jap_snlf_mg_type99                      | 44-45,45    | stormtroopers(jap)          | jap/squads_44-45:63    |
| jap/light_mortar                            | 42,43       | type89mortarinf(jap)        | jap/squads_42-43:80    |
| jap/light_mortar_asst                       | 44-45,45    | type89_section(jap)         | jap/squads_44-45:38    |
| jap/mgun_ammo                               | 44-45,45    | riflemans(jap) +4           | jap/squads_44-45:30    |
| jap/mgun2                                   | 42,43       | riflemans_t96_42(jap) +1    | jap/squads_42-43:16    |
| jap/mgun3                                   | 42,43       | mg3(jap)                    | jap/squads_42-43:92    |
| jap/rifle2b                                 | 42,43       | smgs_42(jap)                | jap/squads_42-43:11    |
| jap/rifleb                                  | 42,43       | riflemans_t96_42(jap) +2    | jap/squads_42-43:16    |
| jap/smg3                                    | 42,43       | smg3(jap)                   | jap/squads_42-43:75    |
| jap/sniper2                                 | 42,43       | snipers2(jap)               | jap/squads_42-43:117   |
| rus/elite_40                                | 41          | elites_40(rus) +1           | rus/squads_41-42:30    |
| rus/elite_mg_asst                           | 41,42       | elites_40(rus) +1           | rus/squads_41-42:30    |
| rus/elite2_40                               | 41          | elites_40(rus)              | rus/squads_41-42:30    |
| rus/home_guard_mg                           | 41,42       | home_guards_41(rus) +1      | rus/squads_41-42:6     |
| rus/home_guard3                             | 41,42       | home_guards_41(rus) +1      | rus/squads_41-42:6     |
| rus/radioman_mortar                         | 41,42       | radioman_mortar(rus)        | rus/squads_41-42:131   |
| rus/rifle_sa                                | 41,42       | rifle_sa(rus)               | rus/squads_41-42:78    |
| rus/sniper3                                 | 41,42       | snipers3(rus)               | rus/squads_41-42:122   |
| usa/devil_brigade_demo                      | 42          | devils_brigade(usa)         | usa/squads_42:42       |
| usa/devil_brigade_grenadier                 | 42          | devils_brigade(usa)         | usa/squads_42:42       |
| usa/devil_brigade_mg                        | 42          | devils_brigade(usa)         | usa/squads_42:42       |
| usa/devil_brigade_radio                     | 42          | devils_brigade(usa)         | usa/squads_42:42       |
| usa/devil_brigade_rifle                     | 42          | devils_brigade(usa)         | usa/squads_42:42       |
| usa/devil_brigade_sl                        | 42          | devils_brigade(usa)         | usa/squads_42:42       |
| usa/elite_sgt                               | 42          | elites(usa) +1              | usa/squads_42:23       |
| usa/elite3b                                 | 42          | elites(usa) +2              | usa/squads_42:23       |
| usa/elite4_sgt                              | 42          | specialinf(usa)             | usa/squads_42:18       |
| usa/eliteb                                  | 42          | elites(usa) +1              | usa/squads_42:23       |
| usa/elitec                                  | 42          | elites(usa) +1              | usa/squads_42:23       |
| usa/paramarine                              | 42          | paramarines(usa) +2         | usa/squads_42:30       |
| usa/paramarine_sgt                          | 42          | paramarines(usa) +1         | usa/squads_42:30       |
| usa/paramarine2                             | 42          | paramarines(usa) +1         | usa/squads_42:30       |
| usa/paramarine3                             | 42          | paramarines(usa) +2         | usa/squads_42:30       |
| usa/paramarineb                             | 42          | paramarines(usa) +1         | usa/squads_42:30       |
| usa/radioman_mortar                         | 42          | radioman_mortar(usa)        | usa/squads_42:137      |
| usa/rifle3                                  | 42          | rifle3(usa)                 | usa/squads_42:78       |
| usa/sturmovik_sgt                           | 42          | stormtroopers(usa)          | usa/squads_42:37       |

### F2 vehicles and guns with no name line (7)

| entity                       | years       | cards | first card                     | at                      |
|------------------------------|-------------|-------|--------------------------------|-------------------------|
| 84_smoke_off_map             | 44-45       | 6     | smoke_seq1                     | eng/vehicles_43-44:151  |
| airborne_spawner_m1_57mm     | 43,44-45,45 | 1     | paradropped_m1_57mm_at_gun_he~ | usa/vehicles_43-45:135  |
| airborne_spawner_m8_howitzer | 43,44-45,45 | 1     | paradropped_m8_howitzer_hero(~ | usa/vehicles_43-45:131  |
| m149_vet                     | 44-45,45    | 1     | m149_hero(axis_minor)          | axis_minor/vehicles:154 |
| mg34_lafette_ger2            | 44-45,45    | 1     | mg34_lafette_ger2              | ger2/vehicles_all:26    |
| mg42_lafette_ger2            | 44-45,45    | 1     | mg42_lafette_ger2              | ger2/vehicles_all:27    |
| mg42_lafette_ss              | 44-45       | 2     | mg42_lafette_ss                | ger_ss/vehicles_44:28   |

### F3 soldiers with no roster entry (12)

| soldier (* = no entry in any year)            | missing in  | first card              | at                           |
|-----------------------------------------------|-------------|-------------------------|------------------------------|
| axis_minor/axm_hun_tankcommander_single *     | 44-45,45    | tankcrew(axis_minor)    | axis_minor/squads:47         |
| axis_minor/axm_rom_vet_tankcommander_single * | 44-45,45    | vet_tankcrew(axis_m~    | axis_minor/squads:50         |
| eng/elite_tankman                             | 44-45       | cometa34_elite_gun +2   | eng/vehicles_43-44:127       |
| ger_ss/vehicle_supporter                      | 44-45       | pzgren_mech(ger_ss) +47 | ger/squads_44:83             |
| ger/flamer                                    | 44-45       | flamers(ger)            | ger/squads_44:247            |
| jap/elite_ig1h *                              | 44-45,45    | imperial_guard_defe~    | jap/vehicles_all:184         |
| jap/elite_vehicle_supporter *                 | 43,44-45,45 | elite_200mm_rocket_~ +1 | jap/vehicles_all:195         |
| rus_guard/elite_tankman *                     | 44-45,45    | elite_t_34_85_hero(~ +2 | rus_guard/vehicles_43-45:118 |
| rus_guard/elite_tankman2 *                    | 44-45,45    | elite_t_34_85_hero(~ +2 | rus_guard/vehicles_43-45:118 |
| rus/rus_tankman2_single *                     | 43,44-45,45 | tankmans(rus)           | rus/squads_43-45:98          |
| usa/elite_tankman *                           | 44-45,45    | m4a3e8_76_w_fury_he~    | usa/vehicles_43-45:145       |
| usa/elite_tankman2 *                          | 44-45,45    | m4a3e8_76_w_fury_he~    | usa/vehicles_43-45:145       |

### F4 vehicles and guns with no roster entry (10)

| entity            | missing in years | cards | first card                     | at                          |
|-------------------|------------------|-------|--------------------------------|-----------------------------|
| fiat35            | 44-45,45         | 1     | bersaglieri_mot(axis_minor)    | axis_minor/squads:40        |
| gmc_inf           | 43,44-45,45      | 1     | red_ball_express_hero(usa)     | usa/vehicles_43-45:122      |
| guzzi-sa500       | 44-45,45         | 1     | bersaglieri_motorcycle(axis_m~ | axis_minor/squads:38        |
| k50_tractor       | 44-45            | 1     | pak43_towed_hun                | axis_minor/vehicles:46      |
| m3                | 44-45,45         | 1     | shock_assault_mech(rus)        | rus/squads_43-45:61         |
| m3_rus_single     | 43               | 1     | m3_guard(rus_guard)            | rus_guard/vehicles_43-45:9  |
| pak40             | 42,43,45         | 1     | mechanized_75mm_pak_40_platoo~ | ger_ss/vehicles_42:111      |
| sdkfz251_1        | 44-45,45         | 1     | mechanized_20mm_flak_38_hero(~ | ger_ss/vehicles_44:169      |
| t34m_single       | 43               | 1     | t34m_guard(rus_guard)          | rus_guard/vehicles_43-45:15 |
| type4_200mm_elite | 43,44-45,45      | 1     | elite_200mm_rocket_hero(jap)   | jap/vehicles_all:195        |

### F5 member name written with capitals (4)

| member as written                   | years    | cards | first card                     | at                      |
|-------------------------------------|----------|-------|--------------------------------|-------------------------|
| Botond                              | 44-45,45 | 1     | motorized_hungarian_rifles(ax~ | axis_minor/squads:20    |
| mp/axis_minor/axm_ita_tankCommander | 44-45    | 4     | m1139_seq                      | axis_minor/vehicles:73  |
| mp/ger/ger_pzgren_mg42Assist        | 44-45,45 | 1     | stormtrooper6(ger)             | ger/squads_44:222       |
| Resita                              | 44-45,45 | 1     | static_defence_hero(axis_mino~ | axis_minor/vehicles:149 |

## 5. Roster fields ("cw and such")

Every roster line that a buyable card uses has all its fields: 2557 soldier lines with cw, cp, score,
basic and breed; 1173 "*" vehicle cards and 298 vehicles_x.set lines with cw, cp and score (counts are
per year list). No value is non-numeric [V script]. Values that are 0 follow a pattern, not a fault: crew
and vehicle_supporter breeds have cp 0 and score 0 (the vehicle card carries the cost); vehicles have cw 0
except support weapons (2) and 5 lines with 1. The zero lines are in roster_odd.tsv.
Two call sites lex oddly and were not judged here: vehicles.set:25-26 is reached with "10w" / "10p"
(the engine reads number 10 plus a stray word), and rus_guard/vehicles_43-45.set:62 passes vehicle1(bm8-48)
into {info %vehicle1}, where the engine splits bm8 from -48, so that card's info key is likely
info/entity/bm8 [I].

## 6. Other findings (not faults for the player)

6.1 Spot list of units added today. All three are clean.

| unit                         | roster entry               | name line (desc/mod/human) | cards                  |
|------------------------------|----------------------------|----------------------------|------------------------|
| rus/rus_at_rifle_ptrs        | soldiers.set:473, all      | rus.inc:42                 | rus/vehicles_44-45:128 |
| jap/jap_rifle_grenadier_asst | soldiers.set:346, all      | jap.inc:126                | jap/vehicles_all:99    |
| jap/rifle_grenadier_he       | years_soldiers.set:449     | jap.inc:128                | jap/squads_42-43:16,19 |

All three breed files are in the mod. rifle_grenadier_he is used only in 1942-43 cards, so the missing
44-45 entry does not matter. Its squad-mates in those two cards, rifleb and mgun2, have no name line (F1).
git status shows no other new file under resource/set/breed.

6.2 Members with count 0 (":0"): 66 card lines carry a member such as mp/ger/tankman2:0. The engine spawns
nobody for count 0 [V cardfix reader-faults.md]; it is the macros' way to leave a slot empty. List: node
groups.js in the scratch folder.

6.3 Breed files no card uses: 44 (breedfiles.tsv, used_worlds = UNUSED); 21 of them have no name line and
8 have no roster entry. Harmless while unused.

6.4 Buy cards with no info text: 590 of 1224 buyable cards have no info/squad or info/entity key, so they
show no info button (vehicle cards still show it when the game can list facts about the vehicle). Not a
raw key. cards.tsv, column info_has.

## 7. Group form, to be read by the owner (15 cards)

In these cards a ")" is glued to a member's count (e.g. "mp/x/tankman2:1)") and another vehicle follows.
The engine closes a group only on a token that starts with ")", so the group of the first vehicle may stay
open and the next vehicle could spawn as its cargo [I, code read, not run]. Not called broken here.

| card                                     | at                           | years where buyable |
|------------------------------------------|------------------------------|---------------------|
| resita_seqx2                             | axis_minor/vehicles:37       | 44-45, 45           |
| hungarian_recon_hero(axis_minor)         | axis_minor/vehicles:132      | 44-45, 45           |
| hungarian_mobile_unit_hero(axis_minor)   | axis_minor/vehicles:136      | 44-45, 45           |
| ha-go_seqx2(jap)                         | jap/vehicles_all:64          | 42, 43, 44-45, 45   |
| m4a3_75_seqx2(usa)                       | usa/vehicles_43-45:95        | 44-45, 45           |
| m4a3e8_seqx2(usa)                        | usa/vehicles_43-45:101       | 44-45, 45           |
| red_ball_express_hero(usa)               | usa/vehicles_43-45:122       | 43, 44-45, 45       |
| staghound_seqx2(eng)                     | eng/vehicles_43-44:72        | 43, 44-45           |
| cromwell_mk_iv_seqx2(eng)                | eng/vehicles_43-44:95        | 44-45               |
| cromwell_mk_vii_seqx2(eng)               | eng/vehicles_43-44:97        | 44-45               |
| mechanized_guards_squads_hero(rus_guard) | rus_guard/vehicles_43-45:114 | 44-45, 45           |
| stug3g_seqx2(ger)                        | ger/vehicles_44:135          | 44-45               |
| sturmkampfgruppe_hero(ger)               | ger/vehicles_44:171          | 44-45               |
| t34_2_seqx2(rus)                         | rus/vehicles_44-45:93        | 44-45, 45           |
| t34_3_seqx2(rus)                         | rus/vehicles_44-45:100       | 44-45, 45           |

281 more cards have a glued ")" on their last member only, where nothing follows it. Full contents:
group_open.tsv.

## 8. Leftovers (point at something that no longer exists; no fault for the player)

Roster entries whose breed file is gone (5). Four look like a misspelt twin of an F3 soldier:

| roster entry, soldiers.set line                    | likely meant (F3 soldier)                      |
|----------------------------------------------------|------------------------------------------------|
| mp/eng/eng_elite_tankman, 3336                     | mp/eng/elite_tankman (44-45 cards)             |
| mp/eng/eng_elite_tankcommander, 3396               | -                                              |
| mp/jap/jap_elite_vehicle_supporter, 3422           | mp/jap/elite_vehicle_supporter                 |
| mp/axis_minor/axm_rom_vet_tankman2_single, 3612    | mp/axis_minor/axm_rom_vet_tankcommander_single |
| mp/axis_minor/axm_hun_tankmancommander_single, 3760 | mp/axis_minor/axm_hun_tankcommander_single    |

Name lines whose unit is gone: 142 desc/human (no breed file), 66 desc/entity (no .def), 187 desc/squad
(no card in any year list and no entity of that name). leftover_text.tsv lists each with file:line.
Treat this part as a list to read, not to delete: some keys serve cards that a later version may bring
back.

## 9. What could not be checked, and why

- Nothing was run in the game: the effects in section 4 come from reading the engine source and the data
  ([V] = code or data read, still [T] in game). One match with an F1 soldier would show it in a minute.
- "Buyable" = the card's year tag passes the preset's {unitset} filter. The army tag, doctrine limits and
  buy-menu tab were not applied.
- Config overrides "units/<name>/desc" (eUnitDescription.cpp:24) were not searched; the mod is not known
  to use them.
- Whether a vehicle takes part in the flag capture count (F4 cw effect) was not traced past
  mp_mappointcapture.cpp:325-342.
- Name lines were checked for presence and empty text only, not for wrong or placeholder wording.
- Other jobs edited the mod while it was read; the fault rows come from a second full run made just
  before writing, not from a line-by-line re-read.

## Machine tables (E:\arsenal-tmp\wave9\mpaudit\)

| file                     | what                                                                 |
|--------------------------|----------------------------------------------------------------------|
| cardmembers.tsv          | every member of every card per year list: file, roster, name, buyable |
| cards.tsv                | every card: name key, info key, glued ")", tags, content, buyable    |
| roster.tsv               | every roster entry: cw, cp, score, basic, breed, tags, site          |
| breedfiles.tsv           | every mod breed file: roster years, card years, name line            |
| faults.tsv               | the F1-F5 rows of this note, with card counts                        |
| group_open.tsv           | the 15 cards of section 7                                            |
| leftover_roster.tsv      | section 8 roster entries                                             |
| leftover_text.tsv        | section 8 name lines                                                 |
| roster_odd.tsv           | roster lines with a 0 value (section 5)                              |
| missing_names_parked.tsv | F1/F2 keys checked against localization/_dropped                     |

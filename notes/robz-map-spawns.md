# RobZ Realism: multiplayer spawn points against the lobby limit (job spawnfix, 2026-12-04)

Owner, 2026-12-04: "Add spawns to the maps" (answer to: 21 maps have fewer usable player spawn points than their
lobby limit). Scope, owner: "you also need to do assault zones and frontlines for these".
Size rule, owner: "Assault zones was the actual size reference you should have been using".
Notes entry: notes/robz-open-items.md N-189. CHANGES and BALANCE 0zzzzd. Nothing run in the game: all [T].
Survey: E:/arsenal-tmp/wave23/spawns/report.md. Records: E:/arsenal-tmp/wave23/spawnfix.records.md.

## The rule

- Lobby limit per map and mode: map.info {game {maxPlayers N}}, overridden by <mode>.info, default 16; rounded up
  to even, 2..16. Players per team = limit / 2 (every RobZ mode has teams a and b). [V code]
- Each player of team T in team slot n needs a map_point entity (not a flag) with {team T} and {order n}
  (order 0 = any slot), in <mode>.mi or in the map file. Missing: "MapPoint not found", fatal at match start.
  So team T needs orders 1 .. limit/2. Extra points and duplicates do no harm. [V code, TST-34 V live]
- Frontline: both teams need phase 1 points order 1..N; team b also needs order 1..N in every later phase it
  retreats to. [V code]
- Mode names: combat.mi = Combat; battle_zones.mi = Assault Zones (battle_zones.set); frontline.mi = Frontlines.
- Map size (owner ruling): the lobby limit of the Assault Zones mode. Every mode of a map (Combat, Assault Zones,
  Frontlines with all phases) needs points per team up to that size. A map with no Assault Zones mode uses its
  map.info limit. In all RobZ maps every mode reads the same limit (no RobZ <mode>.info), so the two rules agree.
- Point entries: copy the shape of a neighbour in the same file; new entity id unused in the .mi and the map file
  (the id space is shared: Tags lines name map ids); MID unique in the .mi. Comment lines (;) are legal in .mi
  (SDL lexer, gem/io/eSDLParser.cpp, `;` comment to line end) but an editor save drops them.

## What was changed (a/b = points per team; slots needed = limit / 2)

| map                      | mode         | lim | before a/b | now | what; from where (bz = battle_zones)           |
|--------------------------|--------------|-----|------------|-----|------------------------------------------------|
| 3v3_alexandria           | battle_zones | 3v3 | 6/0        | 3/3 | east group (faces west) to team b, names b1-b3 |
| 3v3_alexandria           | combat       | 3v3 | 6/0        | 3/3 | same as battle_zones                           |
| 8v8_lombardy2            | combat       | 8v8 | 16/0       | 8/8 | points named b1-b8 to team b (as in bz)        |
| 4v4_stanlingrad_2        | combat       | 4v4 | 4/4 no b4  | 4/4 | point b5 order 5 renamed b4 order 4            |
| 6v6_bulge_remix2         | battle_zones | 6v6 | 6/6 no b6  | 6/6 | point b6 had order 2: order 6                  |
| 6v6_pomorze              | combat       | 6v6 | 6/6 gaps   | 6/6 | a8 -> a3, a7 -> a6, b7 -> b5 (3+3 groups)      |
| 8v8_warfare_2            | battle_zones | 8v8 | 8/8 no a8  | 8/8 | point a8 had order 3: order 8                  |
| a_frontlines/5v5_factory | frontline    | 5v5 | b ph3 gaps | ok  | phase 3: b33 order 2 -> 3, b35 2 -> 5          |
| 3v3_tobruk_outskirts     | combat       | 3v3 | 2/2        | 3/3 | new a3 b3: lines a1-a2, b1-b2 continued        |
| 4v4_satsinsgerad         | combat       | 4v4 | 3/3        | 4/4 | new a4 b4 copied from bz (a1-a3 same)          |
| 5v5_astrakhan            | combat       | 5v5 | 3/3        | 5/5 | new a4 a5 b4 b5 copied from bz                 |
| 5v5_astrakhan_remixed    | combat       | 5v5 | 3/3        | 5/5 | as 5v5_astrakhan (same map, same file)         |
| 5v5_warfare3_remix       | combat       | 5v5 | 4/4        | 5/5 | new a5 b5: line continued by mean gap          |
| 5v5_warfare3_remix       | battle_zones | 5v5 | 4/4        | 5/5 | new a5 b5 on the new combat spots              |
| 6v6_bulge                | combat       | 6v6 | 5/5        | 6/6 | new a6 b6 copied from bz                       |
| 6v6_bulge_remix          | combat       | 6v6 | 5/5        | 6/6 | new a6 b6 copied from bz                       |
| 6v6_bulge_remix2         | combat       | 6v6 | 5/5        | 6/6 | new a6 b6 copied from bz (b6 fixed)            |
| 6v6_bulge_remix3         | combat       | 6v6 | 5/5        | 6/6 | new a6 b6 copied from bz                       |
| 6v6_kalinina             | combat       | 6v6 | 4/4        | 6/6 | new a5 a6 b5 b6 copied from bz                 |
| 6v6_warfare_3            | combat       | 6v6 | 4/4        | 6/6 | new a5 a6 b5 b6 copied from bz                 |
| 6v6_westland             | combat       | 6v6 | 4/4        | 6/6 | new a5 a6 b5 b6 copied from bz                 |
| 8v8_country_fields       | combat       | 8v8 | 5/5        | 8/8 | bz a6-a8, b6-b8 moved by the team shift        |
| 8v8_moldova              | combat       | 8v8 | 5/5        | 8/8 | 2nd row: bz a6-a8 moved; b = mirror of a       |
| 8v8_moldova_144mid       | combat       | 8v8 | 5/5        | 8/8 | 2nd row on the centre side; b mirrored         |
| 8v8_warfare_2            | combat       | 8v8 | 5/5        | 8/8 | new a6-a8 b6-b8 copied from bz                 |

- Shift: in 8v8_country_fields every combat point is its battle_zones point moved by one fixed offset per team
  (a: -1937, +19; b: +1406, +356); a raw copy of battle_zones a8 would sit on combat a1, so the offset was used.
- 8v8_moldova: the combat line runs off the world edge both ways; battle_zones is two rows, so the second row was
  moved like a1-a4. 8v8_moldova_144mid: behind the line is past the world edge, so the row sits in front of it.
- Facing (xform zl) copied from the source point or the neighbour; Position given without z (as most points).
- Every changed or new point has a comment line "; 2026-12-04 spawnfix (owner: ...)" above it.
- After: the checker (survey script, copy in E:/arsenal-tmp/wave23/spawnfix/spawns.js) shows all 534 rows of all
  266 map folders with no missing slot (346 OK, 148 OK with extras, 25 uneven but covered, 15 non-mode files).

## All modes of these maps (owner scope: assault zones and frontlines)

- Every map above now has Combat and Assault Zones (battle_zones) up to the lobby limit, both teams.
- No frontline mission file in any of the 20 maps (3v3_alexandria .. 8v8_warfare_2): no Frontlines mode there.
  Not built (owner to decide).
- a_frontlines/5v5_factory has only frontline.mi: no Combat and no Assault Zones mode. Not built (owner to decide).
- Other maps (outside these 21): no Assault Zones or Frontlines mode is short (checker, all modes, all maps).

## All RobZ maps: sizes (read only outside the 21; full table notes/robz-map-sizes.tsv)

- 207 RobZ map folders (mission files from the mod). Per folder: Assault Zones limit, the limit of every other
  mode, the <N>P at the front of the lobby name (localization/mission_multi/mod/multi.inc, a_frontlines.inc; read
  only, as of 23:15 after job mapnames), and every mode short of points against the Assault Zones size.
- Result after this job: no mode limit differs from the Assault Zones limit, no <N>P differs (186 names with <N>P,
  all equal), no mode of any map is short of spawn points (frontline: all phases).
- Flagged only for having no Assault Zones mode (21, all frontline-only, size = map.info, all covered):
  a_frontlines/ 1v1_icy_village, 2v2_ardennes_original, 2v2_city_edge, 2v2_fortress, 2v2_ice_castle, 2v2_moskow,
  2v2_silent_town, 2v2_the_hill_138, 3v3_dead_hils, 3v3_dogma, 3v3_durst, 3v3_grabenkrieg, 3v3_jungle, 3v3_mud,
  3v3_omaha, 3v3_railway_crossings, 3v3_sevastopol, 3v3_winter_station, 4v4_flankenmaneuver, 4v4_hochgebirge,
  5v5_factory. Their names carry no <N>P (only the right-hand XvX).

## Not sure [I] / left as found

- [I] Placement checked only for world bounds (Clips world), gap to other spawns and map entities within 150-400
  units; not for height, slope or water depth. Ocean is off on all these maps; no water entity near any new point.
- [I] 5v5_astrakhan and _remixed b5 (copied from battle_zones b5): reeds (cane3) within 11 units, willow at 110:
  may be a river bank. The battle_zones mode uses the same spot.
- [I] 8v8_warfare_2 combat a7 (copied from battle_zones a7): railroad bridge entity 83 units away; a6 and a8
  240-400 units. The battle_zones mode uses the same spots.
- [I] Close neighbours (designer spots from battle_zones): 6v6_bulge b6 178 units from b2, 6v6_bulge_remix a6 154
  from a3, 6v6_kalinina a6 243 from a2, 6v6_westland b5-b6 150 apart.
- [I] Copied points can sit far from the combat group (6v6_warfare_3 a6 about 4700 units from a4, 6v6_westland,
  8v8_warfare_2 about 1900 units in front of the combat line). They are on the own side and used in battle_zones.
- 3v3_alexandria: which side is team b was chosen from the entity order (the east group was added after the west
  group and copied its names); swapping sides would be harmless.
- Left, harmless: 4v4_westland points named a5, a6 carry team b (4v4, covered); 8v8_sarbogard2 battle_zones a1
  twice; 8v8_moldova_144mid combat a1 (y 9253) lies past the world clip (y 9073), as before; leftover non-mode
  files such as 4v4_stanlingrad_2/0.mi; lobby size vs folder name (3v3_russy_2 2v2, 4v4_melting_pot battle_zones
  5v5, 6v6_russian_summer_3 battle_zones 7v7, 6v6_sainte_mere_eglise_2 battle_zones 8v8).
- Not checked: the packed game copy (role paks); deploy by the packer from the loose tree.

## Game tests [T]

1. Pack the mod. Host 3v3_alexandria (Combat and Assault Zones) with a player or bot in team b slot 1: no
   "MapPoint not found" in game.log; team b starts in the east.
2. 8v8_lombardy2 Combat with team b filled: team b starts in the south-east.
3. Full lobbies (all slots, bots allowed) on 8v8_moldova, 8v8_moldova_144mid, 8v8_country_fields, 8v8_warfare_2,
   6v6_warfare_3, 6v6_westland, 6v6_kalinina, 5v5_astrakhan (Combat): every player gets units on land, none in
   water or a building; read game.log.
4. 5v5_warfare3_remix Combat and Assault Zones 5v5 full; 6v6_bulge family Combat 6v6 full; 6v6_pomorze Combat full.
5. a_frontlines/5v5_factory full 5v5 until team b falls back to phase 3: players 3 and 5 of team b get points.
6. Check the last slot first (it is the one that was missing): a6/b6 on 6v6, a8/b8 on 8v8.

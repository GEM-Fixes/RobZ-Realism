# The maps of High Command

High Command is a mode of AS64's Conquest. In a battle one side defends and prepares in a deployment zone, the other side attacks. 77 maps have missions for
it: 21 copies of the Frontlines maps and 56 copies of normal maps, in `as64/resource/map/multi/high_command/`. Each copy has new open ground at both ends.
The original maps and missions are only read, never changed.

## The layout

The owner, 2026-12-31: "the final capture zones should end up on the edges of the playable map. Starting from inward. Then move spawns equal back from
there". "Original map" is the area that units may enter on the unchanged map.

| Place | Where |
|---|---|
| start points | 230 m outside the original map, the same at both ends, on new ground |
| last position | just inside the defenders' edge of the original map, 260 m or more from their start points |
| first and second position | at about a third and two thirds of the original map, from the attackers' edge |
| Encounter | one or two flags in the middle, and for each side a flag just inside its own edge |
| defenders' zone | from their end to 260 m before the attackers' start points: the whole original map or nearly |

- One end of a map is always the defended one, whichever side defends. It is the end that is built for the defence.
- The front edge of the defenders' zone is at least 260 m (5,200 units) from every start point of the attackers. It is also at least 260 m from the
  rearmost start point of the defenders. The zone has at most 80% of the way between the start points, over the whole width.
- In an Encounter both sides have the same way to the middle flags, with 12% difference at most.
- A vehicle and a man can go from every start point to every flag of an order and to the front edge of the zone. No start point stands in water, on a
  cliff or in a house.
- **Cover.** Three low folds, about 4 m high with slopes of 13 degrees at most, cross the new ground 50, 108 and 165 m in front of the start points. They hide
  units that arrive from guns at the front edge of the zone, and give cover up to the second fold. They are only in the heights, so they cost nothing.

## Three missions

| File | Battle | Start points |
|---|---|---|
| `high_command.mi` | Encounter, no zones | each team at the end that it had before |
| `high_command_a.mi` | team a (the Axis) defends | a at the defended end, b at the other one |
| `high_command_b.mi` | team b (the Allies) defends | the same places with the teams exchanged |

All three have the same flags. `high_command.set` has `{missions}` for such a map. `zone "a"` and `start "b"` belong to `high_command_a`, `zone "b"` and
`start "a"` to `high_command_b`. `hold` names the last position, then the flag nearest to the attackers, then the next one: in the order Delay they fall
in the sequence 2, 3, 1, in Hold the last two are the outposts. `edge` names each team's flag at its own edge in `high_command`. `point` is the sketch of
`high_command_a`. The missions have no name of a game mode, so no other list of maps shows them. Old flags of the map stay for field orders, but not within
60 m of one of an order.

## Which end is defended

In the Frontlines missions team b always defends: it loses the flags of phase 1 first, then those of phase 2, and starts behind them. So the flags of
phase 2 lie nearer to the defended end. The table gives their mean place on the way from the attackers. "Works that look at the attackers" counts gun
covers, tank and gun trenches and machine-gun nests, whose models have a front. "Works" are trenches, bunkers, sandbags and wire. Both come from the
unchanged maps.

| Map | Seats | Way before | now | Zone, share of the way | Front to the attackers | to the last defender | Position | Encounter |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Map | Defended end | Defenders' flags, phase 1 and 2 | Works that look at the attackers | Works in this half | in the other |
| --- | --- | ---: | ---: | ---: | ---: |
| 1v1_icy_village | high y | 42%, 76% | 31 of 31 | 109 | 72 |
| 2v2_ardennes_original | high x | 35%, 78% | 19 of 20 | 186 | 63 |
| 2v2_city_edge | low y | 34%, 77% | 56 of 56 | 173 | 183 |
| 2v2_fortress | high y | 41%, 77% | 27 of 27 | 207 | 19 |
| 2v2_ice_castle | low y | 43%, 82% | 4 of 4 | 32 | 19 |
| 2v2_moskow | low y | 36%, 76% | 158 of 158 | 307 | 162 |
| 2v2_silent_town | high y | 50%, 89% | 29 of 29 | 119 | 26 |
| 2v2_the_hill_138 | low y | 36%, 76% | 10 of 12 | 424 | 341 |
| 3v3_dead_hils | low y | 34%, 81% | 32 of 37 | 228 | 258 |
| 3v3_dogma | low y | 44%, 102% | 23 of 23 | 99 | 15 |
| 3v3_durst | low x | 41%, 75% | 9 of 9 | 42 | 40 |
| 3v3_grabenkrieg | low y | 27%, 71% | 63 of 73 | 460 | 694 |
| 3v3_jungle | low y | 46%, 81% | 35 of 35 | 74 | 60 |
| 3v3_mud | high x | 37%, 82% | 40 of 46 | 279 | 374 |
| 3v3_omaha | low x | 40%, 78% | 22 of 27 | 163 | 382 |
| 3v3_railway_crossings | high y | 29%, 69% | 31 of 31 | 173 | 165 |
| 3v3_sevastopol | low x | 40%, 78% | 97 of 99 | 384 | 152 |
| 3v3_winter_station | low y | 35%, 71% | 58 of 58 | 161 | 192 |
| 4v4_flankenmaneuver | low x | 55%, 56% | 9 of 17 | 174 | 31 |
| 4v4_hochgebirge | low x | 18%, 74% | 2 of 6 | 87 | 60 |
| 5v5_factory | low x | 38%, 74% | 112 of 113 | 516 | 205 |

- `3v3_omaha`: the old `battle_zones` mission gave the land and its bunkers to team a. The guns look at the beach, so a's end is the defended one.
- `4v4_flankenmaneuver`: the Frontlines mission attacks from two landings, so its flags do not show an end. The airfield, the town and 174 of 205 works are
  in the low half of x.
- `4v4_hochgebirge`: the Frontlines mission begins at the sides of the map. Its last flags and most works are on the hill in the west.

On a normal map the two ends were compared: first works that look at the other end, then trenches and bunkers that the zone would hold, then houses, then
the height (`better_end`). On an even map this decides little. The plan has the result: `'defended': 'a'`, else it is b's end. Change it there.

## All maps, distances in metres

| Map | Seats | Way before | now | Zone, share of the way | Front to the attackers | to the last defender | Position | Encounter | New ground: attackers | defenders |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1v1_icy_village | 1 | 567 | 1036 | 74% | 261 | 775 | 92% | 4% | 290 | 290 |
| 2v2_ardennes_original | 2 | 687 | 1233 | 78% | 261 | 972 | 95% | 6% | 291 | 291 |
| 2v2_city_edge | 2 | 438 | 933 | 72% | 261 | 672 | 93% | 1% | 291 | 291 |
| 2v2_fortress | 2 | 457 | 942 | 72% | 261 | 681 | 92% | 0% | 291 | 290 |
| 2v2_ice_castle | 2 | 460 | 969 | 73% | 261 | 708 | 90% | 0% | 290 | 291 |
| 2v2_moskow | 2 | 762 | 1252 | 79% | 261 | 991 | 95% | 4% | 291 | 290 |
| 2v2_silent_town | 2 | 526 | 1076 | 75% | 261 | 815 | 94% | 0% | 291 | 290 |
| 2v2_the_hill_138 | 2 | 757 | 1270 | 79% | 261 | 1009 | 96% | 3% | 291 | 291 |
| 3v3_dead_hils | 3 | 472 | 970 | 73% | 261 | 709 | 93% | 2% | 290 | 289 |
| 3v3_dogma | 3 | 410 | 1110 | 76% | 261 | 849 | 95% | 4% | 291 | 291 |
| 3v3_durst | 3 | 708 | 1205 | 78% | 261 | 944 | 95% | 4% | 292 | 291 |
| 3v3_grabenkrieg | 3 | 817 | 1259 | 79% | 261 | 998 | 95% | 1% | 290 | 290 |
| 3v3_jungle | 3 | 524 | 1018 | 74% | 261 | 757 | 94% | 5% | 291 | 291 |
| 3v3_mud | 3 | 725 | 1235 | 78% | 261 | 974 | 95% | 4% | 289 | 290 |
| 3v3_omaha | 3 | 708 | 1176 | 77% | 261 | 915 | 95% | 5% | 225 | 291 |
| 3v3_railway_crossings | 3 | 447 | 931 | 71% | 261 | 670 | 92% | 6% | 291 | 290 |
| 3v3_sevastopol | 3 | 708 | 1205 | 78% | 261 | 944 | 94% | 10% | 292 | 291 |
| 3v3_winter_station | 3 | 517 | 999 | 73% | 261 | 738 | 93% | 2% | 291 | 291 |
| 4v4_flankenmaneuver | 4 | 615 | 1472 | 80% | 294 | 1178 | 96% | 1% | 393 | 354 |
| 4v4_hochgebirge | 4 | 442 | 975 | 73% | 261 | 714 | 93% | 8% | 291 | 291 |
| 5v5_factory | 5 | 872 | 1372 | 79% | 274 | 1098 | 96% | 7% | 291 | 289 |
| 3v3_okinawa | 6 | 493 | 981 | 73% | 261 | 720 | 93% | 8% | 291 | 292 |
| 4v4_ga'an | 5 | 425 | 868 | 69% | 261 | 607 | 89% | 5% | 251 | 290 |
| 3v3_takama | 4 | 460 | 946 | 72% | 261 | 685 | 93% | 2% | 292 | 290 |
| 3v3_bir_hacheim | 5 | 532 | 1092 | 76% | 261 | 831 | 94% | 3% | 292 | 293 |
| 3v3_sidi_abdel_rahman | 3 | 533 | 1144 | 77% | 261 | 883 | 94% | 3% | 290 | 290 |
| 5v5_rustle_of_sands | 5 | 477 | 1029 | 74% | 261 | 768 | 93% | 2% | 291 | 291 |
| 5v5_medenine | 5 | 380 | 984 | 73% | 261 | 723 | 93% | 3% | 291 | 291 |
| 5v5_farmland | 5 | 496 | 1068 | 75% | 261 | 807 | 94% | 0% | 295 | 292 |
| 4v4_gu_stalingrad | 4 | 646 | 1161 | 77% | 261 | 900 | 95% | 0% | 291 | 291 |
| 4v4_kurchatov | 4 | 688 | 1199 | 78% | 261 | 938 | 95% | 0% | 290 | 290 |
| 4v4_poland | 4 | 808 | 1356 | 80% | 271 | 1084 | 96% | 8% | 291 | 294 |
| 4v4_country_roads | 4 | 655 | 1183 | 77% | 261 | 922 | 95% | 1% | 291 | 291 |
| 4v4_bulge | 4 | 1260 | 1816 | 79% | 363 | 1453 | 96% | 1% | 290 | 291 |
| 4v4_bastogne2 | 4 | 807 | 1360 | 80% | 272 | 1088 | 95% | 0% | 290 | 290 |
| 4v4_rochefort | 4 | 803 | 1356 | 80% | 271 | 1085 | 96% | 1% | 291 | 290 |
| 4v4_depot | 4 | 711 | 1260 | 79% | 261 | 999 | 94% | 1% | 290 | 291 |
| 5v5_disaster | 5 | 914 | 1418 | 79% | 283 | 1134 | 96% | 4% | 291 | 290 |
| 4v4_gold_rush | 4 | 574 | 1176 | 77% | 261 | 915 | 95% | 8% | 291 | 290 |
| 3v3_tobruk_outskirts | 3 | 1071 | 1660 | 79% | 332 | 1328 | 97% | 0% | 291 | 291 |
| 3v3_cirenaica | 3 | 842 | 1433 | 80% | 286 | 1146 | 96% | 1% | 291 | 295 |
| 5x5_greece | 5 | 1320 | 1818 | 80% | 363 | 1454 | 97% | 5% | 291 | 289 |
| 5v5_astrakhan | 5 | 627 | 1172 | 77% | 261 | 911 | 95% | 1% | 290 | 291 |
| 5v5_stalingrad_tractor_factory | 5 | 659 | 1165 | 77% | 261 | 904 | 93% | 1% | 290 | 289 |
| 6v6_prokhorovka | 6 | 688 | 1260 | 79% | 261 | 999 | 95% | 1% | 290 | 290 |
| 6v6_kalinina | 6 | 715 | 1211 | 78% | 261 | 950 | 95% | 1% | 290 | 291 |
| 6v6_pomorze | 6 | 674 | 1356 | 80% | 271 | 1084 | 96% | 4% | 291 | 294 |
| 6v6_vistula_river | 6 | 598 | 1180 | 77% | 261 | 919 | 95% | 1% | 291 | 291 |
| 6v6_lublin | 6 | 924 | 1414 | 80% | 282 | 1131 | 96% | 2% | 290 | 291 |
| 6v6_westland | 6 | 678 | 1170 | 77% | 261 | 909 | 95% | 0% | 290 | 290 |
| 5v5_castle | 5 | 768 | 1366 | 80% | 273 | 1093 | 96% | 0% | 290 | 290 |
| 6v6_bulge | 6 | 760 | 1299 | 79% | 261 | 1038 | 95% | 9% | 291 | 290 |
| 5v5_road_to_bagstogne_day | 5 | 658 | 1156 | 77% | 261 | 895 | 94% | 0% | 291 | 290 |
| 6v6_rhein | 6 | 712 | 1361 | 80% | 272 | 1088 | 96% | 0% | 290 | 290 |
| 1v1_gazala | 1 | 739 | 1335 | 79% | 267 | 1068 | 94% | 2% | 290 | 290 |
| 2v2_heilshoop | 2 | 634 | 1289 | 79% | 261 | 1028 | 91% | 4% | 290 | 292 |
| 2v2_mamayev_kurgan | 2 | 1082 | 1592 | 80% | 318 | 1274 | 95% | 4% | 290 | 290 |
| 4v4_burnt | 4 | 855 | 1373 | 80% | 274 | 1098 | 96% | 0% | 292 | 290 |
| 4v4_hutor2 | 4 | 670 | 1198 | 78% | 261 | 937 | 95% | 7% | 291 | 290 |
| 4v4_melting_pot | 5 | 725 | 1209 | 78% | 261 | 948 | 94% | 1% | 290 | 291 |
| 4v4_roadway | 4 | 542 | 1182 | 77% | 261 | 921 | 95% | 4% | 291 | 291 |
| 5v5_bakmut | 5 | 733 | 1259 | 79% | 261 | 998 | 95% | 5% | 290 | 290 |
| 5v5_country_fields | 5 | 669 | 1207 | 78% | 261 | 946 | 95% | 0% | 291 | 291 |
| 5v5_frozenriver_winterwar | 5 | 730 | 1253 | 79% | 261 | 992 | 95% | 1% | 291 | 290 |
| 5v5_shattered | 5 | 801 | 1297 | 79% | 261 | 1036 | 95% | 0% | 291 | 293 |
| 5v5_warfare3_remix | 5 | 863 | 1360 | 80% | 272 | 1088 | 96% | 1% | 292 | 292 |
| 6v6_warfare_3 | 6 | 822 | 1311 | 80% | 262 | 1049 | 95% | 0% | 291 | 292 |
| 5v5_rice | 5 | 634 | 1166 | 77% | 261 | 905 | 95% | 1% | 290 | 292 |
| 4v4_outskirts_rangoon | 4 | 648 | 1186 | 77% | 261 | 925 | 95% | 6% | 291 | 291 |
| 2v2_advance2 | 2 | 698 | 1264 | 79% | 261 | 1003 | 95% | 8% | 292 | 291 |
| 3v3_moskow | 3 | 833 | 1373 | 80% | 274 | 1098 | 96% | 4% | 290 | 290 |
| 3v3_tramway | 3 | 666 | 1159 | 77% | 261 | 898 | 94% | 0% | 290 | 291 |
| 3v3_vapi | 3 | 690 | 1209 | 78% | 261 | 948 | 95% | 0% | 291 | 292 |
| 3x3_gsm_homefront | 3 | 825 | 1336 | 80% | 267 | 1068 | 96% | 2% | 292 | 290 |
| 4v4_omaha-beach | 4 | 866 | 1810 | 80% | 362 | 1448 | 97% | 5% | 290 | 290 |
| 4v4_utah | 4 | 688 | 1196 | 78% | 261 | 935 | 95% | 0% | 291 | 292 |
| 5v5_warfare_2 | 5 | 1180 | 1683 | 80% | 336 | 1346 | 97% | 0% | 293 | 293 |

## Make and check

```
python3 make_high_command_maps.py "../../robz realism mod 1.31.0" [map ...]
python3 check_high_command_maps.py "../../robz realism mod 1.31.0" [map ...] [--table] [--ends]
```

Both need numpy, and all files of the original maps. Making all maps takes about 15 minutes with two processes (`MAP_JOBS=4`: more of them, each needs
about 0.5 GB), the check about 4. The same input gives the same files. With map names only those maps are made, and only their entries in
`high_command.set` change. The check reads the finished files and must end with "All correct."

**Size.** The copies have 2.3 GB as loose files: `map.net` 1.15, `map.ply` 0.74, `map.grs` 0.22. These change with the new ground, so they can't be shared.
Textures and models are not copied. In a pak all of it has 0.43 GB. `build/deploy` puts them into `as64/resource/map.pak`, which AS64 reads as any other pak.

| File | What |
|---|---|
| `high_command_plan.py` | titles, seats, sectors, defended ends and the exceptions of single maps. Change maps here |
| `high_command_missions.py` | the flags and zones, the text of the missions and of `high_command.set` |
| `make_high_command_maps.py` | makes the new ground, all map folders and `high_command.set` |
| `check_high_command_maps.py` | the rules above, the ground, the mesh, the entities and their numbers, the data file |
| `map_files.py`, `map_text.py`, `map_ground.py`, `dds.py` | read and write map.net, map.ply, map.grs, the map text and the pictures |

## How a map with new ground is made

- The edge is the last full line of the old ground. Then come the ground to the start points, 35 m to the end of the playable box and 25 m of
  ground that fades into the haze.
- `map.net` and `map.ply` grow together: the first new row of faces uses the vertices of the old edge. Heights follow the edge, with low waves,
  swells of up to 2.5 m and the three folds.
- Where the old border was steep, wet or closed, a way is graded through it and hard things on it are removed. High banks beside a way stay.
- The new ground has the most common open texture of that end and blends into the old one. Grass is copied from the old end. It has no buildings and no trees.
- The map and its missions have no entity number and no MID in common, because the game finds an entity by its number.
- Flags come from the old missions first, then from the flags of the Frontlines, Combat Mission and Capture the Flag missions, then from the nearest open ground.
- `3v3_omaha` and `4v4_ga'an`: the sea is gone, the attackers start on a wide beach. `4v4_flankenmaneuver`: the attackers start on land behind the sea.
- The minimap is the old one with the new ground added. `preview.dds` is the same picture in half the size. `3v3_bir_hacheim` had a minimap for a larger
  area than the game shows. The copy corrects that.
- No large file can be shared with the original map: the height grid, the mesh and the grass all change with the new ground.

## Not checked

No map has been loaded in the game yet. Look at these first: the seam between old and new ground, light and haze at the new border, the ways of AI
tanks past things near the old border, and the minimap against the ground. The ways are searched on `map.net`, which knows no houses, fences or bridges.

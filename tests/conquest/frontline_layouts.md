# Conquest Frontline conversions

**Off since 2026-12-30** (owner: "Properly disable the adapted Frontline maps and the fixed capture zones order for now"). The mod no longer has the 21 missions, so normal battle zones do not list them either, and `atlas.set` and `atlas_pacific.set` no longer name them. All of it is kept in `frontline_maps/`: the missions, the `{more}` lines with their road and sector, and the `{map}` blocks. To turn them on again, copy the missions to `as64/resource/map/multi/a_frontlines/`, put the lines back, and turn on `FRONTLINE_MISSIONS` in AS64's `ConquestData.cpp`.

The AS64 overlay adds battle zones missions and preserves the original Frontline missions. Start positions are player entry points only. No new units are automatically placed. The main flag is f1. Capture f2 and f3 to open it. On five-flag maps the other pair, f4 and f5, can be active instead.

Distances are in map coordinates. Width and depth cover the authored points, not the terrain boundary. Separation uses the closest pair. These checks cannot verify terrain, road access or line of sight. Vehicle routes and AI pathfinding still need a live match in both directions. On Omaha the Allies enter from the landing side.

| Layout | Seats per side | Flags | X span | Y span | Opposing starts | Friendly starts | Start to flag | Flag to flag |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 1v1_icy_village | 1 | 3 | 431 | 11343 | 11344 | n/a | 3279 | 1411 |
| 2v2_ardennes_original | 2 | 3 | 13896 | 2023 | 13661 | 1551 | 4946 | 1042 |
| 2v2_city_edge | 2 | 3 | 2565 | 8870 | 8737 | 2098 | 3315 | 1335 |
| 2v2_fortress | 2 | 3 | 1335 | 9198 | 9143 | 1000 | 3039 | 1734 |
| 2v2_ice_castle | 2 | 3 | 2179 | 9982 | 8463 | 1653 | 3132 | 2083 |
| 2v2_moskow | 2 | 5 | 3280 | 15275 | 15241 | 2763 | 4908 | 936 |
| 2v2_silent_town | 2 | 3 | 2099 | 11717 | 9345 | 1525 | 3249 | 1581 |
| 2v2_the_hill_138 | 2 | 5 | 3476 | 15253 | 15106 | 2931 | 4908 | 2174 |
| 3v3_dead_hils | 3 | 3 | 3961 | 9500 | 9362 | 1593 | 4567 | 1449 |
| 3v3_dogma | 3 | 3 | 3370 | 9426 | 7373 | 881 | 3076 | 1463 |
| 3v3_durst | 3 | 5 | 14223 | 5526 | 14159 | 1786 | 4750 | 1152 |
| 3v3_grabenkrieg | 3 | 3 | 3974 | 16524 | 16219 | 1505 | 7416 | 1770 |
| 3v3_jungle | 3 | 3 | 2716 | 10589 | 10388 | 873 | 4123 | 1000 |
| 3v3_mud | 3 | 5 | 14729 | 3815 | 14250 | 1222 | 4331 | 1618 |
| 3v3_omaha | 3 | 5 | 14223 | 5780 | 14159 | 1786 | 4632 | 1681 |
| 3v3_railway_crossings | 3 | 3 | 4215 | 8979 | 8914 | 1691 | 3668 | 1762 |
| 3v3_sevastopol | 3 | 5 | 14223 | 5780 | 14159 | 1786 | 4632 | 1681 |
| 3v3_winter_station | 3 | 3 | 3030 | 10482 | 10280 | 972 | 5065 | 1230 |
| 4v4_flankenmaneuver | 4 | 5 | 15626 | 6925 | 9548 | 969 | 3521 | 900 |
| 4v4_hochgebirge | 4 | 3 | 9502 | 7100 | 8150 | 894 | 3320 | 1577 |
| 5v5_factory | 5 | 5 | 17684 | 6468 | 17335 | 1166 | 7953 | 1398 |

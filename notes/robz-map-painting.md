# RobZ Realism 1.31.0: ground painting of the multiplayer maps

Job paintaudit, 2026-12-05. Open item N-230 in robz-open-items.md. BALANCE.md 0zzzzzd. Records with the per-map
table: E:/arsenal-tmp/wave23/paintaudit.records.md. Scripts: E:/arsenal-tmp/wave23/paintaudit/.
Nothing here has run in the game: every result is [T] until the game checks at the end pass.

Owner 2026-12-05: "Read through the multiplayer maps to make sure they are painted right including under road
stamps and bridge entities. Remove any swamp. Gazala was done previously manually and had no pass added to help
with pathing. You don't add no pass but it's fx may need adjust and don't remove any of it"

Tags: [V] read in the engine code or checked byte by byte; [I] inferred; [T] needs a game check.

## 1. What was read and written

- 207 map.net files under resource/map/multi (186 maps + 21 under a_frontlines), 541,108,414 cells [V].
- map.net cell = height, type byte, material byte (gem/render/eHeightmap.cpp:96-230) [V].
- The material byte picks the dust, track and hit fx; the type byte picks speed and pathing [V]:
  material -> terrain_fx (game/interaction/eIA_If.cpp:541-551, game/interaction/eInteractionTerrain.cpp:29-35);
  type -> speed (eChassis.cpp:151) and the pather (resource/set/pather.set).
- 205 files written: 76,403,888 cells changed. 5v5_narva needed nothing. The map "test" was checked only and
  not written (another job is working on its mission file).
- Only material bytes changed, plus the type byte of former swamp cells. Heights, all other type bytes, the
  header and every other section are byte identical [V, read back cell by cell].
- Some files grew by a few bytes: a material name (road, country_road, bridge, bridge_wood, grass, sand, snow)
  was added to the map's own material table when the map did not list it yet.
- Undo copies of the files as they were before this job: E:/arsenal-tmp/wave23/paintaudit/orig/<map>/map.net.

## 2. Material against texture (editor Texture Fill rule)

Rule: a cell whose top texture is clear (blend far from half) and is not water takes the material its texture
gives in textures.set (first match wins), as the editor Texture Fill does [V].

| change            | cells      | change           | cells     |
|-------------------|------------|------------------|-----------|
| ground -> grass   | 40,109,224 | grass -> road    |   400,821 |
| ground -> snow    | 10,462,140 | grass -> sand    |   365,286 |
| ground -> sand    |  5,453,354 | grass -> snow    |   184,496 |
| ground -> road    |  4,190,365 | snow -> grass    |   148,732 |
| grass -> ground   |  1,793,340 | snow -> ground   |    90,201 |
| sand -> grass     |  1,123,025 | other            |    small  |
| sand -> ground    |    883,191 | all texture fixes| 65,208,959|

Also: 69,627 cells painted shallow_water on dry land (no water type, 20 units or more above the water level,
outside any water surface, clear land texture) took their texture material.
Left as found, because the rule cannot decide them (see section 7): snow on winter textures, blended cells,
ground on rock / ice / fields textures, road material with no road texture and no road stamp.

## 3. Road stamps

- 115,650 road stamps (entity category road_decal) on the maps. 4,882 decals that are not roads were left out:
  shell holes, track marks, snow tracks, road slides, craters.
- Under a stamp, land material on a land cell became road or country_road: 11,042,910 cells
  (ground -> country_road 5.11M, grass -> country_road 2.95M, sand -> country_road 0.79M, ground -> road 0.69M,
  snow -> road 0.65M, snow -> country_road 0.53M, grass -> road 0.31M).
- road or country_road per stamp: what the hand-painted maps already use under that stamp (133 stamp kinds
  counted over all maps), else paved / dirt by the stamp name [I].
- Snow under a winter stamp (white, snow, wroad, _w names) was kept snow, as the hand-painted winter maps do:
  972,589 cells [I].
- Water cells under a stamp were not touched.

## 4. Bridges

Engine [V]: a unit on a bridge deck reads the terrain cell under it, not the bridge entity.
- GetGroundType(pos) uses only x and y: heightMap->GetCell, then the cell's type and material
  (game/eTerritoryTypes.cpp:267-280). A water type cell above the water level gives undef.
- Built-in material ids bridge 7 and bridge_wood 8 (game/eTerritoryTypes.h:26-35, .cpp:359-367) exist for this.
- So the fx on a bridge come from the paint under it. The hand-painted maps paint the deck bridge or
  bridge_wood and never put bridge material on a water type cell.

Done: 230 bridge decks on 81 maps (bridge entities grouped, walls, riverside and canal parts left out). Land
cells under a deck became bridge (stone, steel) or bridge_wood (wood, plank, pontoon, ferry): 80,272 cells
(bridge +49,391, bridge_wood +30,881). 15,549 water type cells under decks were kept as water (open question).

## 5. Swamp removed

In this mod swamp is deadly: pather.set gives swamp 0.0000001 for every unit (blocked), and human.inc:2515
kills a soldier who enters a swamp type cell (die_in_swamp) [V code, T game].
- Swamp material: only a_frontlines/4v4_hochgebirge, 15,349 cells. Now the texture material: grass 7,730,
  ground 7,619 (rock textures there gave ground) [V].
- Swamp type: 15,512 cells on 12 map files, now the normal type of the new material: ground, except one
  shallow_water cell on 3v3_medvedovka (a water type is used only where the map lists one) [V].

| map                          | swamp type cells | where                                         |
|------------------------------|------------------|-----------------------------------------------|
| a_frontlines/4v4_hochgebirge |           15,349 | a 100 x 85 m marsh; 23 edge cells touch land  |
| 5v5_rice                     |               50 | a pond (shallow_water / water material)       |
| 1v1_gazala                   |               43 | 41 inside the no-pass block, 2 on its edge    |
| 2v2_heilshoop, _remix        |          24 each | bank edge                                     |
| 4v4_manufactory              |               13 | single cells                                  |
| 6v6_Prokhorovka              |                3 | single cells                                  |
| 5v5_outskirts_moscow         |                2 | single cells                                  |
| 1v1_bastogne_town, _remix    |           1 each | single cell                                   |
| 3v3_medvedovka               |                1 | single cell                                   |
| 5v5_road_to_bagstogne_day    |                1 | single cell                                   |

Effect [I]: these places are now passable at the speed of the new material; soldiers no longer die there.

## 6. No-pass cells and Gazala

- No-pass cells: 2,254,266 before = 2,254,266 after, the same cells on every map [V]. None added, none removed.
- The 31 maps of the earlier repaint job against their undo copies (E:/arsenal-tmp/wave23/repaint/orig): no
  no-pass cell lost or gained, heights and types identical [V].
- Gazala (1v1_gazala): 71,774 no-pass cells before = after [V].
  - Material on the no-pass cells: sand 53,073, ground 15,925, grass 2,756, country_road 20. Only change by this
    job: 20 sand cells under a road stamp became country_road (type untouched).
  - The ring of cells around the no-pass block: unchanged.
  - The 43 swamp cells: material shallow_water kept, type swamp -> ground (Gazala has no shallow_water type).
  - The 266 palms stand on: grass 118, sand 124, country_road 11, road 6 (new, road texture or stamp), ground 2,
    shallow_water 5.
  - Other Gazala changes: ground -> road 12,861 (road texture), 2,226 cells under road stamps, 33 cells under the
    one bridge deck (bridge_wood).

## 7. Not decided (left as found)

| case                                                   | cells      | options                              |
|--------------------------------------------------------|------------|--------------------------------------|
| snow on a winter texture (snow / win names)            | 11,041,863 | keep snow / texture material         |
| snow under a winter road stamp                         |    972,589 | keep snow / road                     |
| blended cells (two textures near half)                 |  9,132,195 | keep / the stronger texture          |
| ground on a fields texture (no textures.set rule)      | 33,577,949 | keep ground / grass / mud            |
| ground on a rock or ice texture                        |  1,538,325 | keep ground / rock / ice             |
| road material, no road texture, no road stamp          |  6,032,243 | keep (hand-painted lines) / texture  |
| water type cells under a bridge deck                   |     15,549 | keep water / bridge                  |
| map "test"                                             | all        | not written; other job's map         |

Per map counts: the records file.

## 8. Game checks [T]

- Dust and track fx on roads, country roads and bridge decks (vehicle and soldier), on a summer, a desert and a
  winter map.
- Former swamp places: hochgebirge marsh, rice pond, heilshoop bank: units cross, nobody dies, fx look right.
- Gazala: pathing around the no-pass block unchanged; no fx change on the block except the 20 road cells.
- Winter maps: stamps still read snow where kept.
- 2-PC multiplayer on one changed map: every player needs the same packed build, else out of sync.
- game.log clean on map load.

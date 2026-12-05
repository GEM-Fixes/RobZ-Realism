# RobZ resupply: machine gun ammunition capped at 250

Job "mgsupply", 2026-12-05. Owner, 2026-12-05: "Adjust mg ammo resupplies to 250 max".
File changed: resource/properties/resupply_generic.inc (124 lines, numbers in a table only, no script, so no alert).
Everything here is [T]: nothing was run in game.

## How resupply works in this mod

- Every ammunition source is a {extender "supply_zone" {resupply {item <tags> <count> {max <M>}}}} table in
  resource/properties/resupply_generic.inc. Ammo trucks, ammo halftracks, the Kangaroo, the big and small ammo
  boxes, crate8 and the para box all include that file and pick one define (truck_ammo_ger_art, box_ammo_rus_inf,
  para_ammo and so on) [V].
- No other mod file holds a resupply table: maps store only the zone state ({current 0}); no interaction script
  gives machine gun ammunition; soldiers handing ammunition to each other is engine behaviour with no table [V].
- The two numbers of a row (eSupplyZoneExtender.cpp TakeSupply 507-542, IsVehicleSupplied 364-432) [V code]:
    count = what one resupply hands out, every resupplyPeriod (10 s by default);
    max   = the total it tops the target up to. A soldier: up to min(max, his breed kit count). A vehicle main
            gun: up to min(max, the def own stock). Any other vehicle weapon (hull and coaxial machine guns):
            up to max itself.
- Reading applied: the cap is on what one resupply hands out AND on the total it refills to. Both numbers were
  checked. No count was above 250 (largest 120), so only {max} values moved; rows at or under 250 stay.

## Where the line was drawn

- Machine gun ammunition = ammunition of light, general purpose, tripod and vehicle machine guns, heavy machine
  guns included (12.7, 13.2, 14.5 and 15 mm: hmgun, dshk_belt, 13x96, bullet15).
  Items: mgun (all colours), hmgun (all), 6_5mgun, mg_mauser (drum and belts), zb30_mag, zb_vz26_mag, dp27_mag,
  dt29_mag, dshk_belt, rus_mg_belt, springfield_belt, bar_mag, bren_mag, british303_belt, lewis_mag,
  vickersk_mag, m1941lmg_mag, reibel_belt, solothurn31m_mag, gabauer_belt, ravelli_belt, LSM26_mag,
  bredam38_belt, bredasafat_belt, breda_mag, type92_strip, type96_mag, type97_mag, type99_mag, and the calibre
  rows 8x56, 8x59, 13x96 of the minor Axis tables.
- BAR and Johnson M1941 counted as machine gun ammunition (squad automatic weapons); both sit at 240, unchanged.
- 8x56 is also the FEG 35M rifle cartridge. Its rows over 250 (100 / 2500, the art tables) feed the Hungarian
  vehicle machine guns, so they were capped; a rifleman never takes more than his kit count anyway.
- Not machine gun ammunition, left alone: rifle, sniper, SMG, pistol, assault rifle (stg, fg42), anti-tank rifle
  (ptr), every bullet20 and larger round (autocannons, AA guns, tank and field guns), mortars, rockets, grenades.

## Rows changed (before -> after = 250)

Grouped by item and old numbers. n = number of rows. All 124 lines carry a dated comment with the old max.
Table key: T = truck_ammo_<side>_<art|inf>, H = halftrack_ammo_<side>_inf (H-<side>), B = box_ammo_<side>_<art|inf>,
S = box_ammo_small_<side>, K-eng = kangaroo_eng, para = para_ammo, T / T-art = generic truck_ammo / truck_ammo_art.

| item                       | count | max before | after | n  | tables (key above) |
|----------------------------|-------|------------|-------|----|---------|
| 8x56                       |   100 |       2500 |   250 |  2 | T-axm-art B-axm-art |
| 8x59                       |    25 |       2400 |   250 |  2 | T-axm-art B-axm-art |
| bren_mag                   |   112 |       1008 |   250 |  1 | T-eng-inf |
| bren_mag                   |   112 |       1456 |   250 |  1 | T-eng-art |
| british303_belt            |   100 |       1000 |   250 |  1 | T-eng-inf |
| british303_belt            |   100 |       1500 |   250 |  1 | T-eng-art |
| dp27_mag                   |    94 |       1034 |   250 |  1 | T-rus-inf |
| dp27_mag                   |    94 |       1504 |   250 |  1 | T-rus-art |
| dshk_belt ap               |    30 |       1000 |   250 |  4 | T-rus-art T-rus-inf H-rus B-rus-inf |
| dshk_belt ap               |    30 |        300 |   250 |  1 | S-rus |
| dshk_belt                  |    30 |        300 |   250 |  5 | T-rus-art T-rus-inf H-rus S-rus B-rus-inf |
| dt29_mag                   |   120 |       1080 |   250 |  1 | T-rus-inf |
| dt29_mag                   |   120 |       1560 |   250 |  1 | T-rus-art |
| dt29_mag                   |   120 |       2460 |   250 |  2 | T-ger-art T-ger-inf |
| dt29_mag                   |    60 |       2460 |   250 |  1 | B-ger-inf |
| hmgun ap                   |    30 |        400 |   250 |  5 | T-us-art T-us-inf H-us S-us B-us-inf |
| hmgun inc                  |    30 |        800 |   250 |  5 | T-us-art T-us-inf H-us S-us B-us-inf |
| hmgun                      |    30 |        300 |   250 | 12 | eng T art+inf H K S B; rus T art+inf H S B; para |
| hmgun                      |    30 |        400 |   250 |  5 | T-us-art T-us-inf H-us S-us B-us-inf |
| hmgun                      |    50 |        300 |   250 |  2 | T T-art |
| mg_mauser belt red         |   100 |       1000 |   250 |  1 | T-eng-inf |
| mg_mauser belt red         |   100 |       1500 |   250 |  1 | T-eng-art |
| mg_mauser belt             |   100 |       1000 |   250 |  2 | T-ger-inf T-axm-inf |
| mg_mauser belt             |   100 |       1500 |   250 |  2 | T-ger-art T-axm-art |
| mg_mauser belt             |    50 |        300 |   250 |  4 | H-ger S-ger B-ger-inf B-axm-inf |
| mg_mauser drum             |   100 |        300 |   250 |  4 | T-ger-art T-ger-inf T-rus-art T-rus-inf |
| mg_mauser drum             |    50 |        300 |   250 |  4 | H-ger S-ger B-ger-inf B-rus-inf |
| mgun                       |   100 |        300 |   250 |  7 | ger T art+inf H S B; axm T inf, B inf |
| mgun                       |   100 |        600 |   250 |  1 | para |
| mgun                       |   100 |        800 |   250 |  2 | T T-art |
| reibel_belt                |   100 |       2900 |   250 |  2 | T-axm-art B-axm-art |
| rus_mg_belt                |   100 |       1000 |   250 |  1 | T-rus-inf |
| rus_mg_belt                |   100 |       1500 |   250 |  1 | T-rus-art |
| springfield_belt           |   100 |       1000 |   250 |  2 | T-us-inf T-eng-inf |
| springfield_belt           |   100 |       1500 |   250 |  2 | T-us-art T-eng-art |
| springfield_belt           |   100 |       2650 |   250 |  2 | T-rus-art T-rus-inf |
| springfield_belt           |    50 |       2650 |   250 |  1 | B-rus-inf |
| type92_strip               |   120 |       1020 |   250 |  1 | T-jap-inf |
| type92_strip               |   120 |       1500 |   250 |  1 | T-jap-art |
| type92_strip               |    60 |        300 |   250 |  3 | H-jap S-jap B-jap-inf |
| type96_mag                 |   120 |       1020 |   250 |  1 | T-jap-inf |
| type96_mag                 |   120 |       1500 |   250 |  1 | T-jap-art |
| type96_mag                 |    60 |        300 |   250 |  3 | H-jap S-jap B-jap-inf |
| type97_mag                 |   120 |       1020 |   250 |  1 | T-jap-inf |
| type97_mag                 |   120 |       1500 |   250 |  1 | T-jap-art |
| type97_mag                 |    60 |        300 |   250 |  3 | H-jap S-jap B-jap-inf |
| type99_mag                 |   120 |       1020 |   250 |  1 | T-jap-inf |
| type99_mag                 |   120 |       1500 |   250 |  1 | T-jap-art |
| type99_mag                 |    60 |        300 |   250 |  3 | H-jap S-jap B-jap-inf |
| vickersk_mag               |    96 |        288 |   250 |  6 | T-eng-art T-eng-inf H-eng K-eng S-eng B-eng-inf |
| zb30_mag                   |    60 |        300 |   250 |  4 | T-ger-inf H-ger S-ger B-ger-inf |
| zb30_mag                   |    60 |        600 |   250 |  1 | T-ger-art |

## Machine gun rows left as they were (max already 250 or less)

107 rows: 13x96, 6_5mgun, 8x56 and 8x59 (inf tables), LSM26_mag, bar_mag, breda_mag, bredam38_belt,
bredasafat_belt, bren_mag (56 / 224), british303_belt (50 / 250), bullet15, dp27_mag (141, 235), dt29_mag
(200, 240), gabauer_belt, lewis_mag, m1941lmg_mag, mg_mauser belt red (50 / 225), mgun green, mgun red,
mgun (90 / 180, jap), ravelli_belt, rus_mg_belt (50 / 250), solothurn31m_mag, springfield_belt (50 / 250),
zb30_mag (40 / 200), zb_vz26_mag. Full line list: E:\arsenal-tmp\wave23\mgsupply.records.md.

## Starting loads above 250 in files that also resupply (NOT changed, for the owner)

Starting loads are not resupply. These vehicles carry a supply zone and start with more than 250 rounds of a
machine gun ammunition; after a resupply they can only be topped back up to 250 [I code, T].

| file (resource/entity/-vehicle/...)              | item                       | start load |
|--------------------------------------------------|----------------------------|------------|
| btr/m2halftrack/m2halftrack.def, _2.def          | springfield_belt           | 500        |
| btr/m2halftrack/m2halftrack.def, _2.def          | springfield_belt ap        | 2000       |
| btr/m2halftrack/m2halftrack.def, _2.def          | hmgun ap                   | 800        |
| btr/m3/m3_body.inc                               | hmgun ap / rus_mg_belt ap  | 800 / 400  |
| btr/m3_eng/m3_eng_body.inc                       | hmgun / british303_belt    | 1000 / 2500|
| btr/m3_usa/m3_usa_body.inc                       | springfield_belt (ap)      | 500 / 2000 |
| btr/m3_usa/m3_usa_body.inc                       | hmgun ap                   | 800        |
| btr/sdkfz251_1/sdkfz251_1_body.inc, _late_body   | mg_mauser drum             | 2500       |
| tank_heavy/churchill_mk_vii/churchill_kangaroo   | hmgun / mg_mauser belt red | 2000 / 5000|

## What changes in play

- Soldier machine guns: a soldier was already capped by his breed kit count; only a kit count above 250
  now refills short of the kit (kit counts not checked one by one) [I].
- Vehicle hull and coaxial machine guns: before, a truck topped them up to 1000 - 2900 rounds; now to 250.
  A tank that spends its machine gun load can only get 250 rounds back per weapon ammunition type.

## Game checks [T]

1. Truck_ammo_ger_art next to an empty Pz IV: the hull MG34 belt count stops at 250.
2. A German MG34 gunner at an ammo box: belts refill to his kit count (at most 250), 50 per period.
3. M3 halftrack (supply zone) next to an M4 with empty .50: hmgun ap stops at 250.
4. Hungarian tank at truck_ammo_axm_art: 8x56 stops at 250. game.log clean after loading a match.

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
| mg_besa belt red (1)       |   100 |       1000 |   250 |  1 | T-eng-inf |
| mg_besa belt red (1)       |   100 |       1500 |   250 |  1 | T-eng-art |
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

(1) "mg_mauser belt red" until 2026-12-30.

## Machine gun rows left as they were (max already 250 or less)

107 rows: 13x96, 6_5mgun, 8x56 and 8x59 (inf tables), LSM26_mag, bar_mag, breda_mag, bredam38_belt,
bredasafat_belt, bren_mag (56 / 224), british303_belt (50 / 250), bullet15, dp27_mag (141, 235), dt29_mag
(200, 240), gabauer_belt, lewis_mag, m1941lmg_mag, mg_besa belt red (50 / 225), mgun green, mgun red,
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
| tank_heavy/churchill_mk_vii/churchill_kangaroo   | hmgun / mg_besa belt red   | 2000 / 5000|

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

# Special rounds only in the special crates; all smoke in normal supply at half price

Job "specialcrate", 2026-12-05. Owner question, 2026-12-05: "All heat/apcr/hvap/smoke/incendiary are localized to
special crates only for resupply correct?" It was not. Owner decision, 2026-12-05: "Yes move them except smoke.
All smoke goes to normal ammo but is half price". File: resource/properties/resupply_generic.inc (now 3098 lines).
Everything here is [T]: nothing was run in game.

## Rule

- Special list = box_ammo_<army>_special (ger, jap, us, eng, rus, axm). Ordinary lists = every other list of
  that army (truck / halftrack / box art and inf, small box, Kangaroo).
- APCR / HVAP / APDS, gun HEAT (heat, heata, heatb, heatc, cu) and incendiary (inc, incendiary): only in the
  special list. Old ordinary rows are commented out with a dated note, not deleted.
- CORRECTED 2026-12-05 (job spartcost, owner: "White and yellow phosphorus go back to special ammo"): WP is
  special ammo, not smoke. WP is only in box_ammo_<army>_special at full value; see the section "Phosphorus back
  in the special crates" below. The smoke rule below now holds for sm only.
- Smoke (sm, wp): only in the ordinary lists. Gun smoke goes to the art lists (truck, halftrack, box) that hold
  the gun HE row; mortar smoke goes to every list that holds that mortar HE row. Every smoke row now costs half:
  {value V} -> {value ceil(V / 2)}.
- value is an integer: eSupplyZoneExtender.cpp eResupplies::Read 60-65 reads it with ReadInt, and
  eSDLReader::ReadInt raises "Integer expected!" on a decimal [V code]. So halves are rounded UP (3 -> 2,
  15 -> 8). A row without {value} costs 1 (eResupply() m_value(1), eSupplyZoneExtender.h 25) [V code]; every
  smoke row already had a value, so no default case came up.
- What a row hands out: the item words resolve to ONE stuff, the first loaded stuff whose tags hold all the
  words (eItemCount::Read -> GetStuff -> FindStuff, eStuffs.cpp 27-55) [V code]. So "hmgun ammo" gives plain
  hmgun, not hmgun inc [I: load order = file order].

## What counts as what [V data unless tagged]

- APCR / HVAP / APDS: words apcr, hvap, apds (set/stuff/shell: pattern apcr or apds).
- HEAT: heat, heata, heatb, heatc (pattern heat), cu (pattern cu, cumulative 0.7: the Italian EP rounds).
  cumulative_small is the {tag} (no file name word, so useless in a supply row) of the bazooka and M18 recoilless rounds (launchers, see below).
- Incendiary: inc (hmgun inc, mortar120 rus inc), incendiary (nebel incendiary). No flame or other fire round
  sits in any resupply list.
- Smoke: sm (all calibres, 8cm_wurfgranate sm, nebel41 sm) and wp. WP counts as SMOKE here: its hit effect
  ex_wp / ex_wp_big is a smoke cloud with particles living about 60 s, and the fire part is tiny (damage fire
  radius 6 - 8 m, heating 0.5, time 0.5 s, e.g. bullet76.us.wp.ammo); the real rounds were issued as
  smoke rounds (US "Smoke, WP") [H].
- Not special: br350sp (solid APBC shot), hefg (HE-frag), aphe2 / aphe3, f674 / f674k (280 mm HE / concrete).

## Rows moved out of the ordinary lists (commented out there, added to the special list)

List key (army in brackets): T-art / T-inf = truck_ammo_<army>_art / _inf, H-inf = halftrack_ammo_<army>_inf,
B-art / B-inf = box_ammo_<army>_art / _inf, S = box_ammo_small_<army>, K = kangaroo_eng, SP = box_ammo_<army>_special.
Numbers are count / max / value.

| round               | left (old numbers)                                   | to      | added (why)                   |
|---------------------|------------------------------------------------------|---------|-------------------------------|
| bullet28 apcr       | T-art 3/100/3, B-art 3/10/3 (ger)                    | SP ger  | 1/10/2 (as bullet37 apcr)     |
| nebel incendiary    | T-art 1/30/25, B-art 1/20/25 (ger)                   | SP ger  | 1/20/25 (own, box row)        |
| hmgun inc           | T-art T-inf H-inf S B-inf, all 30/250/2 (us)         | SP us   | 30/250/2 (own, no like row)   |
| bullet40lj eng apcr | T-art T-inf 3/100/3; B-art H-inf B-inf 3/10/3 (eng)  | SP eng  | 1/10/4 (as bullet57 apcr)     |
| bullet75 ger apcr   | T-art 2/40/5; B-art twice 3/30/2 and 2/40/5 (axm)    | SP axm  | 1/10/5 (as in SP ger)         |
| bullet85 rus apcr   | B-art 3/30/2 (axm)                                   | SP axm  | 1/10/7 (as in SP rus)         |

18 rows commented out, 6 rows added. Gun HEAT was already only in the special lists.

## Smoke moved out of the special lists (commented out there, added to the ordinary lists at half price)

UNDONE 2026-12-05 by job spartcost (owner: "White and yellow phosphorus go back to special ammo"): every row of
this table is WP; the 18 special rows are live again at full value and the 58 ordinary rows are commented out.
The table stays as the record of what job specialcrate did.

Count and max kept from the special row; value halved, rounded up. 18 rows commented out, 58 rows added.

| smoke round        | special value | added to (army)                              | value now |
|--------------------|---------------|----------------------------------------------|-----------|
| mortar60 us wp     | 4             | T-art B-art T-inf H-inf S B-inf (us)         | 2         |
| mortar81 us wp     | 6             | T-art B-art T-inf H-inf S B-inf (us)         | 3         |
| mortar107 us wp    | 8             | T-art B-art (us)                             | 4         |
| bullet75 usm8 wp   | 6             | T-art B-art (us)                             | 3         |
| bullet75 us wp     | 7             | T-art B-art (us)                             | 4         |
| bullet105 us wp    | 10            | T-art B-art (us)                             | 5         |
| bullet155 us wp    | 16            | T-art B-art (us)                             | 8         |
| mortar50 eng wp    | 4             | T-art B-art T-inf H-inf K S B-inf (eng)      | 2         |
| mortar81 eng wp    | 6             | T-art B-art T-inf H-inf K S B-inf (eng)      | 3         |
| mortar107 eng wp   | 8             | T-art B-art (eng)                            | 4         |
| bullet105 us wp    | 10            | T-art B-art (eng)                            | 5         |
| bullet155 us wp    | 16            | T-art B-art (eng)                            | 8         |
| bullet75 japs wp   | 5             | T-art B-art (jap)                            | 3         |
| bullet150 jap wp   | 15            | T-art B-art (jap)                            | 8         |
| mortar82 rus wp    | 4             | T-art B-art T-inf H-inf S B-inf (rus)        | 2         |
| mortar120 rus wp   | 10            | T-art B-art (rus)                            | 5         |
| bullet76 rus wp    | 7             | T-art B-art (rus)                            | 4         |
| bullet122 rus wp   | 12            | T-art B-art (rus)                            | 6         |

## Smoke already in the ordinary lists: half price (63 rows)

| smoke round                     | value before -> now | rows | lists                                          |
|---------------------------------|---------------------|------|------------------------------------------------|
| mortar81 ger sm                 | 3 -> 2              | 9    | ger art / inf lists, axm art                    |
| mortar120 ger sm                | 6 -> 3              | 5    | truck / halftrack / box ger art, axm art        |
| bullet75 gers sm                | 3 -> 2              | 1    | truck_ger_art                                   |
| bullet105 ger sm                | 6 -> 3              | 3    | truck / halftrack / box ger art                 |
| bullet150 ger sm, gers sm       | 15 -> 8             | 6    | truck / halftrack / box ger art                 |
| nebel41 sm                      | 10 -> 5             | 2    | truck / box ger art                             |
| 8cm_wurfgranate sm              | 10 -> 5             | 1    | truck_ger_art                                   |
| mortar81 us sm                  | 3 -> 2              | 6    | all US lists with the 81 mm                     |
| mortar107 us sm                 | 5 -> 3              | 2    | truck / box us art                              |
| bullet76 us sm                  | 4 -> 2              | 2    | truck / box us art                              |
| bullet105 us sm                 | 10 -> 5, 8 -> 4     | 2    | truck_us_art, box_us_art                        |
| bullet155 us sm                 | 15 -> 8             | 4    | truck / box us art, truck / box eng art         |
| mortar50 eng sm                 | 2 -> 1              | 7    | all British lists                               |
| mortar81 eng sm                 | 3 -> 2              | 7    | all British lists                               |
| mortar107 eng sm                | 5 -> 3              | 2    | truck / box eng art                             |
| bullet88 eng sm                 | 5 -> 3              | 2    | truck / box eng art                             |
| bullet95 eng sm                 | 6 -> 3              | 2    | truck / box eng art                             |

Japan and Soviet lists had no sm rows. Per list, every changed line: E:/arsenal-tmp/wave23/specialcrate.records.md.

## Left alone: infantry launcher and rifle grenade rounds (owner may decide)

These are the weapon's normal round even where HEAT or WP; not moved, not repriced:
- HEAT launchers in the ordinary lists: panzershreck (cumulative), bazooka ("ap cumulative_small" from 2026-11-30 to 2026-12-30: named no round) (US truck art,
  truck inf, halftrack inf, small box, box inf), plain bazooka (para, generic trucks), m18recoilless (HEAT) and
  m18recoilless fg, piatrocket, type_4, rifle_grenade_at; k98_grenade fg / ap / ap2 / ap3 and rifle_grenade.
- WP launcher rounds that stay in box_ammo_us_special: m1garand_grenade wp (value 4), m18recoilless wp (no value,
  costs 1), bazooka wp (no value, costs 1).

## Seen, not changed

- Generic lists para_ammo, truck_ammo, truck_ammo_art (vanilla macros, no army, no special list): no special or
  smoke row of their own. Rows like "bullet20 zenite ammo" or "bullet40_hun zenite ammo" (axm art) name no type;
  they resolve to the first loaded stuff with those words (an AP or HE round by file order), not to the special
  one [I].
- The 2.8 cm sPzB 41 fires only APCR (and HE): its AP round is now a special-crate round.

## Game checks [T]

1. A German tank with APCR spent next to truck_ammo_ger_art: no APCR comes back; next to a German special box
   (box_ammo_ger_special): APCR refills.
2. US M3 halftrack or truck next to an M4 with the .50 empty: hmgun and hmgun ap refill, hmgun inc does not; at
   the US special box it does.
3. A 105 mm howitzer next to truck_ammo_us_art: smoke (sm) and WP refill, the zone limit drops by half the old
   cost (5 per 105 sm round, not 10).
4. A British 3 inch mortar team at box_ammo_eng_inf: WP refills (new), at value 3.
5. game.log clean after loading a match with every crate type.

# Phosphorus back in the special crates

Job "spartcost" part C, 2026-12-05. Owner, 2026-12-05: "White and yellow phosphorus go back to special ammo".
File: resource/properties/resupply_generic.inc. Everything here is [T]: nothing was run in game.

## Rule

- Every white phosphorus round (word wp) is supplied ONLY by box_ammo_<army>_special, at its full value, with the
  count and max it had there before commit 17c1c7190 (job specialcrate). No yellow phosphorus round (yp or any
  other word) exists in the mod data [V: set/stuff file names, resupply_generic.inc, vehicle and gun defs].
- Plain smoke (sm) stays as job specialcrate left it: ordinary lists, half value.
- The three US WP launcher rounds (m1garand_grenade wp value 4, bazooka wp, m18recoilless wp) stay in
  box_ammo_us_special, untouched (closes owner question Set 185: not moved).
- Rows were commented out, not deleted; each changed row carries a dated comment quoting the owner.

## Rows live again in the special boxes (18, count / max / value as before 17c1c7190)

| army | special list         | rounds (count / max / value)                                                       |
|------|----------------------|------------------------------------------------------------------------------------|
| jap  | box_ammo_jap_special | bullet75 japs wp 1/10/5, bullet150 jap wp 1/5/15                                    |
| us   | box_ammo_us_special  | mortar60 us wp 1/10/4, mortar81 us wp 1/10/6, mortar107 us wp 1/10/8,              |
|      |                      | bullet75 usm8 wp 1/16/6, bullet75 us wp 1/16/7, bullet105 us wp 1/6/10,            |
|      |                      | bullet155 us wp 1/4/16                                                              |
| eng  | box_ammo_eng_special | mortar50 eng wp 1/10/4, mortar81 eng wp 1/10/6, mortar107 eng wp 1/10/8,           |
|      |                      | bullet105 us wp 1/4/10, bullet155 us wp 1/4/16                                      |
| rus  | box_ammo_rus_special | mortar82 rus wp 1/10/4, mortar120 rus wp 1/10/10, bullet76 rus wp 1/12/7,          |
|      |                      | bullet122 rus wp 1/6/12                                                             |

## Rows commented out in the ordinary lists (58, the half-price copies job specialcrate added)

| army | rows | lists                                                                                       |
|------|------|---------------------------------------------------------------------------------------------|
| jap  | 4    | truck_ammo_jap_art, box_ammo_jap_art (bullet75 japs wp, bullet150 jap wp)                   |
| us   | 22   | truck / box us art (all 7 rounds); truck_ammo_us_inf, halftrack_ammo_us_inf,                |
|      |      | box_ammo_small_us, box_ammo_us_inf (mortar60 us wp, mortar81 us wp)                         |
| eng  | 20   | truck / box eng art (all 5 rounds); truck / halftrack eng inf, kangaroo_eng,                |
|      |      | box_ammo_small_eng, box_ammo_eng_inf (mortar50 eng wp, mortar81 eng wp)                     |
| rus  | 12   | truck / box rus art (all 4 rounds); truck / halftrack rus inf, box_ammo_small_rus,          |
|      |      | box_ammo_rus_inf (mortar82 rus wp)                                                          |

No WP row sat in an ordinary list before 17c1c7190 (only commented m1garand_grenade wp rows, left as they are).
Germany and the minor axis have no WP round. No phosphorus round needed a new special row.

## Seen, not added

- bullet76 us wp (set/stuff/shell/bullet76.us.wp.ammo) and mortar76 wp: no resupply row before or now; no
  vehicle or gun carries them (the 76 mm M1 gun filling "bullet76 us" could take the WP round if it were
  supplied) [V grep of defs]. Not added: adding a row would hand out a round the mod never supplied.
- Scenery shell props (entity/inventory/-ammo_skr ... "bullet105_ger wp", "bullet75_usa wp" and the like) are
  pick-up props, not supplied rounds.

## Game checks [T]

1. A US 81 mm mortar team at box_ammo_us_inf / truck_ammo_us_art: HE and smoke refill, WP does not; at
   box_ammo_us_special WP refills and costs 6 per round.
2. A Soviet 122 mm howitzer at truck_ammo_rus_art: no WP; at box_ammo_rus_special WP refills (value 12).
3. game.log clean after loading a match with every crate type.

# US 81 mm heavy HE: resupply value +25 percent

Job "spartcost" part B, 2026-12-05. Owner, 2026-12-05: "Increase us 81mm heavy ammo resupply cost by 25
percent." File: resource/properties/resupply_generic.inc. [T]: not run in game.

- The round: mortar81 us fg heavy (set/stuff/reactive/mortar81/mortar81.us.fg.heavy.ammo), the heavy HE of the
  US M1 81 mm mortar; the data names it heavy, so there was no doubt which round is meant. Not changed: mortar81
  us fg light, mortar81 us sm, mortar81 us wp (part C), other armies 81 / 82 mm rounds.
- value must be a whole number (ReadInt, see above), so 2 x 1.25 = 2.5 is rounded to the nearest whole, 3: a
  rise of 50 percent, the smallest whole step up. Heavy and light HE now both cost 3 per round.

| list              | row                                    | count | max | value old -> new |
|-------------------|----------------------------------------|-------|-----|------------------|
| truck_ammo_us_art | mortar81 us fg heavy                   | 1     | 100 | 2 -> 3           |
| box_ammo_us_art   | mortar81 us fg heavy                   | 1     | 30  | 2 -> 3           |

Those are the only two rows of the round (the US infantry lists do not hold the heavy round).
Game check [T]: an 81 mm mortar team at truck_ammo_us_art refills heavy HE and the zone limit drops by 3 per
round (was 2).
Closed 2026-12-05 (job answers193), owner: "188 sure": the heavy HE stays at 3 per round (+50 %, same as the
light HE). N-237.

# Every round below 50 mm in the infantry supplies

2026-12-28. Owner: "make sure all ammo below 50mm can reload from infantry ammo trucks, crates, and small crates where it it applicable to that faction". [T]: not run in game.
File: resource/properties/resupply_generic.inc. Values: BALANCE.md 0zzzzzzzzz_O.

- How the gaps were found: every card of the nine sides in 1941 to 1945 and the Conquest lists, expanded with their crews,
  passengers and guns; each weapon with each round it carries; compared with each list by the two rules below.
- Rule 1 [V code, HoldsResupplyItem, IsVehicleSupplied]: a row feeds a weapon only when the words of the round's FILE NAME
  contain all words of the weapon's filling. Words of a {tag} line load the weapon, but do not count for a supply row.
- Rule 2 [V code, TakeSupply]: a row whose value is above the points left gives nothing. A row above 30 never works in a small crate.
- A new round or a renamed round: put all words of the weapon's filling into the file name, then add rows in the
  artillery list, the infantry truck, the infantry crate and the small crate of each army that carries it.
- sniper_clip.mosin_fg: no gap (corrected 2026-12-30, was noted here as one). Rule 1 fails, but HoldsResupplyItem has a second
  part [V code, CountStock]: a soldier is also topped up with every round his own kit names, up to min(max, kit count). The two
  elite Mosin snipers (guard_sniper_elite, axm_fin_elite_sniper) name 120, so they get 120 back, and up to 40 plain rounds.
  Two veteran snipers (rus_vetsniper, sniper2) name 20 beside their plain clips and get those 20 back.
  The rifle stays on the special clip while he has one [V code, FindAmmo].
  sniper_clip.mauser_fg works the same way: 7 kits name 20 and get 20 back.
  Do not give mosin_s_elite the filling "sniper_clip mosin_fg": 4 Conquest snipers carry it with plain clips.
  In the file name, "mauser" and "mosin_rifle" would give explosive rounds to every rifleman, because the first part of the
  rule does not look at his kit.
- Until 2026-12-30 "mg_mauser belt red" in the German artillery lists (value 10) also went to every German MG 34, MG 42
  and ZB 53. The BESA has its own belt now, see the last section.
- Rows "7,5x55" and "9x19b" name no item: off since 2026-12-30.

Game checks [T]:
1. A Type 97 gunner with an empty rifle next to a Japanese infantry truck and crate: both rounds come back.
2. A 20 mm AA gun and a 37 mm anti-tank gun of each army next to an infantry crate and a small crate.
3. The small crate of a Fiat 35 supplies Italian rifles.
4. A Garand on a British card at a British crate: 10 points for each hand-out.

# A supply row for every weapon, British lend-lease at the home price

2026-12-30. Owner: "Check for missing locals in conquest there definitely is still some. Also some weapons recently added still can't reload in 44-45 mode, and I assume others like the m8 for the Commonwealth", "Britain is exempt from the 10x multiplier in cost", "The buzogany needs reuspllied now too".
File: resource/properties/resupply_generic.inc. Values: BALANCE.md 0zzzzzzzzz_P. [T]: not run in game.

- Check: python tests/conquest/check_supply_and_names.py "robz realism mod 1.31.0" "<game folder>". It reads every card of the
  nine sides in every year with Conquest, and must end with "All correct." Run it after a new gun, card, round or supply row.
- Britain: lend-lease (US) ammunition at the home price in all British lists. Captured ammunition (German, Italian, Japanese,
  Soviet) stays at 10x there; owner: "2b". The other armies keep the 10x price for both.
- Axis minor heavy shells, owner: "1a": 210 mm 40, 149 mm 15. French 155 mm: see the next section.
- Captured heavy rounds that empty a whole crate, and US 240 mm flares from trucks only: kept, owner "3a", "4a".
- A row dearer than its source holds gives nothing (rule 2). Those rows now cost exactly what the source holds.
- Words of a {tag} line do not count in a row (rule 1): "bazooka" "ap" "cumulative_small" gave nothing for a month.
- The 21.5 cm rocket of the Buzoganyveto is launcher ammunition, as the Panzerschreck's, so it is in the ordinary lists.
- Left out on purpose: signal flares of the 240 mm call-in (150 points, a US crate holds 80), calls for fire, one-shot weapons
  (Panzerfaust), Goliath, flamethrower fuel.

Game checks [T]:
1. An M8 Scott on a British card and a US bazooka team at a crate, 1944-45.
2. A Bishop, a 15 cm sIG 33 and an Obice 210: the first shot and a refill.
3. A Buzoganyveto at an Axis minor artillery truck and crate: up to 4 rockets.

# Own rounds for different guns, and the check by the game's own rules

2026-12-30. Owner: "Split ammo if there is an overlap like that.", then "the split is only done for guns that were truly different or are across nations that would get a multiplier".
Values: BALANCE.md 0zzzzzzzzz_Q. [T]: not run in game.

## When a round gets its own name

Only when the guns are truly different, or armies share it and one of them pays the 10x price of captured or imported ammunition.
The reason: a supply row has one price for one round. Two guns that share a round share its price too.

| round                  | guns                 | was                | why                                                              |
|------------------------|----------------------|--------------------|------------------------------------------------------------------|
| mg_besa belt red       | BESA                 | mg_mauser belt red | German machine guns drew it at 10x, the BESA drew Mauser belts   |
| ptr_boys               | Boys (.55)           | ptr                | three calibres in one round; the captured PTRD had the home price |
| ptr_pzb                | PzB 39 (7.92x94)     | ptr                | the same                                                         |
| ptr                    | PTRD, PTRS (14.5)    | ptr                | keeps the name                                                   |
| suomi_drum             | Suomi (9x19)         | ppsh_mag           | another calibre; the captured PPSh had the home price            |

Different guns that still share a round, because no army has a wrong price from it: 37 mm PaK 36 and KwK 38(t), leIG 18 and the 75 mm Skoda
mountain gun, Panzerschreck and Raketenwerfer 43, 155 mm M114 and Long Tom, 8.8 cm Flak 41 and Pak 43. The B-4 and the US 8-inch have own rounds since long.

- Damage scripts ask for "ptr". The new rounds have it as a tag: a tag counts for scripts and for loading, not for a supply row.
- Saves [V code, GetStuff]: a save finds a round by the words of its file name. A name without a file gives "No Stuff found (may lead to crash)".
  So a renamed round keeps its old file: mg_mauser.belt.red.ammo is there for saves only. ptr.ammo and ppsh_mag.ppsh_ammo.ammo carry the new
  words as tags, so a Boys, PzB 39 or Suomi man of an older save can fire what he has.

## check_resupply_exact.py

python tests/conquest/check_resupply_exact.py "robz realism mod 1.31.0" "<game folder>"   (one to four minutes, run it alone)

It follows the AS64 resupply code function by function (a copy in Python, not the game): every vehicle, gun and soldier of every side and year
fires everything, then takes from every supply unit of its side until nothing more comes. It must end with "All correct." Last run: 5298 units, 19873 weapons.
It finds what check_supply_and_names.py cannot: rounds of another gun at a higher price, a round the gun cannot fire, and points paid for lost rounds.

- Lost rounds [V code, TakeStock]: FindPlace may answer "yes, after rearranging", nothing is rearranged, the source pays and the rounds are gone.
  This is why the British 2-inch mortar stops at 16 rounds of a type; 18 still lost some.
- The main weapon takes a round only up to its start load; every other weapon takes each fitting round up to the row's max.

Game checks [T]:
1. A Churchill or Cromwell (BESA), a Boys team, a PzB 39 team, a Finn with a Suomi: fire and refill at a crate; game.log without "No Stuff found".
2. The Ostfront PTRD team: the assistant's rounds fit the rifle, a refill costs 10 points.
3. A British 2-inch mortar man at a truck: 16 rounds, then the points stop falling.
4. A Conquest save from before this change with British tanks and a Boys team loads, and they fire.

# A second round for a soldier's weapon

2026-12-30. Owner: "the japanese 20mm at rifle is shooting he at armored vehicles". The Type 97 was the case; the rules hold for every weapon a soldier carries.

- A soldier never changes the loaded round for a target [V code, eHumanBrain ChooseAmmoRule]. Only vehicles and guns do (eVehicleBrain PickWeapon).
- Reload looks for the loaded round in his own bag, then for any round that fits in his own bag, and only then in the bags of the squad [V code, eAmmo FindSource].
  So a second round in the gunner's own bag comes before the first round of an assistant. Give it to the assistants.
- set/target/ammo.set: a round without any row for a class is not fired at it. {disable} is not the same: a soldier who holds the weapon still fires.
- A supply row gives its round to every weapon whose filling words are in the file name. A round for the assistants only has the word as a tag
  (ptr20he.fg.ammo with the tag ptr20) and its full name in their kit, or it never comes back.

# Soldier inventory: who loses a piece, and what was changed (2026-12-11)

Owner 2026-12-11: "note the ones that are cut off in a file as well as the things you changed with inventory now".

## How the fault works

- The game fills a soldier 6x10 inventory box in file order (first fit), then tries the vest, then the helmet.
- A piece that finds no free space is dropped silently (log line "Cant put armor"). The soldier then spawns
  without that helmet, vest or item.
- Checker: E:arsenal-tmpwave30JAGERreedfit.js (worst roll and centre roll). Not run in the game yet [T].

## Part 1. Still cut off: 56 soldiers whose load cannot fit in any order (nothing changed)

Columns: soldier file | what is lost now | smallest trims that would make it fit (owner decides).


### axis_minor 2

- axm_hun_assualt_mgun_assist | lost: head:helmet1_hun | trims: remove ammo solothurn31m_mag x120; or cut ammo 8x56
  320 -> 290; or cut ammo solothurn31m_mag 120 -> 30; or cut grenade smoke 2 -> 1
- axm_rom_mgunassist | lost: small_shovel 1/1, head:8_kaska_soldat_ruminia | trims: remove zb_24rifle x1; or cut
  ammo zb30_mag 240 -> 200; or cut ammo 7x57 120 -> 80

### eng 6

- eng_ap_miner | lost: small_shovel 1/1, head:helmet2_eng | trims: cut ammo sten_mag 128 -> 32
- eng_at_miner | lost: small_shovel 1/1, head:helmet2_eng | trims: cut ammo sten_mag 128 -> 32
- eng_pioneer_3trench | lost: head:helmet2_eng | trims: remove trench_spade x3; or cut trench_spade 3 -> 2; or cut
  sandbag_kit 2 -> 1
- eng_pioneer_ap_miner | lost: head:helmet2_eng | trims: remove trench_spade x1; or cut mine antipersonnel 31 -> 24
- eng_pioneer_minedisposal | lost: head:helmet2_eng | trims: remove mine_detector x1; or cut sandbag_kit 4 -> 3
- saper2 | lost: bandage 5/5, head:helmet2_eng | trims: remove trench_spade x1; or cut mine antitank 6 -> 4

### ger 11

- at_miner | lost: head:helmet_ger_m40_fge | trims: remove hedgehog_kit x1; or cut ammo mp40_mag 192 -> 128; or cut
  mine antitank 7 -> 6
- elite_at | lost: small_shovel 1/1, head:helmet_paratrooper | trims: remove weapon panzershreck x1; or cut ammo
  panzershreck 7 -> 5; or cut ammo mp40_mag 192 -> 128
- ger_ap_miner | lost: bandage 5/5, head:helmet_ger_m40_fge | trims: remove mine s_mine x29; or cut ammo mp40_mag
  192 -> 32; or cut mine s_mine 29 -> 20
- ger_at_miner | lost: small_shovel 1/1, head:helmet_ger_m40_fge | trims: cut ammo mp40_mag 192 -> 96
- ger_pzgren_pio1 | lost: small_shovel 1/1, head:helmet_ger_m40_fge | trims: remove mine s_mine x14; or cut ammo
  mauser_clip 60 -> 10; or cut mine s_mine 14 -> 9
- ger_pzgren_pio2 | lost: head:helmet_ger_m40_fge | trims: remove trench_spade x1; or cut mine antitank 2 -> 1
- ger_pzgren_pio3 | lost: head:helmet_ger_m40_fge | trims: remove mine_detector x1; or cut mine antitank 4 -> 1; or
  cut dynamite_ladung 2 -> 1
- ger_saper | lost: head:helmet_ger_m40_fge | trims: remove mine_detector x1; or cut ammo mp40_mag 192 -> 160; or
  cut dynamite_ladung 2 -> 1
- skg_p1 | lost: small_shovel 1/1, head:helmet_ger_m40_fge | trims: cut ammo mauser_clip 60 -> 10
- skg_p2 | lost: head:helmet_ger_m40_fge | trims: cut mine antitank 2 -> 1
- skg_p3 | lost: head:helmet_ger_m40_fge | trims: cut mine antitank 4 -> 1

### ger2 3

- at_miner | lost: head:helmet_ger_m40_fge | trims: remove mp40 x1; or cut ammo mp40_mag 192 -> 128; or cut mine
  antitank 7 -> 6
- ost_at_miner | lost: small_shovel 1/1, head:helmet_ger_m40_fge | trims: cut ammo mp40_mag 192 -> 96
- ost_saper | lost: head:helmet_ger_m40_fge | trims: remove mine_detector x1; or cut ammo mp40_mag 192 -> 160; or
  cut dynamite_ladung 2 -> 1

### ger_ss 7

- at_miner | lost: head:waffen_helmet_camo | trims: remove hedgehog_kit x1; or cut ammo mp40_mag 192 -> 128; or cut
  mine antitank 7 -> 6
- ss_at_miner | lost: small_shovel 1/1, head:waffen_helmet_camo | trims: cut ammo mp40_mag 192 -> 96
- ss_saper | lost: head:waffen_helmet_camo | trims: remove mine_detector x1; or cut ammo mp40_mag 192 -> 160; or cut
  dynamite_ladung 2 -> 1
- ss_sturmpio1 | lost: small_shovel 1/1, head:waffen_helmet_camo | trims: remove mine s_mine x14; or cut ammo
  mauser_clip 60 -> 10; or cut mine s_mine 14 -> 9
- ss_sturmpio2 | lost: head:waffen_helmet_camo | trims: remove trench_spade x1; or cut mine antitank 2 -> 1
- ss_sturmpio3 | lost: head:waffen_helmet_camo | trims: remove mine_detector x1; or cut mine antitank 4 -> 1; or cut
  dynamite_ladung 2 -> 1
- ss_sturmpio4 | lost: head:waffen_helmet_camo | trims: remove mine s_mine x6; or cut ammo stg44_mag 180 -> 60; or
  cut mine antitank 3 -> 1; or cut mine s_mine 6 -> 1

### jap 2

- jap_ap_miner | lost: small_shovel 1/1, head:japarmy_cap_hohei2 | trims: cut ammo type100_mag 180 -> 60
- jap_at_miner | lost: small_shovel 1/1, head:japarmy_cap_hohei2 | trims: cut ammo type100_mag 180 -> 90

### rus 9

- at_miner | lost: body:sovet-mesh | trims: remove hedgehog_kit x1; or cut ammo ppsh41_mag 105 -> 70; or cut mine
  antitank 7 -> 6
- rus_ap_miner | lost: body:sovet-mesh, head:helmet1_rus | trims: cut mine antipersonnel 33 -> 24
- rus_at_miner | lost: body:sovet-mesh | trims: cut mine antitank 8 -> 6
- rus_sapper_rifle2 | lost: head:helmet1_rus | trims: remove trench_spade x1; or cut mine antipersonnel 18 -> 11
- rus_sapper_smg | lost: head:helmet1_rus | trims: remove small_shovel x1; or cut ammo pps43_mag 210 -> 70; or cut
  mine antipersonnel 16 -> 11
- rus_sapper_smg2 | lost: head:helmet1_rus | trims: remove small_shovel x1; or cut grenade satchel 3 -> 1; or cut
  mine antitank 4 -> 2
- elite_at | lost: body:sovet_ammo1 | trims: remove weapon bazooka x1; or cut ammo ppsh_mag 142 -> 71; or cut ammo
  bazooka 7 -> 5
- sturmovik3 | lost: body:mochila_urss, head:cap2_rus | trims: remove weapon bazooka x1; or cut ammo bazooka 7 -> 4
- sturmovik5 | lost: body:sovet_ammo1 | trims: remove weapon bazooka x1; or cut ammo ppsh_mag 142 -> 71; or cut ammo
  bazooka 7 -> 5

### rus_guard 6

- at_miner | lost: body:sovet-mesh | trims: remove ppsh41 x1; or cut mine antitank 8 -> 6
- guard_at_miner | lost: body:sovet-mesh | trims: cut mine antitank 8 -> 6
- guard_elite_guards_shock_mg2_asst | lost: body:body_armor | trims: remove ammo mg_mauser drum x300; or cut ammo
  mosin_clip 60 -> 10; or cut ammo mg_mauser drum 300 -> 200
- guard_sapper_rifle2 | lost: head:helmet1_rus | trims: remove trench_spade x1; or cut mine antipersonnel 18 -> 11
- guard_sapper_smg | lost: head:helmet1_rus | trims: remove small_shovel x1; or cut ammo pps43_mag 210 -> 70; or cut
  mine antipersonnel 16 -> 11
- guard_sapper_smg2 | lost: head:helmet1_rus | trims: remove small_shovel x1; or cut grenade satchel 3 -> 1; or cut
  mine antitank 4 -> 2

### usa 10

- at_miner | lost: head:helmet4_usa | trims: remove hedgehog_kit x1; or cut ammo m3a_mag 192 -> 128; or cut mine
  antitank 7 -> 6
- elite_at | lost: dynamite 1/1, small_shovel 1/1, head:helmet_airborne_usa | trims: remove weapon bazooka x1; or
  cut ammo bazooka 7 -> 4; or cut ammo thompson_m1a1_mag 150 -> 60
- elite_at | lost: dynamite 1/1, small_shovel 1/1, body:us_marine_haversack, head:helmet_marine_usa | trims: no
  single trim
- usa_ap_miner | lost: small_shovel 1/1, body:ammo_us2, head:helmet4_usa | trims: cut mine antipersonnel 32 -> 21
- usa_at_miner | lost: small_shovel 1/1, body:ammo_us2, head:helmet4_usa | trims: cut ammo m3a_mag 192 -> 32
- usa_elite_101st_para4 | lost: ammo m18recoilless wp 1/2, small_shovel 1/1, head:helmet_usa_para | trims: cut ammo
  m18recoilless 8 -> 2
- usa_engineer | lost: body:ammo_us2, head:helmet_novice | trims: remove trench_spade x2; or cut ammo garand_clip 64
  -> 24; or cut trench_spade 2 -> 1
- usa_engineer2 | lost: body:ammo_us2, head:helmet_novice | trims: remove sandbag_kit x2; or cut ammo garand_clip 64
  -> 40; or cut mine antipersonnel 20 -> 17; or cut sandbag_kit 2 -> 1
- usa_raiderasst | lost: head:helmet_marine_usa | trims: remove bandage x5; or cut grenade m61 2 -> 1; or cut
  grenade smoke 2 -> 1; or cut garand_clip ammo 72 -> 64; or cut ammo garand_clip ap 16 -> 8; or cut bar_mag ammo 160
  -> 140
- usa_ranger_recoiless | lost: small_shovel 1/1, head:helmet_usa_ranger | trims: cut ammo m18recoilless 8 -> 4

## Part 2. Changed: inventory order only, items and counts unchanged (32 files)

### Jaeger machine gun assistants (2 files; first fix of the day)

- mp/ger/ger_jager_mg_asst.set and mp/ger2/ost_jager_mg_asst.set: bandage moved below sandbag_kit, so the
  helmet fits again.

### Item lines moved (18 files)

- mp/axis_minor/axm_fin_kaukopartio_mgun_assist.set (1 move). New order: lsm26_mag, bandage, grenade m24x5,
  small_shovel, grenade molotov_coctail
- mp/axis_minor/axm_rom_minedisposal.set (1 move). New order: bandage, small_shovel, mine_detector, trench_spade
- mp/eng/eng_anzac_mg_assist.set (2 moves). New order: em3, small_shovel, ammo bren_mag, bandage, ammo
  british303_clip, sandbag_kit
- mp/eng/eng_pioneer_1trench.set (1 swap). New order: trench_spade, sandbag_kit, bandage, small_shovel
- mp/eng/eng_pioneer_at_miner.set (1 swap). New order: small_shovel, bandage
- mp/ger/ger_gd_pzgren_mg_asst.set (1 move). New order: ammo mg_mauser belt ap, bandage, ammo mg_mauser belt,
  sandbag_kit, small_shovel
- mp/jap/otsu_rifle.set (1 swap). New order: spider_hole_spade, bandage, tree, plant, small_shovel
- mp/rus/rus_sapper_rifle1.set (1 swap). New order: sandbag_kit, bandage, small_shovel
- mp/rus/rus_sapper_rifle3.set (1 swap). New order: hedgehog_kit, mine_detector, bandage, trench_spade, sandbag_kit,
  small_shovel
- mp/rus/rus_sapper_rifle4.set (1 swap). New order: trench_spade, bandage, sandbag_kit, small_shovel
- mp/rus_guard/ap_miner.set (1 move). New order: ppsh41, mine antipersonnel, ammo ppsh41_mag, barbwire_kit, bandage
- mp/rus_guard/guard_ap_miner.set (1 move). New order: bandage, barbwire_kit, small_shovel
- mp/rus_guard/guard_sapper_rifle1.set (1 swap). New order: sandbag_kit, bandage, small_shovel
- mp/rus_guard/guard_sapper_rifle3.set (1 swap). New order: hedgehog_kit, mine_detector, bandage, trench_spade,
  sandbag_kit, small_shovel
- mp/rus_guard/guard_sapper_rifle4.set (1 swap). New order: trench_spade, bandage, sandbag_kit, small_shovel
- mp/usa/sturmovik3.set (1 move). New order: ammo springfield_clip, weapon m18recoilless, ammo m18recoilless,
  bandage, grenade m61, grenade smoke, grenade m15_smoke, johnson in_hands 0->7
- mp/usa/usa_paramarine3_asst.set (1 swap). New order: sandbag_kit, ammo m1941lmg_mag, bandage, ammo
  springfield_clip ap, small_shovel
- mp/usa/usa_raiderbar.set (1 swap). New order: ammo bar_mag ap, bandage, small_shovel

### A whole weapon or give line moved (11 files; held weapon index corrected where it shifted)

- mp/eng/saper3.set (1 line moved). New order: ("give" item(mine antipersonnel) count(15)) / {item "barbwire_kit" 1}
  / ("smg_sten_mk2") / ("give" item(dynamite) count(1)) / {item "repair_kit" 1} / {item "trench_spade"} / {item
  "bandage" 5} | in_hands 0->2
- mp/ger/ger_pzgren_pio_mg_asst.set (1 line moved). New order: {item "small_shovel" 1} / ("rifle_mauzer") / {item
  "ammo mg_mauser belt" 400} / {item "ammo mg_mauser belt ap" 200} / ("give" item(grenade m24) count(2)) / {item
  "bandage" 5} / {item "trench_spade" 1} / ("give" item(grenade smoke) count(1)) | in_hands 0->1
- mp/ger/ger_volksgren_mg_asst2.set (1 line moved). New order: {item "ammo mg_mauser belt" 550} / {item "ammo
  mg_mauser belt ap" 50} / {item "bandage" 5} / {item "small_shovel" 1} / ("smg_mp40") / ("give" item(grenade m24)
  count(1)) | in_hands 0->4
- mp/ger_ss/ss_sturmpio_mg_asst.set (1 line moved). New order: {item "small_shovel" 1} / ("rifle_mauzer") / {item
  "ammo mg_mauser belt" 400} / {item "ammo mg_mauser belt ap" 200} / ("give" item(grenade m24) count(2)) / {item
  "bandage" 5} / {item "trench_spade" 1} / ("give" item(grenade smoke) count(1)) | in_hands 0->1
- mp/rus_guard/guard_elite_guards_shock_mg2.set (2 lines moved). New order: {item "ru_backpack_meshok"} / {item
  "bandage" 5} / ("mgun_mg34") / ("give" item(grenade f1) count(2)) / {item "small_shovel" 1} | in_hands 0->2
- mp/rus_guard/guard_sapper_rifle5.set (1 line moved). New order: {item "small_shovel" 1} / ("rifle_mosin_vet") /
  ("give" item(grenade satchel) count(3)) / ("give" item(mine antitank) count(4)) / {item "bandage" 5} / ("give"
  item(grenade f1) count(2)) / ("give" item(mine antitank) count(1)) | in_hands 0->1
- mp/usa/usa_engineer3.set (2 lines moved). New order: {item "bandage" 5} / {item "small_shovel" 1} /
  ("rifle_garand") / ("give" item(grenade m61) count(2)) / ("give" item(mine antitank) count(5)) / {item "sandbag_kit"
  2} | in_hands 0->2
- mp/usa/usa_engineer4.set (1 line moved). New order: {item "small_shovel" 1} / ("rifle_garand") / {item
  "mine_detector"} / ("give" item(grenade satchel) count(2)) / {item "hedgehog_kit" 1} / {item "barbwire_kit" 1} /
  ("give" item(grenade m61) count(2)) / {item "bandage" 5} | in_hands 0->1
- mp/usa/usa_mgun_asst.set (1 line moved). New order: {item "ammo bar_mag" 200} / {item "ammo bar_mag ap" 40} /
  {item "bandage" 5} / {item "sandbag_kit" 1} / ("rifle_garand") / {item "small_shovel" 1} | in_hands 0->4
- mp/usa/usa_ranger_barassist.set (1 line moved). New order: {item "small_shovel" 1} / ("rifle_garand") / {item
  "ammo bar_mag" 200} / {item "ammo bar_mag ap" 40} / {item "bandage" 5} / ("give" item(grenade m61) count(2)) /
  ("give" item(dynamite) count(1)) | in_hands 0->1

Also: skg_ma follows ger_pzgren_pio_mg_asst through its include (30 soldiers from 29 files).
Each changed file carries a dated comment line with the old order. Backups:
E:RobZ Realismackupsjager-helmet-2026-12-11 and E:RobZ Realismackupsassistant-skills-2026-12-11b.
Open item: N-754 (trims awaiting the owner, in-game check).

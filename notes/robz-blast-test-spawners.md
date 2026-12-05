# RobZ blast and fragmentation test spawners (editor)

Job blastspawn, 2026-12-05. Owner 2026-12-05: "Add a bunch of blasts and fragmentation test spawners to the mod so
I can test in the editor. Describe what each representent. Make sure it covers all cases."

168 spawners in 16 groups. TEST OBJECTS: not on any buy card, not for multiplayer rosters. Nothing here
has run in the game yet: every line below is [T] until the game checks at the end pass.

Files (main mod, robz realism mod 1.31.0/resource):
- entity/robz_test/blast/gNN_<group>/robz_test_blast_<name>/robz_test_blast_<name>.def  the spawners (posts)
- entity/robz_test/zz_helper/charge/robz_test_charge_<item>.def  invisible charges, one per stuff item
- entity/robz_test/zz_helper/carrier/robz_test_carrier_<name>.def  canister and shrapnel stand-in bodies
- entity/robz_test/zz_helper/launch/robz_test_launch_<name>.def  launcher fx for the carriers
- set/interaction_entity/robz_test_blast.inc  every spawner script; included by entity.set (one anchored line,
  the last include)
- Generator: E:/arsenal-tmp/wave23/blastspawn/js/gen.js (checks every item, entity, fx and define name first).

File check: these are new files in the mod. A packed build with them changes the file check between players,
so every player in a match needs the same build, even though nobody buys or places these in a match.

## How to use in the editor

1. Start the editor with the mod on and open a map (an empty test map is best; the big ones wreck everything).
2. Entity list (the browser of /entity/): open folder robz_test, then blast, then a group folder. Each spawner
   shows as one item, robz_test_blast_<name>. Place it like any object. It looks like a wooden post, 6 m tall.
   Folder zz_helper holds the charges, carriers and launchers: do not place those by hand (a charge placed by
   hand just sits there).
3. Placing it writes "ROBZ-TEST robz_test_blast_<name>: placed, fires 5 s after Start" to the console.
4. Press Start: the green START button bottom right, or Ctrl+Scroll Lock. 5 s of game time later the spawner
   fires and writes "ROBZ-TEST robz_test_blast_<name> fires: <what>" to the console (key left of 1) and to
   game.log. Repeat spawners (g16 and ck_series) fire again on their timer.
5. Press Stop (same button or key): the scene is restored, the post is back. Start again fires it again [I].
6. Put targets around the post first: soldiers at 2, 4, 8, 16 m, a gun, a light and a heavy tank, a truck.
   Canister and shrapnel fly toward map EAST (+X): put the targets east of the post, 10 to 150 m out.
7. Read game.log after each run for ROBZ-ALERT lines (alerts below and notes/robz-script-alerts.md).

How each kind fires:
- charge: an invisible charge carrying the real item goes off with stuff_detonate.
- drop: the real falling entity, 20-25 m up; its own script explodes it.
- call-in: the real call-in entity with its own timers.
- thrown: the real thrown item; its own handler is called.
- carrier: a launcher fx throws a body bound by props to the real carrier block, east at 100 m/s.
- script: the same lines or defines as the vehicle and cook-off handlers, run on the post.

Sources: a charge blast has the item as its stuff, so it hurts like that round and feeds the gun blast wear
pool (robz_gun_wear.inc feeds on weapon, gun, mrl, fg, grenade and throwable stuff). It has no player, so it
counts for no side. Script blasts (vehicle and cook-off groups, carriers) have no source at all, the same as
in a real vehicle death: they wear no gun, as in play.

## Spawners

One entry per spawner (the 120-column rule makes a wide table unreadable, so each row is a labelled block):
name (without the robz_test_blast_ prefix), represents, stands for, energy and radii (c4 energy r inner-outer
in game metres, layer by layer, as the item or script has them), fires, path (real or substitute), watch.


### g01_gun_he: Gun HE shells by calibre step

he_014                14.5 mm anti-tank rifle HE round
    stands for        PTRD / PTRS HE load (ptr_fg)
    energy, radii     0.8 r 0.1-0.2; 0.2 r 1.5-2.5
    fires             charge, 5 s after Start (ammo/ptr_fg.ammo)
    path              real path
    watch             tiny blast, men within 2 m
he_020                20 mm HE (flak and autocannon)
    stands for        Flak 30/38, KwK 30/38, 20 mm of every nation; 25-30 mm rows are within a few per cent
    energy, radii     0.8 r 0.1-0.2; 0.2 r 1.5-2.5
    fires             charge, 5 s after Start (shell/bullet20.ger.zenite.fg.ammo)
    path              real path
    watch             single man hits within 2.5 m
he_037                37 mm HE
    stands for        Pak 36, KwK 36, M3/M6 37 mm and every 37 mm HE row (same layers; bullet37.ger.fg is not
                      addressable alone, the zenite file shares its tags)
    energy, radii     1.44 r 0.1-0.2; 1 r 2.32-4.64; 0.1 r 5.8-5.8
    fires             charge, 5 s after Start (shell/bullet37.us.fg.ammo)
    path              real path
    watch             frag ring to 4.6 m
he_050                50 mm HE
    stands for        Pak 38, KwK 38/39, 47-50 mm guns
    energy, radii     2 r 0.1-0.2; 1 r 2.6-5.2; 0.1 r 6.5-6.5
    fires             charge, 5 s after Start (shell/bullet50.ger.fg.ammo)
    path              real path
    watch             frag ring to 5.2 m
he_076w               76 mm high-velocity HE (small filler)
    stands for        US 3 in / 76 mm M1, 57 mm and 76 mm high-velocity guns
    energy, radii     2.3 r 0.1-0.2; 1.2 r 3.5-6.3; 0.1 r 7.7-7.7
    fires             charge, 5 s after Start (shell/bullet76.us.fg.ammo)
    path              real path
    watch             frag ring to 6.3 m
he_075                75 mm HE (field and tank guns)
    stands for        KwK 37/40, Pak 40, StuK, 75 mm M3, ZiS-3 class (fg_minimum)
    energy, radii     4.02 r 0.1-0.2; 1.2 r 4.25-7.65; 0.1 r 9.35-9.35
    fires             charge, 5 s after Start (shell/bullet75.ger.fg.ammo)
    path              real path
    watch             frag ring to 7.7 m; the reference shell
he_088                88 mm HE
    stands for        KwK 36/43, Flak 18/36/41, Pak 43, 85-90 mm guns
    energy, radii     6.32 r 0.4-0.5; 3.6 r 1.5-2; 1.2 r 5.25-9.45; 0.1 r 12.6-12.6
    fires             charge, 5 s after Start (shell/bullet88.ger.fg.ammo)
    path              real path
    watch             blast core to 2 m, frag to 9.5 m
he_105                105 mm HE (anti-vehicle layer included)
    stands for        leFH 18, M2A1, 100-105 mm guns
    energy, radii     6.79 r 0.8-1; 3.6 r 2.5-3; 1.5 r 7.63-11.99; 0.1 r 14.17-14.17; 3.5 r 4-5
    fires             charge, 5 s after Start (shell/bullet105.ger.fg.ammo)
    path              real path
    watch             anti-vehicle layer 3.5 r 4-5
he_122                122 mm HE
    stands for        M-30, A-19, D-25, 114-128 mm guns
    energy, radii     8.63 r 0.8-1; 3.6 r 2.5-3; 1.5 r 8.75-13.75; 0.1 r 16.25-16.25; 3.5 r 4-5
    fires             charge, 5 s after Start (shell/bullet122.rus.fg.ammo)
    path              real path
    watch             frag to 13.8 m
he_150                15 cm HE (howitzer)
    stands for        sFH 18, 149-152 mm howitzers
    energy, radii     10.7 r 0-2; 2.14 r 5.5-6; 1.5 r 10.99-17.27; 0.1 r 20.41-20.41
    fires             charge, 5 s after Start (shell/bullet150.ger.fg.ammo)
    path              real path
    watch             frag to 17 m
he_150sig             15 cm infantry gun HE (heavy filler)
    stands for        sIG 33, Grille, Bison, Sturmpanzer
    energy, radii     18 r 0-2; 3.6 r 5.5-6; 1.5 r 16.1-25.3; 0.1 r 29.9-29.9
    fires             charge, 5 s after Start (shell/bullet150.gers.fg.ammo)
    path              real path
    watch             frag to 25 m
he_155                155 mm HE
    stands for        M1 155 mm, Long Tom, 152-155 mm guns
    energy, radii     14 r 0-2; 2.8 r 5.5-6; 1.5 r 13.3-20.9; 0.1 r 24.7-24.7
    fires             charge, 5 s after Start (shell/bullet155.us.fg.ammo)
    path              real path
    watch             frag to 21 m
he_170                17 cm HE
    stands for        17 cm K 18
    energy, radii     17 r 0-2; 3.4 r 5.5-6; 1.5 r 15.4-24.2; 0.1 r 28.6-28.6
    fires             charge, 5 s after Start (shell/bullet170.ger.fg.ammo)
    path              real path
    watch             frag to 24 m
he_203                203 mm HE
    stands for        8 inch M1, 21 cm Morser 18, B-4 (bullet203.ammo is not addressable alone)
    energy, radii     26 r 0-2.5; 11.7 r 7.8-13; 1.5 r 20.15-29.45; 0.1 r 37.2-37.2
    fires             charge, 5 s after Start (shell/bullet203.us.ammo)
    path              real path
    watch             frag to 28 m
he_280                28 cm HE
    stands for        K5 railway gun
    energy, radii     42 r 0-2.5; 18.9 r 12.6-21; 1.5 r 30.55-44.65; 0.1 r 56.4-56.4
    fires             charge, 5 s after Start (shell/bullet280.f674.ammo)
    path              real path
    watch             frag to 45 m
he_290                29 cm spigot HE
    stands for        Wurfgranate 29 cm (Spigot rounds of the class)
    energy, radii     24.9 r 2-5; 11.2 r 5-9.5; 1.2 r 15.5-22
    fires             charge, 5 s after Start (shell/bullet290.ammo)
    path              real path
    watch             blast to 9.5 m, frag to 22 m
he_600                60 cm heavy concrete-HE
    stands for        Karl-Gerat 040/041 heavy round
    energy, radii     71.8 r 5.5-14.5; 32.3 r 14.5-27; 1.2 r 45-63; 0.1 r 72-72; fire r 20 heating 3 time 4
    fires             charge, 5 s after Start (shell/bullet600.60cm_heavy.ammo)
    path              real path
    watch             blast core to 27 m, frag to 63 m: place far from anything you want to keep

### g02_gun_ap: Gun AP, APHE, APCBC and APCR rounds (outside layers only)

ap_037                37 mm solid AP impact
    stands for        small solid AP of 20-45 mm guns
    energy, radii     0 r 0-0; 1.2 r 0.41-0.81
    fires             charge, 5 s after Start (shell/bullet37.ger.ap.ammo)
    path              real path
    watch             only a 1.2 layer r 0.4-0.8: a solid shot does almost nothing outside armour
ap_aphe075            75 mm APHE impact (outside layers)
    stands for        Type 1/3 75 mm APHE and 75 mm APHE of the class
    energy, radii     0 r 0-0; 1.2 r 1.17-2.34; 1.05 r 0-0
    fires             charge, 5 s after Start (shell/bullet75.jap.aphe.ammo)
    path              real path
    watch             outside layer 1.2 r 1.2-2.3; the load layer has radius 0
ap_apcbc088           88 mm APCBC with burster (outside layers)
    stands for        PzGr 39 of KwK 36/43, Pak 43 and the class
    energy, radii     0 r 0-0; 1.2 r 1.35-2.7; 0.9 r 0-0
    fires             charge, 5 s after Start (shell/bullet88.ger.apcbc.ammo)
    path              real path
    watch             outside layer 1.2 r 1.35-2.7
ap_aphe122            122 mm APHE (outside layers)
    stands for        BR-471 of D-25T / A-19 and the 100-152 mm APHE class
    energy, radii     0 r 0-0; 1.2 r 2.06-4.11; 2.18 r 0-0
    fires             charge, 5 s after Start (shell/bullet122.rusl.aphe.ammo)
    path              real path
    watch             outside layer 1.2 r 2.1-4.1
ap_apcr088            88 mm APCR impact
    stands for        PzGr 40/43 and the APCR / HVAP class
    energy, radii     1 r 1.17-2.52
    fires             charge, 5 s after Start (shell/bullet88.ger.apcr.ammo)
    path              real path
    watch             one layer 1 r 1.2-2.5

### g03_heat: HEAT shells, rockets and rifle grenades

heat_075              75 mm HEAT shell
    stands for        Gr 38 HL/B of 75 mm short guns, 75-76 mm HEAT of the class
    energy, radii     3.9 r 0.1-0.2; 1.2 r 3.56-7.12; 2.84 r 0-0
    fires             charge, 5 s after Start (shell/bullet75.ger.heatb.ammo)
    path              real path
    watch             layers to 7 m plus a load layer of radius 0
heat_150              15 cm HEAT shell
    stands for        sIG 33 HEAT
    energy, radii     18 r 0.1-0.2; 1.2 r 9.2-18.4
    fires             charge, 5 s after Start (shell/bullet150.gers.heat.ammo)
    path              real path
    watch             layers to 18 m
heat_pfaust           Panzerfaust warhead
    stands for        Panzerfaust 30/60/100 and Faustpatrone
    energy, radii     1 r 2-4
    fires             charge, 5 s after Start (bazooka/panzerfaust.ammo)
    path              real path
    watch             1 r 2-4
heat_pschreck         Panzerschreck rocket
    stands for        RPzB 54
    energy, radii     1 r 3-5; 5.85 r 0-0
    fires             charge, 5 s after Start (bazooka/panzershreck.ammo)
    path              real path
    watch             1 r 3-5 plus a load layer of radius 0
heat_bazooka          Bazooka class rocket (Type 4 item, same outside layer as bazooka.ammo)
    stands for        M1/M9 bazooka, Type 4 and the RPG pattern class; bazooka.ammo itself is not addressable alone (19
                      files carry its tags)
    energy, radii     1 r 2-4
    fires             charge, 5 s after Start (bazooka/type_4.ammo)
    path              real path
    watch             1 r 2-4
heat_piat             PIAT bomb
    stands for        PIAT
    energy, radii     1 r 2-3.5
    fires             charge, 5 s after Start (bazooka/piatrocket.ammo)
    path              real path
    watch             1 r 2-3.5
heat_rgren            HEAT rifle grenade
    stands for        Gross Gewehr-Panzergranate, M9A1 and AP rifle grenades of the class
    energy, radii     1 r 3-5
    fires             charge, 5 s after Start (ammo/k98_grenade.ap.ammo)
    path              real path
    watch             1 r 3-5

### g04_smoke_wp_fire: Smoke, white phosphorus and incendiary

smk_076               76 mm smoke shell
    stands for        smoke shells of 57-95 mm guns
    energy, radii     no blastwave layer
    fires             charge, 5 s after Start (shell/bullet76.us.sm.ammo)
    path              real path
    watch             smoke cloud from the terrain effect, no blast
smk_105               105 mm smoke shell
    stands for        105 mm smoke of every nation
    energy, radii     no blastwave layer
    fires             charge, 5 s after Start (shell/bullet105.us.sm.ammo)
    path              real path
    watch             smoke cloud, no blast
smk_150               15 cm smoke shell
    stands for        15 cm and 155 mm smoke
    energy, radii     no blastwave layer
    fires             charge, 5 s after Start (shell/bullet150.ger.sm.ammo)
    path              real path
    watch             smoke cloud, no blast
smk_m81               81 mm mortar smoke bomb
    stands for        mortar smoke bombs 50-120 mm
    energy, radii     no blastwave layer
    fires             charge, 5 s after Start (reactive/mortar81/mortar81.ger.sm.ammo)
    path              real path
    watch             smoke cloud, no blast
smk_nebel             Nebelwerfer smoke rocket
    stands for        Nebelwerfer 41 smoke
    energy, radii     no blastwave layer
    fires             charge, 5 s after Start (reactive/nebel41.sm.ammo)
    path              real path
    watch             smoke cloud, no blast
wp_075                75 mm white phosphorus
    stands for        M64 WP of 75 mm pack and tank guns
    energy, radii     no blastwave layer; fire r 6 heating 0.5 time 0.2
    fires             charge, 5 s after Start (shell/bullet75.us.wp.art.ammo)
    path              real path
    watch             WP burst and fire
wp_105                105 mm white phosphorus
    stands for        M60 WP of 105 mm
    energy, radii     no blastwave layer; fire r 8 heating 0.5 time 0.2
    fires             charge, 5 s after Start (shell/bullet105.us.wp.ammo)
    path              real path
    watch             fire r 8 heating 0.5
wp_155                155 mm white phosphorus
    stands for        M110 WP of 155 mm
    energy, radii     1 r 5-8; fire r 10 heating 0.5 time 0.2
    fires             charge, 5 s after Start (shell/bullet155.us.wp.ammo)
    path              real path
    watch             layer 1 r 5-8 plus fire
wp_m81                81 mm mortar WP bomb
    stands for        M57 WP and mortar WP bombs
    energy, radii     no blastwave layer; fire r 6 heating 0.5 time 0.2
    fires             charge, 5 s after Start (reactive/mortar81/mortar81.us.wp.ammo)
    path              real path
    watch             WP burst
wp_rgren              WP rifle grenade
    stands for        M19A1 WP rifle grenade
    energy, radii     0.5 r 0.5-1; fire r 3 heating 0.4 time 0.2
    fires             charge, 5 s after Start (ammo/m1garand_grenade.wp.ammo)
    path              real path
    watch             0.5 r 0.5-1 plus WP
wp_bazooka            WP rocket or recoilless round (same layers as bazooka.wp)
    stands for        M10 WP rocket, M18 WP
    energy, radii     0.5 r 0.5-1; fire r 3 heating 0.4 time 0.2
    fires             charge, 5 s after Start (bazooka/m18recoilless.wp.ammo)
    path              real path
    watch             WP burst
inc_nebel             Nebelwerfer incendiary rocket
    stands for        28/32 cm Flammol rockets
    energy, radii     1.2 r 4-8; fire r 20 heating 2 time 0.1
    fires             charge, 5 s after Start (reactive/nebel.incendiary.ammo)
    path              real path
    watch             1.2 r 4-8 plus fire
inc_m120              120 mm incendiary mortar bomb
    stands for        Soviet 120 mm incendiary
    energy, radii     1.2 r 4-8; fire r 12 heating 2 time 0.1
    fires             charge, 5 s after Start (reactive/mortar120/mortar120.rus.inc.ammo)
    path              real path
    watch             fire
smk_grenade           Smoke hand grenade (the real thrown item)
    stands for        NbHgr 39, M15/M18, RDG and every grenade_smoke item
    energy, radii     as the real entity script (see what to watch)
    fires             thrown, 5 s after Start (grenade_smoke)
    path              real path
    watch             smoke starts at once and lasts about 90 s; no blast
smk_84drop            84 mm smoke shell of the smoke call-in (falls from 20 m)
    stands for        the smoke barrage call-in (84_smoke_off_map)
    energy, radii     as the real entity script (see what to watch)
    fires             drop, 5 s after Start (84_smoke_shell_dropping)
    path              real path
    watch             ex_arm_big and smoke_shell_medium at the post

### g05_mortar: Mortar bombs

mor_050               50 mm mortar bomb
    stands for        leGrW 36, 2 in, 50 mm mortars
    energy, radii     1.2 r 2.5-4.6; 0.1 r 5.6-5.6
    fires             charge, 5 s after Start (reactive/mortar50/mortar50.ger.fg.ammo)
    path              real path
    watch             frag to 4.6 m
mor_060               60 mm mortar bomb
    stands for        M2 60 mm, Type 89 and 60 mm class
    energy, radii     1.2 r 2.8-5.1; 0.1 r 6.2-6.2
    fires             charge, 5 s after Start (reactive/mortar60/mortar60.us.fg.ammo)
    path              real path
    watch             frag to 5.1 m
mor_081               81 mm mortar bomb
    stands for        GrW 34, 3 in, M1 81 mm light
    energy, radii     3.79 r 0.1-0.2; 1.2 r 4.15-7.47; 0.1 r 9.13-9.13
    fires             charge, 5 s after Start (reactive/mortar81/mortar81.ger.fg.ammo)
    path              real path
    watch             frag to 7.5 m
mor_081h              81 mm heavy mortar bomb
    stands for        M56 heavy 81 mm
    energy, radii     7.13 r 0.25-0.35; 1.35 r 6.72-11.2; 0.1 r 13.44-13.44
    fires             charge, 5 s after Start (reactive/mortar81/mortar81.us.fg.heavy.ammo)
    path              real path
    watch             frag to 11.2 m
mor_082               82 mm mortar bomb
    stands for        BM-37 82 mm
    energy, radii     3.33 r 0.1-0.2; 1.2 r 3.95-7.11; 0.1 r 8.69-8.69
    fires             charge, 5 s after Start (reactive/mortar81/mortar82.rus.fg.ammo)
    path              real path
    watch             frag to 7.1 m
mor_107               107 mm mortar bomb
    stands for        M2 4.2 in, 107 mm
    energy, radii     8.63 r 0.4-0.5; 1.5 r 8.75-13.75; 0.1 r 16.25-16.25
    fires             charge, 5 s after Start (reactive/mortar107/mortar107.us.fg.ammo)
    path              real path
    watch             frag to 13.8 m
mor_120               120 mm mortar bomb
    stands for        GrW 42, PM-38
    energy, radii     7.82 r 0.4-0.5; 1.5 r 8.26-12.98; 0.1 r 15.34-15.34
    fires             charge, 5 s after Start (reactive/mortar120/mortar120.ger.fg.ammo)
    path              real path
    watch             frag to 13 m
mor_120hf             120 mm HE-frag mortar bomb (extra frag layer)
    stands for        Soviet 120 mm OF-843
    energy, radii     7.82 r 0.1-0.2; 1.2 r 5.9-10.62; 0.1 r 12.98-12.98; 1 r 12-17
    fires             charge, 5 s after Start (reactive/mortar120/mortar120.rus.hefg.ammo)
    path              real path
    watch             extra 1 r 12-17
mor_150               150 mm mortar / heavy infantry bomb
    stands for        150 mm mortar class
    energy, radii     11.73 r 0.8-1; 1.5 r 10.64-16.72; 0.1 r 19.76-19.76
    fires             charge, 5 s after Start (reactive/mortar150.fg.ammo)
    path              real path
    watch             frag to 16.7 m

### g06_rocket: Rockets and spigot rounds

rkt_bm8               82 mm rocket (BM-8)
    stands for        BM-8, RS-82
    energy, radii     4.02 r 0.1-0.2; 1.2 r 4.25-7.65; 0.1 r 9.35-9.35
    fires             charge, 5 s after Start (reactive/bm8.ammo)
    path              real path
    watch             as a 75 mm shell
rkt_katusha           132 mm rocket (BM-13)
    stands for        BM-13 Katyusha
    energy, radii     11.8 r 2-6; 1.2 r 10.92-17.64; 0.1 r 21.84-21.84
    fires             charge, 5 s after Start (reactive/katusha.ammo)
    path              real path
    watch             blast to 6 m, frag to 17.6 m
rkt_calliope          4.5 in rocket (Calliope)
    stands for        T34 Calliope, M8 rockets
    energy, radii     7.08 r 1-3; 1.2 r 6.54-11.99; 0.1 r 14.17-14.17
    fires             charge, 5 s after Start (reactive/calliope.ammo)
    path              real path
    watch             frag to 12 m
rkt_nebel41           15 cm Nebelwerfer rocket
    stands for        Nebelwerfer 41, Panzerwerfer 15 cm
    energy, radii     7.8 r 1-3; 1.2 r 6.9-12.65; 0.1 r 14.95-14.95; 1 r 10-15; 0.5 r 14-18
    fires             charge, 5 s after Start (reactive/nebel41.fg.ammo)
    path              real path
    watch             extra frag 1 r 10-15, 0.5 r 14-18
rkt_pw42              Panzerwerfer 42 rocket
    stands for        Panzerwerfer 42 (Maultier)
    energy, radii     10 r 1-2; 1.5 r 8-12
    fires             charge, 5 s after Start (reactive/panzerwerfer42.ammo)
    path              real path
    watch             frag to 12 m
rkt_nebel42           21 cm Nebelwerfer 42 rocket
    stands for        Nebelwerfer 42
    energy, radii     15 r 1-2; 1.5 r 10-16; fire r 5 heating 0.8 time 5
    fires             charge, 5 s after Start (reactive/nebel42.ammo)
    path              real path
    watch             frag to 16 m
rkt_tulip             RP-3 rocket (Tulip)
    stands for        Tulip Sherman / Cromwell RP-3
    energy, radii     13.1 r 1-2.5; 1.5 r 8-16
    fires             charge, 5 s after Start (reactive/tulip.ammo)
    path              real path
    watch             frag to 16 m
rkt_lm                Land Mattress rocket
    stands for        Land Mattress
    energy, radii     9.6 r 1-3; 1.2 r 7.8-14.3; 0.1 r 16.9-16.9
    fires             charge, 5 s after Start (reactive/lm_ammo.ammo)
    path              real path
    watch             frag to 14.3 m
rkt_20cm              20 cm rocket
    stands for        20 cm rocket class
    energy, radii     27.5 r 2-5.5; 12.4 r 5.5-10.5; 1.2 r 17-24; 0.1 r 27.5-27.5
    fires             charge, 5 s after Start (reactive/20cm_rocket.ammo)
    path              real path
    watch             blast to 10.5 m, frag to 24 m
rkt_nebel             28/32 cm heavy Wurfkorper
    stands for        schweres Wurfgerat 40/41, Stuka zu Fuss
    energy, radii     40 r 3-8; 18 r 8-15; 1.2 r 25-35; 0.1 r 40-40
    fires             charge, 5 s after Start (reactive/nebel.fg.ammo)
    path              real path
    watch             blast to 15 m, frag to 35 m
rkt_m31               300 mm rocket (BM-31)
    stands for        BM-31-12, M-31
    energy, radii     33.3 r 2.5-6.5; 15 r 6.5-12.5; 1.2 r 21-29; 0.1 r 33.5-33.5
    fires             charge, 5 s after Start (reactive/m31.ammo)
    path              real path
    watch             blast to 12.5 m, frag to 29 m
rkt_30cm              30 cm rocket
    stands for        Nebelwerfer 42 30 cm, 30 cm Wurfkorper
    energy, radii     40 r 3-3.5; 18 r 10-17; 1.2 r 26-36; 0.1 r 45-45
    fires             charge, 5 s after Start (reactive/30cm_rocket.ammo)
    path              real path
    watch             blast to 17 m, frag to 36 m
rkt_sturmtiger        38 cm Sturmtiger rocket
    stands for        Sturmtiger RW 61
    energy, radii     54.3 r 4-11; 24.4 r 11-20.5; 1.2 r 34-47.5; 0.1 r 54.5-54.5
    fires             charge, 5 s after Start (reactive/sturmtiger.ammo)
    path              real path
    watch             blast to 20.5 m, frag to 47.5 m

### g07_hand_grenade: Hand grenades and fire bottles

gr_m24                Stick grenade (offensive, blast type)
    stands for        M24, M43
    energy, radii     1.3 r 2-4.5; 0.5 r 3.5-8.5
    fires             charge, 5 s after Start (grenade/01 grenade_ap/m24.grenade)
    path              real path
    watch             1.3 r 2-4.5, 0.5 r 3.5-8.5
gr_f1                 F1 defensive grenade
    stands for        F1, Mills-type defensive
    energy, radii     1.1 r 4.5-8
    fires             charge, 5 s after Start (grenade/01 grenade_ap/f1.grenade)
    path              real path
    watch             1.1 r 4.5-8
gr_mk1                Mk 2 / Mills defensive grenade
    stands for        Mk 2, No 36
    energy, radii     1.1 r 5-9; 0.1 r 8-8
    fires             charge, 5 s after Start (grenade/01 grenade_ap/mk1.grenade)
    path              real path
    watch             1.1 r 5-9, 0.1 r 8
gr_m61                Defensive grenade, mid
    stands for        M61 and the class
    energy, radii     1.1 r 4.3-7.8; 0.1 r 8-8
    fires             charge, 5 s after Start (grenade/01 grenade_ap/m61.grenade)
    path              real path
    watch             1.1 r 4.3-7.8
gr_type97             Type 97 grenade
    stands for        Type 97, Type 91
    energy, radii     1 r 3.5-6.5; 0.1 r 8-8
    fires             charge, 5 s after Start (grenade/01 grenade_ap/type97.grenade)
    path              real path
    watch             1 r 3.5-6.5
gr_breda35            Small offensive grenade, three layers
    stands for        Breda 35, OTO 35, SRCM 35, Hungarian 36M/42M
    energy, radii     1 r 2-4.5; 0.1 r 8-8; 0.5 r 3.5-8.5
    fires             charge, 5 s after Start (grenade/01 grenade_ap/breda35.grenade)
    path              real path
    watch             1 r 2-4.5 plus fringe layers
gr_m39                Egg grenade
    stands for        M39 Eihandgranate
    energy, radii     1.2 r 2-4; 0.1 r 8-8; 0.5 r 3-7.5
    fires             charge, 5 s after Start (grenade/01 grenade_ap/m39.grenade)
    path              real path
    watch             1.2 r 2-4
gr_molotov            Fire bottle breaking on the ground (the real item)
    stands for        Molotov cocktail and every molotov_coctail item
    energy, radii     as the real entity script (see what to watch)
    fires             thrown, 5 s after Start (molotov_coctail)
    path              real path
    watch             fire r 2 time 5 from the script, fire r 4 from the item

### g08_at_grenade: Anti-tank hand grenades and bundles

atg_rpg40             Blast AT grenade
    stands for        RPG-40, RPG-43, Breda 42 AT, Type 99 AT, PWM-1, kasapanos AT (same rows)
    energy, radii     5 r 0.2-0.4; 2 r 2-8
    fires             charge, 5 s after Start (grenade/02 grenade_at/rpg40.grenade)
    path              real path
    watch             5 r 0.2-0.4, 2 r 2-8
atg_m24x5             Geballte Ladung (5 stick heads)
    stands for        M24 bundle charge
    energy, radii     5 r 0.4-0.8; 2 r 4-14; 0.1 r 15-15
    fires             charge, 5 s after Start (grenade/02 grenade_at/m24x5.grenade)
    path              real path
    watch             5 r 0.4-0.8, 2 r 4-14
atg_n73               No 73 AT grenade
    stands for        No 73 thermos bomb
    energy, radii     16 r 0.2-0.4; 2 r 2-8
    fires             charge, 5 s after Start (grenade/02 grenade_at/n73at.grenade)
    path              real path
    watch             16 r 0.2-0.4
atg_hohl              Hafthohlladung magnetic mine
    stands for        HHL 3
    energy, radii     6.3 r 0.4-0.8; 2 r 2-7
    fires             charge, 5 s after Start (grenade/02 grenade_at/hohlladung.grenade)
    path              real path
    watch             6.3 r 0.4-0.8, 2 r 2-7
atg_type3             Type 3 lunge AT grenade
    stands for        Type 3 AT
    energy, radii     5 r 1-1.5; 1 r 8-12
    fires             charge, 5 s after Start (grenade/02 grenade_at/type3at.grenade)
    path              real path
    watch             5 r 1-1.5, 1 r 8-12
atg_rg42x3            RG-42 bundle
    stands for        three RG-42 tied
    energy, radii     5 r 0.4-0.8; 2 r 4-10; 0.1 r 10-10
    fires             charge, 5 s after Start (grenade/02 grenade_at/rg42x3.grenade)
    path              real path
    watch             5 r 0.4-0.8, 2 r 4-10

### g09_rifle_grenade: Rifle grenades

rg_k98                German HE rifle grenade
    stands for        Gewehr-Sprenggranate
    energy, radii     1 r 3-6
    fires             charge, 5 s after Start (ammo/k98_grenade.fg.ammo)
    path              real path
    watch             1 r 3-6
rg_garand             US HE rifle grenade
    stands for        M17 on M1 Garand
    energy, radii     1.1 r 4.3-7.8
    fires             charge, 5 s after Start (ammo/m1garand_grenade.fg.ammo)
    path              real path
    watch             1.1 r 4.3-7.8
rg_type99             Japanese HE rifle grenade
    stands for        Type 99 on launcher
    energy, radii     1 r 3.3-6.3
    fires             charge, 5 s after Start (ammo/type99_grenade.fg.ammo)
    path              real path
    watch             1 r 3.3-6.3

### g10_mine: Mines

mine_ap               Anti-personnel mine (S-mine)
    stands for        S-mine, every antipersonnel mine item
    energy, radii     1.5 r 0.65-0.7; 1.2 r 3-6
    fires             charge, 5 s after Start (explosive/s_mine.antipersonnel.mine)
    path              real path
    watch             1.5 r 0.65-0.7, 1.2 r 3-6
mine_at               Anti-tank mine
    stands for        Teller mine, every antitank mine item
    energy, radii     40 r 0.5-0.51; 1 r 3-6
    fires             charge, 5 s after Start (explosive/antitank.mine)
    path              real path
    watch             40 r 0.5, 1 r 3-6

### g11_charge: Satchels, demolition charges, Goliath item and body charge

chg_dynamite          Demolition charge (dynamite)
    stands for        engineer dynamite, undermining charges
    energy, radii     20 r 3-5; 1 r 10-15
    fires             charge, 5 s after Start (explosive/dynamite)
    path              real path
    watch             20 r 3-5, 1 r 10-15; if the console shows satchel-sized blast, load order picked another file
chg_ladung            Large demolition charge
    stands for        gestreckte / large Ladung
    energy, radii     30 r 3-8; 1 r 15-20
    fires             charge, 5 s after Start (explosive/dynamite_ladung)
    path              real path
    watch             30 r 3-8, 1 r 15-20
chg_satchel           Satchel charge
    stands for        satchel charge of every nation
    energy, radii     20 r 4-6; 1 r 10-15
    fires             charge, 5 s after Start (grenade/01 grenade_ap/satchel.grenade)
    path              real path
    watch             20 r 4-6, 1 r 10-15
chg_kasa2             2 kg kasapanos charge
    stands for        Finnish 2 kg kasapanos
    energy, radii     20 r 0.4-0.4; 1 r 3.2-5.6
    fires             charge, 5 s after Start (grenade/kasapanos_2kg.grenade)
    path              real path
    watch             20 r 0.4, 1 r 3.2-5.6
chg_kasa4             4 kg kasapanos charge
    stands for        Finnish 4 kg kasapanos
    energy, radii     40 r 0.4-0.4; 1 r 4-7
    fires             charge, 5 s after Start (grenade/kasapanos_4kg.grenade)
    path              real path
    watch             40 r 0.4, 1 r 4-7
chg_goliath_item      Goliath charge as an item
    stands for        goliath.ammo item layers (the Goliath vehicle uses the vehicle lines, see veh_goliath)
    energy, radii     63.5 r 5-12.5; 28.6 r 12.5-24; 1.5 r 25-35; 0.1 r 45-45
    fires             charge, 5 s after Start (reactive/goliath.ammo)
    path              real path
    watch             63.5 r 5-12.5 and more
chg_boom              boom.ammo item
    stands for        boom.ammo (one layer 1 r 8)
    energy, radii     1 r 8-8
    fires             charge, 5 s after Start (bazooka/boom.ammo)
    path              real path
    watch             single fringe layer
chg_kamikaze          Body charge going off (the real item and its script)
    stands for        kamikaze_bomb body charge
    energy, radii     as the real entity script (see what to watch)
    fires             thrown, 5 s after Start (kamikaze_bomb)
    path              real path
    watch             25 r 4-6, 1 r 10-15 from the script plus the item layers

### g12_bomb_callin: Aircraft bombs, dropping shells, call-ins

bomb_air              Aircraft bomb falling from 25 m (base air_bomb item)
    stands for        air_bomb items of plane drops
    energy, radii     as the real entity script (see what to watch)
    fires             drop, 5 s after Start (air_bomb1)
    path              real path
    watch             base air_bomb.ammo: 25 r 8-15; needs speed 10 at the ground
bomb_air_small        Small aircraft bomb falling from 25 m
    stands for        air_bomb small items
    energy, radii     as the real entity script (see what to watch)
    fires             drop, 5 s after Start (air_bomb_small)
    path              real path
    watch             base air_bomb.small.ammo: 11 r 4-7
drop_105              105 mm barrage shell of the call-in (falls from 20 m)
    stands for        the call-in that spawns 105_shell_dropping
    energy, radii     as the real entity script (see what to watch)
    fires             drop, 5 s after Start (105_shell_dropping)
    path              real path
    watch             script blastwaves of explosive.inc on ground hit
drop_155              155 mm barrage shell of the call-in (falls from 20 m)
    stands for        the call-in that spawns 155_shell_dropping
    energy, radii     as the real entity script (see what to watch)
    fires             drop, 5 s after Start (155_shell_dropping)
    path              real path
    watch             script blastwaves of explosive.inc on ground hit
drop_240              240 mm barrage shell of the call-in (falls from 20 m)
    stands for        the call-in that spawns 240_shell_dropping
    energy, radii     as the real entity script (see what to watch)
    fires             drop, 5 s after Start (240_shell_dropping)
    path              real path
    watch             script blastwaves of explosive.inc on ground hit
drop_mortar           mortar barrage bomb of the call-in (falls from 20 m)
    stands for        the call-in that spawns mortar_shell_dropping
    energy, radii     as the real entity script (see what to watch)
    fires             drop, 5 s after Start (mortar_shell_dropping)
    path              real path
    watch             script blastwaves of explosive.inc on ground hit
drop_mortar60         60 mm mortar barrage bomb of the call-in (falls from 20 m)
    stands for        the call-in that spawns 60_mortar_shell_dropping
    energy, radii     as the real entity script (see what to watch)
    fires             drop, 5 s after Start (60_mortar_shell_dropping)
    path              real path
    watch             script blastwaves of explosive.inc on ground hit
drop_rp3              RP-3 air strike rocket of the call-in (falls from 20 m)
    stands for        the call-in that spawns rp3_rocket_dropping
    energy, radii     as the real entity script (see what to watch)
    fires             drop, 5 s after Start (rp3_rocket_dropping)
    path              real path
    watch             script blastwaves of explosive.inc on ground hit
call_105              105 mm barrage call-in (4 shells, 15 s lead, 7 s apart)
    stands for        the artillery_explosion_105 call-in entity, unchanged
    energy, radii     as the real entity script (see what to watch)
    fires             callin, 5 s after Start (artillery_explosion_105)
    path              real path
    watch             impacts scatter around the post as in play
call_155              155 mm barrage call-in
    stands for        the artillery_explosion_155 call-in entity, unchanged
    energy, radii     as the real entity script (see what to watch)
    fires             callin, 5 s after Start (artillery_explosion_155)
    path              real path
    watch             impacts scatter around the post as in play
call_240              240 mm barrage call-in (random 14-23 s lead)
    stands for        the artillery_explosion_240 call-in entity, unchanged
    energy, radii     as the real entity script (see what to watch)
    fires             callin, 5 s after Start (artillery_explosion_240)
    path              real path
    watch             impacts scatter around the post as in play
call_mega             heavy single-shell call-in (2.5 s)
    stands for        the artillery_explosion_mega call-in entity, unchanged
    energy, radii     as the real entity script (see what to watch)
    fires             callin, 5 s after Start (artillery_explosion_mega)
    path              real path
    watch             impacts scatter around the post as in play
call_mortar           mortar call-in (3 s)
    stands for        the mortar_explosion call-in entity, unchanged
    energy, radii     as the real entity script (see what to watch)
    fires             callin, 5 s after Start (mortar_explosion)
    path              real path
    watch             impacts scatter around the post as in play
call_mortar60         60 mm mortar barrage call-in (15 s lead)
    stands for        the mortar_explosion_60 call-in entity, unchanged
    energy, radii     as the real entity script (see what to watch)
    fires             callin, 5 s after Start (mortar_explosion_60)
    path              real path
    watch             impacts scatter around the post as in play
call_rp3              RP-3 air strike call-in
    stands for        the airstrike_rp3 call-in entity, unchanged
    energy, radii     as the real entity script (see what to watch)
    fires             callin, 5 s after Start (airstrike_rp3)
    path              real path
    watch             impacts scatter around the post as in play

### g13_canister_shrapnel: Canister and shrapnel carriers

can_37                Canister, 37 mm (game range 78 m = real 200 m)
    stands for        canister round whose tail fx spawns canister_carrier_37
    energy, radii     19 rings of two sourceless layers, code E = 0.0001 x (1 + p) (kill chance p read by human.inc),
                      carrier ends at 0.833 s
    fires             carrier, 5 s after Start (canister_carrier_37)
    path              substitute launch, real ring script
    watch             19 rings out to about 83 m east of the post, no gravity
can_45                Canister, 45 mm (game range 87 m = real 250 m)
    stands for        canister round whose tail fx spawns canister_carrier_45
    energy, radii     18 rings of two sourceless layers, code E = 0.0001 x (1 + p) (kill chance p read by human.inc),
                      carrier ends at 0.917 s
    fires             carrier, 5 s after Start (canister_carrier_45)
    path              substitute launch, real ring script
    watch             18 rings out to about 92 m east of the post, no gravity
can_76                Canister, 76 mm (game range 95 m = real 300 m)
    stands for        canister round whose tail fx spawns canister_carrier_76
    energy, radii     16 rings of two sourceless layers, code E = 0.0001 x (1 + p) (kill chance p read by human.inc),
                      carrier ends at 1 s
    fires             carrier, 5 s after Start (canister_carrier_76)
    path              substitute launch, real ring script
    watch             16 rings out to about 100 m east of the post, no gravity
shr_76                Shrapnel airburst, Soviet Sh-354 76 mm (ZiS-3, F-32, F-34, ZiS-5)
    stands for        shrapnel round whose tail fx spawns shrapnel_carrier_76
    energy, radii     19 rings of two sourceless layers, code E = 0.0001 x (1 + p) (kill chance p read by human.inc),
                      carrier ends at 1.45 s
    fires             carrier, 5 s after Start (shrapnel_carrier_76)
    path              substitute launch, real ring script
    watch             nothing until 0.892 s (about 89 m east of the post), then 19 rings; the carrier drops with gravity
                      0.3182
shr_76l11             Shrapnel airburst, Soviet Sh-354 76 mm (L-11)
    stands for        shrapnel round whose tail fx spawns shrapnel_carrier_76l11
    energy, radii     19 rings of two sourceless layers, code E = 0.0001 x (1 + p) (kill chance p read by human.inc),
                      carrier ends at 1.45 s
    fires             carrier, 5 s after Start (shrapnel_carrier_76l11)
    path              substitute launch, real ring script
    watch             nothing until 0.892 s (about 89 m east of the post), then 19 rings; the carrier drops with gravity
                      0.3891
shr_76reg             Shrapnel airburst, Soviet Sh-354 76 mm regimental (KT-28)
    stands for        shrapnel round whose tail fx spawns shrapnel_carrier_76reg
    energy, radii     19 rings of two sourceless layers, code E = 0.0001 x (1 + p) (kill chance p read by human.inc),
                      carrier ends at 1.45 s
    fires             carrier, 5 s after Start (shrapnel_carrier_76reg)
    path              substitute launch, real ring script
    watch             nothing until 0.892 s (about 89 m east of the post), then 19 rings; the carrier drops with gravity
                      2.8663
shr_76reg43           Shrapnel airburst, Soviet Sh-354 76 mm regimental (M1943)
    stands for        shrapnel round whose tail fx spawns shrapnel_carrier_76reg43
    energy, radii     19 rings of two sourceless layers, code E = 0.0001 x (1 + p) (kill chance p read by human.inc),
                      carrier ends at 1.45 s
    fires             carrier, 5 s after Start (shrapnel_carrier_76reg43)
    path              substitute launch, real ring script
    watch             nothing until 0.892 s (about 89 m east of the post), then 19 rings; the carrier drops with gravity
                      5.7165
shr_76mtn             Shrapnel airburst, Russian Sh-354 (USh-352) 76 mm mountain M1909
    stands for        shrapnel round whose tail fx spawns shrapnel_carrier_76mtn
    energy, radii     19 rings of two sourceless layers, code E = 0.0001 x (1 + p) (kill chance p read by human.inc),
                      carrier ends at 1.45 s
    fires             carrier, 5 s after Start (shrapnel_carrier_76mtn)
    path              substitute launch, real ring script
    watch             nothing until 0.892 s (about 89 m east of the post), then 19 rings; the carrier drops with gravity
                      0.6618
shr_75ita             Shrapnel airburst, Italian granata a pallette 75 mm (75/27)
    stands for        shrapnel round whose tail fx spawns shrapnel_carrier_75ita
    energy, radii     19 rings of two sourceless layers, code E = 0.0001 x (1 + p) (kill chance p read by human.inc),
                      carrier ends at 1.45 s
    fires             carrier, 5 s after Start (shrapnel_carrier_75ita)
    path              substitute launch, real ring script
    watch             nothing until 0.892 s (about 89 m east of the post), then 19 rings; the carrier drops with gravity
                      0.5839
shr_75jap             Shrapnel airburst, Japanese 75 mm (Type 90)
    stands for        shrapnel round whose tail fx spawns shrapnel_carrier_75jap
    energy, radii     19 rings of two sourceless layers, code E = 0.0001 x (1 + p) (kill chance p read by human.inc),
                      carrier ends at 1.45 s
    fires             carrier, 5 s after Start (shrapnel_carrier_75jap)
    path              substitute launch, real ring script
    watch             nothing until 0.892 s (about 89 m east of the post), then 19 rings; the carrier drops with gravity
                      0.3182
shr_105jap            Shrapnel airburst, Japanese 105 mm (Type 91 howitzer, direct fire)
    stands for        shrapnel round whose tail fx spawns shrapnel_carrier_105jap
    energy, radii     19 rings of two sourceless layers, code E = 0.0001 x (1 + p) (kill chance p read by human.inc),
                      carrier ends at 1.45 s
    fires             carrier, 5 s after Start (shrapnel_carrier_105jap)
    path              substitute launch, real ring script
    watch             nothing until 0.892 s (about 89 m east of the post), then 19 rings; the carrier drops with gravity
                      1.3163

### g14_vehicle_death: Vehicle death: load steps, trucks, crates, fuel, flame

veh_base              Vehicle death blast with no load blast
    stands for        every vehicle explosion (explosion_sound), the only blast of a car, gun or a vehicle without
                      nx_gen rows
    energy, radii     3 r 3-8
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             3 r 3-8 at ground level
veh_nx1               Vehicle ammunition detonation, load step 1 (2 kg)
    stands for        every nx_gen vehicle whose load picks nx_step1 (robz_nx_step_pick)
    energy, radii     3 r 3-8; 13.7 r 1-2.5 (3 m up); 6.2 r 2.5-5 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up plus the vehicle blast
veh_nx2               Vehicle ammunition detonation, load step 2 (5 kg)
    stands for        every nx_gen vehicle whose load picks nx_step2 (robz_nx_step_pick)
    energy, radii     3 r 3-8; 18.6 r 1.5-3.5 (3 m up); 8.4 r 3.5-7 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up plus the vehicle blast
veh_nx3               Vehicle ammunition detonation, load step 3 (10 kg)
    stands for        every nx_gen vehicle whose load picks nx_step3 (robz_nx_step_pick)
    energy, radii     3 r 3-8; 23.4 r 2-4.5 (3 m up); 10.5 r 4.5-9 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up plus the vehicle blast
veh_nx4               Vehicle ammunition detonation, load step 4 (20 kg)
    stands for        every nx_gen vehicle whose load picks nx_step4 (robz_nx_step_pick)
    energy, radii     3 r 3-8; 29.5 r 2-6 (3 m up); 13.3 r 6-11 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up plus the vehicle blast
veh_nx5               Vehicle ammunition detonation, load step 5 (40 kg)
    stands for        every nx_gen vehicle whose load picks nx_step5 (robz_nx_step_pick)
    energy, radii     3 r 3-8; 37.1 r 3-7.5 (3 m up); 16.7 r 7.5-14 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up plus the vehicle blast
veh_nx6               Vehicle ammunition detonation, load step 6 (80 kg)
    stands for        every nx_gen vehicle whose load picks nx_step6 (robz_nx_step_pick)
    energy, radii     3 r 3-8; 46.8 r 3.5-9.5 (3 m up); 21.1 r 9.5-17.5 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up plus the vehicle blast
veh_nx7               Vehicle ammunition detonation, load step 7 (160 kg)
    stands for        every nx_gen vehicle whose load picks nx_step7 (robz_nx_step_pick)
    energy, radii     3 r 3-8; 58.9 r 4.5-12 (3 m up); 26.5 r 12-22 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up plus the vehicle blast
veh_he_stock          Ammunition or supply truck explosion
    stands for        defs tagged robz_he_stock (ammo trucks, artillery ammunition carriers); same line as car.inc
                      katusha
    energy, radii     3 r 3-8; 20 r 10-25
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             20 r 10-25
veh_ammo_box          Ammunition crate explosion (5.5 rounds of 75 mm HE)
    stands for        defs tagged robz_ammo_box
    energy, radii     3 r 3-8; 22.1 r 0.5-0.5; 6.6 r 3-12
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             22.1 r 0.5, 6.6 r 3-12
veh_fuel_burn         Fuel truck burning out
    stands for        fuel tank trucks (car.inc fuel_tank)
    energy, radii     fire r 6 time 20 heating 0.5
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             fire r 6 for 20 s, no blast
veh_fuel_blast        Fuel truck explosion (only if a fuel truck wrongly passes the gate)
    stands for        car.inc fuel_tank _explosion, normally never run
    energy, radii     5 r 4-15
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             5 r 4-15, fire r 8
veh_flame_fuel        Flame tank fuel set alight
    stands for        flame tanks and carriers (robz_nx_flame)
    energy, radii     fire r 5 time 15 heating 10
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             fire r 5 for 15 s, heating 10
veh_old_ac            Old class blast: armoured car
    stands for        armoured car defs without generated load rows (no nx_gen)
    energy, radii     3 r 3-8; 3 r 2.5-10
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             the class lines of tank.inc
veh_old_light         Old class blast: light tank, normal load
    stands for        light tank, normal load defs without generated load rows (no nx_gen)
    energy, radii     3 r 3-8; 5 r 2.5-10; 2 r 6-12
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             the class lines of tank.inc
veh_old_light_over    Old class blast: light tank, overload
    stands for        light tank, overload defs without generated load rows (no nx_gen)
    energy, radii     3 r 3-8; 5 r 2.5-10; 2 r 10-20
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             the class lines of tank.inc
veh_old_medium        Old class blast: medium tank, normal load
    stands for        medium tank, normal load defs without generated load rows (no nx_gen)
    energy, radii     3 r 3-8; 10 r 2.5-10; 2 r 10-15
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             the class lines of tank.inc
veh_old_medium_over   Old class blast: medium tank, overload
    stands for        medium tank, overload defs without generated load rows (no nx_gen)
    energy, radii     3 r 3-8; 10 r 2.5-10; 2 r 15-25
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             the class lines of tank.inc
veh_old_heavy         Old class blast: heavy tank, normal load
    stands for        heavy tank, normal load defs without generated load rows (no nx_gen)
    energy, radii     3 r 3-8; 15 r 2.5-10; 2 r 10-20
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             the class lines of tank.inc
veh_old_heavy_over    Old class blast: heavy tank, overload
    stands for        heavy tank, overload defs without generated load rows (no nx_gen)
    energy, radii     3 r 3-8; 15 r 2.5-10; 2 r 20-30
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             the class lines of tank.inc
veh_goliath           Goliath tracked mine going off
    stands for        Sd.Kfz. 302/303 Goliath
    energy, radii     30 r 5-10; 15 r 15-20; 1.5 r 25-35
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             30 r 5-10, 15 r 15-20, 1.5 r 25-35
veh_sturmtiger_big    Sturmtiger big death blast
    stands for        Sturmtiger with explosive_amount 50 or more
    energy, radii     3 r 3-8; 30 r 8-16; 3 r 20-30
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             30 r 8-16, 3 r 20-30
veh_hato_big          Ha-To big death blast
    stands for        Ha-To with explosive_amount 50 or more
    energy, radii     3 r 3-8; 10 r 10-25; 10 r 10-25
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two 10 r 10-25 layers

### g15_cookoff: Slow cook-off events and the late mass event

ck_p                  Cook-off event p: propellant flash
    stands for        every gun vehicle in the slow cook-off
    energy, radii     fire r 3 time 8 heating 0.2
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             fire r 3 for 8 s, no blast
ck_y                  Cook-off event y: small arms rounds popping
    stands for        MG and rifle rounds aboard
    energy, radii     no blast
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             sparkles only
ck_c                  Cook-off event c: one 20 mm round
    stands for        autocannon rounds aboard
    energy, radii     0.8 r 0.1-0.2; 0.2 r 1.5-2.5
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             0.8 r 0.1-0.2; 0.2 r 1.5-2.5
ck_g                  Cook-off event g: one frag grenade
    stands for        grenades in the kit
    energy, radii     1.3 r 2-4.5; 0.5 r 3.5-8.5
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             1.3 r 2-4.5; 0.5 r 3.5-8.5
ck_t                  Cook-off event t: one AT grenade
    stands for        AT grenades in the kit
    energy, radii     5 r 0.2-0.4; 2 r 2-8
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             5 r 0.2-0.4; 2 r 2-8
ck_r                  Cook-off event r: one launcher round
    stands for        bazooka rounds aboard
    energy, radii     1 r 2-4
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             1 r 2-4
ck_b                  Cook-off event b: one mortar bomb
    stands for        mortar bombs aboard
    energy, radii     7.13 r 0.25-0.35; 1.35 r 6.72-11.2; 0.1 r 13.44-13.44
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             7.13 r 0.25-0.35; 1.35 r 6.72-11.2; 0.1 r 13.44-13.44
ck_s075               Cook-off event s: one 75 mm HE round
    stands for        gun load HE of 75 mm
    energy, radii     4.02 r 0.1-0.2; 1.2 r 4.25-7.65; 0.1 r 9.35-9.35
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             4.02 r 0.1-0.2; 1.2 r 4.25-7.65; 0.1 r 9.35-9.35
ck_s100ap             Cook-off event s: one 100 mm APHE round
    stands for        gun load APHE
    energy, radii     1.2 r 1.65-3.3
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             1.2 r 1.65-3.3
ck_s150               Cook-off event s: one 15 cm HE round
    stands for        gun load HE of 15 cm
    energy, radii     10.7 r 0-2; 2.14 r 5.5-6; 1.5 r 10.99-17.27; 0.1 r 20.41-20.41
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             10.7 r 0-2; 2.14 r 5.5-6; 1.5 r 10.99-17.27; 0.1 r 20.41-20.41
ck_a                  Cook-off event a: one AP mine
    stands for        AP mines aboard
    energy, radii     1.5 r 0.65-0.7; 1.2 r 3-6
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             1.5 r 0.65-0.7; 1.2 r 3-6
ck_m                  Cook-off event m: AT mine burning fiercely
    stands for        AT mines aboard
    energy, radii     fire r 2 time 20 heating 0.5
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             fire r 2 for 20 s, no blast
ck_d                  Cook-off event d: demolition charge burning fiercely
    stands for        demolition charges aboard
    energy, radii     fire r 2 time 20 heating 0.5
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             fire r 2 for 20 s, no blast
ck_mass1              Late mass cook-off event, step 1 (2 kg)
    stands for        robz_ck_mass of the slow cook-off
    energy, radii     13.7 r 1-2.5 (3 m up); 6.2 r 2.5-5 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up, no vehicle blast
ck_mass2              Late mass cook-off event, step 2 (5 kg)
    stands for        robz_ck_mass of the slow cook-off
    energy, radii     18.6 r 1.5-3.5 (3 m up); 8.4 r 3.5-7 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up, no vehicle blast
ck_mass3              Late mass cook-off event, step 3 (10 kg)
    stands for        robz_ck_mass of the slow cook-off
    energy, radii     23.4 r 2-4.5 (3 m up); 10.5 r 4.5-9 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up, no vehicle blast
ck_mass4              Late mass cook-off event, step 4 (20 kg)
    stands for        robz_ck_mass of the slow cook-off
    energy, radii     29.5 r 2-6 (3 m up); 13.3 r 6-11 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up, no vehicle blast
ck_mass5              Late mass cook-off event, step 5 (40 kg)
    stands for        robz_ck_mass of the slow cook-off
    energy, radii     37.1 r 3-7.5 (3 m up); 16.7 r 7.5-14 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up, no vehicle blast
ck_mass6              Late mass cook-off event, step 6 (80 kg)
    stands for        robz_ck_mass of the slow cook-off
    energy, radii     46.8 r 3.5-9.5 (3 m up); 21.1 r 9.5-17.5 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up, no vehicle blast
ck_mass7              Late mass cook-off event, step 7 (160 kg)
    stands for        robz_ck_mass of the slow cook-off
    energy, radii     58.9 r 4.5-12 (3 m up); 26.5 r 12-22 (3 m up)
    fires             script, 5 s after Start
    path              same script lines, sourceless
    watch             two load layers 3 m up, no vehicle blast
ck_series             Cook-off series: a 75 mm HE round every 25 s, six times
    stands for        a slow cook-off of a 75 mm gun vehicle (the game rolls 0.3 per event and times 25 +-15 s; here
                      every event blasts)
    energy, radii     4.02 r 0.1-0.2; 1.2 r 4.25-7.65; 0.1 r 9.35-9.35
    fires             script, 5 s then every 25 s x6
    path              same script lines, sourceless
    watch             4.02 r 0.1-0.2; 1.2 r 4.25-7.65; 0.1 r 9.35-9.35

### g16_repeat_wear: Repeat fire for the gun blast wear pool

rep_he075             75 mm HE every 10 s, six times
    stands for        a gun or vehicle under steady 75 mm fire
    energy, radii     4.02 r 0.1-0.2; 1.2 r 4.25-7.65; 0.1 r 9.35-9.35
    fires             charge, 5 s then every 10 s x6 (shell/bullet75.ger.fg.ammo)
    path              real path
    watch             gun blast wear pool steps
rep_he105             105 mm HE every 15 s, six times
    stands for        steady 105 mm fire
    energy, radii     6.79 r 0.8-1; 3.6 r 2.5-3; 1.5 r 7.63-11.99; 0.1 r 14.17-14.17; 3.5 r 4-5
    fires             charge, 5 s then every 15 s x6 (shell/bullet105.ger.fg.ammo)
    path              real path
    watch             wear pool steps
rep_he150             15 cm HE every 20 s, six times
    stands for        steady 15 cm fire
    energy, radii     10.7 r 0-2; 2.14 r 5.5-6; 1.5 r 10.99-17.27; 0.1 r 20.41-20.41
    fires             charge, 5 s then every 20 s x6 (shell/bullet150.ger.fg.ammo)
    path              real path
    watch             wear pool steps
rep_m24               Stick grenade every 5 s, six times
    stands for        grenades thrown at a gun crew
    energy, radii     1.3 r 2-4.5; 0.5 r 3.5-8.5
    fires             charge, 5 s then every 5 s x6 (grenade/01 grenade_ap/m24.grenade)
    path              real path
    watch             g0 / g1 pool steps of MG stands and mortars
rep_mor081            81 mm mortar bomb every 8 s, six times
    stands for        steady mortar fire
    energy, radii     3.79 r 0.1-0.2; 1.2 r 4.15-7.47; 0.1 r 9.13-9.13
    fires             charge, 5 s then every 8 s x6 (reactive/mortar81/mortar81.ger.fg.ammo)
    path              real path
    watch             wear pool steps

## Alerts

Each prints {con "ROBZ-ALERT <name>: ..."}; rows also in notes/robz-script-alerts.md (section Blast test spawners).

| alert                          | means                                                                          |
|--------------------------------|--------------------------------------------------------------------------------|
| robz_test_charge_not_detonated | a charge still exists 2 s after its spawn: stuff_detonate did not run; deleted |
| robz_test_drop_not_landed      | a dropped shell or bomb still exists 10 s after the drop; explosion forced     |
| robz_test_callin_still_alive   | a call-in entity still exists after its last shell should have landed          |
| robz_test_thrown_left          | a thrown item still exists after its handler or its smoke should be over       |

The defines used keep their own alerts: robz_nx_blast_step_none, robz_ck_item_row_missing and the carrier alerts
of dummy.inc (robz_shrapnel_carrier_stopped_before_burst and the others).

## Coverage matrix

| case asked for                       | covered by                                         | real path or substitute |
|--------------------------------------|----------------------------------------------------|-------------------------|
| every calibre step of gun HE         | g01: 14.5, 20, 37, 50, 76 hv, 75, 88, 105, 122,    | real item               |
|                                      | 150, 150 sIG, 155, 170, 203, 280, 290, 600 mm      |                         |
| AP, APHE, APCBC, APCR outside impact | g02: five rounds                                   | real item               |
| HEAT shell, launcher, rifle grenade  | g03: seven                                         | real item               |
| smoke, WP, incendiary                | g04: 13 items, smoke grenade, smoke call-in shell  | real item / entity      |
| mortars                              | g05: 50 to 150 mm, heavy and HE-frag bombs         | real item               |
| rockets                              | g06: 82 mm to 38 cm                                | real item               |
| hand grenades, fire bottle           | g07: seven patterns, molotov                       | real item / entity      |
| AT grenades, bundles                 | g08: six                                           | real item               |
| rifle grenades                       | g09: three nations                                 | real item               |
| mines                                | g10: AP (S-mine) and AT                            | real item, no trigger   |
| charges                              | g11: dynamite, Ladung, satchel, kasapanos 2 / 4 kg,| real item / entity      |
|                                      | Goliath item, boom, body charge                    |                         |
| bombs, barrages, call-ins            | g12: two bombs, six dropping shells, seven call-ins| real entity             |
| canister                             | g13: 37, 45, 76 mm                                 | real script, fx launch  |
| shrapnel (time fuze airburst)        | g13: eight carriers                                | real script, fx launch  |
| vehicle load steps                   | g14: nx steps 1 to 7 plus the plain vehicle blast  | same lines, sourceless  |
| ammunition truck, crate              | g14: he_stock, ammo_box                            | same lines, sourceless  |
| fuel burn, fuel explosion, flame     | g14: three                                         | same lines, sourceless  |
| old class blasts (defs without nx)   | g14: armoured car, light, medium, heavy, overload  | same lines, sourceless  |
| Goliath, Sturmtiger, Ha-To big blast | g14: three                                         | same lines, sourceless  |
| cook-off events, mass event          | g15: p y c g t r b s(3) a m d, mass 1 to 7, series | same defines, forced    |
| repeat fire for the wear rules       | g16: 75, 105, 150 mm HE, M24, 81 mm mortar         | real item               |

Fuze and burst modes: impact (every charge), time fuze airburst (shrapnel), canister (muzzle burst), ground hit
(dropping shells, bombs), delayed call-in (barrages), contact break (fire bottle), self-start (smoke grenade).

## Gaps (not covered, and why)

- APHE burst inside armour and the HEAT jet behind the plate: they happen in the hit vehicle (pierce handlers),
  not as an area blast. Test them by firing the real gun at a real vehicle.
- Burn-out without explosives (robz_nx_burnout): it has no area effect at all; place a real vehicle and kill it.
- Flamethrower stream: a weapon stream, not a blast; place a flamethrower soldier or tank.
- World fuel objects (barrel_fuel, fuel tanks and so on, construction/special.inc): place the real objects and
  shoot them; they need no spawner.
- artillery_explosion_240 stuff layers: no script calls them (its call-in spawns 240_shell_fx instead), so they
  never run in play; call_240 shows what really happens.
- Items air_bombju87, air_Bomb_500lb and air_new_bomb have no stuff file in the mod or the base game (finding):
  only air_bomb and air_bomb small are covered.
- Mines go off directly: the trigger (a man or a tank on the mine) is not tested here; place a real mine for that.
- Every script blast (g14, g15) is sourceless and has no player side, the same as in play; they wear no gun.
- Carriers fly east from a post 2 m away, level, 1 to 1.5 m up: the real shell flies the gun line from the
  muzzle. Ring sizes, chances, burst time and gravity are the real script; the aim and the launch are not.
- Cook-off events s, t, b: the game rolls a chance per event (s 0.3, b 0.25) and times them 25 +-15 s; the
  spawners always take the blast branch and fire on a fixed time. The p, y, m, d events are FX and fire only.
- Representatives: one item per class step (e.g. 75 mm HE = bullet75.ger.fg). Rows of the same step differ by a
  few per cent (blastscale), so the step stands for them. bullet37.ger.fg, bullet203, bazooka.ammo and
  bazooka.wp cannot be addressed alone (other files carry all their tags), so bullet37.us.fg, bullet203.us,
  type_4 and m18recoilless.wp stand in with the same layers. dynamite also matches the Ladung and the satchel:
  the first in load order is assumed [I]; check the console blast size.
- The editor build differs from the game build in small ways (modweb testing/editor-lab); one MP match check
  stays owed.

## Game checks [T]

1. Editor: the robz_test / blast tree shows 16 group folders, each spawner as one item; placing writes the placed line.
2. Start: each kind fires 5 s later with its fires line; no ROBZ-ALERT robz_test_ line in game.log.
3. he_075 with soldiers at 2, 4, 8 m: deaths and wounds as a real 75 mm HE shell landing there.
4. can_76 and shr_76 with soldiers east of the post: canister rings hit men out to about 95 m; the shrapnel
   carrier bursts about 89 m out and the cone hits men beyond it; no robz_shrapnel_carrier_ alert.
5. veh_nx7 next to a tank and men: two load layers 3 m up and the vehicle blast; no robz_nx_blast_step_none.
6. ck_s075 and ck_mass4: blast, FX and sound; no robz_ck_item_row_missing.
7. call_105 and drop_105: shells land around and on the post as in play.
8. rep_he075 next to a towed gun: the gun wear pool steps up shot by shot (robz_gun_wear.inc).
9. Stop and Start again: the spawners fire again.
10. The post model shows (extension path) and blocks nothing; the zz_helper items are not placed by hand.

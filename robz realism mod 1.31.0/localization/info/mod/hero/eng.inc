; info.lng mod part: info/squad/* keys of cards under the hero button "Choose your special unit!", side eng
; 2026-12-10 owner: "Break the year copies up", "Max pen at max of its gun range" - card split, and howitzer texts: range of the gun, pen of its direct-fire weapon; rewritten by tools/carddesc
; mod part, buy-list order (units read order); above each key: [new|changed] card, cost, contents, tags, units file:line, notes
; -- button hero, group h1 --
; [new] card "royal_engineers_hero(eng)" cost 1 lvl 1 | soldiers eng_saper2 x6 | vehicles dodge | tags all hero 41 42 43 44 45 | units/eng/vehicles_43-44.set:131
; carddesc v1 cc627f26 2026-12-10
{"royal_engineers_hero(eng)" "Brings: Dodge WC-56, 6 men\n Car, unarmoured | Riders 4\n Does: tows guns\n Men 6 | Skill 3\n Weapons: Sten Mk.II x6 | AT: Dynamite x12"}
; -- button hero, group h10 --
; [new] card "9th_division_squad_hero(eng)" cost 2 lvl 1 | soldiers eng_anzac_sl, eng_anzac_mg x2, eng_anzac_mg_assist x2, eng_anzac_smg x2, eng_anzac_rifle, eng_anzac_at_rifle, eng_anzac_rifle_grenadier, eng_anzac_smg_thompson x2 | tags all hero 44 45 | units/eng/vehicles_43-44.set:133
; carddesc v1 b545f26f 2026-12-11
{"9th_division_squad_hero(eng)" "Men 12 | Skill 4 (leader 5)\n Rifles: Lee-Enfield No.1 Mk.III* x5\n SMGs: Thompson M1A1 w/ 50-round drum x3, Owen Gun x2\n MGs: Bren x2\n Mortars: Lee-Enfield No.1 Mk.III* w/ Grenade Cup Discharger\n AT: Boys .55 Mk.I, AT grenade N73 x14, AT mine x8\n Grenades: Mills bomb No.36 x32, Rifle grenade ~6\n Smoke: 18 | Tools: Small shovel x12, Shovel and bags x6\n Builds: foxhole (shallow, deep), breastwork, shovel scrape"}
; -- button hero, group h2 --
; [new] card "universal_carrier_wasp_hero(eng)" cost 2 lvl 1 | soldiers vehicle_supporter x2, eng_saper1 | vehicles wasp | tags all hero 41 42 43 44 45 flamethrower | units/eng/vehicles_43-44.set:135
; carddesc v1 e36ff406 2026-12-10
{"universal_carrier_wasp_hero(eng)" "Brings: Universal Carrier 'Wasp'\n Armoured vehicle, light armour | Crew 2\n Flamer: Flamethrower\n Does: tows guns\n Notes: open top"}
; -- button hero, group h_skink --
; [new] card "skink_hero(eng)" cost 3 lvl 1 | soldiers tankman x3, tankman2 | vehicles skink | tags all hero 44 45 | units/eng/vehicles_43-44.set | 2026-12-11 Skink added
; written by hand in the carddesc form (no marker line): 2026-12-11 Skink added
{"skink_hero(eng)" "Brings: Skink AA\n AA tank, medium armour | Crew 4 | Riders 4\n Gun: 20mm Polsten x4 | range 160 m | pen 19 mm at 160 m (AP)\n Rounds: AP 960, HE 960\n MGs: hull .30 cal M1919\n\nOne of only three Skink anti-aircraft tanks ever completed: a Grizzly hull with four 20mm Polsten cannons in a cast turret. There are few enemy aircraft left in the sky, but its storm of 20mm shells tears through infantry, trucks and light armour alike."}
; -- button hero, group h23 --
; [new] card "cromwell_mk_vi_hero(eng)" cost 4 lvl 1 | soldiers tankman x3, tankman2 | vehicles cromwell_mk_vi | tags all hero 44 45 | units/eng/vehicles_43-44.set:154 | copy of cromwell_mk_vi (with crew)
; carddesc v1 22e5e85f 2026-12-10
{"cromwell_mk_vi_hero(eng)" "Brings: Cruiser Mk.VIII Cromwell VI CS\n Medium self-propelled gun, heavy armour | Crew 4 | Riders 4\n Gun: 95mm OQF | range 190 m | pen 110 mm at 190 m (HEAT)\n Rounds: HEAT 6, HE 27, Smoke 27\n MGs: coaxial B.E.S.A. (optic), hull B.E.S.A.\n Notes: side skirts"}
; -- button hero, group h7 --
; [new] card "churchill_avre_hero(eng)" cost 4 lvl 1 | soldiers tankman x3, vet_tankman2 | vehicles churchill_avre | tags all hero 44 45 | units/eng/vehicles_43-44.set:156 | copy of churchill_avre (with crew)
; carddesc v1 c9c29967 2026-12-10
{"churchill_avre_hero(eng)" "Brings: Churchill AVRE\n Super heavy self-propelled gun, heavy armour | Crew 4 | Riders 4\n Gun: 290mm Spigot mortar | range 80 m | pen 400 mm at 80 m (AP)\n Rounds: AP 31\n MGs: coaxial B.E.S.A. (optic), hull B.E.S.A.\n Notes: side skirts"}
; -- button hero, group h4 --
; [new] card "churchill_crocodile_hero(eng)" cost 5 lvl 1 | soldiers tankman x3, vet_tankman2 | vehicles churchill_crocodile | tags all hero 44 45 flamethrower | units/eng/vehicles_43-44.set:160 | copy of churchill_crocodile (with crew)
; carddesc v1 1538601c 2026-12-10
{"churchill_crocodile_hero(eng)" "Brings: Churchill Crocodile\n Flame tank, heavy armour | Crew 4 | Riders 4\n Gun: 75mm QF Mk.V | range 190 m | pen 69 mm at 190 m (AP)\n Rounds: AP 30, HE 54\n MGs: coaxial B.E.S.A. (optic)\n Flamer: Tank Flamethrower\n Notes: side skirts"}
; -- button hero, group h6 --
; [new] card "royal_artillery_hero(eng)" cost 3 lvl 1 | soldiers vehicle_supporter x4 | vehicles m3_eng, pdr25_vet | tags all hero artillery 40 41 42 43 44 45 | units/eng/vehicles_43-44.set:164
; carddesc v1 88876f74 2026-12-10
{"royal_artillery_hero(eng)" "Brings: QF 25-pdr [Veteran] towed by M5A1\n M5A1: Half-track, light armour, crew 2 | MGs: main .50 cal M2HB | tows guns, resupplies ammunition nearby | open top\n QF 25-pdr [Veteran]: Gun, crew 2 | 88mm OQF Mk. II, range 410 m, direct fire to 180 m, pen 66 mm at 180 m (AP) | AP 6, HE 12 | needs a tow"}
; -- button hero, group h9 --
; [new] card "veteran_m4a4_firefly_hero(eng)" cost 9 lvl 1 | soldiers vet_tankman x4, vet_tankman2 | vehicles m4a4_firefly_tulip | tags all hero 44 45 | units/eng/vehicles_43-44.set:166 | copy of m4a4_firefly_tulip (with crew)
; carddesc v1 4e1f6569 2026-12-10
{"veteran_m4a4_firefly_hero(eng)" "Brings: Sherman VC Firefly Tulip [Veteran]\n Tank, medium armour | Crew 5 | Riders 4\n Gun: 76mm Mk.IV | range 240 m | pen 199 mm at 240 m (APCR)\n Rounds: AP 45, APCR 4, HE 32\n MGs: coaxial .30 cal M1919 (optic)\n Rockets: 93mm Tulip rockets | HE 6\n Notes: side skirts"}
; -- button hero, group h5 --
; [new] card "m4a4_tulip_hero(eng)" cost 3.0 | units/eng/vehicles_43-44.set:140 | card commented out
{"m4a4_tulip_hero(eng)" "The M4A4 Tulip has rails on each side of the turret for two 3 inch rockets with 60 pound warheads. It can deal devastating damage and heavy casualties."}
; -- button hero, group h1 --
; [new] card "canadian_scout_sniper_hero(eng)" cost 1.0 | units/eng/vehicles_45.set:147 | card commented out
{"canadian_scout_sniper_hero(eng)" "The Saboteur is a British commando who specializes in infiltration and sabotage behind enemy lines. Move low and slow and use his extra stealth to eliminate key enemy assets."}
; [new] card "black_watch_hero(eng)" cost 1.0 | units/eng/vehicles_45.set:148 | card commented out
{"black_watch_hero(eng)" "The Canadian Black Watch is a veteran combat battalion, famous for the Battle of the Scheldt where it suffered horrendous losses. A fearsome addition to any Commonwealth army."}
; -- button hero, group h2 --
; [new] card "royal_commandos_hero(eng)" cost 3.0 | units/eng/vehicles_45.set:150 | card commented out
{"royal_commandos_hero(eng)" "The Royal Commandos are the Commonwealth's most experienced commandos, arriving in a half-track fast enough to spearhead an attack. Their mines stop the enemy retaking lost ground."}
; -- button hero, group h3 --
; [new] card "radio_operator_hero(eng)" cost 4.0 | units/eng/vehicles_45.set:151 | card commented out
{"radio_operator_hero(eng)" "The Radio Operator calls in precise artillery strikes with signal flares, answered at once by a trained observer in the rear. He is valuable, so keep him out of harm's way."}

# RobZ Realism 1.31.0 - blast damage on units: is it uniform?

Date:    2026-11-29
Scope:   units that receive blast: soldiers, tanks (light/medium/heavy), SPGs, halftracks and armoured
         cars, soft-skins, towed and emplaced guns, MG tripods, mortars, aircraft, trains, boats.
         Buildings and props: other agent.
Method:  read-only. Engine model from the AS64 source (C:\dev\as64\src). Roster by script over every
         vehicle def the game loads in mp (mod 1.31.0 over base AS2), through tools/armorsim/armordata.js.
         Break and kill distances computed from the fg_* layer tables. NOT RUN IN THE GAME.
Tags:    [V] read in a file   [I] inferred / computed   [T] needs a game run
Scratch: E:\arsenal-tmp\blast\units\ (keys.js roster.js agg.js summary.js calc.js safety.js, *.tsv, calc.txt)

Paths below: "mod" = E:\RobZ Realism\robz realism mod 1.31.0\resource, "src" = C:\dev\as64\src.


## 1. What I found in one screen

- The mod has ONE consistent ladder per family (tank light < medium < heavy; gun light < medium < heavy;
  car < btr), and 734 real units almost all sit on their family preset. No unit has no blast handling
  except aircraft and trains (no armour areas, engine default 2/3 thickness) [V].
- But the families do not line up with each other, and five things look wrong:
  1. fg_heavy (150 mm) has a gap 2-5.5 m: a 150 mm at value 12 breaks a BTR, a heavy gun or a light
     tank side at 1.45-1.9 m, a 105 mm at 2.55-2.65 m. Tier inversion [I].
  2. The script safety ladder (blast_safety.inc) is labelled one tier above the energies the shells
     produce: real 75 mm (3.2-4.0) reaches the "50mm" tier or nothing; 150 mm shells split across the
     ">14 155 direct hit" line (12, 14 miss; 15.3, 18 hit) [I].
  3. Armoured cars get no crew contusion: the handler is commented out (tank_armoredcar.inc:1447) [V].
  4. Player-controlled soldiers have a cliff near 330 HP: up to 300 HP they die to any HE in the
     normal radius, at 350 HP and up they survive every fragment ring and die only near the core.
     L6/L7 infantry, elite crews, charge troops and veterans of L5 hardy are past it [I][T].
  5. Light carriers and tankettes (Universal Carrier, Wanze, T20, Wasp, RSO...) use the thickness-
     scaled tank preset and break at E 2.4, halftracks and armoured cars use the fixed btr preset
     (E 4) - the light vehicle class is split in two [V].
- Within families: about 20 towed guns and MGs sit in a class that does not match their calibre peers
  (outlier table, section 5) [I].
- Heavy tank side 80 mm cannot take a blast wound from any shell up to 203 mm; medium tank front 80 mm
  only at contact from 203 mm. Probably intended [I].


## 2. Receiving model (engine)

| Step | What happens | Where | Tag |
|---|---|---|---|
| Layer energy | E(d) = E for d < r0, linear to 0 at r1 | src game/damage/edamageblastwave.cpp:262-270 | [V] |
| Armour sees | 5 x E (g_energyperblastwave = 5) | src game/damage/edamage.cpp:17,24,47-62 | [V] |
| Threshold | value if set, else koef x thickness, else thickness / penetration, else 2/3 thickness | src eGameEntityArmor.cpp:211-240 | [V] |
| Durability | value x armorFactor, else koef x thickness, else thickness x material blast (1) | src eGameEntityArmor.cpp:242-268 | [V] |
| Wound | 5E / durability, only if 5E >= threshold | src eGameEntityArmor.cpp:171-190,199-205 | [V] |
| Accumulates | AddWound and break_armor run per layer; wounds sum over layers | src edamageblastwave.cpp:300-357 | [V] |
| Shadowing | unbroken volume absorbs all behind it; broken passes (1 - integrity/damage) | src edamageblastwave.cpp:174-195 | [V] |
| Scripts | blast_hit on first volume of each entity per layer; blast once per part | src edamageblastwave.cpp:300-357 | [V] |
| Difficulty | armorFactor only for non-humans and only on a durability value, not a koef | src eGameEntityArmor.cpp:58-69 | [V] |
| Able flags | blast on by default; internal Godny volumes `able clear {bullet}{blast}` | src eGameEntityVolume.cpp:70-73 | [V] |

Soldiers:

| Step | What happens | Where | Tag |
|---|---|---|---|
| AI soldier HP loss | 200 x E per layer | src eIA_Actor.cpp:693-705 | [V] |
| Player soldier HP loss | 125 x table(E): .2->.08 .5->.15 1->.2 3->.3 10->.5 100->.7 | src eIA_Actor.cpp:693-705, edamage.cpp:137-149, eActor.cpp:155 | [V] |
| Stance / cover | distance x 1.15 squat, 1.25 crawl, 1.5 cover, 1.75 crawl prepared, 2.0 cover prepared | src edamageblastwave.cpp:368-390, difficulty_generic.inc:17-21 | [V] |
| Thrown | ABLE_BLAST off while the body flies | src eHumanSimulator.cpp:270-325 | [V] |
| Mod script per layer | 10% bleed; flat 300/250/200 HP at E > .99/.79/.59; gib E > 3.5; health_damage_blast {0.5 0.5}{2 1}{10 3}{24 6} | mod set/interaction_entity/human.inc:712-753 | [V] |
| Body armour | pierceAbsorb only, nothing against blast | mod properties/human.ext:39-48 | [V] |
| Base health | 100 HP | mod properties/human.ext:5-8 | [V] |

Crew in vehicles:

| Item | Effect | Where | Tag |
|---|---|---|---|
| Tank contusion | E > 8: 6 s, > 6: 5 s, > 4: 1 s; tracks, rollers, wheels skipped | mod set/interaction_entity/tank.inc:1273-1400; tank_light.inc:1598, tank_medium.inc:1569, tank_heavy.inc:1598 | [V] |
| Armoured car contusion | commented out `{##on blast` | mod tank/tank_armoredcar.inc:1447 | [V] |
| Gun crew | E >= 5 throws crew off; >= 1.2 impulse; body/turret break = explosion | mod cannon.inc:204-250 | [V] |
| Soft-skin | blast_hit E > 2 = blast_body (explosion); E > 0.5 breaks body; wheel E > 3 torn, > 1.5 broken | mod car.inc:66-110,170-177,338-350 | [V] |
| Armoured car script | E >= 8 / >= 5 destroy, >= 4 50%, >= 1 impulse | mod tank.inc:1788-1862 | [V] |
| Armour fatigue | cumulative_damage_blast_to_armor = "Knocked Out From Armor Fatigue" | mod tank.inc:20-62 | [V] |


## 3. The class system (receiving presets)

Units: thr = threshold, dur = durability, k = koef x thickness, v = fixed value. Armour units; a
layer wounds when 5E >= thr.

Tanks (mod properties/tank_unarmed.ext, armor_tank 586-670, armor_tank_advanced 684+):

| Class macro | Line | Body/engine thr / dur | Track thr / dur | Engine mm | Gun thr / dur | Turret |
|---|---|---|---|---|---|---|
| armor_light | 888-889 | k1 / k1 | v15 / k2.5 x 6 | 12 | v15 / k3 x 15 | k0.8 / material (= thickness) |
| armor_medium | 927-928 | k1.1 / k1.5 | v18 / k2.5 x 6 | 25 | v15 / k3 x 35 | k0.8 / material |
| armor_heavy | 988-989 | k1.5 / k2 | v20 / k2.5 x 6 | 40 | v15 / k3 x 45 | k0.8 / material |
| armor_spa_light | 1046 | k1.1 / k1.5 | v15 / v20 | 20 | - | - |
| armor_spa_medium | 1135-1136 | k1.5 / k5 (t8, b16) | - | - | - | unused, 0 calls |
| armor_spa_heavy | 1156 | k1.2 / k2 | v15 / v25 | 30 (k0.8 / k2) | v15 / 45 | - |
| transmission | 340 | v10000 | | | | never wounded by blast |
| shield | 447 | v10 / k1.5 | | | | |
| mantlet | 531 | default 2/3 t / material | | | | |

Other families:

| Family | Macro | Where | Body thr / dur | Other parts |
|---|---|---|---|---|
| Halftrack, armoured car | armor_btr (light and medium identical for blast) | mod properties/armoredcar.ext:144-247 | v6 / v20 (body, turret, engine) | wheel v10/v10, gun v15/k2, track default |
| Truck, car | armor_car (light and medium identical) | mod properties/car.ext:124-260 | v5 / v10 | cabin v1/v10, wheel v10/v10, shields v8/v17 |
| Truck v2 | armor_car_v2 | mod properties/car1.ext:136 | body dur commented out -> material | |
| Towed gun | armor_cannon mortar / light / medium / heavy | mod properties/cannon_armor.ext:21-75 | v3/v8, v3/v10, v6/v15, v7/v20 | gun 0.8 x body; shield 2/3 s / 21 |
| Motorbike | | mod properties/moto.ext:74 | v4 / v4 | |
| Boat | | mod properties/marine.ext:48 | default / material | |
| Aircraft | armor_airborne mostly commented out | mod properties/airborne_mp.ext:266,392 | no areas: body 5 mm -> E .67 start, 1.0 break; cabine E .02 | |
| Train | | | no areas: body 8-20 mm -> E 1.07-2.67 start | |

Soldiers: health ladder, mod set/breed/breed_soldier.inc:14-22,42-138,680-845; veterancy +10..+50%
mod set/ability/veterancy.set:1-52 [V].

| Breed | Line / hardy HP |
|---|---|
| Infantry L1 | 100 / 150 |
| Infantry L2-L4 | 150 / 200 |
| Infantry L5 | 200 / 300 |
| Infantry L6 | 350 / 400 |
| Infantry L7 | 400 / 450 |
| Crew, support | 150 / 200 normal; 200 / 300 vet; 400 / 450 elite |
| Charge troops | 300 / 350 / 350 / 350 / 450 / 550 / 600 |

Breed counts in mp: _1 23, _2 67, _3 190, _4 196, _5 269 (126 hardy), _6 158, _7 153, charge 9.

Ladder the author meant: blast_safety.inc (mod set/interaction_entity/tank/safeties, 3085 lines)
labels energy tiers 4 "50mm", 5 "75", 7.5 "85", 8.5 "122", 14 "155 direct hit", 24 "203 direct hit".
Points add to a counter; KO = armour fatigue knock-out [V]:

| Branch | E > 4 | E > 5 | E > 7.5 | E > 8.5 | E > 14 | E > 24 |
|---|---|---|---|---|---|---|
| Body front | ac +3, l +1 | ac +6, l +4, m +2, h +1 | ac KO, l +9, m +4, h +1 | ac/l KO, m +5, h +3 | m +6, h +4 | m KO, h +6 |
| Body rear / top | | m +4 | l KO, m +6 | m +8 | m KO, h +6 | h KO |
| Body sides | | | | | m +10, h +5 | h +10 |

Turret and engine branches mirror the body. Reading: 75 mm hurts armoured cars and light tanks,
122 mm KOs light vehicles, 155 mm KOs mediums from above or behind, 203 mm KOs heavies [I].

Senders (for section 6): mod shell/.presets:121-251, mod robz/weapon.inc:33. Tiers from the filler
audit: fg_minimum_low 37-57 mm (value 1.8-2.4), fg_minimum 75-76, fg 85-90, fg_medium 105-128,
fg_heavy 150, fg_maximum 203+ [V].


## 4. Roster counts

2083 vehicle defs in mp (1360 from the mod, 723 from the base game), 734 real units after wrecks
(x/, xx/) are dropped. 0 read errors [V].

| Folder | Body blast class | Units |
|---|---|---|
| tank_light | k1/k1 (armor_light) | 41 |
| tank_light | k1.1/k1.5 (armor_medium or armor_spa_light) | 23 |
| tank_medium | k1.1/k1.5 | 139 |
| tank_medium | k1.2/k2 (armor_spa_heavy) | 16 |
| tank_medium | k1.5/k2 (Panthers, Jumbos armor_heavy_advanced; Churchill mk4 armor_heavy) | 12 |
| tank_medium | k1/k1 (m149, m9053 armor_light) | 4 |
| tank_heavy | k1.5/k2 | 48 |
| tank_heavy | k1.2/k2 (Elefant, Ho-Ri, ISU-122/152, Jagdtiger, SU-152, Sturmtiger) | 12 |
| btr | v6/v20 armor_btr | 75 |
| btr | k1.1/k1.5 tank medium preset | 8 |
| btr | k1.2/k2 (ha-to), car class (zgkw303f) | 2 |
| car | v5/v10 armor_car | 66 |
| car | armor_btr (sdkfz251 variants, sdkfz8) | 8 |
| car | moto v4/v4 | 7 |
| car | v5 / material (fiat35_eng); tank light t3 (k50_tractor) | 2 |
| cannon | light v3/v10 / medium v6/v15 / heavy v7/v20 / mortar v3/v8 | 39 / 79 / 37 / 9 |
| cannon | k1.1/k1.5 (203b4, 280br5); k1.5/k2 (karlthor); none (pz_turret) | 4 |
| mg_tripods | light; none (zb53, besa) | 20; 2 |
| mortars | v3/v8 | 17 |
| ammo_box | light | 18 |
| airborne / train | no armour areas | 11 / 13 |
| marine | default / material | 16 |


## 5. Outlier table

| Unit | Component | What it has | Class peers have | file:line | Tag |
|---|---|---|---|---|---|
| 37mm_bofors, pak36, m3cannon, pak47 | body | gun light v3/v10 | 37mm_flak_36, qf2: medium v6/v15 | mod properties/cannon_armor.ext:64 vs :69 | [I] |
| oerlikon_fix, 20mm_breda_1935 | body | light | 2cm_flak38, oerlikon: medium | cannon_armor.ext:64 vs :69 | [I] |
| m8_howitzer (75 mm pack) | body | light | leig18, skoda 75, type41: medium | cannon_armor.ext:64 vs :69 | [I] |
| type4_75mm, vickers | body | heavy v7/v20 | 75 mm guns: medium | cannon_armor.ext:74 | [I] |
| dshk_stan, dshk_zenit, maxson | body | medium | M2HB tripod: light | cannon_armor.ext:69 vs :64 | [I] |
| nebelwerfer42, land_mattress | body | light | nebelwerfer41, raketenwerfer: medium | cannon_armor.ext:64 vs :69 | [I] |
| brixia45 (45 mm mortar) | body | medium | mortars: v3/v8 | cannon_armor.ext:69 vs :59 | [I] |
| zb53, besa tripods, pz_turret | all | no armour area | tripods: light | (unit defs) | [V] |
| Universal Carrier (+ptrs), wanze, steyr_rso, t20, t20_fin, wasp, gun_carrier_3_inch | body | tank medium k1.1/k1.5 (breaks E 2.4 at 7-10 mm) | halftracks armor_btr v6/v20 (E 4) | tank_unarmed.ext:927 vs armoredcar.ext:184 | [V] |
| ha-to | body | spa_heavy k1.2/k2 | btr folder: armor_btr | tank_unarmed.ext:1156 | [V] |
| zgkw303f | body | car v5/v10 | btr folder: armor_btr | car.ext:126 | [V] |
| m149, m9053 | body | armor_light k1/k1 | tank_medium folder: k1.1/k1.5 | tank_unarmed.ext:888 | [V] |
| Wespe, Marder | body | spa_light k1.1/k1.5 | Nashorn, Hummel, M7, M12: spa_heavy k1.2/k2 | tank_unarmed.ext:1046 vs :1156 | [V] |
| fiat35_eng | body | v5 / material | trucks v5/v10 | car.ext:126 | [V] |
| k50_tractor | body | tank light t3 | trucks: armor_car | tank_unarmed.ext:888 | [V] |


## 6. Cross-check per tier (one shell, standing distance from burst to part face)

Distance in m at which one shell still breaks the part; "no" = never; "wN" = only wound N at contact.
Shell value in brackets (mod shell/.presets). [I], computed by calc.js.

| Receiver (thr/dur) | 37 (1.8) | 75 (3.5) | 88 (5.8) | 105 (6.5) | 150 (12) | 150 (18) | 203 (24.1) |
|---|---|---|---|---|---|---|---|
| car cabin (1/10) | 0.10 | 0.15 | 1.85 | 2.90 | 5.85 | 5.90 | 11.80 |
| car body (5/10) | 0.10 | 0.15 | 1.85 | 2.85 | 5.75 | 5.85 | 11.60 |
| btr body (6/20) | w.36 | 0.10 | 1.60 | 2.65 | 1.75 | 5.65 | 10.90 |
| gun light (3/10) | 0.10 | 0.15 | 1.85 | 2.90 | 5.85 | 5.90 | 11.75 |
| gun medium (6/15) | w.48 | 0.15 | 1.70 | 2.75 | 5.65 | 5.75 | 11.35 |
| gun heavy (7/20) | w.36 | 0.10 | 0.45 | 2.65 | 1.75 | 5.65 | 10.90 |
| gun shield (2.7/21) | w.58 | 0.10 | 1.55 | 2.60 | 1.90 | 5.60 | 10.80 |
| light tank side 15 / track | no | 0.10 | 1.55 | 2.55 | 1.45 | 5.55 | 10.70 |
| light tank front 30 | no | no | 0.40 | 0.80 | 0.95 | 1.30 | 9.35 |
| medium tank side 30 | no | no | w.74 | w.83 | 0.50 | 0.95 | 8.05 |
| medium tank top 22 | no | no | 0.40 | 0.80 | 0.85 | 1.25 | 9.10 |
| medium tank front 80 | no | no | no | no | no | no | w.98 |
| medium tank track | no | w.89 | 0.40 | 0.90 | 1.20 | 1.55 | 10.0 |
| Nashorn side 20 | no | no | w.83 | w.93 | 0.65 | 1.10 | 8.45 |
| heavy tank side 80 | no | no | no | no | no | no | no |
| heavy tank top 25 | no | no | no | no | 0.30 | 0.85 | 7.60 |
| turret side 30 | no | no | 0.40 | 0.80 | 0.95 | 1.30 | 9.35 |
| turret side 80 | no | no | no | no | no | 0.20 | 0.80 |
| tank gun medium (15/105) | no | w.19 | w.49 | w.53 | w.56 | 0.05 | 1.40 |

Soldier kill distance, standing, m (prone x 1.25 cuts about 20%) [I]:

| Soldier | 37 | 75 | 88 | 105 | 150 (12) | 150 (18) | 203 |
|---|---|---|---|---|---|---|---|
| AI 100 HP | 3.70 | 6.50 | 8.25 | 11.4 | 16.85 | 22.8 | 25.3 |
| AI 150-300 HP (all the same) | 3.25 | 5.95 | 7.55 | 10.8 | 16.0 | 21.65 | 24.2 |
| AI 450 HP | 2.55 | 5.10 | 6.45 | 9.85 | 14.6 | 19.75 | 22.4 |
| AI 550 HP | 0.15 | 4.35 | 5.55 | 9.10 | 13.45 | 18.2 | 20.95 |
| AI 600 HP | 0.15 | 0.15 | 1.95 | 8.35 | 12.35 | 16.7 | 19.45 |
| Player 100-200 HP | 3.25 | 5.95 | 7.55 | 10.8 | 16.0 | 21.65 | 24.2 |
| Player 300 HP | 2.30 | 4.80 | 6.15 | 9.60 | 14.2 | 19.2 | 21.85 |
| Player 350-600 HP | 0.15 | 0.15 | 1.90 | 2.90 | 5.90 | 5.90 | 11.85 |

Results that look wrong: the 150 mm @ 12 column is below 105 mm for btr, heavy gun, shield and light
tank side; the player 350+ row drops from 10-24 m to 2-12 m in one HP step; a medium tank side
(30 mm) is never broken by 88 or 105 mm while a 22 mm top and a 30 mm light tank front are (k1.1 vs
k1, plus top thinner).


## 7. Faults (each with a one-line fix, nothing changed)

| # | What | Where | Why wrong | Fix suggestion | Tag |
|---|---|---|---|---|---|
| F1 | fg_heavy anti-apc ring 0.2v at 5.5-6 m is below the fixed 3.6 ring of fg/fg_medium for v < 18, nothing between 2 and 5.5 m | mod shell/.presets:196-221 | 150 mm @ 12 breaks btr / heavy gun / light tank side at 1.45-1.9 m, 105 mm at 2.55-2.65 m | add a 3.6 layer at 3-3.5 m to fg_heavy (or make the ring max(3.6, 0.2v)) | [I] |
| F2 | Safety ladder labels one tier above real shell energies; 150 mm split at the strict ">14" | mod set/interaction_entity/tank/safeties/blast_safety.inc (min_energy lines) | 75 mm (3.2-4.0) gets "50mm" points or none; 150 mm v12/14 miss "155 direct hit", v15.3/18 reach it | lower each min_energy to the real tier value (75 -> 3.2, 150 -> 11.5) or raise shell values to the labels | [I] |
| F3 | Armoured car contusion commented out | mod set/interaction_entity/tank/tank_armoredcar.inc:1447 | armoured car crews never stunned, all tank classes are | uncomment `{on blast` with the 3 / 0.5 and 2 / 0.3 tiers it already holds, or note it as intended | [V] |
| F4 | Player soldier blast cliff near 330 HP | src eIA_Actor.cpp:693-705 + mod human.inc:718-724 + breed_soldier.inc | L6/L7, elite crews, charge troops, veteran L5 hardy survive every fragment ring when player-controlled | scale the flat 300/250/200 by max health, or cap breed health for blast at 300 | [I][T] |
| F5 | Light carriers / tankettes on the tank medium preset, halftracks on armor_btr | mod tank_unarmed.ext:927 vs armoredcar.ext:184 (section 5 rows) | a 7-10 mm carrier breaks at E 2.4, a 251 halftrack at E 4: same real class, two systems | move the 8 btr-folder carriers to armor_btr (or a light btr with v4/v15) | [V] |
| F6 | Towed gun and MG classes mismatch calibre peers | mod properties/cannon_armor.ext:59-74 (section 5) | 37 mm and 20 mm guns split light / medium; 75 mm in light, medium and heavy | set class by calibre: <= 37 light, 40-76 medium, >= 85 heavy | [I] |


## 8. Design questions (one line each)

- Turret thr k0.8 / dur = thickness for every class: the turret is weaker than the body on medium and heavy tanks. Intended?
- Contusion tiers (E 4 / 6 / 8) are the same for light, medium and heavy tanks. Intended?
- armor_light vs armor_medium for cars and btr changes nothing for blast (only commented lines differ). Intended?
- Open SPGs split: Wespe, Marder spa_light; Nashorn, Hummel, M7, M12 spa_heavy. Intended?
- armor_spa_heavy body thr 1.2 is below heavy tanks (1.5), and its engine thr 0.8 is below its body. Intended?
- Heavy side 80 mm cannot be blast-wounded by any shell up to 203 mm. Intended?
- Aircraft and trains have no armour areas (engine default, cabine breaks at E 0.02). Intended?
- Soft-skin destruction is script based (car blast_hit E > 2 explodes) and ignores armour. Intended?
- For AI soldiers 150-300 HP die at the same distances (flat steps dominate). Intended?
- armor_spa_medium (dur k5) is defined but unused; armor_car_v2 body durability commented out. Leftovers?


## 9. Fine

- Each family ladder is monotone: tank light < medium < heavy, gun mortar < light < medium < heavy,
  car < btr [V].
- 734 real units: almost every unit sits on its family preset; inline blast overrides are rare [V].
- Tracks and wheels: same presets per class, tracks break later on heavier classes [V].
- Contusion handler identical in tank_light / medium / heavy [V].
- Body armour on soldiers does not touch blast, as stated by pierceAbsorb only [V].
- Stance and cover factors apply to every soldier the same way [V].


## 10. Not verified

- Whether vehicle crews on visible seats (open SPGs, towed guns, trucks) are separate blast targets [T].
- Gun crews as infantry: shield shadowing of the crew [T].
- tank_addon.ext:552-745 alternative armor_tank / armor_spa calls: which units use them.
- units.tsv inline_blast column: per-unit inline overrides not reviewed one by one.
- vol_plate_hit / vol_body_plate_no_obstacle_blast (mod robz/volumes.inc:14,150) usage counts.
- Layer order on the blasted_* safety tags; nothing was run in the game.

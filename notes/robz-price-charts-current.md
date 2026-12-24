# RobZ Realism 1.31.0: price charts, MP and CP (live)

Date: 2026-12-10. Read-only chart job (wave28 PRICE); nothing in the mod was changed.
Not updated since: on 2026-12-23 the 107 to 150 mm mortars, the rocket launchers with more than 10 rockets and the
halftrack add-on (58 -> 116) went up. New numbers: BALANCE.md 0zzzzzzzzzC; since
2026-12-24 the 8 cm Raketen-Vielfachwerfer 813 MP, 21 CP: 0zzzzzzzzz5.
Read from: E:\RobZ Realism\robz realism mod 1.31.0\resource\set\multiplayer\units\
  price_model.inc (the model), the year lists units_41 / 42 / 43 / 44-45 / 45.set, every card file in the army
  folders, soldiers.set (soldier CP), vehicles_x.set (CP / score overlays), set\multiplayer\games\presets_*.inc.
Names: the mod .lng texts (desc/squad, desc/entity), else the card id.
How the numbers were read: each year list was expanded with its macros (tools/lib/sdlx), same-name cards merged
the way the engine does (later field wins, tags add up), card CP summed over the card content like
mp_unit.cpp LoadUnits 192-247. Scripts: E:\arsenal-tmp\wave28\PRICE\ (extract.js, gen.js, out.js).
Tags: [V] read from the files; buy panel values in a running game are [T] (not run in game).
Phone page with filters: robz-price-charts-current.html (same numbers).

Columns of the card tables:
  MP    = cost(N), manpower the card takes (hero cards: hero points, "sp")
  CP    = command points the card takes = sum over its content (see section 3); "41:0 44-45:25" = differs by year list
  cd    = cooldown in seconds after a buy (charge; year presets use charge factor 1)
  1st   = seconds before the first buy after the game starts = cd x (1 - head start fore); 0 = ready at start
  rk    = rank needed (level)
  years = year presets that show the card: 41 42 43 44 45; 44-45 = both 1944 and 1945; +m = also the mixed
          1944-45 preset; m = only the mixed preset; "-" = in a year list but no year preset shows it
  *     = the game loads a value other than the card line (a same-name card or a vehicles_x.set overlay wins,
          section 7)

## 1. How a price is made

    soldier MP = weapon table MP at the soldier's effective level + add-on (panzerfaust) + kit + throwables
    squad      = sum of soldier MP x count + transport add-on                (mult 1)
    single     = one soldier x single buy mult (AT 2, sniper / flame / AT rifle 1.5, elite L6+ 1.3, other 1.15)
    card cost  = round((members + add-on) x mult x modifier); sequence buy k = round(buy 1 x percent k / 100)
    hand priced specialists, vehicles and guns: the price is set by hand on the card (rules in section 2.9)
    CP         = soldier CP from the CP tables (soldiers.set level rows) summed over the card content; vehicles and
                 guns: their own points() plus their crew

## 2. Price model tables (price_model.inc, live 2026-12-10)

### 2.1 Settings

| term            | value                                                                            |
|-----------------|----------------------------------------------------------------------------------|
| rounding        | mp 0.01, cp 0.01, cost 1                                                         |
| veterancy       | apply_skill_bonus 1, max_skill 10, stat_bonus 1                                  |
| skill_from_item | 1                                                                                |
| cw_factor       | 1                                                                                |
| main_priority   | radio > snipers > flame > at_rifles > at > mg > light_mortar > rifle_grenades >  |
|                 | auto_rifle > carbines > smg > rifles > pistol                                    |
| class_mp_factor | jap_snipers: jap snipers x 0.8                                                   |
| throwables      | MP 0.05 and CP 0.01 per tier per throwable                                       |
| stat weights    | all 0 (9 stats): not priced                                                      |

### 2.2 Weapon tables: MP per soldier by effective level (-1 = no value; the level falls back)

| group tier                |  L1 |   L2 |   L3 |   L4 |   L5 |   L6 |   L7 |   L8 |   L9 |  L10 |
|---------------------------|----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|
| snipers medium            |  30 |   30 |   35 |   45 |   50 | 52.5 |   55 | 57.5 |   60 | 62.5 |
| snipers medium, jap x 0.8 |  24 |   24 |   28 |   36 |   40 |   42 |   44 |   46 |   48 |   50 |
| flame medium              |  40 |   41 |   42 |   43 |   44 |   45 |   46 |   47 |   48 |   49 |
| at_rifles low             |  24 |   27 |   30 |   33 |   36 |   39 |   42 |   45 |   48 |   51 |
| at_rifles medium          |  35 |   40 |   45 |   50 |   55 |   60 |   65 |   70 |   75 |   80 |
| at_rifles high            |  40 |   45 |   55 |   60 |   70 |   75 |   80 |   85 |   90 |   95 |
| at low                    |  14 |   17 |   20 |   23 | 25.5 |   28 | 30.5 |   33 | 35.5 |   38 |
| at medium                 |  20 |   25 |   30 |   35 | 37.5 |   40 | 42.5 |   45 | 47.5 |   50 |
| at high                   |  35 |   40 |   45 |   50 | 52.5 |   55 | 57.5 |   60 | 62.5 |   65 |
| mg low                    |  15 |   20 |   30 |   35 |   40 | 42.5 |   45 | 47.5 |   50 | 52.5 |
| mg medium                 |  20 |   25 |   35 |   45 |   50 | 52.5 |   55 | 57.5 |   60 | 62.5 |
| mg high                   |  25 |   35 |   40 |   55 |   60 | 62.5 |   65 | 67.5 |   70 | 72.5 |
| light_mortar medium       |  34 |   34 |   40 |   43 |   46 |   49 |   51 |   54 |   57 |   60 |
| light_mortar smoke_only   |  17 |   17 |   20 |   22 |   23 |   25 |   25 |   25 |   25 |   25 |
| rifle_grenades medium     |  10 |   10 |   20 |   25 |   30 |   35 |   40 |   45 |   50 |   55 |
| rifle_grenades low_jap    |  -1 |   -1 |   10 |   15 |   20 |   25 |   30 |   -1 |   -1 |   -1 |
| rifle_grenades high       |  10 |   10 |   20 |   25 |   30 |   35 |   40 |   45 |   50 |   55 |
| auto_rifle medium         |  -1 |   -1 |   20 |   24 |   28 |   32 |   36 |   40 |   44 |   48 |
| auto_rifle high           |  -1 |   -1 |   23 |   27 |   31 |   35 | 39.5 | 43.5 | 47.5 | 51.5 |
| carbines low              |  10 |   10 |   12 |   14 |   16 |   18 |   20 |   22 |   24 |   26 |
| carbines medium           |  11 |   11 |   14 |   16 |   18 |   20 |   22 |   24 |   26 |   28 |
| carbines high             |  12 |   12 |   16 |   18 |   20 |   22 |   24 |   26 |   28 |   30 |
| smg low                   |   7 |    8 |   11 |   11 |   12 |   13 |   14 |   15 |   16 |   17 |
| smg medium                |   7 |    9 |   12 |   12 |   14 |   16 |   18 |   20 |   22 |   24 |
| smg high                  |   7 |   10 |   13 |   13 |   15 |   17 |   19 |   21 |   23 |   25 |
| rifles low                |   7 |    8 |    9 |    9 |   10 |   11 |   12 |   13 |   14 |   15 |
| rifles medium             | 8.5 |   10 |   11 |   11 | 12.5 | 13.5 |   15 |   16 | 17.5 | 18.5 |
| rifles high               |  10 | 11.5 |   13 |   13 | 14.5 |   16 | 17.5 |   19 | 20.5 |   22 |
| rifles high_fast          |  12 |   14 | 15.5 | 15.5 | 17.5 |   19 |   21 | 22.5 | 24.5 |   26 |
| rifles vet                |  -1 |   -1 |   -1 |   -1 |   11 |   12 |   13 |   14 |   15 |   16 |
| pistol flat               |   0 |    0 |    0 |    0 |    0 |    0 |    0 |    0 |    0 |    0 |

### 2.3 Weapon tables: CP per soldier by effective level

| group tier              |   L1 |   L2 |   L3 |   L4 |   L5 |   L6 |   L7 |   L8 |   L9 |  L10 |
|-------------------------|-----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|
| snipers medium          | 0.58 |  0.7 | 1.11 | 1.56 | 2.05 | 2.77 | 3.34 | 3.93 | 4.55 | 5.19 |
| flame medium            | 1.44 | 1.44 | 1.44 | 1.44 | 1.44 | 1.93 | 2.44 | 2.97 | 3.52 | 4.09 |
| at_rifles low           |  0.4 |  0.4 | 0.58 | 0.97 | 1.44 | 1.93 | 2.44 | 2.97 | 3.52 | 4.09 |
| at_rifles medium        |  0.4 |  0.4 | 0.58 | 0.97 | 1.44 | 1.93 | 2.44 | 2.97 | 3.52 | 4.09 |
| at_rifles high          |  0.4 |  0.4 | 0.58 | 0.97 | 1.44 | 1.93 | 2.44 | 2.97 | 3.52 | 4.09 |
| at low                  |  0.4 |  0.4 |  0.6 | 0.97 | 1.34 | 1.73 | 2.14 | 2.55 | 2.97 |  3.4 |
| at medium               |  0.4 |  0.4 |  0.6 | 0.97 | 1.34 | 1.73 | 2.14 | 2.55 | 2.97 |  3.4 |
| at high                 |  0.4 |  0.4 | 0.68 | 1.09 | 1.54 |    2 | 2.49 | 2.99 | 3.51 | 4.04 |
| mg low                  | 0.58 |  0.7 | 1.11 | 1.56 | 2.05 | 2.56 | 3.09 | 3.64 | 4.22 | 4.81 |
| mg medium               | 0.58 | 0.82 | 1.24 | 1.72 | 2.23 | 2.77 | 3.34 | 3.93 | 4.55 | 5.19 |
| mg high                 | 0.58 | 0.87 | 1.32 | 1.81 | 2.34 | 2.91 | 3.51 | 4.14 |  4.8 | 5.47 |
| light_mortar medium     |  0.4 |  0.4 | 0.58 | 0.97 | 1.44 | 1.93 | 2.44 | 2.97 | 3.52 | 4.09 |
| light_mortar smoke_only |  0.4 |  0.4 |  0.6 | 0.97 | 1.34 | 1.73 | 2.14 | 2.55 | 2.97 |  3.4 |
| rifle_grenades medium   |  0.4 |  0.4 | 0.58 | 0.97 | 1.44 | 1.93 | 2.44 | 2.97 | 3.52 | 4.09 |
| rifle_grenades low_jap  |   -1 |   -1 | 0.58 | 0.97 | 1.44 | 1.93 | 2.44 | 2.97 | 3.52 | 4.09 |
| rifle_grenades high     |  0.4 |  0.4 | 0.58 | 0.97 | 1.44 | 1.93 | 2.44 | 2.97 | 3.52 | 4.09 |
| auto_rifle medium       | 0.58 |  0.7 | 1.11 | 1.56 | 2.05 | 2.56 | 3.09 | 3.64 | 4.22 | 4.81 |
| auto_rifle high         | 0.84 | 1.22 | 1.81 | 2.23 | 2.73 | 3.28 | 3.83 | 4.43 | 5.07 | 5.73 |
| carbines low            |  0.4 |  0.4 | 0.68 | 1.09 | 1.54 |    2 | 2.49 | 2.99 | 3.51 | 4.04 |
| carbines medium         |  0.4 |  0.4 | 0.68 | 1.09 | 1.54 |    2 | 2.49 | 2.99 | 3.51 | 4.04 |
| carbines high           | 0.58 |  0.7 | 1.11 | 1.56 | 2.05 | 2.56 | 3.09 | 3.64 | 4.22 | 4.81 |
| smg low                 |  0.4 |  0.4 | 0.58 | 0.97 | 1.44 | 1.93 | 2.44 | 2.97 | 3.52 | 4.09 |
| smg medium              |  0.4 |  0.4 | 0.58 | 0.97 | 1.44 | 1.93 | 2.44 | 2.97 | 3.52 | 4.09 |
| smg high                |  0.4 |  0.4 | 0.58 | 0.97 | 1.44 | 1.93 | 2.44 | 2.97 | 3.52 | 4.09 |
| rifles low              |  0.4 |  0.4 |  0.6 | 0.97 | 1.34 | 1.73 | 2.14 | 2.55 | 2.97 |  3.4 |
| rifles medium           |  0.4 |  0.4 |  0.6 | 0.97 | 1.34 | 1.73 | 2.14 | 2.55 | 2.97 |  3.4 |
| rifles high             |  0.4 |  0.4 | 0.68 | 1.09 | 1.54 |    2 | 2.49 | 2.99 | 3.51 | 4.04 |
| rifles high_fast        |  0.4 |  0.4 | 0.68 | 1.09 | 1.54 |    2 | 2.49 | 2.99 | 3.51 | 4.04 |
| rifles vet              |   -1 |   -1 |   -1 |   -1 | 1.54 |    2 | 2.49 | 2.99 | 3.51 | 4.04 |
| pistol flat             |    0 |    0 |    0 |    0 |    0 |    0 |    0 |    0 |    0 |    0 |

No item sits in an "undetermined" tier.

### 2.4 Add-on weapon (per panzerfaust carried, on top of the main weapon)

| tier       |   L1 |   L2 |   L3 |   L4 |   L5 |   L6 |   L7 |   L8 |   L9 |  L10 |
|------------|-----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|
| pzf low    | 0.75 |  1.5 | 1.75 |    2 |    2 |    2 |    2 |    2 |    2 |    2 |
| pzf medium |    1 | 1.75 |    2 | 2.25 |  2.5 |  2.5 |  2.5 |  2.5 |  2.5 |  2.5 |
| pzf high   | 1.25 | 2.25 | 2.75 | 3.25 | 3.75 | 3.75 | 3.75 | 3.75 | 3.75 | 3.75 |

Add-on CP rows exist in the model but the calculator never adds them to the soldier CP.

### 2.5 Radios (sole rule: the call-in item alone sets the price)

| tier |  MP | CP | items                                  |
|------|----:|---:|----------------------------------------|
| 60   |  20 |  5 | mortar_60_flaregun                     |
| 81   | 200 |  5 | airstrike_rp3_flaregun mortar_flaergun |
| 105  | 450 |  5 | artillery_105_flaregun                 |
| 155  | 550 |  5 | artillery_155_flaregun                 |
| 240  | 700 |  5 | artillery_240_flaregun                 |

Breed override: usa/devil_brigade_radio -> tier 60.

### 2.6 Kit

| group          | MP per item | items |
|----------------|------------:|------:|
| shovel / spade |         2.5 |     4 |

Every other kit group: 0 MP (44 groups: grenades, mines, charges, ammo, medkits, helmets and so on).
Throwables: MP 0.05 and CP 0.01 per tier per throwable.

### 2.7 Fixed-price breeds (specials)

| id                 |   MP |   CP |   CW | card MP | breeds |
|--------------------|-----:|-----:|-----:|--------:|-------:|
| officer_1000       | 1000 |  -10 |  100 |       0 |     15 |
| officer_1500       | 1500 |  -15 |  100 |    1500 |      1 |
| officer_1500_cw150 | 1500 |  -15 |  150 |    1500 |      1 |
| kamikaze_6         |    6 | 0.25 | 0.25 |       6 |      1 |
| lunge_mine_6       |    6 | 0.25 | 0.25 |       6 |      2 |

### 2.8 Fixed CP of support breeds (first match wins; "single" = a breed name ending _single)

| label                 | match                   | single | in a card |
|-----------------------|-------------------------|-------:|----------:|
| elite vehicle support | elite_vehicle_supporter |    0.5 |         0 |
| elite tankcommander   | elite_tank_?commander   |      2 |         0 |
| vet tankcommander     | vet_tank_?commander     |      2 |         0 |
| vehicle support       | (^|_)vehicle_supporter  |    0.2 |         0 |
| elite tankman         | elite_tankman           |    0.5 |         0 |
| tankcommander         | tank_?commander         |      2 |         0 |
| vet tankman           | vet_tankman             |    0.5 |         0 |
| tankman               | tankman                 |    0.5 |         0 |
| miner                 | (^|_)(ap_|at_)?miner    |    0.5 |         0 |
| radio                 | radio                   |      5 |         0 |

### 2.9 Card rules

Single buy multiplier (one soldier, no vehicle; first match wins):

| rule                  | classes                 | min level | mult |
|-----------------------|-------------------------|----------:|-----:|
| at_launcher           | at                      |         - |    2 |
| sniper_flame_at_rifle | snipers flame at_rifles |         - |  1.5 |
| elite                 | *                       |         6 |  1.3 |
| regular               | *                       |         - | 1.15 |

Transport add-ons (a vehicle_supporter driver of the card is left out of the member sum):

| add-on    |           price | matches                                                     |
|-----------|----------------:|-------------------------------------------------------------|
| halftrack |              58 | halftrack ^m3 ^m5 m3a1 m5a1 m16                             |
| 251       |              50 | 251 sdkfz_?251 sd_kfz_251                                   |
| truck     |              16 | truck opel blitz gaz zis studebaker bedford gmc isuzu dodge |
| para      | 20 % of members | airborne para spawner                                       |
| 250       |              50 | sdkfz_?250 sd_kfz_250                                       |

Modifiers (card factor):

| id                | army      | cards                                            | factor |
|-------------------|-----------|--------------------------------------------------|-------:|
| rus_partisans     | rus       | ^home_guards(_4[12])?$                           |   0.88 |
| rus_smg           | rus       | ^smgs(v[2-5])?$ ^smgs_mot$                       |   0.88 |
| rus_sapper        | rus       | ^sapper_squad$                                   |    1.2 |
| rus_rifle         | rus       | ^riflemans(v[2-5])?$ ^riflemans_4[12]$           |   0.88 |
| rus_assault       | rus       | ^riflemans_rifle(v[2-5])?$ ^riflemans_rifle_mot$ |   0.88 |
| rus_guard_sapper  | rus_guard | ^sapper_squad$                                   |    1.2 |
| ger2_elites       | ger2      | ^elites$ ^stormtroopers$                         |    0.8 |
| ger2_elites_para  | ger2      | ^elites_para$                                    |    0.8 |
| ger2_mech_gebirgs | ger2      | ^storm_mech_ost$                                 |    0.9 |

Sequences (buy 1, 2, 3 ...; past the list the last value repeats):

| family       | army | cards                      | percent                        |
|--------------|------|----------------------------|--------------------------------|
| hero_banzai  | all  | ^banzai_([0-9]+_)?hero$    | not priced (hero chain)        |
| smoke_seq    | all  | ^smoke_seq                 | not priced (hero chain)        |
| rus_smg      | rus  | ^smgs(v[2-5])?$            | average 0.88 = 100 88 88 82 82 |
| rus_rifle    | rus  | ^riflemans(v[2-5])?$       | average 0.88 = 100 88 88 82 82 |
| rus_assault  | rus  | ^riflemans_rifle(v[2-5])?$ | average 0.88 = 100 88 88 82 82 |
| jap_knee     | jap  | ^type89mortarinf           | 100 87.5 75 62.5 50            |
| rus_at_rifle | rus  | ^at_rifles(v[2-5])?$       | 100 87.5 75 62.5 50            |
| infantry     | all  | every other                | 100 90 90 80 70                |

Single buy on teams / sequences: jap_knee_mortar (jap, ^type89mortarinf); soviet_at_rifle (rus rus_guard,
^at_rifles(v[2-5])?$).

Hand priced specialist classes (live card price is the price; the calculator keeps it):

| class          | label                           | cards                                        | card entries |
|----------------|---------------------------------|----------------------------------------------|-------------:|
| miners         | AP / AT miners                  | ^(ap|at)_miners$                             |           36 |
| tank_crew      | tank crew                       | ^(elite_)?tankmans$ ^(vet_)?tankcrew$        |           35 |
| light_mortar   | light mortar team (German 5 cm) | ^light_mortar_ger$ ^5_cm_granatwerfer_36     |           11 |
| mine_disposal  | mine disposal (2-man sappers)   | ^sappers$                                    |           18 |
| vehicle_crew   | vehicle crew                    | ^vehic_supporter                             |           18 |
| radioman       | radioman (call-in single)       | ^radioman                                    |           13 |
| kamikaze       | kamikaze pair                   | ^kamikaze$                                   |            2 |
| engineer_truck | engineering truck               | ^blitz3_6eng ^bedford_eng$ ^zis5eng ^gmc_eng |           23 |

Side factor: ger2_ostfront_engineers: ger2 engineer_truck mine_disposal x 1.5 of the most common price other sides pay.
Step cap: a calculator price more than 15 % from the live price is listed for review (does not block).

### 2.10 Vehicle and gun price rule

Vehicle, gun, artillery and hero cards are hand priced: the cost(N) and points(N) on the card line are the price;
price_model.inc and the calculator do not touch them (no ;{price} line). Standing rules on top (robz-price-rule.md):
- Self-propelled artillery (Artillery tab v22, range past 250): MP and CP x 1.25 (2026-12-05); Katyusha family and
  other rocket / mortar carriers: CP x 1.25 only; SU / ISU series not raised. US veteran cards of the class too.
- Ostfront (ger2) engineering truck and 2-man sappers: 1.5 x the most common price of the other sides (375, 105).
- German 5 cm light mortar and US 60 mm mortar: fixed hand prices.
- Kill score = card MP for vehicles (score = cost).

### 2.11 Where the model moved since the note of 2026-12-06

Checked against robz-price-model-current.md (state 2026-12-06) and robz-price-rule.md:
- weapon MP tables (section 3 of the note): no change, every row equal.
- radios, kit, single mults, add-ons, modifiers, sequences, single_buy, hand priced classes, side factor, step cap:
  equal to the note.
- The note's fixed-price table still lists lunge_mine_10 (10 / 1.34 / 1.34); the live model has officer_1000,
  officer_1500, officer_1500_cw150, kamikaze_6, lunge_mine_6.
- The note's 2026-12-06 additions (bazooker3, squadleader2 rows; johnson_m1941) are soldier rows, not tables: unchanged.

## 3. CP rule and live CP table

How the game sets the CP of a card (mp_unit.cpp LoadUnits 215-247 [V code]):
- A card with no content: its own cp (default 1).
- Otherwise CP = sum over the content words: "*" adds the card's own cp; a name that is another unit entry adds
  that entry's cp x count (soldier rows "mp/<side>/<breed>" in soldiers.set, other cards, vehicles_x.set entries);
  a name with no unit entry (a plain vehicle) adds 0.
- Soldier cards (squads, singles, teams): the sum of the soldiers' CP. Soldier CP = the CP table of section 2.3 at
  his level (+0.01 per throwable tier), written to soldiers.set as level_N rows; officers negative (they raise the cap).
- Vehicle and gun cards: points(N) of the card ("*") + crew CP; vehicles_x.set overlays set cp of many vehicles and
  win, being read last. Crew and support breeds in a card: 0 by the fixed CP rule (section 2.8).
- Howitzer / gun cards whose content names the gun entity: the CP of that entity's entry (vehicles_x.set), else 0.
- CP cap per player: commandPoints "*=%cp" of the preset, cp(120) in the year presets [V presets_4x.inc].
- Two sources of soldier CP: soldiers.set (868 rows, level_N defines written from the CP tables) and
  years_soldiers.set (330 rows of the 1.28.6 soldier types, flat CP by vet class), read by the 41, 42, 43 and 45 lists
  (not by units_44-45). A soldier row in both files takes the later one, years_soldiers.set [I engine merge rule].

| years_soldiers.set class | vet_1 | vet_2 | vet_3 | vet_4 | vet_5 | vet_6 | vet_7 |
|--------------------------|------:|------:|------:|------:|------:|------:|------:|
| CP (= score)             |  0.25 |   0.5 |  0.75 |     1 |  1.25 |   1.5 |  1.75 |

Live CP by army and category (min / median / max of card CP; n = card entries):

| army       | category                       |  n |  min | median |   max |
|------------|--------------------------------|---:|-----:|-------:|------:|
| ger        | Infantry squads                | 61 |    0 |   10.5 | 30.26 |
| ger        | Specialized soldiers           | 74 |  -40 |   2.53 |  9.24 |
| ger        | Transport and supply           | 68 |    0 |      0 |     5 |
| ger        | Support weapons and guns       | 85 |  2.2 |     10 |    25 |
| ger        | Artillery                      | 55 |  2.2 |     15 |    30 |
| ger        | Light support vehicles         | 58 |    0 |      5 |    10 |
| ger        | Tanks                          | 41 |   10 |     15 |    40 |
| ger        | Tank destroyers and assault gu | 34 |   10 |     15 |    40 |
| ger        | Special units (hero points)    | 43 |    5 |     25 |    70 |
| ger_ss     | Infantry squads                | 57 |    0 |      5 | 39.35 |
| ger_ss     | Specialized soldiers           | 57 |  -40 |    2.5 |  9.24 |
| ger_ss     | Transport and supply           | 67 |    1 |      1 |     7 |
| ger_ss     | Support weapons and guns       | 85 |  2.2 |     11 |    27 |
| ger_ss     | Artillery                      | 54 |  2.2 |   16.5 |    32 |
| ger_ss     | Light support vehicles         | 57 |    2 |      5 |    10 |
| ger_ss     | Tanks                          | 37 |   10 |     15 |    40 |
| ger_ss     | Tank destroyers and assault gu | 29 |   12 |     15 |    30 |
| ger_ss     | Veteran units                  | 14 |   15 |     30 |    40 |
| ger_ss     | Special units (hero points)    | 43 | 4.55 |     20 |    51 |
| ger2       | Infantry squads                | 11 |    2 |  14.45 | 45.54 |
| ger2       | Specialized soldiers           | 14 |  -40 |   2.88 |  7.39 |
| ger2       | Transport and supply           | 10 |    1 |      3 |     5 |
| ger2       | Support weapons and guns       | 12 |    5 |     15 |    25 |
| ger2       | Artillery                      |  9 |  2.2 |     19 |    25 |
| ger2       | Light support vehicles         |  8 |    5 |      5 |    10 |
| ger2       | Tanks                          |  4 |   15 |     20 |    40 |
| ger2       | Tank destroyers and assault gu |  5 |   15 |     30 |    40 |
| ger2       | Veteran units                  |  4 |   15 |     30 |    40 |
| ger2       | Special units (hero points)    | 14 |  -60 |     15 |    50 |
| axis_minor | Infantry squads                | 17 |    1 |   9.38 | 28.98 |
| axis_minor | Specialized soldiers           | 21 |  -40 |   1.93 |  5.48 |
| axis_minor | Transport and supply           |  7 |    5 |      5 |     8 |
| axis_minor | Support weapons and guns       | 19 |    5 |      9 |    28 |
| axis_minor | Light support vehicles         |  9 |   10 |     12 |    18 |
| axis_minor | Tanks                          | 13 |    7 |     14 |    30 |
| axis_minor | Tank destroyers and assault gu |  5 |   10 |     15 |    18 |
| axis_minor | Veteran units                  |  1 |   24 |     24 |    24 |
| axis_minor | Special units (hero points)    | 10 |    5 |     30 | 69.34 |
| usa        | Infantry squads                | 40 |    0 |  12.45 | 31.83 |
| usa        | Specialized soldiers           | 44 |  -40 |   2.52 |  8.56 |
| usa        | Transport and supply           | 25 |    0 |      0 |     6 |
| usa        | Support weapons and guns       | 24 |    3 |      5 |    18 |
| usa        | Artillery                      | 26 |    5 |     23 |    31 |
| usa        | Light support vehicles         | 14 |    5 |      5 |    10 |
| usa        | Tanks                          | 14 |   10 |     15 |    35 |
| usa        | Tank destroyers and assault gu |  5 |   10 |     15 |    15 |
| usa        | Special units (hero points)    | 19 |    0 |     25 |    75 |
| eng        | Infantry squads                | 34 |    0 |  10.43 | 22.41 |
| eng        | Specialized soldiers           | 23 |  -40 |      2 |  7.37 |
| eng        | Transport and supply           | 41 |    0 |      1 |     5 |
| eng        | Support weapons and guns       | 36 |  1.6 |      6 |    18 |
| eng        | Artillery                      | 32 |  1.6 |     19 |    28 |
| eng        | Light support vehicles         | 37 |    0 |      5 |    10 |
| eng        | Tanks                          | 58 |    5 |     15 |    30 |
| eng        | Tank destroyers and assault gu |  8 |   10 |     15 |    15 |
| eng        | Veteran units                  |  3 |   15 |     15 |    15 |
| eng        | Special units (hero points)    | 32 |    3 |     15 |    75 |
| rus        | Infantry squads                | 46 |    0 |   6.19 | 27.54 |
| rus        | Specialized soldiers           | 31 |  -40 |   1.16 |    10 |
| rus        | Transport and supply           | 38 |    0 |      1 |     5 |
| rus        | Support weapons and guns       | 61 |    5 |     10 |    21 |
| rus        | Artillery                      | 34 |    5 |     23 |    28 |
| rus        | Light support vehicles         | 31 |    5 |    5.5 |  15.5 |
| rus        | Tanks                          | 36 |   10 |   15.5 |    25 |
| rus        | Tank destroyers and assault gu | 11 |    5 |   10.5 |    25 |
| rus        | Special units (hero points)    | 26 | 3.48 |     25 |    75 |
| rus_guard  | Infantry squads                | 16 |    1 |  17.05 | 27.59 |
| rus_guard  | Specialized soldiers           | 12 |  -40 |   2.41 |  5.54 |
| rus_guard  | Transport and supply           | 11 |    0 |      0 |     5 |
| rus_guard  | Support weapons and guns       | 15 |    5 |     10 |    25 |
| rus_guard  | Artillery                      | 11 |    0 |     15 |    28 |
| rus_guard  | Light support vehicles         |  3 |    5 |      5 |     5 |
| rus_guard  | Tanks                          |  9 |   15 |     20 |    30 |
| rus_guard  | Tank destroyers and assault gu |  5 |   10 |     30 |    30 |
| rus_guard  | Special units (hero points)    | 13 |    0 |     20 |    60 |
| jap        | Infantry squads                | 46 |    0 |   9.54 | 28.64 |
| jap        | Specialized soldiers           | 44 |  -40 |   1.44 |  9.51 |
| jap        | Transport and supply           |  9 |    0 |      0 |     5 |
| jap        | Support weapons and guns       |  8 |    5 |      5 |    14 |
| jap        | Artillery                      | 12 |   10 |     19 |    31 |
| jap        | Light support vehicles         |  7 |    5 |      5 |    10 |
| jap        | Tanks                          |  6 |   15 |     15 |    25 |
| jap        | Tank destroyers and assault gu |  2 |   10 |     10 |    10 |
| jap        | Special units (hero points)    | 47 |  -60 |   3.75 |    75 |

MP and CP range per category, all armies (live year lists):

| category                         | cards | MP min - max | CP min - max |
|----------------------------------|------:|-------------:|-------------:|
| Infantry squads                  |   328 |     25 - 481 |    0 - 45.54 |
| Specialized soldiers             |   320 |      0 - 700 |     -40 - 10 |
| Transport and supply             |   276 |     25 - 450 |        0 - 8 |
| Support weapons and guns         |   345 |    47 - 1400 |     1.6 - 28 |
| Artillery                        |   233 |    47 - 1688 |       0 - 32 |
| Light support vehicles           |   224 |    130 - 500 |       0 - 18 |
| Tanks                            |   218 |   200 - 2800 |       5 - 40 |
| Tank destroyers and assault guns |   104 |   280 - 2750 |       5 - 40 |
| Veteran units                    |    22 |   650 - 3100 |      15 - 40 |
| Special units (hero points)      |   247 |    0 - 20 sp |     -60 - 75 |

## 4. Cards per army

Sorted by category, then MP. One row per card entry in a card file; a card that is repeated in each year file shows
once per file (years tell them apart).

### 4.1 Germany (Wehrmacht) (ger): 519 cards

Files: squads_44.set, squads_41.set, squads_42.set, squads_43.set, vehicles_41.set, vehicles_42.set, vehicles_43.set,
vehicles_45.set, vehicles_44.set

#### Germany (Wehrmacht): Infantry squads (61)

| card                                           | id                  |  MP |    CP |  cd | 1st | rk | years |
|------------------------------------------------|---------------------|----:|------:|----:|----:|---:|-------|
| Support Crew                                   | vehic_supporter     |  25 |     2 |   0 |   0 |  1 | 44-45 |
| Support Crew                                   | vehic_supporter     |  40 |     0 |   0 |   0 |  1 | 41    |
| Support Crew                                   | vehic_supporter     |  40 |     0 |   0 |   0 |  1 | 42    |
| Support Crew                                   | vehic_supporter     |  40 |     0 |   0 |   0 |  1 | 43    |
| Mine Disposal Experts                          | sappers             |  50 |     2 |   0 |   0 |  1 | 41    |
| Mine Disposal Experts                          | sappers             |  50 |     2 |   0 |   0 |  1 | 42    |
| Mine Disposal Experts                          | sappers             |  50 |     2 |   0 |   0 |  1 | 43    |
| Mine Disposal Experts                          | sappers             |  70 |     1 |   0 |   0 |  1 | 44-45 |
| Tank Crew                                      | tankmans            |  70 |     0 |   0 |   0 |  1 | 41    |
| Tank Crew                                      | tankmans            |  70 |     0 |   0 |   0 |  1 | 42    |
| Tank Crew                                      | tankmans            |  70 |     0 |   0 |   0 |  1 | 43    |
| Tank Crew                                      | tankmans            |  70 |     5 |   0 |   0 |  1 | 44-45 |
| Volkssturm Squad                               | home_guards         |  78 |   2.3 |  60 |   0 |  1 | 44-45 |
| Combat Engineers (AP Mines)                    | ap_miners           | 100 |     4 |   0 |   0 | 20 | 41    |
| Combat Engineers (AP Mines)                    | ap_miners           | 100 |     4 |   0 |   0 | 20 | 42    |
| Combat Engineers (AP Mines)                    | ap_miners           | 100 |     4 |   0 |   0 | 20 | 43    |
| Combat Engineers (AP Mines)                    | ap_miners           | 100 |     2 |   0 |   0 | 20 | 44-45 |
| Veteran Tank Crew                              | elite_tankmans      | 100 |     1 |   0 |   0 |  1 | 44-45 |
| Volksgrenadier Squad                           | volksgrens          | 103 |  3.18 |   0 |   0 |  1 | 44-45 |
| Volksgrenadier Sturm Squad                     | volksgrens_sturm    | 114 |  5.68 |  60 |   0 |  1 | 44-45 |
| Veteran Tank Crew                              | elite_tankmans      | 120 |     0 |   0 |   0 |  1 | 41    |
| Veteran Tank Crew                              | elite_tankmans      | 120 |     0 |   0 |   0 |  1 | 42    |
| Veteran Tank Crew                              | elite_tankmans      | 120 |     0 |   0 |   0 |  1 | 43    |
| Grenadier Squad 1940                           | grenadiers_40       | 134 |  10.5 |   0 |   0 |  1 | 41    |
| Fusilier Squad 1940                            | fusiliers_40        | 147 |  12.5 |   0 |   0 |  1 | 41    |
| Combat Engineers (AT Mines)                    | at_miners           | 150 |     4 |   0 |   0 | 25 | 41    |
| Combat Engineers (AT Mines)                    | at_miners           | 150 |     4 |   0 |   0 | 25 | 42    |
| Combat Engineers (AT Mines)                    | at_miners           | 150 |     4 |   0 |   0 | 25 | 43    |
| Combat Engineers (AT Mines)                    | at_miners           | 150 |     2 |   0 |   0 | 25 | 44-45 |
| Volksgrenadier Heavy Sturm Squad               | volksgrens_heavy    | 154 |  5.93 |  60 |   0 |  1 | 44-45 |
| Sturmgrenadier Squad                           | sturmgrens_44       | 155 | 13.46 |  60 |   0 |  1 | 44-45 |
| Grenadier Squad 1944                           | grenadiers_44       | 163 | 10.16 |  60 |   0 |  1 | 44-45 |
| Grenadier Squad 1942                           | grenadiers_42       | 164 |  10.5 |   0 |   0 |  1 | 42    |
| Grenadier Squad 1943                           | grenadiers_43       | 164 |  10.5 |   0 |   0 |  1 | 43    |
| Fusilier Squad 1942                            | fusiliers_42        | 166 |  12.5 |   0 |   0 |  1 | 42    |
| Fusilier Squad 1943                            | fusiliers_43        | 170 |  12.5 |   0 |   0 |  1 | 43    |
| Fusilier Squad 1944                            | fusiliers_44        | 181 | 15.18 |  60 |   0 |  1 | 44-45 |
| Jager Squad 1942                               | jagers_42           | 182 | 13.75 |   0 |   0 |  1 | 42    |
| Jager Squad 1943                               | jagers_43           | 190 | 13.75 |   0 |   0 |  1 | 43    |
| Panzergrenadier Squad 1941                     | stormtroopers_41    | 201 |  12.5 |   0 |   0 |  1 | 41    |
| Jager Squad 1944                               | jagers_44           | 204 | 17.03 |  60 |   0 |  1 | 44-45 |
| Mechanized Sturmgrenadier Squad                | sturmgrens_44_mech  | 205 | 18.46 |  60 |  60 |  1 | 44-45 |
| Gebirgsjager Squad 1941                        | gebirgsjager_41     | 210 | 19.25 | 360 |   0 |  1 | 41    |
| Gebirgsjager Squad 1942                        | gebirgsjager_42     | 220 | 19.25 | 360 |   0 |  1 | 42    |
| Panzergrenadier Squad 1942                     | stormtroopers_42    | 221 |  12.5 |   0 |   0 |  1 | 42    |
| Panzergrenadier Squad 1943                     | stormtroopers_43    | 221 |  12.5 |   0 |   0 |  1 | 43    |
| Panzergrenadier Squad 1944                     | stormtroopers_44    | 225 | 16.38 |  60 |   0 |  1 | 44-45 |
| Gebirgsjager Squad 1943                        | gebirgsjager_43     | 231 | 19.25 | 360 |   0 |  1 | 43    |
| Gebirgsjager Squad 1944                        | gebirgsjager_44     | 251 | 28.17 |  60 |   0 |  1 | 44-45 |
| Panzergrenadier Pioneer Squad                  | pzgren_pios         | 273 | 13.42 |  60 |   0 |  1 | 44-45 |
| Mechanized Panzergrenadier Squad               | pzgren_mech         | 275 | 21.38 |  60 |  60 |  1 | 44-45 |
| Fallschirmjager Squad 1941                     | elites_41           | 284 | 19.25 | 360 |   0 |  1 | 41    |
| Elite Panzergrenadier Squad 'Grossdeutschland' | grenadiers_elite_43 | 307 |  17.5 | 300 |   0 |  1 | 43    |
| Elite Panzergrenadier Squad 'Grossdeutschland' | grenadiers_elite    | 328 | 30.26 |  60 |   0 |  1 | 44-45 |
| Paradropped Fallschirmjager Squad 1941         | elites_41_drop      | 341 | 19.25 | 900 |   0 |  1 | 41    |
| Fallschirmjager Squad 1944                     | elites_44           | 371 | 28.14 |  60 |   0 |  1 | 44-45 |
| Fallschirmjager Squad 1942                     | elites_42           | 374 | 19.25 | 360 |   0 |  1 | 42    |
| Fallschirmjager Squad 1943                     | elites_43           | 401 | 19.25 | 360 |   0 |  1 | 43    |
| Paradropped Fallschirmjager Squad 1944         | elites_44_drop      | 446 | 28.14 | 900 | 900 |  1 | 44-45 |
| Paradropped Fallschirmjager Squad 1942         | elites_42_drop      | 449 | 19.25 | 900 |   0 |  1 | 42    |
| Paradropped Fallschirmjager Squad 1943         | elites_43_drop      | 481 | 19.25 | 900 |   0 |  1 | 43    |

#### Germany (Wehrmacht): Specialized soldiers (74)

| card                                               | id               |  MP |   CP |   cd |     1st | rk | years |
|----------------------------------------------------|------------------|----:|-----:|-----:|--------:|---:|-------|
| Officer                                            | officers_40      |   0 |  -40 | 1800 | 4320000 |  1 | 44-45 |
| Officer                                            | officers         |   0 |  -20 |  150 |     150 |  1 | 41    |
| Officer                                            | officers         |   0 |  -20 |  150 |     150 |  1 | 42    |
| Officer                                            | officers         |   0 |  -20 |  150 |     150 |  1 | 43    |
| Officer                                            | officers         |   0 |  -40 |    1 |     600 |  1 | 44-45 |
| Karabiner 98k Rifleman                             | riflemans2       |  11 |    1 |   10 |       0 |  1 | 41    |
| Karabiner 98k Rifleman                             | riflemans2       |  11 |    1 |   10 |       0 |  1 | 42    |
| Karabiner 98k Rifleman                             | riflemans2       |  11 |    1 |   10 |       0 |  1 | 43    |
| Karabiner 98k Rifleman                             | riflemans2       |  11 | 0.97 |   10 |       0 |  1 | 44-45 |
| MP40 SMG                                           | smgs2_40         |  14 |    1 |   10 |       0 |  1 | 41    |
| MP40 SMG                                           | smgs2_40         |  14 |    1 |   10 |       0 |  1 | 42    |
| MP40 SMG                                           | smgs2_40         |  14 |    1 |   10 |       0 |  1 | 43    |
| MP40 SMG                                           | smgs2_40         |  14 | 1.44 |   10 |       0 |  1 | 44-45 |
| G41 Grenadier                                      | grenadier_sa_41  |  15 |    1 |   30 |       0 |  1 | 41    |
| G41 Grenadier                                      | grenadier_sa_41  |  15 |    1 |   30 |       0 |  1 | 42    |
| G43 Grenadier                                      | grenadier_sa     |  15 |    1 |   30 |       0 |  1 | 43    |
| G43 Grenadier                                      | grenadier_sa     |  16 | 1.09 |   30 |       0 |  1 | 44-45 |
| MKb42(H) Grenadier                                 | grenadier_stg_42 |  21 |    1 |   90 |       0 |  1 | 42    |
| MP43 Grenadier                                     | grenadier_stg_43 |  21 |    1 |   30 |       0 |  1 | 43    |
| StG44 Grenadier                                    | grenadier_stg    |  22 | 1.56 |   30 |       0 |  1 | 44-45 |
| Panzerfaust Team                                   | bazooker3        |  28 | 1.94 |    0 |       0 |  1 | 44-45 |
| Flamethrower Team                                  | flamers          |  54 |    2 |  150 |     150 |  1 | 41    |
| Flamethrower Team                                  | flamers          |  54 |    2 |  150 |     150 |  1 | 42    |
| Flamethrower Team                                  | flamers          |  54 |    2 |  150 |     150 |  1 | 43    |
| Flamethrower Team                                  | flamers          |  54 | 1.97 |   60 |       0 |  1 | 44-45 |
| Grenadier MG34 Team                                | mg2              |  54 |    2 |   90 |       0 |  1 | 41    |
| Grenadier MG34 Team                                | mg2              |  54 |    2 |   90 |       0 |  1 | 42    |
| Grenadier MG34 Team                                | mg2              |  54 |    2 |   90 |       0 |  1 | 43    |
| Grenadier MG34 Team                                | mg2              |  54 | 2.78 |   60 |       0 |  1 | 44-45 |
| Panzerschreck Team                                 | bazookers        |  63 |    2 |    0 |       0 |  1 | 43    |
| Panzerschreck Team                                 | bazookers        |  63 | 2.78 |    0 |       0 |  1 | 44-45 |
| Grenadier MG42 Team                                | mgs2             |  64 |    2 |   90 |       0 |  1 | 42    |
| Grenadier MG42 Team                                | mgs2             |  64 |    2 |   90 |       0 |  1 | 43    |
| Grenadier MG42 Team                                | mgs2             |  64 | 2.78 |   60 |       0 |  1 | 44-45 |
| Fallschirmjager FG42 Team                          | elite3_42        |  66 | 5.25 |  300 |       0 |  1 | 42    |
| Fallschirmjager FG42 Team                          | elite3           |  67 | 5.25 |  300 |       0 |  1 | 43    |
| Fallschirmjager FG42 Team                          | elite3           |  67 | 7.79 |   60 |       0 |  1 | 44-45 |
| PzB 39 AT-Rifle Team                               | at_rifles        |  68 | 1.94 |    0 |       0 |  1 | 44-45 |
| Panzergrenadier MG34 Team                          | stormtrooper6_39 |  68 | 5.42 |   60 |       0 |  1 | 44-45 |
| PzB 39 AT-Rifle Team                               | at_rifles        |  70 |    2 |    0 |       0 |  1 | 41    |
| PzB 39 AT-Rifle Team                               | at_rifles        |  70 |    2 |    0 |       0 |  1 | 42    |
| PzB 39 AT-Rifle Team                               | at_rifles        |  70 |    2 |    0 |       0 |  1 | 43    |
| Panzergrenadier MG34 Team                          | stormtrooper6_39 |  70 | 3.75 |  230 |      23 |  1 | 41    |
| Panzergrenadier MG34 Team                          | stormtrooper6_39 |  70 | 3.75 |  230 |      23 |  1 | 42    |
| Panzergrenadier MG34 Team                          | stormtrooper6_39 |  70 | 3.75 |  230 |      23 |  1 | 43    |
| Panzergrenadier Panzerschreck Team                 | stormtrooper5    |  72 |  2.5 |    0 |       0 |  1 | 43    |
| Panzergrenadier Panzerschreck Team                 | stormtrooper5    |  72 | 2.53 |    0 |       0 |  1 | 44-45 |
| Panzergrenadier MG42 Team                          | stormtrooper6    |  78 | 5.42 |   60 |       0 |  1 | 44-45 |
| Fallschirmjager MG34 Team                          | fallschirm_mg_39 |  79 | 5.25 |  300 |      30 |  1 | 41    |
| Fallschirmjager MG34 Team                          | fallschirm_mg_39 |  79 | 5.25 |  300 |      30 |  1 | 42    |
| Fallschirmjager MG34 Team                          | fallschirm_mg_39 |  79 | 5.25 |  300 |      30 |  1 | 43    |
| Fallschirmjager MG34 Team                          | fallschirm_mg_39 |  79 | 7.79 |   60 |       0 |  1 | 44-45 |
| G43 Sniper                                         | sniper3          |  79 |    5 |  150 |     150 |  1 | -     |
| G43 Sniper                                         | sniper3          |  79 |    5 |  150 |     150 |  1 | 43    |
| G43 Sniper                                         | sniper3          |  79 | 3.34 |   60 |       0 |  1 | 44-45 |
| Sniper                                             | snipers_d        |  79 |    5 |    0 |       0 |  1 | -     |
| Sniper                                             | snipers_d        |  79 |    5 |    0 |       0 |  1 | -     |
| Sniper                                             | snipers_d        |  79 |    5 |    0 |       0 |  1 | -     |
| Sniper                                             | snipers_d        |  79 | 3.34 |    0 |       0 |  1 | -     |
| Karabiner 98k Sniper                               | snipers          |  79 |    5 |  150 |     150 |  1 | 41    |
| Karabiner 98k Sniper                               | snipers          |  79 |    5 |  150 |     150 |  1 | 42    |
| Karabiner 98k Sniper                               | snipers          |  79 |    5 |  150 |     150 |  1 | 43    |
| Karabiner 98k Sniper                               | snipers          |  79 | 3.34 |   60 |       0 |  1 | 44-45 |
| Panzergrenadier MG42 Team                          | stormtrooper6    |  80 | 3.75 |  230 |      23 |  1 | 42    |
| Panzergrenadier MG42 Team                          | stormtrooper6    |  80 | 3.75 |  230 |      23 |  1 | 43    |
| Fallschirmjager MG42 Team                          | fallschirm_mg    |  89 | 5.25 |  300 |      30 |  1 | 42    |
| Fallschirmjager MG42 Team                          | fallschirm_mg    |  89 | 5.25 |  300 |      30 |  1 | 43    |
| Fallschirmjager MG42 Team                          | fallschirm_mg    |  89 | 7.79 |   60 |       0 |  1 | 44-45 |
| Elite Panzergrenadier 'Grossdeutschland' MG42 Team | gd_pzgren_mg     |  92 | 5.25 |  260 |      26 |  1 | 43    |
| Elite Panzergrenadier 'Grossdeutschland' MG42 Team | gd_pzgren_mg     |  92 | 9.24 |   60 |       0 |  1 | 44-45 |
| Radioman Mortar Call-In                            | radioman_mortar  | 250 |    5 |  300 |       0 |  1 | 41    |
| Radioman Mortar Call-In                            | radioman_mortar  | 250 |    5 |  300 |       0 |  1 | 42    |
| Radioman Mortar Call-In                            | radioman_mortar  | 250 |    5 |  300 |       0 |  1 | 43    |
| Radioman Mortar Call-In                            | radioman_mortar  | 250 |  0.5 |   60 |       0 |  1 | 44-45 |

#### Germany (Wehrmacht): Transport and supply (68)

| card                                    | id                        |  MP | CP |  cd | 1st | rk | years |
|-----------------------------------------|---------------------------|----:|---:|----:|----:|---:|-------|
| Infantry Ammunition Crate (German)      | ammo_box_ger_inf          |  25 |  0 |   0 |   0 |  1 | 41    |
| Infantry Ammunition Crate (German)      | ammo_box_ger_inf          |  25 |  0 |   0 |   0 |  1 | 42    |
| Infantry Ammunition Crate (German)      | ammo_box_ger_inf          |  25 |  0 |   0 |   0 |  1 | 43    |
| Infantry Ammunition Crate (German)      | ammo_box_ger_inf          |  25 |  0 |   0 |   0 |  1 | 45    |
| Infantry Ammunition Crate (German)      | ammo_box_ger_inf          |  30 |  1 |   0 |   0 |  1 | 44    |
| Opel Blitz 3.6 Infantry Ammo Truck      | blitz3_6inf               |  50 |  0 |  60 |   0 |  1 | -     |
| Heavy Ammunition Crate (German)         | ammo_box_ger_art          |  75 |  0 |   0 |   0 |  1 | 41    |
| Heavy Ammunition Crate (German)         | ammo_box_ger_art          |  75 |  0 |   0 |   0 |  1 | 42    |
| Heavy Ammunition Crate (German)         | ammo_box_ger_art          |  75 |  0 |   0 |   0 |  1 | 43    |
| Heavy Ammunition Crate (German)         | ammo_box_ger_art          |  75 |  1 |   0 |   0 |  1 | 44    |
| Heavy Ammunition Crate (German)         | ammo_box_ger_art          |  75 |  0 |   0 |   0 |  1 | 45    |
| Special-Shell Ammunition Crate (German) | ammo_box_ger_special      | 100 |  0 | 300 | 300 |  1 | 41    |
| Special-Shell Ammunition Crate (German) | ammo_box_ger_special      | 100 |  0 | 300 | 300 |  1 | 42    |
| Special-Shell Ammunition Crate (German) | ammo_box_ger_special      | 100 |  0 | 300 | 300 |  1 | 43    |
| Special-Shell Ammunition Crate (German) | ammo_box_ger_special      | 100 |  0 | 300 | 300 |  1 | 45    |
| Opel Blitz 3.6                          | blitz3_6                  | 100 |  0 |   0 |   0 |  1 | 41    |
| Opel Blitz 3.6                          | blitz3_6                  | 100 |  0 |   0 |   0 |  1 | 42    |
| Opel Blitz 3.6                          | blitz3_6                  | 100 |  0 |   0 |   0 |  1 | 43    |
| Opel Blitz 3.6                          | blitz3_6                  | 100 |  3 |   0 |   0 |  1 | 44    |
| Opel Blitz 3.6                          | blitz3_6                  | 100 |  0 |   0 |   0 |  1 | 45    |
| SdKfz 8                                 | np_sdkfz8                 | 100 | 5* |   0 |   0 |  1 | 41    |
| SdKfz 8                                 | np_sdkfz8                 | 100 | 5* |   0 |   0 |  1 | 42    |
| SdKfz 8                                 | np_sdkfz8                 | 100 | 5* |   0 |   0 |  1 | 43    |
| SdKfz 8                                 | np_sdkfz8                 | 100 | 5* |   0 |   0 |  1 | 45    |
| BMW R12 'MG-34'                         | r12_34                    | 100 |  0 |   0 |   0 |  1 | 41    |
| BMW R12 'MG-34'                         | r12_34                    | 100 |  0 |   0 |   0 |  1 | 42    |
| BMW R12 'MG-34'                         | r12_34                    | 100 |  0 |   0 |   0 |  1 | 43    |
| BMW R12 'MG-34'                         | r12_34                    | 100 |  0 |   0 |   0 |  1 | 45    |
| BMW R12 'MG-42'                         | r12                       | 105 |  2 |   0 |   0 |  1 | 44    |
| Kubel VW82 'MG 42'                      | kubel_mgun                | 120 |  3 |  30 |  30 |  1 | 44    |
| SdKfz 250/1                             | np_sdkfz250_1             | 125 | 5* |  10 | 180 |  1 | 41    |
| SdKfz 250/1                             | np_sdkfz250_1             | 125 | 5* |  10 | 180 |  1 | 42    |
| SdKfz 250/1                             | np_sdkfz250_1             | 125 | 5* |  10 | 180 |  1 | 43    |
| SdKfz 250/1                             | np_sdkfz250_1             | 125 | 5* |  10 | 180 |  1 | 45    |
| BMW R12 'MG-42'                         | r12                       | 125 |  0 |   0 |   0 |  1 | 42    |
| BMW R12 'MG-42'                         | r12                       | 125 |  0 |   0 |   0 |  1 | 43    |
| BMW R12 'MG-42'                         | r12                       | 125 |  0 |   0 |   0 |  1 | 45    |
| SdKfz 251/1                             | np_sdkfz251_1             | 130 |  0 |  10 | 180 |  1 | 41    |
| SdKfz 251/1                             | np_sdkfz251_1             | 130 |  0 |  10 | 180 |  1 | 42    |
| SdKfz 251/1                             | np_sdkfz251_1             | 130 |  0 |  10 | 180 |  1 | 43    |
| SdKfz 251/1                             | np_sdkfz251_1_late        | 130 | 5* |  10 | 180 |  1 | 45    |
| Kubel VW82 'MG 34'                      | kubel_mgun_34             | 140 |  0 |  30 |  30 |  1 | 41    |
| Kubel VW82 'MG 34'                      | kubel_mgun_34             | 140 |  0 |  30 |  30 |  1 | 42    |
| Kubel VW82 'MG 34'                      | kubel_mgun_34             | 140 |  0 |  30 |  30 |  1 | 43    |
| Kubel VW82 'MG 34'                      | kubel_mgun_34             | 140 |  0 |  30 |  30 |  1 | 45    |
| SdKfz 250/1                             | np_sdkfz250_1             | 140 |  5 |  10 | 180 |  1 | 44    |
| Special-Shell Ammunition Crate (German) | ammo_box_ger_special      | 150 |  1 | 300 | 300 |  1 | 44    |
| SdKfz 251/1                             | np_sdkfz251_1_late_single | 150 |  5 |  10 | 180 |  1 | 44    |
| SdKfz 251/1                             | sdkfz251_1                | 150 |  0 |  10 | 180 |  1 | 42    |
| SdKfz 251/1                             | sdkfz251_1                | 150 |  0 |  10 | 180 |  1 | 43    |
| SdKfz 251/1                             | sdkfz251_1_late           | 150 | 5* |  10 | 180 |  1 | 45    |
| Kubel VW82 'MG 42'                      | kubel_mgun                | 160 |  0 |  30 |  30 |  1 | 42    |
| Kubel VW82 'MG 42'                      | kubel_mgun                | 160 |  0 |  30 |  30 |  1 | 43    |
| Kubel VW82 'MG 42'                      | kubel_mgun                | 160 |  0 |  30 |  30 |  1 | 45    |
| Schwimmwagen                            | schwimmwagen              | 160 | 3* |  30 |  30 |  1 | 42    |
| Schwimmwagen                            | schwimmwagen              | 160 | 3* |  30 |  30 |  1 | 43    |
| Schwimmwagen                            | schwimmwagen              | 160 | 3* |  30 |  30 |  1 | 45    |
| SdKfz 8                                 | np_sdkfz8_single          | 180 | 5* |   0 |   0 |  1 | 44    |
| Opel Blitz 3.6                          | blitz3_6eng               | 250 |  0 |   0 |   0 |  1 | 41    |
| Opel Blitz 3.6                          | blitz3_6eng               | 250 |  0 |   0 |   0 |  1 | 42    |
| Opel Blitz 3.6                          | blitz3_6eng               | 250 |  0 |   0 |   0 |  1 | 43    |
| Opel Blitz 3.6                          | blitz3_6eng               | 250 |  3 |   0 |   0 |  1 | 44    |
| Opel Blitz 3.6                          | blitz3_6eng               | 250 |  0 |   0 |   0 |  1 | 45    |
| Opel Blitz 3.6 Heavy Ammo Truck         | blitz3_6art               | 300 |  0 |   0 |   0 |  1 | 41    |
| Opel Blitz 3.6 Heavy Ammo Truck         | blitz3_6art               | 300 |  0 |   0 |   0 |  1 | 42    |
| Opel Blitz 3.6 Heavy Ammo Truck         | blitz3_6art               | 300 |  0 |   0 |   0 |  1 | 43    |
| Opel Blitz 3.6 Heavy Ammo Truck         | blitz3_6art               | 300 |  3 |   0 |   0 |  1 | 44    |
| Opel Blitz 3.6 Heavy Ammo Truck         | blitz3_6art               | 300 |  0 |   0 |   0 |  1 | 45    |

#### Germany (Wehrmacht): Support weapons and guns (85)

| card                           | id                       |   MP |  CP |  cd |  1st | rk | years |
|--------------------------------|--------------------------|-----:|----:|----:|-----:|---:|-------|
| 37mm PaK 36                    | pak36                    |  125 |   5 |  10 |   30 |  1 | 42    |
| 37mm PaK 36                    | pak36_41                 |  125 |   5 |  10 |   30 |  1 | 41    |
| MG34 Lafette                   | mg34_lafette_seq         |  130 |   5 |  10 |   30 |  1 | 44    |
| 50mm GrW 36                    | light_mortar_ger         |  150 | 2.2 |  10 |   30 |  1 | 41    |
| 50mm GrW 36                    | light_mortar_ger         |  150 | 2.2 |  10 |   30 |  1 | 42    |
| 50mm GrW 36                    | light_mortar_ger         |  150 | 2.2 |  10 |   30 |  1 | 43    |
| 50mm GrW 36                    | light_mortar_ger         |  150 | 2.2 |  10 |   30 |  1 | 45    |
| MG 34 Lafette                  | mg34_lafette             |  150 |   5 |  10 |   30 |  1 | 41    |
| MG 34 Lafette                  | mg34_lafette             |  150 |   5 |  10 |   30 |  1 | 42    |
| MG 34 Lafette                  | mg34_lafette             |  150 |   5 |  10 |   30 |  1 | 43    |
| MG 34 Lafette                  | mg34_lafette             |  150 |   5 |  10 |   30 |  1 | 45    |
| MG42 Lafette                   | mg42_lafette_seq         |  150 |   5 |  10 |   30 |  1 | 44    |
| MG 42 Lafette                  | mg42_lafette             |  180 |   5 |  10 |   30 |  1 | 42    |
| MG 42 Lafette                  | mg42_lafette             |  180 |   5 |  10 |   30 |  1 | 43    |
| MG 42 Lafette                  | mg42_lafette             |  180 |   5 |  10 |   30 |  1 | 45    |
| 50mm PaK 38                    | pak38                    |  180 |   5 |  10 |  150 |  1 | 43    |
| 50mm PaK 38                    | pak38                    |  180 |   5 |  10 |  150 |  1 | 44    |
| 50mm PaK 38                    | pak38                    |  180 |   5 |  10 |  150 |  1 | 45    |
| 2x MG34 Lafette                | mg34_lafette_seqx2       |  195 |  10 |  10 |   30 |  1 | 44    |
| 20mm FlaK 38                   | 2cm_flak38               |  200 |   5 |  30 |  150 |  1 | 41    |
| 20mm FlaK 38                   | 2cm_flak38               |  200 |   5 |  30 |  150 |  1 | 42    |
| 20mm FlaK 38                   | 2cm_flak38               |  200 |   5 |  30 |  150 |  1 | 43    |
| 20mm FlaK 38                   | 2cm_flak38               |  200 |   5 |  30 |  150 |  1 | 44    |
| 20mm FlaK 38                   | 2cm_flak38               |  200 |   5 |  30 |  150 |  1 | 45    |
| 50mm PaK 38                    | pak38                    |  200 |  10 |  10 |  150 |  1 | 42    |
| 2x75mm LeIG 18                 | 75mm_leig18_seq2         |  210 |  10 |  60 |  120 |  1 | 44    |
| 2x MG42 Lafette                | mg42_lafette_seqx2       |  225 |  10 |  10 |   30 |  1 | 44    |
| 20mm Flakvierling 38           | 2cm_flakvierling38       |  250 |   5 |  30 |  150 |  1 | 41    |
| 20mm Flakvierling 38           | 2cm_flakvierling38       |  250 |   5 |  30 |  150 |  1 | 42    |
| 20mm Flakvierling 38           | 2cm_flakvierling38       |  250 |   5 |  30 |  150 |  1 | 43    |
| 20mm Flakvierling 38           | 2cm_flakvierling38       |  250 |   5 |  30 |  150 |  1 | 44    |
| 20mm Flakvierling 38           | 2cm_flakvierling38       |  250 |   5 |  30 |  150 |  1 | 45    |
| 37mm FlaK 36                   | 37mm_flak_36             |  250 |   5 |  30 |  180 |  1 | 44    |
| 50mm PaK 38                    | pak38                    |  250 |  10 |  20 |  300 |  1 | 41    |
| 37mm FlaK 36                   | 37mm_flak_36             |  300 |   5 |  30 |  180 |  1 | 41    |
| 37mm FlaK 36                   | 37mm_flak_36             |  300 |   5 |  30 |  180 |  1 | 42    |
| 37mm FlaK 36                   | 37mm_flak_36             |  300 |   5 |  30 |  180 |  1 | 43    |
| 37mm FlaK 36                   | 37mm_flak_36             |  300 |   5 |  30 |  180 |  1 | 45    |
| 75mm LeIG 18                   | 75mm_leig18_seq          |  310 |  10 |  60 |  120 |  1 | 44    |
| 75mm LeIG 18                   | 75mm_leig18              |  320 |  10 |  60 |  120 |  1 | 41    |
| 75mm LeIG 18                   | 75mm_leig18              |  320 |  10 |  60 |  120 |  1 | 42    |
| 75mm LeIG 18                   | 75mm_leig18              |  320 | 10* |  60 |  120 |  1 | 43    |
| 75mm LeIG 18                   | 75mm_leig18              |  320 | 10* |  60 |  120 |  1 | 45    |
| 81mm GrW 34                    | sgrw_34                  |  320 |  8* |  10 |   30 |  1 | 41    |
| 81mm GrW 34                    | sgrw_34                  |  320 |  8* |  10 |   30 |  1 | 42    |
| 81mm GrW 34                    | sgrw_34                  |  320 |  8* |  10 |   30 |  1 | 43    |
| 81mm GrW 34                    | sgrw_34                  |  320 |  8* |  10 |   30 |  1 | 45    |
| 2cm_flakvierling38_towed       | 2cm_flakvierling38_towed |  325 |  10 |  30 |  180 |  1 | 44    |
| 37mm_flak_36_towed             | 37mm_flak_36_towed       |  325 |  10 |  30 |  180 |  1 | 44    |
| 75mm PaK 40                    | np_pak40                 |  400 | 10* |  30 |  600 |  1 | 42    |
| 75mm PaK 40                    | np_pak40                 |  400 |  10 |  20 |  400 |  1 | 43    |
| 75mm PaK 40                    | np_pak40                 |  400 |  10 |  20 |  400 |  1 | 45    |
| 75mm PaK 40                    | np_pak40_seq             |  400 |  10 |  20 |  400 |  1 | 44    |
| np_pak40_towed                 | np_pak40_towed           |  475 |  15 |  20 |  400 |  1 | 44    |
| 2x 75mm PaK 40                 | np_pak40_seqx2           |  600 |  20 |  20 |  400 |  1 | 44    |
| StuH 42                        | stuh42                   |  600 |  20 |  10 |  700 |  1 | 43    |
| StuH 42                        | stuh42                   |  600 |  20 |  10 |  880 |  1 | 44    |
| StuH 42                        | stuh42                   |  600 |  20 |  10 |  700 |  1 | 45    |
| 120mm sGrW 42                  | sgrw_42                  |  650 | 13* |  60 |  600 |  1 | 42    |
| 120mm sGrW 42                  | sgrw_42                  |  650 | 13* |  60 |  600 |  1 | 43    |
| 120mm sGrW 42                  | sgrw_42                  |  650 | 13* |  60 |  600 |  1 | 45    |
| flak36a_towed                  | flak36a_towed            |  700 |  20 |  60 |  900 |  1 | 44    |
| 88mm FlaK 36                   | how_aa                   |  700 |  15 |  60 |  900 |  1 | 43    |
| 88mm FlaK 36                   | how_aa                   |  700 |  15 |  60 |  900 |  1 | 45    |
| StuIG 33B                      | sig33b                   |  725 |  20 |  10 |  700 |  1 | 42    |
| StuIG 33B                      | sig33b                   |  725 |  20 |  10 |  700 |  1 | 43    |
| 150mm SIG 33                   | 15_cm_sig33              |  750 |  15 |  60 |  600 |  1 | 41    |
| 150mm SIG 33                   | 15_cm_sig33              |  750 |  15 |  60 |  600 |  1 | 42    |
| 150mm SIG 33                   | 15_cm_sig33              |  750 |  15 |  60 |  600 |  1 | 43    |
| 150mm SIG 33                   | 15_cm_sig33              |  750 |  15 |  60 |  600 |  1 | 44    |
| 150mm SIG 33                   | 15_cm_sig33              |  750 |  15 |  60 |  600 |  1 | 45    |
| 88mm FlaK 36 Auf Zgkw 12t      | np_sdkfz8_flak           |  750 |  15 | 450 |  900 |  1 | 43    |
| 15_cm_sig33_towed              | 15_cm_sig33_towed        |  840 |  20 |  60 |  600 |  1 | 44    |
| 88mm PaK 43                    | pak43                    |  850 |  20 |  60 | 1200 |  1 | 43    |
| 88mm PaK 43                    | pak43                    |  850 |  20 |  60 | 1200 |  1 | 45    |
| StuIG 33B                      | sig33b                   |  850 |  20 |  10 |  880 |  1 | 44    |
| 88mm FlaK 36                   | how_aa_2                 |  900 |  15 |  60 |  900 |  1 | 42    |
| pak43_towed                    | pak43_towed              |  940 |  25 |  60 | 1200 |  1 | 44    |
| 88mm FlaK 36 Auf Zgkw 12t      | np_sdkfz8_flak           |  950 |  15 | 450 |  900 |  1 | 42    |
| 128mm PaK 44                   | pak44                    |  950 |  20 |  60 | 1200 |  1 | 45    |
| Sturmpanzer IV 'Stupa' (Early) | brummbar_early           | 1000 |  20 |  60 |  900 |  1 | 43    |
| Sturmpanzer IV 'Stupa' (Early) | brummbar_early           | 1000 |  20 |  60 |  900 |  1 | 45    |
| Sturmpanzer IV 'Stupa' (Early) | brummbar_early           | 1050 |  20 |  60 | 1120 |  1 | 44    |
| 88mm FlaK 36                   | how_aa_2                 | 1100 |  15 |  60 |  900 |  1 | 41    |
| 88mm FlaK 36 Auf Zgkw 12t      | np_sdkfz8_flak           | 1150 |  15 | 450 |  900 |  1 | 41    |

#### Germany (Wehrmacht): Artillery (55)

| card                                      | id                  |   MP |  CP | cd |  1st | rk | years |
|-------------------------------------------|---------------------|-----:|----:|---:|-----:|---:|-------|
| 50mm GrW 36                               | light_mortar_ger    |  110 | 2.2 | 10 |   30 |  1 | 44    |
| 81mm GrW 34                               | sgrw_34_ger         |  320 |   8 | 10 |   30 |  1 | 44    |
| SdKfz 250/7                               | np_sdkfz250_7       |  370 |  13 | 10 |  320 |  1 | 41    |
| SdKfz 250/7                               | np_sdkfz250_7       |  370 |  13 | 10 |  320 |  1 | 42    |
| SdKfz 250/7                               | np_sdkfz250_7       |  370 |  13 | 10 |  320 |  1 | 43    |
| SdKfz 250/7                               | np_sdkfz250_7       |  370 |  13 | 10 |  320 |  1 | 45    |
| 105mm leFH 18M                            | lefh18              |  400 |  15 | 60 |  600 |  1 | 44    |
| SdKfz 250/7                               | np_sdkfz250_7       |  430 |  13 | 10 |  320 |  1 | 44    |
| 150mm Nebelwerfer 41                      | nebelwerfer41       |  450 |  15 | 60 |  900 |  1 | 41    |
| 150mm Nebelwerfer 41                      | nebelwerfer41       |  450 |  15 | 60 |  900 |  1 | 42    |
| 150mm Nebelwerfer 41                      | nebelwerfer41       |  450 |  15 | 60 |  900 |  1 | 43    |
| 150mm Nebelwerfer 41                      | nebelwerfer41       |  450 |  15 | 60 | 1020 |  1 | 44    |
| 150mm Nebelwerfer 41                      | nebelwerfer41       |  450 |  15 | 60 |  900 |  1 | 45    |
| lefh18_towed                              | lefh18_towed        |  490 |  20 | 60 |  600 |  1 | 44    |
| 105mm leFH 18M                            | how_b               |  500 |  15 | 60 |  900 |  1 | 41    |
| 105mm leFH 18M                            | how_b               |  500 |  15 | 60 |  900 |  1 | 42    |
| 105mm leFH 18M                            | how_b               |  500 |  15 | 60 |  900 |  1 | 43    |
| 105mm leFH 18M                            | how_b               |  500 |  15 | 60 |  900 |  1 | 45    |
| nebelwerfer41_towed                       | nebelwerfer41_towed |  525 |  20 | 60 | 1020 |  1 | 44    |
| 88mm FlaK 18                              | flak18a             |  600 |  15 | 60 |  900 |  1 | 43    |
| 88mm FlaK 18                              | flak18a             |  600 |  15 | 60 |  900 |  1 | 45    |
| Panzerwerfer                              | sdkfz4              |  650 |  25 | 60 | 1020 |  1 | 44    |
| Panzerwerfer                              | sdkfz4              |  650 |  25 | 60 | 1200 |  1 | 45    |
| 120mm sGrW 42                             | sgrw_42_ger         |  670 |  13 | 60 |  600 |  1 | 44    |
| 150mm sFH 18                              | how_a               |  750 |  20 | 60 | 1200 |  1 | 41    |
| 150mm sFH 18                              | how_a               |  750 |  20 | 60 | 1200 |  1 | 42    |
| 150mm sFH 18                              | how_a               |  750 |  20 | 60 | 1200 |  1 | 43    |
| 150mm sFH 18                              | how_a               |  750 |  20 | 60 | 1200 |  1 | 45    |
| sfh18_towed                               | sfh18_towed         |  750 |  25 | 60 | 1200 |  1 | 44    |
| 88mm FlaK 18                              | flak18a             |  900 |  15 | 60 |  900 |  1 | 42    |
| Wespe                                     | wespe               |  938 |  19 | 60 |  900 |  1 | 44    |
| Wespe                                     | wespe               | 1000 |  19 | 60 |  900 |  1 | 43    |
| Wespe                                     | wespe               | 1000 |  19 | 60 |  900 |  1 | 45    |
| Grille Ausf. M                            | grille              | 1063 |  19 | 60 |  900 |  1 | 43    |
| Grille Ausf. M                            | grille              | 1063 |  19 | 60 |  900 |  1 | 45    |
| 88mm FlaK 18                              | flak18a             | 1100 |  15 | 60 |  900 |  1 | 41    |
| 28/32cm Nebelwerfer 41                    | nebelwerfer42       | 1100 |  15 | 60 |  900 |  1 | 42    |
| 28/32cm Nebelwerfer 41                    | nebelwerfer42       | 1100 |  15 | 60 |  900 |  1 | 43    |
| 28/32cm Nebelwerfer 41                    | nebelwerfer42       | 1100 |  15 | 60 |  900 |  1 | 45    |
| 21cm Morser 18 W/ SdKfz 8                 | morser18            | 1150 |  25 | 60 | 1200 |  1 | 41    |
| 21cm Morser 18 W/ SdKfz 8                 | morser18            | 1150 |  25 | 60 | 1200 |  1 | 42    |
| 21cm Morser 18 W/ SdKfz 8                 | morser18            | 1150 |  25 | 60 | 1200 |  1 | 43    |
| 21cm Morser 18 W/ SdKfz 8                 | morser18            | 1150 |  25 | 60 | 1200 |  1 | 45    |
| 210mm Morser 18                           | morser18            | 1240 |  30 | 60 | 1200 |  1 | 44    |
| Grille Ausf. M                            | grille              | 1300 |  19 | 60 |  900 |  1 | 44    |
| 28/32cm Nebelwerfer 41                    | nebelwerfer42       | 1300 |  15 | 60 | 1200 |  1 | 44    |
| nebelwerfer42_towed                       | nebelwerfer42_towed | 1375 |  20 | 60 | 1200 |  1 | 44    |
| Hummel                                    | hummel              | 1438 |  25 | 60 | 1200 |  1 | 43    |
| Hummel                                    | hummel              | 1438 |  25 | 60 | 1200 |  1 | 45    |
| SdKfz 251/1 Wurfrahmen 40 'Stuka Zu Fuss' | np_sdkfz251_1w      | 1500 |  15 | 60 | 1200 |  1 | 41    |
| SdKfz 251/1 Wurfrahmen 40 'Stuka Zu Fuss' | np_sdkfz251_1w      | 1500 |  15 | 60 | 1200 |  1 | 42    |
| SdKfz 251/1 Wurfrahmen 40 'Stuka Zu Fuss' | np_sdkfz251_1w      | 1500 |  15 | 60 | 1200 |  1 | 43    |
| SdKfz 251/1 Wurfrahmen 40 'Stuka Zu Fuss' | np_sdkfz251_1w      | 1500 |  15 | 60 | 1320 |  1 | 44    |
| SdKfz 251/1 Wurfrahmen 40 'Stuka Zu Fuss' | np_sdkfz251_1w      | 1500 |  15 | 60 | 1200 |  1 | 45    |
| Hummel                                    | hummel              | 1600 |  25 | 60 | 1200 |  1 | 44    |

#### Germany (Wehrmacht): Light support vehicles (58)

| card                       | id             |  MP | CP | cd | 1st | rk | years |
|----------------------------|----------------|----:|---:|---:|----:|---:|-------|
| SdKfz 223                  | sdkfz223       | 150 |  5 | 10 | 320 |  1 | 44    |
| PzKpfw I Ausf. B           | pz1b           | 180 |  5 | 10 | 320 |  1 | 41    |
| PzKpfw I Ausf. B           | pz1b           | 180 |  5 | 10 | 320 |  1 | 42    |
| PzKpfw I Ausf. B           | pz1b           | 180 |  5 | 10 | 320 |  1 | 43    |
| SdKfz 223                  | sdkfz223       | 180 |  5 | 10 | 320 |  1 | 41    |
| SdKfz 223                  | sdkfz223       | 180 |  5 | 10 | 320 |  1 | 42    |
| SdKfz 223                  | sdkfz223       | 180 |  5 | 10 | 320 |  1 | 43    |
| SdKfz 250/10               | np_sdkfz250_10 | 200 |  0 | 10 | 240 |  1 | 41    |
| SdKfz 250/10               | np_sdkfz250_10 | 200 |  0 | 10 | 240 |  1 | 42    |
| SdKfz 250/10               | np_sdkfz250_10 | 200 |  0 | 10 | 240 |  1 | 43    |
| SdKfz 250/10               | np_sdkfz250_10 | 200 |  5 | 10 | 240 |  1 | 44    |
| SdKfz 250/10               | np_sdkfz250_10 | 200 |  0 | 10 | 240 |  1 | 45    |
| SdKfz 251/10               | np_sdkfz251_10 | 200 | 5* | 10 | 240 |  1 | 41    |
| SdKfz 251/10               | np_sdkfz251_10 | 200 | 5* | 10 | 240 |  1 | 42    |
| SdKfz 251/10               | np_sdkfz251_10 | 200 | 5* | 10 | 240 |  1 | 43    |
| SdKfz 251/10               | np_sdkfz251_10 | 200 | 5* | 10 | 240 |  1 | 45    |
| SdKfz 250/9                | np_sdkfz250_9  | 210 |  5 | 10 | 320 |  1 | 41    |
| SdKfz 250/9                | np_sdkfz250_9  | 210 |  5 | 10 | 320 |  1 | 42    |
| SdKfz 250/9                | np_sdkfz250_9  | 210 |  5 | 10 | 320 |  1 | 43    |
| SdKfz 250/9                | np_sdkfz250_9  | 210 |  5 | 10 | 320 |  1 | 44    |
| SdKfz 250/9                | np_sdkfz250_9  | 210 |  5 | 10 | 320 |  1 | 45    |
| SdKfz 251/17               | np_sdkfz251_17 | 220 |  5 | 10 | 320 |  1 | 41    |
| SdKfz 251/17               | np_sdkfz251_17 | 220 |  5 | 10 | 320 |  1 | 42    |
| SdKfz 251/17               | np_sdkfz251_17 | 220 |  5 | 10 | 320 |  1 | 43    |
| SdKfz 251/17               | np_sdkfz251_17 | 220 |  5 | 10 | 320 |  1 | 45    |
| Flakpanzer I               | pz1            | 220 |  5 | 10 | 360 |  1 | 41    |
| Flakpanzer I               | pz1            | 220 |  5 | 10 | 360 |  1 | 42    |
| Flakpanzer I               | pz1            | 220 |  5 | 10 | 360 |  1 | 43    |
| PzKpfw II Ausf. L 'Luchs'  | pz2l           | 220 |  5 | 10 | 420 |  1 | 44    |
| SdKfz 222                  | sdkfz222       | 220 |  5 | 10 | 380 |  1 | 44    |
| SdKfz 231                  | np_sdkfz231    | 230 |  5 | 10 | 400 |  1 | 41    |
| SdKfz 222                  | sdkfz222       | 230 |  5 | 10 | 380 |  1 | 41    |
| SdKfz 222                  | sdkfz222       | 230 |  5 | 10 | 380 |  1 | 42    |
| SdKfz 222                  | sdkfz222       | 230 |  5 | 10 | 380 |  1 | 43    |
| SdKfz 234/1                | np_sdkfz234_1  | 250 |  5 | 10 | 420 |  1 | 45    |
| PzKpfw II Ausf. F          | pz2f           | 250 |  5 | 10 | 420 |  1 | 41    |
| PzKpfw II Ausf. F          | pz2f           | 250 |  5 | 10 | 420 |  1 | 42    |
| PzKpfw II Ausf. F          | pz2f           | 250 |  5 | 10 | 420 |  1 | 43    |
| PzKpfw II Ausf. L 'Luchs'  | pz2l           | 250 |  5 | 10 | 420 |  1 | 43    |
| PzKpfw II Ausf. L 'Luchs'  | pz2l           | 250 |  5 | 10 | 420 |  1 | 45    |
| Flakpanzer IV 'Wirbelwind' | welberwind     | 250 | 10 | 30 | 420 |  1 | 44    |
| SdKfz 234/1                | np_sdkfz234_1  | 265 |  5 | 10 | 420 |  1 | 44    |
| SdKfz 251/9                | np_sdkfz251_9  | 280 |  5 | 10 | 320 |  1 | 41    |
| SdKfz 251/9                | np_sdkfz251_9  | 280 |  5 | 10 | 320 |  1 | 42    |
| SdKfz 251/9                | np_sdkfz251_9  | 280 |  5 | 10 | 320 |  1 | 43    |
| SdKfz 251/9                | np_sdkfz251_9  | 280 |  5 | 10 | 370 |  1 | 44    |
| SdKfz 251/9                | np_sdkfz251_9  | 280 |  5 | 10 | 320 |  1 | 45    |
| PzKpfw 38(t) Ausf. B       | pzkpfw38t_b    | 280 |  5 | 10 | 460 |  1 | 42    |
| PzKpfw 38(t) Ausf. B       | pzkpfw38t_b    | 280 |  5 | 10 | 460 |  1 | 43    |
| Flakpanzer IV 'Ostwind'    | ostwind        | 300 | 10 | 30 | 550 |  1 | 44    |
| SdKfz 234/2 'Puma'         | sdkfz234       | 300 | 10 | 10 | 530 |  1 | 44    |
| SdKfz 234/2 'Puma'         | sdkfz234       | 300 | 10 | 10 | 460 |  1 | 45    |
| Flakpanzer IV 'Wirbelwind' | welberwind     | 300 | 10 | 30 | 519 |  1 | 45    |
| SdKfz 234/3                | np_sdkfz234_3  | 315 |  5 | 10 | 530 |  1 | 44    |
| SdKfz 234/3                | np_sdkfz234_3  | 350 |  5 | 10 | 460 |  1 | 45    |
| Flakpanzer IV 'Ostwind'    | ostwind        | 350 | 10 | 30 | 579 |  1 | 45    |
| PzKpfw 38(t) Ausf. B       | pzkpfw38t_b    | 350 |  5 | 10 | 460 |  1 | 41    |
| SdKfz 234/4                | np_sdkfz234_4  | 500 | 10 | 10 | 500 |  1 | 45    |

#### Germany (Wehrmacht): Tanks (41)

| card                                      | id           |   MP |  CP |  cd |  1st | rk | years |
|-------------------------------------------|--------------|-----:|----:|----:|-----:|---:|-------|
| PzKpfw III Ausf. M                        | pz3_m        |  270 |  15 |  10 |  630 |  1 | 44    |
| PzKpfw III Ausf. E                        | pz3e         |  350 |  10 |  10 |  500 |  1 | 41    |
| PzKpfw III Ausf. J                        | pz3j         |  350 |  15 |  10 |  480 |  1 | 42    |
| PzKpfw III Ausf. L                        | pz3_l        |  370 |  15 |  10 |  500 |  1 | 43    |
| PzKpfw III Ausf. N                        | pz3n         |  370 |  15 |  10 |  630 |  1 | 44    |
| PzKpfw III Ausf. M                        | pz3_m        |  380 |  15 |  10 |  500 |  1 | 43    |
| PzKpfw III Ausf. N                        | pz3n         |  380 |  15 |  10 |  500 |  1 | 43    |
| PzKpfw III Ausf. J1                       | pz3          |  400 |  15 |  10 |  580 |  1 | 42    |
| PzKpfw IV Ausf. F1                        | pz4e         |  400 |  15 |  10 |  580 |  1 | 42    |
| PzKpfw IV Ausf. H                         | pz4h_seqx2   |  400 |  20 |  10 |  950 |  1 | 44    |
| PzKpfw III Ausf. L                        | pz3_l        |  425 |  15 |  10 |  660 |  1 | 42    |
| PzKpfw IV Ausf. D                         | pz4d         |  425 |  15 |  10 |  700 |  1 | 41    |
| PzKpfw III Ausf. M                        | pz3_m        |  450 |  15 |  10 |  720 |  1 | 42    |
| PzKpfw III Ausf. F                        | pz3f         |  450 |  10 |  10 |  700 |  1 | 41    |
| PzKpfw III Ausf. N                        | pz3n_42      |  450 |  15 |  10 |  720 |  1 | 42    |
| Flammpanzer III                           | pz3_m_flamer |  480 |  15 | 500 |  500 |  1 | 43    |
| Flammpanzer III                           | pz3_m_flamer |  480 |  15 | 900 |  900 |  1 | 44    |
| PzKpfw IV Ausf. F2                        | pz4f         |  480 |  15 |  10 |  600 |  1 | 43    |
| PzKpfw III Ausf. J                        | pz3j         |  500 |  15 |  10 |  780 |  1 | 41    |
| PzKpfw IV Ausf. F1                        | pz4e         |  500 |  15 |  10 |  820 |  1 | 41    |
| PzKpfw IV Ausf. G                         | pz4g         |  500 | 20* |  10 |  660 |  1 | 43    |
| PzKpfw IV Ausf. H                         | pz4h_seq     |  500 |  20 |  10 |  950 |  1 | 44    |
| PzKpfw IV Ausf. J                         | pz4j         |  500 |  20 |  10 |  660 |  1 | 45    |
| PzKpfw IV Ausf. F2                        | pz4f         |  540 |  15 |  10 |  800 |  1 | 42    |
| PzKpfw III Ausf. J1                       | pz3          |  550 |  15 |  10 |  860 |  1 | 41    |
| PzKpfw IV Ausf. H                         | pz4h         |  550 |  20 |  10 |  900 |  1 | 43    |
| PzKpfw IV Ausf. H                         | pz4h         |  550 |  20 |  10 |  660 |  1 | 45    |
| PzKpfw IV Ausf. G                         | pz4g_42      |  580 |  18 |  10 |  900 |  1 | 42    |
| PzKpfw VI Tiger Ausf. E                   | pz6e         | 1250 |  30 | 600 | 1200 |  1 | 45    |
| PzKpfw VI Tiger Ausf. E                   | pz6e         | 1300 |  30 | 600 | 1752 |  1 | 44    |
| PzKpfw V Panther Ausf. G                  | pz5g         | 1325 |  30 |  60 | 1500 |  1 | 44    |
| PzKpfw VI Tiger Ausf. H                   | pz6h         | 1450 |  30 | 600 | 1320 |  1 | 43    |
| PzKpfw V Panther Ausf. G                  | pz5g         | 1500 |  30 |  60 | 1200 |  1 | 45    |
| PzKpfw VI Tiger Ausf. E                   | pz6e         | 1550 |  30 | 600 | 1320 |  1 | 43    |
| PzKpfw V Panther Ausf. D                  | pz5d         | 1700 |  30 | 120 | 1320 |  1 | 43    |
| PzKpfw V Panther Ausf. A                  | pz5a         | 1750 | 20* | 120 | 1320 |  1 | 43    |
| PzKpfw VI Tiger Ausf. H                   | pz6h         | 2000 |  30 | 300 | 1500 |  1 | 42    |
| PzKpfw VI Tiger Ausf. B 'Porsche Turret'  | sdkfz182b    | 2200 |  40 | 120 | 2160 |  1 | 44    |
| PzKpfw VI Tiger Ausf. B 'Porsche Turret'  | sdkfz182b    | 2200 |  40 | 120 | 1800 |  1 | 45    |
| PzKpfw VI Tiger Ausf. B 'Henschel Turret' | pz6bh        | 2350 |  40 | 120 | 2160 |  1 | 44    |
| PzKpfw VI Tiger Ausf. B 'Henschel Turret' | pz6bh        | 2750 |  40 | 120 | 1800 |  1 | 45    |

#### Germany (Wehrmacht): Tank destroyers and assault guns (34)

| card                                  | id                |   MP | CP |  cd |  1st | rk | years |
|---------------------------------------|-------------------|-----:|---:|----:|-----:|---:|-------|
| StuG III Ausf. E                      | stug3e            |  375 | 15 |  10 |  580 |  1 | 42    |
| Marder III Ausf. M                    | marder_3m         |  425 | 12 |  10 |  750 |  1 | 44    |
| StuG III Ausf. E                      | stug3e            |  475 | 15 |  10 |  780 |  1 | 41    |
| Flammpanzer 38                        | flammpz38         |  500 | 15 | 700 |  700 |  1 | 45    |
| Jagdpanzer IV L/48                    | jagdpanzer_iv_l48 |  500 | 20 |  10 |  950 |  1 | 44    |
| Jagdpanzer IV L/48                    | jagdpanzer_iv_l48 |  500 | 20 |  10 |  760 |  1 | 45    |
| Marder III Ausf. M                    | marder_3m         |  500 | 12 |  10 |  600 |  1 | 43    |
| Marder III Ausf. M                    | marder_3m         |  500 | 12 |  10 |  600 |  1 | 45    |
| SdKfz 234/4                           | np_sdkfz234_4     |  500 | 10 |  10 |  630 |  1 | m     |
| StuG III Ausf. F                      | stug3f            |  500 | 15 |  10 |  600 |  1 | 43    |
| Marder III Ausf. H                    | marder_3h         |  525 | 12 |  10 |  600 |  1 | 43    |
| Marder III Ausf. H                    | marder_3h         |  550 | 12 |  10 |  760 |  1 | 42    |
| StuG III Ausf. G                      | stug3g            |  550 | 15 |  10 |  760 |  1 | 45    |
| StuG III Ausf. G                      | stug3g_seq        |  550 | 15 |  10 |  950 |  1 | 44    |
| StuG IV Ausf. G                       | stug4g            |  550 | 15 |  10 |  760 |  1 | 45    |
| StuG III Ausf. F                      | stug3f            |  560 | 15 |  10 |  800 |  1 | 42    |
| Jagdpanzer 38(t) Hetzer               | hetzer            |  600 | 15 |  10 |  880 |  1 | 44    |
| StuG III Ausf. F/8                    | stug3f_8          |  600 | 15 |  10 |  650 |  1 | 43    |
| Jagdpanzer 38(t) Hetzer               | hetzer            |  650 | 15 |  10 |  700 |  1 | 45    |
| StuG III Ausf. G                      | stug3g            |  650 | 15 |  10 |  700 |  1 | 43    |
| StuG III Ausf. F/8                    | stug3f_8          |  700 | 15 |  10 |  900 |  1 | 42    |
| 2x StuG III Ausf. G                   | stug3g_seqx2      |  825 | 30 |  10 |  950 |  1 | 44    |
| Jagdpanzer IV L/70                    | jagdpanzer_iv     | 1100 | 30 |  60 | 1500 |  1 | 44    |
| Jagdpanzer IV L/70                    | jagdpanzer_iv     | 1100 | 30 |  60 | 1200 |  1 | 45    |
| Panzerjager Nashorn                   | nashorn           | 1300 | 30 |  60 | 1900 |  1 | 44    |
| Panzerjager Nashorn                   | nashorn           | 1400 | 30 |  60 | 1620 |  1 | 45    |
| Panzerjager Nashorn                   | nashorn           | 1500 | 30 |  60 | 1680 |  1 | 43    |
| Jagdpanzer V Jagdpanther              | jagdpanther       | 1750 | 30 | 850 | 1998 |  1 | 44    |
| Jagdpanzer V Jagdpanther              | jagdpanther       | 1950 | 30 | 850 | 1700 |  1 | 45    |
| Panzerjager Tiger (P) 'Elefant'       | elefant           | 2100 | 40 | 850 | 1998 |  1 | 44    |
| Panzerjager Tiger (P) 'Elefant'       | elefant           | 2100 | 40 | 850 | 1700 |  1 | 45    |
| Panzerjager Tiger Ausf. B 'Jagdtiger' | jagdtiger         | 2400 | 40 | 900 | 1800 |  1 | 45    |
| Panzerjager Tiger (P) 'Elefant'       | elefant           | 2500 | 40 | 900 | 1800 |  1 | 43    |
| Panzerjager Tiger Ausf. B 'Jagdtiger' | jagdtiger         | 2750 | 40 | 900 | 2160 |  1 | 44    |

#### Germany (Wehrmacht): Special units (hero points) (43)

| card                         | id                                |   MP |    CP |   cd |  1st | rk | years |
|------------------------------|-----------------------------------|-----:|------:|-----:|-----:|---:|-------|
| Goliath                      | goliath_hero                      |  1sp |     5 |  120 |  180 |  1 | 42    |
| Goliath                      | goliath_hero                      |  1sp |     5 |  120 |  180 |  1 | 43    |
| Goliath                      | goliath_hero                      |  1sp |     5 |  120 |  180 |  1 | 45    |
| Veteran MG42 Lafette         | veteran_mg42_lafette_hero         |  1sp |     7 |  120 |  180 |  1 | 44    |
| Goliath                      | goliath_hero                      |  2sp |    15 |  120 |  180 |  1 | 44    |
| 50mm PaK 38 [Elite]          | pak38_elite                       |  3sp |    10 |  200 |  300 |  1 | 44    |
| Volksgrenadier Sturm Platoon | volksgrenadier_sturm_platoon_hero |  3sp | 17.53 |  200 |  300 |  1 | 44    |
| Kugelblitz                   | kblitz                            |  4sp |    15 |  345 |  569 |  1 | 44    |
| Marder III Ausf. M           | marder_iii_ausf_m_hero            |  4sp |    12 |  345 |  569 |  1 | 44    |
| Marder III Ausf. M           | marder_iii_ausf_m_hero            |  4sp |    12 |  360 |  540 |  1 | 45    |
| Sturmkampfgruppe             | sturmkampfgruppe_hero             |  4sp |    15 |  480 |  720 |  1 | 41    |
| Sturmkampfgruppe             | sturmkampfgruppe_hero             |  4sp |    15 |  480 |  720 |  1 | 42    |
| Sturmkampfgruppe             | sturmkampfgruppe_hero             |  4sp |    15 |  480 |  720 |  1 | 43    |
| Sturmkampfgruppe             | sturmkampfgruppe_hero             |  4sp |    15 |  480 |  720 |  1 | 45    |
| Marder III Ausf. M           | marder_iii_ausf_m_hero            |  5sp |    12 |  360 |  540 |  1 | 42    |
| Marder III Ausf. M           | marder_iii_ausf_m_hero            |  5sp |    12 |  360 |  540 |  1 | 43    |
| StuH 42                      | stuh_42_hero                      |  5sp |    20 |  600 |  900 |  1 | 43    |
| StuH 42                      | stuh_42_hero                      |  5sp |    20 |  880 |  880 |  1 | 44    |
| StuH 42                      | stuh_42_hero                      |  5sp |    20 |  600 |  900 |  1 | 45    |
| 2x PzKpfw IV Ausf. H         | dual_pzkpfw_ivh_hero              |  6sp |    40 |  633 |  950 |  1 | 44    |
| Sturmkampfgruppe             | sturmkampfgruppe_hero             |  6sp | 64.16 |  540 |  810 |  1 | 44    |
| Two FlaK-18 Artillery Guns   | two_flak_18_artillery_guns_hero   |  7sp |    40 |  600 |  900 |  1 | 44    |
| PaK 44 W/ SdKfz 8            | pak_44_w_sdkfz_8_hero             |  9sp |    25 |  900 | 1350 |  1 | 44    |
| PaK 44 W/ SdKfz 8            | pak_44_w_sdkfz_8_hero             |  9sp |    20 |  900 | 1350 |  1 | 45    |
| 2x PzKpfw IV Ausf. H         | dual_pzkpfw_ivh_hero              | 10sp |    40 |  650 |  975 |  1 | 45    |
| PaK 44 W/ SdKfz 8            | pak_44_w_sdkfz_8_hero             | 10sp |    20 |  900 | 1350 |  1 | 43    |
| Two FlaK-18 Artillery Guns   | two_flak_18_artillery_guns_hero   | 10sp |    30 |  650 |  975 |  1 | 41    |
| Two FlaK-18 Artillery Guns   | two_flak_18_artillery_guns_hero   | 10sp |    30 |  650 |  975 |  1 | 42    |
| Two FlaK-18 Artillery Guns   | two_flak_18_artillery_guns_hero   | 10sp |    30 |  650 |  975 |  1 | 43    |
| Two FlaK-18 Artillery Guns   | two_flak_18_artillery_guns_hero   | 10sp |    30 |  650 |  975 |  1 | 45    |
| Karl Gerat 'Thor'            | karlthor                          | 12sp |   31* |  540 | 1199 |  1 | 41    |
| Karl Gerat 'Thor'            | karlthor                          | 12sp |   31* |  540 | 1199 |  1 | 42    |
| Karl Gerat 'Thor'            | karlthor                          | 12sp |   31* |  540 | 1199 |  1 | 43    |
| Karl Gerat 'Thor'            | karlthor                          | 12sp |   31* |  540 | 1199 |  1 | 45    |
| Veteran Tiger                | veteran_tiger_hero                | 13sp |    30 | 1140 | 1710 |  1 | 45    |
| Sturmtiger                   | sturmtiger_hero                   | 14sp |    30 | 1000 | 1500 |  1 | 44    |
| Veteran Panther              | veteran_panther_hero              | 14sp |    30 | 1100 | 1890 |  1 | 44    |
| Veteran Tiger                | veteran_tiger_hero                | 14sp |    30 |  950 | 1891 |  1 | 44    |
| Veteran Tiger                | veteran_tiger_hero                | 15sp |    30 | 1140 | 1710 |  1 | 43    |
| Sturmtiger                   | sturmtiger_hero                   | 16sp |    30 | 1000 | 1500 |  1 | 45    |
| Veteran Panther              | veteran_panther_hero              | 16sp |    30 | 1200 | 1800 |  1 | 45    |
| Tiger II Ace                 | tiger_ii_ace_hero                 | 20sp |    70 | 1500 | 2250 |  1 | -     |
| Tiger II Ace                 | tiger_ii_ace_hero                 | 20sp |    70 | 1600 | 2160 |  1 | 44    |

### 4.2 Germany (Waffen-SS) (ger_ss): 500 cards

Files: squads_44.set, squads_41.set, squads_42.set, squads_43.set, vehicles_41.set, vehicles_42.set, vehicles_43.set,
vehicles_45.set, vehicles_44.set

#### Germany (Waffen-SS): Infantry squads (57)

| card                                              | id               |  MP |    CP |  cd | 1st | rk | years |
|---------------------------------------------------|------------------|----:|------:|----:|----:|---:|-------|
| SS Support Crew                                   | vehic_supporter  |  25 |     2 |   0 |   0 |  1 | 44-45 |
| SS Mine Disposal Experts                          | sappers          |  50 |     2 |   0 |   0 |  1 | 41    |
| SS Mine Disposal Experts                          | sappers          |  50 |     2 |   0 |   0 |  1 | 42    |
| SS Mine Disposal Experts                          | sappers          |  50 |     2 |   0 |   0 |  1 | 43    |
| SS Support Crew                                   | vehic_supporter  |  50 |     1 |   0 |   0 |  1 | 41    |
| SS Support Crew                                   | vehic_supporter  |  50 |     1 |   0 |   0 |  1 | 42    |
| SS Support Crew                                   | vehic_supporter  |  50 |     1 |   0 |   0 |  1 | 43    |
| SS Mine Disposal Experts                          | sappers          |  70 |     1 |   0 |   0 |  1 | 44-45 |
| SS Tank Crew                                      | tankmans         |  80 |     0 |   0 |   0 |  1 | 41    |
| SS Tank Crew                                      | tankmans         |  80 |     0 |   0 |   0 |  1 | 42    |
| SS Tank Crew                                      | tankmans         |  80 |     0 |   0 |   0 |  1 | 43    |
| SS Tank Crew                                      | tankmans         |  80 |     5 |   0 |   0 |  1 | 44-45 |
| Waffen-SS 'SS-VT' Squad 1944                      | ssvts_44         |  89 |  2.65 | 120 |   0 |  1 | 44-45 |
| Waffen-SS 'SS-VT' Squad 1944                      | ssvts_44         |  90 |   4.5 | 150 |   0 |  1 | -     |
| Kosaken Squad                                     | kosaken_44       |  93 |  2.55 | 120 |   0 |  1 | 44-45 |
| Waffen-SS 'SS-VT' Squad 1941                      | ssvts_41         |  97 |     5 | 150 |   0 |  1 | 41    |
| Waffen-SS 'SS-VT' Squad 1941                      | ssvts_41         |  97 |     5 | 150 |   0 |  1 | 42    |
| Waffen-SS 'SS-VT' Squad 1941                      | ssvts_41         |  97 |     5 | 150 |   0 |  1 | 43    |
| SS Combat Engineers (AP Mines)                    | ap_miners        | 100 |     4 |   0 |   0 | 20 | 41    |
| SS Combat Engineers (AP Mines)                    | ap_miners        | 100 |     4 |   0 |   0 | 20 | 42    |
| SS Combat Engineers (AP Mines)                    | ap_miners        | 100 |     4 |   0 |   0 | 20 | 43    |
| SS Combat Engineers (AP Mines)                    | ap_miners        | 100 |     2 |   0 |   0 | 20 | 44-45 |
| Veteran SS Tank Crew                              | elite_tankmans   | 100 |     1 |   0 |   0 |  1 | 44-45 |
| Veteran SS Tank Crew                              | elite_tankmans   | 130 |     0 |   0 |   0 |  1 | 41    |
| Veteran SS Tank Crew                              | elite_tankmans   | 130 |     0 |   0 |   0 |  1 | 42    |
| Veteran SS Tank Crew                              | elite_tankmans   | 130 |     0 |   0 |   0 |  1 | 43    |
| SS-Gebirgsjager Squad 'Prinz Eugen' 1944          | gebirgs_44       | 133 | 12.87 |   0 |   0 |  1 | 44-45 |
| SS Combat Engineers (AT Mines)                    | at_miners        | 150 |     4 |   0 |   0 | 25 | 41    |
| SS Combat Engineers (AT Mines)                    | at_miners        | 150 |     4 |   0 |   0 | 25 | 42    |
| SS Combat Engineers (AT Mines)                    | at_miners        | 150 |     4 |   0 |   0 | 25 | 43    |
| SS Combat Engineers (AT Mines)                    | at_miners        | 150 |     2 |   0 |   0 | 25 | 44-45 |
| SS-Grenadier Squad 1941                           | grenadiers_41    | 152 |  12.5 |   0 |   0 |  1 | 41    |
| SS-Gebirgsjager Squad 'Prinz Eugen' 1942          | gebirgs_42       | 153 | 13.75 |   0 |   0 |  1 | 42    |
| SS-Gebirgsjager CQC Squad 'Prinz Eugen'           | gebirgs_cqc_44   | 165 | 13.07 | 240 |   0 |  1 | 44-45 |
| SS-Gebirgsjager Squad 'Prinz Eugen' 1943          | gebirgs_43       | 166 | 13.75 |   0 |   0 |  1 | 43    |
| SS-Grenadier Squad 1942                           | grenadiers_42    | 177 |  12.5 |   0 |   0 |  1 | 42    |
| SS-Grenadier Squad 1943                           | grenadiers_43    | 186 |  12.5 |   0 |   0 |  1 | 43    |
| SS-Grenadier Squad 1944                           | grenadiers_44    | 189 |    14 |   0 |   0 |  1 | 44-45 |
| SS-Panzergrenadier Squad 1941                     | pzgrens_41       | 190 |  12.5 |   0 |   0 |  1 | 41    |
| SS-Sturmgrenadier Squad                           | sturmgrens       | 204 | 17.84 |  60 |   0 |  1 | 44-45 |
| SS-Panzergrenadier Squad 1942                     | pzgrens_42       | 215 |  12.5 |   0 |   0 |  1 | 42    |
| SS-Panzergrenadier Squad 1943                     | pzgrens_43       | 215 |  12.5 |   0 |   0 |  1 | 43    |
| SS-Panzergrenadier Squad 1944                     | pzgrens_44       | 225 | 15.66 |  60 |   0 |  1 | 44-45 |
| SS-Pioneer Squad                                  | sturmpios        | 253 | 13.35 |  60 |   0 |  1 | 44-45 |
| SS-Fallschirmjager Squad                          | elites_44        | 262 | 18.85 |  60 |  30 |  1 | 44-45 |
| Veteran SS-Panzergrenadier Squad 'Totenkopf' 1941 | tk_pzgrens_41    | 268 |  16.5 | 300 |   0 |  1 | 41    |
| Mechanized Panzergrenadier Squad                  | pzgren_mech      | 275 | 21.66 |  60 |  60 |  1 | 44-45 |
| SS-Sturmgrenadier Heavy Squad                     | sturmgrens_heavy | 285 | 17.59 |  60 |   0 |  1 | 44-45 |
| Veteran SS-Panzergrenadier Squad 'Totenkopf' 1942 | tk_pzgrens_42    | 288 |  16.5 | 300 |   0 |  1 | 42    |
| Veteran SS-Panzergrenadier Squad 'Totenkopf' 1943 | tk_pzgrens_43    | 288 |  16.5 | 300 |   0 |  1 | 43    |
| Elite SS-Panzergrenadier Squad 'LSSAH' 1941       | lssah_pzgrens_41 | 301 | 19.25 | 360 |   0 |  1 | 41    |
| Paradropped SS-Fallschirmjager Squad              | elites_44_drop   | 315 | 18.85 | 900 | 900 |  1 | 44-45 |
| Elite SS-Panzergrenadier Squad 'LSSAH' 1942       | lssah_pzgrens_42 | 321 | 19.25 | 360 |   0 |  1 | 42    |
| Veteran SS-Panzergrenadier Squad 'Totenkopf' 1944 | tk_pzgrens_44    | 325 | 27.74 |  60 |   0 |  1 | 44-45 |
| Elite SS-Panzergrenadier Squad 'LSSAH' 1943       | lssah_pzgrens_43 | 367 | 19.25 | 360 |   0 |  1 | 43    |
| Elite SS-Panzergrenadier Squad 'LSSAH' 1944       | lssah_pzgrens_44 | 395 | 33.85 |  60 |   0 |  1 | 44-45 |
| Mechanized Elite SS-Panzergrenadier Squad 'LSSAH' | lssah_mech       | 445 | 39.35 |  60 |   0 |  1 | 44-45 |

#### Germany (Waffen-SS): Specialized soldiers (57)

| card                                             | id                 | MP |   CP |   cd |     1st | rk | years |
|--------------------------------------------------|--------------------|---:|-----:|-----:|--------:|---:|-------|
| SS Officer                                       | officers_40        |  0 |  -40 | 1800 | 4320000 |  1 | 44-45 |
| SS Officer                                       | officers           |  0 |  -20 |  150 |     150 |  1 | 41    |
| SS Officer                                       | officers           |  0 |  -20 |  150 |     150 |  1 | 42    |
| SS Officer                                       | officers           |  0 |  -20 |  150 |     150 |  1 | 43    |
| SS Officer                                       | officers           |  0 |  -40 |    1 |     600 |  1 | 44-45 |
| Karabiner 98k Rifleman                           | riflemans2         | 12 | 1.25 |   10 |       0 |  1 | 41    |
| Karabiner 98k Rifleman                           | riflemans2         | 12 | 1.25 |   10 |       0 |  1 | 42    |
| Karabiner 98k Rifleman                           | riflemans2         | 12 | 1.25 |   10 |       0 |  1 | 43    |
| Karabiner 98k Rifleman                           | riflemans2         | 12 | 1.34 |   10 |       0 |  1 | 44-45 |
| MP40 SMG                                         | smgs2_40           | 16 | 1.25 |   10 |       0 |  1 | 41    |
| MP40 SMG                                         | smgs2_40           | 16 | 1.25 |   10 |       0 |  1 | 42    |
| MP40 SMG                                         | smgs2_40           | 16 | 1.25 |   10 |       0 |  1 | 43    |
| MP40 SMG                                         | smgs2_40           | 16 | 1.44 |   10 |       0 |  1 | 44-45 |
| G41 Grenadier                                    | grenadier_sa_41    | 17 | 1.25 |   30 |       0 |  1 | 41    |
| G41 Grenadier                                    | grenadier_sa_41    | 17 | 1.25 |   30 |       0 |  1 | 42    |
| G43 Grenadier                                    | grenadier_sa       | 17 | 1.25 |   30 |       0 |  1 | 43    |
| G43 Grenadier                                    | grenadier_sa       | 17 | 1.54 |   30 |       0 |  1 | 44-45 |
| StG44 Grenadier                                  | grenadier_stg      | 24 | 2.05 |   30 |       0 |  1 | 44-45 |
| SS Panzerfaust Team                              | bazooker3          | 31 | 3.22 |    0 |       0 |  1 | 44-45 |
| SS Flamethrower Team                             | flamers            | 54 |    2 |  150 |     150 |  1 | 41    |
| SS Flamethrower Team                             | flamers            | 54 |    2 |  150 |     150 |  1 | 42    |
| SS Flamethrower Team                             | flamers            | 54 |    2 |  150 |     150 |  1 | 43    |
| SS Flamethrower Team                             | flamers            | 54 | 1.64 |   60 |       0 |  1 | 44-45 |
| SS-Grenadier MG34 Team                           | mg2                | 59 |  2.5 |   90 |       0 |  1 | 41    |
| SS-Grenadier MG34 Team                           | mg2                | 59 |  2.5 |   90 |       0 |  1 | 42    |
| SS-Grenadier MG34 Team                           | mg2                | 59 |  2.5 |   90 |       0 |  1 | 43    |
| SS-Grenadier MG34 Team                           | mg2                | 59 | 3.68 |   60 |       0 |  1 | 44-45 |
| SS PzB 39 AT-Rifle Team                          | at_rifles          | 68 | 2.88 |    0 |       0 |  1 | 44-45 |
| SS Panzerschreck Team                            | bazookers          | 68 |    2 |    0 |       0 |  1 | 43    |
| SS Panzerschreck Team                            | bazookers          | 68 | 2.78 |    0 |       0 |  1 | 44-45 |
| SS-Grenadier MG42 Team                           | mgs2               | 69 |  2.5 |   90 |       0 |  1 | 42    |
| SS-Grenadier MG42 Team                           | mgs2               | 69 |  2.5 |   90 |       0 |  1 | 43    |
| SS-Grenadier MG42 Team                           | mgs2               | 69 | 3.68 |   60 |       0 |  1 | 44-45 |
| SS PzB 39 AT-Rifle Team                          | at_rifles          | 70 |    2 |    0 |       0 |  1 | 41    |
| SS PzB 39 AT-Rifle Team                          | at_rifles          | 70 |    2 |    0 |       0 |  1 | 42    |
| SS PzB 39 AT-Rifle Team                          | at_rifles          | 70 |    2 |    0 |       0 |  1 | 43    |
| Veteran SS-Panzergrenadier 'Totenkopf' MG34 Team | tk_pzgren_mg_39    | 75 |  4.5 |  260 |      26 |  1 | 41    |
| Veteran SS-Panzergrenadier 'Totenkopf' MG34 Team | tk_pzgren_mg_39    | 75 |  4.5 |  260 |      26 |  1 | 42    |
| Veteran SS-Panzergrenadier 'Totenkopf' MG34 Team | tk_pzgren_mg_39    | 75 |  4.5 |  260 |      26 |  1 | 43    |
| Veteran SS-Panzergrenadier 'Totenkopf' MG34 Team | tk_pzgren_mg_39    | 75 | 7.37 |   60 |       0 |  1 | 44-45 |
| G43 Sniper                                       | sniper3            | 79 |    5 |  150 |     150 |  1 | -     |
| G43 Sniper                                       | sniper3            | 79 |    5 |  150 |     150 |  1 | 43    |
| G43 Sniper                                       | sniper3            | 79 | 3.34 |   60 |       0 |  1 | 44-45 |
| Karabiner 98k Sniper                             | snipers            | 79 |    5 |  150 |     150 |  1 | 41    |
| Karabiner 98k Sniper                             | snipers            | 79 |    5 |  150 |     150 |  1 | 42    |
| Karabiner 98k Sniper                             | snipers            | 79 |    5 |  150 |     150 |  1 | 43    |
| Karabiner 98k Sniper                             | snipers            | 79 | 3.34 |   60 |       0 |  1 | 44-45 |
| Elite Panzergrenadier 'LSSAH' MG34 Team          | lssah_pzgren_mg_39 | 82 | 5.25 |  300 |      30 |  1 | 41    |
| Elite Panzergrenadier 'LSSAH' MG34 Team          | lssah_pzgren_mg_39 | 82 | 5.25 |  300 |      30 |  1 | 42    |
| Elite Panzergrenadier 'LSSAH' MG34 Team          | lssah_pzgren_mg_39 | 82 | 5.25 |  300 |      30 |  1 | 43    |
| Elite Panzergrenadier 'LSSAH' MG34 Team          | lssah_pzgren_mg_39 | 82 | 9.24 |   60 |       0 |  1 | 44-45 |
| Veteran SS-Panzergrenadier 'Totenkopf' MG42 Team | tk_pzgren_mg       | 85 |  4.5 |  260 |      26 |  1 | 42    |
| Veteran SS-Panzergrenadier 'Totenkopf' MG42 Team | tk_pzgren_mg       | 85 |  4.5 |  260 |      26 |  1 | 43    |
| Veteran SS-Panzergrenadier 'Totenkopf' MG42 Team | tk_pzgren_mg       | 87 | 7.37 |   60 |       0 |  1 | 44-45 |
| Elite Panzergrenadier 'LSSAH' MG42 Team          | lssah_pzgren_mg    | 92 | 5.25 |  300 |      30 |  1 | 42    |
| Elite Panzergrenadier 'LSSAH' MG42 Team          | lssah_pzgren_mg    | 92 | 5.25 |  300 |      30 |  1 | 43    |
| Elite Panzergrenadier 'LSSAH' MG42 Team          | lssah_pzgren_mg    | 92 | 9.24 |   60 |       0 |  1 | 44-45 |

#### Germany (Waffen-SS): Transport and supply (67)

| card                               | id                      |  MP |  CP |  cd | 1st | rk | years |
|------------------------------------|-------------------------|----:|----:|----:|----:|---:|-------|
| Infantry Ammunition Crate (German) | ammo_box_ger_inf_ss     |  25 |   1 |   0 |   0 |  1 | 41    |
| Infantry Ammunition Crate (German) | ammo_box_ger_inf_ss     |  25 |   1 |   0 |   0 |  1 | 42    |
| Infantry Ammunition Crate (German) | ammo_box_ger_inf_ss     |  25 |   1 |   0 |   0 |  1 | 43    |
| Infantry Ammunition Crate (German) | ammo_box_ger_inf_ss     |  25 |   1 |   0 |   0 |  1 | 45    |
| Infantry Ammunition Crate (German) | ammo_box_ger_inf_ss     |  30 |   2 |   0 |   0 |  1 | 44    |
| Heavy Ammunition Crate (German)    | ammo_box_ger_art_ss     |  75 |   1 |   0 |   0 |  1 | 41    |
| Heavy Ammunition Crate (German)    | ammo_box_ger_art_ss     |  75 |   1 |   0 |   0 |  1 | 42    |
| Heavy Ammunition Crate (German)    | ammo_box_ger_art_ss     |  75 |   1 |   0 |   0 |  1 | 43    |
| Heavy Ammunition Crate (German)    | ammo_box_ger_art_ss     |  75 |   2 |   0 |   0 |  1 | 44    |
| Heavy Ammunition Crate (German)    | ammo_box_ger_art_ss     |  75 |   1 |   0 |   0 |  1 | 45    |
| Special Ammunition Crate (German)  | ammo_box_ger_special_ss | 100 |   1 | 300 | 300 |  1 | 41    |
| Special Ammunition Crate (German)  | ammo_box_ger_special_ss | 100 |   1 | 300 | 300 |  1 | 42    |
| Special Ammunition Crate (German)  | ammo_box_ger_special_ss | 100 |   1 | 300 | 300 |  1 | 43    |
| Special Ammunition Crate (German)  | ammo_box_ger_special_ss | 100 |   1 | 300 | 300 |  1 | 45    |
| Opel Blitz 3.6                     | blitz3_6_ss             | 100 |   1 |   0 |   0 |  1 | 41    |
| Opel Blitz 3.6                     | blitz3_6_ss             | 100 |   1 |   0 |   0 |  1 | 42    |
| Opel Blitz 3.6                     | blitz3_6_ss             | 100 |   1 |   0 |   0 |  1 | 43    |
| Opel Blitz 3.6                     | blitz3_6_ss             | 100 |   4 |   0 |   0 |  1 | 44    |
| Opel Blitz 3.6                     | blitz3_6_ss             | 100 |   1 |   0 |   0 |  1 | 45    |
| SdKfz 8                            | np_sdkfz8_ss            | 100 |   6 |   0 |   0 |  1 | 41    |
| SdKfz 8                            | np_sdkfz8_ss            | 100 |   6 |   0 |   0 |  1 | 42    |
| SdKfz 8                            | np_sdkfz8_ss            | 100 |   6 |   0 |   0 |  1 | 43    |
| SdKfz 8                            | np_sdkfz8_ss            | 100 |   6 |   0 |   0 |  1 | 45    |
| BMW R12 'MG-34'                    | r12_34_ss               | 115 |   1 |   0 |   0 |  1 | 41    |
| BMW R12 'MG-34'                    | r12_34_ss               | 115 |   1 |   0 |   0 |  1 | 42    |
| BMW R12 'MG-34'                    | r12_34_ss               | 115 |   1 |   0 |   0 |  1 | 43    |
| BMW R12 'MG-34'                    | r12_34_ss               | 115 |   1 |   0 |   0 |  1 | 45    |
| Schwimmwagen                       | schwimmwagen_ss         | 115 | 4.5 |  30 |  30 |  1 | 44    |
| Kubel VW82 'MG-42'                 | kubel_mgun_ss           | 120 | 4.5 |  30 |  30 |  1 | 44    |
| SdKfz 250/1                        | np_sdkfz250_1_ss        | 140 |   7 |  10 | 180 |  1 | 41    |
| SdKfz 250/1                        | np_sdkfz250_1_ss        | 140 |   7 |  10 | 180 |  1 | 42    |
| SdKfz 250/1                        | np_sdkfz250_1_ss        | 140 |   7 |  10 | 180 |  1 | 43    |
| SdKfz 250/1                        | np_sdkfz250_1_ss        | 140 |   7 |  10 | 180 |  1 | 44    |
| SdKfz 250/1                        | np_sdkfz250_1_ss        | 140 |   7 |  10 | 180 |  1 | 45    |
| BMW R12 'MG-42'                    | r12_ss                  | 140 |   1 |   0 |   0 |  1 | 42    |
| BMW R12 'MG-42'                    | r12_ss                  | 140 |   1 |   0 |   0 |  1 | 43    |
| BMW R12 'MG-42'                    | r12_ss                  | 140 |   1 |   0 |   0 |  1 | 45    |
| SdKfz 251/1                        | np_sdkfz251_1_ss        | 145 |   1 |  10 | 180 |  1 | 41    |
| SdKfz 251/1                        | np_sdkfz251_1_ss        | 145 |   1 |  10 | 180 |  1 | 42    |
| SdKfz 251/1                        | np_sdkfz251_1_ss        | 145 |   1 |  10 | 180 |  1 | 43    |
| SdKfz 251/1                        | np_sdkfz251_1_ss        | 145 |   6 |  10 | 180 |  1 | 45    |
| Special Ammunition Crate (German)  | ammo_box_ger_special_ss | 150 |   2 | 300 | 300 |  1 | 44    |
| Kubel VW82 'MG-34'                 | kubel_mgun_34_ss        | 155 | 1.5 |  30 |  30 |  1 | 41    |
| Kubel VW82 'MG-34'                 | kubel_mgun_34_ss        | 155 | 1.5 |  30 |  30 |  1 | 42    |
| Kubel VW82 'MG-34'                 | kubel_mgun_34_ss        | 155 | 1.5 |  30 |  30 |  1 | 43    |
| Kubel VW82 'MG-34'                 | kubel_mgun_34_ss        | 155 | 1.5 |  30 |  30 |  1 | 45    |
| SdKfz 251/1                        | sdkfz251_1_ss           | 165 |   1 |  10 | 180 |  1 | 42    |
| SdKfz 251/1                        | sdkfz251_1_ss           | 165 |   1 |  10 | 180 |  1 | 43    |
| SdKfz 251/1                        | sdkfz251_1_ss           | 165 |   6 |  10 | 180 |  1 | 44    |
| SdKfz 251/1                        | sdkfz251_1_ss           | 165 |   6 |  10 | 180 |  1 | 45    |
| Kubel VW82 'MG-42'                 | kubel_mgun_ss           | 175 | 1.5 |  30 |  30 |  1 | 42    |
| Kubel VW82 'MG-42'                 | kubel_mgun_ss           | 175 | 1.5 |  30 |  30 |  1 | 43    |
| Kubel VW82 'MG-42'                 | kubel_mgun_ss           | 175 | 1.5 |  30 |  30 |  1 | 45    |
| Schwimmwagen                       | schwimmwagen_ss         | 175 | 4.5 |  30 |  30 |  1 | 42    |
| Schwimmwagen                       | schwimmwagen_ss         | 175 | 4.5 |  30 |  30 |  1 | 43    |
| Schwimmwagen                       | schwimmwagen_ss         | 175 | 4.5 |  30 |  30 |  1 | 45    |
| SdKfz 8                            | np_sdkfz8_ss            | 180 |   6 |   0 |   0 |  1 | 44    |
| Opel Blitz 3.6                     | blitz3_6eng_ss          | 250 |   1 |   0 |   0 |  1 | 41    |
| Opel Blitz 3.6                     | blitz3_6eng_ss          | 250 |   1 |   0 |   0 |  1 | 42    |
| Opel Blitz 3.6                     | blitz3_6eng_ss          | 250 |   1 |   0 |   0 |  1 | 43    |
| Opel Blitz 3.6                     | blitz3_6eng_ss          | 250 |   4 |   0 |   0 |  1 | 44    |
| Opel Blitz 3.6                     | blitz3_6eng_ss          | 250 |   1 |   0 |   0 |  1 | 45    |
| Opel Blitz 3.6                     | blitz3_6art_ss          | 300 |   1 |   0 |   0 |  1 | 41    |
| Opel Blitz 3.6                     | blitz3_6art_ss          | 300 |   1 |   0 |   0 |  1 | 42    |
| Opel Blitz 3.6                     | blitz3_6art_ss          | 300 |   1 |   0 |   0 |  1 | 43    |
| Opel Blitz 3.6                     | blitz3_6art_ss          | 300 |   4 |   0 |   0 |  1 | 44    |
| Opel Blitz 3.6                     | blitz3_6art_ss          | 300 |   1 |   0 |   0 |  1 | 45    |

#### Germany (Waffen-SS): Support weapons and guns (85)

| card                           | id                          |   MP |   CP | cd |  1st | rk | years |
|--------------------------------|-----------------------------|-----:|-----:|---:|-----:|---:|-------|
| 37mm PaK 36                    | pak36_ss                    |  125 |    6 | 10 |   30 |  1 | 41    |
| 37mm PaK 36                    | pak36_ss                    |  125 |    6 | 10 |   30 |  1 | 42    |
| ZB 53                          | zb53_stan                   |  130 |    6 | 10 |   30 |  1 | 41    |
| ZB 53                          | zb53_stan                   |  130 |    6 | 10 |   30 |  1 | 42    |
| ZB 53                          | zb53_stan                   |  130 |    6 | 10 |   30 |  1 | 43    |
| ZB 53                          | zb53_stan                   |  130 |    6 | 10 |   30 |  1 | 45    |
| ZB 53 HMG                      | zb53_stan_seq               |  130 |    6 | 10 |   30 |  1 | 44    |
| 50mm GrW 36                    | 5_cm_granatwerfer_36_ss     |  150 |  2.2 | 10 |   30 |  1 | 41    |
| 50mm GrW 36                    | 5_cm_granatwerfer_36_ss     |  150 |  2.2 | 10 |   30 |  1 | 42    |
| 50mm GrW 36                    | 5_cm_granatwerfer_36_ss     |  150 |  2.2 | 10 |   30 |  1 | 43    |
| 50mm GrW 36                    | 5_cm_granatwerfer_36_ss     |  150 |  2.2 | 10 |   30 |  1 | 45    |
| MG 42 Lafette                  | mg42_lafette_ss             |  160 |    6 | 10 |   30 |  1 | 44    |
| MG 34 Lafette                  | mg34_lafette_ss             |  165 |    6 | 10 |   30 |  1 | 41    |
| MG 34 Lafette                  | mg34_lafette_ss             |  165 |    6 | 10 |   30 |  1 | 42    |
| MG 34 Lafette                  | mg34_lafette_ss             |  165 |    6 | 10 |   30 |  1 | 43    |
| MG 34 Lafette                  | mg34_lafette_ss             |  165 |    6 | 10 |   30 |  1 | 45    |
| 50mm PaK 38                    | pak38_ss                    |  180 |    6 | 10 |  150 |  1 | 43    |
| 50mm PaK 38                    | pak38_ss                    |  180 |    6 | 10 |  150 |  1 | 44    |
| 50mm PaK 38                    | pak38_ss                    |  180 |    6 | 10 |  150 |  1 | 45    |
| MG 42 Lafette                  | mg42_lafette_ss             |  195 |    6 | 10 |   30 |  1 | 42    |
| MG 42 Lafette                  | mg42_lafette_ss             |  195 |    6 | 10 |   30 |  1 | 43    |
| MG 42 Lafette                  | mg42_lafette_ss             |  195 |    6 | 10 |   30 |  1 | 45    |
| 2x ZB 53 HMG                   | zb53_stan_seqx2             |  195 |   12 | 10 |   30 |  1 | 44    |
| 20mm FlaK 38                   | 2cm_flak38_ss               |  200 |    6 | 30 |  150 |  1 | 41    |
| 20mm FlaK 38                   | 2cm_flak38_ss               |  200 |    6 | 30 |  150 |  1 | 42    |
| 20mm FlaK 38                   | 2cm_flak38_ss               |  200 |    6 | 30 |  150 |  1 | 43    |
| 20mm FlaK 38                   | 2cm_flak38_ss               |  200 |    6 | 30 |  150 |  1 | 44    |
| 20mm FlaK 38                   | 2cm_flak38_ss               |  200 |    6 | 30 |  150 |  1 | 45    |
| 50mm PaK 38                    | pak38_ss                    |  200 |   11 | 10 |  150 |  1 | 42    |
| 2x MG42 Lafette                | mg42_lafette_ssx2           |  240 |   12 | 10 |   30 |  1 | 44    |
| 20mm Flakvierling 38           | 2cm_flakvierling38_ss       |  250 |    7 | 30 |  150 |  1 | 41    |
| 20mm Flakvierling 38           | 2cm_flakvierling38_ss       |  250 |    7 | 30 |  150 |  1 | 42    |
| 20mm Flakvierling 38           | 2cm_flakvierling38_ss       |  250 |    7 | 30 |  150 |  1 | 43    |
| 20mm Flakvierling 38           | 2cm_flakvierling38_ss       |  250 |    7 | 30 |  150 |  1 | 44    |
| 20mm Flakvierling 38           | 2cm_flakvierling38_ss       |  250 |    7 | 30 |  150 |  1 | 45    |
| 37mm FlaK 36                   | 37mm_flak_36_ss             |  250 |    6 | 30 |  180 |  1 | 44    |
| 50mm PaK 38                    | pak38_ss                    |  250 |   11 | 20 |  300 |  1 | 41    |
| 37mm FlaK 36                   | 37mm_flak_36_ss             |  300 |    6 | 30 |  180 |  1 | 41    |
| 37mm FlaK 36                   | 37mm_flak_36_ss             |  300 |    6 | 30 |  180 |  1 | 42    |
| 37mm FlaK 36                   | 37mm_flak_36_ss             |  300 |    6 | 30 |  180 |  1 | 43    |
| 37mm FlaK 36                   | 37mm_flak_36_ss             |  300 |    6 | 30 |  180 |  1 | 45    |
| 75mm LeIG 18                   | 75mm_leig18_ss              |  310 |   11 | 60 |  120 |  1 | 44    |
| 75mm LeIG 18                   | 75mm_leig18_ss              |  320 |   11 | 60 |  120 |  1 | 41    |
| 75mm LeIG 18                   | 75mm_leig18_ss              |  320 |   11 | 60 |  120 |  1 | 42    |
| 75mm LeIG 18                   | 75mm_leig18_ss              |  320 |   11 | 60 |  120 |  1 | 43    |
| 75mm LeIG 18                   | 75mm_leig18_ss              |  320 |   11 | 60 |  120 |  1 | 45    |
| 81mm GrW 34                    | sgrw_34_ss                  |  320 |    9 | 10 |   30 |  1 | 41    |
| 81mm GrW 34                    | sgrw_34_ss                  |  320 |    9 | 10 |   30 |  1 | 42    |
| 81mm GrW 34                    | sgrw_34_ss                  |  320 |    9 | 10 |   30 |  1 | 43    |
| 81mm GrW 34                    | sgrw_34_ss                  |  320 |    9 | 10 |   30 |  1 | 45    |
| 2cm_flakvierling38_towed_ss    | 2cm_flakvierling38_towed_ss |  325 |   12 | 30 |  180 |  1 | 44    |
| 37mm_flak_36_towed_ss          | 37mm_flak_36_towed_ss       |  325 |   12 | 30 |  180 |  1 | 44    |
| 75mm PaK 40                    | np_pak40_ss                 |  400 |   11 | 30 |  600 |  1 | 42    |
| 75mm PaK 40                    | np_pak40_ss                 |  400 |   11 | 20 |  400 |  1 | 43    |
| 75mm PaK 40                    | np_pak40_ss                 |  400 |   11 | 20 |  400 |  1 | 44    |
| 75mm PaK 40                    | np_pak40_ss                 |  400 |   11 | 20 |  400 |  1 | 45    |
| np_pak40_towed_ss              | np_pak40_towed_ss           |  475 |   17 | 20 |  400 |  1 | 44    |
| 2x 75mm PaK 40                 | np_pak40_ssx2               |  600 |   22 | 20 |  400 |  1 | 44    |
| StuH 42                        | stuh42_ss                   |  600 |   20 | 10 |  870 |  1 | 44    |
| StuH 42                        | stuh42_ss                   |  625 |   20 | 10 |  700 |  1 | 43    |
| StuH 42                        | stuh42_ss                   |  625 |   20 | 10 |  700 |  1 | 45    |
| 12cm SGrW 42                   | sgrw_42_ss                  |  670 |   14 | 60 |  600 |  1 | 42    |
| 12cm SGrW 42                   | sgrw_42_ss                  |  670 |   14 | 60 |  600 |  1 | 43    |
| 12cm SGrW 42                   | sgrw_42_ss                  |  670 |   14 | 60 |  600 |  1 | 45    |
| flak36a_towed_ss               | flak36a_towed_ss            |  700 |   22 | 60 |  900 |  1 | 44    |
| 88mm FlaK 36                   | how_aa                      |  700 |   16 | 60 |  900 |  1 | 43    |
| 88mm FlaK 36                   | how_aa                      |  700 |   16 | 60 |  900 |  1 | 45    |
| 150mm SIG 33                   | 15_cm_sig33_ss              |  750 |   16 | 60 |  600 |  1 | 41    |
| 150mm SIG 33                   | 15_cm_sig33_ss              |  750 |   16 | 60 |  600 |  1 | 42    |
| 150mm SIG 33                   | 15_cm_sig33_ss              |  750 |   16 | 60 |  600 |  1 | 43    |
| 150mm SIG 33                   | 15_cm_sig33_ss              |  750 |   16 | 60 |  600 |  1 | 44    |
| 150mm SIG 33                   | 15_cm_sig33_ss              |  750 |   16 | 60 |  600 |  1 | 45    |
| 88mm FlaK 36 Auf Zgkw 12t      | np_sdkfz8_flak_ss           |  750 | 16.5 | 60 |  900 |  1 | 43    |
| 15_cm_sig33_towed_ss           | 15_cm_sig33_towed_ss        |  840 |   22 | 60 |  600 |  1 | 44    |
| 88mm PaK 43                    | pak43_ss                    |  850 |   21 | 60 | 1200 |  1 | 43    |
| 88mm PaK 43                    | pak43_ss                    |  850 |   21 | 60 | 1200 |  1 | 45    |
| 88mm FlaK 36                   | how_aa                      |  900 |   16 | 60 |  900 |  1 | 42    |
| 88mm FlaK 36 Auf Zgkw 12t      | np_sdkfz8_flak_ss           |  950 | 16.5 | 60 |  900 |  1 | 42    |
| 128mm PaK 44                   | pak44_ss                    |  950 |   21 | 60 | 1200 |  1 | 45    |
| Sturmpanzer IV 'Stupa' (Early) | brummbar_ss                 | 1000 |   20 | 60 |  900 |  1 | 43    |
| Sturmpanzer IV 'Stupa' (Early) | brummbar_ss                 | 1000 |   20 | 60 |  900 |  1 | 45    |
| pak44_towed_ss                 | pak44_towed_ss              | 1040 |   27 | 60 | 1200 |  1 | 44    |
| Sturmpanzer IV 'Stupa' (Early) | brummbar_ss                 | 1050 |   20 | 60 | 1125 |  1 | 44    |
| 88mm FlaK 36                   | how_aa                      | 1100 |   16 | 60 |  900 |  1 | 41    |
| 88mm FlaK 36 Auf Zgkw 12t      | np_sdkfz8_flak_ss           | 1150 | 16.5 | 60 |  900 |  1 | 41    |

#### Germany (Waffen-SS): Artillery (54)

| card                                      | id                      |   MP |   CP | cd |  1st | rk | years |
|-------------------------------------------|-------------------------|-----:|-----:|---:|-----:|---:|-------|
| 50mm GrW 36                               | 5_cm_granatwerfer_36_ss |  110 |  2.2 | 10 |   30 |  1 | 44    |
| 81mm GrW 34                               | sgrw_34_ss              |  320 |    9 | 10 |   30 |  1 | 44    |
| SdKfz 250/7                               | np_sdkfz250_7_ss        |  370 |   15 | 10 |  320 |  1 | 41    |
| SdKfz 250/7                               | np_sdkfz250_7_ss        |  370 |   15 | 10 |  320 |  1 | 42    |
| SdKfz 250/7                               | np_sdkfz250_7_ss        |  370 |   15 | 10 |  320 |  1 | 43    |
| SdKfz 250/7                               | np_sdkfz250_7_ss        |  370 |   15 | 10 |  320 |  1 | 45    |
| 10.5cm leFH 18 M                          | lefh18_ss               |  400 |   16 | 60 |  600 |  1 | 44    |
| 150mm Nebelwerfer 41                      | nebelwerfer41_ss        |  450 |   16 | 60 |  900 |  1 | 41    |
| 150mm Nebelwerfer 41                      | nebelwerfer41_ss        |  450 |   16 | 60 |  900 |  1 | 42    |
| 150mm Nebelwerfer 41                      | nebelwerfer41_ss        |  450 |   16 | 60 |  900 |  1 | 43    |
| 150mm Nebelwerfer 41                      | nebelwerfer41_ss        |  450 |   16 | 60 | 1020 |  1 | 44    |
| 150mm Nebelwerfer 41                      | nebelwerfer41_ss        |  450 |   16 | 60 |  900 |  1 | 45    |
| SdKfz 250/7                               | np_sdkfz250_7_ss        |  470 |   15 | 10 |  320 |  1 | 44    |
| lefh18_towed_ss                           | lefh18_towed_ss         |  490 |   22 | 60 |  600 |  1 | 44    |
| 105mm leFH 18M                            | how_b                   |  500 |   16 | 60 |  900 |  1 | 41    |
| 105mm leFH 18M                            | how_b                   |  500 |   16 | 60 |  900 |  1 | 42    |
| 105mm leFH 18M                            | how_b                   |  500 |   16 | 60 |  900 |  1 | 43    |
| 105mm leFH 18M                            | how_b                   |  500 |   16 | 60 |  900 |  1 | 45    |
| nebelwerfer41_towed_ss                    | nebelwerfer41_towed_ss  |  525 |   22 | 60 | 1020 |  1 | 44    |
| 88mm FlaK 18                              | flak18a_ss              |  600 |   16 | 60 |  900 |  1 | 41    |
| 88mm FlaK 18                              | flak18a_ss              |  600 |   16 | 60 |  900 |  1 | 42    |
| 88mm FlaK 18                              | flak18a_ss              |  600 |   16 | 60 |  900 |  1 | 43    |
| 88mm FlaK 18                              | flak18a_ss              |  600 |   16 | 60 |  900 |  1 | 45    |
| SdKfz 4 Panzerwerfer                      | sdkfz4_ss               |  650 |   25 | 60 | 1020 |  1 | 44    |
| SdKfz 4 Panzerwerfer                      | sdkfz4_ss               |  650 |   25 | 60 | 1200 |  1 | 45    |
| 12cm SGrW 42                              | sgrw_42_ss              |  670 |   14 | 60 |  600 |  1 | 44    |
| 150mm sFH 18                              | how_a                   |  750 |   21 | 60 | 1200 |  1 | 41    |
| 150mm sFH 18                              | how_a                   |  750 |   21 | 60 | 1200 |  1 | 42    |
| 150mm sFH 18                              | how_a                   |  750 |   21 | 60 | 1200 |  1 | 43    |
| 150mm sFH 18                              | how_a                   |  750 |   21 | 60 | 1200 |  1 | 45    |
| sfh18_towed_ss                            | sfh18_towed_ss          |  750 |   27 | 60 | 1200 |  1 | 44    |
| 8cm Raketen-Vielfachwerfer                | zgkw303f_ss             |  750 |   20 | 60 | 1020 |  1 | 44    |
| flak18a_towed_ss                          | flak18a_towed_ss        |  790 |   22 | 60 |  900 |  1 | 44    |
| Wespe                                     | wespe_ss                |  938 |   19 | 60 |  900 |  1 | 44    |
| Wespe                                     | wespe_ss                | 1000 |   19 | 60 |  900 |  1 | 43    |
| Wespe                                     | wespe_ss                | 1000 |   19 | 60 |  900 |  1 | 45    |
| 28/32cm Nebelwerfer 41                    | nebelwerfer42_ss        | 1100 |   16 | 60 |  900 |  1 | 42    |
| 28/32cm Nebelwerfer 41                    | nebelwerfer42_ss        | 1100 |   16 | 60 |  900 |  1 | 43    |
| 28/32cm Nebelwerfer 41                    | nebelwerfer42_ss        | 1100 |   16 | 60 |  900 |  1 | 45    |
| 210mm Morser 18                           | morser18                | 1150 |   26 | 60 | 1200 |  1 | 41    |
| 210mm Morser 18                           | morser18                | 1150 |   26 | 60 | 1200 |  1 | 42    |
| 210mm Morser 18                           | morser18                | 1150 |   26 | 60 | 1200 |  1 | 43    |
| 210mm Morser 18                           | morser18                | 1150 |   26 | 60 | 1200 |  1 | 45    |
| morser18_ss                               | morser18_ss             | 1240 |   32 | 60 | 1200 |  1 | 44    |
| 28/32cm Nebelwerfer 41                    | nebelwerfer42_ss        | 1300 |   16 | 60 | 1200 |  1 | 44    |
| nebelwerfer42_towed_ss                    | nebelwerfer42_towed_ss  | 1375 |   22 | 60 | 1200 |  1 | 44    |
| Hummel                                    | hummel_ss               | 1438 |   25 | 60 | 1200 |  1 | 43    |
| Hummel                                    | hummel_ss               | 1438 |   25 | 60 | 1200 |  1 | 45    |
| SdKfz 251/1 Wurfrahmen 40 'Stuka Zu Fuss' | np_sdkfz251_1w_ss       | 1500 | 16.5 | 60 | 1200 |  1 | 41    |
| SdKfz 251/1 Wurfrahmen 40 'Stuka Zu Fuss' | np_sdkfz251_1w_ss       | 1500 | 16.5 | 60 | 1200 |  1 | 42    |
| SdKfz 251/1 Wurfrahmen 40 'Stuka Zu Fuss' | np_sdkfz251_1w_ss       | 1500 | 16.5 | 60 | 1200 |  1 | 43    |
| SdKfz 251/1 Wurfrahmen 40 'Stuka Zu Fuss' | np_sdkfz251_1w_ss       | 1500 | 16.5 | 60 | 1200 |  1 | 45    |
| Hummel                                    | hummel_ss               | 1600 |   25 | 60 | 1200 |  1 | 44    |
| SdKfz 251/1 Wurfrahmen 40 'Stuka Zu Fuss' | np_sdkfz251_1w_ss       | 1600 | 16.5 | 60 | 1320 |  1 | 44    |

#### Germany (Waffen-SS): Light support vehicles (57)

| card                      | id                |  MP |  CP | cd | 1st | rk | years |
|---------------------------|-------------------|----:|----:|---:|----:|---:|-------|
| SdKfz 223                 | sdkfz223_ss       | 150 |   5 | 10 | 320 |  1 | 44    |
| PzKpfw I Ausf. B          | pz1b_ss           | 195 |   5 | 10 | 320 |  1 | 41    |
| PzKpfw I Ausf. B          | pz1b_ss           | 195 |   5 | 10 | 320 |  1 | 42    |
| PzKpfw I Ausf. B          | pz1b_ss           | 195 |   5 | 10 | 320 |  1 | 43    |
| SdKfz 223                 | sdkfz223_ss       | 195 |   5 | 10 | 320 |  1 | 41    |
| SdKfz 223                 | sdkfz223_ss       | 195 |   5 | 10 | 320 |  1 | 42    |
| SdKfz 223                 | sdkfz223_ss       | 195 |   5 | 10 | 320 |  1 | 43    |
| SdKfz 250/10              | np_sdkfz250_10_ss | 200 |   2 | 10 | 240 |  1 | 41    |
| SdKfz 250/10              | np_sdkfz250_10_ss | 200 |   2 | 10 | 240 |  1 | 42    |
| SdKfz 250/10              | np_sdkfz250_10_ss | 200 |   2 | 10 | 240 |  1 | 43    |
| SdKfz 250/10              | np_sdkfz250_10_ss | 200 |   2 | 10 | 240 |  1 | 45    |
| SdKfz 251/10              | np_sdkfz251_10_ss | 200 |   7 | 10 | 240 |  1 | 41    |
| SdKfz 251/10              | np_sdkfz251_10_ss | 200 |   7 | 10 | 240 |  1 | 42    |
| SdKfz 251/10              | np_sdkfz251_10_ss | 200 |   7 | 10 | 240 |  1 | 43    |
| SdKfz 251/10              | np_sdkfz251_10_ss | 200 |   7 | 10 | 240 |  1 | 44    |
| SdKfz 251/10              | np_sdkfz251_10_ss | 200 |   7 | 10 | 240 |  1 | 45    |
| SdKfz 250/9               | np_sdkfz250_9_ss  | 210 | 6.5 | 10 | 320 |  1 | 41    |
| SdKfz 250/9               | np_sdkfz250_9_ss  | 210 | 6.5 | 10 | 320 |  1 | 42    |
| SdKfz 250/9               | np_sdkfz250_9_ss  | 210 | 6.5 | 10 | 320 |  1 | 43    |
| SdKfz 250/9               | np_sdkfz250_9_ss  | 210 | 6.5 | 10 | 320 |  1 | 44    |
| SdKfz 250/9               | np_sdkfz250_9_ss  | 210 | 6.5 | 10 | 320 |  1 | 45    |
| SdKfz 251/17              | np_sdkfz251_17_ss | 220 | 6.5 | 10 | 320 |  1 | 41    |
| SdKfz 251/17              | np_sdkfz251_17_ss | 220 | 6.5 | 10 | 320 |  1 | 42    |
| SdKfz 251/17              | np_sdkfz251_17_ss | 220 | 6.5 | 10 | 320 |  1 | 43    |
| SdKfz 251/17              | np_sdkfz251_17_ss | 220 | 6.5 | 10 | 320 |  1 | 45    |
| PzKpfw II Ausf. L 'Luchs' | pz2l_ss           | 220 |   5 | 10 | 420 |  1 | 44    |
| SdKfz 222                 | sdkfz222_ss       | 220 |   5 | 10 | 380 |  1 | 44    |
| SdKfz 231                 | np_sdkfz231_ss    | 235 |   5 | 10 | 400 |  1 | 44    |
| Flakpanzer I              | pz1_ss            | 235 |   5 | 10 | 360 |  1 | 41    |
| Flakpanzer I              | pz1_ss            | 235 |   5 | 10 | 360 |  1 | 42    |
| Flakpanzer I              | pz1_ss            | 235 |   5 | 10 | 360 |  1 | 43    |
| SdKfz 231                 | np_sdkfz231_ss    | 245 |   5 | 10 | 400 |  1 | 41    |
| SdKfz 231                 | np_sdkfz231_ss    | 245 |   5 | 10 | 400 |  1 | 42    |
| SdKfz 231                 | np_sdkfz231_ss    | 245 |   5 | 10 | 400 |  1 | 43    |
| SdKfz 231                 | np_sdkfz231_ss    | 245 |   5 | 10 | 400 |  1 | 45    |
| SdKfz 222                 | sdkfz222_ss       | 245 |   5 | 10 | 380 |  1 | 41    |
| SdKfz 222                 | sdkfz222_ss       | 245 |   5 | 10 | 380 |  1 | 42    |
| SdKfz 222                 | sdkfz222_ss       | 245 |   5 | 10 | 380 |  1 | 43    |
| SdKfz 234/1               | np_sdkfz234_1_ss  | 265 |   5 | 10 | 420 |  1 | 44    |
| SdKfz 234/1               | np_sdkfz234_1_ss  | 265 |   5 | 10 | 420 |  1 | 45    |
| PzKpfw II Ausf. F         | pz2f_ss           | 265 |   5 | 10 | 420 |  1 | 41    |
| PzKpfw II Ausf. F         | pz2f_ss           | 265 |   5 | 10 | 420 |  1 | 42    |
| PzKpfw II Ausf. F         | pz2f_ss           | 265 |   5 | 10 | 420 |  1 | 43    |
| PzKpfw II Ausf. L 'Luchs' | pz2l_ss           | 265 |   5 | 10 | 420 |  1 | 43    |
| PzKpfw II Ausf. L 'Luchs' | pz2l_ss           | 265 |   5 | 10 | 420 |  1 | 45    |
| SdKfz 251/9               | np_sdkfz251_9_ss  | 280 | 6.5 | 10 | 320 |  1 | 41    |
| SdKfz 251/9               | np_sdkfz251_9_ss  | 280 | 6.5 | 10 | 320 |  1 | 42    |
| SdKfz 251/9               | np_sdkfz251_9_ss  | 280 | 6.5 | 10 | 320 |  1 | 43    |
| SdKfz 251/9               | np_sdkfz251_9_ss  | 280 | 6.5 | 10 | 370 |  1 | 44    |
| SdKfz 251/9               | np_sdkfz251_9_ss  | 280 | 6.5 | 10 | 320 |  1 | 45    |
| PzKpfw 38(t) Ausf. B      | pzkpfw38t_b_ss    | 295 |   5 | 10 | 460 |  1 | 42    |
| PzKpfw 38(t) Ausf. B      | pzkpfw38t_b_ss    | 295 |   5 | 10 | 460 |  1 | 43    |
| SdKfz 234/2 'Puma'        | sdkfz234_ss       | 300 |  10 | 10 | 530 |  1 | 44    |
| SdKfz 234/3               | np_sdkfz234_3_ss  | 315 |   5 | 10 | 530 |  1 | 44    |
| SdKfz 234/3               | np_sdkfz234_3_ss  | 315 |   5 | 10 | 460 |  1 | 45    |
| SdKfz 234/2 'Puma'        | sdkfz234_ss       | 315 |  10 | 10 | 460 |  1 | 45    |
| PzKpfw 38(t) Ausf. B      | pzkpfw38t_b_ss    | 365 |   5 | 10 | 460 |  1 | 41    |

#### Germany (Waffen-SS): Tanks (37)

| card                                      | id              |   MP | CP |  cd |  1st | rk | years |
|-------------------------------------------|-----------------|-----:|---:|----:|-----:|---:|-------|
| PzKpfw III Ausf. M                        | pz3_m_ss        |  300 | 15 |  10 |  630 |  1 | 44    |
| PzKpfw III Ausf. E                        | pz3e_ss         |  375 | 10 |  10 |  500 |  1 | 41    |
| PzKpfw III Ausf. J                        | pz3j_ss         |  375 | 15 |  10 |  480 |  1 | 42    |
| PzKpfw III Ausf. N                        | pz3n_ss         |  380 | 15 |  10 |  630 |  1 | 44    |
| PzKpfw III Ausf. L                        | pz3_l_ss        |  390 | 15 |  10 |  500 |  1 | 43    |
| PzKpfw III Ausf. M                        | pz3_m_ss        |  400 | 15 |  10 |  500 |  1 | 43    |
| PzKpfw III Ausf. N                        | pz3n_ss         |  400 | 15 |  10 |  500 |  1 | 43    |
| PzKpfw III Ausf. J1                       | pz3_ss          |  425 | 15 |  10 |  580 |  1 | 42    |
| PzKpfw IV Ausf. F1                        | pz4e_ss         |  425 | 15 |  10 |  580 |  1 | -     |
| PzKpfw III Ausf. L                        | pz3_l_ss        |  450 | 15 |  10 |  660 |  1 | 42    |
| PzKpfw IV Ausf. D                         | pz4d_ss         |  450 | 15 |  10 |  700 |  1 | 41    |
| PzKpfw III Ausf. M                        | pz3_m_ss        |  475 | 15 |  10 |  720 |  1 | 42    |
| PzKpfw III Ausf. F                        | pz3f_ss         |  475 | 10 |  10 |  700 |  1 | 41    |
| PzKpfw III Ausf. N                        | pz3n_ss         |  475 | 15 |  10 |  720 |  1 | 42    |
| PzKpfw IV Ausf. G                         | pz4g_ss         |  480 | 20 |  10 |  830 |  1 | 44    |
| Flammpanzer III                           | pz3_m_flamer_ss |  500 | 15 | 500 |  500 |  1 | 43    |
| PzKpfw IV Ausf. F2                        | pz4f_ss         |  500 | 15 |  10 |  600 |  1 | 43    |
| PzKpfw III Ausf. J                        | pz3j_ss         |  525 | 15 |  10 |  780 |  1 | 41    |
| PzKpfw IV Ausf. F1                        | pz4e_ss         |  525 | 15 |  10 |  820 |  1 | 41    |
| PzKpfw IV Ausf. G                         | pz4g_ss         |  525 | 20 |  10 |  660 |  1 | 43    |
| PzKpfw IV Ausf. J                         | pz4j_ss         |  525 | 20 |  10 |  760 |  1 | 45    |
| PzKpfw IV Ausf. F2                        | pz4f_ss         |  565 | 15 |  10 |  800 |  1 | 42    |
| PzKpfw III Ausf. J1                       | pz3_ss          |  575 | 15 |  10 |  860 |  1 | 41    |
| PzKpfw IV Ausf. H                         | pz4h_ss         |  575 | 20 |  10 |  900 |  1 | 43    |
| PzKpfw IV Ausf. H                         | pz4h_ss         |  575 | 20 |  10 |  760 |  1 | 45    |
| PzKpfw IV Ausf. G                         | pz4g_42_ss      |  600 | 18 |  10 |  900 |  1 | 42    |
| PzKpfw VI Tiger Ausf. E                   | pz6e_ss         | 1100 | 30 |  60 |  960 |  1 | 45    |
| PzKpfw VI Tiger Ausf. H1                  | pz6h_ss         | 1300 | 30 |  60 | 1500 |  1 | 44    |
| PzKpfw VI Tiger Ausf. H1                  | pz6h_ss         | 1375 | 30 | 120 | 1200 |  1 | 43    |
| PzKpfw V Panther Ausf. A                  | pz5a_ss         | 1450 | 20 | 600 | 1750 |  1 | 44    |
| PzKpfw VI Tiger Ausf. E                   | pz6e_ss         | 1475 | 30 | 120 | 1200 |  1 | 43    |
| PzKpfw V Panther Ausf. G                  | pz5g_ss         | 1650 | 30 | 700 | 1400 |  1 | 45    |
| PzKpfw V Panther Ausf. D                  | pz5d_ss         | 1775 | 30 | 700 | 1400 |  1 | 43    |
| PzKpfw V Panther Ausf. A                  | pz5a_ss         | 1825 | 20 | 700 | 1400 |  1 | 43    |
| PzKpfw VI Tiger Ausf. H1                  | pz6h_ss         | 2100 | 30 | 300 | 1500 |  1 | -     |
| PzKpfw VI Tiger Ausf. B 'Henschel Turret' | pz6bh_ss        | 2550 | 40 | 120 | 2160 |  1 | 44    |
| PzKpfw VI Tiger Ausf. B 'Henschel Turret' | pz6bh_ss        | 2800 | 40 | 850 | 1700 |  1 | 45    |

#### Germany (Waffen-SS): Tank destroyers and assault guns (29)

| card                     | id                   |   MP | CP |  cd |  1st | rk | years |
|--------------------------|----------------------|-----:|---:|----:|-----:|---:|-------|
| StuG III Ausf. E         | stug3e_ss            |  375 | 15 |  10 |  580 |  1 | -     |
| StuG III Ausf. F         | stug3f_ss            |  450 | 15 |  10 |  830 |  1 | 44    |
| StuG III Ausf. E         | stug3e_ss            |  475 | 15 |  10 |  460 |  1 | 41    |
| StuG III Ausf. F         | stug3f_ss            |  500 | 15 |  10 |  600 |  1 | 43    |
| Flammpanzer 38           | flammpz38_ss         |  525 | 15 | 900 |  900 |  1 | 44    |
| Flammpanzer 38           | flammpz38_ss         |  525 | 15 | 700 |  700 |  1 | 45    |
| Jagdpanzer IV L/48       | jagdpanzer_iv_l48_ss |  525 | 20 |  10 |  950 |  1 | 44    |
| Jagdpanzer IV L/48       | jagdpanzer_iv_l48_ss |  525 | 20 |  10 |  760 |  1 | 45    |
| Marder III Ausf. M       | marder_3m_ss         |  525 | 12 |  10 |  600 |  1 | 43    |
| Marder III Ausf. M       | marder_3m_ss         |  525 | 12 |  10 |  750 |  1 | 44    |
| Marder III Ausf. M       | marder_3m_ss         |  525 | 12 |  10 |  600 |  1 | 45    |
| Marder III Ausf. H       | marder_3h_ss         |  550 | 12 |  10 |  760 |  1 | 42    |
| Marder III Ausf. H       | marder_3h_ss         |  550 | 12 |  10 |  600 |  1 | 43    |
| StuG III Ausf. F         | stug3f_ss            |  560 | 15 |  10 |  800 |  1 | 42    |
| StuG III Ausf. G         | stug3g_ss            |  575 | 15 |  10 |  760 |  1 | 45    |
| StuG IV Ausf. G          | stug4g_ss            |  575 | 15 |  10 |  950 |  1 | 44    |
| StuG IV Ausf. G          | stug4g_ss            |  575 | 15 |  10 |  760 |  1 | 45    |
| StuG III Ausf. F/8       | stug3f_8_ss          |  600 | 15 |  10 |  650 |  1 | 43    |
| Jagdpanzer 38(t) Hetzer  | hetzer_ss            |  675 | 15 |  10 |  880 |  1 | 44    |
| Jagdpanzer 38(t) Hetzer  | hetzer_ss            |  675 | 15 |  10 |  700 |  1 | 45    |
| StuG III Ausf. G         | stug3g_ss            |  675 | 15 |  10 |  700 |  1 | 43    |
| StuG III Ausf. F/8       | stug3f_8_ss          |  700 | 15 |  10 |  900 |  1 | 42    |
| Jagdpanzer IV L/70       | jagdpanzer_iv_ss     | 1125 | 30 |  60 | 1500 |  1 | 44    |
| Jagdpanzer IV L/70       | jagdpanzer_iv_ss     | 1125 | 30 |  60 | 1200 |  1 | 45    |
| Panzerjager Nashorn      | nashorn_ss           | 1350 | 25 |  60 | 1960 |  1 | 44    |
| Panzerjager Nashorn      | nashorn_ss           | 1400 | 30 |  60 | 1620 |  1 | 45    |
| Panzerjager Nashorn      | nashorn_ss           | 1500 | 30 |  60 | 1680 |  1 | 43    |
| Jagdpanzer V Jagdpanther | jagdpanther_ss       | 1800 | 30 | 850 | 1998 |  1 | 44    |
| Jagdpanzer V Jagdpanther | jagdpanther_ss       | 1975 | 30 | 850 | 1700 |  1 | 45    |

#### Germany (Waffen-SS): Veteran units (14)

| card                                                | id                |   MP |  CP |   cd |  1st | rk | years |
|-----------------------------------------------------|-------------------|-----:|----:|-----:|-----:|---:|-------|
| PzKpfw IV Ausf. J [Veteran]                         | pz4j_vet          |  650 | 15* |  900 |  900 |  1 | 45    |
| PzKpfw IV Ausf. H [Veteran]                         | pz4h_vet          |  700 |  20 |  900 |  900 |  1 | 43    |
| PzKpfw IV Ausf. H [Veteran]                         | pz4h_vet          |  700 |  20 |  900 |  900 |  1 | 45    |
| PzKpfw IV Ausf. H [Veteran]                         | pz4h_vet          |  725 |  20 | 1130 | 1130 |  1 | 44    |
| StuG III Ausf. G [Veteran]                          | stug3g_vet        |  750 |  15 | 1130 | 1130 |  1 | 44    |
| StuG III Ausf. G [Veteran]                          | stug3g_vet        |  850 |  15 |  900 |  900 |  1 | 43    |
| StuG III Ausf. G [Veteran]                          | stug3g_vet        |  850 |  15 |  900 |  900 |  1 | 45    |
| Jagdpanzer IV L/70 [Veteran]                        | jagdpanzer_iv_vet | 1300 |  30 | 1620 | 1620 |  1 | 44    |
| Jagdpanzer IV L/70 [Veteran]                        | jagdpanzer_iv_vet | 1300 |  30 | 1300 | 1300 |  1 | 45    |
| PzKpfw VI Tiger Ausf. E [Veteran]                   | veteran_tiger     | 1300 |  30 | 1200 | 1200 |  1 | 45    |
| PzKpfw VI Tiger Ausf. E [Veteran]                   | veteran_tiger     | 1500 |  30 | 1620 | 1620 |  1 | 44    |
| PzKpfw VI Tiger Ausf. E [Veteran]                   | veteran_tiger     | 1650 |  30 | 1200 | 1200 |  1 | 43    |
| PzKpfw VI Tiger Ausf. B 'Henschel Turret' [Veteran] | pz6bh_vet         | 2750 |  40 | 2160 | 2160 |  1 | 44    |
| PzKpfw VI Tiger Ausf. B 'Henschel Turret' [Veteran] | pz6bh_vet         | 3100 |  40 | 1900 | 1900 |  1 | 45    |

#### Germany (Waffen-SS): Special units (hero points) (43)

| card                  | id                                                 |   MP |    CP |   cd |  1st | rk | years |
|-----------------------|----------------------------------------------------|-----:|------:|-----:|-----:|---:|-------|
| Veteran Sniper        | veteran_sniper_hero                                |  1sp |     5 |  120 |  180 |  1 | 41    |
| Veteran Sniper        | veteran_sniper_hero                                |  1sp |     5 |  120 |  180 |  1 | 42    |
| Veteran Sniper        | veteran_sniper_hero                                |  1sp |     5 |  120 |  180 |  1 | 43    |
| Veteran Sniper        | veteran_sniper_hero                                |  1sp |  4.55 |  120 |  360 |  1 | 44    |
| Veteran Sniper        | veteran_sniper_hero                                |  1sp |     5 |  120 |  180 |  1 | 45    |
| Mechanized 20mm FlaK~ | mechanized_20mm_flak_38_hero                       |  2sp |     7 |  120 |  180 |  1 | 41    |
| Mechanized 20mm FlaK~ | mechanized_20mm_flak_38_hero                       |  2sp |     7 |  120 |  180 |  1 | 42    |
| Mechanized 20mm FlaK~ | mechanized_20mm_flak_38_hero                       |  2sp |     7 |  120 |  180 |  1 | 43    |
| Mechanized 20mm FlaK~ | mechanized_20mm_flak_38_hero                       |  2sp |     5 |  120 |  180 |  1 | 44    |
| Mechanized 20mm FlaK~ | mechanized_20mm_flak_38_hero                       |  2sp |     7 |  120 |  180 |  1 | 45    |
| SdKfz 251/16 Flammpa~ | sdkfz_251_16_flammpanzerwagen_hero                 |  2sp |   7.5 |  120 |  180 |  1 | 43    |
| SdKfz 251/16 Flammpa~ | sdkfz_251_16_flammpanzerwagen_hero                 |  2sp |     5 |  360 |  360 |  1 | 44    |
| SdKfz 251/16 Flammpa~ | sdkfz_251_16_flammpanzerwagen_hero                 |  2sp |   7.5 |  120 |  180 |  1 | 45    |
| SS-Grenadiers With G~ | ss_grenadiers_with_grosse_panzergranate_61_hero    |  2sp | 13.23 |   90 |  135 |  1 | 44    |
| SS-Grenadiers With G~ | ss_grenadiers_with_grosse_panzergranate_61_hero    |  2sp | 11.25 |   90 |  135 |  1 | 45    |
| Mechanized Veteran P~ | mechanized_veteran_panzergrenadiers_das_reich_hero |  3sp |    16 |  480 |  480 |  1 | 44    |
| 2x LeFH 18 Howitzers~ | dual_lefh_18_howitzers_w_sdkfz_8s_hero             |  5sp |    40 |  650 |  975 |  1 | 44    |
| 2x Hetzers            | dual_hetzers_hero                                  |  7sp |    30 |  970 |  970 |  1 | 44    |
| Mechanized 75mm PaK ~ | mechanized_75mm_pak_40_platoon_hero                |  8sp |    45 |  300 |  450 |  1 | 44    |
| Sturmpanzer IV 'Stup~ | sturmpanzer_iv_stupa_early_hero                    |  9sp |    20 |  900 | 1350 |  1 | -     |
| Sturmpanzer IV 'Stup~ | sturmpanzer_iv_stupa_early_hero                    |  9sp |    20 |  900 | 1120 |  1 | 44    |
| Sturmpanzer IV 'Stup~ | sturmpanzer_iv_stupa_early_hero                    |  9sp |    20 |  900 | 1350 |  1 | 45    |
| 17cm Kanone Counter ~ | 17cm_kanone_counter_battery_gun_sdkfz_8_hero       | 10sp |    30 | 1200 | 1200 |  1 | 44    |
| 2x Hetzers            | dual_hetzers_hero                                  | 10sp |    30 |  650 |  975 |  1 | 45    |
| 2x LeFH 18 Howitzers~ | dual_lefh_18_howitzers_w_sdkfz_8s_hero             | 10sp |    32 |  650 |  975 |  1 | 41    |
| 2x LeFH 18 Howitzers~ | dual_lefh_18_howitzers_w_sdkfz_8s_hero             | 10sp |    32 |  650 |  975 |  1 | 42    |
| 2x LeFH 18 Howitzers~ | dual_lefh_18_howitzers_w_sdkfz_8s_hero             | 10sp |    32 |  650 |  975 |  1 | 43    |
| 2x LeFH 18 Howitzers~ | dual_lefh_18_howitzers_w_sdkfz_8s_hero             | 10sp |    32 |  650 |  975 |  1 | 45    |
| Mechanized 75mm PaK ~ | mechanized_75mm_pak_40_platoon_hero                | 10sp |    51 |  600 |  900 |  1 | 43    |
| Mechanized 75mm PaK ~ | mechanized_75mm_pak_40_platoon_hero                | 10sp |    51 |  600 |  900 |  1 | 45    |
| Mechanized 75mm PaK ~ | mechanized_75mm_pak_40_platoon_hero                | 12sp |    51 |  600 |  900 |  1 | 42    |
| Tiger Ace             | tiger_ace_hero                                     | 14sp |    30 | 1200 | 1800 |  1 | -     |
| Tiger Ace             | tiger_ace_hero                                     | 14sp |    30 | 1200 | 1800 |  1 | 45    |
| SdKfz 251/1 Wurfrahm~ | sdkfz_251_1_wurfrahmen_40_stuka_zu_fuss_hero       | 15sp |  16.5 |  800 | 1200 |  1 | 41    |
| SdKfz 251/1 Wurfrahm~ | sdkfz_251_1_wurfrahmen_40_stuka_zu_fuss_hero       | 15sp |  16.5 |  800 | 1200 |  1 | 42    |
| SdKfz 251/1 Wurfrahm~ | sdkfz_251_1_wurfrahmen_40_stuka_zu_fuss_hero       | 15sp |  16.5 |  800 | 1200 |  1 | 43    |
| SdKfz 251/1 Wurfrahm~ | sdkfz_251_1_wurfrahmen_40_stuka_zu_fuss_hero       | 15sp |  16.5 |  800 | 1200 |  1 | 45    |
| Panther Ace           | panther_ace_hero                                   | 16sp |    30 | 1200 | 2004 |  1 | 44    |
| SdKfz 251/1 Wurfrahm~ | sdkfz_251_1_wurfrahmen_40_stuka_zu_fuss_hero       | 16sp |    15 |  800 | 1200 |  1 | 44    |
| Tiger Ace             | tiger_ace_hero                                     | 16sp |    30 | 1050 | 1995 |  1 | 44    |
| Panther Ace           | panther_ace_hero                                   | 17sp |    30 | 1300 | 1950 |  1 | 45    |
| Veteran Jagdpanzer V~ | veteran_jagdpanzer_v_jagdpanther_hero              | 18sp |    30 | 1400 | 2156 |  1 | 44    |
| Veteran Jagdpanzer V~ | veteran_jagdpanzer_v_jagdpanther_hero              | 19sp |    30 | 1400 | 2100 |  1 | 45    |

### 4.3 Ostfront (ger2) (ger2): 91 cards

Files: squads.set, vehicles_all.set

#### Ostfront (ger2): Infantry squads (11)

| card                        | id             |  MP |    CP | cd | 1st | rk | years |
|-----------------------------|----------------|----:|------:|---:|----:|---:|-------|
| Leichte Aufklarung          | home_guards    |  62 |  2.81 |  0 |   0 |  1 | 44-45 |
| Mine Disposal Experts       | sappers        | 105 |     2 |  0 |   0 |  1 | 44-45 |
| Schwere Aufklarung          | home_guards2   | 132 |  5.92 |  0 |   0 |  1 | 44-45 |
| Mechanized Gebirgsjager     | storm_mech_ost | 141 | 20.42 |  1 | 160 | 12 | 44-45 |
| Combat Engineers (AP Mines) | ap_miners      | 150 |     4 |  0 |   0 | 11 | 44-45 |
| Crack Jager Squad           | elites         | 181 |  23.7 |  0 |   0 |  1 | 44-45 |
| Veteran Sturmjager Squad    | smgs           | 184 | 14.77 |  0 |   0 |  1 | 44-45 |
| Veteran Jager Squad         | riflemans      | 192 | 14.45 |  0 |   0 |  1 | 44-45 |
| Combat Engineers (AT Mines) | at_miners      | 200 |     4 |  0 |   0 | 14 | 44-45 |
| Elite Jager Squad           | stormtroopers  | 234 | 21.34 |  0 |   0 |  8 | 44-45 |
| Elite Fallschirmjager Squad | elites_para    | 386 | 45.54 |  0 |   0 |  1 | 44-45 |

#### Ostfront (ger2): Specialized soldiers (14)

| card                       | id             |  MP |   CP |   cd |     1st | rk | years |
|----------------------------|----------------|----:|-----:|-----:|--------:|---:|-------|
| Officer                    | officers_40    |   0 |  -40 | 1800 | 4320000 |  1 | 44-45 |
| Officer                    | officers       |   0 |  -40 |    1 |     600 |  1 | 44-45 |
| Karabiner 98k Jager        | riflemans2     |  13 | 1.34 |    0 |       0 |  1 | 44-45 |
| MP40 Jager                 | smgs2          |  17 | 1.44 |    0 |       0 |  1 | 44-45 |
| Panzerfaust Team           | bazookers      |  28 | 3.22 |    0 |       0 |  1 | 44-45 |
| Elite Jager Pzfst Team     | stormtroopers2 |  48 | 3.73 |    0 |       0 | 14 | 44-45 |
| Flamethrower Team          | flamers        |  54 | 1.64 |    0 |       0 |  3 | 44-45 |
| Jager RPzB 54 Team         | bazooker3      |  63 | 2.78 |    0 |       0 |  1 | 44-45 |
| PzB 39 AT-Rifle Team       | at_rifles      |  68 | 2.88 |    0 |       0 |  1 | 44-45 |
| PzB 784(r) AT-Rifle Team   | at_rifles2     |  68 | 2.88 |    0 |       0 |  1 | 44-45 |
| Jager MG Team              | mgs2           |  82 | 4.91 |    0 |       0 |  1 | 44-45 |
| Karabiner 98k Jager Sniper | snipers        |  83 | 2.05 |    0 |       0 |  8 | 44-45 |
| Elite Jager MG Team        | stormtroopers3 |  84 | 7.39 |    0 |       0 | 21 | 44-45 |
| Tank Crew                  | tankmans       | 125 |    5 |    0 |       0 |  1 | 44-45 |

#### Ostfront (ger2): Transport and supply (10)

| card                                    | id                        |  MP |           CP |  cd | 1st | rk | years |
|-----------------------------------------|---------------------------|----:|-------------:|----:|----:|---:|-------|
| Infantry Ammunition Crate (German)      | ammo_box_ger_inf_ger2     |  30 | 44-45:1 45:0 |   0 |   0 |  1 | 44-45 |
| Heavy Ammunition Crate (German)         | ammo_box_ger_art_ger2     |  75 | 44-45:1 45:0 |   0 |   0 |  1 | 44-45 |
| Opel Blitz 3.6                          | blitz3_6_ger2             | 100 |            3 |   0 |   0 |  1 | 44-45 |
| BMW R12                                 | r12_ger2                  | 105 |            2 |   0 |   0 |  1 | 44-45 |
| Kfz 15 Horch                            | kfz15_gun                 | 125 |            5 |  30 |  30 |  1 | 44-45 |
| SdKfz 250/1                             | sdkfz250_1_single         | 140 |            5 |  10 | 180 |  1 | 44-45 |
| Special-Shell Ammunition Crate (German) | ammo_box_ger_special_ger2 | 150 | 44-45:1 45:0 | 300 | 300 |  1 | 44-45 |
| SdKfz 8                                 | np_sdkfz8_ger2            | 180 |            5 |   0 |   0 |  1 | 44    |
| Opel Blitz 3.6                          | blitz3_6art_ger2          | 300 |            3 |   0 |   0 |  1 | 44-45 |
| Opel Blitz 3.6                          | blitz3_6eng_ger2          | 375 |            3 |   0 |   0 |  1 | 44-45 |

#### Ostfront (ger2): Support weapons and guns (12)

| card                    | id                      |   MP |  CP | cd |  1st | rk | years |
|-------------------------|-------------------------|-----:|----:|---:|-----:|---:|-------|
| MG 34 Lafette           | mg34_lafette_ger2       |  140 |   5 | 10 |   30 |  1 | 44-45 |
| PaK 36                  | pak36_ger2              |  150 |  10 |  0 |    0 |  1 | 44-45 |
| MG 42 Lafette           | mg42_lafette_ger2       |  160 |   5 | 10 |   30 |  1 | 44-45 |
| 2cm_flak38_ger2         | 2cm_flak38_ger2         |  200 |   5 | 30 |   90 |  1 | 44-45 |
| PaK 38 [Veteran]        | pak38_ger2              |  230 |  15 | 10 |  150 |  1 | 44-45 |
| 37mm_flak_36_ger2       | 37mm_flak_36_ger2       |  250 |   5 | 30 |  180 |  1 | 44-45 |
| 37mm_flak_36_towed_ger2 | 37mm_flak_36_towed_ger2 |  325 |  10 | 30 |  180 |  1 | 44    |
| PaK 40 [Veteran]        | pak40_ger2              |  470 | 15* | 20 |  400 |  1 | 44-45 |
| how_pak3                | how_pak3                |  545 |  20 | 20 |  400 |  1 | 44-45 |
| StuH 42 [Veteran]       | stuh42_vet              |  700 |  20 | 10 |  870 |  1 | 44-45 |
| flak36a_vet_towed_ger2  | flak36a_vet_towed_ger2  |  990 |  20 | 60 |  900 |  1 | 44-45 |
| pak43_vet_towed_ger2    | pak43_vet_towed_ger2    | 1040 |  25 | 60 | 1200 |  1 | 44-45 |

#### Ostfront (ger2): Artillery (9)

| card                        | id                        |   MP |  CP | cd |  1st | rk | years |
|-----------------------------|---------------------------|-----:|----:|---:|-----:|---:|-------|
| 5_cm_granatwerfer_36_ger2   | 5_cm_granatwerfer_36_ger2 |  110 | 2.2 | 10 |   30 |  1 | 44-45 |
| le. FH 18 M                 | lefh18_ger2               |  400 |  15 | 60 |  600 |  1 | 44-45 |
| 81mm GrW 34 [Veteran]       | sgrw_34_vet               |  420 |   5 | 10 |   30 |  1 | 44-45 |
| lefh18_towed_ger2           | lefh18_towed_ger2         |  490 |  20 | 60 |  900 |  1 | 44-45 |
| 120mm SGrW 42 [Veteran]     | sgrw_42_vet               |  770 |  10 | 60 |  600 |  1 | 44-45 |
| sfh18_towed_ger2            | sfh18_towed_ger2          |  790 |  25 | 60 | 1200 |  1 | 44-45 |
| Wespe                       | wespe_ger2                |  938 |  19 | 60 |  900 |  1 | 44-45 |
| SdKfz 138/1 Grille          | sdkfz138_1                | 1063 |  19 | 60 |  900 |  1 | 44-45 |
| SdKfz 251/1 'Stuka Zu Fuss' | sdkfz251_1_stuka          | 1500 |  20 | 60 | 1200 |  1 | 44-45 |

#### Ostfront (ger2): Light support vehicles (8)

| card                      | id            |  MP |  CP | cd | 1st | rk | years |
|---------------------------|---------------|----:|----:|---:|----:|---:|-------|
| PzKpfw I Ausf. B          | pz1b_ger2     | 200 |   5 | 10 | 320 |  1 | 44-45 |
| Flakpanzer I              | pz1_ger2      | 220 |   5 | 10 | 380 |  1 | 44-45 |
| PzKpfw II Ausf. L 'Luchs' | pz2l_ger2     | 220 |   5 | 10 | 420 |  1 | 44-45 |
| SdKfz 234/1               | sdkfz234_1    | 250 |   5 | 10 | 420 |  1 | 44-45 |
| SdKfz 7/2                 | sdkfz7_2      | 275 |   5 | 10 | 530 |  1 | 44-45 |
| Flakpanzer IV 'Ostwind'   | ostwind_ger2  | 300 |  10 | 30 | 580 |  1 | 44-45 |
| SdKfz 234 Puma            | sdkfz234_ger2 | 315 |   5 | 10 | 530 |  1 | 44-45 |
| SdKfz 234/3               | sdkfz234_3    | 350 | 10* | 10 | 530 |  1 | 44-45 |

#### Ostfront (ger2): Tanks (4)

| card                                     | id             |   MP | CP |  cd |  1st | rk | years |
|------------------------------------------|----------------|-----:|---:|----:|-----:|---:|-------|
| PzKpfw III Ausf. J                       | pz3_ger2       |  290 | 15 |  10 |  630 |  1 | 44    |
| PzKpfw 747(r) Mod. 1943                  | t34_2_ger      |  380 | 15 |  10 |  750 |  1 | 44-45 |
| PzKpfw 756(r)                            | pzkpfw756      |  675 | 20 |  60 | 1125 |  1 | 44-45 |
| PzKpfw VI Tiger Ausf. B 'Porsche Turret' | sdkfz182b_ger2 | 2200 | 40 | 120 | 2120 |  1 | 44-45 |

#### Ostfront (ger2): Tank destroyers and assault guns (5)

| card                               | id              |   MP | CP |  cd |  1st | rk | years |
|------------------------------------|-----------------|-----:|---:|----:|-----:|---:|-------|
| Jagdpanzer 38(t) Hetzer [Veteran]  | hetzer_ger2     |  750 | 15 |  10 |  840 |  1 | 44-45 |
| StuG III Ausf. G [Veteran]         | stug3g_ger2     |  750 | 15 |  10 |  950 |  1 | 44-45 |
| Panzerjager Nashorn [Veteran]      | nashorn_ger2    | 1450 | 30 |  60 | 1960 |  1 | 44-45 |
| Jagdpanzer V Jagdpanther [Veteran] | jagdpanther_vet | 1900 | 30 | 850 | 2159 |  1 | 44-45 |
| Panzerjager Tiger (P) 'Elefant'    | elefant_ger2    | 2100 | 40 | 850 | 2159 |  1 | 44-45 |

#### Ostfront (ger2): Veteran units (4)

| card                                                           | id         |   MP | CP |  cd |  1st | rk | years |
|----------------------------------------------------------------|------------|-----:|---:|----:|-----:|---:|-------|
| PzKpfw IV Ausf. J [Veteran]                                    | pz4j_ger2  |  675 | 15 |  10 |  830 |  1 | 44-45 |
| PzKpfw VI Tiger Ausf. E [Veteran]                              | pz6e_ger2  | 1400 | 30 | 600 | 1750 |  1 | 44-45 |
| PzKpfw V Panther Ausf. G [Veteran]                             | pz5g_ger2  | 1450 | 30 | 600 | 1750 |  1 | 44-45 |
| PzKpfw VI Tiger Ausf. B 'Tiger II Production Turret' [Veteran] | pz6bh_ger2 | 2750 | 40 | 120 | 2160 |  1 | 44-45 |

#### Ostfront (ger2): Special units (hero points) (14)

| card                     | id                                              |   MP |    CP |   cd |  1st | rk | years |
|--------------------------|-------------------------------------------------|-----:|------:|-----:|-----:|---:|-------|
| Panzerschreck Squad      | panzerschreck_squad_hero                        |  1sp |  5.56 |  120 |  180 |  1 | 44-45 |
| 88mm Raketenwerfer 43    | 88mm_raketenwerfer_43_hero                      |  2sp |    15 |  270 |  405 |  1 | 44-45 |
| Strafbataillon           | strafbataillon_hero                             |  2sp |  13.2 |  240 |  360 |  1 | 44-45 |
| SdKfz 234/3              | sdkfz_234_3_hero                                |  3sp |    10 |  280 |  479 |  1 | 44-45 |
| Stosstrupp               | stosstrupp_hero                                 |  3sp | 40.92 |  180 |  270 |  1 | 44-45 |
| Beutepanzer T-34/85      | beutepanzer_t_34_85_hero                        |  4sp |    15 |  600 | 1200 |  1 | 44-45 |
| Radio Operator           | radio_operator_hero                             |  4sp |     5 |  480 |  720 |  1 | 44-45 |
| SdKfz 234/4              | sdkfz_234_4_hero                                |  5sp |    10 |  360 |  675 |  1 | 45+m  |
| SdKfz 8 Flak 37          | sdkfz_8_flak_37_hero                            |  8sp |    15 |  600 | 1120 |  1 | 44-45 |
| StuG III Ausf. G Ace     | stug_iii_ausf_g_ace_hero                        |  8sp |    15 |  720 | 1250 |  1 | 44-45 |
| Sturmpanzer IV 'Brummba~ | sturmpanzer_iv_brummbar_late_production_hero    | 10sp |    30 |  720 | 1220 |  1 | 44-45 |
| Veteran Officer          | veteran_officer_hero                            | 12sp |   -60 |  600 |  600 |  1 | 44-45 |
| Schweres Wurfgerat 41    | schweres_wurfgerat_41_hero                      | 13sp |    20 |  720 | 1080 |  1 | 44-45 |
| Veteran Panzerjager Tig~ | panzerjager_tiger_ausf_b_jagdtiger_veteran_hero | 20sp |    50 | 1400 | 2156 |  1 | 44-45 |

### 4.4 Axis minor (axis_minor): 102 cards

Files: squads.set, vehicles.set

#### Axis minor: Infantry squads (17)

| card                       | id                         |  MP |    CP |  cd | 1st | rk | years |
|----------------------------|----------------------------|----:|------:|----:|----:|---:|-------|
| Vehicle Supporter          | vehic_supporter            |  25 |     2 |   0 |   0 |  1 | 42-45 |
| Sappers                    | sappers                    |  70 |     1 |   0 |   0 |  1 | 44-45 |
| Tank Crew                  | tankcrew                   |  70 |     5 |   0 |   0 |  1 | 44-45 |
| Bulgarian Infantry         | Bulgarian_Infantry         |  76 |  5.17 |  60 |  30 |  1 | 44-45 |
| Hungarian SMG Squad        | hungarian_smg_squad        |  92 |  2.18 |  30 |   0 |  1 | 44-45 |
| Veteran Tank Crew          | vet_tankcrew               | 100 |     1 |   0 |   0 |  1 | 44-45 |
| Motorized Hungarian Rifles | Motorized_Hungarian_Rifles | 109 |  9.38 |  60 |  60 |  1 | 44-45 |
| Romanian Rifle Squad       | romanian_rifle_squad       | 116 |  6.88 |  30 |   0 |  1 | 44-45 |
| Bersaglieri                | Bersaglieri                | 151 | 12.87 |  60 |   0 |  1 | 44-45 |
| Kaukopartio                | fin_kaukopartio            | 160 | 17.51 |  60 |   0 |  1 | 44-45 |
| Sissi                      | Sissi                      | 168 | 19.58 |  60 |   0 |  1 | 44-45 |
| Motorized Bersaglieri      | Bersaglieri_Mot            | 174 |  22.1 |  30 |  30 |  1 | 44-45 |
| Finnish Pioneers           | fin_pioneer                | 187 |  8.45 |  90 |   0 |  1 | 44-45 |
| Hungarian Assualt Infantry | Hungarian_Assualt_Infantry | 191 | 11.12 |  60 |   0 |  1 | 44-45 |
| Alpini                     | Alpini                     | 195 | 14.91 |  60 |   0 |  1 | 44-45 |
| Motorcycle Bersaglieri     | bersaglieri_motorcycle     | 215 | 27.81 |  60 |  60 |  1 | 44-45 |
| Paracadutisti              | Paracadutisti              | 272 | 28.98 | 120 |   0 |  1 | 44-45 |

#### Axis minor: Specialized soldiers (21)

| card                   | id             |  MP |   CP |   cd |     1st | rk | years |
|------------------------|----------------|----:|-----:|-----:|--------:|---:|-------|
| Officers               | officer        |   0 |  -40 |    1 |     600 |  1 | 41-45 |
| Officers               | officers_40    |   0 |  -40 | 1800 | 4320000 |  1 | 41-45 |
| Zb 24rifle             | zb_24rifle     |  11 |  0.6 |   10 |       0 |  1 | 44-45 |
| Carcano                | carcano        |  12 | 0.97 |   10 |       0 |  1 | 44-45 |
| Orita                  | orita          |  14 | 0.58 |   10 |       0 |  1 | 44-45 |
| Danuvia SMG            | danuvia        |  15 | 0.97 |   10 |       0 |  1 | 44-45 |
| Suomi M31              | suomi_m31      |  23 | 1.93 |   10 |       0 |  1 | 44-45 |
| Boys AT Rifle          | Boys_AT_Rifle  |  35 | 1.94 |    0 |       0 |  1 | 44-45 |
| Panzerfaust            | panzerfaust    |  36 | 1.94 |   30 |       0 |  1 | 44-45 |
| ZB vz. 26 LMG Team     | zb_vz26        |  38 | 1.92 |    0 |       0 |  1 | 44-45 |
| Alpini Breda 30        | breda30_alpini |  44 | 2.69 |   60 |       0 |  1 | 44-45 |
| Solothurn 31m          | solothurn_31m  |  45 | 2.69 |   30 |       0 |  1 | 44-45 |
| Bersaglieri Breda 30   | breda30_bers   |  49 |  3.2 |   60 |       0 |  1 | 44-45 |
| Panzershreck           | panzershreck   |  54 | 0.88 |   10 |       0 |  1 | 44-45 |
| Flamers                | flamers        |  57 | 1.93 |  150 |     150 |  1 | 44-45 |
| Paracadutisti Breda 30 | breda30_para   |  61 | 5.48 |   60 |       0 |  1 | 44-45 |
| Pzb AT Rifle           | pzb_at_Rifle   |  68 | 0.78 |    0 |       0 |  1 | 44-45 |
| Finnish Sniper         | finnish_sniper |  75 | 2.05 |  150 |       0 |  1 | 44-45 |
| AP Miners              | AP_Miners      | 100 |    2 |   10 |      10 |  1 | 44-45 |
| AT Miners              | AT_Miners      | 100 |    2 |   10 |      10 |  1 | 44-45 |
| Radioman               | Radioman       | 200 |  0.5 |    0 |       0 |  1 | 44-45 |

#### Axis minor: Transport and supply (7)

| card                           | id                   |  MP | CP | cd | 1st | rk | years |
|--------------------------------|----------------------|----:|---:|---:|----:|---:|-------|
| Infantry Ammo                  | ammo_box_axm_inf     |  50 |  5 |  0 |   0 |  1 | 44    |
| Heavy Ammo                     | ammo_box_axm_art     |  75 |  5 |  0 |   0 |  1 | 44    |
| 38/42M Botond B                | botond               |  75 |  5 | 10 |  10 |  1 | 44    |
| Special Ammo                   | ammo_box_axm_special | 100 |  5 |  0 |   0 |  1 | 44    |
| Fiat 626                       | fiat626_inf          | 100 |  8 |  0 |   0 |  1 | 44    |
| Camionette AS.42 47/ Sahariana | as423                | 120 |  6 | 60 | 180 |  1 | 42-45 |
| FIAT 626                       | fiat626_art          | 300 |  8 |  0 |   0 |  1 | 44    |

#### Axis minor: Support weapons and guns (19)

| card                         | id                       |   MP | CP | cd |  1st | rk | years |
|------------------------------|--------------------------|-----:|---:|---:|-----:|---:|-------|
| 45mm Brixia Modello 35       | Brixia45_seqx3           |   50 |  5 | 10 |   10 |  1 | 44-45 |
| 45mm Brixia Modello 35       | Brixia45_seqx2           |   75 |  5 | 10 |   10 |  1 | 44-45 |
| Bredam 31                    | bredaM31                 |  100 |  5 | 10 |   30 |  1 | 44    |
| 45mm Brixia Modello 35       | Brixia45_seq             |  100 |  5 | 10 |   10 |  1 | 44-45 |
| Breda-Safat                  | bredasafat77_stan        |  130 |  5 | 10 |   30 |  1 | 44    |
| Cannone-Mitragliera Da 20/77 | 22                       |  170 |  8 | 30 |  180 |  1 | 44    |
| Bofors                       | 37mm_bofors              |  180 |  9 | 10 |  150 |  1 | 44    |
| Resita                       | resita_seq               |  300 |  8 | 10 |  390 |  1 | 44-45 |
| 81mm GrW 34                  | sgrw_34                  |  320 |  8 | 10 |   30 |  1 | 41-45 |
| 75mm Gebirgskanone           | skoda_75mm_gebirgskanone |  320 |  8 | 30 |  180 |  1 | 44    |
| Resita                       | resita_seqx2             |  500 | 16 | 10 |  390 |  1 | 44-45 |
| 155mm Mle 1917               | 155mm_mle1917            |  650 | 20 | 60 |  660 |  1 | 44    |
| 120mm sGrW 42                | sgrw_42                  |  650 | 13 | 60 |  600 |  1 | 42-45 |
| 88mm FlaK 36                 | flak36a_fin              |  700 | 15 | 60 | 1080 |  1 | 44    |
| Cannone Da 90/53             | cannone9053              |  750 | 13 | 60 |  900 |  1 | 44    |
| Obice Da 149/40              | obice14940               |  750 | 23 | 60 | 1200 |  1 | 44    |
| pak43_towed_hun              | pak43_towed_hun          |  850 | 23 | 60 | 1200 |  1 | 44    |
| Obice Da 210/35              | obice210                 |  900 | 28 | 60 | 1200 |  1 | 44    |
| Semovente Da 149/40          | m149                     | 1100 | 17 | 60 | 1260 |  1 | 44    |

#### Axis minor: Light support vehicles (9)

| card                         | id             |  MP | CP |  cd | 1st | rk | years |
|------------------------------|----------------|----:|---:|----:|----:|---:|-------|
| Lancia 1ZM                   | Lancia1ZM      | 140 | 10 |  10 | 310 |  1 | 44    |
| Fiat Dovunque M35 2cm L/77   | fiataa35       | 160 | 12 |  10 | 180 |  1 | 44    |
| AMD-35 Panhard               | panhard_rom    | 180 | 10 |  10 | 360 |  1 | 44    |
| Fiat-Ansaldo Autoblindo AB41 | ab41           | 190 | 10 |  10 | 310 |  1 | 44    |
| 40M Csaba                    | csaba40m       | 220 | 12 |  10 | 320 |  1 | 44    |
| 39M Csaba                    | csaba39m       | 280 | 10 |  10 | 380 |  1 | 44    |
| Semovente M15/42 Contraereo  | m15_contraereo | 290 | 14 |  30 | 420 |  1 | 44    |
| 40M Nimrod                   | nimrod         | 320 | 18 |  30 | 420 |  1 | 44    |
| Carro Armato L35/L.F.        | L35LF          | 350 | 15 | 900 | 900 |  1 | 44    |

#### Axis minor: Tanks (13)

| card                     | id                  |   MP | CP |  cd |  1st | rk | years |
|--------------------------|---------------------|-----:|---:|----:|-----:|---:|-------|
| Carro Armato M11/39      | m1139_seqx2         |  200 |  7 |  10 |  490 |  1 | 44    |
| Semovente M40 Da 75/18   | m7518_seqx2         |  215 |  8 |  10 |  490 |  1 | 44    |
| Toldi I                  | toldi1              |  250 | 14 |  10 |  370 |  1 | 44    |
| Carro Armato M11/39      | m1139_seq           |  260 |  7 |  10 |  490 |  1 | 44    |
| Toldi IIa                | toldi2              |  260 | 14 |  10 |  530 |  1 | 44    |
| Semovente M40 Da 75/18   | m7518_seq           |  280 |  8 |  10 |  490 |  1 | 44    |
| BT-42                    | bt42                |  320 | 14 |  60 |  540 |  1 | 44    |
| Turan I                  | turan1              |  375 | 15 |  10 |  650 |  1 | 44    |
| Turan II                 | turan2              |  425 | 16 |  10 |  850 |  1 | 44    |
| Turan III                | turan3              |  500 | 18 |  10 |  950 |  1 | 44    |
| Zrinyi II 43M            | zrinyi2             |  550 | 14 |  10 |  950 |  1 | 44    |
| PzKpfw V Panther Ausf. G | panther5g_hungarian | 1500 | 30 |  60 | 1500 |  1 | 44    |
| PzKpfw VI Ausf. E        | pz6e_hungarian      | 1500 | 30 | 600 | 1752 |  1 | 44    |

#### Axis minor: Tank destroyers and assault guns (5)

| card                   | id        |  MP | CP | cd |  1st | rk | years |
|------------------------|-----------|----:|---:|---:|-----:|---:|-------|
| TACAM-60               | tacam_t60 | 290 | 10 | 10 |  520 |  1 | 44    |
| TACAM-R2               | tacam_r2  | 300 | 12 | 10 |  540 |  1 | 44    |
| Zrinyi I 44M           | zrinyi1   | 500 | 18 | 10 |  950 |  1 | 44    |
| Lancia 3RO             | 3ro       | 700 | 15 | 10 |  950 |  1 | 44    |
| Semovente M41 Da 90/53 | m9053     | 850 | 18 | 60 | 1080 |  1 | 44    |

#### Axis minor: Veteran units (1)

| card                | id         |  MP | CP |   cd |  1st | rk | years |
|---------------------|------------|----:|---:|-----:|-----:|---:|-------|
| Turan III [Veteran] | turan3_vet | 650 | 24 | 1130 | 1130 |  1 | 44    |

#### Axis minor: Special units (hero points) (10)

| card                        | id                         |   MP |    CP |  cd |  1st | rk | years |
|-----------------------------|----------------------------|-----:|------:|----:|-----:|---:|-------|
| Veteran Sissi               | veteran_sissi_hero         |  1sp | 21.11 | 150 |  113 |  1 | 43-45 |
| The White Death             | the_white_death_hero       |  2sp |     7 | 200 |  300 |  1 | 43-45 |
| Elite Resita                | elite_resita_hero          |  3sp |     5 |  60 |  960 |  1 | 44-45 |
| Hungarian Recon             | hungarian_recon_hero       |  3sp |    32 | 320 |  360 |  1 | 44-45 |
| Veteran Semovente Da 149/40 | m149_hero                  |  8sp |    15 | 540 | 1577 |  1 | 44-45 |
| Veteran M9053               | veteran_m9053_hero         |  8sp |    18 | 540 | 1577 |  1 | 44-45 |
| Static Defence              | static_defence_hero        | 10sp |    39 | 540 |  600 |  1 | 44-45 |
| Hungarian Mobile Unit       | hungarian_mobile_unit_hero | 12sp | 69.34 | 180 |  837 |  1 | 44-45 |
| Karl Gerat 'Thor'           | karlthor                   | 12sp |    31 | 540 | 1199 |  1 | 41-45 |
| Hungarian Tiger Ace         | hungarian_tiger_ace_hero   | 16sp |    30 | 950 | 1891 |  1 | 44-45 |

### 4.5 USA (usa): 211 cards

Files: squads_43-45.set, squads_42.set, vehicles_42.set, vehicles_43-45.set

#### USA: Infantry squads (40)

| card                             | id                    |  MP |    CP |  cd | 1st | rk | years |
|----------------------------------|-----------------------|----:|------:|----:|----:|---:|-------|
| Support Crew                     | vehic_supporter       |  25 |     2 |   0 |   0 |  1 | 43-45 |
| Support Crew                     | vehic_supporter       |  40 |     0 |   0 |   0 |  1 | 42    |
| Mine Disposal Experts            | sappers               |  50 |     2 |   0 |   0 |  1 | 42    |
| Mine Disposal Experts            | sappers               |  70 |     1 |   0 |   0 |  1 | 43-45 |
| Tank Crew                        | tankmans              |  70 |     0 |   0 |   0 |  1 | 42    |
| Tank Crew                        | tankmans              |  70 |     5 |   0 |   0 |  1 | 43-45 |
| Combat Engineers (AP Mines)      | ap_miners             | 100 |     4 |   0 |   0 | 20 | 42    |
| Combat Engineers (AP Mines)      | ap_miners             | 100 |     2 |   0 |   0 | 20 | 43-45 |
| Veteran Tank Crew                | elite_tankmans        | 100 |     1 |   0 |   0 |  1 | 43-45 |
| Veteran Tank Crew                | elite_tankmans        | 120 |     0 |   0 |   0 |  1 | 42    |
| Combat Engineers (AT Mines)      | at_miners             | 150 |     4 |   0 |   0 | 25 | 42    |
| Combat Engineers (AT Mines)      | at_miners             | 150 |     2 |   0 |   0 | 25 | 43-45 |
| Armored Rifle Squad              | smgs                  | 152 |  9.25 |   0 |   0 |  1 | 42    |
| Rifle Squad                      | riflemans             | 164 |  9.25 |   0 |   0 |  1 | 42    |
| Armored Rifle Squad              | smgs                  | 164 | 12.45 |   0 |   0 |  1 | 43-45 |
| Rifle Squad W/ 2x BARs           | riflemans_bar         | 170 |  9.25 |   0 |   0 |  1 | 42    |
| US Marine Squad                  | specialinf            | 170 | 12.25 | 210 |   0 |  1 | 42    |
| Rifle Squad                      | riflemans             | 177 |  8.06 |   0 |   0 |  1 | 43-45 |
| Assault Rifle Squad              | riflemans_assault     | 191 |  8.02 | 120 |   0 |  1 | 43-45 |
| Rifle Squad W/ 2x BARs           | riflemans_bar         | 191 |  8.55 |   0 |   0 |  1 | 43-45 |
| Mechanized Armored Rifle Squad   | mech_armor_rifles     | 203 | 13.29 |  10 | 240 |  5 | 43-45 |
| US Marine Squad                  | specialinf            | 216 | 14.85 |  60 |   0 |  1 | 43-45 |
| Ranger Squad                     | stormtroopers         | 222 |    15 | 360 |   0 |  1 | 42    |
| Combat Engineer Squad            | engineers             | 228 |  8.18 |  60 |   0 |  1 | 43-45 |
| Paramarine Squad                 | paramarines           | 234 |    18 | 360 |   0 |  1 | 42    |
| Paramarine Squad                 | paramarines           | 253 | 25.28 |  60 |   0 |  1 | 43-44 |
| Devil's Brigade Squad            | devils_brigade        | 255 |    18 | 360 |   0 | 10 | 42    |
| Devil's Brigade Squad            | devils_brigade        | 255 | 24.56 |  60 |  30 | 10 | 43-44 |
| Ranger Squad                     | stormtroopers         | 265 | 24.78 |  60 |   0 |  1 | 43-45 |
| Airborne Squad                   | elites                | 269 | 15.25 | 300 |   0 |  1 | 42    |
| Ranger Assault Squad             | stormtroopers_assault | 274 | 25.26 |  60 |   0 |  1 | 43-45 |
| Airborne Squad                   | elites                | 278 | 20.48 |  60 |   0 |  1 | 43-45 |
| Paradropped Paramarine Squad     | paramarines_drop      | 281 |    18 | 900 |   0 |  1 | 42    |
| Paradropped Paramarine Squad     | paramarines_drop      | 284 | 23.28 | 900 | 900 |  1 | 43-44 |
| Paradropped Airborne Squad       | elites_drop           | 323 | 15.25 | 900 |   0 |  1 | 42    |
| Ranger Heavy Squad               | stormtroopers_heavy   | 331 | 25.28 |  60 |   0 |  1 | 43-45 |
| Paradropped Airborne Squad       | elites_drop           | 333 | 20.48 | 900 | 900 |  1 | 43-45 |
| 101st Airborne Squad             | elites_101st          | 335 | 31.83 |  60 |   0 |  5 | 44-45 |
| Paradropped 101st Airborne Squad | elites_101st_drop     | 402 | 31.83 | 900 | 900 |  5 | 44-45 |
| Mechanized Rangers               | storm_mech            | 414 | 24.12 | 380 |   0 |  1 | 43-45 |

#### USA: Specialized soldiers (44)

| card                                     | id                 |  MP |   CP |   cd |     1st | rk | years |
|------------------------------------------|--------------------|----:|-----:|-----:|--------:|---:|-------|
| Officer                                  | officers_40        |   0 |  -40 | 1800 | 4320000 |  1 | 43-45 |
| Officer                                  | officers           |   0 |  -20 |  150 |     150 |  1 | 42    |
| Officer                                  | officers           |   0 |  -40 |    1 |     600 |  1 | 43-45 |
| M1 Carbine Rifleman                      | rifle3             |  14 | 0.75 |   30 |       0 |  1 | 42    |
| M1 Carbine Rifleman                      | rifle3             |  14 |  0.6 |   30 |       0 |  1 | 43-45 |
| Marine Shotgunner                        | shotguns           |  14 | 0.97 |   60 |       0 |  1 | 43-45 |
| Thompson SMG                             | smgs2              |  14 | 0.75 |    5 |       0 |  1 | 42    |
| Thompson SMG                             | smgs2              |  14 | 0.58 |    5 |       0 |  1 | 43-45 |
| M1 Garand Rifleman                       | riflemans2         |  15 | 0.75 |    5 |       0 |  1 | 42    |
| M1 Garand Rifleman                       | riflemans2         |  15 |  0.6 |    5 |       0 |  1 | 43-45 |
| B.A.R. Team                              | mgs2               |  23 | 0.75 |   60 |       0 |  1 | 42    |
| Marine Shotgunner                        | shotguns           |  24 |    3 |   15 |       0 |  1 | 42    |
| Bazooka Team                             | bazookers          |  33 |    2 |    0 |       0 |  1 | 42    |
| Bazooka Team                             | bazookers          |  33 | 1.28 |    0 |       0 |  1 | 43-45 |
| U.S. Marine BAR Fire Team                | elite6             |  37 |    2 |  200 |      20 |  1 | 42    |
| 30.cal M1919A6 Browning Machine Gun Team | mg2                |  40 | 0.75 |   90 |       0 |  1 | 42    |
| Airborne BAR Fire Team                   | elite3             |  45 |  2.5 |  230 |      23 |  1 | 42    |
| B.A.R. Team                              | mgs2               |  46 | 2.31 |   60 |       0 |  1 | 43-45 |
| Paramarine Johnson LMG Fire Team         | paramarine3        |  48 |    3 |  260 |      26 |  1 | 42    |
| Ranger BAR Fire Team                     | stormtrooper6      |  48 |    3 |  260 |      26 |  1 | 42    |
| Flamethrower Team                        | flamers            |  53 |    2 |  150 |     150 |  1 | 42    |
| Flamethrower Team                        | flamers            |  53 | 1.17 |   60 |       0 |  1 | 43-45 |
| Airborne BAR Fire Team                   | elite3             |  56 | 5.13 |   60 |       0 |  1 | 43-45 |
| Ranger Bazooka Team                      | stormtrooper5      |  58 |    3 |    0 |       0 |  1 | 42    |
| Ranger Bazooka Team                      | stormtrooper5      |  58 | 3.73 |    0 |       0 |  1 | 43-45 |
| 30.cal M1919A6 Browning Machine Gun Team | mg2                |  60 | 2.52 |   60 |       0 |  1 | 43-45 |
| U.S. Marine BAR Fire Team                | elite6             |  64 | 4.47 |   60 |       0 |  1 | 43-45 |
| Airborne M1919A6 MG Fire Team            | elite3b            |  67 |  2.5 |  230 |      23 |  1 | 42    |
| Sniper                                   | snipers_d          |  68 |    5 |    0 |       0 |  1 | -     |
| M1903A4 Marksman                         | snipers            |  68 |    5 |  150 |     150 |  1 | 42    |
| M1903A4 Marksman                         | snipers            |  68 | 1.56 |   60 |       0 |  1 | 43-45 |
| 101st Airborne BAR Fire Team             | elite_101st_para3  |  73 | 8.07 |   60 |       0 |  1 | 44-45 |
| Airborne M1919A6 MG Fire Team            | elite3b            |  77 | 5.31 |   60 |       0 |  1 | 43-45 |
| Ranger M18 Recoilless Rifle Team         | stormtrooper_at    |  80 | 1.73 |    0 |       0 |  1 | 45+m  |
| Paramarine Johnson LMG Fire Team         | paramarine3        |  81 | 8.49 |   60 |       0 |  1 | 43-44 |
| Ranger BAR Fire Team                     | stormtrooper6      |  89 | 8.56 |   60 |       0 |  1 | 43-45 |
| 101st Airborne M1919A6 MG Fire Team      | elite_101st_para3b |  94 | 8.32 |   60 |       0 |  1 | 44-45 |
| Radioman Mortar Call-In                  | radioman_mortar    | 200 |    5 |   60 |       0 |  1 | 43-45 |
| Radioman Mortar Call-In                  | radioman_mortar    | 300 |    5 |  300 |       0 |  1 | 42    |
| Radioman 105mm Artillery Call-In         | radioman_105       | 450 |    5 |  400 |       0 |  1 | 42    |
| Radioman 105mm Artillery Call-In         | radioman_105       | 450 |    5 |   60 |       0 |  1 | 43-45 |
| Radioman 155mm Artillery Call-In         | radioman_155       | 550 |    5 |  750 |       0 |  1 | 42    |
| Radioman 155mm Artillery Call-In         | radioman_155       | 550 |    5 |   60 |       0 |  1 | 43-45 |
| Radioman 240mm Artillery Call-In         | radioman_240       | 700 |    5 |   60 |       0 |  1 | 44-45 |

#### USA: Transport and supply (25)

| card                                 | id                  |  MP | CP |  cd |  1st | rk | years |
|--------------------------------------|---------------------|----:|---:|----:|-----:|---:|-------|
| Infantry Ammunition Crate (USA)      | ammo_box_us_inf     |  25 |  0 |   0 |    0 |  1 | 42    |
| Infantry Ammunition Crate (USA)      | ammo_box_us_inf     |  30 |  0 |   0 |    0 |  1 | 43-45 |
| Heavy Ammunition Crate (USA)         | ammo_box_us_art     |  50 |  0 |   0 |    0 |  1 | 43-45 |
| GMC CCKW                             | gmc                 |  50 |  0 |   0 |    0 |  1 | 43-45 |
| Heavy Ammunition Crate (USA)         | ammo_box_us_art     |  75 |  0 |   0 |    0 |  1 | 42    |
| GMC CCKW                             | gmc                 |  90 |  0 |   0 |    0 |  1 | 42    |
| Special-Shell Ammunition Crate (USA) | ammo_box_us_special | 100 |  0 | 300 |  300 |  1 | 42    |
| Willys MB .30 cal M1919              | np_willysmb         | 105 |  5 |  30 |   30 |  1 | 43-45 |
| Willys MB .30 cal M1919              | np_willysmb         | 125 |  0 |  30 |   30 |  1 | 42    |
| Willys MB .50 cal M2HB               | np_willysmb_50      | 135 |  5 |  60 |   60 |  1 | 43-45 |
| Special-Shell Ammunition Crate (USA) | ammo_box_us_special | 150 |  0 | 300 |  300 |  1 | 43-45 |
| Willys MB Armored .50 cal M2HB       | np_willys50         | 150 |  5 |  60 |  240 |  1 | 43-45 |
| M3A1                                 | m3_seq              | 175 |  3 |  10 |  240 |  1 | 43-45 |
| M2 Half-Track                        | m2halftrack         | 185 |  5 |  10 |  240 |  1 | 43-45 |
| GMC CCKW Heavy Ammo Truck            | gmc_art             | 200 |  0 |   0 |    0 |  1 | 43-45 |
| M2 Half-Track                        | m2halftrack         | 200 |  0 |  10 |  240 |  1 | 42    |
| M3A1                                 | m3_usa              | 200 | 3* |  10 |  240 |  1 | 42    |
| Willys MB Armored .50 cal M2HB       | np_willys50         | 200 |  0 |  60 |  240 |  1 | 42    |
| Willys AT                            | np_willysat         | 200 |  0 |  60 |  360 |  1 | 42    |
| Willys AT                            | np_willysat         | 200 |  5 |  60 |  360 |  1 | 43-45 |
| GMC CCKW                             | gmc_eng             | 250 |  0 |   0 |    0 |  1 | 42    |
| GMC CCKW                             | gmc_eng             | 250 |  0 |   0 |    0 |  1 | 43-45 |
| 2x M3A1                              | m3_seqx2            | 262 |  6 |  10 |  240 |  1 | 43-45 |
| GMC CCKW Heavy Ammo Truck            | gmc_art             | 270 |  0 |   0 |    0 |  1 | 42    |
| M4A3M                                | m4a3m_eng_single    | 350 | 3* |  60 | 1200 |  1 | 43-45 |

#### USA: Support weapons and guns (24)

| card                                  | id                        |  MP | CP | cd | 1st | rk | years |
|---------------------------------------|---------------------------|----:|---:|---:|----:|---:|-------|
| .30 cal M1919A4 Browning M2 Tripod    | 30_browning_m1919a4       | 110 | 3* | 10 |  30 |  1 | 42    |
| .30 cal M1919A4 Browning M2 Tripod    | 30_browning_m1919a4_seq   | 110 |  3 | 10 |  30 |  1 | 44    |
| .30 cal M1919 Browning 1917 Tripod    | browning_30cal            | 110 |  5 | 10 |  30 |  1 | 43-45 |
| .30 cal M1919 Browning 1917 Tripod    | browning_30cal            | 130 |  5 | 10 |  30 |  1 | 42    |
| .50 cal M2HB Browning M2 Tripod       | 50_browning_m2hb_seq      | 150 |  3 | 10 |  30 |  1 | 44    |
| .50 cal M2HB Browning 1917 Tripod     | browning_m2hb             | 150 |  5 | 10 |  30 |  1 | 43-45 |
| M3 AT Gun                             | m3cannon                  | 150 |  5 | 10 |  30 |  1 | 43-45 |
| 2x .30 cal M1919A4 Browning M2 Tripod | 30_browning_m1919a4_seqx2 | 165 |  6 | 10 |  30 |  1 | 44    |
| M3 AT Gun                             | m3cannon                  | 175 |  5 | 10 |  30 |  1 | 42    |
| .50 cal M2HB Browning M2 Tripod       | 50_browning_m2hb          | 180 | 3* | 10 |  30 |  1 | 42    |
| .50 cal M2HB Browning 1917 Tripod     | browning_m2hb             | 200 |  5 | 10 |  30 |  1 | 42    |
| M45 Maxson AA                         | maxson                    | 200 |  5 | 30 | 150 |  1 | 43-45 |
| M2 60mm Mortar                        | 60mm_brandt_usa           | 220 |  5 | 10 |  30 |  1 | 42    |
| 2x .50 cal M2HB Browning M2 Tripod    | 50_browning_m2hb_seqx2    | 225 |  6 | 10 |  30 |  1 | 44    |
| 40mm Bofors                           | bofors                    | 250 | 10 | 10 |  70 |  1 | 43-45 |
| 40mm Bofors                           | how_aa                    | 300 | 10 | 30 | 210 |  1 | 42    |
| M1 AT Gun                             | m1_57mm                   | 300 | 10 | 20 | 300 |  1 | 43-45 |
| M8                                    | m8_howitzer               | 320 | 15 | 60 | 120 |  1 | 42    |
| M8                                    | m8_howitzer               | 320 |  5 | 60 | 120 |  1 | 43-45 |
| bofors_towed                          | bofors_towed              | 335 | 13 | 30 | 240 |  1 | 43-45 |
| M1 AT Gun                             | m1_57mm                   | 350 | 10 | 20 | 300 |  1 | 42    |
| M1 81mm Mortar                        | 81mm_brandt_usa           | 385 |  5 | 10 |  30 |  1 | 42    |
| M5 AT Gun                             | np_m5cannon               | 400 | 15 | 20 | 400 |  1 | 44-45 |
| np_m5cannon_towed                     | np_m5cannon_towed         | 485 | 18 | 20 | 400 |  1 | 44-45 |

#### USA: Artillery (26)

| card                         | id                      |   MP |  CP | cd |  1st | rk | years |
|------------------------------|-------------------------|-----:|----:|---:|-----:|---:|-------|
| M2 60mm Mortar               | 60mm_brandt_usa         |  220 |   5 | 10 |   30 |  1 | 43-45 |
| M1 81mm Mortar               | 81mm_brandt_usa         |  385 |  10 | 10 |   30 |  1 | 43-45 |
| M4 Mortar Carrier            | m4halftrack             |  435 |  13 | 10 |  320 |  1 | 42    |
| M2A1 L                       | how_b                   |  495 |  15 | 60 |  900 |  1 | 42    |
| M2A1 L                       | m2a1l                   |  495 | 15* | 60 |  600 |  1 | 43-45 |
| M4 Mortar Carrier            | m4halftrack             |  535 |  19 | 10 |  320 |  1 | 43-45 |
| m2a1l_towed                  | m2a1l_towed             |  580 |  18 | 60 |  600 |  1 | 43-45 |
| M2 4.2-inch Mortar           | 4_2_inch_mortar_m_2     |  600 |  15 | 60 |  600 |  1 | 43-45 |
| M114                         | how_a                   |  720 |  20 | 60 | 1200 |  1 | 42    |
| M2A1 L [Veteran]             | m2a1l_vet               |  765 |  20 | 60 | 1200 |  1 | 43-45 |
| m2a1l_vet_towed              | m2a1l_vet_towed         |  850 |  23 | 60 | 1200 |  1 | 43-45 |
| m114_towed                   | m114_towed              |  895 |  23 | 60 | 1200 |  1 | 43-45 |
| longtom_155mm_towed          | longtom_155mm_towed     |  900 |  28 | 60 | 1200 |  1 | 43-45 |
| Longtom 155mm Howitzer       | longtom_155mm           |  900 |  25 | 60 | 1200 |  1 | 42    |
| M4A3 Calliope                | m4a3c                   |  900 |  25 | 60 | 1200 |  1 | 43-45 |
| T19 105mm HMC                | np_t19                  |  900 |  19 | 60 |  900 |  1 | 42    |
| T19 105mm HMC                | np_t19                  |  900 |  25 | 60 |  900 |  1 | 43-45 |
| M7 Priest                    | m7                      |  956 |  19 | 60 |  900 |  1 | 42    |
| m115_towed                   | m115_towed              |  990 |  28 | 60 | 1200 |  1 | 43-45 |
| M115 203mm Howitzer          | m115                    |  990 |  25 | 60 | 1200 |  1 | 42    |
| M7 Priest                    | m7                      | 1150 |  25 | 60 |  900 |  1 | 43-45 |
| m114_vet_towed               | m114_vet_towed          | 1295 |  23 | 60 | 1500 |  1 | 43-45 |
| 155mm Gun Motor Carriage M12 | m12gmc                  | 1406 |  25 | 60 | 1200 |  1 | 42    |
| longtom_155mm_vet_towed      | longtom_155mm_vet_towed | 1495 |  28 | 60 | 1500 |  1 | 43-45 |
| m115_vet_towed               | m115_vet_towed          | 1595 |  28 | 60 | 1500 |  1 | 43-45 |
| 155mm Gun Motor Carriage M12 | m12gmc                  | 1688 |  31 | 60 | 1200 |  1 | 43-45 |

#### USA: Light support vehicles (14)

| card          | id             |  MP | CP | cd | 1st | rk | years |
|---------------|----------------|----:|---:|---:|----:|---:|-------|
| M20 Scout Car | m20            | 155 |  5 | 10 | 240 |  1 | 43-45 |
| M8 Greyhound  | m8grayhound    | 220 |  5 | 10 | 420 |  1 | 43-45 |
| M15A1 CGMC    | np_m15a1       | 220 |  5 | 10 | 410 |  1 | 43-45 |
| M16 MGMC      | m16            | 250 |  5 | 10 | 360 |  1 | 43-45 |
| M5A1 Stuart   | m5a1           | 270 |  5 | 10 | 460 |  1 | 43-45 |
| M3 Stuart     | m3stuart_early | 280 |  5 | 10 | 460 |  1 | 42    |
| M5A1 Stuart   | m5a1           | 300 |  5 | 10 | 460 |  1 | 42    |
| M15A1 CGMC    | np_m15a1       | 300 |  5 | 10 | 360 |  1 | 42    |
| M24 Chaffee   | m24            | 320 | 10 | 10 | 620 |  1 | 44-45 |
| M8 Scott      | m8             | 340 | 10 | 10 | 530 |  1 | 43-45 |
| T15 75mm GMC  | np_t15         | 350 |  5 | 10 | 400 |  1 | 42    |
| T15 75mm GMC  | np_t15         | 350 |  5 | 10 | 460 |  1 | 43-45 |
| T48 57mm GMC  | np_t48         | 375 |  5 | 10 | 360 |  1 | 42    |
| T48 57mm GMC  | np_t48         | 375 |  5 | 10 | 410 |  1 | 43-45 |

#### USA: Tanks (14)

| card                   | id              |   MP |  CP |   cd |  1st | rk | years |
|------------------------|-----------------|-----:|----:|-----:|-----:|---:|-------|
| M8 Scott               | m8              |  340 |  10 |   10 |  460 |  1 | 42    |
| M4A3 Sherman           | m4a3_75_seq     |  350 |  15 |   10 |  750 |  1 | 44-45 |
| M3 Lee                 | grant_m3        |  380 |  15 |   10 |  600 |  1 | 42    |
| M4A1 Sherman           | m4a1            |  500 |  15 |   10 |  700 |  1 | 42    |
| 2x M4A3 Sherman        | m4a3_75_seqx2   |  500 |  30 |   10 |  750 |  1 | 44-45 |
| M4A3E8(76)W Sherman    | m4a3e8_seq      |  500 |  15 |   60 | 1110 |  1 | 44-45 |
| M4 Sherman             | m4sherman       |  500 |  15 |   10 |  700 |  1 | 42    |
| M4A3(105) Sherman      | m4a3_105        |  600 |  15 |   10 |  950 |  1 | 44-45 |
| M4A3R2 'Crocodile'     | m4a3_zippo      |  600 |  15 |   10 |  950 |  1 | 44-45 |
| M4A3E2 Jumbo           | m4a3e2_jumbo    |  700 |  20 |  480 | 1200 |  1 | 44-45 |
| 2x M4A3E8(76)W Sherman | m4a3e8_seqx2    |  750 |  30 |   60 | 1110 |  1 | 44-45 |
| M4A3E2(76)W Jumbo      | m4a3e2_jumbo_76 |  900 |  30 |  600 | 1500 |  1 | 45+m  |
| M26 Pershing           | m26_pershing    | 1350 |  30 |  660 | 1780 |  1 | 45+m  |
| M26E4 'Super Pershing' | m26e4           | 2100 | 35* | 1140 | 2155 |  1 | 45+m  |

#### USA: Tank destroyers and assault guns (5)

| card                     | id              |   MP | CP |  cd |  1st | rk | years |
|--------------------------|-----------------|-----:|---:|----:|-----:|---:|-------|
| 76mm GMC M10 'Wolverine' | m10wolverine    |  450 | 15 |  10 |  820 |  1 | 44-45 |
| 76mm GMC M18 'Hellcat'   | m18             |  450 | 10 |  10 |  820 |  1 | 44-45 |
| 76mm GMC M10 'Wolverine' | m10wolverine_42 |  520 | 15 |  10 |  860 |  1 | 42    |
| 90mm GMC M36 'Jackson'   | m36             |  950 | 15 | 240 | 1500 |  1 | 44-45 |
| 90mm GMC M36B1 'Jackson' | m36b1           | 1000 | 15 | 240 | 1650 |  1 | 44-45 |

#### USA: Special units (hero points) (19)

| card                          | id                                 |   MP |    CP |   cd |  1st | rk | years |
|-------------------------------|------------------------------------|-----:|------:|-----:|-----:|---:|-------|
| Red Ball Express              | red_ball_express_hero              |  1sp |     0 |  180 |  270 |  1 | 43-45 |
| Heavy Rifle Squad             | heavy_rifle_squad_hero             |  2sp |  8.53 |   90 |  135 |  1 | 43-45 |
| Marine Nightfighters          | marine_nightfighters_hero          |  2sp | 16.17 |  720 |  720 |  1 | 43-45 |
| Paradropped M8 Howitzer       | paradropped_m8_howitzer_hero       |  2sp |  17.5 |  120 |  180 |  1 | 42    |
| Paradropped M8 Howitzer       | paradropped_m8_howitzer_hero       |  2sp |  3.08 |  120 |  180 |  1 | 43-45 |
| Paradropped M1 57mm AT Gun    | paradropped_m1_57mm_at_gun_hero    |  3sp |  3.08 |  360 |  540 |  1 | 43-45 |
| M4A3R2 Croc                   | m4a3r2_croc_hero                   |  4sp |    15 |  450 |  828 |  1 | 44-45 |
| Support weapon platoon        | support_weapon_platoon_hero        |  6sp |    33 |  450 |  675 |  1 | 42    |
| Mechanized Marine Raiders     | mechanized_marine_raiders_hero     |  7sp | 61.02 |  700 |  700 |  1 | 44-45 |
| Sherman Battlegroup           | sherman_battlegroup_hero           |  7sp |    75 |  900 | 1350 |  1 | 44-45 |
| M4A3E8(76)W Fury              | m4a3e8_76_w_fury_hero              |  8sp |    20 |  900 | 1233 |  1 | 44-45 |
| Support weapon platoon        | support_weapon_platoon_hero        |  8sp |    43 |  380 |  570 |  1 | 43-45 |
| Veteran M4A3E2(76)W Jumbo     | veteran_m4a3e2_76_w_jumbo_hero     | 10sp | 47.49 |  750 | 1500 |  1 | 45+m  |
| Veteran 90mm GMC M36 Slugger  | veteran_90mm_gmc_m36_slugger_hero  | 12sp |    20 |  825 | 1650 |  1 | 44-45 |
| Veteran M26 Pershing          | veteran_m26_pershing_hero          | 14sp |    30 |  890 | 1780 |  1 | 45+m  |
| One Veteran 155mm GMC M12     | one_veteran_155mm_gmc_m12_hero     | 15sp |    25 | 1200 | 1800 |  1 | 43-45 |
| Two M7 Priest Artillery Tanks | two_m7_priest_artillery_tanks_hero | 16sp |    38 |  760 | 1140 |  1 | 42    |
| Super Pershing                | super_pershing_hero                | 18sp |    35 | 1140 | 2155 |  1 | 45+m  |
| Two M7 Priest Artillery Tanks | two_m7_priest_artillery_tanks_hero | 18sp |    50 |  900 | 1350 |  1 | 43-45 |

### 4.6 Britain (eng): 304 cards

Files: squads_42-45.set, squads_40-41.set, vehicles_41.set, vehicles_42.set, vehicles_45.set, vehicles_43-44.set

#### Britain: Infantry squads (34)

| card                            | id                 |  MP |    CP |  cd | 1st | rk | years |
|---------------------------------|--------------------|----:|------:|----:|----:|---:|-------|
| Support Crew                    | vehic_supporter    |  25 |     2 |   0 |   0 |  1 | 42-45 |
| Support Crew                    | vehic_supporter_40 |  40 |     1 |   0 |   0 |  1 | 41    |
| Mine Disposal Experts           | sappers            |  50 |     2 |   0 |   0 |  1 | 41    |
| Mine Disposal Experts           | sappers            |  70 |     1 |   0 |   0 |  1 | 42-45 |
| Tank Crew                       | tankmans           |  70 |     0 |   0 |   0 |  1 | 41    |
| Tank Crew                       | tankmans           |  70 |     5 |   0 |   0 |  1 | 42-45 |
| Combat Engineers (AP Mines)     | ap_miners          | 100 |     4 |   0 |   0 | 20 | 41    |
| Combat Engineers (AP Mines)     | ap_miners          | 100 |     2 |   0 |   0 | 20 | 42-45 |
| Veteran Tank Crew               | elite_tankmans     | 100 |     1 |   0 |   0 |  1 | 42-45 |
| Veteran Tank Crew               | elite_tankmans     | 120 |     0 |   0 |   0 |  1 | 41    |
| Assault Section W/ Thompsons    | smgs_40            | 125 |  7.75 |   0 |   0 |  1 | 41    |
| Canadian Rifle Section          | riflemans_can      | 129 |  6.51 |  60 |   0 |  1 | 42-45 |
| Rifle Section                   | riflemans_40       | 130 |  7.75 |   0 |   0 |  1 | 41    |
| Canadian Rifle Section          | riflemans_can      | 130 |  7.75 |  60 |   0 |  1 | 41    |
| Assault Section                 | smgs               | 136 | 11.25 |   0 |   0 |  1 | 42-45 |
| Combat Engineers (AT Mines)     | at_miners          | 150 |     4 |   0 |   0 | 25 | 41    |
| Combat Engineers (AT Mines)     | at_miners          | 150 |     2 |   0 |   0 | 25 | 42-45 |
| Highlanders Rifle Section       | riflemans_scot     | 151 | 14.08 |  60 |   0 |  1 | 42-45 |
| Highlanders Rifle Section       | riflemans_scot     | 153 |  12.5 |  60 |   0 |  1 | 41    |
| Rifle Section W/ PIAT           | riflemans_at       | 176 | 10.43 |   0 |   0 |  1 | 43-45 |
| Commando Section                | elites             | 188 | 19.76 |  60 |   0 |  1 | 43-45 |
| Rifle Section                   | riflemans          | 190 | 10.43 |   0 |   0 |  1 | 42-45 |
| Commando Section                | elites_40          | 195 | 15.25 | 300 |   0 |  1 | 41    |
| Commando Section                | elites_40          | 195 | 19.76 |  60 |   0 |  1 | 42    |
| Paratrooper Section             | paratroopers       | 232 |  15.5 | 330 |   0 |  1 | 41    |
| Paratrooper Section             | paratroopers       | 232 | 21.81 |  60 |   0 |  1 | 42-45 |
| SAS Section                     | stormtroopers      | 239 | 22.41 |  60 |   0 |  1 | 43-45 |
| Mechanized Rifle Section        | mech_rifles        | 248 | 13.43 |  10 | 240 |  5 | 42-45 |
| Pioneer Section                 | pioneers           | 251 | 11.58 |   0 |   0 |  1 | 43-45 |
| SAS Section                     | stormtroopers      | 255 |  17.5 | 360 |   0 |  1 | 41    |
| Paradropped Paratrooper Section | paratroopers_drop  | 278 |  15.5 | 900 |   0 |  1 | 41    |
| Paradropped Paratrooper Section | paratroopers_drop  | 278 | 21.81 | 900 | 450 |  1 | 42-45 |
| Paradropped SAS Section         | stormtroopers_drop | 287 | 22.41 | 900 | 450 |  1 | 43-45 |
| Paradropped SAS Section         | stormtroopers_drop | 306 |  17.5 | 900 |   0 |  1 | 41    |

#### Britain: Specialized soldiers (23)

| card                  | id            | MP |   CP |   cd |     1st | rk | years |
|-----------------------|---------------|---:|-----:|-----:|--------:|---:|-------|
| Officer               | officers_40   |  0 |  -40 | 1800 | 4320000 |  1 | 42-45 |
| Officer               | officers      |  0 |  -20 |  150 |     150 |  1 | 41    |
| Officer               | officers      |  0 |  -40 |    1 |     600 |  1 | 42-45 |
| SMLE Rifleman         | riflemans2_40 | 13 | 0.75 |   10 |       0 |  1 | 41    |
| SMLE Rifleman         | riflemans2    | 13 | 0.97 |   10 |       0 |  1 | 42-45 |
| Thompson SMG          | smgs2_40      | 13 | 0.75 |   10 |       0 |  1 | 41    |
| Sten Mk.II SMG        | smgs2         | 13 | 1.44 |   10 |       0 |  1 | 42-45 |
| Boys AT-Rifle Team    | at_rifles     | 32 |    2 |    0 |       0 |  1 | 41    |
| Boys AT-Rifle Team    | at_rifles     | 35 | 1.94 |    0 |       0 |  1 | 42-45 |
| Bren Gun Team         | mgs2_40       | 35 | 0.75 |   90 |       0 |  1 | 41    |
| Bren Gun Team         | mgs2          | 46 | 2.08 |   60 |       0 |  1 | 42-45 |
| Flamethrower Team     | flamers       | 52 |    2 |  150 |     150 |  1 | 41    |
| Flamethrower Team     | flamers       | 52 | 1.17 |   60 |       0 |  1 | 42-45 |
| PIAT Team             | bazookers     | 61 | 2.06 |    0 |       0 |  1 | 43-45 |
| Commando Bren MG Team | elite3        | 67 |  4.5 |  260 |      26 |  1 | 41    |
| Commando Bren MG Team | elite3        | 67 | 6.02 |   60 |       0 |  1 | 42-45 |
| SAS Bren MG Team      | stormtrooper6 | 70 | 7.37 |   60 |       0 |  1 | 42-45 |
| SAS PIAT Team         | stormtrooper5 | 72 | 4.63 |    0 |       0 |  1 | 42-45 |
| SAS Bren MG Team      | stormtrooper6 | 72 | 5.25 |  300 |      30 |  1 | 41    |
| Sniper                | snipers_d     | 79 |    5 |    0 |       0 |  1 | -     |
| Sniper                | snipers_d     | 79 | 2.77 |    0 |       0 |  1 | -     |
| SMLE Sniper           | snipers       | 79 |    5 |  150 |     150 |  1 | 41    |
| SMLE Sniper           | snipers       | 79 | 2.77 |   60 |       0 |  1 | 42-45 |

#### Britain: Transport and supply (41)

| card                                | id                      |  MP |   CP |  cd |  1st | rk | years |
|-------------------------------------|-------------------------|----:|-----:|----:|-----:|---:|-------|
| Infantry Ammunition Crate (UK)      | ammo_box_eng_inf        |  25 |    1 |   0 |    0 |  1 | 41    |
| Infantry Ammunition Crate (UK)      | ammo_box_eng_inf        |  25 |    0 |   0 |    0 |  1 | 42    |
| Infantry Ammunition Crate (UK)      | ammo_box_eng_inf        |  25 |    0 |   0 |    0 |  1 | 45    |
| Infantry Ammunition Crate (UK)      | ammo_box_eng_inf        |  30 |    1 |   0 |    0 |  1 | 43-44 |
| Bedford OYD Infantry Ammo Truck     | bedford_inf             |  50 |    0 |  60 |    0 |  1 | -     |
| Heavy Ammunition Crate (UK)         | ammo_box_eng_art        |  75 |    1 |   0 |    0 |  1 | 41    |
| Heavy Ammunition Crate (UK)         | ammo_box_eng_art        |  75 |    0 |   0 |    0 |  1 | 42    |
| Heavy Ammunition Crate (UK)         | ammo_box_eng_art        |  75 |    1 |   0 |    0 |  1 | 43-44 |
| Heavy Ammunition Crate (UK)         | ammo_box_eng_art        |  75 |    0 |   0 |    0 |  1 | 45    |
| Special-Shell Ammunition Crate (UK) | ammo_box_eng_special    | 100 |    0 | 300 |  300 |  1 | 45    |
| Bedford OYD                         | bedford                 | 100 |    1 |   0 |    0 |  1 | 41    |
| Bedford OYD                         | bedford                 | 100 |    0 |   0 |    0 |  1 | 42    |
| Bedford OYD                         | bedford                 | 100 |    2 |   0 |    0 |  1 | 43-44 |
| Bedford OYD                         | bedford                 | 100 |    0 |   0 |    0 |  1 | 45    |
| Willys MB                           | willysmb_eng            | 105 |    2 |  30 |   30 |  1 | 43-44 |
| Universal Carrier                   | universal_carrier       | 125 | 3.5* |  10 |  180 |  1 | 41    |
| Universal Carrier                   | universal_carrier       | 125 | 2.5* |  10 |  180 |  1 | 42    |
| Universal Carrier                   | universal_carrier       | 125 | 2.5* |  10 |  180 |  1 | 45    |
| Universal Carrier                   | universal_carrier_seq   | 125 |  2.5 |  10 |  180 |  1 | 43-44 |
| Willys MB                           | willysmb_eng            | 125 |    0 |  30 |   30 |  1 | 42    |
| Willys MB                           | willysmb_eng            | 125 |    0 |  30 |   30 |  1 | 45    |
| Special-Shell Ammunition Crate (UK) | ammo_box_eng_special    | 150 |    1 | 300 |  300 |  1 | 43-44 |
| M5A1                                | m3_eng_single           | 175 |   3* |  60 |  240 |  1 | 43-44 |
| 2x Universal Carrier                | universal_carrier_seqx2 | 187 |    5 |  10 |  180 |  1 | 43-44 |
| M5A1                                | m3_eng                  | 200 |   3* |  60 |  240 |  1 | 42    |
| M5A1                                | m3_eng                  | 200 |   3* |  60 |  240 |  1 | 45    |
| Dodge WC-55                         | dodgewc55               | 220 |    2 |  30 |  120 |  1 | 41    |
| Dodge WC-55                         | dodgewc55               | 220 |    0 |  30 |  120 |  1 | 42    |
| Dodge WC-55                         | dodgewc55               | 220 |    0 |  30 |  120 |  1 | 45    |
| Dodge WC-55                         | dodgewc55               | 225 |    2 |  30 |  120 |  1 | 43-44 |
| Bedford OYD                         | bedford_eng             | 250 |    1 |   0 |    0 |  1 | 41    |
| Bedford OYD                         | bedford_eng             | 250 |    0 |   0 |    0 |  1 | 42    |
| Bedford OYD                         | bedford_eng             | 250 |    2 |   0 |    0 |  1 | 43-44 |
| Bedford OYD                         | bedford_eng             | 250 |    0 |   0 |    0 |  1 | 45    |
| Bedford OYD Heavy Ammo Truck        | bedford_art             | 300 |    1 |   0 |    0 |  1 | 41    |
| Bedford OYD Heavy Ammo Truck        | bedford_art             | 300 |    0 |   0 |    0 |  1 | 42    |
| Bedford OYD Heavy Ammo Truck        | bedford_art             | 300 |    2 |   0 |    0 |  1 | 43-44 |
| Bedford OYD Heavy Ammo Truck        | bedford_art             | 300 |    0 |   0 |    0 |  1 | 45    |
| M4A3M                               | m4a3m_eng_single        | 350 |   3* |  60 | 1200 |  1 | 43-44 |
| Churchill Kangaroo                  | churchill_kangaroo      | 450 |    5 | 680 |  680 |  1 | 44    |
| Churchill Kangaroo                  | churchill_kangaroo      | 450 |    5 | 540 |  540 |  1 | 45    |

#### Britain: Support weapons and guns (36)

| card                   | id               |  MP |  CP | cd |  1st | rk | years |
|------------------------|------------------|----:|----:|---:|-----:|---:|-------|
| light_mortar_eng       | light_mortar_eng |  47 | 1.6 | 10 |   30 |  1 | 41    |
| light_mortar_eng       | light_mortar_eng |  47 | 1.6 | 10 |   30 |  1 | 42    |
| light_mortar_eng       | light_mortar_eng |  47 | 1.6 | 10 |   30 |  1 | 45    |
| BREN .303 Mk.II        | 303_bren_tripod  | 100 |   6 | 10 |   30 |  1 | 41    |
| BREN .303 Mk.II        | 303_bren_tripod  | 100 |   5 | 10 |   30 |  1 | 42    |
| BREN .303 Mk.II        | 303_bren_tripod  | 100 |   5 | 10 |   30 |  1 | 43-44 |
| BREN .303 Mk.II        | 303_bren_tripod  | 100 |   5 | 10 |   30 |  1 | 45    |
| Vickers .303 Mk.IV     | 303_vickers_mkiv | 100 |   5 | 10 |   30 |  1 | 43-44 |
| Vickers .303 Mk.IV     | 303_vickers_mkiv | 125 |   6 | 10 |   30 |  1 | 41    |
| Vickers .303 Mk.IV     | 303_vickers_mkiv | 125 |   5 | 10 |   30 |  1 | 42    |
| Vickers .303 Mk.IV     | 303_vickers_mkiv | 125 |   5 | 10 |   30 |  1 | 45    |
| QF 2-pdr               | qf2              | 150 |   5 | 10 |   30 |  1 | 43-44 |
| Oerlikon 20mm          | oerlikon         | 170 | 5.5 | 30 |  150 |  1 | 41    |
| Oerlikon 20mm          | oerlikon         | 170 |   5 | 30 |  150 |  1 | 42    |
| Oerlikon 20mm          | oerlikon         | 170 |   5 | 30 |  150 |  1 | 43-44 |
| Oerlikon 20mm          | oerlikon         | 170 |   5 | 30 |  150 |  1 | 45    |
| QF 2-pdr               | qf2              | 225 |   5 | 10 |   30 |  1 | 45    |
| QF 2-pdr               | qf2_40           | 225 |   6 | 10 |   30 |  1 | 41    |
| QF 2-pdr               | qf2_40           | 225 |   5 | 10 |   30 |  1 | 42    |
| ML 3-inch Mortar Mk.II | ml_3_inch_mk_ii  | 340 |   6 | 10 |   30 |  1 | 41    |
| ML 3-inch Mortar Mk.II | ml_3_inch_mk_ii  | 340 |   5 | 10 |   30 |  1 | 42    |
| ML 3-inch Mortar Mk.II | ml_3_inch_mk_ii  | 340 |   5 | 10 |   30 |  1 | 45    |
| QF 6-pdr               | qf6              | 350 |  10 | 20 |  300 |  1 | 44    |
| QF 6-pdr               | qf6              | 350 |  10 | 20 |  300 |  1 | 45    |
| QF 6-pdr               | qf6_42           | 350 |  10 | 20 |  300 |  1 | 42    |
| QF 6-pdr               | qf6_43           | 350 |  10 | 20 |  300 |  1 | -     |
| 3.7-Inch QF AA Mk.II   | how_aa           | 600 |  10 | 60 |  900 |  1 | 45    |
| QF 17-pdr              | qf17             | 600 |  15 | 30 |  900 |  1 | 44    |
| QF 17-pdr              | qf17             | 600 |  15 | 30 |  900 |  1 | 45    |
| QF 17-pdr              | qf17_43          | 600 |  15 | 30 |  900 |  1 | -     |
| 4.2-inch Mortar Mk.II  | 4_2_inch_mk_ii   | 620 |  10 | 60 |  600 |  1 | 42    |
| 4.2-inch Mortar Mk.II  | 4_2_inch_mk_ii   | 620 |  10 | 60 |  600 |  1 | 45    |
| qf17_towed             | qf17_towed       | 685 |  18 | 30 |  900 |  1 | 44    |
| 3.7_towed              | 3.7_towed        | 700 |  13 | 60 | 1500 |  1 | 43-44 |
| 3.7-Inch QF AA Mk.II   | how_aa           | 750 |  10 | 60 | 1080 |  1 | 41    |
| 3.7-Inch QF AA Mk.II   | how_aa           | 750 |  10 | 60 | 1080 |  1 | 42    |

#### Britain: Artillery (32)

| card                   | id                  |   MP |  CP | cd |  1st | rk | years |
|------------------------|---------------------|-----:|----:|---:|-----:|---:|-------|
| light_mortar_eng       | light_mortar_eng    |   47 | 1.6 | 10 |   30 |  1 | 43-44 |
| ML 3-inch Mortar Mk.II | ml_3_inch_mk_ii     |  340 |   5 | 10 |   30 |  1 | 43-44 |
| 3-inch Mortar Carrier  | gun_carrier_3_inch  |  390 |  15 | 10 |  320 |  1 | 41    |
| 3-inch Mortar Carrier  | gun_carrier_3_inch  |  390 |  13 | 10 |  320 |  1 | 42    |
| 3-inch Mortar Carrier  | gun_carrier_3_inch  |  390 |  13 | 10 |  320 |  1 | 45    |
| QF 25-pdr              | how_b               |  400 |  15 | 60 |  900 |  1 | 41    |
| QF 25-pdr              | how_b               |  400 |  15 | 60 |  900 |  1 | 42    |
| QF 25-pdr              | how_b               |  400 |  15 | 60 |  900 |  1 | 45    |
| QF 25-pdr              | pdr25               |  400 |  15 | 60 |  120 |  1 | 43-44 |
| 25-pdr_towed           | 25-pdr_towed        |  485 |  18 | 60 |  120 |  1 | 43-44 |
| 3-inch Mortar Carrier  | gun_carrier_3_inch  |  490 |  13 | 10 |  320 |  1 | 43-44 |
| 4.2-inch Mortar Mk.II  | 4_2_inch_mk_ii      |  620 |  10 | 60 |  600 |  1 | 43-44 |
| bl6_towed              | bl6_towed           |  632 |  18 | 60 |  720 |  1 | 43-44 |
| BL 4.5 inch Medium Gun | bl45                |  650 |  20 | 60 |  900 |  1 | 41    |
| BL 4.5 inch Medium Gun | bl45                |  650 |  20 | 60 |  900 |  1 | 42    |
| BL 4.5 inch Medium Gun | bl45                |  650 |  20 | 60 |  900 |  1 | 45    |
| BL 6" 26 cwt           | how_a               |  650 |  15 | 60 |  900 |  1 | 41    |
| BL 6" 26 cwt           | how_a               |  650 |  15 | 60 |  900 |  1 | 42    |
| BL 6" 26 cwt           | how_a               |  650 |  15 | 60 |  900 |  1 | 45    |
| Land Mattress          | land_mattress       |  650 |  20 | 60 | 1200 |  1 | 44    |
| bl45_towed             | bl45_towed          |  725 |  23 | 60 |  900 |  1 | 43-44 |
| land_mattress_towed    | land_mattress_towed |  735 |  23 | 60 | 1200 |  1 | 44    |
| Mk I Bishop            | bishop              |  750 |  19 | 60 |  900 |  1 | -     |
| Mk I Bishop            | bishop              |  750 |  19 | 60 |  900 |  1 | 42    |
| Land Mattress          | land_mattress       |  750 |  20 | 60 | 1200 |  1 | 45    |
| Long Tom               | long_tom            | 1000 |  25 | 60 | 1200 |  1 | 45    |
| M7 Priest              | m7_eng              | 1063 |  19 | 60 |  900 |  1 | 42    |
| M7 Priest              | m7_eng              | 1063 |  19 | 60 |  900 |  1 | 45    |
| BL 7.2-inch Howitzer   | bl72                | 1100 |  25 | 60 | 1200 |  1 | 45    |
| M7 Priest              | m7_eng              | 1150 |  19 | 60 |  900 |  1 | 43-44 |
| long_tom_towed_eng     | long_tom_towed_eng  | 1175 |  28 | 60 | 1200 |  1 | 43-44 |
| bl72_towed             | bl72_towed          | 1275 |  28 | 60 | 1200 |  1 | 44    |

#### Britain: Light support vehicles (37)

| card                        | id              |  MP | CP |  cd | 1st | rk | years |
|-----------------------------|-----------------|----:|---:|----:|----:|---:|-------|
| Daimler AC Mk.I             | mk2daimler_43   | 200 |  5 |  10 | 300 |  1 | 43-44 |
| Mk.VII Tetrarch             | mk7_43          | 200 |  5 |  10 | 300 |  1 | 43-44 |
| Humber Mk.II                | humber          | 210 |  5 |  60 | 300 |  1 | 43-44 |
| Mk.VII Tetrarch             | mk7             | 230 |  5 |  10 | 320 |  1 | 41    |
| Mk.VII Tetrarch             | mk7             | 230 |  5 |  10 | 320 |  1 | 42    |
| Mk.VII Tetrarch             | mk7_43          | 230 |  5 |  10 | 320 |  1 | 45    |
| Humber Mk.II                | humber          | 240 |  5 |  10 | 380 |  1 | 41    |
| Humber Mk.II                | humber          | 240 |  5 |  10 | 380 |  1 | 42    |
| Humber Mk.II                | humber          | 240 |  5 |  10 | 380 |  1 | 45    |
| Daimler AC Mk.I             | mk2daimler      | 240 |  5 |  10 | 420 |  1 | 41    |
| Daimler AC Mk.I             | mk2daimler      | 240 |  5 |  10 | 420 |  1 | 42    |
| Daimler AC Mk.I             | mk2daimler_43   | 240 |  5 |  10 | 420 |  1 | 45    |
| Crusader AA Mk.II           | crusaderaa2     | 250 | 10 |  30 | 380 |  1 | 43-44 |
| M4A3M                       | m4a3m_eng       | 250 |  0 | 150 | 150 |  1 | -     |
| Daimler AC Mk.II Littlejohn | mk2daimler_lj   | 250 |  5 |  10 | 300 |  1 | 44    |
| Staghound Mk.I              | staghound_seq   | 250 |  5 |  10 | 420 |  1 | 43-44 |
| Matilda Mk.I                | matildamk1      | 270 |  5 |  10 | 500 |  1 | -     |
| Stuart I                    | m3stuart_eng    | 280 |  5 |  10 | 460 |  1 | 42    |
| Stuart I                    | m3stuart_eng    | 280 |  5 |  10 | 460 |  1 | 43-44 |
| Stuart I                    | m3stuart_eng    | 280 |  5 |  10 | 460 |  1 | 45    |
| Crusader AA                 | crusaderaa1     | 300 | 10 |  30 | 550 |  1 | 43-44 |
| Crusader AA Mk.II           | crusaderaa2     | 300 | 10 |  30 | 519 |  1 | 45    |
| Stuart VI                   | m5a1_eng        | 300 |  5 |  10 | 460 |  1 | 42    |
| Stuart VI                   | m5a1_eng        | 300 |  5 |  10 | 460 |  1 | 43-44 |
| Stuart VI                   | m5a1_eng        | 300 |  5 |  10 | 460 |  1 | 45    |
| Matilda Mk.I                | matildamk1      | 300 |  5 |  10 | 500 |  1 | -     |
| Daimler AC Mk.II Littlejohn | mk2daimler_lj   | 300 |  5 |  10 | 420 |  1 | 45    |
| Staghound Mk.I              | staghound       | 300 |  5 |  10 | 420 |  1 | 42    |
| Staghound Mk.I              | staghound       | 300 |  5 |  10 | 420 |  1 | 45    |
| Staghound Mk.III            | staghound_mk3   | 350 |  5 |  10 | 460 |  1 | 45    |
| 2x Staghound Mk.I           | staghound_seqx2 | 365 | 10 |  10 | 420 |  1 | 43-44 |
| Valentine Mk.III            | mk3             | 370 |  5 |  10 | 540 |  1 | 42    |
| Valentine Mk.III            | mk3_43          | 370 |  5 |  10 | 540 |  1 | 45    |
| Staghound Mk.III            | staghound_mk3   | 370 |  5 |  10 | 529 |  1 | m     |
| Crusader AA                 | crusaderaa1     | 380 | 10 |  30 | 579 |  1 | 42    |
| Crusader AA                 | crusaderaa1     | 380 | 10 |  30 | 579 |  1 | 45    |
| Valentine Mk.III            | mk3             | 450 | 10 |  10 | 700 |  1 | 41    |

#### Britain: Tanks (58)

| card                              | id                     |   MP | CP |  cd |  1st | rk | years |
|-----------------------------------|------------------------|-----:|---:|----:|-----:|---:|-------|
| Valentine Mk.III                  | mk3_43                 |  220 |  5 |  10 |  480 |  1 | 43-44 |
| Matilda Mk.IIA                    | mk2a                   |  280 | 15 |  10 |  480 |  1 | 43-44 |
| Crusader Mk.III                   | mk6                    |  280 | 15 |  10 |  480 |  1 | 44    |
| Crusader Mk.I                     | crusaderi              |  300 |  5 |  10 |  440 |  1 | 42    |
| Crusader Mk.II                    | crusaderii             |  325 |  5 |  10 |  500 |  1 | 42    |
| Cruiser Mk.VIII Cromwell IV       | cromwell_mk_iv_seq     |  342 | 15 |  10 |  750 |  1 | 44    |
| Crusader Mk.I                     | crusaderi              |  350 |  5 |  10 |  700 |  1 | 41    |
| Crusader Mk.III                   | mk6                    |  350 | 15 |  10 |  600 |  1 | 45    |
| Crusader Mk.III                   | mk6_42                 |  350 | 15 |  10 |  600 |  1 | -     |
| Crusader Mk.III                   | mk6_42                 |  350 | 15 |  10 |  560 |  1 | 42    |
| Cruiser Mk.VIII Cromwell IV       | cromwell_mk_iv         |  380 | 15 |  10 |  610 |  1 | 45    |
| M3 Grant                          | m3grant                |  380 | 15 |  10 |  600 |  1 | -     |
| Sherman II                        | m4a1_eng               |  380 | 15 |  10 |  600 |  1 | 45    |
| Matilda Mk.IIA                    | mk2a                   |  380 | 15 |  10 |  600 |  1 | 45    |
| Crusader Mk.I CS                  | crusaderics            |  400 | 10 |  10 |  700 |  1 | 41    |
| Crusader Mk.I CS                  | crusaderics            |  400 | 10 |  10 |  500 |  1 | 42    |
| Crusader Mk.II                    | crusaderii             |  400 | 10 |  10 |  800 |  1 | 41    |
| M3 Grant                          | m3grant                |  400 | 15 |  10 |  600 |  1 | 42    |
| Sherman V                         | m4a4                   |  400 | 15 |  10 |  600 |  1 | 45    |
| Sherman V Tulip                   | m4a4_tulip             |  400 | 15 |  60 |  900 |  1 | m     |
| Matilda Mk.IIA                    | mk2a                   |  400 | 15 |  10 |  600 |  1 | 42    |
| Cruiser Mk.VIII Cromwell VI CS    | cromwell_mk_vi         |  405 | 15 |  10 |  750 |  1 | 44    |
| Cruiser Mk.VIII Cromwell VII      | cromwell_mk_vii        |  430 | 15 |  10 |  660 |  1 | 45    |
| Cruiser Mk.VIII Cromwell VII      | cromwell_mk_vii_seq    |  430 | 15 |  10 |  820 |  1 | 44    |
| Cruiser Mk.VIII Cromwell VI CS    | cromwell_mk_vi         |  450 | 15 |  10 |  610 |  1 | 45    |
| Sherman IIA                       | m4a1_76w_eng           |  450 | 15 |  60 | 1128 |  1 | 44    |
| Cruiser Mk.VIII Cromwell VIII CS  | cromwell_mk_viii       |  500 | 15 |  10 |  820 |  1 | 44    |
| Cruiser Mk.VIII Cromwell VIII CS  | cromwell_mk_viii       |  500 | 15 |  10 |  660 |  1 | 45    |
| Sherman II                        | m4a1_eng               |  500 | 15 |  10 |  640 |  1 | 42    |
| Sherman V Tulip                   | m4a4_tulip             |  500 | 15 |  60 |  720 |  1 | 45    |
| 2x Cruiser Mk.VIII Cromwell IV    | cromwell_mk_iv_seqx2   |  513 | 30 |  10 |  750 |  1 | 44    |
| Sherman V                         | m4a4                   |  550 | 15 |  10 |  640 |  1 | 42    |
| Matilda Mk.IIA                    | mk2a                   |  550 | 15 |  10 |  780 |  1 | 41    |
| Sherman IIA                       | m4a1_76w_eng           |  575 | 15 |  60 |  900 |  1 | 45    |
| Churchill AVRE                    | churchill_avre         |  600 | 20 |  60 | 1260 |  1 | 44    |
| Churchill AVRE                    | churchill_avre         |  600 | 20 |  60 |  960 |  1 | 45    |
| Churchill Mk.IV                   | mk4                    |  600 | 15 |  60 |  820 |  1 | 44    |
| Churchill Mk.IV                   | mk4                    |  600 | 15 |  10 |  660 |  1 | 45    |
| 2x Cruiser Mk.VIII Cromwell VII   | cromwell_mk_vii_seqx2  |  645 | 30 |  10 |  820 |  1 | 44    |
| Churchill Mk.IX                   | churchill_mk_ix        |  650 | 20 |  60 |  820 |  1 | 44    |
| Churchill Mk.IX                   | churchill_mk_ix        |  650 | 20 |  60 |  660 |  1 | 45    |
| M3 Grant                          | m3grant                |  650 | 15 |  10 |  900 |  1 | 41    |
| Churchill Mk.IV                   | mk4_42                 |  700 | 15 |  10 |  860 |  1 | 42    |
| Comet I (A34)                     | cometa34               |  750 | 15 |  60 | 1320 |  1 | 44    |
| Comet I (A34)                     | cometa34               |  750 | 15 |  60 |  960 |  1 | 45    |
| Churchill Mk.VIII CS              | churchill_mk_v_cs      |  800 | 25 |  60 | 1260 |  1 | 44    |
| Churchill Mk.VIII CS              | churchill_mk_v_cs      |  800 | 25 |  60 |  960 |  1 | 45    |
| Churchill Mk.VII                  | churchill_mk_vii       |  800 | 25 |  60 | 1260 |  1 | 44    |
| Churchill Mk.VII                  | churchill_mk_vii       |  800 | 25 |  60 |  960 |  1 | 45    |
| MK VIII Challenger (A30)          | challenger_a30         |  850 | 15 |  60 | 1380 |  1 | 44    |
| MK VIII Challenger (A30)          | challenger_a30         |  850 | 15 |  60 | 1200 |  1 | 45    |
| Churchill Crocodile               | churchill_crocodile    |  850 | 25 |  60 | 1260 |  1 | 44    |
| Churchill Crocodile               | churchill_crocodile    |  850 | 25 |  60 |  960 |  1 | 45    |
| Sherman VC Firefly                | m4a4_firefly           |  900 | 15 |  60 | 1781 |  1 | 44    |
| Sherman VC Firefly                | m4a4_firefly           |  900 | 15 |  60 | 1320 |  1 | 45    |
| Comet I (A34) [Elite Gunner]      | cometa34_elite_gun     |  950 | 15 | 700 | 1400 |  1 | 45    |
| Sherman VC Firefly [Elite Gunner] | m4a4_firefly_elite_gun | 1100 | 15 | 800 | 1600 |  1 | 45    |
| Centurion Mk.II                   | centurion              | 2000 | 30 | 850 | 1700 |  1 | -     |

#### Britain: Tank destroyers and assault guns (8)

| card                       | id                 |   MP | CP |  cd |  1st | rk | years |
|----------------------------|--------------------|-----:|---:|----:|-----:|---:|-------|
| 76mm GMC M10 'Wolverine'   | m10wolverine_eng   |  400 | 15 |  10 |  820 |  1 | 43-44 |
| 76mm GMC M10 'Wolverine'   | m10wolverine_eng   |  450 | 15 |  10 |  660 |  1 | 45    |
| 76mm GMC M10 'Wolverine'   | m10wolverine_eng   |  520 | 15 |  10 |  860 |  1 | 42    |
| Archer                     | archer             |  775 | 10 |  60 | 1120 |  1 | 43-44 |
| Archer                     | archer             |  775 | 10 |  60 |  900 |  1 | 45    |
| Achilles 1C                | achilles           |  825 | 15 |  60 | 1500 |  1 | 44    |
| Achilles 1C                | achilles           |  825 | 15 |  60 | 1200 |  1 | 45    |
| Achilles 1C [Elite Gunner] | achilles_elite_gun | 1025 | 15 | 800 | 1600 |  1 | 45    |

#### Britain: Veteran units (3)

| card                              | id                     |   MP | CP |  cd |  1st | rk | years |
|-----------------------------------|------------------------|-----:|---:|----:|-----:|---:|-------|
| Comet I (A34) [Elite Gunner]      | cometa34_elite_gun     |  950 | 15 | 700 | 1778 |  1 | 44    |
| Achilles 1C [Elite Gunner]        | achilles_elite_gun     | 1025 | 15 | 800 | 1880 |  1 | 44    |
| Sherman VC Firefly [Elite Gunner] | m4a4_firefly_elite_gun | 1100 | 15 | 800 | 2000 |  1 | 44    |

#### Britain: Special units (hero points) (32)

| card            | id                                                       |   MP |    CP |   cd |  1st | rk | years |
|-----------------|----------------------------------------------------------|-----:|------:|-----:|-----:|---:|-------|
| Smoke Barrage   | smoke_seq2                                               |  0sp |     3 |  300 |  300 |  1 | 44    |
| Smoke Barrage   | smoke_seq3                                               |  0sp |     3 |  300 |  300 |  1 | 44    |
| Smoke Barrage   | smoke_seq4                                               |  0sp |     3 |  300 |  300 |  1 | 44    |
| Smoke Barrage   | smoke_seq5                                               |  0sp |     3 |  300 |  300 |  1 | 44    |
| Smoke Barrage   | smoke_seq6                                               |  0sp |     3 |  300 |  300 |  1 | 44    |
| Royal Engineers | royal_engineers_hero                                     |  1sp |     6 |  120 |  180 |  1 | 41    |
| Royal Engineers | royal_engineers_hero                                     |  1sp |     6 |  120 |  180 |  1 | 42    |
| Royal Engineers | royal_engineers_hero                                     |  1sp |     3 |   60 |   90 |  1 | 43-44 |
| Royal Engineers | royal_engineers_hero                                     |  1sp |     6 |  120 |  180 |  1 | 45    |
| 9th Division S~ | 9th_division_squad_hero                                  |  2sp | 16.04 |   90 |  135 |  1 | 44    |
| Universal Carr~ | universal_carrier_wasp_hero                              |  2sp |     5 |  360 |  360 |  1 | 43-44 |
| Universal Carr~ | universal_carrier_wasp_hero                              |  2sp |     5 |  120 |  180 |  1 | 45    |
| Royal Artillery | royal_artillery_hero                                     |  3sp |    18 |  720 | 1080 |  1 | 43-44 |
| Smoke Barrage   | smoke_seq1                                               |  3sp |     3 |  300 |  300 |  1 | 44    |
| Staghound Mk I~ | staghound_mk_iii_hero                                    |  3sp |     5 |  300 |  450 |  1 | 44    |
| Churchill AVRE  | churchill_avre_hero                                      |  4sp |    20 |  600 | 1120 |  1 | 44    |
| Cromwell Mk. VI | cromwell_mk_vi_hero                                      |  4sp |    15 |  480 |  690 |  1 | 44    |
| Cromwell Mk. VI | cromwell_mk_vi_hero                                      |  4sp |    15 |  480 |  720 |  1 | 45    |
| RAF Hawker Typ~ | raf_hawker_typhoon_airstrike_forward_air_controller_hero |  4sp |     5 |  400 |  600 |  1 | 44    |
| Staghound Mk I~ | staghound_mk_iii_hero                                    |  4sp |     5 |  300 |  450 |  1 | 45    |
| Churchill AVRE  | churchill_avre_hero                                      |  5sp |    20 |  720 | 1080 |  1 | 45    |
| Churchill Croc~ | churchill_crocodile_hero                                 |  5sp |    25 |  900 | 1206 |  1 | 44    |
| Churchill Croc~ | churchill_crocodile_hero                                 |  7sp |    25 |  600 |  900 |  1 | 45    |
| Paratrooper Pl~ | paratrooper_platoon_hero                                 |  7sp | 68.31 |  500 |  500 |  1 | 43-44 |
| Paratrooper Pl~ | paratrooper_platoon_hero                                 |  7sp | 52.75 |  330 |  495 |  1 | 45    |
| Royal Artillery | royal_artillery_hero                                     |  7sp |    30 |  720 | 1080 |  1 | 45    |
| Royal Artillery | royal_artillery_hero                                     |  9sp |    30 |  720 | 1080 |  1 | 41    |
| Royal Artillery | royal_artillery_hero                                     |  9sp |    30 |  720 | 1080 |  1 | 42    |
| Veteran M4A4 F~ | veteran_m4a4_firefly_hero                                |  9sp |    20 | 1000 | 1880 |  1 | 44    |
| Three Heavy In~ | three_heavy_infantry_tanks_hero                          | 10sp |    75 |  700 | 1330 |  1 | 44    |
| Veteran M4A4 F~ | veteran_m4a4_firefly_hero                                | 10sp |    20 |  720 | 1080 |  1 | 45    |
| Three Heavy In~ | three_heavy_infantry_tanks_hero                          | 11sp |    50 |  650 |  975 |  1 | 45    |

### 4.7 Soviet Union (rus): 314 cards

Files: squads_43-45.set, squads_41-42.set, vehicles_41.set, vehicles_42.set, vehicles_43.set, vehicles_44-45.set

#### Soviet Union: Infantry squads (46)

| card                          | id                  |  MP |    CP |  cd | 1st | rk | years |
|-------------------------------|---------------------|----:|------:|----:|----:|---:|-------|
| Support Crew                  | vehic_supporter     |  25 |     2 |   0 |   0 |  1 | 43-45 |
| Support Crew                  | vehic_supporter_41  |  40 |     1 |   0 |   0 |  1 | 41-42 |
| Mine Disposal Experts         | sappers             |  50 |     2 |   0 |   0 |  1 | 41-42 |
| Partisan 1942                 | home_guards_42      |  67 |  2.25 |  60 |   0 |  1 | 42    |
| Reservists                    | conscripts          |  70 |   2.5 |  15 |   0 |  1 | 41-42 |
| Mine Disposal Experts         | sappers             |  70 |     1 |   0 |   0 |  1 | 43-45 |
| Tank Crew                     | tankmans            |  70 |   0.5 |   0 |   0 |  1 | 41-42 |
| Tank Crew                     | tankmans            |  70 |     5 |   0 |   0 |  1 | 43-45 |
| Partisan 1941                 | home_guards_41      |  73 |   2.5 |  60 |   0 |  1 | 41    |
| Rifle Squad 1942              | riflemans_42        |  77 |  4.75 |   0 |   0 |  1 | 42    |
| Partisan Regular Squad        | home_guards         |  80 |   2.9 | 180 |   0 |  1 | 43-45 |
| Rifle Squad 1941              | riflemans_41        |  90 |  5.75 |   0 |   0 |  1 | 41    |
| Combat Engineers (AP Mines)   | ap_miners           | 100 |     4 |   0 |   0 | 20 | 41-42 |
| Combat Engineers (AP Mines)   | ap_miners           | 100 |     2 |   0 |   0 | 20 | 43-45 |
| Veteran Tank Crew             | elite_tankmans      | 100 |     1 |   0 |   0 |  1 | 43-45 |
| SMG Squad                     | smgsv4              | 101 |  6.19 |   0 |   0 |  1 | 43-45 |
| SMG Squad                     | smgsv5              | 101 |  6.19 |   0 |   0 |  1 | 43-45 |
| Assault Rifle Squad           | riflemans_riflev4   | 107 |  7.54 |   0 |   0 |  1 | 43-45 |
| Assault Rifle Squad           | riflemans_riflev5   | 107 |  7.54 |   0 |   0 |  1 | 43-45 |
| SMG Squad                     | smgsv2              | 108 |  6.19 |   0 |   0 |  1 | 43-45 |
| SMG Squad                     | smgsv3              | 108 |  6.19 |   0 |   0 |  1 | 43-45 |
| Assault Rifle Squad           | riflemans_riflev2   | 115 |  7.54 |   0 |   0 |  1 | 43-45 |
| Assault Rifle Squad           | riflemans_riflev3   | 115 |  7.54 |   0 |   0 |  1 | 43-45 |
| Rifle Squad                   | riflemansv4         | 115 |  7.58 |   0 |   0 |  1 | 43-45 |
| Rifle Squad                   | riflemansv5         | 115 |  7.58 |   0 |   0 |  1 | 43-45 |
| Veteran Tank Crew             | elite_tankmans      | 120 |     0 |   0 |   0 |  1 | 41-42 |
| Marine Squad 1942             | elites_42           | 120 |     9 | 180 |   0 |  1 | 42    |
| Motorized SMG Squad           | smgs_mot            | 122 |  6.19 |  60 | 120 |  1 | 43-45 |
| SMG Squad                     | smgs                | 123 |  6.19 |   0 |   0 |  1 | 43-45 |
| Rifle Squad                   | riflemansv2         | 124 |  7.58 |   0 |   0 |  1 | 43-45 |
| Rifle Squad                   | riflemansv3         | 124 |  7.58 |   0 |   0 |  1 | 43-45 |
| Shock Rifle Squad             | shock               | 124 |  9.56 |  20 |   0 |  1 | 43-45 |
| Shock Troops                  | smg3                | 127 |     8 |   0 |   0 |  1 | 42    |
| Motorized Rifle Squad         | riflemans_rifle_mot | 129 |  7.54 |  60 | 120 |  1 | 43-45 |
| Assault Rifle Squad           | riflemans_rifle     | 131 |  7.54 |   0 |   0 |  1 | 43-45 |
| Sapper Squad                  | sapper_squad        | 135 |  5.32 |   0 |   0 |  1 | 43-45 |
| Marine Squad 1940             | elites_40           | 139 |    11 | 180 |   0 |  1 | 41    |
| Marine Squad                  | elites              | 139 | 11.62 |  60 |   0 |  1 | 43-45 |
| Rifle Squad                   | riflemans           | 141 |  7.58 |   0 |   0 |  1 | 43-45 |
| Shock Assault Squad           | shock_assault       | 144 |  7.96 |  20 |   0 |  1 | 43-45 |
| Combat Engineers (AT Mines)   | at_miners           | 150 |     4 |   0 |   0 | 25 | 41-42 |
| Combat Engineers (AT Mines)   | at_miners           | 150 |     2 |   0 |   0 | 25 | 43-45 |
| Mechanized Shock SMG          | shock_assault_mech  | 202 |  7.96 |  60 | 240 |  1 | 43-45 |
| BSF Marine Squad              | bsf_marines         | 203 |  21.5 | 240 |   0 |  1 | 43-45 |
| Paratrooper Squad             | paras               | 256 | 27.54 | 360 |   0 |  1 | 44-45 |
| Paradropped Paratrooper Squad | paras_drop          | 308 | 27.54 | 900 |   0 |  1 | 44-45 |

#### Soviet Union: Specialized soldiers (31)

| card                    | id              |  MP |   CP |   cd |     1st | rk | years |
|-------------------------|-----------------|----:|-----:|-----:|--------:|---:|-------|
| Officer                 | officers_40     |   0 |  -40 | 1800 | 4320000 |  1 | 43-45 |
| Officer                 | officers        |   0 |  -20 |  150 |     150 |  1 | 41-42 |
| Officer                 | officers        |   0 |  -40 |    1 |     600 |  1 | 43-45 |
| Mosin Rifleman          | riflemans2      |   9 |  0.5 |    0 |       0 |  1 | 41-42 |
| Mosin Rifleman          | riflemans2      |  10 |  0.6 |    0 |       0 |  1 | 43-45 |
| PPSh-41 SMG             | smgs2           |  10 |  0.5 |    0 |       0 |  1 | 41-42 |
| PPSh-41 SMG             | smgs2           |  14 | 0.58 |    0 |       0 |  1 | 43-45 |
| SVT-40 Rifleman         | rifle_sa        |  15 | 0.75 |   30 |       0 |  1 | 41-42 |
| SVT-40 Rifleman         | rifle_sa        |  15 | 0.68 |   30 |       0 |  1 | 43-45 |
| DP-27 Machine Gun Team  | mgs2_41         |  23 |  0.5 |   90 |       0 |  1 | 41-42 |
| Bazooka Team            | bazookers       |  29 | 1.18 |  300 |       0 |  1 | 43-45 |
| Bazooka Team            | bazookers       |  32 |    2 |  300 |       0 |  1 | 42    |
| PTRD AT-Rifle Team      | at_riflesv5     |  33 | 1.16 |    0 |       0 |  1 | 43-45 |
| DP-27 Machine Gun Team  | mgs2            |  38 | 1.71 |   90 |       0 |  1 | 43-45 |
| PTRD AT-Rifle Team      | at_riflesv4     |  41 | 1.16 |    0 |       0 |  1 | 43-45 |
| Flamethrower Team       | flamers         |  49 |    2 |  150 |     150 |  1 | 41-42 |
| Flamethrower Team       | flamers         |  49 | 0.78 |  150 |     150 |  1 | 43-45 |
| PTRD AT-Rifle Team      | at_riflesv3     |  50 | 1.16 |    0 |       0 |  1 | 43-45 |
| Marine DP-27 MG Team    | elite3_40       |  53 |    3 |  200 |       0 |  1 | 41    |
| Marine DP-27 MG Team    | elite3          |  53 |    3 |  200 |       0 |  1 | 42    |
| Marine DP-27 MG Team    | elite3          |  53 |  3.5 |  200 |       0 |  1 | 43-45 |
| PTRD AT-Rifle Team      | at_riflesv2     |  58 | 1.16 |    0 |       0 |  1 | 43-45 |
| PTRD AT-Rifle Team      | at_rifles       |  66 | 1.16 |    0 |       0 |  1 | 43-45 |
| PTRD AT-Rifle Team      | at_rifles       |  71 |    2 |    0 |       0 |  1 | 41-42 |
| Sniper                  | snipers_d       |  75 |    5 |    0 |       0 |  1 | -     |
| Mosin Sniper Team       | snipers         | 100 |   10 |  150 |     150 |  1 | 41-42 |
| Mosin Sniper Team       | snipers         | 100 |  4.1 |  150 |     150 |  1 | 43-45 |
| SVT-40 Sniper Team      | snipers3        | 100 |   10 |  150 |     150 |  1 | 41-42 |
| SVT-40 Sniper Team      | snipers3        | 100 |  4.1 |  150 |     150 |  1 | 43-45 |
| Radioman Mortar Call-In | radioman_mortar | 200 |    5 |  300 |       0 |  1 | 43-45 |
| Radioman Mortar Call-In | radioman_mortar | 250 |    5 |  300 |       0 |  1 | 41-42 |

#### Soviet Union: Transport and supply (38)

| card                                    | id                   |  MP | CP |  cd |  1st | rk | years |
|-----------------------------------------|----------------------|----:|---:|----:|-----:|---:|-------|
| Infantry Ammunition Crate (Soviet)      | ammo_box_rus_inf     |  25 |  1 |   0 |    0 |  1 | 41    |
| Infantry Ammunition Crate (Soviet)      | ammo_box_rus_inf     |  25 |  1 |   0 |    0 |  1 | 42    |
| Infantry Ammunition Crate (Soviet)      | ammo_box_rus_inf     |  25 |  0 |   0 |    0 |  1 | 43    |
| Infantry Ammunition Crate (Soviet)      | ammo_box_rus_inf     |  30 |  0 |   0 |    0 |  1 | 44-45 |
| Heavy Ammunition Crate (Soviet)         | ammo_box_rus_art     |  75 |  1 |   0 |    0 |  1 | 41    |
| Heavy Ammunition Crate (Soviet)         | ammo_box_rus_art     |  75 |  1 |   0 |    0 |  1 | 42    |
| Heavy Ammunition Crate (Soviet)         | ammo_box_rus_art     |  75 |  0 |   0 |    0 |  1 | 43    |
| Heavy Ammunition Crate (Soviet)         | ammo_box_rus_art     |  75 |  0 |   0 |    0 |  1 | 44-45 |
| M-72                                    | m72                  |  80 |  1 |   0 |    0 |  1 | 42    |
| M-72                                    | m72                  |  90 |  0 |   0 |    0 |  1 | 43    |
| M-72                                    | m72                  |  95 |  0 |   0 |    0 |  1 | 44-45 |
| Special-Shell Ammunition Crate (Soviet) | ammo_box_rus_special | 100 |  1 | 300 |  300 |  1 | 41    |
| Special-Shell Ammunition Crate (Soviet) | ammo_box_rus_special | 100 |  1 | 300 |  300 |  1 | 42    |
| Special-Shell Ammunition Crate (Soviet) | ammo_box_rus_special | 100 |  0 | 300 |  300 |  1 | 43    |
| ZiS-5                                   | zis5                 | 100 |  1 |   0 |    0 |  1 | 41    |
| ZiS-5                                   | zis5                 | 100 |  1 |   0 |    0 |  1 | 42    |
| ZiS-5                                   | zis5                 | 100 |  0 |   0 |    0 |  1 | 43    |
| ZiS-5                                   | zis5                 | 100 |  0 |   0 |    0 |  1 | 44-45 |
| GAZ-67B                                 | gaz67b               | 105 |  0 |  30 |   30 |  1 | 44-45 |
| GAZ-67B                                 | gaz67b               | 125 |  0 |  30 |   30 |  1 | 43    |
| Special-Shell Ammunition Crate (Soviet) | ammo_box_rus_special | 150 |  0 | 300 |  300 |  1 | 44-45 |
| M3A1 Scout Car                          | m3a1scout            | 160 |  5 |  10 |  240 |  1 | 44-45 |
| M3A1 Scout Car                          | m3a1scout            | 175 |  1 |  10 |  240 |  1 | 41    |
| M3A1 Scout Car                          | m3a1scout            | 175 |  1 |  10 |  240 |  1 | 42    |
| M3A1 Scout Car                          | m3a1scout            | 175 |  0 |  10 |  240 |  1 | 43    |
| M5A1                                    | m3_rus_single        | 184 |  5 |  10 |  240 |  1 | 44-45 |
| M5A1                                    | m3                   | 200 |  1 |  10 |  240 |  1 | 41    |
| M5A1                                    | m3                   | 200 |  1 |  10 |  240 |  1 | 42    |
| M5A1                                    | m3                   | 200 |  0 |  10 |  240 |  1 | 43    |
| ZiS-5                                   | zis5eng              | 250 |  1 |   0 |    0 |  1 | 41    |
| ZiS-5                                   | zis5eng              | 250 |  1 |   0 |    0 |  1 | 42    |
| ZiS-5                                   | zis5eng              | 250 |  0 |   0 |    0 |  1 | 43    |
| ZiS-5                                   | zis5eng              | 250 |  0 |   0 |    0 |  1 | 44-45 |
| T-34M                                   | t34m_single          | 300 |  5 |  60 | 1200 |  1 | 44-45 |
| ZiS-5 Heavy Ammo Truck                  | zis5art              | 300 |  1 |   0 |    0 |  1 | 41    |
| ZiS-5 Heavy Ammo Truck                  | zis5art              | 300 |  1 |   0 |    0 |  1 | 42    |
| ZiS-5 Heavy Ammo Truck                  | zis5art              | 300 |  0 |   0 |    0 |  1 | 43    |
| ZiS-5 Heavy Ammo Truck                  | zis5art              | 300 |  0 |   0 |    0 |  1 | 44-45 |

#### Soviet Union: Support weapons and guns (61)

| card              | id                  |   MP |   CP |  cd |  1st | rk | years |
|-------------------|---------------------|-----:|-----:|----:|-----:|---:|-------|
| DS-39 Degtyaryov  | ds39_degtyaryov     |   95 |    5 |  10 |   30 |  1 | 44-45 |
| DS-39 Degtyaryov  | ds39_degtyaryov     |  110 |    6 |  10 |   30 |  1 | 41    |
| DS-39 Degtyaryov  | ds39_degtyaryov     |  110 |    6 |  10 |   30 |  1 | 42    |
| DS-39 Degtyaryov  | ds39_degtyaryov     |  115 |    5 |  10 |   30 |  1 | 43    |
| Maxim 1910 HMG    | maxim_1910_30_seq   |  120 |    5 |  10 |   30 |  1 | 44-45 |
| Maxim 1910 HMG    | maxim_1910_30       |  125 |    6 |  10 |   30 |  1 | 41    |
| Maxim 1910 HMG    | maxim_1910_30       |  125 |    6 |  10 |   30 |  1 | 42    |
| Maxim 1910 HMG    | maxim_1910_30       |  130 |    5 |  10 |   30 |  1 | 43    |
| SG-43 Goryunov    | sg43_goryunov       |  130 |    5 |  10 |   30 |  1 | 43    |
| M-37              | m37                 |  135 |    6 |  10 |   30 |  1 | 41    |
| M-37              | m37                 |  135 |    6 |  10 |   30 |  1 | 42    |
| M-37              | m37                 |  135 |    5 |  10 |   30 |  1 | 43    |
| M-42              | m42                 |  150 |    5 |  10 |   30 |  1 | 44-45 |
| DShK Wheel-Mount  | dshk_stank          |  160 |    5 |  10 |   90 |  1 | 44-45 |
| M-42              | m42                 |  175 |    6 |  10 |   30 |  1 | 42    |
| M-42              | m42                 |  175 |    5 |  10 |   30 |  1 | 43    |
| 2x Maxim 1910 HMG | maxim_1910_30_seqx2 |  180 |   10 |  10 |   30 |  1 | 44-45 |
| DShK Tripod       | dshk_zenit          |  190 |    5 |  10 |   90 |  1 | 44-45 |
| DShK Wheel-Mount  | dshk_stank          |  200 |    6 |  10 |   30 |  1 | 41    |
| DShK Wheel-Mount  | dshk_stank          |  200 |    6 |  10 |   30 |  1 | 42    |
| DShK Wheel-Mount  | dshk_stank          |  200 |    5 |  10 |   30 |  1 | 43    |
| DShK Tripod       | dshk_zenit          |  200 |    6 |  10 |   30 |  1 | 41    |
| DShK Tripod       | dshk_zenit          |  200 |    6 |  10 |   30 |  1 | 42    |
| DShK Tripod       | dshk_zenit          |  200 |    5 |  10 |   30 |  1 | 43    |
| 61-K              | how_aa              |  250 |   10 |  30 |  210 |  1 | 41    |
| 61-K              | how_aa              |  250 |   10 |  30 |  210 |  1 | 42    |
| 61-K              | how_aa              |  250 |   10 |  30 |  210 |  1 | 43    |
| ZiS-3             | zis3                |  255 |   10 |  20 |  300 |  1 | 43    |
| ZiS-3             | zis3_seq            |  255 |   10 |  20 |  300 |  1 | 44-45 |
| ZiS-3             | zis3_42             |  300 |   11 |  20 |  300 |  1 | 42    |
| M-43              | m43                 |  320 |    5 |  60 |  120 |  1 | 43    |
| ZIS-2             | zis2                |  325 |   10 |  20 |  400 |  1 | 43    |
| ZIS-2             | zis2                |  325 |   10 |  20 |  400 |  1 | 44-45 |
| BM-37 82mm Mortar | bm_37               |  350 |    6 |  10 |   30 |  1 | 41    |
| BM-37 82mm Mortar | bm_37               |  350 |    6 |  10 |   30 |  1 | 42    |
| BM-37 82mm Mortar | bm_37               |  350 |    5 |  10 |   30 |  1 | 43    |
| M-43              | m43                 |  350 |    5 |  60 |  120 |  1 | 44-45 |
| zis3_towed        | zis3_towed          |  352 |   13 |  20 |  300 |  1 | 44-45 |
| 2x ZiS-3          | zis3_seqx2          |  382 |   20 |  20 |  300 |  1 | 44-45 |
| 52-K              | np_52k_43           |  400 |   15 |  30 |  600 |  1 | 43    |
| ZIS-2             | zis2                |  400 |   11 |  20 |  400 |  1 | 42    |
| zis2_towed        | zis2_towed          |  422 |   13 |  20 |  400 |  1 | 44-45 |
| ZIS-2             | zis2                |  475 |   16 |  20 |  520 |  1 | 41    |
| np_52k_43_towed   | np_52k_43_towed     |  550 |   18 |  30 |  600 |  1 | 44-45 |
| SU-122            | su122               |  550 |   10 |  60 | 1120 |  1 | 44-45 |
| 52-K              | np_52k              |  600 |   16 |  30 |  600 |  1 | 42    |
| SU-122            | su122               |  600 |   10 |  60 |  900 |  1 | 43    |
| KV-2              | kv2                 |  650 |   15 | 120 |  660 |  1 | 43    |
| KV-2              | kv2                 |  650 |   15 | 120 |  830 |  1 | 44-45 |
| PM-38             | pm_38               |  690 |   11 |  60 |  600 |  1 | 41    |
| PM-38             | pm_38               |  690 |   11 |  60 |  600 |  1 | 42    |
| PM-38             | pm_38               |  690 |   10 |  60 |  600 |  1 | 43    |
| 52-K              | np_52k              |  700 |   21 |  30 |  780 |  1 | 41    |
| SU-122            | su122               |  700 | 15.5 |  60 |  900 |  1 | 42    |
| SU-152            | su152               |  750 |   15 | 120 | 1120 |  1 | 44-45 |
| bs3_towed         | bs3_towed           |  875 |   18 |  60 | 1200 |  1 | 44-45 |
| ISU-152           | isu152              |  900 |   20 | 120 | 1120 |  1 | 44-45 |
| SU-152            | su152               |  900 |   15 | 120 |  900 |  1 | 43    |
| ISU-152           | isu152              | 1000 |   20 | 120 |  900 |  1 | 43    |
| KV-2              | kv2                 | 1000 | 20.5 | 120 | 1080 |  1 | 42    |
| KV-2              | kv2                 | 1400 | 20.5 | 600 | 1200 |  1 | 41    |

#### Soviet Union: Artillery (34)

| card                 | id             |   MP | CP | cd |  1st | rk | years |
|----------------------|----------------|-----:|---:|---:|-----:|---:|-------|
| BM-37 82mm Mortar    | bm_37_seq      |  350 |  5 | 10 |   30 |  1 | 44-45 |
| BM-8-24              | bm_8_24        |  500 | 14 | 60 |  900 |  1 | 41    |
| BM-8-24              | bm_8_24        |  500 | 14 | 60 |  900 |  1 | 42    |
| BM-8-24              | bm_8_24        |  500 | 13 | 60 |  900 |  1 | 43    |
| BM-8-24              | bm_8_24        |  500 | 13 | 60 | 1020 |  1 | 44-45 |
| M-30                 | m30_1938       |  500 | 15 | 60 |  600 |  1 | 44-45 |
| 2x BM-37 82mm Mortar | bm_37_seqx2    |  525 | 10 | 10 |   30 |  1 | 44-45 |
| m30_1938_towed       | m30_1938_towed |  597 | 18 | 60 |  600 |  1 | 44-45 |
| M-30                 | how_b          |  600 | 15 | 60 |  900 |  1 | 41    |
| M-30                 | how_b          |  600 | 15 | 60 |  900 |  1 | 42    |
| M-30                 | how_b          |  600 | 15 | 60 |  900 |  1 | 43    |
| BM-8-48              | bm8-48         |  650 | 14 | 60 |  900 |  1 | 41    |
| BM-8-48              | bm8-48         |  650 | 14 | 60 |  900 |  1 | 42    |
| BM-8-48              | bm8-48         |  650 | 13 | 60 |  900 |  1 | 43    |
| BM-8-48              | bm8-48         |  650 | 13 | 60 | 1020 |  1 | 44-45 |
| PM-38                | pm_38          |  690 | 10 | 60 |  600 |  1 | 44-45 |
| D1                   | how_a          |  725 | 20 | 60 | 1200 |  1 | 43    |
| BM-13-16 Katyusha    | bm13           |  850 | 26 | 60 | 1200 |  1 | 41    |
| BM-13-16 Katyusha    | bm13           |  850 | 25 | 60 | 1200 |  1 | 43    |
| BM-13-16 Katyusha    | bm13           |  850 | 25 | 60 | 1320 |  1 | 44-45 |
| d1_towed             | d1_towed       |  875 | 23 | 60 | 1200 |  1 | 44-45 |
| ML20 M1937           | np_ml20        |  875 | 25 | 60 | 1200 |  1 | 41    |
| ML20 M1937           | np_ml20        |  875 | 25 | 60 | 1200 |  1 | 42    |
| ML20 M1937           | np_ml20        |  875 | 25 | 60 | 1200 |  1 | 43    |
| BM-13-16 Katyusha    | bm13           |  900 | 26 | 60 | 1200 |  1 | 42    |
| np_ml20_towed        | np_ml20_towed  | 1025 | 28 | 60 | 1200 |  1 | 44-45 |
| 203-mm B-4M          | 203b4          | 1200 | 26 | 60 | 1200 |  1 | 41    |
| 203-mm B-4M          | 203b4          | 1200 | 26 | 60 | 1200 |  1 | 42    |
| 203-mm B-4M          | 203b4          | 1200 | 25 | 60 | 1200 |  1 | 43    |
| BM-31-12             | np_bm31        | 1450 | 25 | 60 | 1320 |  1 | 44-45 |
| 280-mm BR-5          | 280br5         | 1500 | 26 | 60 | 1200 |  1 | 41    |
| 280-mm BR-5          | 280br5         | 1500 | 26 | 60 | 1200 |  1 | 42    |
| 280-mm BR-5          | 280br5         | 1500 | 25 | 60 | 1200 |  1 | 43    |
| 280-mm BR-5          | 280br5         | 1600 | 25 | 60 | 1200 |  1 | 44-45 |

#### Soviet Union: Light support vehicles (31)

| card      | id       |  MP |   CP | cd | 1st | rk | years |
|-----------|----------|----:|-----:|---:|----:|---:|-------|
| BA-64     | ba64     | 130 |    5 | 10 | 320 |  1 | 44-45 |
| T-26      | t26      | 150 |    5 | 10 | 440 |  1 | 44-45 |
| BA-64     | ba64     | 180 |  5.5 | 10 | 320 |  1 | 42    |
| BA-64     | ba64     | 180 |    5 | 10 | 320 |  1 | 43    |
| GAZ AA-4M | gazaaa4m | 180 |  6.5 | 30 |  90 |  1 | 41    |
| GAZ AA-4M | gazaaa4m | 180 |  6.5 | 30 |  90 |  1 | 42    |
| GAZ AA-4M | gazaaa4m | 180 |    5 | 30 |  90 |  1 | 43    |
| GAZ AA-4M | gazaaa4m | 180 |    5 | 30 |  90 |  1 | 44-45 |
| BT-5      | bt5      | 190 |    5 | 10 | 440 |  1 | 44-45 |
| T-26      | t26      | 200 |  5.5 | 10 | 380 |  1 | 41    |
| T-26      | t26      | 200 |  5.5 | 10 | 380 |  1 | 42    |
| T-26      | t26      | 200 |    5 | 10 | 380 |  1 | 43    |
| BT-5      | bt5      | 210 |  5.5 | 10 | 380 |  1 | 41    |
| BT-5      | bt5      | 210 |  5.5 | 10 | 380 |  1 | 42    |
| BT-5      | bt5      | 210 |    5 | 10 | 380 |  1 | 43    |
| T-60      | t60      | 210 |    5 | 10 | 420 |  1 | 44-45 |
| BA-11     | ba11     | 220 |  5.5 | 10 | 360 |  1 | 41    |
| BT-7      | bt7_37_1 | 220 |  5.5 | 10 | 380 |  1 | 41    |
| BT-7      | bt7_37_1 | 220 |  5.5 | 10 | 380 |  1 | 42    |
| BT-7      | bt7_37_1 | 220 |    5 | 10 | 380 |  1 | 43    |
| T-70      | t70      | 250 |    5 | 10 | 440 |  1 | 44-45 |
| ZSU-37    | zsu37    | 250 |    5 | 10 | 460 |  1 | 43    |
| T-60      | t60      | 260 |  5.5 | 10 | 420 |  1 | 41    |
| T-60      | t60      | 260 |  5.5 | 10 | 420 |  1 | 42    |
| T-60      | t60      | 260 |    5 | 10 | 420 |  1 | 43    |
| BT-7a     | bt7a     | 300 |   10 | 10 | 530 |  1 | 44-45 |
| T-70      | t70      | 300 |  5.5 | 10 | 440 |  1 | 42    |
| T-70      | t70      | 300 |    5 | 10 | 440 |  1 | 43    |
| BT-7a     | bt7a     | 320 | 15.5 | 10 | 440 |  1 | 41    |
| BT-7a     | bt7a     | 320 | 15.5 | 10 | 440 |  1 | 42    |
| BT-7a     | bt7a     | 320 |   10 | 10 | 440 |  1 | 43    |

#### Soviet Union: Tanks (36)

| card               | id          |   MP |   CP |  cd |  1st | rk | years |
|--------------------|-------------|-----:|-----:|----:|-----:|---:|-------|
| M3 Lee             | grant_m3r   |  270 |   15 |  10 |  680 |  1 | 44-45 |
| T-34-76 1943       | t34_2_seq   |  350 |   10 |  10 |  750 |  1 | 44-45 |
| T-34-76 Mod. 1941  | t34_41      |  360 |   10 |  10 |  540 |  1 | 43    |
| T-34-76 Mod. 1942  | t34_42      |  360 |   10 |  10 |  540 |  1 | 43    |
| T-34-76 1943       | t34_2       |  370 |   10 |  10 |  540 |  1 | 43    |
| T-34-76 Mod. 1940  | t34_0       |  450 | 15.5 |  10 |  700 |  1 | 42    |
| T-34-76 Mod. 1941  | t34_41      |  480 | 15.5 |  10 |  750 |  1 | 42    |
| T-34-57            | t34_1       |  500 |   10 | 600 |  600 |  1 | 43    |
| T-34-57            | t34_1       |  500 |   10 | 750 |  750 |  1 | 44-45 |
| T-34-76 Mod. 1942  | t34_42      |  500 | 15.5 |  10 |  800 |  1 | 42    |
| OT-34-76 Mod. 1943 | ot34_2      |  520 |   10 | 540 |  540 |  1 | 43    |
| OT-34-76 Mod. 1943 | ot34_2      |  520 |   10 | 750 |  750 |  1 | 44-45 |
| KV-1               | kv1         |  525 |   15 |  60 |  750 |  1 | 44-45 |
| T-34-76 1943       | t34_2_seqx2 |  525 |   20 |  10 |  750 |  1 | 44-45 |
| KV-8               | kv8_41      |  550 |   15 | 900 |  900 |  1 | 44-45 |
| T-34-57            | t34_1       |  550 | 15.5 | 800 |  800 |  1 | 42    |
| KV-1 Mod. 1940     | kv1_41      |  600 | 20.5 |  60 |  960 |  1 | 42    |
| KV-8               | kv8_41      |  600 | 20.5 |  60 | 1020 |  1 | 42    |
| KV-8               | kv8_41      |  600 |   15 | 660 |  660 |  1 | 43    |
| KV-1               | kv1         |  625 |   15 |  60 |  540 |  1 | 43    |
| KV-1s              | kv1s        |  625 |   15 |  60 |  540 |  1 | 43    |
| T-34-85 1944       | t34_3_seq   |  625 |   10 |  60 | 1170 |  1 | 44-45 |
| KV-1               | kv1_42      |  700 | 20.5 |  60 | 1020 |  1 | 42    |
| KV-1s              | kv1s_42     |  700 | 20.5 |  60 | 1020 |  1 | 42    |
| T-34-76 Mod. 1940  | t34_0       |  700 | 15.5 |  10 |  900 |  1 | 41    |
| T-34-76 Mod. 1941  | t34_41      |  725 | 15.5 |  10 |  900 |  1 | 41    |
| KV-85              | kv85        |  750 |   25 | 300 | 1239 |  1 | 44-45 |
| T-34-57            | t34_1       |  750 | 15.5 |  10 | 1000 |  1 | 41    |
| IS-1               | is1         |  900 |   25 | 540 | 1496 |  1 | 44-45 |
| KV-85              | kv85        |  900 |   25 | 300 |  900 |  1 | 43    |
| 2x T-34-85 1944    | t34_3_seqx2 |  937 |   20 |  60 | 1170 |  1 | 44-45 |
| IS-1               | is1         | 1150 |   25 | 600 | 1200 |  1 | 43    |
| KV-1 Mod. 1940     | kv1_41      | 1250 | 20.5 | 600 | 1200 |  1 | 41    |
| IS-2 Mod. 1944     | is2         | 1800 |   25 | 850 | 2159 |  1 | 45+m  |
| IS-2 Mod. 1944     | is2_44      | 1800 |   25 | 850 | 2159 |  1 | 44    |
| IS-2 Mod. 1943     | is122       | 1900 |   25 | 850 | 1700 |  1 | 43    |

#### Soviet Union: Tank destroyers and assault guns (11)

| card    | id        |   MP |   CP |  cd |  1st | rk | years |
|---------|-----------|-----:|-----:|----:|-----:|---:|-------|
| SU-76   | su76      |  280 |    5 |  10 |  460 |  1 | 43    |
| SU-76   | su76      |  280 |    5 |  10 |  580 |  1 | 44-45 |
| SU-76   | su76      |  325 | 10.5 |  10 |  560 |  1 | 42    |
| ZiS-30  | zis_30    |  350 |    5 | 700 |  700 |  1 | 43    |
| ZiS-30  | zis_30    |  425 | 10.5 |  10 |  700 |  1 | 42    |
| ZiS-30  | zis_30    |  450 | 10.5 |  10 |  700 |  1 | 41    |
| SU-85   | su85      |  500 |   10 |  60 |  980 |  1 | 44-45 |
| SU-85   | su85      |  600 |   10 |  60 |  900 |  1 | 43    |
| ISU-122 | isu122    | 1300 |   25 | 800 | 2000 |  1 | 45+m  |
| ISU-122 | isu122_44 | 1300 |   25 | 800 | 2000 |  1 | 44    |
| SU-100  | su100     | 1500 |   25 | 850 | 2129 |  1 | 44-45 |

#### Soviet Union: Special units (hero points) (26)

| card                            | id                                    |   MP |    CP |   cd |  1st | rk | years |
|---------------------------------|---------------------------------------|-----:|------:|-----:|-----:|---:|-------|
| PTR Anti Tank Detachment        | ptr_anti_tank_detachment_hero         |  1sp |  3.48 |  120 |  300 |  1 | 44-45 |
| Veteran Sniper                  | veteran_sniper_hero                   |  1sp |    10 |  240 |  360 |  1 | 43    |
| Veteran Sniper                  | veteran_sniper_hero                   |  1sp |   9.1 |  240 |  360 |  1 | 44-45 |
| Rifle Platoon                   | rifle_platoon_hero                    |  2sp | 17.25 |  240 |  360 |  1 | 41    |
| Rifle Platoon                   | rifle_platoon_hero                    |  2sp | 17.25 |  240 |  360 |  1 | 42    |
| Rifle Platoon                   | rifle_platoon_hero                    |  2sp | 17.25 |  240 |  360 |  1 | 43    |
| Rifle Platoon                   | rifle_platoon_hero                    |  3sp | 20.94 |  120 |  180 |  1 | 44-45 |
| Stalin's Gamble                 | stalins_gamble_hero                   |  4sp |    10 |  360 |  360 |  1 | 44-45 |
| T-34-85                         | t_34_85_hero                          |  4sp |    10 |  750 | 1050 |  1 | 44-45 |
| 2x OT-34s W/ Tank Riders        | dual_ot_34s_w_tank_riders_hero        |  5sp | 27.76 |  750 |  750 |  1 | 44-45 |
| T-34-76 Platoon                 | t_34_76_platoon_hero                  |  6sp |    30 |  400 |  750 |  1 | 44-45 |
| BS-3 W/ T34M                    | bs_3_w_t34m_hero                      |  7sp |    18 |  900 | 1350 |  1 | 44-45 |
| ISU-122                         | isu_122_hero_44                       |  7sp |    25 |  800 | 2000 |  1 | 44    |
| Stalin's Organ                  | stalins_organ_hero                    |  7sp |    25 |  600 | 1320 |  1 | 44-45 |
| ISU-122                         | isu_122_hero                          |  8sp |    20 |  600 |  900 |  1 | 43    |
| ISU-122                         | isu_122_hero                          |  8sp |    25 |  800 | 2000 |  1 | 45+m  |
| T-34-76 Platoon                 | t_34_76_platoon_hero                  |  8sp |    30 |  400 |  600 |  1 | 43    |
| 2x D-1 152mm Artillery W/ T34Ms | dual_d_1_152mm_artillery_w_t34ms_hero | 12sp |    46 |  800 | 1200 |  1 | 44-45 |
| 2x IS-1 Heavy Tanks             | dual_is_1_heavy_tanks_hero            | 12sp |    50 |  800 | 1440 |  1 | 44-45 |
| Stalin's Organ                  | stalins_organ_hero                    | 16sp |    75 |  960 | 1440 |  1 | 41    |
| Stalin's Organ                  | stalins_organ_hero                    | 16sp |    75 |  960 | 1440 |  1 | 42    |
| Stalin's Organ                  | stalins_organ_hero                    | 16sp |    75 |  960 | 1440 |  1 | 43    |
| Stalin's Sledgehammers          | stalins_sledgehammers_hero            | 17sp |    50 | 1200 | 1800 |  1 | 44-45 |
| Stalin's Sledgehammers          | stalins_sledgehammers_hero            | 20sp |    50 | 1200 | 1800 |  1 | 41    |
| Stalin's Sledgehammers          | stalins_sledgehammers_hero            | 20sp |    50 | 1200 | 1800 |  1 | 42    |
| Stalin's Sledgehammers          | stalins_sledgehammers_hero            | 20sp |    50 | 1200 | 1800 |  1 | 43    |

### 4.8 Soviet Guards (rus_guard): 95 cards

Files: squads_43-45.set, vehicles_43-45.set

#### Soviet Guards: Infantry squads (16)

| card                           | id                         |  MP |    CP |  cd | 1st | rk | years |
|--------------------------------|----------------------------|----:|------:|----:|----:|---:|-------|
| Guards Support Crew            | vehic_supporter            |  35 |     2 |   0 |   0 |  1 | 43-45 |
| Recon Squad                    | recons                     |  71 |  3.89 |   0 |   0 |  1 | 43-45 |
| Guards Tank Crew               | tankmans                   |  90 |     5 |   0 |   0 |  1 | 43-45 |
| AP Miners                      | ap_miners                  | 100 |     2 |   0 |   0 | 20 | 43-45 |
| Veteran Guards Tank Crew       | elite_tankmans             | 100 |     1 |   0 |   0 |  1 | 43-45 |
| Guards Sapper Squad            | sapper_squad               | 136 | 11.51 |   0 |   0 |  1 | 43-45 |
| Guards SMG Squad               | specialinf_smg             | 147 |  14.4 |   0 |   0 |  1 | 43-45 |
| AT Miners                      | at_miners                  | 150 |     2 |   0 |   0 | 25 | 43-45 |
| Guards Rifle Squad             | specialinf_rifle           | 168 | 17.25 |   0 |   0 |  1 | 44-45 |
| Elite Guards SMG Squad         | elite_guards_smg           | 170 |  19.3 | 240 |   0 |  1 | 43-45 |
| Guards Assault Rifle Squad     | specialinf                 | 178 | 17.05 |   0 |   0 |  1 | 44-45 |
| Elite Guards Rifle Squad       | elite_guards               | 203 | 22.49 | 240 |   0 |  1 | 44-45 |
| Guards Shock SMG Squad         | guards_shock_assault       | 214 | 20.01 | 120 |   0 |  1 | 43-45 |
| Guards Shock Rifle Squad       | guards_shock               | 216 | 22.81 | 120 |   0 |  1 | 43-45 |
| Elite Guards Shock SMG Squad   | elite_guards_shock_assault | 236 |  24.6 | 300 |   0 |  1 | 43-45 |
| Elite Guards Shock Rifle Squad | elite_guards_shock         | 254 | 27.59 | 300 |   0 |  1 | 43-45 |

#### Soviet Guards: Specialized soldiers (12)

| card                 | id             |  MP |   CP |   cd |     1st | rk | years |
|----------------------|----------------|----:|-----:|-----:|--------:|---:|-------|
| Officer              | officers_40    |   0 |  -40 | 1800 | 4320000 |  1 | 43-45 |
| Officer              | officers       |   0 |  -40 |    1 |     600 |  1 | 43-45 |
| Mosin Rifleman       | riflemans2     |  13 | 1.54 |    5 |       0 |  1 | 43-45 |
| Guards PPSh-41 SMG   | smg            |  16 | 1.44 |    5 |       0 |  1 | 43-45 |
| SVT-40 Rifleman      | rifle_sa       |  17 | 1.54 |   30 |       0 |  1 | 43-45 |
| Guards PPS-43 SMG    | smg2           |  17 | 1.44 |    5 |       0 |  1 | 43-45 |
| Guards Bazooka Team  | bazookers      |  38 | 2.78 |  300 |       0 |  1 | 43-45 |
| DP-27 Team           | mgs2           |  51 | 3.59 |   90 |       0 |  1 | 43-45 |
| Guards PIAT Infantry | bazookers_piat |  65 | 2.98 |  300 |       0 |  1 | 43-45 |
| Guards PTRS AT-Rifle | at_rifles      | 101 | 2.41 |    0 |       0 |  1 | 43-45 |
| Guards Mosin Sniper  | snipers        | 105 | 5.54 |   90 |      90 |  1 | 43-45 |
| Guards SVT Sniper    | snipers3       | 105 | 5.54 |   90 |      90 |  1 | 43-45 |

#### Soviet Guards: Transport and supply (11)

| card                                | id                         |  MP |                CP |  cd |  1st | rk | years |
|-------------------------------------|----------------------------|----:|------------------:|----:|-----:|---:|-------|
| Infantry Ammunition Crate (Soviet ~ | ammo_box_rus_inf_guard     |  30 |                 0 |   0 |    0 |  1 | 43-45 |
| Heavy Ammunition Crate (Soviet Uni~ | ammo_box_rus_art_guard     |  75 |                 0 |   0 |    0 |  1 | 43-45 |
| Zis-5 Infantry Ammo                 | zis5_guard                 | 100 |                 0 |   0 |    0 |  1 | 43-45 |
| M-72                                | m72_guard                  | 105 |                 0 |   0 |    0 |  1 | 43-45 |
| Gaz-67b                             | gaz67b_guard               | 135 |                 0 |  30 |   30 |  1 | 43-45 |
| Special Ammunition Crate (Soviet U~ | ammo_box_rus_special_guard | 150 |                 0 | 300 |  300 |  1 | 43-45 |
| M3A1 Scout Car                      | m3a1scout_guard            | 160 | 43:0 44-45:5 45:5 |  10 |  240 |  1 | 43-45 |
| M3 Halftrack                        | m3_guard                   | 184 |                 5 |  10 |  240 |  1 | 43-45 |
| Zis-5 Engineer Truck                | zis5eng_guard              | 250 |                 0 |   0 |    0 |  1 | 43-45 |
| T-34M                               | t34m_guard                 | 300 |                 5 |  60 | 1200 |  1 | 43-45 |
| Zis-5 Heavy Ammo                    | zis5art_guard              | 300 |                 0 |   0 |    0 |  1 | 43-45 |

#### Soviet Guards: Support weapons and guns (15)

| card                     | id                    |   MP | CP |  cd |  1st | rk | years |
|--------------------------|-----------------------|-----:|---:|----:|-----:|---:|-------|
| SG-43 Goryunov MG Tripod | sg43_goryunov_guard   |  160 |  5 |  10 |   30 |  1 | 43-45 |
| DShK Wheeled Mount       | dshk_stank_guard      |  220 |  5 |  10 |   30 |  1 | 43-45 |
| DShK Tripod              | dshk_zenit_guard      |  220 |  5 |  10 |   30 |  1 | 43-45 |
| M-42 [Guards]            | m42_guard             |  225 |  5 |  10 |   30 |  1 | 43-45 |
| 61-K                     | k61                   |  250 | 10 |  30 |  210 |  1 | 43-45 |
| ZiS-3 [Veteran]          | zis3_guard            |  305 | 10 |  20 |  300 |  1 | 43-45 |
| M-43                     | m43_guard             |  320 |  5 |  60 |  120 |  1 | 43-45 |
| 61k_towed_guard          | 61k_towed_guard       |  347 | 13 |  30 |  210 |  1 | 43-45 |
| ZIS-2 [Veteran]          | zis2_guard            |  375 | 10 |  20 |  400 |  1 | 43-45 |
| zis3_towed_guard         | zis3_towed_guard      |  402 | 13 |  20 |  300 |  1 | 43-45 |
| zis2_towed_guard         | zis2_towed_guard      |  472 | 13 |  20 |  400 |  1 | 43-45 |
| np_52k_43_towed_guard    | np_52k_43_towed_guard |  650 | 18 |  30 |  600 |  1 | 43-45 |
| SU-122                   | su122_guard           |  650 | 10 |  60 | 1120 |  1 | 43-45 |
| bs3_towed_guard          | bs3_towed_guard       | 1000 | 23 |  60 | 1200 |  1 | 44-45 |
| ISU-152 [Veteran]        | isu152_guard          | 1000 | 25 | 120 | 1120 |  1 | 43-45 |

#### Soviet Guards: Artillery (11)

| card                 | id                   |   MP |                  CP | cd |  1st | rk | years |
|----------------------|----------------------|-----:|--------------------:|---:|-----:|---:|-------|
| BM-37 [Veteran]      | bm_37_guard          |  450 |                  10 | 10 |   30 |  1 | 43-45 |
| BM-8-24              | bm_8_24_guard        |  500 |                  13 | 60 | 1320 |  1 | 43-45 |
| 1938 M30             | m30_1938_guard       |  500 |                  15 | 60 |  600 |  1 | 43-45 |
| m30_1938_towed_guard | m30_1938_towed_guard |  597 |                  18 | 60 |  600 |  1 | 43-45 |
| BM-8-48              | bm8-48_guard         |  650 |                  13 | 60 | 1020 |  1 | 43-45 |
| PM-38 [Veteran]      | pm_38_vet            |  790 |                 10* | 60 |  600 |  1 | 43-45 |
| BM-13-16             | bm13_guard           |  850 |                  25 | 60 | 1320 |  1 | 43-45 |
| d1_towed_guard       | d1_towed_guard       |  875 |                  23 | 60 | 1200 |  1 | 43-45 |
| np_ml20_towed_guard  | np_ml20_towed_guard  | 1025 |                  28 | 60 | 1200 |  1 | 43-45 |
| 203mm B-4            | 203b4_guard          | 1300 |                  25 | 60 | 1200 |  1 | 43-45 |
| BM-31-12             | np_bm31_guard        | 1450 | 43:0 44-45:25 45:25 | 60 | 1320 |  1 | 44-45 |

#### Soviet Guards: Light support vehicles (3)

| card           | id         |  MP | CP | cd | 1st | rk | years |
|----------------|------------|----:|---:|---:|----:|---:|-------|
| BA-64          | ba64_guard | 140 |  5 | 10 | 320 |  1 | 43-45 |
| T-60           | t60_guard  | 280 |  5 | 10 | 420 |  1 | 43-45 |
| T-70 [Veteran] | t70_guard  | 350 |  5 | 10 | 440 |  1 | 43-45 |

#### Soviet Guards: Tanks (9)

| card                        | id           |   MP | CP |  cd |  1st | rk | years |
|-----------------------------|--------------|-----:|---:|----:|-----:|---:|-------|
| M4A2 Sherman 'Emcha'        | m4a2         |  400 | 15 |  10 |  750 |  1 | 43-45 |
| T-34-76 Mod. 1943 [Veteran] | t34_2_guard  |  430 | 15 |  10 |  750 |  1 | 43-45 |
| M4A2(76)W Sherman 'Emcha'   | m4a2_76w     |  480 | 15 |  60 | 1110 |  1 | 44-45 |
| KV-1s [Veteran]             | kv1s_guard   |  600 | 20 |  60 |  820 |  1 | 43-45 |
| T-34-85 [Veteran]           | t34_3_guard  |  750 | 15 |  60 | 1170 |  1 | 44-45 |
| KV-85 [Veteran]             | kv85_guard   |  850 | 30 | 320 | 1232 |  1 | 43-45 |
| IS-1 [Veteran]              | is1_guard    | 1050 | 30 | 630 | 1569 |  1 | 43-45 |
| IS-2 Mod. 1944 [Veteran]    | is2_guard    | 2100 | 30 | 910 | 2157 |  1 | 45+m  |
| IS-2 Mod. 1944 [Veteran]    | is2_guard_44 | 2100 | 30 | 910 | 2157 |  1 | 44    |

#### Soviet Guards: Tank destroyers and assault guns (5)

| card              | id              |   MP | CP |  cd |  1st | rk | years |
|-------------------|-----------------|-----:|---:|----:|-----:|---:|-------|
| SU-76 [Veteran]   | su76_guard      |  330 | 10 |  10 |  580 |  1 | 44-45 |
| SU-85 [Veteran]   | su85_guard      |  700 | 15 |  60 |  980 |  1 | 44-45 |
| ISU-122 [Veteran] | isu122_guard    | 1500 | 30 | 850 | 1998 |  1 | 45+m  |
| ISU-122 [Veteran] | isu122_guard_44 | 1500 | 30 | 850 | 1998 |  1 | 44    |
| SU-100 [Veteran]  | su100_guard     | 1700 | 30 | 900 | 2130 |  1 | 44-45 |

#### Soviet Guards: Special units (hero points) (13)

| card               | id                                      |   MP |                  CP |   cd |  1st | rk | years |
|--------------------|-----------------------------------------|-----:|--------------------:|-----:|-----:|---:|-------|
| Guards Recon Squad | guards_recon_squad_hero                 |  1sp |                3.89 |   60 |   90 |  1 | 43-45 |
| Lend Lease APC     | lend_lease_apc_hero                     |  1sp |                 2.5 |   60 |   90 |  1 | 44-45 |
| Guards Elite Snip~ | guards_elite_sniper_team_hero           |  3sp |                  14 |  240 |  360 |  1 | 44-45 |
| SG-43 MG Platoon   | sg_43_mg_platoon_hero                   |  3sp |                  10 |   60 |   90 |  1 | 44-45 |
| Mechanized Guards~ | mechanized_guards_squads_hero           |  5sp |               34.96 |  270 |  405 |  1 | 44-45 |
| Lend-Lease M4A2(7~ | lend_lease_m4a2_76w_shermans_hero       |  7sp |                  45 |  750 | 1120 |  1 | 44-45 |
| Defensive Weapons~ | defensive_weapons_platoon_hero          |  8sp |                  30 |  300 |  450 |  1 | 44-45 |
| Elite T-34-85      | elite_t_34_85_hero                      |  9sp |                  15 |  700 | 1510 |  1 | 44-45 |
| 2x KV-85 Unit      | dual_kv_85_unit_hero                    | 10sp |                  60 |  900 | 1689 |  1 | 44-45 |
| BM-31-12 Heavy Ro~ | bm_31_12_heavy_rocket_artillery_hero    | 13sp | 43:0 44-45:25 45:25 |  900 | 1350 |  1 | 44-45 |
| Veteran 120mm PM-~ | veteran_120mm_pm_38_mortar_platoon_hero | 13sp |                  20 |  600 |  900 |  1 | 44-45 |
| Elite IS-2         | elite_is_2_hero_44                      | 19sp |                  50 | 1500 | 2160 |  1 | 44    |
| Elite IS-2         | elite_is_2_hero                         | 20sp |                  50 | 1500 | 2160 |  1 | 45+m  |

### 4.9 Japan (jap): 181 cards

Files: squads_44-45.set, squads_42-43.set, vehicles_all.set

#### Japan: Infantry squads (46)

| card                                            | id                   |  MP |    CP |  cd | 1st | rk | years |
|-------------------------------------------------|----------------------|----:|------:|----:|----:|---:|-------|
| Support Crew                                    | vehic_supporter      |  25 |     2 |   0 |   0 |  1 | 44-45 |
| Support Crew                                    | vehic_supporter      |  40 |     0 |   0 |   0 |  1 | 42-43 |
| Mine Disposal Experts                           | sappers              |  50 |     2 |   0 |   0 |  1 | 42-43 |
| Mine Disposal Experts                           | sappers              |  70 |     1 |   0 |   0 |  1 | 44-45 |
| Tank Crew                                       | tankmans             |  70 |     0 |   0 |   0 |  1 | 42-43 |
| Tank Crew                                       | tankmans             |  70 |     5 |   0 |   0 |  1 | 44-45 |
| Melee/Grenade Banzai Chargers                   | home_guards_throwgun |  90 |  3.75 |  30 |  30 |  1 | 44-45 |
| Combat Engineers (AP Mines)                     | ap_miners            | 100 |     4 |   0 |   0 | 20 | 42-43 |
| Combat Engineers (AP Mines)                     | ap_miners            | 100 |     3 |   0 |   0 | 20 | 44-45 |
| Banzai Chargers                                 | home_guards_42       | 106 |  3.75 |  15 |   0 |  1 | 42-43 |
| Gun Banzai Chargers                             | home_guards          | 106 |   3.4 |  30 |  30 |  1 | 44-45 |
| Regular Infantry Section W/ Type 99 LMG         | riflemans_42_5       | 122 |  11.5 |   0 |   0 |  1 | 42-43 |
| Regular Infantry Section W/ Type 96 LMG         | riflemans_t96_42_5   | 122 |  11.5 |   0 |   0 |  1 | 42-43 |
| Regular Infantry Section W/ Type 99 LMG         | riflemans_5          | 125 |  9.54 |   0 |   0 |  1 | 44-45 |
| Regular Infantry Section W/ Type 96 LMG         | riflemans_t96_5      | 125 |  9.54 |   0 |   0 |  1 | 44-45 |
| Assault Section                                 | smgs_42              | 125 |  7.75 |  60 |   0 |  1 | 42-43 |
| Regular Infantry Section W/ Type 99 LMG         | riflemans_42_4       | 139 |  11.5 |   0 |   0 |  1 | 42-43 |
| Regular Infantry Section W/ Type 96 LMG         | riflemans_t96_42_4   | 139 |  11.5 |   0 |   0 |  1 | 42-43 |
| Regular Infantry Section W/ Type 99 LMG         | riflemans_4          | 143 |  9.54 |   0 |   0 |  1 | 44-45 |
| Regular Infantry Section W/ Type 96 LMG         | riflemans_t96_4      | 143 |  9.54 |   0 |   0 |  1 | 44-45 |
| Combat Engineers (AT Mines)                     | at_miners            | 150 |     4 |   0 |   0 | 25 | 42-43 |
| Combat Engineers (AT Mines)                     | at_miners            | 150 |     3 |   0 |   0 | 25 | 44-45 |
| Regular Infantry Section W/ Type 99 LMG         | riflemans_42_2       | 157 |  11.5 |   0 |   0 |  1 | 42-43 |
| Regular Infantry Section W/ Type 99 LMG         | riflemans_42_3       | 157 |  11.5 |   0 |   0 |  1 | 42-43 |
| Regular Infantry Section W/ Type 96 LMG         | riflemans_t96_42_2   | 157 |  11.5 |   0 |   0 |  1 | 42-43 |
| Regular Infantry Section W/ Type 96 LMG         | riflemans_t96_42_3   | 157 |  11.5 |   0 |   0 |  1 | 42-43 |
| Assault Section                                 | smgs                 | 159 |  8.78 |  30 |   0 |  1 | 44-45 |
| Regular Infantry Section W/ Type 99 LMG         | riflemans_2          | 161 |  9.54 |   0 |   0 |  1 | 44-45 |
| Regular Infantry Section W/ Type 99 LMG         | riflemans_3          | 161 |  9.54 |   0 |   0 |  1 | 44-45 |
| Regular Infantry Section W/ Type 96 LMG         | riflemans_t96_2      | 161 |  9.54 |   0 |   0 |  1 | 44-45 |
| Regular Infantry Section W/ Type 96 LMG         | riflemans_t96_3      | 161 |  9.54 |   0 |   0 |  1 | 44-45 |
| Regular Infantry Section W/ Type 99 LMG         | riflemans_42         | 174 |  11.5 |   0 |   0 |  1 | 42-43 |
| Regular Infantry Section W/ Type 96 LMG         | riflemans_t96_42     | 174 |  11.5 |   0 |   0 |  1 | 42-43 |
| Regular Infantry Section W/ Type 96 LMG         | riflemans_t96        | 179 |  9.54 |   0 |   0 |  1 | 44-45 |
| Regular Infantry Section W/ Type 99 LMG         | riflemans            | 179 |  9.54 |   0 |   0 |  1 | 44-45 |
| Regular Infantry Section W/ Type 89 Dischargers | type89_section       | 203 |   8.5 |   0 |   0 |  1 | 44-45 |
| Imperial Guard Section                          | elites_ig_42         | 246 | 18.75 |  60 |   0 |  1 | 42-43 |
| Imperial Guard Section                          | elites_ig            | 246 | 21.72 | 120 |   0 |  1 | 44-45 |
| Takasago Section                                | elites_42_takasago   | 249 |  22.5 | 360 |   0 |  1 | 42-43 |
| Takasago Section                                | elites_takasago      | 249 | 28.61 | 360 |   0 |  1 | 44-45 |
| Teishin Paratrooper Section                     | elites_42            | 265 | 26.25 | 360 |   0 |  1 | 42-43 |
| SNLF Paratroopers Section                       | stormtroopers        | 267 | 23.28 | 360 |   0 |  1 | 44-45 |
| Teishin Paratrooper Section                     | elites               | 285 | 28.64 | 360 |   0 |  1 | 44-45 |
| SNLF Paratroopers Section                       | stormtroopers_42     | 295 | 26.25 | 360 |   0 |  1 | 42-43 |
| Paradropped Teishin Section                     | elites_42_drop       | 318 | 26.25 | 900 |   0 |  1 | 42-43 |
| Paradropped Teishin Section                     | elites_drop          | 343 | 28.64 | 900 |   0 |  1 | 44-45 |

#### Japan: Specialized soldiers (44)

| card                           | id                | MP |   CP |   cd |     1st | rk | years |
|--------------------------------|-------------------|---:|-----:|-----:|--------:|---:|-------|
| Officer                        | officers_40       |  0 |  -40 | 1800 | 4320000 |  1 | 44-45 |
| Officer                        | officers          |  0 |  -20 |  150 |     150 |  1 | 42-43 |
| Officer                        | officers          |  0 |  -40 |    1 |     600 |  1 | 44-45 |
| Type 99 Rifleman               | riflemans2        | 10 | 0.75 |    0 |       0 |  1 | 42-43 |
| Type 99 Rifleman               | riflemans2        | 10 |  0.6 |    0 |       0 |  1 | 44-45 |
| Type 38 Rifleman               | riflemans2b       | 10 | 0.75 |    0 |       0 |  1 | 42-43 |
| Type 38 Rifleman               | riflemans2b       | 10 |  0.6 |    0 |       0 |  1 | 44-45 |
| Type 2 SMG                     | smg3              | 11 |  0.5 |   30 |       0 |  1 | 42-43 |
| Type 100 SMG                   | smgs2             | 13 | 0.75 |    0 |       0 |  1 | 42-43 |
| Type 100 SMG                   | smgs2             | 13 | 0.58 |    0 |       0 |  1 | 44-45 |
| Type 100-44 SMG                | smgs2b            | 13 | 0.58 |    0 |       0 |  1 | 44-45 |
| Type 2 SMG                     | smg3              | 14 | 0.58 |   30 |       0 |  1 | 44-45 |
| Kamikaze Infantry              | kamikaze          | 18 |    2 |    0 |       0 |  1 | 42-43 |
| Kamikaze Infantry              | kamikaze          | 18 |  0.5 |    0 |       0 |  1 | 44-45 |
| Type 89 Mortar Team            | type89mortarinfx5 | 23 | 1.44 |  180 |       0 |  1 | 44-45 |
| Type 89 Mortar Team            | type89mortarinfx4 | 29 | 1.44 |  180 |       0 |  1 | 44-45 |
| Type 96 Machine Gunner         | mg2               | 35 | 0.75 |   60 |       0 |  1 | 42-43 |
| Type 11 Machine Gunner         | mg3               | 35 | 0.75 |   30 |       0 |  1 | 42-43 |
| Type 99 Machine Gunner         | mgs2              | 35 | 0.75 |   90 |       0 |  1 | 42-43 |
| Type 89 Mortar Team            | type89mortarinfx3 | 35 | 1.44 |  180 |       0 |  1 | 44-45 |
| Type 11 Machine Gunner         | mg3               | 38 | 0.95 |   30 |       0 |  1 | 44-45 |
| Type 99 Machine Gunner         | mgs2              | 38 |  1.4 |   90 |       0 |  1 | 44-45 |
| Type 89 Mortar Team            | type89mortarinfx2 | 40 | 1.44 |  180 |       0 |  1 | 44-45 |
| Type 97 Auto-Cannon Team       | at_rifles         | 42 |    2 |    0 |       0 |  1 | 42-43 |
| Type 97 Auto-Cannon Team       | at_rifles         | 42 | 1.16 |    0 |       0 |  1 | 44-45 |
| Type 89 Mortar Team            | type89mortarinf   | 46 | 0.75 |  180 |       0 |  1 | 42-43 |
| Type 89 Mortar Team            | type89mortarinf   | 46 | 1.44 |  180 |       0 |  1 | 44-45 |
| Flamethrower Team              | flamers           | 48 |    2 |  150 |     150 |  1 | 42-43 |
| Flamethrower Team              | flamers           | 48 |  0.8 |  150 |     150 |  1 | 44-45 |
| Type 4 AT Launcher Team        | bazookers         | 50 | 1.16 |   80 |       0 |  1 | 44-45 |
| SNLF Type 4 AT Team            | stormtrooper5     | 57 | 4.58 |   80 |       0 |  1 | 44-45 |
| Sniper                         | snipers_d         | 60 |    5 |    0 |       0 |  1 | -     |
| Sniper                         | snipers_d         | 60 | 1.56 |    0 |       0 |  1 | -     |
| Type 99 Sniper                 | snipers           | 60 |    5 |   90 |      90 |  1 | 42-43 |
| Type 99 Sniper                 | snipers           | 60 | 1.56 |   90 |      90 |  1 | 44-45 |
| Type 97 Sniper                 | snipers2          | 60 |    5 |   90 |      90 |  1 | 42-43 |
| Type 97 Sniper                 | snipers2          | 60 | 1.56 |   90 |      90 |  1 | 44-45 |
| Takasago Unit Type 99 MG Team  | elite3            | 67 | 6.02 |  260 |      26 |  1 | 44-45 |
| Imperial Guard Type 99 MG Team | elite_ig2         | 71 |    5 |  230 |      23 |  1 | 42-43 |
| Imperial Guard Type 99 MG Team | elite_ig2         | 71 | 6.07 |  230 |      23 |  1 | 44-45 |
| Teishin AT Rifles              | teishin_at_rifles | 72 | 5.56 |   80 |       0 |  1 | 44-45 |
| Takasago Unit Type 99 MG Team  | elite3            | 79 |    6 |  260 |      26 |  1 | 42-43 |
| SNLF Type 99 MG Team           | stormtrooper6     | 81 | 9.51 |  300 |      30 |  1 | 44-45 |
| SNLF Type 99 MG Team           | stormtrooper6     | 85 |    7 |  300 |      30 |  1 | 42-43 |

#### Japan: Transport and supply (9)

| card                                   | id                   |  MP | CP |  cd |  1st | rk | years |
|----------------------------------------|----------------------|----:|---:|----:|-----:|---:|-------|
| Infantry Ammunition Crate (Japan)      | ammo_box_jap_inf     |  30 |  0 |   0 |    0 |  1 | 41-45 |
| Type 97                                | type97               |  65 |  0 |  30 |   30 |  1 | 42-45 |
| Heavy Ammunition Crate (Japan)         | ammo_box_jap_art     |  75 |  0 |   0 |    0 |  1 | 41-45 |
| Isuzu                                  | isuzutx40            | 100 |  0 |   0 |    0 |  1 | 42-45 |
| Ho-Ha                                  | ho-ha3mgun_single    | 140 |  5 |  10 |  180 |  1 | 44-45 |
| Special-Shell Ammunition Crate (Japan) | ammo_box_jap_special | 150 |  0 | 300 |  300 |  1 | 41-45 |
| SS-Ki                                  | ss-ki_single         | 200 |  5 |  60 | 1200 |  1 | 42-45 |
| Isuzu                                  | isuzutx40_eng        | 250 |  0 |   0 |    0 |  1 | 42-45 |
| Isuzu Heavy Ammo Truck                 | isuzutx40art         | 300 |  0 |   0 |    0 |  1 | 42-45 |

#### Japan: Support weapons and guns (8)

| card                      | id                 |  MP | CP | cd | 1st | rk | years |
|---------------------------|--------------------|----:|---:|---:|----:|---:|-------|
| Type 92 HMG               | type92_stan        | 110 |  5 | 10 |  30 |  1 | 42-45 |
| 47mm Type 1               | pak47              | 150 |  5 |  0 |   0 |  1 | 42-45 |
| 20mm Type 2               | type2_20mm         | 180 |  5 | 30 | 150 |  1 | 42-45 |
| Isuzu AA                  | isuzutx40_aa       | 200 |  5 | 10 | 280 |  1 | 42-45 |
| 75mm Type 90              | t90_75m            | 270 | 10 | 20 | 400 |  1 | 42-45 |
| Type 41 75mm Mountain Gun | type41_mountaingun | 300 |  5 | 60 | 180 |  1 | 42-45 |
| t90_75m_towed             | t90_75m_towed      | 340 | 14 | 20 | 400 |  1 | 42-45 |
| t4_75mm_towed             | t4_75mm_towed      | 700 | 13 | 30 | 600 |  1 | 44-45 |

#### Japan: Artillery (12)

| card                 | id                |   MP |  CP |  cd |  1st | rk | years |
|----------------------|-------------------|-----:|----:|----:|-----:|---:|-------|
| Type 97 Mortar       | type97mortar      |  390 |  10 |  10 |   30 |  1 | 42-45 |
| 105mm Type 91        | t91_105m          |  450 | 15* |  60 |  600 |  1 | 42-45 |
| Isuzu Mortar         | isuzutx40_mort    |  470 |  13 |  10 |  320 |  1 | 42-45 |
| t91_105mm_towed      | t91_105mm_towed   |  520 |  19 |  60 |  600 |  1 | 42-45 |
| 150mm Type 97 Mortar | type_97_150mm     |  590 |  15 |  60 |  600 |  1 | 42-45 |
| 200mm Type 4         | type4_200mm       |  600 | 15* |  60 |  600 |  1 | 43-45 |
| type4_200mm_towed    | type4_200mm_towed |  670 |  19 |  60 |  600 |  1 | 43-45 |
| t96_150mm_towed      | t96_150mm_towed   |  750 |  23 |  60 | 1200 |  1 | 42-45 |
| Type 89 W/ SS-Ki     | type_89_towed     |  880 |  23 |  60 | 1200 |  1 | 42-45 |
| Ho-Ni 2              | ho-ni2            |  975 |  25 |  60 |  900 |  1 | 43-45 |
| Ha-To                | ha-to             | 1100 |  31 | 600 | 1200 |  1 | 43-45 |
| Ho-Ro                | ho-ro             | 1200 |  31 |  60 |  900 |  1 | 43-45 |

#### Japan: Light support vehicles (7)

| card       | id          |  MP | CP |  cd | 1st | rk | years |
|------------|-------------|----:|---:|----:|----:|---:|-------|
| Ha-Go      | ha-go_seq   | 160 |  5 |  10 | 300 |  1 | 42-45 |
| Ke-Nu      | ke-nu       | 160 |  5 |  10 | 360 |  1 | 44-45 |
| Type 92    | type93scout | 160 |  5 |  10 | 250 |  1 | 42-45 |
| Chi-Ha Kai | chi-ha47    | 200 |  5 |  10 | 530 |  1 | 42-45 |
| Chi-Ha     | chi-ha57    | 200 |  5 |  10 | 480 |  1 | 42-45 |
| 2x Ha-Go   | ha-go_seqx2 | 240 | 10 |  10 | 300 |  1 | 42-45 |
| SS-Bo-Gata | ss-d        | 250 |  5 | 360 | 360 |  1 | 42-45 |

#### Japan: Tanks (6)

| card              | id        |  MP | CP |  cd |  1st | rk | years |
|-------------------|-----------|----:|---:|----:|-----:|---:|-------|
| Chi-He            | chi-he    | 250 | 15 |  10 |  580 |  1 | 43-45 |
| Ho-I              | ho-i      | 300 | 15 |  10 |  630 |  1 | 42-45 |
| Chi-Nu            | chi-nu    | 340 | 15 |  10 |  750 |  1 | 44-45 |
| SNLF Chi-Ha (120) | chi-ha120 | 500 | 15 |  10 |  750 |  1 | 44-45 |
| Chi-To            | chi-to    | 675 | 20 |  60 | 1270 |  1 | 44-45 |
| Chi-Ri            | chi-ri    | 750 | 25 | 120 | 1500 |  1 | 45+m  |

#### Japan: Tank destroyers and assault guns (2)

| card    | id      |  MP | CP | cd | 1st | rk | years |
|---------|---------|----:|---:|---:|----:|---:|-------|
| Ho-Ni 1 | ho-ni1  | 300 | 10 | 10 | 750 |  1 | 42-45 |
| Ho-Ni 3 | ho-ni_3 | 320 | 10 | 10 | 750 |  1 | 44-45 |

#### Japan: Special units (hero points) (47)

| card                            | id                                     |   MP |    CP |   cd |    1st | rk | years |
|---------------------------------|----------------------------------------|-----:|------:|-----:|-------:|---:|-------|
| Banzai                          | banzai_10_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_11_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_12_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_13_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_14_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_15_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_16_hero                         |  0sp |  3.75 |  900 | 324000 |  1 | 44-45 |
| Banzai                          | banzai_17_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_18_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_19_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_2_hero                          |  0sp |  3.75 |  900 |  81000 |  1 | 44-45 |
| Banzai                          | banzai_20_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_21_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_22_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_23_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_24_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_25_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_26_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_27_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_28_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_29_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_3_hero                          |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_30_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_31_hero                         |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_4_hero                          |  0sp |  3.75 |  900 | 162000 |  1 | 44-45 |
| Banzai                          | banzai_5_hero                          |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_6_hero                          |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_7_hero                          |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| Banzai                          | banzai_8_hero                          |  0sp |  3.75 |  900 | 243000 |  1 | 44-45 |
| Banzai                          | banzai_9_hero                          |  0sp |  3.75 |    0 |      0 |  1 | 44-45 |
| AT-Riflegrenade Squad           | at_riflegrenade_squad_hero             |  1sp |   6.4 |   30 |     90 |  1 | 44-45 |
| Kamikaze!                       | kamikaze_hero                          |  1sp |   1.5 |   30 |    120 |  1 | 44-45 |
| Ki-Gata Koho                    | ki_gata_koho_hero                      |  2sp | 19.52 |   30 |     90 |  1 | 44-45 |
| SS-Bo-Gata Flame Tank           | ss_bo_gata_flame_tank_hero             |  2sp |     5 |  360 |    360 |  1 | 44-45 |
| Ho-Ni 3                         | ho_ni_3_hero                           |  3sp |    10 |  240 |    630 |  1 | 44-45 |
| Imperial Guard Defensive Squad  | imperial_guard_defensive_squad_hero    |  3sp | 22.43 |  300 |    300 |  1 | 44-45 |
| Otsu-Gata Koho                  | otsu_gata_koho_hero                    |  3sp |  5.91 |  120 |    360 |  1 | 44-45 |
| Rikugun-Shosho                  | rikugun_shosho_hero                    |  3sp |   -60 |   10 |   1800 |  1 | 44-45 |
| Marine Tank                     | marine_tank_hero                       |  4sp |    15 |  480 |    690 |  1 | 44-45 |
| Pack Artillery Detachment       | pack_artillery_detachment_hero         |  4sp |    10 |  180 |    180 |  1 | 42-45 |
| Type 97 Mortar                  | type_97_mortar_hero                    |  4sp |    15 |  360 |    540 |  1 | 42-45 |
| Banzai                          | banzai_hero                            |  5sp |  3.75 |   30 |     30 |  1 | 44-45 |
| Elite 200mm Rocket              | elite_200mm_rocket_hero                |  5sp |    19 |  540 |    540 |  1 | 43-45 |
| Medium Tank Platoon             | medium_tank_platoon_hero               |  5sp |    75 |  400 |    800 |  1 | 43-45 |
| Chi-Ri With Experimental Ammo   | chi_ri_with_experimental_ammo_hero     |  8sp |    25 |  720 |   1500 |  1 | 44-45 |
| 2x Elite Type 4 75mm AA Gun Cr~ | 2x_elite_type_4_75mm_aa_gun_crews_hero | 10sp |    26 |  800 |   1200 |  1 | 44-45 |
| Ho-Ri 1                         | ho_ri_1_hero                           | 12sp |    35 | 1200 |   1880 |  1 | 44-45 |

## 5. Card files no year list reads (not in game)

No units_*.set includes these files, so the game never loads their cards. CP here is worked out against the
units_41 soldier rows [I]. rus_guard/vehicles_43.set holds "%v1" macro leftovers in its content (CP 0).

### ger/squads_40.set (22 cards)

| card                        | id               |  MP |    CP |  cd | 1st | rk | years |
|-----------------------------|------------------|----:|------:|----:|----:|---:|-------|
| Support Crew                | vehic_supporter  |  40 |     0 |   0 |   0 |  1 | none  |
| Mine Disposal Experts       | sappers          |  50 |     2 |   0 |   0 |  1 | none  |
| Tank Crew                   | tankmans         |  70 |     0 |   0 |   0 |  1 | none  |
| Combat Engineers (AP Mines) | ap_miners        | 100 |     4 |   0 |   0 | 20 | none  |
| Veteran Tank Crew           | elite_tankmans   | 120 |     0 |   0 |   0 |  1 | none  |
| Grenadier Squad 1940        | grenadiers_40    | 134 |  10.5 |   0 |   0 |  1 | none  |
| Fusilier Squad 1940         | fusiliers_40     | 147 |  12.5 |   0 |   0 |  1 | none  |
| Combat Engineers (AT Mines) | at_miners        | 150 |     4 |   0 |   0 | 25 | none  |
| stormtroopers_40            | stormtroopers_40 | 188 |  12.5 |   0 |   0 |  1 | none  |
| elites_39                   | elites_39        | 279 | 19.25 | 360 |   0 |  1 | none  |
| elites_39_drop              | elites_39_drop   | 335 | 19.25 | 900 |   0 |  1 | none  |
| Officer                     | officers         |   0 |   -20 | 150 | 150 |  1 | none  |
| Karabiner 98k Rifleman      | riflemans2       |  11 |     1 |  10 |   0 |  1 | none  |
| MP40 SMG                    | smgs2_40         |  14 |     1 |  10 |   0 |  1 | none  |
| Flamethrower Team           | flamers          |  54 |     2 | 150 | 150 |  1 | none  |
| Grenadier MG34 Team         | mg2              |  54 |     2 |  90 |   0 |  1 | none  |
| PzB 39 AT-Rifle Team        | at_rifles        |  70 |     2 |   0 |   0 |  1 | none  |
| Panzergrenadier MG34 Team   | stormtrooper6_39 |  70 |  3.75 | 230 |  23 |  1 | none  |
| Fallschirmjager MG34 Team   | fallschirm_mg_39 |  79 |  5.25 | 300 |  30 |  1 | none  |
| Sniper                      | snipers_d        |  79 |     5 |   0 |   0 |  1 | none  |
| Karabiner 98k Sniper        | snipers          |  79 |     5 | 150 | 150 |  1 | none  |
| Radioman Mortar Call-In     | radioman_mortar  | 250 |     5 | 300 |   0 |  1 | none  |

### ger/vehicles_40.set (44 cards)

| card                                    | id                              |   MP |  CP |  cd |  1st | rk | years |
|-----------------------------------------|---------------------------------|-----:|----:|----:|-----:|---:|-------|
| Infantry Ammunition Crate (German)      | ammo_box_ger_inf                |   25 |   0 |   0 |    0 |  1 | none  |
| Heavy Ammunition Crate (German)         | ammo_box_ger_art                |   75 |   0 |   0 |    0 |  1 | none  |
| Special-Shell Ammunition Crate (German) | ammo_box_ger_special            |  100 |   0 | 300 |  300 |  1 | none  |
| Opel Blitz 3.6                          | blitz3_6                        |  100 |   0 |   0 |    0 |  1 | none  |
| SdKfz 8                                 | np_sdkfz8                       |  100 |   0 |   0 |    0 |  1 | none  |
| BMW R12 'MG-34'                         | r12_34                          |  100 |   0 |   0 |    0 |  1 | none  |
| SdKfz 250/1                             | np_sdkfz250_1                   |  125 |   0 |  10 |  180 |  1 | none  |
| SdKfz 251/1                             | np_sdkfz251_1                   |  130 |   0 |  10 |  180 |  1 | none  |
| Kubel VW82 'MG 34'                      | kubel_mgun_34                   |  140 |   0 |  30 |   30 |  1 | none  |
| Opel Blitz 3.6                          | blitz3_6eng                     |  250 |   0 |   0 |    0 |  1 | none  |
| Opel Blitz 3.6 Heavy Ammo Truck         | blitz3_6art                     |  300 |   0 |   0 |    0 |  1 | none  |
| 37mm PaK 36                             | pak36                           |  125 |   5 |  10 |   30 |  1 | none  |
| 50mm GrW 36                             | light_mortar_ger                |  150 | 2.2 |  10 |   30 |  1 | none  |
| MG 34 Lafette                           | mg34_lafette                    |  150 |   5 |  10 |   30 |  1 | none  |
| 20mm FlaK 38                            | 2cm_flak38                      |  200 |   5 |  30 |  150 |  1 | none  |
| 20mm Flakvierling 38                    | 2cm_flakvierling38              |  250 |   5 |  30 |  150 |  1 | none  |
| 50mm PaK 38                             | pak38                           |  250 |  10 |  20 |  300 |  1 | none  |
| 37mm FlaK 36                            | 37mm_flak_36                    |  300 |   5 |  30 |  180 |  1 | none  |
| 81mm GrW 34                             | sgrw_34                         |  320 |   5 |  10 |   30 |  1 | none  |
| 75mm LeIG 18                            | 75mm_leig18                     |  400 |  10 |  60 |  120 |  1 | none  |
| 150mm SIG 33                            | 15_cm_sig33                     |  750 |  15 |  60 |  600 |  1 | none  |
| 88mm FlaK 36                            | how_aa_2                        | 1100 |  15 |  60 |  900 |  1 | none  |
| 88mm FlaK 36 Auf Zgkw 12t               | np_sdkfz8_flak                  | 1150 |  15 | 450 |  900 |  1 | none  |
| SdKfz 250/7                             | np_sdkfz250_7                   |  370 |  13 |  10 |  320 |  1 | none  |
| 105mm leFH 18M                          | how_b                           |  500 |  15 |  60 |  900 |  1 | none  |
| 150mm sFH 18                            | how_a                           |  750 |  20 |  60 | 1200 |  1 | none  |
| 88mm FlaK 18                            | flak18a                         | 1100 |  15 |  60 |  900 |  1 | none  |
| 21cm Morser 18 W/ SdKfz 8               | morser18                        | 1150 |  25 |  60 | 1200 |  1 | none  |
| PzKpfw I Ausf. B                        | pz1b                            |  180 |   5 |  10 |  320 |  1 | none  |
| SdKfz 223                               | sdkfz223                        |  180 |   5 |  10 |  320 |  1 | none  |
| SdKfz 250/10                            | np_sdkfz250_10                  |  200 |   0 |  10 |  240 |  1 | none  |
| SdKfz 251/10                            | np_sdkfz251_10                  |  200 |   0 |  10 |  240 |  1 | none  |
| SdKfz 250/9                             | np_sdkfz250_9                   |  210 |   5 |  10 |  320 |  1 | none  |
| SdKfz 251/17                            | np_sdkfz251_17                  |  220 |   5 |  10 |  320 |  1 | none  |
| SdKfz 231                               | np_sdkfz231                     |  230 |   5 |  10 |  400 |  1 | none  |
| SdKfz 222                               | sdkfz222                        |  230 |   5 |  10 |  380 |  1 | none  |
| PzKpfw II Ausf. F                       | pz2f                            |  250 |   5 |  10 |  420 |  1 | none  |
| SdKfz 251/9                             | np_sdkfz251_9                   |  280 |   5 |  10 |  320 |  1 | none  |
| PzKpfw 38(t) Ausf. B                    | pzkpfw38t_b                     |  350 |   5 |  10 |  460 |  1 | none  |
| PzKpfw III Ausf. E                      | pz3e                            |  375 |  10 |  10 |  500 |  1 | none  |
| PzKpfw III Ausf. F                      | pz3f                            |  450 |  10 |  10 |  700 |  1 | none  |
| PzKpfw IV Ausf. D                       | pz4d                            |  525 |  15 |  10 |  700 |  1 | none  |
| StuG III Ausf. E                        | stug3e                          |  550 |  15 |  10 |  780 |  1 | none  |
| Two FlaK-18 Artillery Guns              | two_flak_18_artillery_guns_hero | 10sp |  30 | 650 |  975 |  1 | none  |

### ger_ss/squads_40.set (2 cards)

| card                 | id       | MP |  CP |  cd | 1st | rk | years |
|----------------------|----------|---:|----:|----:|----:|---:|-------|
| SS Officer           | officers |  0 | -20 | 150 | 150 |  1 | none  |
| Karabiner 98k Sniper | snipers  | 79 |   5 | 150 | 150 |  1 | none  |

### eng/vehicles_40.set (21 cards)

| card                           | id                   |  MP |  CP |  cd |  1st | rk | years |
|--------------------------------|----------------------|----:|----:|----:|-----:|---:|-------|
| Infantry Ammunition Crate (UK) | ammo_box_eng_inf     |  25 |   1 |   0 |    0 |  1 | none  |
| Heavy Ammunition Crate (UK)    | ammo_box_eng_art     |  75 |   1 |   0 |    0 |  1 | none  |
| Bedford OYD                    | bedford              | 100 |   1 |   0 |    0 |  1 | none  |
| Universal Carrier              | universal_carrier    | 125 |   1 |  10 |  180 |  1 | none  |
| Bedford OYD                    | bedford_eng          | 250 |   1 |   0 |    0 |  1 | none  |
| Bedford OYD Heavy Ammo Truck   | bedford_art          | 300 |   1 |   0 |    0 |  1 | none  |
| light_mortar_eng               | light_mortar_eng     |  47 | 1.6 |  10 |   30 |  1 | none  |
| BREN .303 Mk.II                | 303_bren_tripod      | 100 |   6 |  10 |   30 |  1 | none  |
| Vickers .303 Mk.IV             | 303_vickers_mkiv     | 125 |   6 |  10 |   30 |  1 | none  |
| Oerlikon 20mm                  | oerlikon             | 170 | 5.5 |  30 |  150 |  1 | none  |
| QF 2-pdr                       | qf2_40               | 250 |   6 |  10 |   30 |  1 | none  |
| ML 3-inch Mortar Mk.II         | ml_3_inch_mk_ii      | 340 |   6 |  10 |   30 |  1 | none  |
| 3.7-Inch QF AA Mk.II           | how_aa               | 900 |  10 |  60 | 1080 |  1 | none  |
| 3-inch Mortar Carrier          | gun_carrier_3_inch   | 390 |  15 |  10 |  320 |  1 | none  |
| QF 25-pdr                      | how_b                | 400 |  15 |  60 |  900 |  1 | none  |
| BL 6" 26 cwt                   | how_a                | 650 |  15 |  60 |  900 |  1 | none  |
| Mk.VII Tetrarch                | mk7                  | 250 |   5 |  10 |  320 |  1 | none  |
| Matilda Mk.I                   | matildamk1           | 400 |   5 |  10 |  500 |  1 | none  |
| Valentine Mk.III               | mk3                  | 550 |   5 |  10 |  700 |  1 | none  |
| Matilda Mk.IIA                 | mk2a                 | 625 |  15 |  10 |  850 |  1 | none  |
| Royal Artillery                | royal_artillery_hero | 9sp |  30 | 720 | 1080 |  1 | none  |

### rus_guard/vehicles_43.set (59 cards)

| card                                    | id                         |   MP | CP |   cd |  1st | rk | years |
|-----------------------------------------|----------------------------|-----:|---:|-----:|-----:|---:|-------|
| Infantry Ammunition Crate (Soviet)      | ammo_box_rus_inf           |   25 |  0 |    0 |    0 |  1 | none  |
| ZiS-5                                   | zis5                       |   50 |  0 |    0 |    0 |  1 | none  |
| Heavy Ammunition Crate (Soviet)         | ammo_box_rus_art           |   75 |  0 |    0 |    0 |  1 | none  |
| M-72                                    | m72                        |   90 |  0 |    0 |    0 |  1 | none  |
| Special-Shell Ammunition Crate (Soviet) | ammo_box_rus_special       |  100 |  0 |  300 |  300 |  1 | none  |
| GAZ-67B                                 | gaz67b                     |  125 |  0 |   30 |   30 |  1 | none  |
| ZiS-5 Heavy Ammo Truck                  | zis5art                    |  150 |  0 |    0 |    0 |  1 | none  |
| M3A1 Scout Car                          | m3a1scout                  |  175 |  0 |   10 |  240 |  1 | none  |
| M5A1                                    | m3                         |  200 |  0 |   10 |  240 |  1 | none  |
| ZiS-5                                   | zis5eng                    |  250 |  0 |    0 |    0 |  1 | none  |
| degtyarev_stan                          | degtyarev_stan             |  110 |  0 |   10 |   30 |  1 | none  |
| DS-39 Degtyaryov                        | ds39_degtyaryov            |  115 |  0 |   10 |   30 |  1 | none  |
| Maxim 1910 HMG                          | maxim_1910_30              |  130 |  0 |   10 |   30 |  1 | none  |
| SG-43 Goryunov                          | sg43_goryunov              |  130 |  0 |   10 |   30 |  1 | none  |
| M-37                                    | m37                        |  135 |  0 |   10 |   30 |  1 | none  |
| DShK Wheel-Mount                        | dshk_stank                 |  200 |  0 |   10 |   30 |  1 | none  |
| DShK Tripod                             | dshk_zenit                 |  200 |  0 |   10 |   30 |  1 | none  |
| ZiS-3                                   | zis3                       |  255 |  0 |   20 |  300 |  1 | none  |
| ZIS-2                                   | zis2                       |  325 |  0 |   20 |  400 |  1 | none  |
| BM-37 82mm Mortar                       | bm_37                      |  350 |  0 |   10 |   30 |  1 | none  |
| 52-K                                    | np_52k_43                  |  400 |  0 |   30 |  600 |  1 | none  |
| SU-122                                  | su122                      |  600 |  0 |   60 |  900 |  1 | none  |
| PM-38                                   | pm_38                      |  690 |  0 |   60 |  600 |  1 | none  |
| BM-8-24                                 | bm_8_24                    |  700 |  0 |   60 | 1200 |  1 | none  |
| BM-13-16 Katyusha                       | bm13                       |  900 |  0 |   60 | 1200 |  1 | none  |
| KV-2                                    | kv2                        |  900 |  0 |  120 |  900 |  1 | none  |
| SU-152                                  | su152                      |  900 |  0 |  120 |  900 |  1 | none  |
| ISU-152                                 | isu152                     | 1000 |  0 |  120 |  900 |  1 | none  |
| 203-mm B-4M                             | 203b4                      | 1200 |  0 |   60 | 1200 |  1 | none  |
| 280-mm BR-5                             | 280br5                     | 1500 |  0 |   60 | 1200 |  1 | none  |
| BA-64                                   | ba64                       |  180 |  0 |   10 |  320 |  1 | none  |
| GAZ AA-4M                               | gazaaa4m                   |  180 |  0 |   30 |   90 |  1 | none  |
| T-26                                    | t26                        |  200 |  0 |   10 |  380 |  1 | none  |
| BT-5                                    | bt5                        |  210 |  0 |   10 |  380 |  1 | none  |
| BT-7                                    | bt7_37_1                   |  220 |  0 |   10 |  380 |  1 | none  |
| T-60                                    | t60                        |  260 |  0 |   10 |  420 |  1 | none  |
| T-70                                    | t70                        |  280 |  0 |   10 |  440 |  1 | none  |
| ZSU-37                                  | zsu37                      |  300 |  0 |   10 |  460 |  1 | none  |
| BT-7a                                   | bt7a                       |  320 |  0 |   10 |  440 |  1 | none  |
| T-34-76 Mod. 1941                       | t34_41                     |  360 |  0 |   10 |  540 |  1 | none  |
| T-34-76 Mod. 1942                       | t34_42                     |  360 |  0 |   10 |  540 |  1 | none  |
| T-34-76 1943                            | t34_2                      |  370 |  0 |   10 |  540 |  1 | none  |
| OT-34-76 Mod. 1943                      | ot34_2                     |  420 |  0 |   10 |  540 |  1 | none  |
| T-34-57                                 | t34_1                      |  440 |  0 |   10 |  600 |  1 | none  |
| KV-8                                    | kv8_41                     |  600 |  0 |   60 |  660 |  1 | none  |
| KV-1                                    | kv1                        |  625 |  0 |   60 |  660 |  1 | none  |
| KV-1s                                   | kv1s                       |  625 |  0 |   60 |  660 |  1 | none  |
| T-34-85 1944                            | t34_3                      |  650 |  0 |   60 |  900 |  1 | none  |
| KV-85                                   | kv85                       |  900 |  0 |  300 |  900 |  1 | none  |
| IS-1                                    | is1                        | 1150 |  0 |  600 | 1200 |  1 | none  |
| IS-2 Mod. 1943                          | is122                      | 1900 |  0 |  690 | 1380 |  1 | none  |
| SU-76                                   | su76                       |  300 |  0 |   10 |  460 |  1 | none  |
| SU-85                                   | su85                       |  625 |  0 |   60 |  900 |  1 | none  |
| Veteran Sniper                          | veteran_sniper_hero        |  1sp | 10 |  240 |  360 |  1 | none  |
| Rifle Platoon                           | rifle_platoon_hero         |  2sp |  0 |  240 |  360 |  1 | none  |
| ISU-122                                 | isu_122_hero               |  8sp |  1 |  600 |  900 |  1 | none  |
| T-34-76 Platoon                         | t_34_76_platoon_hero       |  8sp | 30 |  400 |  600 |  1 | none  |
| Stalin's Organ                          | stalins_organ_hero         | 16sp | 75 |  960 | 1440 |  1 | none  |
| Stalin's Sledgehammers                  | stalins_sledgehammers_hero | 20sp | 50 | 1200 | 1800 |  1 | none  |

## 6. Cross-check

| army       | card-like lines | not cards | cards charted | in year lists | unread files |
|------------|----------------:|----------:|--------------:|--------------:|-------------:|
| ger        |             587 |         2 |           585 |           519 |           66 |
| ger_ss     |             502 |         0 |           502 |           500 |            2 |
| ger2       |              93 |         2 |            91 |            91 |            0 |
| axis_minor |             102 |         0 |           102 |           102 |            0 |
| usa        |             211 |         0 |           211 |           211 |            0 |
| eng        |             325 |         0 |           325 |           304 |           21 |
| rus        |             318 |         4 |           314 |           314 |            0 |
| rus_guard  |             154 |         0 |           154 |            95 |           59 |
| jap        |             181 |         0 |           181 |           181 |            0 |
| all        |            2473 |         8 |          2465 |          2317 |          148 |

Card-like lines = uncommented lines in the army folders that open a ("macro" ...) or {"name" ...} block, info patch
lines left out. The 8 that are not cards: ger/vehicles_44.set:192, ger/vehicles_45.set:168, ger2/squads.set:33,
ger2/squads.set:37, rus/squads_43-45.set:23, rus/vehicles_43.set:113, rus/vehicles_43.set:114,
rus/vehicles_44-45.set:158 (3 ("card_price" ...) lines and 5 "extra" overlays).
Every charted card has an MP (cost) and a CP: cards with no MP 0, no CP 0.
;{price ...} comment lines: 769 cards carry one; lines whose {cost} differs from cost(N): 0.

## 7. Oddities

### 7.1 Cards with CP 0 (211 entries, 141 in year lists)

Mostly by rule: transports and supply (v1) have points(0) and crew CP 0; tank crew and vehicle crew squads are
crew breeds with CP 0 in a card (section 2.8). By army and category:

  ger Infantry squads 12, ger Transport and supply 55, ger Light support vehicles 6, ger_ss Infantry squads 6
  eng Infantry squads 2, jap Transport and supply 7, rus Infantry squads 1, usa Infantry squads 3
  usa Transport and supply 16, eng Transport and supply 16, jap Infantry squads 2, usa Special units (hero points) 1
rus Transport and supply 18, rus_guard Transport and supply 19, rus_guard Artillery 1, rus_guard Special units (hero
  points) 2
eng Light support vehicles 1, rus_guard Support weapons and guns 20, rus_guard Light support vehicles 9, rus_guard Tanks
  12
  rus_guard Tank destroyers and assault guns 2

Not transports or crew (live lists):

- ger/vehicles_41.set:66 np_sdkfz250_10 (Light support vehicles)
- ger/vehicles_42.set:78 np_sdkfz250_10 (Light support vehicles)
- usa/vehicles_43-45.set:124 red_ball_express_hero(usa) (Special units (hero points))
- ger/vehicles_43.set:89 np_sdkfz250_10 (Light support vehicles)
- rus_guard/vehicles_43-45.set:66 np_bm31_guard(rus_guard) (Artillery)
- rus_guard/vehicles_43-45.set:128 bm_31_12_heavy_rocket_artillery_hero(rus_guard) (Special units (hero points))
- ger/vehicles_45.set:95 np_sdkfz250_10 (Light support vehicles)
- eng/vehicles_45.set:89 m4a3m_eng (Light support vehicles)

### 7.2 Negative CP (32): officer and officer hero cards, by design (they raise the CP cap)

### 7.3 CP that differs by year list (6)

- rus_guard/vehicles_43-45.set:10 m3a1scout_guard(rus_guard) 43=160/0 44-45=160/5 45=160/5
- rus_guard/vehicles_43-45.set:66 np_bm31_guard(rus_guard) 43=1450/0 44-45=1450/25 45=1450/25
- rus_guard/vehicles_43-45.set:128 bm_31_12_heavy_rocket_artillery_hero(rus_guard) 43=13/0 44-45=13/25 45=13/25
- ger2/vehicles_all.set:29 ammo_box_ger_inf_ger2 44-45=30/1 45=30/0
- ger2/vehicles_all.set:30 ammo_box_ger_art_ger2 44-45=75/1 45=75/0
- ger2/vehicles_all.set:31 ammo_box_ger_special_ger2 44-45=150/1 45=150/0
  Guards BM-31: its content names np_bm31, which has no unit entry in the 1943 list: 0 CP there [I].
  ger2 ammo boxes: crew vehicle_supporter CP differs between units_44-45 and units_45 (years_soldiers.set) [I].

### 7.4 Same-name cards of two armies in one year list (13)

The engine merges blocks of the same name (later file wins per field, tags add up; modweb mission/mp-units.md). So
the later card replaces cost, CP, crew and button of the earlier one for BOTH armies [I, engine rule, not run]:

- 41 sgrw_34: ger/vehicles_41.set:38 cost 320 / axis_minor/vehicles.set:23 cost 320
- 41 karlthor: ger/vehicles_41.set:62 cost 1600 / axis_minor/vehicles.set:166 cost 12
- 42 sgrw_34: ger/vehicles_42.set:44 cost 320 / axis_minor/vehicles.set:23 cost 320
- 42 sgrw_42: ger/vehicles_42.set:45 cost 670 / axis_minor/vehicles.set:24 cost 650
- 42 karlthor: ger/vehicles_42.set:74 cost 1600 / axis_minor/vehicles.set:166 cost 12
- 43 m4a3m_eng_single: usa/vehicles_43-45.set:17 cost 350 / eng/vehicles_43-44.set:22 cost 350
- 43 sgrw_34: ger/vehicles_43.set:49 cost 320 / axis_minor/vehicles.set:23 cost 320
- 43 sgrw_42: ger/vehicles_43.set:50 cost 670 / axis_minor/vehicles.set:24 cost 650
- 43 karlthor: ger/vehicles_43.set:85 cost 1600 / axis_minor/vehicles.set:166 cost 12
- 44-45 m4a3m_eng_single: usa/vehicles_43-45.set:17 cost 350 / eng/vehicles_43-44.set:22 cost 350
- 45 sgrw_34: ger/vehicles_45.set:58 cost 320 / axis_minor/vehicles.set:23 cost 320
- 45 sgrw_42: ger/vehicles_45.set:59 cost 670 / axis_minor/vehicles.set:24 cost 650
- 45 karlthor: ger/vehicles_45.set:91 cost 1600 / axis_minor/vehicles.set:166 cost 12

### 7.5 Values the game loads that differ from the card line (60, marked * in the tables)

From the merges above and from vehicles_x.set "extra" overlays (cp, score, cw of the same name, read last):

- np_sdkfz250_1 own cp 0 -> loaded 5 (vehicles_x.set:136)
- np_sdkfz8 own cp 0 -> loaded 5 (vehicles_x.set:142)
- sgrw_34 own cp 5 -> loaded 8 (axis_minor/vehicles.set:23)
- karlthor own cost 1600 -> loaded 12 (axis_minor/vehicles.set:166 vehicles_x.set:74)
- karlthor own cp 25 -> loaded 31 (axis_minor/vehicles.set:166 vehicles_x.set:74)
- np_sdkfz251_10 own cp 0 -> loaded 5 (vehicles_x.set:210)
- universal_carrier own cp 0 -> loaded 2.5 (vehicles_x.set:26)
- type4_200mm own cp 20 -> loaded 15 (vehicles_x.set:106)
- t91_105m own cp 20 -> loaded 15 (vehicles_x.set:236)
- m3_usa own cp 0 -> loaded 3 (vehicles_x.set:11)
- 30_browning_m1919a4 own cp 5 -> loaded 3 (vehicles_x.set:18)
- 50_browning_m2hb own cp 5 -> loaded 3 (vehicles_x.set:19)
- schwimmwagen own cp 0 -> loaded 3 (vehicles_x.set:149)
- sgrw_42 own cost 670 -> loaded 650 (axis_minor/vehicles.set:24)
- sgrw_42 own cp 10 -> loaded 13 (axis_minor/vehicles.set:24)
- np_pak40 own cp 15 -> loaded 10 (vehicles_x.set:42)
- m3_eng own cp 0 -> loaded 3 (vehicles_x.set:13)
- m4a3m_eng_single own cp 5 -> loaded 3 (eng/vehicles_43-44.set:22 vehicles_x.set:22)
- m4a3m_eng_single own cp 5 -> loaded 3 (usa/vehicles_43-45.set:17 vehicles_x.set:22)
- m2a1l own cp 20 -> loaded 15 (vehicles_x.set:191)
- m26e4 own cp 40 -> loaded 35 (vehicles_x.set:117)
- 75mm_leig18 own cp 5 -> loaded 10 (vehicles_x.set:40)
- pz4g own cp 18 -> loaded 20 (vehicles_x.set:214)
- pz5a own cp 30 -> loaded 20 (vehicles_x.set:215)
- m3_eng_single own cp 5 -> loaded 3 (vehicles_x.set:14)
- pm_38_vet own cp 15 -> loaded 10 (vehicles_x.set:127)
- np_sdkfz8_single own cp 1 -> loaded 5 (vehicles_x.set:147)
- pak40_ger2 own cp 10 -> loaded 15 (vehicles_x.set:227)
- sdkfz234_3 own cp 5 -> loaded 10 (vehicles_x.set:86)
- np_sdkfz251_1_late own cp 0 -> loaded 5 (vehicles_x.set:141)
- sdkfz251_1_late own cp 0 -> loaded 5 (vehicles_x.set:139)
- pz4j_vet own cp 20 -> loaded 15 (vehicles_x.set:135)

### 7.6 Content names with no unit entry (2 live)

- rus_guard/vehicles_43-45.set:66 np_bm31_guard(rus_guard) content names np_bm31 (no unit entry: adds 0 CP)
- rus_guard/vehicles_43-45.set:128 bm_31_12_heavy_rocket_artillery_hero(rus_guard) content names np_bm31 (no unit entry:
  adds 0 CP)
- rus_guard/vehicles_43.set (unread file): 54 cards with "%v1" in their content.

### 7.7 Cards in a year list that no year preset shows (33, years "-" or "m")

- ger/squads_42.set:131 sniper3(ger) (-) tags: frontline_cp infantry ger all sniper inf_only 43 44 45
- ger/squads_41.set:118 snipers_d(ger) (-) tags: frontline_cp infantry ger sniper_duell
- ger/squads_42.set:137 snipers_d(ger) (-) tags: frontline_cp infantry ger sniper_duell
- ger/squads_43.set:150 snipers_d(ger) (-) tags: frontline_cp infantry ger sniper_duell
- ger/squads_44.set:179 snipers_d(ger) (-) tags: frontline_cp infantry ger sniper_duell
- ger/vehicles_45.set:20 blitz3_6inf (-) tags: inf_only ger
- ger/vehicles_44.set:139 np_sdkfz234_4 (m) tags: 45 ger
- ger/vehicles_45.set:158 tiger_ii_ace_hero(ger) (-) tags: hero 44 ger
- ger_ss/squads_41.set:27 ssvts_44(ger_ss) (-) tags: frontline_cp infantry ger_ss all inf_only 44 45
- ger_ss/squads_42.set:117 sniper3(ger_ss) (-) tags: frontline_cp infantry ger_ss all sniper inf_only 43 44 45
- ger_ss/vehicles_42.set:96 pz4e_ss(ger_ss) (-) tags: medium all 40 41 ger_ss
- ger_ss/vehicles_42.set:100 pz6h_ss(ger_ss) (-) tags: heavy all 43 44 ger_ss
- ger_ss/vehicles_42.set:105 stug3e_ss(ger_ss) (-) tags: medium all 40 41 ger_ss
- ger_ss/vehicles_43.set:149 sturmpanzer_iv_stupa_early_hero(ger_ss) (-) tags: all hero 44 45 ger_ss
- ger_ss/vehicles_43.set:150 tiger_ace_hero(ger_ss) (-) tags: all hero 44 45 ger_ss
- usa/squads_42.set:142 snipers_d(usa) (-) tags: frontline_cp infantry usa sniper_duell
- eng/squads_40-41.set:104 snipers_d(eng) (-) tags: frontline_cp infantry eng sniper_duell
- eng/squads_42-45.set:127 snipers_d(eng) (-) tags: frontline_cp infantry eng sniper_duell
- eng/vehicles_45.set:15 bedford_inf (-) tags: inf_only eng
- eng/vehicles_45.set:49 qf6_43 (-) tags: 43 eng
- eng/vehicles_45.set:51 qf17_43 (-) tags: medium 43 eng
- eng/vehicles_45.set:65 bishop (-) tags: all artillery 43 eng
- eng/vehicles_45.set:89 m4a3m_eng (-) tags: deminer eng
- eng/vehicles_43-44.set:84 matildamk1 (-) tags: all eng
- eng/vehicles_45.set:82 matildamk1 (-) tags: all eng
- eng/vehicles_43-44.set:79 staghound_mk3 (m) tags: all 45 eng
- eng/vehicles_45.set:97 mk6_42 (-) tags: 43 eng
- eng/vehicles_45.set:96 m3grant (-) tags: all 43 medium arcade eng
- eng/vehicles_43-44.set:107 m4a4_tulip (m) tags: all medium 45 eng
- eng/vehicles_45.set:122 centurion (-) tags: all postwar heavy eng
- rus/squads_41-42.set:134 snipers_d(rus) (-) tags: frontline_cp infantry rus sniper_duell
- jap/squads_42-43.set:149 snipers_d(jap) (-) tags: frontline_cp infantry jap sniper_duell
- jap/squads_44-45.set:176 snipers_d(jap) (-) tags: frontline_cp infantry jap sniper_duell
  The sniper_duell cards (snipers_d) are for the sniper duel mode; the others carry a year tag their file's list
  never offers (e.g. a 43 tag in the 1945 file).

### 7.8 ;{price} lines

No ;{price ...} line differs from its cost(N). Vehicle and gun cards carry none by rule.


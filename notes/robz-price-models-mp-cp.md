# RobZ Realism: the MP and CP pricing models (live, 2026-12-11)

Read on 2026-12-11 from the loose tree E:\RobZ Realism\robz realism mod 1.31.0 (resource/set/multiplayer/units:
price_model.inc, soldiers.set, years_soldiers.set, vehicles_x.set, the units_*.set year lists and every army folder),
with the ARSENAL price calculator output of the same files. Nothing was changed. This replaces, for reading,
robz-price-model-current.md (state 2026-12-06); that note keeps the history of each job. Tags: [V] read from the
files, [I] worked out, not tested in game. Buy panel numbers are not checked in game.

MP = manpower, the price of a buy card. CP = command points, how much of the player's command point cap a card takes
(cap 120 per player in every year preset, presets_4x.inc). SP = hero points, the price of a hero card. Level = the
soldier's effective weapon skill, 1 to 10.

Contents:
- Part 1. The MP model (card prices)
  - 1.1 How a card price is made
  - 1.2 Worked example: ger/squads_42.set grenadiers_42 (10 men)
  - 1.3 Soldier level and veterancy terms
  - 1.4 Weapon MP tables (all weapon classes)
  - 1.5 Add-on weapons
  - 1.6 Radios: priced by the calibre called (sole rule)
  - 1.7 Kit, throwables, stat weights
  - 1.8 Fixed-price breeds
  - 1.9 Single buy multiplier
  - 1.10 Modifiers
  - 1.11 Transport and drop add-ons; sequences
  - 1.12 Hand priced specialist classes
  - 1.13 Vehicle and gun cards: hand set, by standing rules
  - 1.14 What changed since the 2026-12-06 note
- Part 2. The CP model (command points)
  - 2.1 How a card's CP is counted
  - 2.2 Soldiers: which file sets a soldier's CP, by year list
  - 2.3 Soldiers in soldiers.set: the model tables and the live values
  - 2.4 Support soldiers: the "not_single 0" rule
  - 2.5 Officers: negative CP
  - 2.6 Vehicles and guns: hand set, observed values
  - 2.7 vehicles_x.set overrides
  - 2.8 Hero cards and SP
  - 2.9 Worked example: grenadiers_42 again
- Part 3. Where the live data departs from the model
- Part 4. Owner changes of 2026-12-11 and the full re-price
  - 4.1 Japanese regular sequences (a, b)
  - 4.2 AT rifle MP rows = AT rows (c)
  - 4.3 Single buy multipliers (c)
  - 4.4 Full re-price (f)
  - 4.5 How to fix the issues of Part 3 (d, suggestions)
  - 4.6 Chart changes from a balance view (e, suggestions)

## Part 1. The MP model (card prices)

### 1.1 How a card price is made

    soldier MP  = weapon table MP at the soldier's level  (or a fixed price: radio, officer, kamikaze, lunge mine)
                + add-on weapons (each panzerfaust) + kit (shovel 2.5, all else 0) + throwables
    member sum  = sum of soldier MP x count  (the driver of a transport card left out)
    add-on      = transport price, or 20 % of the member sum for a para drop
    card total  = (member sum + add-on) x single buy mult (1 for a squad) x modifier
    sequence    = buy k of a family costs round(buy 1 x percent k / 100)
    cost(N)     = card total rounded to a whole MP

Every infantry card is priced by this formula alone. The exceptions are 8 hand priced classes (1.12): their live price
is the price. There is no army or year scale on top (anchors dropped 2026-12-05). Vehicle and gun cards are not priced
by the formula (1.13). The calculator reads price_model.inc and writes cost(N) plus a ;{price ...} comment above each
card. No game exe reads price_model.inc [V].

### 1.2 Worked example: ger/squads_42.set grenadiers_42 (10 men)

MP of each member [V calculator output]. Weapon MP from the table of 1.4 at the level; throwables in MP:

| member                    | weapon (table, tier)          | level | weapon MP | throw. MP | MP each | count |     MP |
|---------------------------|-------------------------------|------:|----------:|----------:|--------:|------:|-------:|
| squadleader               | mp40 (smg medium)             |     5 |        14 |       0.4 |    14.4 |     1 |   14.4 |
| grenadier_ober            | mauzer (rifles low)           |     5 |        10 |      0.26 |   10.26 |     1 |  10.26 |
| grenadier_sa_41           | g41 (rifles high)             |     4 |        13 |      0.21 |   13.21 |     1 |  13.21 |
| grenadier_rifle           | mauzer (rifles low)           |     4 |         9 |      0.21 |    9.21 |     4 |  36.84 |
| grenadier_rifle_grenadier | k98_gewehrgranat              |     4 |        25 |         0 |      25 |     1 |     25 |
|                           | (rifle_grenades medium)       |       |           |           |         |       |        |
| grenadier_mg              | mg42_inf (mg high)            |     4 |        55 |         0 |      55 |     1 |     55 |
| grenadier_mg_asst         | mauzer (rifles low)           |     3 |         9 |         0 |       9 |     1 |      9 |
| member sum                |                               |       |           |           |         |    10 | 163.71 |

Squad card: single buy mult 1, no modifier, no add-on. 163.71 -> cost(164), the live price [V]. The comment line above
the card reads ;{price {rule squad} {members 163.71} {cost 164}}.

The same man bought alone: a grenadier_rifle (9.21 MP) as a single card is 9.21 x 1.15 (regular) = 10.6 -> 11 MP.

### 1.3 Soldier level and veterancy terms

Model settings [V price_model.inc]:

| term              | value           | meaning                                                                        |
|-------------------|-----------------|--------------------------------------------------------------------------------|
| apply_skill_bonus | 1               | level = breed weapon skill + weapon_skill of the start rank                    |
| max_skill         | 10              | tables run from level 1 to level 10                                            |
| stat_bonus        | 1               | start rank health / stamina bonus counted before the stat weights (all 0)      |
| skill_from_item   | 1               | the skill perk follows the main weapon's stuff folder                          |
| main_priority     | -               | radio, snipers, flame, at_rifles, at, mg, light_mortar, rifle_grenades,        |
|                   |                 | auto_rifle, carbines, smg, rifles, pistol (first found sets the class)         |
| class_mp_factor   | jap snipers 0.8 | Japanese snipers pay 0.8 x the snipers table MP at every level                 |
| rounding          | -               | mp 0.01; cp 0.01; cost 1                                                       |

### 1.4 Weapon MP tables (all weapon classes)

MP per soldier by effective level. "-" = no value at that level. items = stuff items in the tier:

| class tier              |  L1 |   L2 |   L3 |   L4 |   L5 |   L6 |   L7 |   L8 |   L9 |  L10 | items |
|-------------------------|----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|------:|
| snipers medium          |  30 |   30 |   35 |   45 |   50 | 52.5 |   55 | 57.5 |   60 | 62.5 |    16 |
| flame medium            |  40 |   41 |   42 |   43 |   44 |   45 |   46 |   47 |   48 |   49 |     2 |
| at_rifles low           |  24 |   27 |   30 |   33 |   36 |   39 |   42 |   45 |   48 |   51 |     1 |
| at_rifles medium        |  35 |   40 |   45 |   50 |   55 |   60 |   65 |   70 |   75 |   80 |     3 |
| at_rifles high          |  40 |   45 |   55 |   60 |   70 |   75 |   80 |   85 |   90 |   95 |     1 |
| at low                  |  14 |   17 |   20 |   23 | 25.5 |   28 | 30.5 |   33 | 35.5 |   38 |     1 |
| at medium               |  20 |   25 |   30 |   35 | 37.5 |   40 | 42.5 |   45 | 47.5 |   50 |     3 |
| at high                 |  35 |   40 |   45 |   50 | 52.5 |   55 | 57.5 |   60 | 62.5 |   65 |     2 |
| mg low                  |  15 |   20 |   30 |   35 |   40 | 42.5 |   45 | 47.5 |   50 | 52.5 |    12 |
| mg medium               |  20 |   25 |   35 |   45 |   50 | 52.5 |   55 | 57.5 |   60 | 62.5 |     4 |
| mg high                 |  25 |   35 |   40 |   55 |   60 | 62.5 |   65 | 67.5 |   70 | 72.5 |     2 |
| light_mortar medium     |  34 |   34 |   40 |   43 |   46 |   49 |   51 |   54 |   57 |   60 |   2+w |
| light_mortar smoke_only |  17 |   17 |   20 |   22 |   23 |   25 |   25 |   25 |   25 |   25 |     1 |
| rifle_grenades medium   |  10 |   10 |   20 |   25 |   30 |   35 |   40 |   45 |   50 |   55 |     5 |
| rifle_grenades low_jap  |   - |    - |   10 |   15 |   20 |   25 |   30 |    - |    - |    - |     0 |
| rifle_grenades high     |  10 |   10 |   20 |   25 |   30 |   35 |   40 |   45 |   50 |   55 |   0+w |
| auto_rifle medium       |   - |    - |   20 |   24 |   28 |   32 |   36 |   40 |   44 |   48 |     3 |
| auto_rifle high         |   - |    - |   23 |   27 |   31 |   35 | 39.5 | 43.5 | 47.5 | 51.5 |     2 |
| carbines low            |  10 |   10 |   12 |   14 |   16 |   18 |   20 |   22 |   24 |   26 |     4 |
| carbines medium         |  11 |   11 |   14 |   16 |   18 |   20 |   22 |   24 |   26 |   28 |     1 |
| carbines high           |  12 |   12 |   16 |   18 |   20 |   22 |   24 |   26 |   28 |   30 |     4 |
| smg low                 |   7 |    8 |   11 |   11 |   12 |   13 |   14 |   15 |   16 |   17 |     8 |
| smg medium              |   7 |    9 |   12 |   12 |   14 |   16 |   18 |   20 |   22 |   24 |    13 |
| smg high                |   7 |   10 |   13 |   13 |   15 |   17 |   19 |   21 |   23 |   25 |     7 |
| rifles low              |   7 |    8 |    9 |    9 |   10 |   11 |   12 |   13 |   14 |   15 |    17 |
| rifles medium           | 8.5 |   10 |   11 |   11 | 12.5 | 13.5 |   15 |   16 | 17.5 | 18.5 |     2 |
| rifles high             |  10 | 11.5 |   13 |   13 | 14.5 |   16 | 17.5 |   19 | 20.5 |   22 |     8 |
| rifles high_fast        |  12 |   14 | 15.5 | 15.5 | 17.5 |   19 |   21 | 22.5 | 24.5 |   26 |     1 |
| rifles vet              |   - |    - |    - |    - |   11 |   12 |   13 |   14 |   15 |   16 |    10 |
| pistol flat             |   0 |    0 |    0 |    0 |    0 |    0 |    0 |    0 |    0 |    0 |    12 |
| snipers, jap            |  24 |   24 |   28 |   36 |   40 |   42 |   44 |   46 |   48 |   50 |  x0.8 |

"+w" = the tier also takes items through {when_carried} (rifle_grenades high: k98 and garand grenade launchers when
the man carries the high grenades; light_mortar medium: the British 2 inch when he carries HE).

### 1.5 Add-on weapons

MP added per panzerfaust carried, by effective level (on top of the main weapon):

| tier       |   L1 |   L2 |   L3 |   L4 |   L5 |   L6 |   L7 |   L8 |   L9 |  L10 | items |
|------------|-----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|-----:|------:|
| pzf low    | 0.75 |  1.5 | 1.75 |    2 |    2 |    2 |    2 |    2 |    2 |    2 |     2 |
| pzf medium |    1 | 1.75 |    2 | 2.25 |  2.5 |  2.5 |  2.5 |  2.5 |  2.5 |  2.5 |     1 |
| pzf high   | 1.25 | 2.25 | 2.75 | 3.25 | 3.75 | 3.75 | 3.75 | 3.75 | 3.75 | 3.75 |     1 |

### 1.6 Radios: priced by the calibre called (sole rule)

A man with a call-in item is priced ONLY by that item: MP per man, CP per man:

| tier   |  MP | CP | items                                   |
|--------|----:|---:|-----------------------------------------|
| 60 mm  |  20 |  5 | mortar_60_flaregun                      |
| 81 mm  | 200 |  5 | airstrike_rp3_flaregun, mortar_flaergun |
| 105 mm | 450 |  5 | artillery_105_flaregun                  |
| 155 mm | 550 |  5 | artillery_155_flaregun                  |
| 240 mm | 700 |  5 | artillery_240_flaregun                  |

Breed override: usa/devil_brigade_radio is priced at the 60 mm tier (20 MP) though it carries the 81 mm flare gun.

### 1.7 Kit, throwables, stat weights

Extras on top of the weapon MP:

| term            | value            | note                                                                            |
|-----------------|------------------|---------------------------------------------------------------------------------|
| shovel / spade  | 2.5 MP each      | 4 items; the scrape shovel stays free                                           |
| every other kit | 0 MP             | 44 groups: grenades, mines, charges, ammo, medkit, helmets, binoculars, ...     |
| throwables      | 0.05 MP, 0.01 CP | per tier per throwable; tier from the stuff file (frag, smoke, incendiary cut   |
|                 |                  | at 10 20 40 80; AT grenade and bundle at 30 60 100); count from the breed's     |
|                 |                  | item line                                                                       |
| stat weights    | 0                | health, stamina, speed, sight, stealth, avoidance, rocket, tankgun, at_rifle:   |
|                 |                  | not priced                                                                      |

Mines, detectors, charges and hedgehog kits price at 0: that is why miners and mine disposal are hand priced.

### 1.8 Fixed-price breeds

A {special} breed skips the weapon tables. MP and CP per man; card MP = what a card of it costs:

| id                 |   MP |   CP |   CW | breeds |
|--------------------|-----:|-----:|-----:|-------:|
| officer_1000       | 1000 |  -10 |  100 |     15 |
| officer_1500       | 1500 |  -15 |  100 |      1 |
| officer_1500_cw150 | 1500 |  -15 |  150 |      1 |
| kamikaze_6         |    6 | 0.25 | 0.25 |      1 |
| lunge_mine_6       |    6 | 0.25 | 0.25 |      2 |

CW (command weight) = CP in this model (cw_factor 1). Officer CP is negative on purpose: buying an officer raises the
CP room.

### 1.9 Single buy multiplier

Superseded 2026-12-11 for AT launchers and AT rifles: see 4.3 (the table below is the state before).

A card of one soldier and no vehicle; first matching row wins. A squad card has mult 1:

| rule                  | classes                 | min level | mult |
|-----------------------|-------------------------|----------:|-----:|
| at_launcher           | at                      |         - |    2 |
| sniper_flame_at_rifle | snipers flame at_rifles |         - |  1.5 |
| elite                 | any                     |         6 |  1.3 |
| regular               | any                     |         - | 1.15 |

{single_buy} rows: these cards take the single mult even as a team or a sequence (the man whose class comes first
decides):

| id              | armies        | cards                |
|-----------------|---------------|----------------------|
| jap_knee_mortar | jap           | ^type89mortarinf     |
| soviet_at_rifle | rus rus_guard | ^at_rifles(v[2-5])?$ |

### 1.10 Modifiers

Card total x factor, by army and card:

| id                | army      | cards (name pattern)                             | factor |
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

Side factor: price = factor x the most common price other armies pay for that class in the same years:

| id                      | army | classes                      | factor |
|-------------------------|------|------------------------------|-------:|
| ger2_ostfront_engineers | ger2 | engineer_truck mine_disposal |    1.5 |

### 1.11 Transport and drop add-ons; sequences

Add-on MP for a squad that comes with a vehicle (the price includes the driver):

| add-on    |                 MP | matches card names with                                     |
|-----------|-------------------:|-------------------------------------------------------------|
| halftrack | 116 (2026-12-23, was 58) | halftrack ^m3 ^m5 m3a1 m5a1 m16                       |
| 251       |                 50 | 251 sdkfz_?251 sd_kfz_251                                   |
| truck     |                 16 | truck opel blitz gaz zis studebaker bedford gmc isuzu dodge botond fiat |
| para      | 20 % of member sum | airborne para spawner                                       |
| 250       |                 50 | sdkfz_?250 sd_kfz_250                                       |

Sequences: buy 1, 2, 3, 4, 5 of a family cost these percent of buy 1; past 5 the last repeats:

| id           | armies | cards                         | percent                        |
|--------------|--------|-------------------------------|--------------------------------|
| hero_banzai  | all    | ^banzai_([0-9]+_)?hero$       | not priced (SP or fixed)       |
| smoke_seq    | all    | ^smoke_seq                    | not priced (SP or fixed)       |
| rus_smg      | rus    | ^smgs(v[2-5])?$               | average 0.88 (100 88 88 82 82) |
| rus_rifle    | rus    | ^riflemans(v[2-5])?$          | average 0.88 (100 88 88 82 82) |
| rus_assault  | rus    | ^riflemans_rifle(v[2-5])?$    | average 0.88 (100 88 88 82 82) |
| jap_knee     | jap    | ^type89mortarinf              | 100 87.5 75 62.5 50            |
| rus_at_rifle | rus    | ^at_rifles(v[2-5])?$          | 100 87.5 75 62.5 50            |
| infantry     | all    | every other infantry sequence | 100 90 90 80 70                |

Step cap: a calculator price more than 15 % from the live price is listed for review (STEP_OVER_CAP). It does not
block.

### 1.12 Hand priced specialist classes

The live price is the price; the calculator keeps it. Cards = live cards in a year list; MP = lowest - highest:

| class          | what                            | cards |        MP |
|----------------|---------------------------------|------:|----------:|
| miners         | AP / AT miners                  |    38 | 100 - 200 |
| tank_crew      | tank crew                       |    35 |  70 - 130 |
| light_mortar   | light mortar team (German 5 cm) |    11 | 110 - 150 |
| mine_disposal  | mine disposal (2-man sappers)   |    18 |  50 - 105 |
| vehicle_crew   | vehicle crew                    |    18 |   25 - 50 |
| radioman       | radioman (call-in single)       |    14 | 200 - 700 |
| kamikaze       | kamikaze pair                   |     2 |   18 - 18 |
| engineer_truck | engineering truck               |    23 | 250 - 375 |

ger2 (Ostfront) engineering truck and mine disposal cost 1.5 x the other armies (side factor of 1.10): sappers 105 vs
70, truck 375 vs 250.

### 1.13 Vehicle and gun cards: hand set, by standing rules

No formula: price_model.inc and the calculator do not cover vehicle and gun cards; there is no ;{price} line and no
class or weight table in the files [V]. The owner sets cost(N) and cp(N) on the card. Standing rules that move them:

- Self-propelled guns in the Artillery tab (button v22) with a range past 250: MP and CP x 1.25 (2026-12-05).
- Rocket launchers and mortar carriers in the Artillery tab with a range past 250: CP x 1.25, MP unchanged.
- US veteran (hero) cards of those vehicles: SP and CP x 1.25.
- ger2 engineering truck: 1.5 x the other armies (1.10).
- Kill score = the MP price for vehicles; hero vehicles ace 1.5 x, veteran 1.25 x the base MP.
- The observed MP and CP by tab and weight is the table of 2.6.

### 1.14 What changed since the 2026-12-06 note

price_model.inc today against robz-price-model-current.md (2026-12-06):

| item                               | note of 2026-12-06                              | live 2026-12-11               |
|------------------------------------|-------------------------------------------------|-------------------------------|
| fixed-price breeds                 | lunge_mine_10 (10 MP, 1.34 CP) and lunge_mine_6 | lunge_mine_6 only (6 MP, 0.25 |
|                                    |                                                 | CP, 2 breeds)                 |
| kit groups at 0 MP                 | 43                                              | 44 counted today (same items  |
|                                    |                                                 | priced 0)                     |
| hand priced classes                | 6 + kamikaze + engineer_truck                   | 8 {hand_priced} classes, same |
|                                    |                                                 | cards                         |
| weapon, add-on, radio tables       | -                                               | unchanged, every value equal  |
| single, modifier, add-on, sequence | -                                               | unchanged                     |
| soldier CP                         | "CP tables written to soldiers.set"             | live soldier CP is a shared   |
|                                    |                                                 | define, mostly not the table  |
|                                    |                                                 | (2.3)                         |

No unit file, price_model.inc or soldier file changed price since 2026-12-06 [V git log]. The last price jobs were
rifleclass and pricefill (2026-12-06).

## Part 2. The CP model (command points)

### 2.1 How a card's CP is counted

    card CP = own cp, when the card has no content list (default 1)
            = sum over its content: each unit named x count x that unit's cp; "*" adds the card's own cp;
              a name with no unit entry adds 0     [V engine mp_unit.cpp LoadUnits 192-247]
    player cap = 120 CP in every year preset (commandPoints cp(120), presets_4x.inc)

So a squad's CP is the sum of its soldiers' CP, and a vehicle card's CP is its own cp plus its crew (crew 0).
Same-name entries merge: the later field wins. vehicles_x.set is read last and overrides cp of some cards (2.7).

### 2.2 Soldiers: which file sets a soldier's CP, by year list

Two files define soldier CP. They hold different soldier names (0 names in both), so neither overrides the other: a
squad takes the CP of whichever soldier names it lists.

- soldiers.set: 868 soldier rows, each pointing at a shared level_N define (2.3). Read by every year list.
- years_soldiers.set: 330 soldier rows from 1.28.6, flat CP by type (table below). Read by the 41, 42, 43 and 45
  lists, not by 44-45 (that list defines its two needed rows, flamer and vehicle_supporter, itself).

Infantry cards (squads and specialists) by the file their soldiers' CP comes from:

| year list   | cards | soldiers.set | years_soldiers.set | both |
|-------------|------:|-------------:|-------------------:|-----:|
| units_41    |   137 |           46 |                 91 |    0 |
| units_42    |   231 |           83 |                148 |    0 |
| units_43    |   297 |          202 |                 95 |    0 |
| units_44-45 |   354 |          351 |                  0 |    3 |
| units_45    |   354 |          351 |                  0 |    3 |

In practice the flat 1.28.6 CP prices many German, Waffen-SS, Soviet, Japanese, US and British squads of 1941-1943.
The 45 list reads years_soldiers.set but its squad files (the 44 ones) name no soldier from it.

years_soldiers.set: CP per soldier by type (score = kill score):

| type              |   CP | score | rows |
|-------------------|-----:|------:|-----:|
| vet_5             | 1.25 |  1.25 |   70 |
| vet_7             | 1.75 |  1.75 |   63 |
| vet_6             |  1.5 |   1.5 |   42 |
| vet_3             | 0.75 |  0.75 |   26 |
| vet_4             |    1 |     1 |   26 |
| vet_2             |  0.5 |   0.5 |   15 |
| flamer            |    1 |     1 |   13 |
| sniper            |    5 |     8 |   13 |
| at_rifle          |    1 |   1.5 |   10 |
| saper             |    1 |     1 |    8 |
| bazooker          |    1 |   1.5 |    8 |
| vet_1             | 0.25 |  0.25 |    8 |
| ap_miner          |    1 |     1 |    6 |
| at_miner          |    1 |     1 |    6 |
| oficer            |  -20 |    20 |    6 |
| vehicle_supporter |  0.5 |     2 |    3 |
| radioman          |    5 |    20 |    3 |
| kamikaze          |    1 |   0.5 |    1 |
| tankman           |    - |     - |    1 |
| tankman2          |  0.5 |   2.2 |    1 |
| shotgun           |  1.5 |   1.5 |    1 |

vet_1 to vet_7 run 0.25 to 1.75 CP in steps of 0.25. "tankman" has no CP of its own in this file.

### 2.3 Soldiers in soldiers.set: the model tables and the live values

price_model.inc has a CP table next to each MP table: soldier CP by level, plus 0.01 per throwable tier. The
calculator writes the result in each row's ;{price ... {cp X}} comment. But the game reads the row's define: 203
shared level_N defines, each with one CP. Of 846 rows with a comment, 137 have live CP = model CP and 709 differ
(median gap 0.17, largest 4.5 CP). The define values look carried over from the earlier sheet and were not rewritten
when the tables changed [I].

Soldier CP by effective level: the model tables (CP per soldier):

| class tier              |   L1 |   L2 |   L3 |   L4 |   L5 |   L6 |   L7 |   L8 |   L9 |  L10 |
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
| rifle_grenades low_jap  |    - |    - | 0.58 | 0.97 | 1.44 | 1.93 | 2.44 | 2.97 | 3.52 | 4.09 |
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
| rifles vet              |    - |    - |    - |    - | 1.54 |    2 | 2.49 | 2.99 | 3.51 | 4.04 |
| pistol flat             |    0 |    0 |    0 |    0 |    0 |    0 |    0 |    0 |    0 |    0 |
| pzf low                 |  0.4 |  0.4 |  0.7 | 1.14 | 1.61 | 2.11 | 2.63 | 3.17 | 3.73 |  4.3 |
| pzf medium              |  0.4 |  0.4 |  0.7 | 1.14 | 1.61 | 2.11 | 2.63 | 3.17 | 3.73 |  4.3 |
| pzf high                |  0.4 |  0.4 |  0.7 | 1.14 | 1.61 | 2.11 | 2.63 | 3.17 | 3.73 |  4.3 |

soldiers.set rows by class: live CP (from the define) against model CP (from the comment); lowest / median / highest:

| class tier            | rows | equal |            live CP |           model CP |
|-----------------------|-----:|------:|-------------------:|-------------------:|
| rifles low            |  162 |    11 |    0 / 0.97 / 2.55 |    0 / 0.99 / 2.18 |
| smg medium            |  133 |    17 |    0 / 0.97 / 2.44 |    0 / 0.62 / 4.19 |
| rifles high           |   71 |     0 | 0.25 / 1.54 / 2.99 |   0.4 / 1.6 / 3.06 |
| smg high              |   54 |     2 |    0 / 1.34 / 2.44 |    0 / 1.49 / 3.01 |
| smg low               |   48 |     5 |    0 / 0.97 / 2.44 |    0 / 0.63 / 2.52 |
| carbines high         |   45 |     0 |  0.7 / 2.05 / 4.81 | 0.74 / 2.63 / 4.91 |
| pistol flat           |   37 |    27 |          0 / 0 / 1 |        0 / 0 / 0.5 |
| mg low                |   36 |    10 |  0.7 / 1.72 / 3.34 |  0.7 / 2.05 / 3.14 |
| snipers medium        |   31 |     6 |       1 / 2.77 / 7 | 1.56 / 2.77 / 5.23 |
| rifles vet            |   30 |     0 |        1 / 2 / 3.4 | 1.54 / 2.06 / 3.51 |
| no ;{price} line      |   22 |     0 |    0 / 0.97 / 2.55 |                  - |
| rifles medium         |   22 |     2 |  0.6 / 0.97 / 2.05 | 0.02 / 0.99 / 1.81 |
| mg high               |   20 |     9 | 0.82 / 2.34 / 5.47 | 0.87 / 2.34 / 5.47 |
| mg medium             |   19 |     2 |  0.7 / 2.77 / 4.14 | 0.58 / 2.77 / 5.19 |
| flame medium          |   17 |     0 |    0.2 / 0.2 / 0.2 | 1.44 / 1.44 / 1.93 |
| carbines low          |   15 |     2 |    0 / 1.44 / 2.49 |    0 / 0.71 / 2.58 |
| rule special          |   14 |    14 |   -15 / -10 / 0.25 |   -15 / -10 / 0.25 |
| at high               |   14 |     0 | 0.68 / 1.34 / 2.55 |  0.7 / 1.58 / 3.03 |
| auto_rifle medium     |   12 |     2 | 1.11 / 2.56 / 4.81 |  1.11 / 2.59 / 4.9 |
| rifle_grenades high   |   11 |    11 | 0.58 / 1.44 / 2.44 | 0.58 / 1.44 / 2.44 |
| rifle_grenades medium |   10 |     7 |  0.2 / 1.44 / 4.09 |  0.4 / 1.44 / 4.09 |
| rule sole             |   10 |     6 |        0.5 / 5 / 5 |          5 / 5 / 5 |
| at_rifles medium      |    8 |     0 | 0.58 / 1.44 / 1.54 | 0.41 / 1.48 / 1.48 |
| at medium             |    8 |     2 | 0.58 / 1.73 / 2.49 | 0.41 / 1.73 / 2.17 |
| at low                |    5 |     2 |   0.6 / 0.6 / 1.34 |   0.6 / 0.6 / 1.37 |
| at_rifles low         |    5 |     0 | 0.97 / 0.97 / 2.44 | 0.42 / 0.43 / 0.45 |
| light_mortar medium   |    5 |     0 |       1 / 1 / 1.93 |   0.4 / 0.4 / 1.48 |
| carbines special      |    2 |     0 | 1.73 / 1.93 / 1.93 |  2.8 / 3.37 / 3.37 |
| at_rifles high        |    1 |     0 | 1.44 / 1.44 / 1.44 | 0.61 / 0.61 / 0.61 |
| carbines medium       |    1 |     0 |          2 / 2 / 2 | 2.05 / 2.05 / 2.05 |

### 2.4 Support soldiers: the "not_single 0" rule

Fixed CP per man: bought as a single man / inside a squad or crew:

| who (breed name match)                          | single | in a squad |
|-------------------------------------------------|-------:|-----------:|
| elite vehicle support (elite_vehicle_supporter) |    0.5 |          0 |
| elite tankcommander (elite_tank_?commander)     |      2 |          0 |
| vet tankcommander (vet_tank_?commander)         |      2 |          0 |
| vehicle support ((^|_)vehicle_supporter)        |    0.2 |          0 |
| elite tankman (elite_tankman)                   |    0.5 |          0 |
| tankcommander (tank_?commander)                 |      2 |          0 |
| vet tankman (vet_tankman)                       |    0.5 |          0 |
| tankman (tankman)                               |    0.5 |          0 |
| miner ((^|_)(ap_|at_)?miner)                    |    0.5 |          0 |
| radio (radio)                                   |      5 |          0 |

A crew or squad of these men takes 0 CP, so tank crew and vehicle crew cards are 0 CP; most transport cards also carry
cp 0 on the card. 141 live cards are 0 CP (Infantry squads 23, Transport and supply 110, Light support vehicles 5,
Special units (hero points) 2, Artillery 1).

### 2.5 Officers: negative CP

Officer breeds carry -10 CP (officer_1000) or -15 CP (officer_1500). A card with an officer takes less CP, often below
0: 30 live cards have negative CP, lowest -60. On purpose.

### 2.6 Vehicles and guns: hand set, observed values

There is no CP rule for vehicles and guns: cp(N) is set by hand on each card (points of the unit_tank macros) [V]. The
table shows what the live cards use, grouped by buy panel tab and the weight tag on the card.

Live vehicle and gun cards: MP and CP lowest / median / highest; common CP = the 3 most used values:

| tab                           | weight        | cards |                 MP |             CP | common CP  | MP per CP |
|-------------------------------|---------------|------:|-------------------:|---------------:|------------|----------:|
| Transport and supply          | all           |   276 |     25 / 130 / 450 |      0 / 1 / 8 | 0, 1, 5    |        60 |
| Support weapons and guns      | no weight tag |   250 |    47 / 225 / 1150 |   1.6 / 6 / 28 | 5, 6, 10   |        35 |
| Support weapons and guns      | light         |     1 |    200 / 200 / 200 |      5 / 5 / 5 | 5          |        40 |
| Support weapons and guns      | medium        |    72 |    50 / 600 / 1100 |    5 / 15 / 22 | 20, 10, 15 |        36 |
| Support weapons and guns      | heavy         |    22 |   650 / 940 / 1400 | 15 / 20.5 / 27 | 20, 15, 21 |        43 |
| Artillery                     | no weight tag |   181 |    47 / 650 / 1600 |    0 / 16 / 31 | 15, 19, 16 |        38 |
| Artillery                     | heavy         |    52 |  632 / 1150 / 1688 |   15 / 25 / 32 | 25, 26, 20 |        44 |
| Light support vehicles        | all           |   224 |    130 / 240 / 500 |     0 / 5 / 18 | 5, 10, 6.5 |        44 |
| Tanks                         | no weight tag |    13 |    220 / 350 / 700 |    5 / 10 / 15 | 5, 10, 14  |        40 |
| Tanks                         | medium        |   140 |   200 / 480 / 1100 |    7 / 15 / 30 | 15, 10, 20 |        30 |
| Tanks                         | heavy         |    55 |  525 / 1050 / 2800 |   15 / 25 / 40 | 30, 25, 20 |        42 |
| Tanks                         | super heavy   |    10 | 1800 / 2200 / 2750 |   25 / 40 / 40 | 40, 25, 30 |        69 |
| Tank destroyers and assault   | no weight tag |     5 |    290 / 500 / 700 |   10 / 12 / 15 | 10, 15, 12 |        35 |
| guns                          |               |       |                    |                |            |           |
| Tank destroyers and assault   | medium        |    71 |   280 / 525 / 1025 |    5 / 15 / 30 | 15, 12, 10 |        40 |
| guns                          |               |       |                    |                |            |           |
| Tank destroyers and assault   | heavy         |    22 | 1100 / 1500 / 1975 |   25 / 30 / 30 | 30, 25     |        50 |
| guns                          |               |       |                    |                |            |           |
| Tank destroyers and assault   | super heavy   |     6 | 2100 / 2400 / 2750 |   40 / 40 / 40 | 40         |        60 |
| guns                          |               |       |                    |                |            |           |
| Veteran units                 | medium        |    12 |   650 / 750 / 1100 |   15 / 15 / 24 | 15, 20, 24 |        50 |
| Veteran units                 | heavy         |     8 | 1300 / 1450 / 3100 |   30 / 30 / 40 | 30, 40     |        48 |
| Veteran units                 | super heavy   |     2 | 2750 / 2750 / 2750 |   40 / 40 / 40 | 40         |        69 |

Rough pattern: tanks and tank destroyers 15 CP medium, 25-30 heavy, 40 super heavy; transports 0-5; light vehicles 5.
A medium tank costs about 30 MP per CP, a super heavy about 70.

### 2.7 vehicles_x.set overrides

vehicles_x.set holds only "extra" overlays and is read after the army files, so its cp wins over the card's own. 53
card lines on 29 card names change CP this way [V]:

np_sdkfz250_1 0 -> 5, np_sdkfz8 0 -> 5, sgrw_34 5 -> 8, karlthor 25 -> 31, np_sdkfz251_10 0 -> 5, universal_carrier 0
-> 2.5, type4_200mm 20 -> 15, t91_105m 20 -> 15, m3_usa 0 -> 3, 30_browning_m1919a4 5 -> 3, 50_browning_m2hb 5 -> 3,
schwimmwagen 0 -> 3, sgrw_42 10 -> 13, np_pak40 15 -> 10, m3_eng 0 -> 3, m4a3m_eng_single 5 -> 3, m2a1l 20 -> 15,
m26e4 40 -> 35, 75mm_leig18 5 -> 10, pz4g 18 -> 20, pz5a 30 -> 20, m3_eng_single 5 -> 3, pm_38_vet 15 -> 10,
np_sdkfz8_single 1 -> 5, pak40_ger2 10 -> 15, sdkfz234_3 5 -> 10, np_sdkfz251_1_late 0 -> 5, sdkfz251_1_late 0 -> 5,
pz4j_vet 20 -> 15.

### 2.8 Hero cards and SP

Hero cards (button hero) cost hero points (SP), not MP: 0 / 5 / 20 SP. Their CP is the sum of their content (the
vehicles and squads they bring): -60 / 16.5 / 75 CP over 247 live hero cards.

### 2.9 Worked example: grenadiers_42 again

CP of each member: live (1942 list) against the model table:

| member                    | CP from              | live CP | model CP | count | live total |
|---------------------------|----------------------|--------:|---------:|------:|-----------:|
| squadleader               | years_soldiers vet_5 |    1.25 |     1.52 |     1 |       1.25 |
| grenadier_ober            | years_soldiers vet_5 |    1.25 |     1.39 |     1 |       1.25 |
| grenadier_sa_41           | years_soldiers vet_4 |       1 |     1.13 |     1 |          1 |
| grenadier_rifle           | years_soldiers vet_4 |       1 |     1.01 |     4 |          4 |
| grenadier_rifle_grenadier | years_soldiers vet_4 |       1 |     0.97 |     1 |          1 |
| grenadier_mg              | years_soldiers vet_4 |       1 |     1.81 |     1 |          1 |
| grenadier_mg_asst         | years_soldiers vet_4 |       1 |      0.6 |     1 |          1 |
| card                      |                      |         |    11.46 |    10 |       10.5 |

The game counts 10.5 CP (8 men at vet_4 = 1, 2 at vet_5 = 1.25). The model table would say 11.46. Eleven such squads
take 115.5 of the 120 CP cap.

## Part 3. Where the live data departs from the model

- Soldier CP: 709 of 846 soldiers.set rows use a define CP that differs from the model table; flamers are 0.2 live vs
  1.44+ in the model.
- years_soldiers.set (flat 1.28.6 CP) prices the infantry cards of the 41-43 lists, not the model tables.
- Same-name cards in two armies merge: ger sgrw_42 loads 650 MP / 13 CP (own 670 / 10); sgrw_34 CP 5 -> 8 [I].
- ger karlthor (1600 MP) loads as the axis_minor hero card (12 SP, CP 31) through the same merge [I].
- m4a3m_eng_single is in both usa and eng; vehicles_x sets its CP 5 -> 3.
- vehicles_x.set changes CP on 29 cards, e.g. pz5a 30 -> 20, np_pak40 15 -> 10, m26e4 40 -> 35.
- Soviet Guards BM-31 cards (np_bm31_guard, m3a1scout_guard, bm_31_12 hero) are 0 CP in the 1943 list: np_bm31 has no
  entry there.
- ger2 ammo boxes: 1 CP in the 44-45 list, 0 in the 45 list.
- ger np_sdkfz250_10 (200 MP) and eng m4a3m_eng are 0 CP.
- 5 card files no year list reads: eng/vehicles_40, ger/squads_40, ger/vehicles_40, ger_ss/squads_40,
  rus_guard/vehicles_43.
- 33 cards sit in a list but carry a year tag no preset offers (mostly snipers_d of the sniper duel mode).
- rifle_grenades low_jap tier is empty; rifle_grenades high takes items only through {when_carried}.
- The ;{price} comment of every card equals its live cost(N): no mismatch [V].

## Part 4. Owner changes of 2026-12-11 and the full re-price

Owner 2026-12-11: "For the pricing model / jap knee mortar sequence for regular infantry / move japan regular sequence
to russian sequence otherwise / move at rifle prices to at prices. compensate both single buy modifiers so they stay
close to squad price while being 80% of single 1.30 price / Suggest how to fix the issues mentioned / Suggest any
changes to the charts from a balance perspective. / Update all breeds and buys to the chart." Later: "The teishin at
should be 1 gunner 3 assts". Model file: price_model.inc (each change has a "2026-12-11 owner:" comment and the old
row as "Was:"); calculator rules: tools/pricecalc/rules/robz.rules.inc. Not run in the game.

### 4.1 Japanese regular sequences (a, b)

Read as: a Japanese regular sequence that holds the knee mortar takes the knee mortar list; every other Japanese
regular sequence takes the Russian list. In 1.31.0 no regular sequence holds a knee mortar (in 1.30.10 buy 4 was the
knee mortar section), so the Russian list applies to all four [I: other readings: the knee list for the regulars].

| sequence                                  | buy 1 | buy 2 | buy 3 | buy 4 | buy 5 | 5 buys |
|-------------------------------------------|------:|------:|------:|------:|------:|-------:|
| list, was (default infantry)              |   100 |    90 |    90 |    80 |    70 |      - |
| list, now (Russian, {average 0.88})       |   100 |    88 |    88 |    82 |    82 |      - |
| riflemans, riflemans_t96 (44-45), was     |   179 |   161 |   161 |   143 |   125 |    769 |
| riflemans, riflemans_t96 (44-45), now     |   179 |   158 |   158 |   147 |   147 |    789 |
| riflemans_42, riflemans_t96_42, was       |   174 |   157 |   157 |   139 |   122 |    749 |
| riflemans_42, riflemans_t96_42, now       |   174 |   153 |   153 |   143 |   143 |    766 |

Model row: {sequence "jap_regular" {sides "jap"} {cards "^riflemans(_t96)?(_42)?(_[2-5])?$"} {average 0.88}}.
The knee mortar cards (type89mortarinf...) keep jap_knee 100 87.5 75 62.5 50.

### 4.2 AT rifle MP rows = AT rows (c)

| tier   | at_rifles MP, was                 | at_rifles MP, now (= at)             |
|--------|-----------------------------------|--------------------------------------|
| low    | 24 27 30 33 36 39 42 45 48 51     | 14 17 20 23 25.5 28 30.5 33 35.5 38  |
| medium | 35 40 45 50 55 60 65 70 75 80     | 20 25 30 35 37.5 40 42.5 45 47.5 50  |
| high   | 40 45 55 60 70 75 80 85 90 95     | 35 40 45 50 52.5 55 57.5 60 62.5 65  |

Per skill level 1 to 10. The at_rifles CP rows are not changed.

### 4.3 Single buy multipliers (c)

"Compensate both single buy modifiers": the AT launcher row and a new AT rifle row (split out of
sniper_flame_at_rifle) were fitted by least squares so that squad share x mult is 80 % of the 1.30.10 price of the
AT and AT rifle team cards of the 42-45 lists (15 launcher, 11 rifle cards; medians 1.59 and 1.71).

| rule         | classes       | mult, was | mult, now |
|--------------|---------------|----------:|----------:|
| at_launcher  | at            |         2 |      1.45 |
| at_rifle     | at_rifles     |       1.5 |      1.75 |
| sniper_flame | snipers flame |       1.5 |       1.5 |

Every AT and AT rifle team card of the single buy panel (button squad2, up to 4 men, no vehicle) now takes the single
multiplier of its gunner ({single_buy "at_team_<army>"} rows, as soviet_at_rifle). Before, a 2-man team was a squad
(mult 1). Squad share = the members priced as a squad; new = share x mult:

| army       | card              | kind     | men | squad share | 1.31 live | new | 1.30.10 | 80 % of 1.30.10 |
|------------|-------------------|----------|----:|------------:|----------:|----:|--------:|----------------:|
| axis_minor | boys_at_rifle     | AT rifle |   2 |        24.8 |        35 |  43 |      66 |            52.8 |
| axis_minor | pzb_at_rifle      | AT rifle |   2 |        50.0 |        68 |  88 |     101 |            80.8 |
| axis_minor | panzershreck      | launcher |   2 |        54.2 |        54 |  79 |     114 |            91.2 |
| eng        | at_rifles         | AT rifle |   2 |        25.4 |        35 |  45 |      66 |            52.8 |
| eng        | bazookers         | launcher |   2 |        61.5 |        61 |  89 |     122 |            97.6 |
| eng        | stormtrooper5     | launcher |   2 |        72.0 |        72 | 104 |     143 |           114.4 |
| ger        | at_rifles         | AT rifle |   2 |        50.1 |        68 |  88 |      92 |            73.6 |
| ger        | bazookers         | launcher |   2 |        63.1 |        63 |  92 |      94 |            75.2 |
| ger        | stormtrooper5     | launcher |   2 |        71.6 |        72 | 104 |     103 |            82.4 |
| ger2       | at_rifles         | AT rifle |   2 |        50.1 |        68 |  88 |     104 |            83.2 |
| ger2       | at_rifles2        | AT rifle |   2 |        50.1 |        68 |  88 |     104 |            83.2 |
| ger2       | bazooker3         | launcher |   2 |        63.1 |        63 |  92 |     103 |            82.4 |
| ger_ss     | at_rifles         | AT rifle |   2 |        50.1 |        68 |  88 |     104 |            83.2 |
| ger_ss     | bazookers         | launcher |   2 |        67.6 |        68 |  98 |     103 |            82.4 |
| jap        | at_rifles         | AT rifle |   2 |        27.2 |        42 |  47 |      84 |            67.2 |
| jap        | bazookers         | launcher |   2 |        50.1 |        50 |  73 |      82 |            65.6 |
| jap        | stormtrooper5     | launcher |   2 |        56.7 |        57 |  82 |     113 |            90.4 |
| jap        | teishin_at_rifles | AT rifle |   4 |        57.0 |        72 |  99 |     134 |           107.2 |
| rus        | at_rifles         | AT rifle |   2 |        29.3 |        66 |  51 |      70 |            56.0 |
| rus        | bazookers         | launcher |   2 |        29.3 |        29 |  42 |      47 |            37.6 |
| rus_guard  | at_rifles         | AT rifle |   2 |        57.5 |       101 | 101 |     123 |            98.4 |
| rus_guard  | bazookers         | launcher |   2 |        38.0 |        38 |  55 |      75 |            60.0 |
| rus_guard  | bazookers_piat    | launcher |   2 |        65.0 |        65 |  94 |     129 |           103.2 |
| usa        | bazookers         | launcher |   2 |        33.1 |        33 |  48 |      66 |            52.8 |
| usa        | stormtrooper5     | launcher |   2 |        58.1 |        58 |  84 |     116 |            92.8 |
| usa        | stormtrooper_at   | launcher |   1 |        40.0 |        80 |  58 |     116 |            92.8 |

Japanese AT rifle teams stay far under the target: their low tier gun is cheap in the AT chart (see 4.6). The Teishin
AT rifle card is priced as 1 gunner and 3 assistants (its 1.31.0 make-up; unit fix of 2026-12-11).

### 4.4 Full re-price (f)

Every breed row of soldiers.set and years_soldiers.set now points at a define with the model MP ({score}), CP and
capture weight (cw = CP); every priced squad, single and sequence card has cost(N) = the model price. A card's CP is
the sum of its members' breed CP, so infantry cards change CP through the breed rows. Old values: backups/
reprice-2026-12-11 and notes/robz-reprice-2026-12-11.tsv. Changed files carry one header line naming this job.

How the rows were written: a level row that needs new values points at an earlier level_N define with the same
values, else at a new level_N define placed above it (tags "level_N %side soldier"); a named define row (tankman,
vet_4, at_rifle, ...) points at a copy of its define, <name>_m<k>, same tags, model values.

| army       | breed rows | card MP | card CP only |
|------------|-----------:|--------:|-------------:|
| axis_minor |         99 |       3 |           52 |
| eng        |        123 |       8 |           78 |
| ger        |        210 |       9 |          138 |
| ger2       |         67 |       3 |           25 |
| ger_ss     |        183 |       6 |          333 |
| jap        |        137 |      25 |           94 |
| rus        |        110 |       8 |          148 |
| rus_guard  |         68 |       2 |           74 |
| usa        |        137 |       9 |           69 |
| all        |       1134 |      73 |         1011 |

1134 breed rows differed from the model; 1104 were rewritten. The other 30 (tankman rows of years_soldiers.set)
differ only in capture weight. Capture weight rule kept: where the model gives cw 0 and the live cw is above 0
(tank crew, vehicle crew, miners: owner job scorecap of 2026-12-05), the live cw stays; 95 rows, so pricecalc check
lists them as off the chart. Card CP only includes 83 hero cards (their SP and texts are not touched).

Left hand set (no formula, not changed): 1503 vehicle and gun cards; 200 hero cards; 26 engineering trucks; the
specialist classes miners (40), tank crew (19), vehicle crew (19), mine disposal (19), radiomen (15), German 5 cm
light mortar (6); 32 officer, kamikaze and home_guards_throwgun cards (they hold a {special} breed, cost kept).

### 4.5 How to fix the issues of Part 3 (d, suggestions)

1.  Soldier CP defines off the model tables: fixed by 4.4.
2.  years_soldiers.set flat 1.28.6 CP: fixed by 4.4.
3.  Flamers at 0.2 CP: fixed by 4.4 (model CP 1.44 and up).
4.  Same-name cards in two armies merge (ger sgrw_42, ger karlthor, m4a3m_eng_single): rename the second card with
    an army suffix.
5.  vehicles_x.set CP overrides on 29 cards: move each value into the card's own file, so one file sets the CP.
6.  Guards BM-31 cards at 0 CP in the 1943 list: add np_bm31 to that list at its 44-45 CP.
7.  ger2 ammo boxes 1 CP in 44-45, 0 in 45: one value for both lists (1).
8.  ger np_sdkfz250_10 and eng m4a3m_eng at 0 CP: the CP of the same chassis (250 halftrack, M4A3).
9.  5 card files no year list reads: add them to the year lists or delete them.
10. 33 cards with a year tag no preset offers: keep the sniper duel ones, retag the rest.
11. rifle_grenades low_jap tier empty: put the Japanese rifle grenade launchers in it or drop the tier.
12. Crew capture weight: write the 2026-12-05 crew rule into the model (cw floor 1 for crew), so the 95 rows of 4.4
    follow the chart.
13. The ;{price} comments above the cards still show the old figures: refresh them with pricecalc apply once the
    owner agrees to the card_price lines it adds to about 40 files.

### 4.6 Chart changes from a balance view (e, suggestions)

1.  Japanese AT rifle teams stay far under 1.30.10 (47 against a 67 target): moving the Japanese AT rifle from the
    low to the medium tier would raise them by roughly a third [I].
2.  AT launcher teams rise about 45 % (German bazookers 63 -> 92, stormtrooper5 72 -> 104), close to 80 % of 1.30.10;
    if the early Panzerschreck and bazooka teams prove too dear, use 1.35.
3.  usa stormtrooper_at falls 80 -> 58: a 1-man card under the same 1.45; give 1-man AT launcher cards 1.75.
4.  The Japanese regular sequence now costs more over 5 buys (769 -> 789); if the owner wanted it cheaper, the
    knee mortar list (100 87.5 75 62.5 50) is the other reading.
5.  Soviet AT rifles fall with the AT table (66 -> 51, fifth buy 33 -> 26): the half-price sequence may now be too
    cheap; 100 90 80 70 60 keeps the fifth buy near today's.
6.  Single AT buy by army: German and SS 88 to 98, US 48, Soviet 42 to 56; check that cheap Soviet and US AT does not
    swamp armour.

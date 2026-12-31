# RobZ Realism: small arms against armour (audit, design, pilot)

| item    | value                                                                                                  |
| ------- | ------------------------------------------------------------------------------------------------------ |
| date    | 2026-11-30, wave 13 part `smallarms`                                                                   |
| scope   | RobZ Realism 1.31.0 loose tree; 1.30.10 (Workshop paks) and the base game for comparison               |
| status  | LIST ONLY. No game file of the mod was written. The pilot ran on a copy. Nothing ran in the game.      |
| scratch | E:\arsenal-tmp\wave13\smallarms\ (tsv tables, pilot-patch.js, copy\, chk\)                             |
| tags    | [V] read in a file or the engine source, [I] inferred or from a secondary source, [T] needs a game run |

Words: "pierce" = the round went through (engine flag passed). "wear" = the hidden damage sum a plate keeps per hit
spot; at 1.0 the plate breaks (break_armor) and its part turns broken. "bullet" = a round whose stuff tags hold the
word bullet. Distances are the figures in the data tables (read as metres) [I]. Comments in the mod that are cp1251
are not quoted; where needed they are described in plain words.

## 1. The owner statement and how it is read

Owner, 2026-11-30, word for word (also robz-open-items.md N-55):

    "the old robz damage script system was not setup to handle rifle caliber bullets, it specifically
    raised armor to prevent this. So that needs to be realistically handled"

Reading by Claude, recorded as such: the vehicle scripts treat a bullet that goes through a volume as if it were a
shell, so thin and soft parts carry more plate than they really had, to keep rifles from triggering those rolls. The
goal: real plate values plus script branches that give a small-arms round a realistic effect. Data and script only,
no engine change, no new script flag names.

What the data show (details in section 5):
- The statement holds for soft vehicles: truck bodies 7-8 mm, engines 10 mm, cabins and wheels 5 mm, MG tripod
  bodies 10 mm stand far above real sheet steel (about 1-2 mm) [V data, I real].
- Most of these values are base-game values that RobZ kept, not RobZ raises: 21 of 1,040 car rows were raised over
  the base game [V index]. RobZ raised the rifle instead: 5 mm at 50 m with nothing past 100 m in the base game, 8 mm
  at 50 m with reach to 250 m in RobZ; and doubled the engine kill roll on any pierce (15 in 100 to 30 in 100) [V].
  The thick soft plates are what keeps that roll away from rifle fire.
- Clear RobZ raises: tracks 6 to 15/20/30 mm on 400+ rows (1.31.0), MG tripod and DShK stand bodies 1 to 10 mm
  (1.30.10 or earlier), a few armoured-car parts (1.31.0) [V index].
- No author comment was found that names bullets as the reason for a raise [V searched: unit defs of car, btr,
  mg_tripods, cannon, properties, interaction_entity, "tings to do.txt", "godny port notes.txt"]. The port notes do
  say (lines 73-74) that the armor_* macros still set thickness through their settings next to the Godny per-volume
  values, so a setting can override them. Section 2.3 confirms this for cars.

## 2. Engine behaviour: a bullet meets a vehicle volume

### 2.1 The hit, in order [V game/entity/eBullet.cpp:792-917, eGameEntityArmor.cpp:143-244]

| step | what happens                                                                                         |
| ---- | ---------------------------------------------------------------------------------------------------- |
| 1    | bullet_hit fires on the first volume of an entity hit in this step, before any armour test           |
| 2    | energy = table value at the distance x remaining energy share; slope factor min(1/cos, cap)          |
| 3    | passed (pierce) when energy >= effective plate; the pierce event fires on an entry face              |
| 4    | wear when energy >= threshold, even when it did not pass (then the bullet stops: no pierce event)    |
| 5    | wear per hit = max((E - thr) x t / max(t - thr, 0.001), min) / durability; at sum 1.0: break_armor   |
| 6    | on break the engine itself sets the part broken (no script needed); the bullet flies on after a pass |
| 7    | a round that did not pass ricochets unless it has fg or no_ricochet                                  |

### 2.2 Levers that exist in the data [V eGameEntityArmor.cpp:155-165, 216-244, 330-360]

- Area threshold `{threshold {pierce {calibre X}}}`: rounds whose weapon calibre is below X add no wear at all; they
  still pass if they beat the plate. In the data the rifle and MG patterns carry calibre 7.92, the HMGs 12, the AT
  rifles 14, cannon by bore. This is a data-only gate by bullet class [V].
- Threshold without a value: thickness / projectileDamageThreshold of the shooting weapon (rifle 1.5, MG 1, HMG 1.1),
  else 2/3 of the thickness [V].
- A plate thinner than or equal to its area threshold value breaks on the first round at or above the threshold:
  the divisor t - thr is clamped to 0.001 [V formula, I effect]. Example: car body threshold 3, a 3 mm body volume.
- whole_wound (car engine and wheels): all hits on the volume add to one sum, not per spot [V].

### 2.3 Which thickness counts [V tools/armorsim/armordata.js mirror of eAreas::Read; I engine order]

If an armour area gives a thickness, it wins over the volume's own value. armor_car gives cabin* and wheel* 5 mm and
shield* 5 mm; body*, bodyback* and engine* take the volume value. So the Godny cabin1 value of 1 mm in the Opel
Blitz is overridden to 5 mm [I, by the tool; T in game]. Cannon presets set shield* by preset: 3, 4, 4, 10 mm.

### 2.4 Crew behind a plate [V eGameEntityPlacer.cpp:232-300]

A seat with a bone keeps its man active and hittable by the flying bullet; a seat without a bone makes him inactive
(not hittable). Truck driver and commander (crew_2_human) and Sd.Kfz. 251 passengers (seat01-08) have bones, so a
bullet that passes the plate can hit them by itself [V data]. Hidden passengers (passenger_invisible) are [I].

## 3. Script branches a bullet can reach

Full list with lines: E:\arsenal-tmp\wave13\smallarms\handlers.tsv (25 rows). The ones that matter:

| place (1.31.0)                          | trigger                | what a bullet gets today                   | tag |
| --------------------------------------- | ---------------------- | ------------------------------------------ | --- |
| car.inc:40-64 car on pierce             | engine passed, any     | 30 in 100 engine break + _burn: truck lost | [V] |
|                                         | round                  |                                            |     |
| car.inc:66-70 car on break_armor        | fuel tank worn through | 50 in 100 fuel off + burn                  | [V] |
| car.inc on break                        | body broken by wear    | unselectable, crew out: truck lost         | [V] |
| car.inc wheeled on break_armor          | wheel worn through     | wheel broken (about 2 rifle hits on 5 mm)  | [I] |
| car.inc:717-750 fuel_tank               | stuff bullet           | a drip effect only (the one precedent)     | [V] |
| moto.inc, cannon.inc on pierce          | bullets                | nothing (rows for zenite, ptr, shell only) | [V] |
| tank_armoredcar.inc and light/med/heavy | staff(bullet): every   | crew kill 0.20 per slot, engine 0.30-1.00  | [V] |
|                                         | bullet                 |                                            |     |
| general_scripts_defines.inc:1494-1528   | body worn through, AI  | 10 in 100 kill per crew slot, any round    | [V] |
|                                         | unit only              |                                            |     |
| tank.inc 4123 / 4318 / 4391 / 4749      | sturmtiger, kangaroo,  | explosion chances on any pierce            | [V] |
|                                         | ss-d, snowman define   |                                            |     |
| generic.inc, vehicle.inc bullet_hit     | any bullet             | effects; commander ducks 80 in 100         | [V] |

Base game against RobZ, car.inc and car.ext [V diff]: RobZ doubled the engine roll (0.15 to 0.3), added the zenite
branches (40 in 100 burn, 50 in 100 body break), and lowered pierce durability (body 75 to 60, engine 150 to 75).

AI [V data]: cars use targetSelector tank_bullet; set/target/ammo.set lets a rifleman pick "bullet" against class
car, and HMG ap / inc against armoredcar by volume. Nothing in the AI reads plate values directly.

## 4. Bullet classes

Full table: E:\arsenal-tmp\wave13\smallarms\bullets.tsv; per weapon: weapons.tsv (243 weapons).

| class       | stuff tags (what     | RobZ mm at 50 / 100 / 200 m  | base game     | real at 100 m         | tag     |
|             | scripts see)         |                              |               |                       |         |
| ----------- | -------------------- | ---------------------------- | ------------- | --------------------- | ------- |
| pistol, SMG | bullet small         | SMG 2 / 0 / 0, pistol 1.7 @50 | same          | not an AP threat      | [V]     |
| rifle, MG   | bullet stackable     | 8 / 6 / 2, 0 at 250          | 5 @50, 0 @100 | ball 3-6, AP 10-13    | [V] [I] |
|             | pierce               |                              |               |                       |         |
| MG 42 AP    | + ap (file name)     | 26@20, 13@100, 8 beyond 150  | -             | SmK 13                | [V] [I] |
| .50 ball    | bullet ... hmgun     | 9 / 7 / 5                    | 23@25, 5@100  | about 10-12           | [V] [I] |
| .50 AP      | + ap                 | 21 / 15 / 8                  | -             | 22 (0.875 in, 100 yd) | [V] [I] |
| DShK        | hmgun inc (+ ap)     | 16 / 11 / 6 (ap 19 / 13 / 7) | 22@50, 10@100 | B-32 about 22         | [V] [I] |
| AT rifle    | small zenite ptr (no | PTRD 43 / 40 / 25            | -             | 14.5 B-32: 40         | [V] [I] |
|             | bullet tag)          |                              |               |                       |         |

Sources for real figures (secondary, [I]): German AT weapons table on miniatures.de (7.92 SmK about 13 mm at
100 m, 0 deg); France 1940 table on littlewars.se (8 mm at 100 m, 30 deg); Wikipedia "M2 Browning" (.50 AP M2:
0.875 in at 100 yd, 0.75 in at 547 yd); Wikipedia "12.7x108mm" (B-32 20 mm at 500 m); Wikipedia "14.5x114mm"
(B-32 32 mm at 500 m). Ball figures are general literature, not a single source [I].

Points from the table:
- The rifle and MG class mixes ball and AP in one round; 8 mm close is between the two [I].
- The MG 42 AP table holds 8 mm at every range past 150 m (tables clamp at both ends) [V]: it goes through the
  8 mm sides of an Sd.Kfz. 251 at any range. Real SmK at 400 m and more is below that [I].
- The .50 AP is below the real figure at range (12 mm at 125 m against about 20 mm real) [I].
- Every DShK round carries tag inc, so scripts treat it as incendiary [V]; the real B-32 is API, so that fits [I].
- AT rifles carry zenite, not bullet, so car.inc treats them as 20 mm (40 in 100 burn, 50 in 100 body break) [V].
- boyes_mag.ammo and type97at_mag.ammo carry "bullet small" but the Boys and Type 97 load "ammo ptr" [I unused].

## 5. Raised armour

Method [V]: E:\arsenal-tmp\wave13\smallarms\armindex.js reads every unit of the 1.31.0 tree through the ARSENAL
armour simulator (def + macros + model volumes, the area-wins rule), the same for the base-game unit of the same
name, and for 1.30.10 through its paks. Rows: armindex.tsv (9522), armindex_1310.tsv (7721); raised rows:
raised.tsv (690, columns: unit, volume, part, mm 1.31.0, mm 1.30.10, mm base game, when, what each stops at 100 m).

### 5.1 Raised over the base game, by class and part (max side, mm)

| class       | part               | raised in        | rows | units | base | now     | real (I)     | passes (100 m)  |
| ----------- | ------------------ | ---------------- | ---- | ----- | ---- | ------- | ------------ | --------------- |
| tank_medium | track              | 1.31.0           | 228  | 114   | 6    | 20      | links 10-20+ | ATR only        |
| tank_heavy  | track              | 1.31.0           | 102  | 51    | 6    | 30      | links 15-30  | ATR only        |
| tank_light  | track              | 1.31.0           | 70   | 35    | 6    | 15      | links 8-15   | ATR only        |
| btr         | track              | 1.31.0           | 12   | 6     | 6    | 20      | links 8-15   | ATR only        |
| tank_medium | body               | 1.30.10 or older | 42   | 25    | 38   | 51      | per unit     | none            |
| btr         | body               | 1.31.0           | 23   | 19    | 9-10 | 12.7-16 | per unit     | AP at 12.7, ATR |
| btr         | inventory          | 1.31.0           | 21   | 21    | 2    | 3       | thin bins    | all             |
| car         | body               | 1.31.0           | 18   | 9     | 0    | 3       | 1-2 sheet    | all             |
| mg_tripods  | body               | 1.30.10 or older | 8    | 8     | 1    | 10      | 2-3 tube     | AP, .50 AP, ATR |
| cannon      | DShK stand body    | 1.30.10 or older | 2    | 2     | 1    | 10      | 2-3          | AP, .50 AP, ATR |
| btr         | engine/turret/door | 1.31.0           | 13   | 10    | 0-8  | 8-15    | per unit     | AP, ATR         |

"passes" is against the RobZ tables at 100 m (ATR = AT rifle, AP = MG 42 AP or DShK AP): rifle and MG ball 6,
MG 42 AP 13, .50 ball 7, .50 AP 15, DShK AP 13, PTRD 40 [V data]. A 3 mm car body or bin lets everything through.
Full summary by class, part and version: raised_summary.tsv.

### 5.2 Not raised but far over real (base-game values RobZ kept) [V index, I real]

| class  | part   | rows | median mm | rows >= 10 mm | real mm     | effect today                                    |
| ------ | ------ | ---- | --------- | ------------- | ----------- | ----------------------------------------------- |
| car    | body   | 255  | 8         | 102           | 1-2         | rifle passes only within 50 m                   |
| car    | engine | 58   | 10        | 48            | block: more | rifle and MG ball never pass                    |
| car    | cabin  | 68   | 5 (area)  | 0             | 1           | rifle passes within 125 m                       |
| car    | wheel  | 292  | 5 (area)  | 0             | tyre        | passes within 125 m; breaks after about 2 hits  |
| cannon | wheel  | 288  | 14        | 288           | 3-5 disc    | stops every bullet                              |
| cannon | shield | 181  | 4         | 21            | per gun     | Pak 40: real 2 x 4 mm spaced, RobZ 4 (too thin) |

### 5.3 Lowered toward real in 1.31.0 (the Godny port) [V index]

Many armoured cars and half-tracks were brought down to real plates in 1.31.0: Sd.Kfz. 251 sides 8 and front 14.5
(base game 15 all round), M3 half-track sides 6.35 (1.30.10: 15), BA-11 13. These need no raise and are the model
for the rest [I real figures: Jentz, Panzer Tracts, for the 251; US data for the M3].

### 5.4 Pilot units today [V index]

| unit          | volume  | 1.31.0 mm            | base game | real (I)                 |
| ------------- | ------- | -------------------- | --------- | ------------------------ |
| Opel Blitz    | body    | 8                    | 8         | 1-2 sheet, frame         |
| Opel Blitz    | engine  | 10                   | 10        | block, radiator in front |
| Opel Blitz    | cabin   | 5 (area wins over 1) | 5         | 1                        |
| Opel Blitz    | wheels  | 5 (area)             | 5         | tyres                    |
| Sd.Kfz. 251/1 | body1-4 | 8 sides, 14.5 front  | 15        | 8 sides, 14.5 front      |
| Sd.Kfz. 251/1 | engine  | 10                   | -         | 8-14.5 cover             |
| Pak 40        | shield  | 4                    | -         | 2 x 4 spaced             |

## 6. Design options (data and script only)

### Option A: script gate only
Keep every plate. In car.inc and moto.inc a bullet branch goes first; the old lines move under its else, unchanged
for shells. Small. It removes the shell-like roll but leaves soft plates unreal, so rifles pass a truck body only
within 50 m and never reach an engine.

### Option B: real plates, a bullet branch, a calibre gate on wear (recommended)
Soft parts to real-near values; scripts give bullets their own small, part-based effects; wear from rifle calibre
switched off where a riddled part would wrongly lose the vehicle. Shells untouched by construction.

### Option C: real plates only
Lower every soft plate and change no script. Each rifle pass on an engine then gives the 30 in 100 kill-and-burn,
each worn body loses the truck after a few hits: a rifle squad would destroy trucks in seconds. Not advised.

### 6.1 Option B in detail

Per part (soft vehicles, car class):

| part       | plate                       | bullet effect                                | why (I)                   |
| ---------- | --------------------------- | -------------------------------------------- | ------------------------- |
| body       | 4 mm (above threshold 3)    | passes; no wear below calibre 12 (area gate) | holes do not stop a truck |
| engine     | 6 mm (block stand-in)       | passes within 100 m; 5 in 100 stop per pass; | radiator, ignition        |
|            |                             | wear stops it after 8-13 hits; inc 10 in 100 |                           |
|            |                             | fire                                         |                           |
| fuel tank  | as is (1 mm)                | worn through: inc keeps the old roll; ball   | ball seldom lights petrol |
|            |                             | and AP 1 in 5 of it                          |                           |
| cabin      | area 5 to 1.5 (global step) | passes; the crew is hit by the bullet itself | thin sheet                |
|            |                             | (seat bones)                                 |                           |
| wheels     | area 5 to 2 (global step)   | wear breaks the wheel (repairable)           | tyres go flat             |
| MG tripods | body 10 to 3                | the gun is hit at close range, not the man   | tube steel                |
|            |                             | behind it                                    |                           |

Armoured cars and half-tracks: plates already near real (1.31.0). Keep the class bullet rows. Gate the AI-only 10 in
100 crew loss on a worn-through body (general_scripts_defines.inc) to rounds without the bullet tag. Raise the MG 42
AP clamp question to the owner (section 9).

Guns with a shield: shield to the real value per gun (Pak 40: 8 for the spaced pair). cannon.inc needs no bullet
branch: the bullet that passes the shield flies on and hits the crew by itself [V engine, T in game].

Telling classes apart, tags only [V tags]: bullet (all small arms), small (pistol, SMG, StG, carbine), ap (MG AP,
.50 AP, DShK AP), hmgun (12.7-13.2), inc (.50 inc, every DShK). AT rifles are zenite, never bullet. Weapon calibre
(7.92 / 12 / 14) feeds the area gate.

What must not change for shells:
- every new script line sits inside `{if stuff "bullet" ...}`; the old lines stand after its else, unchanged;
- no shell carries the word bullet as a tag [V: grep of set/stuff/shell, gun, bombing, missile, reactive, grenade,
  special found none; 20 mm uses bullet20, a different word];
- the calibre gate is 12: every shell and 20 mm round is above it [V calibres];
- alert robz_smallarms_shell_tag fires if a round with both tags ever takes the bullet branch.

AI: no change to target choice; riflemen still fire at trucks (ammo.set). With B they stop a truck by its engine at
short range, and HMGs and AT rifles stay the real threat [I]. Balance: trucks live longer under long-range rifle
fire, die faster to MG fire close in; open guns lose crew to rifle fire only close in (Pak 40) [I, T].
Multiplayer: every player needs the same files (as for any data change); the script rolls use the synced game
random as the existing rolls do [I]; no flag is added (ialint FLAG_TABLE stays 120 of 128) [V].

### 6.2 Alerts (robz-script-alerts.md rules: one test at most, never a flag)

| name                                 | where                                     | cost     | fires when             |
| ------------------------------------ | ----------------------------------------- | -------- | ---------------------- |
| robz_smallarms_shell_tag             | car.inc car on pierce (BUILT on the copy) | one test | a round with bullet    |
|                                      |                                           |          | and shell tags took    |
|                                      |                                           |          | the bullet branch      |
| robz_smallarms_threshold_above_plate | static check before release               | none     | a volume is thinner    |
|                                      |                                           |          | than or equal to its   |
|                                      |                                           |          | area pierce threshold  |
|                                      |                                           |          | (first hit breaks it)  |
| robz_smallarms_zenite_bullet         | static check                              | none     | an ammo file carries   |
|                                      |                                           |          | both bullet and zenite |
| robz_smallarms_inc_untagged          | static check                              | none     | a weapon has           |
|                                      |                                           |          | {parameters "inc"} but |
|                                      |                                           |          | its ammo lacks tag inc |

### 6.3 Test plan [T, for a later game session; nothing here asks for a run now]

| #   | set-up                                                 | look for                                              |
| --- | ------------------------------------------------------ | ----------------------------------------------------- |
| 1   | Opel Blitz, rifle squad at 30, 80, 150 m               | hits until the engine stops; truck never lost by body |
|     |                                                        | wear                                                  |
| 2   | Opel Blitz, MG 42 with AP at 100 m                     | engine stop, no instant burn; fuel fire rare          |
| 3   | Opel Blitz, .50 inc at 100 m                           | fire in about 1 of 10 engine passes                   |
| 4   | Pak 40 crew, rifle squad at 30 and 80 m                | shield passes at 30 m only; crew hits behind it       |
| 5   | Sd.Kfz. 251, AI-owned, rifle fire on the sides at 30 m | no crew loss from break_armor; bullet row rolls stay  |
| 6   | any shell on the same units                            | same results as 1.31.0 (shell branch unchanged)       |
| 7   | after each run                                         | game.log: no ROBZ-ALERT robz_smallarms_*; no script   |
|     |                                                        | errors                                                |
| 8   | two-player match with the change                       | no out-of-sync                                        |

### 6.4 Sizes

| option | files                                                                         | size                       |
| ------ | ----------------------------------------------------------------------------- | -------------------------- |
| A      | car.inc, moto.inc                                                             | about 40 lines, half a day |
| B      | car.inc, moto.inc, general_scripts_defines.inc, car.ext (body gate, cabin and | 2-3 days, one game session |
|        | wheel areas), per-unit body and engine for 72 cars, shields for 141 guns by   |                            |
|        | preset or per gun, 22 tripods                                                 |                            |
| C      | about 250 defs                                                                | 1-2 days, then A anyway    |

## 7. Pilot on a copy (option B)

Copy: E:\arsenal-tmp\wave13\smallarms\copy\ (resource\set\interaction_entity\ whole, car.ext, blitz3_6.def,
pak40.def, sdkfz251_1.def and _body.inc; originals kept in copy\orig\). Patch: pilot-patch.js. It reads and writes
latin1, keeps CRLF, needs each anchor exactly once, adds ASCII only without apostrophes, puts the dated comment
`; 2026-11-30 owner: "needs to be realistically handled"` on every addition, skips edits already in, and refuses the
mod folder without --live (tested: refused, exit 2). It was not run with --live.

| edit                  | file                             | what                                                     |
| --------------------- | -------------------------------- | -------------------------------------------------------- |
| car_pierce_open/close | car.inc car on pierce            | bullet branch first: engine 5 in 100 stop, inc 10 in 100 |
|                       |                                  | fire; old lines under else                               |
| car_fuel              | car.inc car on break_armor       | worn fuel tank: inc and non-bullets as before, ball and  |
|                       |                                  | AP 1 in 5                                                |
| car_body_calibre      | car.ext armor_car body area      | {calibre 12} in the pierce threshold                     |
| tank_break_open/close | tank/general_scripts_defines.inc | AI-only crew loss on a worn body: not for bullets        |
| blitz_plates          | blitz3_6.def                     | body 8 to 4, engine 10 to 6                              |
| pak40_shield          | pak40.def                        | armor_medium replaced by the same call with shield 8     |

The Sd.Kfz. 251 needed no plate change (already real); it takes the tank-family gate.

Results (chk\):

| check                                | before                                   | after                              |
| ------------------------------------ | ---------------------------------------- | ---------------------------------- |
| ialint (copy, --game, --exe mowas_2) | 28 findings, FLAG_TABLE 120/128          | 28 findings, the same, two line    |
|                                      |                                          | numbers moved; 120/128             |
| brace balance of the 5 changed files | -                                        | unchanged per file; no non-ASCII   |
|                                      |                                          | byte added                         |
| plates (armindex with overlay)       | Blitz body 8, engine 10; Pak 40 shield 4 | Blitz body 4, engine 6; Pak 40     |
|                                      |                                          | shield 8; 251 unchanged            |
| Blitz body area (armordata, overlay) | calibre 0                                | calibre 12; engine area unchanged  |
| dmgcheck --overlay (3 units)         | 7 rows (base-game faults)                | 8 rows: + RIFLE_ENGINE_KILL on the |
|                                      |                                          | Blitz engine (6 mm)                |

The new dmgcheck row is expected: dmgcheck reads car.inc from the mod, not the copy (its overlay covers .def files
only); the patched car.inc sends bullets past the 30 in 100 roll [I by reading the patched script].

Wear numbers for the Blitz (formula of 2.1, flat hit, one spot or whole_wound) [I]:

| part          | before: rifle at 50 / 100 m                           | after: rifle at 50 / 100 m                   |
| ------------- | ----------------------------------------------------- | -------------------------------------------- |
| body          | no pass past 50 m; lost after 8 / 13 hits on one spot | passes to 150 m; no wear (calibre gate)      |
| engine        | never passes; stops after 11 / 17 hits                | passes to 100 m; stops after 8 / 13 hits, or |
|               |                                                       | 5 in 100 per pass                            |
| .50 ball body | wear 0.12 per hit at 100 m                            | wear 0.25 per hit at 100 m (4 hits on one    |
|               |                                                       | spot)                                        |

## 8. Open points

[I] needs a check, [T] needs a game run.

| #   | point                                                                                           | tag     |
| --- | ----------------------------------------------------------------------------------------------- | ------- |
| 1   | stuff conditions work in break_armor (same command as pierce); if not, the tank gate is a no-op | [I] [T] |
| 2   | area thickness wins over a volume thickness (cabin 1 in the Blitz reads as 5)                   | [I] [T] |
| 3   | table distances are metres as written (RobZ range scale not applied to bullets)                 | [I]     |
| 4   | a bullet that passes a shield or cabin hits the crew behind it                                  | [T]     |
| 5   | a plate at or under its threshold value breaks on the first hit (bedford body1 3 mm, thr 3)     | [I] [T] |
| 6   | real ball and AP figures; real shield and track link figures                                    | [I]     |
| 7   | boyes_mag / type97at_mag unused                                                                 | [I]     |
| 8   | rolls in scripts stay in sync in multiplayer                                                    | [I] [T] |
| 9   | hidden passengers (passenger_invisible) not hittable                                            | [I]     |
| 10  | all wear counts and chances in 6.1 and 7                                                        | [T]     |

## 9. Questions for the owner

| #   | question     | choices                                                                                  | pick |
| --- | ------------ | ---------------------------------------------------------------------------------------- | ---- |
| 1   | Which        | a: A script gate only; b: B real plates + bullet branch + calibre gate; c: C plates only | b    |
|     | option?      |                                                                                          |      |
| 2   | Body wear    | a: none (calibre 12 gate); b: keep wear, make body break not lose the truck              | a    |
|     | from rifle   |                                                                                          |      |
|     | calibre on   |                                                                                          |      |
|     | trucks       |                                                                                          |      |
| 3   | Engine stop  | a: 5 in 100; b: 10 in 100; c: wear only                                                  | a    |
|     | chance per   |                                                                                          |      |
|     | bullet pass  |                                                                                          |      |
| 4   | MG 42 AP     | a: let it fall to 4 at 400 m; b: keep                                                    | a    |
|     | holds 8 mm   |                                                                                          |      |
|     | at every     |                                                                                          |      |
|     | range past   |                                                                                          |      |
|     | 150 m        |                                                                                          |      |
| 5   | Tracks 6 to  | a: keep (near real link steel); b: back to 6                                             | a    |
|     | 15/20/30 in  |                                                                                          |      |
|     | 1.31.0       |                                                                                          |      |
| 6   | MG tripod    | a: 3 mm; b: keep                                                                         | a    |
|     | and DShK     |                                                                                          |      |
|     | stand bodies |                                                                                          |      |
|     | 10 mm        |                                                                                          |      |
| 7   | Gun shields  | a: real value per gun; b: one value per preset                                           | a    |
| 8   | Set 56       | a: redo with option B; b: keep                                                           | a    |
|     | values that  |                                                                                          |      |
|     | followed the |                                                                                          |      |
|     | raised       |                                                                                          |      |
|     | plates       |                                                                                          |      |
|     | (GAZ-AA      |                                                                                          |      |
|     | pedestal 8,  |                                                                                          |      |
|     | 251/16 flame |                                                                                          |      |
|     | shields 15)  |                                                                                          |      |

## 10. Files

| file (E:\arsenal-tmp\wave13\smallarms\)      | what                                                                 |
| -------------------------------------------- | -------------------------------------------------------------------- |
| armindex.js, armindex.tsv, armindex_1310.tsv | plate per unit and volume: 1.31.0, 1.30.10, base game                |
| raised.js, raised.tsv, raised_summary.tsv    | raised rows and summary by class, part, version                      |
| wpnindex.js, weapons.tsv, vanpen.js          | weapon tables of the mod; base-game tables                           |
| bullets.tsv, handlers.tsv, tankrows.tsv      | bullet classes; script branches; tank class bullet rows              |
| pilot-patch.js, copy\, copy\orig\            | the pilot patch and the patched copy                                 |
| chk\                                         | ialint and dmgcheck before and after, plates before and after, patch |
|                                              | log                                                                  |

Not run in the game.

## 11. Built 2026-11-30: the bullet branch and the small-arms tables (wave 15, part smallarms-scripts)

Owner answers, 2026-11-30, word for word: "59.1 b" (option B), "59.3 b" (engine stop 10 in 100 per bullet pass),
"59.4 a, also do all small arms bullet penetrations", "59.5 leave it dynamic now, add to notes" (tracks: nothing
changed), "59.2 plan a new wear system on top of the rng" (section 12, plan only). This part wrote the scripts and
the bullet tables only; plate values, armour presets and areas (the calibre gate itself) and unit defs are another
job's. Records: E:\arsenal-tmp\wave15\smallarms-scripts\scripts.records.md. Not run in the game [T].

### 11.1 What the player sees [I, T]

- A truck or car hit by small arms through its engine stops in about 1 pass of 10 (repairable, smoke, no fire),
  instead of 3 in 10 with the truck lost to fire. Incendiary belts (.50 inc, every DShK belt) also light it in about
  1 pass of 10. Shells, 20 mm and AT rifles behave as before.
- A worn-through fuel tank: incendiary bullets and every non-bullet round keep the old roll (1 in 2 fire); ball and
  AP bullets set it alight about 1 time in 10.
- A motorcycle hit through the engine by a bullet now stops 1 time in 10 (fire 1 in 10 for incendiary); before,
  a bullet pass did nothing by script.
- Small arms go through less steel at range: the tables now follow real figures on the mod table scale (11.3).

### 11.2 Changed handlers [V files]

| file, handler             | lines  | bullets now                                   | was                             |
| ------------------------- | ------ | --------------------------------------------- | ------------------------------- |
| car.inc car {on pierce}   | 41-81  | `{if stuff "bullet"` first: engine pass 0.1   | 0.3 engine kill + _burn for any |
|                           |        | engine break; tag inc 0.1 _burn; old lines    | round on an engine pass         |
|                           |        | after the else, unchanged                     |                                 |
| car.inc car {break_armor} | 87-101 | bullet: inc keeps pierce_fuel, others 0.2 of  | pierce_fuel (0.5 fire) for any  |
| fuel                      |        | it; non-bullets as before                     | round                           |
| moto.inc moto {on pierce} | 59-69  | bullet first: engine 0.1 break, inc 0.1 _burn | nothing for bullets             |
| cannon.inc                | -      | unchanged: the bullet that passes a shield    | -                               |
|                           |        | flies on and hits the crew (6.1)              |                                 |

Chances and their basis: engine stop 0.1 = owner "59.3 b" (the pilot used 0.05); inc fire 0.1 and the fuel roll
0.2 x 0.5 = the 6.1 design and the pilot [I, T]. Every new line sits inside `{if stuff "bullet"`; no shell carries
that tag (4, 6.1) [V]. Alert: robz_smallarms_shell_tag in all three places (one test each; robz-script-alerts.md).
No flag name and no tag was added (ialint FLAG_TABLE 120 of 128 before and after) [V].
Tags of the audit left as they are, because the branch does not need them changed: AT rifles keep zenite (no bullet
tag, so they keep the shell-like lines; a 14.5 mm B-32 through an engine stopping it is not unreal [I]); every DShK
belt keeps inc (the B-32 API was the usual load [I]).

### 11.3 Bullet tables: the convention and the values

Convention used [V files, I reading]: the mod table scale of set/stuff/gun/.presets:88-90, "IRL range 10m - 500m -
1000m - 1500m - 2000m" on "MOW range 0m - 62.5m - 125m - 187.5m - 250m" (game = real / 8 past 10 m). BALANCE.md
4646-4648 and 4713-4716 describe the same scale for the gun tables (damage define, .presets:84-85, which puts the
same real points at game 20 / 100 / 170 / 215 / 250). It was already the scale of every HMG table: browning and dshk
sit on 0 / 62.5 / 125 / 187.5 / 250, and the .50 AP value 19 at 62.5 is the real 0.75 in at 547 yd (500 m). So:
pistol, SMG, carbine, 7.92 Kurz, rifle and MG ball, rifle AP and the HMGs on the 0 / 62.5 / ... placement; the AT
rifles keep their 20 / 100 / 170 / 215 / 250 placement. Not used: the small-arms RANGE line 45 + real / 6
(range_scale.rules.inc group canister, BALANCE.md:4242): it maps effective ranges, not penetration tables.
Rules kept: no table got longer (one got shorter: carbine 150 to 125), no weapon range changed, no Gates of Hell
figure copied, one table per round (PTRD = PTRS, rifle = MG ball, pistol = SMG ball). One value rose: Type 97 at
game 250 (real 2000 m) 5 to 9, the real figure about 9 mm [I].

Values are game m : mm. The new points are real 10 / 500 / 1000 / 1500 / 2000 m. All tagged [I].

| round (files)                          | before                       | after                                 |
| -------------------------------------- | ---------------------------- | ------------------------------------- |
| rifle and MG ball (rifle.pattern,      | 50:8 250:0                   | 0:6 62.5:3 125:1.5 187.5:0.5 250:0    |
| mgun.pattern)                          |                              |                                       |
| 7.92 SmK AP (mg42, Reibel ap blocks)   | 20:26 100:13 150:8           | 0:13.5 62.5:8 125:4 150:3.5           |
| pistol-calibre (pistol.pattern,        | 12.5:3 100:0 / 25:3 100:0    | 0:2.5 62.5:0.5 100:0                  |
| smg.pattern)                           |                              |                                       |
| .30 Carbine (m1, m1a1, m2, m3 carbine) | 30:4.5 150:0                 | 0:3 62.5:1 125:0                      |
| 7.92 Kurz (mkb42, mp43, sg44,          | 30:6 150:0                   | 0:4.5 62.5:1.5 125:0.5 150:0          |
| sg44_scope, vsg)                       |                              |                                       |
| .50 AP M2 (browning, browning_an_m2)   | 0:30, rest kept              | 0:23 62.5:19 125:12 187.5:8 250:6     |
| .50 API M8 (the inc blocks)            | 0:23, rest kept              | 0:21 62.5:16 125:10 187.5:6 250:5     |
| 12.7 B-32 (dshk ap block)              | 0:27, rest kept              | 0:23 62.5:17 125:11 187.5:7 250:6     |
| 13.2 Hotchkiss (hotchkiss_132)         | 0:24 50:20 100:16 150:13     | 0:21 62.5:17 125:11 187.5:6.5 225:0   |
|                                        | 200:4.5 225:0                |                                       |
| .55 Boys (at_rifle.pattern, boyes)     | 20:30 100:25 170:20 215:10   | 20:23.5 100:18.5 170:13 215:9 250:5   |
|                                        | 250:5                        |                                       |
| 14.5 B-32 / BS-41 (ptrd; ptrs)         | 45/40/35/20/10; 40/35/30/... | 20:40 100:31 170:22 215:15 250:10     |
| 7.92 x 94 PzB (pzb39)                  | 20:37 100:30 170:22 215:13   | 20:31 100:20 170:12 215:7 250:4       |
|                                        | 250:5                        |                                       |
| 20 mm Type 97 (type_97_antitank)       | 20:40 100:30 170:20 215:15   | 20:33 100:24.5 170:17.5 215:13 250:9  |
|                                        | 250:5                        |                                       |

Sources (all secondary, so every figure is [I]): .30 M2 ball 0.4 in mild steel at 100 yd and 0.3 in at 200 yd
(ar15.com post citing Army documents; armour taken as 0.55 of mild steel [I]); .30 M2 AP not less than 0.42 in at
100 yd (TM 43-0001-27, quoted on inetres.com); SmK 12-13 mm at 0-100 m (miniatures.de German AT weapons table);
.50 AP 0.875 in at 100 yd and 0.75 in at 547 yd (Wikipedia "M2 Browning", US acceptance standard); M8 API 16 mm at
500 m and 8 mm at 1200 m (secondary listing); 12.7 B-32 22 mm at 100 m (spec excerpt); 14.5 mm 40 mm at 100 m,
35 at 300 m (modernfirearms.net, BS-41), 30-32 at 500 m (Wikipedia "14.5x114mm"); Boys 23.2 / 20.9 / 18.8 mm at
100 / 300 / 500 yd (Wikipedia "Boys anti-tank rifle"); PzB 39 25 mm at 300 m (Wikipedia), 1.25 in FH at 100 yd
(lonesentry.com US datasheet); Type 97 30 mm at 250 m (Wikipedia, captured table), 20 at 700 m (ww2db), about 9 at
2000 m (Wikipedia table). Pistol, carbine and Kurz: general literature, no table found. Points between the sourced
distances follow the fall of velocity [I]. Per point: E:\arsenal-tmp\wave15\smallarms-scripts\tables.tsv.

Owner "59.4 a" chose the MG 42 AP table falling to 4 mm at 400 m. A point at table 400 would lengthen the AP table
(150), which the rules forbid; on the mod scale the real SmK reaches 4 mm at real 1000 m = game 125, and the table
now ends at 3.5 (game 150) instead of holding 8. Kept for the owner to confirm (11.5).

Left as they were, with the reason: .50 ball and DShK belt tables (no real figure found); the single projectileDamage
values (8, 30, 27: the table is read when it exists [I]); grenade, flare, shotgun and beam tables (not small-arms
bullets); type_97 fg block {0 0}.

### 11.4 What the new tables mean against the planned plates [I, T]

Rifle and MG ball now reach 6 mm only at point blank (game 0), 4.6 at game 30. A 6 mm engine (pilot Blitz) is
then passed by ball only point blank: the 10 in 100 engine stop comes from AP (13.5 close, 8 at game 62.5), HMGs and
pistols-at-cabins hardly at all. A 4 mm body is passed by ball to about game 40; a 1.5 mm cabin by every rifle to
game 140, by SMG to about game 30. The plate job should know this before setting engine values.

### 11.5 Held (outside this part, or for the owner)

| #   | item                                                                                        | owner of it     |
| --- | ------------------------------------------------------------------------------------------- | --------------- |
| 1   | AI-only crew loss on a worn body not for bullets (pilot tank_break_open / close)             | tank job        |
| 2   | calibre gate on car.ext body (and the moto areas: moto break_armor breaks on any wear)      | plate job       |
| 3   | plate values (Blitz, cabins, wheels, Pak 40 shield, tripods); check 11.4 first              | plate job       |
| 4   | MG34 family, BESA, ZB 53, MG 13 x2, MG 34 x2 load the AP belt but have no ap block: the AP  | owner / later   |
|     | belt flies on the ball table there. One block per file or one in mgun.pattern (DMG-01:      |                 |
|     | same-tag blocks merge, later keys win [I])                                                  |                 |
| 5   | one ball table per class, not per calibre (6.5 / 7.62 / 7.7 / 7.92; 9 mm / 7.62 Tokarev /   | owner           |
|     | .45): split only with sourced figures                                                       |                 |
| 6   | "4 at 400 m" (owner 59.4 a) against the scale: 4 at real 1000 m = game 125                  | owner           |
| 7   | DShK "ball" belt carries tag inc and a ball-like table: which round is it                   | owner           |
| 8   | hotchkiss_132 inherits the .50 ap and inc blocks (13x96 has no such tag: unused)            | later           |

### 11.6 Game tests that would prove it [T]

| #   | set-up                                              | look for                                              |
| --- | --------------------------------------------------- | ----------------------------------------------------- |
| 1   | Opel Blitz, MG 42 with AP belt at game 20 and 60    | engine stops in about 1 pass of 10, repairable, no    |
|     |                                                     | fire; truck stays selectable                          |
| 2   | Opel Blitz, Browning with inc belt at game 60       | fire in about 1 engine pass of 10                     |
| 3   | the same truck, one HE shell and one AT rifle round | the old lines: 30 in 100 kill plus fire (shell)       |
| 4   | fuel tank worn through by rifle fire, 20 trials     | about 2 fires in 20 (inc belt: about 10 in 20)        |
| 5   | BMW motorcycle, rifle squad at game 10              | engine stops now and then; no instant loss            |
| 6   | rifle at game 0 / 40 / 80 on a 4 mm test plate      | passes at 0 and 40, not at 80 (table check)           |
| 7   | every run                                           | game.log: no ROBZ-ALERT robz_smallarms_shell_tag, no  |
|     |                                                     | script error; two-player run: no out-of-sync          |

## 12. Plan: small-arms wear on soft vehicles, on top of the rolls (owner "59.2", PLAN ONLY, nothing built)

Owner, 2026-11-30, word for word: "59.2 plan a new wear system on top of the rng". Interim, the coordinator's
choice until this is built: the calibre gate of option B (rifle calibre adds no engine wear to truck bodies; the
plate job writes it in the armour areas). Data and script only, tags only (no flag name, no engine work).

### 12.1 What the player sees

Many bullet hits add up. A truck under steady MG fire first shows small signs (steam from the radiator, a fuel drip,
a damage report), then gets slower, then the engine quits; the cab crew get hit by the bullets themselves; tyres go
flat one by one (already engine wear on wheels). A few hits do nothing visible. Nothing here ever destroys the
vehicle by bullets alone, except a fuel fire, which stays a roll. Everything is repairable by a crew.

### 12.2 States and counters (run-time tags; none is a flag name)

| part     | tag ladder (each step a tag)              | effect when the step is reached                              |
| -------- | ----------------------------------------- | ------------------------------------------------------------ |
| radiator | sw_rad1, sw_rad2                          | 1: steam view; 2: overheating timer (60 s), then engine break |
|          |                                           | unless repaired                                              |
| engine   | sw_eng1 .. sw_eng3                        | 1: report; 2: movement_limit normal; 3: engine break          |
| fuel     | sw_fuel1, sw_fuel2                        | 1: drip view (the fuel_tank precedent); 2: leak: the next     |
|          |                                           | bullet pass rolls pierce_fuel at full odds                   |
| body     | sw_body1 .. sw_body4                      | cosmetic and report only (the calibre gate keeps the truck)  |
| cab      | sw_cab1, sw_cab2                          | 2: one crew seat roll per later pass (the 0.1 of the AI rule) |
| summary  | sw_any                                    | set with the first step: cheap test that skips repair work   |

A counter is a ladder: a pass adds the lowest missing step (`{if not tagged "x1" {tags add "x1"} else not tagged
"x2" ...}`), the same shape as the tank damage counter (tank/safeties/damage_counter.inc) [V file, I reuse].
{on repair} removes the ladder of the repaired part. Run-time tags cost no flag slot (robz-script-alerts.md 2.1).

### 12.3 Events that feed it, and how it meets the engine and the gate

- {on pierce} bullet branch (built, 11.2): after the 0.1 engine roll, the pass climbs the ladder of the volume it
  went through (engine, radiator, fuel, body, cabin). The roll stays: the ladder is a floor under the luck, so a
  long burst always ends the engine and a short one only sometimes.
- {on bullet_hit} without a pass: no step (a dent does nothing) [I choice].
- {on break_armor}: the engine own wear still breaks the part at 1.0 (eGameEntityArmor.cpp:216-244); the ladder then
  stops (sw_eng3 set by the break handler so both paths agree).
- Calibre gate: rifle calibre adds no plate wear on the gated areas, so on those parts the ladder is the only
  small-arms wear; 12.7 mm and up keep the engine wear as well, so they finish a part sooner. Passes still need the
  table to beat the plate (11.4): the ladder never counts a round that stopped in the plate.

### 12.4 Cost per hit

One `tagged` walk of at most 4 tests and one `tags add` per bullet pass on a soft vehicle; the sw_any test first on
repair. One timer per vehicle only while the radiator overheats. No per-frame work, no loop.

### 12.5 Edge cases

Repair of one part clears only its ladder; a vehicle that changes owner keeps its tags (state, not ownership); a
dead or exploded vehicle stops counting (test `able` as the fuel_tank block does); two events on one hit (pierce
and break_armor) count once (the break handler sets, does not add); the half-tracks and armoured cars in the tank
family keep their class rows and get no ladder; multiplayer: tags and the game random are synced as the existing
rolls [I, T].

### 12.6 Alerts it would need

robz_sw_ladder_gap (a step set without the one below: final else of the walk, free); robz_sw_step_after_break (a
step on an already broken part: one test); robz_sw_heat_dead (the overheating timer ends on a dead vehicle: one test
in the timer); robz_sw_repair_untracked (a repair with no sw_any: free branch).

### 12.7 Questions for the owner (pick first)

| #   | question                 | choices                                                                   | pick |
| --- | ------------------------ | ------------------------------------------------------------------------- | ---- |
| 1   | Steps to stop an engine  | a: 3 passes; b: 5 passes; c: by calibre (rifle 5, HMG 2)                  | c    |
| 2   | Radiator as its own part | a: yes, overheating timer 60 s; b: no, fold into engine                   | a    |
| 3   | Riddled body             | a: cosmetic and report only; b: lower top speed at step 4                 | a    |
| 4   | Crew in the cab          | a: bullets hit crew by themselves (seat bones); b: extra roll at step 2   | a    |
| 5   | Cars and motorcycles too | a: trucks, cars, motorcycles; b: trucks only first                        | b    |

## 13. Built 2026-12-31: bullets wreck less, stun more

Values and old values: BALANCE.md 0zzzk. Not run in the game [T].
- Cause of the many wrecks [V script, simulation]: three paths add up. The class rows break or wreck the hull per pierce; every 12.7 mm pierce added 1
  to the damage count (11 = knock-out); and a worn plate broke the hull. The engine keeps one wear value for boxes closer than 1.2 m, so a thin
  box inside the hull wore out and the next round there broke the hull with no roll.
- Wear is held with robz_pool_floor_hold, the define that the safety pool already uses.
- Simulated wrecks in 100 armoured cars (5 types, 20 runs each, side, 50 m) after 10 / 15 / 20 / 30 / 60 hits:
  .50 AP 13 / 61 / 92 / 100 / 100 (was 30 / 88 / 95 / 100 / 100); .50 ball 8 / 34 / 69 / 81 / 97 (was 9 / 46 / 72 / 85 / 98);
  DShK AP 17 / 66 / 92 / 100 / 100 (was 23 / 73 / 94 / 100 / 100).
- Light tanks (3 types): .50 AP 2 / 5 / 25 / 53 / 67 (was 5 / 15 / 33 / 62 / 67); DShK AP 3 / 7 / 18 / 52 / 67 (was 2 / 8 / 33 / 67 / 67).
- Not simulated with the final values: 15 mm rounds, other ranges and angles, medium and heavy tanks.

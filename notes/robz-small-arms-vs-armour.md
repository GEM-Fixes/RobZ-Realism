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

# RobZ Realism 1.31.0: plan for generated buy-card descriptions

Planning note, 2026-11-29. Nothing in the mod, the game or the tools was changed. Nothing was run in the game. Mod =
`E:\RobZ Realism\robz realism mod 1.31.0` (below `<mod>`). Game = `F:\SteamLibrary\...\Men of War Assault Squad 2`.
Engine source = `C:\dev\as64\src` (the AS64 build; the original mowas_2.exe was not read, see 2.6). Scratch with the
scripts and measurements: `E:\arsenal-tmp\wave5\carddesc\` (cards.json, keys.json, meas.js, ex*.txt, examples-utf8.txt
with the German and Russian samples in real letters).

Tags: [V] read in data or engine code (path:line), [I] inferred, [T] needs a game run.

The owner's request (2026-11-29): every unit card in the multiplayer buy menu gets a description that lists what the
unit really brings - weapons, effective skill, number of men, AT, smoke, special skills, trench shovels, sandbag kits
and so on - in a localized way, generated from the data so it stays true after every balance pass.

---------------------------------------------------------------------------------------------------------------------

## 1. What the player sees today

### 1.1 Where the texts show
- buy card (always) -- what it shows: picture, name, price (MP/SP), CP, time, badge; text key: `desc/squad/<card>` or
    `desc/entity/<model>`; source: eUnitSpawnButton.cpp:150-230 [V]
- buy card, locked + hover -- what it shows: rank needed ("Level: N"); text key: `mp/scene/hint_level`; source:
    eUnitSpawnButton.cpp:194-205 [V]
- "i" button on hover -- what it shows: shown only when an info text exists (see 2.1); text key: `info/squad/..` /
    `info/entity/..`; source: eUnitSpawnButton.cpp:233-248 [V]
- info window (click "i" or right-click the card) -- what it shows: squad: title + one text; vehicle: picture, tech
    panel, description; text key: see 2.1; source: eUnitInfoDialog.cpp:100-130 [V]

There is no hover tooltip with a description: the only place for a description is the info window [V].

### 1.2 What the cards say now (real data)
- `riflemans(usa)` -- name text (`desc/...`): "Rifle Squad"; info text today, file: "The Rifle Squad has 12 men with 8
    M1 Garands, a B.A.R, an M1 Garand with M7 Grenade launcher, a Thompson and a Bazooka. The squad leader is skill 4,
    the rest skill 3." `localization/info/mod/squad/usa/squad1.inc:8`; problem: the Bazooka is a 37.5% chance
    (`set/breed/mp/usa/usa_rifle_at.set`: `{item "weapon bazooka" 0.25 1 filled}`) [V]; the 1942 card of the same name
    has other men (2.5)
- `engineers(usa)` -- name text (`desc/...`): "Combat engineer squad"; info text today, file: "...12 men with 7 M1
    Garands, 2 M1 Garands with M7 Grenade launcher, a Bazooka, a flamethrower, mines, trench tools and anti-tank
    hedgehogs..." `info/mod/squad/usa/squad1.inc:15`; problem: data has 11 Garands; mine and satchel counts missing [V]
- `mgs2(ger)` -- name text (`desc/...`): "Grenadier MG42 team"; info text today, file: "An MG 42 fire team of 2 with
    sandbags and weapon skill 4." `info/mod/squad/ger/squad2.inc:24`; problem: good, short; no ammo, no pistol
- `smgs(rus)` -- name text (`desc/...`): "SMG Squad"; info text today, file: vanilla text, `info/vanilla/squad.inc:98`:
    a general role text of about 330 characters, no numbers, says "rifles and submachine guns"; problem: the squad has
    only SMGs (10 men, PPSh-41 and PPS-43) [V]
- `pz4h` -- name text (`desc/...`): "Pz IV Ausf. H"; info text today, file: "The Panzer IV Ausf. H has 80mm armor, side
    screens against high-explosive rounds and a long-barrelled KwK 40 L/48 gun. It fights enemy medium tanks well."
    `info/mod/entity/ger/v4.inc:22`; problem: ammo load (39 AP, 40 HE, 2 APCR, 5 HEAT) and the 4 rider seats not told
- `pak38` -- name text (`desc/...`): "50mm PaK 38"; info text today, file: vanilla history text
    `info/vanilla/entity.inc:258` (about 430 characters), class label `info/special/pak38` = "medium AT gun"; problem:
    no ammo, no crew skill

### 1.3 What is missing
- 1321 live buy cards (9 sides). 689 have an info text, 632 have none [V measured, scratch count2.js]: 164 infantry
  cards and 292 vehicle-group cards (no "i" button at all), 176 vehicle cards (tech panel only).
- The texts that exist were typed by hand: counts drift with every balance pass (examples above), chance items are told
  as sure, and 326 card names have different men in different year files but one text (2.5).
- Nothing tells the player the tools a unit carries (shovels, sandbag kits, wire, hedgehogs, mine detectors) or what it
  can build with them, the smoke it has, or the real skill level.

---------------------------------------------------------------------------------------------------------------------

## 2. What the game allows [V unless tagged]

### 2.1 Where the text comes from
- card name loads an actor entity (a `.def` of that name: tanks, guns, cars) -- test:
    `AsActor(eEntityName(card->m_name).Load())`; window: 380 x 560: picture 320 x 192, speed + crew, then a description
    panel OR the engine's tech panel (armour, main gun penetration at 4 ranges, reload, MG list) with a Description /
    Specifications button; text key: `info/entity/<card {info} or card name>`; source: eUnitSpawnButton.cpp:233-246,
    eUnitInfoDialog.cpp:118-121, 133-348
- any other card (squads, heroes, vehicle groups) -- test: -; window: 380 x 240: title `desc/squad/<id>`, body
    `info/squad/<id>`; text key: `info/squad/<card {info} or card name>`; source: eUnitInfoDialog.cpp:123-126, 351-365
- The "i" button: squad card only when `info/squad/<id>` gives text (missing key = no button, lim LOC-11); actor card
  when the key gives text OR the engine has tech info (eUnitSpawnButton.cpp:233-248).
- A missing `info/entity` key on an actor card: the tech panel shows and the Description button is hidden
  (eUnitInfoDialog.cpp:30-31, 214, 348). The tech panel shows first unless the player chose Description before (a static
  `g_unitInfoMode`, eUnitInfoDialog.cpp:28, 348).
- A card `{info X}` redirects the key to X (146 RobZ cards have one [V cards.json]).
- The text of the tech panel is the engine's: speed, crew "taken (total)" (eUnitInfoCollect.cpp:208-235), armour
  front/side/rear/top of body and turret, main gun with penetration at 4 ranges and reload, MGs by slot
  (eUnitInfoCollect.cpp:311-343). The description must not repeat those.

### 2.2 Line breaks and wrapping
- The body is passed through `Text::WrapText(text, font, width, 0, justify=true, splitWords=true)`
  (eUnitInfoDialog.cpp:211, 362; gem/text/eTextDraw.cpp:373-470).
- `splitWords` first JOINS a line with the next unless the next line is empty or starts with a space or tab
  (eWrapLines::JoinParagraphs, eTextDraw.cpp:490-501). So a bare `\n` does NOT break the line. A hard break is `\n `
  (newline + one space): the RobZ weapon texts already use this form (`localization/README.md` "Text forms"). `\n\n`
  gives a blank line (costs one line).
- Long lines wrap at words to the panel width; wrapped parts are justified with `<x(+n)>` spacing; a line followed by a
  line that starts with a space is not justified (eTextDraw.cpp:415-417).
- Text that does not fit the panel height: no scroll bar is made [V]; whether the rest is clipped or drawn outside [T].

### 2.3 Sizes, fonts, line budget
- text width -- value: 380 px (both windows); source: eUnitInfoDialog.cpp:119, 124, 213, 362
- squad window body height -- value: 240 px; source: eUnitInfoDialog.cpp:124
- vehicle description panel -- value: 380 x 368 at y 202 (client 560 - picture 192); Description / Specifications button
    in the bottom right; source: eUnitInfoDialog.cpp:204-206, 342-348
- skin -- value: `main_menu_skin_small` = `main_menu_skin.inc` with `fs(15)`; source: eUnitInfoDialog.cpp:107; game
    `set/registry/main_menu_skin.reg` (gamelogic.pak)
- body font -- value: `f(arial_narrow)s(15)`, black `c(0 0 0)`; source: `main_menu_skin.inc` static_text style [V data];
    that skin part 2 is this style [I]
- arial_narrow_15 -- value: line height 20 px, 553 glyphs, mean a-z advance 6.6 px; source: `interface.pak:
    interface/font/arial_narrow_15.fnt` read with scratch fnt.js [V]
- chars per line -- value: about 57 English lower case; measured lines up to 60 chars fit 380 px; source: scratch
    meas.js [V metrics, no kerning]
- **budget, squad window** -- value: **11 lines** (240 / 20 = 12, one kept spare for line spacing); source: [I][T]
- **budget, vehicle description** -- value: **15 lines** (368 / 20 = 18, minus the button row and the 10 px past the
    client); source: [I][T]

### 2.4 Tags, colours, symbols
- Colour `<c(RRGGBB)>`, `</c>`, size `<s(n)>`, font `<f(name)>`, position `<x(n)>` work in .lng texts (modweb
  localization/format; vanilla `mp/unit_info/*` rows use `<x(175)>` columns in `#dlg_mp.lng`) [V data].
- The background of this window is light and the body text black (skin `c(0 0 0)`, vanilla `armor_angle_desc` uses `c(20
  20 20)`) [V data]: the RobZ weapon stat colours (bright green to red, `localization/STATS.md`) would be hard to read
  here [I][T]. Use at most one dark accent colour for labels, or none.
- `<b>`: arial_narrow has no bold file in the game (only `arial_narrow_15`, `_18`) [V pak list]: do not use [T].
- arial_narrow_15 and main_10 both hold: ASCII, Latin-1, Latin Extended-A (Polish, Czech, Hungarian, Turkish letters),
  Cyrillic incl. Ukrainian letters, and `x` sign, bullet, middle dot, en and em dash, ellipsis [V scratch fnt.js]. No
  CJK in arial_narrow (main_10 has 20902 CJK glyphs): Chinese or Japanese would need `<f(main)>` [V glyph count][T].
- Plan: ASCII only in generated text (`x`, `|`, `:`, `~`, `%`), as the RobZ text rules ask (`-` only, straight quotes).

### 2.5 Keys, languages, fallback
- AS2 has ONE text set: every `.lng` under the text root loads, no language select (lim LOC-17). A translation is a
  second mod with the same keys, loaded later, whose files replace the earlier ones WHOLE (LOC-01). There is no per-key
  fallback to another language: a key the translation lacks shows raw (names) or hides the "i" button (info).
- RobZ ships English only: one text folder `<mod>/localization/` (no other language anywhere) and it replaces the game's
  `desc.lng` and `info.lng` whole, so even a Russian game install shows RobZ in English [V folder listing, LOC-01].
- So "localized" here means: the generator builds the texts for any language from a template + a per-language glossary,
  and writes a complete text tree per language (English into RobZ; other languages into a translation mod).
- Keys are per card NAME, but the game loads one year file per preset: 574 card names sit in 2+ year files and 326 of
  them have different men or vehicles there, e.g. `riflemans(usa)` = 12 men with shovels and a Bazooka chance in
  `units/usa/squads_43-45.set:10`, and 12 men without shovels or AT in `units/usa/squads_42.set:11` [V scratch var.js].
  One text has to cover both (5.5 and C3).

### 2.6 mowas_2 against AS64
- Read: the AS64 source only. The buy panel and info window code is the 3.262 game's rebuilt; the same layout in
  mowas_2.exe is [I].
- ASCII English text is safe on both. Non-ASCII letters: UTF-8 is [V] on AS64; on mowas_2 the string encoding is not
  sourced, test one line before a bulk translation [T] (skill mow-mod-text-ui encoding.md).
- No difference in keys or window sizes is known.

---------------------------------------------------------------------------------------------------------------------

## 3. The content list

Readers: BL = `tools/lngsplit/buylist.js` (cards, side, button, content, year copies), PB = `tools/pricecalc/mod.js`
readBreed (final macro-expanded perks, items with expected counts, vet table), PC = `tools/pricecalc/classify.js` (item
-> group: frag_grenade, at_grenade, smoke_grenade, ap_mine, at_mine, shovel, sandbag_kit, barbwire_kit, hedgehog_kit,
mine_detector, repair_kit, binocular, medkit, ...), SI = `tools/lngsplit/stuffinfo.js` (item -> its `desc/...` key,
calibre), SS = `tools/statsheet/units.js` (armour, main gun, speed, crew), LJ = `lngsplit join` (key -> text), NEW = to
write. Reliability: A = read directly, B = derived by a fixed rule, C = needs a rule file or is [I].

### 3.1 Shown by the card or the engine already: do NOT repeat
price (MP / SP), CP, cooldown time, rank needed, name, picture; for actor cards also speed, crew count, armour table,
main gun penetration and reload, MG names (2.1).

### 3.2 Infantry squad, team, single soldier, hero squad
- number of men -- where in the data: card content `mp/<side>/<breed>:N` (`set/multiplayer/units/**`, RobZ macros
    `_macros.inc`); reader: BL, PB readCards; rel.: A
- weapons with counts (rifle, SMG, MG, pistol, sniper, flamethrower, launcher) -- where in the data: breed
    `{inventory}`: `("rifle_garand")`, `{item "x" filled}` -> stuff folder `set/stuff/<rifle|smg|mgun|pistol|...>`;
    reader: PB items + PC weaponClassByDir; rel.: A
- chance items -- where in the data: `{item "x" centre spread}`: count = round(centre + uniform(-spread, spread)), never
    below 0; RobZ macros `give_chance_12/25/37/50`, `give_1_or_2` (`set/breed/breed_kit.inc:686-735`); reader: PB
    expectedCount; rel.: A
- effective skill -- where in the data: breed `("soldier_<main>_<level>" ...)` (`set/breed/breed_soldier.inc`: level 1-7
    sets health, stamina and the weapon skills) + start rank `("breed_vet" table(T) start(N))` whose rank adds
    `weapon_skill` +1/+1/+2/+2/+3 (`set/ability/veterancy.set`, table in `set/breed/mp/robz_vet.inc` header); reader: PB
    perks + vet; pricecalc "effective skill" column; rel.: A
- what skill does -- where in the data: `set/ability/<rifle|smg|mgun|...>.set`: `lvl_N` -> accuracy per stance (smg
    lvl_1 stand 0.70 .. lvl_4 stand 1.00, `set/ability/smg.set`); level also sets health 100%..400% (`breed_soldier.inc`
    header); reader: NEW (reads ability sets); rel.: A
- tough body -- where in the data: `body(hardy)`: +50% health (SS, Japan); reader: PB perks health vs level row; rel.: B
- AT means -- where in the data: AT grenades (PC at_grenade), launchers (`weapon bazooka`, `panzershreck`,
    `panzerfaust*`, `piatrocket`), AT rifles (`ptrd`, `boyes`, `pzb39`), AT mines, satchels / charges (PC bundle_charge,
    demolition_charge, cumulative_charge), rifle AT grenades; reader: PB + PC; rel.: A/C (launcher list in rules)
- smoke -- where in the data: smoke grenades (PC smoke_grenade: `grenade smoke`, `m15_smoke`, `n77_smoke`,
    `ccm34smoke`), smoke candles, rifle WP grenades; reader: PB + PC; rel.: A
- other grenades -- where in the data: frag, incendiary (molotov), bundle grenades (`m24x5`); reader: PB + PC; rel.: A
- tools, kits -- where in the data: `small_shovel` (844 breeds), `sandbag_kit` (322), `trench_spade` (42),
    `hedgehog_kit` (24), `mine_detector` (23), `barbwire_kit` (16), `binocular` (18), `repair_kit`, radio items,
    `tunnel_spade`, `tree` / `plant` [V item count]; reader: PB + PC; rel.: A
- what the kit builds -- where in the data: `interface/action/*.set`: `{item "<kit>"}` + `{button "<stem>"}` (or the
    file name when `{button}` is bare [I]); label `actionbar/<stem>`: scrape and trench_low = "Shallow foxhole",
    hedgehog (sandbag kit) = trench_deep "Deep foxhole", barricade = "Set breastwork", trench_bighole + barbwire
    (trench_spade) = "Big foxhole", "Long trench", barbwire_actual = "Set barbed wire", hedgehog_actual / _big =
    hedgehogs, tunnel = "Tunnel", tree_line = "Camouflaged Trees"; reader: NEW (action map); rel.: A/B
- special skills -- where in the data: perks: `perks_sniper` (stealth, telescope), `perks_officer`, medic heal,
    `sight(officer|sniper)`; actions with no item (`call_84_smoke`, `throw_smoke_mass`); reader: NEW (perk list in
    rules); rel.: C
- bandages -- where in the data: 5 each in nearly every breed (1188 lines); reader: PB; rel.: A, shown only when not
    standard
- year copies -- where in the data: the same card in other year files with other content; reader: BL `also`; rel.: A

### 3.3 Weapon team (MG, mortar, AT rifle), sniper, AT team
Same rows as 3.2; plus the MG's ammo (belts, drums: `ammo mg_mauser belt 600`), spare barrel (`barrel_case`), mortar
rounds by type. Reader PB; ammo class from SI + name token (`fg`, `ap`, `wp`, `smoke`) [B].

### 3.4 Towed gun, artillery piece (actor card: tech panel exists)
- class label -- where: `info/special/<model>` ("medium AT gun"); reader: LJ; rel.: A
- rounds by type and count -- where: entity `{extender "inventory" {box {item "bullet50 gerl apc" 5} ...}}`
    (`entity/-vehicle/cannon/pak38/pak38.def:55-58`); reader: NEW (def box reader on lib/sdlx); rel.: A
- round type -- where: ammo name text has the type in brackets: "50mm PzGr.39 (APC-HE)", "(HEAT)", "(HE)"; else the last
    tag word (`apc apcbc apcr heat heatc fg he smoke canister shrapnel`); reader: SI + rules token map; rel.: B
- crew and crew skill -- where: card `( mp/ger/vehicle_supporter:2 )`; perk `cannon` 1.0 (`vehicle_supporter`), `tank`
    1.0 / 1.1; reader: BL, PB; rel.: A
- kit -- where: `sandbag_kit2` in the gun's box; reader: NEW; rel.: A
- towable, pushable -- where: props `"wheeled"` (`pak38.def:4`); which tractors may tow it; reader: rules; rel.: C [T]
- penetration class -- where: already in the tech panel; for a vehicle-group card (no tech panel) take the main gun's
    first penetration value from the weapon text `desc/weapon/<gun>` stat block or SS; reader: SS; rel.: B

### 3.5 Vehicle, tank (actor card)
- rounds by type -- where: `pz4h.def:146-153`: 39 APCBC, 40 HE (`fg`), 2 APCR, 5 HEAT; reader: NEW def box reader; rel.:
    A
- MGs and their ammo -- where: Weaponry places `mgun`, `mgun1`, `mgun2` (`pz4h.def:157-184`), box `mg42 filled {user
    "mgun"}`, 1550 belt rounds; reader: NEW + SS; rel.: A
- riders / passengers -- where: `("seat_human" place(seatN) ...)` x4 (`pz4h.def:140-143`); reader: NEW; rel.: A
- side skirts -- where: `("shield" ...)` components (`pz4h.def:94`, components `shieldl*`); reader: rules; rel.: C
- smoke launcher, commander hatch -- where: actions `smoke_launcher`, `commander_hatch` named by the entity; reader:
    NEW; rel.: B
- tows -- where: tractor ability in the def / props; reader: rules; rel.: C [T]
- crew skill -- where: card crew breeds: `tankman` tank 1.0, `tankman2` tank 1.1 [V PB]; reader: PB; rel.: A
- armour in words -- where: the tech panel has the numbers; a vehicle-group card has none: one word from the front
    armour of the first vehicle (rules bands: light under 20 mm, medium under 60, heavy from 60); reader: SS + rules;
    rel.: B

### 3.6 Vehicle group, artillery battery, hero with vehicles (squad window, NO tech panel)
Per vehicle: name (`desc/entity/<model>`), count, main gun + its rounds, MGs, crew; then the soldiers as in 3.2. Example
`np_pak40_towed` = `sdkfz251_1_late` + `np_pak40`, each with 2 `vehicle_supporter` (`units/ger/vehicles_44.set:44`).

### 3.7 Aircraft and off-map call-ins
RobZ cards of this kind were not found by kind in the buy list (kinds are infantry, vehicle, vehicle_group only [V]).
Call-in items carried by soldiers (`mortar_flaergun`, radio, `call_84_smoke`) are shown under Special. A card that
spawns a call-in entity gets the vehicle row set. [I]

### 3.8 Supply, engineer, medic
Supply trucks and ammo boxes: the box contents of the entity (`ammo_box_ger_art` in `pak38_elite`), repair kits, fuel
cans (PC ammo_box, repair_kit, fuel). Engineers: 3.2 tool rows matter most. Medics: perk + `medkit` items.

---------------------------------------------------------------------------------------------------------------------

## 4. The format

### 4.1 Fixed order and labels (recommended layout B, "labelled lines")
Each line = `Label: values`, joined with `\n ` (2.2). Items as `Name xN` (count 1 not written), names from the item's
own text key, chance items as `Name 37%` (one carrier) or `Name ~N` (several carriers: the expected sum). Empty lines
are left out. `|` joins two short lines into one.

- 1 -- line: `Men N; infantry: Skill N Word[, leader N][, tough][ (rank N)]`; weapon team: yes; gun: yes; tank /
    vehicle: crew line; vehicle group / battery: crew line; per group
- 2 -- line: main arms by class: Rifles, SMGs, Assault rifles, MGs, Snipers, Flame, Arms (pistols and side arms);
    infantry: 1-2 lines; weapon team: 1; gun: crew arms; tank / vehicle: -; vehicle group / battery: per vehicle: main
    gun
- 3 -- line: `AT: ...` launchers, AT rifles, AT grenades, AT mines, charges; infantry: yes; weapon team: yes; gun: -;
    tank / vehicle: -; vehicle group / battery: yes
- 4 -- line: `Rounds: AP xN, APCR xN, HEAT xN, HE xN, Smoke xN, Canister xN`; infantry: -; weapon team: mortar; gun:
    yes; tank / vehicle: yes; vehicle group / battery: yes
- 5 -- line: `MGs: ...` with ammo (vehicles); `Grenades: ...` (men); infantry: yes; weapon team: yes; gun: -; tank /
    vehicle: yes; vehicle group / battery: yes
- 6 -- line: `Smoke: N`; infantry: yes; weapon team: yes; gun: in Rounds; tank / vehicle: smoke launcher; vehicle group
    / battery: yes
- 7 -- line: `Mines: ...`, `Tools: ...`, `Kits: ...`; infantry: yes; weapon team: yes; gun: kit; tank / vehicle: -;
    vehicle group / battery: yes
- 8 -- line: `Builds: ...` from the actions of the kits; infantry: yes; weapon team: yes; gun: -; tank / vehicle: -;
    vehicle group / battery: yes
- 9 -- line: `Riders: N` / `Tows: ...` / `Special: ...` (perks, radio, call-ins, side skirts); infantry: yes; weapon
    team: yes; gun: yes; tank / vehicle: yes; vehicle group / battery: yes
- 10 -- line: `1942: ...` year line (5.5); infantry: when needed; weapon team: |; gun: |
- 11 -- line: hand-written flavour (5.4), last, cut first; infantry: optional; weapon team: |; gun: | Line budget: squad
  window 11 lines in all, vehicle description 15 (2.3). The generator measures every line with the font's own advances
  and the WrapText rules; the flavour is shortened first, then lines 9, 8, 7 are merged.

### 4.2 Lengths measured (arial_narrow_15, 380 px, scratch meas.js) [V metrics][T in game]
| card, layout | lines written | lines after wrap | widest line |
|---|---|---|---|
| riflemans(usa), A sentence | 1 | 7 | one paragraph |
| riflemans(usa), B labelled | 9 | 9 | 333 px, 52 chars |
| riflemans(usa), C columns | 8 | 8 | 369 px, 61 chars |
| riflemans(usa), B, German glossary (machine-made) | 9 | 10 | 416 px, 64 chars |
| riflemans(usa), B, Russian glossary (machine-made) | 9 | 10 | 407 px, 63 chars |
| engineers(usa), B (the longest infantry seen) | 9 | 11 | 392 px |
| pz4h, B (vehicle panel) | 5 | 5 | 360 px |
German and Russian labels add about 1 wrapped line per card; the budget holds that.

### 4.3 Three layouts on the same card, `riflemans(usa)` (1943-45 file)
A - one sentence (wraps by itself, hard to scan, no line control):
```
12 men, skill 3 Regular (leader 4), with M1 Garand x10, Thompson M1A1 and M1918 B.A.R.; anti-tank: Bazooka M1A1 37%
(8 rockets) and M9A1 rifle grenade; Mk2 grenade x16, M2A1 Frag grenade x6, smoke ~4; Small shovel x12, Shovel and bags
x10; builds shallow and deep foxholes and breastworks. In 1942: 12 men, M1 Garand x10, B.A.R., no AT, no shovels.
```
B - labelled lines (RECOMMENDED: fixed order, scans fast, each line wraps on its own, no tags needed):
```
Men 12 | Skill 3 Regular, leader 4
Rifles: M1 Garand x10
Automatic: Thompson M1A1, M1918 B.A.R.
AT: Bazooka M1A1 37% (8 rockets), M9A1 rifle grenade
Grenades: Mk2 grenade x16, M2A1 Frag grenade x6
Smoke: ~4
Tools: Small shovel x12, Shovel and bags x10
Builds: foxhole (shallow, deep), breastwork
1942: Men 12, M1 Garand x10, B.A.R.; no AT, no tools
```
C - two columns with `<x(110)>` after the label (neat, but a wrapped value falls back to x 0 and breaks the column;
justify inserts `<x(+n)>`; longer German labels need another column x):
```
Men<x(110)>12, skill 3 Regular, leader 4
Rifles<x(110)>M1 Garand x10
AT<x(110)>Bazooka M1A1 37% (8 rockets), M9A1 rifle grenade
...
```
Recommendation: B. Optional accent: the labels in one dark colour (for example `<c(5a2a00)>Label:</c>`) only after a
game shot proves it reads on the light frame [T].

---------------------------------------------------------------------------------------------------------------------

## 5. Localization design

### 5.1 Template + glossary, no sentences per card
- The generator composes lines from LABELS and DATA NAMES. A label is a short word or phrase with an id (`l.men`,
  `l.skill`, `skill.3`, `ammo.apcr`, `build.trench_low` ...). Item, weapon, vehicle and round names come from the mod's
  own text keys (`desc/weapon/garand` = "M1 Garand", `desc/stuff/small_shovel` = "Small shovel", `desc/ammo/..`), the
  first line only (the RobZ weapon names carry a stat block after `<c(ffffff)>\n `: cut there) [V keys.json].
- So a translation needs: the glossary (one table) + the translated item names, which a translation mod has anyway
  (`tools/lng/lng.js extract / merge`). No per-card sentence is translated; the flavour (5.4) is the only free text.

### 5.2 Numbers and plurals
- No plural forms: counts go as `Name xN` and `Men 12`, never "12 men" or "2 rockets" in running words. Russian, Polish
  and Czech plurals (1 / 2-4 / 5+) are avoided that way. Where a number must sit in a phrase the glossary entry holds
  `%1%`.
- Percent, `~` (average) and `x` are the same in every language. Decimals are never shown (expected counts are rounded).

### 5.3 Glossary (about 85 labels; file `<repo>/carddesc/glossary.<lang>.tsv`)
- line labels -- ids: men, skill, leader, leaders, tough, rank, rifles, smgs, assault_rifles, automatic, mgs, snipers,
    flame, arms, at, at_grenades, rounds, grenades, rifle_frag, smoke, mines, tools, kits, builds, riders, tows, crew,
    crew_arms, special, medical, moves; count: 31
- skill words -- ids: skill.1 Militia, skill.2 Green, skill.3 Regular, skill.4 Trained, skill.5 Veteran, skill.6 Elite,
    skill.7 Elite+ (C4); count: 7
- round types -- ids: ap, apcbc, apcr, heat, he, smoke, canister, shrapnel, incendiary, wp; count: 10
- build actions (short forms; fallback `actionbar/<stem>`) -- ids: foxhole, foxhole.shallow, foxhole.deep, foxhole.big,
    long_trench, breastwork, wire, hedgehog, at_hedgehog, tunnel, trees; count: 11
- special -- ids: sniper_stealth, telescope, officer_sight, medic, radio, call_in, smoke_launcher, side_skirts,
    commander_hatch, tow_hook; count: 10
- words -- ids: about (~), chance, sure, none, no, and, year line `%1%:`, gunnery, on_hull, on_roof, aa, pushed,
    can_be_towed, unknown; count: 14
- armour words (vehicle groups) -- ids: light, medium, heavy; count: 3 Columns: `id`, `en`, `text` (this language),
  `max_px` (from the English width + 25%), `note` (where it shows). UTF-8, CRLF, one row per label. English is the
  source: `glossary.eng.tsv` ships with the tool as the default.

### 5.4 Hand-written flavour that survives regeneration
- New key family `info/flavour/squad/<card>` and `info/flavour/entity/<card>` in parts
  `localization/info/mod/flavour/<side>.inc` (lngsplit layout). The game never reads these keys; they are real text
  keys, so `lng.js extract / merge` carries them to translators like any other text.
- The generator writes `info/squad/<card>` / `info/entity/<card>` WHOLE = generated lines + `\n \n` + flavour. It never
  edits a flavour key. A hand edit of a generated key is detected (hash in the marker line, 6.3) and refused.
- First run (`adopt`): each of the 689 present info texts moves to its flavour key unchanged; texts that state facts the
  generator now writes ("has 12 men with ...", "skill 4") are listed for the owner (C2).

### 5.5 Year copies of one card
For a card name with different content in different year files (326 cards), the main lines describe the NEWEST year file
(the most played presets 43-45 [I]) and one line `1942: ...` lists what differs (men, main arms, AT, tools). More than
two variants, or a diff longer than one line: finding CD_YEAR_SPLIT (C3).

### 5.6 Languages, fallback, translators, checks
- Shipped today: English only (2.5). Other languages = translation mods built by the same tool: `build --lang <code>`.
- Missing label in a language: the English label is used and CD_LABEL_FALLBACK is reported; missing item name in the
  translation: the English name from RobZ (the translation mod must carry the whole file anyway, LOC-01).
- Who translates: the glossary only (about 85 short labels, under 1 hour per language) - a player of that language; the
  item names and flavour go through the existing `lng.js` round trip.
- How a translator checks: `carddesc check --lang <code> --sample 12` prints 12 cards (one per kind and side) rendered
  as the window would wrap them, with pixel widths and over-budget marks; then a game shot of 3 cards [T].
- Glyphs: arial_narrow has Latin, Latin Ext-A and Cyrillic (2.4); CD_GLYPH fails a label with a letter outside the font.
  Chinese / Japanese would need the whole text in `<f(main)>` (rule switch per language) [T].

---------------------------------------------------------------------------------------------------------------------

## 6. The generator

### 6.1 Tool `tools/carddesc` (node; plan only, not built)
```
node tools/carddesc/carddesc.js plan  <mod> --game G [--exe mowas_2|as64] [--rules f] [--lang eng] [--side s] [--card c]
node tools/carddesc/carddesc.js check <mod> --game G [--lang l] [--sample N]          exit 1 on an error finding
node tools/carddesc/carddesc.js apply <mod> --game G [--out <folder>] [--side s] [--undo tag]
node tools/carddesc/carddesc.js adopt <mod> --game G                                  first run: info -> flavour keys
node tools/carddesc/carddesc.js build <mod> --game G --lang <code> --glossary f --names <tr folder> --out <folder>
node tools/carddesc/carddesc.js glossary --lang <code> [--check f]                    list / check the labels
```
- Inputs: the mod (cards, breeds, entities, actions, texts), the game (vanilla stuff and text through the vfs), a rules
  file `tools/carddesc/rules/robz.rules.inc` (skill words, AT launcher list, perk list, round-token map, armour bands,
  line order and budgets, which items are "standard" and hidden), the glossary TSV, the font
  `interface/font/arial_narrow_15.fnt` read through `tools/lib/bmfont.js`.
- Reads: BL cards (with year copies), PB breeds and vet effects, PC item groups, SI text keys of items, SS / entity defs
  (box, weaponry, seats, props), `interface/action/*.set`, LJ texts (names, flavour, actionbar labels, info/special).
- Writes (apply): only `info/squad/<id>` and `info/entity/<id>` keys, each in the part lngsplit `expectedParts()` names
  (`localization/info/mod/squad/<side>/<button>.inc`, `hero/<side>.inc`, `vehicle_group/<side>.inc`,
  `entity/<side>/<button>.inc`); a key now in a vanilla part moves to the mod part's `; changed from vanilla` block
  (README rule 8). In place with an undo copy in `<mod>.arsenal-undo/carddesc-<date>/` (as pricecalc), or `--out`.
- Text form: UTF-8 no BOM, CRLF, one key per line, ASCII `;` comments, no trailing spaces (README rules 2, 4, 5).

### 6.2 Markers and idempotence
- Above each generated key, directly under the lngsplit context line: `; carddesc v1 <hash8> <date>` (hash = of the text
  written). lngsplit keeps a foreign comment line directly above its key on a re-split [V lngsplit header].
- Re-run: same data -> same text -> same hash -> no write (the date stays). A key whose text no longer matches its hash
  was edited by hand -> CD_HAND_EDIT, left alone unless `--force`.
- `plan` = dry run: per card old text, new text, wrapped line count, findings; a TSV and a summary per side.

### 6.3 Named findings (the owner's named alerts; listed in the tool README and in `notes/robz-script-alerts.md` style)
- CD_CARD_UNREAD -- level: error; what went wrong: a card's macro did not expand (unknown define, `%` left)
- CD_BREED_MISSING -- level: error; what went wrong: a card names a breed with no file; seen: `mp/ger/volksgren_at`,
    `volksgren_at2` in `volksgrenadier_sturm_platoon_hero(ger)` (`units/ger/vehicles_44.set:159`) [V no file]
- CD_ENTITY_MISSING -- level: error; what went wrong: a card names an entity with no `.def`
- CD_ITEM_UNGROUPED -- level: warn; what went wrong: an item no rule puts in a group (shown under Special by its name)
- CD_NAME_MISSING -- level: error; what went wrong: an item, weapon, round or vehicle without a text key (the raw key
    would show)
- CD_RAW_KEY -- level: error; what went wrong: generated text holds `desc/`, `info/`, `%` or `<c(` from a source name
- CD_LABEL_MISSING -- level: error; what went wrong: a glossary id the template uses has no row in English
- CD_LABEL_FALLBACK -- level: warn; what went wrong: a label missing in the target language: English used
- CD_OVER_BUDGET -- level: error; what went wrong: more wrapped lines than the window budget after all merging
- CD_FLAVOUR_CUT -- level: warn; what went wrong: the flavour was shortened to fit
- CD_GLYPH -- level: error; what went wrong: a letter the body font lacks (LOC-14)
- CD_TAG -- level: error; what went wrong: an unclosed tag or a stray `<` (LOC-07, LOC-08)
- CD_YEAR_SPLIT -- level: warn; what went wrong: 3+ content variants of one card, or a year diff over one line
- CD_INFO_SHARED -- level: warn; what went wrong: one `{info X}` key serves cards with different content
- CD_HAND_EDIT -- level: warn; what went wrong: a generated key was changed by hand since the last run; not overwritten
- CD_FLAVOUR_FACTS -- level: warn; what went wrong: a flavour text states a count or skill the data contradicts
- CD_CHANCE_KEY_WEAPON -- level: info; what went wrong: the only AT weapon of a card is a chance item (as
    `riflemans(usa)`)
- CD_ACTION_NO_LABEL -- level: warn; what went wrong: a kit's action has no glossary row and no `actionbar/<stem>` text
- CD_DUP_KEY -- level: error; what went wrong: the key is defined twice after the write (LOC-04)
- CD_ENC -- level: error; what went wrong: a part is not UTF-8 / not CRLF (LOC-05)

### 6.4 Test (tools/carddesc/test/run.sh, seeded defects)
A small fixture mod: 6 cards (squad with chance items, two year copies, AT team, gun, tank, vehicle group), 10 breeds, 2
defs, 4 actions, a split localization folder. Seeded: missing breed, item without a text key, a weapon name with a stat
block, an over-long card, a label missing in a second language, a hand-edited generated key, a stray `<` in a name, a
Cyrillic label with a letter outside a cut-down font. Checks: every code fires once; a second apply writes nothing;
lngsplit re-split keeps the markers; lnglayout and lnglint are clean on the result.

### 6.5 Where it plugs in
- MCP: new module `tools/mcp/tools/carddesc.js`, group `text`: `mow_card_desc` (read: one card's text + findings, or a
  side's summary) and `mow_card_desc_write` (preview unless `write: true`, folder in `ARSENAL_WRITE_ROOTS`).
- Skill: `mow-mod-text-ui` gets sub-file `card-descriptions.md` (router line in SKILL.md); `mow-robz` SKILL.md table
  gets one row pointing to it; `mow-mod-units` buy-menu-cards.md one pointer line. Then `node tools/mcp/catalog.js`.
- Order with the other tools: after a balance pass `pricecalc apply` -> `carddesc apply` -> `lnglayout` + `lnglint`.
  `cardrename` first when card names change (keys follow names). `lngsplit` must route `info/flavour/*` keys and not
  call them dead (small change in lngsplit `expectedParts` and `dead`, plus lnglayout through it).
- README of `<mod>/localization` "Text forms": info texts become "generated lines + flavour of 1-2 sentences"; the
  180/240 character rule moves to the flavour keys (C5).
- GUI page later: "Card texts" (Units & Balance).

---------------------------------------------------------------------------------------------------------------------

## 7. Size of the job

| item | count | source |
|---|---|---|
| live buy cards (distinct names) | 1321: infantry 454, vehicle group 405, vehicle 462 | scratch count2.js [V] |
| by side | ger 220, ger_ss 189, rus 168, eng 158, jap 151, usa 147, axis_minor 102, rus_guard 95, ger2 91 | [V] |
| distinct units behind them | 1026 soldier breeds, 603 entities | [V] |
| cards in 2+ year files / with different content | 574 / 326 | [V] |
| generated strings | 1321 info keys per language (+ about 85 glossary labels) | - |
| flavour keys at start | 689 (the present info texts) | [V] |
| languages shipped | 1 (English) | [V] |

Stages:
1. Tool, rules, English glossary, fixture test. No mod write. Needs: this plan approved, C1-C6 answered.
2. `usa` infantry (squad1, squad2, hero: 147 cards in all for usa): `plan` report, owner reads 20 cards, `apply`, game
   run: buy panel of 1943-45 and 1942, 5 info windows shot [T].
3. `usa` vehicles and vehicle groups; then `ger` (largest side), then the other 7 sides, one apply each.
4. After each balance pass: `carddesc apply` for all sides (seconds; only changed keys are written).
5. Optional: a translation mod for one language: glossary rows + `lng.js` table of names and flavour, `build --lang`,
   one test of non-ASCII on mowas_2 first [T].

---------------------------------------------------------------------------------------------------------------------

## 8. Worked examples (English, layout B, from the real data; translations marked machine-made)

Data read with `pricecalc/mod.js readBreed` (macros expanded; counts are expected values; scratch br2.js, br3.js) and
the entity defs. Skill = the breed's level for its main weapon class (`breed_soldier.inc` header table); all these
breeds start at rank 1, so no vet bonus. Bandages (5 each) are standard and not shown.

### 8.1 Rifle squad `riflemans(usa)`, cost 171 (`units/usa/squads_43-45.set:10`)
Data: squadleader x1 (Thompson, smg 4, Mk2 x2, smoke 1-2 + 50% M15, small shovel); rifle x7 (Garand, rifle 3, Mk2 x2,
M15 smoke 25%, sandbag kit, shovel); rifle_grenadier (Garand + M7: frag 1+5, AT 1, WP 35%); mgun (B.A.R.); mgun_asst
(Garand, B.A.R. ammo); rifle_at (Garand, Bazooka 37.5% with 7 + 1 WP rockets). 1942 file `squads_42.set:11`:
squadleader, rifle x10, mgun x1, no shovels, no AT.
```
Men 12 | Skill 3 Regular, leader 4
Rifles: M1 Garand x10
Automatic: Thompson M1A1, M1918 B.A.R.
AT: Bazooka M1A1 37% (8 rockets), M9A1 rifle grenade
Grenades: Mk2 grenade x16, M2A1 Frag grenade x6
Smoke: ~4
Tools: Small shovel x12, Shovel and bags x10
Builds: foxhole (shallow, deep), breastwork
1942: Men 12, M1 Garand x10, B.A.R.; no AT, no tools
```

### 8.2 SMG squad `smgs(rus)`, cost 120 (`units/rus/squads_43-45.set:10`)
Data: rus_squadleader2_43 (PPS-43, smg 4, F1 x2, RPG-40 x1, smoke x2); rus_smg2_43 x1 (PPS-43, smg 3, F1 1-2, molotov
25%, RPG-40 25%); rus_smg2 x8 (PPSh-41, same kit); every man a small shovel.
```
Men 10 | Skill 3 Regular, leader 4
SMGs: PPSh-41 x8, PPS-43 x2
AT: RPG-40 AT grenade ~3
Grenades: F1 grenade ~15, Incendiary Mixture ~2
Smoke: 2
Tools: Small shovel x10
Builds: foxhole (shallow)
```

### 8.3 Engineer squad `engineers(usa)`, cost 271 (`units/usa/squads_43-45.set:22`)
Data: leader (Garand, rifle 4, sandbag kits x2); grenadier x2 (Garand + M7, sandbag kits x2); engineer_at (Bazooka, 4 +
1 WP rockets); flamer (M2 Flamethrower); engineer x4 (satchel x2, AT mine x1, AP mine x4, trench shovel x2); engineer2
(AP mine x20, sandbag kits x2); engineer3 (AT mine x5, sandbag kits x2); engineer4 (mine detector, satchel x2, hedgehog
kit, barbed wire kit); all small shovels. 11 lines after wrap: no room for flavour (CD_FLAVOUR_CUT).
```
Men 12 | Skill 3 Regular, leader 4
Rifles: M1 Garand x11 | Flame: M2 Flamethrower
AT: Bazooka M1A1 (5 rockets), AT mine x9, Satchel charge x10
Mines: AP mine x36 | Mine Detector
Grenades: Mk2 grenade x16, M2A1 Frag grenade x12 | Smoke: 2
Rifle AT: M9A1 x3
Tools: Trench shovel x8, Shovel and bags x10, Small shovel x12
Kits: Barbed wire, Hedgehog
Builds: foxholes, long trench, breastwork, wire, hedgehog
```

### 8.4 AT team `bazookers(ger)`, cost 94 (`units/ger/squads_44.set:189`)
Data: ger_panzerschreck (RPzB 54, 7 rockets, P38, Hafthohlladung x1, rifle 5, rocket 5, health 200%);
ger_panzerschreckassist (Kar 98k, 3 rockets, M24 x2, Hafthohlladung x1, smoke x1).
```
Men 2 | Skill 5 Veteran
AT: RPzB 54 'Panzerschreck' (10 rockets)
AT grenades: Hafthohlladung AT grenade x2
Arms: Karabiner 98k, Walther P38
Grenades: M24 grenade x2 | Smoke: 1
Tools: Small shovel x2
Builds: foxhole (shallow)
```

### 8.5 MG team `mgs2(ger)`, cost 62 (`units/ger/squads_44.set:206`)
Data: ger_grenadier_mg (MG 42, 300 drum, P38, sandbag kit, MG barrel case, mgun 4); ger_grenadier_mg_asst (Kar 98k, 600
belt, sandbag kit).
```
Men 2 | Skill 4 Trained
MGs: MG 42 (900 rounds, MG barrel case)
Arms: Karabiner 98k, Walther P38
Tools: Small shovel x2, Shovel and bags x2
Builds: foxhole (shallow, deep), breastwork
```

### 8.6 Towed AT gun `pak38`, cost 180 (`units/ger/vehicles_44.set:40`; actor card: tech panel has armour, pen, reload)
Data: `pak38.def:55-59` box: 5 APC-HE, 5 HEAT, 5 HE, 5 APCR, sandbag kit; props "wheeled" (`:4`); crew vehicle_supporter
x2 (cannon 1.0, Kar 98k, small shovel); class `info/special/pak38` = "medium AT gun".
```
Medium AT gun | Crew 2, gunnery 100%
Rounds: AP x5, APCR x5, HEAT x5, HE x5
Crew arms: Karabiner 98k x2
Kit: Shovel and bags (gun pit)
Moves: pushed by its crew, can be towed            <- [T] which tractors
+ flavour (the vanilla history text, kept as flavour)
```

### 8.7 Tank `pz4h`, cost 550 (`units/vehicles_x.set:43`)
Data: `pz4h.def:146-153` box: 39 APCBC, 40 HE, 2 APCR, 5 HEAT, MG 42 for the roof mount, 1550 belt rounds; `:157-184` MG
34 (optic) in `mgun1` and `mgun2`; `:140-143` 4 rider seats; crew tankman x4 (tank 1.0), tankman2 (1.1).
```
Crew 5: 4 tankmen + commander, gunnery 100% / 110%
Rounds: AP x39, APCR x2, HEAT x5, HE x40
MGs: MG 34 (optic) x2, MG 42 on the roof (AA); 1550 rounds
Riders: 4 infantry on the hull
Special: side skirts
+ flavour: "The Panzer IV Ausf. H has 80mm armor, side screens ... It fights enemy medium tanks well."
```

### 8.8 Hero `volksgrenadier_sturm_platoon_hero(ger)`, cost 3 SP (`units/ger/vehicles_44.set:159`)
Data: 14 breed lines, 32 men; leaders smg 3, the rest level 2; StG 44 x9, MP 40 x5, Kar 98k x10, G43 x4, MG 42 x2, 3
rifle grenadiers (frag 1+10, AT x5 each); Panzerfaust 60 / 30 / 100 at 25% on 20 men; M24 about 35; smoke about 14. Two
breed lines name files that do not exist (CD_BREED_MISSING): check fails until fixed [V].
```
Men 32 | Skill 2 Green, leaders 3
Assault rifles: StG 44 x9 | SMGs: MP 40 x5
Rifles: Karabiner 98k x10, G43 x4 | MGs: MG 42 x2
AT: Panzerfaust ~5 (60, 30, 100), Gew.Pz.Gr.40 Gross x15
Grenades: M24 grenade ~35, M24x5 bundle grenade ~2
Rifle frag: Gew.Spr.Gr. x33 | Smoke: ~14
Tools: Small shovel x30, MG barrel case x2
Builds: foxhole (shallow)
```

### 8.9 One card in two other languages (glossary approach)
RobZ ships no other language (2.5), so these are two candidates, MACHINE-MADE labels, item names left English as a
translation mod would have them until its names are translated. This note is ASCII: shown transliterated here; the real
letters are in `E:\arsenal-tmp\wave5\carddesc\examples-utf8.txt` (German 10 lines, Russian 10 lines after wrap). German
(machine-made; ue = u-umlaut):
```
Mann 12 | Koennen 3 Regulaer, Fuehrer 4
Gewehre: M1 Garand x10
Automatik: Thompson M1A1, M1918 B.A.R.
PzAbw: Bazooka M1A1 37% (8 Raketen), M9A1 rifle grenade
Granaten: Mk2 grenade x16, M2A1 Frag grenade x6
Rauch: ~4
Werkzeug: Small shovel x12, Shovel and bags x10
Baut: Schuetzenloch (flach, tief), Brustwehr
1942: Mann 12, M1 Garand x10, B.A.R.; keine PzAbw, kein Werkzeug
```
Russian (machine-made, Latin transliteration of the Cyrillic labels):
```
Boytsov 12 | Navyk 3 Obychnyy, komandir 4
Vintovki: M1 Garand x10
Avtomaticheskoe: Thompson M1A1, M1918 B.A.R.
PT: Bazooka M1A1 37% (8 raket), M9A1 rifle grenade
Granaty: Mk2 grenade x16, M2A1 Frag grenade x6
Dym: ~4
Instrument: Small shovel x12, Shovel and bags x10
Stroit: okop (melkiy, glubokiy), bruster
1942: Boytsov 12, M1 Garand x10, B.A.R.; bez PT, bez instrumenta
```
Only the label words changed; numbers, order and names come from the same data run.

---------------------------------------------------------------------------------------------------------------------

## 9. Risks and the test list for a game run

Risks
- line budget or line height not as measured -- effect: text cut at the bottom; guard: stage 2 shots; budget in the
    rules file
- `\n ` leading space visible as an indent -- effect: 1 space indent per line; guard: accepted (weapon texts do the
    same) [T]
- justify spreads short lines -- effect: odd gaps; guard: lines end with a hard break, not justified (2.2) [T]
- colour tag unreadable on the light frame -- effect: labels invisible; guard: no colour until a shot proves one
- a key moved from a vanilla part forgets the move -- effect: LAY_KEY_BOTH, double key; guard: apply moves it; lnglayout
    after every apply
- flavour keys parked as dead by lngsplit -- effect: flavour lost from the tree; guard: lngsplit change before stage 2
- chance items read as sure -- effect: wrong buy decisions; guard: `%` and `~` forms; CD_CHANCE_KEY_WEAPON
- 326 year variants -- effect: text wrong for one year; guard: year line; CD_YEAR_SPLIT list to the owner
- bots -- effect: none: texts are not read by bots; guard: -
- sync -- effect: none: texts are local, not in the game state [I]; guard: -

Game run (all [T], not run): RobZ on mowas_2 and on AS64 Classic, 1944 and 1942 presets.
1. usa buy panel: every infantry card shows the "i" button (164 had none before).
2. Info window of riflemans(usa), engineers(usa), smgs(rus): all lines visible, last line not cut; shot each.
3. A long card (engineers) at 11 lines: is a 12th line drawn, clipped or outside the frame?
4. pz4h and pak38: tech panel first, Description button shows the generated lines and the flavour.
5. A vehicle-group card (np_pak40_towed): squad window, the vehicle lines fit.
6. One label in a dark colour: readable? one line in `<x(110)>` columns: aligned?
7. game.log: no `Localization key redefinition` for an info key.
8. Translation test (stage 5 only): one Cyrillic line on mowas_2 and on AS64.

---------------------------------------------------------------------------------------------------------------------

## 10. Open questions for the owner

C1. Layout: labelled lines (B) as in 4.3? Recommendation: yes, B, no colours until a game shot.
C2. The 689 present info texts: keep each whole as flavour, or drop the sentences whose facts are now generated ("has 12
    men with ...", "skill 3")? Recommendation: drop the fact sentences, keep the rest as flavour, owner reviews the
    adopt list per side.
C3. Year copies (326 cards): one `1942:` line in the text, or split those cards by year (new card names, bots follow)?
    Recommendation: the year line now; splitting is a separate job.
C4. Skill words: Militia, Green, Regular, Trained, Veteran, Elite, Elite+ for levels 1-7, plus "rank N" for a start rank
    above 1? Recommendation: yes, with the number shown before the word.
C5. The README text rule (info texts 1-2 sentences, 240 characters, no line breaks) changes to "generated lines +
    flavour of 1-2 sentences" for info keys? Recommendation: yes; the old rule stays for the flavour keys.
C6. Chance items: show `37%` for one carrier and `~N` (average) for several? Recommendation: yes; ranges ("1-10") tell
    less.
C7. Translation mods: build any now, or English only until a translator asks? Recommendation: English only; the glossary
    design keeps the door open.

---------------------------------------------------------------------------------------------------------------------

Side finding for the open-items list (not changed here): `volksgrenadier_sturm_platoon_hero(ger)`
(`units/ger/vehicles_44.set:159`) names breeds `mp/ger/volksgren_at` and `mp/ger/volksgren_at2`, and no file of that
name exists under `set/breed/mp/` [V]; what the game spawns for them [T].

## 11. Owner answers to section 10 (2026-11-29; their words in quotes, readings are Claude's)

C1 "yes"         Layout B, labelled lines, no colours until a game shot.
C2 "yes"         Present texts become flavour; fact sentences are listed for the owner, then dropped.
C3 "card split"  Year copies become their own cards. This replaces 5.5: no "1942:" line. The preview tool lists
                 every card whose content differs by year; the split (new card names, bots follow) is a build
                 after the owner has seen that list.
C4 "raw levels, remember you are using final level post vet"
                 No skill words. The level is shown as a number, and the number is the final level after
                 veterancy: breed level for the main weapon class plus what the card's start rank adds. This
                 replaces the word list in 5.3 and the "Skill 3 Regular" form in 4.1 and section 8.
C5 "yes"         The 240-character rule is lifted for generated keys; flavour keys keep it.
C6 "yes"         Chance items as "37%" (one carrier) and "~N" (several).
C7 "yes"         English only for now.

## 12. Plan for all cards (2026-12-10)

Owner 2026-12-10: "You had generated squad descriptions for some infantry, do that for all infantry and single
buys including hero cards overwriting old ones from before. Plan out a good simple description for vehicles and
sequence buys that a user would find useful. Create a plan for all". This replaces the 2026-11-29 decision that
no card text goes into the mod. Counts are from a preview run on the data of 2026-12-10: 1329 cards read,
1504 texts (593 infantry, 477 single vehicle or gun, 434 group cards of which 59 are sequence cards).

### 12.1 Steps

| Step | What                                                         | Cards | State on 2026-12-10            |
|------|--------------------------------------------------------------|-------|--------------------------------|
| A    | Infantry: squads, teams, single buys, hero cards of men only |   593 | being written (layout of 4.1)  |
| B    | Single vehicles and guns: short text of 12.2                 |   477 | format proposed, owner to say  |
| C    | Sequence and group cards: short text of 12.3                 |   434 | format proposed, owner to say  |
| D    | Game copy: merge the changed text files into the paks        |       | after each of A, B, C          |
| E    | Look in the game: line breaks, length, one card of each kind |       | open [T]                       |
| F    | Year copies that differ (175 cards): split the card or agree |       | open, owner to say             |
|      | on one text                                                  |       |                                |

Step A rules: the generated lines replace the old text (owner: "overwriting old ones"); the old texts stay in git
history. A text over 11 window lines loses its Builds line first, then its Tools line. A card whose content
cannot be read keeps its old text and is listed.

### 12.2 Single vehicle or gun (proposed)

The window of a single vehicle already shows armour, penetration and reload in its own panel, so the text does
not repeat them. The text of today's preview lists every box item and crew percentage; that is too much. Proposed:
at most 5 lines, each one a thing the buyer wants to know before paying.

| Line | Content                                             | Shown when                           |
|------|-----------------------------------------------------|--------------------------------------|
| 1    | Class and role, crew, seats for riders              | always                               |
| 2    | Main gun and rounds by type                         | it has a gun                         |
| 3    | Machine guns (count and where), other weapons       | it has any                           |
| 4    | Does: tows guns, carries supply, repairs, builds    | trucks, tractors, supply, engineers  |
| 5    | Notes: side skirts, smoke launchers, open top, slow | any applies                          |
|      | turret, no turret, amphibious, unarmoured           |                                      |

Left out on purpose: box items (fuel can, dynamite), crew gunnery percent, machine gun round totals, crew side
arms, history text. Classes come from the tags and the front armour (light under 20 mm, medium under 60, heavy
from 60), roles from the gun and the tags.

Example, Panzer IV H:

    Medium tank | Crew 5 | Riders 4
    Gun: 75 mm KwK 40 L/48 | AP 39, APCR 2, HEAT 5, HE 40
    MGs: hull, coaxial, roof
    Notes: side skirts

Example, PaK 38:

    Medium anti-tank gun | Crew 2 | needs a tow
    Rounds: AP 5, APCR 5, HEAT 5, HE 5
    Notes: gun shield; crew can dig the gun in

Example, supply truck:

    Supply truck, unarmoured | Crew 1 | Riders 8
    Does: carries ammunition and fuel, tows light guns

### 12.3 Sequence and group cards (proposed)

These cards bring more than one thing and their window has no panel, so the text must say what arrives. Proposed:
a first line that says what the card brings, then one short line per different thing, at most 8 lines.

| Card type                         | Line 1                               | Then                                   |
|-----------------------------------|--------------------------------------|----------------------------------------|
| Sequence of the same vehicle      | Brings: 2 x T-34-85 1944             | the lines of 12.2 once, headed "Each:",|
|                                   |                                      | plus one armour word (panel is missing)|
| Sequence of different vehicles    | Brings: Tiger, Panzer IV H           | one line each: class, gun, armour word |
| Vehicle with its men (motorised,  | Brings: SdKfz 251/1 with 8 men       | vehicle line; men line: count, skill,  |
| mechanised, tank riders)          |                                      | main weapons; anti-tank weapons        |
| Towed gun with tractor            | Brings: PaK 40 towed by a truck      | gun line and rounds; tractor line      |
| Battery                           | Brings: 2 x Nebelwerfer 41           | "Each:" crew and rounds                |
| Drop or hero group with vehicles  | Brings: the list, counted            | one line per different thing           |

Example, t34_3_seqx2:

    Brings: 2 x T-34-85 1944
    Each: medium tank, heavy front armour | Crew 4 | Riders 4
    Gun: 85 mm | AP 14, APCR 5, HE 36
    MGs: hull, coaxial

Example, sturmkampfgruppe_hero:

    Brings: 2 x SdKfz 251/1, 2 x 150 mm Nebelwerfer 41, 16 assault engineers
    SdKfz 251/1: halftrack, light armour, MG 42, carries 8
    Nebelwerfer 41: rocket launcher, crew 2 | HE 12, smoke 12 each
    Men: 2 squads of 8, skill 4 | flamethrower and 2 MG 42 each
    AT: Panzerfaust 60, Panzerschreck, AT mines | can build trenches and hedgehogs

### 12.3a Owner change to 12.2 and 12.3 (2026-12-10)

Owner 2026-12-10: "Should have max range, max pen, and what the mgs are in each slot". Read as a yes to the
short formats with these three additions (reading is Claude's):
- the gun line ends with the longest range of the gun in metres and the highest penetration in mm with the
  round that gives it (the best round at its closest range band), also on single vehicles whose panel shows
  penetration;
- the MG line names the weapon in every slot: "MGs: hull MG 34, coaxial MG 34, roof MG 42";
- on group cards the same on each vehicle line.

The examples of 12.2 and 12.3 then read:

    Medium tank | Crew 5 | Riders 4
    Gun: 75 mm KwK 40 L/48 | range <max> m | pen <max> mm (APCR)
    Rounds: AP 39, APCR 2, HEAT 5, HE 40
    MGs: hull MG 34, coaxial MG 34, roof MG 42
    Notes: side skirts

    Brings: 2 x T-34-85 1944
    Each: medium tank, heavy front armour | Crew 4 | Riders 4
    Gun: 85 mm | range <max> m | pen <max> mm (APCR)
    Rounds: AP 14, APCR 5, HE 36
    MGs: hull DT-29, coaxial DT-29

The numbers are read from the gun and round files at build time; none is typed by hand.

Owner 2026-12-10, later: "Max pen at max of its gun range. Then do it". So the penetration shown is the highest
of any round at the longest range of the gun (not at close range), written as "pen <n> mm at <range> m (round)".
Steps B and C are ordered; texts go into the mod without a preview round.

### 12.4 What the tool needs for B and C

- a short mode for vehicle and group texts (today's vehicle text is the long list);
- a class and role word per vehicle (tags, armour band, gun), with a glossary entry each;
- machine gun places in words, "Does" and "Notes" readers (tow, supply, repair, skirts, smoke, open top);
- a group reader that counts equal things and writes "Each:"; a men line that names squads in one line;
- its own test with seeded defects; a preview of 40 cards to the owner before anything is written.

### 12.5 Open points

- 12.2 and 12.3 need the owner's yes or changes before B and C are built.
- Year copies (step F): 175 cards hold different men per year file under one text key; one text is written (the
  newest file's) until the cards are split.
- Nothing of this has been seen in the game [T].

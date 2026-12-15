# Unit info: the card's stats from the data, the card's text rewritten

Status: **design settled 2026-12-13** (Pannoniae with Claude), not built; **revised 2026-12-15** after the owner's
read (the hover line: spaced armour and pierce colours, section 4; jokes opt-in, 5.1; layered armour on the
card, 3.3). The owner judges on an MVP. Left for the owner: the text rules (5.1), the distance classes' numbers
(3.4), what the root carries for vanilla (5.2), the card's armour table for layered plates (3.3). The one copy of
this design: the engine side is built in AS64 (github.com/Pannoniae/as2, its TODO "Unit info" points here), the
text side in this mod. Paths under `src/` are AS64's.

## 1. Goals

1. The buy card answers "which card do I buy": what the unit is, its armour, its guns and every round it carries,
   its men.
2. A multibuy (a card that brings several different units) shows each unit.
3. In battle, the cursor on a vehicle shows the armour under it in mm, as GoH, through spaced armour (skirts) to the
   plate behind ("5 + 30 mm"); with a gun selected, the number is coloured red / yellow / green by whether it
   pierces (section 4). The 2026-12-13 "no pierce colour (arcade)" is dropped: RobZ in GoH has it back, hiding it only
   punishes new players (the owner, 2026-12-15).
4. The card text is rewritten: a bit of history, a bit of role, a bit of colour, a few telling numbers; at a quality
   the old texts never had. Jokes only as an opt-in variant (5.1).
5. Enhanced only (an AS64+ feature; Classic and vanilla keep vanilla's card). Data a mod writes for it is allowed
   (RobZ writes it). RobZ's wear pool (safeties) is never shown: hidden by design. The engine side is general: it
   must hold for other mods' armour too (CW, 40k, with their scripted setups), not only RobZ's.

Not shown on purpose: era; cost, limit and cooldown (on the buy button already); more mobility figures; view range;
a comparison with units on the field; a penetration chart.

## 2. What exists

### 2.1 Vanilla's card

The info window (`eUnitInfoDialog`) has two panels and one button that switches them (`btn_info` / `btn_tech`,
bottom right, one shown at a time):

- **Description**: `info/entity/<model>`, or `desc/squad/<card>` + `info/squad/<card>` for a card. Without the key the
  card opens on the technical panel and hides the button (`s_unitDescriptionMissing`).
- **Technical** (`eUnitInfoDialog::FillUnitInfo`, data from `eUnitInfo::Collect` in src/game/gui/eUnitInfoCollect.cpp),
  in this order: the title, the picture, speed and crew (crew and passengers) under it; armour (body and turret, four
  sides, `GetArmorThickness`; optional angle texts `info/armor_angle/<model>/<volume>`); the guns of `gun` .. `gun5`
  (type, the loaded round, reload, penetration at 10 / 30 / 70 m and max range); the machine guns of `mgun` ..
  `mgun4`. Window 380 x 560.

Read in the code:

1. Only the loaded round: a tank with AP, APCR and HE shows whichever it spawned loaded with.
2. Fixed distances. The intended 170 m cap on the last column compares metres with `g_unitsPerMeter * 170` (3400)
   and never applies (the same in AS64's byte-matched vault branch, so vanilla's). Lucky: mods use their full ranges
   (RobZ's tank guns 170 to 250 m, artillery to 800 m), and the column shows them.
3. Armour from `body` and `turret1` only: RobZ 1.31's other plates (lower hull, mantlet, engine deck) never show.
4. **Multibuys get no stats.** The info button (`eUnitSpawnButton::OnCommand`) sends the card's `info` entity if it
   names one, else the card's name; only an actor entity gets the technical panel (`eUnitInfoDialog::SetUnit`), so
   every squad and multi-unit card shows text only.
5. Infantry: the main weapon's description, nothing per man.

For 4, a card's `content` is the list of what it spawns, `name:count` with a vehicle's crew in brackets
(`mp/%s/sturmovik:3 ( ... )`); the purchase walks it (`mp_player.cpp` 171-215), and so does the command point sum
(`mp_unit.cpp` 270-300). Each name is a breed (`Human::g_breeds`) or a model. RobZ's cards, counting each vehicle and
all loose infantry as one member: 154 with one, 19 with two, 2 with three, 4 with four, 2 with five (most of the
larger ones sequence templates).

### 2.2 GoH

Read in AS64's GoH transcription (branch goh_vault, D:/vault/as2_gohvault):

- **The armour hover line**: a ray from the cursor (eGameControl.cpp ~495-517), the first armour volume that is not
  the selection box gives volume and side (`hit.material`); `GetUnitHint` (eGC_Input.cpp 1044-1087) adds one line
  `mp/scene/hint_armor_thickness` with `volume->m_desc->m_thickness.sides[side]`: the plate's own thickness, no slope,
  only when > 0 and not on infantry. Part of the normal unit hint, no key, no delay. Direct control's reticle colours
  by pierce (red / yellow / green): section 4 takes its rule and colours (E0 reads where GoH computes them). The
  editor's `ui_armorDisplay` is left out.
- **The ammunition rows**: GoH's `eUnitInfo` (eUnitInfoCollect.cpp ~240-300) lists each kind of ammunition the unit
  carries for a gun (`Actor::Weapon::eAmmo::FindSupplies`, one entry per stuff), loading each into the magazine for
  the reading: rounds tagged `pierce` get penetration at 10 m, 100 m and max range, others only their range; each has
  its own reload. AS64 has no FindSupplies (eWeapon.h's eAmmo has FindSource / FindAmmo, one source for a reload): the
  port starts from GoH's. GoH's card also drops volumes equally thick on every side.

### 2.3 RobZ's card texts, three states

- **efd0c93aa (2026-11-16)**, the owner's originals: vanilla's history texts, plus troll texts shipped to players
  (radioman_155(usa) "...make him call you daddy", radioman_240(usa) "U.S. Army Catgirl Corps ... OwO",
  radioman_mortar(usa) "eliminate furries", panther_hero's Pantherfibel "naked girls"), in-jokes (Hans's leg on
  three paratrooper cards, "Steiner", "Keikaku"), vanilla's propaganda voice ("our superior German engineers", "worth
  our fatherland", "dishonourable enemies"), errors (hero_ger_tiger2_ace's "8mm KwK 43"; M2 flamethrowers in Soviet
  Guards squads; radio operators calling artillery "with signal flares"), loadouts as run-on lists ("Primary
  Weapons:4x PPSh-41 SMG6x PPS-43 SMg"), copies (one sniper text on most nations), a machine-written minor Axis batch
  ("Notably high stamina", "Leverage range and flanking for consistent outcomes").
- **2026-11-18** (353b75b28 and the passes before it): reworded, same content; radio_operator_hero(ger2) ends up with
  a 38(t)'s text.
- **cbe3bb6e2 (2026-12-10)**, carddesc: generated stat text for 1312 cards, the texts above replaced. Current.

Nothing is restored from git: every text is written anew.

## 3. The card

### 3.1 Layout

- Vanilla's two panels, technical and description, and its one switch button at the bottom right. The panel shown
  is kept for the next card (`g_unitInfoMode`); a card without text has no button, as in vanilla.
- Vanilla's order on the technical panel: title, picture, speed and crew; armour; guns; machine guns.
- The window is as large as its content (about 520 to 560 px wide for the tables, where vanilla has 380); nothing
  scrolls, no headline block.
- **Member tabs** on a mixed multibuy: a horizontal row of buttons under the title, one per member, wrapping to a
  second line if it ever overflows. A member tab chooses which unit the card shows (its picture, both panels); the
  switch button chooses the panel. The first member (the first vehicle if there is one) is selected first. Rules:
  - a card listed as a sequence (3.5) is one unit: no member tabs, the count is in the card's name;
  - a vehicle's bracketed crew is its crew, not a member;
  - all of the card's loose infantry is one member ("Grenadiers"), its men listed per man.

### 3.2 Whitebox

Grey boxes, not art. Numbers marked * are illustrative; the KwK 40 rows are RobZ's pak39 data (`damage_170`
at20(135) at100(123) at170(109), APCR at20(176) at100(154) at170(130), HEAT 87, speeds 750 / 930 / 450 / 570).

A. Vehicle, technical panel:

```
+----------------------------------------------------------+
|                   Pz.Kpfw. IV Ausf. H                    |
|        [ picture ]                                       |
|        Speed 38 km/h*        Crew 5 (+0)                 |
|----------------------------------------------------------|
| Armour (mm)          Front   Side   Rear   Top           |
|  Hull upper            80*    30*    20*    12*          |
|  Hull lower            80*    30*    20*     -           |
|  Turret                50*    30*    30*    10*          |
|  Mantlet               50*     -      -      -           |
|----------------------------------------------------------|
| 7.5 cm KwK 40 L/48                       reload 8 s      |
|  Round        Qty   m/s    20 m  100 m  170 m  250 m     |
|  PzGr 39       50*  750     135    123    109      -     |
|  PzGr 40        5*  930     176    154    130      -     |
|  Gr 38 HL       8*  450      87     87     87      -     |
|  Sprgr 34      32*  570       -      -      -      -     |
|----------------------------------------------------------|
| Machine guns                                             |
|  Coaxial MG 34, hull MG 34                3150 rounds*   |
|                                       [ Description ]    |
+----------------------------------------------------------+
```

"-" at 250 m: past this gun's 200 m range. Every tank gun has the same columns (3.4), so a 200 m and a 250 m tank
compare column by column.

B. Mixed multibuy: the member tabs under the title; each member's panel is A, D or E.

```
+----------------------------------------------------------+
|               Panzer platoon (mechanised)*               |
|    ( Pz IV H x2 ) ( Sd.Kfz. 251/1 ) ( Grenadiers )       |
|        [ picture of the selected member ]                |
|----------------------------------------------------------|
|  ... the selected member's technical panel ...           |
|                                       [ Description ]    |
+----------------------------------------------------------+
```

C. Sequence card: looks like A; the count only in the card's name ("StuG III G x3").

D. Gun (AT gun, howitzer): A without speed; armour is the shield; "Towed by Sd.Kfz. 7" when the card brings one.

E. Infantry (RobZ's fallschirm_mg_39 card: ger_fallschirm_mg_39 + ger_fallschirm_mg_asst_39 x2; the gunner's row is
his breed file's data):

```
+----------------------------------------------------------+
|               MG 34 team (Fallschirmjager)*              |
|        [ picture ]                                       |
|----------------------------------------------------------|
| 3 men                                                    |
|  Soldier                    Weapon   Skill  Items        |
|  Fallschirmjager MG gunner  MG 34      7    bandage 5,   |
|                                             sandbag kit, |
|                                             barrel case, |
|                                             shovel       |
|  Fallschirmjager MG asst x2 Kar98k*    6*   ...          |
|                                       [ Description ]    |
+----------------------------------------------------------+
```

F. Description panel: the card's text (section 5); the button reads [ Technical ].

G. In battle, the unit hint with the cursor on a vehicle's plate (section 4); the first on the front plate, the second
on the side through a skirt; the number coloured by pierce when one of the player's guns is selected:

```
  [Player name]
  Pz.Kpfw. IV Ausf. H
  7.5 cm KwK 40 L/48
  Armour 80 mm            (yellow*)

  Armour 5 + 30 mm        (green*)
```

### 3.3 What each part shows, and from where

- **Speed, crew**: as vanilla.
- **Armour**: every armour volume of the unit, its sides in mm (the same numbers the hover line shows). Volume names
  are localisation keys `info/armor_volume/<volume tag>`, the tag itself when missing. **Open (the owner,
  2026-12-15):** RobZ's armour is layered (spaced plates, mantlets modelled in their real styles, several volumes
  each), and other mods script theirs, so "every volume, four sides" can be long and say little. Candidates: one row
  per named group (D2's names, volumes sharing a name summed or listed "40 + 5"), spaced volumes (4) shown as
  "+ n" on the row they cover; settled on the MVP.
- **Guns**: per gun, its name and reload, then the round table: one row per kind of round the unit carries for it
  (GoH's collection, 2.2), columns round, quantity, m/s, penetration at four distances (3.4). A round with no
  penetration (HE, smoke) shows "-" or its low number.
- **Machine guns**: a row per slot, rounds aboard.
- **Infantry**: a row per man, identical men as one row with a count ("Rifleman x4"):
  - the soldier's localised name (it says the role; no role names of our own);
  - weapon, items and counts: the breed's `{inventory}` (vanilla data), items filtered as 3.5;
  - skill: the primary weapon's skill, the breed's perk value for that weapon kind (vanilla data). In RobZ it is the
    soldier's level: `soldier_mgun_7` writes `breed_skills ... mgun(7)` (breed_soldier.inc 315);
  - veterancy start rank: the breed's `{veterancy}` (vanilla data).

### 3.4 Which four distances

Four columns, fixed per weapon class, so units of a class compare column by column; a round past its gun's range
shows "-". The mod writes the classes (3.5); a weapon in no class gets 10 / 40 / 70 / 100 % of its max range, rounded
to 5 m below 100 m and to 10 m above. RobZ's classes, the numbers to be chosen with the owner:

| class | columns, m |
|---|---|
| tank and AT guns | 20 / 100 / 170 / 250 |
| autocannons | 20 / 100 / 200 / 300* |
| howitzers, mortars | ... |
| flamethrowers | 5 / 10 / 20 / 30* |
| infantry AT (rifles, rockets) | ... |

Rejected: each gun's own damage-table points, and fractions of each gun's range: in both, a 200 m and a 250 m gun no
longer share columns.

### 3.5 unit_info.set: what a mod writes

One set file the Enhanced game reads and vanilla never sees: `<mod>/as64/resource/set/unit_info.set`. AS64+ ships one
with defaults for vanilla's weapons in its own `as64/`; a mod's file replaces it (the mod's `as64/` mounts over it).
Sketch; the keywords are fixed when E0 has shown what a weapon class can be matched on (the weapon's stuff tags, its
base pattern, or its slot type):

```
{distances "tank_gun"     20 100 170 250  {match ...}}
{distances "flamethrower"  5  10  20  30  {match ...}}
{items_hide "bandage" "barrel_case"}
{items_show "sandbag_kit"}
{sequence "stug3gx3" "brixia45_seqx2" ...}
{spaced "skirt" "skirt_turret" ...}
```

- **Items**: by the item's kind, shown by default: weapons other than the main one, grenades and smoke, mines, AT
  weapons, tools and kits (shovel, binoculars, repair, medical); hidden by default: ammunition and magazines. The
  lists name the exceptions by stuff name. The kinds come from the stuff classes the engine knows (E0).
- **Sequence**: the cards that count as one unit.
- **Spaced**: the armour volume tags the hover ray passes through (4). Whether a tag alone is enough or a
  model needs naming too is for E0 (how the mods tag their volumes).
- A name in the file that matches no class, stuff or card is logged once at load (no silent failure).

Why a separate file: the weapon, item and card files are the mod's root data, which vanilla reads, and a word
vanilla does not know is not a keyword token to its reader (`eSDLReader::ReadKeyword` fails with "unexpected
token"), so vanilla would stop on it; keywords only in `as64/` copies of those files would copy whole files (`as64/`
replaces a file, it does not merge), hundreds of them, to drift from the root. The general answer to that (merging an
`as64/` file into a root file instead of replacing it) is its own AS64+ feature, in AS64's BACKLOG; this design does
not wait for it.

### 3.6 Gate

- An Enhanced feature in features.set (name provisional: `unitInfo`), off in Classic, on in AS64+'s file; a mod's
  features file can turn it off and keep vanilla's card.
- It needs no mod data: without a mod's `unit_info.set`, AS64+'s defaults apply (its distance classes, else fractions
  of the range; items by kind; every distinct member a member tab; volume names from their tags). A mod's data only
  refines it.
- Classic, and vanilla itself, keep the vanilla card and the root's texts.

### 3.7 Pinning (after the first version)

A pin button on the card's title bar keeps it open; the next card's info opens a second window beside it instead of
replacing it; switching the panel or a member tab on one does the same on the other where it can; two windows at
most; unpinning or closing either ends it. The fixed distance classes (3.4) already line the round tables up.

## 4. The armour hover line

GoH's (2.2): the unit's hover hint gains one line with the armour under the cursor in mm, whatever plate the cursor
is on (the top when on the top, and so on). AS64 has the same hint path (`eGameControl` mouse-over, `GetUnitHint`)
and the same per-side thickness (`m_thickness.sides`); the ray and the line are what is added. Any vehicle the
player sees (own, allied, an enemy in sight; replays and spectators all), at once, no key. Reads data and the local
sight only, sends nothing: no desync.

- **Spaced armour** (beyond GoH): a volume listed `spaced` in `unit_info.set` (3.5; side skirts, standoff and
  add-on plates) does not stop the ray. Its side's thickness is noted and the ray goes on to the next armour volume; the
  line reads "Armour 5 + 30 mm", outermost first. Without the list, the first volume stops the ray, as GoH.
- **Pierce colour**: with one of the player's units selected that has a gun, the number is coloured red / yellow /
  green by whether its loaded round pierces the hovered armour at the current distance: GoH's reticle rule and
  colours (2.2), the spaced layers counted as that rule counts spaced armour (E0). No unit or no gun selected:
  no colour.
- Not shown: the armour's type (RHA, cast, face-hardened): tooltip clutter, and RobZ bakes it into the number.

## 5. The texts

### 5.1 The rules (stand for now; judged again on the T3 samples)

A text is 2 to 4 sentences, about 40 to 80 words, a bit of each:

1. **What it is**, from history: one or two facts that are true and checked.
2. **What it does on this battlefield**: its role in a line; a little marketing voice is fine ("the answer to dug-in
   infantry").
3. **A number or two that never changes with balance**: calibre, year, how many were built. Never game numbers
   (skill, range, counts, penetration): the technical panel holds those.
4. **No jokes in the text.** Jokes only as an optional, opt-in variant of a text, and never cringe (the owner,
   2026-12-15): in the world and harmless (Hans's leg is the ceiling), never at players, never sexual, never internet
   speech (OwO, ^^). The opt-in is the player's: an Enhanced option, off by default, that shows a text's joke
   variant (a second localisation key) where one exists. The mod chooses whether to ship variants at all. The
   variants come after the plain batch.
5. No faction propaganda voice ("our superior engineers"): the card is the player's, not a 1944 newsreel.
6. One text per distinct model or squad; a variant says what differs ("the Ausf. J: the Ausf. H with a hand-cranked
   turret").

### 5.2 Where the texts go

- `as64/localization/` (Enhanced): the new texts alone; the stats are on the technical panel, no generated stat text.
- The root (vanilla, which shows only text): the owner's call. Either the new text with carddesc's stat lines under
  it (one source text, two outputs, by carddesc), or the new text alone.

## 6. Work list

Engine, AS64 (Enhanced):

- [ ] E0 Read before building (docs are claims): the rounds a vehicle carries for a gun (inventory items, GoH's
      FindSupplies) and each round's damage table and muzzle speed; what a weapon class can be matched on; the item
      kinds; the breed's weapons, skill perks, items, veterancy; every armour volume and its sides (1.31 plates use
      six sides, `GetArmorThickness` reads four).
- [ ] E1 The armour hover line (4): the ray and the line, spaced armour, the pierce colour.
- [ ] E2 The feature switch (3.6) and `unit_info.set` (3.5): reading it, AS64+'s default file, the load-time log.
- [ ] E3 The window: vanilla's two panels and switch, sized to its content.
- [ ] E4 Members from `content`, the sequence list, the member tabs (3.1).
- [ ] E5 Armour: every volume, its names (3.3).
- [ ] E6 Guns: every carried round, the round table, the four distances (3.3, 3.4).
- [ ] E7 Infantry per man, the item filter (3.3, 3.5).
- [ ] E8 Pinning (3.7), after the rest.

Data, RobZ (in its `as64/`):

- [ ] D1 `unit_info.set`: the distance classes with the owner's numbers, the item lists, the sequence cards, the
      spaced volume tags.
- [ ] D2 `info/armor_volume/*` names for its volume tags.

Texts, RobZ:

- [ ] T1 The rules of 5.1 agreed with the owner.
- [ ] T2 The list of texts to write: distinct models, squads and hero cards, with the cards that share each.
- [ ] T3 Ten sample texts across nations and kinds, for the owner and Pannoniae to judge before the batch.
- [ ] T4 The batch, by nation, each fact checked against a source, the sources kept in a sheet beside the texts.
- [ ] T5 The texts into `as64/localization/`; the root as the owner decides (5.2).
- [ ] T6 The troll texts gone from every pak and copy that ships.

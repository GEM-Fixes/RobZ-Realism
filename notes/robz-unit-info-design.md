# Unit info: the card's stats from the data, the card's text rewritten

Status: design, 2026-12-13, not built. Worked out by Pannoniae with Claude; the owner's answers still to come (open
questions at the end). The one copy of this design: the engine side is built in AS64 (github.com/Pannoniae/as2,
its TODO "Unit info" points here), the text side in this mod. Paths under `src/` are AS64's.

Marks: **[agreed]** Pannoniae's word in the 2026-12-13 session; **[proposal]** written here, not agreed yet.

## 1. Goals

1. The buy card answers "which card do I buy": what the unit is, its guns and every round it carries, its armour,
   its men. Coarse at a glance, detailed on the same card. **[agreed]**
2. Multibuys (a card that brings several different units) show each unit. **[agreed]**
3. In battle, the cursor on a vehicle's plate shows that plate's thickness: one number in mm, as GoH. No "will my gun
   pierce it" (arcade). **[agreed]**
4. The card text is rewritten: a bit of history, a bit of role, a bit of colour, a few telling numbers, a rare joke;
   at a quality the old texts never had. **[agreed]**
5. Enhanced only (an AS64+ feature; Classic keeps vanilla's card). Data a mod writes for it is allowed (RobZ writes
   it). RobZ's wear pool (safeties) is never shown: it is hidden by design. **[agreed]**

## 2. What exists

### 2.1 Vanilla's card

The info window (`eUnitInfoDialog`) has two panels and a button to switch:

- **Description**: `info/entity/<model>`, or `desc/squad/<card>` + `info/squad/<card>` for a card. Without the key the
  card opens on the technical panel and hides the buttons (`s_unitDescriptionMissing`).
- **Technical**: `eUnitInfo::Collect` (src/game/gui/eUnitInfoCollect.cpp): name, kind, max speed, crew (crew and
  passengers), body and turret armour on four sides (`GetArmorThickness`, optional angle texts
  `info/armor_angle/<model>/<volume>`), the guns of `gun` .. `gun5` (type, the **loaded** round, reload, penetration
  at 10 / 30 / 70 m and at max range), the machine guns of `mgun` .. `mgun4`.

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

What the card can use for 4: a card's `content` is the list of what it spawns, `name:count` with a vehicle's crew in
brackets (`mp/%s/sturmovik:3 ( ... )`); the purchase walks it (`mp_player.cpp` 171-215), and so does the command
point sum (`mp_unit.cpp` 270-300). Each name is a breed (`Human::g_breeds`) or a model.

### 2.2 GoH's armour number

Read in AS64's GoH transcription (branch goh_vault, D:/vault/as2_gohvault):

- The **hover hint**: a ray from the cursor (eGameControl.cpp ~495-517), the first armour volume that is not the
  selection box gives volume and side (`hit.material`); `GetUnitHint` (eGC_Input.cpp 1044-1087) adds one line
  `mp/scene/hint_armor_thickness` with `volume->m_desc->m_thickness.sides[side]`: the **plate's own thickness**, no
  slope, only when > 0 and not on infantry. Part of the normal unit hint, no key, no delay.
- Direct control's reticle colours by pierce (the arcade part, left out); `ui_armorDisplay` is an editor debug text;
  the encyclopedia lists armour per part as text.

### 2.2b GoH's ammunition rows

GoH's `eUnitInfo` (the transcription's src/game/gui/eUnitInfoCollect.cpp ~240-300) already lists each kind of
ammunition a gun's unit carries (`Actor::Weapon::eAmmo::FindSupplies`, one entry per stuff), loading each into the
magazine for the reading: armour-piercing rounds (stuff tagged `pierce`) get penetration at 10 m, 100 m and the
farthest range (cut to the range), others only their range; each with its own reload time. AS64 has no
FindSupplies (eWeapon.h's eAmmo has FindSource / FindAmmo, one source for a reload): the port starts from GoH's.
GoH's card also drops volumes equally thick on every side and shows each armour kind as least-most per side.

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

So nothing is restored from git: every text is written anew. **[agreed]**

## 3. The card **[proposal unless marked]**

```
┌──────────────────────────────────────┐
│ [picture]                            │
│ Panzer IV Ausf. H platoon            │
│ [Pz IV H] [Sd.Kfz. 251] [Grenadiers] │  members, only on a mixed multibuy
│ Stats | Description                  │  tabs
│──────────────────────────────────────│
│  ... the tab ...                     │
└──────────────────────────────────────┘
```

- **Size**: Enhanced need not keep vanilla's 380 x 560: the window is as large as its content, nothing scrolls
  **[agreed: no scrolling, no headline block]**.
- **Panels**: vanilla's two (technical, description) and its switch button at the bottom right **[agreed]**. Not more: splitting Weapons / Armour off gains
  nothing. The tab shown is kept for the next card (vanilla's `g_unitInfoMode`); a card
  without text has no Description tab.
- **Members**: one entry per distinct unit of the card's `content`, only when there are two or more. Selecting one
  shows its Stats and Description. Rules:
  - a sequence buy (`stug:3`, one distinct model) is one unit: no member list, the count is in the card's name
    **[agreed: sequence buys show as one; proposal: detected from the content, no flag]**;
  - a vehicle's bracketed crew is its crew, not a member;
  - infantry with no vehicle is one entry ("Grenadiers"), its men listed per man on Stats.
- **Stats, vehicle**: today's rows (kind, speed, crew and passengers), then per gun a block:
  - the **round table** **[agreed]**, no chart: one row per round type carried, columns round, quantity, m/s, then
    penetration at four distances; a round without penetration (HE, smoke) shows a low number or "-" **[agreed]**;
  - four distances that follow the weapon **[agreed]**, chosen as in 3c;
  - machine guns, a row per slot;
  - armour: every armour volume, its sides' mm (the numbers the hover line shows).
- **Stats, infantry**: a row per man, identical men as one row with a count ("Rifleman x4") **[agreed]**:
  - the soldier's localised name (it says the role, no role name of our own) **[agreed]**;
  - weapon, items and counts: the breed's `{inventory}` (vanilla data);
  - skill: the primary weapon's skill **[agreed]**, the breed's perk value for that weapon kind (vanilla data). In
    RobZ it equals the soldier's level: `soldier_mgun_7` writes `breed_skills ... mgun(7)` (breed_soldier.inc 315);
  - veterancy start rank: the breed's `{veterancy}` (vanilla data).
- **Not shown** **[agreed]**: era, cost / limit / cooldown (on the buy button already), more mobility figures, view
  range, a comparison with units on the field.

### 3b. Whitebox **[proposal]**

Grey boxes, not art. Numbers marked * are illustrative; the KwK 40 rows are RobZ's pak39 data (`damage_170`
at20(135) at100(123) at170(109), APCR at20(176) at100(154) at170(130), HEAT 87, speeds 750 / 930 / 450 / 570).

Vanilla's order, kept **[agreed]** (eUnitInfoDialog::FillUnitInfo): the title on top, the picture, speed and crew
under it, then armour, then the guns, then the machine guns; the panel switch is a button at the bottom right
(`btn_info` / `btn_tech`, one shown at a time, POSITION_FAR).

A. Single vehicle card, the technical side:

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

"-" at 250 m: past this gun's 200 m range. The same columns on every tank gun, so a 200 m and a 250 m tank compare
column by column.

B. Mixed multibuy (two or more distinct units, not flagged a sequence): a member row above the tabs, each member's
Stats is A, D or E.

```
+----------------------------------------------------------+
| [ picture ]                                              |
|               Panzer platoon (mechanised)*               |
|    ( Pz IV H x2 ) ( Sd.Kfz. 251/1 ) ( Grenadiers )       |
|        [ picture of the selected member ]                |
|----------------------------------------------------------|
|  ... the selected member's technical side ...            |
|                                       [ Description ]    |
+----------------------------------------------------------+
```

C. Sequence card (flagged): looks like A; the count is only in the card's name ("StuG III G x3").

D. Gun (AT gun, howitzer): A without speed; armour is the shield; "Towed by Sd.Kfz. 7" when the card brings one.

E. Infantry, Stats tab (RobZ's fallschirm_mg_39 card: ger_fallschirm_mg_39 + ger_fallschirm_mg_asst_39 x2):

```
+----------------------------------------------------------+
|               MG 34 team (Fallschirmjager)*              |
|        [ picture ]                                       |
|----------------------------------------------------------|
| 3 men                                                    |
|  Soldier (loc name)         Weapon   Skill  Items        |
|  Fallschirmjager MG gunner  MG 34      7    bandage 5,   |
|                                             sandbag kit, |
|                                             barrel case, |
|                                             shovel       |
|  Fallschirmjager MG asst x2 Kar98k*    6*   ...          |
|                                       [ Description ]    |
+----------------------------------------------------------+
```

F. The description side: the card's text (section 5), the button reads [ Technical ].

G. In battle, the unit hint with the cursor on a vehicle's plate (GoH's line added under vanilla's hint):

```
  [Player name]
  Pz.Kpfw. IV Ausf. H
  7.5 cm KwK 40 L/48
  Armour 80 mm
```

### 3d. Which items an infantry row lists **[proposal]**

By the item's kind, with a mod's list over it: shown by default: weapons other than the main one, grenades and
smoke, mines, AT weapons, tools and kits (shovel, binoculars, repair, medical); hidden by default: ammunition and
magazines. A mod lists exceptions by stuff name (RobZ might hide `bandage` and `barrel_case`, show `sandbag_kit`)
in the same file as 3c's distances (section 3e). The kinds come from the stuff classes the engine already knows (to
be read, E0).

### 3e. Where the mod writes 3c and 3d **[agreed: one separate file]**

One set file the Enhanced game reads and vanilla never sees: `<mod>/as64/resource/set/unit_info.set`. AS64+ ships
one with defaults for vanilla's weapons in its own `as64/`; a mod's file replaces it (the mod's `as64/` mounts over
it). Sketch, the keywords to be fixed when E0 has shown what a weapon class can be matched on:

```
{distances "tank_gun"   20 100 170 250  {match ...}}
{distances "flamethrower" 5 10 20 30    {match ...}}
{items_hide "bandage" "barrel_case"}
{items_show "sandbag_kit"}
```

Armour volume names ("Hull upper") are texts, so they are localisation keys (`info/armor_volume/<volume tag>`, the
tag itself when missing), not entries here.

### 3c. Which four distances **[proposal]**

Fixed distances per weapon class, written by the mod (Enhanced, `<mod>/as64/`), so units of a class compare column
by column; a round past its gun's range shows "-". The class is matched on the weapon (its stuff's tags or its place
type; which one to be read in the data first, E0). A weapon in no class: 10 / 40 / 70 / 100 % of its max range,
rounded (5 m below 100 m, 10 m above). A RobZ example (distances to be chosen with the owner):

| class | columns, m |
|---|---|
| tank and AT guns | 20 / 100 / 170 / 250 |
| autocannons | 20 / 100 / 200 / 300* |
| howitzers, mortars | ... |
| flamethrowers | 5 / 10 / 20 / 30* |
| infantry AT (rifles, rockets) | ... |

Rejected: the gun's own table points (a 200 m and a 250 m gun no longer share columns), fractions of each gun's range
(the same problem for every column).

Why a separate file, not keywords in the weapon and item files: those files are the mod's root data, which vanilla
reads, and a word vanilla does not know is not a keyword token to its reader (`eSDLReader::ReadKeyword` fails with
"unexpected token"), so vanilla would stop on it; putting the keywords only in `as64/` copies of those files would
copy whole files (`as64/` replaces a file, it does not merge), hundreds of them, to drift from the root. One file
holds it all, and a name in it that matches no stuff, card or weapon is logged once at load (no silent failure).

The sequence flag (section 7, 4) goes in the same file: `{sequence "stug3gx3" ...}`, the cards that count as one
unit.

### 3f. Panels and gating **[proposal]**

- Two panels, vanilla's technical and description, one switch button **[agreed]**; the member row on a mixed
  multibuy is not a third panel.
- Gate: an Enhanced feature in features.set (name provisional: `unitInfo`), off in Classic, on in AS64+'s file; a
  mod's features file can turn it off and keep vanilla's card.
- It needs no mod data: without a `unit_info.set` from the mod, AS64+'s defaults apply (distances by its classes,
  else fractions of the range; items by kind; every distinct member shown; volume names from their tags). A mod's
  data only refines it: its distance classes, item lists, sequence cards, `info/armor_volume/*` names.
- Classic, and vanilla itself, keep the vanilla card and the root's texts.

## 4. The armour hover line **[agreed]**

GoH's: the unit's hover hint gains one line with the hovered plate's own thickness in mm. AS64 has the same hint path
(`eGameControl` mouse-over, `GetUnitHint`) and the same per-side thickness (`m_thickness.sides`); the ray and the line
are what is added. Any vehicle the player sees (own, allied, an enemy in sight; replays and spectators all). Reads
data and the local sight only, sends nothing: no desync.

## 5. The texts

### 5.1 The mix **[agreed: a bit of each; the rules below are a proposal]**

A text is 2 to 4 sentences, about 40 to 80 words:

1. **What it is**, from history: one or two facts that are true and checked.
2. **What it does on this battlefield**: its role, in a line; a little marketing voice is fine ("the answer to dug-in
   infantry").
3. **At most one or two numbers that never change with balance**: calibre, year, how many were built. Never game
   numbers (skill, range, counts, penetration): the Stats tab holds those.
4. **A joke now and then**, in the world and harmless (Hans's leg is the ceiling). Never at players, never sexual,
   never internet speech (OwO, ^^).
5. No faction propaganda voice ("our superior engineers"); the card is the player's, not a 1944 newsreel.
6. One text per distinct model or squad; a variant says what differs ("the Ausf. J: the Ausf. H with a hand-cranked
   turret").

### 5.2 Vanilla

Vanilla shows only text. **[proposal]** The root keeps text + stats for vanilla (the new text, then carddesc's stat
lines below it, generated from the same data); RobZ's `as64/localization/` holds the new text alone, as AS64 shows the
stats on the Stats tab. One source text, two outputs, by carddesc.

## 6. Work list

Engine, AS64 (Enhanced):

- [ ] E0 Read the data paths before building (docs are claims): the rounds a vehicle carries (inventory items for
      the gun's ammo types) and each round's damage table; muzzle velocity in the round's params; the breed's
      weapons, skill and items; every armour volume and its sides (1.31 uses six sides, `GetArmorThickness` reads four).
- [ ] E1 The armour hover line (section 4).
- [ ] E2 The card's members from `content`, the sequence rule, the member list.
- [ ] E3 Stats and Description as tabs; the window sized to its content.
- [ ] E4 Every carried round: the round table.
- [ ] E5 The penetration columns per weapon (min, two steps, max).
- [ ] E6 Infantry per man.
- [ ] E7 Every armour volume on Stats.
- [ ] E8 Pinning, if wanted (open question 2).

Texts, RobZ:

- [ ] T1 The rules of 5.1 agreed with the owner.
- [ ] T2 The list of texts to write: distinct models, squads and hero cards, with the cards that share each.
- [ ] T3 Ten sample texts across nations and kinds, for the owner and Pannoniae to judge before the batch.
- [ ] T4 The batch, by nation, each fact checked against a source, sources kept in a sheet beside the texts.
- [ ] T5 carddesc writes both outputs (5.2).
- [ ] T6 The troll texts gone from every pak and history-free copy that ships.

## 7. Answered (Pannoniae, 2026-12-13)

1. Tone: the rules in 5.1 stand for now; judged again on the T3 samples.
2. Pinning: part of the design, not of the first version (E8 after the rest). The shared chart axis goes with it.
3. Enhanced shows no generated stat text: the native panels hold the stats, `as64/localization/` the text alone.
   What the root (vanilla) carries is RobZ's call (5.2).
4. Sequence buys are marked on the card, not detected: a card flag (name to be chosen) makes the card one unit.

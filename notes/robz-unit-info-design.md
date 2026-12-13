# Unit info: computed stats in the card, flavour back in the text

Status: design draft, 2026-12-13, not built. The one copy of this design: the engine side is built in AS64
(github.com/Pannoniae/as2, TODO "Unit info" points here), the text side in this mod. Paths under `src/` are AS64's.
Open questions at the end are for Pannoniae and the owner.

## What vanilla already has

The buy card's info window (`eUnitInfoDialog`) has two panels and a button to switch between them:

- **Description**: the localised text `info/squad/<card>` / `info/entity/<model>`. When the key is missing the card
  opens on the technical panel and hides the buttons (`s_unitDescriptionMissing`).
- **Technical**: filled by `eUnitInfo::Collect` (src/game/gui/eUnitInfoCollect.cpp) from the unit's data:
  - name, kind, max speed (km/h), crew (taken / seats that count);
  - armour: body and turret, four sides each, from the `body` / `turret1` volumes' thickness (`GetArmorThickness`),
    plus optional angle texts from `info/armor_angle/<model>/<volume>`;
  - guns of the slots `gun` .. `gun5`: the weapon type's name, the **loaded** round's description, reload time and
    penetration at 10 / 30 / 70 m and at max range (`params->GetDamage`), "-" past the range;
  - machine guns of `mgun` .. `mgun4` (or one lying in the inventory with that mount): a line each.

Limits, all read in the code:

1. Only the loaded round: a tank carrying AP, APCR and HE shows the penetration of whatever it spawned loaded with.
2. Fixed distances 10 / 30 / 70 m plus max range. The intended 170 m cap on the last column compares metres with
   `g_unitsPerMeter * 170` (3400) and never applies (the same in AS64's byte-matched vault branch, so vanilla's).
   Lucky: mods use their full ranges (RobZ's tank guns 170 to 250 m, artillery to 800 m), and the column shows them.
   The chart below replaces the four fixed distances.
3. Armour is the `body` and `turret1` volumes only: RobZ's lower hull (`body2`), final drives, mantlets, the engine
   deck and the per-volume plates of 1.31 are not shown.
4. Nothing for infantry beyond the main weapon's description; nothing for group cards (vehicle + men, x2 sequences).
5. No ammunition loads, no riders, no towing / supply roles.
6. Text rows only.

## What RobZ did instead

RobZ 1.31's `carddesc` tool writes 1312 cards' info texts from the data (localization/info/mod/carddesc), replacing
the history texts: men, skill and weapons; class, crew, riders, the gun's longest range and the best penetration of
any carried round at that range, rounds by type, the MG per slot; group cards' "Brings:" lines. It covers exactly the
limits above, as text: English only, stale after every balance change until the tool is rerun, RobZ only.

## Requirements (Pannoniae, 2026-12-13)

Earlier decisions D1-D8 were answers to options this note proposed; these are the requirements in his own words, and
they replace them where they differ. Enhanced only and the wear pool hidden stand (his answers).

1. **Armour display as GoH's**: one number in mm, nothing else (no pierce verdict, no second figure).
2. **Unit info with more tabs** than vanilla's description / technical pair.
3. **Multibuys**: a card that buys several units (two tanks, a gun with its crew, a squad) shows them.
4. **Ammunition types** the unit carries.
5. **Infantry**: weapons, skill and the like.
6. **Flavour kept**: the history text stays.
7. Enhanced only; RobZ's wear pool never shown.

What the code does today, for 3 (read in AS64, `eUnitSpawnButton::OnCommand`, `eUnitInfoDialog::SetUnit`): the info
button sends the card's `info` entity if the card names one, else the card's own name. An entity that is an actor
gets the technical panel; anything else (every squad and multi-unit card without an `info` entity) gets only the
text `desc/squad/<card>` + `info/squad/<card>`. So multibuys have no stats at all today, only text.

GoH's armour number, read in AS64's GoH transcription (branch goh_vault, D:/vault/as2_gohvault), 2026-12-13:

- The **hover hint** (`eGameControl` mouse-over, eGameControl.cpp ~495-517, `GetUnitHint` eGC_Input.cpp 1044-1087):
  a ray from the cursor collects the hits, the first armour volume that is not the selection box gives volume and
  side (`hit.material`), and the unit's hint gains one line `mp/scene/hint_armor_thickness` with
  `volume->m_desc->m_thickness.sides[side]`: the **plate's own thickness**, no slope, shown only when > 0 and not on
  infantry. Part of the normal unit hint (owner, card, weapon), no key, no delay of its own.
- Direct control's aim (`eAimState`): GoH computes the shot's penetration at the distance against the aimed face
  (slope as 1 / cos, at least 0.1) and colours the reticle by pierce; that is the "will it pierce" this design
  leaves out. Its `ui_armorDisplay` console flag (editor) prints volume, thickness, effective thickness and angle:
  a debug text, not the player's display.
- The unit encyclopedia (`ui_viewentity.cpp`): armour per part with each side's thickness, as text.

So requirement 1 is GoH's hover line: one number, the plate's own mm, in the unit's hint.

## The design

**Stats are computed by the game from the data; the description goes back to being flavour.** All of it is
Enhanced only (D3): an AS64+ feature, so a mod can turn it off like any other.

### 1. The unit card, coarse and detailed (D1)

One card with three tabs (D5): **Summary**, **Details**, **Description**, replacing vanilla's two-button toggle.
The tab shown is kept for the next card, as vanilla keeps its mode (`g_unitInfoMode`). A card without a
description has no Description tab (vanilla hides its buttons then).

A **pin** on the card (D6) keeps it open; the next card opened goes beside it, on the same tab, so two units read
side by side. Unpinning or closing the pinned card ends it.

**Summary**: what a buy decision needs at a glance.

- one summary line per unit: main gun and its best penetration at its max range, armour front / side / rear of the
  hull, speed; for infantry: men, the main weapons, AT weapons;
- bars for the comparable numbers (penetration, armour, speed, men), against the largest value in the same buy
  list, so cards compare by eye.

**Details**: everything the data says.

| unit | shows |
|---|---|
| vehicle / gun | class, crew, riders, speed (road, reverse), armour diagram, every gun with **every carried round**, rounds aboard by type, MG per slot, roles (tows, supplies, repairs, builds) |
| infantry card | men, skill / veterancy, weapons grouped by type with counts, AT weapons, grenades and smoke, tools, what they build |
| group card | one block per distinct unit with a count ("2 x"), the men summed |

- **Penetration over range**, one small chart per gun: a line per carried round (AP, APCR, HEAT, HE, colours by
  type), x = 0 to the gun's max range, y = mm. Replaces vanilla's 10 / 30 / 70 / max columns.
- **Armour diagram**: the hull from above and the side, each face coloured by thickness with its mm, every armour
  volume the unit has (the 1.31 plates included), not only body and turret.

### 2. The armour inspector in battle (D2)

The cursor on a vehicle's plate shows that plate at once (D7, no delay): its name (glacis, turret side, mantlet,
roof...) and its thickness in mm, the face hovered highlighted on the model. Thickness only, never a pierce verdict.
No wear pool (D4).

Any vehicle the player can see (D8): own, allied, and an enemy in sight; one in the fog or hidden shows nothing.
Replays and spectators: every vehicle. It reads only the vehicle's data and the local player's sight, never sends
anything, so it cannot desync.

It must not cost the cursor's pick: one ray against the hovered vehicle's armour volumes, only when the hovered
entity or the cursor moved.

### 3. The description, flavour again

- The info text is history and flavour, written by people, translatable as any text; the card's description panel
  shows it as vanilla's does.
- RobZ, which still targets vanilla: the root keeps `carddesc`'s generated text (vanilla has no panel that does
  better), and RobZ's `as64/localization/` overrides the same keys with the flavour texts. `as64/` is mounted over
  the root (AS64.md "Legacy mods with an Enhanced version"), so AS64 shows flavour + the computed card, vanilla the
  generated text.
- **The texts are rewritten, not restored** (Pannoniae 2026-12-13: the old ones were incomplete, crude or wrong).
  Three states in git: the owner's originals at efd0c93aa (2026-11-16, info.lng), reworded by the 2026-11-18
  localisation passes (353b75b28 and before it), replaced by carddesc (cbe3bb6e2, 2026-12-10). The originals hold,
  besides vanilla's history texts: troll texts shipped to players (radioman_155(usa) "...make him call you daddy",
  radioman_240(usa) "U.S. Army Catgirl Corps ... OwO", radioman_mortar(usa) "eliminate furries", panther_hero's
  Pantherfibel "naked girls"), in-jokes (Hans's leg on three paratrooper cards, "Steiner", "Keikaku"), vanilla's
  propaganda voice ("our superior German engineers", "worth our fatherland", Japanese "dishonourable enemies"),
  errors (hero_ger_tiger2_ace's "8mm KwK 43"; M2 flamethrowers in Soviet Guards squads), loadouts as prose lists
  ("Primary Weapons:4x PPSh-41 SMG6x PPS-43 SMg"), and a machine-written batch for the minor Axis (dashes,
  "Notably high stamina", "Leverage range and flanking for consistent outcomes").
  At 9bb03fde2 (2026-11-29, after the rewording): squads are the stats as prose
  ("squad of 9 with 1 MG42, 5 K98 rifles, 2 G43s... skill 4"), which the stats page now shows and which go stale;
  vanilla's advert tone kept on Soviet cards ("Don't give..."); copies (riflemans_3 = riflemans_t96_3); vehicles one
  line, some empty ("The M4A3(105) is an M4A3 armed with a 105mm M4 howitzer"), some wrong (key flak37_ger2 called
  the FlaK 18; radio_operator_hero(ger2) is "PzKpfw 38(t) Aufk vehicle with a crew of 4", radioman_mortar(ger) "for
  anyone who envies the Americans their mortar call-in", one radio operator text copied onto six cards); hero cards list their contents ("Two FlaK 18 ... towed by two SdKfz 8s, with 8 crew"). The rewrite:
  history and role, no numbers (the stats page holds them), one text per distinct model and per squad, checked
  against sources, not invented.

### 4. Mod-written extras

What the data cannot say (a unit's role in a sentence, a historical note next to a stat) comes from the mod through
`<mod>/as64/`. Format to be decided: keys in the localization (`info/as64/<model>/...`) or a small set file. Only
once something needs it.

## Data sources to check before building

Docs are claims (AS64's CLAUDE.md): each of these is to be read in the code first.

- every carried round: the inventory's ammo items matching the gun's calibre / filling list, each round's own damage
  table for the curve;
- riders and seats: the boarder places beyond the crew;
- roles: the unit's extenders and props (tow hook, supply box, repair, build lists);
- infantry: the breed's inventory and skill; group cards: the card's content as `mp_player.cpp` reads it (RobZ's
  carddesc reads it the same way, 177-215);
- the inspector: which volume and which face the cursor ray meets first (the cursor's pick traces), and each
  volume's thickness per face (`GetArmorThickness` reads four sides of one volume; the 1.31 plates use six:
  front, rear, sides, top, bottom).

## Steps

1. The detailed card's contents, as text rows: every carried round, the armour volumes, infantry and group cards.
2. The coarse block with its bars; then the penetration chart and the armour diagram (GUI2 drawing in the card).
3. The armour inspector.
4. RobZ: flavour texts restored into `as64/localization/` (a RobZ PR, the tool from its git history).
5. The mod-written extras, if a mod asks.

## Open questions

1. **Effective thickness**: the plate's figure only, or also its slope (vanilla has optional angle texts,
   `info/armor_angle/<model>/<volume>`, read nowhere else)?

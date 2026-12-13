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

## The design

**Stats are computed by the game from the data; the description goes back to being flavour.**

### 1. The technical panel, extended (both modes)

Computed from the data, so it is allowed in Classic too (AS64.md: "Classic gets what is computed from the data").
It changes no rule, only what the card shows.

| unit | shows |
|---|---|
| vehicle / gun | class, crew, riders, speed (road; reverse once known), armour diagram, every gun with **every carried round**, rounds aboard by type, MG per slot, roles (tows, supplies, repairs, builds) |
| infantry card | men, skill / veterancy, weapons grouped by type with counts, AT weapons, grenades and smoke, tools, what they build |
| group card | one block per distinct unit with a count ("2 x"), the men summed |

Graphical parts:

- **Penetration over range**, one small chart per gun: a line per carried round (AP, APCR, HEAT, HE, colours by
  type), x = 0 to the gun's max range, y = mm; the four vanilla distances become ticks. Answers "does this go through
  that from here" at a glance.
- **Armour diagram**: the hull from above and the side, each face coloured by thickness with its mm, every armour
  volume the unit has (the 1.31 plates included), not only body and turret.
- **Bars** for the comparable numbers (speed, crew, rounds), against the largest value in the same buy list, so two
  cards compare by eye.

### 2. The description, flavour again

- The info text is history and flavour, written by people, translatable as any text.
- RobZ, which still targets vanilla: the root keeps `carddesc`'s generated text (vanilla has no panel that does
  better), and RobZ's `as64/localization/` overrides the same keys with the flavour texts. `as64/` is mounted over
  the root (AS64.md "Legacy mods with an Enhanced version"), so AS64 shows flavour + the computed panel, vanilla
  the generated text.
- The flavour texts are in RobZ's git history before 2026-12-10 (carddesc overwrote them): cards whose content has
  not changed take theirs back by tool; the 148 year-split cards and new units (Skink) are written.

### 3. Mod-written extras (Enhanced only)

What the data cannot say (a unit's role in a sentence, a historical note next to a stat, a mod's own number such as
RobZ's wear pool) comes from the mod through `<mod>/as64/`, which only Enhanced mounts. Format to be decided: keys in
the localization (`info/as64/<model>/...`) or a small set file. Only once something needs it.

## Data sources to check before building

Docs are claims (CLAUDE.md): each of these is to be read in the code first.

- every carried round: the inventory's ammo items matching the gun's calibre / filling list, each round's own damage
  table for the curve;
- riders and seats: the boarder places beyond the crew;
- roles: the unit's extenders and props (tow hook, supply box, repair, build lists);
- infantry: the breed's inventory and skill; group cards: the card's content as `mp_player.cpp` reads it (RobZ's
  carddesc reads it the same way, 177-215).

## Steps

1. The panel's contents, kept as text rows: every carried round, the armour volumes, infantry and group cards. Fixes
   limits 1, 3, 4 and 5 for every mod at once.
2. The penetration chart and the armour diagram (GUI2 drawing in the card).
3. RobZ: flavour texts restored into `as64/localization/` (a RobZ PR, the tool from its git history).
4. The mod-written extras, if a mod asks.

## Open questions

1. **Where it is used**: in the buy menu while choosing (a few headline numbers to compare), on a selected unit in
   battle (its current state: rounds left, broken parts), or both? They are different panels.
2. **The one comparison players get wrong today**: if it is "will my gun go through that tank from here", the chart
   is the headline and could also show the target's face when the cursor rests on an enemy.
3. **Comparison**: two cards side by side (a pin), or the bars alone?
4. **Classic**: the extended panel in both modes (computed, no rule changed), or Enhanced only as a reason to switch?
5. **RobZ's own numbers**: should the card show the wear pool's state or the safety class, or is that hidden by
   design ("hidden and not repairable", the owner's words)?

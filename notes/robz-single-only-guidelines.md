# RobZ single-only units: guidelines for the scripts

Date: 2026-12-05 (wave 23, job singleonly). Owner: "bring the missing breeds and vehicles into their own folders for
'single only' and update them all to the robz standards. If there is a direct swap do it", then "Create guidelines
and then scripts for job 2. Token efficiency and it being relatively bug free is desired over accuracy".
Scripts: E:/RobZ Realism/build/singleonly/ (README.md there). Results: notes/robz-singleplayer-missions.md part 12.

## 1. Words

- base breed: a breed a mod mission uses whose .set comes from the base game paks (the mod has no copy).
- army: the folder under set/breed/mp/ (ger, eng, rus, usa, jap). A swap never leaves the army folder
  (ger never goes to ger2 / ger_ss, rus never to rus_guard).
- mission year: from the mission .lng "date"; undated missions by history [I] (table in build/singleonly/lib.js).
- weapon class: bolt, semi, smg, assault, mg, sniper, flame, pistol (from the first weapon of the kit) plus the AT
  flag (a rocket, AT rifle or panzerfaust in the kit).
- tier: line (icons rifleman, smg, smg3*, mg), leader (squadleader, officer), elite (elite*, stormtrooper*, devil
  brigade), militia (home_guard*), sniper (sniper*, scout); any other icon (medics, radioman, bazooker, flamer,
  sapper, miners) is its own tier and matches the same icon only.

## 2. Swap rule (breeds)

| step | candidate set (current mod breeds, same army)            | result                                 |
|------|-----------------------------------------------------------|----------------------------------------|
| 1    | same weapon class, same tier, same AT flag               | direct swap to the best scored one     |
| 2    | none in 1                                                 | single-only breed, cloned from the     |
|      |                                                           | best same-class breed (any tier)       |
| 3    | no same-class breed in the army                           | single-only breed, cloned from the     |
|      |                                                           | best same-tier breed, its kit kept     |

Score inside a step (highest wins, ties by shorter name): icon equal +30; name word of the base breed (rifle, smg,
mgun ...) in the candidate name +5; AT flag differs -40; tier differs -10; year tag in the name or folder (_39 .. _45,
42/, 43/): minus 4 per year away from the mission year; special unit words (fallschirm, gebirgs, para, marine,
ranger, devil, guard, volks, pzgren, gd_, jager, fusilier, sas, commando, scot, can, anzac, takasago, 101st, 82nd,
nightfighter, raider, single, vet) minus 25 unless the base breed name has the same word; TexMod fit (share of the
base breed mission TexMod lines whose variant the candidate skin has) up to +30.
Never a target: tank crews, vehicle supporters, pilots, snipers for a non-sniper, a breed in single_only.
special/* breeds (hint, narrator_*) are mission characters: left as they are.

## 3. Single-only breeds

- Place: resource/set/breed/mp/<army>/single_only/<base breed name>.set, plus single_only/veterancy_generic.inc that
  forwards to the army file (the same pattern as mp/ger/42/).
- Content: the clone source breed text (a working RobZ breed: skin, armour, perks, veterancy, kit macros, current
  item names) with only these changes: the icon of the base breed (role shown in game), a header that names the
  base breed, the clone source and the date. Values are inherited [I]; nothing new is invented.
- Missions point at mp/<army>/single_only/<name>.

## 4. Vehicles, guns, planes

- No entity swap in a mission: an entity carries saved state (Placer seats, Extender animations, crew links by place
  name, TexMod, Inventory). A swap breaks that silently. Base-game entities stay as they are and are listed with
  what a RobZ-standard copy would need (records and notes part 12).
- Mission ammunition lines a unit cannot fire: replaced by the item its gun takes (weapon {filling} tags), count
  kept; a line no gun of the unit can take becomes a comment.
- A mod def whose own load its gun cannot fire: one item line fixed in place (it is the multiplayer unit too; the
  effect is listed).

## 5. Never

- No buy cards, no entry in set/multiplayer/** unit sets, no bot lists, no price files for single-only units.
- No file copied from other mods or Gates of Hell. Base game models, textures, animations by path only.
- No delete. No pack, no commit, no game launch. Writes only inside the mod tree.
- No edit of a file other than: the mission 0.mi files, their .lng files, the new single_only files, the tutorial
  units copy, and the one def line above.

## 6. Edits

- Byte-safe: read and write latin1, each line keeps its own line end, cp1251 bytes kept, every anchor exactly once.
- Each changed line gets "; 2026-12-05 owner: \"If there is a direct swap do it\" - was <old>". No apostrophes.
- Every script has --check (writes nothing, exit 1 on a problem). A second run changes nothing.
- verify.js must pass before a mission points at a new file: references resolve, braces balance, no single-only
  unit in multiplayer sets or bot files.

## 7. Tags

Everything [T] (not run in the game). Swaps by score [I]. Cloned values [I], source = the clone breed named in the
file header and in roles.md.

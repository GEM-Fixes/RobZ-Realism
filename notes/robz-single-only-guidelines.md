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

## 8. Vehicles, guns, planes, boats: swap or single-only copy (job spvehicles, 2026-12-05)

Owner 2026-12-05: "For fixing the single player missions I mean updating the vehicles to robz standards from what they
were if a direct swap was not possible. Same with the old breeds and just updating their weapons", then "And
inventory". This part replaces the "no entity swap" line of part 4 for crewed or armed units; part 4 stays for the
ammunition rules. Script: build/singleonly/vehicles.js (table VEH there; --check writes nothing).

Classes of every mission {Entity} (winning def: a mod def wins over a base def of the same name [V limits ENG-04]):

| class | when                                                    | action                                            |
|-------|---------------------------------------------------------|---------------------------------------------------|
| a     | the winning def is a mod file                           | left (RobZ unit)                                  |
| b     | base-only def, the mod has a unit of the same real gun  | entity name -> the twin; crew links, inventory    |
|       | or vehicle and role (twin)                              | ammunition and TexMod fixed; image lines kept     |
| c     | base-only crewed or armed unit, no twin                 | single-only def <name>_single, missions renamed   |
| n     | never touched                                           | scenery, props, wrecks, flags, sounds, service,   |
|       |                                                         | soldier weapons, unarmed transports (boats,       |
|       |                                                         | trains, glider, air bag), searchlight             |

A base-only def under resource/entity/-vehicle/ that the VEH table does not name stops the script (FAIL unclassified):
a new mission unit needs a row, so nothing is skipped silently.

Twin (b) rules:
- Same real gun or vehicle and the same role, from the name (the base defs of the five mortars all use one wheeled
  model; the name says which mortar the mission meant) [I].
- Crew links {Link <man> {<unit> "<place>"}}: a place the twin lacks goes to the PLACE map of the row (k18:
  commander1 -> driver1, commander2 -> driver2), else the line is reported and the run fails.
- Inventory lines of the renamed unit: an ammunition item no gun of the twin takes -> the twin def item of the same
  round word (fg, sm, wp, ap, apcbc, apcr, hvap, heat, apds), count kept; no such item -> line becomes a comment.
- TexMod variant the twin model lacks -> line becomes a comment (default skin) [I].
- Reinforcement {image <name>} lines are pictures, not units: kept.

Single-only (c) rules:
- File: resource/entity/-vehicle/single_only/<name>_single/<name>_single.def; the wreck stages the engine looks up by
  name (<name>_x, <name>_xx, game/entity/eActorComponent.cpp:203) as <name>_single_x / _xx defs there, from the base
  wreck defs. A new name and not the base name: base multiplayer maps place p-51mustang, bf109g, ju-87 and flak41.
- Text = the base def ("from what it was"); model, meshes, includes by absolute path (/entity/... , /properties/...);
  no model, texture or mesh copied.
- Changes, each from the donor (closest RobZ unit of the same class), never invented:
  - gun: a base-only weapon -> the RobZ weapon of the same real gun, else the donor weapon (nearest calibre, same
    nation first) [E]; a RobZ weapon (mod stuff file) is kept;
  - load: towed guns take the donor load (items and counts); planes, boats: each item mapped to the item the gun
    takes, count kept [I]; an item no gun takes is dropped;
  - towed guns: the crash class props robz_gun_gN by the def mass (g0 under 150 kg, g1 to 600 kg, g2 to 2 t, g3 to
    8 t, g4 over), the donor {armor} block and the donor robz_he_load / loadgate tag lines [E];
  - planes and boats: no RobZ class exists (no RobZ plane, no armed RobZ boat but the LCVP): load only.
- Kept from the base def: placer, crew, volumes, chassis, selection box, mass, sensor, animations.
- Tags [H]/[G]/[E]/[I] go in notes/robz-singleplayer-missions.md part 13, not in bulk comments; each def has a header
  naming the base def, the donor and the date.

## 9. Old breeds: weapons and inventory (job spvehicles)

- Breeds in scope: the 23 single-only breeds, special/* if they carry weapons, and any base breed a mission still uses.
- Weapons: each weapon of the base kit -> the RobZ kit line of the same real weapon: the breed_kit.inc macro whose
  first item is that weapon (shortest name = standard count), else the most used line of a RobZ breed of the same
  army, else of any army, else a kit_rifle / kit_smg line with the RobZ item and the class count [I]. The same real
  weapon already in the clone kit (m1903_vet for m1903, em3_vet for em3, thompson_50 for thompson) is kept.
- A base weapon with no RobZ item (hdm, welrod, flaergun) keeps the clone weapon; listed.
- Inventory besides weapons (grenades, bandages, tools, squad ammunition) = the clone breed (the nearest RobZ breed of
  the same role and army, part 3): kept. Skins, names, perks, health, armour, veterancy: not touched.
- Mission soldiers with their own {Inventory} (they {clear} the breed kit): every item is checked; weapons resolve to
  RobZ stuff; items left on base stuff are headgear and tools (look, kept) and a few named in part 13.
- build/singleonly/gen.js applies the KIT table when it writes the single-only breeds (rerun safe).
- "And inventory" (owner 2026-12-05, sent by the coordinator): weapons and the whole inventory to RobZ standards: item
  names, ammunition of the RobZ weapon in the RobZ count pattern, grenades, bandages, tools from the nearest RobZ breed
  of the same role and army. Skins, names, perks and health stay. Coordinator reading: this covers the mission soldier
  inventories and the single-only vehicle inventories too. Done: breed kits (KIT), single-only vehicle loads (part 8),
  inventories of the renamed mission units (part 8); mission soldier inventories checked, no line needed a change
  (weapons already RobZ items; base-only items left are headgear, tools, flares; listed in part 13).

## 10. In place: original breeds and units back, updated where they stand (job spinplace, 2026-12-05)

Owner 2026-12-05: "Put all the breeds you swapped back in and update told breeds weapons and inventory in place.
Same with tanks but update their relevant info" ("told" = the old). This part REPLACES the swap rule (part 2), the
single-only breeds of part 3 and the twin swap and single-only copy of part 8 for the missions. Reading below is the
coordinator's, taken as given. Script: build/singleonly/inplace.js (apply.js and vehicles.js no longer run).

- Missions: every soldier line apply.js changed (comment "- was <old>") gets its old breed back; every entity name
  and crew link vehicles.js changed gets its old text back. Kept: the 243 soldiers the spmissions job moved off a
  breed that did not exist at all (base or mod), cruisermk1 / cruisermk3 -> crusaderi (no model for them in the base
  game or the mod), and the ammunition lines of all jobs (they fit the in-place units, which carry the RobZ guns).
- Breeds in place: a mod file at the base breed path (resource/set/breed/<path>.set; the mod file is read before the
  pak copy, the base game stays read-only). Text = the base breed; ONLY the {inventory} block changes:
  - each base weapon -> the RobZ kit line of that weapon (WMAP in inplace.js: the standard breed_kit.inc macro, else
    the most used RobZ breed line), written out as {item} lines (no macro include needed);
  - grenades, bandages, tools, squad ammunition -> the lines of the nearest RobZ breed of the same role and army (the
    swap target or clone source in roles.json), without its own weapons and their ammunition [I];
  - a base weapon with no RobZ item (hdm, welrod, flaergun) keeps its base line and the base ammunition it takes;
  - the old lines stay in the block as "; was" comments.
  Skin, name, portrait, perks, health, armour, veterancy: the base ones. A path that is already a RobZ file is not
  touched (listed). verify.js proves it: outside {inventory} the tokens equal the base file.
- Units in place: a mod def at the base def path, the base text with the RobZ weapon, load, crash class, armour areas
  and load tags of the donor (the RobZ twin for the swapped units, the part 8 donor for the copies; planes and boats
  only the load). Model and everything else by the base files. A relative .inc include (the mortars) is written out
  so the gun line can change. These defs also apply where base multiplayer maps place the unit (listed).
- The single_only folders (breeds and vehicles) stay on disk, unreferenced: no delete without the owner.

## 11. Single-only weapons: real performance on the RobZ scales (job spinplace, 2026-12-05)

Owner 2026-12-05: "Single only weapon performance you can look up". Coordinator reading, taken as given: a weapon
that exists only in the single-player missions and has no RobZ weapon is not stood in by the nearest RobZ weapon and
does not keep its base values: its real performance is looked up [H] (one or two sources, cited in the file and in
robz-singleplayer-missions.md part 14) and put on the RobZ scale of the same-class RobZ weapons; [E] only where no
figure is found. Script: build/singleonly/weapon.js.

- Same class, same scale: direct AT / AA guns = penetration table of real 0 deg mm at 100 / 500 / 1000 / 1500 /
  2000 m set at game 20 / 100 / 170 / 215 / 250 (as 88mm_kwk36, 88mm_kwk43) [I]; howitzer / naval HE guns = range
  real max / 30, speed 0.33 x real MV, gravity fitted to the range at 45 deg (as 114mm_bl45); HE value by the filler
  lines of notes/robz-filler-audit-guns-large.md. Direct-fire gravity stays on the mod scale; blast rules unchanged.
- Files: a weapon the base game already has goes in place (a mod file at the base path, as the units); a NEW item
  (a shell the mod lacks) is a new mod file with a plain name (shell/bullet120.l50.fg.ammo). Mission ammunition of
  those units moves to the rounds the gun takes (comment with the old tags).
- Not single-only (a RobZ weapon exists): hdm and welrod (RobZ files and magazines; kit_pistol, 2 spare magazines
  [E]); flaergun (the base strike-call flare: the RobZ radioman line mortar_flaergun is the RobZ form of it [I]);
  20mm_mk10 (base file = {from "20mm_oerlikon"}, the same gun).
- Plane weapons (20mm_mg151, arl_il2, arl_mustang, bomb_dropper, bomb_dropper_il2) are also base-only: listed in
  part 14 as open, not built in this job.

## 12. Merging a mission mod made for an older RobZ (job spintegrate, 2026-12-05)

Owner 2026-12-05: "Integrate this mod that fixes them. ... Then update any weapons and vehicles to robz standards.
Fix any other edge errors  Fix flak 41 weight". Mod: Vanilla Skirmish Missions for RobZ, bro918, Workshop
2299577549 (made with RobZ 1.28.1). Owner exception to "no file copies" for this one mod. Script:
build/singleonly/integrate.js; results in robz-singleplayer-missions.md part 15.

- Missions: 3-way merge, never a plain copy. Base = the RobZ start copy (git 71c7d1db6) with CRLF ends (the repo
  has core.autocrlf: git show gives LF), ours = RobZ now, theirs = the mod (CRLF). Both changed = the mod wins (it
  solves the same point its own way); every other RobZ change stays. One dated marker comment per merged file.
- Breeds and other files: copy only what RobZ lacks (same path, mod bytes). A path both have stays RobZ (the RobZ
  text is newer); an in-place breed or unit stays in place.
- After the merge, by rule: items renamed since the older RobZ go to their new names; an item the gun of its unit
  cannot take (ammofit.js: item tags hold every tag of one filling set) and not in the RobZ copy before is
  commented out; ids still linked whose entity block the mod took out get the block back from the RobZ copy.
- TexMod: a line goes only when its variant exists in no picture of the game or the mod; a variant on another
  picture stays (the misfit is a skin choice, not an error).
- Plane weapons and other base-only items the mod's units need: RobZ pattern from real figures [H], new items as
  plain-named new files (arl_rs82.ammo, arl_hvar.ammo), launchers / guns in place; rockets go by filler kg into
  their filler group; base values kept where no RobZ scale exists (bombs) [E].
- Gun weight: RobZ defs carry the travelling weight; crash class by the inplace.js rule (over 8000 kg = g4).
- Credit the mod and author in CREDITS.txt; publishing a release with it needs the author's permission (owner).

## 13. Remaining mission issues: rules (job spremain, 2026-12-05)

Owner 2026-12-05: "Fix the remaining mission issues". Script build/singleonly/remain.js; results
robz-singleplayer-missions.md part 16.
- Read before fixing: a wrong-kind reading counts every gun of the unit (def weapons, guns carried as items, guns
  placed into the inventory by entity id); rifle clips carried for crew / passengers are supply, kept.
- TexMod: a variant on a texture of the unit skin under another name -> map it; a variant on no texture, an entry
  for a texture the model does not use, an entry variant with no picture -> comment out (the engine clears it
  anyway, so the look stays); worn equipment pictures (entity/inventory/-equipment) fit.
- Missing mission text keys: English text in the style of the neighbour lines, a dated comment line, [E].
- Plane items no gun or dropper uses: give the dropper only if a mission flies the bomb run, else line out.
- Bombs: real bomb filler [H] on the RobZ cubic blast rule, filler group by filler kg; no new flag names.
- Undefined names in mission triggers: rename only when the same trigger or file shows the intended name.

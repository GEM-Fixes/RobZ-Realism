# Armour sheets

Pictures of how the mod's armour values sit on each tank model: every armour volume drawn on the 3D model, with
the plate thickness the game reads for each face. `current/` was drawn 2026-12-09. The sheets are a reference
only: no game file reads them.

Nothing here was checked in the game. The pictures show what the files say, not what a shot does.

## Folders

| Folder          | Pictures | What it holds                                                                       |
|-----------------|---------:|-------------------------------------------------------------------------------------|
| `current/`      |      682 | Every vehicle def of the mod, drawn 2026-12-09 (see below). Start here.             |

## Zip copies

The same sheets as two zip files, for sending: `armour-sheets-current-1-tanks.zip` (tank_heavy, tank_medium,
tank_light: 301 files) and `armour-sheets-current-2-other.zip` (all other kinds, INDEX.md and this README: 383
files). Two files because one zip would pass the 100 MB file limit of the git host. Made 2026-12-09; make them
again after any redraw.

## The `current/` folder

One sheet per vehicle def of robz realism mod 1.31.0: `current/<kind>/<name>.png`, 682 sheets, kind = the folder
under resource/entity/-vehicle. `current/INDEX.md` lists each unit with its def, sheet, count of volumes and notes
(data problems, volumes that read 0 on every face), and at its end the 1090 defs with no sheet and why (destroyed
states in x/ folders and _x / _xx defs, ammo boxes, airdrop spawners, one off-map strike). Drawn 2026-12-09 by
tools/armorview in the as64 tools repo (wave 24 job armfix), one batch run over the loose mod tree with the game
paks under it.

- Values are for multiplayer: the (mod "mp") blocks are read. Each sheet gives the single-player difficulty factors.
- Interior parts (boxes a shell meets only after an outer plate, such as engine, inventory, gun_breech and the
  internal_components boxes of the multiplayer damage system) are drawn dashed with an i# tag and listed at the bottom.
  The damage boxes internal_components, turret_drive, vertical_drive and transmission carry no armour value and read 0.
- Sides of mesh volumes follow the engine: each face reads the side of the first face of its plane group.
- Two sheets carry a red PROBLEMS list: car/np_sdkfz251_10 and car/np_sdkfz251_1w name two (extension) files
  (properties/damage_components.ext and damage_components_vol.ext) that are in neither the mod nor the game.

## Older sheets

The folders shown, first-30, sheet-fixes and splits (164 pictures of 2026-11-29 and 2026-11-30) were removed on
2026-12-09 (owner: "Delete the old ones that you regenerated as fixes"). They were partly wrong: interior boxes
were missing and some mesh faces were painted with the wrong side. They remain in the git history up to commit
25371ffb7.

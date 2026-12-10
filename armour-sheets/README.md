# Armour sheets

Pictures of how the mod's armour values sit on each tank model: every armour volume drawn on the 3D model, with
the plate thickness the game reads for each face. The older folders were made while the armour splits were
built (2026-11-29 and 2026-11-30); `current/` was drawn 2026-12-09. They are a reference only: no game file reads
them.

Nothing here was checked in the game. The pictures show what the files say, not what a shot does.

## Folders

| Folder          | Pictures | What it holds                                                                       |
|-----------------|---------:|-------------------------------------------------------------------------------------|
| `current/`      |      682 | Every vehicle def of the mod, drawn 2026-12-09 (see below). Start here.             |
| `shown/`        |       59 | Every sheet that was sent to the owner, under the name it was sent with.            |
| `first-30/`     |       26 | The first sheet batches (allied, last, light, pz3, pz4), as drawn at that time.     |
| `sheet-fixes/`  |       15 | Redraws after the sheet fixes: IS-1 / IS-122 boxes, Hetzer tracks, Aufklaerer.      |
| `splits/`       |       64 | Before and after pictures of each armour split job (is, pz3, mix, follow).          |

Many pictures in `shown/` are the same file as one in the other folders.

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

The older folders below are historical and partly wrong. Two faults of the tool at that time:

- interior boxes are missing: volumes the model gets from the entity (the (mod "mp") damage boxes) and other
  volumes inside the hull were not drawn;
- some mesh faces are painted with the wrong side: a face read its own SIDE byte instead of the side of the first
  face of its plane group, as the engine does (seen on the IS-2 nose and the M3 Grant hull).

## Names in `shown/`

| Name starts with | Meaning                                                                             |
|------------------|-------------------------------------------------------------------------------------|
| (unit name)      | Sheet of the unit as it stood when the sheet was drawn.                             |
| `waiting-`       | Unit whose split was held at that time; this is the state BEFORE its split.         |
| `fixed-`         | Redraw after a sheet fix (`-v2` is the later of two).                               |
| `split-`         | Unit AFTER its armour split.                                                        |

## Names in `splits/`

`splits/<job>/before/` and `splits/<job>/after/` hold the same units before and after that job.
In `splits/follow/`, `before46` and `after46` are the IS-2 family before and after the nose value change
(owner "46.1 a": 117.4 -> 94.7).

| Job      | Units                                                                                      |
|----------|--------------------------------------------------------------------------------------------|
| `is`     | IS-1, IS-1 guard, IS-122, IS-122 guard, ISU-152, ISU-152 guard                             |
| `pz3`    | Panzer III J, Panzer III L, Panzer III M flamethrower                                      |
| `mix`    | Jagdpanzer IV L/48 (and SS), Hungarian Tiger (and veteran), Pz 38(t) Aufklaerer            |
| `follow` | ISU-122 and ISU-152 family, Panzer III M (and SS), IS-2 family                             |

## Which pictures match the mod now

- Use `current/`. The notes below are about the older folders only.

- Match the files as of 2026-11-30: `splits/*/after/`, `splits/follow/after46/`, `sheet-fixes/`, and the
  `split-` and `fixed-` pictures in `shown/`.
- Older state: `first-30/`, every `before` folder, and the `waiting-` pictures. Units that changed after their
  first sheet was drawn were not all redrawn; the open items file in `notes/` lists that as still to do.

Details of the values: `BALANCE.md` topics 0zt, 0zzg and 0zzh.

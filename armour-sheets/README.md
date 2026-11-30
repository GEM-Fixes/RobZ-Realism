# Armour sheets

Pictures of how the mod's armour values sit on each tank model: every armour volume drawn on the 3D model, with
the plate thickness the game reads for each face. Made with the armour view tool while the armour splits were
built (2026-11-29 and 2026-11-30). They are a reference only: no game file reads them.

Nothing here was checked in the game. The pictures show what the files say, not what a shot does.

## Folders

| Folder          | Pictures | What it holds                                                                       |
|-----------------|---------:|-------------------------------------------------------------------------------------|
| `shown/`        |       59 | Every sheet that was sent to the owner, under the name it was sent with.            |
| `first-30/`     |       26 | The first sheet batches (allied, last, light, pz3, pz4), as drawn at that time.     |
| `sheet-fixes/`  |       15 | Redraws after the sheet fixes: IS-1 / IS-122 boxes, Hetzer tracks, Aufklaerer.      |
| `splits/`       |       64 | Before and after pictures of each armour split job (is, pz3, mix, follow).          |

Many pictures in `shown/` are the same file as one in the other folders.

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

- Match the files as of 2026-11-30: `splits/*/after/`, `splits/follow/after46/`, `sheet-fixes/`, and the
  `split-` and `fixed-` pictures in `shown/`.
- Older state: `first-30/`, every `before` folder, and the `waiting-` pictures. Units that changed after their
  first sheet was drawn were not all redrawn; the open items file in `notes/` lists that as still to do.

Details of the values: `BALANCE.md` topics 0zt, 0zzg and 0zzh.

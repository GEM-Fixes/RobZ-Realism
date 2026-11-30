# RobZ damage model audit (GAZ-AA and every vehicle, gun and static weapon)

Date:    2026-11-30
Trigger: owner, 2026-11-30: "some models have weird damage models like the gaz aa in old versions"
Scope:   RobZ Realism 1.31.0 (install folder), compared with 1.30.10 (Workshop 610304528) and the base game
Status:  audit 2026-11-30; text fixes written 2026-11-30 after owner answer Set 56 (section 7).
         Not run in the game: every in-game effect below is [T].
Tags:    [V] read in the files or engine source   [I] inferred   [T] needs a game test

Files made for this audit (scratch, E:\arsenal-tmp\wave12\dmgmodels\):

| File         | What it is                                                                          |
| ------------ | ----------------------------------------------------------------------------------- |
| dmgcheck.js  | the check script, all units, writes faults.tsv and units.json (about 45 s)          |
| faults.tsv   | every row: sev, unit, folder, model, check, volume, origin, tag, fix, evidence, def |
| units.json   | per unit: parts, volumes, bone, part, area, effective mm, size                      |
| patch-dmg.js | text-side fixes (section 6), run on the mod 2026-11-30 (section 7)                  |
| old1310\     | 1.30.10 files used for the old-versus-current compare                               |
| van\         | base game car.inc and car.ext used for the compare                                  |

Run the check (one line, from any folder; the script sets TEMP, TMP, TMPDIR and ARSENAL_CACHE to E:\arsenal-tmp):

    node E:/arsenal-tmp/wave12/dmgmodels/dmgcheck.js

Options: `--only a,b` (print rows, no file write), `--dump name` (unit facts as JSON),
`--overlay <dir>` (read patched def copies from <dir>, used to test patch-dmg.js).


## 1. How a hit becomes damage (the rules the checks use)

| Rule                                                              | Source                                     | Tag |
| ----------------------------------------------------------------- | ------------------------------------------ | --- |
| A volume breaks the part named by its {component}, else the part  | eGameEntityVolume.cpp:167                  | [V] |
| named like its first tag                                          |                                            |     |
| If no part has that name the hit breaks no part (m_part null)     | eGameEntityVolume.cpp:167                  | [V] |
| A def volume the model does not have is dropped without a message | eGameEntityVolumes.cpp:170-176             | [V] |
| A volume at 0 mm that bullets and blasts can hit only gives the   | eGameEntityVolumes.cpp:179-195             | [V] |
| log line "Incorrect thickness"                                    |                                            |     |
| Volume ables default to visible bullet throwing obstacle contact  | eGameEntityVolume.cpp:70-82, eVolume.h:137 | [V] |
| blast select; {disabled} = none, but not kept at spawn (see 6)    |                                            |     |
| An armour area matches the first tag, first area wins, a non-zero | eGameEntityArmor.cpp:477-487               | [V] |
| area side beats {thickness}                                       |                                            |     |
| break_armor runs only when an area takes damage 1 or more;        | eGameEntityArmor.cpp:489                   | [V] |
| volumes with no area never get it                                 |                                            |     |
| A bone ID= names the part whose broken (_x) or destroyed (_xx)    | eActorComponent.cpp:200-300                | [V] |
| look swaps that bone                                              |                                            |     |

RobZ car script (set/interaction_entity/car.inc:40-64), on any pierce of a car:

| Branch                                   | RobZ 1.31.0                                | Base game |
| ---------------------------------------- | ------------------------------------------ | --------- |
| engine volume pierced (rifle rounds too) | 30% engine broken and _burn                | 15%       |
| any volume pierced by stuff "zenite"     | 50% body broken                            | not there |
| any volume pierced by stuff "shell"      | body broken                                | not there |
| body broken                              | unit unselectable, crew gets out (208-235) | same      |

So on a RobZ car every hittable volume, even an empty or 0 mm one, is a way to kill the truck. [V] script text;
that a 0 mm volume fires {on pierce} at all is [I] (no plate to stop the round), in game [T].


## 2. GAZ-AA (the owner's example)

Only one GAZ-AA unit exists: resource/entity/-vehicle/car/gazaaa4m/gazaaa4m.def, model gaz-aaa_4m.mdl
(2010 export, model by -Georgy-), with x/gazaaa4m_x and x/gazaaa4m_xx.

### 2.1 Volumes as the game builds them

| Volume                | Shape                       | Part it breaks | Effective mm     | Note                 | Tag |
| --------------------- | --------------------------- | -------------- | ---------------- | -------------------- | --- |
| cabin                 | polyhedron                  | cabin          | 5 (area cabin)   |                      | [V] |
| body                  | polyhedron                  | body           | 8                | vol_body_plate_lower | [V] |
|                       |                             |                |                  | macro, def line 57   |     |
| bodyback              | polyhedron                  | bodyback       | 5                | area body* wins,     | [V] |
|                       |                             |                |                  | bodyback* never      |     |
|                       |                             |                |                  | reached              |     |
| engine                | polyhedron                  | engine         | 10               | above the rifle 8    | [V] |
|                       |                             |                |                  | mm at 100 m          |     |
| glass                 | polyhedron                  | none           | 0.1              | helper               | [V] |
| inventory             | polyhedron                  | none           | 0.2              | tag explosive, on    | [V] |
|                       |                             |                |                  | bone bodyback        |     |
| wheelleft1-2/right1-2 | polyhedron                  | the same wheel | 5 (area wheel)   | "wheel" macro        | [V] |
| wheelleft3/right3     | polyhedron                  | NONE           | 5                | no part, no          | [V] |
|                       |                             |                |                  | "wheel" tag          |     |
| turret                | box                         | turret         | 8                | declared twice in    | [V] |
|                       |                             |                |                  | the def (merges,     |     |
|                       |                             |                |                  | harmless)            |     |
| gun                   | box on gun_rot              | gun            | 8                |                      | [V] |
| body_gun              | cylinder 0.84 x 0.98 m      | NONE           | 0 (area body, 0) | gun pedestal         | [V] |
| shield                | polyhedron 2.7 x 2.0 x 0.95 | NONE           | 0                | no mesh drawn, see   | [V] |
|                       | m                           |                |                  |                      |     |
|                       |                             |                |                  | 2.2                  |     |

Def volumes the model does not have, dropped without a message: fuel (15 mm), cabine (typo of cabin, 8 mm,
component body), turret1, turret2, gun_rot (15 mm). [V]

### 2.2 What is weird, in game terms

| #   | Fault                                                                                              | Tag       |
| --- | -------------------------------------------------------------------------------------------------- | --------- |
| a   | Invisible "shield" volume: the old cargo sideboards. In the mdl the bone shield has its VolumeView | [V] data  |
|     | line commented out, so nothing is drawn, but the 2.7 x 2.0 x 0.95 m volume above the bed stays. It | [I] path  |
|     | is                                                                                                 |           |
|     | 0 mm, has no part and no area. Rounds through the empty air above the bed hit it; through car.inc  | [T] game  |
|     | any                                                                                                |           |
|     | shell then breaks the body (truck out, crew bails) and an AA "zenite" round does so half the time. |           |
| b   | body_gun (gun pedestal) is 0 mm, no part. Same script path as (a), smaller.                        | [V] / [T] |
| c   | Rear wheels wheelleft3 / wheelright3 break no part and carry no "wheel" tag, so they never break   | [V]       |
|     | and                                                                                                |           |
|     | the mine and wheel scripts skip them. Their bones already say ID=wheelleft2 / wheelright2.         |           |
| d   | No fuel volume in the model: the def fuel (15 mm) is dropped, FuelBag "fuel" has nothing to hit,   | [V]       |
|     | so                                                                                                 |           |
|     | the fuel tank can not be shot.                                                                     |           |
| e   | "cabine" (typo) and turret1, turret2, gun_rot: dead def blocks, no effect.                         | [V]       |
| f   | armor_medium on a truck looks odd but has no effect: in car.ext the light, medium and fuel macros  | [V]       |
|     | give                                                                                               |           |
|     | the same areas (their arguments are only used in commented lines, car.ext:124-274).                |           |
| g   | Plates 5-10 mm are in line with the base game ZiS-5 (7 / 3 / 6). Not a fault.                      | [V]       |
| h   | The _xx wreck is 4.4 m wide, an outlier (already in robz-vehicle-quirks.tsv:2240).                 | [V]       |

Already listed in robz-vehicle-quirks.tsv:758-764, 2220, 2240: the dropped def volumes, duplicate bones visor and
fxfire1, the glass volume off its mesh, the _xx width.

### 2.3 Old version (1.30.10) against the current tree (1.31.0)

| File                              | Change from 1.30.10 to 1.31.0                                                 |
| --------------------------------- | ----------------------------------------------------------------------------- |
| gaz-aaa_4m.mdl, all .vol, _x, _xx | byte-identical                                                                |
| gazaaa4m.def                      | macro reformatting only (body volume became vol_body_plate_lower, volumes.inc |
|                                   | include)                                                                      |
| car.ext                           | robz/armor.inc include, inbody and highlights_mto volumes added (no effect on |
|                                   | the GAZ volumes)                                                              |
| car.inc, vehicle.inc, vehicle.ext | cut_part renamed cut_part_v2; no damage logic change                          |

Answer: the GAZ-AA is still odd in 1.31.0, for the same causes as in 1.30.10 (a to d above). [V]
Not compared: Workshop 3449886519 "godny implementation" and the folder robz realism mod 1.31.0_loose-before-20261128.


## 3. The checks

| Check               | Flags                                                                      | Sev          |
| ------------------- | -------------------------------------------------------------------------- | ------------ |
| HIDDEN_VOL          | hittable volume on a bone that draws no mesh, over half of it in empty air | 4            |
| ZERO_PLATE          | hittable volume at 0 mm on all six sides                                   | 1-4          |
| WRONG_PART          | volume of one kind breaks a part of another kind (body breaks engine)      | 4 (static 1) |
| VOL_NO_PART         | volume named for a part the def never declares                             | 1-3          |
| PART_NO_VOL         | wheel, track or engine part that no hittable volume maps to                | 3 (static 1) |
| MESH_NO_VOL         | drawn mesh of 0.5 m or more with under 25% inside a hittable volume        | 1-3          |
| VOL_OVERSIZE        | volume sticks out more than 0.3 m past the whole mesh                      | 3            |
| DEF_VOL_DROPPED     | def volume the model lacks (2 when nothing of that kind is left)           | 1-2          |
| NO_ENGINE_VOL       | no hittable engine volume                                                  | 2            |
| NO_RUNNING_GEAR_VOL | no hittable wheel or track volume                                          | 2            |
| RIFLE_ENGINE_KILL   | car with an engine volume under the rifle 8 mm (car.inc 30% engine kill)   | 2            |
| VOL_IN_AIR          | a large share of the volume outside every mesh                             | 2            |
| SOFT_PLATE_HIGH     | car volume over 25 mm                                                      | 2            |
| WHEEL_NO_TAG        | wheel volume with a part but no "wheel" tag                                | 2            |
| VIEW_PART_MISMATCH  | bone ID= part differs from the part the hit breaks                         | 1 [I]        |
| RULE_ZERO_PLATE     | 0 mm highlights_mto or detailN: markers by the mod rules (List A)          | 0            |
| RULE_NO_PART        | spaced plates, skirts, spares, mantlet etc. with no part: by the mod rules | 0            |

Helpers (glass, window, inventory, inbody, ram, crew, emit and the like) are left out of the part checks.


## 4. Results: fault types with counts

636 units walked (every -vehicle folder except ammo_box, airdrop, off_map and the x folders), 2484 rows,
597 units with at least one row. Origin: "mod" = the mod changed a base game unit and the base game unit does not
have the fault; "mod-only" = unit not in the base game (ported or made for the mod); "vanilla" = the same fault is
in the base game unit.

| Check               | Max sev | Rows mod | Rows mod-only | Rows vanilla | Units mod | Units mod-only | Units vanilla |
| ------------------- | ------- | -------- | ------------- | ------------ | --------- | -------------- | ------------- |
| HIDDEN_VOL          | 4       | 0        | 4             | 0            | 0         | 4              | 0             |
| WRONG_PART          | 4       | 2        | 1             | 6            | 2         | 1              | 2             |
| ZERO_PLATE          | 4       | 19       | 301           | 137          | 10        | 132            | 65            |
| VOL_NO_PART         | 3       | 4        | 155           | 78           | 4         | 74             | 40            |
| PART_NO_VOL         | 3       | 0        | 68            | 65           | 0         | 37             | 30            |
| MESH_NO_VOL         | 3       | 27       | 236           | 120          | 19        | 101            | 69            |
| VOL_OVERSIZE        | 3       | 0        | 13            | 2            | 0         | 11             | 1             |
| DEF_VOL_DROPPED     | 2       | 320      | 156           | 125          | 122       | 87             | 60            |
| NO_ENGINE_VOL       | 2       | 0        | 7             | 1            | 0         | 7              | 1             |
| RIFLE_ENGINE_KILL   | 2       | 0        | 6             | 3            | 0         | 6              | 3             |
| VOL_IN_AIR          | 2       | 0        | 5             | 2            | 0         | 3              | 1             |
| NO_RUNNING_GEAR_VOL | 2       | 0        | 0             | 1            | 0         | 0              | 1             |
| VIEW_PART_MISMATCH  | 1       | 27       | 76            | 53           | 24        | 53             | 44            |
| NO_MODEL            | 1       | 2        | 0             | 0            | 2         | 0              | 0             |
| RULE_ZERO_PLATE     | 0       | 224      | 10            | 0            | 224       | 10             | 0             |
| RULE_NO_PART        | 0       | 78       | 71            | 79           | 78        | 67             | 75            |
| SOFT_PLATE_HIGH     | -       | 0        | 0             | 0            | 0         | 0              | 0             |
| WHEEL_NO_TAG        | -       | 0        | 0             | 0            | 0         | 0              | 0             |

Rows by severity: sev 4: 12, sev 3: 110, sev 2: 239, sev 1: 1661, sev 0 (right by the mod rules): 462.

Reading the table:
- The worst faults (sev 3-4) are almost all in mod-only units: models that came from other mods or old ports.
- DEF_VOL_DROPPED "mod" rows are mostly RobZ macros that declare volumes some models do not have (inbody,
  highlights_mto from car.ext). They do nothing in game; they are noise, not damage faults.
- RULE_ZERO_PLATE (234) is the RobZ marker volume highlights_mto at 0 mm: right by the mod rules
  (robz-small-plates-study.md List A). It can still be hit and still fire {on pierce} [I], see open item in 9.
- MESH_NO_VOL sev 1 rows are mostly small parts (tools, lamps, racks): normal. Sev 3 rows are hull, wheel and
  engine meshes with no volume behind them.


## 5. Worst units first

Score = sum over checks of a weight for the check's worst row (sev 4 = 10, 3 = 5, 2 = 2, 1 = 0.5) plus 0.1 per
extra row. Sev 0 rows do not count.

| #   | Unit              | Kind   | Origin   | Score | Main faults                                                    |
| --- | ----------------- | ------ | -------- | ----- | -------------------------------------------------------------- |
| 1   | gazaaa4m          | car    | mod-only | 27.6  | hidden 0 mm shield, 0 mm body_gun, rear wheels no part, no     |
|     |                   |        |          |       | fuel volume                                                    |
| 2   | bredasafat77_stan | cannon | mod-only | 20.7  | mgun cylinder 0.97 m, 0 mm, on a bone with no mesh (92% in     |
|     |                   |        |          |       | empty air)                                                     |
| 3   | as423             | car    | mod-only | 15.5  | body4 breaks the engine part; turret 0 mm; turret and gun      |
|     |                   |        |          |       | volumes with no part                                           |
| 4   | np_sdkfz251_16    | btr    | mod-only | 12.5  | shield_flamml and shield_flammr at 0 mm (each twice in the     |
|     |                   |        |          |       | rows)                                                          |
| 5   | guzzi-sa500       | car    | mod-only | 12.5  | body 0.45 m past the mesh; part wheel3 with no volume          |
| 6   | np_sdkfz234_3     | btr    | mod-only | 12.1  | hull meshes body, body_lside, body_rside, body2 with almost no |
|     |                   |        |          |       | volume behind them                                             |
| 7   | dshk_stank        | cannon | mod-only | 12.0  | barrel 1.57 m at 0 mm; wheel volumes wheell / wheelr           |
| 8   | dodgewc55         | car    | vanilla  | 11.4  | wheel volumes wheell1..wheelr2 break no part; the wheel parts  |
|     |                   |        |          |       | have no volume                                                 |
| 9   | panhard_rom       | btr    | mod-only | 11.4  | same wheel naming fault as dodgewc55                           |
| 10  | fiataa35          | car    | mod-only | 11.2  | no engine volume (engine never breaks); gun_rot volume with no |
|     |                   |        |          |       | part                                                           |
| 11  | m149, m149_vet    | tank   | mod-only | 11.0  | gun cylinder 4.23 m on a bone with no mesh (83% in empty air), |
|     |                   |        |          |       | 15 mm                                                          |
| 12  | ba11              | btr    | vanilla  | 10.9  | wheel volumes wheellleft3 (typo) and wheelr1 break no part     |
| 13  | np_sdkfz250_7     | btr    | mod-only | 10.8  | wheel volumes wheelleft1 / wheelright1, parts wheelleft /      |
|     |                   |        |          |       | wheelright                                                     |

Other groups worth a look (sev 3):
- Gun volumes past the muzzle: m115 and m115_vet 2.29 m, jagdpanzer_iv_l48 and _ss 1.19 m, pz3j 0.93 m,
  bl72 0.72 m, t34_42 and t34_42m 0.54 m. Shots in front of the muzzle hit the gun.
- Rear wheels that never break: isuzutx40 family and mk2daimler family (wheel 3, base game), guzzi-sa500.
- Engine never breaks: fiat35 family (6 units, no engine volume), pzkpfw756 engine2, sdkfz303 (base game).
- Visible hull with no volume: np_sdkfz234_1/3/4, sdkfz234 and _ger2 (body sides), blitz3_6 family (bodyback
  25% covered), 17cm_kanone and morser18 (body2), np_52k family (body1_left), stug4g and brummbar_early
  (engine_cover3), kv85 (body_part, base game), np_bm31 (wheel_rep).
- Rifle rounds kill the engine (engine volume under 8 mm, car.inc 30%): bm8-48, botond, botond2, fiat626 family
  (mod-only); zis5 family (base game numbers, RobZ raised the chance from 15% to 30%).


## 6. patch-dmg.js (text-side fixes with one clear fix)

    node E:/arsenal-tmp/wave12/dmgmodels/patch-dmg.js <mod root> [--dry] [--live] [--orig <dir>] [--only 56.1,..]

Each def is read and written as latin1 bytes (cp1251 comments stay byte-exact), the file own line ending is kept,
each anchor line must be there exactly once, the original goes to the --orig folder, and each added block starts
with a dated comment that quotes the owner answer. Only lines are added; no existing line is changed. The mod folder
is refused without --live. A second run skips every edit already in place. Files other jobs own are never written.

How a def line turns a model volume off (settles the earlier [I] on {disabled}):

| Fact                                                                   | Source                           | Tag |
| ---------------------------------------------------------------------- | -------------------------------- | --- |
| A def {volume "x"} block and the model {Volume "x"} block are one      | eGameEntitySerialize.cpp:399-406 | [V] |
| volume: the reader looks the name up first and reads the new block     |                                  |     |
| into it, whichever comes first                                         |                                  |     |
| {able clear} sets every able bit to 0                                  | eBitsetIO.h:9-12                 | [V] |
| The able bits are copied to every spawned unit                         | eGameEntityVolume.cpp:57,        | [V] |
|                                                                        | eGameEntitySerialize.cpp:156     |     |
| {disabled} is NOT copied to a spawned unit (the copy keeps only        | eGameEntityVolume.cpp:53-60      | [V] |
| "centered"), so a def {disabled} would be lost at spawn: not used      |                                  |     |
| Bullets and blasts only hit a volume whose able bit is set and that is | eVolume.h:137                    | [V] |
| not disabled                                                           |                                  |     |

So the GAZ shield and the Breda mgun are turned off with {able clear}, not {disabled}.


## 7. Written 2026-11-30 (owner answer Set 56: "56.1 sure / 56.2 a / 56.3 a")

Nine def files in robz realism mod 1.31.0\resource\entity\-vehicle\, 22 volume lines added, nothing removed.
Originals: E:\arsenal-tmp\wave12\dmgmodels\orig\ (same relative paths). Line list: changes56.tsv. Not run in the game.

| Answer | Def (folder/name)          | Lines added (volume -> what it does now)                                   |
| ------ | -------------------------- | -------------------------------------------------------------------------- |
| 56.1   | car/gazaaa4m               | shield {able clear}: the invisible sideboard volume is gone for every shot |
|        |                            | wheelleft3 / wheelright3 -> parts wheelleft2 / wheelright2, tag "wheel"    |
| 56.2   | car/gazaaa4m               | body_gun {thickness 8} {component "body"}: 8 mm body plate, part body      |
|        |                            | (its bone already says ID=body)                                            |
| 56.1   | btr/panhard_rom            | wheell1 / wheelr1 / wheell2 / wheelr2 -> wheelleft1 .. wheelright2         |
| 56.1   | car/dodgewc55              | same as panhard_rom (base game fault in a def the mod ships)               |
| 56.1   | btr/ba11                   | wheellleft3 -> wheelleft3, wheelr1 -> wheelright1 (base game fault)        |
| 56.1   | btr/np_sdkfz250_7          | wheelleft1 / wheelright1 -> parts wheelleft / wheelright                   |
| 56.3   | tank_heavy/pzkpfw756       | engine2 -> part engine (on the engine bone, engine area, 40 mm)            |
| 56.3   | btr/type93scout            | engine2 / engine3 (engine doors) -> part engine (base game fault)          |
| 56.3   | cannon/bredasafat77_stan   | mgun {able clear}: hidden 0 mm cylinder with no part, off for every shot   |
| 56.3   | btr/np_sdkfz251_1/..251_16 | shield_flamml / shield_flammr {thickness 15}: 15 mm like the shield plate  |
|        |                            | of this unit instead of 0 mm                                               |

Notes on the write:
- All nine files keep CRLF (every line checked). git ls-files --eol: i/lf w/crlf attr/text=auto for all nine.
- panhard_rom.def carries the Windows hidden attribute. A plain create-and-truncate write was refused (EPERM); the
  script now writes in place (open r+, write, truncate), which keeps the attribute. The first try wrote nothing.
- GAZ cabine was NOT renamed (see section 8). A literal rename to cabin would make cab hits break part body (truck
  out, crew bails) instead of part cabin (car.inc:209-236 crew and smoke logic), and the cabin area 5 mm overrides
  its 8 mm anyway. The block stays dead, as before.
- np_sdkfz251_16 has a second def in car/np_sdkfz251_1/; the engine loads the btr copy [I] (entity index), so only
  that one was written. The car copy is listed in held56.tsv.

dmgcheck before and after (whole tree, 636 units; no new row appeared, 38 rows gone):

| Check        | Before | After | Change |
| ------------ | ------ | ----- | ------ |
| HIDDEN_VOL   | 4      | 2     | -2     |
| ZERO_PLATE   | 457    | 450   | -7     |
| VOL_NO_PART  | 237    | 220   | -17    |
| PART_NO_VOL  | 133    | 121   | -12    |
| other checks | same   | same  | 0      |

| Sev | Before | After | Change |
| --- | ------ | ----- | ------ |
| 4   | 12     | 4     | -8     |
| 3   | 110    | 81    | -29    |
| 2   | 239    | 238   | -1     |
| 1   | 1661   | 1661  | 0      |
| 0   | 462    | 462   | 0      |

Sev 4 left: as423 body4 breaks the engine (owner choice), dshk_stank barrel 0 mm (armour value), m149 and
m149_vet hidden gun cylinder (model work). Held list with reasons: held56.tsv (89 rows). What the player sees per
unit: E:\arsenal-tmp\wave12\dmgmodels\dmg.records.md.


## 8. Held (not written), grouped by reason

| Reason                                    | Units                                                                   |
| ----------------------------------------- | ----------------------------------------------------------------------- |
| Model work: no volume for the part        | fiat35 family (6) and fiataa35 engine; isuzutx40 family (6) and         |
|                                           | mk2daimler family (3) rear wheel 3; guzzi-sa500 wheel3; sdkfz303 engine |
|                                           | and tracks; gazaaa4m fuel                                               |
| Model work: mesh with no volume behind it | np_sdkfz234_3/4, sdkfz234 (+_ger2), blitz3_6 family (5), 17cm_kanone,   |
|                                           | morser18, np_52k family (3), stug4g (+_vet), brummbar_early, kv85       |
|                                           | (+_guard), land_mattress, np_bm31                                       |
| Model work: volume past the mesh          | m115 (+_vet), bl72, jagdpanzer_iv_l48 (+_ss), pz3j, t34_42 (+42m) gun;  |
|                                           | ss-d, ss-ki (+_single) forks; guzzi-sa500 body                          |
| Model work: hidden, but the only gun vol  | m149, m149_vet                                                          |
| Armour value to pick                      | dshk_stank barrel (no plated gun volume in the unit to copy from)       |
| Owner choice                              | as423 body4 (engine bone, maybe the engine deck); m4a3m (+_eng,         |
|                                           | _eng_single) roller drums wheel / wheel_work (no roller part); GAZ      |
|                                           | cabine rename; np_sdkfz251_16 car-folder duplicate def                  |
| File owned by another job                 | np_sdkfz234_1 (also model work)                                         |
| Dead blocks, no effect                    | GAZ turret1, turret2, gun_rot                                           |

Model changes in short (binary, NOT written): the GAZ shield Volume block could also be deleted from the mdl; a GAZ
fuel volume; move or shorten the gun cylinders above; add the engine, wheel 3, hull and body side volumes above.


## 9. Limits of this audit

- Not run in the game. No hit was fired; every "this kills the truck" line is from the script text.
- Geometry checks use mesh boxes per bone, not the exact mesh surface: VOL_IN_AIR, HIDDEN_VOL and MESH_NO_VOL
  can be off for odd shapes [I]. The Breda mgun turn-off rests on that check.
- 2 units (marder_3m, marder_3m_ss) gave NO_MODEL: the model was not found through the entity index.
- SOFT_PLATE_HIGH and WHEEL_NO_TAG found nothing; the GAZ rear wheels showed as VOL_NO_PART instead.
- Static guns with wheell / wheelr volumes (2cm_flak38, pak36, qf2, qf6, k61 and 20 more, sev 1): not written.
- Machine gun AP rounds against the 10 mm GAZ engine were not checked.
- Workshop 3449886519 and the _loose-before-20261128 folder were not compared.


## 10. Open [I] and [T] items

| Item                                                                                                 | Tag     |
| ---------------------------------------------------------------------------------------------------- | ------- |
| A round through a 0 mm volume fires {on pierce} (all ZERO_PLATE rows still open)                     | [I] [T] |
| Before the fix a shell through the GAZ shield broke the body; zenite 50%                             | [T]     |
| highlights_mto (0 mm, component engine, car.ext:282-285) can be hit and so can roll the engine break | [I] [T] |
| {able clear} in the def turns the GAZ shield and the Breda mgun off in game                          | [T]     |
| The remapped wheels break and show the broken wheel; engine2/3 hits now damage the engine            | [T]     |
| GAZ body_gun hits now damage part body; a body break disables the truck as before (car.inc:208-235)  | [T]     |
| np_sdkfz251_16: the engine loads the btr copy of the def, not the car copy                           | [I]     |
| Breda mgun is mostly outside the drawn mesh (mesh-box geometry)                                      | [I]     |
| VIEW_PART_MISMATCH rows: the broken look shows on a different part than the one hit                  | [I]     |


## 11. Set 57, written 2026-11-30

Owner answers: "57.1 adjust it properly either direction", "57.2 add realistic shears and thicknesses to that and
the t34m", "57.3 a". Seven game files written by E:\arsenal-tmp\wave13\set57\tools\patch57.js (latin1, CRLF, exact
replace, each anchor once, second run changes nothing; git ls-files --eol w/crlf for all seven). Originals:
E:\arsenal-tmp\wave13\set57\orig\. Records: set57.records.md, changes57.tsv, held57.tsv (same folder). Not run in
the game.

| Answer | File                                   | Change                                                            |
| ------ | -------------------------------------- | ----------------------------------------------------------------- |
| 57.1   | car/as423/as423.def                    | body4 component engine -> body, 15 mm kept. body4 fills the box   |
|        |                                        | of engine.ply (the engine deck) above the engine box: a hull      |
|        |                                        | plate, as on sdkfz222/223, ha-to, jagdpanzer_iv [V]               |
| 57.2   | tank_medium/m4a3m/m4a3m, _eng,         | wheel_work 150 -> 76 mm, wheel 1500 -> 76 mm, both part roller;   |
|        | _eng_single .def                       | new part roller (RepairTime 30). T1E3 disc 3 in [I]               |
| 57.2   | tank_medium/t34m/t34m_body.inc         | roller 150 -> 30 mm, part roller; new part roller. PT-3 disc      |
|        |                                        | estimate from its 4.8 t weight [I]                                |
| 57.2   | set/interaction_entity/tank.inc        | block mine_exploder: blast wear (energy 2+, 1 in 10 breaks the    |
|        |                                        | roller) [I]; roller broken = tag robz_roller_off, drums hidden,   |
|        |                                        | drum volumes off; repair puts them back; 3 alerts (robz_roller_*) |
| 57.3   | cannon/dshk_stank/dshk_stank.def       | barrel 0 -> 7 mm, part gun: the 7 mm gun volume of the other MG   |
|        |                                        | stands (armor_medium gun area; bredaM31, browning_m2hb, maxim)    |

Held (held57.tsv): a broken roller still sets mines off at once (mine_effector reads the fixed description props,
eIA_If.cpp:463-478, engine work); push arm thickness (no figure); no broken roller mesh and no PT-3 frame volume
(model work); one thickness for all sides of the drums; the as423 deck figure (sources say 3, 8.5 or 17 mm).

dmgcheck before and after (whole tree, 636 units): 2447 -> 2443 rows. Gone 9: as423 WRONG_PART body4 (sev 4),
dshk_stank ZERO_PLATE and VOL_NO_PART barrel (sev 4, 1), m4a3m family VOL_NO_PART wheel / wheel_work (6, sev 3).
New 5: WHEEL_NO_TAG wheel_work on the three m4a3m defs (sev 2, checker false positive: a tank drum, and a "wheel"
tag would make the move off swap turn the working drum on), VIEW_PART_MISMATCH as423 body4 and dshk_stank barrel
(sev 1, bone ID= in the mdl). ialint: no finding in the new block, flag table 120 of 128 as before.

Open [I] and [T]: deck hits now reach the engine only through the engine box [T]; a piercing hit on a roller volume
breaks part roller and fires {on break} [I] [T]; blast energy 2 is about an anti-tank mine on the drum [I] [T];
{bone hide} of a bone the unit lacks is harmless (the old spawn line already did it on t34m) [I]; the repair crew
reaches a roller whose volumes are off (eRepair.cpp:267-298 picks the volume without testing its ables) [I] [T].

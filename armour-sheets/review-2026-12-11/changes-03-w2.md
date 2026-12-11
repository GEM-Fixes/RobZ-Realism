# Wave 28 model fix, batch 03 second wave: owner answers of 2026-12-11 (A1..A11)

Before state = the files after wave 1 (changes-03.md, changes-03b.md; their edits kept, none re-decided).
Instructions: E:\arsenal-tmp\wave28\FIX\WAVE2.md. Nothing was run in the game. Nothing committed. No x files,
shared files, mantlets or turret .vol files touched; staghound_mk3 not touched.
Backups: E:\RobZ Realism\backups\modelfix\03-w2\ (20 files). Before json: E:\arsenal-tmp\wave28\FIX\03-w2\before\.
After sheets: armour-sheets\review-2026-12-11\after\btr\<name>.png (23 defs redrawn, all ok).
Model units 20 per metre. All files under resource/entity/-vehicle/btr/. Every edit carries a comment
`; 2026-12-11 owner: "<words>": <what, why, source>. Was: <old>`.

## Fixes

| ans | unit (defs)                     | old -> new                               | [I] | measure / source            |
|-----|---------------------------------|------------------------------------------|-----|-----------------------------|
| A1  | sdkfz301wanze                   | gun_breech 25 (area gun, box at origin)  | [I] | BREECH.md step 6; launcher  |
|     |                                 | -> ("robz_breech_none"), not hit         |     | rack only, no breech        |
| A1  | steyr_rso                       | as above -> robz_breech_none             |     | unarmed tractor (W0139)     |
| A1  | t20, t20_fin                    | as above -> robz_breech_none             |     | DT hull MG only (W0141)     |
| A1  | universal_carrier               | as above -> robz_breech_none             |     | Bren only                   |
| A1  | universal_carrier_ptrs          | as above -> robz_breech_none             | [I] | Bren + PTRS rifle: no gun   |
| A1  | wasp                            | as above -> robz_breech_none             | [I] | flame gun, no breech (W0149)|
| A8  | t20, t20_fin                    | engine t(10 10 10 7) -> t(5 5 5 5)       | [I] | interior true in before json|
| A8  | sdkfz301wanze                   | engine t(10 10 10 10) -> t(5 5 5 5)      | [I] | interior true               |
| A8  | universal_carrier, _ptrs, wasp  | engine 25 (area, W0146) -> 5 (own line)  | [I] | interior true               |
| A8  | panhard_rom                     | engine 10, rear 15 -> 5 all faces        | [I] | interior true               |
| A8  | sdkfz250_11                     | engine 10 -> 5                           | [I] | interior true               |
| A8  | sdkfz251_1, _single, _late,     | engine 10 -> 5 (sdkfz251_1_body.inc:80,  | [I] | interior true               |
|     | _late_single, _late_ss          | sdkfz251_1_late_body.inc:80)             |     |                             |
| A8  | sdkfz251_1_stuka                | engine 10 -> 5                           | [I] | interior true               |
| A8  | sdkfz4                          | engine 8 ([G] GoH engine1) -> 5          | [I] | interior true               |
| A9  | panhard_rom (2 lines), sdkfz222 | def `{Volume "Gun"` -> `"gun"`           |     | names are lower-cased tags  |
|     | sdkfz232, sdkfz234, 234_ger2,   | (no value change, avdiff 0 rows)         |     | (gem/core/eTag.cpp:52-76)   |
|     | sdkfz250_11, sdkfz4, sdkfz8     |                                          |     |                             |
| A6  | panhard_rom                     | turret MG: none -> mgun1 6 (W1139)       | [I] | box fitted to mgun.ply      |
| A6  | staghound, staghound_e1         | none -> mgun1 6 (coax), mgun2 6 (hull    | [I] | mgun1.ply / mgun2.ply       |
|     |                                 | ball MG)                                 |     |                             |
| A6  | t20, t20_fin                    | DT hull MG: none -> mgun1 6 (W1100/1101) | [I] | mgun.ply barrel part        |
| A6  | sdkfz232                        | coax MG 34: none -> mgun1 6              | [I] | coaxial_mgun.ply            |
| A6  | sdkfz234, sdkfz234_ger2         | coax MG 42 muzzle: none -> mgun1 6       | [I] | mgun.ply (8 cm muzzle stub) |

### Per unit: what was done, x file follow-up

- A1 no main gun: `("robz_breech_none")` placed after the class macro line; the gun_breech 0.5 m box at the
  model origin read 25 (area gun, tank_unarmed.ext) and could be hit; now no target, able clear (not hit, no
  blast). Wanze 8.8 cm Raketenwerfer rack, PTRS rifle and Wasp flame gun counted as no main gun [I].
  x follow-up: none (wreck defs do not call the class macros; no wreck names gun_breech in this batch).
- A8 engine 5: every target was an engine box with no pixel in any of the 6 views (armorview interior true in
  the before json), so the owner rule for enclosed engines applies. 5 = light-armour engine figure [I], same as
  the 234 engine deck (W0105). Kept as they are, faces are outer plates: sdkfz222, 223, 232, 234 / ger2, 7_2,
  staghound / e1, zgkw303f; already soft figures: steyr_rso (1.5), sdkfz7 (1.5), sdkfz8 (2).
  panhard_rom: its `{thickness 10` opened a block with `{rear 15}`; now `{thickness 5` with the rear line
  commented out (all faces 5). x follow-up: the _xx wreck defs that carry their own engine figures
  (t20_xx, panhard_rom_xx, sdkfz250_11_xx, sdkfz251_1*_xx, sdkfz4_xx, wanze_xx, carrier / wasp _xx) can take 5.
- A9: only def text changed; the volume names in the mdls of this batch are already lower case. `{component
  "Gun"}` lines left as they are (component names are strings, not volume tags). x follow-up: rename any "Gun"
  volume in the _x / _xx defs and mdls of these units.
- A6 MG barrels: def-level volumes (`{Volume "mgunN" {Box L W H} {Bone b} {Position x y z} {thickness 6}}`),
  box measured from the barrel part of the MG mesh in bone space (meshprof.js), no component (the MG has no
  hit-point part; the box only stops rounds). Precedent: ba11 / mk2daimler mgun1 6. sdkfz232.mdl lives in the
  game pak, so the box is in the def, not a mod copy of the mdl. All new boxes found their bones and are not
  interior (seen outside the hull). The 234 box is a short muzzle stub (0.08 m) where the barrel leaves the
  gun mantle. x follow-up: wrecks optional (barrel boxes on wrecks change nothing in play).

## Rows not done and why

| ans | rows / units                         | why                                                         |
|-----|--------------------------------------|-------------------------------------------------------------|
| A1  | armed defs with a main gun           | none in this batch call new_components: the cannon cars     |
|     | (222, 232, 234, 250_11, staghound..) | include armoredcar.ext, so they have no gun_breech box      |
| A2  | W0093 W0128 W0134 W0136              | 0 open: all done in wave 1 (changes-03.md / changes-03b.md) |
| A3  | -                                    | no gun_breech reading 0 in this batch                       |
| A4  | zgkw303f body 20, engine 15 / 20     | keep: CARVALUES verdict (armoured Flak carrier hull)        |
| A5  | -                                    | note only; no gun carriage in this batch                    |
| A6  | sdkfz222 coax MG                     | barrel inside the gun_rot mesh, no separate barrel mesh     |
| A6  | sdkfz223                             | no MG mesh in the model                                     |
| A6  | sdkfz251 family, stuka, 250_11,      | MG bones carry no mesh in the vehicle model (the MG is a    |
|     | carriers, wasp                       | separate weapon entity); nothing to fit a box to            |
| A6  | 120mm_l50, 120mm_l50_single          | cannons: cannon worker                                      |
| A7  | -                                    | cannon worker                                               |
| A10 | -                                    | nothing to do (already F2)                                  |
| A11 | -                                    | Matilda I not in this batch                                 |
| -   | m2halftrack_2, m4a3m, L3, sdkfz303   | leftovers not in this batch                                 |
| -   | staghound_mk3                        | off limits (mantlet job)                                    |

## Questions for the owner

- A8: is 5 mm the right figure for an enclosed engine of a light armoured vehicle, or should it be lower (1.5)?
- A8: sdkfz8 engine reads 2 from its own line, above the car guide 1.5; bring it to 1.5 or keep?
- A1: Wanze rack, PTRS rifle and Wasp flame gun treated as no main gun (no breech box); agree?
- A6: MG barrels have no component (they only stop rounds, the MG cannot be knocked out by a hit); add one?
- A9: `{component "Gun"}` names left in capitals (no effect in play); rename them too?

## Seen, not in the review

- t20 / t20_fin: internal_components (0 mm, no armour value, new_components box at the origin) now shows in the
  side views through the open top, because the cleared gun_breech no longer covers it. It reads 0 and was there
  before; a place line (BREECH.md step 7) could move it down. Not changed.
- sdkfz8: the two inventory boxes sit outside the hull on the left side (wave 1 state, not changed).
- sdkfz4: the gun box (rocket rack, 3) floats above the cab; it is the Panzerwerfer rack, not a slip.

## Checks

- avdiff before / after (E:\arsenal-tmp\wave28\FIX\03-w2\avdiff.txt): only intended rows. gun_breech 25 -> not
  hit on the 7 no-gun defs; engine rows -> 5 on the 14 A8 defs; NEW mgun1 / mgun2 rows (6 mm) on panhard_rom,
  staghound / e1, t20 / fin, sdkfz232, sdkfz234 / ger2; sdkfz222 and sdkfz8 0 differences (rename only).
  Side rows: INT flag change of the cleared gun_breech (carriers) and of internal_components (t20, see above).
- defcheck (as64) on the mod: no findings on these defs (2 findings elsewhere: LAMP_GLASS_BONE_MISSING,
  flashlight.def).
- After PNGs looked at for 20 of 23 defs; sdkfz251_1_single, _late_single and _late_ss share the body inc and
  show the same avdiff as sdkfz251_1 / _late, which were looked at.
- Nothing was run in the game.

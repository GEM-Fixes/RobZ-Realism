# Wave 28 model fix, batch 03: changes for owner review (2026-12-11)

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh." Nothing was run in the game. Nothing committed. No x files changed (follow-ups per fix below).
Backups: E:\RobZ Realism\backups\modelfix\03\<path>. Model units: 20 per metre.
Measures (scratch E:\arsenal-tmp\wave28\FIX\03\js): inside.js = 180 surface samples of a box tested against the hull
skin union; scenevol.js = per-face side byte, plane group and outward normal in the world frame.
After sheets: armour-sheets\review-2026-12-11\after\btr\<name>.png.

## Fixes

| row   | unit (defs)             | old -> new                         | cl | [I] | source                          |
|-------|-------------------------|------------------------------------|----|-----|---------------------------------|
| W0093 | panhard_rom             | no ring -> ring band 15            | Q1 | [I] | mesh gap; hull side = turret 15 |
| W0097 | sdkfz232                | body1 10/f15 -> 8, right 14.5,     | H  | [I] | GoH sdkfz231 body1 + face map   |
|       |                         | top 5.5; engine rear 15 -> top 5.5 |    |     |                                 |
| W0098 | sdkfz232                | body2 10/f15 -> 8, right 14.5,     | H  | [I] | GoH sdkfz231 body2, turret      |
|       |                         | front/top/left 5.5; turret 10/f15  |    |     |                                 |
|       |                         | -> 8, front 14.5, top 5.5 (roof)   |    |     |                                 |
| W0099 | sdkfz232                | belly 15 -> 5.5 (via W0097)        | M  | [I] | scenevol.js face map            |
| W0105 | sdkfz234, sdkfz234_ger2 | engine deck 10 -> 5                | R  |     | BALANCE 234 deck 5 (wave 18d)   |
| W0110 | sdkfz251_1 x5, stuka    | inbody 2.50 -> 2.35 m, moved back  | M  |     | inside.js 0/180 outside         |
| W0111 | sdkfz251_1 x5, stuka    | floor box "body" 4 -> 8            | R  |     | BALANCE:5248 belly 8            |
| W0126 | sdkfz8                  | body1 front 14 -> 14.5             | R  |     | GoH sdkfz8_flak18.ext body1     |
| W0127 | sdkfz8                  | inventory moved onto the bed       | M  | [I] | mesh bed position               |
| W0142 | t20, t20_fin            | inventory lowered, 12 -> 0.2       | M  |     | inside.js 0/180; rule 4 (0.2)   |
| W0144 | carrier, carrier_ptrs   | inventory into body1, 3 -> 0.2     | M  |     | inside.js 0/180; rule 4         |
| W0145 | carrier, carrier_ptrs   | inbody1 width 0.60 -> 0.55 m       | M  |     | inside.js 0/180                 |
| W0149 | wasp                    | engine length 0.98 -> 0.79 m       | M  |     | inside.js 0/180                 |
| W0153 | zgkw303f                | inventory into body3, 1.30 m wide  | M  |     | inside.js 0/180                 |
| W0135 | staghound_e1            | gun2 (rocket rails) 19 -> 2        | R  |     | BALANCE rails 2; owner 108.1    |
| W0109 | sdkfz250_11             | mantlet (sPzB 41 shield) 25 -> 8   | H  | [I] | GoH sdkfz250a_11.ext:18-19, 8   |

### Per fix: what was wrong, what was done, x-file follow-up

- W0093 panhard_rom: the crew box is inside the skin, but body2 top (z 1.60 m) and the turret bottom (z 1.61 m)
  leave a 1 cm seam all round, so shots reached the crew. Added `ring` box 30 x 32 x 1.2 units on bone body
  (panhard.mdl) and `{volume "ring"}` tags body, component body, thickness 15 (panhard_rom.def). No GoH ring figure,
  so the thinner of hull upper side 15 and turret side 15 (p204_f.ext figures in this def).
  x follow-up: add the same box and def entry to the panhard x mdl / def.
- W0097 / W0098 / W0099 sdkfz232: the vols (in the game pak) carry side bytes that do not match the faces. Measured:
  body1 right = nose, top = belly, front = roof + lower side slants + rear wall, rear / bottom = upper side slopes;
  body2 right = front upper plate, front = roof, top = inner bottom, left = rear slope, rear / bottom = sides;
  turret bytes correct (the old roof 15 was the sloped front plate seen from above);
  engine top = belly, front = deck + rear plates, rear / bottom = sides (so the old
  rear 15 sat on the side plates). Slots re-valued in the def per GoH sdkfz231.ext (front 14.5, sides 8, roof /
  belly 5.5, engine 10). body1 front slot 8 and engine front slot 10 are compromises for mixed faces [I].
  x follow-up: same slot map in the sdkfz232 x def.
- W0105 sdkfz234 / ger2: engine.vol faces 2 and 3 (the deck) read the top slot; added {top 5}.
  x follow-up: sdkfz234_x def add {top 5}.
- W0110 sdkfz251_1 (5 defs) and stuka: inbody nose end stuck out of the hull. Box 50 -> 47 long, Position x -4.0 ->
  -5.5 in sdkfz251_d.mdl and sdkfz251_stukazufus.mdl (same hull box). x follow-up: same box in x mdl copies.
- W0111 same units: floor box `body` read the armoredcar.ext default 4; added {volume "body" {thickness 8}} to
  sdkfz251_1_body.inc, sdkfz251_1_late_body.inc and sdkfz251_1_stuka.def. x follow-up: same line in x defs.
- W0126 sdkfz8: body1 front 14 was a typing slip; 14.5. x follow-up: same in the x def.
- W0127 sdkfz8: inventory hung outside under the rear hull; translation -53.06 0 9.01 -> -45.46 0 16.41, now on the
  open cargo bed (x -2.85..-1.80, z 1.20..1.84 m). There is no skin over an open bed, so it still reads as outside
  in inside.js; that is the real ammunition place [I]. x follow-up: same translation.
- W0142 t20 / t20_fin: inventory stuck out above the rear hull. Box 28 6 6 -> 28 6 5, Position z 24.0 -> 18.8;
  def thickness 12 -> 0.2, the old front / rear / top / bottom 1 lines kept as comments. x follow-up: same.
- W0144 universal_carrier / _ptrs: inventory sat behind the hull (x -1.55..-1.26 m); Position x -28.9 -> -22.3;
  def 3 -> 0.2. W0145: inbody1 Box 2 12 16 -> 2 11 16. x follow-up: same in the carrier x mdl / defs.
- W0149 wasp: engine rear face outside (x -1.43 m); Box x 19.53 -> 15.8, translation x -19.58 -> -17.68 (front face
  kept, now x -1.24..-0.45 m). gun_breech in this row is Q19, left. x follow-up: same box.
- W0153 zgkw303f: inventory sat in the open gap between body3 and body5, 2 m wide; Box 9.89 39.29 12.33 ->
  9.89 26 11, Position x -14.50 -> -25.00 (inside body3 under the turret). x follow-up: zgkw303f_x mdl same box.
- W0135 staghound_e1: gun2 is the rocket rails, not a barrel; the barrel-wall pass had set 19. Back to 2.
  Box size left (one slab over both rail pairs, mesh 2.0 x 2.33 x 0.57 m). x follow-up: 2 in the x def.
- W0109 sdkfz250_11: sPzB 41 gun shield 25 -> 8 per GoH shield1 / shield2 8 [I: assumed to be the gun shield].
  x follow-up: sdkfz250_11_xx def 8.

## Rows not fixed

| row         | why                                                                                        |
|-------------|--------------------------------------------------------------------------------------------|
| W0094 W0095 | panhard single faces, mostly inner: needs a mesh tool                                      |
| W0096       | 222/223 rear 6 is the GoH figure (sdkfz222a.ext:22); corner faces are side walls           |
| W0104       | 234 / ger2 interior set: new part boxes, sdkfz234.mdl differs from 234_1; follow-up pass   |
| W0113       | Stuka rack boxes match the 28/32 cm crate mesh (1.28 x 0.33 x 0.33 m)                      |
| W0114 W0118 | gun on the rocket pack: scan wrong against the mesh                                        |
| W0150 W1082 | zgkw303f gun: scan wrong against the mesh                                                  |
| W0115       | Wanze gun 25 is an area override (shared ext): a def value does not apply; shared request  |
| W0119 W0120 | sdkfz4 matches GoH panzerwerfer42.ext (turret 10, hull 8)                                  |
| W0121       | sdkfz7 wheel names already get area wheel (armoredcar.ext:184); rename only cosmetic       |
| W0122 W0123 | sdkfz7_2 cab matches GoH; engine measured inside the hood (seam artefact)                  |
| W0125       | sdkfz8 roof faces already read 8; sloped faces are side plates                             |
| W0128 W0134 | staghound rings (Q1): gap not measured this pass                                           |
| W0136       | staghound_mk3 ring: same                                                                   |
| W0131       | staghound engine is the rear hull block (body ends x -2.44 m): needs a mesh tool;          |
|             | interior set = new parts, left                                                             |
| W0132       | staghound body.vol plane group re-side: not done this pass (vol.js work)                   |
| W0137       | staghound_mk3 turret rear / sides H lookup: not done (GoH staghound_mk3.ext not read)      |
| W0152       | zgkw303f engine is the hood armour (no hull in front of body2); interior set = new parts   |
| W0156 W0933 | 120mm_l50 gun1 / gun2 / turret are area overrides: def values do not apply; shared request |
| W0139 W0141 | gun_breech: Q19, not moved                                                                 |
| W1100 W1101 | t20 / panhard MGs: no gun volume, as in GoH; not added (new part, unknown effects)         |
| W1139       | same                                                                                       |
| W1108       | sdkfz7_2 mantlet stays turret (RULES section 4)                                            |
| W1111 W1112 | 234 gun: offset 0, length equal; overlap 0.02 is a scan artefact                           |
| W1415 W1416 | mantlet on the barrel mesh; short length is normal for a mantlet; scan wrong               |

## Q rows for the owner

| row   | question                                                                       |
|-------|--------------------------------------------------------------------------------|
| W0112 | 251 body2 / body3 belly 0.1 strips: edge or hole? test a mine under the nose   |
| W0116 | Q17: tracks 20 on soft vehicles (Wanze, Steyr RSO)                             |
| W0117 | Wanze body1 front / top 0.1: open crew space or a missing plate?               |
| W0130 | staghound turret rear top 0.1 strip: real or an edge?                          |
| W0138 | Q15: staghound_mk3 turret 50.8 hidden in every view                            |
| W0140 | Steyr RSO canvas named shield: does the name drive skirt rules; rename?        |
| W0143 | t20 0.1 strips at the lower front and top: test a rifle round                  |
| W0146 | Q7: engine / gun_breech 25 over hull 10 on carrier / wasp                      |
| W0147 | carrier 0.1 strips: plate or open space?                                       |
| W0148 | Q11: carrier / wasp lid 7 over the open crew bay                               |
| W0151 | 62.5: zgkw303f hull 20 all round (BAL:5566)                                    |
| W0154 | tank_unarmed area 25 (gun_breech / engine) on unarmed vehicles: one ext fix?   |
| W0155 | 62.7 / Q4: 120mm_l50 gun-house figure                                          |

## Requests for shared files

- Area gun 25 (tank_unarmed.ext / armoredcar.ext) reaches the Wanze launcher rack (W0115, figure would be 5 per
  BALANCE launcher shields 5 [M]) and gun_breech on unarmed vehicles (W0154).
- The ext giving 120mm_l50 its gun and turret area values (area override): barrel wall x 0.7 and the gun-house
  plates (W0156, W0933, W0155) need an area change or an opt-out.

## Seen, not in the review

- sdkfz232 vols come from the game pak, so the scrambled side bytes are vanilla; other units on the same vols
  (sdkfz231 / 263 if present) would have the same problem.
- staghound_e1 gun2 is one slab over both rail pairs and the bar between them; a two-box split needs a second name.

## Checks

- avdiff before -> after on all 19 defs: only the intended rows changed. The interior flag went false -> true
  for the panhard crew, 251 inbody, t20 / carrier inventory, carrier inbody1, wasp engine and zgkw303f inventory.
- inside.js after the edit: 0 of 180 points outside for every moved interior box. sdkfz8 inventory sits on the
  open bed, so it is outside by design. The panhard ring is a band over the seam (part of it is outer).
- sdkfz232 turret was drawn a second time after the roof-slot fix. Its turret roof now reads 5.5.
- defcheck (as64): no findings on these defs. The 2 findings are elsewhere (flashlight.def LAMP_GLASS_BONE_MISSING).
- Nothing was run in the game.

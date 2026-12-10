# Review guide, part 3: other vehicles and guns

What to look for on every sheet that is not a tank or a self-propelled gun: armoured cars, halftracks, carriers,
cars and trucks, towed guns, anti-aircraft guns, machine gun mounts, mortars, aircraft and boats.
Sheets: `E:\RobZ Realism\armour-sheets\current\`, drawn 2026-12-09. Figures are multiplayer values.
Real thicknesses below are rough ("about"); check a source before you call a small gap a fault.
Each fault below reads: **name**: what it looks like. Why it is likely wrong, and how to confirm.

## 1. Where these sheets live

| Folder         | Sheets | What is in it                                                                  |
|----------------|-------:|--------------------------------------------------------------------------------|
| `btr/`         |     87 | Armoured cars, halftracks, carriers                                            |
| `car/`         |     83 | Trucks, cars, motorcycles, rocket trucks, some `np_sdkfz251_*` halftracks      |
| `cannon/`      |    156 | Towed guns, howitzers, anti-aircraft guns, rocket launchers, MGs on wheels     |
| `mg_tripods/`  |     22 | Machine guns on tripods and ground mounts                                      |
| `mortars/`     |     17 | Mortars                                                                        |
| `airborne/`    |      5 | Aircraft: a6m_m21_86, bf109g, il-2, ju-52, p-51mustang                         |
| `marine/`      |      2 | Boats: lcvp, pg1                                                               |
| `single_only/` |      9 | Single-player copies of aircraft, guns and a boat (`*_single`)                 |

There is no train folder. Anti-aircraft guns sit in `cannon/`. One unit name can be in two folders
(`btr/np_sdkfz251_10.png` and `car/np_sdkfz251_10.png`): two different def files. Review both.

## 2. Reading marks you will need

- Each plate shows the volume name and the mm the game reads. Colours are ranked per sheet (blue thin, red
  thick), so red on a truck may mean 2 mm. Always read the number.
- Grey hatch, "no hit" or "0 mm": shells pass, or the part has no armour. Normal for glass, ram and highlight
  boxes, ballast and seats.
- Dashed blue outline tagged `i1`, `i2` ..: an interior part (engine, inventory, inbody), listed in the
  INTERIOR PARTS table at the bottom with its file and line.
- "not labelled: ..." under a view: plates too small for a label there. Find them in another view.
- Grey notes block right of the legend: "switched off in the model" (model line starts `{##`, the game skips it)
  and "named in this def, not in the model" (no shape, cannot be hit).
- Red block "PROBLEMS READING THE DATA" at the bottom: part of the data could not be read.
- Cylinders and spheres (wheels, barrels, legs) read one figure on every face. That is how the engine works.

## 3. Cars and trucks (`car/`)

**Correct sheet.** All soft skin. Typical mod values: body, cabin, bodyback and fuel 2 mm; engine about 1.5
(interior); wheels 0.5; glass 0.1; canvas cover 0.5; inventory 0.2. Real pressed steel is about 1 to 2 mm.
Good examples: `car/gmc.png`, `car/blitz3_6.png`, `car/kubel_mgun.png` (body 1.5, wheels 0.5, glass 0.1).

- **Body thicker than a few mm**: body, cabin or bodyback above about 3 mm. Rifle bullets must pass sheet
  metal. Compare with `gmc.png`; unless the real truck had an armoured cab, report it.
- **Wheels with a plate figure**: wheel labels above about 2 mm. Tyres stop nothing; mod norm 0.5.
- **Glass with a figure**: glass above 0.1. Only real armoured glass earns more.
- **Shield switched off**: `blitz3_6.png` notes "switched off in the model: shield (Volume line 480)". Fine on a
  plain truck; a fault on a gun truck whose real shield existed. Check a photo.
- **Halftrack filed under `car/`**: `car/np_sdkfz251_*` read 8 to 14.5 mm. Not a fault; judge it as section 5.

## 4. Armoured cars (`btr/`)

**Correct sheet.** Plates differ by face: front thickest, sides thinner, roof thin or open, floor thin, wheels
soft. Real, about: Sd.Kfz. 222 front 14.5, sides 8; BA-64 front 12 to 15, sides 9; M8 front 19, sides 9;
Daimler front 14 to 16, sides 7 to 10. Example: `btr/sdkfz222.png`: front 15, sides 9, lower plates 4 to 8,
turret 10 with a 0.1 top (open turret), wheels 0.5, gun 10.

- **Equal figures all round**: front, side and rear plates all one number. Real cars had a thicker front.
  Read all four side views and compare with a source.
- **Front thinner than the sides**: side labels above front labels. Slots likely swapped.
- **Wheels with plate figures**: above about 2 mm. Tyres are not armour; mod norm 0.5.
- **Open turret with a roof figure**: TOP view shows an open turret above 1 mm. Shells should pass.
- **Left and right not equal**: the same volume reads other mm in LEFT SIDE and RIGHT SIDE. Real cars were
  symmetric. Note both figures. On `sdkfz222.png` the REAR view shows body1 at 6 and at 9: check it.

## 5. Halftracks and carriers (`btr/`, some in `car/`)

**Correct sheet.** Armoured front and sides, open crew bay (top 0.1), thin floor, soft front wheels.
Real, about: Sd.Kfz. 251 and 250 front 14.5, sides 8; M2 and M3 front 12.7, sides 6.4; Universal Carrier
front about 10, sides 7. Examples: `btr/sdkfz251_1.png` (front 14.5, sides 8, bay top 0.1, floor 4, wheels 0.5)
and `btr/m3.png` (front 12.7, sides 6.4, bay top 0.1, wheels 2). Tracks read 20 mm on these and on
`np_sdkfz251_10`: a mod-wide value. Report it once if you think it wrong, not sheet by sheet.

- **Roof figure on an open bay**: TOP view shows the crew bay above 1 mm. The real bay was open.
- **Equal figures all round**: front, sides, rear all one number. Most fronts were thicker.
- **Two sheets of one vehicle disagree**: `btr/sdkfz251_1.png` floor 4, `btr/np_sdkfz251_10.png` floor 8. Same
  hull, other def; one is wrong. Report both names.
- **Soft add-on with a plate figure**: `btr/m3.png` front roller `roll` reads 15 mm. A steel drum, not armour.
- **Floor as thick as the sides**: `btr/m3.png` floor 6.4. Check whether the real floor was armoured.
- **Missing interior parts**: no INTERIOR PARTS table where siblings have one. `np_sdkfz251_10` (both folders)
  has none; `sdkfz251_1` lists engine, inbody, inventory and bay floor. Report it.

## 6. Towed guns and howitzers (`cannon/`)

**Correct sheet.** Only the shield is armour. Real shields, about: PaK 36 5; PaK 40 two spaced plates of 4;
ZiS-3 6 to 8; 6-pounder 6 to 8; heavy howitzers 6 to 10. The barrel carries a barrel-wall figure, growing with
calibre. Carriage values in the mod: trails (`standl`, `standr`) 7, wheels 4, body 10, turret parts 7.
Examples: `cannon/pak40.png` (shield 4, gun 33) and `cannon/zis3.png` (shield 8, gun 26).
Trails 7, wheels 4 and body 10 are the same on `pak40`, `zis3` and `np_ml20`: a shared file sets them. They are
plate figures on soft parts. Report the pattern once with the sheets you saw.

- **Shield missing**: no `shield` label in the FRONT view. `cannon/np_ml20.png` has none; the real ML-20 had
  one. Check a photo first.
- **Shield thicker than the real one**: well above the figures above. A 20 mm field gun shield is wrong.
- **Shield on a gun that had none**: check a photo.
- **Barrel figure missing**: no `gun` label in any view. The barrel cannot be hit or reads 0.
- **Barrel figure absurd**: thinner than the shield, or thicker than a tank plate. Compare `pak40` 33, `zis3`
  26, `np_ml20` 52.
- **Trails or wheels above the shared values**: anything above 7 / 4 on a carriage is a fault.

## 7. Anti-aircraft guns (`cannon/`)

**Correct sheet.** Shield plates (about 5 to 10), a mount, one or more barrels.
Examples: `cannon/2cm_flak38.png` (shield parts 4.5, gun 10, limber `lafet1-5` 7, wheels 0.5) and
`cannon/flak38.png` (shield_left and shield_right 5, barrels `gun1`..`gun4` 7, cross base 10).

- **Same barrel, other figure**: `2cm_flak38` gun 10, `flak38` gun1-4 at 7. Both are 2 cm barrels.
- **Model does not match the name**: `flak38` draws four barrels, like a Flakvierling, and
  `2cm_flakvierling38` exists too. Check which model each def should use.
- **Limber with plate figures**: `lafet` parts at 7 mm. A soft trailer; same question as gun trails.
- **Shield missing**: as for towed guns.

## 8. Machine gun mounts (`mg_tripods/`, MGs in `cannon/`)

**Correct sheet.** Only a shield is armour. Legs and body are thin tube and sheet.
Examples: `mg_tripods/mg42_lafette.png` (body 3, legs `stan1-3` 5, no shield, no gun volume) and
`cannon/maxim.png` (shield 6, about the real Sokolov shield; water jacket `gun` 6; wheels and body 3).
`mg42_lafette` draws `mg34_lafette.mdl`: the same real tripod, so that is fine.

- **Legs or body with a plate figure**: above about 5 mm. Tube steel should not stop bullets like a plate.
- **Shield wrong way round**: a shield where the real gun had none, or none where it had one. Use photos.
- **Shared model, other figures**: two sheets of one model read other numbers. The real mount was the same.

## 9. Mortars (`mortars/`)

**Correct sheet.** No armour: base plate, bipod, tube at a few mm. Example: `mortars/sgrw_34.png`: base,
tube `gun`, legs `noga_l`, `noga_r` and `stoika` all 5 mm.

- **One figure on every part**: one colour in the legend, as on `sgrw_34`. Not wrong for a mortar, but a sign
  the values were set in one go. Compare with the other mortars.
- **Thick base or tube**: above about 10 mm.
- **Copy differs**: a `_vet` sheet reads other mm than its base. Compare `sgrw_34` with `sgrw_34_vet`.

## 10. Aircraft (`airborne/`, `single_only/`)

**Correct sheet.** Light alloy skin, about 1 mm, armour only where the real plane had it. Real, about: Il-2
armoured tub 4 to 12; Bf 109 G pilot back plate 8, the rest skin. Mod values: control surfaces 0.5, wings 3,
cabin 0, body 5. Examples: `airborne/il-2.png` (body 5, engine 3, propeller 10) and `airborne/bf109g.png`
(body 5 on the whole fuselage, propeller 0.5).

- **Unarmoured plane as thick as an armoured one**: `bf109g` body 5 equals `il-2` body 5. The Il-2 tub was
  armour; the 109 fuselage was skin.
- **Same part, other figure**: `il-2` propeller 10, `bf109g` propeller 0.5. One rule for propellers.
- **Armoured cockpit reads 0**: `il-2` cabin 0, though the real one had armoured glass. Ask if that is wanted.
- **Single copy differs**: compare `single_only/il-2_single.png` with `airborne/il-2.png` figure by figure.

## 11. Boats (`marine/`)

**Correct sheet.** Wooden or thin steel hull. The LCVP was plywood with 1/4 inch (6.4 mm) steel on the ramp
and sides: `marine/lcvp.png` reads 6.4 on `door`, `body_l` and `body_r`. `marine/pg1.png`: body 1.5, engine and
fuel 1, a light boat; looks right.

- **Thick stern**: `lcvp` `body_rear` reads 20 mm on every face, top and bottom too. The stern was plywood;
  20 mm is three times the armoured sides. Likely a fault.
- **Ballast or seats hit**: `ballast#` or `place#` with mm figures. They should read "no hit", as on `lcvp`.

## 12. Patterns on any kind

- **One figure on all six faces** of a box whose real part had a thick front and thin sides.
- **Missing volumes**: a part from the photo (shield, gun, fuel tank) has no plate. Check the grey notes.
- **Same model, two vehicles**: the header `model:` line names the .mdl. Shared model, same figures expected,
  unless the real vehicles differed.
- **Data problems**: only `car/np_sdkfz251_10.png` and `car/np_sdkfz251_1w.png` carry a red PROBLEMS block (two
  extension files in neither mod nor game). Report the sheet; do not judge its figures until fixed.
- **0 on every face**: INDEX.md lists such volumes. Fine for glass, highlight and damage boxes; a fault for a
  body, a shield or a gun.

How to report: sheet file, view, volume name, the figure you see, the real figure and its source, and "likely
fault" or "check". Look at the sibling sheets first (`_single`, `_vet`, `_ger2`, `_guard`, `_fix`, `np_`).
If the INTERIOR table names a file and line, add it. Do not guess the fix.

## 13. Tick lists, one sheet per kind

**Car or truck**
- [ ] Body, cabin, bodyback 3 mm or less
- [ ] Wheels 0.5, glass 0.1
- [ ] Shield only if the real truck had one; grey notes checked
- [ ] Left equals right
- [ ] No red PROBLEMS block

**Armoured car**
- [ ] Front thicker than sides, both near the real figures
- [ ] Open turret top near 0; closed roof thin
- [ ] Wheels 0.5; gun has a barrel figure
- [ ] Left equals right
- [ ] INTERIOR table present

**Halftrack or carrier**
- [ ] Front and side plates near the real figures
- [ ] Open bay reads 0.1 in the TOP view; floor thin
- [ ] No plate figure on rollers or other soft add-ons
- [ ] Same figures as the other sheets of that vehicle
- [ ] INTERIOR table present; no PROBLEMS block

**Towed gun or howitzer**
- [ ] Shield present if the real gun had one, near its real thickness
- [ ] Barrel figure present and in line with the calibre
- [ ] Trails 7, wheels 4, body 10, nothing higher
- [ ] `_vet`, `_guard`, `_ger2` copies match
- [ ] Shield and gun not in the "0 on every face" notes of INDEX.md

**Anti-aircraft gun**
- [ ] Model matches the name (count the barrels)
- [ ] Barrels of one calibre read the same as on the other guns of that calibre
- [ ] Shield present and near the real one
- [ ] Limber and mount not above the shared values
- [ ] Copies (`_fix`, `_vet`) match

**Machine gun mount or mortar**
- [ ] Legs, body, base plate about 5 mm or less
- [ ] Shield only where the real gun had one, near the real thickness
- [ ] Copies (`_vet`, `_ss`, `_ger2`) match
- [ ] Same model, same figures
- [ ] No part reads above the shield

**Aircraft**
- [ ] Skin parts thin (0.5 to about 3)
- [ ] Armour only on parts the real plane armoured
- [ ] Same part, same rule as on the other planes (propeller, cabin)
- [ ] Wheels and control surfaces 0.5
- [ ] `single_only` copy matches

**Boat**
- [ ] Hull plates match the real hull (wood or thin steel)
- [ ] Armour only on the real armoured parts
- [ ] No face far above the rest without a reason (see `lcvp` stern)
- [ ] Ballast and seats read "no hit"
- [ ] `single_only` copy matches (`pg1_single`)

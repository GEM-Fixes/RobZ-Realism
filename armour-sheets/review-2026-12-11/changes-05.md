# Batch 05 model fixes, 2026-12-11 (worker 05)

Units: 17cm_kanone bm37 k18 karlthor land_mattress m1_57mm m1mortar m2a1l(_vet) m30_1938(_41) m37 m3cannon m42
(_guard) m43 m5 m8_howitzer maxim maxson(_fix) mg34_stan mg34_tower mg42_stan(_fix) mk10 mk10_single ml3 morser18
nebelwerfer41(_2) nebelwerfer42 np_m5cannon(_43) qf6 qf6_42 qf6_43 sgrw42 type1hmg_stan(_fix).
Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh". Every changed block carries a dated comment with the old value.
Edit script: E:\arsenal-tmp\wave28\FIX\05\apply.js. Backups: E:\RobZ Realism\backups\modelfix\05\.
Nothing was run in the game. Nothing committed. Model units: 20 per metre, bone frame unless said.

New mod files (mod copies of game files from e2.pak, only volume lines changed or added; the plys stay in the game
pak): -vehicle/cannon/k18/k18.mdl, -vehicle/cannon/mortars/sgrw42.mdl, -vehicle/cannon/mk10/mk10.mdl.

## Fixes made

| Row               | Unit (file, volume)                     | Cl | Old -> new                                    |
|-------------------|-----------------------------------------|----|-----------------------------------------------|
| W0227             | k18 (k18.mdl turret)                    | M  | Box 11.4 77.9 45.6 tilt -> 13.45 27.8 33.3 [I] |
| W0228             | k18 (k18.mdl new stand)                 | G  | none -> stand Box 78 120 13.7 on body, 7 [I]  |
| W1339             | k18 (k18.mdl gun_rot)                   | M  | Cyl len 79.36 at x 27.72 -> 104.2 at x 14.9   |
| W0186 W0244 W0300 | bm37 m1mortar ml3 sgrw42 (sgrw42.mdl)   | G  | no legs -> noga_l, noga_r cylinders r 0.6     |
|                   | (bm37/m1mortar/ml3/sgrw42.def)          |    | legs read 5 (mortar bipod figure)             |
| W0231             | karlthor (karlthor.mdl inventory)       | M  | y 52..66 (floating) -> y 23..37 in hull [I]   |
| W0970-W0977       | land_mattress (mdl gun)                 | G  | Box 34.73 long -> 46.26 long, front on rails [I] |
| W1006 W1007 W1010 | maxson, maxson_fix (mdl gun1..gun4)     | G  | no barrel volumes -> 4 cylinders r 1.42 l 32.6 |
| W1011 W1018-W1021 | (maxson.def, maxson_fix.def)            |    | gun area 7 -> 0, gun1..gun4 own 11            |
| W0252             | m5 (m5.def gun, gun1)                   | R  | 7 (area) -> 34                                |
| W0272             | m5 (m5.def shield area)                 | R  | 4 -> 8                                        |
| W0263             | mk10 (mk10.def gun)                     | R  | 7 (area) -> 10                                |
| W0938             | mk10_single (mk10_single.def gun)       | R  | 7 (area) -> 10                                |
| W0264             | mk10, mk10_single (mk10.mdl body)       | M  | Cyl len 19.89 -> 21.62 (to pedestal head)     |
| W1141             | m43 (m43.mdl gun)                       | M  | Cyl len 26.40 at x 20.22 -> 30.08 at x 17.95  |
| W0251             | m3cannon (m3cannon.mdl body)            | M  | Box width 23.25 -> 25.4 (meets wheels) [I]    |

### Why and source, per fix

- W0227: the k18 turret slab spanned the whole open lattice frame at the rear of the turret mesh (x 74-89, 3.9 m
  wide, sparse struts) as one solid plate. Shrunk to the dense centre (turret.ply x > 74, |y| < 14), axis-aligned.
  Reads turret 7 as before. Measured with plyslice on the game turret.ply.
- W0228: GoH 170mm_k18 is the travel model (wheels, trails, cannon_thickness 25); the AS2 model is the firing
  platform only, no wheels or trails in its mesh, so nothing to convert. Added a stand box over the platform deck of
  body.ply (x -68..10, y +-60, z -28.7..-15). Reads the stand area 7 (cannon_armor.ext:57, owner 93.2). No component,
  as lefh18 / qf6 stands. The front of body.ply (x 10..68) is low splayed outrigger struts at ground level, left
  without a volume; the deck under the box has open rails at its sides, so the 6 m width is generous [I].
- W1339: gun_rot.ply runs x -37.2..67.0 along the bone x axis; the old cylinder covered x -12.0..67.4.
- W0186 / W0244 / W0300: GoH 80mm_sgrw34 has bipod leg cylinders (body3 / body4). The AS2 sgrw42 model had none.
  Legs fitted to the stan mesh (head -2.0 +-2.1 3.4 to foot 5.37 +-8.7 -9.8), radius 0.6 (3 cm, GoH legs 0.68 at
  its scale). Value 5 = mortar bipod (owner 112.2, BAL:4537, precedent sgrw_34.def noga_l / noga_r).
- W0231: karlthor inventory (interior box) sat at y 52..66 on the body bone, above the hull box (y 1.8..39.8).
  Moved to y 30 (23..37), x and z kept. Rule 1, interior boxes inside the skin.
- W0970-W0977: the 32 launch rails (rocket24.ply, +-22.9 along the shooter axis) ran 0.53 m past the front of the
  gun box. Box lengthened 11.53 forward only (rear edge kept). Name gun kept: rocket scripts test volume "gun".
- W1006-W1021: GoH 50cal_quad_m45 has a volume per barrel; maxson had none, so barrel hits read nothing. Cylinders
  fitted to gun1..gun4.ply (x -31.4..1.1, radius 1.42). Value 11 = browning_x4 mean wall 15.1 x 0.7 (m16.def:80,
  rule 119.1). Note: W0257 (Q6, MG / car weapon gun volumes) asks the same in general; the gun scan rows for this
  unit were class G, so it was done here [I]; revert = delete the four volumes if the owner answers Q6 "no".
- W0252 / W0272: m5 is the same 3 inch M5 as np_m5cannon (np_m5cannon.def:9-16: shield plates 8, gun 34, area gun
  0). The m5 shield volumes are named shield*, so the 8 goes on the shield area.
- W0263 / W0938: the Mk 10 is the 20 mm Oerlikon; oerlikon.def:95 gun 10 (mean wall 14.8 x 0.7), BAL:1438.
- W0264: body.ply runs to z 21.62 (pedestal head); the body cylinder stopped at 19.89, so the pivot head under the
  turret stood open. The "turret" box is the gun shield (thin plate turret x 5.6..7.0); its gap below is real in
  the mesh (the shield hangs on the cradle), so it is not lowered; see W0939 question.
- W1141: gun_m43.ply barrel runs x 2.9..33.0; the cylinder covered 7.0..33.4 and ran 0.4 past the muzzle.
- W0251: the wheel inner faces are at y +-12.74 and the axle mesh runs to +-16.7; the body box ended at +-11.62.

## Checks

- After sheets: after/cannon/<unit>.png and after/single_only/mk10_single.png (one armorview run, 14 defs).
  JSON in E:/arsenal-tmp/wave28/FIX/05/json.
- avdiff before -> after: only the intended rows changed (new stand / noga / gun1-4 rows, gun 7 -> 10 / 34,
  shield 4 -> 8, karlthor inventory now interior). Shape-only fixes (k18 turret and gun_rot, land_mattress gun,
  mk10 body, m43 gun, m3cannon body) change no mm rows; bounding boxes checked in the JSON.
- Each after PNG looked at; mortar legs, maxson barrels, k18 stand drawn where the mesh is.

## x file follow-up (after owner review)

| Unit          | x files                                         | Needed                                          |
|---------------|-------------------------------------------------|-------------------------------------------------|
| k18           | x/k18_xx/k18_xx.def (+ its model if own)        | same turret box, stand box, gun_rot length      |
| sgrw42 group  | none in batch                                   | -                                               |
| karlthor      | x/karlthor_x/karlthor_x.mdl, karlthor_x.def     | inventory Position y 59 -> 30                   |
| land_mattress | x/land_mattress_xx/land_mattress_xx.mdl         | gun Box 46.26, translation 23.45 10.235         |
| maxson(_fix)  | x/maxson_x/maxson_x.mdl, x/maxson_xx/maxson_xx.mdl | add gun1..gun4; defs gun area 0, gunN 11 |
| m5            | x/m5_xx/m5_xx.mdl (def side)                    | shield area 8, gun / gun1 34, gun area 0        |
| m43           | x/m37_x/m43_x.mdl, x/m37_xx/m43_xx.mdl, m43_xx_.mdl | gun Cylinder 30.0845 at x 17.9471           |
| m3cannon      | x/m3cannon_xx/m3cannon_xx.mdl                   | body Box width 25.4                             |
| mk10          | none in batch                                   | -                                               |

## Rows not fixed and why

Scan wrong or reviewer wrong (checked on the mesh, no change):
- W0959-W0962 mortar gun "crossed / offset": gun cylinder axis (0.55, 0.835) matches the tube mesh direction, centre
  within 1 unit. Scan wrong.
- W1000 W1001 m2a1l gun2: the box is the cradle / recoil band under the barrel on the gun_rot mesh. Scan wrong.
- W1050 W1051 np_m5cannon gun: gun cylinder (x 10.3..45.3) and gun2 box (-21.2..12.8) together cover the barrel
  mesh -26.9..45.4. Scan limit.
- W1125 W1126 morser gun_rot: the box (y -8.1..-1.3, z +-6.2) matches the lower cradle on gun_rot.ply exactly; the
  scan wanted it on the barrel axis. Scan wrong.
- W1169 W1170 morser gun2: covers the upper cradle block above the barrel (gun_rot.ply y 12.4..18.4) in the rest
  pose. Scan wrong. Note: gun2 sits on bone gun, so it moves with the recoil animation; bone gun_rot would be exact.
- W1319-W1322 qf6 gun_rot polyhedron: gun_rot.vol (x -3.4..3.1, y -1.4..18.3, z -7.0..-3.3) matches the side
  bracket of the cradle (gun_rot.ply z < -3.3 spans y -0.9..18.5). Scan wrong; no mesh tool needed.
- W0248 m37/m42/m43 shield tilt: box tilt 40 deg matches the mesh wing profile (43-48 deg). Reviewer wrong.
- W0258 maxson turret: turret.vol fits the mount walls; no shape change (value question goes with Q-83).
- W0259 maxson shield: the box matches the only shield piece in the AS2 mesh (0.6 x 0.3 m); the bigger GoH shield
  has no mesh in AS2. No change.
- W0261 mg34_stan / mg34_tower / mg42_stan shield: shield.ply exists on bone shield with the box size. No change;
  whether the real tripod carried a shield is for the owner.
- W0267 nebelwerfer41 gun: the cylinder is the circle round the 6-tube cluster; splitting it would break
  robz_rocket_launchers.inc:216 {if volume "gun"}. No change (script request below).
Already decided:
- W0230 karlthor gun 192: barrel 28,400 kg, 4.2-5.1 m, 600 mm bore -> mean wall 263-303 mm x 0.7 = 184-212.
  192 stands (sources: en.wikipedia Karl-Geraet, ww2db Karl specification page).
- W0268 nebelwerfer 3 / 5: ordered 2026-12-05 (rocket tubes easy to break; nb42 is the 28/32 by owner).
Q, for the owner:
- W0162 17cm_kanone, W0266 morser18: carriage body parts 25 (BAL 0zzq) or trail norm 7 / body 10? (Q-83 62.8)
- W0185 bm37, W0243 m1mortar / ml3: keep the German sgrw42 model for these nations? (Q14)
- W0233 land_mattress, W0254 m8_howitzer, W0269 nebelwerfer42: trails named body read 10; rename to stand (7)? (Q4)
- W0245 m2a1l family, np_m5cannon: recoil / cradle cylinders at the barrel figure 34 / 39 or cradle 7? (Q5)
- W0255 maxim: mount named turret reads 7 above the 6 mm shield; keep? (Q4)
- W0257 maxson: MG / car weapon gun volumes in general (done here from the G rows, see above). (Q6)
- W0260 mg34 / mg42 stands, W0310 type1hmg stands: add barrel volumes to MG tripods? (Q6)
- W0262 mg42_stan_fix: keep the shield of mg42_stan on the _fix copy?
- W0265 mk10 body 10 above shield 7: keep? (Q-83 62.8)
- W0276 mortar / launcher volume norm (tube bundles, base plates, bipods; only bipods 5 on file)?
- W0311 type1hmg_stan: Type 1 HMG with or without the mg42 shield? (Q14)
- W0939 mk10_single: the "turret" plate is the gun shield hanging on the cradle with a real gap; close it or keep?
- W1290 karlthor gun_breech at the model origin: Q19, left for the game test.

## Requests for shared files

- robz_rocket_launchers.inc:216 tests {if volume "gun"} only; a test on "gun*" would let tube clusters
  (nebelwerfer41/42, land_mattress) get one volume per tube or rail bank. Script owner.

## Seen, not in the rows

- karlthor body box (y 1.8..39.8) stops below the hull mesh top (about y 51); the upper hull band has no volume.
- k18.def names volumes "Gun_rot" / "Gun" with capitals while the mdl uses gun_rot / gun (Q8 capitalised names).

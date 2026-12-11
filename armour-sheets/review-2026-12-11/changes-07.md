# Changes, model fix batch 07 (wave 28), 2026-12-11

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh". Mod: robz realism mod 1.31.0. Nothing was run in the game: every change is [T] until a game
test. Backups: E:\RobZ Realism\backups\modelfix\07\<path>. Paths are under resource\entity\-vehicle\.
Each changed block has a 2026-12-11 comment with the old value. x files are NOT changed yet (owner review first).
After sheets: armour-sheets\review-2026-12-11\after\<kind>\<name>.png (34 defs). Scripts: wave28\FIX\07\apply.js.
Units: model units, 20 per metre. Cl = class. [I] = my pick, for owner review.

## 1. Fixes

Row         Cl  File (defs that read it)              Wrong -> what I did; old -> new; source
----------  --  ------------------------------------  -------------------------------------------------------------
W0345       M   car\blitz3_6\blitz3_6.mdl             inbody straddled the 4 cm gap between cabin (ends x 1.497 m)
                (blitz3_6, _ger2, art, art_ger2, inf)  and cabin1 (from 1.537) and showed from outside. Moved into
                                                      cabin1: Position x 15.0 -> 16.0 (x 1.58-1.89 m). Mesh
                                                      measure, rule 1 (interior boxes inside the skin).
                                                      x: blitz3_6_xx inbody same move.
W0346       M   car\blitz3_6eng\blitz3_6eng.mdl       same block, same move 15.0 -> 16.0.
W0350       M   (blitz3_6eng, blitz3_6eng_ger2)       x: blitz3_6eng_x / _xx inbody same move.
W0347       M   car\blitz3_6f\blitz3_6f.mdl           same block, same move 15.0 -> 16.0. x: blitz3_6f_xx.
W0431       M   car\zis5\zis5.mdl (zis5, art, inf)    inbody straddled cabin (to x 1.329) and cabin1 (from 1.341).
                car\zis5eng\zis5eng.mdl (zis5eng)     Position x 26.0 -> 22.6 (x 1.00-1.32 m, inside the cab box).
                                                      zis5eng.mdl had the same block (not in the review).
                                                      x: zis5_xx, zis5eng_xx same move.
W0364       M   car\dodgewc55\dodgewc55.mdl           inbody stuck out of body1 (x 0.596-0.846 m). Box 6.0 -> 4.6
                                                      long, x 12.0 -> 12.5 (x 0.61-0.84 m). x: dodgewc55_xx same.
W0356       M   car\bm13\bm13.mdl                     inventory wider and taller than the bed box ({Box 118 19 6} at
                                                      z 14), showed as a 0.2 solid. Box 46.68x23.44x10.32 ->
                                                      46.68x17.0x4.0, centre y -0.24 -> 0, z 14.84 -> 14.0.
                                                      x: bm13_xx same box.
W0368       M   car\fiat35\fiat35.mdl (6 fiat35 defs) inventory stuck out at the cab sides. Box 68.36x39.08 ->
W0373       M   car\fiataa35\fiataa35.mdl             66.9x38.0, centre x -16.06 -> -16.30: x -2.43..0.80 m,
                                                      y -1.06..0.84, inside body1. x: fiat35_x/_xx, fiataa35_x/_xx.
W0367       M   fiat35.mdl + the 6 fiat35 defs        no engine volume, hits went through the cab. New engine box
W0372       M   fiataa35.mdl + fiataa35.def           {Box 11 16 14} on bone body at 36.5 -1.6 15.94 (x 1.55-2.10,
                                                      z 0.80-1.50 m) under the forward cab [I] (size and place from
                                                      the cab and bonnet mesh); defs: {volume "engine" {component
                                                      "engine"}} + area engine 1.5 (Opel family, owner "give them
                                                      opel", GoH car.ext:198 engine 1.5). x: add box + 2 def lines.
W0369       R   fiat35, _ai, _art, _bomb, _eng, _inf  tarp 1 -> 0.5 and shield01 (canvas cab roll) 1 -> 0.5 [I].
                                                      BAL:4725 canvas 0.5. x: fiat35_x/_xx same values.
W0360       R   car\botond\botond.def, botond2.def    canvas shieldr1 1 -> 0.5 [I]. BAL:4725. x: botond_x/_xx.
W0381       R   car\gmc_cckw\gmc_cckw.def             canvas shield_front 1 -> 0.5. BAL:4725. x: gmc_cckw x copies.
W0348       R   car\blitz3_6eng\blitz3_6eng_ger2.def  the Opel lines of blitz3_6eng.def:167-177 were missing: body
W0349                                                 4 -> 2, cabin 1.5 -> 2, engine 6 -> 1.5, wheel 2 -> 0.5,
                                                      fuel 2, window1-5 0.1, inventory 8 -> 1 (same lines added).
                                                      x: ger2 x copies (if any) same lines.
W0416       R   car\np_sdkfz8\np_sdkfz8.def, _single  glass read 0 (no area reaches it): {volume "glass"
                                                      {thickness 0.1}}; glass figure 0.1 (GoH vehicle.ext:502).
W0430       R   car\willysmb\willysmb.def, _eng.def   spare wheel detail1 4 -> 0.5 (owner 86.1 tyre). x: willysmb_xx.
W0428       M   car\willysat\willysat.def             detail1 does sit on its mesh ("floating" is the body box,
                                                      which ends x -1.39 while the mesh goes to -1.55); it read 0:
                                                      now 0.5 tyre [I] (owner 86.1). x: willysat_x/_xx.
W0424       R   car\willysat\willysat.mdl [I] (new    volume name shiel2 -> shield2. Reads 5 as before (car.ext:272
                in the mod, game byte copy)           lists both names). x: willysat_x/_xx rename.
W0427       M   same file                             shield3 stood 2 cm outside its plate mesh (plate |y|
                                                      0.564-0.677 m): local y -14.11 -> -13.48. shield1 was right.
                                                      x: willysat_x/_xx same move.
W0353       M   car\blitz3_6m\blitz3_6m.mdl [I] (new  inventory floor hung 4 cm below bodyback and showed from
                in the mod, game byte copy)           outside: z 12.17 -> 13.2. x: blitz3_6m x copies.
W0395       M   car\k50_tractor\k50_tractor.def       gun_breech (new_components box) read area gun 15 from
                                                      armor_light (tank_unarmed.ext:664); a tractor has no gun:
                                                      area gun 0, like the other 4 boxes. x: k50 x copies.
W0917       M   marine\lcvp\lcvp.mdl + lcvp.def       no floor under the troop well. New body_floor {Box 86 46 2}
                                                      on bone body, levelled against the 2 deg bone tilt, top at
                                                      the well floor mesh (z -0.32 m), x 0.34-4.64 m; part body,
                                                      tag body, 1 [I] (plywood bottom; sides 6.35, BAL:4626).
                                                      x: lcvp_xx add box + def block.
W0920       M   marine\pg1\pg1.mdl [I] (new in the    engine and fuel boxes stood 0.1 m through the sloping deck
W0942           mod, game byte copy; pg1, pg1_single) (deck z 0.59 at the stern to 0.90 at x 2.7; 0.82 at x 1.3).
                                                      Engine height 12.84 -> 8.84, centre z 1.89 -> -0.11; fuel
                                                      centre z 5.61 -> 1.61: both tops now about z 0.70.
                                                      x: pg1_x same changes.

Game copies [I]: blitz3_6m.mdl, willysat.mdl and pg1.mdl were not in the mod (read from the game e2.pak). Each is
now a byte copy of the game file with only the marked change. The owner may prefer other ways.

## 2. Rows not fixed

Not fixed, my reading (M / G rows):
W0355       M   bm13 gun wedge: the rails are inclined, one box per rail set; waits for the rail set norm (W0371).
W0978,W0984 M   bm8-48 gun / gun2 "offset": each box covers one tier of the two-tier rack (tiers z 1.53 and 1.77 m);
                the scan measured against the other tier. Scan [I], not changed; size waits for W0371.
W1009       M   fiataa35 gun "too short": scan wrong. gun.ply is 1.15 m long, the same as the volume; the gun_rot box
                covers the receiver.
W0396       M   k50 engine box over the whole upper hull: single body.ply, no engine bay in the mesh, no GoH model.
                Needs a model or a decision; left.
W0418       M   np_willys50 / np_willysat: willys50.mdl has no windscreen mesh, so no glass; no fuel volume on the
                sister np_willysmb either. Premise wrong; fuel goes with Q W0359 / W0365 / W0370 (trucks with no fuel).
W0423       M   universal inventory "outside the hull": the carrier has no hull side volumes at all (body slab
                only). Needs hull plates = needs a mesh tool / Q11.
W0918       M   lcvp "gap": no gap. body_l / body_r overlap body_rear by 0.21 m; the grey column on the sheet is the
                no-hit place1 / place2 / place27 boxes above body_rear. False alarm.
W0385       G   guzzi-sa500 "sidecar body, no sidecar wheel": no sidecar mesh and no GoH model. The "body" box lies
                at y 0.29-0.56 m where there is no mesh (looks misplaced). Question below.

Class Q, for the owner (one line each):
W0351,W0352 blitz3_6m half-track: give it the Opel truck figures (engine 6 -> 1.5, body 4 -> 2, cab 1.5 -> 2)?
W0354       blitz3_6m: rear drawn as wheel cylinders, no track volume: add track boxes, or keep wheels?
W0357       bm13: body / cab 2.5: change to the Studebaker / Opel soft figures (2)?
W0358       bm8-48 gun_rot 10: what figure for a launcher mount on a soft truck (held as Q-83)?
W0359,W0365 bm8-48, dodgewc55: trucks with no fuel / inventory volume: add them (size from the mesh)?
W0370       fiat626: same question (no fuel, no inventory).
W0371       bm13, bm8-48: launcher rail set norm: one box per rail or per tier, and which figure?
W0361-W0363 dodge: engine 6, body 4, wheels 2, shield 0.3, only 8 volumes: give US truck figures and add parts?
W0366       dodgewc55 gun 19 / turret 6.4, barrel on both sides of the shield: what figures for the M3 37 mm?
W0374,W0375 gaz67: body 4, engine 6: soft car figures (Opel family)?
W0376-W0378 gazaaa4m: inventory solid in the open bed; big no-hit box round the quad Maxim; glass inside the cab?
W0379,W0380 gmc_cckw body 4, engine 6: soft truck figures?
W0383,W0384 gmc_fuel body blocks 4 behind the tank, no interiors: soft figures, split the blocks?
W0386,W0388 guzzi, hd, m72, r12 family, type97: wheels 2 -> 0.5 tyre? (also W0403, W0420)
W0387,W0421 hd and type97 use the BMW R12 model: keep or find their own models?
W0404       motorcycles: norm for frame and rider cover?
W0389,W0390 horch: body 4, engine 6: soft car figures?
W0391-W0394 isuzutx40 aa / eng / mort: inventory solid in the open bed; aa gun points over the tailgate?
W0397       k50 tractor: add a cab volume?
W0398,W0399 kfz15: body 4/6/2; kfz15_gun has no gun volume: figures and a gun box?
W0400-W0402 kubel, kubel_mgun: body 4, engine 6, no inbody / inventory, no MG volume?
W0405       np_bm31 blast plate 6 behind a 2.5 cab: keep?
W0415       np_sdkfz8 tracks 20: keep the half-track track figure?
W0417,W0419 np_willys jeeps: gun volume for the .50 / AT weapon (Q6); MG shield kit on the plain jeep?
W0422       universal carrier: engine 6, body 4, wheels 2 = car fallbacks on an armoured carrier: real plates?
W0425,W0426 willysat: shields 5 vs 6 on np_willysat; engine / body / wheels 6 / 4 / 2 -> 1.5 / 1.5 / 0.5?
W0429       willysat: add glass and a gun volume?
W0432       zis5eng inventory crate 1 solid on the bed: keep?
W0916,W0919 lcvp body_rear 20 mm block over the rear 45 % and its 20 mm front face: what stern figure?
W1032,W1074-W1077,W1183,W1186  jeeps and pg1: no gun volume for the car / boat MG: Q6 (gun volume on mounts)?
W0385       guzzi-sa500: the body box floats where no mesh is: move it onto the frame, or drop the sidecar idea?

## 3. Requests for shared files

- propertiescar.ext:271-272: the "shiel2" entry is dead once willysat.mdl in the mod names it shield2 ("shield2*"
  catches it). Remove "shiel2" and its comment, or keep it for the game copy if the owner drops the model copy.
- resourceentity-vehiclecar
p_sdkfz8
p_sdkfz8_body.inc (not in my batch): the glass line could live there
  instead of in both defs.

## 4. Seen, not in the review

- zis5eng.mdl has the same misplaced inbody as zis5.mdl (fixed here with W0431).
- universal carrier: no hull side volumes at all (body slab only); the inventory row is a symptom.
- willysat: the body box ends at x -1.39 m while the body mesh goes to -1.55 (rear 16 cm has no body volume).
- guzzi-sa500: body box at y 0.29-0.56 m with no mesh there.
- lcvp: body_l / body_r end at z -0.02 m while the hull mesh and the new floor go down to -0.32 / -0.42: a
  0.3 m strip low on each side of the well has no plate (only no-hit place boxes). Needs side plates lowered
  (.vol work = needs a mesh tool) or a box strip; left for review.
- blitz3_6eng / blitz3_6eng_ger2 inbody already drew as interior before (W0346 / W0350); the move keeps it fully
  inside cabin1 like the other blitz3_6 models.
- k50: with gun_breech now interior the sheet draws the co-located internal_components box instead (reads 0,
  same spot as the other four new_components boxes); a drawing effect only.
- fiat35 / fiataa35 had no engine volume, so the engine component could never be hit (fixed, [I] size).

## 5. Checks

- avdiff (before P/json/data vs after, wave28/FIX/07/avdiff.txt): only the intended rows changed in all 34 defs:
  INT false -> true for the moved inbody / inventory / pg1 engine and fuel boxes; MM for the value rows; VOL+
  engine (fiat35 x6, fiataa35), body_floor (lcvp), shield2 (willysat, shiel2 GONE).
- After PNGs looked at: fiat35 (engine i2 inside the cab, inventory i1 interior), lcvp (floor level under the
  well, 1 mm); JSON checked for the rest (sum.js).
- Probe: pg1 engine / fuel tops z 0.698 / 0.695; willysat shield3 |y| 0.625-0.668 (plate mesh 0.564-0.677).
- Fix during the work: the first lcvp.mdl insert landed before the closing brace of body_rear; redone from the
  backup (fixlcvp.js) before any sheet was drawn.
- defcheck (whole mod, 14854 files): 2 findings, both flashlight.def LAMP_GLASS_BONE_MISSING; none in my defs.
- Not run in the game.

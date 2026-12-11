# Wave 28 model fixes, batch 08 (2026-12-11)

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh. ..." Mod: robz realism mod 1.31.0. Backups: E:\RobZ Realism\backups\modelfix\08\.
Nothing was run in the game. Nothing committed. No x file, shared file, sub-mod or .vol touched.
After sheets: review-2026-12-11\after\tank_heavy\*.png and after\mortars\5_cm_granatwerfer_36.png.

## Fixes

| Row   | Unit(s)                     | Old -> new                                   | Cls | Pick |
| ----- | --------------------------- | -------------------------------------------- | --- | ---- |
| W0455 | is122, is122_guard          | barrel1-4 thickness 54 -> 5                  | R   |      |
| W0454 | is1, is1_guard              | cupola: none -> box 16.4x16.4x5.6, 83.8/25.0 | G   | [I]  |
| W0456 | is122, is122_guard          | cupola: none -> box 15.2x15.2x5.4, 83.8/25.0 | G   | [I]  |
| W0457 | is122, is122_guard          | interior: none -> 7 boxes from is1.mdl       | M   | [I]  |
| W0441 | churchill_avre, _crocodile, | strutl1/2 <-> strutr1/2 volume names         | R   |      |
|       | churchill_mk_vii            |                                              |     |      |
| W0437 | centurion                   | crew box h 15.78 -> 14.8, z -6.317 -> -6.0;  | M   |      |
|       |                             | inventory h 15.78 -> 12.0, z -3.860 -> -5.6  |     |      |
| W0439 | chi-ri, chi-ri_2            | inturret h 20 -> 15, z 7.0 -> 8.5            | M   |      |
| W1027 | churchill_mk_v_cs           | gun len 40.40 -> 20.99, pos 23.87/0.67/1.07  | M   |      |
|       |                             | -> 14.17/0/3                                 |     |      |
| W0929 | 5_cm_granatwerfer_36        | volume goon -> gun (mdl + def)               | R   |      |
| W0433 | black_prince                | turret top 50 -> 25                          | H   | [I]  |

## What was wrong, what was done, source, x follow-up

W0455 is122 / is122_guard.def, barrel1-4 (also answers gun rows W0943-W0950)
- Wrong: barrel1-4 are the four external fuel drums on the body bone (1.40 m beside the gun). The 12-03 barrel
  wall pass read the name as a gun barrel and set 54 (122mm_d25 wall x 0.7).
- Done: back to 5, the fuel tank figure set on 12-03 [G] GoH is2_43.ext:9-12 / is1_43.ext:9-12 detail5-8 shield 5,
  BALANCE.md:4618. Names kept (no script reads "barrel" volumes).
- x: is122_xx def (if it has barrel1-4 blocks with 54): set 5 the same way.

W0454 / W0456 cupola (is1, is1_guard, is122, is122_guard)
- Wrong: no cupola volume; the cupola mesh showed with no armour on the sheet.
- Done: new Box volume "cupola" on bone turret in is1.mdl and is122.mdl; def line
  {volume "cupola" {tags "turret"} {component "turret"} {thickness 83.8 {top 25.0}}} in all four defs.
- Size from the turret mesh (game turret.ply / is122__turret.ply): ring diameter 18.5 (is1) / 17.2 (is122), side =
  0.886 x ring as is2.mdl; from turret roof to lid top. [I] box instead of a cylinder, as on is2.
- Value [G] GoH is1_43.ext cupola 90, top 30, CastSteel 0.8063, cast converted (BALANCE.md:9256) = 83.8 / 25.0, the
  same as is2.def:106 and :290.
- x: is1_x / is1_xx and is122_xx mdl: add the same cupola box on the turret bone (wreck turret frame may differ:
  measure); x defs: add the volume line if they carry thickness blocks.

W0457 is122 / is122_guard interior
- Wrong: is122.mdl had no inbody / inventory / inturret volumes, so the sheet showed no interior and hits met
  nothing after the plate (the IS-1 has them).
- Done: 7 boxes copied from is1.mdl, moved into the is122 frames (body: x +0.6, y mirrored, z -13; turret: x +0.6,
  y mirrored, z -11.1, read from the body1 / turret notes in is122.mdl). inturret1 then set 2.2 units lower (z
  -14.3) because the is122 turret floor (1.58 m) sits 2 cm above the hull roof (1.56 m) and the ring disc showed
  through that slit. After sheet: all 7 read interior, world bboxes match the is1 ones. [I] fit not measured further.
- x: is122_xx: none needed (wrecks need no interior) unless the x model copies the live interior set.

W0441 Churchill struts (churchill_avre, churchill_crocodile, churchill_mk_vii .mdl)
- Wrong: strutl1/strutl2 sit at y negative (vehicle right), strutr1/strutr2 at y positive (left) - names swapped.
- Done: volume names swapped in the {Volume "..."} lines only; the {Polyhedron "strut*.vol"} file names stay. The
  def blocks of both names hold the same values, so no def change; safety_pool.inc uses all four names.
- x: churchill_avre_xx, churchill_crocodile_xx, churchill_mk_vii_xx mdl: same swap if their struts sit the same way.

W0437 centurion (new mod copy of the game centurion.mdl, only these two blocks changed)
- Wrong: crew box floor at world z 0.52, 1 cm under the hull floor (0.53), seen in the front / bottom views;
  inventory box top at 1.44, above the rear hull roof (1.30), seen through the engine / hull seam from the top.
- Done: crew height 15.78 -> 14.8, z -6.317 -> -6.0 (world 0.56..1.30); inventory height 15.78 -> 12.0, z
  -3.860 -> -5.6 (world 0.65..1.25). Mesh / vol bounds measured. After: crew reads interior (finding gone);
  inventory still shows (0.1) in the top and bottom views through the body / body1 seam at x -1.14 m (it spans
  -1.87..-0.43): the seam is in the .vol pair, see "needs a mesh tool".
- Note: centurion.mdl did not exist in the mod (the game one was used); the batch file lists it, so the game file was
  copied in and edited. The game copy itself is untouched.
- x: centurion_xx.mdl: nothing (wreck has no crew / inventory boxes) - check when doing x.

W0439 chi-ri / chi-ri_2 (shared chi-ri.mdl) inturret
- Wrong: turret.vol floor is z 0; the inturret box ran z -3..17 and showed below the turret.
- Done: Box 28 x 30 x 20 at z 7.0 -> 28 x 30 x 15 at z 8.5 (z 1..16).
- x: chi-ri_xx.mdl: same change if it has an inturret box.

W1027 churchill_mk_v_cs gun
- Wrong: gun cylinder ran 3.7..44.1 on gun_rot x, 0.97 m past the muzzle of gun2.ply (x 4.4..24.7), and 0.1 m off
  the barrel axis (y 0.67, z 1.07 against 0 / 3).
- Done: length 40.40 -> 20.99, translation 23.87 0.67 1.07 -> 14.17 0 3; rear end and radius kept.
- x: churchill_mk_v_cs_x / _xx mdl: same gun cylinder if they carry the live gun volume.

W0929 5_cm_granatwerfer_36
- Wrong: tube volume named "goon" (typo, bone name), so no gun area or {if volume "gun"} script test saw it.
- Done: volume renamed gun in the .mdl and in the def block; thickness 5 kept (= gun area 5). Bone stays goon.
- x: 5_cm_granatwerfer_36_x / _xx mdl and defs: rename goon -> gun the same way.

W0433 black_prince turret top
- Wrong: turret roof 50, thicker than any source.
- Done: 50 -> 25 [I]. Section 3 of RULES has no Black Prince roof. No GoH or MACE Black Prince; GoH
  churchill_mk7.ext turret top 20; A43 minimum armour 25 mm (warhistory.org A43 article) [H1]; War Thunder wiki (last
  backup) roof table unclear.
- x: black_prince_x / _xx: nothing (values come from the def).

## Rows not fixed

Fixed rows: 10 (R 3: W0441 W0455 W0929; M 4: W0437 W0439 W0457 W1027; G 2: W0454 W0456; H 1: W0433).
W0437 is part done (crew yes, inventory still seen through a .vol seam).

### Scan wrong / no change (checked on the mesh)

| Row(s)       | Unit                 | Why left                                                                  |
| ------------ | -------------------- | ------------------------------------------------------------------------- |
| W0943-W0950  | is122, is122_guard   | barrel1-4 are fuel drums, not guns (fixed under W0455)                    |
| W0438        | centurion engine     | engine.vol side bytes right (volsides.js), sides 51/51: sheet artefact    |
| W0928        | 2_inch_mk_ii gun     | volume follows the tube: 31 deg cylinder vs mesh ~32.7 deg                |
| W0965, W0966 | sgrw_34, sgrw_34_vet | same as W0928, volume on the tube mesh                                    |
| W0922        | 50_browning_m2hb     | model reuses the .30 plys; volumes fit that mesh (model question = Q14)   |
| W1029        | brummbar gun         | muzzle at foresight 24.3 vs volume front 25; rear inside the casemate     |
| W0449        | ho-ri gun_rot        | GUNS.md does not agree with the finding; box sits behind the mantlet mesh |

### Already decided (RULES section 3 / BALANCE), no change

| Row          | Unit               | Decision                                                                     |
| ------------ | ------------------ | ---------------------------------------------------------------------------- |
| W0443        | churchill_kangaroo | owner 75.1: Mk IX and Kangaroo take the Mk IV figures [I] (BAL:5070-5071)    |
| W0450        | ho-ri tracks 20    | armor_spa_heavy tracks 20 [G] (owner 5.2 "change to gates"); chi-ri reads 30 |
| W0932        | type97mortar gun   | 5.5 set by the 119.1 rule (90mm_type97 mean wall 7.7 x 0.7)                  |
| W1128, W1129 | is122 gun          | owner earlier: "you arent lenthening it, just moving it" (is122.mdl:828)     |

### Needs a mesh tool

| Row(s)             | Unit                           | What                                                           |
| ------------------ | ------------------------------ | -------------------------------------------------------------- |
| W0434              | black_prince                   | slit between hull and track seen from below                    |
| W0446              | churchill_mk_ix, mk_v_cs       | slit between hull and track, bottom / front                    |
| W0452, W1106       | ho-ri_1 mantlet1/2             | mantlet .vol shapes wider than the mantlet mesh (keep 250)     |
| W0453              | ho-ri_1                        | slot between hull and track front / rear                       |
| W1142, W1417-W1420 | ho-ri, chi-ri(_2), is1(_guard) | mantlet re-bone of a polyhedron (weight / bone change)         |
| W0437 rest         | centurion                      | body.vol / body1.vol seam at x -1.14 m shows the inventory box |

### Gun rows left (Q6, open owner question on MG gun volumes)

W1131-W1137 mg34 / mg42 lafette (no gun volume), W1180 / W1181 chi-ri coax MG, W1278 centurion coax MG.

### Q rows for the owner (one question each)

| Row(s)        | Question                                                                                   |
| ------------- | ------------------------------------------------------------------------------------------ |
| W1254         | ho-ri_1 gun volume 5.5 m vs mesh 3.5 m, runs 2 m behind the mantlet; real gun L/65 ~6.8 m: |
|               | fit to the mesh or keep the real length?                                                   |
| W0436         | brummbar detail11/12 rear stowage: which soft figure?                                      |
| W0440, W0442, | Q15: a 0.1 face hidden in every view (chi-ri, avre, kangaroo, is122): find it with --json  |
| W0445, W0458  | then decide; not changed                                                                   |
| W0444         | Kangaroo troop well: open (0.1) or closed roof 19.1?                                       |
| W0460         | does a 0 mm highlights_mto box over a real gap count as cover?                             |
| W0921         | keep the Vickers MkI model for the MkIV?                                                   |
| W0923         | give browning_m2hb its own .50 model?                                                      |
| W0924, W0926  | Q6: add legs / barrel volumes to MG tripods (besa_stan and 16 more)?                       |
| W0930         | gun carriage (telega) figure for pm_38 / sgrw_42?                                          |
| W0931         | own model for type94 (one mortar model for several calibres)?                              |
| W0936         | Il-2 engine figure?                                                                        |
| W0937, W0941  | plane skin figure (ju-52, p-51 parts)?                                                     |
| W0447, W0451  | Q18 gun_breech value 0 (elefant, ho-ri): which value?                                      |

Q19 gun_breech at the model origin, left by the coordinator rule (a game test decides): W1122, W1194, W1253,
W1260, W1291, W1292, W1294, W1295, W1370-W1375, W1388, W1389, W1404, W1410, W1411.

## Requests for shared files

None needed for these fixes. (The new is1 / is122 cupola reads its own def slots; no area in tank_unarmed.ext.)

## Seen, not in the findings

- is122: turret floor 1.58 m sits 2 cm above the hull roof 1.56 m: a thin ring slit all round (Q1 ring band
  candidate; not added, the coordinator exception was not raised for this row). is1 has no slit (turret 1.54).
- churchill_mk_v_cs: the gun mesh axis is 0.15 m to one side of the mantlet centre (mesh as made); the gun volume
  now follows the mesh, not the mantlet.
- ho-ri and ho-ri_1 tracks read 20 while chi-ri reads 30 (same family; already decided, noted for the owner).
- centurion.mdl was not in the mod; it is now a mod copy of the game file (two boxes changed).

## Checks

- armorview: one batch of 13 defs + one redraw of is122 / is122_guard after the inturret1 move; PNGs in after\.
- avdiff before -> after: only the intended rows changed (barrel 54 -> 5, cupola NEW, is122 interior NEW, crew /
  inturret interior, black_prince turret top / bottom 50 -> 25, goon -> gun). Struts and mk_v_cs gun: no value
  change (names / geometry only); JSON bboxes confirm strutl* now at +y, gun 0.87..1.92 m.
- defcheck: 2 findings in the whole mod, both flashlight.def (LAMP_GLASS_BONE_MISSING, not mine); none in these defs.
- Nothing run in the game. Nothing committed.

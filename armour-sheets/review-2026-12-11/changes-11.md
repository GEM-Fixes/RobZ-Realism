# Batch 11 model fixes - RobZ Realism 1.31.0, tank_light (2026-12-11)

Owner order: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh".
Worker 11. 19 defs, 73 rows. Nothing was run in game. Nothing committed. x files not changed (follow-ups below).
Backups: E:\RobZ Realism\backups\modelfix\11\ (one copy per file before its first change).
After sheets: armour-sheets\review-2026-12-11\after\tank_light\<name>.png. Measuring: scene trace (armorsim scene,
6 view ray casts, world units 20 per metre). Tags: [M] measured from mesh, [G] Gates of Hell, [R] rule, [I] inferred.

## 1. Fixes

| Row      | Unit           | Wrong                        | Done (old -> new)                              | Cls/src  |
|----------|----------------|------------------------------|------------------------------------------------|----------|
| W0521    | bt7a           | inturret seen below turret   | Cyl 13.0x15.0 z -4.0 -> 13.0x10.4 z -1.7       | M [M]    |
| W0521    | bt7a           | turret gap, no ring (Q1)     | new ring Cyl r15 l1.8, body, 15 mm             | Q1 [I]   |
| W0522    | bt7a           | no mantlet                   | new mantlet Box 3.4 9.1 10.2 gun_rot, 15 mm    | G [G]    |
| W0531    | ha-go          | inturret seen below turret   | Cyl 7.0x9.0 z 3.5 -> 7.0x7.2 z 4.4             | M [M]    |
| W0564    | m5a1, m5a1_eng | inturret seen below turret   | Cyl 12.0x13.0 z 5.0 -> 12.0x8.4 z 7.3          | M [M]    |
| W0566    | m8             | inturret out of turret sides | Cyl 14.0x5.0 z -5.0 -> 13.0x3.0 z -4.0         | M [M]    |
| W0553    | lvt4           | inturret out under turret    | Cyl 14.0x5.0 z 0.0 -> 13.0x2.0 z 1.5           | M [M]    |
| W0560    | m24            | inbody/inbody1 seen at edges | Box 38x32x18 -> 38x30x16; 10x32x12 -> 10x30x10 | M [M]    |
| W0536    | ho-ni_3        | inbody seen through slot     | Box 27x26x19 @7.0/3.0 -> 26x26x17.4 @6.5/2.2   | M [M]    |
| W0527    | grille         | inventory out of right side  | Box y 8.14 -> 7.4, local y -10.2312 -> -9.7    | M [M]    |
| W0526    | chi-ha57       | right stowage box no volume  | new detail5 Box 10.6 4.0 4.4, own comp, 6 mm   | M [M][I] |
| W0541    | ho-ro          | right stowage box no volume  | new detail5 Box 10.6 4.0 4.4, own comp, 6 mm   | M [M][I] |
| W0538    | ho-ro          | inventory 10 mm              | thickness 10 -> 0.1 (rule 1/4)                 | R        |
| W0558    | m15_contraereo | trackright 1.75 inboard      | translation z 0.0982 -> -1.6518                | M [M]    |
| W0556    | m15_contraereo | Crew strip in gap (Q1)       | new ring Cyl r14.5 l1.6, Body, body, 25 mm     | Q1 [I]   |
| W0980-83 | m15_contraereo | 4 barrels no volume          | new gun1-4 Cyl r1.1 l19 on barrel0-3, 10 mm    | G [M][I] |
| W0562    | m3stuart e+eng | rear corners, belly 0.1      | body2 rear, body2 + body3 bottom 0.1 -> 10     | M [G]    |
| W0563    | m3stuart e+eng | no mantlet                   | new mantlet Box 3.3 8.9 10.9 gun_rot, 38.1     | G [G]    |

Values: bt7a mantlet 15 = GoH bt7a.ext turret4; bt7a ring 15 = hull upper side 15 = turret side 15 (GoH has no ring);
m15 ring 25 = hull side 25 = turret side 25; m15 barrels 10 = the 20mm_scotti_x4 wall already used for "gun";
stuart mantlet 38.1 = GoH stuart turret4. Mantlets use ("armor_mantlet" t(X)) (tags mantlet, mantlet_gun); turret
plate lies behind both (rays checked). Ring bands via ("vol_body_plate_lower" name(ring) mm(X)); name "ring" is in
no area, so its own value reads. Note: the stuart belly 10 doubles with the body plate below on straight-up shots.

Checks: scene ray casts after the edits: bt7a, ha-go, ho-ni_3 interior boxes no longer first-hit from any view; bt7a
ring shows only in the turret gap (plus a 5 square unit strip on top at the turret front); both mantlets are hit
from the front with the turret behind. avdiff and defcheck results: section 5.

## 2. x-file follow-ups (not done, x files untouched)

| Unit           | x files                         | What they will need                                       |
|----------------|---------------------------------|-----------------------------------------------------------|
| bt7a           | bt7a_xx .mdl/.def               | inturret cut, ring + mantlet blocks, def macro lines      |
| ha-go          | ha-go_xx .mdl                   | inturret cut (if it has one)                              |
| m5a1, _eng     | m5a1_x, m5a1_xx .mdl            | inturret cut                                              |
| m8             | m8_x, m8_xx .mdl                | inturret cut                                              |
| lvt4           | lvt4_xx .mdl                    | inturret cut                                              |
| m24            | m24_xx .mdl                     | inbody / inbody1 sizes                                    |
| ho-ni_3        | ho-ni_3_xx .mdl                 | inbody size and place                                     |
| grille         | grille_x, grille_xx .mdl        | inventory width and place                                 |
| chi-ha57       | chi-ha57_x/_xx .mdl/.def        | detail5 box + def block                                   |
| ho-ro          | ho-ro_xx .mdl/.def              | detail5 box + def block; inventory 0.1                    |
| m15_contraereo | m15_contraereo_x, _xx .mdl/.def | trackright place, ring, gun1-gun4 + def lines             |
| m3stuart       | (no x model in batch)           | stuart x wrecks, if any, need the mantlet + inc values    |

## 3. Rows not fixed and why

| Rows                                   | Why                                                                         |
|----------------------------------------|-----------------------------------------------------------------------------|
| W1305 W1376 W1387 W1396 W1412 W1413    | Q19 gun_breech: left by the rule                                            |
| W1470 W1471 W1477 W1482 W1483 W1484    |                                                                             |
| W1485 W1488 W1507 W1508                |                                                                             |
| W0528 W0539 W0554 W0557 W0568 W0571    | Q rows: owner questions (open Grille rear, ho-ro zip1 figure, LVT ballast,  |
|                                        | m15 Engine Q7/Q8, m8 engine 10 vs 25, marder hole_bod1 patch)               |
| W0533 W0559 W0567 W0569 W0570          | plane-group check done on the .vol files: all faces read their own byte,    |
|                                        | so the 0.1 shown is the own slot of that face (inner joint faces). Except   |
|                                        | m18 body4: 7 small side faces (about 9 sq units) read the rear 0.1 - needs  |
|                                        | a .vol face reorder (mesh tool)                                             |
| W0525 W0529 W0537 W0542                | chi-ha57 turret, grille body3, ho-ni_3 body6/7, ke-nu body1/2: no face reads|
|                                        | another byte; the slot shown is the own byte. Re-tagging faces needs a .vol |
|                                        | rewrite - "needs a mesh tool"                                               |
| W0530 | grille body5/engine are polyhedra (vol shape); mirroring needs a mesh tool  |
| W0532 W0543 W0558(height) W0561        | track boxes already at the track mesh height (mesh z 0.1-21.9 / 0.1-21.6);  |
|                                        | cutting them lower would open the sides under the hull. Question to owner   |
| W1178 W1179 W1202 W1241 W1242 W1264    | no-gun-volume rows on MG barrels: no tank precedent for MG barrel volumes   |
|                                        | (component and value). Question to owner                                    |
| W1130 W1255 W1355 W1439 W1440 W1441    | mantlet "wrong bone": each mantlet vol sits on the mantlet mesh in front of |
| W1442 | the turret; scan compares to the barrel. Re-bone needs owner yes            |
| W1002 | m15 gun box covers the breech/cradle; kept, barrels added as gun1-gun4      |
| W1004 | ho-ni2 gun01 is 3 units below the barrel; the gun cylinder already covers   |
|                                        | the barrel. gun01 looks like the cradle - question before moving            |
| W1103 W1104                            | lvt4/m8 gun cylinders match the gun_rot recoil mesh; scan "too long" is the |
|                                        | short gun mesh (0.43 m). No change                                          |
| W0562 (front "body 10")                | the label comes from body.vol in the game pak, not in this batch            |

## 4. Shared-file requests

- None required. (Ring bands use the existing vol_body_plate_lower macro; mantlets the existing armor_mantlet.)

## 5. Checks

- armorview: one batch of 14 defs (after/tank_light/*.png, json in E:/arsenal-tmp/wave28/FIX/11/after-json).
  Second (and last) run for bt7a only: the first used macro vol_body_plate_lower, which bt7a.def does not include
  (PARSE_MACRO_UNDEFINED); replaced it with the plain block {volume "ring" {tags "body"} {component "body"}
  {thickness 15}}. Redraw clean.
- avdiff vs P/json/data/tank_light: only the intended rows changed. inturret/inbody interior false -> true
  (bt7a ha-go m5a1 m5a1_eng m8 lvt4 m24 ho-ni_3); NEW ring/mantlet/gun1-4/detail5 rows at the values above;
  stuart body2 rear/bottom and body3 bottom 0.1 -> 10; ho-ro inventory 10 -> 0.1; grille 0 differences (inventory
  slot unchanged, shape only). No PROBLEMS after the bt7a fix.
- defcheck (--exe as64): 2 findings, both flashlight.def LAMP_GLASS_BONE_MISSING, not in this batch. None here.
- Sheets looked at: bt7a, m15_contraereo (ring, mantlet, barrels drawn where placed); others by avdiff.
- Nothing run in game.

# Wave 28 model fixes, batch 06 (2026-12-11)

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh". Worker 06: 74 rows, 14 fixed, 60 left (27 Q, 28 scan wrong or no fault, 5 not fixed).
Nothing was run in the game: every fix is [T] until a game test.
Backups: E:\RobZ Realism\backups\modelfix\06\<path>. After sheets: review-2026-12-11\after\cannon\ and after\car\.
After JSON: E:\arsenal-tmp\wave28\FIX\06\json. Scripts: E:\arsenal-tmp\wave28\FIX\06\apply.js, apply2.js, fix3.js.
Every changed block in the mod has a dated comment with the old value.

## Fixes

| #  | Row         | Unit(s)                       | Old -> new                                              | Cl  |
|----|-------------|-------------------------------|---------------------------------------------------------|-----|
| 1  | W0277       | obice14940                    | area gun 67 -> 48                                       | H/R |
| 2  | W0282       | oerlikon_fix                  | gun, gun1 7 -> 10 (gun area 0, gun_rot* keep own 7)     | R   |
| 3  | W0283       | pak38, pak38_elite, pak38_ger2| gun2 26 -> 7 (gun 26 own, gun area 0)                   | M   |
| 4  | W0285       | pak43, pak43_vet              | gun2 39 -> 7 (gun 39 own, gun area 0)                   | M   |
| 5  | W0322       | type96_150mm                  | gun2 48 -> 7                                            | M   |
| 6  | W1035/W1036 | sfh18, sfh18_ger2 (sfh18.mdl) | gun cylinder length 36.93 -> 64.32, centre y 19.96->6.26| M   |
| 7  | W0315       | type41_mountaingun (gun42.mdl)| both wheel cylinders moved onto the wheel meshes        | M   |
| 8  | W0331       | zis2, zis3 (+guard, 41, 42)   | shield1 top 0.40 -> 0.42 m; shield bottom 0.59 -> 0.52 m| M   |
| 9  | W0340/W0341 | bedford_eng                   | inventory y -0.97..1.07 -> -0.97..0.97, now interior    | M   |
| 10 | W0327       | vickers (vickers.mdl)         | l / r volume names swapped to their sheet sides         | R   |
| 11 | W0305       | solothurn_hun                 | new noga_l / noga_r boxes on the bipod legs, own 5      | G/M |
| 12 | W0326       | type_97_150mm                 | new stoika, noga_l, noga_r boxes on the bipod, own 5    | G/M |

x file follow-up after the owner review (no x file was changed):
- fix 1 (W0277): x defs: gun 48
- fix 2 (W0282): x defs: same lines
- fix 3 (W0283): pak38_xx: same
- fix 4 (W0285): pak43_x/_xx: same
- fix 5 (W0322): x defs: gun2 7
- fix 6 (W1035/W1036): sfh18_xx.mdl: same
- fix 7 (W0315): x mdl: copy 2 blocks
- fix 8 (W0331): zis2/zis3 x mdl: same
- fix 9 (W0340/W0341): x mdl if any: same
- fix 10 (W0327): vickers x mdl: same
- fix 11 (W0305): x mdl/def: add 2
- fix 12 (W0326): x mdl/def: add 3

Notes per fix (what was wrong, source):
1. 67 came from the wrong weapon 210mm_gun; the gun fires 149mm_obice since 12-05. A14: 149mm_obice mean wall 68.1
   (how scale, measured) x 0.7 = 48, as m149.def:32.
2. The cannon gun area (cannon_armor.ext:30, 7) beat the barrel figure. As oerlikon.def:68-73 and :95-96: 20mm_oerlikon
   mean wall 14.8 x 0.7 = 10 (A14).
3. gun2 is the cradle under the barrel: boxfill finds cradle (gun_rot) mesh along its whole length. Cradles 7 (A12,
   owner 93.2 / 119.2); barrel stays 26 (A14).
4. Same as 3 for pak43: barrel 39 (A14), cradle gun2 7.
5. gun2 is the cradle and recoil gear (557 cradle mesh vertices inside); the 11-30 comment already said cradle 7.
6. The cylinder covered only local y 1.49..38.42 of a tube that runs -25.9..39.1 (gun.ply on bone gun). Now
   -25.9..38.4. [I] for the rear part inside the cradle.
7. Both cylinders sat inward near y -0.15 m (scaled Matrix34 rows), none on the other wheel. Now unit rows, hub at
   the bone, r 8.45, width 2.62 from the wheel ply bbox. Sheet: one wheel each side, names on their own side.
8. Slots between shield1, the axle box (z 0.42..0.52) and the upper shield. shield1 box height 6.0 -> 6.4, z 5.0 ->
   5.2; shield length 18.60 -> 20.20, centre moved 0.8 units down the plate. Mesh: lower plate x 0.07..0.09 up to
   0.40, upper plate from 0.60, axle housing between. [I] the upper shield edge now reaches the axle box.
9. The inventory box stuck out past bodyback (1.04) and formed that bed side (rule 1). Box width 40.95 -> 38.8,
   offset -1.009 -> 0. avdiff: inventory interior false -> true; both bed sides read bodyback.
10. The before sheet had standl*, wheelleft* on the tank right (and r on the left). Only the mdl volume names were
    swapped; bones and def lines kept (all l / r figures are equal, 7 and the wheel area).
11. Legs from nogi.ply (bone nogi: from local y 2.0 z 0 to y 4.4 z -4.15), Box 1.2 x 5.0 x 0.6. A12 bipods 5
    (owner 112.2), as sgrw_34.def:13-15.
12. From dt2.ply: column Box 6.6 x 13.4 x 4.4; legs Box 1.2 x 1.2 x 11.5 from (5, -12.5, +-1) to (8.5, -19.5, +-9).
    A12 bipods 5, as sgrw_34.def:13-17. [I] box sizes. Names follow the sheet side (checked on the after sheet).

Checks: avdiff on all 21 after defs shows only the intended rows (MM on the re-valued parts, NEW / VOL+ for the new
boxes, VOL+/- for the vickers renames, INT for the bedford_eng inventory); shape-only fixes show 0 value rows and were
checked on the after JSON boxes and PNGs. defcheck (whole mod): 2 findings, both flashlight LAMP_GLASS_BONE_MISSING,
none in a batch 06 def.

## Rows not fixed

- W0292 pz_turret turret.vol side bytes: triangles 16-17 (right front face, normal 0.21 -0.91) read front, should be
  right (4); triangles 18-19 (left rear face, normal -0.31 0.89) read front, should be left (3). The vol is in the
  game paks and not on the batch list: request below.
- W0293 pz_turret mantlet (G, unsure): GoH panzer3j.ext mantlet1 30. Box measured: bone gun_rot, Box 3.4 x 18.4 x 7.6,
  Position 1.3 0 0.2, component gun, 30 [I]. Not added: pz_turret.mdl is in the game paks and no mod def uses a
  def-level Box volume, so engine support is unknown. Owner: add it through a mod copy of pz_turret.mdl?
- W0312 type2_20mm body: the trail mesh is Y-shaped (one rear beam x -2.8..-2.0, two arms y 0.4..0.6 forward) and
  sparse; replacing the body polyhedron needs a mesh tool.
- W0339 bedford (+ art, inf) and W0343 bedford_eng inbody: inbody (x 1.86..2.16, top z 1.44) lies inside cabin1
  (x 1.75..2.85, top 1.48). The TOP view shows it because a ray leaves the glass box (bottom 1.45) already inside
  cabin1, so inbody is the next face. Sheet artefact of the glass / cabin1 overlap. Owner: leave as is?

Scan wrong or no fault (mesh checked):
- W0270 np_52k shield: shield.vol matches shield.ply within 0.07 m. W0271 turret tilt follows the sloped carriage.
- W0274 np_ml20: the shield exists (turret1 on bone shield); a rename is Q4. W1313 np_ml20 gun_rot is the cradle.
- W0278 / W0280 obice14940, obice210: no shield mesh, none historically. W0279 obice210 gun_rot: cradle sleeve mesh.
- W0281, W1044-W1047, W1152-W1153, W1171-W1172, W1314-W1315, W1335-W1336, W1340-W1341 oerlikon gun_rot#: every bar
  is filled with shoulder frame mesh (boxfill).
- W1310-W1312 pak36 gun: the volume covers the mesh to its front (1.72 vs 1.69 m); the foresight bone lies beyond.
- W0286 pak43: split trail 43/41 layout is the model; GoH has only 88mm_pak4341. W1298 pak44 gun_rot: the cradle.
- W0957 pz_turret gun too long: split barrel mesh; the barrel runs inside the gun_rot mesh to 1.71 m.

## Rows for the owner (Q)

| Row   | Unit(s)                       | Question                                                                 |
|-------|-------------------------------|--------------------------------------------------------------------------|
| W0287 | pak44                         | rename the sloped shield plate (gun_rot / turret1, 7) to shield?        |
| W0290 | pak57, pak47                  | keep the pak47 shape for pak57 or give it its own?                      |
| W0291 | pdr25, pdr25_vet              | rename trail parts turret1..3 to stand#, trail 7?                       |
| W0294 | qf2, qf2_40                   | rename the rear trail leg (body 10) to stand#, 7?                       |
| W0295 | raketenwerfer                 | rename turret (shield plate, 7) to shield?                              |
| W0296 | raketenwerfer                 | rename trail and body2 block (body 10) to stand#, 7?                    |
| W0298 | pdr25, pak44                  | naming rule for trails built from several parts?                        |
| W0299 | obice14940, obice210          | which towed guns carry a shield?                                        |
| W0301 | skoda_75mm_gebirgskanone      | rename body1 (sloped shield, 10) to shield, then look up the figure?    |
| W0302 | skoda_75mm_gebirgskanone      | wheel figure (0.5) by wheel type?                                       |
| W0303 | skoda_75mm_gebirgskanone      | split / rename the trail box (body 10) to stand#, 7?                    |
| W0304 | solothurn_hun                 | split the 1.8 m rifle box into barrel and stock?                        |
| W0306 | swg41                         | replace the solid 1.3 x 1 x 1 m gun box with frame bars?                |
| W0307 | swg41                         | rename body1 / body2 trails to stand#, 7?                               |
| W0308 | swg41                         | wheel figure (0.5) by wheel type?                                       |
| W0317 | type41_mountaingun            | rename turret (the shield, 3) to shield?                                |
| W0318 | type41_mountaingun            | rename body1 / body2 trails to stand#, 7?                               |
| W0319 | type4_200mm, _elite           | wheel figure (0.5) by wheel type?                                       |
| W0320 | type4_75mm, _elite            | rename body2 / body3 arms to stand#, 7 like standl / standr?            |
| W0321 | type4_75mm, _elite            | wheel figure (0.5) by wheel type?                                       |
| W0328 | vickers                       | wheel figure (0.5) by wheel type?                                       |
| W0329 | vickers_mgun                  | keep the 4 mm shield on the Vickers tripod?                             |
| W0332 | zis2, zis3                    | add a guide line for shield-to-shield and shield-to-axle slots?         |
| W0333 | skoda, swg41, type4s, vickers | wheel type for guns not in the wheel list?                              |
| W0334 | 3ro                           | add fuel 2 / inventory 0.2 boxes; move the engine box into the bonnet?  |
| W0335 | 3ro                           | turret block figure behind the 8 mm shield (now 10)?                    |
| W0338 | as423                         | add a crew box in the cab or drop the crew name in the def?             |

## Requests for shared or unlisted files

- pz_turret turret.vol (game paks, not on the batch list): mod copy with side bytes fixed by a vol.js script
  (triangles 16-17 -> right, 18-19 -> left); W0292.
- pz_turret.mdl (game paks): a mod copy to hold the mantlet box, if the owner says yes to W0293.

## Seen, not in the review

- Side check: my scratch probe (armorsim scene) and the armorview sheet do not agree on which world Y sign is left
  for every model; names were checked on the after sheets, not on the probe.
- type41_mountaingun gun42.mdl: other volume blocks also use scaled Matrix34 rows (0.77, 0.53 on cylinders).

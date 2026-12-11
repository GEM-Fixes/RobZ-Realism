# Model fixes, batch 17 (RobZ Realism 1.31.0), 2026-12-11

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh." Nothing was run in the game. Nothing committed. Backups: E:\RobZ Realism\backups\modelfix\17\.
After sheets: armour-sheets\review-2026-12-11\after\tank_medium\<name>.png (19 defs). Units: 20 per metre.
[I] = my pick, for owner review. x = what the x / _xx files will need later (not changed now).

## Fixes

| Row   | Units          | Wrong -> done (old -> new)                          | Cl | Source                        |
|-------|----------------|-----------------------------------------------------|----|-------------------------------|
| W0821 | pz4g (+_42,    | inturret pokes through the turret roof edge.        | M  | rule 1; HOWTO tested fix;     |
|       | _ger2), pz4h   | Cylinder 14.0 13.0 @ z 3.0 -> Cylinder 12.0 10.0    |    | turret mesh                   |
|       | (+_ger2, _vet) | @ z 4.1 (pz4g.mdl, pz4h.mdl)                        |    |                               |
|       |                | x: pz4g / pz4h x .mdl inturret, same cylinder       |    |                               |
| W0874 | su100, su85,   | incasemate bottom z 23.0 under body2 bottom 23.2.   | M  | rule 1; body2 mesh: half      |
|       | su122 (+guard) | Box 26.0 36.0 15.0 @ 11.0 -0.2 10.0 -> Box 26.0     |    | width >= 20.2, front x >=     |
|       |                | 35.0 13.5 @ 11.0 -0.2 10.75 (z 24.0-37.5)           |    | 26.5 at z 37.5                |
|       |                | x: su* x .mdl incasemate, same box                  |    |                               |
| W0877 | su122          | zipl1 0 on every face. no entry -> {thickness 6}    | R  | rule 13; su85.def:100         |
|       |                | x: su122 x def, add zipl1 6                         |    |                               |
| W0875 | su100 (+guard) | detail1 spare track back face 0.1. rear 0.1 -> 10   | M  | rule 7; BAL:7576              |
|       |                | x: x defs with detail1, rear 10                     |    |                               |
| W0876 | su85 (+guard)  | detail5 spare track back face 0.1. rear 0.1 -> 10   | M  | rule 7; BAL:7576              |
|       |                | x: x defs with detail5, rear 10                     |    |                               |
| W0828 | pz4j (+_vet)   | no cupola. pz4j.mdl box 13.1 13.1 5.45 at the pz4h  | G  | GoH panzer4j cupola 50 / 8;   |
|       |                | place; def 50 {top 8}, tag + part turret            |    | pz4h.def:105                  |
|       |                | x: pz4j x .mdl + def, add cupola                    |    |                               |
| W0829 | pz4j (+_vet)   | no turret bin. pz4j.mdl zip1 (pz4h\zip1.vol, same   | G  | GoH panzer4j basket 5;        |
|       |                | turret); def zip1 5. x: add zip1 (copy vol)         |    | pz4h.def:93                   |
| W0830 | pz4j (+_vet)   | 6 interior parts only. added inbody, inbody1,       | M  | pz4h.mdl (same hull / turret  |
|       |                | inventory, inventory1, inventory2, inturret (fixed) |    | mesh, same bone places)       |
|       |                | x: pz4j x .mdl, same boxes                          |    |                               |
| W0833 | pz5a           | no cupola. pz5a.mdl box 13.4 13.4 6.6 @ -6.55 6.70  | G  | turret mesh ring, side 0.886  |
|       |                | 16.0; def 73.2 {top 13.0}, tag + part turret [I]    |    | x dia; GoH panzer5a 80 / 16   |
|       |                | x: pz5a x .mdl + def, add cupola                    |    | CastSteel -> cast formula     |
| W0836 | pz5d           | no cupola. pz5d.mdl box 14.4 14.4 6.6 @ -6.47 6.59  | G  | as W0833, GoH panzer5d        |
|       |                | 15.67; def 73.2 {top 13.0} [I]. x: add cupola       |    |                               |
| W0853 | stug3f         | no crew / inventory. crew 13.2 12.8 25.0 @ 0 -2.6   | M  | stug3e crew.vol / inventory   |
|       |                | 0.74; inventory 13.4 13.0 9.2 @ -7.3 8.5 -6.76,     |    | .vol bounds (same hull)       |
|       |                | bone body [I]. x: same boxes                        |    |                               |
| W0856 | stug3f_8       | as W0853 [I]. x: same boxes                         | M  | as W0853                      |
| W0864 | stug4g (+_vet) | engine deck read 30. armor_engine t(30 30 30 12) -> | R  | box turned: side slot = deck  |
|       |                | t(30 10 30 30). x: x defs, same line                |    | / belly 10, top slot = hull   |
|       |                |                                                     |    | sides 30; GoH panzer4h engine |
| W0867 | stug4g (+_vet) | no cupola, MG shield, crew, inventory. stug4g.mdl   | G  | hull.ply ring 14.05 across,   |
|       |                | boxes, bone body: cupola 12.45 12.45 3.9, mgun_     |    | roof 39.0-42.85; mgun_turret  |
|       |                | shield1 8.5 8.66 5.44, crew, inventory; def cupola  |    | .ply; GoH stug3g.ext:77-83;   |
|       |                | 30 {top 10} tag body, mgun_shield1 6 [I]            |    | stug3g.def:132,145            |
|       |                | x: stug4g x .mdl + def, the 4 boxes and def lines   |    |                               |
| W0870 | stug4g_vet     | cab roof body2 top 30 -> 10; stug4g changed too     | H  | already ordered: BALANCE.md   |
|       | (+ stug4g)     | (same line) [I]. x: x defs, body2 top 10            |    | :4838 StuG IV roof 10         |

## Rows not fixed

| Row(s)                          | Why                                                                         |
|---------------------------------|-----------------------------------------------------------------------------|
| W0848 W0850 W0854 W0857 tracks  | false alarm: box top 1.16 m, track mesh top run reaches 1.23 m              |
| W0951 pz4e gun                  | scan wrong: barrel split over gun_rot.ply + gun_e.ply (to x 42.27)          |
| W1030 W1031 stug4g gun          | scan wrong: gun.ply -8.35..74.1 includes the breech; volume 36.2..73.8 is   |
|                                 | the bare barrel from the gun_rot end (37.5)                                 |
| W1037 su122 gun                 | scan wrong: volume 58.4..75.2 = gun.ply 58.55..75.23; rest is gun_rot       |
| W0817 pz4e engine               | false alarm: turned box, documented in the def, interior                    |
| W0816 pz4e body1 side 30        | already GoH (panzer4d base 30); owner note: real figure 20                  |
| W0823 W0826 body3 sides 20      | matches GoH engine2 base 20                                                 |
| W0824 W0831 missing skirt       | false alarm: shieldl6 is the turret skirt; 5 a side as GoH panzer4h / 4j    |
| W0825 W0832 turret skirt front  | needs a mesh tool (shieldl6 is a game-pak polyhedron)                       |
| W0834 W0838 pz5a / pz5d engine  | needs a mesh tool (polyhedron)                                              |
| W0839 W0840 pz5g belly / roof   | match GoH panzer5g (bottom 25, turret top 30)                               |
| W0843 sdkfz138_1 front          | keep: body1 front 15, the 10 is the glacis [G] grille_m.ext:34              |
| W0845 sdkfz138_1 body3          | question: are the 6 (front slot, corner faces) and 0.1 (+x face) plates?    |
| W0862 stug4g front              | already decided (owner Set 72, 50 + bolted 30 boxes, BAL:5112)              |
| W0846 sig33b, W0863 stug4g      | mantlet job: mantlet / gunrot in the mantlet face                           |
| W0868 W0869 stug4g_vet body2/7  | needs a mesh tool: body2 tris 14 / 15 one slope plane, partly in body3      |
| W0860 stug3g shieldr3 / r4      | false alarm: they sit on the right (y -1.61..-1.49), seen through           |
| W0872 stuh42 skirts             | needs a mesh tool: stuh42.mdl has no shield bones or meshes                 |
| W0878 su85 / su100 nose beam    | question: GoH su85 has a nose part (front 100 cast, top 60), su100 none.    |
|                                 | su85 body1.vol has no beam faces; su100 has two (faces 22-23, front byte,   |
|                                 | no free slot). Add a nose box 94.7 [I] to both, or keep as is?              |
| Q19 gun_breech (21 rows)        | not moved, game test decides: W1150 W1151 W1154-W1158 W1266 W1268-W1275     |
|                                 | W1414 W1480 W1481 W1512 W1513 W1518 W1527                                   |

## Questions for the owner (Q rows)

- W0818 pz4e body3, W0837 pz5d body1, W0842 sdkfz138_1 body6, W0847 sig33b body2, W0849 stug3e body1/3/4,
  W0865 stug4g body2/7: 0.1 strips. Real plate faces (then fix the side byte) or hidden edges?
- W0822 pz4g detail4, W0827 pz4h detail4: stowage / exhaust box reads 20. What figure for stowage boxes?
- W0835 pz5a engine: outer engine volume (deck 17) against the interior engine of pz5g. Which convention?
- W0852 stug3f, W0855 stug3f_8, W0866 stug4g, W0871 stug4g_vet gun_breech 0: what breech figure (Q18)?
- W0858 stug3f_8 body4-6: 30 add-on plates over 50 base. Keep the stack until the in-game stack test?

## Requests for shared files

- None.

## Seen, not in the review

- stug4g.def had the same cab roof 30 line as stug4g_vet; changed both so the pair matches [I].
- stuh42: shieldl1/l4/r1/r4.vol and the shield components in stuh42.def have no model part behind them.
- stug4g mgun_shield1 is a body-bone box; the MG mount (bone turret_mgun) can turn, the box does not follow [I].

## Checks

- armorview: one --batch run, 19 defs, all ok; json in E:arsenal-tmpwave28FIXafter-json.
- avdiff (before 2026-12-10/11 json -> after): only intended rows changed. pz4g x3: inturret now interior; pz4h x3: 0
  differences; pz4j x2: NEW inbody, inbody1, inventory 1/2/-, inturret, zip1 5, cupola 50/8; pz5a / pz5d: NEW cupola
  73.2 / top 13; stug3f / stug3f_8: NEW crew 1, inventory 0.1; stug4g x2: body2 top 30 -> 10, engine slots (box
  frame) top/bottom 12 -> 30, left/right 30 -> 10, NEW cupola, mgun_shield1, crew, inventory; su85 / su100 (+guards):
  spare track rear 0.1 -> 10, incasemate now interior; su122: zipl1 0 -> 6, incasemate now interior.
- After PNGs looked at (stug4g, pz4j, pz5a, su122, stug3f): engine deck reads 10 from the top, cupola on the left of
  the casemate / turret, MG shield on the right, interior boxes dashed, zipl1 6 shown.
- defcheck: whole mod, 14854 files: 2 findings, both LAMP_GLASS_BONE_MISSING in flashlight.def (not mine);
  none in the 19 changed defs or their .mdl files.

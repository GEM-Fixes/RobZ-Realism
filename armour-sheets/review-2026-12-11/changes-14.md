# Wave 28 model fixes, batch 14 (2026-12-11)

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh". Mod: robz realism mod 1.31.0, folder resource/entity/-vehicle/tank_medium (TM below).
Backups: E:\RobZ Realism\backups\modelfix\14\<path>. Edit script: E:\arsenal-tmp\wave28\FIX\14\edit.js.
After sheets: review-2026-12-11\after\tank_medium\<name>.png. Nothing was run in the game. Nothing committed.
Units: 20 model units = 1 m. Class: R rule, M mesh, G Gates of Hell, H history, Q owner question.

## Fixes

Row        Unit(s)                     Cl  Old -> new
---------  --------------------------  --  ----------------------------------------------------------------
W0657      hetzer, hetzer_ss,          M   no interior set -> inbody 46x25x14, inbody1 8x10x10,
           flammpz38                       inventory 22x10x12, incasemate 27x28x12 on bone body [I]
W1453      ho-i                        M   mantlet bone turret Pos(0 -0.48 0) -> bone gun_rot, inverse matrix
W1287/88   jagdpanzer_iv_l48(_ss)      M   gun Cylinder 1.4964 74.6669 at x 40.806 -> 1.4964 50.73 at x 28.83
W0952-55   m149, m149_vet              M   gun translation 5.6797 0.2386 -0.8625 -> -9.115 0.188 5.704
W0684      m149, m149_vet              M   Crew translation 0 0 0 -> 11.9 0 -0.8
W1299      m3grant                     M   gun Cylinder 0.9 21 at z 4.1589 -> 0.9 27.6 at z 7.42
W1265      m3grant                     M   gun2 Cylinder 1.535 21.85 at z 10.1774 -> 1.535 15.6 at z 6.94
W0698      m3grant                     R   armor_engine t(40 38 38 25) -> t(25 38 38 25)
W0752      m4sherman                   Q1  no ring -> ring Cylinder r 18.4 l 1.7 on body, def 19.5 [I]
W0710      m4a2                        Q1  no ring -> ring Cylinder r 18.4 l 1.7 on body, def 19.5 [I]
W0713      m4a2_76w                    Q1  no ring -> ring Cylinder r 19.6 l 1.2 on body, def 19.5 [I]
W0674      kblitz                      G   armor_engine t(30 30 30 20) -> t(10 30 20 10) [I]
W0671      kblitz                      R   dead line {volume "gun" {thickness 25}} -> comment
W0691      m19                         R   dead line {volume "gun" {thickness 25}} -> comment
W0690      m19                         M   inbody, inbody1, engine box width 34 -> 31

Why and source, per row:
- W0657: rule 15 interior set. Boxes copied from hetzer_ger2/hetzer.mdl:474-555 at the same world places; the
  hulls of both models match within 0.1 m. incasemate is 1 unit shorter at the rear because it touched the
  sloped rear roof of body.vol (plane -0.39 x + 0.92 z = 16.03). Values: tank_unarmed.ext defaults, no def line.
  After: all 4 boxes interior.
- W1453: the mantlet mesh sits on gun_rot, so the volume did not elevate with the gun. The matrix is the inverse
  of the gun_rot rest matrix; the rest place is the same (bbox 0.89..1.15 / -0.20..0.19 / 1.67..2.15 m).
- W1287/88: the gun cylinder ran 1.19 m past the gun.ply muzzle. It now ends at the muzzle, world x 4.32 m;
  the breech end is kept.
- W0952-55: the gun cylinder lay below and behind the barrel. gun149.ply muzzle slice: x 1.05..1.38,
  y -0.05..0.16, z 2.02..2.23 m. The axis is now at y 0.05, z 2.12 m, span x -2.85..1.38 m; length kept.
- W0684: the Crew box stood half out of the hull. It now sits inside body2 (x 0.20..1.17, top 1.42 m):
  x 0.22..1.11, z 0.50..1.40 m.
- W1299 / W1265: both cylinders now end at the mesh muzzles, 2.47 m and 1.50 m.
- W0698: engine.vol is authored turned. Its deck faces carry side byte front, so the deck read 40; the real
  front end reads right (38). Front 25 = deck figure, so no real face changes except the deck (rule 7).
- W0752 / W0710 / W0713 (Q1 exception): ring band under the raised turret, on the turret axis, sized from the
  mesh gap. Value 19.5 = GoH m4_75_early.ext armor1 (turret ring armor), rolled 1:1. Turret axis (-0.075,
  -0.039) m, bottom 1.876 m, radius 0.93..1.07 (m4); (-0.101, -0.001) m, bottom 1.851, radius 1.06..1.19
  (m4a2_76). Def line: {volume "ring" {tags "body"} {component "body"} {thickness 19.5}}.
- W0674: GoH panzer4j.ext engine1 (front 10, sides 30, rear 20, bottom 10) and engine2 (top 10). The upper
  engine sides there are 20, which needs a volume split (not done).
- W0671 / W0691: the models have gun1 / gun2 only. Precedent: the 12-03 "turre" comment-out.
- W0690: body1.vol side plane 0.98 y - 0.21 z = 17.47 leaves half width 15.9 units at the box floor (z -9);
  the 34-wide boxes poked out and showed as 2 / 25 mm strips from the bottom, front and rear.

x follow-up (after the owner review): copy each change into the matching x / xx files:
- mdl copies: hetzer (4 boxes), ho-i (mantlet re-bone), jpz4l48 (gun), m149 (gun, Crew), m3grant (gun, gun2),
  m4 / m4a2 / m4a2_76 (ring volume), m19 (3 box widths).
- def copies: the ring def line, the kblitz engine line, the m3grant engine line, and the two dead gun lines.

## Rows checked, no change

Row    Unit            Why
-----  --------------  ----------------------------------------------------------------------------------------------
W0656  hetzer          detail15 does not exist; detail5 is the remote MG shield box sized on the mesh (above the roof)
W0675  m10wolverine_42 owner "74.2 a" already switched the 1942 counterweights off (BALANCE.md)
W0715  m4a2_76w        nose 103.5 = GoH m4a1_76w cast 107.9 through the cast formula (decided 2026-11-30)
W0693  m36, m36_vet    bands 44.1 / 103.4 are the decided M36 nose split (BALANCE.md:5034, GoH m36_gmc.ext); the M10
                       44.1 rule (owner 74.1 a) is for the M10 only. Owner question if one value is wanted.
W0689  m19             front 12.7 kept: history check gives hull front 0.5 in (13 mm) [H] (RM Sotheby's M19A1 lot notes)
W1454  hummel          mantlet = gun shield on gun_rot1/shield, traverses but does not elevate: scan wrong
W1521  kblitz          gun_rot volume follows turret.ply (the gun housing): scan wrong
W0677  m1139           no wall face of turret.vol reads 7: walls read 14 / 30; 7 is the slot of the floor faces
                       (byte top on the down faces). Needs a ray check on the right rear corner; left.

## Rows not fixed

Row    Unit              Kind              Why / question
-----  ----------------  ----------------  ------------------------------------------------------------------------
W0665  hummel            needs mesh tool   body4 bottom edge sliver lies on the body1 glacis; raising it double counts
W0669  jagdpanzer_iv_l48 needs mesh tool   engine1 2 cm strip, polyhedron outline
W0712  m4a2              needs mesh tool   engine 1 cm strip, polyhedron outline
W0673  kblitz            needs mesh tool   track boxes equal the track mesh bounds within 3 cm; a run-only shape
W0680  m1139             needs mesh tool   needs a .vol outline (same for W0688 m149, W0692 m19)
W0667  jagdpanzer_iv_l48 owner question    skirts: model has no shieldl1 / shieldr2 bones (meshes on disk, unused).
                                           Add skirts as invisible armour, or leave without skirts?
W0697  m3grant           owner question    75 sponson rotor shield is named gun2_rot and reads 7 (cradle). Rename it
                                           and give it the shield value? (bone names gun / gun2 are swapped too)
W0681  m12gmc            owner question    body4 0.1 strip comes from a gap between body3 top and the sponsons: set
                                           38.1 on body4 sides (double counts behind body3) or close it in the mesh?
W0755  m4sherman         owner question    cupola: the RobZ turret mesh has no cupola (flat top). Add a box anyway?
W0753  m4sherman         owner question    interior set: no sibling set to copy. Build one from the hull mesh?
W1012/13 m12gmc(_vet)    owner question    mantlets on the traverse bone mantlet; mantlet3 may be the recoil cylinder.
W1022/23 W1083/84                          Move them to the elevating bone, or keep (needs a look in game)?
W0676  m1139             H not done        engine deck / sides / rear lookup not done (no GoH Italian model)
W0685  m149              H not done        engine sides / rear lookup not done
W0663  ho-i              Q15               mantlet faces hidden in every view: keep as is?
W0670  jagdpanzer_iv_l48 Q7                interior engine boxes vs outside engine volume: which convention?
W0672  kblitz            Q rule 7          0.1 body1 top front edge strip: side-on view or real face?
W0678  m1139             Q rule 7          0.1 body2 bottom edge strip: side-on view or real face?
W0679  m1139             Q8                capitalised names Inventory / Crew: rename to lower case?
W0682  m12gmc            Q11               solid 0.1 inventory boxes in the open bed: keep?
W0686  m149              Q rule 7          0.1 underside overhang of the turret mount: real face?
W0687  m149              Q8                capitalised names Engine / Crew / Inventory: rename?
W0699  m3grant           Q18               gun_breech reads 0: give it a value?
W0711  m4a2              Q rule 7          0.1 strips at body / body2 corners: side-on view or real faces?
W0714  m4a2_76w          Q rule 7          same as W0711
Q19    24 rows           gun_breech        W1140 W1199-1201 W1203-1204 W1223-1225 W1228 W1233-1236 W1300-1304 W1328
                                           W1357-1359 W1403 W1407 W1514 W1523-1524: left, a game test decides

## Requests for shared or unlisted files

- TM/m3grant/engine.vol (not in batch 14): re-tag side bytes (deck faces -> top, front end faces -> front); then
  armor_engine front can go back to the real front value.

## Seen, missed by the reviewers

- m149: with the Crew box moved inside body2, the gun_breech box at the model origin (Q19 rows W1523/W1524) is
  now seen from outside (avdiff: interior true -> false); it was hidden by the misplaced Crew box before. Part of
  the Q19 game test. A thin Crew sliver (1 mm) still shows at the body2 edge in the front and left views.
- kblitz armor_engine reads arg 2 for both sides and arg 4 for top and bottom: the belly under the engine now
  reads 10 (was 20), matching GoH engine1 bottom 10.
- m3grant: the engine deck now reads 25; one engine side strip still reads 38 from above (side-tagged face).
- m36 body1 nose: the right side faces of body1.vol carry side byte left (3); harmless while left = right, but
  worth a re-tag when the vol is next touched.

## Checks

- avdiff before (P\json\data) against after (FIX\14\json): only the rows above changed. hetzer / hetzer_ss /
  flammpz38: 4 new interior boxes; ho-i: mantlet re-boned, same values (50 / rear 10), same bbox; jpz4l48: no
  value rows changed, gun bbox x max 5.52 -> 4.32 m; kblitz: 4 engine rows; m19: 3 boxes interior false -> true;
  m149: gun bbox z 1.71..1.88 -> 2.04..2.20 m, Crew inside body2, gun_breech interior flag (see above);
  m3grant: engine front 40 -> 25, gun / gun2 bboxes end at the muzzles; m4sherman / m4a2 / m4a2_76w: new ring
  19.5, bbox z 1.80..1.89 / 1.80..1.86 m under turret1 (bottom 1.88 / 1.85 m).
- After PNGs looked at: m4sherman, m149, m3grant, m19, hetzer. Findings gone on those sheets.
- defcheck on the tank_medium folder (790 files, as64): 0 findings. The whole-mod run did not finish in 10
  minutes (the PC was loaded by the other workers), so it was run on the folder only.
- Nothing was run in the game.

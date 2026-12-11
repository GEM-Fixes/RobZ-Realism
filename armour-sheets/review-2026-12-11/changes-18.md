# changes-18 - RobZ Realism 1.31.0 model fixes, batch 18 (T-34 family, Turan, Zrinyi, Welberwind)

Date 2026-12-11, worker 18. Owner order 2026-12-10: "Fix all of the model issues by established rules,
reference to the mesh shape, and reference to goh". NOTHING WAS RUN IN THE GAME. Nothing committed.
No x file touched. Backups: E:\RobZ Realism\backups\modelfix\18\ (same relative paths).
Every def / mdl change has a dated comment in the file. .vol side bytes changed through
tools/lib/model/vol.js (side bytes only, file length kept). Paths are under resource/entity/-vehicle/tank_medium/.
After sheets: armour-sheets\review-2026-12-11\after\tank_medium\ (17 defs). Area order t(front side rear top).

## 1. Fixes

Row      Unit(s)              Wrong                              Done: old -> new                          Cl Source
-------  -------------------  ---------------------------------  ----------------------------------------  -- ----------
W0881    t34_3, t34_3_guard   inventory 5 (interior box)         def inventory 5 -> 0.1                    R  rule 1/4
W0881+   t34_3_ger2 (missed)  same inventory 5 on the sister     def inventory 5 -> 0.1                    R  rule 1/4
W0882    t34_3_ger2           def zipl1 block, model had none    t34-85.mdl: zipl1 box added (copy of      M  mesh
                                                                 t34_3, same mesh detail3.ply y 1.31..1.38
                                                                 m); def block active again, thickness 6
W0884    t34_3_fin, _fin_vet, engine area side 60, sisters 45    t(30 60 45 22) -> t(30 45 45 22)          R  sister
         t34_3_elite
W0885    t34_42m              engine area unlike t34_42          t(30 40 45 20) -> t(45 40 40 16)          R  sister
W0886    t34_3_elite          right screens named shieldl3/l6    t34-85c.mdl: shieldl3 -> shieldr3,        R  mesh y<0
                              (scripts test names exactly)       shieldl6 -> shieldr6 (bones kept); def
                                                                 maps them to components shieldl3/l6
W0889    turan1, turan1_44,   body1 sponson undersides read      body1.vol k0 k1 side byte bottom -> front M  normal
         turan2, turan2_vet,  bottom 0.1 (first face of the      (plane group first face); 8 faces read    [I]
         turan3, turan3_vet   plane group), 2 seen 5-9 %         0.1 -> 50 (turan1/2) / 75 (turan3)
W0891    turan2, turan2_vet   engine rear 20, sisters 25         t(25 25 20 22) -> t(25 25 25 22)          R  BAL:5150
W0892    turan3, turan3_vet   body2 nose faces k24/k25 read top  body2.vol k24 k25 top -> front:           M  normal
                              0.1, seen 82-86 % (x 2.1-2.3 m)    0.1 -> 75                                 [I]
W0895    welberwind           def names "gun", model has only    {volume "gun" {thickness 25}} commented   R  model
                              gun1-gun4                          out
W0898    zrinyi1, zrinyi2     body2 under faces read bottom 0.1  body2.vol k0 k1 k7 k12 bottom -> front:   M  normal
                              seen 5 %                           0.1 -> 75, none left                      [I]
W1098    t34_42               gun cylinder 59.6 long, front      Cylinder 1.14022 59.648 at x -3.087 ->    M  barrel
W1099    t34_42m              short of the muzzle                48.8901 at x -8.466 (t34_42.mdl,              mesh
                                                                 t34_42stz.mdl); front now at the muzzle
W1160-   turan1, turan1_44,   coaxial MG barrel mesh with no     new Volume "mgun2" box 3.42 x 3.60 x 9.26 G  mesh,
W1165    turan2, turan2_vet,  volume (gun scan 0.46 m barrel)    on bone mgun2 (5 mdl); def mgun2              BAL:4524
         turan3, turan3_vet                                      thickness 6 (6 defs) [E] Maxim barrel 6
W1306    zrinyi1              gun cylinder short of the muzzle   Cylinder 1.23807 48.9333 at x 23.852 ->   M  barrel
                                                                 53.1414 at x 25.956 (front at muzzle)         mesh

[I] notes:
- W0889 / W0898: sponson undersides now read the front value. The turan defs say the front slot also holds the
  sponson undersides; thick for an underside, but no 0.1 hole. Owner may prefer a belly figure.
- W0892: face normal (0.24 0 0.97) is mostly up; top slot of body2 is 0.1 (stand-in), so front was picked.
  Owner: keep 75 or a deck figure?

Checks: avdiff before/after shows only the intended rows (inventory, engine slots, mgun2 NEW, zipl1 NEW,
shieldr3/r6 names). avdiff does not show cylinder length or per-face side byte reads; those were checked in
the after PNGs (t34_42 gun now reaches the muzzle, turan3 nose 75) and by the trace simulation.

## 2. x file follow-up (not done; after review)

- t34_42_xx (t34_42_xx.mdl, t34_42stz_xx.mdl), zrinyi1_xx.mdl: same gun cylinder change.
- turan1_x, turan2_x, turan3_x, turan3_vet_x .mdl: add the mgun2 box; turan _xx defs: mgun2 thickness 6.
- _xx defs for engine / inventory: t34_3_xx, t34_3_fin_xx, t34_42m_xx, turan2_xx (+ _vet).
- welberwind_xx: the "gun" line. t34_3_elite_xx: shieldr3 / shieldr6 names if the x model has them.
- byte copy of changed .vol into the x copies: turan1_xx, turan2_xx, turan3_x/_xx body1 + body2,
  zrinyi1_xx / zrinyi2_xx body2.
- t34_3_ger2_xx: zipl1 (mdl block + def), inventory 0.1.

## 3. Rows not fixed

Not a fault / scan artefact / already decided:
- W0790 ot_t34_3 body4: driver hatch, GoH 75 cast -> 68, already decided (as t34_3).
- W0879 t34_1 zipl1: left box mesh present; right side holds only body.ply, no box mesh; no zipr1 [I].
- W0880 t34_2 family inturret: armorview marks it interior in all three defs.
- W0888 t34m body1-3 floors 20/16/13: [G] GoH t3476_43 values of 2026-11-30, already decided.
- W0890 turan shieldr7: turret rear screen (y -0.59..0.58); each side has two screens; names right.
- W1038-W1041 welberwind gun1-4 "too-short" 0.48 vs 0.5: volumes cover the tube ahead of the mount.
- W1218-W1220 t34_2 family gun "too-long": front at the muzzle (0.04); scan measured only the exposed tube
  (1.59 m), the F-34 barrel is 3.16 m.
Needs a mesh tool / file outside the batch:
- W0788 / W0789 ot34_2: turret1 is a cylinder (front 70 on every face); every face of turret2.vol is labelled
  top (sides read 20). turret2.vol is vanilla (game pak only); turret split Q-39.3 is open.
- W0894 welberwind body2 k12 (overhang underside z 1.26, seen 5 %) reads bottom 0.1; setting its byte changes
  no read, the node first face decides. Needs a node walk; body3 none exposed.
Mantlet (held for the GoH mantlet job): W0883, W0897, W1033, W1366, W1367, W1462-W1468, W1495, W1528, W1529.
Q19 gun_breech (left by rule): W1382-W1386, W1408, W1409, W1486, W1487, W1494, W1496-W1504, W1519, W1520,
  W1522.
Questions for the owner:
- W0887 t34m / t34m_single mine roller: one drum volume or two disc groups, and which figure?
- W0899 approve a mod-wide scan for def blocks naming volumes the model lacks (t34_41, welberwind seen)?
- W0892 / W0889 (see [I] notes).

## 4. Requests for shared / other files

- ot34_2 turret2.vol (vanilla, not in the mod): a mod copy with side bytes by normal, after Q-39.3.

## 5. Seen, not in the worklist

- t34_3_ger2.def inventory 5 (fixed above as W0881+).
- turan3 body3 bottom faces read 0.1 from below (bottom view); belly figure, not touched.
- turan1 and turan2 body1.vol are byte-identical files; both changed the same way.

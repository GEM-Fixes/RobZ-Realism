# Model fix batch 09 (tank_heavy: KV-1, KV-1S, SU-152, M26, M26E4, Pz VI E hun, VK 75.01, Sd.Kfz. 182 B)

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh". Worker 09, 2026-12-11. Nothing was run in the game. Nothing committed. No x file changed.
Backups: E:\RobZ Realism\backups\modelfix\09\<path>. After sheets: review-2026-12-11\after\tank_heavy\<name>.png.
Every changed block carries the dated owner comment with "Was:". [I] = own pick for owner review.
Checks: one final armorview batch (15 defs, all ok), avdiff per def (only intended rows), after PNGs looked at.

## Fixes (what was wrong, what was done)

Unit groups: KV3 = kv1_40 kv1_41 kv8_41; KVS = kv1s kv1s_42 kv1s_guard; M26 = m26_pershing
m26_pershing_vet; E4 = m26e4 m26e4_ace; PZH = pz6e_hun pz6e_hun_vet.

| Row(s)      | Units     | Was wrong                                    | Done (old -> new)                       |
|-------------|-----------|----------------------------------------------|-----------------------------------------|
| W0465 W0470 | KV3, KVS, | kv1_41\body1.vol and engine.vol 1-2 cm wider | vertex y clamp by vol.js script: body1  |
| W0499 part  | su152     | than body2/3 (+-0.91 m): inner 0.1 bottom,   | +-0.93 -> +-0.91 m (8 vertices), engine |
|             |           | rear, front strips showed (0.15 m2 bottom)   | -0.92..0.93 -> -0.91..0.91 m (12)       |
| W0492       | pzkpfw756 | same: pzkpfw756\body1.vol +-0.93 m           | y +-0.93 -> +-0.91 m (8 vertices)       |
| W0466 W0469 | KV3, KVS, | crew box (1) seen through hairline slots at  | crew Box height 12.0458 -> 9.0, centre  |
| W0498       | su152     | z 1.14-1.16 m (su152 front 0.024 m2)         | z -0.346939 -> -1.869839 (5 mdls) [I]   |
| W0463       | KV3       | slot 6-8 cm under the turret, no ring        | def box ringband, body bone, component  |
|             |           |                                              | body, 50.4 x 36.4 x 1.8 at 3.5 0 12.4:  |
|             |           |                                              | 75, top 40, bottom 0.1 [I]              |
| W0468       | KVS       | slot 3-6 cm under the turret, no ring        | ringband 45.2 x 36.4 x 2.9 at 6.9 0     |
|             |           |                                              | 12.95: 68, top 40, bottom 0.1 [I]       |
| W0490       | pzkpfw756 | slot 12 cm, only the ram behind              | ringband 52.4 x 36.4 x 5.0 at 11.42 0   |
|             |           |                                              | 13.44: 100.2, top 30, bottom 0.1 [I]    |
| W0494       | sdkfz182b | slot 5-10 cm under turret, turret1, turret2  | ringband 70 x 50.8 x 2.2 at -4.26 -0.1  |
|             |           |                                              | 14.04: 80, front 100, top 40, bot 0.1   |
| W0475 W0478 | M26, E4   | open slot under the mantlet in front of the  | def box turret_low, turret bone, 6.4 x  |
|             |           | turret (x 1.12..1.42, z 1.58..1.82 m)        | 25.6 x 5.4 at 23.366 -0.253 -4.565: 69, |
|             |           |                                              | front 96.9, top 20.7, rear/bot 0.1 [I]  |
| W0476 W0479 | M26, E4   | body4 / body5 left 0.1 on the OUTER lower    | body4, body5 left 0.1 -> 69 (4 defs)    |
|             |           | sponson faces (0.05 m2 a side, 0.04 below)   | [I]                                     |
| W0479 part  | E4        | shield1 right 0.1 on its lower edge face,    | shield1 right 0.1 -> 13 [I]             |
|             |           | seen from below (0.042 m2)                   |                                         |
| W0467       | KVS       | mantlet2 right 4: that byte is the FRONT     | mantlet2 right 4 -> 75.3 [I]            |
|             |           | faces of the centre cheek, seen front / top  |                                         |
| W0471       | KVS       | no cupola volume (rule 15)                   | def box cupola, turret bone, 20.8 x     |
|             |           |                                              | 10.5 x 5.0 at -2.9 5.7 16.1: 53, top    |
|             |           |                                              | 25, bottom 0.1 [I]                      |
| W0487       | PZH       | turret2 is the stowage bin, read turret      | renamed zip1 in def and mdl, component  |
|             |           | 82 / 25                                      | zip1, thickness 5                       |
| W0499 part  | su152     | body4 top 0.1 seen from above: front strip   | body4 top 0.1 -> 30; def box body5,     |
|             |           | x 2.44..2.98, rear x -3.30..-3.18 (0.78 m2)  | body bone, 10.8 x 36.8 x 0.8 at 56.3 0  |
|             |           |                                              | 3.0: 60, bottom 0.1 [I]                 |

## Sources and x follow-up

| Row(s)      | Cl | Source                                                    | x follow-up                         |
|-------------|----|-----------------------------------------------------------|-------------------------------------|
| W0465 W0470 | M  | mesh measure of the vols (body2/3 +-0.91 m); side bytes   | none: the x mdls hold no Polyhedron |
| W0492 W0499 |    | and faces kept                                            | volumes                             |
| W0466 W0469 | M  | crew world z 0.65..1.25 -> 0.65..1.10 m; slots from the   | none (no crew box in x)             |
| W0498       |    | gap scan                                                  |                                     |
| W0463       | Q1 | gap scan z 1.55..1.63 m; GoH kv1_40 / kv1_41 / kv8 have   | add the 3 def lines to kv1_40_x,    |
|             |    | no ring: thinner of hull side 75 and turret side 75 / 90  | kv1_41_x, kv8_41_x if the x model   |
|             |    |                                                           | keeps a turret                      |
| W0468       | Q1 | GoH kv1s.ext turret7 base ring 75 cast 0.8063, A1 = 68.0  | same, kv1s*_x defs                  |
| W0490       | Q1 | GoH pz756r.ext turret3 ring 105 cast, A1 = 100.2          | same, pzkpfw756_x.def               |
| W0494       | Q1 | GoH tiger2p.ext turret2 Turret Ring 80, front 100 (1:1);  | same, sdkfz182b_x.def               |
|             |    | top 40 = hull roof (GoH 25 would sit under deck 40)       |                                     |
| W0475 W0478 | M  | turret.ply to x 1.30, gun_rot.ply to x 1.41 at z 1.55..   | m26_pershing_vet_x, m26e4_xx,       |
|             |    | 1.89 m; front 96.9 = turret front (GoH cast 102 x 0.9498) | m26e4_ace_xx: add if turret kept    |
| W0476 W0479 | M  | body4.vol / body5.vol tris 0-1 carry the left byte; 69 =  | x defs: same slot where the glacis  |
|             |    | GoH m26_pershing.ext:29 cast 76 x 0.9082                  | edge pieces exist                   |
| W0479 part  | M  | probe bottom view x 2.56 z 0.95; back face stays hidden   | m26e4_xx defs: same                 |
| W0467       | H  | GoH kv1s.ext turret3/4 82 cast = 75.3; turret5 front 5 is | kv1s*_x defs if mantlet2 is there   |
|             |    | the gun slot hidden behind the mantlet                    |                                     |
| W0471       | G  | GoH kv1s.ext cupola 60 cast -> 53, top 30 -> 25 (A1);     | kv1s*_x defs if wanted              |
|             |    | size HOWTO d slab, taken down to the turret volume top    |                                     |
| W0487       | R  | rule 4 soft stowage; GoH tiger1e.ext:97 basket 5; as      | no pz6e_hun x folder found          |
|             |    | pz6e.def zip1 5                                           |                                     |
| W0499 part  | M  | GoH su152.ext engine2 top 30, body1 Hull Nose 60          | su152_x.def: body5 + top 30 if the  |
|             |    |                                                           | x model keeps body4                 |

Notes: ring bands are y +-0.91 m (hull side width) so their 0.1 bottom stays covered; a first draw at +-0.92 showed
a sliver. The kv1s cupola box was taken down to the turret volume top after the first draw showed a slot under it.
avdiff side effect on the 7 KV / SU-152 defs: crew is now interior (intended); gun_breech (Q19, at the model origin,
left) is no longer flagged interior; no value changed.

## Rows not fixed

| Row(s)                   | Why                                                                                  |
|--------------------------|--------------------------------------------------------------------------------------|
| W0459 jagdtiger(_ger2)   | scan artefact: body2 / body3 bottom faces (normal 0.05 0 -1) hit at a 3 degree      |
|                          | graze from the front; side bytes right [I]                                           |
| W0480 m26e4(_ace)        | shield3 / shield4 right 0.1 = back face against the hull, never hit from outside     |
|                          | (probe); inner 0.1 is rule A17                                                       |
| W0491 pzkpfw756          | already decided: body4-6 are spaced applique plates (owner "Spaced plates are their |
|                          | own thing", GoH pz756r.ext:56-72)                                                    |
| W0500 su152              | already decided: tracks 30 = GoH su152.ext:15 (owner "5.2 change to gates")          |
| W0495 sdkfz182b          | scan artefact: body1 bottom hit in one column at y -0.98 m only (seam), 0.08 m2      |
| W1173 sdkfz182b          | mantlet.vol centre 1.14 m beyond the mantlet mesh: needs a mesh tool                 |
| W1421-W1433 (13 rows)    | wrong-bone score 0.5 (mantlet on the turret bone, not gun_rot): re-boning a          |
|                          | polyhedron needs a mesh transform: needs a mesh tool                                 |
| Q19 gun_breech (32 rows) | coordinator: leave. W1089 1115 1117 1120 1121 1316 1324-1327 1329-1332 1361-1365    |
|                          | 1381 1390-1395 1401 1402 1469                                                        |

Questions for the owner:
- W0461 W0472 W0477 (Q7): engine box values on kv1 / kv1_42 / kv1_guard / kv2, kv85(_guard), m26: keep as read?
- W0462 (Q13): kv1 and kv1_42 sheets are identical: should the 1942 model differ (cast turret, armour)?
- W0464: kv1_40 turret screens 30 match GoH kv1_40e.ext:10-15; GoH kv1_41 and kv8 have no turret screens (turret
  90), yet kv1_41 / kv8_41 keep shieldl10 / shieldr10 at 25: remove them there or keep?
- W0481 m26e4(_ace): zip1 is the turret rear counterweight (50, GoH t26e4.ext:57) in stowage component zipl1:
  rename (turret_cw) and move to component turret, or keep it a tearable part?
- W1237-W1240 W1261 W1279-W1284 (11 rows): ball MG barrels 0.25-0.31 m have no volume: add a Cylinder on the
  mgun bone? It needs a component for the MG (none set in these defs), so not done.
- W0471 other units on the row (kv85, m26, pz6e_hun, pzkpfw756, sdkfz182b): cupola boxes need a mesh slab per
  model; only the kv1s family was done. Go on with the others?

## Requests for shared files
- none.

## Seen, not on the worklist
- kv1_41\kv-1_1942.mdl is used by no def in the mod.
- su152: mantlet rear 0.1 seen from the top (0.03 m2, behind the mantlet) and a body1 0.1 sliver in the front view.
- m26e4: shield1 over body1 / trackright, small open cells in the side gap scan (< 0.01 m2).
- sdkfz182b: under the long mantlet (x 1.42..2.50 m, z 1.90..2.12) the side view is open to the hull roof; real
  space under the overhang, left open.
- kv1_41 bottom view still shows body2 0.1 slivers (as before the fix).

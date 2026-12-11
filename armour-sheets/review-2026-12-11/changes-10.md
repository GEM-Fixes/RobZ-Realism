# Wave 28 model fixes, batch 10 (BT, L3, Tiger, Sturmtiger, BM-8-24)

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh." Worker 10, 2026-12-11. Nothing was run in the game: every fix below is [T] (needs a game test).
No x file was changed. Backups: E:\RobZ Realism\backups\modelfix\10\ (same paths as in the mod).
After sheets: armour-sheets\review-2026-12-11\after\tank_light\ and \tank_heavy\.
Measures: vehicle frame, metres, from the model meshes (scratch E:\arsenal-tmp\wave28\FIX\10\scn.js, faces.js).

## 1. Fixes made

Columns: row / unit / what was wrong / what was done, old -> new / class / source. [I] = my pick for review.

| Row   | Unit(s)         | Wrong                        | Done, old -> new              | Cl  | Source                |
|-------|-----------------|------------------------------|-------------------------------|-----|-----------------------|
| W0507 | bt42            | crew box top 1.60 m over     | crew box H 20.7453 -> 18.0 u, | M   | hull mesh roof        |
|       |                 | roof 1.48                    | top 1.46 m                    |     |                       |
| W0507 | bt42            | open gap roof - raised       | new ring cyl. r 0.75 m z      | Q1  | turret.ply; 15/15     |
|       |                 | turret vol.                  | 1.47-1.62, 15 [I]             |     |                       |
| W0508 | bt42            | body1 rear 0.1 strip, left   | engine.vol sides flush: y     | M   | hull mesh -0.74/0.89  |
|       |                 | side                         | -0.80/0.85 -> -0.74/0.88 m    |     |                       |
|       |                 |                              | (10 vertex moves)             |     |                       |
| W0509 | bt42            | engine front 0.1 strip,      | same engine.vol move          | M   | mesh measure          |
|       |                 | right side                   |                               |     |                       |
| W0510 | bt42            | mantlet 13 under turret      | armor_mantlet t(13) -> t(15)  | H   | [G] bt42.ext turret2  |
|       |                 | front 15                     | [I]                           |     |                       |
| W1369 | bt42            | gun_rot box 0.22 m under the | moved up 4.5 u: z 1.65-1.90   | M   | gun.ply z 1.87-2.14   |
|       |                 | barrel                       | -> 1.87-2.12 m                |     |                       |
| W1434 | bt42            | mantlet on turret, does not  | re-boned turret -> gun_rot,   | M   | gun_rot.ply span      |
|       |                 | elevate                      | pose kept [I]                 |     |                       |
| W0512 | bt5             | crew box top 1.88 m over     | crew box H 28.9779 -> 21.8 u, | M   | hull mesh roof        |
|       |                 | roof 1.54                    | top 1.52 m                    |     |                       |
| W0512 | bt5             | gap under sloped turret vol. | new ring cyl. r 0.66 m z      | Q1  | turret_out01; 13/15   |
|       |                 | rear                         | 1.54-1.63, 13 [I]             |     |                       |
| W0513 | bt5             | mud guards 10                | ("shield" args 10) -> 5       | R   | CHG:3241; [G] bt5.ext |
| W0515 | bt7_35, _35k    | crew box pokes out at turret | crew box as bt42: H -> 18.0 u | M   | hull mesh roof        |
|       |                 | base                         |                               |     |                       |
| W0519 | bt7_37_0, _37_1 | same                         | same                          | M   | same                  |
| W0517 | 4 x bt7         | engine front / side 0.1      | bt7engine.vol move as bt42    | M   | mesh measure          |
|       |                 | strips                       |                               |     |                       |
| W0520 | bt7_37_0, _37_1 | body1 rear 0.1 strip         | fixed by the engine.vol move  | M   | mesh measure          |
| W0546 | l335, l335c     | body1 side sliver over track | body1.vol group 3 byte bottom | M   | plane group, faces.js |
|       |                 | 0.1                          | -> rear: 0.1->10              |     |                       |
| W0544 | l335            | def names gun, no gun volume | cylinders gun / gun1 on       | G   | shooter0x.ply         |
|       |                 |                              | shooter00 / 01, 15 [I]        |     |                       |
| W0551 | l35lf           | def names gun, no gun volume | cylinder gun r 0.04 m on      | G   | flamegun.ply          |
|       |                 |                              | flamegun, 25 [I]              |     |                       |
| W1056 | l35lf           | flame tube uncovered (gun    | same as W0551                 | G   | same                  |
|       |                 | scan)                        |                               |     |                       |
| W0485 | pz6e x5 defs    | body4 bottom 28 (rear        | 28 -> 25 (as body2 / body3)   | H   | [G] tiger1e.ext:69    |
|       |                 | sponson)                     |                               |     |                       |
| W0484 | pz6bh_vet, _ace | no inbody / inturret (base   | 4 boxes from                  | M   | same mesh and bones   |
|       |                 | has)                         | pz6bh.mdl:727-736, :907-916   |     |                       |
| W1337 | sturmtiger      | mantlet on gun_rot2          | re-boned to gun_rot           | M   | gun scan, ball mount  |
|       |                 | (traverse only)              | (elevation), pose kept [I]    |     |                       |

pz6e x5 = pz6e, pz6e_ger2, pz6e_hungarian, pz6e_ace, veteran_tiger. u = model units (20 per metre).
GoH has no L3; the new L3 gun volumes keep the def figures that were already there (gun 15 / 25).

x file follow-up (after the owner review):

| Row(s)              | x files need                                                                      |
|---------------------|-----------------------------------------------------------------------------------|
| W0507, W0512        | ring block into the bt42 / bt5 wreck .mdl (bone body) + ring line in the _xx defs |
| W0507, W0512, W0515 | crew box: only if the wreck .mdl copies the crew block                            |
| W0508, W0509, W0517 | byte copy bt42engine.vol and bt7engine.vol over their x engine_live.vol           |
| W0510               | bt42 _xx def mantlet 15                                                           |
| W1369, W1434, W1337 | wreck .mdl gun_rot / mantlet blocks: same move only if the wreck has that bone    |
| W0513               | bt5 _xx def shield 5                                                              |
| W0546               | byte copy l335 / l335c body1.vol over their x body1_live.vol                      |
| W0544, W0551        | gun blocks into the L3 wreck .mdl if the shooter / flamegun bones exist; _xx defs |
| W0485               | pz6e family _xx defs body4 bottom 25                                              |
| W0484               | none (interior boxes, wrecks take none)                                           |

Files changed (all in the batch list): bt42\bt42.mdl, bt42.def, engine.vol; bt5\bt-5-1.mdl, bt5.def;
bt7\bt7_35.mdl, bt7_35k.mdl, bt7_37_0.mdl, bt7_37_1.mdl, engine.vol; l335\l335.mdl, l335.def, body1.vol;
l335c\body1.vol; L35Lf\l35lf.mdl; pz6e\pz6e.def, pz6e_ger2.def, pz6e_hungarian.def; pz6e_ace\pz6e_ace.def;
veteran_tiger\veteran_tiger.def; pz6bh_vet\pz6bh_vet.mdl; sturmtiger\sturmtiger.mdl.

## 2. Rows checked, no change (already decided, matches GoH, or scan wrong)

| Row         | Unit(s)        | Finding                          | Why no change                                      |
|-------------|----------------|----------------------------------|----------------------------------------------------|
| W0482       | pz6bh family   | cupola 150 sides / 34 top        | = GoH tiger2h.ext cupola 150 / top 40 cast ->      |
|             |                |                                  | 34.0; BAL:8350                                     |
| W0489       | pz6h           | cupola top 21.5 vs pz6e 34       | = GoH tiger1h cupola top 26 cast -> 21.5 (early    |
|             |                |                                  | cupola); BAL:8350                                  |
| W0486       | pz6e family    | body2 26 at lower side front     | body2 top = hull roof 26 [G] tiger1e.ext:52,       |
|             |                |                                  | decided BAL:8589                                   |
| W0485 body3 | pz6e family    | body3 lower corners 25           | sponson floor seen at a grazing angle, 25 [G]      |
|             |                |                                  | tiger1e.ext, BAL:8589                              |
| W0496       | sturmtiger     | lower front 50 / 25 / 25         | body6 50 = bolted plate on the 100 base (BAL:4852, |
|             |                |                                  | [G] GoH "100 + 50"); body2 / body5 25 = sponson    |
|             |                |                                  | floors at a grazing angle [G] BAL decided          |
| W0514       | bt5            | hull front 13 = sides            | real BT-5 hull 13 mm front and sides [H1]; GoH     |
|             |                |                                  | bt5.ext nose 40 is an effective value, not used    |
|             |                |                                  | (A4); no change                                    |
| W0518       | bt7_35(k)      | front 15 / 20 = sides            | GoH bt7.ext body1 / body2 front 20, sides 15 + 4:  |
|             |                |                                  | built already                                      |
| W0511       | bt42           | lower nose reads 6               | answered: those faces are belly faces (bottom 6    |
|             |                |                                  | [G] bt42.ext belly 6)                              |
| W1435-1438  | l335c, l35lf   | mantlet / mantlet1 wrong bone    | scan wrong: both cover gun_rot.ply (their own      |
|             |                |                                  | bone); the moving mount gun_rot1 already has its   |
|             |                |                                  | own box                                            |
| W0967 W0985 | bm_8_24        | gun / gun2 offset one rail       | scan wrong [I in GUNS.md]: gun box = whole rail    |
|             |                |                                  | rack mesh, gun2 = frame                            |
| W0506       | bm_8_24        | track boxes full side            | track volume = track mesh (z 0-0.92 m, T-60        |
|             |                |                                  | chassis run); no cut                               |
| W0547       | l335, l335c    | track boxes full side            | box z 0-0.72 m = trackl.ply z 0-0.71 m; no cut     |
| W0545 W0549 | l335(c), l35lf | gun_breech / internal_components | new_components macro boxes at the model origin     |
|             |                |                                  | (shared macro, Q19)                                |
| W1174-1177  | 4 x bt7        | coax MG has no volume            | GoH bt7 has no coax volume (G: none); left for the |
|             |                |                                  | owner                                              |

## 3. Rows left for the owner (questions)

- W0483 Q7: interior engine boxes carry hull figures 80-82 on 9 Tiger / Sturmtiger defs; keep or set interior?
- W0497 Q18: Sturmtiger gun_breech 80 on all faces; which figure?
- W0505 Q: BM-8-24 launcher base (turret) 20; real figure for a soft launcher base?
- W0516 / W0517 rest: after sheets bt7_37_0 / _37_1 still show one small "engine 0.1" spot in the FRONT view
  (engine.vol group 6 = inner front face, front 0.1 by def; engine floor z 0.31 m sits 1 cm under body1 0.32 m).
  Left as is: a 1 cm edge, a game test decides if it is hit [T].
- W0548 Q18: l35lf gun_breech 0.
- W0552 G: L3 tracks 20 (l35lf) vs 15 (l335, l335c); GoH has no L3; which one figure for the family?
- Q19 gun_breech at the model origin (not moved): W1085, W1093-W1097, W1110, W1113, W1114, W1116, W1118,
  W1119, W1472-W1476.
- W1174-W1177: add a coax MG volume on the BT-7 (0.42 m x 0.06 m mesh at x 1.11-1.53 m)? Which part should it hit?
- New gun volumes keep the old def figures: l335 gun / gun1 15 and l35lf gun 25 (MG barrel and flame tube walls are
  far thinner; Maxim barrel is 6 in BAL:4524). Set real walls?
- Ring bands (bt42 15, bt5 13) follow the coordinator Q1 rule [I].

## 4. Needs a mesh tool

- l335 / l335c: body2 group 0 (floor over the tracks), body1 group 2 (bottom) and the body3 right sliver mix inner
  and outer faces in one plane group; a side byte cannot fix them (W0546 rest).
- l35lf: body3 / body4 / body5 rear and bottom 0.1 strips are inner faces in mixed planes (W0550).

## 5. Requests for shared files

- PROP\tank_unarmed.ext new_components (:242-290): a per-def offset for gun_breech and internal_components, so the
  boxes can sit in the hull (L3: internal_components shows above the superstructure front, W0549 / W0545).

## 6. Checks done

- armorview --batch, 17 defs, all ok (scratch av.log). avdiff per def: only the rows above changed; l335c 0 rows
  (byte change only, the side byte is not shown in the diff).
- After sheets looked at: bt42, bt7_37_0, bt5, l35lf, sturmtiger: findings gone, except the W0516 / W0517 rest
  and the L3 mixed-plane 0.1 strips (section 4).
- defcheck (whole mod, as64): 2 findings, both LAMP_GLASS_BONE_MISSING in flashlight.def (not this batch);
  0 findings on the defs of this batch.

## 7. Seen, not in the review

- bt42 and bt7 share one engine.vol shape; bt7a has its own vols and was not touched.
- l335.def body1 comment still says the bottom slot holds the side sliver; after the .vol change it no longer does.

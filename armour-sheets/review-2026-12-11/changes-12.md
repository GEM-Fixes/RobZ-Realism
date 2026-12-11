# Batch 12 model fixes (wave 28, tank_light), 2026-12-11

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh". Worker 12. Nothing was run in the game: every change is [T] until a game test. Nothing committed.
Backups: E:\RobZ Realism\backups\modelfix\12\ (paths relative to the mod). Each changed block has a dated comment.
Model units: 20 per metre. AFTER sheets: review-2026-12-11\after\tank_light\<name>.png (13 defs).
x files: not changed (owner review first); the last column says what each needs.

## 1. Fixes made

| row   | unit         | wrong -> done (old -> new)               | cls  | source                | x-file follow-up    |
|-------|--------------|------------------------------------------|------|-----------------------|---------------------|
| W0572 | marder_3m,   | body1_vol01 was a copy of body1.vol      | M G  | body1.vol bounds; GoH | x mdl: same Box if  |
| W0576 | marder_3m_ss | moved 4.75 u forward: its sides and      |      | marder3m.ext:53-55    | body1_vol01 is      |
|       |              | front stuck out of the hull reading 0.1. |      | (as body1)            | there; x def: same  |
|       |              | Replaced by a text Box over only the     |      |                       | slots               |
|       |              | forward strip (4.75 x 44.88 x 6.66 u,    |      |                       |                     |
|       |              | marder_2.mdl) with normal side names;    |      |                       |                     |
|       |              | own slots in marder_3m_body.inc: sides   |      |                       |                     |
|       |              | 15, top (floor) 8, front 6, rear 0.1,    |      |                       |                     |
|       |              | bottom 0.1. Was 0.1 on all six           |      |                       |                     |
| W0573 | marder_3m,   | inventory box through the hull side and  | M    | mesh measure          | x mdl inventory     |
| W0575 | marder_3m_ss | roof. Shrunk to the rack inside the      |      |                       | box: same if        |
|       |              | compartment: Box 27.45 x 8.14 x 15.82 at |      |                       | present             |
|       |              | (-16.94 -10.23 -13.98) -> 16.0 x 5.6 x   |      |                       |                     |
|       |              | 10.6 at (-22.64 -8.93 -11.38) [I]        |      |                       |                     |
| W0579 | mk7, mk7_43  | inturret cylinder out of the turret      | M    | mesh measure          | x mdl inturret:     |
|       |              | walls. Cylinder 10 x 11 at (-3.0 0 4) -> |      |                       | same                |
|       |              | 8 x 9 at (-3.4 0.1 4) [I]                |      |                       |                     |
| W0608 | t60          | dead def line {volume "gun" {thickness   | R    | t60.mdl volumes       | t60 x def: check    |
|       |              | 15}} (the model has gun1, gun2, each     |      |                       | the same dead line  |
|       |              | with its own line). Commented out        |      |                       |                     |
| W1243 | t60          | coaxial MG had no volume. New Cylinder   | M    | mesh x -3.1..3.1; MG  | none (hulk: MG not  |
|       |              | 0.5 x 6.2 on bone mgun (t60.mdl) + def   |      | barrel 6 [E]          | needed)             |
|       |              | mgun 6. none -> 6                        |      |                       |                     |
| W0593 | pzkpfw38t_b  | turret raised over the roof, open gap    | Q1   | hull side 15 = turret | x mdl: same ring    |
|       |              | (body1 top 28.49 u, turret volume bottom |      | side 15; no GoH ring  | band; x def ring 15 |
|       |              | 29.7 u). New ring band Cylinder r 12 x   |      | figure                |                     |
|       |              | 1.6 on the body bone (pz38t.mdl),        |      |                       |                     |
|       |              | component body, tags body, 15 [I]        |      |                       |                     |
| W0594 | pzkpfw38t_b  | crew box top through the hull roof. Box  | M    | mesh measure          | x mdl crew box:     |
|       |              | height 19.96 -> 18.0, z -0.71 -> -1.70   |      |                       | same if present     |
|       |              | (top 0.1 m lower, bottom kept)           |      |                       |                     |
| W0595 | pzkpfw38t_b  | cupola box 2 cm above the turret roof at | M    | mesh measure          | x mdl cupola: same  |
|       |              | its rear. Lowered: z 12.19 -> 11.79 [I]  |      |                       |                     |
| W1109 | pzkpfw38t_b  | turret MG had no volume. New Cylinder    | M    | mesh x -0.05..14.01;  | none (hulk: MG not  |
|       |              | 0.6 x 10 on bone mgun (pz38t.mdl) + def  |      | MG barrel 6 [E]       | needed)             |
|       |              | mgun 6. none -> 6                        |      |                       |                     |
| W0599 | su76,        | engine box out of the right hull side.   | M    | mesh measure          | x mdl engine box:   |
|       | su76_guard   | Moved 6 u (0.30 m) inward: y -22.84 ->   |      |                       | same                |
|       |              | -16.84 (su76m.mdl)                       |      |                       |                     |
| W0600 | su76,        | body2 = 2 u floor plate of the open      | G H  | GoH su76.ext body1    | x def body2: 7      |
|       | su76_guard   | fighting compartment read 15. mm(15) ->  |      | "Bottom and Top" 7    |                     |
|       |              | mm(7) in both defs                       |      |                       |                     |
| W1092 | pz2l         | gun cylinder ran 0.6 m back through      | M    | mesh measure          | x mdl gun: same     |
|       |              | mantlet and turret. Length 40.17 -> 28,  |      | (GUNS.md)             |                     |
|       |              | x 6.74 -> 12.83 (muzzle kept 2.25 m)     |      |                       |                     |
| W0589 | pz2l         | body3.vol tris 2, 3 (lower rear slope,   | M    | volinfo normals       | pz2l_xx body3.vol   |
|       |              | normal z -0.95) read rear 20. Side byte  |      |                       | (+ _live.vol): same |
|       |              | rear -> bottom (vol.js script, 2 bytes): |      |                       | 2 bytes             |
|       |              | 20 -> 5.5 (belly)                        |      |                       |                     |
| W0598 | ss-d, ss-ki, | fork, fork1 800 mm; fork2, fork3 had no  | Q12  | MINECLEAR.md 3; owner | ss-d_xx, ss-ki_xx,  |
|       | ss-ki_single | def block (blast target at 0 mm). fork,  |      | 2026-12-10            | ss-ki_single_xx:    |
|       |              | fork1 800 -> 15; fork2, fork3 blocks     |      |                       | able line + 15 / 10 |
|       |              | added (10) with the same able line, so   |      |                       |                     |
|       |              | all four stay immune to blast [I]        |      |                       |                     |
|       |              | (ss-d.def, ss-ki_body.inc)               |      |                       |                     |
| W0604 | t26          | turret volume 5 cm above the             | Q1   | GoH t26_39.ext        | x mdl: same ring    |
|       |              | superstructure volume (30.04 / 31.0 u)   |      | turret1 "Turret Ring" | band; x def ring 15 |
|       |              | where the mesh is closed. New ring band  |      | 15 [G]                |                     |
|       |              | Cylinder r 10 x 1.2 on the body bone     |      |                       |                     |
|       |              | (t-26_1939.mdl), component body, tags    |      |                       |                     |
|       |              | body, 15; size [I]                       |      |                       |                     |

Defs whose read values changed: marder_3m, marder_3m_ss, mk7, mk7_43, t60, pzkpfw38t_b, su76, su76_guard, pz2l,
ss-d, ss-ki, ss-ki_single, t26.
Files changed (13): tank_light/ marder_3m/marder_2.mdl, marder_3m/marder_3m_body.inc, mk7/mk7.mdl, t60/t60.def,
t60/t60.mdl, pzkpfw38t_b/pz38t.mdl, pzkpfw38t_b/pzkpfw38t_b.def, su76/su76m.mdl, su76/su76.def, su76/su76_guard.def,
pz2l/pz2l.mdl, pz2l/body3.vol, ss-d/ss-d.def, ss-d/ss-ki_body.inc, t26/t-26_1939.mdl, t26/t26.def.

Checks (one armorview --batch run, 13 defs, all ok; JSON in E:\arsenal-tmp\wave28\FIX\12\json\):
- avdiff before -> after shows only the intended rows: marder body1_vol01 slots (4 rows), su76 body2 15 -> 7
  (6 rows), forks 800 -> 15 and fork2/3 0 -> 10 (ss-d, ss-ki), new ring (38t_b, t26), new mgun (t60, 38t_b).
  Interior flag now true (inside the hull, as wanted): mk7 inturret, 38t_b crew, su76 engine. fork2 / fork3 are
  no longer interior (they now carry 10 mm, as MINECLEAR.md asks).
- No row change (geometry only, checked on the JSON boxes): marder inventory (now x -1.42..-0.62, z 1.48..2.01 m),
  pz2l gun (x 0.84..2.25 m, was 0.24), pz2l body3 (rear area 2.04 -> 1.56, bottom 0.91 -> 1.40), 38t_b cupola
  (top 2.18 m on turret top 1.98-2.2), t60 W0608 dead line.
- Gaps closed: 38t_b ring z 1.41..1.49 m between body1 top 1.43 and turret bottom 1.49; t26 ring z 1.50..1.56 m
  between body1 top 1.50 and turret bottom 1.55.
- Sheets looked at: marder_3m, pzkpfw38t_b, t26 (0.1 strips gone, rings drawn); the other ten were checked on the
  JSON boxes and avdiff only.
- defcheck: see section 6.

## 2. Rows not fixed

Q19, gun_breech at the model origin (left, a game test decides): W1307 W1333 W1397 W1398 W1399 W1489 W1509 W1510
W1515 W1525 W1526, W0584 (pz1), W0607 (t60).

Scan wrong or already right (no change):
- W1054 W1055 su76 gun: the 3.57 m scan length includes the breech; gun cylinder covers 0.61-2.36 m, gun_rot to the
  mantlet front. Placement is right.
- W0524 chi-ha band: turret.vol faces read right (front tris read front; tris 43-47 are the roof slope, 11). The band
  is the hull roof at the ring.
- W0588 pz2l: the 20 seen from the top is the shield1 box top (spaced plate 20 [G] panzer2l.ext).
- W0581 nimrod turret 28: sourced. Wikipedia 40M Nimrod gives 28 mm for the turret (front; sides not given). Kept.
- W0582 nimrod gun 21: already the barrel rule (40 mm Bofors wall 29.6 x 0.7 = 21, as bofors.def). Kept.
- W0597 sdkfz303 top: JSON reads top 5, front 10, sides and rear 5 (sheet label sits on the sloped nose). Goliath
  303: 10 mm front, 5 mm elsewhere. Kept.
- W0606 t60 ring: no volume gap (turret1 bottom 1.25 m = body1 top 1.25 m). The grey strip under the turret base is
  highlights_mto (0 mm light box). No ring band added.
- W0609 t60 engine 30 / 25: the engine box is interior (int=true, inside the hull) and its 25 rear was kept on
  purpose (t60.def comment 2026-11-29); outer hull 20 / 15 and turret 15 match GoH t60.ext. Kept.
- W0601 su76 casemate rear body5 15: GoH su76.ext tshield4 is 15 (the only 15 shield). Kept; see question 7.

Already decided (RULES / BALANCE):
- W0586 pz1b: turret front slot = mantlet 15 [G] panzer1b.ext (decided 2026-11-29); GoH has no MG volume.
- W0501 W0502 p40 bottom 0.1 strips: inner joints set 0.1 on purpose (p40.def:36, :56; RULES A17); the strip shares
  the coplanar face, so needs a mesh tool (or a thin sponson floor box; owner pick).

Needs a mesh tool (polyhedron work, not a text edit):
- W1078 W1079 W1296 W1143 W1144 W1444 W1445 W1446: mantlet re-bone / move on polyhedron vols (turret-bone mantlet
  is common in vanilla).
- W0501 W0502 p40 (above); W0611 tacam_r2 rear / edge 0.1 strips (body, hull .vol faces).
- W0617 tacam_t60: lower nose shares the bottom slot (10) and the rear is the engine volume; giving 20 / 15 needs a
  face split.

Not done in this batch (time; data read, plan below):
- W0603 su76 interior set (inbody / crew / inventory boxes inside the hull mesh at 2 / 1 / 0.1).
- W0587 pz2f zip1 (stowage or cupola; check the mesh).
- W0613 tacam_r2, tacam_t60 track boxes over the hull side (cut to track height).
- W0614 tacam_t60 0.4 m open slot at the gun (extend shieldr1 / shieldl1 boxes).
- W0612 tacam_r2 casemate (H lookup, BALANCE wave 18 set the glacis 16, roof 12, open top 0.1).
- W0583 W0632 pz1: tied to open question W0585 (Flak 38 mount, thin turret box).
- W1443 t26 mantlet re-bone (cylinder on turret bone; text re-bone possible, not examined).
- W0596 sdkfz303 interior boxes: they come from the shared new_components macro at the origin (request below).

## 3. Owner questions (Q rows and picks left open)

1. W0503 P40: see-through slot between hull and track: extend the hull side box or the track box to close it?
2. W0504 P40: 14 mm strip on the lower nose: which nose figure should it read?
3. W0578 matildamk1: no "gun" volume; the weapon is a heavy MG in an armoured jacket: 40 (GoH barrel1) or MG 6?
4. W0574 W0577 marder_3m, marder_3m_ss: which 0.1 outer faces of body1/2/4/9 (body1-6, 9) are the open compartment?
5. W0580 mk7, mk7_43: body3 / turret read 14 beside 16: one figure, which?
6. W0585 (+ W0583 W0632) pz1, pz1_ger2: turret 6-8 (Flak 38 mount, thin box) or near the hull 13?
7. W0601 su76: casemate rear body5 15 = GoH tshield4 15; sides are 10. Keep 15 or 10?
8. W0590 pz2l: air filters filterl / filterr read 10: soft-part figure?
9. W0591 pzkpfw38t_aufk: turret 8 against 38t_b 15?
10. W0602 su76, su76_guard: gun_breech 0 (Q18)?
11. W0605 t26 body1 edge 0.1 and W0616 tacam_t60 engine / body 0.1 strips: plate value or inner joint?
12. W0629 zsu37: open turret plates read 8 on some views, 15 on others: one figure each?
13. W0630 zsu37: def name Fuel not in the model (Q8): rename to the model name?
14. W0631 zsu37, nimrod: inner face figure for open-top ring turrets?
15. W0586 pz1b: the MG has no volume (GoH has none either): add one at MG 6?
16. W0593 W0604: ring band size and 15 are worker picks [I]: approve?

## 4. Requests for shared files

- properties gun_breech / new_components macro (tank_unarmed.ext / robz incs): interior boxes and gun_breech are put
  at the model origin on units without these volumes (sdkfz303 W0596, Q19 rows). A per-unit position or a skip
  flag would let the boxes sit inside the hull.
- None other.

## 5. Seen, not in the review

- pzkpfw38t_b and pzkpfw38t_aufk each have their own pz38t.mdl (they differ); only the _b copy was changed.
- marder_3m_body.inc says body1_vol01 is a byte-identical copy of body1 "at the same place"; it was 4.75 u forward.
- su76 body8 / body9 (0.8 u plates at the hull side and one fender strip) read 15; body9 exists on one side only.
- matildamk1 "gun" (W0578): its main weapon is a heavy MG (abm_mgun_heavy); GoH matilda1.ext has barrel1 40 (the
  armoured jacket). Left as question 3.

## 6. defcheck

defcheck over the whole mod (--exe as64), filtered to the 13 changed defs: no finding (exit 0).

# Model fix batch 04 - cannons (wave 28), 2026-12-11

Owner order 2026-12-10: fix all model issues by established rules, mesh shape and GoH (reference only).
Mod: E:\RobZ Realism\robz realism mod 1.31.0, all paths under resource/entity/-vehicle/cannon/.
Backups: E:\RobZ Realism\backups\modelfix\04\ (one copy of each file before its first change).
Each changed block carries a dated owner-quote comment with what, why, source and "Was:".
Sheets after: armour-sheets\review-2026-12-11\after\cannon\ (21 defs re-rendered, all looked at).
NOT RUN IN GAME. Nothing committed. x files untouched (follow-ups in the last column).

## 1. Rows fixed

| Row         | Unit / file                    | What was wrong                          | Old -> new                                          | Class | Source / tag           | x follow-up              |
|-------------|--------------------------------|-----------------------------------------|-----------------------------------------------------|-------|------------------------|--------------------------|
| W0206       | dshk_stan.def                  | shield at armor_medium class figure     | shield 4 -> 8                                       | R     | rule 13, as dshk_stank | dshk_stan x defs         |
| W0208       | dshk_stan.def                  | steel cart wheels at 0.5                | wheel 0.5 -> 3                                      | R     | BAL:4500-4512          | dshk_stan x defs         |
| W0210       | dshk_zenit.def                 | tripod legs stan1-3 at carriage figure  | stand 7 -> 5                                        | R     | BAL:4582               | dshk_zenit _x/_xx defs   |
| W0221       | flak38.def                     | barrels gun1-4 at 7                     | gun area 7 -> 10                                    | R     | rule 5, BAL:4524       | flak38 x defs            |
| W0222       | flak38_wheeled.mdl             | shield_left over right mesh and back    | names + bones swapped, matrices re-based            | R     | rule 12, mesh measure  | flak38_wheeled_xx        |
| W0229       | 61k.mdl                        | wheel volume names on wrong side        | wheell1/2 <-> wheelr1/2, bones kept (HOWTO b)       | R     | rule 12, mesh measure  | 61k_x/_xx, k61_xx.def    |
| W0167       | Scotti_20mm/20mmScotti.mdl     | standl over right stand mesh and back   | names + bones swapped, matrices re-based            | R     | rule 12, mesh measure  | none (no x)              |
| W1008       | 20mmScotti.mdl (unit 22)       | gun box 1.15 m, missed barrel jacket    | Box 29.00x1.66x3.00, world x 0.90..2.35 m           | M     | mesh measure           | none                     |
| W0169       | 20mmScotti.mdl + 22.def        | pedestal under turret had no volume     | new ring Cyl r2.40 l5.00 on body, value 7           | M     | Q1 rule, mesh [I]      | none                     |
| W0171       | 2cm_flakvierling38 (+_fix)     | no barrel volumes, gun area 7 hid all   | gun1-4 Cyl 0.84x27.5 + gunN_receiver boxes, 10;     | M     | GoH layout, BAL:4524   | flakvierling _x/_xx,     |
|  W0992-0999 | .mdl, _fix.mdl, both defs      |  (gun scan rows, same fault)            |  gun area 7 -> 0, gun_rot1/2 own 7                  |       |                        |  fix_x/_xx: barrels      |
| W0172       | 2cm_flakvierling38.mdl         | lafet one crude slab                    | lafet Box 45x33x17 + lafet1 Box 40.6x5.6x8.2        | M     | mesh measure           | flakvierling x: lafet    |
| W0170       | 203b4/280br5.mdl               | inventory box poked out of the skin     | Box 32.44x6.62x11.6 at 6.549 0.065 -3.431, interior | M     | rule 1, mesh measure   | 280br5_x/_xx: inventory  |
| W1042 W1043 | 44m_buzoganyveto .mdl + .def   | rockets had no volume                   | rocket_a00/a01 Cyl 2.40x22.05, 2 mm, gun component  | M     | mesh measure [T]       | 44m_x/_xx: rockets       |
| W0200       | cannone9053 .mdl               | bogies body3/body4 crude boxes          | body3 Box 19.2x29x5.4, body4 Box 6.2x30.2x14        | M     | mesh measure           | cannone9053_x/_xx bogies |
| W0201       | cannone9053 .mdl + .def        | turret box oversize, pedestal open      | turret Box 21.4x16x17.4; new body5 Cyl 6.6x11.6, 10 | M     | mesh measure [I] value | cannone9053 x: body5     |
| W0211       | dshk_zenit.mdl                 | body box stood 0.5 m below the mesh     | Box z 3.22 -> 4.22, translation z 0.18 -> -0.32     | M     | mesh measure           | dshk_zenit_x: body       |
| W0213       | flak18.mdl (flak18, flak37)    | shield_front a thick block              | Matrix34 x scale 0.1391, 0.07 m plate at x 3.43     | M     | mesh measure           | flak18_x/_xx live.vol    |
| W0216       | flak36a.mdl                    | shield_front a thick block              | Matrix34 x scale 0.1255, plate at x 4.283           | M     | mesh measure, flak18   | flak36a x                |
| W0217       | flak36a.mdl + 4 defs           | outrigger arms had no volume            | standl/standr Box 5.34x43.34x5.14 on labl/labr, 7   | M     | A12, BAL:4580 [I]      | flak36a x                |
| W0174       | 37_mm_flak_36.mdl              | lafet one crude slab                    | lafet Box 45x33x17 + lafet1 Box 40.6x5.6x8.0        | M     | mesh measure           | 37mm_flak_36_x/_xx lafet |
| W0175       | 37mm_flak_36 (+_fix) mdl, defs | ring under turret open                  | ring Cyl r8.00 l2.00 on body, 7                     | M     | Q1 rule [I]            | 37mm_flak_36 x: ring     |
| W0183       | bl6 .mdl + .def                | axle had no volume                      | axle Cyl 1.20x44.40 on body, own 10, body comp.     | M     | mesh measure [I] value | bl6_x/_xx: axle          |

Extra fix found on the way (not a row):
- 61k/k61_fix.def: dead wheel lines args wheelright1/2, wheelleft1/2 -> wheelr1/2, wheell1/2 (model names, as k61.def).

[I] = value inferred from the neighbour parts or the rule, no own source. [T] = needs a game test.

## 2. Rows not fixed and why

| Row(s)                            | Unit            | Why left                                                                        |
|-----------------------------------|-----------------|---------------------------------------------------------------------------------|
| W0219 W0220                       | flak38          | rest pose faces the rear on purpose (GUNS.md:183), not a fault                  |
| W0176                             | 44m             | shield turn: firing direction of the mount unclear from the mesh                |
| W0181                             | bl45            | no shield mesh in the model, nothing to cover                                   |
| W0199                             | cannone9053     | no shield mesh in the model, nothing to cover                                   |
| W0188                             | bredaM31        | scan disagrees with the reviewer: the gap is the thin pintle                    |
| W1338 W1360 W1368 W1380 W0963/64  | bl6, bl45, 155mm, sig33, lefh18 | flagged volume is the cradle under the barrel (Q5); gun_rot covers the rear, scan wrong |
| W1034                             | d1              | gun + gun_rot cover the full barrel, scan wrong                                 |
| W0979                             | dshk_zenit gun  | waits for Q6 (MG stand gun volumes)                                             |
| W0225                             | flak41          | flak41.mdl is not in the mod (game file); copying it in is the owner's call     |
| W0215                             | flak18 bogies   | mesh is a lattice the size of the volume; needs a mesh tool or several boxes    |
| W0166                             | 22 (breda strips)| turret mesh present at those x/z on the left; needs a closer mesh check        |
| W1505 W1506                       | 203b4, 280br5   | Q19, left as they are                                                           |

## 3. Q rows for the owner

| Row         | Unit(s)                                  | Question                                                                    |
|-------------|------------------------------------------|-----------------------------------------------------------------------------|
| W0158       | 155mm_mle1917                            | limber figure: 0 or 7? no rule yet                                          |
| W0160 W0180 | 155mm_mle1917, 76mm_m1909 (+bul, fin)    | Q4: trail volume named turret - rename to trail/body?                       |
| W0161 W0182 W0198 | sig33, bl6, cannone7527            | Q4 + Q-83: trail named body at the 62.8 carriage figure - rename / revalue? |
| W0187       | bofors                                   | Q4 + Q-83: outriggers named body - rename / revalue?                        |
| W0173 W0177 | 37mm_bofors, 75mm_leig18                 | Q4: shield volume named turret - rename to shield?                          |
| W0193       | 155mm, sig33, 37mm_bofors, leig18, m1909, bl6 | Q4 (guide gap): one naming rule for gun parts?                         |
| W0214       | flak18, flak37, flak18a, flak36a (+fin, vet), flak41 | Q4: gun part names on the 8.8 cm family                         |
| W0164 W0195 | 203b4, 280br5, bl72                      | Q7: interior engine boxes carry hull figures - keep or drop?                |
| W0165 W0168 W0194 | breda_1935, 22, 155mm, bl72        | Q16: mixed poses (wheels flat beside the mount) - which pose wins?          |
| W0226 W0235 W0238 W0240 | flak41, longtom (+vet), m115 (+vet), flak18 | Q16: mixed poses                                         |
| W0196 W0234 W0241 | bs3_guard, lefh18 (+ger2)          | Q5: cradle cylinders carry the barrel figure - cradle value?                |
| W0191 W0202 W0204 W0205 W0209 W0330 | browning, degtyarev (+fix), dshk_stan, dshk_zenit, vickers (+fix) | Q6: gun volumes on MG stands? |
| W0192 W0203 | browning_stan_fix, degtyarev_stan_fix    | does the _fix copy keep the shield (rule 13)?                               |
| W0223       | flak38_wheeled                           | Q-83: 62.8 carriage body figure - keep?                                     |
| W0224       | flak38_wheeled                           | N-643: turret_repair volume open - keep, shrink or drop?                    |

## 4. Needs a mesh tool

- W0215 flak18 bogies (lattice), W0166 22 left turret strips.
- 22 stand boxes standl/standr sit in another pose than the stand meshes (named right now, pose still differs).

## 5. Requests for shared files

None. (flak36a_body.inc is not in this batch and was not needed.)

## 6. Missed by the reviewers

- k61_fix.def dead wheel names (fixed). k61_fix.mdl is a game file, not in the mod: same wheel-name swap as 61k.mdl
  still owed there (owner: copy the model into the mod?).
- dshk_stan.def wheel args wheelright/wheelleft are dead names (not changed; outside the rows, check the model names).
- flak18 and flak41 have outrigger meshes standl/standr but no volumes (flak36a got them under W0217).
- 22 stand boxes are in a different pose from the stand meshes.

## 7. x-file follow-ups (all owed, none done)

280br5_x/_xx inventory; 2cm_flakvierling38_x/_xx and _fix_x/_xx barrels, receivers, lafet; 37mm_flak_36_x/_xx lafet,
ring; 44m_x/_xx rockets; 61k_x/_xx and k61_xx.def wheel names; bl6_x/_xx axle; cannone9053_x/_xx bogies, turret, body5
(xx folder has body3/body4 .vol files); dshk_zenit_x body + stand 5 in _x/_xx defs; flak18_x/_xx shield_front_live.vol
squash; flak38_wheeled_xx shields; flak36a x shield and arms; dshk_stan x defs shield 8 / wheel 3; flak38 x defs gun 10.

## 8. Checks

- avdiff before/after: only the intended changes (values above; flak18, flak37, flak38_wheeled geometry only).
- After sheets looked at: 22, 2cm_flakvierling38, 37mm_flak_36, flak18, flak36a, flak38_wheeled, cannone9053 - each
  finding gone, shapes sit on the meshes.
- defcheck (whole mod, as64): 2 findings, both flashlight lamp bones, none in the batch files.
- Not run in game.

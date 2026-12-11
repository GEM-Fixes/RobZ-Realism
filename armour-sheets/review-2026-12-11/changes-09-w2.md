# Model fix batch 09, second wave (owner answers of 2026-12-11)

Worker 09-w2, 2026-12-11. Answers: E:\arsenal-tmp\wave28\FIX\ANSWERS.md. Nothing was run in the game. Nothing
committed. No x file, shared file, mantlet or turret .vol changed. Every new line carries the dated owner comment
with "Was:". [I] = own pick for owner review.
Backups: E:\RobZ Realism\backups\modelfix\09-w2\<path>. Scripts and json: E:\arsenal-tmp\wave28\FIX\09-w2\
(apply.js, move.js, mgfit.js, breech.txt, mgfit.txt, before\, after\, avdiff.txt, defcheck.log).
Checks: before drawn first (29 defs, one batch run), after = one final batch run of the same 29 defs into
review-2026-12-11\after\tank_heavy\ (one 4-def trial run in between). avdiff: only gun_breech rows (GONE / NEW, same
mm), the new MG barrel rows and the engine rows changed; no INT / PROBLEMS lines. defcheck: 0 findings in the mod's
tank_heavy (2 old flashlight findings elsewhere). After PNGs looked at for kv1, kv2, su152, jagdtiger, pzkpfw756;
the other 24 checked in the json (sisters share the model and read the same).

## A1 gun_breech moved to the breech (29 defs, all of the batch)

Form of BREECH.md: `(define "robz_breech_box" {Box L W H})` before the class macro, `{volume "gun_breech" {Bone
"gun_rot"} {Position x y z}}` after it. Measured with FIX\coord\breech.js. After: every gun_breech id is
basis/.../gun_rot/gun_breech, interior true, no view label. Values unchanged (own 25 / 30, area gun 52 / 57).

| Defs                         | Cal mm | Box (units) | Position gun_rot  | Where on the bore                          |
|------------------------------|--------|-------------|-------------------|--------------------------------------------|
| is2, is2_44, is2_elite(_44), | 122    | 14 10 10    | -10 -0.47 0       | front face 0.15 m behind the trunnion [I]  |
| is2_guard(_44)               |        |             |                   |                                            |
| jagdtiger, jagdtiger_ger2    | 128    | 14 10 10    | -10 -2.31 0.27    | front face 0.15 m behind the trunnion [I]  |
| kv1, kv1_42, kv1_guard       | 76.2   | 10 7 7      | -7.76 1.27 0.93   | rear 0.5 m of the gun mass (rear 0.64 m)   |
| kv1_40                       | 76.2   | 10 7 7      | -5 -1.59 0.32     | front face at the trunnion                 |
| kv1_41                       | 76.2   | 10 7 7      | -5 1.14 0.83      | front face at the trunnion                 |
| kv8_41                       | 45     | 8 6 6       | -4 0.87 0.39      | front face at the trunnion; 45 mm 20K main |
| kv1s, kv1s_42, kv1s_guard    | 76.2   | 10 7 7      | -5 1.94 -0.08     | front face at the trunnion                 |
| su152                        | 152    | 18 12 12    | -28.09 -1.16 0.02 | rear 0.9 m of the gun mass (rear 1.86 m)   |
| kv2                          | 152    | 18 12 12    | -20.43 0.46 -0.36 | rear 0.9 m of the gun mass (rear 1.47 m)   |
| kv85, kv85_guard             | 85     | 10 7 7      | -11.85 0.48 0.13  | rear 0.5 m of the gun mass (rear 0.84 m)   |
| m26_pershing(_vet), m26e4,   | 90     | 10 7 7      | -5 -0.09 -0.78    | front face at the trunnion                 |
| m26e4_ace                    |        |             |                   |                                            |
| pz6e_hun, pz6e_hun_vet       | 88     | 10 7 7      | -5 0.08 0.91      | front face at the trunnion (barrel gun)    |
| pzkpfw756                    | 75     | 10 7 7      | -8 0.15 -1.28     | front face 0.15 m behind the trunnion [I]  |
| sdkfz182b                    | 88     | 10 7 7      | -8 0.09 0         | front face 0.15 m behind the trunnion [I]  |

Was: bone additional_components/gun_breech at the model origin, 0.65-1.42 m under the gun, {Box 10 10 10}.
is2, jagdtiger, pzkpfw756, sdkfz182b: at the trunnion the box showed beside the mantlet in the side views (not
interior); moved back 3 units along the bore (BREECH.md check step), interior after. Comment says so.
jagdtiger and su152 classes call new_components only under (mod "mp"): in single player the place line is dropped
silently (BREECH.md 1).
x follow-up: no x mdl or x def of the batch names gun_breech (grep): nothing to copy.

## A2 ring bands: 0 left. The first worker did every Q1 row of the batch (W0463 W0468 W0490 W0494).

## A3 gun_breech reading 0: none in the batch (all read 25 / 30 own or 52 / 57 area gun). Nothing done.

## A4 car values: no car in the batch. Nothing done.

## A6 MG barrel volumes (11 defs, 7 models; rows W1237-W1240 W1261 W1279-W1284)

The turret rear ball MG (mgun_rear, a live weapon in every def) had a barrel mesh and no volume. A text Box per
model in the .mdl (before {Volume "body1"}), fitted to the barrel mesh with 09-w2\mgfit.js on measurelib (tube
rear to muzzle, the scan width across), on the MG bone; def line `{volume "<name>" {thickness 6}}` (MG barrel 6,
as the wave 1 MG barrels). "mgun*" matches no class area, so 6 is read.

| Model (defs)                              | Volume / bone | Box             | Position         | Mesh             |
|-------------------------------------------|---------------|-----------------|------------------|------------------|
| kv1.mdl (kv1, kv1_42, kv1_guard)          | mgun1         | 6.28 1.6 1.6    | 2.7 -0.35 0.05   | mgun1 0.31 m     |
| kv-1_1940.mdl (kv1_40)                    | mgun3         | 5.04 1.4 1.4    | 2.21 -0.01 0.01  | mgun3 0.25 m     |
| kv-1_1941.mdl (kv1_41)                    | mgun3         | 5.04 1.4 1.4    | 2.21 -0.01 0.01  | mgun3 0.25 m     |
| kv-8_1941.mdl (kv8_41)                    | mgun3         | 5.04 1.4 1.4    | 2.21 -0.01 0.01  | mgun3 0.25 m     |
| kv-1s.mdl (kv1s, kv1s_42, kv1s_guard)     | mgun1         | 5.04 1.4 1.4    | 2.31 -0.34 0     | mgun3_s 0.25 m   |
| kv2.mdl (kv2)                             | mgun          | 5.88 1.6 1.6    | 2.53 -0.34 0.03  | mgun 0.29 m      |
| pzkpfw756.mdl (pzkpfw756)                 | mgun1         | 6.28 1.6 1.6    | 2.7 -0.35 0.05   | mgun1 0.31 m     |

No component line: the wave 1 MG barrels (ba11, csaba, mk2daimler) have none either, and no def of the mod has an
MG component; a hit stops on 6 mm but damages no part [I]. The gun scan found no other uncovered barrel in the batch
(is2, jagdtiger, su152, kv85, m26, m26e4, pz6e_hun(_vet), sdkfz182b: 0).
x follow-up: kv1_xx.mdl, kv2_xx.mdl (and any x model that keeps the turret and the MG bone): copy the Volume block
and the thickness 6 line into the _xx defs if the wreck skeleton has the bone. kv1_x / kv2_x mdls hold no volumes.

## A8 interior engine boxes (17 defs)

Engine is a text Box inside the hull, interior true on the before sheet (hidden by hull plates on every side), and
read the hull figures through ("armor_engine" t(...)). Set to t(10 10 10 10) [I] (10 on tanks, ANSWERS A8; no
interior engine figure found in RULES / BALANCE). Only volume "engine" is in the engine* area of these defs.

| Defs                                   | Was t(front side rear top)  | Now |
|----------------------------------------|-----------------------------|-----|
| kv1, kv1_42, kv1_guard (W0461)         | 40 75 60 40                 | 10  |
| kv2 (W0461)                            | 30 75 30 30                 | 10  |
| kv85, kv85_guard (W0472)               | 40 60 75 70                 | 10  |
| m26_pershing, m26_pershing_vet (W0477) | 40 76 51 22                 | 10  |
| m26e4, m26e4_ace                       | 40 76 51 22                 | 10  |
| is2, is2_44, is2_elite, is2_elite_44,  | 40 90 60 30                 | 10  |
| is2_guard, is2_guard_44                |                             |     |
| jagdtiger, jagdtiger_ger2              | 40 80 80 40                 | 10  |

Kept (engine faces ARE outer plates, polyhedron, not interior): kv1_40, kv1_41, kv8_41, kv1s family, su152,
pz6e_hun(_vet), pzkpfw756 (engine, engine2), sdkfz182b.
x follow-up: the _xx defs keep the old engine figures in their own {Volume "engine"} blocks: kv1_xx, kv1_42_xx,
kv1_guard_xx, kv2_xx, m26_pershing_xx, m26_pershing_vet_xx, m26e4_xx, m26e4_ace_xx, jagdtiger_xx (and
jagdtiger_ger2_xx, is2 *_xx, kv85 x if they carry one): re-value to 10 by the "Copy them" rule.

## A9 capitalised volume names: none in the batch mdls / defs (grep). A11: not in the batch.
## Leftovers (m2halftrack_2, m4a3m, L3, sdkfz303): not in the batch.

## Rows not done

| Row(s)                  | Why                                                                                   |
|-------------------------|---------------------------------------------------------------------------------------|
| W1421-W1433, W1173      | mantlet rows: mantlet job (off limits)                                                |
| W0462 W0464 W0481       | still owner questions from wave 1 (no answer in A1-A11)                                |
| W0471 others            | cupolas on kv85, m26, pz6e_hun, pzkpfw756, sdkfz182b: no answer in A1-A11              |

## Questions for the owner
- A8: is 10 the figure you want for interior engines on heavy tanks (is2 and jagdtiger were not on the worklist)?
- A6: should MG barrels get a component (so a hit can knock the MG out), or stay a 6 mm stop with no part damage?
- A1: four boxes sit 0.15 m behind the trunnion (not at it) to stay inside the turret / casemate: fine?

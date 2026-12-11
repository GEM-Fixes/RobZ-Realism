# changes-18-w2 - RobZ Realism 1.31.0 model fixes, batch 18, second wave (owner answers 2026-12-11)

Date 2026-12-11, worker 18-w2. Units: T-34 family, Turan, Zrinyi, Welberwind (tank_medium).
NOTHING WAS RUN IN THE GAME. Nothing committed. No x file touched. No shared file, mantlet or .vol touched.
Backups: E:\RobZ Realism\backups\modelfix\18-w2\ (same relative paths). Every change has a dated comment
quoting the owner, ending "Was: <old>". Paths are under resource/entity/-vehicle/tank_medium/.
Scratch (scripts, before json, avdiff.out, defcheck.log): E:\arsenal-tmp\wave28\FIX\18-w2\
After sheets: armour-sheets\review-2026-12-11\after\tank_medium\ (28 defs, overwrites wave 1).
Files changed: 27 defs + t34m\t34m_body.inc + 19 mdl (t34m.def / t34m_single.def unchanged: they read the inc).

## 1. A1 gun_breech moved to the real breech ("No game test" / "1 move"), 28 defs

Measured with FIX\coord\breech.js per model. Two lines per def: robz_breech_box define before the class macro
(Was: {Box 10 10 10}), place line after it (Was: bone additional_components/gun_breech at the model origin).
Values kept as wave 1 left them (own 25; Zrinyi area gun 33 / 34). All boxes interior in the after json except ot34_2.

Def(s)                                           Gun                 Box       Bone     Position
-----------------------------------------------  ------------------  --------  -------  --------------------
t34_0                                            76 mm L-11          10 7 7    gun_rot  -5 -1.85 -0.85
t34_1                                            57 mm ZiS-4         8 6 6     gun_rot  -4 1.99 -0.55
t34_2, t34_2_guard, t34_2_ger, ot34_2, t34_41,   76 mm F-34          10 7 7    gun_rot  -5 1.4 -0.31
t34_42
t34_42m                                          76 mm F-34          10 7 7    gun_rot  -5 0.97 -0.19
t34_3, t34_3_guard, ot_t34_3, t34_3_elite,       85 mm ZiS-S-53      10 7 7    gun_rot  -5 -0.12 0
t34_3_fin, t34_3_fin_vet, t34_3_ger2
t34_3_43                                         85 mm D-5T          10 7 7    gun_rot  -11.85 0.58 0.13 [I]
turan1, turan1_44                                40 mm 41M           6 5 5     mantlet  -3 0.22 0.01
turan2, turan2_vet                               75 mm 41M           10 7 7    mantlet  -5 0.21 0.01
turan3, turan3_vet                               75 mm 43M           10 7 7    mantlet  -5 0.17 0.01
welberwind                                       20 mm Flakvierling  6 5 5     gun_rot  -8.25 -1.5 0.33 [I]
zrinyi1                                          75 mm 43M           10 7 7    gun_rot  -5 -3.29 0
zrinyi2                                          105 mm 40/43M       14 10 10  gun_rot  -7 -3.19 0.01
t34m, t34m_single (t34m_body.inc)                none (hull DT only) -         -        ("robz_breech_none")

[I] t34_3_43: rear of the gun mesh (tube), not the cradle mesh gun2. welberwind: one box at the middle of the
four barrels. Turan: the elevating bone is "mantlet" (the gun hangs on it); not a mantlet value change.
OPEN: ot34_2 gun_breech is not interior: the top view sees it through the open roof of the vanilla turret2.vol
(W0788 / W0789, needs a mesh tool, file not in the mod). Moving it back to -10 did not help; kept at the measured
-5 with a comment.

## 2. A6 barrel volumes on vehicle MGs ("6 add them"), 25 defs + 1 inc, 19 mdl

mdl: text Box block on the MG bone, inserted before {Volume "engine"}. def: {volume "<name>" {thickness 6}}.
Model(s)                                                   Name   Box (units)               Position
---------------------------------------------------------  -----  ------------------------  -----------------
t34-76e.mdl, t34_41.mdl                                    mgun1  3.1753 0.4973 0.5743      2.0931 0 0
t34-57.mdl, t34_42.mdl, t34_42stz.mdl                      mgun1  4.6618 0.7477 1.1646      0 0 0
t34-76 (t34_2, t34_2_ger), t34-85 (t34_3, t34_3_ger2),     mgun   4.6618 0.7477 1.1646      0 0 0
t34-85c, t34-85_43, t34-85_fin
t34m.mdl                                                   mgun1  4.0764 1.2826 2.1191      4.0811 0.0236 0.2561
turan1, turan1_44, turan2, turan3, turan3_vet .mdl         mgun1  4.6076 4.6076 10.6892     0 0 3.3723
wirbelwind.mdl                                             mgun1  4.8514 0.5639 0.5639      0 0 0
Def lines: mgun in t34_2, _guard, _ger, t34_3, _guard, ot_t34_3, _elite, t34_3_43, _fin, _fin_vet, _ger2;
mgun1 in t34_0, t34_1, t34_41, t34_42, t34_42m, the 6 Turan defs, welberwind, t34m_body.inc.
t34m: barrel part only (x >= 1.86 m of the mesh) [I]. Turan hull MG: box spans the whole mesh incl. jacket [I].
Not done: T-34 coax DT barrels (t34_1, t34_42, t34_42m) sit inside the gun_rot mesh (tip 1.59 m, mantlet front
1.88 m): hidden. T-34-85 coax: no mesh. ot34_2 hull flamethrower: ball / nozzle mesh only, no barrel bone [I].
Turan coax mgun2: done in wave 1.

## 3. A8 interior engine boxes ("8 if the face is enclosed ... some realistic number"), 18 defs + 1 inc

Engine area line -> ("armor_engine" t(10)) (BALANCE.md precedent 10); old line kept commented.
All T-34 defs incl. ot34_2 and ot_t34_3 (was 45 40 40 20 / 30 40 45 20 / 30 47 47 22 / 45 45 45 20 /
30 45 45 22 / 45 40 40 16), t34m_body.inc (was 45 45 45 20), welberwind (was 30 30 30 20).
Kept: Turan and Zrinyi engine boxes (their faces are the outer plates).
NOTE: this overrides the wave 1 sister values W0884 (t34_3_fin, _fin_vet, _elite) and W0885 (t34_42m).

## 4. A9 capitalised volume names ("9 rename"), 17 defs

{Volume "Gun" -> {volume "gun" in the 17 T-34 defs that had it. No "Gun" name in the mdl files or x files.

## 5. Answers with nothing to do in batch 18

A2 no Q1 ring rows open. A3 no def reads gun_breech 0. A4 no cars (no CARVALUES rows). A5 note only (no
carriages). A7 cannon worker. A10 nothing. A11 no Matilda. Leftovers m2halftrack_2 / m4a3m / L3 / sdkfz303: not here.

## 6. Checks

avdiff per def: only gun_breech GONE / NEW / VOL, engine mm -> 10, mgun NEW rows; no PROBLEMS, no notInModel.
After json: every moved gun_breech has id <elev bone>/gun_breech and interior true, except ot34_2. t34m
gun_breech reads "not hit by shells". defcheck mod-wide: 2 findings, both the known flashlight LAMP_GLASS_BONE
(same as wave 1), none on batch 18. After PNGs viewed: t34_0, t34_3_43, ot34_2, t34m, turan1, zrinyi2,
welberwind; the other 21 checked through the json (same models / sisters).

## 7. x file follow-up (not done)

- _xx defs of the T-34s and welberwind_xx: engine area t(10) as the live def.
- x / xx mdl that carry the MG bones (t34_*_x/_xx, turan*_x/_xx, wirbelwind_xx, t34m_x/_xx): copy the mgun /
  mgun1 box if the bone exists in the wreck skeleton; _xx defs: {volume "mgun|mgun1" {thickness 6}}.
- gun_breech / "Gun": grep found none in the x defs and mdl of this batch: nothing to copy.

## 8. Questions for the owner

- welberwind: one breech box for the quad 20 mm mount (done), or four?
- A8 sets the T-34 engines to 10 and so replaces the wave 1 sister values W0884 / W0885: OK?
- Turan hull MG box covers the whole MG mesh incl. the armoured jacket (6 mm): OK, or jacket as its own plate?
- ot34_2: breech visible through the open roof of vanilla turret2.vol: needs a mesh tool to close it; do it?

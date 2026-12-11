# Armour sheet findings: cannon-03

List: E:\arsenal-tmp\wave27\R\lists\cannon-03.txt
Sheets looked at: 32 of 32 (all opened)
Date: 2026-12-10
Reviewer: review job, read-only. No thickness looked up anywhere; "expected" means sister sheets in this list or
the guide's towed-gun figures (trails 7, wheels 4, body 10, turret parts 7), never a book figure.

Severity: big = likely wrong by a lot, small = likely wrong by a little, question = may be right.

## Summary

| Unit             | Turret gap      | Findings | Worst finding                                              |
|------------------|-----------------|---------:|------------------------------------------------------------|
| m1_57mm          | no turret       |        1 | wheels 0.5 against 4 on sister guns                        |
| m1mortar         | no turret       |        2 | US 81 mm mortar on the German 12 cm model (sgrw42)         |
| m2a1l            | no turret       |        2 | gun2 (recoil cylinder?) reads the 34 mm barrel figure      |
| m2a1l_vet        | no turret       |        2 | same as m2a1l                                              |
| m30_1938         | no turret       |        2 | shield 10, as thick as the body, above every other shield  |
| m30_1938_41      | no turret       |        2 | same as m30_1938                                           |
| m37              | no turret       |        1 | shield box tilted about 45 degrees                         |
| m3cannon         | no turret       |        2 | wheels 0.5; small gap wheel to axle                        |
| m42              | no turret       |        2 | shield 7 against 4.5 on m37 and m43                        |
| m42_guard        | no turret       |        2 | same as m42                                                |
| m43              | no turret       |        1 | shield box tilted about 45 degrees                         |
| m5               | no turret       |        2 | barrel gun and gun1 read 7 mm; same gun on np_m5cannon 34  |
| m8_howitzer      | no turret       |        1 | trails modelled as body/body1 at 10 against trail 7        |
| maxim            | no turret       |        2 | turret 7 reads above shield 6                              |
| maxson           | no gap          |        3 | no gun volume for the four .50 barrels                     |
| maxson_fix       | no gap          |        3 | same as maxson                                             |
| mg34_stan        | no turret       |        2 | no gun volume                                              |
| mg34_tower       | no turret       |        2 | no gun volume                                              |
| mg42_stan        | no turret       |        2 | no gun volume                                              |
| mg42_stan_fix    | no turret       |        2 | no shield, while mg42_stan has one                         |
| mk10             | raised, no ring |        3 | gun 7 for a long barrel; shield plate floats 7 cm up       |
| ml3              | no turret       |        2 | British 3-inch mortar on the German 12 cm model (sgrw42)   |
| morser18         | no turret       |        1 | every carriage part body..body6 reads 25 mm                |
| nebelwerfer41    | no turret       |        2 | six tubes as one crude 3 mm volume                         |
| nebelwerfer41_2  | no turret       |        2 | same as nebelwerfer41                                      |
| nebelwerfer42    | no turret       |        2 | gun 5 against 3 on the 41; trails 10 against 7             |
| np_52k           | no gap          |        2 | shield 1.8 x 1.9 m plate covers the wheels too             |
| np_52k_43        | no gap          |        2 | same as np_52k                                             |
| np_52k_43_guard  | no gap          |        2 | same as np_52k                                             |
| np_m5cannon      | no turret       |        2 | shield plates named turret1-3 read 8; m5 shields read 4    |
| np_m5cannon_43   | no turret       |        2 | same as np_m5cannon                                        |
| np_ml20          | no turret       |        1 | no shield volume (known first-find, seen again)            |

Turret gap counts: ring volume 0, uncovered gap 0, raised no ring 1 (mk10), no gap 5 (maxson, maxson_fix and the
three np_52k sheets: cradle/turret box sits on or in its pedestal), no turret 26 (towed guns, mortars, tripods).

## Findings per unit

Columns as in review-guide/findings-template.md. Sure = sure / likely / unsure. Every finding ends with what to
check in game.

### m1_57mm (model qf6.mdl)

| Sheet   | Volume                  | Face | Seen | Expected           | Source        | Sure   | Severity | Note |
|---------|-------------------------|------|------|--------------------|---------------|--------|----------|------|
| m1_57mm | wheelleft, wheelright   | all  | 0.5  | 4 (guide, m30 etc) | sister sheets | unsure | question | 1    |

1. Wheels read 0.5 here, on m2a1l, m3cannon, m5, m8_howitzer, np_m5cannon, nebelwerfer41; 4 on m30, m37 family,
   np_52k, np_ml20, morser18. Two wheel standards in one list. Game: fire a rifle at the wheel of each kind and
   see whether the 0.5 wheels break from small arms while the 4 mm wheels do not.

### m1mortar and ml3 (both on sgrw42.mdl)

| Sheet    | Volume    | Face | Seen                 | Expected              | Source      | Sure   | Severity | Note |
|----------|-----------|------|----------------------|-----------------------|-------------|--------|----------|------|
| m1mortar | (model)   | -    | German 12 cm model   | own 81 mm model       | sheet title | likely | question | 1    |
| m1mortar | (missing) | -    | body disc + gun only | bipod volume          | sheet       | unsure | small    | 2    |
| ml3      | (model)   | -    | German 12 cm model   | own 3-inch model      | sheet title | likely | question | 1    |
| ml3      | (missing) | -    | body disc + gun only | bipod volume          | sheet       | unsure | small    | 2    |

1. A US 81 mm and a British 3-inch mortar use the German 12 cm mortar model: the hit shape is the size of the
   larger weapon (base plate about 0.76 m). Game: compare the shown model with the volume outline (dbg volumes).
2. Only base plate and tube have volumes, both 5 mm; the bipod cannot be hit. Small target either way.

### m2a1l and m2a1l_vet (identical sheets)

| Sheet  | Volume                | Face | Seen | Expected                 | Source        | Sure   | Severity | Note |
|--------|-----------------------|------|------|--------------------------|---------------|--------|----------|------|
| m2a1l  | gun2                  | all  | 34   | recoil part, not barrel  | sheet         | unsure | question | 1    |
| m2a1l  | wheelleft, wheelright | all  | 0.5  | 4 like other guns        | sister sheets | unsure | question | 2    |

1. gun2 looks like the recoil cylinder under the barrel and reads the full barrel figure 34. Same pattern on
   m30_1938 (gun2 39) and np_m5cannon (gun2 34). May be on purpose (gun# share one value). Game: HE near the
   recoil part; does it take barrel-level shots to break.
2. See m1_57mm note 1. Same for m2a1l_vet.

### m30_1938 and m30_1938_41 (identical sheets)

| Sheet    | Volume | Face | Seen | Expected                       | Source        | Sure   | Severity | Note |
|----------|--------|------|------|--------------------------------|---------------|--------|----------|------|
| m30_1938 | shield | all  | 10   | 4-8 like the other shields     | sister sheets | unsure | question | 1    |
| m30_1938 | gun2   | all  | 39   | recoil part, not barrel        | sheet         | unsure | question | 2    |

1. Shield 10 is as thick as the body and above every other gun shield in this list (4 to 8). Feels like the body
   figure copied. Game: rifle and HMG fire at the shield at 100 m; compare with m37 shield.
2. As m2a1l note 1. Same for m30_1938_41.

### m37, m42, m42_guard, m43

| Sheet     | Volume | Face | Seen          | Expected            | Source        | Sure   | Severity | Note |
|-----------|--------|------|---------------|---------------------|---------------|--------|----------|------|
| m37       | shield | side | tilted ~45 deg| near upright plate  | sheet         | unsure | question | 1    |
| m42       | shield | side | tilted ~45 deg| near upright plate  | sheet         | unsure | question | 1    |
| m42       | shield | all  | 7             | 4.5 like m37, m43   | sister sheets | unsure | question | 2    |
| m42_guard | shield | side | tilted ~45 deg| near upright plate  | sheet         | unsure | question | 1    |
| m42_guard | shield | all  | 7             | 4.5 like m37, m43   | sister sheets | unsure | question | 2    |
| m43       | shield | side | tilted ~45 deg| near upright plate  | sheet         | unsure | question | 1    |

1. In the side views the shield box leans back steeply (pattern S1 turned?). A steep slope adds a lot of
   effective thickness to a thin shield. May match the model. Game: compare the shield in the model with the
   volume outline; fire straight-on at the shield.
2. m42 (and guard) shield 7 against 4.5 on m37 and m43, the same family. Could be a real change between
   versions; check it is meant.

### m3cannon

| Sheet    | Volume                     | Face | Seen          | Expected        | Source | Sure   | Severity | Note |
|----------|----------------------------|------|---------------|-----------------|--------|--------|----------|------|
| m3cannon | wheelleft, wheelright      | all  | 0.5           | 4 like others   | sister | unsure | question | 1    |
| m3cannon | wheels / axle body         | top  | ~6 cm gap     | touching        | sheet  | unsure | small    | 2    |

1. See m1_57mm note 1.
2. Small gap between the wheels and the axle in TOP (S4). A shot through it meets nothing; tiny target.

### m5 (3-inch gun M5)

| Sheet | Volume             | Face | Seen | Expected                 | Source            | Sure   | Severity | Note |
| ----- | ------------------ | ---- | ---- | ------------------------ | ----------------- | ------ | -------- | ---- |
| m5    | gun, gun1          | all  | 7    | barrel figure, 30+      | np_m5cannon (34), | likely | big      |    1 |
|       |                    |      |      |                          | m1_57mm (29)      |        |          |      |
| m5    | wheel left, right  | all  | 0.5  | 4 like others            | sister sheets     | unsure | question |    2 |

1. The barrel reads 7 mm, the trail figure; the legend puts gun# in the same colour as the trails. The same gun
   on np_m5cannon reads 34, and the smaller 57 mm reads 29. Looks like the barrel took the trail value. A 7 mm
   barrel breaks from HMG fire. Game: fire a .50 / 12.7 mm MG at the barrel of m5 and of np_m5cannon.
2. See m1_57mm note 1.

### m8_howitzer

| Sheet       | Volume       | Face | Seen | Expected         | Source | Sure   | Severity | Note |
|-------------|--------------|------|------|------------------|--------|--------|----------|------|
| m8_howitzer | body, body1  | all  | 10   | trails 7         | guide  | likely | small    | 1    |

1. The trails are modelled as body and body1 boxes and so read the body figure 10, not the trail 7. Wheels 0.5
   (see m1_57mm note 1). Game: rifle fire at the trail ends.

### maxim

| Sheet | Volume       | Face | Seen | Expected                  | Source           | Sure   | Severity | Note |
|-------|--------------|------|------|---------------------------|------------------|--------|----------|------|
| maxim | turret       | all  | 7    | not above shield 6        | guide tick list  | likely | small    | 1    |
| maxim | wheels, body | all  | 3    | wheels 0.5 or 4 elsewhere | sister sheets    | unsure | question | 2    |

1. Tick-list rule for mounts: no part reads above the shield. The turret (mount) reads 7, the shield 6.
2. Wheels 3 fits neither of the two wheel standards in this list. Body 3 for the gun carriage is low but may be
   meant for a light mount.

### maxson and maxson_fix (identical sheets, separate model maxson_fix.mdl)

| Sheet  | Volume    | Face | Seen                     | Expected                  | Source | Sure   | Severity | Note |
|--------|-----------|------|--------------------------|---------------------------|--------|--------|----------|------|
| maxson | (missing) | -    | no gun volume            | gun volume(s) on barrels  | sheet  | likely | big      | 1    |
| maxson | turret    | all  | one trapezoid box, 7     | shaped mount, not over 5  | sheet  | likely | small    | 2    |
| maxson | shield    | all  | 5, about 0.4 m wide      | shield covering gunner    | sheet  | unsure | question | 3    |

1. The quad .50 mount has no gun volume: the four barrels cannot be hit or broken, shots pass through them.
   Compare 2cm_flakvierling38 in first-finds (also no barrels). Game: fire at the barrels; do they ever break.
2. The whole turret is one big trapezoid box (S9 crude) and reads 7, thicker than the shield 5 (tick-list
   breach). The box will catch shots that should pass beside the gunner.
3. The shield is a small plate on top, about 0.4 m wide, much smaller than the turret box behind it. Check
   against the model. Same three findings on maxson_fix.

### mg34_stan, mg34_tower, mg42_stan

| Sheet      | Volume    | Face | Seen           | Expected            | Source | Sure   | Severity | Note |
|------------|-----------|------|----------------|---------------------|--------|--------|----------|------|
| mg34_stan  | (missing) | -    | no gun volume  | gun volume          | sheet  | likely | small    | 1    |
| mg34_stan  | shield    | all  | 4              | no shield on tripod | sheet  | unsure | question | 2    |
| mg34_tower | (missing) | -    | no gun volume  | gun volume          | sheet  | likely | small    | 1    |
| mg34_tower | shield    | all  | 4              | no shield on tripod | sheet  | unsure | question | 2    |
| mg42_stan  | (missing) | -    | no gun volume  | gun volume          | sheet  | likely | small    | 1    |
| mg42_stan  | shield    | all  | 4              | no shield on tripod | sheet  | unsure | question | 2    |

1. Only shield and body# (legs, gun bar) have volumes; the gun itself cannot be hit. Game: fire at the gun.
2. A 4 mm shield on an AA tripod mount. Check the model shows a shield; if not, the volume is a left-over (S11).

### mg42_stan_fix

| Sheet         | Volume    | Face | Seen          | Expected                | Source       | Sure   | Severity | Note |
| ------------- | --------- | ---- | ------------- | ----------------------- | ------------ | ------ | -------- | ---- |
| mg42_stan_fix | (missing) | ---- | no gun volume | gun volume              | sheet        | likely | small    |    1 |
| mg42_stan_fix | (missing) | ---- | no shield     | shield 4 like mg42_stan | sister sheet | unsure | question |    2 |

1. As mg34_stan note 1.
2. 5 volumes, mg42_stan has 6 with a shield. Variant mismatch, unless the fixed version simply has no shield.

### mk10 (pedestal mount)

| Sheet | Volume | Face | Seen                 | Expected            | Source        | Sure   | Severity | Note |
| ----- | ------ | ---- | -------------------- | ------------------- | ------------- | ------ | -------- | ---- |
| mk10  | gun    | all  | 7                    | barrel figure, 20+  | sister sheets | likely | small    |    1 |
| mk10  | turret | side | ~7 cm above pedestal | resting on pedestal | sheet         | likely | small    |    2 |
| mk10  | body   | all  | 10                   | not above shield 7  | guide         | unsure | question |    3 |

1. A long barrel reads 7, the trail figure, like m5. Every other gun barrel in this list reads 19 to 67.
   Game: MG fire at the barrel.
2. turret is a flat plate 0.85 m wide by 0.05 m deep, really a shield; it floats about 7 cm above the pedestal
   with no ring (raised, no ring). A shot under it meets nothing. The gun also sticks out about 0.85 m behind it.
3. The pedestal reads 10, thicker than the shield-plate 7 in front of the crew.

### morser18 (21 cm)

| Sheet    | Volume        | Face | Seen | Expected               | Source | Sure   | Severity | Note |
|----------|---------------|------|------|------------------------|--------|--------|----------|------|
| morser18 | body..body6   | all  | 25   | trails 7, body 10      | guide  | likely | big      | 1    |

1. Every carriage part reads 25 mm: trails, turntable (body4) and base. Far above the trail 7 and body 10 used on
   every other gun in this list; a heavy gun has a heavier carriage, but 25 on trails looks like a plate value.
   Game: 37 mm / 45 mm AT shots at the trails; do they bounce.

### nebelwerfer41 and nebelwerfer41_2 (identical sheets)

| Sheet         | Volume | Face | Seen                  | Expected             | Source | Sure   | Severity | Note |
| ------------- | ------ | ---- | --------------------- | -------------------- | ------ | ------ | -------- | ---- |
| nebelwerfer41 | gun    | all  | 6 tubes as one volume | tube bundle shape    | sheet  | likely | small    |    1 |
| nebelwerfer41 | gun    | all  | 3                     | 5 like nebelwerfer42 | sister | unsure | question |    2 |

1. The six tubes are one big box/cylinder (S9 crude); gaps between tubes catch shots.
2. gun 3 is thinner than the turret (mount) 7 and than the 42's gun 5. Same kind of part, other figure.

### nebelwerfer42

| Sheet         | Volume        | Face | Seen | Expected             | Source       | Sure   | Severity | Note |
|---------------|---------------|------|------|----------------------|--------------|--------|----------|------|
| nebelwerfer42 | gun           | all  | 5    | 3 like the 41        | sister sheet | unsure | question | 1    |
| nebelwerfer42 | body1, body2  | all  | 10   | trails 7             | guide        | likely | small    | 2    |

1. See nebelwerfer41 note 2; one of the two figures is likely a slip.
2. Trails modelled as body1/body2 read the body figure, as on m8_howitzer.

### np_52k, np_52k_43, np_52k_43_guard (identical sheets, 85 mm AA)

| Sheet  | Volume | Face  | Seen                    | Expected                 | Source | Sure   | Severity | Note |
| ------ | ------ | ----- | ----------------------- | ------------------------ | ------ | ------ | -------- | ---- |
| np_52k | shield | front | plate 1.8 x 1.9 m, 4 mm | gun-sized shield, if any | sheet  | unsure | question |    1 |
| np_52k | turret | side  | box tilted ~20 degrees  | upright cradle           | sheet  | unsure | question |    2 |

1. The shield covers the whole front view, wheels included, so every front shot at the wheels or stands meets
   the 4 mm shield first. Check against the model whether such a shield exists and how big it is.
2. The turret (cradle) box leans about 20 degrees in both side views (S1?). It sits on the body1 pedestal with
   no gap. Same two findings on np_52k_43 and np_52k_43_guard.

### np_m5cannon and np_m5cannon_43 (identical sheets)

| Sheet       | Volume                | Face | Seen | Expected          | Source        | Sure   | Severity | Note |
| ----------- | --------------------- | ---- | ---- | ----------------- | ------------- | ------ | -------- | ---- |
| np_m5cannon | turret1..turret3      | all  | 8    | 4 like m5 shields | m5 sheet      | unsure | question |    1 |
| np_m5cannon | wheelleft, wheelright | all  | 0.5  | 4 like others     | sister sheets | unsure | question |    2 |

1. The three V-shaped shield plates are named turret1-3 and read 8; the same gun's shields on m5 read 4. The
   two sheets of the same gun disagree on shield and barrel (see m5). The off-centre turret flagged by a scan in
   first-finds is not visible here: the plates look symmetric in TOP and FRONT.
2. See m1_57mm note 1. Same findings on np_m5cannon_43.

### np_ml20

| Sheet   | Volume    | Face | Seen      | Expected        | Source      | Sure   | Severity | Note |
|---------|-----------|------|-----------|-----------------|-------------|--------|----------|------|
| np_ml20 | (missing) | -    | no shield | shield volume   | first-finds | likely | big      | 1    |

1. Seen again: no shield volume; turret1 and turret2 (7 mm) are cradle boxes, not a shield. Gun 52, trails 7,
   wheels 4, body 10 match the guide's figures. Game: rifle fire at the gun crew from the front.

## Patterns across units

- Two wheel standards: 0.5 (m1_57mm, m2a1l, m3cannon, m5, m8_howitzer, np_m5cannon, nebelwerfer41) against 4
  (m30, m37 family, np_52k, np_ml20, morser18), plus 3 on maxim. Owner should pick one.
- Barrels that read the trail figure 7: m5 and mk10. Every other barrel reads 19 to 67.
- Trails modelled as body# take the body figure: m8_howitzer and nebelwerfer42 at 10, morser18 at 25.
- Recoil cylinders named gun2 read the full barrel figure (m2a1l, m30_1938, np_m5cannon).
- MG and AA mounts without gun volumes: maxson pair, mg34_stan, mg34_tower, mg42_stan, mg42_stan_fix.
- Two sheets of the same gun disagree: m5 against np_m5cannon (barrel 7 vs 34, shields 4 vs 8).
- Allied mortars (m1mortar, ml3) reuse the German 12 cm mortar model.
- Shields thicker than the trend, or thinner than the parts behind them: m30 shield 10; maxim turret 7 over
  shield 6; maxson turret 7 over shield 5; mk10 pedestal 10 over plate 7.

## Not covered by the guide

- Wheel figure: the guide gives 4 for towed-gun wheels, but half the guns here use 0.5. The guide does not say
  which is the target.
- Whether gun2 recoil cylinders should carry the barrel figure is not described in part 5.
- Mortar and rocket-launcher volumes (tube bundles, base plates, bipods) have no norm in the guide.

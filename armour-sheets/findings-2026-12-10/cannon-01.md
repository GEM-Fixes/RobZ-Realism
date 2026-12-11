# Armour sheet findings: cannon-01

List: E:\arsenal-tmp\wave27\R\lists\cannon-01.txt
Sheets looked at: 32 of 32 (all opened)
Date: 2026-12-10
Reviewer: wave27 reviewer, list cannon-01 (read-only review, no values looked up)

Sure = sure / likely / unsure. Severity = big / small / question. "Expected" is "-" where no figure was
looked up (owner order); the note says why the value feels off. Values are multiplayer, as on the sheets.

## Summary

| Unit                   | Turret gap        | Findings | Worst finding                                        |
|------------------------|-------------------|----------|------------------------------------------------------|
| 120mm_l50              | no gap (no hull)  | 2        | whole gun house and both barrels read 7 mm           |
| 155gpf                 | no turret         | 1        | wheels 6 mm, shared figure is 4                      |
| 155mm_mle1917          | no turret         | 3        | limber peredok/peredok1 0 on every face              |
| 15_cm_sig33            | no turret         | 1        | trail is a volume named body (10 mm)                 |
| 17cm_kanone            | no turret         | 1        | every carriage part 25 mm on every face              |
| 203b4                  | no turret         | 2        | engine box 25 mm on a gun with no engine             |
| 20mm_breda_1935        | no gap            | 2        | turret1_2, turret1_3 float clear of the mount        |
| 22                     | raised, no ring   | 3        | turret floats about 0.2 m over the base, no ring     |
| 280br5                 | no turret         | 2        | inventory 0.1 mm sticks out under the carriage       |
| 2cm_flak38             | no gap            | 0        | no findings (known first-finds only)                 |
| 2cm_flak38_fix         | no gap            | 0        | no findings                                          |
| 2cm_flakvierling38     | no gap            | 2        | no barrel volumes (known); limber one big slab       |
| 2cm_flakvierling38_fix | no gap            | 1        | no barrel volumes                                    |
| 37mm_bofors            | no turret         | 1        | shield is a volume named turret                      |
| 37mm_flak_36           | no gap            | 1        | limber lafet one 2.4 x 1.9 m slab                    |
| 37mm_flak_36_fix       | raised, no ring   | 1        | turret and shields float about 7 cm over the base    |
| 44m_buzoganyveto       | no turret         | 1        | shield stands along the left side, front open        |
| 75mm_leig18            | no turret         | 2        | shield is a volume named turret                      |
| 76mm_m1909             | no turret         | 2        | wheels 1 mm; trail named turret                      |
| 76mm_m1909_bul         | no turret         | 2        | same as 76mm_m1909                                   |
| 76mm_m1909_fin         | no turret         | 2        | same as 76mm_m1909                                   |
| bl45                   | no turret         | 1        | no shield volume (question)                          |
| bl6                    | no turret         | 2        | wheels 0.5 m clear of the carriage, no axle          |
| bl72                   | no turret         | 1        | inventory reads 0 on every face                      |
| bm37                   | no turret         | 2        | uses the German 12 cm mortar model sgrw42.mdl        |
| bofors                 | no gap            | 1        | outrigger arms body2/body3 10 mm, legs 7             |
| bredaM31               | no turret         | 1        | gun floats about 0.15 m above the stand              |
| bredasafat77_stan      | no turret         | 2        | mgun cannot be hit; stands upright beside the stand  |
| brixia45               | no turret         | 0        | no findings                                          |
| browning_stan          | no turret         | 1        | no volume for the gun itself                         |
| browning_stan_fix      | no turret         | 1        | no gun and no shield volume                          |
| bs3                    | no turret         | 0        | no findings                                          |

Turret gap counts: ring volume 0, uncovered gap 0, raised with no ring 2, no gap 8, no turret 22.
"No turret" here means no turning mount over a base; on several guns the name turret is used for a
shield or a trail (see findings), which is not a turret in this sense.

Findings: 44. By kind: values 14, volume names that change the damage rows 9, shape and placement 14,
missing parts 7.

## Findings per unit

### 120mm_l50 (model 120mm_l50.mdl)

| Volume     | Face | Seen | Expected | Sure   | Severity | Note                                               |
|------------|------|------|----------|--------|----------|----------------------------------------------------|
| turret     | all  | 7 mm | -        | likely | small    | one gun-house box at the shared carriage figure 7; |
|            |      |      |          |        |          | a 120 mm gun house reads like a field-gun trail    |
| gun1, gun2 | all  | 7 mm | -        | likely | small    | barrels 7 mm; other barrels in this list read 10   |
|            |      |      |          |        |          | to 90 and grow with calibre; looks like a slip     |

Check in game: fire a rifle-calibre AP round and a 20 mm round at the gun house and the barrels.

### 155gpf

| Volume              | Face | Seen | Expected | Sure   | Severity | Note                                      |
|---------------------|------|------|----------|--------|----------|-------------------------------------------|
| wheel volumes       | all  | 6 mm | 4 (guide)| likely | small    | guide says wheels above 4 are a fault     |

Check in game: none needed beyond reading the def; wheel value only.

### 155mm_mle1917

| Volume                  | Face | Seen | Expected | Sure   | Severity | Note                                     |
|-------------------------|------|------|----------|--------|----------|------------------------------------------|
| peredok, peredok1       | all  | 0    | -        | likely | question | limber reads 0 on every face; the        |
|                         |      |      |          |        |          | 2cm_flak38 limber reads 7; pick one rule |
| wheels, wheell2/wheelr2 | all  | 6 mm | 4 (guide)| likely | small    | above the shared wheel figure            |
| turret (rear trail box) | all  | 7 mm | -        | likely | question | the trail is named turret, not standl/   |
|                         |      |      |          |        |          | standr; a trail hit runs the turret rows |
|                         |      |      |          |        |          | of cannon.inc (crew kill, gun break)     |

Check in game: shoot the limber (does it stop or pass shots?) and the trail (does the crew die?).

### 15_cm_sig33

| Volume | Face | Seen  | Expected | Sure   | Severity | Note                                             |
|--------|------|-------|----------|--------|----------|--------------------------------------------------|
| body   | all  | 10 mm | 7        | likely | question | the whole box trail is one volume named body; a  |
|        |      |       |          |        |          | trail hit runs the body crew-kill rows at 10 mm  |

Check in game: AP hit on the trail end, watch for crew deaths and gun break.

### 17cm_kanone (model morser18/morser.mdl)

| Volume              | Face | Seen  | Expected  | Sure   | Severity | Note                                        |
|---------------------|------|-------|-----------|--------|----------|---------------------------------------------|
| body, body2 - body6 | all  | 25 mm | 10/7      | likely | big      | every carriage part, the firing platform    |
|                     |      |       | (guide)   |        |          | disc and the rear trail read 25; far above  |
|                     |      |       |           |        |          | the shared 10/7; thick plate on soft parts  |

Check in game: 20 mm and HMG fire at the trail and platform; today they likely bounce.

### 203b4 (tracked carriage)

| Volume            | Face  | Seen  | Expected | Sure   | Severity | Note                                         |
|-------------------|-------|-------|----------|--------|----------|----------------------------------------------|
| shieldl1, shieldr1| all   | 8 mm  | -        | unsure | question | tall plates, about 0.6 x 1 m, over the front |
|                   |       |       |          |        |          | of each track; not clear what part they are  |
| engine (interior) | all   | 25 mm | -        | likely | question | tank damage boxes on a towed gun with no     |
|                   |       |       |          |        |          | engine; engine reads 25 (tank_unarmed area)  |

Check in game: hit the track-front plates and the hull centre; see if an engine fire or engine damage
message can come from a gun with no engine.

### 20mm_breda_1935

| Volume                 | Face       | Seen   | Expected | Sure   | Severity | Note                                  |
|------------------------|------------|--------|----------|--------|----------|---------------------------------------|
| wheell, wheelr         | all        | 0.5 mm | -        | unsure | question | wheels lie flat as discs beside the   |
|                        |            |        |          |        |          | mount (removed or firing pose?)       |
| turret1_2, turret1_3   | LEFT/RIGHT | -      | -        | likely | small    | thin strips float clear of the mount  |
|                        |            |        |          |        |          | (S3 floating)                         |

Check in game: look at the model in firing pose; shoot beside the mount where the strips float.

### 22 (Scotti 20 mm)

| Volume          | Face            | Seen  | Expected | Sure   | Severity | Note                                     |
|-----------------|-----------------|-------|----------|--------|----------|------------------------------------------|
| standl, standr  | FRONT/REAR/TOP  | 7 mm  | -        | sure   | small    | names swapped: standl sits on the right  |
|                 |                 |       |          |        |          | (name only)                              |
| wheel volumes   | all             | -     | -        | likely | question | wheels lie flat and float above ground   |
| turret          | FRONT/LEFT/RIGHT| -     | -        | likely | small    | turret box floats about 0.2 m above the  |
|                 |                 |       |          |        |          | stands and cross base; raised, no ring   |

Check in game: shoot low through the space under the turret; a round should meet the pedestal.
Also: body (10 mm) is a long thin pole running rearward at ground level; fine if it is the tow bar.

### 280br5 (tracked carriage, family of 203b4)

| Volume            | Face         | Seen   | Expected | Sure   | Severity | Note                                     |
|-------------------|--------------|--------|----------|--------|----------|------------------------------------------|
| inventory         | FRONT/BOTTOM | 0.1 mm | inside   | sure   | small    | drawn solid outside the carriage and     |
|                   |              |        |          |        |          | missing from the interior table (S10)    |
| engine (interior) | all          | 25 mm  | -        | likely | question | as 203b4: engine box on a gun, no engine |

Check in game: shoot low at the front of the carriage; see if a hit lands on inventory first.
Note: 280br5 has no gun_rot and no shields while 203b4 has both; same family, maybe intended.

### 2cm_flak38

no findings beyond the known first-finds (limber 7 mm, barrel 10 mm).

### 2cm_flak38_fix

no findings

### 2cm_flakvierling38

| Volume | Face | Seen | Expected | Sure   | Severity | Note                                             |
|--------|------|------|----------|--------|----------|--------------------------------------------------|
| (none) | -    | -    | barrels  | sure   | small    | no barrel volumes (known, first-finds)           |
| lafet  | all  | 7 mm | -        | likely | small    | limber is one tilted slab about 2 x 1.6 m (S8)   |

Check in game: shoot through where the barrels are; shoot the limber area beside the gun.

### 2cm_flakvierling38_fix

| Volume | Face | Seen | Expected | Sure | Severity | Note                                   |
|--------|------|------|----------|------|----------|----------------------------------------|
| (none) | -    | -    | barrels  | sure | small    | no barrel volumes, same as the base    |

Check in game: as 2cm_flakvierling38.

### 37mm_bofors (AT gun)

| Volume | Face | Seen | Expected | Sure   | Severity | Note                                            |
|--------|------|------|----------|--------|----------|-------------------------------------------------|
| turret | all  | 5 mm | shield   | likely | question | the shield is a volume named turret; no shield  |
|        |      |      |          |        |          | volume; shield hits run the turret crew rows    |

Check in game: hit the shield face-on with a rifle AP round; watch crew deaths and gun break.

### 37mm_flak_36

| Volume | Face | Seen | Expected | Sure   | Severity | Note                                          |
|--------|------|------|----------|--------|----------|-----------------------------------------------|
| lafet  | all  | 7 mm | -        | likely | small    | limber is one slab about 2.4 x 1.9 m (S8)     |

Turret off centre (first-finds scan flag): it looks central in FRONT and TOP; not confirmed.
Shields are turret1/turret2 at 7 mm (named turret, see patterns).

### 37mm_flak_36_fix (same model file as 37mm_flak_36)

| Volume            | Face           | Seen | Expected | Sure   | Severity | Note                                  |
|-------------------|----------------|------|----------|--------|----------|---------------------------------------|
| turret, turret1/2 | FRONT/REAR/LEFT| -    | -        | likely | small    | turret and shields float about 7 cm   |
|                   |                |      |          |        |          | above the body base: white slot all   |
|                   |                |      |          |        |          | round, no ring volume                 |

Check in game: shoot level through the slot under the turret; compare with 37mm_flak_36, which
looked touching at its smaller scale.

### 44m_buzoganyveto

| Volume | Face      | Seen | Expected | Sure | Severity | Note                                               |
|--------|-----------|------|----------|------|----------|----------------------------------------------------|
| shield | TOP/FRONT | 4 mm | -        | sure | big      | the plate runs fore and aft along the left side,   |
|        |           |      |          |      |          | angled out; the front is open (S1/S2 turned)       |

Check in game: shoot the launcher from the front; a round should meet the shield and does not.
Also: tubes gun/gun2 read 2 mm, fine for thin launch tubes.

### 75mm_leig18

| Volume | Face | Seen   | Expected  | Sure   | Severity | Note                                         |
|--------|------|--------|-----------|--------|----------|----------------------------------------------|
| turret | all  | 7 mm   | shield    | likely | question | shield is a volume named turret, as on       |
|        |      |        |           |        |          | 37mm_bofors; no shield volume                |
| wheels | all  | 0.5 mm | 4 (guide) | unsure | question | another wheel figure (see patterns)          |

Also: the box trail is named body (10 mm), as on 15_cm_sig33.

### 76mm_m1909, 76mm_m1909_bul, 76mm_m1909_fin (three identical sheets)

| Volume | Face | Seen | Expected  | Sure   | Severity | Note                                           |
|--------|------|------|-----------|--------|----------|------------------------------------------------|
| wheels | all  | 1 mm | 4 (guide) | unsure | question | yet another wheel figure                       |
| turret | all  | 7 mm | standl/r  | likely | question | the trail is named turret; trail hits run the  |
|        |      |      |           |        |          | turret crew rows                               |

Counted once per sheet (2 findings x 3 sheets). Shield shield1-9 3.5 mm curved plate looks fine.

### bl45

| Volume | Face | Seen | Expected | Sure   | Severity | Note                                             |
|--------|------|------|----------|--------|----------|--------------------------------------------------|
| (none) | -    | -    | shield?  | unsure | question | no shield volume; check a photo of the gun       |

### bl6

| Volume              | Face  | Seen   | Expected | Sure   | Severity | Note                                     |
|---------------------|-------|--------|----------|--------|----------|------------------------------------------|
| body2, body3, body5 | all   | 10 mm  | 7        | likely | question | box trail named body; trail hits run the |
|                     |       |        |          |        |          | body crew rows                           |
| wheel volumes       | FRONT | 0.5 mm | -        | unsure | question | wheels sit about 0.5 m clear of the      |
|                     |       |        |          |        |          | carriage, no axle volume; 2.8 m wide     |
|                     |       |        |          |        |          | looks too wide (S3/S8)                   |

Check in game: shoot between wheel and carriage from the front.

### bl72

| Volume       | Face | Seen | Expected | Sure   | Severity | Note                                              |
|--------------|------|------|----------|--------|----------|---------------------------------------------------|
| inventory i1 | all  | 0    | -        | unsure | question | 0 on every face (INDEX); 280br5 inventory is 0.1; |
|              |      |      |          |        |          | one of the two is not the rule                    |

Also: a small turret fin (7 mm) sits above the trail; harmless if it is a part of the trail.

### bm37 (def under mortars/)

| Volume    | Face | Seen | Expected | Sure   | Severity | Note                                           |
|-----------|------|------|----------|--------|----------|------------------------------------------------|
| (model)   | -    | -    | -        | likely | question | uses cannon/mortars/sgrw42.mdl, the German     |
|           |      |      |          |        |          | 12 cm mortar model, for a Soviet 82 mm mortar  |
| (none)    | -    | -    | bipod    | likely | small    | only body and gun (5 mm each); no bipod (S6)   |

Also: base plate 5 mm here, brixia45 base 10 mm; mortar bases do not share one figure.

### bofors (40 mm)

| Volume       | Face | Seen  | Expected | Sure   | Severity | Note                                          |
|--------------|------|-------|----------|--------|----------|-----------------------------------------------|
| body2, body3 | all  | 10 mm | 7        | unsure | question | front and rear outrigger arms read 10 while   |
|              |      |       |          |        |          | the side legs standl/standr read 7            |

No shield volume (the gun is commonly shown without one). Turret sits on the body disc, no gap.

### bredaM31 (13.2 mm MG on stand)

| Volume | Face       | Seen  | Expected | Sure   | Severity | Note                                         |
|--------|------------|-------|----------|--------|----------|----------------------------------------------|
| gun    | LEFT/RIGHT | 11 mm | -        | likely | small    | gun floats about 0.15 m above the body       |
|        |            |       |          |        |          | stand, nothing joins them (S3)               |

### bredasafat77_stan

| Volume | Face | Seen   | Expected | Sure   | Severity | Note                                           |
|--------|------|--------|----------|--------|----------|------------------------------------------------|
| mgun   | all  | no hit | -        | likely | question | the gun cannot be hit at all; only the 3 mm    |
|        |      |        |          |        |          | body stand takes shots                         |
| mgun   | all  | -      | -        | likely | small    | gun volume stands upright (round in TOP view)  |
|        |      |        |          |        |          | and sits beside the stand, not on it (S1/S2)   |

Check in game: shoot the gun itself; see whether the mount reacts at all.

### brixia45

no findings

### browning_stan

| Volume | Face | Seen | Expected | Sure   | Severity | Note                                               |
|--------|------|------|----------|--------|----------|----------------------------------------------------|
| (none) | -    | -    | gun      | likely | question | tripod legs body1-4, body and shield only; no      |
|        |      |      |          |        |          | volume for the gun; the grey touch box is not hit  |

### browning_stan_fix

| Volume | Face | Seen | Expected     | Sure   | Severity | Note                                        |
|--------|------|------|--------------|--------|----------|---------------------------------------------|
| (none) | -    | -    | gun, shield  | unsure | question | no gun and no shield volume, while          |
|        |      |      |              |        |          | browning_stan has a 4 mm shield             |

### bs3

no findings

## Patterns across units

- Wheels read four different figures: 0.5 (bofors, 37mm guns, bl45, bl6, bl72, leig18, flak),
  1 (76mm_m1909 family), 4 (bs3, sig33, 17cm), 6 (155gpf, 155mm_mle1917). The guide's shared figure is 4.
- Trails go by three names: standl/standr (7), body (10: sig33, leig18, bl6) and turret (7: mle1917,
  76mm_m1909 family). Since cannon.inc gives body and turret pierces crew-kill and gun-break rows, the
  name decides what a trail hit does. One rule for all trails would make guns behave alike.
- Shields named turret: 37mm_bofors, 75mm_leig18, 37mm_flak_36 and _fix (turret1/turret2). A shield
  hit then runs the turret rows, not the shield rows.
- Limbers: 7 mm (2cm_flak38, 37mm_flak_36, flakvierling) or 0 mm (155mm_mle1917); flak limbers are
  drawn as one big slab.
- Tank damage boxes (engine 25 mm, inventory) on the tracked howitzer carriages 203b4 and 280br5,
  which have no engine.
- Inventory boxes read 0.1 (280br5) or 0 (bl72).
- Small MG stands (bredaM31, bredasafat77_stan, browning_stan family) have the gun floating, not
  hittable, or missing.
- Mortar bases: bm37 5 mm, brixia45 10 mm.
- Raised turrets with no ring only on 22 and 37mm_flak_36_fix; all other turning mounts sit flush.

## Not covered by the guide

- The guide has no rule for how a gun's shield, trail or limber should be named; the damage-row effect
  above makes this matter more than the numbers.
- No guidance for limbers drawn in travel order (155mm_mle1917, bl72) or for wheels in a removed pose
  (20mm_breda_1935, 22).
- No rule for which figure inventory boxes and engine boxes should read on towed guns.

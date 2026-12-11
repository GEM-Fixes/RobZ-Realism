# Armour sheet findings: medium-02

List:           medium-02 (E:\arsenal-tmp\wave27\R\lists\medium-02.txt)
Sheets looked at: 34 of 34 (all opened; none missing)
Date:           2026-12-10
Reviewer:       review subagent, read-only (no file changed but this one)

Sure  = sure / likely / unsure (template words: high / medium / low).
Severity = big / small / question.
Source = what the doubt rests on: "sheet" (the sheet itself), "sister" (a sister sheet in this list),
"model" (the .def / .mdl text). No plate figures were looked up anywhere.
Kind tag in the Note column: G turret gap, T thin 0.1 / 0 face on an outer plate, I interior box seen from
outside, V value feels off, M missing or mis-named part, S shape (guide part 6 pattern).
Where a variant sheet is identical to its base sheet, the block covers both and counts for each.

## Summary

| Unit                  | Turret gap        | Findings | Worst finding                                           |
|-----------------------|-------------------|----------|---------------------------------------------------------|
| jagdpanzer_iv_l48     | no turret         | 4        | no front skirt plate on the left side (shieldl1 absent) |
| jagdpanzer_iv_l48_ss  | no turret         | 4        | same as jagdpanzer_iv_l48                               |
| jagdpanzer_iv_ss      | no turret         | 0        | no findings                                             |
| jagdpanzer_iv_vet     | no turret         | 0        | no findings                                             |
| kblitz                | no gap            | 4        | "gun" named in def, not in model                        |
| m10wolverine          | no gap            | 0        | no findings                                             |
| m10wolverine_42       | no gap            | 1        | turret2 / turret3 (counterweights) not hit              |
| m10wolverine_eng      | no gap            | 0        | no findings                                             |
| m1139                 | no gap            | 5        | engine 25 mm on the whole rear deck, hull roof 6        |
| m12gmc                | no turret         | 3        | body4 0.1 mm strip 1.6 m long on both lower hull sides  |
| m12gmc_vet            | no turret         | 3        | same as m12gmc                                          |
| m149                  | no gap            | 5        | Crew 1 mm box seen from front, sides and top            |
| m149_vet              | no gap            | 5        | same as m149                                            |
| m19                   | no gap            | 4        | front hull mostly 12.7 mm, same as roof and floor       |
| m36                   | no gap            | 1        | lower nose bands alternate 103.4 / 44.1 mm              |
| m36_vet               | no gap            | 1        | same as m36                                             |
| m36b1                 | no gap            | 3        | body3 0.1 mm over the rear end of the belly             |
| m3grant               | no gap            | 3        | 75 mm sponson mount is "gun2_rot" at 7 mm               |
| m4a1                  | raised, no ring   | 6        | turret floats 5 to 15 cm above the hull roof, no ring   |
| m4a1_76w              | no gap            | 4        | shieldl1 / shieldr1 0 mm on every face (m4a1: 5 mm)     |
| m4a1_76w_eng          | no gap            | 4        | same as m4a1_76w                                        |
| m4a1_eng              | raised, no ring   | 6        | same as m4a1                                            |
| m4a2                  | raised, no ring   | 3        | turret floats about 4 to 11 cm above the roof, no ring  |
| m4a2_76w              | raised, no ring   | 3        | turret floats about 4 to 8 cm above the roof, no ring   |
| m4a3_105              | no gap            | 3        | inturret 2 mm seen at the turret rear seam              |
| m4a3_75               | no gap            | 2        | inturret 2 mm seen at the turret rear seam              |
| m4a3_zippo            | no gap            | 3        | "gun" named in def, not in model                        |
| m4a3c                 | no gap            | 3        | inturret 2 mm seen at the turret rear seam              |
| m4a3e2_jumbo          | no gap            | 3        | turret reads 56.4 on corner faces of a 152.4 turret     |
| m4a3e2_jumbo_76       | no gap            | 2        | turret 56.4 corner faces, as jumbo                      |
| m4a3e2_jumbo_76_vet   | no gap            | 2        | same as m4a3e2_jumbo_76                                 |
| m4a3e8                | no gap            | 2        | turret reads 37.7 on some faces beside 56.4             |
| m4a3e8_fury           | no gap            | 4        | engine 0.1 mm over the whole engine deck and rear plate |
| m4a3m                 | no turret         | 3        | belly 12.5 mm against 25.4 on the other Shermans        |

Turret gap counts: ring volume 0, uncovered gap 0, raised with no ring 4 (m4a1, m4a1_eng, m4a2, m4a2_76w),
no gap 23, no turret 7 (four jagdpanzer_iv sheets, m12gmc, m12gmc_vet, m4a3m).
Findings: 99 sheet-findings (variant copies counted on each sheet). By kind: G 4, T 26, I 10, V 36, M 14, S 9.

## Findings per unit

### jagdpanzer_iv_l48, jagdpanzer_iv_l48_ss (identical sheets; 4 findings each)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | shieldl1 | LEFT SIDE front | no skirt plate | a front skirt plate | model | likely | big | M, S7 |
| 2 | body (front) | FRONT | 60 mm | 80 as jagdpanzer_iv | sister | unsure | question | V, P7 |
| 3 | engine1 | FRONT under nose| 10 mm face | hidden behind hull | sheet | unsure | question | V |
| 4 | engine1/2, crew | all | outside engine | one convention | sister | likely | question | V |

1. The def (jagdpanzer_iv_l48_body.inc:73-80) names shieldl1-4 and shieldr1-4; the model jpz4l48.mdl has only
   shieldl2, shieldl3, shieldl4, shieldr1, shieldr3, shieldr4. The LEFT SIDE view shows no skirt at the front;
   shieldr1 shows through from the far side. Right side also lacks shieldr2. Check in game: side shot at the
   front of the left track run, see whether it meets a skirt.
2. The l48 sheets read 60 on the front plate; the jagdpanzer_iv_ss / _vet sheets read 80. May be meant (earlier
   build), but say which. Check: front shot, read the hit value in the log.
3. engine1 shows a 10 mm face below the nose in FRONT: an engine block reaching the front edge. Check: low front
   shot below the nose plate.
4. l48 uses an outside engine1 / engine2 volume plus a crew box, jagdpanzer_iv uses body volumes with an inside
   engine. Two conventions on one family (see patterns).

### jagdpanzer_iv_ss, jagdpanzer_iv_vet
no findings (full skirts shieldl1-4 / shieldr1-4, casemate, no turret)

### kblitz (4)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | gun | - | named in def, no shape | gun1 / gun2 used | sheet | likely | question | M |
| 2 | body1 | TOP front edge| 0.1 mm strip | hull plate value | sheet | unsure | question | T, edge?|
| 3 | track boxes | LEFT / RIGHT | full height over sides | track run only | sheet | likely | small | S9 |
| 4 | engine | sides, rear | 30 mm | near hull 12-20 | sheet | unsure | question | V |

1. Sheet: "named in this def, not in the model: gun"; the barrels are gun1 / gun2 (16 mm). Any script or
   component pointing at "gun" finds nothing. Check: does the gun take damage when the barrels are hit.
2. Thin strip at the front top edge of the hull in TOP. May be an edge seen side-on.
3. Track boxes cover the hull sides from track to deck; a side shot meets 20 mm track first everywhere.
4. Ball turret sits on body2 12 mm roof (no gap). The outside engine volume reads 30 on sides and rear, more than
   the hull plates beside it.

### m10wolverine_42 (1)

| # | Volume            | Face        | Seen    | Expected               | Source | Sure   | Severity | Note |
|---|-------------------|-------------|---------|------------------------|--------|--------|----------|------|
| 1 | turret2, turret3  | turret rear | no hit  | 43.3 as on m10wolverine| sister | unsure | question | M    |

1. The rear counterweights read 43.3 on the base sheet and are "no hit" here. Early variant may have none; then
   the volumes should not exist in the model. Check: rear turret shot on the 42 model.
m10wolverine, m10wolverine_eng: no findings (turret sits on a body4 20 mm ring band; open top 0.1 is meant).

### m1139 (5)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | engine | TOP, sides, rear | 25 mm on whole deck | near roof 6 / rear 8 | sheet | likely | small | V |
| 2 | turret | RIGHT rear corner| 7 mm | 14 as rest of turret | sheet | unsure | question | V,P10|
| 3 | body2 | BOTTOM edge | 0.1 mm strip | belly value | sheet | unsure | question | T |
| 4 | Inventory,Crew| - | capital first letter | lower case as others | sheet | unsure | question | M |
| 5 | track boxes | LEFT / RIGHT | full height | track run only | sheet | likely | small | S9 |

1. The engine volume is outside and is the thickest thing on the rear half (25) while the superstructure sides
   read 14, roof 6, rear body 8. Check: top shot on the engine deck.
2. Plane group? One rear corner face of the turret reads half the turret value.
4. Scripts and shared files use lower-case names; check the names match what the damage scripts expect.
Turret flush on the hull: no gap.

### m12gmc, m12gmc_vet (identical; 3 each)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | body4 | LEFT and RIGHT | 0.1 mm strip 1.6 m x 10 cm | hull side value | sheet | sure | big | T,P4 |
| 2 | inventory,inventory1 | TOP | solid 0.1 boxes in the open| inside hull only | sheet | unsure | question | I,S10|
| 3 | gun_breech | - | 53 mm (gun area value) | breech own value | sheet | likely | small | V |

1. A long thin strip on both lower hull sides just above the tracks reads 0.1. A side shot at that height goes
   straight in. Check: side shot at track-top height on the hull middle.
2. Open fighting compartment: the inventory boxes are the first thing a top or plunging shot meets.
Floor reads 25; no turret.

### m149, m149_vet (identical; 5 each)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | Crew | FRONT, L, R, TOP | 1 mm box seen outside | inside hull | sheet | likely | big | I,S10 |
| 2 | Engine | sides, rear | 32 mm | near hull sides 14 | sheet | unsure | question | V |
| 3 | turret / mount | BOTTOM rear | 0.1 underside overhang | hidden | sheet | unsure | question | T |
| 4 | Engine,Crew,Inv. | - | capital first letters | lower case | sheet | unsure | question | M |
| 5 | track boxes | LEFT / RIGHT | full height | track run only | sheet | likely | small | S9 |

1. The crew box shows in four views; shots meet 1 mm crew before any plate. Check: front shot at the gun
   compartment, see whether crew die with no penetration of a plate.
Turret block flush on the hull: no gap.

### m19 (4)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | body1, body2 | FRONT | 12.7 mostly, 25.4 octagon| front > roof | sheet | likely | big | V,P2/P5 |
| 2 | inbody,inbody1, | BOTTOM, FRONT,REAR| 2 mm / 25 strips outside | inside hull | sheet | likely | small | I,S10 |
| | engine | | | | | | | |
| 3 | gun | - | named in def, no shape | gun1 / gun2 used | sheet | likely | question | M |
| 4 | track boxes | LEFT / RIGHT | full height | track run only | sheet | likely | small | S9 |

1. Most of the front hull is body1 at 12.7, the same as roof and floor; only a small octagon (body2) reads 25.4.
   Front reads as thin as the roof. Check: front hull shot beside the octagon.
2. Thin interior strips stick out along both sides (BOTTOM) and at front and rear.
Open turret flush on the hull: no gap.

### m36, m36_vet (identical; 1 each)

| # | Volume | Face         | Seen                         | Expected        | Source | Sure   | Severity | Note    |
|---|--------|--------------|------------------------------|-----------------|--------|--------|----------|---------|
| 1 | body1  | FRONT, lower | bands of 103.4 and 44.1 mm   | one value       | sister | likely | small    | V, P10  |

1. Plane group? The lower nose shows alternating horizontal bands of two values. M10 sister reads 44.1.
   Check: two front shots at different heights on the lower nose.
Turret sits on a body4 19.5 ring band: no gap.

### m36b1 (3)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | body3 | BOTTOM rear | 0.1 mm, 0.4 m x full width | belly value | sheet | likely | small | T,P4 |
| 2 | body3 | TOP front right| small 0.1 mm patch | hull value | sheet | unsure | question | T |
| 3 | engine, crew | - | outside engine + crew box | one convention | sister | likely | question | V |

1. The rear end of the belly reads 0.1 across the full width. Check: shot from below at the rear (mine, HE).
Turret flush: no gap.

### m3grant (3)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | gun2_rot | FRONT, RIGHT | 7 mm, 75 mm mount | sponson armour value | sheet | likely | big | V, M |
| 2 | engine | TOP deck | 40 mm | own top 25 | first-finds | sure | big | V |
| 3 | gun_breech | - | 0 mm | gun figure | first-finds | sure | big | V |

1. The large 75 mm sponson gun mount is named gun2_rot and reads 7 mm. gun2 should be the 37 mm turret gun; the
   names look swapped and the mount reads far thinner than the hull beside it. Check: front shot on the sponson.
2, 3 already in first-finds; listed so the unit block is complete. Turret flush: no gap. No cupola (fits Grant).

### m4a1, m4a1_eng (identical; 6 each)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | turret1, body | LEFT / RIGHT | 5-15 cm gap, no ring | turret on roof | sheet | sure | big | G |
| 2 | body2 | TOP ahead of turret| 0.1 mm strip on roof | roof value | sheet | likely | small | T, P4 |
| 3 | body | REAR upper edge | 0.1 mm strip | hull value | sheet | unsure | question | T, edge?|
| 4 | body3, body4 | FRONT / BOTTOM | nose corner blocks 96.4 | ? | sister | unsure | question | V, P7 |
| 5 | inbody, crew | - | no interior boxes at all | as other Shermans | sister | likely | question | M |
| 6 | cupola | turret top | none | cupola volume | sheet | unsure | question | M |

1. In both side views a white slot runs under the whole turret: the turret volumes start 5 to 15 cm above the
   hull roof (bigger at the rear) and nothing fills the slot. A side or rear shot at turret-ring height passes
   between turret and hull. Check: flat side shot at the turret ring from 200 m.
4. first-finds lists the m4a1 lower nose 96.4; here only the corner blocks read 96.4, the middle body2 44.1.
5. Only the 5 damage boxes; no inbody / inventory / crew boxes, unlike m4a3 sheets. Shots that pierce meet
   nothing but the damage boxes.

### m4a1_76w, m4a1_76w_eng (identical; 4 each)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | shieldl1,shieldr1 | all | 0 mm every face | 5 as on m4a1 shields | sister | unsure | question | V |
| 2 | body2 | LEFT glacis top, | 0.1 mm strips | hull value | sheet | unsure | question | T, edge|
| | | TOP front right | | | | | | |
| 3 | body2 | FRONT lower nose | 103.5 | m4a1 44.1 / 96.4 | sister | unsure | question | V, P7 |
| 4 | turret2 (mantlet) | LEFT SIDE | block stands off | against turret front | sheet | unsure | question | S |

1. INDEX lists both at 0 on every face. They are front fenders / sandshields; 0 may be meant, but the m4a1
   sheets give the same parts 5 mm.
4. The small mantlet block floats ahead of the sloped turret front with a white gap. Turret itself sits flush
   on the roof (checked with a crop): no gap.

### m4a2 (3)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | turret1 | LEFT / RIGHT | 4-11 cm gap, no ring | turret on roof | sheet | sure | big | G |
| 2 | body, body2 | REAR top corners, TOP | 0.1 mm strips | hull value | sheet | unsure | question | T |
| | | front left, LEFT rear top| | | | | | |
| 3 | engine | FRONT, right sponson | 10 mm face at front | hidden | sheet | unsure | question | V |

1. Same slot as m4a1 (same model family): open slot under the turret, widest at the rear. Check: flat side shot
   at turret-ring height.

### m4a2_76w (3)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | turret1 | LEFT / RIGHT | 4-8 cm gap, no ring | turret on roof | sheet | likely | big | G |
| 2 | body, body2 | REAR top left, TOP front | 0.1 mm strips | hull value | sheet | unsure | question | T |
| | | left, LEFT lower rear | | | | | | |
| 3 | body2/3/4 | FRONT lower nose | 103.5 | m4a2 reads 44.1 | sister | unsure | question | V, P7 |

1. Smaller slot than m4a2 but still open from side to side.

### m4a3_105 (3)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | inturret | REAR, LEFT turret | 2 mm dome above hull roof | inside turret | sheet | likely | small | I, S10 |
| | | base | | | | | | |
| 2 | body1 | FRONT lower nose | 103.5 | m4a3_75 reads 44.1 | sister | unsure | question | V, P7 |
| 3 | body1 | TOP (not labelled) | 0.1 mm | hull value | sheet | unsure | question | T |

1. A blue 2 mm arc shows between turret rear and hull roof in REAR and at the turret base in LEFT SIDE: the
   turret basket box pokes out of the seam. A shot there meets 2 mm before any plate. Turret otherwise flush.

### m4a3_75 (2)

| # | Volume   | Face             | Seen                  | Expected      | Source | Sure   | Severity | Note   |
|---|----------|------------------|-----------------------|---------------|--------|--------|----------|--------|
| 1 | inturret | REAR turret seam | 2 mm seen outside     | inside turret | sister | likely | small    | I, S10 |
| 2 | body1    | TOP (not labelled)| 0.1 mm               | hull value    | sheet  | unsure | question | T      |

### m4a3_zippo (3)

| # | Volume   | Face             | Seen                    | Expected          | Source | Sure   | Severity | Note   |
|---|----------|------------------|-------------------------|-------------------|--------|--------|----------|--------|
| 1 | gun      | -                | named in def, no shape  | gun1 / gun2 used  | sheet  | likely | question | M      |
| 2 | inturret | REAR turret seam | 2 mm arc seen outside   | inside turret     | sister | likely | small    | I, S10 |
| 3 | body1    | TOP (not labelled)| 0.1 mm                 | hull value        | sheet  | unsure | question | T      |

### m4a3c (3)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | inturret | REAR, RIGHT seam | 2 mm seen outside | inside turret | sister | likely | small | I, S10 |
| 2 | body1 | TOP front right | 0.1 mm | hull value | sheet | unsure | question | T |
| 3 | guns1-guns5 | TOP | 2 mm launcher over turret | - | sheet | unsure | question | S |

3. The rocket launcher boxes float over the turret and are the first thing a top shot meets (2 mm). Probably
   right for a Calliope frame; listed so the owner can say.

### m4a3e2_jumbo (3)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | turret | FRONT top, REAR left, | 56.4 on corner faces | 152.4 as the rest | sheet | unsure | question | V, P10 |
| | | TOP | | or roof 21 | | | | |
| 2 | body1 | TOP side edge | 0.1 mm | hull value | sheet | unsure | question | T |
| 3 | mantlet | LEFT SIDE | stands off turret | against turret front| sheet | unsure | question | S |

1. Plane group? One volume "turret" reads 152.4 on its sides and 56.4 on some corner faces.
Turret flush on the hull (crop): no gap.

### m4a3e2_jumbo_76, m4a3e2_jumbo_76_vet (identical; 2 each)

| # | Volume | Face                 | Seen                 | Expected          | Source | Sure   | Severity | Note   |
|---|--------|----------------------|----------------------|-------------------|--------|--------|----------|--------|
| 1 | turret | FRONT top, REAR, TOP | 56.4 on corner faces | 152.4 or roof 21  | sister | unsure | question | V, P10 |
| 2 | body1  | TOP front right      | 0.1 mm               | hull value        | sheet  | unsure | question | T      |

Turret flush on the hull (crop): no gap.

### m4a3e8 (2)

| # | Volume | Face                   | Seen               | Expected       | Source | Sure   | Severity | Note   |
|---|--------|------------------------|--------------------|----------------|--------|--------|----------|--------|
| 1 | turret | FRONT, RIGHT, REAR,TOP | 37.7 beside 56.4   | one side value | sheet  | unsure | question | V, P10 |
| 2 | body1  | TOP front right        | 0.1 mm             | hull value     | sheet  | unsure | question | T      |

Turret flush on the hull (crop): no gap.

### m4a3e8_fury (4)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | engine | TOP deck, REAR | 0.1 mm over whole deck and | m4a3e8: deck 19.5, | sister | sure | big | T, P4 |
| | | plate | rear plate | rear 38.1 | | | | |
| 2 | engine, inventory | RIGHT, BOTTOM | 0.1 mm strips outside | inside hull | sheet | likely | small | T, I |
| 3 | crew | turret base, top | 1 mm seen in seam / roof | inside hull | sheet | likely | small | I, S10 |
| 4 | engine, crew | - | outside engine + crew box | as m4a3e8 (inbody) | sister | likely | question | V |

1. The outside engine volume reads 0.1 on top and rear and covers the whole engine deck (TOP) and most of the
   rear plate (REAR). Any shot on the rear deck or rear plate meets 0.1 mm. The m4a3e8 sister on the same model
   reads 19.5 deck, 38.1 rear. Check: rear shot and top shot on the engine deck with a rifle-calibre round.
3. A thin blue 1 mm line shows under the turret in LEFT SIDE and the crew label points at the turret roof.
Turret otherwise flush: no gap. Log and sandbag shields 20 mm on both sides look matched.

### m4a3m (3)

| # | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|---|---|---|---|---|---|---|---|---|
| 1 | (turret) | all | no turret volume | turret if it has one| sheet | unsure | question | M |
| 2 | wheel, wheel_work | FRONT, sides| 76 mm roller discs | ? | sheet | unsure | question | V |
| 3 | body1 | BOTTOM | 12.5 mm belly | 25.4 on other M4A3 | sister | unsure | question | V |

1. Sheet has hull, MG shields (15) and roller, no turret. Fine if the vehicle is turretless; say so.
2. The mine roller discs read 76 and cover the whole front; every frontal shot meets them first.

## Patterns across units

- Floating Sherman turrets: m4a1, m4a1_eng, m4a2 and m4a2_76w (older Sherman models) have the turret raised
  4 to 15 cm above the roof with no ring volume. The m4a3 family and m4a1_76w sit flush. One fix on the
  shared older model likely covers all four.
- inturret (2 mm turret basket) pokes out at the turret rear seam on the m4a3 family (105, 75, zippo, m4a3c);
  the fury shows its 1 mm crew box there instead.
- 0.1 mm strips on outer faces of the hull, mostly at the front top corner in TOP views (body1 / body2) on
  nearly every Sherman; edge seen side-on or a real fault. Larger 0.1 areas are real: m12gmc lower sides,
  m36b1 belly rear, fury engine deck and rear plate.
- Two armour conventions in one list: outside engine volume plus crew box (jagdpanzer_iv_l48, kblitz, m1139,
  m149, m36b1, m4a3e8_fury) against body volumes with an inside engine and inbody boxes (jagdpanzer_iv, m4a3
  family). The fury differs from its own m4a3e8 base on the same model.
- Full-height track boxes over the hull sides on Italian and small vehicles (kblitz, m1139, m149, m19).
- "gun" named in the def but missing from the model where barrels are gun1 / gun2 (kblitz, m19, m4a3_zippo).
- Capitalised volume names (Inventory, Crew, Engine) on m1139 and m149.
- Lower nose value varies across Sherman marks: 44.1 (m4a2, m4a3_75), 96.4 (m4a1 corners), 103.5 (m4a1_76w,
  m4a2_76w, m4a3_105, m4a3e8), 139.7 (jumbo). first-finds already asks for this check.

## Not covered by the guide

- How to class a turret basket box (inturret, 2 mm) that fills or shows in the turret seam: ring, interior
  leak, or harmless. Classed here as "no gap" plus an I finding.
- A mantlet block standing off the turret front with a small slot (m4a1_76w, jumbo): a gap behind the
  mantlet rather than at the ring; the guide talks only of the ring.
- Variant sheets identical to the base (vet, _eng, _ss): the guide does not say whether to repeat findings;
  they are counted on each sheet here.

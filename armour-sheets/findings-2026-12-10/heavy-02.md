# Armour sheet findings: heavy-02

List: heavy-02 (E:\arsenal-tmp\wave27\R\lists\heavy-02.txt)
Date: 2026-12-10
Sheets looked at: 33 of 33 (all opened; none missing)
Basis: sheets drawn 2026-12-09, multiplayer values. Review only; no value looked up anywhere.
Sure = sure / likely / unsure. Severity = big / small / question (guide part 4).

## Summary

| Unit             | Turret gap         | Findings | Worst finding                                             |
|------------------|--------------------|---------:|-----------------------------------------------------------|
| kv1              | no gap             |        2 | interior engine box reads 75 / 60 / 40 like a second hull |
| kv1_40           | raised, no ring    |        4 | turret floats, open slot under it                         |
| kv1_41           | raised, no ring    |        4 | turret floats, open slot under it                         |
| kv1_42           | no gap             |        2 | same sheet as kv1 (variant question)                      |
| kv1_guard        | no gap             |        1 | interior engine box reads hull values                     |
| kv1s             | raised, no ring    |        5 | mantlet2 front face reads 4 mm                            |
| kv1s_42          | raised, no ring    |        5 | mantlet2 front face reads 4 mm                            |
| kv1s_guard       | raised, no ring    |        5 | mantlet2 front face reads 4 mm                            |
| kv2              | no gap             |        1 | interior engine box reads 75 on the sides                 |
| kv85             | no gap             |        4 | interior engine 70 top/bottom, 75 rear, over a 30 deck    |
| kv85_guard       | no gap             |        4 | same as kv85                                              |
| kv8_41           | raised, no ring    |        4 | turret floats, open slot under it                         |
| m26_pershing     | uncovered gap      |        4 | open slot under the mantlet                               |
| m26_pershing_vet | uncovered gap      |        4 | open slot under the mantlet                               |
| m26e4            | uncovered gap      |        5 | larger open slot under the mantlet                        |
| m26e4_ace        | uncovered gap      |        5 | larger open slot under the mantlet                        |
| pz6bh            | no gap             |        2 | cupola sides 150, thicker than the 80 turret sides        |
| pz6bh_ace        | no gap             |        1 | other engine convention than pz6bh (question)             |
| pz6bh_ger2       | no gap             |        2 | as pz6bh                                                  |
| pz6bh_ss         | no gap             |        2 | as pz6bh                                                  |
| pz6bh_vet        | no gap             |        1 | as pz6bh_ace                                              |
| pz6e             | no gap             |        3 | lower side / corner body2 26 against 62 on pz6h           |
| pz6e_ace         | no gap             |        3 | as pz6e                                                   |
| pz6e_ger2        | no gap             |        3 | as pz6e                                                   |
| pz6e_hun         | no gap             |        2 | stowage bin is turret2 at 82 mm                           |
| pz6e_hun_vet     | no gap             |        2 | as pz6e_hun                                               |
| pz6e_hungarian   | no gap             |        3 | as pz6e                                                   |
| pz6h             | no gap             |        2 | turret1 front 130 against 100 on the other Tigers         |
| pzkpfw756        | raised, no ring    |        5 | hull front 25 / 20.7 against 90 sides; floating turret    |
| sdkfz182b        | raised, no ring    |        3 | turret floats, open slot under it                         |
| sturmtiger       | no turret          |        3 | lower front 50 / 25 under a 150 casemate front            |
| su152            | no turret          |        3 | crew box (1 mm) seen from outside                         |
| veteran_tiger    | no gap             |        3 | as pz6e                                                   |

Turret gap count: ring volume 0, uncovered gap 4, raised no ring 8, no gap 19, no turret 2 (total 33).
"Raised, no ring" here always also means the slot is uncovered: white background (or grey no-hit hatch on
pzkpfw756) shows between turret and hull roof.

## Per unit

One line per finding: where | volume | seen | what is wrong | sure | severity | check in game.
No value was looked up; "expected" is only what the neighbours or sister sheets show.

### kv1 (model kv1.mdl)

1. inside rear hull | engine (i3) | L/R 75, rear 60, front/top/bottom 40 | interior box carries hull plate
   figures, so a side shot meets 75 twice (hull side, then engine) | likely | question | does a side shot on
   the engine need twice the penetration?
2. whole sheet | - | identical to kv1_42 | is a 1942 armour change meant to show? | unsure | question |
   compare the two defs.

### kv1_40 (model kv-1_1940.mdl)

1. turret base | turret volumes, hull roof | white slot ~7 cm in FRONT, white wedge ~8 cm in LEFT | turret
   raised, no ring volume, the slot meets nothing | sure | big | flat shot at the turret base: passes?
2. turret sides | shieldl10 / shieldr10, turret1 | 30 over most of the side, turret1 75 only at the rear edge
   | side reads the 30 mm plate, not the turret | likely | question | side shot mid-turret: 30 or 75?
3. FRONT upper right, FRONT bottom, REAR top, BOTTOM | engine, body1 | 0.1 | 0.1 on outer hull faces |
   likely | big | shot at those faces pierces with anything?
4. LEFT / RIGHT roof | crew | 1 mm, solid | crew box seen from outside, not in the INTERIOR table | likely |
   small | rifle shot at that spot hits the crew?

### kv1_41

Same four findings as kv1_40. Differences: turret sides shieldl10/r10 read 25, turret1 90, turret2 83.8.
1. turret base: raised, no ring, uncovered (sure, big). 2. thin 25 side plate over a 90 turret (likely,
question). 3. engine and body1 0.1 faces (likely, big). 4. crew box outside (likely, small).

### kv1_42

Identical to kv1, no gap. Same two findings as kv1.

### kv1_guard

Identical to kv1, no gap.
1. inside rear hull | engine (i3) | 75 / 60 / 40 | interior box with hull figures | likely | question.

### kv1s (model kv-1s.mdl)

1. gun mantlet | mantlet2 | FRONT and TOP 4 mm, sides 75.3 | large block around the gun reads 4 on its
   front; neighbours mantlet 83.8, turret 75.3 | likely | big | frontal hit on mantlet2 by a small gun.
2. turret base | turret volumes, hull roof | white gap ~6 cm in LEFT, ~3 cm in FRONT | turret raised, no
   ring, gap uncovered | sure | big | flat shot at the turret base.
3. hull roof behind the turret | crew | 1 mm seen in LEFT and RIGHT | crew box pokes out of the roof |
   likely | small | MG fire at the rear roof.
4. FRONT, REAR, BOTTOM | body1, body2, engine | 0.1 | body2 upper right in FRONT; engine and body1 bottom;
   body1 in REAR; body2 in BOTTOM | likely | big | shots at those faces.
5. turret roof | (none) | no cupola volume | commander cupola has no volume | unsure | question | shot at
   the cupola.

### kv1s_42, kv1s_guard

Identical to kv1s: raised, no ring, uncovered. Same five findings; mantlet2 4 mm front is the worst.

### kv2

No gap (the turret sits on its own base band).
1. inside rear hull | engine (i3) | L/R 75 | second hull side behind the hull side | likely | question.

### kv85, kv85_guard (identical)

1. inside rear hull | engine (i3) | top 70, bottom 70, rear 75, L/R 60, front 40 | thicker than the hull
   rear (60) and deck (30) it sits under | likely | big | top shot on the deck: 30 or 30 + 70?
2. tracks | trackleft / trackright | 30 | 20 on the other KV sheets | unsure | question | compare defs.
3. turret | turret | 94.7 on every side | rear equal to front | unsure | question | rear turret shot.
4. turret roof | (none) | no cupola volume | unsure | question | shot at the cupola.

### kv8_41

Same as kv1_41 (same hull folder and turret): 1. raised, no ring, uncovered (sure, big). 2. thin 25 side
plate over the turret (question). 3. engine and body1 0.1 faces (likely, big). 4. crew box outside (likely,
small). Gun 23 is a barrel figure, not a finding.

### m26_pershing, m26_pershing_vet (identical)

1. under the mantlet | mantlet, turret front | white slot ~10 x 7 cm in LEFT and RIGHT | open slot behind
   and under the mantlet | sure | big | flat shot just under the mantlet.
2. sides, rear, belly, top | body4, body5, body1 | 0.1 strips; body1 0.1 in TOP | thin strips on outer
   faces | likely | small | shots at the strips.
3. turret roof | (none) | no cupola | unsure | question | shot at the cupola.
4. inside | engine | L/R 76 | interior box with hull-side figure | likely | question | side shot on engine.

### m26e4, m26e4_ace (identical)

1. under the mantlet | mantlet | white slot, larger than on m26 | open slot | sure | big | flat shot under
   the mantlet.
2. belly, sides, rear | shield1, body4, body5 | 0.1 | shield1 0.1 in BOTTOM, body4/5 strips | likely |
   small | shots at those faces.
3. inside | shield3, shield4 (i5, i6) | 13 on every face, right 0.1 | left and right do not match |
   likely | small | read the def faces.
4. turret rear | zip1 | 50 | counterweight named as stowage at 50 | unsure | question | rear turret shot.
5. turret roof | (none) | no cupola | unsure | question | shot at the cupola.

### pz6bh, pz6bh_ger2, pz6bh_ss (identical)

1. cupola | cupola | sides 150, top 34, legend also 20.7 | far thicker than the 80 turret sides | likely |
   small | side shot on the cupola.
2. inside rear | engine | L/R/rear 80 | interior box with hull-side figures | likely | question.

### pz6bh_ace, pz6bh_vet (identical, model pz6bh_vet.mdl)

No gap.
1. whole hull | engine, inbody | engine is an outer volume (80 sides, 40 deck), no inbody/inturret boxes |
   other convention than pz6bh | unsure | question | compare damage on the engine between the two.

### pz6e, pz6e_ace, pz6e_ger2, pz6e_hungarian, veteran_tiger

Identical sheets; veteran_tiger differs only in highlights_mto (interior there). No gap.
1. front lower corners | body3, body4 | 25 and 28 in FRONT | small thin faces beside the 102 nose | likely
   | small | shot at the front corners.
2. lower hull side at the front | body2 | 26 in LEFT and TOP | the same place reads 62 on pz6h | unsure |
   question | low side shot near the front.
3. inside rear | engine (i3) | L/R/rear 82 | interior box with hull-side figures | likely | question.

### pz6e_hun, pz6e_hun_vet (identical)

1. turret rear | turret2 | 82 sides and rear, 25 top | stowage bin is armour at 82; pz6e uses zip1 at 5 |
   likely | small | rear turret shot.
2. turret roof | (none) | no cupola (pz6e has one) | unsure | question | shot at the cupola.

### pz6h

1. turret front | turret1 | 130 | 100 on the pz6e family turret front | unsure | question | frontal shot.
2. cupola top | cupola | 21.5 | 34 on the pz6e cupola top | unsure | question | top shot on the cupola.

### pzkpfw756

1. turret base | turret1, turret2, body1 | hatched slot ~12 cm in FRONT and LEFT | turret raised, no ring;
   only the no-hit ram box is behind it | sure | big | flat shot at the turret base.
2. hull front | body4, body5, body6 | 25 / 20.7 | front far thinner than the 90 sides | likely | big |
   frontal hull shot.
3. FRONT, TOP, REAR, BOTTOM | body1, body2 | 0.1 | 0.1 on outer faces | likely | big | shots at those faces.
4. whole tank | ram | box about 8.3 x 3.8 x 2.6 m, no hit | huge box round the whole tank | likely | small
   | does it catch shots or collisions?
5. turret roof | (none) | no cupola | unsure | question | shot at the cupola.

### sdkfz182b (model pz6b.mdl)

1. turret base | turret2, body1 | white slot in LEFT | turret raised, no ring, uncovered | sure | big |
   flat shot at the turret base.
2. belly | body1 | 0.1 in BOTTOM | 0.1 on an outer face | likely | small | belly shot.
3. turret roof | (none) | no cupola | unsure | question | shot at the cupola.

### sturmtiger

1. lower front | body6, body5, body2 | 50, 25, 25 | thin front faces under a 150 casemate and an 82 nose |
   unsure | question | low frontal shot.
2. inside | engine (i3) | L/R/rear 82 | interior box with hull-side figures | likely | question.
3. inside | gun_breech (i9) | 80 on every face, area gun | breech as thick as the casemate sides | unsure
   | question | shot through the mantlet.

### su152

1. FRONT, LEFT, RIGHT | crew | 1 mm, solid | crew box seen from outside | likely | big | MG at the casemate.
2. FRONT, REAR, TOP, RIGHT | body1, body4, mantlet, body3 | 0.1 | 0.1 on outer faces | likely | big | shots
   at those faces.
3. tracks | trackleft / trackright | 30 | 20 on the kv1_41 hulls in this list | unsure | question.

## Patterns across units

- KV-1 1940/41 (kv1_40, kv1_41, kv8_41) and KV-1S (kv1s, kv1s_42, kv1s_guard) models: turret raised above the
  hull with no ring volume; the slot is open. pzkpfw756 and sdkfz182b the same. No unit in this list has a
  turret ring volume.
- M26 family: open slot under the mantlet on all four sheets.
- 0.1 mm faces on outer plates: kv1_40/41, kv8_41, kv1s family, su152, m26/m26e4, pzkpfw756, sdkfz182b.
- Crew box (1 mm) visible from outside on the kv1_41-folder models (kv1_40, kv1_41, kv8_41), kv1s family, su152.
- Interior engine boxes carry hull-like plate figures (75 / 76 / 80 / 82, kv85 70 top and bottom), so a shot
  meets two thick plates. Applies to kv1 family, kv2, kv85, m26, pz6bh, pz6e family, sturmtiger.
- Two engine conventions: interior box with inbody/inturret (pz6bh, pz6e) against outer engine volume with no
  inbody boxes (pz6bh_vet/ace, pz6e_hun, pz6h, kv1_40 family, sdkfz182b, pzkpfw756).
- Track values differ within one hull family: 20 on kv1/kv1s, 30 on kv85 and su152.
- No cupola volume on kv1s, kv85, M26s, pz6e_hun, pzkpfw756, sdkfz182b.

## Not covered by the guide

- Interior engine boxes with hull-like figures: the guide does not say whether a double layer is meant.
- A no-hit ram box (pzkpfw756) shows as grey hatch behind real gaps, which makes an open slot look covered at
  first glance.

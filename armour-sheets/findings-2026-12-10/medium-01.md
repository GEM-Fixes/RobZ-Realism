# Armour sheet findings: medium-01

Reviewer: wave27 reviewer, list medium-01
Date: 2026-12-10
Sheets checked: 34 of 34 in lists/medium-01.txt (all opened; none missing)
Source column: every value judged from the sheets only ("sheet"), no thickness looked up anywhere.
Sure = sure / likely / unsure. Severity = big / small / question.
Identical sheets (same model, same values) are reported once per family block and named in it.

## Summary

| Unit               | Turret gap                          | Findings | Worst finding                                  |
|--------------------|-------------------------------------|----------|------------------------------------------------|
| achilles           | no gap (open turret, ring no-hit)   | 2        | sponson undersides read 0.1 from below         |
| achilles_elite_gun | no gap (open turret, ring no-hit)   | 2        | same as achilles                               |
| archer             | no turret                           | 3        | gun end thinner than the other end?            |
| bishop             | no turret                           | 1        | casemate box 60 mm on every side               |
| brummbar_early     | no turret                           | 4        | mantlet 250 mm on every face                   |
| challenger_a30     | raised, no ring (uncovered gap)     | 3        | turret floats, open gap under it, crude boxes  |
| challenger_a30_43  | raised, no ring (uncovered gap)     | 3        | same as challenger_a30                         |
| chi-he             | no gap                              | 1        | 50 mm band round turret base in top view       |
| chi-nu             | no gap                              | 0        | -                                              |
| chi-to             | no gap                              | 1        | turret rear quarter 68 > turret side 50        |
| chi-to_2           | no gap                              | 1        | same as chi-to                                 |
| cometa34           | no gap                              | 1        | body4 lower right 0.1, left reads 42.5         |
| cometa34_elite_gun | no gap                              | 1        | same as cometa34                               |
| cromwell_mk_iv     | no gap                              | 2        | side, rear, floor differ from other marks      |
| cromwell_mk_vi     | no gap                              | 1        | no mantlet volume                              |
| cromwell_mk_vii    | no gap                              | 1        | no mantlet volume                              |
| cromwell_mk_viii   | no gap                              | 1        | no mantlet volume                              |
| crusaderaa1        | no gap (open AA turret)             | 2        | upper front 9 mm, rear 28.2                    |
| crusaderaa2        | no gap                              | 3        | "gun" named in def, not in model               |
| crusaderi          | no gap                              | 4        | upper front 9 mm, rear 28.2                    |
| crusaderics        | no gap                              | 4        | upper front 9 mm, rear 28.2                    |
| crusaderii         | no gap                              | 2        | upper front 9 mm, rear 28.2                    |
| flammpz38          | no turret                           | 2        | roof box detail15 may stand proud of roof      |
| grant_m3           | no gap                              | 2        | gun_breech 0 mm; turret front < turret sides   |
| grant_m3r          | no gap                              | 2        | same as grant_m3                               |
| hetzer             | no turret                           | 2        | no inbody/inventory, unlike hetzer_ger2        |
| hetzer_ger2        | no turret                           | 1        | different volume set from the other Hetzers    |
| hetzer_ss          | no turret                           | 2        | same as hetzer                                 |
| ho-i               | no gap                              | 2        | lower front strip 8.5 mm                       |
| hummel             | no turret (open fighting room)      | 2        | floor 15 thicker than superstructure 10        |
| jagdpanther        | no turret                           | 0        | -                                              |
| jagdpanther_ss     | no turret                           | 0        | -                                              |
| jagdpanther_vet    | no turret                           | 0        | -                                              |
| jagdpanzer_iv      | no turret                           | 0        | -                                              |

Turret gap counts (34 sheets): ring volume 0, uncovered / raised with no ring 2 (both Challengers),
no gap 20, no turret 12.
Findings: 58 rows in all (many repeat on identical sister sheets): values off 33, coverage / hidden 0.1 faces 13,
missing parts 7, shape / model 5.

## achilles, achilles_elite_gun (same model achilles.mdl, same values)

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| achilles + elite | body2, body3 | BOTTOM, sponson under | 0.1 mm | side or floor | sheet | likely | small | 1 |
| achilles + elite | body4 | TOP, not labelled | 0.1 mm | roof value | sheet | unsure | question | 2 |

1. Lower hull sides: the sponson overhangs show 0.1 mm faces from below, while sides read 19.1 and the floor 12.7.
   A shell from below or a mine hits paper. Check in game: belly hit under a sponson, does it pierce at any value.
2. A hidden 0.1 face of body4 shows in the top view footnote. Re-run with --json to see which face it is.
Turret: open top 0.1 is right. hole_ot_ring is a no-hit marker; the turret sits on the roof, no gap seen.

## archer

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| archer | body1, body5 | FRONT (gun end) | 14 / 20 mm | >= far end 20 | sheet | unsure | question | 1 |
| archer | body4 | REAR, top band | 0.1 mm | roof or plate value | sheet | unsure | question | 2 |
| archer | turret, body4 | BOTTOM | 0.1 mm | floor value | sheet | unsure | small | 3 |

1. The Archer drives "backwards": the sheet front is the gun end. Gun end reads 14 / 20, the other end body3 / body4
   20. Check which end the def means as the thick driver's front.
2. A 0.1 band is seen from behind on body4 high up; may be the open compartment top seen sloped, or a real face.
3. 0.1 faces seen from below on turret and body4; probably undersides of the open gun box. Check a belly hit.

## bishop

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| bishop | body1 (casemate box) | all four sides | 60 mm | front > sides, rear | sheet | likely | question | 1 |

1. The tall box casemate reads one figure all round (60), and hull sides body2/3/6 also read 60. A side or rear as
   thick as the front feels off (one value copied to all slots, guide pattern P5). Check a rear shot on the casemate.
   Engine is an exterior 25 mm box and crew a 1 mm interior box (the older convention, see patterns).

## brummbar_early

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| brummbar_early | mantlet | all faces | 250 mm | about casemate front (body2 100) | sheet | likely | big | 1 |
| brummbar_early | engine | REAR | 45 mm | near hull rear 20 / 30 | sheet | unsure | question | 2 |
| brummbar_early | detail15, detail17 | REAR boxes | 20 mm | soft part value | sheet | unsure | question | 3 |
| brummbar_early | (none) | interior | no inbody / inventory | as sister StuGs | sheet | unsure | question | 4 |

1. Mantlet reads 250 on every face, 2.5 times the casemate front it sits in. Looks like a typing slip (25.0 or a
   doubled figure). Check: front shot at the mantlet with a heavy gun, then a side shot at the mantlet.
2. The engine rear face (45) is thicker than the hull rear plates around it.
3. Two rear boxes read 20 mm, like plate; if they are stowage they should be soft.
4. Only the five damage boxes are inside; no inbody / inventory boxes like other units, so crew and ammo hits may
   behave differently. Check: penetrate the casemate side, see if crew or ammo is ever hit.

## challenger_a30, challenger_a30_43 (identical, 11 volumes)

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| challenger x2 | turret / body | turret base, all sides | gap, no volume | ring or seated | sheet | sure | big | 1 |
| challenger_a30, _43 | turret, body | whole vehicle | one box each | shaped plates | sheet | sure | big | 2 |
| challenger_a30, _43 | (missing) | mantlet, cupola | no volume | mantlet, cupola | sheet | sure | small | 3 |

1. The turret box floats about 0.1 to 0.15 m above the hull roof; white gap seen in front, rear and both sides.
   No ring volume: a flat shot under the turret meets nothing until the interior. Check: shoot the gap from the
   side at turret-base height, see if the shell passes or hits the hull roof edge.
2. Hull is one box (front 63.5, side 29, rear 38, roof 20, floor 10), turret one box (front 102, side 63, rear 40).
   Crude model, guide S9; the box shape cannot give slopes or sponsons.
3. No mantlet and no cupola volume; no inventory / inbody boxes; engine an interior box at 38 on all sides.

## chi-he

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| chi-he | body / turret edges | TOP, band round turret | 50 mm | roof value | sheet | unsure | question | 1 |

1. In the top view a dark 50 mm band runs round the turret outline and the roof edges. May be sloped faces reading
   their front slot (plane group rule), or roof faces carrying the front value. Check: plunging hit on that band.

## chi-nu
no findings

## chi-to, chi-to_2 (identical)

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| chi-to, chi-to_2 | turret1 | rear quarter | 68 mm | <= turret side 50 | sheet | unsure | question | 1 |

1. A turret part reads 68 from rear and sides, while turret side reads 50 and turret rear 35. Rear quarter thicker
   than side feels off. Check: shot at the turret rear corner.

## cometa34, cometa34_elite_gun (identical)

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| cometa34, _elite_gun | body4 | RIGHT, lower front | 0.1 mm | 42.5 (as LEFT) | sheet | likely | big | 1 |

1. Left side of body4 reads 42.5, the same spot on the right reads 0.1. Left and right do not match; the right lower
   front is paper. Check: side shot at the right lower front hull. Also "not labelled body1 0.1" in the top view.

## cromwell_mk_iv, cromwell_mk_vi, cromwell_mk_vii, cromwell_mk_viii

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| cromwell_mk_iv | body2..5 | sides, rear, floor | 36/42.5/32, 6.4/14.4 | 39/46/38, 10 | sheet | unsure | question | 1 |
| all four | (missing) | turret front | no mantlet volume | mantlet | sheet | likely | small | 2 |

1. The Mk IV uses the Mk VII model, but its side, rear and floor figures differ from the Mk VI and Mk VII on the
   same plates (side 36 vs 39, 42.5 vs 46, rear 32 vs 38, floor 6.4 / 14.4 vs 10). Either an older set left in or a
   wanted difference; one of the two sets is probably out of date (guide P7).
2. No Cromwell has a mantlet volume; the gun sits in the turret front plate (73.1 / 100.6). Check: shot at the
   gun opening, see if it reads the plate value.

## crusaderaa1, crusaderaa2, crusaderi, crusaderics, crusaderii (one hull family)

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| all five | body2 | FRONT, big upper front face | 9 mm | >= sides 14 / rear 28.2 | sheet | likely | big | 1 |
| all five | engine | BOTTOM, rear | 0.1 mm | floor value | sheet | likely | small | 2 |
| crusaderaa2 | gun | - | named, not in model | barrels gun1/gun2 | sheet | sure | small | 3 |
| crusaderi, crusaderics | turret | REAR vs FRONT | 23 rear, 20 front | front >= rear | sheet | unsure | question | 4 |
| crusaderi, crusaderics | body1, engine, body3 | REAR top, TOP | 0.1 mm | plate | sheet | likely | small | 5 |

1. Front view: the large upper front face is body2 at 9 mm; body1 34.3 is only a thin strip, lower body3 20. The
   engine rear reads 28.2 and sides 14, so the front is the thinnest side. Family-wide. Check: front shot at the
   upper nose with a light gun.
2. The exterior engine box shows a 0.1 underside from below on all five.
3. crusaderaa2: the sheet lists "gun" as named in the def but not in the model; barrels are gun1 / gun2 (10 mm).
   Guide S6. Check the def's gun volume name.
4. Turret rear thicker than turret front.
5. Paper faces seen from behind (body1, engine) and from above (body3 rear left).
crusaderaa1 has an open AA turret at 6 mm all round, hole_ot_tur no-hit: fine.

## flammpz38, hetzer, hetzer_ss (hetzer.mdl, same values) and hetzer_ger2

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| flammpz38, hetzer(_ss) | detail15 | roof box | above roof | inside or flush | sheet | unsure | small | 1 |
| flammpz38, hetzer(_ss) | (none) | interior | no inbody / inventory | as hetzer_ger2 | sheet | unsure | question | 2 |
| hetzer_ger2 | shield plates | sides | 1 skirt plate | 3 as siblings | sheet | unsure | question | 3 |

1. detail15 (10 mm) seems to stand on or just above the roof; a top shot meets it first. Guide S3.
2. These three have only damage boxes inside, while hetzer_ger2 (own model) has inbody, inventory, incasemate and
   highlights_mto. Two conventions on one vehicle; crew and ammo hits will differ between the versions.
3. hetzer_ger2 uses a single long skirt plate per side, the others three. Shape difference only.
Hull sides 16.4 is already in first-finds (question); front 60, mantlet 53, rear 8 / 20, roof 6.4 / 8, floor 8.

## grant_m3, grant_m3r (identical)

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| grant_m3, grant_m3r | gun_breech | interior | 0 mm all sides | gun figure (26) | sheet | sure | big | 1 |
| grant_m3, grant_m3r | turret | FRONT | 32.3 mm | >= sides 44.1 | sheet | likely | question | 2 |

1. Already in first-finds; confirmed on both sheets.
2. The 37 mm turret front reads 32.3 (yellow) while its sides and rear read 44.1, and "turret 44.1" is not
   labelled in the front view. Front thinner than sides. Check: frontal shot at the upper turret.
Also hidden "body4 0.1" in the bottom view (re-run with --json). Turret seated on the roof, no gap.

## ho-i

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| ho-i | body1 | FRONT, lowest strip | 8.5 mm | lower front 50 | sheet | likely | small | 1 |
| ho-i | mantlet | hidden face | 10 mm (legend) | 50 | sheet | unsure | question | 2 |

1. A teal 8.5 strip runs under the 50 mm lower front: the floor front edge, seen straight on. Check a low front shot.
2. The legend lists "10 mantlet" but every labelled mantlet face reads 50. One mantlet face reads 10; --json needed.

## hummel

| Sheet | Volume | Face | Seen | Expected | Source | Sure | Severity | Note |
|-------|--------|------|------|----------|--------|------|----------|------|
| hummel | body1, body2 | BOTTOM, floor | 15 mm | <= superstructure 10? | sheet | unsure | question | 1 |
| hummel | body4 | BOTTOM | 0.1 mm | plate value | sheet | unsure | small | 2 |

1. The floor reads 15 while the fighting compartment walls read 10; belly thicker than walls feels odd.
2. body4 (10 mm side part) shows a 0.1 face from below.
Open top body3 0.1 is right (open compartment).

## jagdpanther, jagdpanther_ss, jagdpanther_vet
no findings (identical sheets; front 80 / 50, mantlet 120, sides 50 / 40, rear 40, roof 25 / 17, skirts 5)

## jagdpanzer_iv
no findings

## Patterns across units

- Crusader family (5 sheets): the large upper front face reads 9 mm, thinner than sides and rear. One fix covers all.
- Exterior engine / 1 mm crew box convention (Bishop, Crusaders, Challenger) next to the inbody / inventory
  convention (most others). Paper (0.1) undersides on exterior engine boxes show from below.
- Hidden or visible 0.1 faces on outer plates: achilles, archer, cometa34 (right side only), crusaderi/ics, grant,
  hummel. Most are undersides seen from below; cometa34 is the one that looks like a real hole.
- Missing mantlet volumes: all four Cromwells and both Challengers.
- Same vehicle, two conventions: Hetzer (hetzer.mdl vs hetzer_ger2 model), Cromwell Mk IV vs Mk VI/VII values.
- Identical sister sheets (achilles x2, challenger x2, chi-to x2, cometa x2, grant x2, jagdpanther x3) agree with
  each other; no variant split on those.

## Not covered by the guide

- Faces hidden in all six views (body4 0.1 on grant / achilles, mantlet 10 on ho-i) cannot be judged; the .json files
  are not in current/. A --json re-run for these sheets would settle them.
- Vehicles that drive "backwards" (Archer): the sheet's FRONT is the gun end, the guide's front-thickest rule then
  needs care.
- Open-top turrets with a hole_ot_ring no-hit marker (Achilles): the guide does not say whether that counts as a ring
  volume; counted here as "no gap".

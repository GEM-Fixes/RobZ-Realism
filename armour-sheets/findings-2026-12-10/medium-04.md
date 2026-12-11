# Armour sheet findings: medium-04

List: medium-04 (E:\arsenal-tmp\wave27\R\lists\medium-04.txt)
Sheets looked at: 34 of 34 (all opened with the Read tool; none failed)
Date: 2026-12-10
Reviewer: review subagent, wave 27 (read only; no thickness looked up anywhere)

Kinds used below: H = hole or overlap, M = missing part, V = value feels off, S = model shape, O = other.
Sure = sure / likely / unsure. Severity = big / small / question. "Source" says what the judgement rests on:
"sheet" = the sheet itself, "sister" = the same face on a sister vehicle in this list.

Identical sheets: a pixel diff showed these sheets match except for the def path text, so one block covers them:
pz3n = pz3n_42 = pz3n_ss; pz3f = pz3f_ger2; pz4g = pz4g_ger2; pz4h = pz4h_ger2 = pz4h_vet; pz4j = pz4j_vet;
pz5g = pz5g_ace = pz5g_ger2 = pz5g_veteran; stug3g = stug3g_ace = stug3g_vet. Each was still opened and looked at.

## Summary

| Unit         | Turret gap   | Findings | Worst finding                                                       |
|--------------|--------------|---------:|---------------------------------------------------------------------|
| pz3_m_ss     | no gap       |        2 | hull rear reads 50, same as the front                               |
| pz3e         | no gap       |        4 | mantled (20) covers almost the whole 30 turret front                |
| pz3f         | no gap       |        3 | mantled (20) covers the turret front; 0.1 strip on the deck         |
| pz3f_ger2    | no gap       |        3 | as pz3f                                                             |
| pz3j         | no gap       |        2 | hull rear reads 50, same as the front                               |
| pz3n         | no gap       |        3 | hull rear reads 50, same as the front                               |
| pz3n_42      | no gap       |        3 | as pz3n                                                             |
| pz3n_ss      | no gap       |        3 | as pz3n                                                             |
| pz4d         | no gap       |        2 | thin strip above the track reads 30 (front figure) on the side      |
| pz4e         | no gap       |        3 | engine box reads 30 top and bottom, 10 on the sides (turned?)       |
| pz4f         | no gap       |        2 | model carries the long gun (an F2) under the name F                 |
| pz4g         | no gap       |        3 | inturret (2 mm) pokes out through the turret roof edge              |
| pz4g_42      | no gap       |        3 | as pz4g                                                             |
| pz4g_ger2    | no gap       |        3 | as pz4g                                                             |
| pz4h         | no gap       |        4 | turret skirt box spans the turret front: 5 mm met first             |
| pz4h_ger2    | no gap       |        4 | as pz4h                                                             |
| pz4h_vet     | no gap       |        4 | as pz4h                                                             |
| pz4j         | no gap       |        5 | no cupola volume (pz4h has one)                                     |
| pz4j_vet     | no gap       |        5 | as pz4j                                                             |
| pz5a         | no gap       |        3 | no cupola volume (pz5g has one)                                     |
| pz5d         | no gap       |        3 | no cupola volume (pz5g has one)                                     |
| pz5g         | no gap       |        2 | belly 25 against 30 on pz5a / pz5d                                  |
| pz5g_ace     | no gap       |        2 | as pz5g                                                             |
| pz5g_ger2    | no gap       |        2 | as pz5g                                                             |
| pz5g_veteran | no gap       |        2 | as pz5g                                                             |
| sdkfz138_1   | no turret    |        5 | whole fighting compartment roof reads 0.1 from above                |
| sig33b       | no turret    |        3 | mantlet (30) plate covers a large part of the 80 casemate front     |
| stug3e       | no turret    |        3 | 0.1 strips on outer plates in rear, top and bottom views            |
| stug3f       | no turret    |        3 | gun_breech 0 (known)                                                |
| stug3f_8     | no turret    |        4 | gun_breech 0 (known)                                                |
| stug3g       | no turret    |        3 | hull rear reads 50, above the 30 sides                              |
| stug3g_ace   | no turret    |        3 | as stug3g                                                           |
| stug3g_vet   | no turret    |        3 | as stug3g                                                           |
| stug4g       | no turret    |        6 | whole front reads 30, no thicker than sides and rear                |

Turret gap counts: ring volume 0, uncovered gap 0, raised with no ring 0, no gap 25, no turret 9.
Every turreted sheet shows the turret sitting flush on the hull roof in the side and front views (checked with
enlarged crops on pz3n, pz3_m_ss, pz4g, pz4h, pz4j, pz5a and pz5g). None has a turret ring volume, and none needs
one from what the sheets show.

Findings by kind (counted per sheet, 108 in all): V 54, H 19, S 19, M 11, O 5.

## Findings per unit

### pz3_m_ss (no gap)

| Sheet    | Volume           | Face        | Seen     | Expected     | Source       | Sure   | Severity | Note    |
|----------|------------------|-------------|----------|--------------|--------------|--------|----------|---------|
| pz3_m_ss | body1, body2     | REAR, hull  | 50 mm    | well below   | sister pz3e/f| likely | big      | V       |
|          |                  |             |          | front (~20?) | rear 20      |        |          |         |
| pz3_m_ss | shieldl#/shieldr#| BOTTOM      | r1-6/l1-7| equal counts | sheet        | unsure | question | S naming|

- 1: rear plates read the front figure (TOP view also shows body1 50 at the rear edge). Same on pz3j and pz3n.
  Game check: shoot the hull rear at close range with a gun that just fails on 50 and passes 20-30.
- 2: right skirts 6, left 7 in the BOTTOM view. Game check: count skirt plates that break off on each side.

### pz3e (no gap)

| Sheet | Volume           | Face          | Seen        | Expected       | Source     | Sure   | Severity | Note |
|-------|------------------|---------------|-------------|----------------|------------|--------|----------|------|
| pz3e  | mantled          | FRONT, turret | 20 mm, wide | small, round   | sheet      | likely | small    | H    |
| pz3e  | gun_rot          | FRONT/LEFT    | 7 mm box    | inside mantlet | sheet      | likely | small    | H    |
|       |                  |               | ahead       |                |            |        |          |      |
| pz3e  | engine (i)       | front/top/rear| 10/17/21    | as pz3f 30/20/ | sister pz3f| unsure | question | V    |
|       |                  |               |             | 30             |            |        |          |      |
| pz3e  | trackleft/right  | LEFT/RIGHT    | full-height | track only     | sheet      | unsure | question | S9   |
|       |                  |               | boxes       |                |            |        |          |      |

- 1: the mantlet plate covers nearly the whole 30 mm turret front, so most frontal turret hits meet 20 first.
  Game check: frontal shots at the turret cheek beside the gun; see which volume the hit log names.
- 2: the gun_rot box sticks out ahead of the mantlet, so a shot at the gun meets 7 mm first.
- 3: both draw the engine from the same armor.inc:59 area, yet the figures differ. Ask why before any change.
- 4: track boxes reach up to the hull deck and hide the hull side; side hits meet 20 mm track first.
- Legend lists a 0.1 body# face that is not seen in any view (a hidden face; needs the .json).

### pz3f, pz3f_ger2 (no gap; sheets identical)

| Sheet     | Volume          | Face          | Seen        | Expected      | Source | Sure   | Severity | Note |
|-----------|-----------------|---------------|-------------|---------------|--------|--------|----------|------|
| pz3f      | body2           | TOP, front    | 0.1 mm strip| hull figure   | sheet  | unsure | question | V    |
|           |                 | deck edge     |             | or edge       |        |        |          |      |
| pz3f      | mantled         | FRONT, turret | 20 mm, wide | small         | sister | likely | small    | H    |
| pz3f      | trackleft/right | LEFT/RIGHT    | full-height | track only    | sheet  | unsure | question | S9   |

- 1: a labelled 0.1 strip near the front deck edge; may be an edge seen side-on (false-alarm list), may be a
  real 0.1 face. Game check: plunging or top shots on the front deck.
- 2 and 3: as pz3e. No gun_rot volume here.

### pz3j (no gap)

| Sheet | Volume       | Face         | Seen       | Expected     | Source       | Sure   | Severity | Note |
|-------|--------------|--------------|------------|--------------|--------------|--------|----------|------|
| pz3j  | body1, body2 | REAR, hull   | 50 mm      | well below   | sister pz3e/f| likely | big      | V    |
|       | engine (i)   | rear         | 50 mm      | front        |              |        |          |      |
| pz3j  | detail6      | FRONT, nose  | 10 mm box  | small part   | sheet        | unsure | question | H    |
|       |              |              | full width |              |              |        |          |      |

- 1: rear equals front. Game check as pz3_m_ss.
- 2: a 10 mm box covers the whole lower nose, so low frontal hits meet 10 first.
  Game check: low frontal shot; check hit log for detail6.

### pz3n, pz3n_42, pz3n_ss (no gap; sheets identical)

| Sheet | Volume            | Face        | Seen        | Expected     | Source       | Sure   | Severity | Note |
|-------|-------------------|-------------|-------------|--------------|--------------|--------|----------|------|
| pz3n  | body1, body3      | REAR, hull  | 50 mm       | well below   | sister pz3e/f| likely | big      | V    |
|       | engine (i)        | rear        | 50 mm       | front        |              |        |          |      |
| pz3n  | shieldl#/shieldr# | TOP, LEFT,  | l1-8, r1-9; | one name set | sheet        | unsure | question | S    |
|       |                   | RIGHT       | shieldr9 in | per side     |              |        |          |      |
|       |                   |             | LEFT view   |              |              |        |          |      |
| pz3n  | detail6           | FRONT, nose | 10 mm box   | small part   | sheet        | unsure | question | H    |

- 2: hull and turret skirts share the shieldl/shieldr names; the RIGHT view labels turret skirts "shieldl1-7"
  and a "shieldr9" shows from the left. Counts per side do not match. Game check: break skirts on one side,
  see which side's plates go.
- Mantlet 30 against turret front 50 and armor_hull 20 (spaced plate) look intended; not reported.

### pz4d (no gap)

| Sheet | Volume | Face                  | Seen   | Expected   | Source | Sure   | Severity | Note |
|-------|--------|-----------------------|--------|------------|--------|--------|----------|------|
| pz4d  | body#  | LEFT/RIGHT, strip     | 30 mm  | side 20    | sheet  | likely | small    | V    |
|       |        | above the track       |        | or fender  |        |        |          |      |
| pz4d  | body1  | TOP (not labelled)    | 0.1 mm | roof value | sheet  | unsure | question | V    |

- 1: a long thin strip along the lower hull side carries the front figure 30 while the side is 20.
  Game check: side shot just above the track line.
- 2: a 0.1 face exists on body1 in the TOP view; same on pz4e and pz4f.

### pz4e (no gap)

| Sheet | Volume     | Face               | Seen          | Expected         | Source      | Sure   | Severity | Note |
|-------|------------|--------------------|---------------|------------------|-------------|--------|----------|------|
| pz4e  | body#      | LEFT/RIGHT strip   | 30 mm         | side 20          | sister pz4d | likely | small    | V    |
| pz4e  | engine (i) | top/bottom, sides  | 30/30, 10/10  | as pz4d: sides   | sister pz4d | likely | small    | V    |
|       |            |                    |               | 30, top 12       |             |        |          |      |
| pz4e  | body3      | BOTTOM (not lab.)  | 0.1 mm        | belly value      | sheet       | unsure | question | V    |

- 2: the engine slots look swapped or the box turned compared with pz4d. Game check: top and side hits on the
  engine bay; compare damage with pz4d.

### pz4f (no gap)

| Sheet | Volume | Face             | Seen          | Expected     | Source | Sure   | Severity | Note |
|-------|--------|------------------|---------------|--------------|--------|--------|----------|------|
| pz4f  | gun    | model            | long 7.5 cm,  | short gun    | sheet  | unsure | question | O    |
|       |        |                  | 6.3 m span    | for an F1    |        |        |          |      |
| pz4f  | body1  | TOP (not lab.)   | 0.1 mm        | roof value   | sheet  | unsure | question | V    |

- 1: name only; the unit may be an F2 on purpose. Sides 30 (pz4d/e 20) look like an intended F change.

### pz4g, pz4g_ger2, pz4g_42 (no gap; pz4g = pz4g_ger2; pz4g_42 differs only in the front)

| Sheet | Volume   | Face               | Seen         | Expected        | Source      | Sure   | Severity | Note |
|-------|----------|--------------------|--------------|-----------------|-------------|--------|----------|------|
| pz4g  | inturret | LEFT/RIGHT/TOP/    | 2 mm box     | inside turret   | sister pz4h | likely | big      | H    |
|       |          | REAR, turret roof  | outside      | (interior list) | lists it i7 |        |          |      |
| pz4g  | detail4  | LEFT, hull side    | 20 mm        | soft part, thin | sheet       | unsure | question | V    |
|       |          | and left rear      |              |                 |             |        |          |      |
| pz4g  | body3    | LEFT/RIGHT, rear   | 20 mm        | as front side   | sheet       | unsure | question | V    |
|       |          | hull side          |              | body2 30        |             |        |          |      |

- 1: inturret is not in the INTERIOR PARTS table and is labelled as an outer part; the crop shows it poking
  through the turret roof edge (part 6, S10). A shot from above or the side may meet 2 mm first.
  Game check: top and side shots at the turret roof edge; see if inturret is named first in the hit log.
- 2: stowage or exhaust boxes given 20 mm (P13).
- 3: may be right if only the front part of the side was thickened; same on pz4h.
- pz4g_42 front reads 50 against 80 on pz4g: reads as an intended early-G variant; not counted.

### pz4h, pz4h_ger2, pz4h_vet (no gap; sheets identical)

| Sheet | Volume            | Face           | Seen       | Expected     | Source | Sure   | Severity | Note  |
|-------|-------------------|----------------|------------|--------------|--------|--------|----------|-------|
| pz4h  | shieldl#/shieldr# | LEFT/RIGHT     | l1-6, r1-5 | same counts  | sheet  | sure   | question | S kn. |
| pz4h  | turret skirt      | FRONT, turret  | 5 mm box   | open in      | sheet  | likely | small    | H     |
|       | (5 mm)            |                | across the | front        |        |        |          |       |
|       |                   |                | turret face|              |        |        |          |       |
| pz4h  | body3             | rear hull side | 20 mm      | 30 as body2  | sheet  | unsure | question | V     |
| pz4h  | detail4           | hull side      | 20 mm      | thin         | sheet  | unsure | question | V     |

- 1: known first find (6 left, 5 right).
- 2: the turret skirt volume reaches across the turret front around the mantlet, so a frontal turret shot meets
  5 mm first. Game check: frontal turret shot; see if a turret skirt is hit before the turret.
- inturret is listed as interior (i7) here, which is right.

### pz4j, pz4j_vet (no gap; sheets identical)

| Sheet | Volume            | Face          | Seen         | Expected        | Source      | Sure   | Severity | Note |
|-------|-------------------|---------------|--------------|-----------------|-------------|--------|----------|------|
| pz4j  | cupola            | turret top    | no volume    | cupola, as pz4h | sister pz4h | likely | small    | M    |
| pz4j  | zip1 (turret bin) | turret rear   | no volume    | as pz4h         | sister pz4h | unsure | question | M    |
| pz4j  | inbody, inventory,| interior      | 6 interior   | 13 as pz4h      | sister pz4h | unsure | question | M    |
|       | inturret          |               | parts only   |                 |             |        |          |      |
| pz4j  | shieldl#/shieldr# | LEFT/RIGHT    | l1-6, r1-5   | same counts     | sheet       | likely | question | S    |
| pz4j  | turret skirt      | FRONT, turret | 5 mm across  | open in front   | sister pz4h | likely | small    | H    |

- 1: a shot at the cupola passes to the roof or misses. Game check: shoot the cupola from the side.
- 3: fewer interior parts means no ammunition (inventory) hit inside. Game check: hull side shots; any ammo fire?

### pz5a (no gap)

| Sheet | Volume | Face           | Seen          | Expected         | Source      | Sure   | Severity | Note |
|-------|--------|----------------|---------------|------------------|-------------|--------|----------|------|
| pz5a  | cupola | turret top     | no volume     | cupola, as pz5g  | sister pz5g | likely | small    | M    |
| pz5a  | engine | FRONT, bottom  | 17 mm face    | hidden by body3  | sheet       | unsure | question | H    |
|       |        | edge           | under body3 60|                  |             |        |          |      |
| pz5a  | engine | exterior vol.  | outer engine  | interior engine, | sister pz5g | unsure | question | O    |
|       |        |                | deck 17       | as pz5g          |             |        |          |      |

- 2: the "engine 17 mm" leader points at the strip under the lower front plate; a low frontal shot may meet
  17 mm. Game check: very low frontal shot at the nose.
- 3: two engine conventions in one family (old review saw the same).

### pz5d (no gap)

| Sheet | Volume | Face             | Seen        | Expected       | Source      | Sure   | Severity | Note |
|-------|--------|------------------|-------------|----------------|-------------|--------|----------|------|
| pz5d  | cupola | turret top       | no volume   | as pz5g        | sister pz5g | likely | small    | M    |
| pz5d  | body1  | BOTTOM edge; TOP | 0.1 mm      | hull value or  | sheet       | unsure | question | V    |
|       |        | (not labelled)   |             | edge           |             |        |          |      |
| pz5d  | engine | FRONT, bottom    | 16 mm face  | hidden         | sister pz5a | unsure | question | H    |

### pz5g, pz5g_ace, pz5g_ger2, pz5g_veteran (no gap; sheets identical)

| Sheet | Volume         | Face        | Seen  | Expected          | Source        | Sure   | Severity | Note |
|-------|----------------|-------------|-------|-------------------|---------------|--------|----------|------|
| pz5g  | body1          | BOTTOM      | 25 mm | not below D/A 30  | sister pz5a/d | unsure | question | V    |
| pz5g  | turret1/2      | TOP, roof   | 30 mm | near 16-17        | sister pz5a/d | unsure | question | V    |

- Later model with a thinner belly and a much thicker turret roof than A and D; may both be right.
  Game check: none needed unless the owner doubts it.
- hole_man (no hit) and highlights_mto (0) are as intended.

### sdkfz138_1 (no turret)

| Sheet      | Volume | Face           | Seen         | Expected        | Source | Sure   | Severity | Note |
|------------|--------|----------------|--------------|-----------------|--------|--------|----------|------|
| sdkfz138_1 | body6  | TOP, whole     | 0.1 mm       | open top: no    | sheet  | unsure | question | V    |
|            |        | compartment    |              | roof volume?    |        |        |          |      |
| sdkfz138_1 | body6  | REAR, top edge | 0.1 mm       | rear plate      | sheet  | unsure | question | V    |
| sdkfz138_1 | body1  | FRONT, hull    | 10 mm        | not below the   | sheet  | likely | small    | V    |
|            |        |                |              | 15 mm sides     |        |        |          |      |
| sdkfz138_1 | ram    | all views      | box far      | about the       | sheet  | unsure | question | O    |
|            |        |                | beyond hull  | vehicle size    |        |        |          |      |
| sdkfz138_1 | body3  | LEFT 6, RIGHT  | 6 / 15 mm    | left = right    | sheet  | unsure | question | V    |
|            |        | 15             |              |                 |        |        |          |      |

- 1: the open fighting compartment is closed by a 0.1 roof face. If wanted (open top), fine; if not, top hits
  go straight to the crew. Game check: mortar or air hit into the compartment.
- 3: hull front reads thinner than the hull side.
- 4: ram reads no hit, so shots are not affected; only the old review's oversized-ram note.

### sig33b (no turret)

| Sheet  | Volume          | Face          | Seen         | Expected       | Source | Sure   | Severity | Note |
|--------|-----------------|---------------|--------------|----------------|--------|--------|----------|------|
| sig33b | mantlet         | FRONT         | 30 mm plate, | gun mount only | sheet  | likely | small    | H    |
|        |                 |               | wide, offset |                |        |        |          |      |
| sig33b | body2           | BOTTOM, sides | 0.1 strips   | casemate value | sheet  | unsure | question | V    |
| sig33b | trackleft/right | LEFT/RIGHT    | full-height  | track only     | sheet  | unsure | question | S9   |

- 1: the mantlet box covers about a third of the 80 mm casemate front, so those hits meet 30 first.
  Game check: frontal shot at the casemate front beside the gun.
- 2: the underside of the casemate overhang reads 0.1. Shots from below are rare.
- gun_breech 48 (area gun) and the outer engine (deck 12) look intended.

### stug3e (no turret)

| Sheet  | Volume          | Face             | Seen        | Expected     | Source | Sure   | Severity | Note    |
|--------|-----------------|------------------|-------------|--------------|--------|--------|----------|---------|
| stug3e | body1, body3,   | REAR top, TOP    | 0.1 mm      | plate value  | sheet  | unsure | question | V known |
|        | body4           | edge, BOTTOM     | strips      | or edge      |        |        |          |         |
| stug3e | trackleft/right | LEFT/RIGHT       | full-height | track only   | sheet  | unsure | question | S9      |
| stug3e | ram             | all views        | box beyond  | vehicle size | sheet  | unsure | question | O       |
|        |                 |                  | the hull    |              |        |        |          |         |

- 1: known first find. Strips sit on edges in REAR, TOP and BOTTOM views.

### stug3f (no turret)

| Sheet  | Volume          | Face       | Seen         | Expected      | Source        | Sure   | Severity | Note    |
|--------|-----------------|------------|--------------|---------------|---------------|--------|----------|---------|
| stug3f | gun_breech      | interior   | 0 mm         | gun figure    | first-finds   | sure   | big      | V known |
| stug3f | crew, inventory | interior   | none         | as stug3e     | sister stug3e | likely | small    | M       |
| stug3f | trackleft/right | LEFT/RIGHT | full-height  | track only    | sheet         | unsure | question | S9      |

- 2: only 6 interior parts (engine plus 0 mm drives); no crew or ammunition box to hit.
  Game check: penetrate the casemate side; see if crew are hurt or ammunition burns.

### stug3f_8 (no turret)

| Sheet    | Volume          | Face       | Seen        | Expected    | Source        | Sure   | Severity | Note    |
|----------|-----------------|------------|-------------|-------------|---------------|--------|----------|---------|
| stug3f_8 | gun_breech      | interior   | 0 mm        | gun figure  | first-finds   | sure   | big      | V known |
| stug3f_8 | crew, inventory | interior   | none        | as stug3e   | sister stug3e | likely | small    | M       |
| stug3f_8 | trackleft/right | LEFT/RIGHT | full-height | track only  | sheet         | unsure | question | S9      |
| stug3f_8 | body4,5,6       | FRONT      | 30 plates   | 30 on 50    | sister stug3f | unsure | question | O       |
|          |                 |            | over the 50 | stacks      |               |        |          |         |

- 4: add-on 30 mm plates sit in front of the 50 mm base plates (the F/8 layout). Game check: does a frontal
  shot have to beat 30 and then 50, or only the first volume?

### stug3g, stug3g_ace, stug3g_vet (no turret; sheets identical)

| Sheet  | Volume          | Face          | Seen          | Expected      | Source | Sure   | Severity | Note |
|--------|-----------------|---------------|---------------|---------------|--------|--------|----------|------|
| stug3g | body1, body4    | REAR, hull    | 50 mm         | not above the | sheet  | likely | big      | V    |
|        |                 |               |               | 30 sides      |        |        |          |      |
| stug3g | shieldr3,       | LEFT view     | right skirts  | seen from the | sheet  | unsure | question | S    |
|        | shieldr4        |               | labelled      | right only    |        |        |          |      |
| stug3g | body7, body8    | BOTTOM strips | 19 mm         | belly 15 or   | sheet  | unsure | question | V    |
|        |                 |               |               | plate value   |        |        |          |      |

- 1: same pattern as the Pz III family (pz3j, pz3n, pz3_m_ss): hull rear 50. The casemate rear is 30.
  Game check: rear shot at the lower hull with a gun that just passes 30.
- 2: may be right skirt plates placed or seen on the left side (mirror error) or just visible past the hull top.
  Game check: hit the left skirts; see which names break.
- Skirts 5 on both sides as the guide says; cupola 30 and mgun_shield 6 present.

### stug4g (no turret)

| Sheet  | Volume        | Face          | Seen         | Expected     | Source        | Sure   | Severity | Note    |
|--------|---------------|---------------|--------------|--------------|---------------|--------|----------|---------|
| stug4g | body2,4,5,6,7 | FRONT         | 30 mm all    | well above   | sister stug3g | likely | big      | V       |
|        |               |               | over         | 30 sides     | front 80      |        |          |         |
| stug4g | gunrot        | FRONT, gun    | 7 mm box     | gun mount    | sister stug3f | likely | small    | V       |
|        |               | mount         | over mantlet | figure       | gunrot 47     |        |          |         |
| stug4g | engine        | TOP, deck     | 30 mm        | near roof 10 | sheet         | likely | small    | V       |
| stug4g | body2, body7  | TOP, BOTTOM,  | 0.1 strips   | plate or     | sheet         | unsure | question | V       |
|        |               | REAR          |              | edge         |               |        |          |         |
| stug4g | gun_breech    | interior      | 0 mm         | gun figure   | first-finds   | sure   | big      | V known |
| stug4g | cupola, MG    | outside;      | none; only   | as stug3g    | sister stug3g | likely | small    | M       |
|        | shield, crew, | interior      | 0 mm drives  |              |               |        |          |         |
|        | inventory     |               |              |              |               |        |          |         |

- 1: front, sides and rear all read 30 apart from the 50 mantlet; the sister StuG III G reads 80 in front.
  Game check: frontal shot with a gun that passes 30 but not 80.
- 2: the gun mount box sits over most of the mantlet face, so a frontal shot at the gun meets 7 mm first.
- 3: like m3grant in first-finds: the engine deck reads a side/front figure, not the roof figure.
- 6: no cupola, no MG shield, no crew or ammunition boxes inside.

## Patterns across units

- Pz III hull rear reads the front figure 50: pz3j, pz3n family, pz3_m_ss, and the StuG III G family (rear 50
  over 30 sides). The early pz3e/pz3f rear reads 20. Looks like one copied value on the later hulls.
- Full-height track boxes hide the hull side on the older, cruder models: pz3e, pz3f, sig33b, stug3e, stug3f,
  stug3f_8. Side shots meet the 20 mm track first everywhere along the side.
- 0.1 faces on outer plates, mostly as edge strips: pz3f, pz4d/e/f (body1 or body3, not labelled), pz5d,
  sdkfz138_1, sig33b, stug3e, stug4g. Each needs the .json to tell a real 0.1 face from an edge.
- Missing cupola volume where a sister has one: pz4j (pz4h has it), pz5a and pz5d (pz5g has it), stug4g
  (stug3g has it). The early models' files (pz3e.mdl, pz4d.mdl) hold no cupola at all.
- Missing interior crew and inventory boxes on stug3f, stug3f_8, stug4g and (partly) pz4j.
- gun_breech 0 on stug3f, stug3f_8, stug4g (known).
- Two engine conventions: outer engine volume (pz5a, pz5d, sig33b, stug4g) and interior engine (pz5g, Pz III,
  Pz IV, StuG III). Within the Panther family both are used.
- Turret-front skirt boxes (pz4h, pz4j): the 5 mm turret skirt volume spans the turret front.
- Oversized ram boxes (no hit) on sdkfz138_1, stug3e, stug4g: harmless for shots.

## Not covered by the guide

- Stacked add-on plates (stug3f_8 30 on 50): the guide does not say whether the engine sums two volumes in a
  row or stops at the first. Worth one in-game test that decides it for every vehicle with add-on armour.
- inturret listed as an outer part on pz4g but as interior on pz4h: the sheet tool's interior list seems to
  follow the def, so a part can be interior on one sister and exterior on the other with the same model shape.
- Skirt naming on Pz III N/M: hull and turret skirts share the shieldl/shieldr names, which makes the left and
  right counts hard to read from the sheet.

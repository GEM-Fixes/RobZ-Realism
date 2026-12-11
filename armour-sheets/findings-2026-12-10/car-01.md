# Armour sheet review: car-01

- List: E:\arsenal-tmp\wave27\R\lists\car-01.txt
- Sheets looked at: 28 of 28 (all opened)
- Date: 2026-12-10
- Reviewer: wave27 subagent, review only, nothing changed. No thickness looked up; values judged from the sheets.

Severity: big = likely wrong by a lot, small = likely wrong by a little, question = may be right.
Sure: sure / likely / unsure.

## Summary

| Unit             | Turret gap                         | Findings | Worst finding                                     |
|------------------|------------------------------------|----------|---------------------------------------------------|
| 3ro              | no gap (gun_stand joins gun to bed)| 3        | no interior parts at all; engine is an outer box  |
| as423            | no gap (pedestal touches body4)    | 2        | gun 24 mm on a 2 cm gun                           |
| bedford          | no turret                          | 1        | inbody face seen from outside (top)               |
| bedford_art      | no turret                          | 1        | same as bedford                                   |
| bedford_eng      | no turret                          | 3        | inventory 1 mm box forms the right side of the bed|
| bedford_inf      | no turret                          | 1        | same as bedford                                   |
| blitz3_6         | no turret                          | 2        | inbody 2 mm seen from outside                     |
| blitz3_6_ger2    | no turret                          | 2        | same as blitz3_6                                  |
| blitz3_6art      | no turret                          | 2        | same as blitz3_6                                  |
| blitz3_6art_ger2 | no turret                          | 2        | same as blitz3_6                                  |
| blitz3_6eng      | no turret                          | 1        | inbody 2 mm seen from outside                     |
| blitz3_6eng_ger2 | no turret                          | 3        | every value differs from blitz3_6eng; inventory 8 |
| blitz3_6f        | no turret                          | 1        | inbody 2 mm seen from outside                     |
| blitz3_6inf      | no turret                          | 2        | same as blitz3_6                                  |
| blitz3_6m        | no turret                          | 4        | engine 6 mm outer box, body 4, wheels 2           |
| bm13             | no gap (launcher on a mount)       | 3        | inventory box seen from every side                |
| bm8-48           | no gap (launcher on a mount)       | 2        | gun_rot 10 mm, thickest part of a soft truck      |
| botond           | no turret                          | 1        | canvas named shieldr1, reads 1 mm                 |
| botond2          | no turret                          | 1        | same as botond                                    |
| dodge            | no turret                          | 3        | engine 6 mm outer box, body 4; dodgewc55 is 1.5/2 |
| dodgewc55        | no gap (shield plate on the body)  | 3        | inbody seen from outside; no fuel or inventory    |
| fiat35           | no turret                          | 3        | no engine volume at all                           |
| fiat35_ai        | no turret                          | 3        | same as fiat35                                    |
| fiat35_art       | no turret                          | 3        | same as fiat35                                    |
| fiat35_bomb      | no turret                          | 3        | same as fiat35                                    |
| fiat35_eng       | no turret                          | 3        | same as fiat35 (inventory 1 mm here)              |
| fiat35_inf       | no turret                          | 3        | same as fiat35                                    |
| fiat626          | no turret                          | 1        | no fuel or inventory volume (question)            |

Turret gap counts: ring volume 0, uncovered gap 0, raised with no ring 0, no gap 5, no turret 23.
None of these 28 is a tank-style turret; the five "no gap" units carry a gun or launcher on a mount.

## Findings per unit

Each finding: where | volume | what is wrong | sure | severity | what to check in the game.

### 3ro (90/53 gun on a truck bed)

1. Whole truck | (none) | No INTERIOR table: no fuel, no inventory; engine is an outer 1.5 mm box at the front
   of the cab, so a shot meets it before any cab plate. | sure | small | Shoot the cab front with a rifle or MG
   and watch whether the engine takes damage at once.
2. Gun mount | turret 10, gun_shield 8 | The turret block behind the shield reads thicker than the shield in
   front of it. Feels backwards. | likely | question | Compare a hit on the shield face with one on the turret.
3. Gun mount | gunrot 7, gun_stand 7, gun 40 | Plate-like figures on the stand and rotation parts of a truck
   mount; gun 40 mm is the thickest value on the vehicle. | unsure | question | See if small arms stop at the
   stand from the side.

### as423

1. Gun | gun 24 mm | 24 mm on a 2 cm gun barrel feels high; other 2 cm barrels in the set read 7-10 mm.
   | likely | small | Fire light AT at the barrel and see whether it survives.
2. Legend | crew | "named in this def, not in the model: crew". A def name with no shape cannot be hit.
   | sure | question | Check whether crew hits behave like other trucks.

### bedford, bedford_art, bedford_inf (identical)

1. Cab front, top view | inbody 2 mm | inbody is labelled as an outer face near the windscreen in TOP, and is
   not in the INTERIOR table. An inside box seen from outside (guide part 6, S10). | likely | small
   | Drop a mortar round or grenade near the windscreen and see what is hit first.

### bedford_eng (own model)

1. Bed, right side | inventory 1 mm | A large solid inventory box forms the right side of the bed: seen in
   RIGHT SIDE, FRONT, REAR, TOP and BOTTOM, and not in the INTERIOR table (S10). | sure | big | Shoot the right
   side of the bed; an inventory hit from outside means the box is exposed.
2. Bed, left vs right | bodyback / inventory | The left side shows bodyback, the right side shows inventory.
   Left and right do not match. | sure | small | Same shot on both sides; compare what is hit.
3. Inventory value, top | inventory 1, inbody | inventory 1 mm where sister bedfords read 0.2; inbody seen in
   TOP. A no-hit "hole" box sits over the rear upper bed (likely by design). | likely | question | Compare
   with bedford in game.

### blitz3_6, blitz3_6_ger2, blitz3_6art, blitz3_6art_ger2, blitz3_6inf (identical)

1. Bed | shield | The canvas shield is switched off in the model (already in first-finds). | sure | question
   | Shoot through the canvas; see whether anything is met.
2. Sides and floor | inbody 2 mm | inbody shows from outside ("not labelled" in LEFT and RIGHT, labelled in
   BOTTOM), not in the INTERIOR table (S10). | likely | small | Side shot at the bed: inbody hit first?

### blitz3_6eng

1. Sides | inbody 2 mm | inbody labelled as an outer face in LEFT and RIGHT (S10). | likely | small | As above.
   (window1-5 at 0.1, inventory interior at 1 mm, pivot_* and vol01 at 0 all look as intended.)

### blitz3_6f (own model)

1. Sides | inbody 2 mm | inbody labelled as an outer face in LEFT and RIGHT (S10). | likely | small | As above.

### blitz3_6eng_ger2

1. Whole truck | wheels 2, cabin 1.5, body 4, engine 6 | Same model as blitz3_6eng, but every value differs:
   blitz3_6eng reads wheels 0.5, cabin 2, body 2, engine 1.5. The engine area comes from
   resource/properties/car.ext:193 instead of the unit's own def. Looks like the def lost its truck values
   and fell back to the class defaults. Def file time 2026-12-05 19:17, newer than its sisters.
   | sure (that it differs) | big | Fire the same rifle at both trucks; ger2 should not shrug off rounds that
   go through blitz3_6eng.
2. Interior | inventory 8 mm (own def :90) | Inventory reads 8 mm, thicker than any outer plate on the truck.
   Feels like a typing slip or a stray value. | likely | big | Shoot into the box body and see if the
   inventory survives hits that the body does not stop.
3. Sides | inbody | Seen from outside as on blitz3_6eng (S10). | likely | small | As above.

### blitz3_6m (Maultier)

1. Front | engine 6 mm | Engine is an outer, tilted box at the front reading 6 mm; on most trucks here it is an
   inside part at 1.5. | likely | big | Rifle at the front grille: does the engine resist?
2. Whole truck | body 4, wheels 2, cabin 1.5 | Same "default" set as blitz3_6eng_ger2 and dodge; other Blitz
   trucks read 2 / 0.5 / 2. | likely | small | Compare with blitz3_6 under rifle fire.
3. Bed | inventory 0.2 | Inventory drawn solid from outside (S10); no INTERIOR table apart from
   pivot_front_vol01. | likely | small | Side shot at the bed.
4. Rear running gear | wheel# | Half-track rear drawn as wheel cylinders, no track volume. | unsure | question
   | Check whether a track hit can be scored on the rear.

### bm13

1. Launcher | gun 2 mm | The rail set is one large solid wedge over the whole bed, far larger than the rails
   (S9 crude shape). | likely | question | Shots passing over the bed: does the launcher take them all?
2. Bed | inventory 0.2 | Inventory drawn solid, seen in every view (S10). | sure | small | Side shot at the bed.
3. Body | body 2.5, cabin 2.5 | Against 2 mm on the other trucks in this list. | unsure | question | None needed.

### bm8-48

1. Launcher mount | gun_rot 10 mm | Thickest value on the vehicle, on a soft truck. | likely | small | Rifle at
   the mount: does it stop rounds the cab does not?
2. Whole truck | (none) | No fuel and no inventory volumes; engine an outer 1.5 mm box. gun2 is a separate
   rail tier floating above gun. | likely | question | Check whether the truck can lose fuel or burn.

### botond, botond2 (identical)

1. Bed canvas | shieldr1 1 mm | Canvas named like a side skirt with only the right side numbered (S11, left-over
   name) and 1 mm where the bedford canvas is 0.5. | unsure | question | None needed; name only.

### dodge

1. Front | engine 6 mm | Engine an outer box at 6 mm; dodgewc55 (same family) has it inside at 1.5. | likely
   | big | Rifle at the hood.
2. Whole truck | body 4, wheels 2, shield 0.3 | Same "default" set as blitz3_6m; dodgewc55 reads body 2,
   wheels 0.5. | likely | small | Compare both under rifle fire.
3. Whole truck | (none) | Only 8 volumes: no cabin, fuel, inventory or interior parts; the open cab area has no
   volume (may be fine on an open car). | likely | question | Can a crewman in the cab be hit through it?

### dodgewc55

1. Sides, top | inbody 2 mm | inbody labelled as an outer face in LEFT, RIGHT and TOP (S10). | likely | small
   | Side shot at the bed.
2. Whole truck | (none) | No fuel and no inventory volume. | likely | question | Can it burn or lose fuel?
3. Gun | gun 19, turret 6.4 | The barrel shows on both sides of the shield; which way the gun points is not clear.
   | unsure | question | Look at the gun in game; check the shield is in front of the gunner.

### fiat35, fiat35_ai, fiat35_art, fiat35_bomb, fiat35_eng, fiat35_inf (same model)

1. Whole truck | engine | No engine volume at all: not in the legend, no INTERIOR table. The engine cannot be
   hit. | likely | big | Shoot the hood repeatedly; the engine should never break.
2. Cab sides | inventory 0.2 (1 on _eng) | Inventory drawn solid as thin strips at the cab sides (FRONT) and
   labelled in LEFT, RIGHT and BOTTOM (S10). | likely | small | Side shot at the cab.
3. Canvas | tarp 1, shield01 1 | Canvas at 1 mm, against 0.5 on bedford and 0.3 on fiat626. | unsure | question
   | None needed. (fiat35 def time 2026-12-05 18:28, the others 2026-12-04.)

### fiat626

1. Whole truck | (none) | No fuel and no inventory volume. Values otherwise match the truck norm. | unsure
   | question | Can it burn or lose fuel?

## Patterns across units

- Inside boxes seen from outside (S10): inventory or inbody drawn solid on bedford family, bedford_eng (worst),
  all blitz3_6 sheets, blitz3_6m, bm13, dodgewc55 and the fiat35 family. Likely one export habit across trucks.
- A "class default" value set (body 4, engine 6 as an outer box, wheels 2, cabin 1.5) on blitz3_6eng_ger2,
  blitz3_6m and dodge, while their sisters read 2 / 1.5 inside / 0.5 / 2. Looks like lost overrides.
- Missing inside parts: fiat35 family has no engine; 3ro, bm8-48, dodge, dodgewc55, fiat626 have no fuel and/or
  inventory.
- Canvas values vary with no clear reason: 0.3 (fiat626, dodge), 0.5 (bedford), 1 (fiat35, botond).
- Gun mounts on trucks read 7-10 mm (3ro gunrot/gun_stand/turret, bm8-48 gun_rot): plate figures on soft parts.
- _eng variants carry inventory at 1 mm against 0.2 on the others (8 on blitz3_6eng_ger2).
- Two defs are newer than their sisters (blitz3_6eng_ger2 and fiat35, 2026-12-05); the first one differs in
  every value.

## Not covered by the guide

- Turret gap check does not fit trucks with gun or rocket mounts; written as "no gap" with the mount named.
- The guide has no norm for a launcher rail set (bm13, bm8-48), so their size and values are only questions.
- No rule says whether an open car (dodge) needs a cabin volume to protect seated crew.

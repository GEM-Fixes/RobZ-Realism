# Armour sheet review guide, part 6: model shape errors

For the person who checks the sheets in `armour-sheets/current/` by eye. Parts 1 to 4 are about the numbers.
This part is about the SHAPE and PLACE of the parts: a part in the wrong spot, turned the wrong way, too big,
missing, doubled, left over from a donor model, or a gap a shell can pass through. Ignore the numbers here.
Written 2026-12-10 from 27 sheets looked at by eye, plus a scan of the part boxes of 272 sheets.

## 1. What the sheet draws, and what it does not

| Drawn                                                    | Not drawn                                             |
|----------------------------------------------------------|-------------------------------------------------------|
| The hit volumes only: boxes, cylinders, spheres, meshes  | The visible model (what the player sees)              |
| Filled faces; only the nearest face shows in each view   | Ground, wheels touching ground, textures              |
| Dark outlines where one volume or plate meets another    | Animation: turret turn, gun lift, doors, tracks moving|
| The rest pose: turret and gun as the model file sits     | Hatches open, crew heads, stowage that is mesh only   |
| Grey hatch: 0 mm or "no hit" parts, only where no plate  | A grey part that lies behind an armoured part         |
| is in front or behind                                    |                                                       |
| Dashed blue box with i# tag: an inside part no view shows| The exact shape of an inside part (box outline only)  |
| Notes: "named in this def, not in the model", "switched  | Faces hidden in all six views (only in the .json)     |
| off in the model"                                        |                                                       |

Each view is scaled to fit its own cell. Read the scale bar (1 m, 0.5 m, 0.25 m) before you judge a size.
One part far from the rest makes the whole vehicle small in that view; that is itself a hint.
View captions say "tank" on every sheet, also on guns and planes. Picture left in FRONT is the vehicle RIGHT.

## 2. Patterns

Sure = how sure you can be from the picture alone. high = the picture is enough. medium = check the def or the
model. low = it may well be on purpose.

### S1. Turned or mirrored

- Looks like: the gun points to the rear in LEFT, RIGHT and TOP while the hull front points the other way;
  shields sit behind the gun; parts named left are on the right.
- Best view: TOP, then LEFT SIDE. Check the "front points left / right" caption.
- In game: the armour faces the wrong way; front shots hit the thin back of a shield; the gun may still fire
  forward because the animation turns it, so the player may never notice.
- Confirm: open the model in the model viewer; read which way the gun bone points at rest.
- Sure: high that it points backward, medium on whether it matters.
- Seen: `cannon/flak38` (four guns and shields point rear, shield_left sits on the right),
  `cannon/flak38_wheeled` (shield_left and shield_right swapped), `btr/np_m15a1` (gun points rear).

### S2. Wrong place

- Looks like: a part off the middle line when it should be central; a launcher over one track; a gun in front
  of nothing; a turret box away from its gun.
- Best view: TOP and FRONT for side-to-side; LEFT for fore and aft.
- In game: the hit zone is where the box is, not where the mesh is. Shells hit air or miss the real part.
- Confirm: compare with the visible model in the viewer or in game; a hit test in the game shows it.
- Sure: medium.
- Seen: `btr/sdkfz301wanze` (launcher box over the left track), `btr/ha-to` (turret box mid-hull, mortar and
  its breech at the rear, breech sticks out behind the rear plate).

### S3. Floating or loose parts

- Looks like: a part with a clear gap to everything else; a box hanging above the deck.
- Best view: LEFT and RIGHT SIDE.
- In game: a free target in the air; an inside part becomes an outside part.
- Confirm: the dashed or solid box should sit inside the hull outline in all views.
- Sure: high when it is clearly in the air.
- Seen: `cannon/karlthor` (inventory box about 0.4 m above the rear deck, seen in LEFT and RIGHT),
  the np_t48 family (front roller about 0.3 m ahead of the hull, no bumper; question).

### S4. Gaps

- Looks like: white paper (not grey) between plates inside the vehicle outline; a hull with no floor or no
  roof; a skirt row with a missing plate.
- Best view: gaps across the hull show in FRONT and REAR; gaps along the side in LEFT and RIGHT; open roofs
  and missing floors in TOP and BOTTOM.
- In game: a shell can pass to the inside parts without meeting a plate.
- Confirm: zoom in; a gap under one pixel cannot be seen (section 5).
- Sure: medium. Open tops are often right (part 2, P11).
- Seen: `marine/lcvp` (no floor under the troop well; BOTTOM shows only grey place and ballast parts).

### S5. Overlaps and doubles

- Looks like: two labels on the same plate; one box drawn with two names; a label list with the same name
  twice.
- Best view: any; the label shows it.
- In game: the shell meets the first one; the second is dead weight or, worse, the thicker one hides a thin
  one meant to be on top.
- Confirm: the .json lists both volumes with the same bounding box.
- Sure: medium.
- Seen: the scan found the same box under several names on `btr/sdkfz301wanze` and gun carrier sheets
  (gun_breech = turret_drive = transmission), and body = highlights_mto on ho-ha and mk2daimler sheets.

### S6. Missing parts

- Looks like: no gun volume; no shield on a gun that had one; a tank with no tracks; a note "named in this
  def, not in the model".
- Best view: the notes block first, then TOP.
- In game: the part cannot be hit; a gun with no barrel volume never loses its barrel.
- Confirm: the notes block is enough for "not in the model". For a part never named, read the def.
- Sure: high for the notes block, medium otherwise.
- Seen: `cannon/2cm_flakvierling38` (only gun_rot boxes, no barrels), `cannon/np_ml20` (no shield),
  `airborne/ju-52` (engine named, not in the model).

### S7. Left and right not mirrored

- Looks like: a part on one side only; a different count of plates; both wheels on one side.
- Best view: FRONT against REAR; LEFT SIDE against RIGHT SIDE; TOP for the plan.
- In game: one side is weaker or stronger; a part on one side cannot be hit from the other.
- Confirm: count the labels on each side; read the def names.
- Sure: high for counts, medium for "should it match" (stowage can be one-sided).
- Seen: `cannon/type41_mountaingun` (FRONT shows one wheel just off centre; both wheels sit on one side and
  wheelright is on the left), `cannon/pz_turret` (side plates point-mirrored, not mirrored),
  `tank_medium/pz4h` (6 skirts left, 5 right), `btr/m3a1scout` (2 shields left, 1 right).

### S8. Wrong size or scale

- Looks like: a gun barrel thicker than the hull is high; a part twice its real size; the header span far
  from the book length and width.
- Best view: the header span line, then LEFT SIDE with the scale bar.
- In game: too big = too easy to hit; too small = shells miss it.
- Confirm: span against book figures; compare variants of the same hull.
- Sure: medium.

### S9. Crude shape

- Looks like: a whole turret as one big box; tracks as full-height boxes over the hull side; a stern as one
  block.
- Best view: TOP and LEFT.
- In game: no slope bonus; shells hit plates where the real vehicle had air.
- Confirm: compare with a better-made sheet of a similar vehicle.
- Sure: high that it is crude, low that it matters. Write it as a question.
- Seen: `btr/np_m15a1` (turret one box over the whole rear), `marine/lcvp` (body_rear one block),
  `tank_light/tacam_t60` (track boxes over the hull side).

### S10. Inside parts outside the hull

- Looks like: a crew, inventory, inbody, inturret or gun_breech box drawn solid in a view, not dashed.
- Best view: whichever view shows it; it is listed as a normal plate, not in the INTERIOR PARTS table.
- In game: the inside part is hit before any plate; a 1 mm box on the outside lets a shell kill the crew.
- Confirm: the name is missing from the INTERIOR PARTS table.
- Sure: high.
- Seen: `tank_heavy/su152` (crew box), `cannon/karlthor` (inventory), `btr/sdkfz301wanze` (gun_breech).

### S11. Donor left-overs

- Looks like: a part whose name belongs to another vehicle, a shield or skirt name on a car with no
  shields, numbering that skips (shieldl3 alone), a name typo like wheellleft3.
- Best view: the labels and the legend.
- In game: an extra plate where the real vehicle has none.
- Confirm: read the def and the model part list.
- Sure: low to medium.
- Seen: `btr/sdkfz301wanze` (shieldl3 alone against shieldr1 to 3), `btr/ba11` (wheellleft3).

## 3. The 20-second shape pass

Do this before you read any number. Follow the six views in order.

| Step | View       | Look for                                                                     |
|------|------------|------------------------------------------------------------------------------|
| 1    | header     | span close to the book size; notes block: "not in the model", "switched off" |
| 2    | FRONT      | outline matches the real vehicle front; centred; both tracks or wheels there |
| 3    | LEFT SIDE  | gun points to the front; nothing in the air; no solid crew or inventory box  |
| 4    | TOP        | plan shape right; turret on the middle line; shields ahead of the gun        |
| 5    | REAR       | same outline as FRONT, mirrored; nothing sticks out behind                   |
| 6    | RIGHT SIDE | same parts as LEFT SIDE, same count, same place                              |
| 7    | BOTTOM     | a floor is there; no part hangs far below the running gear                   |

## 4. Tick list

| Tick | Check                                                                            |
|------|----------------------------------------------------------------------------------|
| 1    | Gun points the same way as the hull front                                        |
| 2    | Shields and mantlet are in front of the gun, not behind                          |
| 3    | Turret sits on the middle line (unless the real vehicle had it off centre)       |
| 4    | Parts named left are on the vehicle left (TOP: left side up)                     |
| 5    | Same count of wheels, skirts, shields left and right                             |
| 6    | No part floats clear of the rest                                                 |
| 7    | No crew, inventory or breech box drawn solid                                     |
| 8    | No "named in this def, not in the model" line, or it is explained                |
| 9    | Gun, barrel and shield volumes exist where the real thing had them               |
| 10   | Floor and roof exist where the real vehicle had them                             |
| 11   | No white gap inside the hull outline in FRONT, REAR, LEFT or RIGHT               |
| 12   | No two labels with the same name, no odd numbering or typos in names             |
| 13   | Header span close to the book length, width and height                           |
| 14   | Detail fits the vehicle: not one box for a sloped turret                         |

## 5. Faults a sheet cannot show

- Whether the hit volumes match the visible model. The mesh is not drawn. Check in the model viewer or game.
- Anything that moves: turret turn, gun lift, a gun that clips the hull when turned.
- Gaps smaller than one pixel, and gaps only seen from a slant (the views are straight-on).
- A 0 mm part behind an armoured part: it is not drawn at all (see section 6).
- Faces hidden in all six views: only the .json has them.
- Which part a shell meets first at an angle; the sheet shows straight shots only.

## 6. Looks like a shape fault, but is not

| What you see                                       | Why it is fine (or a different fault)                        |
|----------------------------------------------------|--------------------------------------------------------------|
| Big grey trapezoid ahead or behind (ram)           | The ram volume, no hit; every vehicle has one                |
| A trailer behind a gun, with a gap and a tilt      | The limber parked behind (`cannon/2cm_flak38`)               |
| Gun at the rear of a bed truck or halftrack        | Rear-mounted guns are often modelled in travel position      |
|                                                    | (`btr/sdkfz7_2`): check a photo before writing it            |
| Turret missing in TOP                              | A 0 mm turret is hidden behind an armoured floor or roof     |
|                                                    | (np_t48_en, np_t48_us): a 0 mm fault, not a missing part     |
| Gun stand 2 m below the turret                     | A fixed emplacement post (`cannon/pz_turret`)                |
| Wheels away from the body on a plane               | Gear in the model pose (`airborne/il-2`)                     |
| Stowage on one side only                           | Often real (`btr/sdkfz222`); write a question                |
| Different scale bars in two views                  | Each view fits its own cell                                  |
| Dashed blue box crossing a plate                   | An inside part drawn as its outline; it is still inside      |
| Shield switched off in the notes                   | A model switch; check if the real vehicle had it (blitz3_6)  |

## 7. Writing a shape finding

Use the template from part 4 as it is. There is no number, so the columns change meaning:

| Column   | For a shape finding                                                              |
|----------|----------------------------------------------------------------------------------|
| Sheet    | as usual                                                                         |
| Volume   | the part name from the label; "-" when the part is missing                       |
| Face     | the view that shows it best, for example "TOP"                                   |
| Seen     | a few words: "gun points rear", "box 0.4 m above deck", "no floor"               |
| Expected | the shape you expect: "gun forward", "inside hull", "floor 6 mm"                 |
| Source   | photo, drawing or book; "other sheet: <name>" when a variant shows it right      |
| Sure     | as section 2 says for that pattern                                               |
| Severity | big if a shell meets a wrong part or misses a real one; else small or question   |
| Note     | start with "shape", then the pattern number: "shape S1"                          |

Example rows (not checked; copy the form only):

| Sheet           | Volume    | Face | Seen               | Expected     | Source | Sure   | Severity | Note     |
|-----------------|-----------|------|--------------------|--------------|--------|--------|----------|----------|
| cannon/flak38   | gun1-4    | TOP  | guns point rear    | guns forward | photo  | high   | question | shape S1 |
| cannon/karlthor | inventory | LEFT | box above the deck | inside hull  | -      | high   | big      | shape S3 |

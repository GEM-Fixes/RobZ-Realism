# Review guide, part 2: tanks and self-propelled guns

What to look for, by eye, on the sheets of `current/tank_light`, `current/tank_medium` and `current/tank_heavy`
(301 sheets: tanks, tank destroyers, assault guns and open-topped guns). Written 2026-12-10 from the sheets
drawn 2026-12-09. Each pattern below says what it looks like, why it is likely a fault, how to confirm it and a
sheet where the right state can be seen. Figures in mm are the ones printed on the named sheets.

## 1. Reading a tank sheet in one minute

| Part of the sheet  | What it tells you                                                                         |
|--------------------|-------------------------------------------------------------------------------------------|
| Header             | unit, def file, model file, span of all armoured volumes (long x wide x high, gun incl.)  |
| Six views          | FRONT, LEFT SIDE, TOP / REAR, RIGHT SIDE, BOTTOM. Each says which way the tank points     |
| Label              | volume name + the mm that face reads in the game, e.g. `body1 80 mm`                      |
| Colour             | rank of the mm on this sheet only, blue thin to red thick. Same colour on two sheets is   |
|                    | not the same mm: always read the number                                                   |
| Grey hatch         | reads 0 mm or not hit by shells (ram, hole_man, highlights_mto). Normal                   |
| Dashed blue `i#`   | interior part: a box a shell meets only after an outer plate. Listed at the bottom        |
| "not labelled"     | plates too small for a label in that view. Their mm is in the legend list                 |

Two rules that save time:

- Judge by the views, not by slot names. On mesh hulls the modder may use a slot name for another plate.
  Example: `tank_heavy/kv1.png` paints both hull sides with the "left" value (90) and uses the "right" value
  (54.9) for the upper front plate, which shows as `body1 54.9 mm` in the FRONT view. Nothing is wrong there.
- Only faces you can see count. A volume may carry 0.1 on a face that sits under another plate (kv1 body1 roof
  under `body3 30 mm`). A shell meets the outer plate first, so a hidden thin face is not a fault.

The sheets show what the game reads, not what the tool thinks. If a face looks wrong on the sheet, it is wrong in
the game too (the fault is in the def, the class macro or the model), not in the drawing.

## 2. Fault patterns

### P1. Left and right not equal

- Looks like: the same volume has another mm in LEFT SIDE than in RIGHT SIDE, or a skirt row has more plates on
  one side.
- Why a fault: WW2 hulls and turrets were built the same on both sides, apart from rare cases (hull MG side,
  sponson guns).
- Confirm: read the side plates of body, turret and casemate in both side views. Also check the TOP view, where
  both sides show at once. Count the skirt plates (`shieldl1-6` against `shieldr1-5`).
- Right state: `tank_medium/pz4h.png` (body1 30, body2 30, turret 30 on both sides), `tank_heavy/pz6e.png`
  (82 on both sides).

### P2. Front thinner than side or rear

- Looks like: the hull front label in the FRONT view is lower than the hull label in a side view or in REAR.
- Why a fault: almost every WW2 design put the thickest plate at the front.
- Confirm: compare the largest hull and turret face in FRONT with the same volume in LEFT SIDE and REAR.
- Right state: `tank_medium/pz4h.png` front 80, side 30, rear 20; `tank_medium/jagdpanther.png` front 80 and 50,
  side 50 and 40, rear 40.

### P3. Roof or floor as thick as the front

- Looks like: a broad area in TOP or BOTTOM with a hull-front figure.
- Why a fault: roofs and floors were 10 to 40 mm even on heavy tanks.
- Confirm: look at the size of the patch. A thin strip at the edge of the TOP view is often the top edge of a
  thick front plate and reads its thickness on purpose (`tank_heavy/elefant.png`, body5 and body6 100 as thin
  strips). A whole deck or roof with a front figure is a fault.
- Right state: `tank_heavy/is2.png` roof body3 30, `tank_heavy/pz6e.png` roof 25 to 40, floor 25.

### P4. A visible 0.1 mm face that is not the mantlet plate or an open top

- Looks like: a dark blue patch labelled `0.1 mm` in a view.
- Why a fault: 0.1 is the "nothing there" value. A shell goes through it as if it were air.
- Known 0.1 parts that are right:
  - `plate_mantlet` 0.1 on all sides, listed in the INTERIOR PARTS table (`tank_medium/mk4.png` i3,
    `tank_medium/m3grant.png` i1). The gun and turret behind it carry the armour. Not every tank has one; a
    volume named just `mantlet` carries a real figure (pz4h 50, pz6e 129.3).
  - `inventory` boxes, 0.1 inside the hull.
  - The open top of an open-topped vehicle (see P11).
- Confirm: find the volume name, then look at the same spot in the opposite view. A 0.1 face on the outer skin of
  a closed hull is a fault.
- Seen while writing: `tank_heavy/su152.png`, a body1 strip reads 0.1 in FRONT and REAR, and body4 and mantlet
  read 0.1 in TOP.

### P5. One figure on all six faces of a big hull volume

- Looks like: a hull or casemate volume shows the same mm in every view, front, sides, rear, roof and floor.
- Why a fault: no hull was built like that. The roof then gets the front figure, or the front gets the roof figure.
- Fine for small cast parts: mantlets (`pz4h` mantlet 50, `pz6e` mantlet 129.3), the cast nose of a Sherman
  (`tank_medium/m4a1.png` body3 and body4 96.4), cupolas, gun mounts.
- Confirm: check the volume's size in the views. Big box with one figure = report.

### P6. Turret or hull front far from the known figure

- Looks like: the main front plate differs a lot from the rough figures in section 5.
- Confirm: read turret front and hull front in FRONT; compare with section 5 and the RobZ notes. Some cast or
  converted parts read a little under the book figure (IS-2 glacis 117.4 for 120, Sherman M4A3 turret front 69.2
  for 76). Check `notes/robz-armour-split-outlines.md` before reporting a gap under about 15 %. Report a larger gap,
  or a figure that is plainly another part's value.
- Right state: `tank_heavy/pz6e.png` hull front 102, turret front 100, side 82; `tank_medium/m4a3e2_jumbo.png`
  glacis 101.6, nose 139.7, turret 152.4, mantlet 178.

### P7. Variants of one hull that should differ and do not, or should match and do not

- Looks like: two marks of one tank with the same plates where history changed them, or two copies of one unit
  (`_ss`, `_ger2`, `_vet`, `_guard`, `_ace`) with different plates.
- Confirm: open the sheets side by side and read the hull front, side, rear and turret front.
- Right state: the Panzer IV line, hull front `pz4d` 30, `pz4e` 50, `pz4f` 50, `pz4g` / `pz4h` / `pz4j` 80;
  turret front 30 on D and E, 50 from F on. `jagdpanther`, `jagdpanther_ss` and `jagdpanther_vet` match.
- Worth a look: the Sherman lower nose reads 44.1 on `m4a4`, `m4a2` and `m4a3_75`, 96.4 on `m4a1` and 103.5 on
  `m4sherman` and `m4a3e8`. Early hulls had a three-piece nose, late hulls a thick one-piece cast nose; check each
  mark against its hull. T-34: `t34_41` and `t34_42m` turret 45, `t34_42` turret 46.2.

### P8. Missing volumes

- Looks like: no turret label, no `trackleft` / `trackright`, or fewer than five damage boxes.
- Why a fault: every tank in RobZ has five interior boxes: internal_components, turret_drive, vertical_drive,
  gun_breech, transmission. Without them the multiplayer damage system has nothing to hit.
- Confirm: read the INTERIOR PARTS table at the bottom. Four of the boxes read 0 on all sides by design.
  gun_breech normally reads the gun figure (pz4h 25, stug3g 33, jagdpanther 39).
- State on 2026-12-09: all 301 tank sheets list all five boxes. gun_breech reads 0 on 13 of them (elefant,
  elefant_ger2, ho-ri, l35lf, su76, su76_guard, grant_m3, grant_m3r, m3grant, stug3f, stug3f_8, stug4g,
  stug4g_vet). Check with the owner whether that is meant.

### P9. A volume far outside the hull, or an inside box poking out

- Looks like: a label or plate standing in empty space, a header span much longer or wider than the real vehicle
  with its gun, or a crew, inventory or engine box seen from outside.
- Confirm: the header span (is2 9.7 m long with the gun is fine). Interior boxes should be dashed `i#`; if a crew
  box shows as a solid plate in a view, it is outside the skin.
- Seen while writing: `tank_heavy/su152.png`, `crew 1 mm` shows in FRONT and RIGHT SIDE.

### P10. Mesh hull faces painted with the wrong side

- Looks like: one triangle or strip inside a flat plate in another colour and mm than the rest of that plate.
- Why: on mesh volumes each face reads the side of the first face of its flat group. A wrongly marked face in the
  model gives the plate a wrong value in the game.
- Confirm: name the view, volume and mm. Compare with the same plate in the opposite view.
- Seen while writing: `tank_medium/m3grant.png`, the engine deck in TOP reads `engine 40 mm` (the engine's front
  value) while the engine's top value is 25 and the hull roof is 12.7.

### P11. Open-topped vehicle with a roof figure

- Looks like: a Marder, Wespe, Hummel, M10 or M36 whose fighting compartment shows 10 mm or more from above.
- Right state: `tank_light/wespe.png` body6 0.1 from above; `tank_medium/m10wolverine.png` and
  `tank_medium/m36.png` turret 0.1 from above; `tank_light/marder_3m.png` 0.1 on the open compartment.

### P12. Side skirts

- Looks like: thin `shieldl#` / `shieldr#` / `zip#` plates beside the hull and turret, 4 to 8 mm.
- Faults: a skirt with a hull figure (30 or more), skirts on one side only, a different count left and right.
- Right state: `tank_medium/stug3g.png` 5 mm on both sides. Worth a look: `tank_medium/pz4h.png` has
  `shieldl1-6` on the left and `shieldr1-5` on the right.

### P13. Thick plates on soft parts

- Looks like: a stowage box, fuel drum, exhaust, tool, mudguard or engine deck with a hull-plate figure.
- Why a fault: those parts were thin sheet. RobZ treats thick plates on soft parts as non-historical.
- Not faults: the gun barrel carries a barrel-wall figure on purpose (pz4h gun 33, pz6e 39, is2 54); tracks
  carry 15 to 30.

### P14. Data problem notes printed on the sheet

- Looks like: a red PROBLEMS list at the bottom, or a name in "named in this def, not in the model".
- State on 2026-12-09: no tank sheet carries a PROBLEMS list (only two car sheets do) and the line reads "none"
  on the sheets read. Any new entry is worth a report.

## 3. Looks odd, but is fine

- Many labels per volume: one volume reads several mm, one per side. Normal.
- Grey hatch on ram, hole_man, highlights_mto: these boxes are not hit by shells.
- 2 mm inbody / interior boxes and 0.1 inventory in the INTERIOR PARTS table.
- Colours that differ between sheets for the same mm (colour is rank, not value).
- Single-player difficulty factors in the red line: the views are multiplayer values.

## 4. Tick list for one tank sheet

| #  | Check                                                                                         |
|----|-----------------------------------------------------------------------------------------------|
| 1  | Header: unit, def and model belong together (same folder or a known shared model)             |
| 2  | Span in the header fits the real vehicle with its gun                                         |
| 3  | Hull front in FRONT is the thickest hull figure                                               |
| 4  | Turret or casemate front fits section 5 within about 15 %                                     |
| 5  | LEFT SIDE and RIGHT SIDE show the same mm on matching plates                                  |
| 6  | REAR is not thicker than the front                                                            |
| 7  | Roof (TOP) and floor (BOTTOM) are thin over broad areas                                       |
| 8  | No visible 0.1 patch except plate_mantlet and open tops                                       |
| 9  | No big hull box with one figure on all six faces                                              |
| 10 | No single triangle in another colour inside a flat plate                                      |
| 11 | Tracks, turret (or casemate), gun and mantlet are all drawn                                   |
| 12 | INTERIOR PARTS lists the five boxes; gun_breech carries a figure                              |
| 13 | No crew or interior box drawn solid outside the hull                                          |
| 14 | Skirts thin and the same on both sides; open top reads 0.1                                    |
| 15 | No PROBLEMS list; sister variants compared for P7                                             |

## 5. Rough historical figures (mm, rough, for P6)

Plate thickness, not angle-adjusted. Rough book values; sources differ by a few mm and by production batch.

| Tank                  | Hull front    | Hull side   | Hull rear | Turret front     |
|-----------------------|---------------|-------------|-----------|------------------|
| Panzer IV H           | 80            | 30          | 20        | 50               |
| Tiger I               | 100           | 80 / 60     | 80        | 100 + mantlet    |
| Panther A             | 80 / 60       | 40          | 40        | 100              |
| Tiger II              | 150 / 100     | 80          | 80        | 180              |
| StuG III G            | 80            | 30          | 50        | 50 mantlet       |
| T-34/76 (1941-42)     | 45            | 40 / 45     | 40        | 45 to 52         |
| IS-2                  | 120 / 100     | 90          | 60        | 100              |
| M4 Sherman (75 mm)    | 51 / 63.5     | 38          | 38        | 76 + mantlet 89  |
| Churchill VII         | 152           | 95          | 51        | 152              |
| M4A3E2 Jumbo          | 102           | 76          | 38        | 152, mantlet 178 |

Two figures = upper / lower plate. Sherman front 51 early hulls, 63.5 late (47 degree) hulls.

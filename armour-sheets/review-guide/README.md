# Armour sheet review guide

For a person who checks the pictures in `armour-sheets/current/` by eye, to find armour values in the mod
that are wrong. Written 2026-12-10. You need to know WW2 vehicles; you do not need to know the tool or the
game engine.

## Read in this order

| File                                 | What it gives you                                              | Lines |
|--------------------------------------|----------------------------------------------------------------|-------|
| `1-how-to-review.md`                 | How to read a sheet, the fast first pass, the slow second pass,|   199 |
|                                      | using INDEX.md, time needed, splitting the work                |       |
| `2-tanks-and-self-propelled-guns.md` | 14 fault patterns for tanks, a 15-tick list, rough book figures|   205 |
| `3-other-vehicles-and-guns.md`       | Cars, armoured cars, halftracks, guns, mounts, mortars,        |   230 |
|                                      | aircraft, boats: what is right, what is a fault, tick lists    |       |
| `4-false-alarms-and-reporting.md`    | What looks wrong but is right, what a sheet cannot show,       |   199 |
|                                      | how to write a finding down, which sources count               |       |
| `5-components-explained.md`          | What each named part on a sheet is, what happens in the game   |   259 |
|                                      | when it is pierced, where it should sit on the vehicle         |       |
| `6-model-shape-errors.md`            | Faults in shape and place, not numbers: parts misplaced, turned|   229 |
|                                      | or mirrored, gaps, overlaps, missing or left-over parts        |       |
| `findings-template.md`               | Empty table to copy, one copy per reviewer and day             |    30 |
| `first-finds.md`                     | Sheets the guide writers thought looked wrong; not confirmed   |       |

## The short version

1. Work one folder at a time. Put variants of the same hull side by side.
2. First pass, about 10 seconds a sheet: left equals right, front is the thickest, roof and floor are thin,
   no thick plate on a soft part, no red PROBLEMS list, nothing missing.
3. Shape pass, about 20 seconds a sheet, ignoring the numbers: every part sits where the real one does,
   faces the right way, has a sane size, left mirrors right, no hole a shot could pass through, nothing
   floating, nothing left over from another vehicle, inside boxes stay inside (part 6).
4. Second pass, only for sheets you flagged: compare the numbers with a book figure.
5. Compare numbers, never colours. Colours rank the plates inside one sheet only.
6. Write each finding as one line in your copy of the template. If unsure, write it as a question.

If a part name means nothing to you, look it up in part 5 before judging it.

The same checks can be done on screen: open `review.html` one folder up (see `review-data/README.md`).

## Known gaps

- Each sheet says the full numbers are in a `.json` file next to the picture. Those files are not in
  `current/`. Faces hidden in all six views, and names cut short with `..`, cannot be read from the picture.
  Ask the maintainer for a re-run with `--json` for the sheets you need.
- The sheets were checked against the engine source, not yet against shots in the game.
- Values are for multiplayer. Each sheet prints the single-player factors.

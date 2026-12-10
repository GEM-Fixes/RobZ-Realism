# Armour sheet review guide, part 1: how to review

How to go through the 682 armour sheets in `current/` by eye and find errors, without reading every number.
Written for a person who knows WW2 vehicles but not the drawing tool or the game engine.

| Part | File or topic                | What it covers                                     |
|------|------------------------------|----------------------------------------------------|
| 1    | `1-how-to-review.md`         | This file: reading a sheet, order of work, passes  |
| 2    | tanks and self-propelled guns | What is wrong on a tank or SPG sheet              |
| 3    | other vehicles and guns      | Cars, halftracks, guns, tripods, mortars, planes   |
| 4    | false alarms and reporting   | What looks wrong but is not, how to report         |

## 1. What a sheet is

- One PNG per vehicle def of RobZ Realism 1.31.0, drawn 2026-12-09. Folder = the kind of vehicle.
- It shows the armour the game reads from the files, for **multiplayer**. Nothing was checked in the game.
- Every face of every hit box ("volume") is filled with the colour of its thickness in mm, and labelled.
- A sheet is a picture of the data. It does not say what a shot does. Your job: spot data that looks wrong.

## 2. Reading one sheet in a minute

Work top to bottom. The layout is the same on every sheet.

| Area                 | What is there                                                                   |
|----------------------|---------------------------------------------------------------------------------|
| Title line           | Unit name, "armour as the game reads it (multiplayer)"                          |
| Header lines         | `def:` file and its time, `rendered:` time, `model:` file, size (long x wide x high) |
| Six views            | Top row FRONT, LEFT SIDE, TOP. Bottom row REAR, RIGHT SIDE, BOTTOM               |
| Legend (lower left)  | One coloured square per mm value, with the volume names that read it            |
| Grey list (lower right) | Volumes that read 0 mm or are not hit, then short notes and the rule text   |
| Red line             | "Values are for MULTIPLAYER" and the single-player difficulty factors           |
| INTERIOR PARTS table | Boxes inside the hull, tag `i1`, `i2` .. (only when the unit has them)          |
| PROBLEMS list (red)  | Files the tool could not read (only 2 sheets have it)                           |

### The views

- Each view says how it is turned, for example FRONT "picture left = tank right", TOP "front right".
- The words say "tank" on every sheet, also for guns, tripods and planes. Read it as "the unit".
- The turret points forward and nothing is animated (rest pose).
- Each view has its own scale bar: 1 m on vehicles, 0.5 / 0.25 / 0.1 m on small things such as tripods and
  mortars. Two views of one sheet can have different scales.

### Colours

- Blue = thin, red = thick, but **only within that sheet**. Colours go by rank of the values on that sheet.
  On a mortar 5 mm is dark red; on a Churchill dark red is 152 mm. Never compare colours between two sheets:
  compare the numbers.
- Grey hatch = reads 0 mm, has no armour entry, or is not hit by shells. These are drawn behind real plates,
  so they never hide one.
- Dashed blue outline with a tag `i1`, `i2` .. = interior part (engine, inventory, crew, gun_breech and the
  damage-system boxes). A shell meets it only after an outer plate. Its mm are in the INTERIOR PARTS table.
  A tag like `i4-8` means parts 4 to 8 sit in the same place.
- Magenta hatch = a side the engine cannot place. The tool found none in this data. If you see it, flag it.

### Labels

- A label box gives the volume name and the mm. The box border has the plate's colour.
- A label sits on the plate or outside with a thin leader line to a small dot on the plate.
- `no hit` = the volume is not hit by shells (ram boxes, hole boxes). Normal.
- Numbered parts with the same mm share one label, for example `shieldl1-4`.
- `#` in the legend means "numbered parts": `body#` = body1, body2 ..
- Small plates get no label. The red text after the scale bar, "not labelled: ..", names them.
- Legend and grey list are cut short with `..` when long. The legend text points to a ".json next to this
  picture" for full numbers; the JSON files are **not** in the `current/` folder (see section 9).

## 3. What you need

- An image viewer that can show two pictures side by side and zoom (sheets are 2400 pixels wide).
- `current/INDEX.md` open in a text editor or spreadsheet.
- A notes file for your flags (format: part 4).
- Basic book figures for the vehicles you check (front, side, rear, roof armour in mm).

## 4. Order of work

Do not take the sheets in name order across the whole set. Work like this:

1. **One folder at a time.** Kinds differ a lot: a tripod sheet has 3 to 6 volumes, a tank has 20 to 50.
   Staying in one folder keeps your eye tuned to one kind.
2. **Families side by side.** Inside a folder, group sheets that share a hull. The fastest way: the `def`
   column in INDEX.md. Defs in one folder are usually variants of one vehicle, for example
   `btr/m3/` holds m3, m3_rus, m3_single, np_m5, np_t48 and more. The `model:` line on a sheet tells the same
   thing: two sheets with one model file have one shape.
3. **Variants of one hull compared.** Open the base variant and one variant next to it. The shapes should
   match. The numbers should match too, unless the variant really had other armour (up-armoured, later
   production). A difference you cannot explain from history is a flag.
4. **`_single` defs with their base.** Defs ending `_single` (folder `single_only/` and some in other folders)
   should match their multiplayer twin unless there is a reason.
5. **Families across nations last.** For example all Shermans, all Panzer IV, all T-34: same plate, same mm?

## 5. First pass: about 10 seconds per sheet

Look, do not read. Tick a sheet off when nothing catches your eye; write its name down when something does.

- [ ] Title and folder fit: the unit is the kind of vehicle the folder says.
- [ ] No red PROBLEMS list under the interior parts table.
- [ ] Front view is the "hottest" (most red) of the four outer views on a tank; rear and bottom are cooler.
- [ ] Left and right side views look like mirror images in colour. One side hotter than the other is a flag.
- [ ] No big outer plate in grey hatch that should be armour (hull side, turret, front plate).
- [ ] No odd colour patch: one face in blue on a red hull, or one red face on a thin vehicle.
- [ ] Mantlet (where the unit has one) is labelled and not thinner than you expect. The gun barrel is often
      the thickest value on light vehicles and guns; that alone is not a flag.
- [ ] The shape looks like the vehicle and is complete (no missing turret, no floating box far from the hull).
- [ ] Size in the header is plausible (a tank 5 to 10 m long, a tripod under 1 m).
- [ ] Highest legend value is in the right range for this vehicle.

Ten seconds is enough because these checks use the colours and the shape, not the digits.

## 6. Second pass: flagged sheets only, 2 to 5 minutes each

1. Note what caught your eye in the first pass and which view.
2. Read the labels of the faces in question in all views where they show. The same volume can read different
   mm on different faces; that is normal (front plate thick, its top edge thin).
3. Check the legend: which volumes share that mm value. A wrong value often shows up on one odd volume.
4. Read the "not labelled" line for each view: the plate you are missing may be listed there.
5. Look at the INTERIOR PARTS table and the grey list. Is the odd thing an interior part or a 0 mm box?
   Part 4 lists the 0 mm boxes that are normal.
6. Compare with the base variant or a family member open beside it.
7. Compare with your book figure. Remember the game may use its own scale for some values; parts 2 and 3
   say what to expect for each kind.
8. Write it down (part 4) or clear the flag.

## 7. Using INDEX.md to pick outliers

INDEX.md has one row per sheet: unit, kind, def, sheet, volumes (count of hit boxes), notes.
It lets you find candidates before you open a picture.

| Look for                                          | Why                                                |
|---------------------------------------------------|----------------------------------------------------|
| A different `volumes` count inside one family     | A variant lost or gained a part                    |
| A different `0 on every face` list in one family  | A part reads 0 on one variant only                 |
| A main part in `0 on every face` (turret, body)   | An outer part with no armour at all                |
| `!` in notes                                      | A data problem that loses content (2 sheets)       |

Example from the index: np_t48 has no 0 mm part, but np_t48_en and np_t48_us list `turret` as 0 on every face.
Such a row goes straight to the second pass.

Many rows list `highlights_mto`, `internal_components`, `turret_drive`, `vertical_drive` or `transmission` as
0 on every face. These carry no armour by design; skip them. 419 of 682 sheets have some 0 mm volume.

Tip: copy the table into a spreadsheet, sort by def path, and add a column for your tick or flag.

## 8. How long it takes

Estimates for planning, not measured.

| Step                                   | Sheets      | Time each  | Total          |
|----------------------------------------|-------------|------------|----------------|
| Read this guide and parts 2 to 4       | -           | -          | about 1 hour   |
| INDEX.md outlier scan                  | 682 rows    | -          | about 1 hour   |
| First pass                             | 682         | 10 s       | about 2 hours  |
| Second pass (guess: 1 sheet in 8)      | about 85    | 2 to 5 min | 3 to 7 hours   |
| Writing up                             | -           | -          | 1 to 2 hours   |

Work in blocks of about 45 minutes. After a break, redo the last five sheets of the block before: tired eyes
miss things.

## 9. Splitting the work between people

Rules:

- Never split one family (one def folder) between two people. Comparing variants is the main check.
- Each person takes whole folders, or whole families from a big folder.
- Everyone uses the same flag format (part 4), so lists can be merged.
- Swap 10 sheets at the end: each person checks 10 of another person's ticked sheets. If they find errors,
  that block needs a second look.

Sheets per folder:

| Folder       | Sheets | Folder       | Sheets |
|--------------|-------:|--------------|-------:|
| tank_medium  |    170 | tank_light   |     65 |
| cannon       |    156 | mg_tripods   |     22 |
| btr          |     87 | mortars      |     17 |
| car          |     83 | single_only  |      9 |
| tank_heavy   |     66 | airborne, marine | 5, 2 |

A split for four people (about 170 sheets each):

| Person | Folders                                                    | Sheets |
|--------|------------------------------------------------------------|-------:|
| A      | tank_medium                                                |    170 |
| B      | tank_heavy, tank_light, airborne, marine                   |    138 |
| C      | cannon, mg_tripods, mortars                                |    195 |
| D      | btr, car, single_only                                      |    179 |

With two people: A + B and C + D. Person D also checks `single_only` against the base defs in the other folders.

Things not on the sheets: the JSON tables the legend mentions are not shipped in `current/`. Ask the maintainer
for them if you need the full numbers of a hidden face.

## 10. Checklist for one folder

- [ ] Folder and its INDEX.md rows picked; outlier rows noted
- [ ] Families listed (from the def column)
- [ ] First pass done, every sheet ticked or flagged
- [ ] Second pass done on every flagged sheet
- [ ] Variants compared with their base
- [ ] Flags written up in the part 4 format
- [ ] 10 sheets swapped with another reviewer

# Armour sheet review guide, part 4: false alarms and reporting

For: a person who checks the armour sheets in `current/` by eye.
You know WW2 vehicles. You do not need to know the drawing tool or the game engine.
This part says what looks wrong but is right, what a sheet cannot tell you,
how to decide where a fault sits, and how to write it down.
Checked against: tools/armorview (README, render.js), tools/armorsim/armordata.js and sheets drawn 2026-12-09.

## 1. Looks wrong, but is right

Read this list before you write a finding. Each item says why it is right and how to tell.

**A `plate_mantlet` part at 0.1 mm.**
On purpose (owner, 2026-12-06): a thin turret plate behind the mantlet on 16 tanks. A shell that only
pierces the mantlet hurts the gun; one that goes on reaches the turret. The mantlet keeps its real figure.
How to tell: name `plate_mantlet`, listed in the INTERIOR PARTS table, rule `own` from the def
(m3grant: `m3grant.def:19`).

**Dashed blue boxes tagged `i1`, `i2` ... inside the hull.**
Interior parts: boxes a shell meets only after an outer plate. Names and figures are in the INTERIOR PARTS
table at the bottom of the sheet. Tags like `i9-13` mean several boxes in one place.

**Interior boxes at 0 mm: `internal_components`, `turret_drive`, `vertical_drive`, `transmission`.**
They belong to the multiplayer damage system (`properties/tank_unarmed.ext` in the mod). They carry no
armour value. A hit on them starts damage rules; they are not plates.
How to tell: the table says `0 mm all sides`, rule `none` or `own` (a def that sets them to 0).

**Interior boxes at 2 mm (`inbody`, `inturret`), 1 mm (`crew`), 0.1 mm (`inventory`).**
Shared marker parts from `tank_unarmed.ext` (crew room, stowage). Not armour.
How to tell: rule `own (resource/properties/tank_unarmed.ext:...)`.

**`gun_breech` differs between tanks (is2 30 mm, stug3e 33 mm, m3grant 0 mm).**
It is a damage box, not a plate. Each def sets it, or a class value covers it.
How to tell: the table rule says `own (...def:line)` or `area gun (...)`.

**Grey parts: `highlights_mto`, `hole_man`, `hole_bay`, `ram`, `place#`, `ballast#`.**
Not hit by shells, or a marker box with no armour.
How to tell: grey hatch; label `no hit`, or named in the grey list beside the legend.

**Thin roof and floor (Tiger E 25 mm top and bottom; IS-2 floor 16.4 and 20.7 mm).**
Real tanks had thin roofs and floors. Only a figure that differs from your source is a finding.

**Gun barrel with a big figure (155gpf `gun` 53 mm, is2 `gun` 54 mm).**
Barrels carry a barrel-wall figure, not an armour plate. Check it against a barrel source, not a plate table.

**Wheels, tracks and aircraft skin at 0.5 to 30 mm.**
Soft and light parts get light figures. Thin is normal. A THICK plate on a soft part is a fault (section 3).

**Cast plates a little under the book figure (Tiger E mantlet 129.3, not 130).**
The mod turns a nominal cast figure into a rolled-plate figure with a formula (`BALANCE.md`, "Cast").
How to tell: the def often has a comment `cast: nominal N mm ...`. Compare that nominal with your source.

**Odd decimals (IS-2: 94.7, 117.4, 83.8).**
Usually the same conversion. Look the tank up in `E:\RobZ Realism\BALANCE.md` before you report.

**A round part (barrel, wheel) reads the same figure from every side.**
Cylinders and spheres always read their front value in the engine.

**A mesh face shows the figure of another side.**
Examples from the tool README: the m3grant floor reads the top 12.7; part of the is2 `body1` reads the right
94.7. A face of a mesh (`.vol`) part reads the side of the FIRST face in its flat group (plane-group rule).
The engine does this, so the game reads that figure. You cannot tell by eye. If the figure is wrong for the
tank, report it and write `plane group?` in the note. The fix is in the model, not in the def.

### Single-player factors

Every sheet shows multiplayer values (x1). The red line under the legend gives the single-player factors
(enemy / player: easy x0.75 / x1.50, normal x0.85 / x1.25, hard x0.95 / x1.10, heroic x1 / x1).
Do not multiply. Compare the printed figure with your source as it stands.

### Class values and own thickness

A part gets its figure in one of two ways:

- its own `{thickness}` in the def or the model, or
- a class value (an armour area, set by a macro such as `armor_mantlet`) that covers the part's first tag.

The class value wins on each side where it is not 0. So the def text can say 52 mm while the sheet shows 45 mm,
and the sheet is right (`BALANCE.md` has such a mantlet). The views show only the result. The INTERIOR PARTS
table names the rule for each inner box: `own (file:line)` or `area <name> (file:line)`. For outer plates the
rule is only in the JSON (section 2).

### Figures the engine reads differently from the def text

From the tool README and armordata.js. The sheet already applies all of these.

| Def text                                 | What the engine reads                                           |
|------------------------------------------|-----------------------------------------------------------------|
| `{thickness 20}` (one number)            | 20 on all six sides; a second plain number is read and dropped  |
| Class value, 1 number                    | that number on front, sides, rear and top                       |
| Class value, 2 numbers                   | front = first; sides, rear and top = second                     |
| Class value, 4 numbers                   | front, side, rear, top                                          |
| Class value, 3 numbers                   | rear = third, top = 0 (the tool lists it as a data problem)     |
| Class value "top"                        | used for the top AND the bottom                                 |
| Class value 0 on a side                  | the part's own figure on that side shows through                |
| `{## Volume ...}` or `{## bone ...}`     | switched off: never loaded, not drawn (named on the sheet)      |
| `(mod "mp")` / `(mod not "mp")` blocks   | the first is read, the second is not                            |
| Mesh face with side byte 0               | reads the front figure                                          |
| Area with `ray_cast_thickness`           | path through the part x material factor x 1000; label `ray cast`|

### Overlapping parts and hidden faces

- Each view shows the face nearest to you. A plate behind another plate is not shown. That does not mean it
  is missing.
- Parts that are not hit, or read 0 on every side, are drawn only where no armoured face is in front or behind.
- Rest pose only: turret forward, no animation.
- Six flat views. A steep slope seen edge-on is a thin strip. Very small plates get no label; their names are
  on the view's red `not labelled:` line.
- A thin strip with a strange figure (stug3e `body1` 0.1 mm at the rear top; bt7_35 `body1` 0.1 mm at the
  rear) may be the edge of a part seen side-on. Do not guess. Write it as a question.

## 2. What the sheet cannot show

| Not on the sheet                | Why                                                                         |
|---------------------------------|-----------------------------------------------------------------------------|
| Slope and angle effect          | Figures are straight-on thickness per side. The game adds the shot angle.   |
| Shell type                      | AP, APCR, HE and HEAT act differently. The sheet has no shell in it.        |
| Damage scripts                  | Fire, crew hits, gun loss after a pierce are scripts, not plates.           |
| Whether a shell reaches a box   | Inner boxes are placed from the files. No game test has shown a hit yet.    |
| Anything only a game shot shows | Sheets match the engine source. None was checked against shots in game.     |
| Every side of an outer plate    | The legend names a `.json` file next to each picture, but `current/` has    |
|                                 | none. Ask the maintainer to run armorview with `--json` for that tank.      |
| Parts from missing files        | np_sdkfz251_10 and np_sdkfz251_1w name two extension files that do not      |
|                                 | exist. Their sheets have a red PROBLEMS list and no interior parts.         |
| Wrecks, ammo boxes, spawners    | No sheet. INDEX.md lists them at its end.                                   |

## 3. Fault in the mod data or in the picture?

Go down the list. Stop at the first line that fits.

1. Red `PROBLEMS READING THE DATA` block on the sheet: the data is broken. Report the problem line as it is.
   Parts may be missing from the picture because of it.
2. The `def file time` in the header is later than the `rendered` time: the sheet is old. Ask for a redraw
   before you report figures.
3. The case is in section 1: not a fault. Stop.
4. A label points at the wrong plate, or text overlaps so you cannot read it: picture fault. Write `picture`
   in the note.
5. Magenta hatch: a side the engine cannot place. Data fault in the model (the README says there are none;
   report any you see).
6. A thick plate on a soft part (wheel, track guard, fuel tank, stowage, aircraft skin): data fault.
7. An outer plate that should be armour reads `0 mm`: data fault, unless it is a marker box from section 1.
8. The figure differs from your source: data fault. Add `plane group?` if the part is a mesh and the figure
   equals the figure of another side of the same part.
9. You are not sure: write it as a question. Questions are welcome.

## 4. How to write a finding

One line per finding, in a copy of `findings-template.md`. Someone who has not seen your screen must be able
to find the plate and fix it.

| Column   | What to write                                                                         |
|----------|---------------------------------------------------------------------------------------|
| Sheet    | Path under `current/`, for example `tank_heavy/is2.png`                               |
| Volume   | The name on the label, for example `body2`; for a group label (`shieldl1-6`) the group |
| Face     | View and place: `FRONT view, upper hull`; `BOTTOM view, rear half`                    |
| Seen     | The figure on the sheet, with mm: `117.4 mm`                                          |
| Expected | The figure you think is right, with mm; `?` if you do not know                        |
| Source   | Book or manual with page or table; `-` for a question                                 |
| Sure     | `high` (source clear, same model), `medium` (close variant), `low`                    |
| Severity | `big`, `small` or `question` (below)                                                  |
| Note     | Short: `plane group?`, `picture`, `cast nominal?`, `variant differs?`                 |

### Severity

| Class      | Use when                                                                              |
|------------|---------------------------------------------------------------------------------------|
| `big`      | Wrong by a lot: off by about a quarter or more; a thick plate on a soft part;          |
|            | 0 mm where real armour was; a missing part                                            |
| `small`    | Off by less than that; rounding; a small plate few shells reach                       |
| `question` | You are not sure it is wrong, or the sheet cannot show it (section 2)                 |

Rules:

- One plate per line. If the same plate is wrong on many sheets (the `_vet`, `_ace`, `_ss` copies), write one
  line and list the other sheets in the note.
- Write what you see, not the cause. Put a guess at the cause in the note, with a `?`.
- Never edit the sheets or the mod files. Your findings file is your only output.

## 5. What is a good source

Use the best kind you have. Name it so the fixer can find it again: author, title, page or table.
Say which variant it covers (Ausf., model, year, factory). Many sheets are separate variants.

| Rank | Kind                                  | Examples                                                      |
|-----:|---------------------------------------|---------------------------------------------------------------|
| 1    | Official manuals and papers of the    | US War Department TM manuals; German D-series manuals and     |
|      | time                                  | Wa Pruef data sheets; British vehicle handbooks; Soviet       |
|      |                                       | factory data                                                  |
| 2    | Standard reference books built on     | Jentz and Doyle, Panzer Tracts; Hunnicutt (US tanks);         |
|      | those papers                          | Chamberlain and Doyle, Encyclopedia of German Tanks;          |
|      |                                       | Chamberlain and Ellis, British and American Tanks of WW2;     |
|      |                                       | Zaloga (Soviet and US armour)                                 |
| 3    | Museum measurements                   | A surviving vehicle, with the museum named                    |
| 4    | Other games' data                     | Gates of Hell files; the mod already uses them, so say so     |
| 5    | Game wikis and fan sites              | Last. War Thunder wiki only when nothing else exists;         |
|      |                                       | mark Sure `low`                                               |

Check the mod's own notes before you report: `E:\RobZ Realism\BALANCE.md` and `CHANGES.md` often give the
figure the mod chose and its source. Such a figure is not a finding unless your source ranks higher.

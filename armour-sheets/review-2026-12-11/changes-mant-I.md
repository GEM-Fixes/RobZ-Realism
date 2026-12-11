# Mantlet build, group I (batch 18: T-34 family, Turan, Zrinyi, Wirbelwind), 2026-12-11

Mod: robz realism mod 1.31.0. Nothing was run in the game. Nothing committed.
Backups: E:\RobZ Realism\backups\mantlet\I\<path relative to the mod>. Scratch: E:\arsenal-tmp\wave28\MANTL\build-I\.
Shape detail per file: E:\arsenal-tmp\wave28\MANTL\build-I\shape-changes.tsv.
Sheets not drawn (owner 2026-12-11). Defs owed a sheet: build-I\sheets-owed.txt (15 defs).

## Method (reworked after the first-lot review)

- PORT: the turret .vol is cut by a prism window round the gun axis (x from the pit floor forward); a 0.6 unit
  deep 0.1 box plate_mantlet fills the pit floor exactly. Pit side walls read the turret front.
- Mantlet fixed on the turret bone (t34_3, t34_2 families): plate on the turret bone, behind the mantlet at every
  elevation.
- Mantlet on an elevating bone (t34_0, t34_1 on gun_rot; Turan on bone mantlet): the cut is kept to the area the
  mantlet covers at EVERY gun elevation (BUILD.md ADDED (1), second option); the plate stays on the turret bone.
  This passes the reviewer checker at all poses (below). See question 1 about lesson 1 of ADDED (2).
- Plate def line (every built def): `{volume "plate_mantlet" {tags "turret" "mantlet_plate"} {component "turret"}
  {thickness 0.1} {able {blast 0}}}`. No helper volume with a 0.1 face; no zero-area faces.

## Units built (PORT)

| def          | turret file            | window (y x z, units) | plate box (units)       | mantlet old -> new |
|--------------|------------------------|-----------------------|-------------------------|--------------------|
| t34_3        | t34_3/turret.vol       | 8.01 x 6.64           | 0.6 x 8.0078 x 6.6384   | 83.8 -> same       |
| t34_3_guard  | (shares t34_3)         | same                  | same                    | 83.8 -> same       |
| ot_t34_3     | (shares t34_3)         | same                  | same                    | 83.8 -> same       |
| t34_3_ger2   | t34_3_ger2/turret.vol  | 8.01 x 6.64           | 0.6 x 8.0078 x 6.6384   | 83.8 -> same       |
| t34_2        | t34_2/turret.vol       | 12.35 x 6.06          | 0.6 x 12.3456 x 6.0632  | 45 -> same         |
| t34_2_guard  | (shares t34_2)         | same                  | same                    | 45 -> same         |
| t34_2_ger    | t34_2_ger/turret.vol   | 12.35 x 6.06          | 0.6 x 12.3456 x 6.0632  | 45 -> same         |
| t34_0        | t34_0/turret.vol       | 3.0 x 1.3             | 0.6 x 3 x 1.3           | 12.2 -> 38.6       |
| t34_1        | t34_1/turret.vol       | 6.71 x 3.2            | 0.6 x 6.7096 x 3.2      | 45 -> same         |
| turan1       | turan1/turret.vol      | 3.5 x 7.03            | 0.6 x 3.5 x 7.028       | 50 -> 10.0         |
| turan1_44    | (shares turan1)        | same                  | same                    | 50 -> 10.0         |
| turan2       | turan2/turret.vol      | 3.62 x 4.11           | 0.6 x 3.6204 x 4.1134   | 50 -> 25.0         |
| turan2_vet   | (shares turan2)        | same                  | same                    | 50 -> 25.0         |
| turan3       | turan3/turret1.vol     | 4.88 x 4.95           | 0.6 x 4.8802 x 4.946    | 50 -> 33.0         |
| turan3_vet   | (shares turan3)        | same                  | same                    | 50 -> 33.0         |

turan1 / turan1_44 had an old plate_mantlet Box inside the turret volume (never met first); it is replaced by the
new box and its def line gets blast off.

## Value changes (cast check done on each)

| def                 | was  | written | basis                                                     | source           |
|---------------------|------|---------|-----------------------------------------------------------|------------------|
| t34_0               | 12.2 | 38.6    | cast: nominal 45 mm x 0.8586 (rule A1)                    | LostHistory T-34 |
| turan1, turan1_44   | 50   | 10.0    | rolled: nominal 10 mm 1:1 (box 175 mm wide)               | ithu LOOKUP 11-20 |
| turan2, turan2_vet  | 50   | 25.0    | rolled: nominal 25 mm 1:1                                 | ithu LOOKUP 11-20 |
| turan3, turan3_vet  | 50   | 33.0    | rolled: nominal 33 mm 1:1                                 | ithu LOOKUP 11-20 |


Turan: no Gates of Hell Turan model exists, so the plan column (rolled) stands. Plan said PORT for t34_2 where
the screen notes suggested C; the plan was followed.

## Ray check (independent reviewer checker, copy in build-I\review)

Full sphere, 10313 directions (about 2 deg) over the plate and pit, engine TraceHoles (hole_man / hole_bod are
in the trace). Poses: 0, min, max and 3 between. This is a superset of the targeted check of FASTER.md (front
hemisphere, 0 / min / max), so rear and side-rear are checked too.

| def group                    | limits   | poses | rays per pose | plate first | before M/T | pit open | thin |
|------------------------------|----------|-------|---------------|-------------|------------|----------|------|
| t34_3, _guard, ot_, _ger2    | -5..22   | 6     | 1650080       | 0           | 0          | 0        | 0    |
| t34_2, _guard, t34_2_ger     | -5..10   | 6     | 1650080       | 0           | 0          | 0        | 0    |
| t34_0                        | -3..10   | 6     | 1650080       | 0           | 0          | 0        | 0    |
| t34_1                        | -3..10   | 6     | 1650080       | 0           | 0          | 0        | 0    |
| turan1, turan1_44            | -15..10  | 6     | 1650080       | 0           | 0          | 0        | 0    |
| turan2, turan2_vet           | -20..10  | 6     | 1608828       | 0           | 0          | 0        | 0    |
| turan3, turan3_vet           | -20..10  | 6     | 1650080       | 0           | 0          | 0        | 0    |

Plate cells outside the mantlet silhouette: 0 at every pose. t34_0 took three tries (window 30 % -> 3.7 x 2.0 ->
3.0 x 1.3 units with a deeper cap gap); the first two left rays at gun 10 deg through the side gap under the
mantlet. Lesson 7 note: the pit back wall reads the thin turret top (T-34) or bottom (Turan) figure; no ray reaches
it without passing the plate first.

## Static checks

- defcheck (whole mod, as64): 2 findings, both flashlight LAMP_GLASS_BONE_MISSING, none in these defs.
- Def vs mdl volume text check (scr\volcheck.js): every def volume exists in the mdl except gun_breech (from the
  ext new_components block, unchanged); every plate_mantlet once in mdl and def, blast off present.
- Applied files equal the reviewed overlay except comments and the value lines.

## Not built

| def         | treatment | why                                                                        |
|-------------|-----------|----------------------------------------------------------------------------|
| ot34_2      | PORT      | turret2.vol is a base game file (no copy in the mod); listed, not copied   |
| welberwind  | NONE      | no shape change; plate inside the turret, 0 of 711597 rays exposed;        |
|             |           | def plate line got blast off (answer 3), welberwind.def:111                |

## Shared files and follow-ups

- t34_1 folder: t34-41.mdl and ot34-41.mdl also use the cut turret.vol; no live def uses them.
- x follow-up (wrecks keep the uncut turret, not edited): x\t34_0_xx, x\t34_1_xx, x\t34_2_x, x\t34_2_xx,
  x\t34_2_ger_x, x\t34_2_ger_xx, x\t34_3_x, x\t34_3_xx, x\t34_3_ger2_xx, x\turan1_x, x\turan1_xx, x\turan2_x,
  x\turan2_xx, x\turan3_x, x\turan3_xx.

## Questions and answers (coordinator, 2026-12-11)

1. t34_0, t34_1, Turan: turret-bone plate, every-elevation cut, 0 at all poses; rebuild on the elevating bone?
   Answer: no rebuild; accepted because it passes at all poses.
2. t34_0 plate is 150 x 65 mm (smaller than the 76 mm gun opening) to keep the side gap closed at gun 10 deg: accept?
   Answer: accepted.
3. welberwind plate_mantlet has no blast off; never exposed by rays. Add `{able {blast 0}}`?
   Answer: yes, def line only. Done: welberwind.def:111 with a dated owner comment; backup in backups\mantlet\I.
4. ot34_2: copy turret2.vol into the mod so it can be built, or leave it?
   Answer: leave it; listed for the owner.

## t34_0 fix (2026-12-11)

Review review-mant-I.md failed t34_0 at gun +10: hole_man (t34-76e.mdl, turret bone, x 10.92..31.57 world) spans
the turret front, the turret is {able {holed}}, so the turret front drops out behind the mantlet. Checker: fixed
dump (brace-matched holed / blast), review-I review.js, 10313 directions, plate-first / before M/T / pit open.
Only t34_0 uses t34-76e.mdl and the t34_0 .vol files (x\t34_0_xx has its own copies).

| try               | pose | plate first | before M/T | pit open | note                                    |
|-------------------|------|-------------|------------|----------|-----------------------------------------|
| build (old)       | -3   | 0           | 0          | 0        | one 0.6 x 3 x 1.3 box, bone turret      |
| build (old)       | 0    | 0           | 0          | 0        |                                         |
| build (old)       | +10  | 1289        | 23886      | 0        |                                         |
| 1: box on gun_rot | -3   | 0           | 0          | 0        | same box, same place at gun 0           |
| 1: box on gun_rot | 0    | 0           | 0          | 0        |                                         |
| 1: box on gun_rot | +10  | 244         | 36416      | 0        | side-from-below rays under the mantlet  |
| 2: 9 pieces       | -3   | 0           | 0          | 0        | pieces.js (group A) passed its targeted |
| 2: 9 pieces       | 0    | 544 (max)   | 13949      | 0        | rays; full sphere: pieces 2, 4, 6 fail  |
| 2: 9 pieces       | +10  | 3133 (max)  | 65922      | 0        | 6 of 9 pieces fail at +10               |

Try 2 per piece at 0 / -3 / +10, plate first: p1 0/0/55, p2 544/0/3133, p3 0/0/0, p4 361/0/1795, p5 0/0/0,
p6 424/0/2200, p7 0/0/0, p8 0/0/0, p9 0/0/2 (before M/T at +10: 3895..65922 per piece).
Option 2 (trim hole_man) not tried: hole_man here is the gun opening behind the whole mantlet (turret frame
x -0.09..20.55, z 4.12..11.24, below the roof), not a hatch; trimming it puts the turret front 45 behind the
mantlet outside the small window (axis total up) and changes crew hits at +10. Crew counts: not run (no hole change).

Result (order 3): restored. t34-76e.mdl and turret.vol byte-identical to backups\mantlet\I; t34_0.def = backup
plus the value row 38.6 (cast: nominal 45 mm x 0.8586, rule A1) and one dated note where the plate line was.
t34_0 now has no 0.1 plate (treatment NONE plus value row). Gun-axis sequence: mantlet 38.6, then the gun opening
(turret dropped by hole_man) as before the build. Own backups: backups\mantlet\I-fix. Staged try 2 files:
E:\arsenal-tmp\wave28\MANTL\fix-I\staged-try2. defcheck: no t34_0 finding. Sheets not drawn (owner 2026-12-11).
Open: pieces p3, p5, p7, p8 were never met first at any pose (but rays to them before M/T at +10, 3895-7182),
so a set of those only is not a pass yet; a third try is for the coordinator to decide. Not run in game.

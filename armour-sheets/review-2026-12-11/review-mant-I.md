# Mantlet build review, group I (batch 18: T-34 family, Turan), 2026-12-11

Independent alignment review of the 15 PORT defs built by group I. Read-only on the mod. Nothing was run in the
game. Nothing committed. Sheets not drawn (owner 2026-12-11: "pass on the armor sheet drawings for now").
Scratch: E:\arsenal-tmp\wave28\MANTL\review-I\ (checker copied from MANTB\review, own changes listed below).

## Verdict

| def          | 1 rays | 2 def text | 3 values | 4 hygiene | 5 restore | overall |
|--------------|--------|------------|----------|-----------|-----------|---------|
| t34_3        | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |
| t34_3_guard  | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |
| ot_t34_3     | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |
| t34_3_ger2   | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |
| t34_2        | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |
| t34_2_guard  | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |
| t34_2_ger    | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |
| t34_0        | FAIL   | PASS       | PASS     | PASS      | n/a       | FAIL    |
| t34_1        | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |
| turan1       | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |
| turan1_44    | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |
| turan2       | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |
| turan2_vet   | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |
| turan3       | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |
| turan3_vet   | PASS   | PASS       | PASS     | PASS      | n/a       | PASS    |

No unit was restored by the builder (ot34_2 was not built, welberwind is NONE), so check 5 does not apply.

## Failure: t34_0, gun at max elevation (+10 deg)

| pose   | plate rays | plate hit first | plate before mantlet and turret | cause                                  |
|--------|------------|-----------------|---------------------------------|----------------------------------------|
| -3     | 1650080    | 0               | 0                               | -                                      |
| 0      | 1650080    | 0               | 0                               | -                                      |
| +10    | 1650080    | 1289            | 23886                           | hole_man span skips the turret front   |

- Files: t34_0\t34-76e.mdl:578-583 (plate box, bone turret, 0.6 x 3 x 1.3 at 16.7547 0.272 5.498),
  t34_0\turret.vol (cut), hole_man t34-76e.mdl:594 (hole_man.vol, bone turret), turret `{able {holed}}`
  t34_0.def:65.
- World extent at gun +10: hole_man x 10.92..31.57, y -4.01..4.80, z 34.90..42.03; turret front ends at x 29.52;
  plate x 27.47..28.07, y -1.77..1.23, z 35.64..36.94. The hole box reaches past the turret front over the
  whole mantlet area. Along a ray inside the hole span the engine drops the turret entry (TraceHoles), so the
  turret front no longer screens the plate.
- Sample rays come from the front right, low (from direction about 0.22, -0.95, -0.20): under the raised
  mantlet, across the hole span, onto the plate front face. This is the side gap the brief warned about. It shows
  only when holes are counted (see the dump fault below).
- The builder's own run (and this reviewer's first run) used the faulty dump with no holed volumes: 0 at every
  pose. Not valid.

Fix orders for t34_0 (pick one, then re-run the checker with the fixed dump at -3 / 0 / +10):
1. BUILD.md ADDED (2) lesson 1: the mantlet is on gun_rot, so move plate_mantlet under bone gun_rot (same place at
   elevation 0, component turret, blast off) so that it moves with the mantlet. This also answers builder
   question 1 for this unit.
2. Or lesson 2: shrink hole_man.vol so its front stops behind the plate rear face (world x < 27.47). Do this only
   if it still covers the real hatch opening and the top-hemisphere crew hit counts are unchanged (record both).
3. If neither passes after two tries, restore t34_0 from E:\RobZ Realism\backups\mantlet\I\ (def, mdl,
   turret.vol). The value change 12.2 -> 38.6 can stay on its own (NONE treatment plus value row).

## Checker fault (REVIEW.md ADDED (4)) and re-run

The MANTB dump.js read `{able {holed}}` only on the volume line. All 9 T-34 defs have it on its own line
(turret, body2), so the first dump marked nothing holed. Re-dumped with the brace-matched block reader of
build-A\review\dump.js. The Turan defs have no holed volume: their caches are byte-equal before and after, so
their results stand.

| def group                        | holed after fix | old plate-first (0/min/max) | new plate-first (0/min/max) |
|----------------------------------|-----------------|-----------------------------|-----------------------------|
| t34_3, _guard, ot_t34_3, _ger2   | body2, turret   | 0 / 0 / 0                   | 0 / 0 / 0                   |
| t34_2, _guard, t34_2_ger         | body2, turret   | 0 / 0 / 0                   | 0 / 0 / 0                   |
| t34_0                            | body2, turret   | 0 / 0 / 0                   | 0 / 0 / 1289 (23886 b. M/T) |
| t34_1                            | body2, turret   | 0 / 0 / 0                   | 0 / 0 / 0                   |
| turan1/1_44/2/2_vet/3/3_vet      | none            | 0 / 0 / 0                   | same cache, same result     |

## Check 1: ray counts per pose (fixed dump)

Method: checker review.js, full sphere of 10313 directions (about 2 deg; a superset of the FASTER.md front
hemisphere at 5 deg), 160 surface targets on every plate_mantlet face, engine TraceHoles. Poses: gun 0, min, max
on the bone that elevates the mantlet (gun_rot for T-34; bone mantlet for Turan, checker flag --bone mantlet;
Turan III turret volume turret1). "Pit open" = rays from outside reaching a removed pit point with no hit.
Added cut-face check (pitwall.js): 400 targets on every new turret triangle of the cut, 2600 directions; rays whose
FIRST hit is a cut face are counted by the figure that face reads (thin = below the turret front figure).

| def          | poses     | rays/pose | plate first | before M/T  | pit open | cut-face first hits, figure | thin |
|--------------|-----------|-----------|-------------|-------------|----------|-----------------------------|------|
| t34_3 (x4)   | 0 -5 22   | 1650080   | 0 0 0       | 0 0 0       | 0 0 0    | about 16000 / pose, 83.8    | 0    |
| t34_2 (x3)   | 0 -5 10   | 1650080   | 0 0 0       | 0 0 0       | 0 0 0    | about 102500 / pose, 46.2   | 0    |
| t34_0        | 0 -3 10   | 1650080   | 0 0 1289    | 0 0 23886   | 0 0 0    | about 97500 / pose, 45      | 0    |
| t34_1        | 0 -3 10   | 1650080   | 0 0 0       | 0 0 0       | 0 0 0    | about 75000 / pose, 45      | 0    |
| turan1 (x2)  | 0 -15 10  | 1650080   | 0 0 0       | 0 0 0       | 0 0 0    | 181000-190000 / pose, 50    | 0    |
| turan2 (x2)  | 0 -20 10  | 1608828   | 0 0 0       | 0 0 0       | 0 0 0    | 162000-165000 / pose, 50    | 0    |
| turan3 (x2)  | 0 -20 10  | 1650080   | 0 0 0       | 0 0 0       | 0 0 0    | 141000-143000 / pose, 75    | 0    |

Plate inside the mantlet outline along the gun axis, worst margin over the three poses (mm), plate cells outside
the mantlet silhouette = 0 for every unit at every pose:

| def group  | left  | right | top   | bottom | note                                                   |
|------------|-------|-------|-------|--------|--------------------------------------------------------|
| t34_3      | 165   | 165   | 122.5 | 70     | bottom 70 at +22                                       |
| t34_2      | 180   | 157.5 | 52.5  | 142.5  | top 52.5 at +10                                        |
| t34_0      | 152.5 | 237.5 | 297.5 | 122.5  | silhouette fine; the failure is the hole path above   |
| t34_1      | 110   | 167.5 | 105   | 295    |                                                        |
| turan1     | 37.5  | 37.5  | 47.5  | 37.5   | plate 175 mm wide; 10 % inset of the 250 mm shield met |
| turan2     | 75    | 75    | 85    | 62.5   |                                                        |
| turan3     | 97.5  | 102.5 | 107.5 | 90     |                                                        |

Rear and side-rear: covered by the full sphere. No ray reached the plate first from there.

## Check 2: def text, volumes, mesh

- Every built def has exactly one plate_mantlet line: `{volume "plate_mantlet" {tags "turret" "mantlet_plate"}
  {component "turret"} {thickness 0.1} {able {blast 0}}}`. The dump reads blast 0 on plate_mantlet only.
- One `{Volume "plate_mantlet"}` Box per mdl, bone turret, lower-case. Def vs mdl volume lists: the only new name
  on either side is plate_mantlet. The other differences (turret2..5, turret_drive, gun_breech in the def;
  hole_*, in*, ram, track*, shield* in the mdl) are the same in the backup, so they were there before.
- New turret .vol files: no zero-area triangle (smallest 0.0174 sq units, t34_1), no degenerate face, no
  non-manifold edge, winding the same as the vanilla files. Open edges after the cut (t34_3 48, t34_2 24, t34_0 24,
  t34_1 32, Turan 24) mark the window rim where the pit meets the plate. Old files had 0. The ray checks above show
  no leak through them. No helper or seal volume, so there is no gap filler to check.
- Partition (26^3 grid round the plate): new turret outside old 0, plate outside old 0, new turret and plate
  overlap 0 for every unit.

## Check 3: values

| def                 | backup | live  | plan value_written | cast / basis in the comment            | result |
|---------------------|--------|-------|--------------------|----------------------------------------|--------|
| t34_0               | 12.2   | 38.6  | 38.6               | cast: nominal 45 mm x 0.8586 (rule A1) | PASS   |
| turan1, turan1_44   | 50     | 10.0  | 10.0               | rolled: nominal 10 mm 1:1              | PASS   |
| turan2, turan2_vet  | 50     | 25.0  | 25.0               | rolled: nominal 25 mm 1:1              | PASS   |
| turan3, turan3_vet  | 50     | 33.0  | 33.0               | rolled: nominal 33 mm 1:1              | PASS   |

Other figures are unchanged. The def diffs against E:\RobZ Realism\backups\mantlet\I\ hold only the value lines
above, the plate lines and their comments. turan1 / turan1_44 swap the old plate line for the blast-off line.
t34_0.def:148 moves the old trailing comment of the mantlet line into the new "Was:" note: its source,
t3476_40.ext:89, is kept.

## Check 4: hygiene

- 27 changed text files (defs, mdls): every new line ends CRLF, no LF-only line in either version, no apostrophe,
  no non-ASCII byte. Each change has a dated 2026-12-11 comment with the owner quote.
- mdl diffs hold only the plate Volume block plus comment. turan1 / turan1_44 resize the old box (5.0012 x
  1.2842 at 12.343 -> 3.5 x 7.028 at 14.1462) and add one comment line above Volume "turret".
- Only the 9 listed turret .vol files changed. No backup, .bak, undo or orig file inside the mod's tank_medium tree.
- welberwind.def:110 gets blast off on its plate (builder). It is outside this review, as briefed: not a finding.

## Shared file: t34_1\turret.vol

Searched the merged game + mod tree (def, mdl, inc, ext, set, mi, lua) for the t34_1 folder and its models.
Only t34_1.def uses t34-57.mdl (t34_1.def:249, plus sets, maps and texts by entity name). t34-41.mdl and
ot34-41.mdl reference nothing and are referenced by nothing: no live def outside the group uses the cut turret.vol.
The t34_42 mdls and the x\t34_1_x / _xx wrecks name t34-57 only in comments; the wrecks carry their own .vol copies.
PASS.

## Reviewer checker changes (scratch only)

- dump.js: OLD turret = group I backup; holed / blast read with the brace-matched block reader of build-A (fix 4).
- review.js: --bone flag for the elevating bone, TURRET env for the turret volume name (turan3: turret1).
- pitwall.js (new): first-hit check on the faces of the cut. volnames.js (new): def / mdl / vol text and mesh
  check. refs2.js (new): users of the t34_1 folder.

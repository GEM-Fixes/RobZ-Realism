# Batch 12, second pass (wave 28, tank_light), 2026-12-11

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh". Worker 12b took the six rows worker 12 left for time (changes-12.md section 2). Mantlet rows
(W1443 and any plate behind a mantlet) were not touched: a separate job has them.
Nothing was run in the game: every change is [T]. Nothing committed. Model units: 20 per metre.
Backups (of the files as worker 12 left them): E:\RobZ Realism\backups\modelfix\12b\ (paths relative to the mod).
AFTER sheets: review-2026-12-11\after\tank_light\su76.png, su76_guard.png, tacam_r2.png (overwritten by a full
new draw; su76 / su76_guard now carry worker 12 and 12b changes). JSON: E:\arsenal-tmp\wave28\FIX\12b\json\.
x files: not changed; the last column says what each needs.

## 1. Fixes made

| row   | unit         | wrong -> done (old -> new)               | cls  | source                | x-file follow-up    |
|-------|--------------|------------------------------------------|------|-----------------------|---------------------|
| W0603 | su76,        | no interior set. Three new text boxes on | M    | mesh measure:         | none: su76_xx keeps |
|       | su76_guard   | bone body in su76m.mdl, values from the  |      | body.vol x -5.4..45.6 | no utility volumes  |
|       |              | shared defaults (tank_unarmed.ext):      |      | y -20.2..20.4, z      | (wrecks drop them,  |
|       |              | inbody Box 32 x 30 x 17 at (12 3 6.5),   |      | -3.0..18.3; floor     | owner 121.1)        |
|       |              | hull left of the engine, 2 mm;           |      | body2 top -1.0; walls |                     |
|       |              | crew Box 23 x 26 x 22.8 at (-24.5 0      |      | body7/8 y -19.2/19.4  |                     |
|       |              | 10.6), open fighting compartment, 1 mm;  |      | precedent grille,     |                     |
|       |              | inventory Box 24 x 4 x 9 at (-26 -16.8   |      | marder_3m (op_in)     |                     |
|       |              | 3.7), rack low on the right wall, 0.1.   |      |                       |                     |
|       |              | Def: crew, inventory tagged op_in (both  |      |                       |                     |
|       |              | defs). none -> 2 / 1 / 0.1; sizes [I]    |      |                       |                     |
| W0612 | tacam_r2     | casemate rear wall (hull.vol left slot)  | H    | en.wikipedia.org      | tacam_r2_xx.def     |
|       |              | read the front 17. 17 -> 10 (low end of  |      | TACAM R-2: three-     | hull: add {left 10} |
|       |              | the 10-17 mm shield) [H1] [I]. Front 17, |      | sided shield, sides   |                     |
|       |              | sides 17, top / floor 0.1 kept           |      | 10-17 mm; GoH has no  |                     |
|       |              |                                          |      | TACAM; MACE not used  |                     |

Checks:
- avdiff: su76 and su76_guard (against worker 12 after JSON): only NEW rows inbody 2, crew 1, inventory 0.1 and
  VOL+ for the three (21 differences each). tacam_r2 (against P\json\data): 1 difference, hull left 17 -> 10.
- Interior flag: inbody and inventory interior; crew is seen from TOP (open roof, as wanted) and from the REAR
  through a seam (see section 4).
- defcheck (--exe as64) over the mod: no finding on su76, su76_guard, tacam_r2 (2 findings elsewhere, flashlight).
- Sheets looked at: su76 (boxes inside the hull, crew under the open roof), tacam_t60 and tacam_r2 before sheets.

## 2. Rows not fixed and why

- W0587 pz2f zip1 (scan wrong, no change): zip1.vol is the stowage bin on the TURRET REAR, not the side. Turret
  bone units: zip1 x -22.17..-10.87, y -7.42..7.42; its front faces (tris 10, 11, normal 0.92 / -0.38) lie flush on
  the sloped turret rear plate (turret.vol rear x -14.4 at z -0.2 to -10.8 at z 8.6, half width 7.1-8.8). It does
  not reach the side plates (turret half width 13.9). Name zip1 is script-tested (RULES B13): kept, 6 mm kept.
- W0613 tacam_r2, tacam_t60 track boxes (scan wrong, no change): the boxes already match the visible track mesh.
  tacam_r2 trackleft.vol z 0..21.6 u, y 0.69..1.07 m; trackl.ply z -0.15..21.4 u, y 0.72..1.05 m; the hull side
  plates body1-3 are inboard (y +-0.68 m). tacam_t60 trackleft.vol z 0..20.2 u, y 0.86..1.20 m; trackl.ply
  z 0.3..19.9 u, y 0.86..1.16 m. The track run is a full-height loop around the road wheels; no hull side is
  covered by a box that is not track. (S9 "crude shape" is a question by the guide: whether road wheels should be
  a separate, thinner layer than the track is an owner pick, see question 2.)
- W0614 tacam_t60 0.4 m slot at the gun (not done, mantlet job / question): the visible mesh has no plate in the
  slot. body.ply has nothing between z 13 and 21 u in y -6..6 (hull top 10.5 u, shield tops 21.5 u); turret.ply
  in the slot is only the low gun mount (x 2.3..5.8, z -1..3.7 u). The def calls ("armor_mantlet" t(20)) but the
  model has no mantlet volume: the 20 mm mantlet the def expects is the part that would close the slot. Passed to
  the mantlet job (no mantlet work here).
- W0596 sdkfz303 interior boxes (not done, shared file): internal_components, turret_drive, vertical_drive,
  gun_breech, transmission come from ("new_components") inside ("armor_light") (tank_unarmed.ext:940), bone
  additional_components at the origin, boxes at z 0.75-1.25 m; the Goliath body top is 0.54 m. Moving them needs a
  shared change (request below) or an untested def override [T].

## 3. Owner questions

1. W0612 tacam_r2: Wikipedia calls the shield three-sided (open back). The model has a closed, sloped rear wall.
   Rear 10 (built) or 0.1 as an open back? And sides 10 instead of 17 (front 17 kept)?
2. W0613 tacam_r2 / tacam_t60 (and every tank): track boxes are full-height running gear blocks at the track
   figure 15. Keep (mod-wide norm) or split road wheels from the track run?
3. W0614 tacam_t60: give the slot a mantlet volume at the def figure 20 (mantlet job), or keep the slot open as the
   mesh shows?
4. W0596 sdkfz303: move the new_components boxes into the body (shared change) or drop them for the Goliath
   (it has no crew, turret or gun; option b below)?

## 4. Requests for shared files and things seen

- tank_unarmed.ext new_components (W0596, also Q19): a per-unit bone position or a skip flag. Def-only option b
  [I] [T]: replace ("armor_light" turret(10 5 5 5) body(10 5 5 5)) in sdkfz303.def by its three parts without
  ("new_components") (armor_tank, components_tank, sensor; tank_unarmed.ext:931-950). Not done: changes behaviour.
- su76 (seen): the rear view shows the crew box through a thin seam between body6 (top z 1.37 m) and body5 (bottom
  z 1.38 m) of the casemate rear: a 1 cm open line in the rear wall, older than this pass. Needs a mesh tool or a
  slightly taller body6 box.
- su76 hull interior: no driver place volume existed before either; inbody covers the driver.

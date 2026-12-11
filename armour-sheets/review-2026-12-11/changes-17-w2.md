# Model fixes, batch 17, second wave (owner answers A1..A11 of 2026-12-11)

Owner answers: E:\arsenal-tmp\wave28\FIX\ANSWERS.md. Nothing was run in the game. Nothing committed.
Backups: E:\RobZ Realism\backups\modelfix\17-w2\. Before json: E:\arsenal-tmp\wave28\FIX\17-w2\before\ (drawn
after wave 1, before these edits). After sheets: armour-sheets\review-2026-12-11\after\tank_medium\<name>.png
(33 defs, overwrites the wave 1 after sheets). Units: 20 per metre. [I] = my pick. x = wreck follow-up (not done).
Scripts: E:\arsenal-tmp\wave28\FIX\17-w2\js\apply.js (all edits), spec_grille.js, spec_g2.js, spec_p5d.js.

## A1 gun_breech moved to the breech (31 defs; pz4h and stug3g were the trials, left)

Form per BREECH.md: `(define "robz_breech_box" {Box ..})` before the class macro, place line after it.
Measured with FIX\coord\breech.js (output FIX\17-w2\breech.txt). All after json: id on the elevating bone.

| Defs                                   | Bone     | Position             | Box      | Cal | Interior | Note           |
|----------------------------------------|----------|----------------------|----------|-----|----------|----------------|
| pz4e                                   | gun_rot  | -10 0.09 -1.28       | 10 7 7   | 75  | yes      | as pz4h trial  |
| pz4g, pz4g_42, pz4g_ger2               | gun_rot  | -10 0.15 -1.28       | 10 7 7   | 75  | yes      | as pz4h trial  |
| pz4h_ger2, pz4h_vet, pz4j, pz4j_vet    | gun_rot  | -10 0.14 -1.28       | 10 7 7   | 75  | yes      | = pz4h trial   |
| pz5a, pz5d, pz5g, pz5g_ger2,           | gun_rot  | -5 -0.14 0           | 10 7 7   | 75  | yes      |                |
| panther5g_hungarian, pz5g_ace,         |          |                      |          |     |          |                |
| pz5g_veteran                           |          |                      |          |     |          |                |
| sdkfz138_1 (Grille)                    | gun_rot  | -9.4 -0.03 0.01      | 10 7 7   | 150 | no [I]   | see below      |
| sig33b                                 | Gun_rot  | -9 4.66 0.22         | 18 12 12 | 150 | yes      | bone has a     |
|                                        |          |                      |          |     |          | capital G      |
| stug3e                                 | gun_rot  | 1.4 0.08 -5          | 7 7 10   | 75  | yes      | bore along z   |
| stug3f, stug3f_8                       | gun_rot  | 5 0.02 0             | 10 7 7   | 75  | yes      | [I] see below  |
| stug3g_vet, stug3g_ace                 | gun_rot  | -12.37 -0.34 0.08    | 10 7 7   | 75  | yes      | = stug3g trial |
| stug4g, stug4g_vet                     | gun_rot  | -16.12 -1.24 0.63    | 10 7 7   | 75  | yes      |                |
| stuh42, stuh42_vet                     | gun_rot  | -10.37 -0.46 -0.24   | 14 10 10 | 105 | yes      |                |
| su100, su100_guard                     | gun_rot1 | -7 0.84 1.9          | 14 10 10 | 100 | yes      |                |
| su122                                  | gun_rot  | -7 -1.24 -0.25       | 14 10 10 | 122 | yes      |                |
| su85, su85_guard                       | gun_rot  | -5 -0.35 0           | 10 7 7   | 85  | yes      |                |

- Pz IV family: breech.js gives -5; I used -10 like the pz4h trial (same turret: at the trunnion the 0.5 m box
  showed through the turret front edge) [I].
- stug3f / stug3f_8: the gun_rot bone origin sits at the rear end of the gun_rot mesh (breech and cradle,
  x 16.07..43.43), so the recipe place (box front face at the bone origin, -5) would float 0.5 m behind the
  breech. I took +5 (the rear 0.5 m of that mesh) [I]. breech.js misread stug3f8 gun.ply (centre 59); same
  bones as stug3f, so the same line.
- sdkfz138_1 Grille: the 150 mm norm box (0.9 x 0.6 x 0.6 m) stood above the walls of the open fighting compartment.
  0.7 x 0.5 x 0.5 m would still reach 2.23 m against the 2.20 m wall top. Took the next smaller size, 0.5 x 0.35 x 0.35 m
  (BREECH.md section 3), centre -9.4. It still shows in the top, left, right and rear views: the compartment is
  open-topped, and the rear and the wall gaps leave it visible, the same way the crew is. Not interior [I].
- Skip form (robz_breech_none): none needed, every def has a main gun.
- x: wreck defs/mdls in my folders do not name gun_breech (grep): nothing to copy.

## A3 gun_breech reading 0 (4 defs)

| Def                                  | Old | New | Source                                                       |
|--------------------------------------|-----|-----|--------------------------------------------------------------|
| stug3f, stug3f_8, stug4g, stug4g_vet | 0   | 33  | own `{volume "gun" {thickness 33}}` of each def (barrel wall) |

All four now read 33 on all six faces (after json). Answers W0852, W0855, W0866, W0871 (Q18).

## A6 MG barrel volumes (16 defs, 8 mdl)

The def line `{volume "mgunN" {thickness 6}}` (6 = A6 MG figure, no figure in the defs) [I]. The mdl gets a text box
on the MG bone, sized from the barrel mesh [M]. The volume name is the place name (precedent ba11 / csaba W1198,
W1090).

| Model (defs)                                     | Volume | Bone  | Box             | Position          | Mesh              |
|--------------------------------------------------|--------|-------|-----------------|-------------------|-------------------|
| pz4e.mdl (pz4e), pz4g.mdl (pz4g, _42, _ger2),    | mgun1  | mgun1 | 4.86 0.56 0.56  | 0 0 0             | mgun1.ply hull MG |
| pz4h.mdl (pz4h, _ger2, _vet), pz4j.mdl (pz4j,    | mgun2  | mgun2 | 4.86 0.56 0.56  | 0 0 0             | mgun2.ply coax    |
| _vet)                                            |        |       |                 |                   |                   |
| pz5g\pz5a.mdl, pz5g\pz5g.mdl, pz5g_veteran\      | mgun1  | gunn  | 7.85 0.96 0.97  | 6.13 -0.69 0.39   | gunn.ply barrel   |
| pz5g.mdl (pz5a, pz5g, pz5g_ger2, hungarian,      |        |       |                 |                   | part (x 2.2-10.05)|
| pz5g_ace, pz5g_veteran)                          |        |       |                 |                   |                   |
| sig33b.mdl (sig33b)                              | mgun1  | mg    | 1.03 1.01 8.93  | 0.03 -0.12 5.6    | mgmount.ply barrel|
|                                                  |        |       |                 |                   | part (z 1.13-10.06|

pz4h.def got only the mgun lines and the A8 engine line (its A1 trial lines are untouched).
Not done, and why:
- pz5d mgun1 (Panther D letterbox MG): the barrel box lay wholly inside the body1 glacis volume (interior on the
  sheet), so the barrel is not visible. Added, then taken out again (mdl restored byte for byte from backup).
- Panther coaxial (mgun2) and the StuG III G / StuH 42 / StuG IV coaxial or AA places: no separate barrel mesh (the
  fire bone sits on gun_rot / mantlet, or the AA mount mesh has no MG). The AA MG is the weapon model of the place.
- su85 / su100 place "mgun" (DS): commented out in the defs, no mesh.
- Smoke dischargers (pz5a / pz5d mgun17 / mgun18): not MGs or cannons; the places are commented out in pz5a.
- x: the wreck mdls get the same boxes if their skeleton has the bones (mgun1 / mgun2 / gunn / mg), plus the _xx
  def line `{volume "mgunN" {thickness 6}}`.

## A8 interior engine boxes (28 defs)

These engine boxes are interior on the sheet (no face seen in any of the six views; the hull plates around them carry
the plate figures). The `("armor_engine" t(..))` line now reads a realistic engine figure [I] (A8: 10 tanks,
5 light armour). No RULES / BALANCE figure exists for interior engines (BAL:5098-5101 are per-unit hull-like sets).

| Defs                                                         | Was              | New          |
|--------------------------------------------------------------|------------------|--------------|
| pz4e                                                         | t(10 10 20 30)   | t(10 10 10 10) |
| pz4g, pz4g_42, pz4g_ger2, pz4h, pz4h_ger2, pz4h_vet          | t(30 30 20 22)   | t(10 10 10 10) |
| pz4j, pz4j_vet                                               | t(30 30 20 26)   | t(10 10 10 10) |
| pz5g, pz5g_ger2, panther5g_hungarian, pz5g_ace, pz5g_veteran | t(40 50 40 17)   | t(10 10 10 10) |
| sdkfz138_1 (Grille, 8-15 mm hull = light armour)             | t(15 15 15 15)   | t(5 5 5 5)   |
| stug3e (polyhedron, interior)                                | t(10 30 30 17)   | t(10 10 10 10) |
| stug3f, stug3f_8                                             | t(50 30 30 17)   | t(10 10 10 10) |
| stug3g, stug3g_vet, stug3g_ace, stuh42, stuh42_vet           | t(30 30 30 17)   | t(10 10 10 10) |
| su100, su100_guard                                           | t(10 45 45 20)   | t(10 10 10 10) |
| su122, su85, su85_guard                                      | t(30 45 45 22)   | t(10 10 10 10) |

Kept (faces are outer plates, not interior): pz5a, pz5d (polyhedron, deck 17 / 16), sig33b engine box, stug4g and
stug4g_vet (wave 1 turned box, deck 10). This answers W0835 (pz5a: outer engine keeps its figures).
pz4e was set in wave 18b (BAL:5100, 10/10/20/30, inner box); A8 replaces it [I].
x: the _xx defs that name "engine" need the engine block re-valued to 10 (5 on sdkfz138_1_xx):
pz5g_xx\pz5g_xx, pz5g_ger2_xx; stug3g_xx\stug3g_xx, stug3g_vet_xx; stuh42_xx\stuh42_xx, stuh42_vet_xx;
sdkfz138_1_xx. (pz5a_xx and pz5d_xx keep theirs: the living engines did not change.) Check the other _xx defs with
armorview, since they may read engine from nowhere.

## A9 capitalised volume names (sig33b)

sig33b.mdl: "Engine" -> "engine", "Inventory" -> "inventory", "Crew" -> "crew". The def had no lines with these names.
Readings unchanged (engine 10/12/30/30/30/12, inventory 0.1, crew 1). Only the volume ids change in avdiff.
The bones "Body1" / "Gun_rot" stay as they are (bone names, not volume names).
x: sig33b_xx.mdl:390 `{Volume "Engine"` -> "engine"; sig33b_xx.def:33 `{volume "Crew"` -> "crew".

## A2, A4, A5, A7, A10, A11 and the leftovers

- A2 ring bands: none open in batch 17 (wave 1 left no Q1 rows).
- A4 car values, A5 carriages, A7 MG stand shields, A10, A11 Matilda: no unit of this batch.
- Leftovers (m2halftrack_2, m4a3m, L3, sdkfz303): not in this batch.

## Checks

- armorview: one before run (32 defs) + stug3g before (it got the A8 line, and it was not in my first list). One after
  run (33 defs) + one redraw of sdkfz138_1 and pz5d after the Grille resize / pz5d mgun1 removal.
- avdiff (FIX\17-w2\avdiff.txt): only engine/engine MM rows, NEW mgun1 / mgun2 rows, gun_breech GONE / NEW rows,
  and on sig33b the three renamed ids (same values). No other row changed. No problems, no fails.
- gun_breech: id on the elevating bone in all 33; interior in all except sdkfz138_1 (open top, above).
- PNGs looked at: pz4g, sig33b, stug3f, sdkfz138_1. The other 29 were checked from the json only (ids, interior
  flags, labels, values), not by eye.
- defcheck (whole mod, FIX\17-w2\defcheck.txt): 2 findings, both flashlight.def LAMP_GLASS_BONE_MISSING (not
  batch 17, older). Nothing in the batch 17 defs or mdls.

## Questions for the owner

- Grille (sdkfz138_1): the breech of an open-topped gun is exposed from above. Is a non-interior gun_breech fine there?
- stug3f / stug3f_8: is the breech box on the rear 0.5 m of the gun_rot mesh (+5 from the bone) right, or the
  literal recipe place (-5, 0.5 m behind the breech)?
- Interior engine 10 on all tanks (Panther, SU-100 included) and 5 on the Grille: are those figures right?
- Pz IV H / J have a hull MG mesh and the place mgun1; the AA place "mgun" fires the loose mg42 through the link bone.
  The new mgun1 box follows the hull MG. Fine?

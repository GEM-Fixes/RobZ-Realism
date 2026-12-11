# Model fix batch 08, second wave (owner answers of 2026-12-11)

Worker 08-w2, 2026-12-11. Answers: E:\arsenal-tmp\wave28\FIX\ANSWERS.md. Nothing was run in the game. Nothing
committed. No x file, shared file, mantlet, mantlet plate or turret .vol changed. Black Prince, churchill_mk_ix and
churchill_mk_v_cs not touched (off limits). Every new line carries the dated owner comment with "Was:".
[I] = own pick for owner review.
Backups: E:\RobZ Realism\backups\modelfix\08-w2\<path>. Scripts and json: E:\arsenal-tmp\wave28\FIX\08-w2\
(apply.js, apply.log, mgprobe.js, bprobe.js, tubefit.js, ring.js, breech.txt, before\, after\, avdiff.txt,
defcheck.log).
Checks: before drawn first (16 defs, one batch run), one trial batch run, after = one final batch run of the same
16 defs into review-2026-12-11\after\tank_heavy\. avdiff: only gun_breech rows (GONE / NEW), the new barrel / ring
rows and the engine rows changed; one INT line = kangaroo gun_breech now no_target (intended). defcheck: 0 findings
in tank_heavy (2 old flashlight findings elsewhere). After PNGs looked at: brummbar, centurion, chi-ri,
churchill_avre, churchill_crocodile, churchill_kangaroo, churchill_mk_vii, elefant, ho-ri, ho-ri_1, is1, is122;
the sisters chi-ri_2, elefant_ger2, is1_guard, is122_guard read the same in the json.

## A1 gun_breech moved to the breech (15 defs) and skipped (1 def)

Form of BREECH.md: `(define "robz_breech_box" {Box L W H})` before the class macro, `{volume "gun_breech" {Bone
"<elev>"} {Position x y z}}` after it. Measured with FIX\coord\breech.js. After: every gun_breech id is
basis/.../<elev bone>/gun_breech, interior true, no view label.

| Defs                  | Cal mm | Box (units) | Bone / Position           | Where on the bore                         |
|-----------------------|--------|-------------|---------------------------|-------------------------------------------|
| brummbar              | 150    | 18 12 12    | gun_rot1 -8.99 0.39 0     | front face at the trunnion                |
| centurion             | 76.2   | 10 7 7      | gun_rot -8 -1.17 0        | front face 0.15 m behind the trunnion [I] |
| chi-ri, chi-ri_2      | 75     | 10 7 7      | gun_rot -9.32 -0.11 0.3   | rear 0.5 m of the gun mass (rear 0.72 m)  |
| churchill_avre        | 290    | 18 12 12    | gun_rot -9 0.68 1.35      | front face at the trunnion (petard) [I]   |
| churchill_crocodile   | 75     | 10 7 7      | gun_rot -5 0.67 1.07      | front face at the trunnion                |
| churchill_mk_vii      | 75     | 10 7 7      | gun_rot -5 0.67 1.07      | front face at the trunnion                |
| elefant, elefant_ger2 | 88     | 10 7 7      | gun_rot -5 -0.04 -0.03    | front face at the trunnion                |
| ho-ri                 | 105    | 14 10 10    | gun_rot1 -7 2.55 -0.01    | front face at the trunnion                |
| ho-ri_1               | 105    | 14 10 10    | gun_rot -7 1.82 0         | front face at the trunnion                |
| is1, is1_guard        | 85     | 10 7 7      | gun_rot -7.94 -0.05 0.13  | rear 0.5 m of the gun mass (rear 0.65 m)  |
| is122, is122_guard    | 122    | 14 10 10    | gun_rot -7 -0.33 0        | front face at the trunnion                |
| churchill_kangaroo    | -      | -           | ("robz_breech_none")      | no gun (turretless carrier)               |

Was: bone additional_components/gun_breech at the model origin, {Box 10 10 10}.
centurion: at the trunnion (-5) the box was not interior (showed through the turret front); moved 3 units back.
churchill_mk_vii: the define stands before `(include "churchill_mk_vii.inc"` (the class macro is in the inc), the
place line after it. churchill_avre: 290 mm petard, so the > 130 mm box; it stays interior in the turret [I].

## A3 gun_breech reading 0 (3 defs)

| Def                  | Old | New | Source                                         |
|----------------------|-----|-----|------------------------------------------------|
| elefant              | 0   | 39  | own gun barrel figure of the def               |
| elefant_ger2         | 0   | 39  | own gun barrel figure of the def               |
| ho-ri                | 0   | 46  | own gun barrel figure of the def               |
All other defs keep what they read (own 30, or area gun 30 / 46).

## A2 turret ring band (1 model, 2 defs)

is122, is122_guard (wave 1 noted a 2 cm ring slit): `{volume "ring"}` in is122.mdl, {Cylinder 22 1.4} on bone
body, z 1.545-1.615 m, radius 1.1 m; def `{volume "ring" {tags "body"} {component "body"} {thickness 90}}` =
the thinner of body3 side 90 and turret side 94.7 (no GoH ring) [I]. Was: no volume (slit). The band shows in the
side and rear views at 90. No other open ring rows in batch 08.

## A6 barrel volumes on vehicle weapons (14 defs, 11 mdls)

Volume named after the bone, def `{volume "<name>" {thickness N}}`, no component (wave 1 form). MG 6 mm; 37 mm hull
gun 19 (mod figure for 37 mm barrels). Sizes fitted to the mesh in bone space (tubefit.js).

| Model / defs                      | New volumes (mm)                         | Mesh                                  |
|-----------------------------------|------------------------------------------|---------------------------------------|
| centurion.mdl                     | mgun1 6                                  | coax / turret MG                      |
| chi-ri.mdl (chi-ri, chi-ri_2)     | mgun 6, hull_mgun 6, hull_gun 19         | turret rear MG, hull MG, 37 mm hull   |
| ho-ri.mdl                         | hull_mgun 6, hull_gun 19                 | hull MG, 37 mm hull gun               |
| ho-ri_1.mdl                       | mgun 6, hull_gun 19 (bone gun2)          | hull MG, 37 mm hull gun [I]           |
| churchill_avre / mk_vii /         | mgun 6                                   | hull Besa                             |
| kangaroo.mdl                      |                                          |                                       |
| churchill_crocodile.mdl           | mgun 6                                   | hull flame projector, MG figure [I]   |
| elefant.mdl (elefant, _ger2)      | mgun 6                                   | hull MG                               |
| is1.mdl (is1, is1_guard)          | mgun 6                                   | turret rear MG                        |
| is122.mdl (is122, _guard)         | back_mgun 6                              | turret rear MG                        |
Was: no volume (barrel not hittable). ho-ri_1: the 37 mm volume is named hull_gun on bone gun2 so it does not
take the gun* area 46.

## A8 enclosed engine boxes (12 defs changed, 2 kept)

| Defs                          | Was (own slots f t l r b / area)  | New | Note                                |
|-------------------------------|-----------------------------------|-----|-------------------------------------|
| brummbar                      | area t 20, l/r 50, rear 30        | 10  | box fully inside the hull [I]       |
| chi-ri, chi-ri_2              | 30 35 35 20                       | 10  | as above                            |
| churchill_avre                | 10 63.5 51 20                     | 10  | as above                            |
| churchill_crocodile           | 10 95 51 20                       | 10  | as above                            |
| churchill_mk_vii              | f10 t20 l/r 95 r51 b20 (own)      | 10  | `{volume "engine" {thickness 10}}`  |
| elefant, elefant_ger2         | 100 80 80 40                      | 10  | as above                            |
| ho-ri                         | 10 80 80 40                       | 10  | as above                            |
| ho-ri_1                       | 40 55 35 20                       | 10  | as above                            |
| is1, is1_guard                | 20 20 20 30                       | 10  | as above                            |
| is122, is122_guard            | hull figures                      | 10  | as above                            |
Kept: centurion and churchill_kangaroo engine (polyhedron engine plates are outer faces, not interior).

## A4, A5, A7, A9, A10, A11

A4: no CARVALUES rows in batch 08. A5 / A7 / A10: nothing. A9: no capitalised volume names found. A11: no
Matilda in batch 08. m2halftrack_2, m4a3m, L3, sdkfz303: not in batch 08.

## Not done, and why

- brummbar hull MG: mesh fully inside the body4 box, no barrel outside to hit [I].
- Empty AA mounts (centurion, churchill_mk_vii / kangaroo turret_mgun, elefant turret_mgun): no barrel mesh.
- is1 / is122 hull and coax MG: sockets without a mesh.
- Planes in the batch (il-2, ju-52, p-51): skin open question Q10, not touched.
- MG tripods / mortars / towed guns: cannon worker. Black Prince, churchill_mk_ix, churchill_mk_v_cs: off limits.

## x file follow-up (not changed now)

Wrecks in tank_heavy\x\: brummbar_xx, centurion_xx, chi-ri_xx, churchill_avre_xx, churchill_crocodile_xx,
churchill_mk_vii_x / _xx, elefant_xx, ho-ri_x / _xx, ho-ri_1_xx, is1_x / _xx. None names gun_breech (grep).
Copy the new mgun / hull_mgun / hull_gun / back_mgun / ring volumes where the bone exists in the wreck, and set
engine 10 in the _xx defs that carry the old engine figures.

## Questions for the owner

- Q1 brummbar hull MG: leave without a barrel volume (mesh inside the hull)?
- Q2 churchill_crocodile hull flame projector: 6 mm as an MG, or a figure of its own?
- Q3 churchill_avre 290 mm petard: is the 0.9 x 0.6 x 0.6 m breech box right, or a smaller one?
- Q4 empty AA mounts (no MG mesh): no volume until a weapon is mounted?
- Q5 is122 ring band 90 (thinner of hull side 90 / turret side 94.7): fine?
- Q6 ho-ri: a 7 mm gun_rot volume shows beside the mantlet (wave 1 / earlier, not changed here): intended?

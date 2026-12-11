# Changes, model fix batch 07, second wave (owner answers of 2026-12-11)

Batch 07 = trucks, cars, motorcycles, rocket trucks, LCVP, PG-1 (63 living defs). Mod: robz realism mod 1.31.0.
Nothing was run in the game: every change is [T] until a game test. Backups (before the first change of each file):
E:\RobZ Realism\backups\modelfix\07-w2\<path>. x files NOT changed (follow-ups below). Script:
E:\arsenal-tmp\wave28\FIX\07-w2\apply.js. Before json: FIX\07-w2\before\car\, after json: FIX\07-w2\after\car\,
after sheets: armour-sheets\review-2026-12-11\after\car\ (13 defs, overwrite the wave 1 sheets where they existed).
Paths below are under resource\entity\-vehicle\car\. [I] = my pick, for owner review.

## 1. Per answer

A1  gun_breech (owner "No game test" / "1 move")
    Only one def of the batch has a gun_breech box: k50_tractor (tank_unarmed.ext class). The other 62 use car.ext /
    moto.ext / marine.ext classes with no new_components box (checked in the json of every def).
    k50_tractor.def   tractor, no main gun -> ("robz_breech_none") after the class macro, comment quotes "1 move" [I].
                      Was: box at the model origin, a hit target reading 0 (area gun 0 from wave 1, kept).
                      avdiff: only the 6 gun_breech rows (0 -> 0, rule none -> "not hit by shells: {able clear}")
                      and its interior flag (drawing effect: a no-hit box is no longer counted). Sheet: gun_breech
                      listed under "no hit". x: k50 wrecks name no gun_breech (grep): nothing to do.
A2  ring bands: no Q1 rows and no turreted tank in batch 07. Nothing to do.
A3  gun_breech 0: none in batch 07 (k50 is a skip, not a gun). Nothing to do.
A4  car values above the guide (CARVALUES.md rows of batch 07): all 5 kept, all sourced:
    bm13      body / cabin / cabin1 2.5   keep: [G] GoH bm13_studebaker.def ("car_thickness" body(2.5) engine(1.5)),
                                          re-read in the GoH pak today.
    bm8-48    body / body2 / cabin 2.5    keep: [G] GoH zis6_bm8_48.def:29 car_thickness body(2.5), cited in the def.
    np_bm31   body / cabin 2.5            keep: [G] GoH bm31_12.def:27 car_thickness body(2.5), cited in the def.
    gazaaa4m  body_gun 7                  keep: gun cradle (owner 119.2, cradles 7); body only by name.
    Own wider scan (every row over 2 mm in all 63 defs, from the coordinator car json + wave 1 json): the rest are
    guns, launcher mounts, jeep MG shields (5 / 6, Q-83 held 62.10), np_bm31 blast plate 6 (W0405, owner Q) and
    half-track tracks 20 (Q17): none is a car area above the guide. Motorcycles: no change (A4).
A5  not in this batch (gun carriages).
A6  barrel volumes: 0 added, all left (question below). Every weapon in the batch was checked:
    - covered already: dodgewc55, fiataa35, isuzutx40_aa (gun), gazaaa4m (gun over the 4 Maxims), bm13 / bm8-48 /
      np_bm31 (launcher gun volumes), isuzutx40_mort (gun).
    - kubel_mgun, kubel_mgun_34 (mg42 / mg34), kfz15_gun (mg34), np_willys50 / np_willysmb_50 (.50 browning),
      np_willysmb / np_willysmb_en (browning_m19), pg1 / pg1_single (DS), np_willysat / willysat (double bazooka):
      the weapon is a carried item shown on the Weaponry LinkBone (mgun / gun); the vehicle model has no barrel mesh
      and the def no weapon component, so "cylinder from the mesh" has no mesh to measure.
    - the gun scan rows are scan errors: np_willys* "barrel" mgun_stand.ply = the 0.9 m vertical pedestal post
      (bounds z 0..18.1 units, 0.07 m wide); willysat gun_rot.ply = the 1.16 m vertical post (axis bone z);
      pg1 gun_rot.ply = the 0.40 m MG cradle under the DS. (W1032, W1074-W1077, W1183, W1186: scan wrong.)
A7  not in this batch (MG stands: cannon worker).
A8  interior engine boxes with hull figures: none. Every engine in the batch reads 1.5 (car.ext guide, Opel family,
    armor.inc) or 1 (pg1); k50 engine box faces are outer plates (W0396, kept).
A9  capitalised volume names (owner "9 rename"): no capitalised Volume name in any batch 07 mdl; 12 defs named the
    model volume "body" as "Body". Renamed to body, comment quotes "9 rename" [I]:
    ("vol_body_part" name(Body)) -> name(body): botond, botond2, kubel_mgun, kubel_mgun_34, np_willysmb,
      np_willysmb_50, np_willysmb_en, zis5, zis5art, zis5inf.
    {Volume "Body" -> {Volume "body": dodge.def:79, gaz67.def:64 (now one line lower).
    avdiff: 0 differences in all 12 (armorview matches names without case, so the reading is unchanged). If the
    engine matches volume names with case, these blocks were dead and now give the body volume tag body and
    component body (dodge / gaz67 own thickness 4 / 7 stays hidden by the area body 2). lcvp body_B: commented-out
    dead line, left.
    x follow-up: blitz3_6_xx.def:7, gaz67_xx.def:5, willysmb_xx.def:5 have {Volume "Body" -> rename to body
    (blitz3_6 / willysmb living defs had no Body line). No other x def of the batch names Body.
A10 not in this batch. A11 no Matilda in this batch.
Leftovers (m2halftrack_2, m4a3m, L3, sdkfz303): none in batch 07.

## 2. Defs changed (13)

k50_tractor\k50_tractor.def (A1); botond\botond.def, botond\botond2.def, dodge\dodge.def, gaz67\gaz67.def,
kubel_mgun\kubel_mgun.def, kubel_mgun\kubel_mgun_34.def, np_willysmb\np_willysmb.def, np_willysmb_50.def,
np_willysmb_en.def, zis5\zis5.def, zis5art.def, zis5inf.def (A9). All CRLF kept, only the marked lines changed.

## 3. Checks

- avdiff before (drawn first, after wave 1) vs after: k50 7 rows (gun_breech only), the 12 A9 defs 0.
- defcheck whole mod: 2 findings, both flashlight.def LAMP_GLASS_BONE_MISSING (old); none in batch 07.
- Sheets looked at: k50_tractor (gun_breech now "no hit"), gaz67; the other 11 have byte-equal readings in json.
- Not run in the game.

## 4. Questions for the owner (one line each)

- A6: car / boat MGs and jeep bazookas are carried items (no barrel mesh, no weapon component): add a stop-only
  barrel cylinder on the LinkBone sized from the item model (6 mm MG, 11 mm .50 as m16.def, 2 mm bazooka), or leave?
- universal (Bren carrier, 7-10 mm armour) and k50 (T-20, armoured) now read soft car figures (body 2, engine 1.5):
  give them armoured-carrier plates (W0422 still open)?
- A9: confirm the engine matches volume names without case (then the 12 renames are cosmetic only).

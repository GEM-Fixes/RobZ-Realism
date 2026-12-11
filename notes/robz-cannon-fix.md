# RobZ cannon fix (cannonfix, 2026-12-11)

Owner, 2026-12-11:
- "Batch test that all cannons can be consistently and uniformally destroyed entirely and by component based on how
  the systems suggest"
- "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed. They can be damaged
  otherwise . Again have another agent review for perfect alignment"
- "an ap kill is probably fair it the main gun is h it hard. Come up with a realistic answer"

Status: simulator only (tools/armorsim cannontest + iasim scripts). NOTHING HAS RUN IN THE GAME [T].
Backups of every changed file: E:\RobZ Realism\backups\cannonfix\<path relative to the mod> (156 files).
Scratch, tools and raw results: E:\arsenal-tmp\wave28\CFIX\ (ct2.js, summ.js, before\, after\).

## 1. What changed, per flag

| flag | change | files |
|------|--------|-------|
| 1 carriage AP kill | the old final-else gun break row (any shell anywhere = break / explosion) is commented out; rules A-C below replace it | cannon.inc |
| 2 barrel names | `else volume "gun"` became `else component "gun"`: every volume of part gun (gun, gun1, barrel, ...) counts | cannon.inc |
| 3 parts vs volumes | volumes with no part got a part, parts with no volume were commented out, MG barrels got cylinders (A6), MG shields only where the real mount had one (A7), names lower case (A9) | 143 defs, 6 MG mdl, 3 tripod body inc; list: shape-changes.tsv |
| 4 class routes | cannone9053 big_weapons; pz_turret robz_gun_fixed + robz_gun_wear_g2; brixia45 small_weapons (was nebelwerfer); k61_fix wheell/wheelr part lines out | 4 defs |
| 5 fragments | already wired, nothing changed | - |
| small HE | near bursts of small HE (below the 105 class) and the first 105 mm near burst never blacken a gun; they may break it (red) | cannon.inc tail, robz_redblack.inc |

Scripts touched:
- set/interaction_entity/cannon.inc: rules A-E, small HE window, tail block (my file).
- set/interaction_entity/robz_redblack.inc: robz_rb_again gun row gated (no second roll on the gun after the
  cannon pierce roll, no black during a small near burst window) (my file).
- set/interaction_entity/robz_rocket_launchers.inc: flag 2, the three tube rows (bullet_hit, pierce, blast) test
  component "gun" instead of volume "gun" (my file).
- set/interaction_entity/robz_gun_wear.inc (SHARED): robz_gw_ko check now also accepts a held near burst (tag cf_held)
  so a held small burst does not raise a false robz_gw_ko_failed. One line, dated comment.
- Not touched: robz_nearmiss.inc, robz_nearmiss_cap.inc (H), properties/tank_unarmed.ext, car.ext, canister sub-mod,
  all sub-mods, build scripts, x/ and wreck files.

## 2. Rules now in cannon.inc (owner AP line, "come up with a realistic answer")

- A. A shell (not bullet, ptr, ptr20) through part gun, one roll per shell:
  - tier 1 (half the gun calibre or more, or 75 mm and up): black 0.9, else red.
  - tier 2 (37 mm and up, under half): black 0.5, else red.
  - tier 3 (20-36 mm): red; a red gun pierced again: black 0.5.
  - Calibre measure: the robz_gun_bighit ladders against the gun class rgs_s0..s5.
- B. Shell through body or turret (carriage): gun red 0.5 (37 mm and up) or 0.3; 75 mm and up then black 0.3.
  Never an explosion from the shell itself.
- C. Shield, wheels, legs, outriggers, supports: nothing to the gun (crew, tear and flat rows as before).
- D. mgun_tripod and small_weapons come under A-C; their death goes by the explosion event, whose existing gate
  gives the quiet wreck unless the weapon carries an HE load.
- E. A small HE strike on a wheel, leg, outrigger or support is not a direct hit.
- Black gun = quiet wreck (tag nx_out, robz_nx_burnout, crew thrown off, no blast). A shell through the gun does not
  fire the ammunition (nx_ok removed before the wreck).
- One roll per shell: cf_gh / cf_ch guards (several gun volumes, break_armor_again) and the robz_redblack gate.

## 3. Volumes per def

See E:\arsenal-tmp\wave28\CFIX\shape-changes.tsv (571 rows: def, file, volume, bone, component, geometry old -> new).
Armour sheets after: E:\RobZ Realism\armour-sheets\review-2026-12-11\after\<kind>\<def>.png; avdiff below.

## 4. Test tables

TABLES

## 5. Alerts (rows also in notes/robz-script-alerts.md, section cannonfix)

| alert                     | where                                   | means                                      |
|---------------------------|-----------------------------------------|--------------------------------------------|
| robz_cf_near_burst_held   | cannon.inc robz_cf_held                 | a small HE near burst (or the first 105 mm |
|                           | (once per window)                       | one) asked a gun for a death; held         |
|                           |                                         | (expected, logged like robz_nm_wreck_      |
|                           |                                         | blocked)                                   |
| robz_cf_held_no_gun       | cannon.inc robz_cf_held (last else)     | the held near burst found no gun part      |
| robz_cf_blast_unknown     | cannon.inc robz_cf_sn_mark (last else)  | a blast over 0.0002 carried no known round |
|                           |                                         | tag; gated as small                        |
| robz_cf_no_class          | cannon.inc robz_cf_gun_hit              | a gun with no rgs_ class tag was pierced;  |
|                           |                                         | tier 3 / break 0.3 used                    |
| robz_cf_gun_no_part       | cannon.inc robz_cf_gun_hit (last else)  | part gun pierced but no gun state found    |
| robz_cf_gun_kill_failed   | cannon.inc robz_cf_gun_kill             | gun set black but does not read black      |
| robz_cf_out_failed        | cannon.inc robz_cf_out (1 s timer)      | black gun neither destroyed nor exploded   |
|                           |                                         | 1 s later (H near-miss hold shows here too)|

## 6. Left list (not fixed here)

- Sim gaps [I]: sim shells carry ammo tags only (no gc_he105 / gc_he150), so 105 / 150 near bursts are gated as
  small in the sim; the AP behind-armour blastwave (energy 1.2) has no round tags and raises robz_cf_blast_unknown.
- Class S0 lumps MGs and mortars: a 20 mm AP is tier 1 on a mortar.
- The 25 mm zenite round reads as R1; inside S1 a 20 mm and a 47 mm cannot be told apart.
- APCBC carries "shell ap" only through its ammo tags: crew-row gap, not changed.
- Guns blackened by other paths (robz_rgb_late, H robz_nm_deg_h) do not go to the quiet wreck.
- Karl: by design (robz_karl.inc). 203b4 / 280br5: under H near-miss rules.
- A shell through a shield that hits the gun behind counts as a gun hit (the sim fires pierce for every volume on
  the ray) [I]; pak36 carriage / shield shots reach its gun. Realistic, owner may decide.
- Commented MG shields are still drawn by the model (model only, no armour).
- A5: note only. BREECH: no towed gun has gun_breech (cannon.ext does not include new_components); only 203b4,
  280br5 and karlthor name it. Nothing to do for guns.
- Requests for H: fold c1 (first 105 mm near burst) into the near-miss rolls; robz_gun_bighit_hits tests
  volume "gun" only (should be component "gun").

## 7. x / xx follow-ups (not edited, no x files changed)

- MG: mg34_stan_x / _xx, mg34_tower_x / _xx, vickers_mgun_x / _xx shields; dshk_stank_x barrel; zb53 and besa
  _x / _xx; degtyarev and maxson _x.
- Other: goon in 5_cm_granatwerfer_36_x / _xx; m149_xx capitals; land_mattress_xx Body3; 120mm _x / _xx.

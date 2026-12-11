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

- Flag 1, carriage AP kill: the old final-else gun break row (any shell anywhere = break / explosion) is
  commented out; rules A-C below replace it. File: cannon.inc.
- Flag 2, barrel names: else volume "gun" became else component "gun": every volume of part gun counts.
  Files: cannon.inc, robz_rocket_launchers.inc.
- Flag 3, parts vs volumes: volumes with no part got a part, parts with no volume were commented out, MG barrels
  got cylinders (A6), MG shields only where the real mount had one (A7), names lower case (A9).
  Files: 143 defs, 6 MG mdl, 3 tripod body inc; list: shape-changes.tsv.
- Flag 4, class routes: cannone9053 big_weapons; pz_turret robz_gun_fixed + robz_gun_wear_g2; brixia45
  small_weapons (was nebelwerfer); k61_fix wheell / wheelr part lines out. 4 defs.
- Flag 5, fragments: already wired, nothing changed.
- Small HE: near bursts of small HE (below the 105 class) and the first 105 mm near burst never blacken a gun;
  they may break it (red). Files: cannon.inc tail, robz_redblack.inc.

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

Trial (5 units: zis3, pak36, flak38, mg42_stan, sgrw_34; 8 samples, seed 1), after the fix:
- zis3 (S3) part gun, black on the first hit: ap20 0 (red only), ap37 0.38, ap50 0.75, ap75 / ap88 / ap122 0.88.
- zis3 carriage: ap75+ black 0.13 first hit, 0.88 over 6 hits; ap37 / ap50 red only.
- pak36: ap37+ on the gun black 0.75-1.0; carriage and shield shots pass into its gun (see left list).
- Explosion 0 everywhere; every black gun is a quiet wreck.
- Near bursts (m81, he75, 105, 150): gun black 0 within 10 bursts (red only), no wreck.
- HE direct: he75 on gun / carriage black 1.0 first hit; he37 / he50 over 2-6 hits. HE on wheel / leg: red only.
Full AFTER run, 198 units, 12 samples, 2 seeds (simulator, 2026-12-11). Mean over units, first hit / within hits.
Columns: gun red, gun black, quiet wreck, explosion. Raw: E:\arsenal-tmp\wave28\CFIX\summ-after.tsv (per class too).

| threat | place    | red       | black     | quiet     | expl      |
|--------|----------|-----------|-----------|-----------|-----------|
| ap20   | gun      | 0.63/0.73 | 0.11/0.67 | 0.09/0.61 | 0.00/0.00 |
| ap37   | gun      | 0.89/0.96 | 0.56/0.92 | 0.55/0.83 | 0.00/0.00 |
| ap50   | gun      | 0.97/0.99 | 0.71/0.97 | 0.71/0.96 | 0.00/0.00 |
| ap75   | gun      | 0.98/0.99 | 0.85/0.98 | 0.84/0.96 | 0.00/0.00 |
| ap88   | gun      | 0.98/0.99 | 0.85/0.98 | 0.84/0.96 | 0.00/0.00 |
| ap122  | gun      | 0.99/1.00 | 0.86/1.00 | 0.85/0.98 | 0.00/0.00 |
| ap37   | carriage | 0.56/0.84 | 0.21/0.35 | 0.24/0.43 | 0.00/0.00 |
| ap75   | carriage | 0.62/0.87 | 0.34/0.78 | 0.37/0.88 | 0.00/0.01 |
| ap75   | shield   | 0.49/0.63 | 0.30/0.57 | 0.32/0.56 | 0.00/0.00 |
| ap75   | wheel    | 0.16/0.50 | 0.03/0.17 | 0.03/0.17 | 0.00/0.00 |
| he37   | gun      | 0.75/0.98 | 0.13/0.87 | 0.11/0.65 | 0.00/0.00 |
| he50   | gun      | 0.75/0.98 | 0.14/0.95 | 0.11/0.86 | 0.00/0.00 |
| he75   | gun      | 0.97/1.00 | 0.68/0.99 | 0.50/0.99 | 0.00/0.00 |
| he37   | wheel    | 0.02/0.50 | 0.00/0.00 | 0.00/0.00 | 0.00/0.00 |
| he75   | leg      | 0.27/0.91 | 0.00/0.00 | 0.00/0.00 | 0.00/0.00 |
| he105  | near1    | 0.77/0.80 | 0.00/0.01 | 0.00/0.01 | 0.00/0.00 |
| he150  | near8    | 0.11/0.79 | 0.00/0.00 | 0.00/0.00 | 0.00/0.00 |
| he150  | direct   | 0.81/0.81 | 0.80/0.80 | 0.99/0.99 | 0.01/0.01 |

- Near bursts blacken a gun only on 203b4 and 280br5 (H near-miss rules, gun_breech units, not mine); every other
  unit: 0. Shield and wheel black under AP = the shot passes on into the gun (owner: counts as a gun hit, keep).
- Explosion stays at 0.00-0.01 (HE-loaded weapons by the existing gate).
- BEFORE run (backups tree E:\arsenal-tmp\wave28\CFIX\beforemod) was still running (63 / 198) at this note;
  when done: node summ.js before after in CFIX for the side by side table.

## 5. Alerts (rows copied into notes/robz-script-alerts.md, section cannonfix, 2026-12-11)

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
| robz_cf_gun_no_part       | REMOVED 2026-12-11 (review W2)          | could not fire; the else branch is gone    |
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
- Commented MG shields are still drawn by the model (model only, no armour). Owner answer 2026-12-11: they stay in
  the models; x follow-up list only. Shot through a shield into the gun = gun hit: owner answer 2026-12-11, keep.
- A5: note only. BREECH: no towed gun has gun_breech (cannon.ext does not include new_components); only 203b4,
  280br5 and karlthor name it. Nothing to do for guns.
- Requests for H: fold c1 (first 105 mm near burst) into the near-miss rolls; robz_gun_bighit_hits tests
  volume "gun" only (should be component "gun").

## 7. x / xx follow-ups (not edited, no x files changed)

- MG: mg34_stan_x / _xx, mg34_tower_x / _xx, vickers_mgun_x / _xx shields; dshk_stank_x barrel; zb53 and besa
  _x / _xx; degtyarev and maxson _x.
- Other: goon in 5_cm_granatwerfer_36_x / _xx; m149_xx capitals; land_mattress_xx Body3; 120mm _x / _xx.

## 8. Review fixes and gun batch leftovers (2026-12-11, second pass)

Nothing here was run in game. Sim = ct2.js (patched armorsim cannontest), 47 affected units, out dir
E:\arsenal-tmp\wave28\CFIX\after2; table summ-sub.tsv (same 47 units, first pass vs now).

- F1: 135 volumes in 39 defs got a part ({component} on the volume line, or a new line at the end of the entity).
  bs3, bs3_guard, pak43, pak43_vet shield1 -> shield; 203b4 shieldl1 / shieldr1 -> shieldl / shieldr; pak38
  family, pak40 family and np_pak40: part shieldb renamed shield (shieldbl / shieldbr declarations commented).
  sg43 gun rows went to F2. Log: CFIX\f1\apply-f1.log. Sim: in the 47 sim units only bofors wheelleft / wheelright
  and pak44 standl / standr still read "vol:". Over all 210 defs (review 2 link.js) other partless volumes remain:
  noga_l / noga_r, stoika, telega, tyaga, pivot_back, ram, inventory, touch, glass; all fall to "nothing" (rule C),
  harmless. Corrected after review 2.
- F2 (corrected after review 2: six more MG mounts use cannon_mgun_1.ext, fixed in section 9, H2):
  properties\cannon_mgun.ext declares part gun (RepairTime 10). Users: 35 MG / rocket stands plus crate6_b,
  crate7_b, crate8_art, crate8_inf (no gun volume there, the part stays unused). 44m_buzoganyveto declares gun as
  well; the two merge. Readers of part gun: cannon.inc, robz_frag, robz_gun_bighit, robz_nearmiss_cap (H),
  robz_redblack, robz_tear, vehicle.inc, robz_rocket_launchers, robz_gun_wear.
- F3: part trail (rule C, nothing to the gun) for pdr25 / pdr25_vet turret1-3, land_mattress body1-2,
  m8_howitzer body1, nebelwerfer42 body1-2. cannon.inc: part trail in the robz_cf_pierce and bullet_hit lists.
  Correction (review 2, H1): nebelwerfer42 body1-2 were set back to part body by the later vol_body_part_lower calls
  until section 9 moved the lines last. Every other F1 / F3 / naming line was checked with link.js: as claimed.
- Decisions: a small HE hit on a shield is no direct hit (the shield parts left the robz_cf_dh list);
  robz_cf_gun_no_part removed (it could not fire).
- Naming rows (names kept, scripts test them; part per volume):
  trail: bl6 body2 body3 body5; bofors body2 body3; type4_75mm and _elite body2 body3; cannone7527 body; qf2 and
  qf2_40 body; swg41 body1 body2; type41_mountaingun body1 body2; raketenwerfer body body2; 155mm_mle1917 turret;
  76mm_m1909 (shared 76mm_m1909_body.inc, so _bul too) and _fin turret.
  shield: type41_mountaingun turret; raketenwerfer turret; skoda_75mm_gebirgskanone body1 [I]; pak44 turret1;
  37mm_bofors turret; 75mm_leig18 turret. 155mm_mle1917 shield / shield1 / shield2 were already part shield.
  Kept as part body: 15_cm_sig33 body, skoda body, 75mm_leig18 body (each is the only carriage box and holds the
  trail too; a split needs model work). flak family shield_front: already its own part.
  New volume lines stand last in each entity so a macro such as vol_body_part_lower cannot set them back.
- Batch 05: mk10 / mk10_single shield volume now part shield = rule C; no volume of part turret is left, so the
  traverse can no longer be hit. maxim mount = part turret: a hit rolls the carriage rule B and stops traverse;
  robz_redblack turret k 0.3 still applies. volume "turret" tests (cannon.inc:366, cannon.ext:93 thickness 3) no
  longer match these defs; no alert path lost.
- Leftover 1: tank.inc "203b4 tank" / "280br5 tank": burn_by_engine 0.3 commented out. No line in the mod sends
  the event burn_by_engine (both calls in general_scripts_defines.inc are commented), so it was inert and does not
  drive their ammunition fire.
- Leftover 2: bs3.def as bs3_guard: area gun 0, barrel gun 44, cradle gun2 7 [I].

Sim, black gun share first hit / all hits, first pass -> now (47 units):

| case                               | before      | now         |
|------------------------------------|-------------|-------------|
| AP 20 mm on MG barrel (mg gun)     | 0.00/0.96 (n 1) | 0.73/0.99 (n 5) |
| AP 37 mm on MG barrel              | 0.96/1.00   | 0.96/1.00   |
| HE 75 mm near burst 1 m, MG        | 0.00/0.00   | 0.00/0.00   |
| 81 mm mortar near burst, MG        | 0.00/0.00   | 0.00/0.00   |
| AP 75 mm on a trail / leg (all)    | 0.01/0.03   | 0.01/0.04   |
| AP 75 mm on a trail, heavy guns    | 0.03/0.10   | 0.00/0.00   |
| HE 37 mm on a shield (all)         | 0.02/0.31   | 0.00/0.00   |
| HE 50 mm on a shield (all)         | 0.02/0.37   | 0.00/0.00   |
| HE 37 mm direct on the gun (all)   | 0.08/0.90   | 0.17/0.91   |

- MG shield shot by AP 20 to 75 mm: black 0.50-0.54 first hit (the shell goes through the shield into the gun:
  owner rule, kept). MG carriage hit by small HE: black 0.77 first hit (a body strike is a direct hit, rule E).
- Sim gap: ct2.js does not load def-level {Volume} shapes (MG barrel cylinders written in the def), so those
  barrels are not hit in the sim. Not a small change; left as a gap.

For the owner (no change made): gun classes by weight; 203b4 / 280br5 near bursts (H near-miss rules).

## 9. Review 2 fixes (2026-12-11, armour-sheets\review-2026-12-11\review-cannon-2.md)

Nothing run in game. Sim CFIX\after3 (51 units); table CFIX\summ-r2.tsv (summ2.js: first pass / second pass /
now, with a unit destroyed column). Link check: CFIX\f2\link (copy of the review link.js, engine order).

- H1 nebelwerfer42: the trail lines now stand last in the entity; body1 / body2 link to part trail.
- H2 properties\cannon_mgun_1.ext declares part gun (browning, vickers, degtyarev, mg42, type1hmg _stan_fix,
  mg34_tower). Over all 210 defs no other volume names a part its def does not declare, except bofors wheelleft /
  wheelright, pak44 standl / standr and isuzutx40_mort sticky (all rule C or no rule; left).
- H3 cannon.inc robz_cf_out: tag cf_out before the MG / small weapon explosion call; the explosion overload lets
  cf_out through the small HE hold. MG shield AP 37 to 122: black 0.45/0.50 and dead 0.45/0.50 (before: black
  0.68, dead 0.00, robz_cf_out_failed). robz_cf_out_failed rows: 12 -> 0.
- M1 part per volume (new lines last in each entity; part trail declared where missing):
  trail: browning_stan, browning_stan_fix, vickers_stan, vickers_stan_fix body1-4; degtyarev_stan and _fix,
  mg34_stan, mg34_tower, mg42_stan and _fix, type1hmg_stan and _fix, vickers_mgun, 303_vickers_mki / mkiv,
  ds39_degtyaryov, 303_bren_tripod body1-3; type1_stan, type92_stan, type92_stan_mohpa body2-4 [I] (body1 the
  column stays body); mg34_lafette, mg42_lafette (each with _ger2, _ss; mg42 _vet) stan1-3; dshk_zenit stan1-3;
  dshk_stank, besa_stan, zb53_stan stan.
  body: 2cm_flak38 lafet1-5, 2cm_flakvierling38 lafet / lafet1, 37mm_flak_36 lafet / lafet1.
  Not changed, for the owner: maxim body1 (Sokolov wheeled frame, part body = carriage) and sg43_goryunov body1-5
  (no clear legs); 30 / 50 browning and bren tyaga (no part, nothing).
  Sim: MG legs (32 rows) black 0, dead 0 for every threat. MG carriage small HE black 1.00: now only the cradle /
  receiver box is part body, a strike there is a direct hit (rule E).
- M2 traced (CFIX\f2\tally.js, trace2.js): in bofors trail, 37mm_bofors wheelright and shield, 76mm_m1909 wheell /
  wheelr and pak40 shield (AP 75, 6 hits, 24 runs) 21 to 23 runs end dead and in every one the gun part is black
  first: the ray goes on through the wheel / trail / shield into the carriage box (part body), rule B, then
  robz_cf_out. No run ends dead with a working gun; over all after3 rows unit destroyed never exceeds gun black.
  No script change; no new alert (a wreck with a working gun is also the normal end of a crash, a mine or a big HE
  hit, so it would fire on expected cases).
- Low: robz_cf_blast_unknown and robz_cf_near_burst_held wait 0.1 s and stay quiet when a shell pierced in the
  last 0.5 s (tag cf_pc set on pierce). Same 24 units: blast_unknown rows 268 -> 0; near_burst_held 462 -> 345,
  now only on HE threats. In game the order of pierce and burst decides it [T].
- L3: 203b4 shields are parts shieldl / shieldr with neither tag shield nor shieldl1, so tank.inc tear rows do
  not cut them: they only go red / black. Harmless; a tear would need {tags "shield"}.
- ap50 (APC, no burst) kills fewer MGs on the carriage than ap37: the ap37 deaths come from its burst path.
- Not touched (owner rule): the shrapnel canister sub-mod holds stale whole-file copies of 13 cannon defs
  (76mm_m1909_fin, cannone7527, m37, m42, m42_guard, m43, m3cannon, t90_75m, t91_105m, zis3, zis3_41, zis3_42,
  zis3_guard); with the sub-mod on, these units lose this cannon fix until its copies are made again.
- Sim gap stays: def-level {Volume} MG barrel shapes are not loaded.

## 10. Review 3 fixes (2026-12-11, armour-sheets\review-2026-12-11\review-cannon-3.md)

Nothing run in game, nothing committed. Scripts: CFIX\f3\apply-r3.js, apply-r3b.js, apply-r3c.js (logs beside them).
Sim CFIX\after5 (61 units: the 51 of after3 plus the 10 mount defs below); table CFIX\f3\summ-r3.tsv (summ3.js).

What "unit dead" counted: in sections 8 and 9 the dead column was tag destroyed OR tag nx_out. nx_out is set by
the gun quiet wreck before its death call, so a wreck held in the small HE window (crew thrown, gun left standing,
not destroyed) also counted as dead. summ3.js splits it: destr (tag destroyed), crewout (nx_out without destroyed
at the end of a hit), blklive (gun black, unit neither), blkempty (gun black, unit only emptied).
robz_crash_wreck_failed (robz_crash.inc) = the quiet wreck ran but the unit is not tagged destroyed; on a gun this
was always the cannon.inc destroy_energy_overload hold (review 3 F1). Note: robz_crash_wreck sets able exploded
before its death call, so a held wreck also passed every "able exploded" test.

- F1 robz_cf_out: tag cf_out in every branch (burnout too); a gun already sent is not sent twice; a gun emptied by
  a held wreck (nx_out, not destroyed) is wrecked again (robz_crash_wreck; robz_nx_burnout does nothing twice).
  destroy_energy_overload overload: cf_out passes. robz_cf_out_failed: nx_out without destroyed now counts as
  failed.
- F2 every path that can set the gun black calls the new cannon.inc event robz_cf_black (gun black -> robz_cf_out):
  break_armor_again after robz_rb_again (cannon block), the AT rifle rows (cannon.inc ~108), robz_rgb_late (cannon
  tail and robz_gun_bighit_hits.inc cannon block), robz_rl_wreck of robz_rocket_launchers.inc (found by the sim:
  nebelwerfer42 and 44m_buzoganyveto stayed alive with a black gun after the cook-off). Plus a watch on pierce and
  blast (robz_cf_black_watch: robz_cf_black after 0.1 s, alert robz_cf_black_live after 3 s, quiet while a launcher
  cook-off runs, tag rl_cooked). robz_redblack.inc itself is not changed; the event exists on gun units only, so
  tanks and cars are unchanged (torn-off parts still end black, wear pools unchanged).
- F3 part trail (was body): 37mm_flak_36 lafet1, 2cm_flakvierling38 lafet1, 2cm_flak38 lafet1-3; part trail
  declared. lafet (37mm, flakvierling) and 2cm_flak38 lafet4-5 stay body. Sim: these trail rows go red, never
  black, unit alive.
- F4 cf_pc only when the piercing round is a known shell (not bullet; shell, gun, weapon, mrl, fg). A round with
  no known tag keeps robz_cf_blast_unknown.
- Low, mount volumes (new lines last in each entity, link check CFIX\f3\link: NOPART 132 -> 116):
  trail: 44m_buzoganyveto stanina; type_97_150mm stoika; maxim_1910_30 stanina; ml_3_inch_mk_ii stan; pm_38,
  pm_38_vet, sgrw_42, sgrw_42_vet telega; sgrw_34, sgrw_34_vet stoika.
  body: t90_75m mount; 303_vickers_mki, 303_vickers_mkiv, type1_stan, type92_stan, type92_stan_mohpa turret (MG
  cradle box).
  No rule on purpose: 155mm_mle1917 peredok / peredok1 (the limber, not part of the gun); np_52k, np_52k_43,
  np_52k_43_guard susp_back / susp_front (suspension, rule C would add nothing: a hit there does nothing either way).
- Numbers after5 (3560 rows): black gun on a live unit 0 rows, on an emptied unit 0 rows, crew out only 0 rows;
  black = really destroyed in every class / threat / place cell. Alerts: robz_crash_wreck_failed 80 -> 0,
  robz_cf_black_live 0, robz_cf_out_failed 0, robz_cf_gun_kill_failed 0, robz_cf_blast_unknown 0;
  robz_cf_near_burst_held 621 -> 633 on the same 51 units (the new flak trail rows are no direct hit).

## 11. Review 4 fixes (2026-12-11, armour-sheets\review-2026-12-11\review-cannon-4.md)

Nothing has been run in the game, and nothing is committed. The script is CFIX\f4\apply-r4.js (log apply-r4.log).
Sims:
- CFIX\f4\r4sim.js, with output in f4\r4out and f4\r4-all.tsv (near-miss, bullet and AT rifle rows).
- CFIX\after6 (the split-column table is f4\summ-r4.tsv).

Both sims cover the same 61 units as after5. Contact (G3) is not simulated.

### What "small HE" means

There is one size ladder, and it is the existing small-HE window (cannon.inc robz_cf_sn_mark, with robz_frag.inc robz_frag_class):
- **Big: 150 and 203 classes.** This means gc_he150, gc_he203, or a burst with no class tag that gives 10.6 or more at the vehicle.
  - These open the near-miss window rz_nm of robz_nearmiss_cap.inc.
  - The first near miss leaves the gun red at most.
  - A later near miss can set the gun black, and that ends the unit.
- **105 class (gc_he105).** The first near burst is held by the cf_sn window. Later bursts are let through. This is unchanged from review 2.
- **Small: everything else.** Any round with energy over 0.0002 and no big or 105 tag. It is always held: the gun goes red at most and never black, unless it is a direct hit (rule E).

No near-miss window opens below the 150 class, so robz_cf_nm_gun never sees small HE.

### Fixes

- **G1, near miss on a gun.**
  - robz_nearmiss_cap.inc robz_nm_roll_gun is used only by the cannon block. Its 9 gun rows now call robz_cf_nm_gun (cannon.inc) instead of robz_nm_deg_h p(gun):
    - a working gun goes red;
    - a red gun stays red on the first near miss;
    - on a later near miss (rz_nm_1) a red gun goes black, and robz_cf_black then ends the unit.
  - Cars, tanks and the other roll defines are unchanged byte for byte.
  - The cannon block could not do this alone. A wrapper around robz_nm_apply would need to repair a black gun after the roll, and that repair was not trusted.
  - If gen_cap.js (wave27\H\r4) is run again, it must keep this change.
- **G2, bullets and AT rifles.**
  - Rifle and MG rounds (stuff bullet) on every gun unit never step the gun to black. This covers every bullet ammo file: pistol, SMG, rifle, MG, 12.7 mm and 13 mm HMG, and DShK, including AP and incendiary.
  - AT rifle rounds (stuff ptr or ptr20: ptr.ammo, ptr_fg.ammo, PTRD, PTRS, Type 97 20 mm) never step the gun to black on classes g1 to g4 and fixed (rgs_s1 to rgs_s5, or no class tag).
  - Class g0 (rgs_s0: MG stands, mortars, light launchers) keeps the AT rifle kill.
  - Two paths are changed:
    - **cannon.inc damage_cannon_process_pierce, the AT rifle rows.** On g0 the old rows still run (the big-hit destroy, and red to black at 0.5). Otherwise the gun can only go red.
    - **cannon.inc cannon break_armor_again.** robz_rb_again is skipped for the gun part when a bullet hits, or when an AT rifle round hits a gun that is not g0. Other parts and other rounds roll as before.
  - No other bullet path reaches black. robz_rgb_size needs shell_* tags and a bullet has none. The pierce rules A and B skip bullet, ptr and ptr20. The small-HE window does not apply to bullets.
- **G3, crush.** robz_crash.inc robz_crash_hit now calls robz_cf_black after `{component destroy}` when the part hit is the gun. Tanks and cars have no handler for this event, so the call does nothing there.
- **G4, rocket launcher cook-off.**
  - robz_rl_cook_try (robz_rocket_launchers.inc) now adds the tag rl_ckw for 8 s.
  - robz_cf_black_watch stays quiet only while rl_ckw is set, or when the unit was already sent (cf_out). Before, it was quiet whenever rl_cooked was set, and rl_cooked is never removed.
- **Low, alert.** robz_cf_near_burst_held is gone. The tag cf_held still marks the hold for 1.5 s.
- **Low, hard links.** The scratch entries in CFIX\beforemod and wave27\F\ovl2 that were hard links to mod files are now real copies (f4\unlink-scratch.js, 37 entries):
  - beforemod uses the cannonfix backup where there is one, and git HEAD otherwise;
  - ovl2 uses git HEAD.
  - editlib.js save() now refuses to write a mod file that has more than one link.
  - wave27\F\ovl3 still has 176 hard links to mod def files. They were not changed.
- **Low, robz_he_class_by_energy in the sim.**
  - On the he203 rows it comes from the sim input: the round is given as the shell only (bullet203.us.ammo), and the class tag gc_he203 sits on the gun files (203mm_gun, 203mm_m115, 183mm_bl72).
  - On the rifle and MG rows of 44m_buzoganyveto and nebelwerfer42 it comes from the launcher's own cook-off bursts (robz_rl_event), which carry no class tag [I]. These can also raise it in the game.

### Numbers

- **r4sim near-miss rows.** 976 rows: he75, he105, he150 and he203, at 3 m and 8 m, gun fresh or red, 6 seeds, 3 bursts each.
  - First near miss: 0 wrecks and 0 black guns.
  - A black gun on a live unit: 0.
  - pak40 with he203: the gun goes black and the unit dies on burst 2 (2 of 4 seeds in the trial).
- **r4sim bullet and AT rifle rows.** 753 rows with a ray: rifle, MG and PTRD at every part, 6 seeds x 10 hits.
  - Rifle or MG wrecks:
    - 44m_buzoganyveto, rifle and MG: the rocket tube cook-off, left as it is for the owner.
    - nebelwerfer42, MG on the tubes: the same cook-off path.
  - PTRD wrecks only on g0: maxim, maxim_1910_30, sg43_goryunov, vickers_mgun, ml_3_inch_mk_ii, sgrw_34 and sgrw_34_vet, plus the two launchers.
  - PTRD on pak40, zis3, bofors, 37mm_bofors, 76mm_m1909, 15_cm_sig33, mk10, 2cm_flak38 and 37mm_flak_36: 0 dead, gun red.
  - 219 rows found no ray. Most are MG stand gun or shield parts the sim cannot aim at.
- **after6 (3560 rows).**
  - 0 rows with crew out only, 0 with a black gun on a live unit, 0 with a black gun on an emptied unit.
  - Black still means really destroyed in every cell.
  - Changes from after5:
    - PTRD on gun, all units: 0.93 -> 0.28 (only g0 is left: MG 0.78, mortar 0.43);
    - rifle on gun: 0.27 -> 0.03 (only 44m_buzoganyveto);
    - aa, medium, heavy and unknown with PTRD: 0.
  - Alerts:
    - robz_cf_near_burst_held 140550 -> 0 (removed);
    - robz_cf_black_live, robz_cf_out_failed and robz_cf_gun_kill_failed: 0;
    - robz_he_class_by_energy 712 -> 727 (sim input and cook-off, see above).

### For the owner

- One rifle bullet can cook off the loaded 2 mm rocket tube of 44m_buzoganyveto and wreck it. This is left as it is.
- MG fire does the same to nebelwerfer42 in the sim (6 of 6 seeds within 10 bursts). It is the same rocket cook-off path, and it is not changed.

## 12. Review 5 fixes (2026-12-11, armour-sheets\review-2026-12-11\review-cannon-5.md)

Nothing has been run in the game, and nothing is committed. The scripts are in CFIX\f5:
- apply-r5.js (log apply-r5.log);
- unlink-all.js (log unlink.log, list unlink.tsv);
- volsim.js, r5sim.js and tr5.js (the sims).

### M2, hard links

- Every extra name of a mod file was in agent scratch under E:\arsenal-tmp. There were three sets:
  - wave27\F\ovl3, made by wave27\F\mirror.js (fs.linkSync);
  - CFIX\beforemod, made by CFIX\mkbefore.js (fs.linkSync, my before tree);
  - robz-deploy\2026-12-06_160242-stripped and _170237-stripped, under src\robz realism mod 1.31.0. These were made by the mod repo deploy step, build\deploy\strip.js line 255: fs.linkSync, with a copy only when the link fails.
- Each scratch name was replaced by a real copy: copy to <name>.cfix-new, remove the scratch name, then rename. After each one the script checks that the file ids differ and that the mod file kept its size and time.
- No mod file was opened for writing, renamed or removed.
- None of the beforemod entries still linked had a cannonfix backup. The changed files were already real copies, so the copies hold the current bytes.
- review5\links-now.txt ends in a cut line, so the whole mod tree was walked instead.
- Result:
  - 259442 scratch names were replaced, about 20.8 GB written to E: (12 TB free before and after).
  - Recount: 102336 mod files, 0 with more than one link (0 under resource\). No *.cfix-new temp files are left.
- The tool that makes these links:
  - build\deploy\strip.js in the mod repo is the live one. It should copy instead: it is a build script, so it is not changed here.
  - mirror.js and mkbefore.js are old scratch scripts and are not run again.

### M1, the 44m_buzoganyveto cook-off

- robz_rocket_launchers.inc, block robz_rl {on pierce}: a plain bullet (stuff bullet) now starts robz_rl_hit_round only through a volume tagged gun. That is the test before review 3. Other rounds keep the part test (component gun).
- What the sim shows (volsim.js, 6 seeds x 10 hits):
  - Rifle and MG at rocket_a00 or rocket_a01 still cook off 44m_buzoganyveto, 6 of 6.
  - The reason: the two rocket volumes carry {tags "gun"} (W1042 / W1043, already in git HEAD 809495198, before the cannon fix). `volume "gun"` tests the volume tag (modweb interaction/conditions.md), so the old test matched them too.
  - So this cook-off is not new reach from review 3. The review 3 part test only added part-gun volumes with no tag gun, such as gun2, and the sim could not aim at gun2.
  - Stopping the rifle cook-off needs a decision for the owner, either:
    - a def change (a thicker rocket volume, or a tag other than gun), or
    - no bullet cook-off at all.
- nebelwerfer42, aimed at volume gun (5 mm): rifle 0 cook-offs, MG 6, PTRD 6, he75 0 cook-offs (but 6 dead). This is unchanged.
- r5sim on every part (rifle, MG, PTRD and he75): no change outside the tube volumes.

### L1 and L2

- **L1.** robz_cf_held has a new alert, robz_cf_held_dh_late. It fires when the direct-hit mark cf_dh is set 0.1 s after a hold. There is one timer per window with a hold, and it has a row in robz-script-alerts.md.
- **L2.** The cannon.inc header alert list and the pierce comment now mark robz_cf_near_burst_held as removed in review 4.

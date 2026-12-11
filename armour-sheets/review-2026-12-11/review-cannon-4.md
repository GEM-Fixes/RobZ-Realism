# Cannon fix: fourth review (2026-12-11)

I checked the worker's answers to review 3 (notes section 10) with my own runs and seeds. I changed no mod file.
My tools and outputs are in E:\arsenal-tmp\wave28\CFIX\review4:
- link.js: volume-to-part links.
- tally3.js (seeds 3001+), nm4.js and nmwhy.js (seeds 2001+), tags4.js: sim runs.
- hyg.js: hygiene check.

In my runs, "dead" now means tag destroyed only. HELD means the unit ends with nx_out but is not destroyed.

## Verdict

| Item    | Result                                                                                       |
|---------|----------------------------------------------------------------------------------------------|
| F1      | HOLDS: 0 held wrecks, no double wreck, and the small HE hold is intact.                     |
| F2      | Listed paths HOLD. FAILS on two paths it does not cover (G1, G3), and changes kill rules (G2). |
| F3      | HOLDS: the flak drawbars and arms are part trail; beds and sides stay body.                 |
| F4      | HOLDS: cf_pc is set only for known shells (not bullets).                                     |
| Mounts  | HOLDS: 116 volumes with no part (was 132); each one of the 16 left the planned way.          |
| Vehicle | HOLDS: the new event exists only in cannon blocks; cars and tanks reach no handler (silent no-op, INT-04). |
| Hygiene | HOLDS: 186 pairs, 0 line-ending, 0 high-byte, 0 apostrophe changes; canister untouched; mk10 edit kept. |

## F1: robz_cf_out (cannon.inc:1763-1797, 2070-2084)

Code review:
- Order of robz_cf_out:
  1. destroyed: skip.
  2. cf_out (inside 1 s): skip.
  3. nx_out: add cf_out, then robz_crash_wreck. That macro has its own "not destroyed" test.
  4. able exploded: skip.
  5. MG rows (cf_sw, mgun_tripod): add cf_out, call explosion.
  6. Otherwise: add cf_out, robz_nx_burnout.
- So a second robz_cf_black (from the 0.1 s watch after a robz_rb_again call) cannot send the gun twice.
- The destroy_energy_overload overload now passes cf_out.
- The 1 s check alerts on nx_out without destroyed.

AP75, 16 seeds x 6 hits per case:

| Unit        | Part       | Dead | Black | Held | Black, unit live |
|-------------|------------|-----:|------:|-----:|-----------------:|
| pak40       | shield     | 12   | 12    | 0    | 0                |
| pak40       | body       | 15   | 15    | 0    | 0                |
| pak40       | turret     | 13   | 13    | 0    | 0                |
| 37mm_bofors | wheelright | 13   | 13    | 0    | 0                |
| 37mm_bofors | turret     | 15   | 15    | 0    | 0                |
| 76mm_m1909  | wheelr     | 11   | 11    | 0    | 0                |
| 76mm_m1909  | body       | 10   | 10    | 0    | 0                |
| bofors      | trail      | 13   | 13    | 0    | 0                |
| bofors      | body       | 12   | 12    | 0    | 0                |

robz_crash_wreck_failed: 0 in all of these. The legs and wheels alone (standl, wheelleft) give 0 black and 0 dead.

Small HE (rules C and E), 12 seeds x 6 hits each, no black gun and no death in any case:
- pak40, he37, he50 and he75: shield, standl, wheelleft.
- 2cm_flak38, he37 and he75: the new trail, wheelr, shield.
- 37mm_flak_36, he37 and he75: trail, wheelr.
- degtyarev_stan, he37, he75 and ap37: shield, trail.

cf_out is only set inside robz_cf_out, and every caller first tests that the gun is already black. A small HE near
burst cannot set the gun black on the cannon paths: robz_cf_held only breaks the gun, robz_rb_again is held by
cf_sn, and robz_frag only breaks. So the cf_out pass is not a way round the hold.

## F2: black gun paths

The listed paths call robz_cf_black. All are inside cannon blocks:
- break_armor_again (cannon.inc:361);
- the AT rifle rows (cannon.inc:118);
- robz_rgb_late (cannon.inc:2024 and robz_gun_bighit_hits.inc:112, block "cannon" from line 101);
- robz_rl_wreck (robz_rocket_launchers.inc:273).

The watch runs on pierce and blast_hit (cannon.inc:2042 and 2048).

Vehicles:
- bm13, bm8-48, np_bm31, as423 and 3ro are block car; karlthor is block tank.
- None has tag cannon, so the robz_cf_black call in robz_rl_wreck finds no handler there. A missing handler is a
  silent no-op (limits INT-04).
- Only nebelwerfer42 and 44m_buzoganyveto (tag cannon) reach the new handler.

**G1 (High): a big HE near miss leaves a black gun on a live unit, with no alert.**
- robz_nearmiss_cap.inc robz_nm_roll_gun steps the gun with robz_nm_deg_h, then robz_nm_break:
  - a working gun turns red;
  - a red gun turns black.
- The near miss blast_hit is taken by robz_nearmiss_cap.inc:628. The cannon tail blast_hit overload (the watch)
  does not run; trace: nmwhy.js pak40 he203 d 3.
- he203 at 3 m, 3 bursts each:

  | Unit       | Start     | Result                                                        |
  |------------|-----------|---------------------------------------------------------------|
  | pak40      | gun red   | gun black on burst 1 in 5 of 6 seeds; not destroyed, no nx_out, no alert |
  | pak40      | gun fresh | gun black on burst 2 in 2 of 6 seeds; unit live                |
  | 76mm_m1909 | gun fresh | gun black on burst 2 in 2 of 4 seeds; unit live                |

- Calling robz_cf_black here would wreck a gun that was red before on its first near miss. That breaks the
  near-miss rule ("not wrecked immediately"; robz_nearmiss_cap.inc header: a first near miss never knocks out).
- It needs a decision. My advice: on gun units, near-miss steps stop the gun part at red, and the only near-miss
  death stays the hull knock-out (robz_nm_hull_gun).

**G2 (Medium, needs an owner decision): F2 turns every black barrel into a whole-unit kill.**
The black-barrel paths were already there; F2 now ends the unit on them. after3 against after5, part gun:

| Threat         | Units      | Before (after3)                         | Now (after5)                          |
|----------------|------------|-----------------------------------------|---------------------------------------|
| PTRD AT rifle  | see below  | barrel black after 2-4 hits, unit alive | unit wrecked after 2-4 hits (0.96-1.0) |
| Rifle (Kar98k) | see below  | barrel black, unit alive                | unit wrecked after 4-9 bullets        |

- PTRD units: pak40, zis3, bofors, 76mm_m1909 (+ _bul, _fin), 15_cm_sig33, 37mm_bofors, 2cm flak, mk10,
  dshk_stank.
- Rifle units: maxim, maxim_1910_30, ml_3_inch_mk_ii.

- Rule A says an AP kill is fair when the gun is hit hard. A 14.5 mm round on a 75-150 mm barrel is not hard.
- For MGs and light mortars a rifle kill may be acceptable, but rule A should decide it.
- Proposal: only rule A tiers (robz_cf_gun_hit) and a big direct hit (rgb) may end a towed gun. The AT rifle and
  rifle rows (cannon.inc:105-116, robz_rb_again under bullets) stop at red for gun classes g1 and up.
- Also new in after5: a single rifle bullet wrecks 44m_buzoganyveto. The bullet pierces the 2 mm loaded rocket tube,
  which cooks off, then robz_rl_wreck. This is the launcher cook-off rule (N-511) working, now ending in a wreck.
  Please confirm that a rifle round is meant to cook off a loaded tube.

**G3 (Medium, [I]): contact.**
- robz_crash_hit (robz_crash.inc:202-210) sets the struck part black with `{component destroy}`. It wrecks only when
  the volume is body.
- A vehicle driving into the barrel therefore leaves the gun black. There is no pierce or blast, so no watch runs:
  a black gun with a live unit and no alert.
- Not simulated (the sim has no contact). Fix: call robz_cf_black after that destroy on gun units, or add the watch
  to {on contact} in the cannon block.

**G4 (Low): rl_cooked hides the stuck-gun alert for good.**
- rl_cooked is never removed (robz_rocket_launchers.inc:186), so after a cook-off robz_cf_black_live stays quiet
  for the rest of the game, not just for the 7.5 s cook-off.
- robz_cf_out_failed still covers a failed wreck once robz_cf_out runs, so the risk is small.
- Fix: quiet only while a timed tag (for example rl_ckw, removed after 8 s) is set.

## F3, F4 and mount volumes

- My link.js run: 210 defs, 1750 volumes linked to a part, 116 with no part, 86 component overrides. The override
  list is the same as in review 3.
- F3: 2cm_flak38 lafet1-3 (def:126-128), 37mm_flak_36 lafet1 (def:127) and 2cm_flakvierling38 lafet1 (def:187)
  are trail. lafet, and 2cm_flak38 lafet4-5, are body. Part trail is declared.
- The 16 no-part volumes from review 3 are all gone, as listed in section 10. Sample checked:
  - trail: maxim_1910_30 stanina, sgrw_34 stoika, pm_38 telega, 44m_buzoganyveto stanina;
  - body: t90_75m mount, type92_stan turret, 303_vickers_mki turret;
  - the flak defs above.
- No new no-part volumes.
- No rule on purpose: 155mm_mle1917 peredok (limber) and np_52k susp. Accepted.
- F4: pierce sets cf_pc only for stuff shell, gun, weapon, mrl or fg (cannon.inc:2033-2039). A bullet or an
  unknown round leaves the alert live. Holds.

## Other

- **Low, alert noise.** robz_cf_near_burst_held fires on every small HE hit on a shield, trail or leg: 72 of 72
  hits in my runs, 633 in after5. That is the designed outcome, not an unexpected case, so the alert hides real
  holds. Make it once per unit, or skip it when the struck volume is a rule C / shield volume.
- **Low, tooling.** Some live mod scripts are hard links shared with the before snapshot and an old overlay:
  - cannon.inc: E:\arsenal-tmp\wave27\F\ovl2.
  - robz_gun_bighit_hits.inc: CFIX\beforemod and wave27\F\ovl2.

  Every edit to the mod also changes those copies. A "before" sim built from CFIX\beforemod is not a before.
- **Low, sim.** The he203 and some rifle rows raise robz_he_class_by_energy in the sim. Check whether this comes
  from the sim's round input or from a missing class.

## Hygiene

- 186 pairs (184 files in backups\cannonfix, plus mk10 and mk10_single): 0 line-ending changes, 0 cp1251 byte
  changes, 0 apostrophes.
- Every round-3 file has a backup there: cannon.inc, robz_gun_bighit_hits.inc, robz_rocket_launchers.inc, the flak
  defs and all the mount defs.
- Comments read "2026-12-11 owner:" with the quote, "(cannon review 3, ...)" and "Was:".
- Canister sub-mod: git status empty for its folder, no stash, no file newer than 2026-12-05.
- mk10_single.def still differs from its backup, so the edit is in place.

## Fix orders by severity

1. **High, G1.** Near-miss steps on gun units:
   - stop the gun part at red in robz_nm_roll_gun, or route the black step to a hull knock-out roll;
   - do not wreck on a first near miss;
   - add robz_cf_black_live coverage for near misses (the watch never runs there).

   Owner or coordinator decision.
2. **Medium, G2.** Decide whether AT rifle and rifle hits may end a towed gun.
   - Proposal: the AT rifle rows and the bullet break_armor_again roll stop the gun at red for classes g1 and up.
   - Only rule A tiers and rgb big hits turn it black.
   - Confirm the rifle cook-off of loaded launcher tubes (44m_buzoganyveto).
3. **Medium, G3.** Contact: send a gun set black by robz_crash_hit to robz_cf_black (cannon block only), with an
   alert row.
4. **Low, G4.** Time-limit the rl_cooked quiet window.
5. **Low.**
   - Lower the noise of robz_cf_near_burst_held.
   - Break the hard links of the CFIX\beforemod and ovl2 copies before the next before/after sim.
   - Check robz_he_class_by_energy in the sim.

# Cannon fix: third review (2026-12-11)

I checked the worker's answers to review 2 with my own runs, not the worker's copies. I changed no mod file.
My tools and outputs are in E:\arsenal-tmp\wave28\CFIX\review3:
- link.js: volume-to-part link in engine order (last {component} wins, first-tag part match).
- tally3.js, fin3.js, why3.js: armorsim traces using seeds 1001+, not the worker's seeds 1..N.
- hyg.js: hygiene compare against every file in backups\cannonfix (183 pairs).

## Verdict

| Item | Result                                                                                       |
|------|----------------------------------------------------------------------------------------------|
| H1   | HOLDS. nebelwerfer42 trail lines are the last write; no volume loses its part to line order. |
| H2   | HOLDS for part gun. The volumes left without a part are correct to leave.                   |
| H3   | MG half HOLDS. The general claim FAILS: black guns with a live unit remain on towed guns (new F1, F2). |
| M1   | HOLDS for the MG legs. Lafet = body is right for the platform, wrong for the drawbars (F3).  |
| M2   | HOLDS: no run ends with the unit dead and the gun not black. But most of those "dead" units are not destroyed (F1). |
| Low  | Mostly safe. cf_pc is set by bullets too and hides an unknown round that pierces (F4).      |
| Hyg  | HOLDS. CRLF, cp1251 and apostrophes clean; comments dated; canister untouched; mk10 edit kept. |

## H1: line order

My link.js run over 210 defs found:
- 2365 volumes; 1734 linked, 132 with no part (was 174), 499 with no bone.
- 86 component overrides.

Every override is in the intended direction:
- body -> trail on the 31 MG defs, bl6, bofors, type4_75mm(_elite), type41, swg41 and nebelwerfer42.
- turret -> trail on 155mm_mle1917.
- wheelX -> wheelX2 from vehicle.ext:57 on bofors and type4. These end on a declared part (ok).

nebelwerfer42 body1 and body2 end on part trail (def:122-123, after the volumes.inc:54 macro). No row anywhere
ends on a part other than the one its latest fix line names. 42 NOPART rows from review 2 are gone. There are no
new ones.

## H2: volumes left without a part

- The six *_stan_fix defs and mg34_tower now link their gun volume to part gun.
- bofors wheelleft and wheelright, and pak44 standl and standr: no part. Both names are in the rule C name lists
  of robz_cf_pierce (cannon.inc:1875-1910) and of bullet_hit (1926-1961). They can never kill the gun and are never
  a direct hit. Leaving them is right. The only cost is that the wheel or leg can never turn red (a data gap, not a
  rule hole).
- isuzutx40_mort sticky: component sticky_body is the truck's sticky-bomb volume, not a gun part. No rule applies.
  Right to leave.
- Other silent no-part volumes. A shell through any of these does nothing: no rule A, no rule B roll.
  - MG cradle "turret" boxes on type92_stan, type92_stan_mohpa, type1_stan, 303_vickers_mki and 303_vickers_mkiv.
  - Mounts and carriage parts: t90_75m mount, 44m_buzoganyveto stanina, maxim_1910_30 stanina, type_97_150mm
    stoika, sgrw_34 stoika, pm_38 telega, sgrw_42 telega, ml_3_inch_mk_ii stan, np_52k susp_front and susp_back,
    155mm_mle1917 peredok.

  They fail safe (they never kill), so this is Low. It is still a gap against rule B (a carriage hit rolls).
  See fix order 6.

## H3: robz_cf_out and the small HE hold

The MG half holds:
- cf_out is set only inside robz_cf_out (cannon.inc:1763-1764).
- robz_cf_out is reached only from robz_cf_gun_kill (:1783).
- robz_cf_gun_kill is reached only from the rule A and rule B pierce rolls (:1819-1845).
- robz_cf_pierce returns first for stuff bullet, ptr, ptr20, fg and throwable (:1862-1866).

So a small HE strike on a shield cannot set cf_out. cf_out lives for 1 s, and only on a gun already black.

My runs, 12 seeds x 6 hits each, threats ap37, ap75 and ap122:
- degtyarev_stan and dshk_stank: shield only, no black gun, no death.
- maxim_1910_30: the ray goes shield>gun; 12/12 black and dead; never black with a live unit.
- after3: no MG shield row with small HE has a unit destroyed.

It FAILS for towed guns. Two paths still leave a black gun on a live unit:

**F1 (High): the quiet wreck is held.**
- robz_cf_out on a non-MG gun runs robz_nx_burnout, then robz_crash_wreck.
- robz_crash_wreck calls destroy_energy_overload (robz_crash.inc:98).
- The cannon overload of destroy_energy_overload (cannon.inc:2011-2019) holds that call when cf_sn is open and
  cf_dh is not set. It has no cf_out pass; only the explosion overload got one.
- The burst of an AP shell opens cf_sn (comment at :1713). A shell that entered through a shield, wheel or trail
  sets no cf_dh. So:
  1. The crew is thrown off.
  2. able exploded is set to 1.
  3. Tag nx_out is set.
  4. The entity is never tagged destroyed.
- robz_crash_wreck_failed fires in my runs:
  - pak40 shield: 14 of 14 black runs.
  - 37mm_bofors wheelright: 16/16.
  - 37mm_bofors turret: 15/15.
  - 76mm_m1909 wheel: 11/11.
  - bofors trail: 11/11.
- The worker's own after3 has robz_crash_wreck_failed in 80 rows over 17 defs. Notes section 9 does not explain it.
- robz_cf_out_failed stays quiet, because able exploded passes its 1 s check (:1772-1773).
- Result: a gun with a black gun part and an empty, undestroyed hull that can be crewed again and maybe repaired.
  That is not "out of the fight for good".
- The worker's "unit dead" counts nx_out, so the 0.45 / 0.9 death shares overstate real wrecks.

**F2 (High): red to black without a wreck call.**
- pak40, AP75, my seeds:
  - body: 6 of 16 runs end with the gun black, no nx_out, no destroyed tag and no alert.
  - turret: 2 of 16 do the same.
- Trace, seed 1002 on body: the gun was red from hit 1 and turned black on hit 3. No robz_cf handler ran.
  - Hit 3 ran break_armor_again@cannon.inc:353, then robz_rb_again (robz_redblack.inc:82-88).
  - That branch rolls 0.2 on the gun when cf_sn is not open (the gun is reached by the AP burst's blast) and
    destroys it with robz_rb_cur.
  - It never calls robz_cf_out.
- The same "gun destroyed with no robz_cf_out" holds for:
  - robz_rgb_late (robz_gun_bighit.inc:141-159);
  - the AT-rifle barrel row (cannon.inc:108).
- Inference [I]: robz_rb_again is the only gun-capable handler in hit 3's list; robz_frag_part is red only.

## M1: MG legs and flak lafet

Eight MG defs sampled: mg34_lafette, dshk_zenit, besa_stan, zb53_stan, mg42_stan, browning_stan_fix, type92_stan and
sg43_goryunov. Each declares part trail, and its leg volumes end on trail by a def line below every earlier write.
sg43_goryunov has wheels, not legs, and needed no change.

In this script, body is the carriage part: component body -> robz_cf_carr_once (rule B, :1914), and body is a
direct-hit part in bullet_hit (:1966). The flak lafet volumes are not all carriage:
- 37mm_flak_36:
  - lafet is the trailer bed (45x33x17). Body is right.
  - lafet1 is a long thin box (40.6 x 5.6 x 8) at x -44 on the lafet bone: the drawbar.
- 2cm_flak38:
  - lafet1 (x -35) is the drawbar end.
  - lafet2 and lafet3 are small side arms.
  - lafet4 and lafet5 are the trailer sides.
- 2cm_flakvierling38: lafet and lafet1 are the same split as on 37mm_flak_36.

**F3 (Medium):** with part body, small HE on a drawbar or arm counts as a direct hit (rule E), and an AP through it
rolls rule B. A drawbar or outrigger arm is a trail leg, so it belongs to rule C and part trail. Keep body for the
bed and frame boxes.

## M2: units dead with the gun not black

AP75, 16 seeds x 6 hits per part on bofors, 37mm_bofors, 76mm_m1909 and pak40:
- DEAD_GUN_NOT_BLACK = 0 everywhere.
- The unit never died before the gun turned black.
- Hits that end on a leg or wheel alone: no black, no death (rule C holds):
  - bofors standl and standr, wheel2;
  - 37mm_bofors standl and standr, wheelleft;
  - pak40 stands and wheels.

Deaths through rule C parts come only from rays that go on into the carriage:
- 37mm_bofors wheelright>body>wheelleft;
- 76mm_m1909 wheelr>body>wheell;
- pak40 shield1>shield>body;
- bofors trail rays that cross body.

Geometry:
- 76mm_m1909 body is a 12.7 x 9.4 x 18.3 box on the body bone between two wheels of radius 9. A side shot through
  the hub crosses the axle and the cradle.
- 37mm_bofors body is a mesh polyhedron.

Both are plausible carriage hits, not oversized boxes. M2 holds, apart from F1 (those deaths are held wrecks).

## Low: the cf_pc quiet window

cf_pc is set on every pierce (:1989) before the stuff exits in robz_cf_pierce, so rifle bullets and PTR set it too.
A held near burst inside a pierce's own 0.5 s window is the designed case and is fine to keep quiet.

**F4 (Low):** robz_cf_blast_unknown exists to catch a round with no known tag. A modded AP-HE or other unknown round
always pierces before it bursts, so it now never alerts. Any bullet pierce also hides a real unknown blast for 0.5 s.

## Hygiene

- 183 pairs (the 181 files in backups\cannonfix, plus mk10 and mk10_single against modelfix): 0 EOL changes,
  0 high bytes added or removed, 0 apostrophes.
- The round-2 comments are dated "2026-12-11 owner:" with the owner quote and "Was:".
- Round-2 backups are under backups\cannonfix, including cannon_mgun_1.ext, mg34_lafette, 37mm_flak_36 and
  type92_stan_mohpa. No .bak, .orig or undo files were found inside the mod.
- Canister sub-mod: git status is empty for that folder, no stash, no file newer than 2026-12-05.
- mk10_single.def still differs from its backup, so the edit is in place and no build script ran.

## Fix orders by severity

1. **High, F1.**
   - Set cf_out in every branch of robz_cf_out, including the robz_nx_burnout branch.
   - Add `else tagged "cf_out" {inherited}` to the destroy_energy_overload overload (cannon.inc:2013).
   - Keep the remove at :1771.
   - Then robz_crash_wreck_failed must be 0 in a rerun of after3, and the death shares must be re-read as
     destroyed only.
2. **High, F2.** Route every gun black on a "cannon" unit to robz_cf_out:
   - robz_rb_again gun branch (robz_redblack.inc:84-88);
   - robz_rgb_late (robz_gun_bighit.inc:141-159);
   - cannon.inc:108.

   For example, a guarded call after each destroy, only for units of the cannon class, and only when the
   destroying hit is not a small HE near burst. Add an alert robz_cf_black_live: gun black, and 1 s later the unit
   is neither destroyed nor exploded. Add its row to robz-script-alerts.md.
3. **Medium, F3.** Flak drawbars and arms to part trail:
   - 37mm_flak_36 lafet1;
   - 2cm_flakvierling38 lafet1;
   - 2cm_flak38 lafet1 to lafet3.

   Keep body for the beds and sides. Check each box by its shape before moving it.
4. **Low, F4.**
   - Set cf_pc only for shells: skip stuff bullet, ptr and ptr20.
   - Keep robz_cf_blast_unknown live when the piercing round itself had no known round tag. One tag set in the
     pierce from the same stuff list is enough.
5. **Low, notes.**
   - Explain robz_crash_wreck_failed in the after3 rows, or confirm it reaches 0 after fix 1.
   - State that "unit dead" in summ-r2 counts nx_out.
6. **Low, data gap (rule B coverage).** Give part trail or body to the silent no-part mount volumes listed under H2:
   - the MG cradle turret boxes: type92_stan, type92_stan_mohpa, type1_stan, 303_vickers_mki and 303_vickers_mkiv;
   - stanina, stoika, telega, susp and mount.

   Or record each one as no rule, on purpose.

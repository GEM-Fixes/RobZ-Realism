# Blast fix, build b: steps 2, 3, 4 and 6 (third wear pool, rear trace, floor rule, fixed-share wear)

| item     | value                                                                                                   |
|----------|---------------------------------------------------------------------------------------------------------|
| date     | 2026-12-10                                                                                              |
| status   | built, not run in the game                                                                              |
| plan     | robz-blast-fix-plan.md, steps 2, 3, 4 (option A) and 6 (option A); steps 1 and 5 are another job        |
| owner    | "Step 2 just add handling for else side into a generic 3rd wear pool", "6 option a",                    |
|          | "Do all steps and test at end"                                                                          |
| files    | set\interaction_entity\tank\safeties\safety_pool.inc 347 -> 951 lines                                   |
|          | set\interaction_entity\tank\safeties\safety_modules.inc 189 -> 209                                      |
|          | set\interaction_entity\tank\general_scripts_defines.inc 1748 -> 1766                                    |
|          | set\interaction_entity\tank\safeties\safety_fire.inc 733 -> 739                                         |
| backups  | E:\RobZ Realism\backups\blastfix-2026-12-10\b\ (before any change; tank.inc copied, not changed)        |
| edit     | E:\arsenal-tmp\wave26\blastfix\b\edit.js (latin1, anchors once each, CRLF kept)                         |
| probes   | E:\arsenal-tmp\wave26\blastfix\b\after\ (tools/armorsim, 20-40 runs per row, seed 1)                    |
| tags     | [V] read in a file or the engine source, [I] inferred, [T] needs a game run                             |

All paths below are under `resource\set\interaction_entity\tank\` unless named in full.

## 1. Step 2: a third (side) pool

Before: safety_pool.inc robz_pool_direct sent left, right, top and bottom direct hits to the rear pool (O1); a blast
went to front or rear by position only; robz_pool_part (old :241-256) knew only body, turret, mantlet and engine, so a
first volume like the Pz IV H skirt (shieldl3) or the front fitting detail7 fed no pool.

Now:
- Pool ps_1 .. ps_10, same 10 steps, same bands, same caps, knocks the tank out at 10 the same way (robz_pool_ko).
  Measured on the rear rung (sg_hit_rear / sg_blast_rear): no side rung exists, safetygen writes none.
- robz_pool_direct (safety_pool.inc:786): left, right, top, bottom -> sg_h_side -> robz_pool_apply_side (:255).
- {on blast_hit} (:827): a first volume that is a named side fitting (sg_sv) wears the side pool; front and back by
  position as before (a blast has no left or right side, INT-07).
- robz_pool_part (:702): new rows after component "engine": tracks, wheels, gun and inner volumes stay without pool
  (silent); about 44 named side fittings (shieldl1-10, shieldr1-10, shield_left/right, zipl/zipr, strutl/strutr,
  filterl/r, wing*) set hull + sg_sv; any other plate (`volume_armored`: detail7, shield, box, cover ...) counts as
  hull by the hit face; an unarmoured volume in no list reaches the alert robz_pool_volume_unknown.
- safety_modules.inc:190-209 robz_modules_side: the rear rules (turret fittings + ring, hull fittings + suspension,
  engine fittings + engine d sure / h 0.5) [I, owner to check].
- safety_fire.inc:287 (robz_fire_step8, a define nothing calls today) and :396 (robz_fire_engine_pierce) read ps_ too.

## 2. Step 6: fixed share per hit (option A)

Before (old :200-227): f1 0.05, f2 0.15, f3 0.30, l1 0.5 chance of a whole step; step 9 to 10 sure.
Now (apply defines :216, :235, :255; generated defines :273-695):
- f1 / f2 / f3 / l1 add 1 / 3 / 6 / 10 twentieths of a step (0.05 / 0.15 / 0.30 / 0.50); l2 / h / d add 1 / 2 / 3
  whole steps as before. Caps kept (that is the small-round cap of today): f bands stop at 8, l1 and l2 at 9, h and d
  can reach 10. No other small-round cap exists in the code.
- Dice only for the last step: robz_pool_last_<pool> rolls 0.5 once per hit (sg_lr); a miss leaves <p>_hold and the
  next due step is sure. So the knock-out comes on the hit that reaches it or the next heavy hit [I, 0.5 my pick].

Stored form, per pool (entity tags, no flag name; flag table unchanged at 118 of 128):

| pool  | whole step     | share of the next step (twentieths) | last-step hold |
|-------|----------------|-------------------------------------|----------------|
| front | pf_1 .. pf_10  | pfq_1 .. pfq_19                     | pf_hold        |
| rear  | pr_1 .. pr_10  | prq_1 .. prq_19                     | pr_hold        |
| side  | ps_1 .. ps_10  | psq_1 .. psq_19                     | ps_hold        |

Value of a pool = step + q/20. A share at or above the cap is not added.

## 3. Step 3: the rear weakness, traced

| row                  | what the trace shows                                           | plan case                   |
|----------------------|----------------------------------------------------------------|-----------------------------|
| T-70, 75 mm HE, rear | the burst core (E 4.03) pierces body1 rear, 15 mm, own burst   | real plate defeated: kept   |
|                      | of the direct hit -> break_armor blast body -> mp_destroy      | (plate 15 mm)               |
| Pz IV H, 75 mm, rear | the 20 mm rear holds; band d from sg_hit_rear each hit         | none: it is the plate-ratio |
|                      | (rung sgr_20 against 75 mm HE, r over 1), 3 steps              | rule already                |

- T-70 rear plate: 15 mm in the current def (t70.def comment: rear plates 15 from GoH engine1; was 25). OLD 1.30.10
  had 25. Source check of the 15 is open (def data, not my file). No change.
- The rear pool does not kill by shell class alone: sg_hit_rear is the same rung-against-class table as the front.
  It conflicts with the target of 8-15 hits in the plan table; owner to choose (rung or band table, safetygen).
- The engine rule robz_mod_engine already means "cannot move" (engine destroy + fullstop), not "tank out".

## 4. Step 4: floor rule (option A)

Before (general_scripts_defines.inc old :1618-1636, :1673-1678): any blast that defeats a body plate rolls 0.5 per
seat and calls mp_destroy (the wreck).
Now:
- break_armor (:1624-1640) and break_armor_again (:1683-1691) call robz_pool_floor_test (safety_pool.inc:870). It
  sets sg_gb for a unit of a pool class unless: a shell, rocket or bomb hit this vehicle in the last 0.2 s (sg_bh, set
  in robz_pool_direct, so the own burst of a direct hit keeps the old rows), stuff "mine" (antitank.mine,
  s_mine.antipersonnel.mine: the mine path is not touched), stuff "lunge_mine", "grenade", "dynamite",
  "dynamite_ladung", or the vehicle burns (cook-off).
- With sg_gb: robz_pool_floor (:890) wears the nearer pool with band h unless this blast layer already wore one
  (sg_lw): side pool if the layer met a side fitting first, else front / rear by position; then crew 0.25 per seat,
  once per burst. robz_pool_floor_hold (:914) holds body_break for 0.2 s (no kill credit from stat_break of
  vehicle.inc) and {on break} (:1698-1703) repairs the body part the engine breaks right after, with an empty line
  in place of the hull-broken line [T: repair inside {on break}].
- The 10 mm floor stays. Limit: the script cannot tell the floor from the rear plate (a blast has only front or back,
  INT-07), so any body plate defeated by a ground burst takes this rule.

## 5. Probes (simulator, NEW before = robz-he-compare-test-results.md)

| row                                   | NEW before          | now                                         |
|---------------------------------------|---------------------|---------------------------------------------|
| S5 Pz IV H 105 mm side, pool          | 0 after 10 hits     | ps 3 / 6 / 9 / 10 at hits 1-4               |
| S5 T-70 75 mm side (turret)           | 0                   | ps 3 per hit, out 4 / 5 / 5 (pool full)     |
| S5 T-70 75 mm side (hull, aim body1)  | 0                   | 0: the track is the first volume (no pool)  |
| S4 Pz IV H 105 mm side                | 4 / 4 / 4           | 3 / 3 / 3 (engine, hull)                    |
| S4 Pz IV H 105 mm turret, front       | never               | never: the ray meets the gun first          |
| S4 Pz IV H 105 mm turret, side        | -                   | 1 / 1 / 1 (engine); ps 3 per hit            |
| S4 Tiger 150 mm front                 | 1 / 4 / 14          | 1 / 3 / 12, hull broken (own burst)         |
| S4 Tiger 150 mm turret side           | never               | 1 / 2 / 2                                   |
| S4 Tiger 150 mm side, aim body1       | never               | never: the track is the first volume        |
| S4 T-70 75 mm rear                    | 1 / 1 / 1 hull      | 1 / 1 / 1 hull (real 15 mm plate, kept)     |
| S4 Pz IV H 75 mm rear                 | 4 / 4 / 4 pool      | 4 / 5 / 5 pool (last-step dice)             |
| S4 Pz IV H 75 mm front, 30 hits       | never, pool 0       | never, pf 9 at hit 20 (detail7 now counts)  |
| S6 Pz IV H 150 mm 1 m behind          | 100 % out           | 0 % out, pr 3                               |
| S6 Pz IV H 150 mm 1 m beside          | 0 %, no wear        | 0 %, ps 3                                   |

The Tiger front spread is not the pool: the out is the own burst of the direct hit breaking body1 (old rows, kept,
the shell hit the vehicle). The front centre ray lands on a face the simulator calls neither front nor back, so it
now wears the side pool (it wore the rear pool before; same rung).

## 6. Alerts (new rows for robz-script-alerts.md section 6)

| name                       | where                               | when                                 | cost      |
|----------------------------|-------------------------------------|--------------------------------------|-----------|
| robz_pool_volume_unknown   | safety_pool robz_pool_part          | first volume unarmoured, in no list  | free else |
| robz_floor_no_side         | safety_pool robz_pool_floor         | floor rule, no side and no front or  | free else |
|                            |                                     | back position: no wear               |           |
| robz_floor_break_missing   | safety_pool robz_pool_floor_hold    | hold set, no hull break in 0.2 s;    | one timer |
|                            |                                     | the hold is undone                   |           |
| robz_module_volume_unknown | safety_modules robz_modules_side    | side wear event with no part tag     | free else |

## 7. Checks

From C:\dev\as64\src, before and after: ialint (whole mod, --game AS2 install) 8 findings both, same list; sdllint
same output; check --fast: same findings, verdict LOADS_STATIC both. Outputs: E:\arsenal-tmp\wave26\blastfix\b\chk\.

## 8. Open points

- In the game [T]: the floor rule end to end (repair inside {on break}, no kill credit, the 0.2 s windows), a mine
  under the hull still lethal, an S6 burst behind, a side hit on a skirt.
- Owner picks [I]: last-step chance 0.5; floor wear band h; floor crew roll 0.25; side module rules = rear rules;
  side pool on the rear rung.
- Gun hits feed no pool (owner rule "move the mantlet to gun group"): the Pz IV H turret-front row stays "never".
- The alert robz_pool_volume_unknown may show for unarmoured helper volumes not in the lists; add names if it does.
- 2026-12-30: `volume_armored` never worked here. The engine reads only the worn armor of a man with it (eInventoryHolderArmor.cpp:122),
  so every plate not named gave the alert and no wear. All names are in the lists now; do not use this test for vehicles.
- robz_karl.inc:209-227 (not this job) reads pf_ and pr_ only: add the same rows for ps_ (rk_s6 at ps_6-10, rk_s4 at
  ps_4-5, rk_s2 at ps_2-3).
- Tools (not edited): tools/armorsim/hecompare.js MEASURES and causeOf need ps_ (regex p[fr] -> p[frs]) and the
  share tags pfq_/prq_/psq_ (value = step + q/20).
- T-70 rear 15 mm: source check (def data). Rear pool 4-5 hits on the Pz IV H: owner choice of the rung table.

# Heavy HE build CD: one wear pool per part (plan point 5, build steps 2 and 3)

Status: BUILT, not run in the game (every line [T]). Date 2026-12-10. Simulator rows in section 6.

## 1. Interface for workers E, G, H (fixed; read this first)

All in `sf/safety_pool.inc` (included in tank.inc block {"tank"} after safety_rungs.inc). Defines expand inline, so
call them from any {"tank"} handler or define included after safety_pool.inc.

Parts (`p`): body turret mantlet engine transmission trackleft trackright gun gun2 turret_drive wheel
(every mantlet* volume, also those in the gun or turret part, and component mantlet = mantlet;
gun_breech = gun; gun2 = a
physically separate second gun only; cupolas = turret through their component; inner volumes and fittings = body;
wheel = armoured car wheels, one pool).

```
call                                                   what it does
-----------------------------------------------------  ----------------------------------------------------------
("robz_wp_add" p(body) steps(4) cap(10))               add whole steps 1..10 to the pool of the part, never past cap
("robz_wp_addq" p(gun) q(6) cap(10))                   add twentieths of a step; q = 1 2 3 5 6 10 only
                                                       (other q = "define not found" at load, on purpose)
("robz_wp_band" p(trackleft))                          run the part's own step table on the band tag sg_b_* you set
                                                       (for example with "sg_blast_part" / "sg_hit_part" after
                                                       ("robz_wp_rung" ...)); removes the band tags after
("robz_wp_rung" p(trackleft))                          set the scratch plate rung sgx_<mm> of a track, wheel, gun,
                                                       gun2 or turret_drive part (by vehicle class); remove sgx_* after
("robz_wp_wheel_tear")                                 in the hit context, after a wheel add: tears (destroys) the
                                                       current wheel part if its pool came full
("robz_wp_elev_jam")                                   gun_rot frozen; freed after 90 s or a gun repair
("robz_mantlet_pierce")                                bullet_hit context: elevation jam roll by shell class
```
- cap: 6, 8, 9 or 10. 10 lets the pool reach full. Body and turret full = knocked out (robz_pool_ko).
- One hit, one last-step roll: run `{tags remove "sg_lr"}` once before your adds of a new hit. The 9 -> 10 step of
  body and turret rolls 0.5 once per hit (hold tag wh_<part>: the next due step is sure); other parts reach 10 sure.
- Mixed shell sizes add up: every add goes into the same pool; a cap only stops that add, wear already there stays.
- Step tables used by robz_wp_band: hull parts (body turret engine transmission) d 3, h 2, l2 1, l1 10/20, f3 6/20,
  f2 3/20, f1 1/20 with caps d,h 10 / l 9 / f 8 (tag sg_cap6 set before = all caps 6, sg_cap10 = all caps 10);
  mantlet: the hull numbers, cap 10; track and wheel: blast table d 4, h 2, l2 1, l1 10/20, f3 6/20, f2 3/20,
  f1 1/20, cap 10; with tag sg_wdir set (direct hit) d 10, h 4, l2 1, l1 10/20, f3 6/20, f2 3/20, f1 1/20; gun, gun2
  and turret_drive: blast table as track, direct d 5, h 3, l2 2, l1 1, f3 10/20, f2 5/20, f1 2/20.
- Read a pool: tags wp_<part>_<1..10> (one at a time), share wq_<part>_<1..19>, hold wh_<part>.
- After robz_pool_direct (bullet_hit, HE) for 0.1 s: sg_dh, sg_dh_<part>, class sg_c_big (shell_super,
  size_maximum, shell_maximum) or sg_c_small (size_small, size_minimum).
- The feed of a direct hit does NOT apply the point-1 minimum bands of 149+ (h + 10/20 etc.): it only lifts every cap
  to 10 for sg_c_big. Worker E adds any extra with robz_wp_add / robz_wp_addq.

## 2. What was built

- Pool fed = that of the FIRST volume met (robz_pool_part). Body, turret, engine, transmission and mantlet use the
  face rung (front hit = front rung, every other face incl. top = rear rung: the face weight); track, wheel, gun,
  gun2, turret_drive use their own plate rung sgx_<mm> by class (track 16/25/30/35, gun 20/25/30/40 for armoured car /
  light / medium / heavy and super heavy) [I].
- Class floor: size_small / size_minimum cannot lift body or turret past 6 (unless the face rung is under 15 mm);
  shell_maximum, size_maximum, shell_super lift all caps to 10. Mixed sizes add up in the same pool.
- Full pool: body = KO; turret = turret destroyed, crew roll 0.5 per turret seat, KO; engine, transmission, tracks,
  gun, gun2, turret_drive = break (red) and pool back to 0, next full = destroy (black); wheel = torn (black);
  mantlet = elevation jam + gun break, next full = gun destroyed.
- Spill (build pick [I]): a hit whose first part is a track, wheel, gun, gun2 or turret drive already destroyed goes
  to the body pool on the face rung (else a Tiger side behind a dead track never wears out).
- Migration robz_wp_migrate: once per unit, highest old pf_/pr_/ps_ step -> wp_body_N, old tags dropped.
- Readers: safety_fire robz_fire_step8 reads wp_body_8/9 + wp_turret_8/9; robz_fire_engine_pierce reads wp_body_6..9 +
  wp_engine_6..9; robz_karl_steps reads wp_body_* and wp_turret_*. Floor rule wears the body pool (band h).
- safety_modules: a transmission part runs the fittings roll; header names robz_wp_feed as caller.
- safety_rungs.inc regenerated by tools/safetygen (new key {tag_part "sgx_"} -> sg_blast_part / sg_hit_part; classes
  shell_super and size_maximum). safetygen test: 43 passed.
- Owner rules of 2026-12-10 (coordinator message): mantlet own pool; mantlet wear (pool 5..9) rolls an elevation jam
  by band d 0.30 / h 0.20 / l2 0.10 / l1 0.05; full mantlet pool breaks the gun; ("robz_mantlet_pierce") rolls a jam
  on a mantlet pierce: 149+ class 0.60, shell_verybig 0.45, shell_big 0.35, size_small 0.25, size_minimum 0.15, other
  0.10, HE +0.10 second roll [I]; super_heavy_tank taught to robz_pool_floor_test and the part rungs.
- Elevation jam: no data-only way (worker T agrees). {ik_enable "gun_rot" 0} freezes the elevation bone (modweb
  interaction/act-flow; tank.inc jams the turret the same way). Tag robz_elev_jam; the crew frees it after 90 s
  (ELEV_FREE [I], {delay}) or a gun repair frees it (request below). Gun fire and traverse stay.
- Mantlet part is never broken or destroyed by script (worker T: on 61 units the mantlet sits on the turret or body
  bone, a broken mantlet may show a wrecked turret or hull [T]): mantlet wear stays in tags, results go on the gun.
  GAME CHECK: break a mantlet by console on one of those units before robz_redblack.inc gets a mantlet branch.
- No script condition tests whether a bone exists: a unit without gun_rot only logs "Bone ... not found" (game.log).

## 3. Files (mod: E:\RobZ Realism\robz realism mod 1.31.0, originals in backups\heavyhe\CD\)

```
file                                       lines (was)   how
sf/safety_pool.inc                         1869 (951)    generated: E:\arsenal-tmp\wave27\CD\gen_pool.js
sf/safety_rungs.inc                        313 (216)     regenerated by tools/safetygen
sf/safety_fire.inc                         740 (742)     byte-safe script edit_readers.js
sf/safety_modules.inc                      223 (211)     byte-safe script edit_mod.js
ie/robz_karl.inc                           412 (409)     byte-safe script edit_readers.js
tools/safetygen lib.js, rules/robz.seed.inc, test/test.js, README.md (tools repo)
```
No new include. ialint: no findings in these files. Braces balance; every called define exists, defines stand
before their first use.

## 4. Alerts (all in safety_pool.inc unless named)

```
name                        condition
robz_wp_part_unknown        a wear event or part rung lookup has no part tag (robz_wp_feed, robz_wp_rung_part)
robz_wp_plate_unknown       part rung on a unit with no class tag or flag: medium rung, once per unit
robz_wp_old_tags            old pf_/pr_/ps_ tags found on a live unit and mapped (once per unit)
robz_wp_full_no_part        a pool came full on a part the unit does not have (per part handler)
robz_elev_jam_no_gun        elevation jam roll on a unit with no gun part (not work, broken or destroyed): no jam
robz_pool_volume_unknown    first volume has no plate and no rule
robz_pool_half_unknown      direct hit or blast with no side / position
robz_floor_no_side          floor rule found no side
kept: robz_pool_rung_tag_missing, robz_floor_break_missing, robz_pool_ko_twice, robz_module_volume_unknown (modules)
```

## 5. Requests for files that are not mine

tank.inc (owner of tank.inc):
1. damage_process_pierce, branch `else volume "mantlet"`, right after the line `{if not volume "gun"`, add:
   `("robz_mantlet_pierce")` with a comment line above it:
   `; 2026-12-10 owner: "mantlet penetration and wear should be able to break gun elevation and the gun itself":
   ;   elevation jam roll by shell class (safety_pool.inc). Was: none`
   (gun break / destroy on that pierce stay with the existing rows pierce_mantlet__gun_brake / _destroy).
2. {on repair}, in the `{if component "turret" ... }` chain, before `else component "vertical_drive"`, add:
   `else component "gun"`
   `{if tagged "robz_elev_jam" {tags remove "robz_elev_jam"}{ik_enable "gun_rot" 1}}`
   comment: `;2026-12-10 owner: "mantlet penetration and wear should be able to break gun elevation and the gun itself":
   ;   a gun repair frees the elevation jam. Was: none`
   Without it the jam still clears after 90 s.
robz_redblack.inc:74 `else component "mantlet" (...)` and a mantlet branch in general_scripts_defines {on break}:
   NOT wanted until the game check above shows a broken mantlet part is safe to show.
Worker T (data): gun2 only for a physically separate gun.
hecompare.js (tools, not edited): MEASURES pf/pr/ps -> `wb: /^wp_body_(\d+)$/`, `wt: /^wp_turret_(\d+)$/`,
`we`, `wtl`, `wg` likewise; pool: `/^(?:p[frs]|wp_[a-z_]+)_(\d+)$/`; causeOf: `/^(?:p[frs]|wp_(?:body|turret))_10$/`;
add `he20: { shell: 'bullet20.ger.zenite.fg.ammo' }` to SHELLS and to the S4 list. Patched copy:
E:\arsenal-tmp\wave27\CD\hecompare_wp.js.

## 6. Simulator (S4, seeds 2, samples 50, 30 hits, OLD 1.30.10 vs NEW)

Hits to out, p10/p50/p90 (">" = not out in 30 hits). Full tables: E:arsenal-tmpwave27CDsim4S4.md.
```
tank  shell   face    OLD          NEW          NEW cause
any   20 mm   all     > / > / >    > / > / >    20 mm HE never fills a pool (fault gone)
pz4h  75 mm   side    > / > / >    > / > / >    no 4-hit side KO any more (fault gone)
pz4h  105 mm  front   2 / 5 / 5    5 / 5 / 6    wear pool full 98 %
pz4h  105 mm  turret  3 / 22 / >   7 / 8 / 10   wear pool full 99 %
pz4h  150 mm  front   1 / 2 / 2    4 / 4 / 5    wear pool full 100 %
pz4h  150 mm  turret  1 / 4 / 15   6 / 7 / 8    wear pool full 97 %
pz6e  105 mm  turret  14 / > / >   > / > / >    97 % never
pz6e  150 mm  turret  1 / 2 / 3    22 / 24 / 26 wear pool full (gun and mantlet worn first, then spill)
pz6e  150 mm  side    1 / 2 / 3    21 / 22 / 24 wear pool full (track destroyed first, then spill)
t70   105+    all     1            1            engine destroyed / hull broken (engine damage, not the pool)
```
- Rows that never ended because a track or gun was met first now end (spill to the body pool).
- Glacis to side pool: gone (no side pool; top = rear rung of the body pool).
- Concern for the owner: Tiger 150 mm turret / side now take 21 to 26 hits (old 1 to 3, mostly hull broken by
  engine damage there). Raising the spill or the part blast table would shorten it [I]. The simulator does not
  model {delay}, so the 90 s jam release is not shown.

## 7. Built differently from the plan, and not done

- Car / truck and cannon pools of the plan family table: not built (car.inc and cannon.inc are not mine; the pool
  lives in the {"tank"} block). Tanks and armoured cars only.
- No side rung exists: side, top and bottom hits use the rear rung [I]. Fittings use the vehicle face rung.
- The point-1 minimum bands of 149+ are left to worker E (interface above).
- Step tables live in the robz_wp_steps_<part> handlers after the pool-step defines (a define must stand before its
  first use); the TUNING block at the top lists every number and where to change it.
- The spill to the body pool and the mantlet jam numbers are picks [I]; owner to check.
- Not run in the game; script size of the expanded pool steps not measured in game [T].

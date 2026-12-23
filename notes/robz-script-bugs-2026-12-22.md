# Review of all RobZ scripts for engine bugs (2026-12-22)

Owner: "Review all robz scripts for engine bugs", then "You are just reviewing and planning not building".
Open item N-872. **State: review and plan. No fix from this list is built.**

How: seven readers went through the interaction scripts, the smoke and ground effects and the bot scripts. Two others tried to
disprove every find. 37 finds, 2 disproved, 1 pair was the same fault: **34 faults are left** (4 high, 14 medium, 16 low).
Everything comes from reading scripts and engine code. Nothing was run in the game.

High = wrong in normal play. Medium = wrong in some cases. Low = rare or only looks.

## Vehicle engines

- IS-1 engine: no fault found in the files as they are now. Its damaged and wreck models were replaced on 2026-12-22 and sit on
  the right place. It still needs a look in the game (N-913).
- Goliath under a T-70: no fault found in the new rule. The game test is N-849.
- Tank engines (red, black, stall, fire, repair): no fault found.
- Cars and half-tracks: two real faults, B-14 and B-15.

## Overview

| no.  | weight | fault |
|------|--------|-------|
| B-1  | high   | Roof machine gun stays dead after a big burst (FIXED 2026-12-22) |
| B-12 | high   | Armoured cars report a destroyed transmission they do not have (FIXED 2026-12-22) |
| B-28 | high   | Bots buy each main tank and rotating squad only once per match (FIXED 2026-12-22) |
| B-29 | high   | Bots keep "buying" units that do not exist in the chosen year (FIXED 2026-12-22) |
| B-2  | medium | A rifle bullet through thin plate ends a long crew stun at once |
| B-3  | medium | At 90 to 100 % ammunition load, half of the ammunition fires do nothing |
| B-4  | medium | Pershing nose hit by 150 mm HE counts as a side hit |
| B-13 | medium | Armoured car turret jams with nothing to repair, then frees itself |
| B-14 | medium | A car with its engine switched off drives again after a flat tyre or repair (FIXED 2026-12-22) |
| B-15 | medium | A vehicle with a dead engine drives again after losing a wheel (FIXED 2026-12-22) |
| B-18 | medium | A damaged motorcycle ignores more hits on the same part |
| B-20 | medium | A broken AA gun keeps firing (FIXED 2026-12-22) |
| B-21 | medium | A weak blast shields a trench from the heavy shell that follows (FIXED 2026-12-22) |
| B-23 | medium | 2-inch mortar smoke makes no smoke on rock ground (FIXED 2026-12-22) |
| B-24 | medium | Smoke keeps blocking sight about 30 seconds after it is gone (FIXED 2026-12-22) |
| B-30 | medium | A missing sniper or gun blocks the bot from refilling between waves (FIXED 2026-12-22) |
| B-31 | medium | Only one side of a team game gets assault guns (FIXED 2026-12-22) |
| B-32 | medium | No flag data for 4v4 and larger maps: bot artillery stands still (FIXED 2026-12-22) |
| B-5  | low    | A part breaking during a stun lets the tank drive off |
| B-6  | low    | A knocked-out tank can be selected again for a few seconds |
| B-7  | low    | Casemate tanks (StuG) keep a turret wear count they should not have |
| B-8  | low    | A gun jam can clear too early |
| B-9  | low    | Four skirt plates are not torn off by big shells |
| B-10 | low    | Bail-out call to a name that does not exist |
| B-11 | low    | Big crater of Sturmtiger, Ha-To, Katyusha and Nebelwerfer never appears |
| B-16 | low    | Engine sound and smoke stay on after two quick presses of the engine button |
| B-17 | low    | Damage smoke of cars and motorcycles never shows |
| B-19 | low    | Motorcycle fire starts again with every new ignition |
| B-22 | low    | 152 and 155 mm shells hurt a trench no more than 122 mm (FIXED 2026-12-22) |
| B-25 | low    | A burning man saved by water can never be selected again (FIXED 2026-12-22) |
| B-26 | low    | Splinters of a piercing shell start at the middle of the vehicle, not at the hole (LEFT: needs the engine) |
| B-27 | low    | Crouched jam animations never play (LEFT: needs the engine) |
| B-33 | low    | Allied bots crowd the same flags (FIXED 2026-12-22) |
| B-34 | low    | Axis minor bots never send single men to take flags (FIXED 2026-12-22) |

## Tanks

### B-1 Roof machine gun stays dead after a big burst (high)

- In the game: After a big HE burst next to a Tiger or similar tank the commander ducks, comes back up, and the roof MG no
  longer fires. It stays silent until a later stun ends with the commander up, a bullet hit runs the correct duck,
  or the player cycles the hatch button. Also, with no stun, the roof MG can keep firing while its gunner is down
  in the hatch.
- Where: tank.inc line 2379. From: RobZ.
- Why: The rows at tank.inc 2379, 2380, 2388, 2513, 2514, 2522, 2674, 2675 and 2683 stand directly in {on blast_hit} of
  the class blocks, not in a define. entity.set includes tank.inc without parameters, so eSDLParser.cpp:352 never
  replaces %mgun. eIA_Actor.cpp:954-959 does nothing when the place is not found. The stun ends (tank.inc:623,
  859, 1831; general_scripts_defines.inc:399) and burst_stop_short (vehicle.inc:1036) skip the restore while
  commander_down is set, so the MG stays off after the no-op restore. The only correct copy is vehicle.inc:91-120,
  inside the define com_mode. pz6e.def has place mgun with gunner2.
- Fix (plan): Write "mgun" instead of "%mgun" in the nine places in tank.inc (2379, 2380, 2388, 2513, 2514, 2522, 2674, 2675,
  2683).

### B-2 A rifle bullet through thin plate ends a long crew stun at once (medium)

State 2026-12-22: no change needed: already cured by the stun work of the same day (CHANGES, script faults part 2).

- In the game: A tank stunned by a heavy shell drives, turns its turret and fires again at once when a rifle-calibre or heavy
  machine gun round goes through a thin plate, or about 1 s after a near burst.
- Where: tank/tank_heavy.inc line 397. From: RobZ.
- Why: The body branch (tank.inc:553-630) and the turret branch (834-866) run the stun for every row with only the test
  operatable. The bullet rows pass crew_shock_time(0). Their delays of 0 s run on the next update
  (eInteractionEntity.cpp:153-173), remove the shared tags stopped and turr_jummed, switch the weapons on and call
  update_moveable. Timers are kept per action object, so the longer stun does not protect itself. The end of a
  blast stun (1809-1847) also switches weapons on and calls update_moveable without testing stopped. It does not
  free the turret, because update_turret tests both turret tags (1917-1919).
- Fix (plan): Put the stun part of both branches (chassis, turret, weapons off and their delays) inside {if rand (*
  %crew_shock_time 1000000) ...}. The overlap of two real stuns is a separate, larger repair
  (robz-he-effects-ideas.md section 3) and needs the owner.

### B-3 At 90 to 100 % ammunition load, half of the ammunition fires do nothing (medium)

State 2026-12-22: fixed (CHANGES, script faults part 2).

- In the game: A tank with 90 to 100 % of the reference load (light 225-250, medium 261-300, heavy 306-360 explosive amount)
  survives half of the ammunition fires that were already rolled as successful, so it is safer than one with 85 %.
  The leftover ammo_overload tag also makes a later, unrelated explosion throw the turret high.
- Where: tank/general_scripts_defines.inc line 1201. From: RobZ.
- Why: general_scripts_defines.inc:1200-1202 and 1246-1248: the call stands inside the else part. eIA_If.cpp
  (eAction_If::Execute) runs exactly one branch, with all of its actions. The overload half therefore only adds a
  tag. The bands above and below always call pre_cookoff_call. The defines are used at 1210-1219, at 1595-1603 and
  in safety_fire.inc (robz_fire_old_body, robz_fire_old_turret).
- Fix (plan): Close the inner if before the call. 1201-1202: {if rand 0.5 {tags add "ammo_overload"} else {tags add
  "ammo_normal_load"}}{call "pre_cookoff_call"}. Use the same form inside the {if rand (* %rand 1.80) ...} block
  at 1247-1248.

### B-4 Pershing nose hit by 150 mm HE counts as a side hit (medium)

State 2026-12-22: fixed, with the right track and the M26E4 nose plates (CHANGES, script faults part 2).

- In the game: A Pershing or Super Pershing hit on the hull nose by a 150 mm class shell is knocked out much more often than
  other heavy tanks, and its right track breaks instead of the transmission. The light units with the tag are lost
  to such a hit either way.
- Where: tank/safeties/safety_bighe.inc line 271. From: RobZ.
- Why: safety_bighe.inc:272-276 maps every hit_side right to bh_fs, while safety_pool.inc:1915-1917 reads the tag
  sg_rf. m26_pershing.def:276 carries the tag, also its veteran version and both m26e4 defs. The safetygen README
  line 55 confirms the meaning: the model labels its nose faces as right. On a heavy tank, side means a sure
  knock-out for class 2 and 3 instead of 0.5 and 0.8 (105-112), the right track instead of the transmission
  (223-228) and the loader instead of the driver. Turret hits are safe, because line 277 removes only bh_ff and
  bh_fr and the turret group uses the side numbers anyway.
- Fix (plan): Line 274: else hit_side right {if tagged "sg_rf" {tags add "bh_ff"} else {tags add "bh_fs"}}. Line 277 still
  clears bh_ff for turret hits, so nothing else changes.

### B-5 A part breaking during a stun lets the tank drive off (low)

State 2026-12-22: fixed (CHANGES, script faults part 2).

- In the game: A stunned tank whose guns are still silent drives off early when a second hit breaks some part, although the
  stun should hold it for several seconds more.
- Where: vehicle.inc line 1171. From: RobZ.
- Why: vehicle.inc:925-945 calls update_moveable on every break and repair. check_work_mover (1172-1181) then runs
  chassis_work 1 and tests only robz_stall. chassis_work is one plain bit (eIA_Actor.cpp:871-880). All stun ends
  (tank.inc:588, 1832; general_scripts_defines.inc:360) remove their tag before they call update_moveable, so the
  fix does not lock the tank. The three wheeled overloads in car.inc (650, 852, 1039) have the same gap.
- Fix (plan): After the robz_stall line in vehicle.inc:1180 and in the three car.inc overloads add {if tagged "stopped"
  {chassis_work 0}}{if tagged "stopped1" {chassis_work 0}}.

### B-6 A knocked-out tank can be selected again for a few seconds (low)

State 2026-12-22: fixed (CHANGES, script faults part 2).

- In the game: A knocked-out tank can be selected again for a few seconds. Now and then a working tank stands with engine sound
  and exhaust off after a hull hit.
- Where: tank/safeties/safety_pool.inc line 2075. From: RobZ.
- Why: robz_pool_floor_test and _hold (safety_pool.inc:2022-2039, 2075-2087) and their caller
  (general_scripts_defines.inc:1675-1687) do not test the tag destroyed. The break is mended at once at 1790,
  SetDamage fires on repair (eActorComponent.cpp:168-191) and tank.inc:1906 runs able select 1.
  vehicle.inc:925-930 runs engine stop view for the same short break when the engine is on, and nothing starts the
  idle sound again until the next engine or move event.
- Fix (plan): tank.inc:1906: {if not tagged "destroyed" {able "select" 1}}. vehicle.inc:926: skip the engine stop view while
  tagged "sg_gbt". Leave robz_pool_floor_hold as it is: without the hold the hull would really break on the
  knocked-out tank.

### B-7 Casemate tanks (StuG) keep a turret wear count they should not have (low)

State 2026-12-22: fixed (CHANGES, script faults part 2).

- In the game: A StuG with a dead gun takes more mantlet hits than intended before it is lost, and can then report a destroyed
  turret it does not have.
- Where: tank/safeties/safety_pool.inc line 1840. From: RobZ.
- Why: stug3g.def has prop -turret and uses armor_spa_light (line 150), which calls components_tank with a part turret
  (tank_unarmed.ext:338). So {if work "turret" 1} is true on casemates, against the comments at
  safety_pool.inc:1830 and safety_bighe.inc:247. All StuG hull plates carry the tag body and feed the body pool,
  so the turret pool fills only from mantlet hits. When full it destroys the part and prints turret_destroyed
  (1494-1503). In safety_bighe.inc it also makes 149 mm hits on the mantlet use the side numbers.
- Fix (plan): Test the flag {if "turret" ...} (set in tank.inc:2055) in place of the part at safety_pool.inc:1840-1842 and
  safety_bighe.inc:266-270.

### B-8 A gun jam can clear too early (low)

State 2026-12-22: fixed (CHANGES, script faults part 2).

- In the game: Rarely, 'Gun elevation jammed' clears much sooner than the usual 90 s.
- Where: tank/safeties/safety_pool.inc line 144. From: RobZ.
- Why: robz_wp_elev_jam_go is expanded at many places (safety_pool.inc:165-166, 181-200, 1576;
  general_scripts_defines.inc:1861). Each expansion is its own action with its own timer
  (eInteractionEntity.cpp:38-46). All timers test the one tag robz_elev_jam, which a gun or mantlet repair removes
  early (tank.inc:1894, 1900). An old timer can so end a new jam. The turret stick (safety_modules.inc:85-101) has
  the same form, and tank.inc:1887 removes its tag early.
- Fix (plan): No new handler needed. Name the delay and stop the old one first: {kill_delay "robz_elev_free"}{delay 90
  "robz_elev_free" ...}. Do the same with another name in robz_mod_turret_stick.

### B-9 Four skirt plates are not torn off by big shells (low)

State 2026-12-22: fixed (CHANGES, script faults part 2).

- In the game: On vehicles with many skirt plates, single plates (left 7, 9, 10 and right 10) stay on after a big shell goes
  through them. They come off only when the part itself breaks.
- Where: tank.inc line 988. From: RobZ.
- Why: The three lists at tank.inc:988-1038 end at shieldr9 and shieldl6 plus shieldl8. The break list
  (general_scripts_defines.inc:1822-1843) has the four extra names. cut_shield_part does nothing unless the hit
  part has the name (235-246, eIA_If.cpp:282-289). Real vehicles have the plates: 13 def files name shieldl7, 9
  shieldl9, 4 shieldl10 and 4 shieldr10.
- Fix (plan): Add shieldr10, shieldl7, shieldl9 and shieldl10 to the three lists in tank.inc (shell_big, shell_big_no_filler,
  size_big).

### B-10 Bail-out call to a name that does not exist (low)

2026-12-23: replaced. The merged version has its own bail-out (tag robz_hull_bail, general_scripts_defines.inc), so the crew now leaves a broken hull.

State 2026-12-22: fixed: the call is removed (CHANGES, script faults part 2).

- In the game: A tank with a broken hull stops (body is a mover part), but its crew stays inside. The script asks for a
  bail-out that never happens.
- Where: tank/general_scripts_defines.inc line 1796. From: RobZ.
- Why: general_scripts_defines.inc:1796 calls emit_crew. The only handler is crew_emit (vehicle.inc:1776), and
  emit_crew occurs nowhere else, also not in the original scripts. The pierce row that breaks the hull
  (tank.inc:510-526) sends the crew out by itself, so only other hull breaks are affected.
- Fix (plan): Owner decision: delete the line if the crew should stay and repair, or write {call "crew_emit"} if it should
  bail. Deleting it keeps the present behaviour.

### B-11 Big crater of Sturmtiger, Ha-To, Katyusha and Nebelwerfer never appears (low)

State 2026-12-22: fixed (CHANGES, script faults part 2).

- In the game: A Ha-To or Sturmtiger that blows up with its heavy rockets aboard leaves the same small hole as any tank. The
  death blast itself is now made by the load rule (robz_nx_blast_gen), so only the crater is missing.
- Where: tank.inc line 4235. From: the original game.
- Why: vehicle.inc:1421 is commented out, also in the original game (vehicle.inc:286). The only live calls of
  __explosion are tank.inc:5081 and new/tank_sounds.inc:66 and 1058. So big_explosion is never set for the Ha-To
  and the Sturmtiger, and only the normal shell hole appears. The same dead pair stands in car.inc:1140-1154
  (katusha), car.inc:1389-1403 and cannon.inc:1402-1416 (nebelwerfer). The quiet wreck path
  destroy_energy_overload (vehicle.inc:1506) also calls spawn_shellhole, so a bare load test would put a big
  crater under a crushed vehicle.
- Fix (plan): In the spawn_shellhole handlers use {if tagged "nx_ok" {if not "crush" {if explosive_amount 50 ...}}} instead of
  {if "big_explosion" ...}. Do the same in the katusha, car.inc:1398 and nebelwerfer blocks. Not checked: whether
  the load is still aboard at that moment after a cook-off.

## Cars and half-tracks

### B-12 Armoured cars report a destroyed transmission they do not have (high)

- In the game: The car reports 'Transmission destroyed' and stops, but the repair list shows nothing to repair. Some time later
  it drives again by itself.
- Where: tank/safeties/safety_modules.inc line 158. From: RobZ.
- Why: armoredcar.ext has no transmission part and none of the btr defs that use it adds one. {if work "transmission"}
  without a number is true when the part is missing (eIA_If.cpp:852-859). So safety_modules.inc:155-165 and
  general_scripts_defines.inc:409-435 print the report and set chassis_work 0 while no part breaks. The next
  update_moveable, or two presses of the engine button, lets the car drive again. It is easy to reach: the floor
  rule (safety_pool.inc:2032, 2056) gives armoured cars band h for near ground bursts, and band h in front rolls
  0.3. The pierce rows at tank.inc:486-508 reach the same handler.
- Fix (plan): In robz_mod_transmission put everything, including the flag, under {if work "transmission" 1 ... else broken
  "transmission" 1 ...}. In general_scripts_defines.inc:410 use {if work "transmission" 1}. At tank.inc:488-491
  set the flag only when {if work "transmission" 1}, or the engine button will report a destroyed transmission.

### B-13 Armoured car turret jams with nothing to repair, then frees itself (medium)

State 2026-12-22: fixed (CHANGES, script faults part 2).

- In the game: The turret of an armoured car freezes with 'Turret ring jammed' or 'bent', the repair list shows no turret
  drive, and the turret later turns again by itself even though 'bent' is meant to stay.
- Where: tank/safeties/safety_modules.inc line 68. From: RobZ.
- Why: No turret_drive part exists in armoredcar.ext or in the btr defs that use it. robz_mod_ring
  (safety_modules.inc:47-63) has no part test and robz_mod_ring_jam (66-76) tests work without a number, which is
  true for a missing part. Both print the line and freeze the turret bone. update_turret (tank.inc:1911-1931) also
  finds the missing drive working and switches the turret on again.
- Fix (plan): In robz_mod_ring_jam use {if work "turret_drive" 1 ...}. In robz_mod_ring run the body only when work, or
  broken, "turret_drive" 1 is true. Cars then get no lasting ring result. The 30 s stick would also need its own
  branch for units without the part, because it now only prints an alert there.

### B-14 A car with its engine switched off drives again after a flat tyre or repair (medium)

- In the game: A car, truck, armoured car or half-track parked with the engine off starts to obey move orders after a flat tyre
  or a repair, while the mod still counts the engine as off. The next press of the engine button then starts the
  engine instead of stopping it.
- Where: car.inc line 650. From: RobZ.
- Why: vehicle.inc:750-757 sets engine_on 0 and chassis_work 0. A later break or repair runs update_moveable and then
  the car.inc overload, which has no engine_on test (car.inc:650-680, 852-900, 1039-1100), unlike the base version
  (vehicle.inc:1174). The button is shown for every single vehicle (right_main.set:46-49) and the handler is in
  the block vehicle. On spawn update_moveable (605) does run before engine_on is set (608), so the order matters
  for the fix.
- Fix (plan): At the end of the three overloads add {if not "engine_on" {chassis_work 0}}, and move {set "engine_on" 1} in
  vehicle.inc from line 608 to before the update_moveable call at 605. Both changes must go in together.

### B-15 A vehicle with a dead engine drives again after losing a wheel (medium)

- In the game: A half-track or a six- or eight-wheeled truck or armoured car that stands still with a red or black engine loses
  a wheel to a mine or shell and then drives off under orders, engine still shown broken.
- Where: robz_tear.inc line 224. From: RobZ.
- Why: robz_tear.inc:211-224: destroying the wheel runs update_moveable, which sets chassis_work 0 for a dead engine.
  Then the direct call of check_work_mover reaches the car.inc overloads (650, 852, 1039). They never test the
  engine and run chassis_work 1 for a half-track (work "track" 1) or for one destroyed wheel of six or eight. The
  engine part has no tag mover in car.ext:99 or armoredcar.ext, and I found no engine code that stops a ground
  vehicle for a broken engine part. It needs a dead engine first and a torn wheel after, so medium, not high.
- Fix (plan): robz_tear.inc:224: call "update_moveable" instead of "check_work_mover". Do the same in the move on handlers
  (car.inc:543, 730 and the wheeled_8 one). If you test the engine inside the overloads instead, use {if not work
  "engine" {chassis_work 0}} without a number, so a unit with no engine part still drives.

### B-16 Engine sound and smoke stay on after two quick presses of the engine button (low)

State 2026-12-22: fixed (CHANGES, script faults part 2).

- In the game: The vehicle is off and cannot move, but it keeps idling and smoking until the next engine or move event. Only
  with two quick presses of the button.
- Where: vehicle.inc line 795. From: RobZ.
- Why: vehicle.inc:795-809: the 2 s delay has no name and only the update_moveable call tests engine_on. The switch-off
  branch (750-757) stops the sounds but kills no delay. The idle sound, exhaust2 and engine_running 1 then follow
  on a vehicle that is off. engine_idle is called only from line 778.
- Fix (plan): Put the whole body of the delay in engine_idle inside {if "engine_on" ...}.

### B-17 Damage smoke of cars and motorcycles never shows (low)

State 2026-12-22: fixed; six models without FXfire1 smoke at the engine (CHANGES, script faults part 2).

- In the game: No smoke when a car's cabin or a motorcycle's body breaks. Smoke continues for up to 40 s after the engine is
  repaired.
- Where: car.inc line 385. From: the original game.
- Why: car.inc:26-30 adds smoke1, smoke2 and exhaust; moto.inc:20 adds smoke4 and exhaust; vehicle.inc has no view
  smoke3. ProcessView START only shows views that carry the tag (eEntityAPI.cpp:205-219), so a missing one does
  nothing and gives no message. The cabin repair stops smoke2 (car.inc:409) while the engine break starts it (400)
  and the engine repair does not stop it. Same in the original car.inc (166, 172, 181) and moto.inc (72).
- Fix (plan): car.inc:385-386: smoke3 to smoke1. moto.inc:139 and its stop 10 s later: smoke3 to smoke4. In car.inc on repair,
  move {view stop "smoke2"} to the engine branch and stop smoke1 in the cabin branch.

### B-18 A damaged motorcycle ignores more hits on the same part (medium)

State 2026-12-22: fixed, mines included (CHANGES, script faults part 2).

- In the game: A damaged motorcycle can take another direct hit or large blast on the same part and stay a repairable red bike.
- Where: moto.inc line 172. From: the original game.
- Why: moto.inc has only break_armor (172). BreakArmor sends breakArmorAgain when the part is already damaged
  (eGameEntityArmor.cpp:488-501). The original properties/moto.ext gives motorcycles the props moto, wheeled,
  vehicle, emit_on_sink, not car, so the car.inc handlers do not apply. The only handler that reaches them is the
  near-miss gate for block vehicle (robz_nearmiss_cap.inc:1429), and its {inherited} finds nothing below. So a
  blast over energy 3 on a red body never reaches the wreck branch. The original game has the same gap.
- Fix (plan): Add {on break_armor_again ("robz_rb_again") {if name "blast" {if min_energy 3 ...same block as break_armor...}}}
  to moto.inc. robz_rb_again acts only on the engine of a bike (wheel parts there have no wheel tag from moto.ext
  unless the "wheel" macro is used), so the blast block is the important part. Leave mines out with {if stuff
  "mine"}, as car.inc:247 does.

### B-19 Motorcycle fire starts again with every new ignition (low)

State 2026-12-22: fixed (CHANGES, script faults part 2).

- In the game: A burning motorcycle under steady fire lasts longer than 5 s, and a wrecked one can flare up again.
- Where: moto.inc line 203. From: original game, made worse by RobZ.
- Why: moto.inc:203-216 has no guard, while the base (vehicle.inc:1545-1547) tests burned and exploded. AddTimer
  restarts the same action object (eInteractionEntity.cpp:57-79), so each new _burn call from pierce moves the 5 s
  end. The overload never sets the tag burned, so robz_nx_burnout (vehicle.inc:1261) takes its else branch and
  calls _burn a second time. After that able exploded stops it. The original moto.inc has the same unguarded
  overload; the second burn round comes from RobZ's burn-out.
- Fix (plan): Wrap the body in {if not tagged "burned" {if not able "exploded" {tags add "burned"} ...}}. robz_nx_burnout then
  uses its own 12 s flame branch for bikes that may not explode.

## Guns

### B-20 A broken AA gun keeps firing (medium)

- In the game: An AA gun shown as damaged (red gun part) keeps firing until something runs update_gun again.
- Where: cannon.inc line 1316. From: RobZ.
- Why: cannon.inc:1316-1327 stands in block "flak" (line 1261, not "cannon flak") and 1459-1470 in block "zenite". Both
  run weapon_work gun 1 after the pause with no test. update_gun (vehicle.inc:1797-1803) switches the gun off only
  once, at the break, and eIA_Actor.cpp:954-959 just writes m_enabled. Affected examples: M16 (flak, with_gun),
  Sd.Kfz. 222, 7/2 and 251/17 (zenite, with_gun) and the towed AA guns (cannon.ext gives with_gun). A third copy
  is in new/tank_sounds.inc:276-286 (Humber). The same row also ends the 2 s contused pause of towed guns.
- Fix (plan): In all three copies: {if work "gun" {if not tagged "contused" {weapon_work "gun" 1}}}, and keep {tags remove
  "burst_stop"} outside the test. The work test alone covers gun_brake.

## Trenches, smoke, men

### B-21 A weak blast shields a trench from the heavy shell that follows (medium)

- In the game: A trench piece under 20 mm Flak fire, or hit inside a dense salvo, takes no damage from a direct hit by a heavy
  shell. The number of shells needed to flatten a trench varies for no visible reason.
- Where: fortify.inc line 97. From: RobZ.
- Why: fortify.inc:97-98 sets the lock before any energy step. The removal delay at 144-146 runs for every blast above
  0.0002, and eInteractionEntity.cpp:57-74 restarts a running timer. A weak blast up to 0.3 s before a heavy shell
  therefore cancels that shell. The claim "without end" is only true for guns in full auto mode: in the normal
  mode burst_stop pauses AA guns for about 0.7 s (cannon.inc:1316-1327), longer than the 0.3 s lock. Salvos and
  barrages are the common case. I did not check the fire rates given.
- Fix (plan): In the default branch add the tag blasted inside each energy step (24, 14, 8.5, 7.5, 5, 4) and not before them.
  Start the 0.3 s removal only in a branch that has just set the tag.

### B-22 152 and 155 mm shells hurt a trench no more than 122 mm (low)

- In the game: A 152 or 155 mm shell damages a trench exactly like a 122 mm one. Two still destroy it (6 + 6 is above 10), but
  one 155 mm plus one 75 mm (6 + 3 = 9) leaves it standing where 8 + 3 = 11 would destroy it.
- Where: fortify.inc line 101. From: RobZ.
- Why: set/stuff/shell: 149_ita, 150, 152.rus, rusd, rusl, 155, 155.us and 155_fra use fg_heavy args 14, and
  .presets:198-203 gives energy 14 with area 0 2. min_energy needs more than the number (eIA_If.cpp:391-396) and
  edamageblastwave.cpp:262-270 gives at most the full charge. So the 14 step cannot run for them. The script's own
  comment names this step "155 direct hit". The ditch step at line 73 also uses 14, but that is meant for 203 mm.
- Fix (plan): fortify.inc:101: min_energy 10 instead of 14. It lies above the 122 mm shell (8.6) and below 15 cm Gr.19 (10.7)
  and 152.eng (11.8), with some room for distance. With 11 the Gr.19 would stay out. Do not change the ditch step
  at line 73.

### B-23 2-inch mortar smoke makes no smoke on rock ground (medium)

- In the game: British 2-inch mortar smoke fired onto rock gives an HE-looking burst and a crater but no smoke, so there is no
  cover. WP rifle grenades and WP mortar rounds on rock look like ordinary grenade or HE hits. On every other
  ground they work.
- Where: set/interaction_terrain/effects/rock.inc line 53. From: RobZ.
- Why: rock.inc: grenade (28) and mortar (53) come before medium_smoke, sm, wp grenade, wp_small. mortar50.eng.sm.ammo
  has the tag line "dropboxed mortar smoke no_ricochet", mortar50.eng.wp has "mortar wp_small",
  m1garand_grenade.wp has "wp grenade wp_small". stuff is true when all named tags are carried
  (eIA_If.cpp:332-338) and the first true branch ends the chain (138-145). ground.inc puts smoke directly after
  molotov. Rock ground exists on the maps (notes/robz-map-painting.md: 1.5 million cells of ground on a rock or
  ice texture). 81 mm and 4.2 inch smoke (big smoke, medium_smoke, no mortar tag) are not affected.
- Fix (plan): Move the smoke branches and the wp branches of rock.inc to directly after molotov_coctail. Order inside the wp
  group: wp_small, wp_medium, wp ammo big before wp ammo, and wp grenade first, as now.

### B-24 Smoke keeps blocking sight about 30 seconds after it is gone (medium)

- In the game: After 81 mm mortar smoke, 2-inch mortar smoke and other rounds that use smoke_shell, the air looks clear, but
  units still cannot see or aim through that spot for roughly another 20 to 30 seconds.
- Where: grenade.inc line 320. From: RobZ.
- Why: grenade.inc smoke_shell: view smoke3 stops at 90 s (316) but {hide 1} stays at 122 s (320), and volume smoke2 is
  enabled visible at 5 s with nothing disabling it before. The original smoke_shell stops the view at 120 and
  hides at 122, so RobZ shortened only the first number. The other 90 s smokes in the file hide at 92 (133).
  smoke_zone_grenade ends at 92 s (dummy.inc:257-261). That leaves about 20 to 25 s of invisible sight block after
  the last particles. Read from script, not run.
- Fix (plan): grenade.inc:320: delay 122 to 92.

### B-25 A burning man saved by water can never be selected again (low)

- In the game: A man on fire who reaches deep water survives, but the player can no longer select him or give him orders.
- Where: human.inc line 1737. From: the original game.
- Why: _burn sets able select 0 (human.inc:1680). swim on -> stop_burn sets quench (2669-2673). burn_scream's else
  branch (1736-1741) cancels burn_die and clears burning but never gives select back. The engine adds select again
  only on reading in, on recovery from blinding (eActorVitality.cpp:264) and in two player or squad commands, so a
  living man stays unselectable (eSelectionEntity.cpp:259). Same in the original.
- Fix (plan): human.inc:1740: add {able select 1} after {able "burning" 0}. The branch is already inside {if not dead {if not
  senseless}}.

### B-26 Splinters of a piercing shell start at the middle of the vehicle, not at the hole (low)

- In the game: When an AP round goes through a tank, men on any side of it are hurt according to their distance from the middle
  of the vehicle. On a long vehicle hit at one end, a man beside the hole can be missed by the small sizes, while
  men on the far side are hurt as much as those on the hit side.
- Where: generic.inc line 294. From: RobZ.
- Why: eAction_Blastwave uses the entity origin unless the option position was read (eIA_GameEntity.cpp:324-336); the
  pierce command carries the hit position (eBullet.cpp SetPosition before the pierce call). It is also recorded in
  modweb act-entity.md (INT-09). No line in the mod or the original scripts uses the word position.
- Fix (plan): Do not add position without a test. First, the 32-bit 3.262 game must be shown to read the word. Second, a
  charge 1 blast centred on the plate acts on the vehicle's own tracks, wheels and part volumes at full strength
  and would open the near-miss and wear handlers, which a blast at the vehicle origin does much less. Test on one
  shell class first.

### B-27 Crouched jam animations never play (low)

- In the game: A soldier crouched behind cover clears a jam or works his bolt with the standing animation instead of the
  crouched or in-cover one.
- Where: human.inc line 2191. From: RobZ.
- Why: cover_stand occurs 20 times in the interaction scripts, only in tests; no tags add, no .ext or human def, no
  engine source. The else branch (standing) always runs for a man who is not lying (human.inc:2197, 2217, 2314
  on). Cosmetic only.
- Fix (plan): None possible in script; there is no crouch or cover condition. Accept it, or remove the dead branches.

## Bots

### B-28 Bots buy each main tank and rotating squad only once per match (high)

- In the game: A Soviet bot fields one T-34-76 and one T-34-85, a US bot one Sherman 75 and one 76, a German bot one Panzer IV
  H, and then no more of them for the whole match. Its waves have gaps of about one second per empty attempt and
  lean on the remaining units. Lost officers never return.
- Where: script/multiplayer/bot.data.lua line 451. From: RobZ.
- Why: Buy hides the bought card and shows the next one of the same group and icon (mp_gameunitmanager.cpp:483-508);
  later cards of an icon start hidden (442-451). Spawn returns true for a hidden card and buys nothing
  (eBotExports.cpp:61-63). Checked pairs with the same group and icon: t34_2_seq/x2 (e4, 3), t34_3_seq/x2 (e6, 4),
  m4a3_75_seq/x2, m4a3e8_seq/x2, m3_seq/x2, pz4h_seq/x2 (e14, 61), stug3g_seq/x2, cromwell/x2,
  universal_carrier/x2, ha-go/x2, riflemans(rus) v1-v5 (icon 8), smgs(rus) v1-v5 (icon 7), at_rifles(rus) v1-v5
  (icon 6), officers/officers_40 (soldier_10, 10002) for ger, ger2, eng, usa, rus, jap. bot.data.lua holds only
  part of each rotation. No match log covers a long enough game to show it, so this is from code and cards.
  ok=true also uses up the wave budget (AttemptSpawn).
- Fix (plan): In bot.data.lua give each such entry a variants list with all cards of its rotation and step to the next name
  only after OnGameSpawn confirms the purchase (the hidden state follows the same order). For officers, give
  officers_40 its own icon number, or add it as the variant.

### B-29 Bots keep "buying" units that do not exist in the chosen year (high)

- In the game: In the 41, 42 and 43 presets bots field few units and stand idle for long stretches; in 1941 a German bot that
  holds a flag buys next to nothing between waves.
- Where: script/multiplayer/bot.lua line 920. From: RobZ.
- Why: FindUnitCard failing returns true (eBotExports.cpp:56-60). bot.lua then claims the slot, counts it
  (WaveRemaining, RatioCount) and SpawnSlotFree frees it after 20 quants without a bench (915-938). mgs2(ger) has
  no card in ger/squads_40.set or squads_41.set, and GetMGUnit (586) always takes mgs2 first, so in 1941 the early
  German MG minimum repeats without end; that lock lasts only for the early phase (180 s). The missing-card
  problem itself lasts all match in the early-year presets. I did not recount the per-year numbers. Partly known
  (N-129, N-132, N-850).
- Fix (plan): In the lost branch of SpawnSlotFree count losses per unit and put a unit with two losses in Context.Missing; let
  GetUnitToSpawn, GetMGUnit and the trickle pickers skip units in that table. Setting FailCooldown alone is not
  enough, because the trickle pickers do not read it.

### B-30 A missing sniper or gun blocks the bot from refilling between waves (medium)

- In the game: Between waves the bot does not refill its groups for up to 150 seconds or more after losing the unit. The log
  fills with thousands of lines such as SNIPER try=snipers(rus) ok=false.
- Where: script/multiplayer/bot.lua line 2107. From: RobZ.
- Why: bot.lua:2107 skips the interval when floorUnmet; the pickers (GetSniperUnit 739, GetMortarUnit, GetArtyUnit,
  GetAtTankUnit) never read FailCooldown, only GetUnitToSpawn does (1463); the function returns true after a
  failed Spawn (2132), so the elseif chain never reaches BACKFILL. MG branch 2215-2217 likewise. Limits of the
  effect: only between waves (WaveRemaining 0), the waves still run, and the minimums of snipers (rus, rus_guard)
  and MG (ger) exist only in the early phase (bot.data.lua:63 upto 180 s, FactionBias 113-170). Mortars of jap run
  all match, artillery of usa and eng from mid on, rus late, rus_guard mid. N-797 records the 5,700 requests.
- Fix (plan): In TryCappedTrickle, after the picker: return false when FailCooldown[unit.unit] is younger than
  FailCooldownSec, and return ok at the end instead of true. Add the same test to the MG branch condition at 2215.

### B-31 Only one side of a team game gets assault guns (medium)

- In the game: In 2v2 and larger, bots of one team bring StuH 42, Brummbär, SU-122, SU-152 or ISU-152 and may have several at
  once; bots of the other team never do.
- Where: script/multiplayer/bot.lua line 261. From: RobZ.
- Why: AssignSides numbers m_players in list order without regard to team (mp_game.cpp:859-862), and the list is the
  lobby join order (mp_game.cpp:651, mp_card_session.cpp SetPlayer). The log game_20261221_043246.log shows pid 3
  team a, pid 4 team b in a 2v2, so the numbers alternated there. AssaultGunDesignatedFor (bot.lua:261) then picks
  both team a bots and no team b bot, and GetArtyUnit (638) leaves out assault guns. If the lobby list is grouped
  by team, the present rule is right.
- Fix (plan): math.ceil(playerId / 2) % 2 == 1 is right for alternating numbers but wrong for grouped ones (players 1, 2 both
  designated, 3, 4 none). The engine gives the script no team list, so a rule safe for both orders is not possible
  from the number alone; use a random draw per bot (chance 1 / teamSize or 0.5) at game start instead.

### B-32 No flag data for 4v4 and larger maps: bot artillery stands still (medium)

- In the game: On large maps bot artillery stays at the spawn for the whole match, and all bot groups of a team march to one
  flag.
- Where: script/multiplayer/flag_sectors.lua line 35. From: RobZ.
- Why: flag_sectors.lua has 54 maps; 3v3_livonia, 3v3_summer_fields and every 4v4 map have no entry (compared with
  map/multi: 49 4v4, 35 5v5, 22 6v6, 21 8v8 folders). LabelFlags then sets only sector CONTESTED
  (bot.lua:1656-1661). ArtilleryFlagPriority needs label.x, y through ArtyNearestTarget and returns 0, so
  ArtilleryTargetFlag gives nil and the piece gets no order. In PickGroupTarget all enemy flags get key 1e9 - 2
  constant and the lowest name wins, the second group the next name. FlagOwner is empty without coordinates, so
  neutral flags are no group target either while an enemy flag exists (ClassifyFlag, FlagTier).
- Fix (plan): For flags without coordinates: let artillery fall back to DefenderFlagPriority, and add a per-bot offset
  (playerId based) to the tie break in PickGroupTarget. Better: generate the sector data for the 4v4 and larger
  maps.

### B-33 Allied bots crowd the same flags (low)

- In the game: Allied bots crowd the same flags instead of each taking a lane.
- Where: script/multiplayer/bot.lua line 1762. From: RobZ.
- Why: bot.lua:1762 idx = pid - teamSize for team b, pid for team a. The match log shows pid=3 team=a idx=3
  trusted=false (all flags mine) and pid=4 team=b idx=2 trusted=true. Cause as in 34 (mp_game.cpp:859-862).
- Fix (plan): idx = math.ceil(pid / 2) for alternating numbers only; with a grouped list it gives both team a bots of a 2v2
  lane 1 and both team b bots lane 2. Keep the old rule when it is in range on both checks, or accept the lane
  overlap.

### B-34 Axis minor bots never send single men to take flags (low)

- In the game: Axis Minor bots leave neutral flags to their fighting groups and lose about one second of buying at each capper
  check.
- Where: script/multiplayer/bot.lua line 568. From: RobZ.
- Why: bot.lua:568 builds riflemans2(<army>) for every army with a roster; no axis_minor file nor any shared unit file
  defines riflemans2(axis_minor) (grep of set/multiplayer/units). Spawn returns true for a missing card
  (eBotExports.cpp:56-60), so each capper check costs the slot for 20 quants and no capper comes. Known as N-129,
  still unfixed. Rated low because the groups still take the flags.
- Fix (plan): Add a riflemans2(axis_minor) card in axis_minor/squads.set (one Finnish rifleman, group soldier_1 like the other
  armies), or return GetLineUnit() from GetCapperUnit for axis_minor.

## Seen on the way

- robz_mine.inc 349: a mine under a truck wheel never knocks the truck out (N-871).
- The third copy of the AA gun fault (B-20) is in new/tank_sounds.inc 276 to 286 (Humber).
- The burst pause of AA vehicles also ends a crew stun early (same fix as B-20 plus a stun test).
- The bot wave counter counts failed buys as bought; it belongs to B-28 and B-29.

## Looked at and fine or disproved

- Long Tom wheel state after a wheel hit; class tags of light AA machine guns: no wrong result.
- blast_safety.inc, damage_counter_blast_add*.inc and combat_capable_check_blast.inc are not loaded at all.

## State after the repairs of 2026-12-22, part 1

- B-21 and B-22 fixed 2026-12-22. Correction to B-22: 75 mm counts 1, not 3; 105 mm counts 3.
- B-23 fixed 2026-12-22 on rock, on the wooden bridge and in puddles. The words of an ammo file name count as tags too
  (mortar50.eng.sm.ammo carries sm), so the 2 inch smoke round was wrong only on those three. On rock the D-832 round made
  nothing, and WP from the rifle grenade and from 50, 60, 81 and 82 mm mortars made an HE burst; the other 76 and 81 mm smoke
  rounds worked. On the wooden bridge 76 and 81 mm smoke, the 8 cm smoke rocket and the smoke gun made nothing. The branch
  "mortar smoke" on the other grounds repeats the older branch "sm" and does no harm.
- B-24 and B-25 fixed 2026-12-22.
- B-26 left. A blast can start only at the middle, at a bone or at the outer face of the plate, never inside the hole. From
  the outer face it would hit men and running gear outside harder than today. Needs an engine change. Crew splinters already
  come from the spall scripts.
- B-27 left. Scripts have no test for a crouched man, and nothing sets the tag cover_stand. Appearance only. Needs an engine
  condition.
- B-28 to B-34 fixed 2026-12-22.

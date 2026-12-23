# Wheels, mantlet, broken parts

Part of [the fix plan of 2026-12-22](../robz-fix-plan-2026-12-22.md). **State: BUILT 2026-12-22, not run in the game** (N-918). Different from the text below: the jam of a red mantlet starts 0.1 s later
and is skipped on a destroyed tank. Not built: higher jam chances, gap G (machine gun stands).

Nothing was run in the game. [V] = read in code or computed, [T] = needs a game run.

**How to apply**
- `IE/` = `E:/RobZ Realism/robz realism mod 1.31.0/resource/set/interaction_entity/`
- Line numbers are those before any edit. In each file work from the bottom to the top.
- Files are CRLF with tabs. The day in the comments is the day of the plan: change it to the day of the work.
- No backup copies in the mod folder.
- After the work run the event counter (rule N-793): the limit is 255 events per entity.

| item | verdict | what the check changed |
|------|---------|------------------------|
| 1 wheels black from small arms | real issue | nothing, edit is right |
| 2 mantlet has no practical effect | partly real | nothing in the needed edits; the new chances stay an owner choice |
| 3 broken parts without a loss | real issue | gap B rewritten, gap F smaller and guarded, two wrong statements corrected |

---------------------------------------------------------------------------------------------------------------

## 1. Wheels go black from rifle fire: real issue

Cause confirmed [V]: the wheel row in robz_redblack.inc has no calibre test, so any hit on a worn, red wheel has a 0.5
chance to destroy it. A rifle needs about 10 hits on a truck wheel first, then 2 more on average.
The new row keeps blasts, shells, AT rifles, .50 cal, 13.2 mm and 15 mm as they are.

**IE/robz_redblack.inc:92-95**

Old
```
		else component "wheel"
		{if broken
			{if rand 0.5 {call "tear_wheel"}}
		}
```
New
```
		; 2026-12-22 owner: "Vehicle wheels should not go black from rounds less than 50 cal or at rifles": a rifle, rifle-calibre MG,
		;   pistol or SMG round (stuff bullet without hmgun or bullet15) leaves a flat wheel flat. Blasts, shells, AT rifles,
		;   .50 cal, 13.2 and 15 mm roll as before. Was: {if broken {if rand 0.5 {call "tear_wheel"}}} for every round
		else component "wheel"
		{if broken
			{if name "blast"
				{if rand 0.5 {call "tear_wheel"}}
				else not stuff "bullet"
				{if rand 0.5 {call "tear_wheel"}}
				else stuff "hmgun"
				{if rand 0.5 {call "tear_wheel"}}
				else stuff "bullet15"
				{if rand 0.5 {call "tear_wheel"}}
			}
		}
```

**IE/robz_redblack.inc:27** (header)

Old
```
;   wheel           blast flat band 0.5 tear                    0.5 tear (the wheel flies off, part destroyed)
```
New
```
;   wheel           blast flat band 0.5 tear                    0.5 tear (the wheel flies off); rifle-calibre rounds: none (2026-12-22)
```

---------------------------------------------------------------------------------------------------------------

## 2. Mantlet damage has no practical effect: partly real

A pierced mantlet already can jam the elevation or break the gun. Three holes are real [V]:
- On about 26 units the mantlet is also tagged gun (Sherman family, Grant, Hetzer, SU-122, Comet), and a gate skips the jam.
- `mantlet1` (l335, l335c, l35lf, ho-ri_1) has no jam roll.
- The part mantlet can go red (blast wear, and near misses on light vehicles) and nothing follows. Rows for it are in item 3.

The call `("robz_mantlet_pierce")` is valid in both new places: the define is loaded before (tank.inc:52) and is already used here.
The gun rolls stay behind their gate, so there is still one gun roll per hit (N-532). The 0.1 mm plate rule is not touched.

**IE/tank.inc:913-914**

Old
```
					else volume "mantlet1"
					{if not volume "gun"
```
New
```
					else volume "mantlet1"
					("robz_mantlet_pierce")	; 2026-12-22 owner: "mantlet damage having no practical effect": jam roll as volume mantlet. Was: none
					{if not volume "gun"
```

**IE/tank.inc:885-888**

Old
```
					{if not volume "gun"
					; 2026-12-10 owner: "mantlet penetration and wear should be able to break gun elevation and the gun itself":
					;   elevation jam roll by shell class (safety_pool.inc). Was: none
					("robz_mantlet_pierce")
```
New
```
					; 2026-12-10 owner: "mantlet penetration and wear should be able to break gun elevation and the gun itself":
					;   elevation jam roll by shell class (safety_pool.inc). Was: none
					; 2026-12-22 owner: "mantlet damage having no practical effect": the jam roll is outside the not-gun gate, a mantlet also
					;   tagged gun (Sherman, Hetzer, SU-122 ...) jams too; the gun rolls stay gated (N-532). Was: inside the gate
					("robz_mantlet_pierce")
					{if not volume "gun"
```

**Owner choice, not needed for the fix:** higher jam chances in `IE/tank/safeties/safety_pool.inc:170-181`. Change only the number after `rand`.
Estimates, not sourced: 0.60 to 0.80, 0.45 to 0.65, 0.35 to 0.55, 0.25 to 0.45, 0.15 to 0.25, 0.10 to 0.15.
A 75 mm hit with gun row 0.30 then has no result in 43 % of cases, now 59 % [V arithmetic].

---------------------------------------------------------------------------------------------------------------

## 3. Broken parts that do not cause their loss: real issue

### Gap A: a broken gun keeps firing on 22 vehicles

Confirmed by a separate scan of 705 defs: 31 units with part gun and place gun lack the prop, these 22 plus 9 rocket launchers (gap B).
Only the script block at vehicle.inc:1777 uses the prop.

Apply all 22 rows of `parts-with_gun-props.tsv` (columns path, line, old, new; `\t` = a tab).
Every row was checked: the old text is at that line, once. Put this line above each edited line:
```
	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": prop with_gun, a broken gun stops firing. Was: without it
```

Correction: this DOES add one script event (`update_gun`) to each of the 22. The highest count after the edit is 249 (m16), then 248
(sdkfz7_2, np_sdkfz234_1). The limit is 255, so it is safe.

### Gap B: a broken rocket launcher can still fire (rewritten)

The first plan only tagged the launcher at its own break rule. A launcher broken by another rule, such as a near miss, is never
switched off on vehicles. One row in the break handler covers every cause. Do NOT edit lines 209 and 641.
Another plan may edit this file for the reload fault: merge by hand.

**IE/robz_rocket_launchers.inc:625-627**

Old
```
	{on break overload
		("robz_rl_eng_break" c(gun))
	}
```
New
```
	{on break overload
		("robz_rl_eng_break" c(gun))
		; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": a launcher broken by any rule stops
		;   firing; the tag gun_brake keeps a stun end from giving it back. A break mended just above still works: nothing.
		;   np_sdkfz251_1w (car folder) has launchers on gun2 and gun3 too. Was: no row
		{if component "gun"
			{if work "gun" 1
				else
				{weapon_work "gun" 0}
				{weapon_work "gun2" 0}
				{weapon_work "gun3" 0}
				{tags add "gun_brake"}
			}
		}
	}
```

**IE/robz_rocket_launchers.inc:605**

Old
```
					{weapon_work "gun" 1}
```
New
```
					{tags remove "gun_brake"}{weapon_work "gun" 1}	; 2026-12-22: the tag set in {on break} goes with the repair. Was: no tag
```

### Gaps C and D: turret drive and vertical drive

- C: these parts break, the text says damaged, and nothing freezes.
- D: the end of a 90 s jam, or a gun repair, frees the elevation although the vertical drive is broken.
The name `robz_elev_update` is new in the mod's script folder [V]. A unit without the part counts as working [V].

**IE/tank/safeties/safety_pool.inc:124** (do this one first)

Old
```
	{delay 90 {if tagged "robz_elev_jam" {tags remove "robz_elev_jam"}{if not destroyed "gun" 1 {ik_enable "gun_rot" 1}}}}	; ELEV_FREE [I]
```
New
```
	{delay 90 {if tagged "robz_elev_jam" {tags remove "robz_elev_jam"}{if not destroyed "gun" 1 ("robz_elev_update")}}}	; ELEV_FREE [I]; 2026-12-22: was {ik_enable "gun_rot" 1}, also with a broken vertical drive
```

**IE/tank/safeties/safety_pool.inc, insert above line 119**
```
; robz_elev_update: one answer to "may the gun elevate": the vertical drive works and no jam runs.
;   2026-12-22 owner: "some damaged components sometimes dont trigger the function problems". New. A unit without the part
;   vertical_drive counts as working (engine: work with no such part is true).
(define "robz_elev_update"
	{if work "vertical_drive"
		{if tagged "robz_elev_jam"
			{ik_enable "gun_rot" 0}
			else
			{ik_enable "gun_rot" 1}
		}
		else
		{ik_enable "gun_rot" 0}
	}
)
```

**IE/tank/general_scripts_defines.inc:1856-1857**, in {on break}

Old
```
        else component "turret"
            {tags add "turret_brake"}
```
New
```
        else component "turret"
            {tags add "turret_brake"}
		; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems", "mantlet damage having no
		;   practical effect": these parts went red with no loss. Was: no rows
		else component "turret_drive"
			{call "update_turret"}
		else component "vertical_drive"
			("robz_elev_update")
		else component "gun2"
			{weapon_work "gun2" 0}
		else component "mantlet"
			("robz_wp_elev_jam")
```

**IE/tank.inc:1906-1909**, in {on repair}

Old
```
			else component "gun"
			{if tagged "robz_elev_jam" {tags remove "robz_elev_jam"}{ik_enable "gun_rot" 1}}
			else component "vertical_drive"
			{ik_enable "gun_rot"}
```
New
```
			; 2026-12-22: the elevation comes back only if drive and jam allow it (robz_elev_update); rows gun2 and mantlet are new.
			;   Was: gun {ik_enable "gun_rot" 1}, vertical_drive {ik_enable "gun_rot"} (no number = 1)
			else component "gun"
			{if tagged "robz_elev_jam" {tags remove "robz_elev_jam"}("robz_elev_update")}
			else component "vertical_drive"
			("robz_elev_update")
			else component "gun2"
			{weapon_work "gun2" 1}
			else component "mantlet"
			{if tagged "robz_elev_jam" {tags remove "robz_elev_jam"}("robz_elev_update")}
```

### Gap E: gun2 and the Calliope rack come back after a stun

Correction: on the M3 Grant (m3grant) gun2 is the 37 mm turret gun, not the hull 75 mm. grant_m3 has no part gun2, so nothing changes there.

**IE/tank.inc:1840**

Old
```
								{weapon_work "gun2" 1}{if not tagged "commander_down"{weapon_work "mgun" 1}}{weapon_work "mgun1" 1}{weapon_work "mgun2" 1}{weapon_work "mgun3" 1}
```
New
```
								{if work "gun2" {if work "guns" {weapon_work "gun2" 1}}}{if not tagged "commander_down"{weapon_work "mgun" 1}}{weapon_work "mgun1" 1}{weapon_work "mgun2" 1}{weapon_work "mgun3" 1}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": no gun2 or rack after a stun if the part is broken. Was: {weapon_work "gun2" 1}
```

**IE/tank.inc:865**

Old
```
							{weapon_work "gun2" 1}{if not tagged "commander_down"{weapon_work "mgun" 1}}{weapon_work "mgun1" 1}{weapon_work "mgun2" 1}{weapon_work "mgun3" 1}
```
New
```
							{if work "gun2" {if work "guns" {weapon_work "gun2" 1}}}{if not tagged "commander_down"{weapon_work "mgun" 1}}{weapon_work "mgun1" 1}{weapon_work "mgun2" 1}{weapon_work "mgun3" 1}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": no gun2 or rack after a stun if the part is broken. Was: {weapon_work "gun2" 1}
```

**IE/tank.inc:623**

Old
```
							{weapon_work "gun2" 1}{if not tagged "commander_down"{weapon_work "mgun" 1}}{weapon_work "mgun1" 1}{weapon_work "mgun2" 1}{weapon_work "mgun3" 1}
```
New
```
							{if work "gun2" {if work "guns" {weapon_work "gun2" 1}}}{if not tagged "commander_down"{weapon_work "mgun" 1}}{weapon_work "mgun1" 1}{weapon_work "mgun2" 1}{weapon_work "mgun3" 1}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": no gun2 or rack after a stun if the part is broken. Was: {weapon_work "gun2" 1}
```

**IE/tank/general_scripts_defines.inc:399**

Old
```
                {weapon_work "gun2" 1}{if not tagged "commander_down"{weapon_work "mgun" 1}}{weapon_work "mgun1" 1}{weapon_work "mgun2" 1}{weapon_work "mgun3" 1}
```
New
```
                {if work "gun2" {if work "guns" {weapon_work "gun2" 1}}}{if not tagged "commander_down"{weapon_work "mgun" 1}}{weapon_work "mgun1" 1}{weapon_work "mgun2" 1}{weapon_work "mgun3" 1}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": no gun2 or rack after a stun if the part is broken. Was: {weapon_work "gun2" 1}
```


### Gap F: a stopped vehicle drives again after an engine switch or a stun

`update_moveable` (vehicle.inc:1160) tests the engine, all drive parts and, on wheeled vehicles, the wheel count.
Two changes against the first plan:
- vehicle.inc:748 and 763 (`work "hull"`) stay as they are. No part is called hull, so the test does nothing. Testing the body
  there would also stop the player from switching the engine OFF, and line 800 below already covers a broken body.
- Line 800 gets an engine_on test, so an engine switched off again within the 2 s delay does not start the drive.

**IE/vehicle.inc:800**

Old
```
					{if work "trackleft" {if work "trackright" {chassis_work 1}}}
```
New
```
					{if "engine_on" {call "update_moveable"}}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": all drive parts and wheels are tested. Was: {if work "trackleft" {if work "trackright" {chassis_work 1}}}
```

**IE/tank.inc:1898**

Old
```
						{if work "trackleft" {if work "trackright" {chassis_work 1}}}
```
New
```
						{call "update_moveable"}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": all drive parts and wheels are tested. Was: {if work "trackleft" {if work "trackright" {chassis_work 1}}}
```

**IE/tank.inc:1846**

Old
```
												{chassis_work 1}
```
New
```
												{call "update_moveable"}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": all drive parts and wheels are tested. Was: {chassis_work 1}
```

**IE/tank.inc:594**

Old
```
												{chassis_work 1}
```
New
```
												{call "update_moveable"}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": all drive parts and wheels are tested. Was: {chassis_work 1}
```

**IE/tank/general_scripts_defines.inc:366**

Old
```
									{chassis_work 1}
```
New
```
									{call "update_moveable"}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": all drive parts and wheels are tested. Was: {chassis_work 1}
```

**IE/robz_crash.inc:122**

Old
```
										{chassis_work 1}
```
New
```
										{call "update_moveable"}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": all drive parts and wheels are tested. Was: {chassis_work 1}
```


The crash edit loosens no crash or obstacle rule. It only stops a broken drive from restarting.

### Gap G: machine gun stands (owner choice, not in this batch)

A stand with a red gun part keeps firing. A fix would let rifle fire silence a stand after a few hits. Recommended: leave it.
This gap was not checked in detail.

### Would an engine change be better?

Not needed. Useful later in AS64 only, vanilla 3.262 would not have it:
1. `src/game/entity/eActorComponent.cpp:168` eVehiclePart::ChangeDamage: a second off flag on the weapon place bound to the part,
   beside ePlace::m_enabled, so no script can switch a broken gun on. Ends gaps A, B, E.
2. `src/game/interaction/eIA_Skeleton.cpp:287` ik_enable: count freeze reasons per bone. Ends gap D.
3. `src/game/entity/eActorComponent.cpp:182-187`: a repair clears wounds only on volumes named like the part. It should match
   by the volume's part. Confirmed in code; no data fix exists.

### What can still go wrong

- A jam from a red mantlet ends after 90 s although the mantlet stays red.
- The 90 s timer of an old jam can free a newer jam early (already so today).
- A repair of the mantlet or gun frees any running jam, also one with another cause (the gun repair does this today).
- np_sdkfz251_1w (car folder): the end of a stun can still give gun2 back while the launcher is broken.
- 22 light vehicles, most of them open AA, can now lose their gun to MG fire until repaired.

---------------------------------------------------------------------------------------------------------------

## Shortest test [T]

Console: `g_component break "<part>"`, and `g_component restore "<part>"` to undo.
1. Parked Blitz, MG 42 on one wheel, 100 rounds: red, never black. Then M2 .50: may go black.
2. Sherman M4A1, 20 frontal 75 mm AP hits on the mantlet: "Gun elevation jammed" appears.
3. Sd.Kfz. 234/1, part gun: stops firing; restore: fires.
4. Medium tank, part vertical_drive: no elevation; turret_drive: no traverse; mantlet: elevation jam, free after 90 s.
5. M3 Grant, part gun2: the 37 mm turret gun stays silent, also after a stun.
6. Sd.Kfz. 4 launcher, part gun: silent, also after a stun; restore: fires.
7. Blitz, enough wheels broken to stop it, engine off and on: does not move.
Then read game.log for ROBZ-ALERT lines.

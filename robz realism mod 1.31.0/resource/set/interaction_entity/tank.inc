{"tank"
	;   {friction 1}
	;   {restitution 0.3}
	;expanded safeties

	; delay_tag: {if {tags} {call}}
	;   a_uwu - text in {if}, text in {tags}
	;   a - text in {tags}
	;   e.g. ("delay_tag" a(cumulative_damage_blast_to_armor))
	(define "delay_tag"
		{if not tagged "%a_uwu" ;prevent infloop crash.
			{tags add "%a_uwu"}
			{tags add "%a"} ;the tag for the function
			; ALERT robz_blast_counter_retired_call (2026-11-29): the text stood in {on "delay_tag"}, which only this define called.
			;   2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (event budget: at most 255 events per unit).
			;   Was: {call "delay_tag"}
			{con "ROBZ-ALERT robz_blast_counter_retired_call: delay_tag was used but the old blast counter is retired, in tank.inc delay_tag"}
			{tags remove "%a"}
			{tags remove "%a_uwu"}
		}
	)

	; 2026-11-29 W1 (owner: "31.4 drop"; settled O3: the old blast counter goes off as the wear pool arrives):
	;   the old chain is out: 10 damage_counter_blast_add includes, combat_capable_check_blast and the
	;   Knocked Out From Armor Fatigue branch. Only the retired files called this handler (by the define
	;   delay_tag above). The new pool: tank/safeties/safety_pool.inc. Old chain: E:/arsenal-tmp/wave9/w12/orig.
	; ALERT robz_blast_counter_retired_call (2026-11-29): something still uses the define delay_tag, which only the retired
	;   blast counter did: a retired file is back in use or a new caller came in. The alert stands in the define above.

	; 2026-11-29 W5 robz_spall_watch (owner: "31.4 drop"; plan W5): called by every spall capture of
	;   damage_process_bullet_hit. One delay for all calls, so it runs 1 s after the last capture: it clears the sp_*
	;   tags of the spall roll. Tags, not flags.
	;   ALERT robz_spall_pend_stuck: sp_due is still set, so the {delay 0} roll of the last capture never ran.
	;   Costs one tag test per second of hits.
	{on "robz_spall_watch"
		{delay 1
			{tags remove "sp_lodged sg_hd sp_tbrk"}	; 2026-11-29 W4; sp_tbrk 2026-12-22
			{if tagged "sp_due" {con "ROBZ-ALERT robz_spall_pend_stuck: sp_due still set 1 s after the last spall capture, the delay 0 roll did not run, in tank.inc robz_spall_watch"}}
			{call "robz_spall_off"}	; 2026-12-22 owner: "do the spall plan, just dont break the other systems.": all spall tags, listed once in safety_spall.inc robz_spall_clear. Was: the old list here
		}
	}

	(include "tank/safeties/penetration_safety.inc")
	(include "tank/safeties/damage_counter.inc")
	(include "tank/safeties/combat_capable_check.inc")

	; 2026-11-29 W1 + W2 (owner: "31.4 drop"; O1 two pools, O3, O4): blast_safety.inc and the empty
	;   contact_safety.inc are out; the blast_hit feed is now the wear pool. Rung table first, the pool uses it.
	; 2026-11-29 W3 (owner: plan P3.2 item 4, parts that stay broken): module rules, called by the pool, so first.
	(include "tank/safeties/safety_modules.inc")
	(include "tank/safeties/safety_rungs.inc")
	(include "tank/safeties/safety_pool.inc")

	(include "tank/general_scripts_defines.inc")
	; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W9 include, was none
	(include "tank/safeties/safety_open.inc")
	; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W7 include, was none
	(include "tank/safeties/safety_fire.inc")
	; 2026-12-22 owner: "do the spall plan, just dont break the other systems.": what a spall does by plate,
	;   place and shell (safety_spall.inc); it uses defines of safety_fire.inc, so after it. Was: none
	(include "tank/safeties/safety_spall.inc")
	; 2026-12-10 build E, owner: "very large hits 149+ with direct hits should be more consistent and cause more damage."
	;   direct hits of 149 mm class HE (safety_bighe.inc, called in each class file {on bullet_hit}). Was: none
	(include "tank/safeties/safety_bighe.inc")

	;MEGA BUILDING BEGIN
	=============================================================================================================================================================================
	; damage_process_pierce: by Svoyak  ;define's call's see in tank-armoredcar.inc, tank-light.inc, tank-medium.inc & tank-heavy.inc. (makes {if {if}})
	;   staff - text in {if}
	;   shell_shatter - {if}, [?]
	;   pierce_gun_main - {if}, [?] via "gun_hit"
	;   pierce_front_back_track - {if}, [?] via "track_hit"
	;   pierce_left_right_track - {if}, [?] via "track_hit"
	;   pierce_body__kill_charger - {if}, [?]
	;   pierce_body__kill_driver - {if}, [?]
	;   pierce_body__kill_gunner_main - {if}, [?]
	;   pierce_body__kill_commander - {if}, [?]
	;   pierce_body__kill_gunner2 - {if}, [?]
	;   pierce_engine__fuel_leak - {if}, [?]
	;   pierce_body__ammo_fire - {if}, [?] via "ammunition_loads"
	;   pierce_internal_damage - {if}, [?]
	;   pierce_turret_drive_break - {if}, [?]
	;   pierce_gun_breech - {if}, [?]
	;   pierce_transmission_break - {if}, [?]
	;   pierce_body__body_brake - {if}, [?]
	;   pierce_body__body_destroy - {if}, [?]
	;   pierce_crew_bail - {if}, [?]
	;   crew_shock_time - {delay}, s
	;   pierce_turret__explosive - {if}, [?]
	;   pierce_turret__tear - {if}, [?]
	;   pierce_turret__ammo_fire - {if}, [?] via "ammunition_loads"
	;   pierce_gun_drive_break - {if}, [?]
	;   pierce_turret__turret_destroy - {if}, [?]
	;   pierce_turret__gun_destroy - [?]
	;   pierce_turret_front__gun_brake - {if}, [?]
	;   pierce_turret_front__turret_brake - {if}, [?]
	;   pierce_turret_back__gun_brake - {if}, [?]
	;   pierce_turret_back__turret_brake - {if}, [?]
	;   pierce_turret_left_right__gun_brake - {if}, [?]
	;   pierce_turret_left_right__turret_brake - {if}, [?]
	;   pierce_turret__kill_charger - {if}, [?]
	;   pierce_turret__kill_driver - {if}, [?]
	;   pierce_turret__kill_gunner_main - {if}, [?]
	;   pierce_turret__kill_commander - {if}, [?]
	;   pierce_turret__kill_gunner2 - {if}, [?]
	;   pierce_mantlet__gun_destroy - {if}, [?]
	;   pierce_mantlet__gun_brake - {if}, [?]
	;   pierce_inventory__explosive - {if}, [?]
	;   pierce_engine__engine_brake - {if}, [?]
	;   pierce_engine__engine_burn - {if}, [?]
	; 2026-11-30 owner: "60.2 c for now, note it" and "60.3 a": two new arguments on every row, was none
	;   fire_old_ammo - {if rand}, 1 = small round (ptr, 20mm, shell_small_apcr): the old ammunition_loads line,
	;     0 = the rack-zone rule of safety_fire.inc (halved, "60.1 is it realistic not to factor shell size/type/hit location? Should half it for now")
	;   fire_engine - {if rand}, engine fire chance per engine pierce on petrol; diesel x 0.4, worn +0.05 (safety_fire.inc)
	;   e.g. ("damage_process_pierce" staff(bullet)  pierce_gun_main(0) pierce_front_back_track(0) pierce_left_right_track(0) pierce_inventory__explosive(0) pierce_crew_bail(0) pierce_internal_damage(0) pierce_body__ammo_fire(0) pierce_turret__ammo_fire(0) pierce_transmission_break(0) pierce_turret_drive_break(0) pierce_gun_drive_break(0) pierce_gun_breech(0)  pierce_body__burn(0) pierce_body__body_brake(0) pierce_body__body_destroy(0)  crew_shock_time(0)  pierce_turret__explosive(0) pierce_turret__tear(0) pierce_turret__turret_destroy(0) pierce_mantlet__gun_destroy(0) pierce_turret__gun_destroy(0) pierce_turret_front__turret_brake(0) pierce_turret_back__turret_brake(0) pierce_turret_left_right__turret_brake(0) pierce_turret_front__gun_brake(0.30) pierce_mantlet__gun_brake(0.30) pierce_turret_back__gun_brake(0.10) pierce_turret_left_right__gun_brake(0.10)  pierce_engine__engine_brake(1.00) pierce_engine__engine_burn(0.10) pierce_engine__fuel_leak(0) shell_shatter(0)   pierce_body__kill_charger(0.20) pierce_body__kill_gunner_main(0) pierce_body__kill_driver(0.20) pierce_body__kill_commander(0) pierce_body__kill_gunner2(0)  pierce_turret__kill_charger(0) pierce_turret__kill_gunner_main(0.20) pierce_turret__kill_driver(0) pierce_turret__kill_commander(0.20) pierce_turret__kill_gunner2(0.20))
	; 2026-11-29 (owner: "the shatter chance only happens to uncapped, and only thick plates"): the shell shatter roll of
	;   damage_process_pierce, moved here unchanged so the volume chain below can call it from more than one branch.
	; robz_shatter_roll: {if rand} shell shatter roll on a main plate
	;   chance - {if rand}, 0..1
	;   e.g. ("robz_shatter_roll" chance(%shell_shatter))
	(define "robz_shatter_roll"
		{if rand %chance
			{tags add "shell_shattered"}
			{bullet_detonate}
			{damage_report "body" "component/shell_shatter"}
			{delay 0.1
				{tags remove "shell_shattered"}
			}
			else
			{set "penetrated" 1}
			{delay 0.2
				{set "penetrated" 0}
			}
		}
	)
	; 2026-11-29 (owner: "do R1 for now is fine"): robz_shatter_none = the else part of the roll above, for the volumes that get no roll, so
	;   "penetrated" is set exactly as the old roll did on a miss: also when a shell_shattered tag of an earlier shatter
	;   on this vehicle is still on, which skips the later set in damage_process_pierce. Was: the empty no-roll branches
	;   of the first pass and the macro robz_shatter_roll_unlisted with the alert robz_shatter_volume_no_rule, withdrawn:
	;   a volume on neither list is now simply not a main plate, which is the rule.
	; robz_shatter_none: {set} "penetrated" 1, back to 0 after 0.2 s, no roll
	;   e.g. ("robz_shatter_none")
	(define "robz_shatter_none"
		{set "penetrated" 1}
		{delay 0.2
			{set "penetrated" 0}
		}
	)
	; 2026-12-04 owner: "Fix the cars as well": the defines robz_sa_class and robz_sa_class_clear (calibre class of a bullet pierce, owner
	;   "Rounds and scripts") moved unchanged to robz_sa_class.inc, included by entity.set before car.inc, so the car
	;   and bike pierce rows can call them too (a define is seen only by text after it). Was: both defines here.
	(define "damage_process_pierce"
		;=================================
		; 2026-11-29 W5 (owner: "31.4 drop"; plan W5 and A6 step 2): a shell that went through removes the spall mark sp_pend
		;   that its bullet_hit set, so the {delay 0} spall roll of damage_process_bullet_hit skips it. Before the class test
		;   and the shatter roll, so a shattered shell gets no spall either. pc_once marks for one tick that a pierce
		;   removed it, for the alert robz_spall_after_pierce. Only the first of the class calls finds sp_pend.
		{if tagged "sp_pend"
			{tags remove "sp_pend"}
			{tags add "pc_once"}
			{delay 0 {tags remove "pc_once"}}
		}
		{if stuff "%staff"
			{if not stuff "capped"
				; 2026-11-29 (owner: "the shatter chance only happens to uncapped, and only thick plates"): was: {if rand
				;   %shell_shatter ...} on every pierced volume. Step c: small plates and tracks get no roll, so a small plate only
				;   costs millimetres: a volume named or tagged shield, a part tagged shield, and the spare track, stowage bin,
				;   skirt, MG shield, cupola and track volume names of the vehicle models of the mod. Small first, so a cupola
				;   tagged turret or a shield tagged body still counts as small.
				; 2026-11-29 (owner: "do R1 for now is fine"): the thick rule R1: the roll runs only on the main plate volumes body, body2,
				;   body3, turret, mantlet, mantlet_gun, mantled. Engine, gun and every other volume: no roll. Was: engine and gun
				;   rolled, and any other volume rolled with the alert robz_shatter_volume_no_rule. "For now": the later rule is R2,
				;   thickness by round class through per-face volume tags. The condition words see the tags of the volume, its
				;   name is its first tag, and the tags of its part, never its thickness or the calibre: eIA_If.cpp:202-216,
				;   :281-296, eGameEntityVolume.cpp:44-50. Records: E:/arsenal-tmp/wave8/shatter.records.md
				{if volume "shield"
					("robz_shatter_none")
					else component "shield"
					("robz_shatter_none")
					else volume "shield01"
					("robz_shatter_none")
					else volume "shield1"
					("robz_shatter_none")
					else volume "shield2"
					("robz_shatter_none")
					else volume "shield3"
					("robz_shatter_none")
					else volume "shield4"
					("robz_shatter_none")
					else volume "shield5"
					("robz_shatter_none")
					else volume "shield6"
					("robz_shatter_none")
					else volume "shield7"
					("robz_shatter_none")
					else volume "shield8"
					("robz_shatter_none")
					else volume "shield9"
					("robz_shatter_none")
					else volume "shield10"
					("robz_shatter_none")
					else volume "shield11"
					("robz_shatter_none")
					else volume "shield12"
					("robz_shatter_none")
					else volume "shield13"
					("robz_shatter_none")
					else volume "shield21"
					("robz_shatter_none")
					else volume "shield31"
					("robz_shatter_none")
					else volume "shield_flamml"
					("robz_shatter_none")
					else volume "shield_flammr"
					("robz_shatter_none")
					else volume "shield_front"
					("robz_shatter_none")
					else volume "shield_left"
					("robz_shatter_none")
					else volume "shield_right"
					("robz_shatter_none")
					else volume "shieldl1"
					("robz_shatter_none")
					else volume "shieldl2"
					("robz_shatter_none")
					else volume "shieldl3"
					("robz_shatter_none")
					else volume "shieldl4"
					("robz_shatter_none")
					else volume "shieldl5"
					("robz_shatter_none")
					else volume "shieldl6"
					("robz_shatter_none")
					else volume "shieldl7"
					("robz_shatter_none")
					else volume "shieldl8"
					("robz_shatter_none")
					else volume "shieldl9"
					("robz_shatter_none")
					else volume "shieldl10"
					("robz_shatter_none")
					else volume "shieldr1"
					("robz_shatter_none")
					else volume "shieldr2"
					("robz_shatter_none")
					else volume "shieldr3"
					("robz_shatter_none")
					else volume "shieldr4"
					("robz_shatter_none")
					else volume "shieldr5"
					("robz_shatter_none")
					else volume "shieldr6"
					("robz_shatter_none")
					else volume "shieldr7"
					("robz_shatter_none")
					else volume "shieldr8"
					("robz_shatter_none")
					else volume "shieldr9"
					("robz_shatter_none")
					else volume "shieldr10"
					("robz_shatter_none")
					else volume "mgun_shield"
					("robz_shatter_none")
					else volume "mgun_shield1"
					("robz_shatter_none")
					else volume "mgun_shield2"
					("robz_shatter_none")
					else volume "detail1"
					("robz_shatter_none")
					else volume "detail2"
					("robz_shatter_none")
					else volume "detail2_1"
					("robz_shatter_none")
					else volume "detail2_2"
					("robz_shatter_none")
					else volume "detail3"
					("robz_shatter_none")
					else volume "detail4"
					("robz_shatter_none")
					else volume "detail5"
					("robz_shatter_none")
					else volume "detail6"
					("robz_shatter_none")
					else volume "detail7"
					("robz_shatter_none")
					else volume "zip1"
					("robz_shatter_none")
					else volume "zip2"
					("robz_shatter_none")
					else volume "zipl1"
					("robz_shatter_none")
					else volume "zipl2"
					("robz_shatter_none")
					else volume "zipl3"
					("robz_shatter_none")
					else volume "zipr1"
					("robz_shatter_none")
					else volume "zipr2"
					("robz_shatter_none")
					else volume "zipr3"
					("robz_shatter_none")
					else volume "cupola"
					("robz_shatter_none")
					; 2026-12-06 (owner: "Add a thin plate behind the mantlet if there is not anything there. That is the turret hit box"): the 0.1 mm turret plate behind a mantlet (tag mantlet_plate, build/mantletplate) is not a main plate: no second shatter roll after the one on the mantlet; before turret, which it also carries; was: none (no such volume)
					else volume "mantlet_plate"
					("robz_shatter_none")
					; 2026-11-29 (owner: "do R1 for now is fine"; box pass): armor1 / armor2 are the added 25 mm engine-deck side
					;   plates of the Cromwell IV / VI / VII / VIII, not main plates: no shatter roll. Was: not named; they fell to
					;   the final else, which also gives no roll; named here so a later body tag on them cannot make them roll.
					else volume "armor1"
					("robz_shatter_none")
					else volume "armor2"
					("robz_shatter_none")
					else volume "track"
					("robz_shatter_none")
					else volume "trackleft"
					("robz_shatter_none")
					else volume "trackright"
					("robz_shatter_none")
					else volume "trackl"
					("robz_shatter_none")
					else volume "trackr"
					("robz_shatter_none")
					else volume "tracklright"
					("robz_shatter_none")
					else volume "body"
					("robz_shatter_roll" chance(%shell_shatter))
					else volume "body2"
					("robz_shatter_roll" chance(%shell_shatter))
					else volume "body3"
					("robz_shatter_roll" chance(%shell_shatter))
					else volume "turret"
					("robz_shatter_roll" chance(%shell_shatter))
					else volume "mantlet"
					("robz_shatter_roll" chance(%shell_shatter))
					else volume "mantlet_gun"
					("robz_shatter_roll" chance(%shell_shatter))
					else volume "mantled"
					("robz_shatter_roll" chance(%shell_shatter))
					; 2026-12-03 (owner: "102.2 yes", fix the plain faults): mantlet1 counts as mantlet (l335, l335c, l35lf name it without a tag); a mantlet1 the def tags gun (ho-ri_1) keeps
					;   the gun result (no roll). Was: mantlet1 fell to the else below, no roll.
					else volume "mantlet1"
					{if volume "gun" ("robz_shatter_none") else ("robz_shatter_roll" chance(%shell_shatter))}
					else	; 2026-11-29 (owner: "do R1 for now is fine"): engine, gun and every other volume, no roll; was a roll (engine, gun) or a roll + alert
					("robz_shatter_none")
				}
			}
			{if not tagged "shell_shattered"
				{if stuff "shell"
					{if volume "body"
						{damage_report "penetration" "<c(FF1F00)>Penetration<c(FFFFFF)>"}
						else volume "body2"
						{damage_report "penetration" "<c(FF1F00)>Penetration<c(FFFFFF)>"}
						else volume "body3"
						{damage_report "penetration" "<c(FF1F00)>Penetration<c(FFFFFF)>"}
						else volume "turret"
						{damage_report "penetration" "<c(FF1F00)>Penetration<c(FFFFFF)>"}
						else volume "engine"
						{damage_report "penetration" "<c(FF1F00)>Penetration<c(FFFFFF)>"}
						else volume "gun"
						{damage_report "penetration" "<c(FF1F00)>Penetration<c(FFFFFF)>"}
						else volume "mantlet"
						{damage_report "penetration" "<c(FF1F00)>Penetration<c(FFFFFF)>"}
						; 2026-12-03 (owner: "102.2 yes", fix the plain faults): mantlet1 counts as mantlet; was no report for it
						else volume "mantlet1"
						{damage_report "penetration" "<c(FF1F00)>Penetration<c(FFFFFF)>"}
					}
				}
				{set "penetrated" 1}
				{delay 0.2
					{set "penetrated" 0}
				}
				; 2026-12-06 (owner: "Add a thin plate behind the mantlet if there is not anything there. That is the turret hit box"): ALERT robz_mantlet_plate_no_turret: a pierced plate_mantlet volume (the turret hit box behind the mantlet, build/mantletplate) without the turret tag runs no turret rows: its def block {volume "plate_mantlet" {tags "turret" "mantlet_plate"} ...} is missing, for example in a stale whole-file copy of a sub-mod. Costs one tag test per pierce.
				{if volume "plate_mantlet" {if not volume "turret" {con "ROBZ-ALERT robz_mantlet_plate_no_turret: a plate_mantlet volume has no turret tag, so a shell through the mantlet does no turret damage; add the def block from build/mantletplate (or rerun gen_copies.js of the sub-mod), in tank.inc damage_process_pierce"}}}
				("gun_hit" rand(%pierce_gun_main))
				("track_hit" max_rand(%pierce_front_back_track) min_rand(%pierce_left_right_track))
				{if volume "body"
					{if "internal_fire"
						{burn fx "smoke_dead_tank1"}
					}
					{burn fx "smoke_dead_tank3" fake}
					{if rand %pierce_body__kill_charger {kill_crew "charger"}}
					{if rand %pierce_body__kill_driver {kill_crew "driver"}}
					{if rand %pierce_body__kill_gunner_main {kill_crew "gunner"}}
					{if rand %pierce_body__kill_commander {kill_crew "commander"}}
					{if rand %pierce_body__kill_gunner2 {kill_crew "gunner2"}}
					{if rand %pierce_body__kill_gunner2 {kill_crew "gunner1"}}	; 2026-12-31: seats of the 6th and 7th man, see robz_crew_more in safety_spall.inc. Was: never hit
					{if rand %pierce_body__kill_gunner2 {kill_crew "gunner3"}}
					; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): 0.5 s after the crew kill rolls (after a same-hit knock-out has set its tag), grey Abandoned: Can Be Recrewed when no crew can work the vehicle and it is not knocked out (robz_endstate.inc). Was: none, all crew killed showed no line
					{delay 0.5 ("robz_end_abandon_check")}
					; 2026-12-04 owner: "Fuel tanks should themselves not cause a fire for now. Engine fires are fine"; answer 2 "Shells too" (job noexplode): a hull pierce no longer
					;   starts the fuel leak fire chain (fuel_leak, general_scripts_defines.inc). Was the three lines below, for now commented out.
					;   The engine pierce fuel leak (x 0.7, engine volume) and the engine fire stay.
					;{if rand (* %pierce_engine__fuel_leak 0.1)
					;	{call "fuel_leak"}
					;}
					{call "flamer_tank_chance"}
					; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W7 ammunition fire by rack zone, face and fill (safety_fire.inc),
					;   plus the electrical fire roll. Was: ("ammunition_loads" rand(%pierce_body__ammo_fire) ammo(250 / 300 / 360))
					;   by the flags light_tank / medium_tank / heavy_tank, 250 otherwise.
					; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9); gate added at review by Claude: a round class whose old
					;   chance %pierce_body__ammo_fire is 0 (bullet, cumulative_charge) still starts no ammunition or electrical fire; x 1000 = always for the rest
					; 2026-11-30 owner: "60.2 c for now, note it": a small round (row argument fire_old_ammo 1: staff ptr, 20mm, shell_small_apcr) runs the
					;   old line again, ("ammunition_loads" rand(%pierce_body__ammo_fire) ammo(250 / 300 / 360 by class)), then only the
					;   electrical roll; every other class keeps the rack-zone rule. Was: ("robz_fire_pierce_body") for every class with a
					;   chance over 0. The zero-chance gate stays outside: bullet and cumulative_charge rows with 0 start nothing.
					{if rand (* %pierce_body__ammo_fire 1000)
						{if rand (* %fire_old_ammo 1000) ("robz_fire_old_body" chance(%pierce_body__ammo_fire))
							else ("robz_fire_pierce_body")
						}
					}
					{if rand (* %pierce_internal_damage 0.8)
						{if not "internal_damage"
							{set "internal_damage" 1}
							;{components "internal_components" break}
							{reset_manual_control}
							{able select 0}
							{able repaired 0}
							{call "notify_break"}
							{tags add "destroyed"}
							; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the one knock-out line of robz_endstate.inc, part tag end, red Knocked Out: Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": no line when the vehicle already has its end line. Was: {damage_report "internal" "<c(FF1F00)>Knocked out<c(FFFFFF)>"}
							("robz_end_ko")
							{delay 3 1
								{call "engine stop view"}
								{crew_emit}
								{delay 2{crew_emit}}
								{delay 4{crew_emit}}
								{delay 6{crew_emit}}
								{delay 7 {call "mp_destroy"}}	; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A4): the knock-out ends as a wreck, as safety_fire.inc robz_fire_ko. Was: tag destroyed only, no mp_destroy
							}
						}
					}
					{if "turret"
						{if rand (* %pierce_turret_drive_break 0.05)
							{if not "turret_drive_destroyed"
								{set "turret_drive_destroyed" 1}
								{components "turret_drive" destroy}
								{damage_report "turret_drive" "<c(FF1F00)>Horizontal turret drive destroyed<c(FFFFFF)>"}
								{ik_enable "turret" 0}
							}
							else rand (* %pierce_turret_drive_break 0.25)
							{if work "turret_drive"
								{components "turret_drive" break}
								{damage_report "turret_drive" "<c(FFFF00)>Horizontal turret drive damaged<c(FFFFFF)>"}
								{ik_enable "turret" 0}
							}
						}
						{if rand (* %pierce_gun_breech 0.2)
							;{if work "gun_breech"
								;{components "gun_breech" break}
								;{damage_report "gun_breech" "<c(FFFF00)>Gun breech damaged<c(FFFFFF)>"}
							;; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken breech hit again: 0.3 destroy (robz_redblack.inc).
							;;   Was: nothing on a broken breech (if work only).
							;else broken "gun_breech" 1 ("robz_rb" p(gun_breech) k(0.3) r(empty))
							;}
							; 2026-12-11 owner: "breach box should be a gun component": this roll damages the main gun, by the gun rules (red when it works, then 0.2 to
							;   black with the gun text, robz_redblack.inc; was 0.3 to a black breech); the report still names the breech.
							;   ALERT robz_breech_part_left: a part gun_breech still exists (a def keeps its own). ALERT robz_breech_no_gun_part:
							;   the roll found no gun part to break. Was: the commented block above, on part gun_breech
							{if work "gun_breech" 1 {con "ROBZ-ALERT robz_breech_part_left: a part gun_breech exists, the breech box should be part gun (tank_unarmed.ext), in tank.inc damage_process_pierce body, turret"}}
							{if work "gun"
								{components "gun" break}
								{if not broken "gun" 1 {if not destroyed "gun" 1 {con "ROBZ-ALERT robz_breech_no_gun_part: a breech roll found no gun part to break, in tank.inc damage_process_pierce body, turret"}}}
								{damage_report "gun" "<c(FFFF00)>Gun breech damaged<c(FFFFFF)>"}
							else broken "gun" 1 ("robz_rb" p(gun) k(0.2) r(gun_destroyed))
							}
						}
					}
					{if not "turret"
						{if rand %pierce_gun_breech
							;{if work "gun_breech"
								;{components "gun_breech" break}
								;{damage_report "gun_breech" "<c(FFFF00)>Gun breech damaged<c(FFFFFF)>"}
							;; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken breech hit again: 0.3 destroy (robz_redblack.inc).
							;;   Was: nothing on a broken breech (if work only).
							;else broken "gun_breech" 1 ("robz_rb" p(gun_breech) k(0.3) r(empty))
							;}
							; 2026-12-11 owner: "breach box should be a gun component": this roll damages the main gun, by the gun rules (red when it works, then 0.2 to
							;   black with the gun text, robz_redblack.inc; was 0.3 to a black breech); the report still names the breech.
							;   ALERT robz_breech_part_left: a part gun_breech still exists (a def keeps its own). ALERT robz_breech_no_gun_part:
							;   the roll found no gun part to break. Was: the commented block above, on part gun_breech
							{if work "gun_breech" 1 {con "ROBZ-ALERT robz_breech_part_left: a part gun_breech exists, the breech box should be part gun (tank_unarmed.ext), in tank.inc damage_process_pierce body, no turret"}}
							{if work "gun"
								{components "gun" break}
								{if not broken "gun" 1 {if not destroyed "gun" 1 {con "ROBZ-ALERT robz_breech_no_gun_part: a breech roll found no gun part to break, in tank.inc damage_process_pierce body, no turret"}}}
								{damage_report "gun" "<c(FFFF00)>Gun breech damaged<c(FFFFFF)>"}
							else broken "gun" 1 ("robz_rb" p(gun) k(0.2) r(gun_destroyed))
							}
						}
					}
					{if hit_side front
						{if rand (* %pierce_transmission_break 0.3)
							; 2026-12-22 owner: "Make sure all armored cars have a transmission": the flag transmission_destroyed is set only on a unit that
							;   has the part, working or broken (as robz_mod_transmission); on a unit without it the flag blocked the engine
							;   toggle with a wrong report. A broken part is still destroyed here. The number 1 in the work tests below needs
							;   a real part. Chances unchanged. Was: {if not "transmission_destroyed" {set "transmission_destroyed" 1}
							;   {call "transmission_break"}} with no part test, and {if work "transmission" three times
							{if work "transmission" 1
								{if not "transmission_destroyed"
									{set "transmission_destroyed" 1}
									{call "transmission_break"}
								}
								else broken "transmission" 1
								{if not "transmission_destroyed"
									{set "transmission_destroyed" 1}
									{components "transmission" destroy}
									{damage_report "transmission" "<c(FF1F00)>Transmission destroyed<c(FFFFFF)>"}
								}
							}
							else rand (* %pierce_transmission_break 0.85)
							{if work "transmission" 1
								{call "transmission_break"}
							}
						}
						else hit_side back
						{if rand (* %pierce_transmission_break 0.2)
							{if work "transmission" 1
								{call "transmission_break"}
							}
						}
						else
						{if rand (* %pierce_transmission_break 0.4)
							{if work "transmission" 1
								{call "transmission_break"}
							}
						}
					}
					{if rand %pierce_body__body_brake
						{if work "body"
							{components "body" break}
							{unlink_trailer}
							{call "stat_body_break"}
							{damage_report "body" "component/body_break"}
							; 2026-11-29 W5 (owner: "31.4 drop", its flag names are freed): was {set "armor_heavydamage" 1}, read only by the old ladder
							; 2026-12-22 owner: "Do both, but we need better handling for no valid door" (job hullbail): {on break} of the body calls
							;   robz_hull_bail (select off, guns off, everybody out until nobody is aboard); a pierce of an already broken hull
							;   makes sure that it runs. Was in both branches: crew_emit 2, 4 and 6 s later and no more; and select 0 here.
							else
							{call "robz_hull_bail"}
						}
						else rand (* %pierce_body__body_destroy 0.75)
						{call "mp_destroy"}
						;{if rand 0.35
						;{call "explosive_broken"}
						;}
						{delay 2
							{able "select" 0}
						}
						else operatable
						;{damage_report "body" "component/shock"}
						else
					;{damage_report "body" "component/body_pierced"}
					}

					;================
					{if operatable
						{if "crew_emit_time"
							{if rand (* %pierce_crew_bail 0.5)
								{delay 3 1
									{reset_manual_control}
									{call "engine stop view"}
									{able select 0}
									{able repaired 0}
									{call "notify_break"}
									; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the intact-bail line of robz_endstate.inc, part tag end, yellow Crew Bailing: Vehicle Intact; and "knocked out can pop up after hull destroyed": no line on a knocked out or destroyed vehicle (robz_end_bail_on_dead alert instead). Was: {damage_report "crew" "crew bailing"}
									("robz_end_bail")
									{crew_emit}
									{delay 2{crew_emit}}
									{delay 4{crew_emit}}
									{delay 6{crew_emit}}
									{call "crew_bail_timer"}
								}
							}
						}
						{if not "crew_emit_time"
							{set "crew_emit_time" 1}
							{delay (* %crew_shock_time 2)
								{set "crew_emit_time" 0}
							}
						}
						; 2026-12-22 owner: "yes" to "Stop a short stun from ending a longer one early": the stun holds the tags pw_ and ph_ with the
						;   name of this row and ends in robz_stun_over (general_scripts_defines.inc). A row with stun 0 (every bullet row)
						;   does not touch weapons, turret and driving any more. Was: the end gave everything back here, whatever else ran.
						{if rand (* %crew_shock_time 1000000)
							{tags add "robz_wpn_off pw_%staff"}	; robz_wpn_off: the weapons are off for a stun, read by the burst pauses
							{if work "mover"
								{chassis_work 0}
								{tags add "stopped ph_%staff"}
							}
							{if work "turret"
								{ik_enable "turret" 0}
								{tags add "turr_jummed"}
							}
							{weapon_work "gun" 0}{weapon_work "gun1_2" 0}{weapon_work "gun2" 0}{weapon_work "mgun" 0}{weapon_work "mgun1" 0}{weapon_work "mgun2" 0}{weapon_work "mgun3" 0}
							{delay (* %crew_shock_time 0.5) {tags remove "ph_%staff"}{call "robz_stun_over"}}
							{delay %crew_shock_time {tags remove "pw_%staff"}{call "robz_stun_over"}}
						}
					}
					else volume "turret"
					{if "internal_fire"
						{burn fx "smoke_dead_tank1"}
					}
					{burn fx "smoke_dead_tank3" fake}
					{if rand %pierce_turret__explosive
						{call "stat_break"}
						{delay 0.2
							; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode): through the gate, was {call "_explosion"}
							{call "explosion"}
						}
					}
					; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q1): an AP hit no longer throws the turret of a live tank or armoured
					;   car; the turret goes only on an ammunition or HE-load detonation (cut_parts). The tank_*.inc pierce_turret__tear
					;   arguments stay as written but are no longer read. Was:
;					{if rand %pierce_turret__tear
;						{if not "turret_teared"
;							{call "tear_turret_ap"}
;							{view stop "smoke4_7"}
;							{view stop "smoke4_5"}
;						}
;					}
					; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W7 ammunition fire by rack zone, face and fill (safety_fire.inc),
					;   plus the electrical fire roll. Was: ("ammunition_loads" rand(%pierce_turret__ammo_fire) ammo(250 / 290 / 340))
					;   by the flags light_tank / medium_tank / heavy_tank, 250 otherwise.
					; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9); gate added at review by Claude: a round class whose old
					;   chance %pierce_turret__ammo_fire is 0 (bullet, cumulative_charge) still starts no ammunition or electrical fire; x 1000 = always for the rest
					; 2026-11-30 owner: "60.2 c for now, note it": a small round (row argument fire_old_ammo 1: staff ptr, 20mm, shell_small_apcr) runs the
					;   old line again, ("ammunition_loads" rand(%pierce_turret__ammo_fire) ammo(250 / 290 / 340 by class)), then only the
					;   electrical roll; every other class keeps the rack-zone rule. Was: ("robz_fire_pierce_turret") for every class with a
					;   chance over 0. The zero-chance gate stays outside: bullet and cumulative_charge rows with 0 start nothing.
					{if rand (* %pierce_turret__ammo_fire 1000)
						{if rand (* %fire_old_ammo 1000) ("robz_fire_old_turret" chance(%pierce_turret__ammo_fire))
							else ("robz_fire_pierce_turret")
						}
					}
					{if rand (* %pierce_internal_damage 0.6)
						{if not "internal_damage"
							{set "internal_damage" 1}
							{reset_manual_control}
							{call "engine stop view"}
							{able select 0}
							{able repaired 0}
							{call "notify_break"}
							{tags add "destroyed"}
							; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the one knock-out line of robz_endstate.inc, part tag end, red Knocked Out: Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": no line when the vehicle already has its end line. Was: {damage_report "internal" "<c(FF1F00)>Knocked out<c(FFFFFF)>"}
							("robz_end_ko")
							{delay 3 1
								{call "engine stop view"}
								{crew_emit}
								{delay 2{crew_emit}}
								{delay 4{crew_emit}}
								{delay 6{crew_emit}}
								{delay 7 {call "mp_destroy"}}	; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A4): the knock-out ends as a wreck, as safety_fire.inc robz_fire_ko. Was: tag destroyed only, no mp_destroy
							}
						}
					}
					{if "turret"
						{if rand (* %pierce_turret_drive_break 0.4)
							{if not "turret_drive_destroyed"
								{set "turret_drive_destroyed" 1}
								{components "turret_drive" destroy}
								{damage_report "turret_drive" "<c(FF1F00)>Horizontal turret drive destroyed<c(FFFFFF)>"}
								{ik_enable "turret" 0}
							}
							else rand %pierce_turret_drive_break
							{if work "turret_drive"
								{components "turret_drive" break}
								{damage_report "turret_drive" "<c(FFFF00)>Horizontal turret drive damaged<c(FFFFFF)>"}
								{ik_enable "turret" 0}
							}
						}
						{if rand %pierce_gun_breech
							;{if work "gun_breech"
								;{components "gun_breech" break}
								;{damage_report "gun_breech" "<c(FFFF00)>Gun breech damaged<c(FFFFFF)>"}
							;; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken breech hit again: 0.3 destroy (robz_redblack.inc).
							;;   Was: nothing on a broken breech (if work only).
							;else broken "gun_breech" 1 ("robz_rb" p(gun_breech) k(0.3) r(empty))
							;}
							; 2026-12-11 owner: "breach box should be a gun component": this roll damages the main gun, by the gun rules (red when it works, then 0.2 to
							;   black with the gun text, robz_redblack.inc; was 0.3 to a black breech); the report still names the breech.
							;   ALERT robz_breech_part_left: a part gun_breech still exists (a def keeps its own). ALERT robz_breech_no_gun_part:
							;   the roll found no gun part to break. Was: the commented block above, on part gun_breech
							{if work "gun_breech" 1 {con "ROBZ-ALERT robz_breech_part_left: a part gun_breech exists, the breech box should be part gun (tank_unarmed.ext), in tank.inc damage_process_pierce turret"}}
							{if work "gun"
								{components "gun" break}
								{if not broken "gun" 1 {if not destroyed "gun" 1 {con "ROBZ-ALERT robz_breech_no_gun_part: a breech roll found no gun part to break, in tank.inc damage_process_pierce turret"}}}
								{damage_report "gun" "<c(FFFF00)>Gun breech damaged<c(FFFFFF)>"}
							else broken "gun" 1 ("robz_rb" p(gun) k(0.2) r(gun_destroyed))
							}
						}
					}
					{if rand (* %pierce_gun_drive_break 0.4)
						{if not "vertical_drive_destroyed"
							{set "vertical_drive_destroyed" 1}
							; 2026-12-03 Owner 2026-12-03: "Also make sure all the properties, tags, and components and all their relevant scripting makes sense."
							; was {components "turret_drive" destroy}: this roll sets vertical_drive_destroyed and reports the vertical drive,
							; the else branch breaks vertical_drive, so the turret drive was destroyed by mistake.
							{components "vertical_drive" destroy}
							{if not destroyed "vertical_drive" 1 {con "ROBZ-ALERT robz_vertical_drive_no_part: no vertical_drive part was destroyed (none on this tank, or mp without the part), tank.inc damage_process_pierce turret roll"}}
							{damage_report "vertical_drive" "<c(FF1F00)>Vertical gun drive destroyed<c(FFFFFF)>"}
							{ik_enable "gun_rot" 0}
						}
						else rand %pierce_gun_drive_break
						{if work "vertical_drive"
							{components "vertical_drive" break}
							{damage_report "vertical_drive" "<c(FFFF00)>Vertical gun drive damaged<c(FFFFFF)>"}
							{ik_enable "gun_rot" 0}
						}
					}
					{if rand %pierce_turret__turret_destroy
						{call "turret_destroyed"}
						; 2026-11-29 W5 (owner: "31.4 drop", its flag names are freed): was {set "turretarmor_spall" 1}, read only by the old ladder
					}
					;{if rand (* %pierce_turret__gun_destroy 0.75)
					;	{if not "gun_destroyed"
					;		{set "gun_destroyed" 1}
					;		{components "gun" destroy}
					;		{damage_report "gun" "component/gun_destroyed"}
					;	}
					;}
					{if hit_side front
						{if rand (* %pierce_turret_front__gun_brake 0.5)
							{if work "gun"
								{components "gun" break}
								{damage_report "gun" "component/gun_broken"}
							; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken gun hit again: 0.2 destroy (robz_redblack.inc).
							;   Was: nothing on a broken gun (if work only).
							else broken "gun" 1 ("robz_rb" p(gun) k(0.2) r(gun_destroyed))
							}
						}
						{if rand (* %pierce_turret_front__turret_brake 0.5)
							; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken turret hit again: 0.3 destroy (robz_redblack.inc).
							;   Was: {components "turret" break} alone, a no-op on a broken turret.
							{if broken "turret" 1 ("robz_rb" p(turret) k(0.3) r(empty)) else {components "turret" break}}
							; 2026-11-29 W5 (owner: "31.4 drop", its flag names are freed): was {set "turretarmor_heavydamage" 1}, read only by the old ladder
							{ik_enable "turret" 0}
						}
						else hit_side back
						{if rand (* %pierce_turret_back__gun_brake 0.5)
							{if work "gun"
								{components "gun" break}
								{damage_report "gun" "component/gun_broken"}
							; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken gun hit again: 0.2 destroy (robz_redblack.inc).
							;   Was: nothing on a broken gun (if work only).
							else broken "gun" 1 ("robz_rb" p(gun) k(0.2) r(gun_destroyed))
							}
						}
						{if rand (* %pierce_turret_back__turret_brake 0.6)
							; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken turret hit again: 0.3 destroy (robz_redblack.inc).
							;   Was: {components "turret" break} alone, a no-op on a broken turret.
							{if broken "turret" 1 ("robz_rb" p(turret) k(0.3) r(empty)) else {components "turret" break}}
							; 2026-11-29 W5 (owner: "31.4 drop", its flag names are freed): was {set "turretarmor_heavydamage" 1}, read only by the old ladder
							{ik_enable "turret" 0}
						}
						else
						{if rand (* %pierce_turret_left_right__gun_brake 0.75)
							{if work "gun"
								{components "gun" break}
								{damage_report "gun" "component/gun_broken"}
							; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken gun hit again: 0.2 destroy (robz_redblack.inc).
							;   Was: nothing on a broken gun (if work only).
							else broken "gun" 1 ("robz_rb" p(gun) k(0.2) r(gun_destroyed))
							}
						}
						{if rand (* %pierce_turret_left_right__turret_brake 0.6)
							; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken turret hit again: 0.3 destroy (robz_redblack.inc).
							;   Was: {components "turret" break} alone, a no-op on a broken turret.
							{if broken "turret" 1 ("robz_rb" p(turret) k(0.3) r(empty)) else {components "turret" break}}
							; 2026-11-29 W5 (owner: "31.4 drop", its flag names are freed): was {set "turretarmor_heavydamage" 1}, read only by the old ladder
							{ik_enable "turret" 0}
						}
					}
					{if rand %pierce_turret__kill_charger {kill_crew "charger"}}
					{if rand %pierce_turret__kill_driver {kill_crew "driver"}}
					{if rand %pierce_turret__kill_gunner_main {kill_crew "gunner"}}
					{if rand %pierce_turret__kill_commander {kill_crew "commander"}}
					{if rand %pierce_turret__kill_gunner2 {kill_crew "gunner2"}}
					{if rand %pierce_turret__kill_gunner2 {kill_crew "gunner1"}}	; 2026-12-31: seats of the 6th and 7th man, see robz_crew_more in safety_spall.inc. Was: never hit
					{if rand %pierce_turret__kill_gunner2 {kill_crew "gunner3"}}
					; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): 0.5 s after the crew kill rolls (after a same-hit knock-out has set its tag), grey Abandoned: Can Be Recrewed when no crew can work the vehicle and it is not knocked out (robz_endstate.inc). Was: none, all crew killed showed no line
					{delay 0.5 ("robz_end_abandon_check")}

					;==============
					{if operatable
						{if "crew_emit_time"
							{if rand (* %pierce_crew_bail 0.4)
								{delay 3 1
									{call "engine stop view"}
									{reset_manual_control}
									{able select 0}
									{able repaired 0}
									{call "notify_break"}
									; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the intact-bail line of robz_endstate.inc, part tag end, yellow Crew Bailing: Vehicle Intact; and "knocked out can pop up after hull destroyed": no line on a knocked out or destroyed vehicle (robz_end_bail_on_dead alert instead). Was: {damage_report "crew" "crew bailing"}
									("robz_end_bail")
									{crew_emit}
									{delay 2{crew_emit}}
									{delay 4{crew_emit}}
									{delay 6{crew_emit}}
									{call "crew_bail_timer"}
								}
							}
						}
						; 2026-12-22 owner: "yes" to "Stop a short stun from ending a longer one early": as in the hull branch above, tag pt_ and the
						;   name of this row. Was: the end gave weapons and turret back here, whatever else ran.
						{if rand (* %crew_shock_time 1000000)
							{tags add "robz_wpn_off pt_%staff turr_jummed"}
							{ik_enable "turret" 0}
							{weapon_work "gun" 0}{weapon_work "gun1_2" 0}{weapon_work "gun2" 0}{weapon_work "mgun" 0}{weapon_work "mgun1" 0}{weapon_work "mgun2" 0}{weapon_work "mgun3" 0}
							{delay %crew_shock_time {tags remove "pt_%staff"}{call "robz_stun_over"}}
						}
					}
					else volume "mantlet"
					{burn fx "smoke_dead_tank3" fake}
					; 2026-12-05 owner: "Guns hit directly by comparably very large blasts or AP shells should create a tag that can cause a chance for the gun to be destroyed permanetly" (job gunrocket): the destroy roll now needs the unit tag robz_gun_bighit (robz_gun_bighit.inc, same chance);
					;   was: the destroy roll of the row value x 0.1 on every mantlet pierce, tagged or not
					; 2026-12-06 (owner 2026-12-06: "do the mantlet fix and wreck fix as you suggest", open item N-532): one gun roll per pierce. A mantlet the def also tags gun (26 defs: su76, grant_m3, hetzer, flammpz38, jagdpanzer_iv_l48, cometa34, black_prince, 13 M4, su122 mantlet2) already rolled gun_hit above (pierce_gun_main, destroy and break), so it skips the mantlet gun rows; as the mantlet1 branch below does. Was: both rolls ran
					; 2026-12-10 owner: "mantlet penetration and wear should be able to break gun elevation and the gun itself":
					;   elevation jam roll by shell class (safety_pool.inc). Was: none
					; 2026-12-22 owner: "mantlet damage having no practical effect": the jam roll is outside the not-gun gate, a mantlet also
					;   tagged gun (Sherman, Hetzer, SU-122 ...) jams too; the gun rolls stay gated (N-532). Was: inside the gate
					("robz_mantlet_pierce")
					{if not volume "gun"
					("robz_rgb_pre_mantlet" p(%pierce_mantlet__gun_destroy))
					{if tagged "rgb_d"
						{if not "gun_destroyed"
							{set "gun_destroyed" 1}
							{components "gun" destroy}
							{damage_report "gun" "component/gun_destroyed"}
						}
						else rand (* %pierce_mantlet__gun_brake 0.7)
						{if work "gun"
							{components "gun" break}
							{damage_report "gun" "component/gun_broken"}
						; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken gun hit through the mantlet: 0.1 destroy (robz_redblack.inc).
						;   Was: nothing on a broken gun (if work only).
						else broken "gun" 1 ("robz_rb" p(gun) k(0.1) r(gun_destroyed))
						}
						else
					;{call "turret_break"}
					}
					}	; 2026-12-06 N-532: end of the not-gun gate
					;{if rand %pierce_turret_front__turret_brake
					;   {components "turret" break}
					;}
					; 2026-12-03 (owner: "102.2 yes", fix the plain faults): mantlet1 counts as mantlet (l335, l335c, l35lf name it without a tag); a mantlet1 the def tags gun (ho-ri_1) keeps
					;   the gun result (nothing). Same rows as the mantlet branch above. Was: mantlet1 matched no branch here.
					else volume "mantlet1"
					("robz_mantlet_pierce")	; 2026-12-22 owner: "mantlet damage having no practical effect": jam roll as volume mantlet. Was: none
					{if not volume "gun"
						{burn fx "smoke_dead_tank3" fake}
						; 2026-12-05 owner: "Guns hit directly by comparably very large blasts or AP shells should create a tag that can cause a chance for the gun to be destroyed permanetly" (job gunrocket): the destroy roll now needs the unit tag robz_gun_bighit (robz_gun_bighit.inc, same chance);
						;   was: the destroy roll of the row value x 0.1 on every mantlet pierce, tagged or not
						("robz_rgb_pre_mantlet" p(%pierce_mantlet__gun_destroy))
						{if tagged "rgb_d"
							{if not "gun_destroyed"
								{set "gun_destroyed" 1}
								{components "gun" destroy}
								{damage_report "gun" "component/gun_destroyed"}
							}
							else rand (* %pierce_mantlet__gun_brake 0.7)
							{if work "gun"
								{components "gun" break}
								{damage_report "gun" "component/gun_broken"}
							; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken gun hit through mantlet1: 0.1 destroy (robz_redblack.inc).
							;   Was: nothing on a broken gun (if work only).
							else broken "gun" 1 ("robz_rb" p(gun) k(0.1) r(gun_destroyed))
							}
						}
					}
					else volume "explosive"
					{if rand (* %pierce_inventory__explosive 0.8)
						{call "explosion"}
						{damage_report "body" "component/inventory_broken"}
					}
					else volume "fuel"
					; 2026-12-10 (merge for worker I) owner: "fuel tanks should probably have their own fire control since most of them are outside and had controls for this."
					;   owner: "greatly increase fire chance on engine hits via incendiary ammo" - "engine penetrations that is. Go by realistic numbers": a pierced fuel volume rolls the engine fire chance of the row. Was: none
					{if rand (* %fire_engine 1000000) ("robz_fire_engine_pierce" petrol(%fire_engine))}
					else volume "engine"
					; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W7 engine fire roll on every engine pierce (safety_fire.inc), was the dead
					;   _burn row below (commented out, inside the brake roll)
					; 2026-11-30 owner: "60.3 a": the row gives the petrol chance (fire_engine: 0.10 for bullet, ptr, 20mm; 0.25 for the rest).
					;   Was: ("robz_fire_engine_pierce") with 0.25 for every class
					; 2026-12-04 owner: "Rounds and scripts": the call runs only when the row gives a fire chance, so fire_engine(0) (pistol, rifle ball, rifle AP,
					;   HMG ball rows) starts no fire, also not the worn +0.05 of safety_fire.inc. rand above 1 is always true
					;   (as safety_fire.inc robz_fire_engine_pierce). Was the call without the test.
					{if rand (* %fire_engine 1000000) ("robz_fire_engine_pierce" petrol(%fire_engine))}
					; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A3):
					;   the fuel leak roll is off: fuel tanks start no fire (owner rule, job nofuelfire), and fuel_leak of
					;   tank/general_scripts_defines.inc ends in a fuel fire. This was its only live caller; the handler, its defines
					;   fuel_leak_fire and fuel_leak_explosion and the pierce_engine__fuel_leak arguments stay unchanged so the row
					;   can come back. Was the three lines below.
					;{if rand (* %pierce_engine__fuel_leak 0.7)
					;	{call "fuel_leak"}
					;}
					{if rand (* %pierce_engine__engine_brake 0.3)
						; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" the destroy roll (same chance) also takes a broken engine.
						;   Was: {if work "engine"}, a broken engine was never destroyed by pierce.
						{if not destroyed "engine" 1
							{components "engine" destroy}
							{damage_report "engine" "<c(FF1F00)>Engine destroyed<c(FFFFFF)>"}
							{call "engine fullstop"}
						}
						else rand %pierce_engine__engine_brake
						{if work "engine"
							{components "engine" break}
							{call "engine fullstop"}
						}
						; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W7 dead row removed, the engine fire is now
						;   ("robz_fire_engine_pierce") above. Was: {if rand %pierce_engine__engine_burn {delay 3 2 ;{call "_burn"}}}
					}
				}
				{if component "armor_hull"
					{if stuff "shell_big"
						("cut_shield_part" args "armor_hull")
						else stuff "shell_big_no_filler"	; 2026-11-29 (owner: "Add the big caliber no filler and fit it in design"): as shell_big
						("cut_shield_part" args "armor_hull")
						else stuff "size_big"
						("cut_shield_part" args "armor_hull")
					}
				}
				{if component "armor_turret"
					{if stuff "shell_big"
						("cut_shield_part" args "armor_turret")
						else stuff "shell_big_no_filler"	; 2026-11-29 (owner: "Add the big caliber no filler and fit it in design"): as shell_big
						("cut_shield_part" args "armor_turret")
						else stuff "size_big"
						("cut_shield_part" args "armor_turret")
					}
				}
				; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"
				;   (fault B-9): shieldr10, shieldl7, shieldl9 and shieldl10 are new in the three lists below. Was: these four skirt plates stayed on.
				{if component "shield"
					{if stuff "shell_big"
						("cut_shield_part" args "shieldr1")
						("cut_shield_part" args "shieldr2")
						("cut_shield_part" args "shieldr3")
						("cut_shield_part" args "shieldr4")
						("cut_shield_part" args "shieldr5")
						("cut_shield_part" args "shieldr6")
						("cut_shield_part" args "shieldr7")
						("cut_shield_part" args "shieldr8")
						("cut_shield_part" args "shieldr9")
						("cut_shield_part" args "shieldr10")
						("cut_shield_part" args "shieldl1")
						("cut_shield_part" args "shieldl2")
						("cut_shield_part" args "shieldl3")
						("cut_shield_part" args "shieldl4")
						("cut_shield_part" args "shieldl5")
						("cut_shield_part" args "shieldl6")
						("cut_shield_part" args "shieldl7")
						("cut_shield_part" args "shieldl8")
						("cut_shield_part" args "shieldl9")
						("cut_shield_part" args "shieldl10")
						else stuff "shell_big_no_filler"	; 2026-11-29 (owner: "Add the big caliber no filler and fit it in design"): as shell_big
						("cut_shield_part" args "shieldr1")
						("cut_shield_part" args "shieldr2")
						("cut_shield_part" args "shieldr3")
						("cut_shield_part" args "shieldr4")
						("cut_shield_part" args "shieldr5")
						("cut_shield_part" args "shieldr6")
						("cut_shield_part" args "shieldr7")
						("cut_shield_part" args "shieldr8")
						("cut_shield_part" args "shieldr9")
						("cut_shield_part" args "shieldr10")
						("cut_shield_part" args "shieldl1")
						("cut_shield_part" args "shieldl2")
						("cut_shield_part" args "shieldl3")
						("cut_shield_part" args "shieldl4")
						("cut_shield_part" args "shieldl5")
						("cut_shield_part" args "shieldl6")
						("cut_shield_part" args "shieldl7")
						("cut_shield_part" args "shieldl8")
						("cut_shield_part" args "shieldl9")
						("cut_shield_part" args "shieldl10")
						else stuff "size_big"
						("cut_shield_part" args "shieldr1")
						("cut_shield_part" args "shieldr2")
						("cut_shield_part" args "shieldr3")
						("cut_shield_part" args "shieldr4")
						("cut_shield_part" args "shieldr5")
						("cut_shield_part" args "shieldr6")
						("cut_shield_part" args "shieldr7")
						("cut_shield_part" args "shieldr8")
						("cut_shield_part" args "shieldr9")
						("cut_shield_part" args "shieldr10")
						("cut_shield_part" args "shieldl1")
						("cut_shield_part" args "shieldl2")
						("cut_shield_part" args "shieldl3")
						("cut_shield_part" args "shieldl4")
						("cut_shield_part" args "shieldl5")
						("cut_shield_part" args "shieldl6")
						("cut_shield_part" args "shieldl7")
						("cut_shield_part" args "shieldl8")
						("cut_shield_part" args "shieldl9")
						("cut_shield_part" args "shieldl10")
					}
				}
				{if "transmission_destroyed"
					{if "turret_drive_destroyed"
						{if not "internal_damage"
							{set "internal_damage" 1}
							{reset_manual_control}
							{call "engine stop view"}
							{able select 0}
							{able repaired 0}
							{call "notify_break"}
							{tags add "destroyed"}
							; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the one knock-out line of robz_endstate.inc, part tag end, red Knocked Out: Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": no line when the vehicle already has its end line. Was: {damage_report "components" "<c(FF1F00)>Destroyed beyond repair<c(FFFFFF)>"}
							("robz_end_ko")
							{delay 3 1
								{call "engine stop view"}
								{crew_emit}
								{delay 2{crew_emit}}
								{delay 4{crew_emit}}
								{delay 6{crew_emit}}
								{delay 7 {call "mp_destroy"}}	; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A4): the knock-out ends as a wreck, as safety_fire.inc robz_fire_ko. Was: tag destroyed only, no mp_destroy
							}
						}
					}
				}
			}
		};stuff
	)

	; 2026-12-24 godny merge: hit sounds of the godny "robz changes" set (workshop 3276952902): one sound per shell hit,
	;   penetration or ricochet, played from {on bullet_hit} of the class files (tank/tank_*.inc); {on pierce} there marks
	;   a pierce of real armour first. Replaces the four per-size {delay 0.1 start_sound wob_ricochet/wob_penetrate}
	;   blocks of damage_process_bullet_hit (they ran inside the rhl_once guard; 35 % chance of a ricochet sound, now always).
	;   Was: those four blocks. Script numbers behind this point move (running timers of older saves are lost once).
	; hit_sounds_pierce: {if stuff} {tags add snd_pen} for 0.1 s, not on skirts or add-on plates (component tags)
	;   e.g. ("hit_sounds_pierce")	; first line of {on pierce}
	(define "hit_sounds_pierce"
		{if stuff "shell"
			{if not component "shield"
			{if not component "shield_front"
			{if not component "shield1"
			{if not component "shield01"
			{if not component "shieldr1"
			{if not component "shieldl1"
			{if not component "shieldl6"
			{if not component "armor_hull"
			{if not component "armor_turret"
				{tags add "snd_pen"}
				{delay 0.1 {tags remove "snd_pen"}}
			}
			}
			}
			}
			}
			}
			}
			}
			}
		}
	)
	; hit_sound_play: one sound 0.05 s after the hit, hit/wob_penetrate_<size> when snd_pen is set, else hit/wob_ricochet_<size>
	;   size - text in the sound name: small, medium, large
	;   e.g. ("hit_sound_play" size(large))
	(define "hit_sound_play"
		{tags add "snd_hit"}
		{delay 0.05
			{if not tagged "shell_shattered"
				{if tagged "snd_pen"
					{start_sound "hit/wob_penetrate_%size"}
				else
					{start_sound "hit/wob_ricochet_%size"}
				}
			}
			{tags remove "snd_pen"}
			{tags remove "snd_hit"}
		}
	)
	; hit_sounds: AP-type shell hits (stuff pierce, no HEAT), size by class tag, at most one sound at a time (tag snd_hit)
	;   e.g. ("hit_sounds")	; first line of {on bullet_hit}
	(define "hit_sounds"
		{if stuff "shell pierce"
			{if not stuff "heat_shell"
				{if not tagged "snd_hit"
					{if stuff "shell_verybig"
						("hit_sound_play" size(large))
					else stuff "shell_maximum"
						("hit_sound_play" size(large))
					else stuff "size_medium"
						("hit_sound_play" size(large))
					else stuff "highvel_big"
						("hit_sound_play" size(large))
					else stuff "size_small"
						("hit_sound_play" size(medium))
					else stuff "size_minimum"
						("hit_sound_play" size(small))
					}
				}
			}
		}
	)

	; damage_process_bullet_hit: by Svoyak (makes {if} x7)
	;   staff - text in {if}
	;   hit_body__ammo_fire - {if}, [?] via "ammunition_loads", {if}, [?], {if}, [?] via "ammunition_loads_spall"
	;   hit_turret__ammo_fire - {if}, [?] via "ammunition_loads"
	;   imp - {impulse}, [?]
	;   hit_tank__kill_charger - {if}, [?]
	;   hit_tank__kill_gunner - {if}, [?]
	;   hit_tank__kill_driver - {if}, [?]
	;   hit_tank__kill_commander - {if}, [?]
	;   hit_tank__kill_gunner2 - {if}, [?]
	;   hit_tank__inter_spall - {if}, [?]
	;   crew_shock_time - {delay}, s via "crew_shock"
	;   hit_body__explosive - {if}, [?]
	;   hit_body__engine_brake - {if}, [?]
	;   hit_body__body_destroy - {if}, [?]
	;   hit_body__body_brake - {if}, [?]
	;   hit_engine__engine_brake - {if}, [?]
	;   hit_turret__explosive - {if}, [?]
	;   hit_turret_front__gun_brake - {if}, [?]
	;   hit_turret__turret_destroy - {if}, [?]
	;   hit_turret__turret_brake - {if}, [?]
	;   e.g. ("damage_process_bullet_hit" staff(highvel_medium) hit_body__explosive(0) hit_body__engine_burn(0) hit_body__body_destroy(0) hit_body__body_brake(0) hit_tank__inter_spall(0.075) hit_tank__kill_charger(0.1) hit_tank__kill_gunner(0.1) hit_tank__kill_driver(0.1) hit_tank__kill_commander(0.1) hit_tank__kill_gunner2(0.1) hit_body__ammo_fire(0.0132) hit_turret__ammo_fire(0.0066)  hit_body__engine_brake(0) crew_shock_time(6)  hit_turret__explosive(0) hit_turret_front__gun_brake(0) hit_turret__turret_destroy(0) hit_turret__turret_brake(0) imp(0) hit_tank__tank_destroy(0) hit_engine__engine_brake(0))
	(define "damage_process_bullet_hit"
		;====================================
		; 2026-11-29 W5, owner: "31.4 drop": the old armour-hit ladder in tank.inc, 1st hit report, 2nd body break, 3rd
		;   dead, goes with the old spall rows; penetrations follow only the new rules; its flag names are freed.
		;   the macros "armor_spall" and "turret_armor_spall" are removed. Was: per hit of the pool rows, by flags
		;   armor_damage, armor_heavydamage, armor_spall / turretarmor_*: report, then body break or turret break, then
		;   seat kills, ammo roll and mp_destroy or turret destroy; armor_hit blocked a second step for 0.2 s.
		;   Freed flag names: armor_damage armor_heavydamage armor_spall turretarmor_damage turretarmor_heavydamage
		;   turretarmor_spall armor_hit. Owner "31.1 keep": the pierce counter penetration_safety and damage_counter
		;   is not touched. Original: E:/arsenal-tmp/wave9/w5/orig/tank.inc lines 937-1023.
		;=========================================================
		; 2026-12-06 effdiag (owner: "you are mostly looking for the new script effects added in 1.31"): this define is expanded once per class row (7 rows in tank_medium.inc), so the
		;   blocks up to {if stuff "%staff"} ran 7 times per hit: 7 "Hit: ..." popups, 7 hit sounds, 7 dust spawns (trace
		;   pbtest run1 b1_01 hitreport.log 26203-26929). They now run once per hit: entity tag rhl_once, set here, cleared by
		;   the class files before the first and after the last row. Was: no guard. Rolls inside %staff are not touched.
		{if not tagged "rhl_once"
		{tags add "rhl_once"}
		{tags remove "sp_cap"}	; 2026-12-22: one spall capture per shell (below). Was: none
		{if stuff "shell"
			{if volume "engine"
				{damage_report "hit_engine" "Hit: Engine"}
			}
			{if volume "body"
				{if hit_side front
					{damage_report "hit_hull" "Hit: Hull front"}
					else hit_side back
					{damage_report "hit_hull" "Hit: Hull rear"}
					else hit_side left
					{damage_report "hit_hull" "Hit: Hull left side"}
					else hit_side right
					{damage_report "hit_hull" "Hit: Hull right side"}
					else hit_side top
					{damage_report "hit_hull" "Hit: Hull top"}
					else
					{damage_report "hit_hull" "Hit: Hull"}
				}
			}
			{if volume "turret"
				{if hit_side front
					{damage_report "hit_turret" "Hit: Turret front"}
					else hit_side back
					{damage_report "hit_turret" "Hit: Turret rear"}
					else hit_side left
					{damage_report "hit_turret" "Hit: Turret left side"}
					else hit_side right
					{damage_report "hit_turret" "Hit: Turret right side"}
					else hit_side top
					{damage_report "hit_turret" "Hit: Turret top"}
					else
					{damage_report "hit_turret" "Hit: Turret"}
				}
			}
			{if volume "mantlet"
				{damage_report "hit_mantlet" "Hit: Mantlet"}
			}
			; 2026-12-03 (owner: "102.2 yes", fix the plain faults): mantlet1 counts as mantlet unless the def tags it gun (then Hit: Main gun below); was no report
			{if volume "mantlet1" {if not volume "gun" {damage_report "hit_mantlet" "Hit: Mantlet"}}}
			{if volume "mantled"
				{damage_report "hit_mantlet" "Hit: Mantlet"}
			}
			{if volume "gun"
				{damage_report "hit_gun" "Hit: Main gun"}
			}
			{if volume "trackleft"
				{damage_report "hit_trackleft" "Hit: Track left"}
			}
			{if volume "trackright"
				{damage_report "hit_trackright" "Hit: Track right"}
			}
			{if component "shield"
				{damage_report "hit_shield" "Hit: Shield"}
			}
			{if component "armor_hull"
				{damage_report "hit_shield" "Hit: Hull front"}
			}
			{if component "armor_turret"
				{damage_report "hit_shield" "Hit: Mantlet"}
			}
			{if volume "shieldr1" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldr2" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldr3" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldr4" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldr5" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldr6" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldr7" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldr8" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldl1" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldl2" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldl3" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldl4" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldl5" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldl6" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldl7" {damage_report "hit_shield" "Hit: Shield"}}
			{if volume "shieldl8" {damage_report "hit_shield" "Hit: Shield"}}
		}
		; 2026-12-24 godny merge: the hit sounds of size_minimum, size_small, highvel_big and shell_verybig moved to the define
		;   hit_sounds above (one sound per hit from {on bullet_hit}). Was: four {if stuff <size> {if not stuff "heat_shell" {if stuff
		;   "pierce" {if not tagged "shell_shattered" {delay 0.1 {if not "penetrated" {if rand 0.35 wob_ricochet_<size>} else
		;   wob_penetrate_<size>}}}}}} blocks, small / medium / large / large.
		{if stuff "highvel_big"
			{if stuff "fg" {spawn "dust_tank_hit" 	"basis"}}
			; 2026-11-29 W5 (owner: "31.4 drop", the old armour-hit ladder goes with the old spall rows): highvel_big pool rows removed.
			;   Was: {if not "armor_hit"} by class light / medium / heavy / super_heavy / other, a body roll and a turret
			;   or mantlet roll into "armor_spall" / "turret_armor_spall" with crew_shock; they rolled before the armour test.
			;   The original is in E:/arsenal-tmp/wave9/w5/orig/tank.inc. Spall now: the sp_pend roll further down.
		}
		{if stuff "shell_verybig"
			{if stuff "fg" {spawn "dust_tank_hit" 	"basis"}}
			; 2026-11-29 W5 (owner: "31.4 drop", the old armour-hit ladder goes with the old spall rows): shell_verybig pool rows removed.
			;   Was: {if not "armor_hit"} by class light / medium / heavy / super_heavy / other, a body roll and a turret
			;   or mantlet roll into "armor_spall" / "turret_armor_spall" with crew_shock; they rolled before the armour test.
			;   The original is in E:/arsenal-tmp/wave9/w5/orig/tank.inc. Spall now: the sp_pend roll further down.
		}
		{if stuff "shell_maximum"
			{if stuff "fg" {spawn "dust_tank_hit" 	"basis"}}
			; 2026-11-29 W5 (owner: "31.4 drop", the old armour-hit ladder goes with the old spall rows): shell_maximum pool rows removed.
			;   Was: {if not "armor_hit"} by class light / medium / heavy / super_heavy / other, a body roll and a turret
			;   or mantlet roll into "armor_spall" / "turret_armor_spall" with crew_shock; they rolled before the armour test.
			;   The original is in E:/arsenal-tmp/wave9/w5/orig/tank.inc. Spall now: the sp_pend roll further down.
		}
		}	; 2026-12-06 effdiag: end of the rhl_once guard (was: no guard)
		{if stuff "%staff"
			{impulse dir %imp}
			; 2026-11-29 spallgate (owner: "Spall should be limited to body, engine, and turret hits"): the fg seat kills and the
			; "Internal spalling" rows below run only when the hit volume is body, turret or engine (its tags, which hold its name,
			; else its component). Gun, tracks, wheels, skirts and inner volumes: no spall, no crew kill here.
			; 2026-11-29 (owner: "For the mantlet set 1 yes", a mantlet hit counts as a turret hit): mantlet, mantlet2, mantled and
			; the mantlet holes (hole_man) count, whatever their own tag is; before, they were left out even when tagged turret.
			; Chances unchanged. State: entity tag "spall_zone" (not a flag; flag table at 127 of 128), set and cleared in this call.
			; 2026-11-29 (owner: "move the mantlet to gun group , remove it from the spalling"): a mantlet with a plate behind it
			;   (volume tag "mantlet_gun", set per def) is part of the gun and leaves the spall gate: no fg seat kills, no "Internal
			;   spalling" rows; every other mantlet still counts as turret (0zq). Tag, not a flag: flag table stays at 127 of 128.
			{if volume "mantlet_gun" {tags remove "spall_zone"}
				; ALERT robz_mantlet_gun_turret_tag (2026-11-29): a mantlet_gun volume that still carries the turret tag also runs the
				;   turret pierce, tear and damage-counter rows (tank.inc, cannon.inc, penetration_safety.inc). Costs one test per mantlet_gun hit.
				{if volume "turret" {con "ROBZ-ALERT robz_mantlet_gun_turret_tag: a mantlet tagged mantlet_gun still carries the turret tag, so turret rows still run on it; check the def tag block -turret mantlet_gun, in tank.inc damage_process_bullet_hit"}}
				; ALERT robz_mantlet_gun_no_mantlet_tag (2026-11-29): a mantlet_gun volume without the mantlet tag misses the gun branch of
				;   damage_process_pierce and the gun-only row below (a pierce then does nothing to the gun). Costs one test per mantlet_gun hit.
				{if not volume "mantlet" {con "ROBZ-ALERT robz_mantlet_gun_no_mantlet_tag: a volume tagged mantlet_gun has no mantlet tag, so a pierce misses the gun branch; add mantlet to its def tag block, in tank.inc damage_process_bullet_hit"}}
				else volume "mantlet" {tags add "spall_zone"}
				else volume "mantlet2" {tags add "spall_zone"}
				; 2026-12-03 (owner: "102.2 yes", fix the plain faults): mantlet1 counts as mantlet (l335, l335c, l35lf name it without a tag); a mantlet1 the def tags gun (ho-ri_1) keeps
				;   the gun result (no spall). Was: mantlet1 went on to the part tests and the else below.
				; ALERT robz_mantlet1_tagged_body (2026-12-03): a mantlet1 that also carries the body tag counts as turret here but as body in
				;   the pierce and hit chains (body is tested first there). Costs one tag test per mantlet1 hit.
				else volume "mantlet1" {if volume "gun" {tags remove "spall_zone"} else {tags add "spall_zone"}} {if volume "body" {con "ROBZ-ALERT robz_mantlet1_tagged_body: a volume named mantlet1 also carries the body tag, spall and pierce disagree on its group, fix the def tag block, in tank.inc damage_process_bullet_hit"}}
				else volume "mantled" {tags add "spall_zone"}
				else volume "hole_man" {tags add "spall_zone"}
				else volume "body" {tags add "spall_zone"}
				else volume "turret" {tags add "spall_zone"}
				else volume "engine" {tags add "spall_zone"}
				else component "body" {tags add "spall_zone"}
				else component "turret" {tags add "spall_zone"}
				else component "engine" {tags add "spall_zone"}
				; ALERT robz_spallgate_no_volume (2026-11-29, notes/robz-script-alerts.md): damage_process_bullet_hit ran with no hit volume;
				;   bullet_hit always passes one (engine eBullet.cpp:815-834), so this branch should never run.
				;   Test: volume_bone_level 0 is false only without a volume. Costs nothing on the normal path (one test, only when no gate above holds).
				else not volume_bone_level 0
					{tags remove "spall_zone"}
					{con "ROBZ-ALERT robz_spallgate_no_volume: a shell hit reached the spall gate with no hit volume, in tank.inc damage_process_bullet_hit"}
				else {tags remove "spall_zone"}	; any other volume (tracks, wheels, gun, skirts, inner volumes): expected, no spall
			}
			{if tagged "spall_zone"
			{tags remove "spall_zone"}
			; 2026-11-29 W5 (owner: "31.4 drop", the old armour-hit ladder goes with the old spall rows; plan W5 and A6):
			;   spall rolls only on hits that do not go through. bullet_hit runs BEFORE the armour test
			;   [V eBullet.cpp:835 before :876] and pierce fires only for a shell that went through [V eBullet.cpp:888-890],
			;   so this hit only marks itself here with entity tags sp_*, and the roll waits for {delay 0}: the pierce
			;   macro damage_process_pierce removes sp_pend first, so a penetration rolls no spall on top of its own kill odds.
			;   A delay runs with an empty command [V eInteractionEntity.cpp:166-168]: no stuff, volume or hit_side in it,
			;   so the class, face and volume of the hit travel as tags. Was: every row below rolled at once, pierced or not.
			;   Tags, not flags: the flag table does not grow. Chances, seats and the Knocked out row unchanged.
			;   A shattered shell went through the plate, so its pierce removed sp_pend: no spall (A6 skip row, plan :1292).
			;   The tags are cleared by the next capture and by robz_spall_watch, 1 s after the last capture. (Until 2026-12-22
			;   each class line that fitted the shell kept a roll of its own, see below.)
			; 2026-12-22 owner: "do the spall plan, just dont break the other systems."
			;   One capture per shell (tag sp_cap): the first class row that fits takes the hit, so bullet100.rus.fg (tags shell_big
			;   and highvel_big) spalls once, by its HE row. Was: every matching row captured and rolled.
			;   One roll per tick: the roll takes sp_pend away. The chance is as before (hit_tank__inter_spall x face .7 / 1 / 1.2);
			;   what a spall does is in safety_spall.inc robz_spall_effect. Was: three copies by face with one flat seat chance, a
			;   second HE seat roll (x 0.7, also without a spall), a knock-out roll for HE and the old ammunition ladder.
			;   Armoured cars keep those old rows (robz_spall_car); only they still read hit_tank__kill_* and hit_body__ammo_fire here.
			;   Two shells in one tick (review fix, same day): the first one keeps the roll (sp_pend still waits), so chance, stun
			;   time, calibre and place all come from one shell. Was: the second shell wrote its tags over the first one.
			{if tagged "sp_cap"
				else tagged "sp_pend"
				else
				{tags add "sp_cap"}
				{call "robz_spall_capture"}
				{delay 0
					{tags remove "sp_due sp_cap"}
					{if tagged "sp_pend"
						{tags remove "sp_pend"}
						{call "robz_spall_sort"}
						{if tagged "sp_lodged"	; burst inside the plate: crew only, always; 149 mm: safety_bighe.inc has its own rule
							{if tagged "armored_car"
								else tagged "sp_c_maximum"
								else {tags add "sp_t_%crew_shock_time"}{call "robz_spall_effect"}
							}
							else
							{if tagged "sp_f_front" {if rand (* %hit_tank__inter_spall 0.7) {tags add "sp_hit"}}
								else tagged "sp_f_back" {if rand (* %hit_tank__inter_spall 1.2) {tags add "sp_hit"}}
								else rand (* %hit_tank__inter_spall 1.0) {tags add "sp_hit"}
							}
							{if tagged "armored_car"
								("robz_spall_car" spall(%hit_tank__inter_spall) shock(%crew_shock_time) ammo_fire(%hit_body__ammo_fire) kill_charger(%hit_tank__kill_charger) kill_gunner(%hit_tank__kill_gunner) kill_driver(%hit_tank__kill_driver) kill_commander(%hit_tank__kill_commander) kill_gunner2(%hit_tank__kill_gunner2))
								else tagged "sp_hit"
								{tags add "sp_t_%crew_shock_time"}
								{call "robz_spall_effect"}
							}
						}
					}
				}
			}
			}	; 2026-11-29 spallgate: end of the body / turret / engine gate
			{if volume "body"
				{if rand %hit_body__explosive
					{call "explosion"}
				}
				{if rand %hit_body__engine_brake
					{if work "engine"
						{components "engine" break}
						; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken engine hit again: 0.3 destroy (robz_redblack.inc).
						;   Was: nothing on a broken engine (if work only).
						else broken "engine" 1 ("robz_rb" p(engine) k(0.3) r(engine_destroyed))
					}
				}
				{if rand %hit_body__body_destroy
					; 2026-11-29 W5 (owner: "31.4 drop", its flag names are freed): was {set "armor_spall" 1}, read only by the old ladder
					{call "mp_destroy"}
					else rand %hit_body__body_brake
					; 2026-11-29 W5 (owner: "31.4 drop", its flag names are freed): was {set "armor_heavydamage" 1}, read only by the old ladder
					{components "body" break}
					{damage_report "body" "component/body_break"}
				}
				else volume "engine"
				{if rand %hit_body__explosive
					{call "explosion"}
				}
				{if rand %hit_engine__engine_brake
					{if work "engine"
						{components "engine" break}
						{call "engine fullstop"}
						; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken engine hit again: 0.3 destroy (robz_redblack.inc).
						;   Was: nothing on a broken engine (if work only).
						else broken "engine" 1 ("robz_rb" p(engine) k(0.3) r(engine_destroyed))
					}
				}
				{if rand %hit_body__body_brake
					{components "body" break}
					{damage_report "body" "component/body_break"}
				}
				else volume "turret"
				{if rand %hit_turret__explosive
					{call "explosion"}
				}
				{if hit_side front
					{if rand %hit_turret_front__gun_brake
						{if work "gun"
							{components "gun" break}
							{damage_report "gun" "component/gun_broken"}
						}
					}
				}
				{if rand %hit_turret__turret_destroy
					; 2026-11-29 W5 (owner: "31.4 drop", its flag names are freed): was {set "turretarmor_spall" 1}, read only by the old ladder
					{components "turret" destroy}
					else rand %hit_turret__turret_brake
					; 2026-11-29 W5 (owner: "31.4 drop", its flag names are freed): was {set "turretarmor_heavydamage" 1}, read only by the old ladder
					{components "turret" break}
				}
				; 2026-11-29 (owner: "move the mantlet to gun group , remove it from the spalling"): a mantlet with a plate behind it
				;   (volume tag "mantlet_gun") rolls the gun break only; no turret explosive, turret destroy or turret break row; was: the mantlet row below
				else volume "mantlet_gun"
				{if rand %hit_turret_front__gun_brake
					{if work "gun"
						{components "gun" break}
						{damage_report "gun" "component/gun_broken"}
					}
				}
				else volume "mantlet"
				{if rand %hit_turret__explosive
					{call "explosion"}
				}
				{if rand %hit_turret_front__gun_brake
					{if work "gun"
						{components "gun" break}
						{damage_report "gun" "component/gun_broken"}
					}
				}
				{if rand %hit_turret__turret_destroy
					{components "turret" destroy}
					else rand %hit_turret__turret_brake
					{components "turret" break}
				}
				; 2026-12-03 (owner: "102.2 yes", fix the plain faults): mantlet1 counts as mantlet (l335, l335c, l35lf name it without a tag); a mantlet1 the def tags gun (ho-ri_1) keeps
				;   the gun result (nothing). Same rows as the mantlet branch above. Was: mantlet1 matched no branch here.
				else volume "mantlet1"
				{if not volume "gun"
					{if rand %hit_turret__explosive
						{call "explosion"}
					}
					{if rand %hit_turret_front__gun_brake
						{if work "gun"
							{components "gun" break}
							{damage_report "gun" "component/gun_broken"}
						}
					}
					{if rand %hit_turret__turret_destroy
						{components "turret" destroy}
						else rand %hit_turret__turret_brake
						{components "turret" break}
					}
				}
			}
		;};if hit_angle end
		}; stuff
	;=====================================
	)

	; blast_damage_contusion: by Svoyak (makes {if {if}})
	;   blast_energy - {if}, [?]
	;   blast_rand_contusion - {if}, [?]
	;   blast_crew_shock_time - {delay}, s
	;   e.g. ("blast_damage_contusion" blast_rand_contusion(1.00) blast_energy(4) blast_crew_shock_time(1.00))
	(define "blast_damage_contusion"
		{if volume "trackleft"
			;do nothing
			else volume "trackright"
			;do nothing
			else volume "roller"
			;do nothing
			else volume "wheel_work"
			;do nothing
			else volume "wheel"
			;do nothing
			else
			{if operatable
				{if not "already_blasted"

					{if min_energy %blast_energy
						{set "already_blasted" 1}
						{if rand %blast_rand_contusion
							{delay 0.5
								{set "already_blasted" 0}
							}
							;{con "%blast_energy"}
							{damage_report "body" "component/shock"}
							{chassis_work 0}
							{tags add "stopped1"}

							{if work "turret"
								{ik_enable "turret" 0}
								{tags add "turr_jummed1"}
							}
							{weapon_work "gun" 0}{weapon_work "gun1_2" 0}{weapon_work "gun2" 0}{weapon_work "mgun" 0}{weapon_work "mgun1" 0}{weapon_work "mgun2" 0}{weapon_work "mgun3" 0}
							; 2026-12-22 owner: "yes" to "Stop a short stun from ending a longer one early": the near burst holds the tag bw_ with its energy
							;   and ends in robz_stun_over (general_scripts_defines.inc). Its own halt (stopped1, turr_jummed1) ends with the last near
							;   burst; a halt of another stun (stopped, turr_jummed) stays. Was: the end gave everything back here, whatever else ran.
							{tags add "robz_wpn_off bw_%blast_energy"}	; robz_wpn_off: the weapons are off for a stun, read by the burst pauses
							{delay %blast_crew_shock_time
								{tags remove "bw_%blast_energy"}
								{if tagged "bw_8"
									else tagged "bw_6"
									else tagged "bw_4"
									else tagged "bw_3"
									else tagged "bw_2"
									else
									{if tagged "stopped1"
										{tags remove "stopped1"}
										{if not tagged "stopped"
											{if work "mover"
												{if not tagged "engine_brake"
													{if "engine_on"
														{call "update_moveable"}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": all drive parts and wheels are tested. Was: {chassis_work 1}
													}
												}
											}
										}
									}
									{if tagged "turr_jummed1"
										{tags remove "turr_jummed1"}
										{call "update_turret"}
									}
								}
								{call "robz_stun_over"}
							}
							else
							{delay 0.5
								{set "already_blasted" 0}
							}
						}
					}
				}
			}
		}

	)
	(define "robz_module_repaired_alert"
		{con "ROBZ-ALERT robz_module_destroyed_repaired: a part destroyed for good by the wear rules is being repaired, in tank.inc repair"}
	)
	;MEGA BUILDING END =============================================================================================================================================================================

	; 2026-11-29 W3 ALERT robz_module_destroyed_repaired (plan W3): a part the wear rules destroyed for good is
	;   being repaired. The engine repairs only broken parts [V eRepair.cpp:272, :811], so this should never run.
	;   Costs one part test and one flag or tag test per repaired part.
	{on repair
		{if component "transmission" {if "transmission_destroyed" ("robz_module_repaired_alert")}
			else component "turret_drive" {if "turret_drive_destroyed" ("robz_module_repaired_alert")}
			else component "gun" {if "gun_destroyed" ("robz_module_repaired_alert")}
			else component "engine" {if tagged "mod_engine_gone" ("robz_module_repaired_alert")}
		}
		{if component "turret"
			{view stop "smoke3"}
			{call "update_turret"}
			{tags remove "turret_brake"}
			else component "transmission"
			{if work "mover"
				{if not tagged "engine_brake"
					{if "engine_on"
						{call "update_moveable"}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": all drive parts and wheels are tested. Was: {if work "trackleft" {if work "trackright" {chassis_work 1}}}
					}
				}
			}
			else component "turret_drive"
			{kill_delay "robz_turr_free"}	; 2026-12-22 (fault B-8): the timer of that stick ends too, it cannot free a later one. Was: it ran on
			{tags remove "robz_turr_stick"}	; 2026-12-22: a repaired drive also frees a stuck turret. Was: none
			{call "update_turret"}
			;2026-12-10 owner: "mantlet penetration and wear should be able to break gun elevation and the gun itself":
			;   a gun repair frees the elevation jam. Was: none
			; 2026-12-22: the elevation comes back only if drive and jam allow it (robz_elev_update); rows gun2 and mantlet are new.
			;   Was: gun {ik_enable "gun_rot" 1}, vertical_drive {ik_enable "gun_rot"} (no number = 1)
			else component "gun"
			{if tagged "robz_elev_jam" {kill_delay "robz_elev_free"}{tags remove "robz_elev_jam"}("robz_elev_update")}	; 2026-12-22 (fault B-8): the timer ends too. Was: it ran on and freed a later jam early
			else component "vertical_drive"
			("robz_elev_update")
			else component "gun2"
			{weapon_work "gun2" 1}
			else component "mantlet"
			{if tagged "robz_elev_jam" {kill_delay "robz_elev_free"}{tags remove "robz_elev_jam"}("robz_elev_update")}	; 2026-12-22 (fault B-8): the timer ends too. Was: it ran on and freed a later jam early
			else component "body"
			{view stop "smoke4"}
			{call "update_turret"}
			{tags remove "turret_stopped_by_body"}
			{tags remove "body_brake"}
			; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"
			;   (fault B-6): a knocked-out vehicle stays unselectable. Was: {able "select" 1} always
			{if not tagged "destroyed" {able "select" 1}}
			{call "robz_hull_bail"}	; 2026-12-22 owner: "Do both, but we need better handling for no valid door" (job hullbail): the hull is whole, the bail ends and the guns come back. Was: none
			else component "engine"
			{tags remove "engine_brake"}
			; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines): the steam of a
			;   broken engine ends with its repair, its 30 s timer too, so it cannot cut a later steam. Was: it ran the 30 s out
			{kill_delay "robz_steam"}
			{view stop "smoke1"}
			{set "smoke1" 0}
		}
	}
	{on "update_turret"
		{if work "turret"
			{if work "body"
				{if work "turret_drive"
					; 2026-12-22: not while the turret sticks (robz_mod_turret_stick) or a crew stun holds it (turr_jummed, turr_jummed1).
					;   Was: {ik_enable "turret" 1}
					{if tagged "robz_turr_stick" {ik_enable "turret" 0}
						else tagged "turr_jummed" {ik_enable "turret" 0}
						else tagged "turr_jummed1" {ik_enable "turret" 0}
						else {ik_enable "turret" 1}
					}
					else
					{ik_enable "turret" 0}
				}
				else
				{ik_enable "turret" 0}
			}
			else
			{ik_enable "turret" 0}
		}
	}
}; end of "tank"

{"flamer_tank"
	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode): flamethrower fuel hits: fire only.
	;   Each row below calls robz_nx_flame (vehicle.inc: fire, then burn-out). Was: {tags add "instant_explosion"}{call "pre_explosion"}.
	{on "flamer_tank_chance"
		{if stuff "pierce"
			{if stuff "rocketlauncher"
				{if rand 0.35
					{call "robz_nx_flame"}
				}
				else stuff "ptr"
				{if rand 0.15
					{call "robz_nx_flame"}
				}
				else stuff "20mm"
				{if rand 0.15
					{call "robz_nx_flame"}
				}
				else stuff "size_minimum"
				{if rand 0.2
					{call "robz_nx_flame"}
				}
				else stuff "size_small"
				{if rand 0.3
					{call "robz_nx_flame"}
				}
				else stuff "size_medium"
				{if rand 0.5
					{call "robz_nx_flame"}
				}
				else stuff "size_big"
				{if rand 0.75
					{call "robz_nx_flame"}
				}
			}
		}
	}
}

{"opened tank"
	; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W9 open-top state tag op_top (E4) on spawn, was no spawn handler here
	{on spawn
		{tags add "op_top"}
	}
	{on "explosive_broken" overload
		{call "explosion"}
	}
}

{"m4a3c"
	{on fire "gun2"
		{spawn "startsmoke_cali"}
	}
}

{"m4a4_tulip"
	{on fire "gun2"
		{spawn "startsmoke_cali"}
	}
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
}

{"bm_8_24"
	{on fire "gun"
		{spawn "startsmoke_cali"}
	}
}

{"m4calliope"	; must be placed before	the props "turret"
	{on break_armor
		{if volume "guns"
			; 2026-12-05 owner: "Rocket tube thicknesses should be adjusted and be easy to break. If hit by high energy very close its ammo should cook off if loaded" (job gunrocket): an armour break of the rack breaks it (repairable, robz_rocket_launchers.inc); was: {call "tear_guns"}, the rack torn off for good
			{call "robz_rl2_armor"}
		}
	}
	{on break_armor_again
		{if volume "guns"
			; 2026-12-05 owner: "Rocket tube thicknesses should be adjusted and be easy to break. If hit by high energy very close its ammo should cook off if loaded" (job gunrocket): an armour break of the rack breaks it (repairable, robz_rocket_launchers.inc); was: {call "tear_guns"}, the rack torn off for good
			{call "robz_rl2_armor"}
		}
	}
	{on "tear_turret"
		{if "roof_broken"
			{bone cut "gun"}
			else
			{call "tear_gun"}
		}
	}
	{on "tear_guns"
		{if not "roof_broken"
			{weapon_work "gun2" 0}
			{set "roof_broken" 1}
			{components "guns" destroy}
			{delay 0.5
				{bone cut "gun2"}
			}
			{delay_ex 0
				; teargun: {tear "piece_large_steel" {impulse} {add_view} {view} {delay_effect}}
				;   gun - text in {tear}
				;   e.g. ("teargun" gun(gun2))
				(define "teargun"
					{tear "piece_large_steel" bone "%gun"
						{impulse up 5 2.3 dir 3 1.5 cx 5 2 cy 5 2 rnd_dir 10 no_position}
						{add_view "smoke_black" "smoke" "basis"}
						{view start "smoke"}
						{delay_effect 20 5 "pause"}
					}
				)
				("teargun" gun(guns1))
				("teargun" gun(guns2))
				("teargun" gun(guns3))
				("teargun" gun(guns4))
				("teargun" gun(guns5))
				("teargun" gun(gun2))
			}
		}
	}
}

{"turret"
	{on spawn
		{call "update_turret"}
		{set "turret" 1}
	}
	{on "turret_break" overload
		{components "turret" break}
	}
	{on break
		{if component "turret"
			{if not user_control
				; 2026-12-22 owner: "do the spall plan, just dont break the other systems.": this break rolls the crew, so a
				;   spall (and the 149 mm crew roll) of the same hit does not (safety_spall.inc, safety_bighe.inc). Was: no mark
				{tags add "sp_tbrk"}
				{delay 0.3 {tags remove "sp_tbrk"}}
				{if rand 0.5 {kill_crew "gunner"}}
				{if rand 0.5 {kill_crew "charger"}}
				{if rand 0.5 {kill_crew "commander"}}
			}
			{call "update_turret"}
			{spawn "tank_die_particle" "Turret"}
			{spawn "circledust_norm" "Turret"}
			;			{ani_play "open" -1.0 resume}
			{view start "smoke3"}
			{delay 10
				{view stop "smoke3"}
				{set "smoke3" 0}
			}
			else component "body"
			{spawn "circledust_norm" "Turret"}
			{call "update_turret"}
		}
	}
	{on "tear_turret"
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q1): the turret goes only on a detonation now.
		; ALERT robz_tear_turret_live: a turret toss was asked of a tank that has not exploded (a live toss path is left).
		{if not able "exploded"
			{con "ROBZ-ALERT robz_tear_turret_live: a turret toss was asked of a tank that has not exploded, in tank.inc turret tear_turret"}
		}
		{if not "turret_teared"
			{set "turret_teared" 1}
			{components "turret" destroy}
			{call "notify_break"}
			;{call "mp_destroy"}
			{add_view "smoke_black_big5" "smoke_turret" "basis"}
			{view start "smoke_turret"}
			{delay 60 15
				{view stop "smoke_turret"}
			}
			{delay_ex 0
				{tear "piece_large_steel" bone "turret" id "turret"
					{impulse up 6 3 dir 6 1.5 cx 6 2 cy 6 2 rnd_dir 5 1.5 no_position}
					{if rand 0.8
						{add_view "smoke_dead_norm" "smoke" "basis"}
						else
						{add_view "smoke_black" "smoke" "basis"}
					}
					{view start "smoke"}
					{delay_effect 30 5 "pause"}
					{delay 0.1
						{volumes "gun" disable obstacle}
					}
				}
			}
		}
	}
	{on "tear_turret_low"
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q1): the turret goes only on a detonation now.
		; ALERT robz_tear_turret_live: a turret toss was asked of a tank that has not exploded (a live toss path is left).
		{if not able "exploded"
			{con "ROBZ-ALERT robz_tear_turret_live: a turret toss was asked of a tank that has not exploded, in tank.inc turret tear_turret_low"}
		}
		{if not "turret_teared"
			{set "turret_teared" 1}
			{components "turret" destroy}
			{call "notify_break"}
			;{call "mp_destroy"}
			{add_view "smoke_black_big5" "smoke_turret" "basis"}
			{view start "smoke_turret"}
			{delay 60 15
				{view stop "smoke_turret"}
			}
			{delay_ex 0
				{tear "piece_large_steel" bone "turret" id "turret"
					{impulse up 3.2 2.3 dir 2.5 1.5 cx 3.5 2 cy 3.5 2 rnd_dir 3 0.5 no_position}
					{if rand 0.8
						{add_view "smoke_dead_turret" "smoke" "basis"}
						else
						{add_view "smoke_dead_norm" "smoke" "basis"}
					}
					{view start "smoke"}
					{delay_effect 30 5 "pause"}
					{delay 0.1
						{volumes "gun" disable obstacle}
					}
				}
			}
		}
	}
	{on "tear_turret_high"
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q1): the turret goes only on a detonation now.
		; ALERT robz_tear_turret_live: a turret toss was asked of a tank that has not exploded (a live toss path is left).
		{if not able "exploded"
			{con "ROBZ-ALERT robz_tear_turret_live: a turret toss was asked of a tank that has not exploded, in tank.inc turret tear_turret_high"}
		}
		{if not "turret_teared"
			{set "turret_teared" 1}
			{components "turret" destroy}
			{call "notify_break"}
			;{call "mp_destroy"}
			{add_view "smoke_black_big5" "smoke_turret" "basis"}
			{view start "smoke_turret"}
			{delay 60 15
				{view stop "smoke_turret"}
			}
			{delay_ex 0
				{tear "piece_large_steel" bone "turret" id "turret" ;{impulse up 5 3 dir 3 1.5 cx 5 3 cy 5 3 rnd_dir 7.5 0.5 no_position}
					{impulse up 8 4 dir 8 1.5 cx 10 2 cy 10 2 rnd_dir 10 3 no_position}
					{if rand 1
						{add_view "smoke_dead_turret" "smoke" "basis"}
						else
						{add_view "smoke_dead_norm" "smoke" "basis"}
					}
					{view start "smoke"}
					{delay_effect 30 5 "pause"}
					{delay 0.1
						{volumes "gun" disable obstacle}
					}
				}
			}
		}
	}
	{on "tear_turret_ap"
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q1): the turret goes only on a detonation now.
		; ALERT robz_tear_turret_live: a turret toss was asked of a tank that has not exploded (a live toss path is left).
		{if not able "exploded"
			{con "ROBZ-ALERT robz_tear_turret_live: a turret toss was asked of a tank that has not exploded, in tank.inc turret tear_turret_ap"}
		}
		{if not "turret_teared"
			{set "turret_teared" 1}
			{components "turret" destroy}
			{call "notify_break"}
			{call "notify_break"}
			{reset_manual_control}
			{able select 0}
			{able repaired 0}
			;{call "mp_destroy"}
			{add_view "smoke_black_big5" "smoke_turret" "basis"}
			{view start "smoke_turret"}
			{delay 60 15
				{view stop "smoke_turret"}
			}
			{delay_ex 0
				{tear "piece_large_steel" bone "turret" id "turret"
					{impulse up 1 0.2 dir 1 0.2 cx 1 0.2 cy 1 0.2 rnd_dir 7 0.5 no_position}
					;{if rand 0.2
					;	{add_view "smoke_dead_norm" "smoke" "basis"}
					;else
					{add_view "smoke_black" "smoke" "basis"}
					;}
					{view start "smoke"}
					{delay_effect 30 5 "pause"}
					{delay 0.1
						{volumes "gun" disable obstacle}
					}
				}
			}
		}
	}
	{on "slice_load"
		{if name "turret"
			{call "notify_break"}
			{with_effector
				{add_view "smoke_black" "smoke" "basis"}
			}
		}
	}

	{on "cut_parts"
		{if "turret_teared"
			{bone cut "turret"}
		;else
		;	{if rand 0.5
		;    		{call "tear_turret"}
		;	}
		}
	}
}

{"light tank turret"
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q1): a big HE shell no longer throws a live light tank turret. Was:
;	{on bullet_hit
;		{if volume "turret"
;			{if stuff "big shell fg"
;				{if rand 0.8
;					{call "tear_turret"}
;				}
;			}
;		}
;	}
	; 2026-12-04 owner: "Fix the proven faults" (review leftovers 5): empty handler left by the tear rule job, nothing depends on it. Was:
	;{on bullet_hit}
}

{"light_turret" ; turret for btr, car, ...
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q1): a shell no longer throws a live light turret (pz1, cars). Was:
;	{on bullet_hit
;		{if volume "turret"
;			{if stuff "shell"
;				{call "tear_turret"}
;			}
;		}
;	}
	; 2026-12-04 owner: "Fix the proven faults" (review leftovers 5): empty handler left by the tear rule job, nothing depends on it. Was:
	;{on bullet_hit}
}

{"armored_car"
	{on spawn
		{tags add "armored_car"}
	}
	; 2026-12-22 owner: "yes" to "Stop a short stun from ending a longer one early": the Sd.Kfz. 8 tractor has these rows but not the block
	;   tank, so it needs the end of a stun here; every other car has the same text twice. Was: none
	{on "robz_stun_over" overload
		("robz_stun_release")
	}
	; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W9 crew in / out and operatable on / off hooks (safety_open.inc), was none in this block
	("robz_open_hooks")
	{on blast_hit
		; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W9 exposure capture of the burst first (safety_open.inc), was none
		("robz_open_burst")
		; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W7 HE on the engine deck and the step-8 electrical roll (safety_fire.inc), was none
		("robz_fire_burst")
		; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (fault MINE):
		;   robz_mine.inc (robz_mine_break, robz_mine_wheel_ko) alone decides what a mine does, as in car.inc; here it
		;   only rocks the vehicle. Was: a mine under a wheel or the belly (energy 40) ran the first row, sure knock-out.
		{if stuff "mine"
			{if min_energy 1 {impulse up 0.1 0.1 dir 0.4 0.2}}
			else tagged "nw_g" else min_energy 8	; 2026-12-26: a shell from 75 mm up: robz_nearwear.inc rolls. Was: min_energy 8
			("robz_nx_check")	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode)
			{if tagged "nx_ok"	; was {if explosive_amount 1}: any load over 1 exploded
				{call "explosion"}
				else explosive_amount 0
				{tags add "energy_overload"}
				{call "destroy_energy_overload"}
				{impulse up 0.1 0.1 dir 1 0.2}
			}
			else min_energy 5
			("robz_nx_check")	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode)
			{if tagged "nx_ok"	; was {if explosive_amount 1}: any load over 1 exploded
				{call "explosion"}
				else explosive_amount 0
				{tags add "energy_overload"}
				{call "destroy_energy_overload"}
			}
			else min_energy 4
			{if rand 0.5
				("robz_nx_check")	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode)
				{if tagged "nx_ok"	; was {if explosive_amount 1}: any load over 1 exploded
					{call "explosion"}
					else explosive_amount 0
					{tags add "energy_overload"}
					{call "destroy_energy_overload"}
				}
			}
			else min_energy 1
			{impulse up 0.1 0.1 dir 0.4 0.2}
			else min_energy 0.4
			{ani_play "hit"}
		}
	}
	{on "_explosion"
		; 2026-12-04 owner: "set blast loads thresholds and sizes based on individual vehicles and their base loads" (job loadgate C):
		;   not for defs with generated load tags (nx_gen): vehicle.inc _explosion makes their load blast
		;   (robz_loadgate.inc). Was: the blast c4 3 r0 2.5 r1 10 for every def of the class.
		{if not tagged "nx_gen" {blastwave c4 3 r0 2.5 r1 10}}
		{impulse up 0.1 0.1 dir 0.2 0.1}
	}
	{on "cut_parts"
		; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A13):
		;   the tank rule (light tank cut_parts): an ammunition detonation throws the turret (tear_turret_high or _low of
		;   the turret block, which keeps its own alert robz_tear_turret_live). Tags from vehicle.inc ammunition_loads2.
		;   Was: armoured cars never lost the turret.
		{if tagged "ammo_overload"
			{call "tear_turret_high"}
			else tagged "ammo_normal_load"
			{call "tear_turret_low"}
		}
		{if not tagged "energy_overload"
			{add_view "smoke_black_big2a" "deathfx" "basis"}
			{view start "deathfx"}
		}
	}
	{on contact
		; 2026-12-04 owner: "Make the vehicle crash more realistic and universal": the shared crash rule
		;   (robz_crash.inc, robz_crash_armored) decides for every vehicle striker. Was: a light tank above 22 km/h broke the engine 4 in 10; a medium tank
		;   above 16 or 24 km/h and a heavy tank above 12 or 20 km/h broke engine and body at random.
		("robz_crash_armored")
	}
	(include "tank/tank_armoredcar.inc")

}

{"light tank"
	{on spawn
		{set "light_tank" 1}
	}
	; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W9 crew in / out and operatable on / off hooks (safety_open.inc), was none in this block
	("robz_open_hooks")
	{on "burst_mode"
		{if tagged "full_auto_mode"
			{tags remove "full_auto_mode"}
			{damage_report "mgun" "Unit changed to burst mode"}
			else
			{tags add "full_auto_mode"}
			{damage_report "mgun" "Unit changed to full auto mode"}
		}
	;{if tagged "coax_burst_mode"
	;	{tags add "full_auto_mode"}
	;	{tags remove "coax_burst_mode"}
	;	{damage_report "mgun" "Unit changed to full auto mode"}
	;else tagged "full_auto_mode"
	;	{tags remove "full_auto_mode"}
	;	{damage_report "mgun" "Unit changed to burst mode"}
	;else
	;	{tags add "coax_burst_mode"}
	;	{damage_report "mgun" "Coax MG changed to burst mode"}
	;}
	}
	{on blast_hit
		; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W9 exposure capture of the burst first (safety_open.inc), was none
		("robz_open_burst")
		; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W7 HE on the engine deck and the step-8 electrical roll (safety_fire.inc), was none
		("robz_fire_burst")
		{if tagged "com_mode"
			{if rand 0.8
				{if not tagged "hatch_mode_up"
					{if not tagged "hatch_mode_down"
						{if not tagged "commander_down"
							{tags add "commander_down"}
							{with_linked_entity "gunner2" {ani_play "into_hatch_common"}}
							; 2026-12-22 owner: "the roof machine gun bug": the place name is written out; %mgun is only filled in inside a define, so here it
							;   named no weapon. Was: "%mgun" in these two rows and in the row below that switches it on
							{weapon_work "mgun" 0}
							{delay 1{weapon_work "mgun" 0}}
							{delay 10
								{if not tagged "hatch_mode_down"
									{if tagged "commander_down"
										{tags remove "commander_down"}
										{with_linked_entity "gunner2" {ani_play "into_hatch_common" -1}}
										{delay 1.2
											{if not tagged "commander_down"
												{if tagged "robz_stun" else tagged "robz_wpn_off" else {weapon_work "mgun" 1}}	; 2026-12-22 owner: "the roof machine gun bug": not during a crew stun, the stun end switches it on. Was: no stun test
												{with_linked_entity "gunner2" {ani_wind "pose_mgun_pz6" end}}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
		; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (fault MINE):
		;   robz_mine.inc (robz_mine_break, robz_mine_wheel_ko) alone decides what a mine does, as in car.inc; here it
		;   only rocks the vehicle. Was: a mine under the belly (energy 40) ran the first row, sure knock-out.
		{if stuff "mine"
			{if min_energy 1 {impulse dir 0.7 0.2}}
			else tagged "nw_g" else min_energy 30	; 2026-12-26: a shell from 75 mm up on an open top: robz_nearwear.inc rolls. Was: min_energy 30
			("robz_nx_check")	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode)
			{if tagged "nx_ok"	; was {if explosive_amount 1}: any load over 1 exploded
				{call "explosion"}
				else explosive_amount 0
				;{call "tear_turret_low"}
				{tags add "energy_overload"}
				{call "destroy_energy_overload"}
				; 2026-12-06 owner: "Your pick" (remove the up part for tanks, keep a small sideways rock): no up part, dir capped at 1. Was: {impulse up 0.1 0.1 dir 6 0.1}
				{impulse dir 1 0.1}
			}
			else min_energy  9
			("robz_nx_check")	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode)
			{if tagged "nx_ok"	; was {if explosive_amount 1}: any load over 1 exploded
				{call "explosion"}
				else
				;{call "tear_turret_low"}
				{tags add "energy_overload"}
				{call "destroy_energy_overload"}
				; 2026-12-06 owner: "Your pick" (remove the up part for tanks, keep a small sideways rock): no up part. Was: {impulse up 0.1 0.1 dir 1 0.2}
				{impulse dir 1 0.2}
			}
			else min_energy 6
			;{if rand 0.6 {call "tear_turret_low"}}
			{if rand 0.5
				("robz_nx_check")	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode)
				{if tagged "nx_ok"	; was {if explosive_amount 1}: any load over 1 exploded
					{call "explosion"}
					else explosive_amount 0
					{tags add "energy_overload"}
					{call "destroy_energy_overload"}
				}
			}
			; 2026-12-06 owner: "Your pick" (remove the up part for tanks, keep a small sideways rock): no up part. Was: {impulse up 0.1 0.1 dir 0.7 0.2}
			{impulse dir 0.7 0.2}
			else min_energy 1
			{ani_play "hit"}
		}
	}
	{on "_explosion"
		{damage_report "ammo" "<c(FF1F00)>Ammunition destroyed<c(FFFFFF)>"}
		; 2026-12-04 owner: "set blast loads thresholds and sizes based on individual vehicles and their base loads" (job loadgate C):
		;   not for defs with generated load tags (nx_gen): vehicle.inc _explosion makes their load blast
		;   (robz_loadgate.inc). Was: the blast c4 5 r0 2.5 r1 10 and the load row below for every def of the class.
		{if not tagged "nx_gen" {blastwave c4 5 r0 2.5 r1 10 offset 0 0 60}}
		; 2026-12-06 owner: "Your pick" (remove the up part for tanks, keep a small sideways rock): up only, off. Was: {impulse up 0.1}
		;{impulse up 0.1}
		{if tagged "nx_gen"
			else tagged "ammo_overload"
			{blastwave c4 2 r0 10 r1 20 offset 0 0 60}
			else tagged "ammo_normal_load"
			{blastwave c4 2 r0 6 r1 12 offset 0 0 60}
		}
	}
	{on "cut_parts"
		{if tagged "ammo_overload"
			{call "tear_turret_high"}
			else tagged "ammo_normal_load"
			{call "tear_turret_low"}
		}
		{if not tagged "energy_overload"
			{add_view "smoke_black_big2a" "deathfx" "basis"}
			{view start "deathfx"}
		}
	}
	{on contact
		; 2026-12-04 owner: "Make the vehicle crash more realistic and universal": the shared crash rule
		;   (robz_crash.inc, robz_crash_light) decides for every vehicle striker. Was: a light tank above 26 km/h broke tracks 4 in 10; a medium tank above
		;   16, 24 or 30 km/h and a heavy tank above 12, 16 or 20 km/h broke tracks, engine and body at random.
		("robz_crash_light")
	}
	(include "tank/tank_light.inc")
}

{"medium tank"
	{on spawn
		{set "medium_tank" 1}
	}
	; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W9 crew in / out and operatable on / off hooks (safety_open.inc), was none in this block
	("robz_open_hooks")
	{inflammation_time 30}
	{on "burst_mode"
		{if tagged "full_auto_mode"
			{tags remove "full_auto_mode"}
			{damage_report "mgun" "Unit changed to burst mode"}
			else
			{tags add "full_auto_mode"}
			{damage_report "mgun" "Unit changed to full auto mode"}
		}
	;{if tagged "coax_burst_mode"
	;	{tags add "full_auto_mode"}
	;	{tags remove "coax_burst_mode"}
	;	{damage_report "mgun" "Unit changed to full auto mode"}
	;else tagged "full_auto_mode"
	;	{tags remove "full_auto_mode"}
	;	{damage_report "mgun" "Unit changed to burst mode"}
	;else
	;	{tags add "coax_burst_mode"}
	;	{damage_report "mgun" "Coax MG changed to burst mode"}
	;}
	}
	{on blast_hit
		; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W9 exposure capture of the burst first (safety_open.inc), was none
		("robz_open_burst")
		; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W7 HE on the engine deck and the step-8 electrical roll (safety_fire.inc), was none
		("robz_fire_burst")
		{if tagged "com_mode"
			{if rand 0.8
				{if not tagged "hatch_mode_up"
					{if not tagged "hatch_mode_down"
						{if not tagged "commander_down"
							{tags add "commander_down"}
							{with_linked_entity "gunner2" {ani_play "into_hatch_common"}}
							; 2026-12-22 owner: "the roof machine gun bug": the place name is written out; %mgun is only filled in inside a define, so here it
							;   named no weapon. Was: "%mgun" in these two rows and in the row below that switches it on
							{weapon_work "mgun" 0}
							{delay 1{weapon_work "mgun" 0}}
							{delay 10
								{if not tagged "hatch_mode_down"
									{if tagged "commander_down"
										{tags remove "commander_down"}
										{with_linked_entity "gunner2" {ani_play "into_hatch_common" -1}}
										{delay 1.2
											{if not tagged "commander_down"
												{if tagged "robz_stun" else tagged "robz_wpn_off" else {weapon_work "mgun" 1}}	; 2026-12-22 owner: "the roof machine gun bug": not during a crew stun, the stun end switches it on. Was: no stun test
												{with_linked_entity "gunner2" {ani_wind "pose_mgun_pz6" end}}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
		{if min_energy 30
			; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q1): a blast no longer throws a live medium tank turret (E over 30, 0.8);
			;   the impulse stays. Was:
;			{impulse up 0.1 0.1 dir 4 0.1}
;			{if volume "turret"
;				{if rand 0.8
;					{call "tear_turret"}
;				}
;			}
			; 2026-12-06 owner: "Your pick" (remove the up part for tanks, keep a small sideways rock): no up part, dir capped at 1. Was: {impulse up 0.1 0.1 dir 4 0.1}
			{impulse dir 1 0.1}
			else min_energy 12
			; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q1): a blast no longer throws a live medium tank turret (E over 12, 0.5);
			;   the impulse stays. Was:
;			{impulse up 0.1 0.1 dir 1.5 0.2}
;			{if volume "turret"
;				{if rand 0.5
;					{call "tear_turret"}
;				}
;			}
			; 2026-12-06 owner: "Your pick" (remove the up part for tanks, keep a small sideways rock): no up part, dir capped at 1. Was: {impulse up 0.1 0.1 dir 1.5 0.2}
			{impulse dir 1 0.2}
			else min_energy 9
			; 2026-12-06 owner: "Your pick" (remove the up part for tanks, keep a small sideways rock): no up part. Was: {impulse up 0.1 0.1 dir 1 0.2}
			{impulse dir 1 0.2}
			else min_energy 7
			; 2026-12-06 owner: "Your pick" (remove the up part for tanks, keep a small sideways rock): no up part. Was: {impulse up 0.1 0.1 dir 0.4 0.1}
			{impulse dir 0.4 0.1}
			else min_energy 1
		;{ani_play "hit"}
		}
	}
	{on "_explosion"
		{damage_report "ammo" "<c(FF1F00)>Ammunition destroyed<c(FFFFFF)>"}
		; 2026-12-04 owner: "set blast loads thresholds and sizes based on individual vehicles and their base loads" (job loadgate C):
		;   not for defs with generated load tags (nx_gen): vehicle.inc _explosion makes their load blast
		;   (robz_loadgate.inc). Was: the blast c4 10 r0 2.5 r1 10 and the load row below for every def of the class.
		{if not tagged "nx_gen" {blastwave c4 10 r0 2.5 r1 10 offset 0 0 75}}
		; 2026-12-06 owner: "Your pick" (remove the up part for tanks, keep a small sideways rock): off: _explosion keeps the direction of the event that called it, and has none on fire or timer paths, where dir pushes straight up [I]. Was: {impulse up 0.1 0.1 dir 0.2 0.1}
		;{impulse up 0.1 0.1 dir 0.2 0.1}
		{if tagged "nx_gen"
			else tagged "ammo_overload"
			{blastwave c4 2 r0 15 r1 25 offset 0 0 75}
			else tagged "ammo_normal_load"
			{blastwave c4 2 r0 10 r1 15 offset 0 0 75}
		}
	}
	{on "cut_parts"
		{if tagged "ammo_overload"
			{spawn "tank_die_2" "basis"}
			{call "tear_turret_high"}
			else tagged "ammo_normal_load"
			{spawn "tank_die_3" "basis"}
			{call "tear_turret_low"}
		}
		{if "turret_teared"
			{add_view "smoke_black_big2" "deathfx" "basis"}
			else
			{add_view "smoke_black_big2a" "deathfx" "basis"}
		}
		{view start "deathfx"}
	}
	{on "check_water_level" overload
		{if water_level 1.6
			{able "sinking" 1}
		}
	}
	{on contact
		{if effector "rp3_rocket_dropping"
			("ammunition_loads_spall" rand(0.15) ammo(300))
			{if rand 0.3
				{if not "internal_damage"
					{set "internal_damage" 1}
					;{components "internal_components" break}
					{reset_manual_control}
					{able select 0}
					{able repaired 0}
					{call "notify_break"}
					{tags add "destroyed"}
					; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the one knock-out line of robz_endstate.inc, part tag end, red Knocked Out: Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": no line when the vehicle already has its end line. Was: {damage_report "internal" "<c(FF1F00)>Knocked out<c(FFFFFF)>"}
					("robz_end_ko")
					{delay 3 1
						{call "engine stop view"}
						{crew_emit}
						{delay 2{crew_emit}}
						{delay 4{crew_emit}}
						{delay 6{crew_emit}}
						{delay 7 {call "mp_destroy"}}	; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A4): the knock-out ends as a wreck, as safety_fire.inc robz_fire_ko. Was: tag destroyed only, no mp_destroy
					}
				}
			}
		}
		; 2026-12-04 owner: "Make the vehicle crash more realistic and universal": the shared crash rule
		;   (robz_crash.inc, robz_crash_medium) decides for every vehicle striker. Was: a medium tank above 16, 24 or 30 km/h broke tracks 40 to 80 in 100,
		;   the engine 40 to 50 in 100; a heavy tank above 13, 17 or 20 km/h the same.
		;   The rp3_rocket_dropping branch above is unchanged.
		("robz_crash_medium")
	}
	(include "tank/tank_medium.inc")
}

{"heavy tank"
	{on spawn
		{set "heavy_tank" 1}
	}
	; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W9 crew in / out and operatable on / off hooks (safety_open.inc), was none in this block
	("robz_open_hooks")
	{inflammation_time 35}
	{on "burst_mode"
		{if tagged "full_auto_mode"
			{tags remove "full_auto_mode"}
			{damage_report "mgun" "Unit changed to burst mode"}
			else
			{tags add "full_auto_mode"}
			{damage_report "mgun" "Unit changed to full auto mode"}
		}
	;{if tagged "coax_burst_mode"
	;	{tags add "full_auto_mode"}
	;	{tags remove "coax_burst_mode"}
	;	{damage_report "mgun" "Unit changed to full auto mode"}
	;else tagged "full_auto_mode"
	;	{tags remove "full_auto_mode"}
	;	{damage_report "mgun" "Unit changed to burst mode"}
	;else
	;	{tags add "coax_burst_mode"}
	;	{damage_report "mgun" "Coax MG changed to burst mode"}
	;}
	}
	{on blast_hit
		; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W9 exposure capture of the burst first (safety_open.inc), was none
		("robz_open_burst")
		; 2026-11-30 owner: "A" (start fire and open tops, W7 + W9): W7 HE on the engine deck and the step-8 electrical roll (safety_fire.inc), was none
		("robz_fire_burst")
		{if tagged "com_mode"
			{if rand 0.8
				{if not tagged "hatch_mode_up"
					{if not tagged "hatch_mode_down"
						{if not tagged "commander_down"
							{tags add "commander_down"}
							{with_linked_entity "gunner2" {ani_play "into_hatch_common"}}
							; 2026-12-22 owner: "the roof machine gun bug": the place name is written out; %mgun is only filled in inside a define, so here it
							;   named no weapon. Was: "%mgun" in these two rows and in the row below that switches it on
							{weapon_work "mgun" 0}
							{delay 1{weapon_work "mgun" 0}}
							{delay 10
								{if not tagged "hatch_mode_down"
									{if tagged "commander_down"
										{tags remove "commander_down"}
										{with_linked_entity "gunner2" {ani_play "into_hatch_common" -1}}
										{delay 1.2
											{if not tagged "commander_down"
												{if tagged "robz_stun" else tagged "robz_wpn_off" else {weapon_work "mgun" 1}}	; 2026-12-22 owner: "the roof machine gun bug": not during a crew stun, the stun end switches it on. Was: no stun test
												{with_linked_entity "gunner2" {ani_wind "pose_mgun_pz6" end}}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
		{if min_energy 30
			; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q1): a blast no longer throws a live heavy tank turret (E over 30, 0.5);
			;   the impulse stays. Was:
;			{impulse up 1.5 0.1 dir 2.5 0.1}
;			{if volume "turret"
;				{if rand 0.5
;					{call "tear_turret"}
;				}
;			}
			; 2026-12-06 owner: "Your pick" (remove the up part for tanks, keep a small sideways rock): no up part, dir capped at 1. Was: {impulse up 1.5 0.1 dir 2.5 0.1}
			{impulse dir 1 0.1}
			else min_energy 14
			; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally" (owner Q1): a blast no longer throws a live heavy tank turret (E over 14, 0.3);
			;   the impulse stays. Was:
;			{impulse up 0.25 0.1 dir 0.35 0.1}
;			{if volume "turret"
;				{if rand 0.3
;					{call "tear_turret"}
;				}
;			}
			; 2026-12-06 owner: "Your pick" (remove the up part for tanks, keep a small sideways rock): no up part. Was: {impulse up 0.25 0.1 dir 0.35 0.1}
			{impulse dir 0.35 0.1}
			else min_energy 8
			; 2026-12-06 owner: "Your pick" (remove the up part for tanks, keep a small sideways rock): no up part. Was: {impulse up 0.2 0.1 dir 0.3 0.1}
			{impulse dir 0.3 0.1}
			else min_energy 3
		;{ani_play "hit"}
		}
	}
	{on "_explosion"
		{damage_report "ammo" "<c(FF1F00)>Ammunition destroyed<c(FFFFFF)>"}
		; 2026-12-04 owner: "set blast loads thresholds and sizes based on individual vehicles and their base loads" (job loadgate C):
		;   not for defs with generated load tags (nx_gen): vehicle.inc _explosion makes their load blast
		;   (robz_loadgate.inc). Was: the blast c4 15 r0 2.5 r1 10 and the load row below for every def of the class.
		{if not tagged "nx_gen" {blastwave c4 15 r0 2.5 r1 10 offset 0 0 75}}
		; 2026-12-06 owner: "Your pick" (remove the up part for tanks, keep a small sideways rock): off: _explosion keeps the direction of the event that called it, and has none on fire or timer paths, where dir pushes straight up [I]. Was: {impulse up 0.1 0.1 dir 0.1 0.1}
		;{impulse up 0.1 0.1 dir 0.1 0.1}
		{if tagged "nx_gen"
			else tagged "ammo_overload"
			{blastwave c4 2 r0 20 r1 30 offset 0 0 75}
			else tagged "ammo_normal_load"
			{blastwave c4 2 r0 10 r1 20 offset 0 0 75}
		}
	}
	{on "cut_parts"
		{if tagged "ammo_overload"
			{call "tear_turret_high"}
			{spawn "tank_die_2" "basis"}
			else tagged "ammo_normal_load"
			{call "tear_turret_low"}
			{spawn "tank_die_3" "basis"}
		}
		{if "turret_teared"
			{add_view "smoke_black_big2" "deathfx" "basis"}
			else
			{add_view "smoke_black_big2a" "deathfx" "basis"}
		}
		{view start "deathfx"}
	}
	{on "check_water_level" overload
		{if water_level 1.8
			{able "sinking" 1}
		}
	}
	{on contact
		{if effector "rp3_rocket_dropping"
			("ammunition_loads_spall" rand(0.10) ammo(360))
			{if rand 0.2
				{if not "internal_damage"
					{set "internal_damage" 1}
					;{components "internal_components" break}
					{reset_manual_control}
					{able select 0}
					{able repaired 0}
					{call "notify_break"}
					{tags add "destroyed"}
					; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the one knock-out line of robz_endstate.inc, part tag end, red Knocked Out: Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": no line when the vehicle already has its end line. Was: {damage_report "internal" "<c(FF1F00)>Knocked out<c(FFFFFF)>"}
					("robz_end_ko")
					{delay 3 1
						{call "engine stop view"}
						{crew_emit}
						{delay 2{crew_emit}}
						{delay 4{crew_emit}}
						{delay 6{crew_emit}}
						{delay 7 {call "mp_destroy"}}	; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A4): the knock-out ends as a wreck, as safety_fire.inc robz_fire_ko. Was: tag destroyed only, no mp_destroy
					}
				}
			}
		}
		; 2026-12-04 owner: "Make the vehicle crash more realistic and universal": the shared crash rule
		;   (robz_crash.inc, robz_crash_heavy) decides for every vehicle striker. Was: a medium tank above 18, 24 or 30 km/h,
		;   a heavy tank above 14, 18 or 22 km/h broke tracks 35 to 80 in 100 and the engine 5 to 15 in 100.
		;   The rp3_rocket_dropping branch above is unchanged.
		("robz_crash_heavy")
	}
	(include "tank/tank_heavy.inc")
}

{"mine_exploder"
	; 2026-11-30 owner: "57.2 add realistic shears and thicknesses to that and the t34m"
	;   Part "roller" (defs: m4a3m, m4a3m_eng, m4a3m_eng_single volumes wheel / wheel_work; t34m_body.inc volume
	;   roller). It breaks on a piercing hit (engine, eBullet.cpp:895-905) or by blast wear (robz_roller_wear below).
	;   While broken: tag robz_roller_off (a tag, no flag), drums hidden, drum volumes off, so a mine is met by the
	;   tracks or hull instead. The mine_exploder props stay (mines still go off at once on contact). A repair of the
	;   part puts the drums back. Notes: E:/RobZ Realism/notes/robz-damage-model-audit.md, Set 57.
	{on spawn
		{add_view "dustrun_sand_big"	"wheel_work_dust"	"FXWheel_Work1"}
		{add_view "dustrun_sand_big"	"wheel_work_dust"	"FXWheel_Work2"}
		; 2026-12-24 owner: "Check and fix": once per tank. Was: on each load of a save too, so a tank saved while driving came back without
		;   a working roller until it stopped. The saved state of the drums is right by itself.
		{if not tagged "robz_roller_init"
			{tags add "robz_roller_init"}
			{bone hide "wheel_work"}
			{volumes "wheel_work" disable all}
		}
		{ani_play "wheel_stop"}
	}
	{on move on
		{if not tagged "robz_roller_off"	; 2026-11-30 owner 57.2: no drum swap while the roller is off
			{bone hide "wheel"}
			{bone show "wheel_work"}
			{view start "wheel_work_dust"}
			{volumes "wheel_work" enable all}
			{volumes "wheel" disable all}
		}
	}
	{on move off
		{if not tagged "robz_roller_off"	; 2026-11-30 owner 57.2: no drum swap while the roller is off
			{bone hide "wheel_work"}
			{bone show "wheel"}
			{ani_play "wheel_stop"}
			{view pause "wheel_work_dust"}
			{volumes "wheel_work" disable all}
			{volumes "wheel" enable all}
		}
	}
	{on blast overload
		{if not volume "wheel_work"
			{inherited}
			else
			{ani_play "explosion"}
		}
		; 2026-11-30 owner 57.2: blast wear on any roller volume (the blast reaches the drum, not the hull)
		{if component "roller"
			{call "robz_roller_wear"}
		}
	}
	; robz_roller_wear: a blast on the rollers wears their own pool (wp_roller_*, safety_pool.inc), never the hull. A full pool breaks the
	;   rollers: the drums come off, the tank lives, the crew can put them back (repair 30 s).
	;   An anti-tank mine is one step of ten: about ten mines, the same mean as before, but no luck any more [I] [T]. Other blasts over
	;   energy 3.6: the table below by plate (Sherman discs 76 mm, T-34 discs 30 mm). A shell that hits the rollers feeds the pool through
	;   robz_pool_direct; its own burst is skipped (sg_dh_roller).
	;   2026-12-30 owner: "How would you handle the other items that lack wear". Was: energy 2 or more broke them 1 time in 10, a direct HE hit did nothing.
	; ALERT robz_roller_hit_while_off (2026-11-30): a blast reached a roller volume while the roller is off; the
	;   break handler turns those volumes off, so this should never run. Costs one tag test per roller blast.
	; ALERT robz_wp_roller_no_rung (2026-12-30): a blast on the rollers found no plate tag: no wear. Should never run.
	{on "robz_roller_wear"
		{if tagged "robz_roller_off"
			{con "ROBZ-ALERT robz_roller_hit_while_off: a blast reached a roller volume while the roller is off, in tank.inc mine_exploder robz_roller_wear"}
			else tagged "sg_dh_roller"
			else min_energy 3.6
			{if stuff "mine" ("robz_wp_add" p(roller) steps(1) cap(10))
				else
				{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1"}
				("robz_wp_plate_off")
				{if volume "roller" {tags add "sgx_30"}
					else volume "wheel" {tags add "sgx_70"}
					else volume "wheel_work" {tags add "sgx_70"}
					else {con "ROBZ-ALERT robz_wp_roller_no_rung: a blast on the rollers found no plate tag, no wear, in tank.inc mine_exploder robz_roller_wear"}
				}
				("sg_blast_part")
				{call "robz_wp_steps_roller"}
				{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1"}
				("robz_wp_plate_off")
			}
		}
	}
	; the step table of the rollers, the same numbers as a track (safety_pool.inc). They stand in this block and not in the block tank: a unit
	;   may react to 255 events at most. 2026-12-30. Was: none
	{on "robz_wp_steps_roller"
		{if tagged "sg_wdir"	; direct hit
			{if tagged "sg_b_d" ("robz_wp_add" p(roller) steps(10) cap(10))
				else tagged "sg_b_h" ("robz_wp_add" p(roller) steps(4) cap(10))
				else tagged "sg_b_l2" ("robz_wp_add" p(roller) steps(1) cap(10))
				else tagged "sg_b_l1" ("robz_wp_addq" p(roller) q(10) cap(10))
				else tagged "sg_b_f3" ("robz_wp_addq" p(roller) q(6) cap(10))
				else tagged "sg_b_f2" ("robz_wp_addq" p(roller) q(3) cap(10))
				else tagged "sg_b_f1" ("robz_wp_addq" p(roller) q(1) cap(10))
			}
			else	; blast
			{if tagged "sg_b_d" ("robz_wp_add" p(roller) steps(4) cap(10))
				else tagged "sg_b_h" ("robz_wp_add" p(roller) steps(2) cap(10))
				else tagged "sg_b_l2" ("robz_wp_add" p(roller) steps(1) cap(10))
				else tagged "sg_b_l1" ("robz_wp_addq" p(roller) q(10) cap(10))
				else tagged "sg_b_f3" ("robz_wp_addq" p(roller) q(6) cap(10))
				else tagged "sg_b_f2" ("robz_wp_addq" p(roller) q(3) cap(10))
				else tagged "sg_b_f1" ("robz_wp_addq" p(roller) q(1) cap(10))
			}
		}
	}
	{on "robz_wp_full_roller"
		{if work "roller" 1
			{components "roller" break}
			{damage_report "roller" "<c(FFFF00)>Mine roller damaged<c(FFFFFF)>"}
		}
		("robz_wp_reset" p(roller))
	}
	; robz_roller_hold: the core of an anti-tank mine (energy 40) goes through any roller disc, and the engine then breaks the part at the first
	;   mine. The pool decides instead: tag rr_m holds the part for this break, {on break} mends it at once (as the launcher rails do).
	;   2026-12-30 owner: "How would you handle the other items that lack wear". Was: none, the first mine under a roller took it off, and the old roll of 1 in 10 never counted
	(define "robz_roller_hold"
		{if component "roller"
			{if stuff "mine"
				{if work "roller" 1 {tags add "rr_m"}{delay 0.1 {tags remove "rr_m"}}}
			}
		}
	)
	{on break_armor
		("robz_roller_hold")
	}
	{on break_armor_again
		("robz_roller_hold")
	}
	; 2026-11-30 owner 57.2: roller broken: drums hidden, drum volumes off (both Sherman drums, the T-34 roller).
	; ALERT robz_roller_double_break (2026-11-30): the roller part broke while robz_roller_off was still set: a
	;   repair did not clear the tag, or the engine broke a broken part again. Costs one tag test per roller break.
	{on break
		{if component "roller"
			{if tagged "rr_m" {component repair}	; 2026-12-30: a mine wore the rollers but the pool is not full. Was: none
				else
			{if tagged "robz_roller_off"
				{con "ROBZ-ALERT robz_roller_double_break: the roller part broke while robz_roller_off was set, in tank.inc mine_exploder on break"}
			}
			{tags add "robz_roller_off"}
			{bone hide "wheel"}
			{bone hide "wheel_work"}
			{bone hide "wheelroller"}
			{view pause "wheel_work_dust"}
			{volumes "wheel" disable all}
			{volumes "wheel_work" disable all}
			{volumes "roller" disable all}
			}
		}
	}
	; 2026-11-30 owner 57.2: roller repaired: stopped drum back (the next move swaps to the working drum).
	; ALERT robz_roller_repair_untracked (2026-11-30): the roller part was repaired but robz_roller_off was not set:
	;   the part broke by a path that skipped the break handler. Costs one tag test per roller repair.
	{on repair
		{if component "roller"
			{if tagged "rr_m"	; 2026-12-30: the mend of {on break} above, the drums never came off. Was: none
				else
			{if not tagged "robz_roller_off"
				{con "ROBZ-ALERT robz_roller_repair_untracked: the roller part was repaired but robz_roller_off was not set, in tank.inc mine_exploder on repair"}
			}
			{tags remove "robz_roller_off"}
			("robz_wp_reset" p(roller))	; 2026-12-30: repaired rollers start with an empty wear pool. Was: no pool
			{bone show "wheel"}
			{bone show "wheelroller"}
			{volumes "wheel" enable all}
			{volumes "roller" enable all}
			}
		}
	}
}
{"pz1b tank"
	{on spawn
		{add_view	"flash_gun_big"	"flashbarrel00"	"shooter00"	}
		{add_view	"flash_gun_big"	"flashbarrel01"	"shooter01"	}
		{link_sound "move"				"vehicle/tracks/pz1"	}
		{link_sound "engine"			"vehicle/engine/pz1"	}
		{link_sound "engine_end"		"vehicle/engine/pz1_end"}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"	}
		{link_sound "exhaust"			"vehicle/engine/pz1_up"	}
		{link_sound "idle"			"vehicle/engine/pz1_idle"	}
	}
	{on fire "mgun" overload
		{if  name "00"
			{view start "flashbarrel00"}
			{delay 0.4
				{view pause "flashbarrel00"}
			}
			else name "01"
			{view start "flashbarrel01"}
			{delay 0.4
				{view pause "flashbarrel01"}
			}
		}
	}
	("burn_by_engine" args 0.3)
}
; pz1_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("pz1_sound")
(define "pz1_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/pz1"}
		{link_sound "engine"			"vehicle/engine/pz1"		}
		{link_sound "engine_end"		"vehicle/engine/pz1_end"	}
		{link_sound "exhaust"			"vehicle/engine/pz1_up"	}
		{link_sound "idle"			"vehicle/engine/pz1_idle"	}
	}
)
{"pz1 tank"
	("pz1_sound")
	("burn_by_engine" args 0.3)
}
{"pz1b tank"
	("pz1_sound")
	("burn_by_engine" args 0.3)
}
{"sturmpz1 tank"
	("pz1_sound")
	("burn_by_engine" args 0.3)
}
{"sdkfz303 tank"
	{on "add_movement_sound" overload
		{link_sound "move"			"vehicle/engine/dodge_move_new"	}
		{link_sound "engine"			"vehicle/wheels/valami"	}
		{link_sound "engine_end"		"vehicle/engine/pz1_end"}
		{link_sound "exhaust"			"vehicle/engine/Dodge_end"}
	}
	{on pierce
		{if volume "body"
			{call "explosion"}
		}
	}
	{on blast_hit
		{if min_energy 1.5
			{call "explosion"}
		}
	}
	{on fire "charge"
		{call "explosion"}
	}
	; 2026-12-22 owner: "Do both, but we need better handling for no valid door" (job hullbail): no crew to send out ({crew 0} counts as
	;   operatable), and a Goliath with a broken hull can still be selected and set off. Overload with nothing.
	{on "robz_hull_bail" overload}
	; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A6):
	;   overload: the Goliath blasts once, with its own charge (since 2026-12-22 the charge spawned below), then is deleted. Was
	;   inherit: the vehicle explosion of vehicle.inc ran first (robz_he_stock: c4 20 r0 10 r1 25, train_die, c4 3) and
	;   the light tank class blast c4 5, then this one: three blasts. Tag robz_nx_free alone would not stop that.
	; ALERT robz_goliath_twice: explosion asked again before the delete took effect; nothing more happens.
	{on "explosion" overload
		{if not "exploded"
			{set "exploded" 1}
			{if terrain_fx "snow"
				{spawn "ex_fg_maximum_w"}
				else terrain_fx "ice"
				{spawn "ex_fg_maximum_w"}
				else terrain_fx "water"
				;nothing
				else
				{spawn "ex_fg_maximum"}
			}
			; 2026-12-22 owner: "goliath not killing tank from behind/under t70 engine" and "Use the 100 kg Goliath load": the real item
			;   goes off, so the damage scripts know the charge (stuff "goliath"). Was: {blastwave c4 30 r0 5 r1 10},
			;   {c4 15 r0 15 r1 20}, {c4 1.5 r0 25 r1 35}, all offset 0 0 20.
			;   The weak blast does no damage: it only names the owner, because the spawned charge has none (kill score) [T].
			;   It must stay under 0.0001: from there on human.inc reads a canister ring.
			; ALERT robz_goliath_charge_dud: the charge still exists 2 s after its spawn: it did not go off.
			{blastwave c4 0.00005 r0 35 r1 35 offset 0 0 20}
			{spawn "robz_goliath_charge" no_position offset 0 0 8	; 0.4 m above the ground
				{delay 0.1 {stuff_detonate}}	; 0.1 s: the vehicle is deleted first and shields nothing
				{delay 2
					{con "ROBZ-ALERT robz_goliath_charge_dud: the Goliath charge still exists 2 s after its spawn, deleted now, in tank.inc sdkfz303 tank explosion"}
					{delete}
				}
			}
			{delete}
			else
			{con "ROBZ-ALERT robz_goliath_twice: Goliath explosion asked again before the delete, nothing more happens, in tank.inc sdkfz303 tank explosion"}
		}
	}
	("burn_by_engine" args 0.3)
}
; t26_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("t26_sound")
(define "t26_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/bt"			}
		{link_sound "rotate_turret" 	"vehicle/turret/light"		}
		{link_sound "engine"			"vehicle/engine/t26"		}
		{link_sound "engine_end"		"vehicle/engine/t26_end"	}
		{link_sound "exhaust"			"vehicle/engine/t26_up"	}
		{link_sound "idle"			"vehicle/engine/matilda_idle"}
	}
)
; lt_turret_sound: {on "add_movement_sound" {link_sound}}
;   e.g. none (not called)
(define "lt_turret_sound"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 	"vehicle/turret/light"		}
	}
)
{"t26 tank"
	("t26_sound")
	("burn_by_engine" args 0.3)
}
; su76_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("su76_sound")
(define "su76_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/t-70"}
		{link_sound "engine"			"vehicle/engine/t26"		}
		{link_sound "engine_end"		"vehicle/engine/bt_end"	}
		{link_sound "exhaust"			"vehicle/engine/bt_up"	}
		{link_sound "idle"			"vehicle/engine/matilda_idle"}
	}
)
{"su76 tank"
	("su76_sound")
	("burn_by_engine" args 0.3)
}
{"zis_30 tank"
	("su76_sound")
	("burn_by_engine" args 0.3)
}
{"t20 tank"
	("su76_sound")
	("burn_by_engine" args 0.3)
}
; t70_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("t70_sound")
(define "t70_sound"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/gaz_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/t70"}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/tracks/t-70"
		{link_sound "rotate_turret" 	"vehicle/turret/light"		}
		{link_sound "engine"			"vehicle/engine/gaz"		}
		{link_sound "engine_end"		"vehicle/engine/gaz_end"	}
		{link_sound "exhaust"			"vehicle/engine/gaz_up"	}
		{link_sound "idle"			"vehicle/engine/gaz_idle"}
	}
)
{"t70 tank"
	("t70_sound")
	("burn_by_engine" args 0.3)
}
{"t60 tank"
	("t70_sound")
	("burn_by_engine" args 0.3)
}
{"bm_8_24 tank"
	("t70_sound")
	("burn_by_engine" args 0.3)
}
{"zsu37 tank"
	("t70_sound")
	("burn_by_engine" args 0.3)
}
{"bt7a tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/bt"		}
		{link_sound "engine"			"vehicle/engine/V-2"		}
		{link_sound "engine_end"		"vehicle/engine/V-2_end"	}
		{link_sound "exhaust"			"vehicle/engine/V-2_up"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light"	}
		{link_sound "idle"			"vehicle/engine/V-2_idle"}
	}
	("burn_by_engine" args 0.3)
}

{"bt42 tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/bt"		}
		{link_sound "engine"			"vehicle/engine/V-2"		}
		{link_sound "engine_end"		"vehicle/engine/V-2_end"	}
		{link_sound "exhaust"			"vehicle/engine/V-2_up"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light"	}
		{link_sound "idle"			"vehicle/engine/V-2_idle"}
	}
	("burn_by_engine" args 0.3)
}

; kv_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("kv_sound")
(define "kv_sound"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/kv_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/kv1"}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/tracks/is"
		{link_sound "rotate_turret" 	"vehicle/turret/heavy"	}
		{link_sound "engine"			"vehicle/engine/kv"			}
		{link_sound "engine_end"		"vehicle/engine/kv_end"		}
		{link_sound "exhaust"			"vehicle/engine/kv_up"		}
		{link_sound "idle"			"vehicle/engine/kv_idle"}
	}
)
; is_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("is_sound")
(define "is_sound"
	{on "add_movement_sound" overload
		{link_sound "move"			"vehicle/tracks/is"		}
		{link_sound "rotate_turret" 		"vehicle/turret/heavy1"		}
		{link_sound "engine"			"vehicle/engine/is2_engine"		}
		{link_sound "engine_end"		"vehicle/engine/is2_stop"		}
		{link_sound "exhaust"			"vehicle/engine/is2_start"	}
		{link_sound "idle"			"vehicle/engine/is2_idle"	}
	}
)
{"kv1 tank"
	("kv_sound")
	("burn_by_engine" args 0.3)
}
{"kv2 tank"
	("kv_sound")
	("burn_by_engine" args 0.3)
}
{"kv85 tank"
	("kv_sound")
	("burn_by_engine" args 0.3)
}
{"is1 tank"
	("is_sound")
	("burn_by_engine" args 0.3)
}
{"is122 tank"
	("is_sound")
	("burn_by_engine" args 0.3)
}
{"is2 tank"
	("is_sound")
	{on "gunner_hatch_open" overload
		{ani_play "open2"}
	}
	("burn_by_engine" args 0.3)
}
{"is3 tank"
	("is_sound")
	("burn_by_engine" args 0.3)
}
{"m26_pershing tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/m26"	}
		{link_sound "rotate_turret" 	"vehicle/turret/pershing"		}
		{link_sound "engine"			"vehicle/engine/m26_engine"		}
		{link_sound "engine_end"		"vehicle/engine/m4a2_end"	}
		{link_sound "exhaust"			"vehicle/engine/m4a2_up"	}
		{link_sound "idle"			"vehicle/engine/m26_idle"	}
	}
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
	("burn_by_engine" args 0.3)
}
{"m26e4 tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/m26"	}
		{link_sound "rotate_turret" 	"vehicle/turret/pershing"		}
		{link_sound "engine"			"vehicle/engine/m26_engine"		}
		{link_sound "engine_end"		"vehicle/engine/m4a2_end"	}
		{link_sound "exhaust"			"vehicle/engine/m4a2_up"	}
		{link_sound "idle"			"vehicle/engine/m26_idle"	}
	}
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
	("burn_by_engine" args 0.3)
}
{"isu152 tank"
	{on "add_movement_sound" overload
		{link_sound "move"			"vehicle/tracks/is"		}
		{link_sound "rotate_turret" 		"vehicle/turret/heavy1"		}
		{link_sound "engine"			"vehicle/engine/is2_engine"		}
		{link_sound "engine_end"		"vehicle/engine/is2_stop"		}
		{link_sound "exhaust"			"vehicle/engine/is2_start"	}
		{link_sound "idle"			"vehicle/engine/is2_idle"	}
	}
	{on "gunner_hatch_open" overload
		{ani_play "open2"}
	}
	("burn_by_engine" args 0.3)
}
{"isu122 tank"
	{on "add_movement_sound" overload
		{link_sound "move"			"vehicle/tracks/is"		}
		{link_sound "rotate_turret" 		"vehicle/turret/heavy1"		}
		{link_sound "engine"			"vehicle/engine/is2_engine"		}
		{link_sound "engine_end"		"vehicle/engine/is2_stop"		}
		{link_sound "exhaust"			"vehicle/engine/is2_start"	}
		{link_sound "idle"			"vehicle/engine/is2_idle"	}
	}
	("burn_by_engine" args 0.3)
}
; t34_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("t34_sound")
(define "t34_sound"
	{on "add_movement_sound" overload
		{link_sound "move"			"vehicle/tracks/t34"	}
		{link_sound "rotate_turret" 	"vehicle/turret/t34"		}
		{link_sound "engine"			"vehicle/engine/t34"		}
		{link_sound "engine_end"		"vehicle/engine/t3485_end"	}
		{link_sound "exhaust"			"vehicle/engine/t34_up"		}
		{link_sound "idle"			"vehicle/engine/t34_idle"}
	}
)
{"t34_0 tank"
	("t34_sound")
	("burn_by_engine" args 0.3)
}
{"t34_1 tank"
	("t34_sound")
	("burn_by_engine" args 0.3)
}
{"t34_2 tank"
	("t34_sound")
	("burn_by_engine" args 0.3)
}
{"t34_m tank"
	("t34_sound")
	("burn_by_engine" args 0.3)
}
{"su85 tank"
	("t34_sound")
	("burn_by_engine" args 0.3)
}
{"su122 tank"
	("t34_sound")
	("burn_by_engine" args 0.3)
}
{"su100 tank"
	("t34_sound")
	("burn_by_engine" args 0.3)
}
{"t34_3 tank"
	{on "add_movement_sound" overload
		{link_sound "move"			"vehicle/tracks/t34"	}
		{link_sound "rotate_turret" 	"vehicle/turret/t34"		}
		{link_sound "engine"			"vehicle/engine/t34"		}
		{link_sound "engine_end"		"vehicle/engine/t3485_end"	}
		{link_sound "exhaust"			"vehicle/engine/t34_up"	}
		{link_sound "idle"			"vehicle/engine/t34_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"ot_t34_3 tank"
	{on spawn
		{add_view "flamer_fire_tank" "flame1" "foresight4"}
		{add_view "flamer_fire_barrel" "fire1" "foresight4"}
		{view show	"fire1"}

		{view start	"fire1"}
	}
	{on operatable on
		{view start	"fire1"}
	}
	{on operatable off
		{view stop	"fire1"}
	}
	{on "_explosion"
		{spawn "fuel_die"}
		; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode): flame fuel burns, no blast. Was the blastwave below, for now commented out.
		;{blastwave c4 5 r0 4 r1 15}
		{fire radius 5 time 15 heating 10}
	}
	{on fire "mgun1"	; 2026-12-13 owner: "fix ot t34s not able to use their flamethrowers": the "fire" event goes by the weapon place name (as64 src game/entity/eWeaponShooterFlame.cpp:26, fires.Find(place name)) and ot_t34_3.def fires flamer_t_rus from place "mgun1", so "flamer1" never ran: no flame view, no fx_piece_flame fire pieces, no burning; as the "ot34_2 tank" block (new/tank_sounds.inc). Was: {on fire "flamer1"
		{view start	"flame1"}
		{kill_delay "fire1"}
		{delay 0.5 "fire1"
			{view pause	"flame1"}
		}
	}
	{on "add_movement_sound" overload
		{link_sound "move"			"vehicle/tracks/t34"	}
		{link_sound "rotate_turret" 	"vehicle/turret/t34"		}
		{link_sound "engine"			"vehicle/engine/t34"		}
		{link_sound "engine_end"		"vehicle/engine/t3485_end"	}
		{link_sound "exhaust"			"vehicle/engine/t34_up"	}
		{link_sound "idle"			"vehicle/engine/t34_idle"	}
	}
	("burn_by_engine" args 0.3)
}

; pz5g_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("pz5g_sound")
(define "pz5g_sound"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/pz5_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"			"vehicle/tracks/jugdpanther"		}
		{link_sound "engine"			"vehicle/engine/pz5_engine"		}
		{link_sound "engine_end"		"vehicle/engine/pz5_end"	}
		{link_sound "rotate_turret" 		"vehicle/turret/heavy"	}
		{link_sound "exhaust"			"vehicle/engine/pz5_up"	}
		{link_sound "idle"			"vehicle/engine/pz5_idle"}
	}
)
; ho-ri_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("ho-ri_sound")
(define "ho-ri_sound"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 		"vehicle/turret/heavy"	}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/heavy"	}
		{link_sound "engine_end"		"vehicle/engine/heavy_end"}
		{link_sound "exhaust"			"vehicle/engine/heavy_up"}
		{link_sound "idle"			"vehicle/engine/heavy_idle"}
	}
)

{"pz5g tank"
	("pz5g_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_turret")
}
{"pz5g_veteran tank"
	("pz5g_sound")
	("burn_by_engine" args 0.3)
	;{on spawn
	;	{set "turret_manual" 0}
	;	;{ik_enable "turret_manual" 0}
	;}
	;{on "enginetoggle"
	;	{if "engine_on"
	;		{set "turret_manual" 0}
	;		;{ik_enable "turret_manual" 0}
	;		{ik_enable "turret" 1}
	;	else
	;		{set "turret_manual" 1}
	;		;{ik_enable "turret_manual" 1}
	;		{ik_enable "turret" 0}
	;	}
	;}
	;("smoke_launcher_ger_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_turret")
}

{"jugdpanther tank"
	("pz5g_sound")
	("burn_by_engine" args 0.3)
}

{"ho-ri tank"
	("ho-ri_sound")
	("burn_by_engine" args 0.3)
}

{"ho-ri_1 tank"
	("ho-ri_sound")
	("burn_by_engine" args 0.3)
}

{"chi-ri tank"
	("ho-ri_sound")
	("burn_by_engine" args 0.3)
}

; m8_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("m8_sound")
(define "m8_sound"
	{on "add_movement_sound" overload
		{link_sound "move"			"vehicle/wheels/m8grayhound"		}
		{link_sound "engine"			"vehicle/engine/m8grayhound"		}
		{link_sound "engine_end"		"vehicle/engine/m8grayhound_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light"	}
		{link_sound "exhaust"			"vehicle/engine/m8grayhound_up" 	}
	}
)
{"m8 tank"
	;("m8_sound")
	("burn_by_engine" args 0.3)
}
{"m3stuart tank"
	("m8_sound")
	("burn_by_engine" args 0.3)
}
{"mk2 tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/mk2"	}
		{link_sound "engine"			"vehicle/engine/pz2"		}
		{link_sound "engine_end"		"vehicle/engine/pz2_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/medium1"		}
		{link_sound "exhaust"			"vehicle/engine/pz2_up" 	}
		{link_sound "idle"			"vehicle/engine/pz2_idle"}
	}
	("burn_by_engine" args 0.3)
}
; mk7_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("mk7_sound")
(define "mk7_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/mk7"	}
		{link_sound "engine"			"vehicle/engine/mk7"		}
		{link_sound "engine_end"		"vehicle/engine/mk7_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/mk7_turret"		}
		{link_sound "exhaust"			"vehicle/engine/mk7_up" 	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"}
	}
)
{"mk7 tank"
	("mk7_sound")
	("burn_by_engine" args 0.3)
}
{"mk2a tank"
	("mk7_sound")
	("burn_by_engine" args 0.3)
}
{"universal_carrier tank"
	("mk7_sound")
	("burn_by_engine" args 0.3)
}
; bishop_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("bishop_sound")
(define "bishop_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/bishop"	}
		{link_sound "engine"			"vehicle/engine/bishop"		}
		{link_sound "engine_end"		"vehicle/engine/bishop_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/medium1"		}
		{link_sound "exhaust"			"vehicle/engine/bishop_up" 	}
		{link_sound "idle"			"vehicle/engine/matilda_idle"}
	}
)
{"bishop tank"
	("bishop_sound")
	("burn_by_engine" args 0.3)
}
{"mk3 tank"
	("bishop_sound")
	("burn_by_engine" args 0.3)
}
; mk6_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("mk6_sound")
(define "mk6_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/crusader"	}
		{link_sound "engine"			"vehicle/engine/crusader"		}
		{link_sound "engine_end"		"vehicle/engine/crusader_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/medium1"		}
		{link_sound "exhaust"			"vehicle/engine/crusader_up" 	}
		{link_sound "idle"			"vehicle/engine/matilda_idle"	}
	}
)
{"mk6 tank"
	("mk6_sound")
	("burn_by_engine" args 0.3)
}
{"crusaderaa1 tank"
	("mk6_sound")
	("burn_by_engine" args 0.3)
}
{"crusaderaa2 tank"
	("mk6_sound")
	("burn_by_engine" args 0.3)
}
{"mk4 tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/churchill"		}
		{link_sound "engine"			"vehicle/engine/churchill"		}
		{link_sound "engine_end"		"vehicle/engine/churchill_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/churchill_turret"	}
		{link_sound "exhaust"			"vehicle/engine/churchill_up" 	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"cromwell_mk_iv tank"
	{on "add_movement_sound" overload
		{link_sound "move"		    	"vehicle/tracks/cromwell"	}
		{link_sound "engine"			"vehicle/engine/cromwell"		}
		{link_sound "engine_end"		"vehicle/engine/cromwell_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/t34"	}
		{link_sound "exhaust"			"vehicle/engine/cromwell_up"	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"cromwell_mk_vi tank"
	{on "add_movement_sound" overload
		{link_sound "move"		    	"vehicle/tracks/cromwell"	}
		{link_sound "engine"			"vehicle/engine/cromwell"		}
		{link_sound "engine_end"		"vehicle/engine/cromwell_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/t34"	}
		{link_sound "exhaust"			"vehicle/engine/cromwell_up"	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"cromwell_mk_vii tank"
	{on "add_movement_sound" overload
		{link_sound "move"		    	"vehicle/tracks/cromwell"	}
		{link_sound "engine"			"vehicle/engine/cromwell"		}
		{link_sound "engine_end"		"vehicle/engine/cromwell_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/t34"	}
		{link_sound "exhaust"			"vehicle/engine/cromwell_up"	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"cromwell_mk_viii tank"
	{on "add_movement_sound" overload
		{link_sound "move"		    	"vehicle/tracks/cromwell"	}
		{link_sound "engine"			"vehicle/engine/cromwell"		}
		{link_sound "engine_end"		"vehicle/engine/cromwell_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/t34"	}
		{link_sound "exhaust"			"vehicle/engine/cromwell_up"	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"m4a3m tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/m4a2"  }
		{link_sound "engine"			"vehicle/engine/m4a2"		}
		{link_sound "engine_end"		"vehicle/engine/m4a2_end"	}
		{link_sound "exhaust"			"vehicle/engine/m4a2_up"	}
		{link_sound "rotate_turret" 	"vehicle/turret/heavy"	}
	}
	("burn_by_engine" args 0.3)
}
; m4_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("m4_sound")
(define "m4_sound"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/m4a2_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"					"vehicle/tracks/m4a2"			}
		{link_sound "engine"				"vehicle/engine/m4"			}
		{link_sound "engine_end"			"vehicle/engine/m4_end"		}
		{link_sound "exhaust"				"vehicle/engine/m4a2_up"		}
		{link_sound "rotate_turret"     	"vehicle/turret/sherman"   	}
		{link_sound "idle"			"vehicle/engine/m4a2_idle"}
	}
)
; m4_turret_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("m4_turret_sound")
(define "m4_turret_sound"
	{on "add_movement_sound"
		{link_sound "rotate_turret"     	"vehicle/turret/sherman"   	}
	}
)
{"m4a3_75 tank"
	("m4_sound")
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
	("burn_by_engine" args 0.3)
}
{"m4a4 tank"
	("m4_sound")
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
	("burn_by_engine" args 0.3)
}
{"m4a4_tulip tank"
	("m4_sound")
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
	("burn_by_engine" args 0.3)
}
{"m4a3_105 tank"
	("m4_sound")
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
	("burn_by_engine" args 0.3)
}
{"m4a3e8 tank"
	("m4_sound")
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
	("burn_by_engine" args 0.3)
}
{"m4a3e8_fury tank"
	("m4_sound")
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
	("burn_by_engine" args 0.3)
}
{"m4a3c tank"
	("m4_sound")
	("burn_by_engine" args 0.3)
}
{"m4a3m tank"
	("m4_sound")
	("burn_by_engine" args 0.3)
}
{"m4a3m tank"
	("m4_sound")
	("burn_by_engine" args 0.3)
}
{"m4a3m_eng tank"
	("m4_sound")
	("burn_by_engine" args 0.3)
}
{"m4a3m_eng_single tank"
	("m4_sound")
	("burn_by_engine" args 0.3)
}
{"m12gmc tank"
	("m4_sound")
	("burn_by_engine" args 0.3)
}
{"m4a4_firefly tank"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/m4a2_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"					"vehicle/tracks/m4a2"		}
		{link_sound "engine"				"vehicle/engine/m4"		}
		{link_sound "engine_end"			"vehicle/engine/m4_end"	}
		{link_sound "exhaust"				"vehicle/engine/m4a2_up"	}
		{link_sound "rotate_turret" 	    "vehicle/turret/sherman"	}
		{link_sound "idle"				"vehicle/engine/m4a2_idle"}
	}
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
	("burn_by_engine" args 0.3)
}
{"m4a3e2_jumbo tank"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/m4a2_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"					"vehicle/tracks/m4a2"		}
		{link_sound "engine"				"vehicle/engine/m4"		}
		{link_sound "engine_end"			"vehicle/engine/m4_end"	}
		{link_sound "exhaust"				"vehicle/engine/m4a2_up"	}
		{link_sound "rotate_turret" 	    "vehicle/turret/sherman"	}
		{link_sound "idle"				"vehicle/engine/m4a2_idle"}
	}
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
	("burn_by_engine" args 0.3)
}
{"m4a3e2_jumbo_76 tank"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/m4a2_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"					"vehicle/tracks/m4a2"		}
		{link_sound "engine"				"vehicle/engine/m4"		}
		{link_sound "engine_end"			"vehicle/engine/m4_end"	}
		{link_sound "exhaust"				"vehicle/engine/m4a2_up"	}
		{link_sound "rotate_turret" 	    "vehicle/turret/sherman"	}
		{link_sound "idle"				"vehicle/engine/m4a2_idle"}
	}
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
	("burn_by_engine" args 0.3)
}
{"lvt4 tank"
	("m4_sound")
	("burn_by_engine" args 0.3)
}
; m7_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("m7_sound")
(define "m7_sound"
	{on "add_movement_sound" overload
		{link_sound "move"					"vehicle/tracks/m7"		}
		{link_sound "engine"				"vehicle/engine/m7"		}
		{link_sound "engine_end"			"vehicle/engine/m7_end"	}
		{link_sound "exhaust"				"vehicle/engine/m4a2_up"	}
		{link_sound "rotate_turret" 	    "vehicle/turret/sherman"	}
		{link_sound "idle"				"vehicle/engine/m4a2_idle"}
	}
)
{"m7 tank"
	("m7_sound")
	("burn_by_engine" args 0.3)
}
{"m7_eng tank"
	("m7_sound")
	("burn_by_engine" args 0.3)
}
{"m19 tank"
	("m7_sound")
	("burn_by_engine" args 0.3)
}
{"m8 tank"
	("m7_sound")
	("burn_by_engine" args 0.3)
}
{"jagdpanther tank"
	("pz5g_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_hull")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_hull")
}
{"jagdpanther_ss tank"
	("pz5g_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_hull")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_hull")
}
; pz6_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("pz6_sound")
(define "pz6_sound"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/pz6_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/pz6"	}
		{link_sound "engine"			"vehicle/engine/pz6"		}
		{link_sound "engine_end"		"vehicle/engine/pz6_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/pz6"	}
		{link_sound "exhaust"			"vehicle/engine/pz6_up"	}
		{link_sound "idle"			"vehicle/engine/pz6_idle"}
	}
)
{"pz6bh tank"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/pz6bh_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/pz6bh"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/tracks/jugdpanther"
		{link_sound "engine"			"vehicle/engine/pz6bh"		}
		{link_sound "engine_end"		"vehicle/engine/pz6bh_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/pz6"	}
		{link_sound "exhaust"			"vehicle/engine/pz6bh_up"	}
		{link_sound "idle"			"vehicle/engine/pz6bh_idle"}
	}
	{on "gunner_hatch_open" overload
		{ani_play "open2"}
	}
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_turret")
}
{"pz6bh_ss tank"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/pz6bh_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/pz6bh"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/tracks/jugdpanther"
		{link_sound "engine"			"vehicle/engine/pz6bh"		}
		{link_sound "engine_end"		"vehicle/engine/pz6bh_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/pz6"	}
		{link_sound "exhaust"			"vehicle/engine/pz6bh_up"	}
		{link_sound "idle"			"vehicle/engine/pz6bh_idle"}
	}
	{on "gunner_hatch_open" overload
		{ani_play "open2"}
	}
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_turret")
}
{"pz6e tank"
	("pz6_sound")
	{on "gunner_hatch_open" overload
		{ani_play "open2"}
	}
	("burn_by_engine" args 0.3)
	;	{if explosive_amount 263
	;		{damage_report "body" "<c(FF1F00)>263 detected<c(FFFFFF)>"}
	;	else explosive_amount 262
	;		{damage_report "body" "<c(FF1F00)>262 detected<c(FFFFFF)>"}
	;	else explosive_amount 150
	;		{damage_report "body" "<c(FF1F00)>150 detected<c(FFFFFF)>"}
	;	else explosive_amount 100
	;		{damage_report "body" "<c(FF1F00)>100 detected<c(FFFFFF)>"}
	;	else
	;		{damage_report "body" "<c(FF1F00)>under 100 detected<c(FFFFFF)>"}
	;	}
	;("smoke_launcher_ger_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_turret")
}
{"veteran_tiger tank"
	("pz6_sound")
	{on "gunner_hatch_open" overload
		{ani_play "open" -1.0 resume}
		{ani_play "open2"}
	}
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_turret")
}
{"pz6e_ace tank"
	("pz6_sound")
	{on "gunner_hatch_open" overload
		{ani_play "open" -1.0 resume}
		{ani_play "open2"}
	}
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_turret")
}
{"elefant tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/pz6"	}
		{link_sound "engine"			"vehicle/engine/ferdi_engine"		}
		{link_sound "engine_end"		"vehicle/engine/ferdi_engine_end"	}
		{link_sound "exhaust"			"vehicle/engine/ferdi_engine_up"	}
		{link_sound "idle"			"vehicle/engine/ferdi_engine"}
	}
	("burn_by_engine" args 0.3)
}
{"jagdtiger tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/jugdpanther"	}
		{link_sound "engine"			"vehicle/engine/pz6bh"}
		{link_sound "engine_end"		"vehicle/engine/pz6bh_end"}
		{link_sound "exhaust"			"vehicle/engine/pz6bh_up"	}
		{link_sound "idle"			"vehicle/engine/pz6bh_idle"}
	}
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_hull")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_hull")
}
{"hetzer tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/hetzer"	}
		{link_sound "engine"			"vehicle/engine/hetzer_engine"		}
		{link_sound "engine_end"		"vehicle/engine/hetzer_end"	}
		{link_sound "exhaust"			"vehicle/engine/hetzer_startup"	}
		{link_sound "idle"			"vehicle/engine/hetzer_idle2"	}
	}
	("burn_by_engine" args 0.3)
}

{"hetzer_ss tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/hetzer"	}
		{link_sound "engine"			"vehicle/engine/hetzer_engine"		}
		{link_sound "engine_end"		"vehicle/engine/hetzer_end"	}
		{link_sound "exhaust"			"vehicle/engine/hetzer_startup"	}
		{link_sound "idle"			"vehicle/engine/hetzer_idle2"	}
	}
	("burn_by_engine" args 0.3)
}
{"ba64 tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/wheels"	}
		{link_sound "engine"			"vehicle/engine/ba11"		}
		{link_sound "engine_end"		"vehicle/engine/ba11_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"	}
		{link_sound "exhaust"			"vehicle/engine/ba11_up"	}
		{link_sound "idle"			"vehicle/engine/ba11_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"pz2l tank"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/pz2_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/pz2"	}
		{link_sound "engine"			"vehicle/engine/pz2"		}
		{link_sound "engine_end"		"vehicle/engine/pz2_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"	}
		{link_sound "exhaust"			"vehicle/engine/pz2_up" 	}
		{link_sound "idle"			"vehicle/engine/pz2_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"pz2f tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/pz2"	}
		{link_sound "engine"			"vehicle/engine/pz2"		}
		{link_sound "engine_end"		"vehicle/engine/pz2_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"	}
		{link_sound "exhaust"			"vehicle/engine/pz2_up" 	}
		{link_sound "idle"			"vehicle/engine/pz2_idle"	}
	}
	("burn_by_engine" args 0.3)
}
; pz3_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("pz3_sound")
(define "pz3_sound"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/stug3_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/stug3"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/tracks/pz3"
		{link_sound "engine"			"vehicle/engine/stug3"		}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/pz3"
		{link_sound "engine_end"		"vehicle/engine/stug3_end"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/pz3_end"
		{link_sound "rotate_turret" 	"vehicle/turret/manual_turret"	}
		{link_sound "exhaust"			"vehicle/engine/stug3_up"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/pz3_up"
		{link_sound "idle"			"vehicle/engine/stug3_idle"}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/pz3_idle"
	}
)
{"steyr_rso tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/pz2"	}
		{link_sound "engine"			"vehicle/engine/pz1"		}
		{link_sound "engine_end"		"vehicle/engine/pz2_end"	}
		{link_sound "exhaust"			"vehicle/engine/pz2_up" 	}
		{link_sound "idle"			"vehicle/engine/pz2_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"pz3f tank"
	("pz3_sound")
	("burn_by_engine" args 0.3)
}
{"pz3n_ss tank"
	("pz3_sound")
	("burn_by_engine" args 0.3)
}
{"pz3 tank"
	("pz3_sound")
	("burn_by_engine" args 0.3)
}
{"pz3_m_ss tank"
	("pz3_sound")
	("burn_by_engine" args 0.3)
}
{"pz3n tank"
	("pz3_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_3_sides")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_3_sides")
}
{"pz3n_42 tank"
	("pz3_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_3_sides")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_3_sides")
}
{"stug3g tank"
	("pz3_sound")
	{on "gunner_hatch_open" overload
		{ani_play "open" -1.0 resume}
	}
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_hull")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_hull")
}
{"sig33b tank"
	("pz3_sound")
	("burn_by_engine" args 0.3)
}
{"stuh42 tank"
	("pz3_sound")
	;("smoke_launcher_ger_hull")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_hull")
	{on "gunner_hatch_open" overload
		{ani_play "open2"}
	}
	("burn_by_engine" args 0.3)

}
{"pz3m tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/pz3"	}
		{link_sound "engine"			"vehicle/engine/pz3"		}
		{link_sound "engine_end"		"vehicle/engine/pz3_end"	}
		{link_sound "exhaust"			"vehicle/engine/pz3_up" 	}
		{link_sound "idle"			"vehicle/engine/pz3_idle"	}
	}
	("burn_by_engine" args 0.3)
}
; pz4_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("pz4_sound")
(define "pz4_sound"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/pz4_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/pz4"	}
		{link_sound "engine"			"vehicle/engine/pz4"		}
		{link_sound "engine_end"		"vehicle/engine/pz4_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/heavy1"	}
		{link_sound "exhaust"			"vehicle/engine/pz4_up"	  	}
		{link_sound "idle"			"vehicle/engine/pz4_idle"	}
	}
)
; wespe_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("wespe_sound")
(define "wespe_sound"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/marder_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/marder"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/tracks/pz3"
		{link_sound "engine"			"vehicle/engine/marder"		}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/hetzer"
		{link_sound "engine_end"		"vehicle/engine/marder_end"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/pz2_end"
		{link_sound "rotate_turret" 	"vehicle/turret/heavy1"	}
		{link_sound "exhaust"			"vehicle/engine/marder_up"	  	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/pz2_up"
		{link_sound "idle"			"vehicle/engine/marder_idle"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/hetzer_idle"
	}
)
{"wespe tank"
	("wespe_sound")
	("burn_by_engine" args 0.3)
}
{"marder_3h tank"
	("wespe_sound")
	("burn_by_engine" args 0.3)
}
{"marder_3m tank"
	("wespe_sound")
	("burn_by_engine" args 0.3)
}
{"marder_3m_ss tank"
	("wespe_sound")
	("burn_by_engine" args 0.3)
}
{"grille tank"
	("wespe_sound")
	("burn_by_engine" args 0.3)
}
{"pz4d tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
}
{"jagdpanzer_iv tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_hull")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_hull")
}
{"jagdpanzer_iv_ss tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_hull")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_hull")
}
{"jagdpanzer_iv_l48_ss tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_hull")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_hull")
}
{"pz4g_ss tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
}
{"jagdpanzer_iv_l48 tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_hull")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_hull")
}
{"welberwind tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
}
{"ostwind tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
}
{"pz4g tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
}
{"nashorn_ss tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
}
{"pz4h tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
}
{"hummel tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
}
{"nashorn tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
}
; sdkfz_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("sdkfz_sound")
(define "sdkfz_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/wheels"			}
		{link_sound "engine"			"vehicle/engine/sdkfz232"		}
		{link_sound "engine_end"		"vehicle/engine/sdkfz232_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"			}
		{link_sound "exhaust"			"vehicle/engine/sdkfz232_up"	}
		{link_sound "idle"			"vehicle/engine/sdkfz222_idle"}
	}
)
{"sdkfz222 tank"
	("sdkfz_sound")
	("burn_by_engine" args 0.3)
}
{"sdkfz222_ss tank"
	("sdkfz_sound")
	("burn_by_engine" args 0.3)
}
{"sdkfz223 tank"
	("sdkfz_sound")
	("burn_by_engine" args 0.3)
}
{"sdkfz223_ss tank"
	("sdkfz_sound")
	("burn_by_engine" args 0.3)
}
{"sdkfz232 tank"
	("sdkfz_sound")
	("burn_by_engine" args 0.3)
}
; sdkfz234_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("sdkfz234_sound")
(define "sdkfz234_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/sdkfz234"		}
		{link_sound "engine"			"vehicle/engine/sdkfz234"		}
		{link_sound "engine_end"		"vehicle/engine/sdkfz234_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/heavy1"			}
		{link_sound "exhaust"			"vehicle/engine/sdkfz234_up"	}
		{link_sound "idle"			"vehicle/engine/sdkfz222_idle"}
	}
)
{"sdkfz234 tank"
	("sdkfz234_sound")
	;("smoke_launcher_3_sides")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_3_sides")
	("burn_by_engine" args 0.3)
}
{"np_sdkfz234 tank"
	("sdkfz234_sound")
	;("smoke_launcher_3_sides")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_3_sides")
	("burn_by_engine" args 0.3)
}
{"np_sdkfz234_1 tank"
	("sdkfz234_sound")
	("burn_by_engine" args 0.3)
}
{"np_sdkfz231_ss tank"
	("sdkfz234_sound")
	("burn_by_engine" args 0.3)
}
{"np_sdkfz231 tank"
	("sdkfz234_sound")
	("burn_by_engine" args 0.3)
}
{"np_sdkfz234_3 tank"
	("sdkfz234_sound")
	("burn_by_engine" args 0.3)
}
{"np_sdkfz234_4 tank"
	("sdkfz234_sound")
	("burn_by_engine" args 0.3)
}
{"ba11 tank"
	("sdkfz234_sound")
	("burn_by_engine" args 0.3)
}
{"type93scout tank"
	("sdkfz234_sound")
	("burn_by_engine" args 0.3)
}
; m8grayhound_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("m8grayhound_sound")
(define "m8grayhound_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/m8grayhound"	}
		{link_sound "engine"			"vehicle/engine/m8grayhound"		}
		{link_sound "engine_end"		"vehicle/engine/m8grayhound_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"	}
		{link_sound "exhaust"			"vehicle/engine/m8grayhound_up"	}
		{link_sound "idle"			"vehicle/engine/ba11_idle"	}
	}
)
{"m8grayhound tank"
	("m8grayhound_sound")
	{on "gunner_hatch_open" overload
		{ani_play "open" -1.0 resume}
	}
	("burn_by_engine" args 0.3)
}
{"m20 tank"
	("m8grayhound_sound")
	("burn_by_engine" args 0.3)
}
{"mk2daimler"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/wheels"			}
		{link_sound "engine"			"vehicle/engine/sdkfz234"		}
		{link_sound "engine_end"		"vehicle/engine/sdkfz234_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"			}
		{link_sound "exhaust"			"vehicle/engine/sdkfz234_up"	}
		{link_sound "idle"			"vehicle/engine/sdkfz222_idle"}
	}
	("burn_by_engine" args 0.3)
}
{"staghound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/wheels"			}
		{link_sound "engine"			"vehicle/engine/sdkfz234"		}
		{link_sound "engine_end"		"vehicle/engine/sdkfz234_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"			}
		{link_sound "exhaust"			"vehicle/engine/sdkfz234_up"	}
		{link_sound "idle"			"vehicle/engine/sdkfz222_idle"}
	}
	("burn_by_engine" args 0.3)
}
{"staghound_e1"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/wheels"			}
		{link_sound "engine"			"vehicle/engine/sdkfz234"		}
		{link_sound "engine_end"		"vehicle/engine/sdkfz234_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"			}
		{link_sound "exhaust"			"vehicle/engine/sdkfz234_up"	}
		{link_sound "idle"			"vehicle/engine/sdkfz222_idle"}
	}
	("burn_by_engine" args 0.3)
}
{"staghound_mk3"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/wheels"			}
		{link_sound "engine"			"vehicle/engine/sdkfz234"		}
		{link_sound "engine_end"		"vehicle/engine/sdkfz234_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"			}
		{link_sound "exhaust"			"vehicle/engine/sdkfz234_up"	}
		{link_sound "idle"			"vehicle/engine/sdkfz222_idle"}
	}
	("burn_by_engine" args 0.3)
}
; hanomag_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("hanomag_sound")
(define "hanomag_sound"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/sdkfz251_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/sdkfz251"	}
		{link_sound "engine"			"vehicle/engine/sdkfz251"	}
		{link_sound "engine_end"		"vehicle/engine/sdkfz251_end"}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"		}
		{link_sound "exhaust"			"vehicle/engine/sdkfz251_up"	}
		{link_sound "idle"			"vehicle/engine/sdkfz251_idle"}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/sdkfz_idle"
	}
)
{"sdkfz4 tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/sdkfz10"	 }
		{link_sound "engine"			"vehicle/engine/sdkfz250"	 }
		{link_sound "engine_end"		"vehicle/engine/sdkfz250_end"}
		{link_sound "rotate_turret" 	"vehicle/turret/light"		 }
		{link_sound "exhaust"			"vehicle/engine/sdkfz250_up" }
		{link_sound "idle"			"vehicle/engine/sdkfz_idle"}
	}
	("burn_by_engine" args 0.3)
}
{"sdkfz251_1 tank"
	("hanomag_sound")
	("burn_by_engine" args 0.3)
}
{"np_sdkfz251_1_late tank"
	("hanomag_sound")
	("burn_by_engine" args 0.3)
}
{"ho-ha3mgun tank"
	("hanomag_sound")
	("burn_by_engine" args 0.3)
}
; m3_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("m3_sound")
(define "m3_sound"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/m3ht_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/m3a1"	}
		{link_sound "engine"			"vehicle/engine/m3ht"		}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/m3a1"
		{link_sound "engine_end"		"vehicle/engine/m3ht_end"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/m3a1_end"
		;		{link_sound "rotate_turret" 	"vehicle/turret/light"	}
		{link_sound "exhaust"			"vehicle/engine/m3ht_up"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/m3a1_up"
		{link_sound "idle"			"vehicle/engine/m3ht_idle"		}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/m3a1"
	}
)
{"m3 tank"
	("m3_sound")
	("burn_by_engine" args 0.3)
}
{"m3_usa tank"
	("m3_sound")
	("burn_by_engine" args 0.3)
}
{"m3_eng tank"
	("m3_sound")
	("burn_by_engine" args 0.3)
}
{"m3_eng_single tank"
	("m3_sound")
	("burn_by_engine" args 0.3)
}
{"m3_usa_single tank"
	("m3_sound")
	("burn_by_engine" args 0.3)
}
{"m16 tank"
	("m3_sound")
	("burn_by_engine" args 0.3)
}

{"grant_m3r tank"
	("m4_sound")
	("burn_by_engine" args 0.3)
}

{"grant_m3 tank"
	("m4_sound")
	("burn_by_engine" args 0.3)
}
; robz_big_crater: the crater of a heavy rocket load that went off (Ha-To, Sturmtiger). 2026-12-22 (fault B-11), was written out twice.
;   c = the crater: crater_big (4 m across the rim) for blast step 5 and 6, crater_extra_big (12 m) for step 7 only (review of the
;   same day: 12 m is far too large for 40 to 80 kg). Was: crater_extra_big for all three.
(define "robz_big_crater"
	{spawn "%c" "basis" terrain_texmod}
	{spawn "shellhole_big_dead" "basis"}
)
{"ha-to tank"
	("ho-ri_sound")
	("burn_by_engine" args 0.3)
	; FX 2026-11-29: the crater of prop "nebelwerfer" (cannon.inc), which the Ha-To had until then; its "startsmoke" on firing is left out
	; (the def now has "muzzle_maximum_nodust"). The death blast itself is the load blast (robz_loadgate.inc).
	; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (fault B-11): the big
	;   crater is made when the vehicle blows up with its rockets still aboard: explosion gate open (nx_ok), blast step 5 to 7
	;   (40 kg or more, over 61.5 explosives, robz_loadgate.inc). Not on a crush or a quiet wreck.
	;   Was: {if "big_explosion" ...}, a flag set in {on "__explosion"} at explosive_amount 50, which nothing called. The load
	;   itself cannot be tested here: vehicle.inc _explosion empties the box (break_all) before it calls this.
	{on "spawn_shellhole"
		{if tagged "nx_ok"
			{if not "crush"
				{if not tagged "energy_overload"
					{if tagged "nx_step7" ("robz_big_crater" c(crater_extra_big))
						else tagged "nx_step6" ("robz_big_crater" c(crater_big))
						else tagged "nx_step5" ("robz_big_crater" c(crater_big))
					}
				}
			}
		}
	}
	{on blast
		{if volume "body"
			{if stuff "mine"	; 2026-12-22 (fault MINE): robz_mine.inc decides. Was: no such row, a mine always set the rockets off
				else min_energy 4
				{delay 0.1
					{call "explosion"}
				}
			}
		}
	}
}

; cometa34_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("cometa34_sound")
(define "cometa34_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/kv"	}
		{link_sound "engine"			"vehicle/engine/m7"		}
		{link_sound "engine_end"		"vehicle/engine/m7_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/t34"	}
		{link_sound "exhaust"			"vehicle/engine/t26_up"	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"	}
	}
)
{"cometa34 tank"
	("cometa34_sound")
	("burn_by_engine" args 0.3)
}
{"centurion tank"
	("cometa34_sound")
	("burn_by_engine" args 0.3)
}
; m10wolverine_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("m10wolverine_sound")
(define "m10wolverine_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/mk2"	}
		{link_sound "engine"			"vehicle/engine/m10wolverine"		}
		{link_sound "engine_end"		"vehicle/engine/m4_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/sherman"	}
		{link_sound "exhaust"			"vehicle/engine/m4a2_up"	}
		{link_sound "idle"			"vehicle/engine/m10wolverine"}
	}
)
{"m10wolverine tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/mk2"	}
		{link_sound "engine"			"vehicle/engine/m10wolverine"		}
		{link_sound "engine_end"		"vehicle/engine/m4_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/manual_turret2"	}
		{link_sound "exhaust"			"vehicle/engine/m4a2_up"	}
		{link_sound "idle"			"vehicle/engine/m10wolverine"}
	}
	{on "gunner_hatch_open" overload
		{ani_play "open" -1.0 resume}
	}
	("burn_by_engine" args 0.3)
}
{"m36 tank"
	("m10wolverine_sound")
	{on "gunner_hatch_open" overload
		{ani_play "open" -1.0 resume}
	}
	("burn_by_engine" args 0.3)
}
{"m18 tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/mk2"	}
		{link_sound "engine"			"vehicle/engine/m18hellcat"		}
		{link_sound "engine_end"		"vehicle/engine/m4_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/sherman"	}
		{link_sound "exhaust"			"vehicle/engine/m4a2_up"	}
		{link_sound "idle"			"vehicle/engine/m18hellcat"	}
	}
	("burn_by_engine" args 0.3)
}
{"achilles tank"
	("m10wolverine_sound")
	{on "gunner_hatch_open" overload
		{ani_play "open" -1.0 resume}
	}
	("burn_by_engine" args 0.3)
}
{"archer tank"
	("bishop_sound")
	("burn_by_engine" args 0.3)
}
{"203b4 tank"
	("bishop_sound")
	; 2026-12-11 owner: "Fix all of these as suggested." (gun batch 04 leftovers, cannon worker): a towed howitzer with no engine or fuel does not burn from an engine hit. The event burn_by_engine is
	;   sent by no line in the mod (general_scripts_defines.inc keeps both calls commented), so this was inert and does
	;   not drive the ammunition fire. Was: ("burn_by_engine" args 0.3)
	;("burn_by_engine" args 0.3)
	("gun_mode_reloadtimer" gun_reload(90) gun1_2_reload(60))
}
{"280br5 tank"
	("bishop_sound")
	; 2026-12-11 owner: "Fix all of these as suggested." (gun batch 04 leftovers, cannon worker): a towed howitzer with no engine or fuel does not burn from an engine hit. The event burn_by_engine is
	;   sent by no line in the mod (general_scripts_defines.inc keeps both calls commented), so this was inert and does
	;   not drive the ammunition fire. Was: ("burn_by_engine" args 0.3)
	;("burn_by_engine" args 0.3)
	("gun_mode_reloadtimer" gun_reload(120) gun1_2_reload(90))
}
{"m24 tank"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/chaffee_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/chaffee"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/tracks/m3stuart"
		{link_sound "engine"			"vehicle/engine/chaffee_engine"		}
		{link_sound "engine_end"		"vehicle/engine/chaffee_end"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/m4_end"
		{link_sound "rotate_turret" 	"vehicle/turret/sherman"	}
		{link_sound "exhaust"			"vehicle/engine/chaffee_up"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/m4a2_up"
		{link_sound "idle"			"vehicle/engine/chaffee_idle"	}
	}
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
	("burn_by_engine" args 0.3)
}
{"m5a1 tank"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/m3stuart_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/m3stuart"	}
		{link_sound "engine"			"vehicle/engine/m3stuart"		}
		{link_sound "engine_end"		"vehicle/engine/m3stuart_end"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/tankengine_end"
		{link_sound "rotate_turret" 	"vehicle/turret/light"	}
		{link_sound "exhaust"			"vehicle/engine/m3stuart_up"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/tankengine_up"
		{link_sound "idle"			"vehicle/engine/m3stuart_idle"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/m3stuart"
	}
	;{on "mp_destroy"
	;	{call "explosion"}
	;}
	("burn_by_engine" args 0.3)
}
{"m5a1_eng tank"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/m3stuart_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"				"vehicle/tracks/m3stuart"	}
		{link_sound "engine"			"vehicle/engine/m3stuart"		}
		{link_sound "engine_end"		"vehicle/engine/m3stuart_end"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/tankengine_end"
		{link_sound "rotate_turret" 	"vehicle/turret/light"	}
		{link_sound "exhaust"			"vehicle/engine/m3stuart_up"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/tankengine_up"
		{link_sound "idle"			"vehicle/engine/m3stuart_idle"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/m3stuart"
	}
	{on "mp_destroy"
		{call "explosion"}
	}
	("burn_by_engine" args 0.3)
}
{"m4a2_76w tank"
	("m4_turret_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
}
{"sturmtiger tank"
	("pz6_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_hull")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_hull")
	{on "_explosion"
		; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A7):
		;   a def with generated load tags (nx_gen) gets only its load blast (vehicle.inc _explosion, robz_loadgate.inc),
		;   as the class blasts of tank.inc. Was: this blast on top of the load blast for every Sturmtiger.
		; ALERT robz_sturmtiger_no_gate: a Sturmtiger def without generated load tags died; the old blast runs.
		{if not tagged "nx_gen"
			{con "ROBZ-ALERT robz_sturmtiger_no_gate: Sturmtiger def without generated load tags, old blast c4 5 used, rerun build/loadgate/loadgate_gen.js, in tank.inc sturmtiger tank _explosion"}
			{blastwave c4 5 r0 4 r1 15}
		}
	}
	{on fire "gun"
		{spawn "sturmtiger_fire" inv_normal}
		{tags add "gun_reloading"}
		{delay 180
			{tags remove "gun_reloading"}
		}
	}
	{on fire "gun1_2"
		{spawn "sturmtiger_fire" inv_normal}
		{tags add "gun_reloading"}
		{delay 180
			{tags remove "gun_reloading"}
		}
	}
	; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (fault B-11): the big
	;   crater is made when the vehicle blows up with its rockets still aboard: explosion gate open (nx_ok), blast step 5 to 7
	;   (40 kg or more, over 61.5 explosives, robz_loadgate.inc). Not on a crush or a quiet wreck.
	;   Was: {if "big_explosion" ...}, a flag set in {on "__explosion"} at explosive_amount 50, which nothing called. The load
	;   itself cannot be tested here: vehicle.inc _explosion empties the box (break_all) before it calls this.
	{on "spawn_shellhole"
		{if tagged "nx_ok"
			{if not "crush"
				{if not tagged "energy_overload"
					{if tagged "nx_step7" ("robz_big_crater" c(crater_extra_big))
						else tagged "nx_step6" ("robz_big_crater" c(crater_big))
						else tagged "nx_step5" ("robz_big_crater" c(crater_big))
					}
				}
			}
		}
	}
	{on pierce
		{if volume "gun"
			{if hit_side front
				{if rand 0.4
					{call "stat_break"}
					{call "explosion"}
				}
			}
		}
	}
}
{"chi-ri tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 		"vehicle/turret/heavy2"	}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/heavy"	}
		{link_sound "engine_end"		"vehicle/engine/heavy_end"}
		{link_sound "exhaust"			"vehicle/engine/heavy_up"}
		{link_sound "idle"			"vehicle/engine/heavy_idle"}
	}
	("burn_by_engine" args 0.3)
}
{"chi-ha120 tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 	"vehicle/turret/churchill_turret"	}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/chi-ha"	}
		{link_sound "engine_end"		"vehicle/engine/mb_end"}
		{link_sound "exhaust"			"vehicle/engine/mb_up"	}
		{link_sound "idle"			"vehicle/engine/chi-ha"	}
	}
	("burn_by_engine" args 0.3)
}
{"chi-ha47 tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 	"vehicle/turret/churchill_turret"	}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/chi-ha"	}
		{link_sound "engine_end"		"vehicle/engine/mb_end"}
		{link_sound "exhaust"			"vehicle/engine/mb_up"	}
		{link_sound "idle"			"vehicle/engine/chi-ha"	}
	}
	("burn_by_engine" args 0.3)
}
{"chi-ha57 tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 	"vehicle/turret/light"	}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/chi-ha"	}
		{link_sound "engine_end"		"vehicle/engine/mb_end"}
		{link_sound "exhaust"			"vehicle/engine/mb_up"	}
		{link_sound "idle"			"vehicle/engine/chi-ha"	}
	}
	("burn_by_engine" args 0.3)
}
{"ha-go tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 	"vehicle/turret/light"	}
		{link_sound "move"				"vehicle/tracks/pz1"	}
		{link_sound "engine"			"vehicle/engine/chi-ha"	}
		{link_sound "engine_end"		"vehicle/engine/mb_end"}
		{link_sound "exhaust"			"vehicle/engine/mb_up"	}
		{link_sound "idle"			"vehicle/engine/chi-ha"	}
	}
	("burn_by_engine" args 0.3)
}
{"ke-nu tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 		"vehicle/turret/light"	}
		{link_sound "move"			"vehicle/tracks/m26"	}
		{link_sound "engine"			"vehicle/engine/chi-ha"	}
		{link_sound "engine_end"		"vehicle/engine/mb_end"}
		{link_sound "exhaust"			"vehicle/engine/mb_up"	}
		{link_sound "idle"			"vehicle/engine/chi-ha"	}
	}
	("burn_by_engine" args 0.3)
}
{"chi-he tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 		"vehicle/turret/medium1"	}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/chi-ha"	}
		{link_sound "engine_end"		"vehicle/engine/mb_end"}
		{link_sound "exhaust"			"vehicle/engine/mb_up"	}
		{link_sound "idle"			"vehicle/engine/chi-ha"	}
	}
	("burn_by_engine" args 0.3)
}
{"chi-nu tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 		"vehicle/turret/medium1"	}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/chi-ha"	}
		{link_sound "engine_end"		"vehicle/engine/mb_end"}
		{link_sound "exhaust"			"vehicle/engine/mb_up"	}
		{link_sound "idle"			"vehicle/engine/chi-ha"	}
	}
	("burn_by_engine" args 0.3)
}
{"chi-to tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 		"vehicle/turret/medium1"}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/mk7"	}
		{link_sound "engine_end"		"vehicle/engine/mk7_end"}
		{link_sound "exhaust"			"vehicle/engine/mk7_up"	}
		{link_sound "idle"			"vehicle/engine/chi-ha"	}
	}
	("burn_by_engine" args 0.3)
}
{"ho-i tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 		"vehicle/turret/medium1"	}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/chi-ha"	}
		{link_sound "engine_end"		"vehicle/engine/mb_end"}
		{link_sound "exhaust"			"vehicle/engine/mb_up"	}
		{link_sound "idle"			"vehicle/engine/chi-ha"	}
	}
	("burn_by_engine" args 0.3)
}
{"ho-ro tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 	"vehicle/turret/light"	}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/chi-ha"	}
		{link_sound "engine_end"		"vehicle/engine/mb_end"}
		{link_sound "exhaust"			"vehicle/engine/mb_up"	}
		{link_sound "idle"			"vehicle/engine/chi-ha"	}
	}
	("burn_by_engine" args 0.3)
}
{"ho-ni1 tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 	"vehicle/turret/light"	}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/chi-ha"	}
		{link_sound "engine_end"		"vehicle/engine/mb_end"}
		{link_sound "exhaust"			"vehicle/engine/mb_up"	}
		{link_sound "idle"			"vehicle/engine/chi-ha"	}
	}
	("burn_by_engine" args 0.3)
}
{"ho-ni2 tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 	"vehicle/turret/light"	}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/chi-ha"	}
		{link_sound "engine_end"		"vehicle/engine/mb_end"}
		{link_sound "exhaust"			"vehicle/engine/mb_up"	}
		{link_sound "idle"			"vehicle/engine/chi-ha"	}
	}
	("burn_by_engine" args 0.3)
}
{"ho-ni_3 tank"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 	"vehicle/turret/light"	}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/chi-ha"	}
		{link_sound "engine_end"		"vehicle/engine/mb_end"}
		{link_sound "exhaust"			"vehicle/engine/mb_up"	}
		{link_sound "idle"			"vehicle/engine/chi-ha"	}
	}
	("burn_by_engine" args 0.3)
}
{"churchill_avre tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/churchill"		}
		{link_sound "engine"			"vehicle/engine/churchill"		}
		{link_sound "engine_end"		"vehicle/engine/churchill_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/churchill_turret"	}
		{link_sound "exhaust"			"vehicle/engine/churchill_up" 	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"churchill_mk_v_cs tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/churchill"		}
		{link_sound "engine"			"vehicle/engine/churchill"		}
		{link_sound "engine_end"		"vehicle/engine/churchill_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/churchill_turret"	}
		{link_sound "exhaust"			"vehicle/engine/churchill_up" 	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"churchill_kangaroo tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/churchill"		}
		{link_sound "engine"			"vehicle/engine/churchill"		}
		{link_sound "engine_end"		"vehicle/engine/churchill_end"	}
		{link_sound "exhaust"			"vehicle/engine/churchill_up" 	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"	}
	}
	{on pierce
		{delay 0.1
			{if "internal_damage"
				{call "explosion"}
			}
		}
	}
	{on break
		{if component "body"
			{call "explosion"}
		}
	}
	("burn_by_engine" args 0.3)
}
{"churchill_mk_ix tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/churchill"		}
		{link_sound "engine"			"vehicle/engine/churchill"		}
		{link_sound "engine_end"		"vehicle/engine/churchill_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/churchill_turret"	}
		{link_sound "exhaust"			"vehicle/engine/churchill_up" 	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"churchill_mk_vii tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/churchill"		}
		{link_sound "engine"			"vehicle/engine/churchill"		}
		{link_sound "engine_end"		"vehicle/engine/churchill_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/churchill_turret"	}
		{link_sound "exhaust"			"vehicle/engine/churchill_up" 	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"black_prince tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/churchill"		}
		{link_sound "engine"			"vehicle/engine/churchill"		}
		{link_sound "engine_end"		"vehicle/engine/churchill_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/t34"	}
		{link_sound "exhaust"			"vehicle/engine/churchill_up" 	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"ss-d tank"
	{on spawn
		{add_view "flamer_fire" "flame1" "foresight9"}
		{add_view "flamer_fire" "flame2" "foresight10"}
		{add_view "flamer_fire" "flame3" "foresight13"}
		{add_view "flamer_fire" "flame4" "foresight12"}
		{add_view "flamer_fire" "flame5" "foresight11"}

		{add_view "flamer_fire_barrel" "fire1" "foresight9"}
		{add_view "flamer_fire_barrel" "fire2" "foresight10"}
		{add_view "flamer_fire_barrel" "fire3" "foresight13"}
		{add_view "flamer_fire_barrel" "fire4" "foresight12"}
		{add_view "flamer_fire_barrel" "fire5" "foresight11"}

		{view show	"fire1"}
		{view show	"fire2"}
		{view show	"fire3"}
		{view show	"fire4"}
		{view show	"fire5"}

		{view start	"fire1"}
		{view start	"fire2"}
		{view start	"fire3"}
		{view start	"fire4"}
		{view start	"fire5"}
	}
	{on break_armor
		{if name "pierce"
			{if rand 0.3
				{if volume "body"
					{call "explosion"}
				}
			}
			else name "blast"
			{if volume "body"
				; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines, review): a mine rolls for the flame fuel (robz_mine.inc). Was: explosion always, a sure loss, also under a track
				{if stuff "mine" ("robz_mine_fuel") else {call "explosion"}}
			}
		}
	}
	{on "_explosion"
		{spawn "fuel_die"}
		; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode): flame fuel burns, no blast. Was the blastwave below, for now commented out.
		;{blastwave c4 5 r0 4 r1 15}
		{fire radius 8 time 15 heating 10}
	}

	{on fire "flamer1"
		{view start	"flame1"}
		{kill_delay "fire1"}
		{delay 0.5 "fire1"
			{view pause	"flame1"}
		}
	}
	{on fire "flamer2"
		{view start	"flame2"}
		{kill_delay "fire2"}
		{delay 0.5 "fire2"
			{view pause	"flame2"}
		}
	}
	{on fire "flamer3"
		{view start	"flame3"}
		{kill_delay "fire3"}
		{delay 0.5 "fire3"
			{view pause	"flame3"}
		}
	}
	{on fire "flamer4"
		{view start	"flame4"}
		{kill_delay "fire4"}
		{delay 0.5 "fire4"
			{view pause	"flame4"}
		}
	}
	{on fire "flamer5"
		{view start	"flame5"}
		{kill_delay "fire5"}
		{delay 0.5 "fire5"
			{view pause	"flame5"}
		}
	}

}
{"churchill_crocodile tank"
	{on spawn
		{add_view "flamer_fire_tank" "flame1" "foresight4"}
		{add_view "flamer_fire_barrel" "fire1" "foresight4"}
		{view show	"fire1"}

		{view start	"fire1"}
	}
	{on operatable on
		{view start	"fire1"}
	}
	{on operatable off
		{view stop	"fire1"}
	}
	{on "_explosion"
		{spawn "fuel_die"}
		; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode): flame fuel burns, no blast. Was the blastwave below, for now commented out.
		;{blastwave c4 5 r0 4 r1 15}
		{fire radius 5 time 15 heating 10}
	}
	{on fire "flamer1"
		{view start	"flame1"}
		{kill_delay "fire1"}
		{delay 0.5 "fire1"
			{view pause	"flame1"}
		}
	}
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/churchill"		}
		{link_sound "engine"			"vehicle/engine/churchill"		}
		{link_sound "engine_end"		"vehicle/engine/churchill_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/churchill_turret"	}
		{link_sound "exhaust"			"vehicle/engine/churchill_up" 	}
		{link_sound "idle"			"vehicle/engine/cromwell_idle"	}
	}
	("burn_by_engine" args 0.3)
}
{"m4a3_zippo tank"
	{on spawn
		{add_view "flamer_fire_tank" "flame1" "foresight5"}
		{add_view "flamer_fire_barrel" "fire1" "foresight5"}
		{view show	"fire1"}

		{view start	"fire1"}
	}
	{on operatable on
		{view start	"fire1"}
	}
	{on operatable off
		{view stop	"fire1"}
	}
	{on "_explosion"
		{spawn "fuel_die"}
		; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode): flame fuel burns, no blast. Was the blastwave below, for now commented out.
		;{blastwave c4 5 r0 4 r1 15}
		{fire radius 5 time 15 heating 10}
	}
	{on fire "flamer1"
		{view start	"flame1"}
		{kill_delay "fire1"}
		{delay 0.5 "fire1"
			{view pause	"flame1"}
		}
	}
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc. Was: none
		{link_sound "move_end"		"vehicle/engine/m4a2_up"}	; 2026-12-24 godny merge: new sound slot move_end ([I] played when the vehicle stops; not in the engine source here)
		{link_sound "move"					"vehicle/tracks/m4"			}
		{link_sound "engine"				"vehicle/engine/m4"			}
		{link_sound "engine_end"			"vehicle/engine/m4_end"		}
		{link_sound "exhaust"				"vehicle/engine/m4a2_up"		}
		{link_sound "rotate_turret"     	"vehicle/turret/sherman"   	}
		{link_sound "idle"				"vehicle/engine/m4a2_idle"}
	}
	("burn_by_engine" args 0.3)
	;("smoke_launcher_usa_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_usa_turret")
}


;================	special
{"airborne_spawner"
	{on "add_movement_sound" overload
		; 2026-12-05 owner: "Clear up log errors". Was "vehicle/tracks/1" and "vehicle/engine/1" (no such sound, 24 log lines); now the plain tank defaults of tank/general_scripts_defines.inc.
		; 2026-12-05 owner: "We moved the airborne sound remember?". The paradrop loop (flying_sound) is the only sound of this drop: these five links go to the silent folder vehicle/silent (0.5 s of silence, volume 0, no movement signal). Was the plain tank sounds of the line above (trackclank, tank, tank_end, tank_up, tank), set this morning. Not removed: the tank block links move and idle again at spawn (general_scripts_defines.inc), play_sound takes the first link of a name, so these keep the tank sounds out.
		{link_sound "move"				"vehicle/silent"}
		{link_sound "engine"			"vehicle/silent"}
		{link_sound "engine_end"		"vehicle/silent"}
		{link_sound "exhaust"			"vehicle/silent"}
		{link_sound "idle"			"vehicle/silent"}
		; 2026-12-04 owner: "Okay do the paradrop sound fixes. Make sure it continues to loop. It should have the highest priority." Was "vehicle/paraflight" (effects group).
		{link_sound "flying_sound"		"environment/paradrop"}
	}
	{on spawn {physics_work 0}
		{damage_report "basis" "Drop in 5 secounds, place the dropzone!"}
		{delay 1{play_sound "flying_sound" 1}}
		{delay 5
			{crew_emit}
			{chassis_work 0}
			{spawn "smoke_red_norm" "flareF"}
			{spawn "smoke_red_norm" "flareM"}
			{spawn "smoke_red_norm" "flareR"}
			{delay 3{crew_emit}
				{delay 2{crew_emit}
					{spawn "smoke_red_norm" "flareF"}
					{spawn "smoke_red_norm" "flareM"}
					{spawn "smoke_red_norm" "flareR"}
					{delay 3{crew_emit}
						{delay 2{crew_emit}
							{spawn "smoke_red_norm" "flareF"}
							{spawn "smoke_red_norm" "flareM"}
							{spawn "smoke_red_norm" "flareR"}
							{delay 3{crew_emit}
								{spawn "smoke_red_norm" "flareF"}
								{spawn "smoke_red_norm" "flareM"}
								{spawn "smoke_red_norm" "flareR"}
								{delay 3
									{spawn "smoke_red_norm" "flareF"}
									{spawn "smoke_red_norm" "flareM"}
									{spawn "smoke_red_norm" "flareR"}
								}
								{delay 10
									{if not operatable
										{delete}
										else
										{call "airborne_reset"}
									}
								}
							}
						}
					}
				}
			}
		}
	}
	{on "airborne_reset"
		{damage_report "basis" "Drop fail detected, replace dropzone"}
		{chassis_work 1}
		{delay 5
			{crew_emit}
			{chassis_work 0}
			{spawn "smoke_red_norm" "flareF"}
			{spawn "smoke_red_norm" "flareM"}
			{spawn "smoke_red_norm" "flareR"}
			{delay 3{crew_emit}
				{delay 2{crew_emit}
					{spawn "smoke_red_norm" "flareF"}
					{spawn "smoke_red_norm" "flareM"}
					{spawn "smoke_red_norm" "flareR"}
					{delay 3{crew_emit}
						{delay 2{crew_emit}
							{spawn "smoke_red_norm" "flareF"}
							{spawn "smoke_red_norm" "flareM"}
							{spawn "smoke_red_norm" "flareR"}
							{delay 3{crew_emit}
								{spawn "smoke_red_norm" "flareF"}
								{spawn "smoke_red_norm" "flareM"}
								{spawn "smoke_red_norm" "flareR"}
								{delay 3
									{spawn "smoke_red_norm" "flareF"}
									{spawn "smoke_red_norm" "flareM"}
									{spawn "smoke_red_norm" "flareR"}
								}
								{delay 10
									{if not operatable
										{delete}
										else
										{call "airborne_reset"}
									}
								}
							}
						}
					}
				}
			}
		}
	}
	{on operatable off
		{delay 25
			{delete}
		}
	}
}
{"airborne_spawner_m1_57mm"
	{on "add_movement_sound" overload
		; 2026-12-05 owner: "Clear up log errors". Was "vehicle/tracks/1" and "vehicle/engine/1" (no such sound, 24 log lines); now the plain tank defaults of tank/general_scripts_defines.inc.
		; 2026-12-05 owner: "We moved the airborne sound remember?". The paradrop loop (flying_sound) is the only sound of this drop: these five links go to the silent folder vehicle/silent (0.5 s of silence, volume 0, no movement signal). Was the plain tank sounds of the line above (trackclank, tank, tank_end, tank_up, tank), set this morning. Not removed: the tank block links move and idle again at spawn (general_scripts_defines.inc), play_sound takes the first link of a name, so these keep the tank sounds out.
		{link_sound "move"				"vehicle/silent"}
		{link_sound "engine"			"vehicle/silent"}
		{link_sound "engine_end"		"vehicle/silent"}
		{link_sound "exhaust"			"vehicle/silent"}
		{link_sound "idle"			"vehicle/silent"}
		; 2026-12-04 owner: "Okay do the paradrop sound fixes. Make sure it continues to loop. It should have the highest priority." Was "vehicle/paraflight" (effects group).
		{link_sound "flying_sound"		"environment/paradrop"}
	}
	{on spawn {physics_work 0}
		{damage_report "basis" "Drop in 5 secounds, place the dropzone"}
		{delay 1{play_sound "flying_sound" 1}}
		{delay 5{crew_emit}{chassis_work 0}
			{delay 5 {crew_emit}
				{delay 5 {crew_emit}
					{delay 25
						{if not operatable
							{spawn "paradrop_m1_57mm"}
						}
						{delay 5
							{if not operatable
								{delete}
								else
								{call "airborne_reset"}
							}
						}
					}
				}
			}
		}
	}
	{on "airborne_reset"
		{damage_report "basis" "Drop fail detected, replace dropzone"}
		{chassis_work 1}
		{delay 5{crew_emit}{chassis_work 0}
			{delay 5 {crew_emit}
				{delay 5 {crew_emit}
					{delay 25
						{if not operatable
							{spawn "paradrop_m1_57mm"}
						}
						{delay 5
							{if not operatable
								{delete}
								else
								{call "airborne_reset"}
							}
						}
					}
				}
			}
		}
	}
;{on operatable off
;	{delay 25
;		{delete}
;	}
;}
}
{"airborne_spawner_m8_howitzer"
	{on "add_movement_sound" overload
		; 2026-12-05 owner: "Clear up log errors". Was "vehicle/tracks/1" and "vehicle/engine/1" (no such sound, 24 log lines); now the plain tank defaults of tank/general_scripts_defines.inc.
		; 2026-12-05 owner: "We moved the airborne sound remember?". The paradrop loop (flying_sound) is the only sound of this drop: these five links go to the silent folder vehicle/silent (0.5 s of silence, volume 0, no movement signal). Was the plain tank sounds of the line above (trackclank, tank, tank_end, tank_up, tank), set this morning. Not removed: the tank block links move and idle again at spawn (general_scripts_defines.inc), play_sound takes the first link of a name, so these keep the tank sounds out.
		{link_sound "move"				"vehicle/silent"}
		{link_sound "engine"			"vehicle/silent"}
		{link_sound "engine_end"		"vehicle/silent"}
		{link_sound "exhaust"			"vehicle/silent"}
		{link_sound "idle"			"vehicle/silent"}
		; 2026-12-04 owner: "Okay do the paradrop sound fixes. Make sure it continues to loop. It should have the highest priority." Was "vehicle/paraflight" (effects group).
		{link_sound "flying_sound"		"environment/paradrop"}
	}
	{on spawn {physics_work 0}
		{damage_report "basis" "Drop in 5 secounds, place the dropzone"}
		{delay 1{play_sound "flying_sound" 1}}
		{delay 5{crew_emit}{chassis_work 0}
			{delay 5 {crew_emit}
				{delay 5 {crew_emit}
					{delay 25
						{if not operatable
							{spawn "paradrop_m8_howitzer"}
						}
						{delay 5
							{if not operatable
								{delete}
								else
								{call "airborne_reset"}
							}
						}
					}
				}
			}
		}
	}
	{on "airborne_reset"
		{damage_report "basis" "Drop fail detected, replace dropzone"}
		{chassis_work 1}
		{delay 5{crew_emit}{chassis_work 0}
			{delay 5 {crew_emit}
				{delay 5 {crew_emit}
					{delay 25
						{if not operatable
							{spawn "paradrop_m8_howitzer"}
						}
						{delay 5
							{if not operatable
								{delete}
								else
								{call "airborne_reset"}
							}
						}
					}
				}
			}
		}
	}
;{on operatable off
;	{delay 25
;		{delete}
;	}
;}
}
; snowman: {on "add_movement_sound"} {on} {on "__explosion"} {on "explosion"}, calls "burn_by_engine"
;   e.g. ("snowman")
(define "snowman"
	{on "add_movement_sound" overload
		{link_sound "move"			"vehicle/engine/dodge_move_new"	}
		{link_sound "engine"			"vehicle/wheels/valami"	}
		{link_sound "engine_end"		"vehicle/engine/pz1_end"}
		{link_sound "exhaust"			"vehicle/engine/Dodge_end"}
	}
	{on pierce overload
		{if volume "body"
			{if rand 0.125
				{call "stat_break"}
				{call "__explosion"}
			}
		}
	}
	{on "__explosion"
		{spawn "tank_die" "basis"}
		{delete}
	}
	{on "explosion"
		{delete}
	}
	("burn_by_engine" args 0.3)
)

{"evil_snowman_1 tank"
	("snowman")
}
{"evil_snowman_2 tank"
	("snowman")
}
{"evil_snowman_3 tank"
	("snowman")
}
{"evil_snowman_4 tank"
	("snowman")
}

;----------------- Axis Minors ----------------------------


{"l335c tank"
	("t26_sound")
	("burn_by_engine" args 0.3)
}


{"l35lf tank"
	("t26_sound")
	{on spawn
		{add_view "flamer_fire_tank" "flame1" "foresight9"}
		{add_view "flamer_fire_barrel" "fire1" "foresight9"}
		{view show	"fire1"}

		{view start	"fire1"}

	}
	{on operatable on
		{view start	"fire1"}
	}
	{on operatable off
		{view stop	"fire1"}
	}
	{on "_explosion"
		{spawn "fuel_die"}
		; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode): flame fuel burns, no blast. Was the blastwave below, for now commented out.
		;{blastwave c4 5 r0 4 r1 15}
		{fire radius 5 time 15 heating 10}
	}
	{on "__explosion"
		{set "big_explosion" 0}
		{if explosive_amount 50
			{blastwave c4 30 r0 8 r1 16}
			{blastwave c4 3 r0 20 r1 30}
			{spawn "train_die_tank" "basis"}	; 2026-12-24 godny merge: effect of the godny set. Was: {spawn "train_die" "basis"}
			{set "big_explosion" 1}
		}
	}
	{on fire "flamer1"
		{view start	"flame1"}
		{kill_delay "fire1"}
		{delay 0.5 "fire1"
			{view pause	"flame1"}
		}
	}
	("burn_by_engine" args 0.3)
}

{"l335 tank"
	("t26_sound")
	("burn_by_engine" args 0.3)
}




{"p40 tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
}

{"m9053 tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
}

{"m149 tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)

}



{"ab43 tank"
	("m8_sound")
	("burn_by_engine" args 0.3)
}


{"m1139"
	("pz3_sound")
	("burn_by_engine" args 0.3)
}
{"m7518"
	("pz3_sound")
	("burn_by_engine" args 0.3)
}
{"np_sdkfz251_ita"
	("t70_sound")
}


{"fiat35"
	{on "add_movement_sound" overload
		{link_sound	"move"				"vehicle/wheels/blitz"	}
		{link_sound "engine"			"vehicle/engine/horch"	}
		{link_sound	"engine_end"		"vehicle/engine/blitz_end"	}
		{link_sound "exhaust"			"vehicle/engine/blitz_up"	}
		{link_sound "idle"			"vehicle/engine/truck_idle"   	}
	}
	("burn_by_engine" args 0.3)
}


{"fiat35_art"
	{on "add_movement_sound" overload
		{link_sound	"move"				"vehicle/wheels/blitz"	}
		{link_sound "engine"			"vehicle/engine/horch"	}
		{link_sound	"engine_end"		"vehicle/engine/blitz_end"	}
		{link_sound "exhaust"			"vehicle/engine/blitz_up"	}
		{link_sound "idle"			"vehicle/engine/truck_idle"   	}
	}
	("burn_by_engine" args 0.3)
}
{"ab41"
	("sdkfz_sound")
	("burn_by_engine" args 0.3)
}

{"m15_contraereo"
	("pz3_sound")
	("burn_by_engine" args 0.3)
}
{"fiat35_bomb"
	{on "add_movement_sound" overload
		{link_sound	"move"				"vehicle/wheels/blitz"	}
		{link_sound "engine"			"vehicle/engine/horch"	}
		{link_sound	"engine_end"		"vehicle/engine/blitz_end"	}
		{link_sound "exhaust"			"vehicle/engine/blitz_up"	}
		{link_sound "idle"			"vehicle/engine/truck_idle"   	}
	}
	("burn_by_engine" args 0.3)
}
{"fiataa35"
	{on "add_movement_sound" overload
		{link_sound	"move"				"vehicle/wheels/blitz"	}
		{link_sound "engine"			"vehicle/engine/horch"	}
		{link_sound	"engine_end"		"vehicle/engine/blitz_end"	}
		{link_sound "exhaust"			"vehicle/engine/blitz_up"	}
		{link_sound "idle"			"vehicle/engine/truck_idle"   	}
	}
	("burn_by_engine" args 0.3)
}


{"as421  car"
	("sdkfz_sound")
}
{"as422  car"
	("sdkfz_sound")
}
{"as423  car"
	("sdkfz_sound")
}

{"panhard_rom"
	("sdkfz_sound")
}

{"turan3 tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_turret")
}

{"turan3_vet tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_turret")
}

{"turan2 tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_turret")
}

{"turan1 tank"
	("pz4_sound")
	("burn_by_engine" args 0.3)
	;("smoke_launcher_ger_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_turret")
}

{"toldi2 tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/mk2"	}
		{link_sound "engine"			"vehicle/engine/pz2"		}
		{link_sound "engine_end"		"vehicle/engine/pz2_end"	}
		{link_sound "exhaust"			"vehicle/engine/pz2_up" 	}
		{link_sound "idle"			"vehicle/engine/pz2_idle"}
	}
	("burn_by_engine" args 0.3)

}
{"toldi1 tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/mk2"	}
		{link_sound "engine"			"vehicle/engine/pz2"		}
		{link_sound "engine_end"		"vehicle/engine/pz2_end"	}
		{link_sound "exhaust"			"vehicle/engine/pz2_up" 	}
		{link_sound "idle"			"vehicle/engine/pz2_idle"}
	}
	("burn_by_engine" args 0.3)

}

{"zrinyi1 tank"
	("pz4_sound")
	;("smoke_launcher_ger_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_turret")

	("burn_by_engine" args 0.3)
}


{"zrinyi2 tank"
	("pz4_sound")
	;("smoke_launcher_ger_turret")	; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed": launcher moved to robz_smoke_launchers.inc (job launchers). Was: ("smoke_launcher_ger_turret")

	("burn_by_engine" args 0.3)

}
{"tas_44m tank"
	("pz5g_sound")
	("burn_by_engine" args 0.3)
}
{"tas_44td tank"
	("pz5g_sound")
	("burn_by_engine" args 0.3)
}

{"csaba39m tank"
	("sdkfz_sound")
	("burn_by_engine" args 0.3)
}
{"csaba40m tank"
	("sdkfz_sound")
	("burn_by_engine" args 0.3)
}

{"csaba40m tank"
	("sdkfz_sound")
	("burn_by_engine" args 0.3)
}

{"nimrod tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/mk2"	}
		{link_sound "engine"			"vehicle/engine/pz3"		}
		{link_sound "engine_end"		"vehicle/engine/pz3_end"	}
		{link_sound "exhaust"			"vehicle/engine/pz3_up" 	}
		{link_sound "idle"			"vehicle/engine/pz3_idle"}
	}
	("burn_by_engine" args 0.3)

}





{"tacam_t60 tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/t-70"}
		{link_sound "engine"			"vehicle/engine/t26"		}
		{link_sound "engine_end"		"vehicle/engine/bt_end"	}
		{link_sound "exhaust"			"vehicle/engine/bt_up"	}
		{link_sound "idle"			"vehicle/engine/t26"		}
	}

	("burn_by_engine" args 0.2)
}

{"r2 tank"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/t-70"}
		{link_sound "engine"			"vehicle/engine/t26"		}
		{link_sound "engine_end"		"vehicle/engine/bt_end"	}
		{link_sound "exhaust"			"vehicle/engine/bt_up"	}
		{link_sound "idle"			"vehicle/engine/t26"		}
	}

	("burn_by_engine" args 0.2)
}

{"t34_3_fin tank"
	{on "add_movement_sound" overload
		{link_sound "move"			"vehicle/tracks/t34"	}
		{link_sound "rotate_turret" 	"vehicle/turret/t34"		}
		{link_sound "engine"			"vehicle/engine/t3485"		}
		{link_sound "engine_end"		"vehicle/engine/t3485_end"	}
		{link_sound "exhaust"			"vehicle/engine/t3485_up"	}	; 2026-12-25 owner: "Fix the missing ones as you see fit": the rev was the M3A1 half-track sound; now the rev of the T-34-85 engine set this block already uses. Was: "vehicle/engine/m3a1_up"
		{link_sound "idle"			"vehicle/engine/t34_idle"		}
	}
	("burn_by_engine" args 0.3)
}

{"3ro"

	{on "add_movement_sound" overload
		{link_sound	"move"				"vehicle/wheels/blitz"	}
		{link_sound "engine"			"vehicle/engine/horch"	}
		{link_sound	"engine_end"		"vehicle/engine/blitz_end"	}
		{link_sound "exhaust"			"vehicle/engine/blitz_up"	}
		{link_sound "idle"			"vehicle/engine/truck_idle"   	}
	}
	("burn_by_engine" args 0.3)

}


; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): block {"opened"} and the inside-burst rule. Was: none
(include "tank/safeties/safety_open_inside.inc")

(include "new/tank_sounds.inc")
(include "new/tank_sounds_year.inc")

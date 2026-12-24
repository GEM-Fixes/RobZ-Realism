{"explosion_throw_crew vehicle"
	; 2026-12-04 owner: "Drop the f". A stray letter F stood after "_explosion" on the next line; removed.
	{on "_explosion"
		{crew_throw_off up 4 1 dir 5 1 turn 0 180 forward 2 rnd_die 0.5}
	}
}

{"turret_rotator"
	{on spawn
		{set "rotate_turret" 0}
	}
	{on ik begin "turret"
		{kill_delay "rotate_turret"}
		{if not "rotate_turret"
			{play_sound "rotate_turret" 1}
			{set "rotate_turret" 1}
		}
	}
	{on ik end "turret"
		{delay 0.5 "rotate_turret"
			{stop_sound "rotate_turret"}
			{set "rotate_turret" 0}
		}
	}
}
; gun_mode_reloadtimer: {on {tags} {delay}} x2
;   gun_reload - {delay}, s
;   gun1_2_reload - {delay}, s
;   e.g. ("gun_mode_reloadtimer" gun_reload(90) gun1_2_reload(60))
; 2026-12-24 godny merge: rev_sounds (engine rev sounds of tank.inc): the rev plays at most once every 1.5 s and is not cut by a short stop.
;   The full godny mod (workshop 3449886519) does this with an own event {on "rev_up"}; a macro here, because the M16 has no event left (N-793).
;   e.g. ("play_exhaust")
(define "play_exhaust"
	{if tagged "rev_sounds"
		{if not tagged "rev_busy"
			{tags add "rev_busy"}
			{play_sound "exhaust"}
			{delay 1.5 "rev_wait"
				{tags remove "rev_busy"}
			}
		}
		else
		{play_sound "exhaust"}
	}
)
(define "gun_mode_reloadtimer"
	{on fire "gun"
		{tags add "gun_reloading"}
		{delay %gun_reload
			{tags remove "gun_reloading"}
		}
	}
	{on fire "gun1_2"
		{tags add "gun_reloading"}
		{delay %gun1_2_reload
			{tags remove "gun_reloading"}
		}
	}
)
; com_mode: {on "commander_hatch" {if}} {on {if}}
;   mgun - name of {weapon_work}
;   anm - name of {ani_wind}
;   e.g. ("com_mode" anm(pose_mgun_pz6) mgun(mgun))
(define "com_mode"
	{on "commander_hatch"
		{if tagged "com_mode"
			{if tagged "hatch_mode_up"
				{tags remove "hatch_mode_up"}
				{tags add "hatch_mode_down"}
				{damage_report "hatch" "component/hatch_mode_down"}
				{if not tagged "commander_down"
					{tags add "commander_down"}
					{ani_play "open" -1 resume}
					{with_linked_entity "gunner2" {ani_play "into_hatch_common"}}
					{weapon_work "%mgun" 0}
				}
				else tagged "hatch_mode_down"
				{tags remove "hatch_mode_down"}
				{damage_report "hatch" "component/hatch_mode_active"}
				{if tagged "commander_down"
					{tags remove "commander_down"}
					{ani_play "open" +1 resume}
					{with_linked_entity "gunner2" {ani_play "into_hatch_common" -1}}
					{delay 1.2
						{if not tagged "commander_down"
							{with_linked_entity "gunner2" {ani_wind "%anm" end}}
							{if tagged "robz_stun" else tagged "robz_wpn_off" else {weapon_work "%mgun" 1}}	; 2026-12-22 owner: "the roof machine gun bug": not during a crew stun, the stun end switches it on. Was: no stun test
						}
					}
				}
				else
				{tags add "hatch_mode_up"}
				{damage_report "hatch" "component/hatch_mode_up"}
				{if tagged "commander_down"
					{tags remove "commander_down"}
					{with_linked_entity "gunner2" {ani_play "into_hatch_common" -1}}
					{delay 1.2
						{if not tagged "commander_down"
							{with_linked_entity "gunner2" {ani_wind "%anm" end}}
							{if tagged "robz_stun" else tagged "robz_wpn_off" else {weapon_work "%mgun" 1}}	; 2026-12-22 owner: "the roof machine gun bug": not during a crew stun, the stun end switches it on. Was: no stun test
						}
					}
				}
			}
		}
	}
	{on bullet_hit
		{if tagged "com_mode"
			{if rand 0.8
				{if not tagged "hatch_mode_up"
					{if not tagged "hatch_mode_down"
						{if not tagged "commander_down"
							{tags add "commander_down"}
							{with_linked_entity "gunner2" {ani_play "into_hatch_common"}}
							{weapon_work "%mgun" 0}
							{delay 1{weapon_work "%mgun" 0}}
							{delay 10
								{if not tagged "hatch_mode_down"
									{if tagged "commander_down"
										{tags remove "commander_down"}
										{with_linked_entity "gunner2" {ani_play "into_hatch_common" -1}}
										{delay 1.2
											{if not tagged "commander_down"
												{if tagged "robz_stun" else tagged "robz_wpn_off" else {weapon_work "%mgun" 1}}	; 2026-12-22 owner: "the roof machine gun bug": not during a crew stun, the stun end switches it on. Was: no stun test
												{with_linked_entity "gunner2" {ani_wind "%anm" end}}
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
	}
)
; 2026-12-05 owner: "Build the auto smoke out based on plan."
;   (job autosmoke2, part 3) robz_asv: vehicle auto smoke for a vehicle with smoke launchers. Expanded inside each
;   launcher define below, so every launcher vehicle has it and a new one gets it with the define. Hit hooks in
;   robz_asv.inc (block "vehicle", the highest level). All custom events here are overload: a vehicle whose
;   launcher define is expanded at two levels (tank.inc and new/tank_sounds.inc) runs them once. All [T].
;   last - the tag the launcher sets when its last charge is gone (smoke6_launched, smoke10_launched, smoke12_launched)
;   Triggers ([E] = my estimate, owner may change):
;     pierce     any penetrating hit except rifle and MG bullets (stuff "bullet"); AT rifles count here only
;     bullet_hit a hit that did not go through, by a shell big enough for the class [E]:
;                light tank, armoured car, other: any shell 20 mm and up (stuff shell, 20mm, shell_minimum, size_*)
;                medium tank: 50 mm and up (bullet50, bullet57, size_small, size_medium, size_big, size_maximum)
;                heavy tank: 75 mm and up (size_small, size_medium, size_big, size_maximum; one 57 mm round is
;                size_small and counts too)
;                HEAT (rocketlauncher, cumulative, cumulative_small, cumulative_big, heat_shell): any class
;                never: bullet, ptr, ptr20, HE (fg; its blast decides), smoke (sm), wp
;     blast_hit  energy strictly above the point where the mod starts to break parts on that class:
;                armoured car, light tank, other: 3.6 (wear pool blast guard, safety_pool.inc)
;                medium tank: 5.135 (one sure step edge of the 50 mm class front rung, safety_rungs.inc)
;                heavy tank: 12.4 (one sure step edge of the 90 mm class front rung, safety_rungs.inc)
;   Gates (robz_asv_go, again at the launch): ON (no robz_asv_off), no 20 s cooldown [E] (robz_asv_cd), charges left
;   (not %last), launcher not reloading (smoke_reloading), not tagged destroyed, operatable, not inactive, not linked
;   (the manual button needs the same: able_vehicle = not inactive, operatable, not boarded, eActions.cpp:2814-2822).
; 2026-12-06 owner: "the auto smoke needs to delay in its response of at least 5 seconds" "needs to be stopped if the tank bails or the hull becomes destroyed or damaged"; corrected the same day: "The smoke countdown does not start until the stun or knockdown ends"
;   (job autosmoke) Launch at the end of a 5.0-5.4 s countdown (was 0.5 s after the hit, spread 0.2 [E]) through the
;   normal {on "smoke_launcher"}: a charge is spent. The countdown starts at the hit, or, if the crew is stunned (tag
;   robz_stun, set by define crew_shock for its length), when the stun ends; a new stun in the countdown stops it and
;   it starts again from that stun end (robz_asv_stun, robz_asv_tick every 0.5 s while held, tag robz_asv_held).
;   Start gates also: crew not bailing (able "select"; every bail and knock-out script sets select 0) and hull whole
;   (work "body": every part tagged body undamaged). At the launch the gates are read again; a bail, a knock-out, a
;   broken hull, OFF or the last charge gone drops it (robz_asv_cancel); robz_asv_watch (every hit hook, define
;   crew_bail) drops it at once. After 40 s [E] pending it is dropped (alert robz_asv_wait_cap).
;   Tags: robz_asv_wait (launch pending), robz_asv_held (countdown held by a stun). The 20 s cooldown now runs from
;   the launch (was from the hit).
;   e.g. ("robz_asv" last(smoke12_launched))
(define "robz_asv"
	{on "robz_auto_smoke_vehicle" overload	; the ON/OFF button (interface/action/auto_smoke_vehicle.set)
		{tags add "robz_asv_has"}
		; 2026-12-06 owner (launcherfix round 3): "Auto deploy smoke should be off by default": a player vehicle (user_control) is OFF until the
		;   button sets tag robz_asv_on; the first press turns it ON and says so. AI and bot vehicles keep the old rule
		;   (no robz_asv_off = ON). Was: every vehicle ON by default, the first press turned it OFF.
		{if user_control
			{if tagged "robz_asv_on"
				{tags remove "robz_asv_on"}
				{tags add "robz_asv_off"}
				{damage_report "smoke_launcher" "component/robz_asv_off"}
				else
				{tags add "robz_asv_on"}
				{tags remove "robz_asv_off"}
				{damage_report "smoke_launcher" "component/robz_asv_on"}
			}
			else tagged "robz_asv_off"
			{tags remove "robz_asv_off"}
			{damage_report "smoke_launcher" "component/robz_asv_on"}	; 2026-12-05 owner: "Are all the actions have proper descriptions now?" "And are localized": text moved to localization dlg_ingame/mod/component.inc, was the plain text Auto smoke ON
			else
			{tags add "robz_asv_off"}
			{damage_report "smoke_launcher" "component/robz_asv_off"}	; 2026-12-05 owner: "Are all the actions have proper descriptions now?" "And are localized": text moved to localization dlg_ingame/mod/component.inc, was the plain text Auto smoke OFF
		}
	}
	{on "robz_asv_bullet" overload
		{if stuff "bullet"
			else stuff "ptr"
			else stuff "ptr20"
			else stuff "fg"
			else stuff "sm"
			else stuff "wp"
			else stuff "rocketlauncher"	{call "robz_asv_go"}
			else stuff "cumulative"	{call "robz_asv_go"}
			else stuff "cumulative_small"	{call "robz_asv_go"}
			else stuff "cumulative_big"	{call "robz_asv_go"}
			else stuff "heat_shell"	{call "robz_asv_go"}
			else stuff "shell"	{call "robz_asv_size"}
			else stuff "20mm"	{call "robz_asv_size"}
			else stuff "shell_minimum"	{call "robz_asv_size"}
			else stuff "size_minimum"	{call "robz_asv_size"}
			else stuff "size_small"	{call "robz_asv_size"}
			else stuff "size_medium"	{call "robz_asv_size"}
			else stuff "size_big"	{call "robz_asv_size"}
			else stuff "size_maximum"	{call "robz_asv_size"}
		}
	}
	{on "robz_asv_size" overload	; a shell that did not go through: big enough for the class?
		{if "heavy_tank"
			{if stuff "size_small" {call "robz_asv_go"}
				else stuff "size_medium" {call "robz_asv_go"}
				else stuff "size_big" {call "robz_asv_go"}
				else stuff "size_maximum" {call "robz_asv_go"}
			}
			else "medium_tank"
			{if stuff "bullet50" {call "robz_asv_go"}
				else stuff "bullet57" {call "robz_asv_go"}
				else stuff "size_small" {call "robz_asv_go"}
				else stuff "size_medium" {call "robz_asv_go"}
				else stuff "size_big" {call "robz_asv_go"}
				else stuff "size_maximum" {call "robz_asv_go"}
			}
			else "light_tank"
			{call "robz_asv_go"}
			else tagged "armored_car"
			{call "robz_asv_go"}
			else
			{call "robz_asv_go"}
			{con "ROBZ-ALERT robz_asv_class_unknown: a launcher vehicle with no class (light_tank, medium_tank, heavy_tank var, armored_car tag) took a shell hit, treated as light, in vehicle.inc define robz_asv"}	; ALERT robz_asv_class_unknown (notes/robz-script-alerts.md): free, final else
		}
	}
	{on "robz_asv_pierce" overload
		{if not stuff "bullet" {call "robz_asv_go"}}
	}
	{on "robz_asv_blast" overload
		{if "heavy_tank"
			{if min_energy 12.4 {call "robz_asv_go"}}
			else "medium_tank"
			{if min_energy 5.135 {call "robz_asv_go"}}
			else
			{if min_energy 3.6 {call "robz_asv_go"}}
		}
	}
	{on "robz_asv_go" overload
		; 2026-12-06 owner (launcherfix round 3): "Auto deploy smoke should be off by default": a player vehicle is ON only with tag robz_asv_on
		;   (set by its button); robz_asv_off is set here to match, so the wait and launch gates below read it. AI and bot
		;   vehicles are not touched (ON unless robz_asv_off). Was: no such line, every vehicle ON by default.
		; ALERT robz_asv_on_off_both: a vehicle carries robz_asv_on and robz_asv_off at once (only the button sets them,
		;   always one of the two); the player state robz_asv_on wins for a player vehicle.
		{if tagged "robz_asv_on" {if tagged "robz_asv_off" {con "ROBZ-ALERT robz_asv_on_off_both: a vehicle had both robz_asv_on and robz_asv_off, robz_asv_on wins for a player vehicle, in vehicle.inc define robz_asv robz_asv_go"}}}
		{if user_control {if tagged "robz_asv_on" {tags remove "robz_asv_off"} else {tags add "robz_asv_off"}}}
		{if not tagged "robz_asv_off"
			{if not tagged "robz_asv_cd"
				{if not tagged "%last"
					{if not tagged "smoke_reloading"
						{if not tagged "destroyed"
							{if operatable
								{if not inactive
									{if not linked
										{if able "select"	; 2026-12-06 owner: "needs to be stopped if the tank bails or the hull becomes destroyed or damaged" (job autosmoke): no start while the crew bails (every bail and knock-out script sets able select 0). Was: no such gate
											{if work "body"	; 2026-12-06 owner: "needs to be stopped if the tank bails or the hull becomes destroyed or damaged" (job autosmoke): no start while a hull part (tag body) is broken or destroyed. Was: no such gate
												{tags add "robz_asv_cd"}	; 2026-12-06 owner: "the auto smoke needs to delay in its response of at least 5 seconds" (job autosmoke): held through the wait, the 20 s run starts at the launch (robz_asv_fire). Was: {delay 20 "robz_asv_cd_timer"} here, 20 s from the hit
												{tags add "robz_asv_wait"}	; 2026-12-06 owner: "the auto smoke needs to delay in its response of at least 5 seconds" (job autosmoke): a launch is pending. Was: none
												{delay 40 "robz_asv_wait_cap"	; 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends" (job autosmoke): the whole wait ends at 40 s [E] (longest stun 15 s + 5 s countdown, twice). Was: none
													{if tagged "robz_asv_wait"
														{con "ROBZ-ALERT robz_asv_wait_cap: an auto smoke launch still pending 40 s after the hit (stuns one after another, or tag robz_stun or smoke_reloading never cleared), launch dropped, in vehicle.inc define robz_asv"}	; ALERT robz_asv_wait_cap (notes/robz-script-alerts.md): one timer per launch
														{call "robz_asv_cancel"}
													}
												}
												{if tagged "robz_stun" {tags add "robz_asv_held"} {delay_effect 0.5 "robz_asv_tick"}	; 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends" (job autosmoke): stunned at the hit, the countdown starts when the stun ends
													else {delay_effect 5.2 0.2 "robz_asv_fire"}	; 2026-12-06 owner: "the auto smoke needs to delay in its response of at least 5 seconds" (job autosmoke): countdown 5.0 to 5.4 s. Was: {delay_effect 0.5 0.2 "robz_asv_fire"} (0.3 to 0.7 s after the hit)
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
		}
	}
	{on "robz_asv_stun" overload	; 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends" (job autosmoke): called by define crew_shock (general_scripts_defines.inc) at each stun start; a running countdown stops and starts again from the end of the stun. Was: none
		{if tagged "robz_asv_wait"
			{kill_delay "robz_asv_fire"}
			{if not tagged "robz_asv_held" {tags add "robz_asv_held"} {delay_effect 0.5 "robz_asv_tick"}}
		}
	}
	{on "robz_asv_tick" overload	; 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends" (job autosmoke): every 0.5 s while the countdown is held by a stun; at the stun end the 5 s countdown starts. Was: none
		{if tagged "robz_asv_wait"
			{if tagged "robz_asv_off" {call "robz_asv_cancel"}
				else tagged "destroyed" {call "robz_asv_cancel"}
				else not operatable {call "robz_asv_cancel"}
				else not able "select" {call "robz_asv_cancel"}
				else not work "body" {call "robz_asv_cancel"}
				else tagged "robz_stun" {delay_effect 0.5 "robz_asv_tick"}
				else
				{tags remove "robz_asv_held"}
				{delay_effect 5.2 0.2 "robz_asv_fire"}	; the 5.0 to 5.4 s countdown from the stun end
			}
		}
	}
	{on "robz_asv_fire" overload	; the launch at the end of the countdown: the gates again (crew may have bailed, hull may be hit). 2026-12-06 owner: "the auto smoke needs to delay in its response of at least 5 seconds" "The smoke countdown does not start until the stun or knockdown ends" "needs to be stopped if the tank bails or the hull becomes destroyed or damaged" (job autosmoke). Was: launch 0.5 s after the hit, gates off, %last, destroyed, operatable, inactive, no stun wait
		{if not tagged "robz_asv_cd" {con "ROBZ-ALERT robz_asv_fire_no_cooldown: robz_asv_fire ran without the cooldown tag robz_asv_cd (called from somewhere else, or the 20 s ran out first), in vehicle.inc define robz_asv"}}	; ALERT robz_asv_fire_no_cooldown (notes/robz-script-alerts.md): one test per launch
		{if tagged "robz_asv_off" {call "robz_asv_cancel"}	; auto smoke switched OFF in the wait
			else tagged "%last" {call "robz_asv_cancel"}	; last charge used by hand in the wait
			else tagged "destroyed" {call "robz_asv_cancel"}	; knocked out
			else not operatable {call "robz_asv_cancel"}	; crew gone (bailed or evacuated)
			else inactive {call "robz_asv_cancel"}
			else not able "select" {call "robz_asv_cancel"}	; 2026-12-06 owner: "needs to be stopped if the tank bails or the hull becomes destroyed or damaged": crew bailing. Was: no such gate
			else not work "body" {call "robz_asv_cancel"}	; 2026-12-06 owner: "needs to be stopped if the tank bails or the hull becomes destroyed or damaged": hull broken or destroyed. Was: no such gate
			else tagged "robz_stun" {call "robz_asv_stun"}	; 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends": stunned at the last moment, hold and count again from the stun end. Was: no stun test
			else tagged "smoke_reloading" {delay_effect 0.5 "robz_asv_fire"}	; launcher reloading after a hand launch in the wait, look again in 0.5 s. Was: launched anyway (the launcher refused it)
			else
			{tags remove "robz_asv_wait"}
			{tags remove "robz_asv_held"}
			{kill_delay "robz_asv_wait_cap"}
			{delay 20 "robz_asv_cd_timer"	; the 20 s cooldown [E], now from the launch. Was: from the hit (robz_asv_go)
				{tags remove "robz_asv_cd"}
			}
			{damage_report "body" "component/robz_asv_fired"}	; 2026-12-05 owner: "Are all the actions have proper descriptions now?" "And are localized": text moved to localization dlg_ingame/mod/component.inc, was the plain text Auto smoke
			{call "smoke_launcher"}
		}
	}
	{on "robz_asv_watch" overload	; 2026-12-06 owner: "needs to be stopped if the tank bails or the hull becomes destroyed or damaged" (job autosmoke): called by every hit hook (robz_asv.inc) and by define crew_bail; a pending launch is dropped at once. Was: none
		{if tagged "robz_asv_wait"
			{if tagged "destroyed" {call "robz_asv_cancel"}
				else not operatable {call "robz_asv_cancel"}
				else not able "select" {call "robz_asv_cancel"}
				else not work "body" {call "robz_asv_cancel"}
			}
		}
	}
	{on "robz_asv_cancel" overload	; 2026-12-06 owner: "needs to be stopped if the tank bails or the hull becomes destroyed or damaged" (job autosmoke): drop the pending launch, free the cooldown (no smoke went out). Was: none
		{kill_delay "robz_asv_fire"}
		{kill_delay "robz_asv_tick"}
		{kill_delay "robz_asv_wait_cap"}
		{tags remove "robz_asv_wait"}
		{tags remove "robz_asv_held"}
		{tags remove "robz_asv_cd"}
	}
)
; smoke_launcher_3_sides: {on "smoke_launcher" {damage_report} {if}}
;   e.g. ("smoke_launcher_3_sides")
; RETIRED 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed" (job launchers): no caller left; every vehicle now gets its launcher from robz_smoke_launchers.inc (this define is replaced there by the patterns on the RobZ launcher scale). Kept for other mods that call it
(define "smoke_launcher_3_sides"
	{on "smoke_launcher"
		;{spawn "smoke_launch_right1" "smoke_launcher_right" x}
		;{delay 0.2
		;	{spawn "smoke_launch_left1" "smoke_launcher_left" x}
		;	{delay 0.2
		;		{spawn "smoke_launch_right2" "smoke_launcher_right" x}
		;		{delay 0.2
		;			{spawn "smoke_launch_left2" "smoke_launcher_left" x}
		;			{delay 0.2
		;				{spawn "smoke_launch_right3" "smoke_launcher_right" x}
		;				{delay 0.2
		;					{spawn "smoke_launch_left3" "smoke_launcher_left" x}
		;				}
		;			}
		;		}
		;	}
		;}
		{damage_report "smoke_launcher" "Smoke launched"}
		{if tagged "smoke6_launched"
			{damage_report "smoke_launcher" "Smoke grenades empty"}
			else tagged "smoke5_launched"
			{tags add "smoke6_launched"}
			{tags remove "smoke5_launched"}
			{spawn "smoke_launch_left3" "smoke_launcher_left" x}
			else tagged "smoke4_launched"
			{tags add "smoke5_launched"}
			{tags remove "smoke4_launched"}
			{spawn "smoke_launch_right3" "smoke_launcher_right" x}
			else tagged "smoke3_launched"
			{tags add "smoke4_launched"}
			{tags remove "smoke3_launched"}
			{spawn "smoke_launch_left2" "smoke_launcher_left" x}
			else tagged "smoke2_launched"
			{tags add "smoke3_launched"}
			{tags remove "smoke2_launched"}
			{spawn "smoke_launch_right2" "smoke_launcher_right" x}
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{spawn "smoke_launch_left1" "smoke_launcher_left" x}
			else
			{tags add "smoke1_launched"}
			{spawn "smoke_launch_right1" "smoke_launcher_right" x}
		}
	}
	("robz_asv" last(smoke6_launched))	; 2026-12-05 owner: "Build the auto smoke out based on plan." (autosmoke2): vehicle auto smoke for this launcher. Was: none
)
; smoke_launch_center: {if {spawn}}
;   e.g. ("smoke_launch_center")
(define "smoke_launch_center"
	{if rand 0.33
		{spawn "smoke_launch_ger_turret" "turret" x}
		else rand 0.33
		{spawn "smoke_launch_ger_turret1" "turret" x}
		else
		{spawn "smoke_launch_ger_turret2" "turret" x}
	}
)
; smoke_launch_center_hull: {if {spawn}}
;   e.g. ("smoke_launch_center_hull")
(define "smoke_launch_center_hull"
	{if rand 0.33
		{spawn "smoke_launch_ger_hull" "body" x}
		else rand 0.33
		{spawn "smoke_launch_ger_hull1" "body" x}
		else
		{spawn "smoke_launch_ger_hull2" "body" x}
	}
)
; smoke_launcher_ger_turret: {on "smoke_launcher" {if}}
;   e.g. ("smoke_launcher_ger_turret")
; RETIRED 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed" (job launchers): no caller left; every vehicle now gets its launcher from robz_smoke_launchers.inc (this define is replaced there by the patterns on the RobZ launcher scale). Kept for other mods that call it
(define "smoke_launcher_ger_turret"
	{on "smoke_launcher"
		{if tagged "smoke_reloading"
			{damage_report "smoke_launcher" "Smoke reloading..."}
			else
			{damage_report "smoke_launcher" "Smoke launched"}
			{if not tagged "smoke10_launched"
				("smoke_launch_center")
				{tags add "smoke_reloading"}
				{delay 3.5
					{tags remove "smoke_reloading"}
				}
			}
			{if tagged "smoke10_launched"
				{damage_report "smoke_launcher" "Smoke grenades empty"}
				else tagged "smoke9_launched"
				{tags add "smoke10_launched"}
				{tags remove "smoke9_launched"}
				else tagged "smoke8_launched"
				{tags add "smoke9_launched"}
				{tags remove "smoke8_launched"}
				else tagged "smoke7_launched"
				{tags add "smoke8_launched"}
				{tags remove "smoke7_launched"}
				else tagged "smoke6_launched"
				{tags add "smoke7_launched"}
				{tags remove "smoke6_launched"}
				else tagged "smoke5_launched"
				{tags add "smoke6_launched"}
				{tags remove "smoke5_launched"}
				else tagged "smoke4_launched"
				{tags add "smoke5_launched"}
				{tags remove "smoke4_launched"}
				else tagged "smoke3_launched"
				{tags add "smoke4_launched"}
				{tags remove "smoke3_launched"}
				else tagged "smoke2_launched"
				{tags add "smoke3_launched"}
				{tags remove "smoke2_launched"}
				else tagged "smoke1_launched"
				{tags add "smoke2_launched"}
				{tags remove "smoke1_launched"}
				else
				{tags add "smoke1_launched"}
			}
		}
	}
	("robz_asv" last(smoke10_launched))	; 2026-12-05 owner: "Build the auto smoke out based on plan." (autosmoke2): vehicle auto smoke for this launcher. Was: none
)
; smoke_launcher_ger_hull: {on "smoke_launcher" {if}}
;   e.g. ("smoke_launcher_ger_hull")
; RETIRED 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed" (job launchers): no caller left; every vehicle now gets its launcher from robz_smoke_launchers.inc (this define is replaced there by the patterns on the RobZ launcher scale). Kept for other mods that call it
(define "smoke_launcher_ger_hull"
	{on "smoke_launcher"
		{if tagged "smoke_reloading"
			{damage_report "smoke_launcher" "Smoke reloading..."}
			else
			{damage_report "smoke_launcher" "Smoke launched"}
			{if not tagged "smoke10_launched"
				("smoke_launch_center_hull")
				{tags add "smoke_reloading"}
				{delay 3.5
					{tags remove "smoke_reloading"}
				}
			}
			{if tagged "smoke10_launched"
				{damage_report "smoke_launcher" "Smoke grenades empty"}
				else tagged "smoke9_launched"
				{tags add "smoke10_launched"}
				{tags remove "smoke9_launched"}
				else tagged "smoke8_launched"
				{tags add "smoke9_launched"}
				{tags remove "smoke8_launched"}
				else tagged "smoke7_launched"
				{tags add "smoke8_launched"}
				{tags remove "smoke7_launched"}
				else tagged "smoke6_launched"
				{tags add "smoke7_launched"}
				{tags remove "smoke6_launched"}
				else tagged "smoke5_launched"
				{tags add "smoke6_launched"}
				{tags remove "smoke5_launched"}
				else tagged "smoke4_launched"
				{tags add "smoke5_launched"}
				{tags remove "smoke4_launched"}
				else tagged "smoke3_launched"
				{tags add "smoke4_launched"}
				{tags remove "smoke3_launched"}
				else tagged "smoke2_launched"
				{tags add "smoke3_launched"}
				{tags remove "smoke2_launched"}
				else tagged "smoke1_launched"
				{tags add "smoke2_launched"}
				{tags remove "smoke1_launched"}
				else
				{tags add "smoke1_launched"}
			}
		}
	}
	("robz_asv" last(smoke10_launched))	; 2026-12-05 owner: "Build the auto smoke out based on plan." (autosmoke2): vehicle auto smoke for this launcher. Was: none
)
; smoke_launcher_usa_turret: {on "smoke_launcher" {if}}
;   e.g. ("smoke_launcher_usa_turret")
; RETIRED 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed" (job launchers): no caller left; every vehicle now gets its launcher from robz_smoke_launchers.inc (this define is replaced there by the patterns on the RobZ launcher scale). Kept for other mods that call it
(define "smoke_launcher_usa_turret"
	{on "smoke_launcher"
		{if tagged "smoke_reloading"
			{damage_report "smoke_launcher" "Smoke reloading..."}
			else
			{damage_report "smoke_launcher" "Smoke launched"}
			{if not tagged "smoke12_launched"
				{spawn "smoke_launch_usa_turret" "turret" x}
				{tags add "smoke_reloading"}
				{delay 3
					{tags remove "smoke_reloading"}
				}
			}
			{if tagged "smoke12_launched"
				{damage_report "smoke_launcher" "Smoke grenades empty"}
				else tagged "smoke11_launched"
				{tags add "smoke12_launched"}
				{tags remove "smoke11_launched"}
				else tagged "smoke10_launched"
				{tags add "smoke11_launched"}
				{tags remove "smoke10_launched"}
				else tagged "smoke9_launched"
				{tags add "smoke10_launched"}
				{tags remove "smoke9_launched"}
				else tagged "smoke8_launched"
				{tags add "smoke9_launched"}
				{tags remove "smoke8_launched"}
				else tagged "smoke7_launched"
				{tags add "smoke8_launched"}
				{tags remove "smoke7_launched"}
				else tagged "smoke6_launched"
				{tags add "smoke7_launched"}
				{tags remove "smoke6_launched"}
				else tagged "smoke5_launched"
				{tags add "smoke6_launched"}
				{tags remove "smoke5_launched"}
				else tagged "smoke4_launched"
				{tags add "smoke5_launched"}
				{tags remove "smoke4_launched"}
				else tagged "smoke3_launched"
				{tags add "smoke4_launched"}
				{tags remove "smoke3_launched"}
				else tagged "smoke2_launched"
				{tags add "smoke3_launched"}
				{tags remove "smoke2_launched"}
				else tagged "smoke1_launched"
				{tags add "smoke2_launched"}
				{tags remove "smoke1_launched"}
				else
				{tags add "smoke1_launched"}
			}
		}
	}
	("robz_asv" last(smoke12_launched))	; 2026-12-05 owner: "Build the auto smoke out based on plan." (autosmoke2): vehicle auto smoke for this launcher. Was: none
)
{"vehicle"
	{inflammation_time 20}
	{on spawn
		; 2026-12-04 owner: "Make the vehicle crash more realistic and universal": a new vehicle is spared
		;   crash damage for 10 s (tag robz_crash_grace, read by robz_crash.inc), so the units of one group that
		;   spawn touching and start together come out unharmed. Was: none.
		{tags add "robz_crash_grace"}
		{delay 10 {tags remove "robz_crash_grace"}}
		{add_view	"stop_signal"	"stop_signal"	"FXstop1"}
		{add_view	"stop_signal"	"stop_signal"	"FXstop2"}

		{add_view 	"light_plafond_dim"		"redlight"			"FXlight1"}
		{add_view 	"light_plafond_dim"		"redlight"			"FXlight2"}

		{add_view 	"headlight"		"light"			"headlightL"}
		{add_view 	"headlight"		"light"			"headlightR"}
		{add_view 	"light_vehicle"	"light"			"fxlight"}

		{if tagged "diesel_exhaust"
			{add_view	"exhaust_dark_big_startup_diesel"	"exhaust_start"	"FXsmoke1"}
			{add_view	"exhaust_dark_big_startup_diesel"	"exhaust_start"	"FXsmoke2"}
			else
			{add_view	"exhaust_dark_big_startup"	"exhaust_start"	"FXsmoke1"}
			{add_view	"exhaust_dark_big_startup"	"exhaust_start"	"FXsmoke2"}
		}

		{view hide "stop_signal"}
		{view hide "light"}
		{view hide "highlight"}

		{call "init_gun"}
		{call "add_movement_sound"}
		; 2026-12-22 owner: "The engine off bug": the engine runs on spawn and after loading a save. Was: none
		; 2026-12-24 owner: "Check and fix" (N-925): engine_on is set here, before update_moveable; it was still 0 there, so a tank saved with its
		;   engine off did not drive after the load. Was: {tags remove "robz_engine_off"} only
		{if tagged "robz_engine_off" {tags remove "robz_engine_off"}{set "engine_on" 1}}
		{call "update_moveable"}
		{call "update_lights"}
		{set "burn_fire" 0}
		{set "engine_on" 1}
		{delay 0.1
			(mod "mp"
				{if operatable
					{play_sound "idle" 1}
					{view start "exhaust2"}
					{set "engine_running" 1}
				}
			)
		}
	}
	{on "init_gun"
		{add_view	"flash_gun_big"		"flashbarrel3"	"Foresight3"}
		{add_view	"flash_gun_big"		"flashbarrel4"	"Foresight4"}
		{add_view	"flash_gun_big"		"flashbarrel5"	"Foresight5"}
		{add_view	"flash_gun_big"		"flashbarrel6"	"Foresight6"}
	}

	{on "stop_on"
		{ani_stop "start"}
		{ani_play "stop"}
		{view show "stop_signal"}
		{view start "stop_signal"}
		{delay 1
			{view hide "stop_signal"}
		}
	}
	{on "exhaust_on"
		;{play_sound "exhaust"}
		{view start "exhaust"}
	}
	{on "exhaust_off"
		{if not tagged "rev_sounds"	; 2026-12-24 godny merge: rev_sounds (engine rev sounds of tank.inc). Was: always stopped
			{stop_sound "exhaust"}
		}
		{view pause "exhaust"}
		{view start "exhaust2"}
	}

	{on turn on
		{call "stop_on"}
		("play_exhaust")	; 2026-12-24 godny merge: rev_sounds (engine rev sounds of tank.inc). Was: {play_sound "exhaust"}
		{call "exhaust_on"}
	}
	{on turn off
		{call "exhaust_off"}
	}
	{on "burst_mode"
	}
	{on "smoke_launcher"
		{damage_report "smoke_launcher" "No smoke launcher"}
	}
	{on "gun_mode"
		{if tagged "gun_mode_unit"
			{if work "gun"
				{if not tagged "gun_reloading"
					{weapon_work "gun" 0}
					{weapon_work "gun1_2" 0}
					{if "gun_mode"
						{damage_report "gun_mode" "Gun changing to direct-fire mode.."}
						{set "gun_mode" 0}
						else
						{damage_report "gun_mode" "Gun changing to indirect-fire mode.."}
						{set "gun_mode" 1}
					}
					{if not tagged "gun_changing"
						{tags add "gun_changing"}
						{damage_report "gun_changing" "5 secounds, weapon disabled"}
						{delay 5
							{tags remove "gun_changing"}
							{if work "gun"
								{if "gun_mode"
									{damage_report "gun_mode" "Gun changed to indirect-fire mode"}
									{weapon_work "gun" 0}
									{weapon_work "gun1_2" 1}
									else
									{damage_report "gun_mode" "Gun changed to direct-fire mode"}
									{weapon_work "gun" 1}
									{weapon_work "gun1_2" 0}
								}
							}
						}
					}
					else
					{damage_report "gun_mode" "Can't change while reloading"}
				}
				else
				{damage_report "gun_mode" "Main gun is broken"}
			}
			else
			{damage_report "gun_mode" "Direct/Indirect not available for this unit"}
		}
		{if tagged "gun_mode_unit_art"
			{if work "gun"
				{if not tagged "gun_reloading"
					{weapon_work "gun" 0}
					{weapon_work "gun1_2" 0}
					{if "gun_mode"
						{damage_report "gun_mode" "Gun changing to indirect-fire mode.."}
						{set "gun_mode" 0}
						else
						{damage_report "gun_mode" "Gun changing to direct-fire mode.."}
						{set "gun_mode" 1}
					}
					{if not tagged "gun_changing"
						{tags add "gun_changing"}
						{damage_report "gun_changing" "5 secounds, weapon disabled"}
						{delay 5
							{tags remove "gun_changing"}
							{if work "gun"
								{if "gun_mode"
									{damage_report "gun_mode" "Gun changed to direct-fire mode"}
									{weapon_work "gun" 0}
									{weapon_work "gun1_2" 1}
									else
									{damage_report "gun_mode" "Gun changed to indirect-fire mode"}
									{weapon_work "gun" 1}
									{weapon_work "gun1_2" 0}
								}
							}
						}
					}
					else
					{damage_report "gun_mode" "Can't change while reloading"}
				}
				else
				{damage_report "gun_mode" "Main gun is broken"}
			}
			else not tagged "gun_mode_unit"
			{damage_report "gun_mode" "Direct/Indirect not available for this unit"}
		}
	}
	{on "enginetoggle"
		{if "transmission_destroyed"
			{damage_report "internal" "<c(FF1F00)>Transmission is destroyed<c(FFFFFF)>"}
			else not work "transmission"
			{damage_report "internal" "Transmission is broken"}
		}
		;{if stuff_filled "fuel" 0
		;	{call "explosion"}
		;}
		{if work "engine"
			{if work "hull"
				{if work "transmission"
					{if "engine_on"
						;{if not stuff_filled "fuel" 0
						{set "engine_on" 0}
						; 2026-12-22 owner: "The engine off bug": wheeled vehicles and half-tracks read this tag (car.inc check_work_mover); a tag and not the
						;   flag, so that spawn can tell it apart (2026-12-24: spawn sets engine_on by it, before update_moveable). Not on guns (no engine part). Was: none
						{if work "engine" 1 {tags add "robz_engine_off"}}
						{stop_sound "idle"}
						{stop_sound "move"}
						{view pause "exhaust2"}
						; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-16): the
						;   start puff ends with the engine as well. Was: no line
						{view pause "exhaust_start"}
						{play_sound "engine_end"}
						{chassis_work 0}
						;}
						else
						{set "engine_on" 1}
						{tags remove "robz_engine_off"}	; 2026-12-22 owner: "The engine off bug". Was: none
						{delay 1.5
							{if work "engine"
								{if work "hull"
									{if work "transmission"
										{play_sound "engine_end"}
										{view start "exhaust_start"}
										{delay 0.5
											{view pause "exhaust_start"}
										}
										{if not stuff_filled "fuel" 0
											{delay 1.5
												{if work "engine"
													{if "engine_on"
														{if work "transmission"
															{stop_sound "engine_end"}
															{play_sound "exhaust"}
															{view start "exhaust_start"}
															{call "engine_idle"}
														}
													}
												}
											}
											else
											{delay 1 {stop_sound "engine_end"}}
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
	; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-16): idle
	;   sound, exhaust and the word engine_running come only while the engine is still switched on 2 s later; the start puff
	;   always ends. Was: only update_moveable asked for engine_on, so a second press of the button in these 2 s left a vehicle
	;   that was off idling and smoking.
	{on "engine_idle"
		{delay 2
			{view pause "exhaust_start"}
			;{if not stuff_filled "fuel" 0
			{if "engine_on"
				{if work "engine"
					{if work "transmission"
						{call "update_moveable"}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": all drive parts and wheels are tested. Was: {if work "trackleft" {if work "trackright" {chassis_work 1}}}
						{play_sound "idle" 1}
						{view start "exhaust2"}
						{set "engine_running" 1}
					}
				}
			}
		;}
		}
	}
	{on move on
		{stop_sound "idle"}
		{stop_sound "move_end"}
		{play_sound "move" 1}
		("play_exhaust")	; 2026-12-24 godny merge: rev_sounds (engine rev sounds of tank.inc). Was: {play_sound "exhaust"}
		{call "exhaust_on"}
		{ani_stop "stop"}
		{ani_play "start"}
		{view pause "exhaust2"}
	;{if not tagged "heavy_tower"
	;	{damage_report "internal" "<c(FF1F00)>move detect<c(FFFFFF)>"}
	;	{with_linked_entity "tow_link" {delay 0.5{call "update_towability"}}}
	;}
	;{if linked ;CAUSES CRASH WHILE IN DIRECT CONTROL
	;	{with_effector
	;		{if "wheel_teared"
	;			{delay 0.1{impulse up 0.3}}
	;		}
	;	}
	;}
	}
	{on move off
		{stop_sound "move"}
		{if tagged "rev_sounds"	; 2026-12-24 godny merge: rev_sounds (engine rev sounds of tank.inc): their move_end is the rev of stopping. Was: none
			{stop_sound "exhaust"}
		}
		{play_sound "move_end"}
		{call "exhaust_off"}
	}
	{on accelerate on
		{if tagged "rev_sounds"	; 2026-12-24 godny merge: rev_sounds (engine rev sounds of tank.inc). Was: no sound here
			("play_exhaust")
		}
		{call "exhaust_on"}
	}
	{on accelerate off
		{call "exhaust_off"}
	}
	{on brake on
		{call "stop_on"}
	}
	{on engine on
		{kill_delay "engine_stopped"}
		{kill_delay "engine_stopped_rev"}	; 2026-12-24 godny merge
		{kill_delay "engine_steam_stopped"}
		{stop_sound "engine_end"}
		{play_sound "engine" 1}
		{view start "engine_steam"}
	}
	{on engine off
		{if not "engine_on"
			{stop_sound "engine"}
			{view pause "exhaust"}
			{view pause "exhaust2"}
		}
		{if "engine_on"
			{if tagged "rev_sounds"	; 2026-12-24 godny merge: rev_sounds (engine rev sounds of tank.inc): the driving sound ends after 0.5 s. Was: none, 1.5 s for all
				{delay 0.5 "engine_stopped_rev"
					{stop_sound "engine"}
				}
			}
			{delay 1.5 "engine_stopped"
				{stop_sound "engine"}
				;{if not stuff_filled "fuel" 0
				{if work "engine"
					{if work "body"
						{if "engine_on"
							{if work "transmission"
								{play_sound "idle" 1}
								{if not "engine_running"
									{set "engine_running" 1}
								}
							}
						}
					}
				}
			;}
			}
			{delay 0.5 "engine_steam_stopped"
				;{if not stuff_filled "fuel" 0
				{if work "engine"
					{if work "body"
						{if "engine_on"
							{if work "transmission"
								{view start "exhaust2"}
							}
						}
					}
				}
			;}
			}
		}
	}

	{on "engine stop view"
		{view pause "exhaust"}
		{stop_sound "idle"}
		{stop_sound "engine"}
		{stop_sound "transmission_break"}
		{view pause "exhaust2"}
	}
	{on "engine fullstop"
		{view pause "exhaust"}
		{stop_sound "transmission_break"}
		{set "engine_running" 0}
		{delay 0 "engine_stopped"
			{stop_sound "idle"}
			{play_sound "engine_end"}
		}
		{delay 0 "engine_steam_stopped"
			{view pause "exhaust2"}
		}
	}

	{on "engine destroyed"
		{view pause "exhaust"}
		{set "engine_running" 0}
		{delay 1 "engine_stopped"
			{stop_sound "idle"}
			{play_sound "engine_end"}
			{view pause "exhaust2"}
		}
		{delay 1 "engine_steam_stopped"
			{view pause "exhaust2"}
		}
	}

	{on break
		{if component "body"
			{call "stat_break"}
			; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-6): a hull
			;   break that the floor rule mends at once (tag sg_gbt, safety_pool.inc robz_pool_floor_hold) leaves engine sound and
			;   exhaust on. Was: {if "engine_on" {call "engine stop view"}}, a working tank stood silent until the next engine or move event.
			{if "engine_on"
				{if not tagged "sg_gbt"
					{call "engine stop view"}
				}
			}
			else component "turret"
		;			{stat_notify break}
		}
		{if component "engine"
			{call "engine stop view"}
		}
		{call "update_moveable"}
		{call "break_light"}
	;{call "engine fullstop"}
	;{call "engine destroyed"}
	}
	{on repair
		{call "update_moveable"}
		{call "repair_light"}
	}

	{on "break_light"
		{if component "engine"
			{bone cut "headlightL"}
			{bone cut "headlightR"}
			{bone cut "fxlight"}
		}
	}
	{on "repair_light"
		{if component "engine"}
	}
	{on "lights_on"
		{view start "light"}
		{view show "light"}
	}
	{on "lights_off"
		{view stop "light"}
		{view hide "light"}
	}
	{on "update_lights"
		{if not sunlight
			{if operatable
				{call "lights_on"}
				else
				{call "lights_off"}
			}
		}
	}

	; ---------- Snowman redlights -----------

	{on "redlights_on"
		{view start "redlight"}
		{view show "redlight"}
	}
	{on "redlights_off"
		{view stop "redlight"}
		{view hide "redlight"}
	}
	{on "update_redlights"
		{if operatable
			{call "redlights_on"}
			else
			{call "redlights_off"}
		}
	}
	; -----------------------------------------

	{on operatable on
		{if "internal_damage" {crew_emit}}
		; 2026-12-22 owner: "Do both, but we need better handling for no valid door" (job hullbail): somebody got into a vehicle with a broken hull:
		;   guns off and out again (tank/general_scripts_defines.inc robz_hull_bail; the tag is on only where that handler is). Was: none
		{if tagged "robz_hull_bail" {delay 0.1 "robz_hull_bail" {call "robz_hull_bail"}}}
		{call "update_lights"}
	}
	{on operatable off
		{call "update_lights"}
	}

	{on "link_weapon"
		{if name "mgun"
			{add_view "flash_gun_big"	"flashbarrel3"	"Foresight3"}
			{add_view "shell_mgun"		"shell"			"fxshell"}
			else
			{view hide	"flashbarrel3"}
			{view pause	"flashbarrel3"}
			{view pause "shell"}
		}
	}
	; burst_stop: {if {tags} {delay}}
	;   mgun - text in {if}, text in {tags}, name of {weapon_work}
	;   e.g. ("burst_stop" mgun(mgun))
	(define "burst_stop"
		{if not tagged "burst_stop_%mgun"
			{tags add "burst_stop_%mgun"}
			{delay 0.6 0.15
				{weapon_work "%mgun" 0}
				{delay 0.7 0.1
					{if tagged "robz_stun" else tagged "robz_wpn_off" else {weapon_work "%mgun" 1}}	; 2026-12-22 owner: "the roof machine gun bug": not during a crew stun, the stun end switches it on. Was: no stun test
					{tags remove "burst_stop_%mgun"}
				}
			}
		}
	)
	; burst_stop_short: {if {tags} {delay}}
	;   mgun - text in {if}, text in {tags}, name of {weapon_work}
	;   e.g. ("burst_stop_short" mgun(mgun))
	(define "burst_stop_short"
		{if not tagged "burst_stop_%mgun"
			{tags add "burst_stop_%mgun"}
			{delay 0.3 0.1
				{weapon_work "%mgun" 0}
				{delay 0.7 0.1
					{if not tagged "commander_down" {if tagged "robz_stun" else tagged "robz_wpn_off" else {weapon_work "%mgun" 1}}}	; 2026-12-22 owner: "the roof machine gun bug": not during a crew stun, the stun end switches it on. Was: no stun test
					{tags remove "burst_stop_%mgun"}
				}
			}
		}
	)

	{on "burst_stop_mgun_short"
		("burst_stop_short" mgun(mgun))
	}
	{on "burst_stop_mgun"
		("burst_stop" mgun(mgun))
	}
	{on "burst_stop_mgun1"
		("burst_stop" mgun(mgun1))
	}
	{on "burst_stop_mgun2"
		("burst_stop" mgun(mgun2))
	}
	{on "burst_stop_mgun3"
		("burst_stop" mgun(mgun3))
	}
	{on fire "mgun"
		{view show  "flashbarrel3"}
		{view start "flashbarrel3"}
		{ani_play "fire_mgun"}
		{view start "shell"}
		{delay 0.1 "shell"
			{view pause "shell"}
		}
		{delay 0.1 "fire"
			{view hide	"flashbarrel3"}
			{view pause	"flashbarrel3"}
			{view pause	"shell"}
		}
		{if not tagged "full_auto_mode"
			{if tagged "com_mode"
				{call "burst_stop_mgun_short"}
				else
				{call "burst_stop_mgun"}
			}
		}

	}
	{on fire "mgun1"
		{view show  "flashbarrel4"}
		{view start "flashbarrel4"}
		{delay 0.1 "fire"
			{view hide	"flashbarrel4"}
			{view pause	"flashbarrel4"}
			{view pause	"shell"}
		}
		{if not tagged "full_auto_mode"
			{call "burst_stop_mgun1"}
		}
	}
	{on fire "mgun2"
		{view show  "flashbarrel5"}
		{view start "flashbarrel5"}
		{delay 0.1 "fire"
			{view hide	"flashbarrel5"}
			{view pause	"flashbarrel5"}
			{view pause	"shell"}
		}
		{if tagged "coax_burst_mode"
			{call "burst_stop_mgun2"}
		}
	}
	{on fire "mgun3"
		{view show  "flashbarrel6"}
		{view start "flashbarrel6"}
		{delay 0.1 "fire"
			{view hide	"flashbarrel6"}
			{view pause	"flashbarrel6"}
			{view pause	"shell"}
		}
		{if not tagged "full_auto_mode"
			{call "burst_stop_mgun3"}
		}
	}
	{on contact
		{if volume "sticky"
			{if effector "grenade"
				{if not effector "contact"
					{call "grenade_stick"}
				}
			}
		}
		{if not impregnable
			{if effector_velocity 3
				{if effector "airborne"
					{call "contact_airborne"}
					else effector "piece_big_stone"
					{component break}
				}
			}
		}
	;{if effector "cannon"
	;	{if effector "wheel_teared"
	;		{delay 0.1 {unlink_trailer}}
	;	}
	;}
	}
	{on "grenade_stick"
		{with_effector
			{link_grenade_to_nearest_human}
		}
	}
	{on "contact_airborne"
		{if not "contact_airborne_first"
			{set "contact_airborne_first" 1}
			{component break}
			{delay 0.1
				{set "contact_airborne_second" 1}
				{delay 0.1
					{set "contact_airborne_first" 0}
					{set "contact_airborne_second" 0}
				}
			}
			else "contact_airborne_second"
			{call "explosion"}
		}
	}

	{on "update_moveable"
		{if work "body"
			{view stop "smoke4"}
			else
		;{view start "smoke4"}
		}
		{if work "engine"
			{call "check_work_mover"}
			else
			{chassis_work 0}
		}
	}
	{on "check_work_mover"
		{if work "mover"
			{if "engine_on"
				{chassis_work 1}
			}
			else
			{chassis_work 0}
		}
		{if tagged "robz_stall" {chassis_work 0}}	; 2026-12-22: a stalled engine (robz_crash.inc robz_engine_stall) stays off for its full time. Was: none
		; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-5): a part
		;   that breaks or is repaired during a stun does not end the driving halt. stopped = halt of a crew stun, stopped1 = halt of a
		;   near burst; both ends take their tag off before they call update_moveable. Was: none
		{if tagged "stopped" {chassis_work 0}}
		{if tagged "stopped1" {chassis_work 0}}
	}

	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode;
	;   Set 154 answer "1": the line below is owner-confirmed).
	; robz_nx_check: may this vehicle explode? It adds the tag nx_ok, which stays once set: a cook-off clears the
	;   inventory before its late explosion call, so the answer is taken while the rounds are still aboard.
	;   Counts: shells 37 mm and up, mortar bombs, rockets, mines, demolition charges. Does not count: small arms,
	;   grenades of the passengers or in kit boxes, 20-25 mm rounds, flame fuel (flame vehicles burn, no blast).
	;   Passes by tag alone: robz_nx_free (boats, aircraft; set on spawn at the end of this file), robz_ammo_box
	;     (ammunition crates: cannon.inc ammo_box on spawn, or the def tag of a crate entity), flag train, def tag
	;     robz_he_stock (ammunition and supply trucks, artillery ammunition carriers; engineer trucks were taken off,
;     job noexplode2; comment fixed 2026-12-04, review fixes A15).
	;     owner: "Ammo trucks and crates can explode too, assume always full for now, fairly large explosions": assumed always full for now;
	;     a live load test for these would go in this define later (their resupply stock is not visible to scripts).
	;   Passes by class flag and live load (explosive_amount over 0.15 x the class reference 250 / 300 / 360, the
	;     fb_a / fb_b edge of safety_fire.inc): light_tank 37.5, medium_tank 45, heavy_tank 54 [E].
	;   Passes by def tag robz_he_load and live load over 37.5 [E]: armoured cars, cars, guns and other carriers with a
	;     real shell load. A unit that fired its rounds away falls below and burns out.
	;   Everything else: no explosion, burn-out (robz_nx_burnout). The zone tags fz_* are NOT read here: safety_fire.inc
	;     gives every armoured car fz_hf fz_fr at run time by its class fallback.
	; 2026-12-04 owner: "set blast loads thresholds and sizes based on individual vehicles and their base loads" (job loadgate C):
	;   generated rows first. robz_nx_gate_gen (robz_loadgate.inc, included by entity.set before this file) reads the
	;   def tags robz_nxt_<n> and robz_nxr_<r> written by build/loadgate/loadgate_gen.js: the vehicle may explode while
	;   its load is over max(2 kg, 0.15 x the kg of explosive of its own base load), counted with its own counts per
	;   kg; the dynamite of every tank and other items outside that kg are added to n, so they cancel. It sets nx_gen,
	;   and nx_ok plus the blast step when over. robz_nxt_never: never explodes. A def with nx_gen skips the class lines
	;   (else tagged "nx_gen"). Defs without the tags keep the class lines, values unchanged.
	;   Was: the class lines for every def, no generated rows.
	; ALERT robz_nx_base_tag_missing: a def without generated tags passed an old class line (light, medium, heavy tank
	;   or robz_he_load) and explodes by the class rule; expected only for defs outside the multiplayer lists, else
	;   rerun the generator. One message per such death.
	; ALERT robz_nx_step_missing (robz_loadgate.inc robz_nx_drift_check): a def with a robz_nxr_ tag matched no
	;   generated threshold row (generator drift); it falls to the class lines.
	(define "robz_nx_base_tag_missing"
		{con "ROBZ-ALERT robz_nx_base_tag_missing: a def without generated load tags passed an old class line, explodes by the class rule, rerun build/loadgate/loadgate_gen.js, in vehicle.inc robz_nx_check"}
	)
	(define "robz_nx_check"
		; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A8):
		;   while nx_ok is not set, the generated gate runs again at every check, with the load aboard now: nx_gen, nx_cap
		;   and the step tags of an earlier check are cleared first, so a vehicle that was under its threshold at an early
		;   check (fire, cook-off roll) and over it at the explosion is judged and stepped at the explosion. Was: the gate
		;   ran only once (nx_gen kept), the first answer stayed.
		{if not tagged "nx_ok"
			{tags remove "nx_gen"}
			{tags remove "nx_cap"}
			("robz_nx_step_clear")
			("robz_nx_gate_gen")
			{if not tagged "nx_gen"
				("robz_nx_drift_check")
			}
		}
		{if tagged "nx_ok"
			else tagged "robz_nx_free" {tags add "nx_ok"}
			else tagged "robz_ammo_box" {tags add "nx_ok"}
			else tagged "robz_he_stock" {tags add "nx_ok"}
			else "train" {tags add "nx_ok"}
			else tagged "nx_gen"
			else "light_tank" {if explosive_amount 37.5 {tags add "nx_ok"} ("robz_nx_base_tag_missing")}
			else "medium_tank" {if explosive_amount 45 {tags add "nx_ok"} ("robz_nx_base_tag_missing")}
			else "heavy_tank" {if explosive_amount 54 {tags add "nx_ok"} ("robz_nx_base_tag_missing")}
			else tagged "robz_he_load" {if explosive_amount 37.5 {tags add "nx_ok"} ("robz_nx_base_tag_missing")}
		}
	)
	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode):
	; robz_nx_burnout: the death of a vehicle that may not explode. Was: none (every such death was an explosion).
	;   The crew bails as in safety_fire.inc robz_fire_ko, the vehicle burns (vehicle _burn: its 12 s fire, flame
	;   sound, smoke), then it is a wreck: parts destroyed, mp_destroy (tank block only, a no-op elsewhere), wreck
	;   skeleton _xx. No blastwave, no tank_die, no turret toss, no crew throw, no shell hole, no damage around.
	;   It sets able exploded, so a later explosion call (the _burn end, a cook-off timer) does nothing.
	; ALERT robz_nx_burnout_on_ok: burn-out was asked for a vehicle that passed robz_nx_check (tag nx_ok): a caller
	;   skipped the check. It burns out anyway. Costs one tag test per burn-out.
	{on "robz_nx_burnout"
		{if not tagged "nx_out"
			{tags add "nx_out"}
			{if tagged "nx_ok"
				{con "ROBZ-ALERT robz_nx_burnout_on_ok: burn-out asked for a vehicle that passed the explosion gate, burns out anyway, in vehicle.inc vehicle robz_nx_burnout"}
			}
			; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A11):
			;   a vehicle that burnt before (tag burned) gets its flame started here: _burn does nothing a second time.
			;   Was: {call "_burn"} only, so such a burn-out had no fire.
			{if tagged "burned"
				{add_view "smoke_black" "burn_fire" "FXfire1"}
				{view start "burn_fire"}
				{burn time 12}
				{play_sound "flame" 1}
				{set "burn_fire" 1}
				{delay 12
					{view stop "burn_fire"}
					{stop_sound "flame"}
					{set "burn_fire" 0}
					{call "check_burn_emit"}
				}
				else
				{call "_burn"}
			}
			; 2026-12-13 Steam report (1.31.4 on vanilla 3.262.1: "APP_ERROR: invalid ability" at this line on every start
			; with the mod active): vanilla's {able} action only looks an ability name up, {if able} registers it, and
			; the interactions are read before the entity definitions. This is the first "exploded" the game reads (the
			; earlier ones are inside defines), so the test goes first and registers the name. Was: {able "exploded" 1}
			{if not able "exploded" {able "exploded" 1}}
			{tags remove "ammo_overload"}
			{tags remove "ammo_normal_load"}
			{tags remove "instant_explosion"}
			{tags add "energy_overload"}
			{tags add "destroyed"}
			; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the fire knock-out line of robz_endstate.inc, part tag end, orange Knocked Out: On Fire, Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": on a wreck only Wreck On Fire (part tag end_fire), on a vehicle already knocked out nothing. Was: {damage_report "body" "<c(FF8C00)>Burnt out<c(FFFFFF)>"}
			("robz_end_fire")
			{reset_manual_control}
			{drop_orders}
			{able select 0}
			{able repaired 0}
			{unlink_trailer}
			{call "stat_break"}
			{crew_emit}
			{delay 2 {crew_emit}}
			{delay 4 {crew_emit}}
			{delay 6 {crew_emit}}
			{delay 7
				{call "engine fullstop"}
				{components destroy}
				{call "mp_destroy"}
				{set "no_burn_volumes" 1}
				{set_skeleton "_xx" sync}
				("robz_tear_ghost_wheels")	; 2026-12-22 owner: "floating when losing all wheels on us jeep". Was: no line
			}
			; 2026-12-04 owner: "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."; then "Handle propellants as well" (job cookoff build 1):
			;   the slow cook-off starts (robz_cookoff.inc robz_ck_start): rounds and charges left aboard pop and burn for up
			;   to 7 minutes, a few loads may go at once late. Was: none (the wreck stayed quiet).
			; 2026-12-11 owner: "Do the proposed fixes to the fx." (cook-off cap, robz_cookoff.inc robz_ck_cut_arm): now up to
			;   90 s of events [I], mode over 10 s later. Was: up to 7 minutes (text above).
			{call "robz_ck_start"}
		}
	}
	; 2026-12-04 owner: "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."; then "Handle propellants as well" (job cookoff build 1), then "Yes, tanks too" (Build 2):
	;   the handlers of the slow cook-off and the propellant band (robz_cookoff.inc robz_ck_handlers), expanded once here. Was: none.
	("robz_ck_handlers")
	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode): flame vehicles and flamethrower fuel hits: fire only.
	; robz_nx_flame: a hit that sets the flame fuel alight (tank.inc flamer_tank_chance, new/tank_sounds.inc wasp pierce).
	;   The fuel burns: the fire of the flame blocks (fire radius 5 time 15 heating 10, their _explosion row without the
	;   blastwave), the FX tank_fuel_die (no damage), then burn-out. Was: an instant explosion (pre_explosion with
	;   instant_explosion) or a direct _explosion call.
	{on "robz_nx_flame"
		{if not tagged "nx_out"
			{spawn "tank_fuel_die" "basis"}
			{fire radius 5 time 15 heating 10}
			{call "robz_nx_burnout"}
		}
	}
	; 2026-12-05 owner: "do the ammunition reload rework if it still needs done" (job ammorework): a vehicle that burnt out
	;   after its ammunition fire (tag af_burn, safety_fire.inc robz_af_start) does not explode later: its rounds burnt
	;   (the box is cleared) and the wreck is a burnt hull with its turret on. Every other call runs the vehicle explosion
	;   below unchanged, renamed robz_nx_explosion. Was: the body below was {on "explosion"} itself.
	; ALERT robz_af_det_on_burnt: an explosion was asked of a vehicle that burnt out after its ammunition fire; nothing
	;   happens. An outside blast on the burning wreck, or a leftover timer of an old cook-off path, can print it.
	{on "explosion"
		{if tagged "af_burn"
			{con "ROBZ-ALERT robz_af_det_on_burnt: explosion asked of a vehicle that burnt out after its ammunition fire, nothing happens, in vehicle.inc vehicle explosion"}
			else
			{call "robz_nx_explosion"}
		}
	}
	{on "robz_nx_explosion"
		; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode): the gate at the single choke point.
		;   A vehicle that may not explode (robz_nx_check gave no nx_ok) burns out instead (robz_nx_burnout sets able
		;   exploded, so the old body below is skipped). A crush (flag crush, car.inc crush) passes as before.
		;   Was: every call exploded.
		; ALERT robz_nx_burnout_failed: the burn-out ran but able exploded is not set, so the explosion below runs after
		;   all. Should never run.
		{if not able "exploded"
			("robz_nx_check")
			{if not tagged "nx_ok"
				{if not "crush"
					{call "robz_nx_burnout"}
					{if not able "exploded"
						{con "ROBZ-ALERT robz_nx_burnout_failed: burn-out ran but the vehicle is not marked exploded, it explodes after all, in vehicle.inc vehicle explosion"}
					}
				}
			}
		}
		; 2026-12-04 owner: "set blast loads thresholds and sizes based on individual vehicles and their base loads" (job loadgate C):
		;   the blast step is picked again from the load still aboard (robz_loadgate.inc robz_nx_step_repick). A box
		;   a cook-off has cleared keeps the step picked at the gate; a capped step (nx_cap) stays. Was: none.
		{if tagged "nx_ok"
			{if tagged "nx_gen"
				{if not tagged "nx_cap"
					("robz_nx_step_repick")
				}
			}
		}
		{if not able "exploded"
			{tags remove "ammo_overload"}
			{tags remove "ammo_normal_load"}
			{set "internal_damage" 1}
			{damage_report "body" "component/empty"}
			{damage_report "engine" "component/empty"}
			{damage_report "trackright" "component/empty"}
			{damage_report "trackleft" "component/empty"}
			{damage_report "turret" "component/empty"}
			{damage_report "gun" "component/empty"}
			; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." and "knocked out can pop up after hull destroyed" (job popfix1, paths c and f): the wreck line of robz_endstate.inc, part tag end, red Destroyed: Wreck, once per vehicle; it sets tag robz_end at once, so a knock-out line asked in the same moment or later is not shown (tag destroyed still comes 2 s later, unchanged). Was: none, the explosion wiped every line and showed nothing
			("robz_end_wreck")
			{able "exploded" 1}
			{call "_explosion"}
			{stop_sound "idle"}
		}
	}
	; ammunition_loads2: {if {tags} {if}}
	;   ammo - {if}, [?]
	;   e.g. ("ammunition_loads2" ammo(250))
	(define "ammunition_loads2"
		{if explosive_amount (* %ammo 2.00)	;>200%
			{tags add "ammo_overload"}{tags add "instant_explosion"}
			else explosive_amount (* %ammo 1.75)	;>175%
			{tags add "ammo_overload"}{tags add "instant_explosion"}
			else explosive_amount (* %ammo 1.50)	;>150%
			{tags add "ammo_overload"}{tags add "instant_explosion"}
			else explosive_amount (* %ammo 1.25)	;>125%
			{tags add "ammo_overload"}
			else explosive_amount %ammo		;>100%
			{tags add "ammo_overload"}
			else explosive_amount (* %ammo 0.9)	;>90%
			{if rand 0.5{tags add "ammo_overload"}
				else{tags add "ammo_normal_load"}}
			else explosive_amount (* %ammo 0.75)	;>75%
			{tags add "ammo_normal_load"}
			else explosive_amount (* %ammo 0.5)	;>50%
			{tags add "ammo_normal_load"}
			else explosive_amount (* %ammo 0.25)	;>25%
		}
	)
	{on "_explosion"
		{if "light_tank"
			("ammunition_loads2" ammo(250))
			else "medium_tank"
			("ammunition_loads2" ammo(300))
			else "heavy_tank"
			("ammunition_loads2" ammo(360))
			else not "train"
			("ammunition_loads2" ammo(250))
		}
		;		{call "__explosion"}
		;		{call "stat_break"}
		{call "break_all"}
		{stop_sound "transmission_break"}
		{stop_sound "move"}
		{stop_sound "move_end"}
		{stop_sound "engine"}
		{stop_sound "engine_end"}
		{stop_sound "exhaust"}
		{able "exploded" 1}
		{call "engine fullstop"}
		{view stop "fire1"}
		{view stop "fire2"}
		{tags add "destroyed"}
		{kick_entity_manager}
		{call "explosion_sound"}
		; 2026-12-04 owner: "Ammo trucks and crates can explode too, assume always full for now, fairly large explosions" (job noexplode):
		;   ammunition and supply trucks (def tag robz_he_stock): the big blast of car.inc katusha and
		;   cannon.inc nebelwerfer __explosion, blastwave c4 20 r0 10 r1 25 and the FX train_die; ammunition crates (tag
		;   robz_ammo_box): 5.5 rounds of 75 mm HE, c4 22.1 r0 0.5 r1 0.5 plus c4 6.6 r0 3 r1 12 and tank_die (job
		;   noexplode2, below). Comment fixed 2026-12-04 (review fixes A15): it named engineer trucks and the old crate blast.
		;   For comparison a medium tank cook-off is c4 10 r0 2.5 r1 10 plus c4 2 r0 10 r1 15 (normal load). Values [E].
		;   Not on a crush (flag crush). Was: trucks only the vehicle blast c4 3 r0 3 r1 8, crates no blast at all.
		{if not "crush"
			{if tagged "robz_he_stock"
				{blastwave c4 20 r0 10 r1 25}
				{spawn "train_die" "basis"}
				else tagged "robz_ammo_box"
				; 2026-12-04 owner: "Crates should be smaller. The equivalent of 5-6 rounds of 75he." (job noexplode2): the crate blast is 5.5 rounds of
				;   75 mm HE (bullet75.ger.fg.ammo: ("fg_minimum" args 3.5), properties/robz/weapon.inc fg_minimum: blastwave
				;   4.025 r 0.1-0.2, 1.2 r 4.25-7.65, 0.1 r 9.35). Rounds add up by energy, layer by layer, as explosive_amount
				;   counts them (count x energy of every layer): 22.1, 6.6, 0.55. Radii from the existing blast of the nearest
				;   energy: c4 20 r0 0.5 r1 0.5 (explosive.inc), c4 7 r0 3 r1 12 (construction/special.inc); the 0.55 layer is
				;   left out (inside the 6.6 layer). Values [E], target set by the owner. FX tank_die kept.
				;   Was (noexplode, same day): the heavy tank cook-off, the two lines below.
				;{blastwave c4 15 r0 2.5 r1 10}
				;{blastwave c4 2 r0 20 r1 30}
				{blastwave c4 22.1 r0 0.5 r1 0.5}
				{blastwave c4 6.6 r0 3 r1 12}
				{spawn "tank_die" "basis"}
				; 2026-12-04 owner: "set blast loads thresholds and sizes based on individual vehicles and their base loads" (job loadgate C):
				;   defs with generated load tags (nx_gen) that passed the gate (nx_ok): the load blast of the step picked
				;   from the load aboard (robz_loadgate.inc robz_nx_blast_gen, two blastwaves on the cube-root curve of
				;   BALANCE 0zf); tank.inc skips its class blasts for them. Not on a crush. Was: the class blasts of
				;   tank.inc for tanks and armoured cars, none for cars and guns (only the vehicle blast c4 3 r0 3 r1 8).
				else tagged "nx_gen"
				{if tagged "nx_ok"
					("robz_nx_blast_gen")
				}
			}
		}

		{if not terrain_fx "bridge"
			{if not under_water
				{call "spawn_shellhole"}
			}
		}

		{delay_ex 0
			{set "no_burn_volumes" 1}
			{set_skeleton "_xx" sync}
			{ani_play "death"}
			{call "cut_parts"}
			("robz_tear_ghost_wheels")	; 2026-12-22 owner: "floating when losing all wheels on us jeep". Was: no line
		}
	}
	{on "destroy_energy_overload"
		{call "break_all"}
		{stop_sound "move"}
		{stop_sound "move_end"}
		{stop_sound "engine"}
		{stop_sound "engine_end"}
		{stop_sound "exhaust"}
		{call "engine fullstop"}
		{view stop "fire1"}
		{view stop "fire2"}
		{tags add "destroyed"}
		{kick_entity_manager}
		{if "crush"
			{start_sound "crush/medium/vehicle"}
			else
			{start_sound "crush/big/vehicle"}
		}
		{if not terrain_fx "bridge"
			{if not under_water
				{call "spawn_shellhole"}
			}
		}
		{delay_ex 0
			{set "no_burn_volumes" 1}
			{set_skeleton "_xx" sync}
			{ani_play "death"}
			{call "cut_parts"}
			("robz_tear_ghost_wheels")	; 2026-12-22 owner: "floating when losing all wheels on us jeep". Was: no line
		}
	}
	{on "explosion_blastwave"
		{blastwave c4 3 r0 3 r1 8}
	}
	{on "explosion_sound"
		{if "crush"
			{start_sound "crush/medium/vehicle"}
			else
			{call "explosion_blastwave"}
			{start_sound "crush/big/vehicle"}
		}
	}

	{on "break_all"
		{kill_crew}
		{drop_orders}
		{components destroy}
		{reset_manual_control}
		{able select 0}
		{able repaired 0}
		{unlink_trailer}
		{clear_inventory}
		{call "engine fullstop"}
	}

	{on "kill_crew"
		{kill_crew}
	}

	{on "_burn"
		{if not tagged "burned"
			{if not able "exploded"
				; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the fire knock-out line of robz_endstate.inc, part tag end, orange Knocked Out: On Fire, Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": on a wreck only Wreck On Fire (part tag end_fire), on a vehicle already knocked out nothing. Was: {damage_report "engine" "component/burn_engine"} (empty text)
				("robz_end_fire")
				{add_view		"smoke_dead_norm"	"burn_fire"		"FXfire1"}
				{view start "burn_fire"}
				{burn time 12}
				{tags add "burned"}
				{add_view "smoke_black" "burn_fire" "FXfire1"}
				{play_sound "flame" 1}
				{view start "burn_fire"}
				{set "burn_fire" 1}
				{call "stat_break"}
				{delay 4 2
					{call "check_burn_emit"}
				}
				;{explosive 1}
				{delay 10 2
					{call "mp_destroy"}
					{start_sound "crush/medium/metal"}
				}
				{delay 10 2
					{components "engine" break}
					{start_sound "crush/medium/metal"}
					{delay 5 4
						{call "mp_destroy"}
					}
				}
				{delay 12
					{explosive 0}
					{view stop "burn_fire"}
					{stop_sound "flame"}
					{set "burn_fire" 0}
					{call "check_burn_emit"}
					; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A10):
					;   ammunition trucks (robz_he_stock) and crates (robz_ammo_box) always explode at the end of the fire (owner rule:
					;   they always explode when shot or burnt). Was: rand 0.5 for them too.
					{if tagged "robz_he_stock"
						{call "explosion"}
						else tagged "robz_ammo_box"
						{call "explosion"}
						else rand 0.5
						{call "explosion"}
						else
						{able "burning" 0}
					}
				}
			}
		}
	}

	{on "burn_emit"
		{if not able "burning"
			{able "burning" 1}
			{set_heater}
			{reset_manual_control}
		}
	}

	{on "burn_volume"
		{log "burn_volume"}
		; 2026-12-06 owner: "The amunition cook off keeps happening." and "same tank cook off fx multiple times" (job scrfix1, diagnosis cook1): an outside fire on the engine of a wreck (tag destroyed) starts no fuel fire, so no repeated fuel fireballs or crew bail popups on a burnt tank. Was: {if rand 0.3 {call "fuel_fire"}} on both engine volumes with no wreck test
		; ALERT robz_fuel_fire_on_wreck (2026-12-06, job scrfix1): see notes/robz-script-alerts.md
		{if not burned
			{if volume "engine"
				{if tagged "destroyed" {con "ROBZ-ALERT robz_fuel_fire_on_wreck: an outside fire reached the engine of a wreck, no fuel fire, in vehicle.inc burn_volume"}
					else rand 0.3
					{log "burn_engine"}
					{call "fuel_fire"}
				}
				else volume "engine1"
				{if tagged "destroyed" {con "ROBZ-ALERT robz_fuel_fire_on_wreck: an outside fire reached the engine of a wreck, no fuel fire, in vehicle.inc burn_volume"}
					else rand 0.3
					{log "burn_engine"}
					{call "fuel_fire"}
				}
				else
				{burn volume fx "smoke_dead_small" time 5 1 fake even_law}
			}
		}
	}
	{on "stat_break"
		{if not tagged "body_break"
			{if not "notified_broken"
				{set "notified_broken" 1}
				{if not "broken"
					{set "broken" 1}
					{if "burn_fire"
						{stat_notify break burned}
						else
						{stat_notify break}
					}
				}
			}
		}
	}

	{on "leave_unit"
		{if work "body"
			{if not tagged "abandoned"
				{unlink_trailer}
				{reset_manual_control}

				{if not tagged "emit_label"
					{damage_report "body" "component/leave_unit"}
					{tags add "emit_label"}
					{crew_emit}
				}
				{delay 1
					{crew_emit}
				}
				{delay 2
					{crew_emit}
				}
				{delay 3
					{crew_emit}
				}
				;{call "burn_emit"}

				{delay 4	{if operatable {tags remove "emit_label"}}}
				{delay 6	{if operatable {tags remove "emit_label"}}}
				{delay 8	{if operatable {tags remove "emit_label"}}}
				{delay 10	{if operatable {tags remove "emit_label"}}}
				{delay 12	{if operatable {tags remove "emit_label"}}}
				{delay 14	{if operatable {tags remove "emit_label"}}}

				{delay 15
					{if not operatable
						{tags add "abandoned"}
						{set "broken" 1}
						{able select 0}
						{able repaired 0}
						{explosive 1}
						{player -1}
						{stat_notify leave}
						{kick_entity_manager}
						{explosive 1}
						{damage_report "body" "component/empty"}
						{damage_report "trackright" "component/empty"}
						{damage_report "trackleft" "component/empty"}
						{damage_report "gun" "component/empty"}
						{damage_report "turret" "component/empty"}
						{damage_report "engine" "component/empty"}

						{delay 3 1
							{explosive 0}
							{tags add "destroyed"}
							{call "explosion"}
						}
					}
				}
			}
		}
	}

	; terrain_fx: {on {view} {delay}} {on {view}}
	;   1_time_short - text in {view}
	;   %0 - {on}, [?]
	;   %1 - text in {view}
	;   e.g. ("terrain_fx" args "mud"   mud)
	(define "terrain_fx"
		{on terrain_fx %0 enter
			{view start "on_%1"}
			{view start "on_%1_time_short"}
			{delay 0.1
				{view pause "on_%1_time_short"}
			}
		}
		{on terrain_fx %0 leave
			{view pause "on_%1"}
		}
	)
	("terrain_fx" args "ground"			ground)
	("terrain_fx" args "sand"			sand)
	("terrain_fx" args "grass" 			grass)
	("terrain_fx" args "water" 			water)
	("terrain_fx" args "shallow_water" 	puddle)
	("terrain_fx" args "puddle"			puddle)
	("terrain_fx" args "mud"			mud)
	("terrain_fx" args "country_road"	country_road)
	("terrain_fx" args "snow"			snow)

	{on "explosion_delete"
		{set "delete_parts" 1}
		{call "explosion"}
		{delay 20
			{hide 3}
		}
	}
}

{"emit_on_sink vehicle"
	{on operatable on
		{delay 0.3 "start_check_sinking"
			{call "check_sinking"}
		}
	}
	{on operatable off
		{kill_delay "start_check_sinking"}
		{kill_delay "check_sinking"}
	}
	; sink_terrain: {on {reset_manual_control} {able}} {on {reset_manual_control}}
	;   %0 - text in {on}
	;   e.g. ("sink_terrain" args swamp)
	(define "sink_terrain"
		{on terrain_pp "%0" enter
			{reset_manual_control}
			{able "sinking" 1}
		}
		{on terrain_pp "%0" leave
			{reset_manual_control}
		;			{able "sinking" 0} ;do not use this because of leaving terrain on stop
		}
	)
	;	("sink_terrain" args water)
	("sink_terrain" args swamp)
	{on "check_sinking"
		{call "check_water_level"}
		{if able "sinking"
			{reset_manual_control}
		}
		{delay 0.5 "check_sinking"
			{call "check_sinking"}
		}
	}
	{on "check_water_level"
		{if water_level 1.2
			{able "sinking" 1}
		}
	}
	{on "crew_emit"
		{crew_emit}
	}
}

{"with_gun vehicle"
	{on spawn
		{call "update_gun"}
	}
	{on break
		{if component "gun"
			{call "update_gun"}
			{tags add "gun_brake"}
		}
	}
	{on repair
		{if component "gun"
			{call "update_gun"}
			{tags remove "gun_brake"}
		}
	}
	{on "update_gun"
		{if work "gun"
			{weapon_work "gun" 1}
			else
			{weapon_work "gun" 0}
		}
	}
}

{"open_with_land"
	{on "open"
		{ani_stop "drift"}
		{ani_play "dooropen" callback}
		{land on}
		{chassis_work 0}
		{physics_work 0}
		{area enable}
	}
	{on "close"
		{ani_play "dooropen" -1 callback}
		{ani_play "drift" loop}
		{land off}
		{chassis_work 1}
		{physics_work 1}
		{area disable}
	}
	{on animation_end "dooropen"
		{update_visibility_patch}
	}
}

{"open_without_land"
	{on "open"
		{ani_stop "drift"}
		{ani_play "dooropen" callback}
	}
	{on "close"
		{ani_play "dooropen" -1 callback}
		{ani_play "drift" loop}
	}
	{on animation_end "dooropen"
		{update_visibility_patch}
	}
}

{"amphibia vehicle"
	{on spawn
		{add_view	"wash_ship_stop"	"on_stead"	"FX_bulb_small_center1"}
		{add_view	"wash_ship_stop"	"on_stead"	"FX_bulb_small_center2"}
		{add_view	"wash_ship_stop"	"on_stead"	"FX_bulb_small_center3"}
		{add_view	"wash_ship_stop"	"on_stead"	"FX_bulb_small_center4"}
		{add_view	"wash_ship_stop"	"on_stead"	"FX_bulb_small_center5"}
		{add_view	"wash_ship_stop"	"on_stead"	"FX_bulb_small_center6"}
		{add_view	"wash_ship_stop"	"on_stead"	"FX_bulb_small_center7"}
		{add_view	"wash_ship_stop"	"on_stead"	"FX_bulb_small_center8"}
		{add_view	"wash_ship_stop"	"on_stead"	"FX_bulb_small_center9"}
		{add_view	"wash_ship_stop"	"on_stead"	"FX_bulb_small_center10"}
		{add_view	"wash_ship_stop"	"on_stead"	"FX_bulb_norm_front1"}
		{add_view	"wash_ship_stop"	"on_stead"	"FX_bulb_norm_front2"}
		{add_view	"wash_ship_stop"	"on_stead"	"FX_bulb_norm_engine1"}
		{add_view	"wash_ship_motion"	"on_move"	"FX_bulb_small_center1"}
		{add_view	"wash_ship_motion"	"on_move"	"FX_bulb_small_center2"}
		{add_view	"wash_ship_motion"	"on_move"	"FX_bulb_small_center3"}
		{add_view	"wash_ship_motion"	"on_move"	"FX_bulb_small_center4"}
		{add_view	"wash_ship_motion"	"on_move"	"FX_bulb_small_center5"}
		{add_view	"wash_ship_motion"	"on_move"	"FX_bulb_small_center6"}
		{add_view	"wash_ship_motion"	"on_move"	"FX_bulb_small_center7"}
		{add_view	"wash_ship_motion"	"on_move"	"FX_bulb_small_center8"}
		{add_view	"wash_ship_motion"	"on_move"	"FX_bulb_small_center9"}
		{add_view	"wash_ship_motion"	"on_move"	"FX_bulb_small_center10"}
		{add_view	"wash_ship_motion"	"on_move"	"FX_bulb_small_back1"}
		{add_view	"wash_ship_motion"	"on_move"	"FX_bulb_small_back2"}
		{add_view	"wash_front_small"	"on_move"	"FX_bulb_small_front1"}
		{add_view	"wash_front_small"	"on_move"	"FX_bulb_small_front2"}
		{add_view	"wash_front_norm"	"on_move"	"FX_bulb_norm_front1"}
		{add_view	"wash_front_norm"	"on_move"	"FX_bulb_norm_front2"}
		{add_view	"wash_ship_motion_norm"	"on_move"	"FX_bulb_norm_front1"}
		{add_view	"wash_ship_motion_norm"	"on_move"	"FX_bulb_norm_front2"}
		{add_view	"wash_engine_small"	"on_move"	"FX_bulb_small_engine1"}
		{add_view	"wash_engine_norm"	"on_move"	"FX_bulb_norm_engine1"}
	}
	{on terrain_pp "deep_water" enter
		{set "in_water" 1}
		{call "update_bulbs"}
	}
	{on terrain_pp "water" enter
		{set "in_water" 1}
		{call "update_bulbs"}
	}
	{on terrain_pp "shallow_water" enter
		{set "in_water" 1}
		{call "update_bulbs"}
	}
	{on terrain_pp "shallow_water" leave
		{set "in_water" 0}
		{call "update_bulbs"}
	}
	{on "update_bulbs"
		{if "in_water"
			{if not velocity 0.001
				{view start "on_stead"}
				{view pause "on_move"}
				else
				{view start "on_move"}
				{view pause "on_stead"}
			}
			else
			{view pause "on_stead"}
			{view pause "on_move"}
		}
	}
	{on "check_water_level" overload}
	{on move on
		{call "update_bulbs"}
	}
	{on move off
		{call "update_bulbs"}
	}
}

{"gun_mode_change"
	{on spawn
		{if work "gun"
			{if "gun_mode"
				{weapon_work "gun" 0}
				{weapon_work "gun1_2" 1}
				else
				{weapon_work "gun" 1}
				{weapon_work "gun1_2" 0}
			}
		}
		{tags add "gun_mode_unit"}
	}
	{on repair
		{if component "gun"
			{if "gun_mode"
				{weapon_work "gun" 0}
				{weapon_work "gun1_2" 1}
				else
				{weapon_work "gun" 1}
				{weapon_work "gun1_2" 0}
			}
		}
	}
	{on break
		{if component "gun"
			{weapon_work "gun1_2" 0}
		}
	}
}

{"gun_mode_change_art"
	{on spawn
		{if work "gun"
			{if "gun_mode"
				{weapon_work "gun" 0}
				{weapon_work "gun1_2" 1}
				else
				{weapon_work "gun" 1}
				{weapon_work "gun1_2" 0}
			}
		}
		;{set "gun_mode_unit_art" 1}
		{tags add "gun_mode_unit_art"}
	}
	{on repair
		{if component "gun"
			{if "gun_mode"
				{weapon_work "gun" 0}
				{weapon_work "gun1_2" 1}
				else
				{weapon_work "gun" 1}
				{weapon_work "gun1_2" 0}
			}
		}
	}
	{on break
		{if component "gun"
			{weapon_work "gun1_2" 0}
		}
	}
}
{"switch_mgun_coax" ;if the unit has coax or main MG named "mgun" instead of "mgun2"
	{on "burst_mode"
		{if tagged "full_auto_mode_coax"
			{tags remove "full_auto_mode_coax"}
			{damage_report "mgun" "Unit changed to burst mode"}
			else
			{tags add "full_auto_mode_coax"}
			{damage_report "mgun" "Unit changed to full auto mode"}
		}
	}
}
{"switch_mgun_special" ;if the unit has coax or main MG named "mgun" instead of "mgun2" and main gun is automatic but not zenite
	{on "burst_mode"
		{if tagged "full_auto_mode_coax"
			{tags remove "full_auto_mode_coax"}
			{damage_report "mgun" "Unit changed to burst mode"}
			else
			{tags add "full_auto_mode_coax"}
			{damage_report "mgun" "Unit changed to full auto mode"}
		}
	}
	{on fire "gun"
		{if not tagged "full_auto_mode"
			{call "burst_stop"}
		}
	}
	{on "burst_stop"
		{if not tagged "burst_stop"
			{tags add "burst_stop"}
			{delay 0.5 0.2
				{weapon_work "gun" 0}
				{delay 0.7 0.1
					; 2026-12-22 owner: "Broken aa guns keep firing": the gun comes back only when it works and no crew stun holds it (robz_stun,
					;   robz_wpn_off, contused); the end of the stun or the repair switches it on. Was: {weapon_work "gun" 1} with no test
					{tags remove "burst_stop"}
					{if tagged "robz_stun" else tagged "robz_wpn_off" else tagged "contused"
						else work "gun"
						{weapon_work "gun" 1}
					}
				}
			}
		}
	}
}
{"switch_mgun" ;if the unit has MG named "mgun2" which is not coax, usually halftracks with many machineguns, works for units with just 1 MG aswell and autocannon units
	{on "burst_mode"
		{if tagged "full_auto_mode"
			{tags remove "full_auto_mode"}
			{tags add "coax_burst_mode"}
			{damage_report "mgun" "Unit changed to burst mode"}
			else
			{tags add "full_auto_mode"}
			{tags remove "coax_burst_mode"}
			{damage_report "mgun" "Unit changed to full auto mode"}
		}
	}
}
{"switch_cannon" ;if the unit has single cannon
	{on "burst_mode"
		{if tagged "full_auto_mode"
			{tags remove "full_auto_mode"}
			{damage_report "mgun" "Unit changed to burst mode"}
			else
			{tags add "full_auto_mode"}
			{damage_report "mgun" "Unit changed to full auto mode"}
		}
	}
}
{"ace_camo"
	{on spawn
		{if not tagged "texmod_set"
			{if tex_mod "1"
				;{tags add "texmod_set"}
				;{delay 0.1
				;	{tex_mod "ace"}
				;}
				else
				{tags add "texmod_set"}
				{delay 0.1
					{tex_mod "ace"}
				}
			}
		}
	}
}
{"vehicle_camo_2var2"	;2 camo, 2 total variation with base 2 skin
	{on spawn
		{if not tagged "texmod_set"
			{if tex_mod "2"
				{tags add "texmod_set"}
				{if rand 0.5
					{delay 0.1
						{tex_mod "2a"}
					}
				}
			}
		}
	}
}
{"vehicle_camo_2var3"	;2 camo, 3 total variation with base 2 skin
	{on spawn
		{if not tagged "texmod_set"
			{if tex_mod "2"
				{tags add "texmod_set"}
				{if rand 0.33
					{delay 0.1
						{tex_mod "2a"}
					}
					else rand 0.33
					{delay 0.1
						{tex_mod "2b"}
					}
				}
			}
		}
	}
}

; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode): boats and aircraft are not part of the rule;
;   they keep their own deaths (sinking in marine.inc, the crash of airborne.inc). New blocks, was none.
{"marine"
	{on spawn
		{tags add "robz_nx_free"}
	}
}
{"airborne"
	{on spawn
		{tags add "robz_nx_free"}
	}
}

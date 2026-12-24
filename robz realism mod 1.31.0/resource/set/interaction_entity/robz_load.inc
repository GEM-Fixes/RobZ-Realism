; ============================================================================================================
; robz_load.inc - states the engine does not save, set again after loading a save
; ============================================================================================================
; 2026-12-24 owner: "Check and fix" (N-925: weapons a script switched off come back on after loading a save). Was: no file.
;
; Loading a save runs {on spawn} for every unit again, with its saved tags, flags and part states.
; NOT in a save: {weapon_work} (every weapon place is on again), {ik_enable} (free again), the moving state of a man.
;
; Rules of this file
;   Included LAST by entity.set (only robz_late.inc and the generated layered_sounds.inc follow): it runs after every {on spawn overload}, and it shifts no timer number in
;   older saves.
;   NEW SCRIPT LINES OF THE MOD GO TO THE END OF THIS FILE, also for units of the other files. A save names a running timer by the number
;   of its line, counted over all scripts, so one line more or less in the middle moves every timer behind it in older saves. A second
;   block with the same props adds its {on ...} to the first one. Check: python tests/check_script_numbers.py
;   Rows only switch OFF. Each row stands in a block with the same prop as the repair row that switches it on again.
;   {if work "x"} without a number is true when the unit has no part x: a new unit and a unit without the part do nothing.
;   One copy serves the original game and AS64.
;
; Contents
;   tank                  second gun, roof machine gun with the commander down, gun elevation, crew stun
;   gun_mode_change(_art) second firing mode of a broken gun
;   robz_rl               broken rocket launcher
;   m4calliope            broken or torn-off rocket rack
;   mg_stan               broken machine gun on a stand
;   mortar                broken k18
;   human                 soldier: moving, jam timer
;   A tank saved with its engine off: vehicle.inc {"vehicle"} {on spawn}
;   Later additions, at the end: words for the target rules of AS64+, smoke that blocks sight from the first moment
;
; Left out on purpose (over in a few seconds, or looks only): broken hull 0.5 s, towed gun stun 2 s, change of the gun mode
;   5 s, burst pause, flame view 12 s, headlights, sounds, glass.
; ------------------------------------------------------------------------------------------------------------

; robz_load_stun_end: the stun timer was lost. All hold tags of robz_stun_release (tank/general_scripts_defines.inc) go, then the
;   normal end of a stun gives weapons, turret and driving back. A new stun tag in robz_stun_release needs its name here too.
(define "robz_load_stun_end"
	{tags remove "sh_2 sh_3 sh_5 sh_6 sh_8 sh_9 sh_10 sh_12 sh_15 si_5 si_6 si_8 si_9 si_10"}
	{tags remove "st_2 st_3 st_5 st_6 st_8 st_9 st_10 st_12 st_15 su_5 su_6 su_8 su_9 su_10 sv_5 sv_6 sv_8 sv_9 sv_10"}
	{tags remove "ph_ptr ph_20mm ph_shell_minimum ph_shell_small_no_filler ph_shell_small_apcr ph_shell_small ph_shell_medium_no_filler ph_shell_medium_apcr ph_shell_medium ph_heat_small ph_shell_big_no_filler ph_shell_big_apcr ph_shell_big ph_heat_medium ph_shell_verybig ph_heat_big ph_shell_maximum ph_cumulative_charge ph_cumulative_tiny ph_cumulative_small ph_cumulative ph_cumulative_big"}
	{tags remove "pw_ptr pw_20mm pw_shell_minimum pw_shell_small_no_filler pw_shell_small_apcr pw_shell_small pw_shell_medium_no_filler pw_shell_medium_apcr pw_shell_medium pw_heat_small pw_shell_big_no_filler pw_shell_big_apcr pw_shell_big pw_heat_medium pw_shell_verybig pw_heat_big pw_shell_maximum pw_cumulative_charge pw_cumulative_tiny pw_cumulative_small pw_cumulative pw_cumulative_big"}
	{tags remove "pt_ptr pt_20mm pt_shell_minimum pt_shell_small_no_filler pt_shell_small_apcr pt_shell_small pt_shell_medium_no_filler pt_shell_medium_apcr pt_shell_medium pt_heat_small pt_shell_big_no_filler pt_shell_big_apcr pt_shell_big pt_heat_medium pt_shell_verybig pt_heat_big pt_shell_maximum pt_cumulative_charge pt_cumulative_tiny pt_cumulative_small pt_cumulative pt_cumulative_big"}
	{tags remove "bw_8 bw_6 bw_4 bw_3 bw_2 stopped1 turr_jummed1"}
	{call "robz_stun_over"}
	{call "update_turret"}
	{call "update_moveable"}
)
; robz_load_stun: saved during a crew stun. The guns go off again, the restored stun timer gives them back (robz_stun_release).
;   After 16 s (longest stun 15 s) the whole stun ends if its tags are still there: the timer was lost (robz_load_stun_end).
(define "robz_load_stun"
	{weapon_work "gun" 0}{weapon_work "gun1_2" 0}{weapon_work "gun2" 0}{weapon_work "mgun" 0}{weapon_work "mgun1" 0}{weapon_work "mgun2" 0}{weapon_work "mgun3" 0}
	{delay 16 "robz_load_stun"
		{if not tagged "robz_hull_bail"
			{if tagged "robz_stun" ("robz_load_stun_end")
				else tagged "robz_wpn_off" ("robz_load_stun_end")
			}
		}
	}
)

{"tank"
	{on spawn
		; ---- second gun broken ----
		{if work "gun2" else {weapon_work "gun2" 0}}

		; ---- commander down in the hatch: no roof machine gun ----
		{if tagged "commander_down" {weapon_work "mgun" 0}}

		; ---- gun elevation: drive broken, or jammed for up to 90 s (robz_elev_free). 91 s: only if that timer was lost ----
		{if work "vertical_drive"
			{if tagged "robz_elev_jam"
				{ik_enable "gun_rot" 0}
				{delay 91 "robz_load_elev"
					{if tagged "robz_elev_jam"
						{tags remove "robz_elev_jam"}
						{if not destroyed "gun" 1 ("robz_elev_update")}
					}
				}
			}
			else
			{ik_enable "gun_rot" 0}
		}

		; ---- crew stun ----
		{if tagged "robz_stun" ("robz_load_stun")
			else tagged "robz_wpn_off" ("robz_load_stun")
		}
	}
}

; ---- second firing mode of a broken gun ----
{"gun_mode_change"
	{on spawn
		{if work "gun" else {weapon_work "gun1_2" 0}}
	}
}
{"gun_mode_change_art"
	{on spawn
		{if work "gun" else {weapon_work "gun1_2" 0}}
	}
}

; ---- broken rocket launcher ----
{"robz_rl"
	{on spawn
		{if work "gun" else {weapon_work "gun" 0}{weapon_work "gun2" 0}{weapon_work "gun3" 0}}
	}
}

; ---- broken or torn-off rocket rack (Calliope) ----
{"m4calliope"
	{on spawn
		{if work "guns" else {weapon_work "gun2" 0}}
	}
}

; ---- broken machine gun on a stand ----
{"mg_stan"
	{on spawn
		{if work "gun" else {weapon_work "mgun" 0}}
	}
}

; ---- k18: the {on spawn overload} of the block mortar (cannon.inc) drops update_gun ----
{"mortar"
	{on spawn
		{if work "gun" else {weapon_work "gun" 0}}
	}
}

; ---- soldier: a man who really moves gets "moving" again; link_weapon, sent after spawn, starts the jam timer again ----
{"human"
	{on spawn
		{tags remove "moving jam_ticking"}
	}
}

; ---- words for the target rules of AS64+ ("Artillery and mortars", "MGs and snipers" on the order panel); no script ----
; 2026-12-24 owner: "Also make sure robz has all 1.3.0 features turned on if it doesnt": AS64+ knows the units of the base game by name, RobZ
;   units carry the word in their props (N-929). At the end of the last file so that no script before them changes its number in saves.
{"artillery"}
{"heavy_mg"}

; ---- smoke blocks sight from the first moment: a solid zone that grows with the cloud (2 m, 4 m at 2 s, the full zone of grenade.inc at 5 s) ----
; 2026-12-24 owner: "Also make sure the new smoke blocks line of sight for spotting as well if it doesn't already" (N-931). Then owner: "They
;   should be remembered by a save" (the running timers): moved here from grenade.inc and dummy.inc, where it moved the numbers in older saves.
;   It runs after the {on "activate"} of the same props in grenade.inc, in the same moment.
{"smoke_zone_start"	; the first 2.2 s of a cloud, 2 m
	{on spawn
		("robz_zone_life" t(2.2))
	}
}
{"smoke_zone_grow"	; 2 to 5.2 s, 4 m
	{on spawn
		("robz_zone_life" t(3.2))
	}
}
(define "robz_smoke_from_start"
	{on "activate"
		{spawn "smoke_zone_start"}
		{update_visibility_patch}
		{delay 2
			{spawn "smoke_zone_grow"}
			{update_visibility_patch}
		}
	}
)
{"dummy_smoke" ("robz_smoke_from_start")}
{"grenade smoke" ("robz_smoke_from_start")}
{"smoke_launcher_grenade" ("robz_smoke_from_start")}
{"smoke_shell" ("robz_smoke_from_start")}
{"smoke_shell_medium" ("robz_smoke_from_start")}
{"smoke_shell_big" ("robz_smoke_from_start")}

; ---- the tractor of a bot lets its gun go at the flag ----
; 2026-12-24 owner: "Nothing should be left out for the bot": bots buy the cards of a gun with its tractor (bot.lua, TOWED GUNS), but have no
;   order to unhitch, so the gun stayed behind the tractor. The first time a tractor that no player leads has stood for 4 s, the gun is let go
;   and set up; after that the bot orders the gun itself. Matches only: in missions a script decides over its tractors.
(mod "mp"
	{"tractor"
		{on move off
			{if not user_control
				{if not tagged "robz_gun_let_go"
					{delay 4
						{if not user_control
							{if not velocity 0.5
								{if not tagged "robz_gun_let_go"
									{tags add "robz_gun_let_go"}
									{unlink_trailer}
								}
							}
						}
					}
				}
			}
		}
	}
)

; ---- soldier: layered gun sounds of hand-held weapons, winter and desert uniforms (godny "robz changes" item) ----
; 2026-12-24 godny merge: owner "Sounds uniforms and textures can all be brought over from the workshop linked". At the end so that no
;   older line changes its number in saves. Was: none
(include "robz_godny_human.inc")

; ---- vehicle: guard tags of the hit sounds (tank.inc hit_sounds) and of the engine rev (vehicle.inc play_exhaust) ----
; 2026-12-24 godny merge: snd_hit / snd_pen / rev_busy live 0.05 / 0.1 / 1.5 s. A save loaded after the script numbers moved loses their
;   timer, and the vehicle would never play a hit sound or an engine rev again. Was: none
{"vehicle"
	{on spawn
		{tags remove "snd_hit snd_pen rev_busy"}
	}
}

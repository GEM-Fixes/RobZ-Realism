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

; ---- vehicle: copies of a unit with the engine, track and turret sounds of their parent ----
; 2026-12-24 owner: "is2 uses vanilla engine sound", "fixes all the sound issues". A block here runs on a unit only by its props or by its
;   own file name. The copies below have a name of their own and not the name of the parent in {props}, so the parent's block never ran on
;   them: they played the engine sound of the base game (tank/general_scripts_defines.inc, vehicle/engine/tank) and had no track, turret or
;   idle sound. Each block is the same as the parent's block (tank.inc, new/tank_sounds.inc): change both together. Was: no block
;   Left out: ("burn_by_engine"), nothing calls it any more. A new copy of a tank needs a row here too, or its parent's name in {props}.
;   Not done with a prop: the parent's layered gun sounds (layered_sounds.inc) would then also run on the copy.
; --- year copies made on 2026-11-29 (the units the 1942 to 1945 buy lists sell)
{"is2_44 tank"	; as "is2"
	("is_sound")
	{on "gunner_hatch_open" overload
		{ani_play "open2"}
	}
}
{"isu122_44 tank"	; as "isu122"
	{on "add_movement_sound" overload
		{link_sound "move"			"vehicle/tracks/is"		}
		{link_sound "rotate_turret" 		"vehicle/turret/heavy1"		}
		{link_sound "engine"			"vehicle/engine/is2_engine"		}
		{link_sound "engine_end"		"vehicle/engine/is2_stop"		}
		{link_sound "exhaust"			"vehicle/engine/is2_start"	}
		{link_sound "idle"			"vehicle/engine/is2_idle"	}
	}
}
{"kv1_42 tank"	; as "kv1"
	("kv_sound")
}
{"kv1s_42 tank"	; as "kv1s"
	("kv_sound")
}
{"mk7_43 tank"	; as "mk7"
	("mk7_sound")
}
{"mk3_43 tank"	; as "mk3"
	("bishop_sound")
}
{"mk2daimler_43"	; as "mk2daimler"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/wheels"			}
		{link_sound "engine"			"vehicle/engine/sdkfz234"		}
		{link_sound "engine_end"		"vehicle/engine/sdkfz234_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"			}
		{link_sound "exhaust"			"vehicle/engine/sdkfz234_up"	}
		{link_sound "idle"			"vehicle/engine/sdkfz222_idle"}
	}
}
{"mk2daimler_lj"	; as "mk2daimler"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/wheels"			}
		{link_sound "engine"			"vehicle/engine/sdkfz234"		}
		{link_sound "engine_end"		"vehicle/engine/sdkfz234_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"			}
		{link_sound "exhaust"			"vehicle/engine/sdkfz234_up"	}
		{link_sound "idle"			"vehicle/engine/sdkfz222_idle"}
	}
}
; --- older copies (Hungarian, Finnish, veteran and other variants) with the same gap
{"pz6e_hun tank"	; as "pz6e"
	("pz6_sound")
	{on "gunner_hatch_open" overload
		{ani_play "open2"}
	}
}
{"pz6e_hun_vet tank"	; as "pz6e"
	("pz6_sound")
	{on "gunner_hatch_open" overload
		{ani_play "open2"}
	}
}
{"m26e4_ace tank"	; as "m26e4"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/m26"	}
		{link_sound "rotate_turret" 	"vehicle/turret/pershing"		}
		{link_sound "engine"			"vehicle/engine/m26_engine"		}
		{link_sound "engine_end"		"vehicle/engine/m4a2_end"	}
		{link_sound "exhaust"			"vehicle/engine/m4a2_up"	}
		{link_sound "idle"			"vehicle/engine/m26_idle"	}
	}
}
{"chi-ri_2 tank"	; as "chi-ri"
	{on "add_movement_sound" overload
		{link_sound "rotate_turret" 		"vehicle/turret/heavy2"	}
		{link_sound "move"			"vehicle/tracks/chi-ha"	}
		{link_sound "engine"			"vehicle/engine/heavy"	}
		{link_sound "engine_end"		"vehicle/engine/heavy_end"}
		{link_sound "exhaust"			"vehicle/engine/heavy_up"}
		{link_sound "idle"			"vehicle/engine/heavy_idle"}
	}
}
{"toldi1_rocket tank"	; as "toldi1"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/mk2"	}
		{link_sound "engine"			"vehicle/engine/pz2"		}
		{link_sound "engine_end"		"vehicle/engine/pz2_end"	}
		{link_sound "exhaust"			"vehicle/engine/pz2_up" 	}
		{link_sound "idle"			"vehicle/engine/pz2_idle"}
	}
}
{"m149_vet tank"	; as "m149"
	("pz4_sound")
}
{"m9053_vet tank"	; as "m9053"
	("pz4_sound")
}
{"t34_3_fin_vet tank"	; as "t34_3"
	{on "add_movement_sound" overload
		{link_sound "move"			"vehicle/tracks/t34"	}
		{link_sound "rotate_turret" 	"vehicle/turret/t34"		}
		{link_sound "engine"			"vehicle/engine/t34"		}
		{link_sound "engine_end"		"vehicle/engine/t3485_end"	}
		{link_sound "exhaust"			"vehicle/engine/t34_up"	}
		{link_sound "idle"			"vehicle/engine/t34_idle"	}
	}
}
{"t34_42m tank"	; as "t34_42"
	("t34_sound")
}
{"turan1_44 tank"	; as "turan1"
	("pz4_sound")
}
{"turan2_vet tank"	; as "turan2"
	("pz4_sound")
}
{"m3_rus tank"	; as "m3"
	("m3_sound")
}
{"t20_fin tank"	; as "t20"
	("su76_sound")
}
{"universal_carrier_ptrs tank"	; as "universal_carrier"
	("mk7_sound")
}
{"pzkpfw38t_aufk tank"	; as "pzkpfw38t_b"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/hetzer"	}
		{link_sound "engine"			"vehicle/engine/pz38"		}
		{link_sound "engine_end"		"vehicle/engine/pz38_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"		}
		{link_sound "exhaust"			"vehicle/engine/pz38_up"	}
		{link_sound "idle"			"vehicle/engine/hetzer_idle"	}
	}
}
; --- half-track copies, 2026-12-24 owner: "Merge, plus copies": as above, no block in the godny mod either. Was: the engine sound of the base game
{"np_sdkfz8_single"	; as "np_sdkfz8"
	("sdkfz250_sound")
}
{"np_sdkfz251_hun"	; as "np_sdkfz251_1"
	("sdkfz250_sound")
}
{"np_sdkfz251_1_late_single tank"	; as "np_sdkfz251_1_late"
	("hanomag_sound")
}
{"sdkfz251_1_single tank"	; as "sdkfz251_1"
	("hanomag_sound")
}
{"sdkfz250_1_single tank"	; as "sdkfz250_1"
	("hanomag_sound")
}

; ---- vehicle: units with no engine, idle, track or turret sound of their own (2026-12-25 sound audit, silent-units / script-sounds) ----
; 2026-12-25 owner: "Fix the missing ones as you see fit":
;   Rows with ("x_sound") or {on "add_movement_sound" overload} replace the generic set (car.inc {"car"}, tank defaults in
;   tank/general_scripts_defines.inc) with the set of the parent or the nearest peer: change both together. A flak truck row also
;   carries rotate_turret, because the overload stops the {"flak"} block of cannon.inc. Rows without overload only add a slot that no
;   other block links (first link of a slot wins). No new event names: add_movement_sound and spawn run on every vehicle already.
; --- turret traverse sound (the unit has a turret but no rotate_turret link)
{"pz1 tank"	; 2026-12-25 owner: "Fix the missing ones as you see fit": turret turned in silence (covers pz1 and pz1_ger2; same file as pz1b). Was: no row
	{on "add_movement_sound"
		{link_sound "rotate_turret"		"vehicle/turret/light1"}
	}
}
{"toldi1 tank"	; 2026-12-25 owner: "Fix the missing ones as you see fit": turret turned in silence; hand-traversed turret. Was: no row
	{on "add_movement_sound"
		{link_sound "rotate_turret"		"vehicle/turret/manual_turret"}
	}
}
{"toldi2 tank"	; 2026-12-25 owner: "Fix the missing ones as you see fit": turret turned in silence; hand-traversed turret. Was: no row
	{on "add_movement_sound"
		{link_sound "rotate_turret"		"vehicle/turret/manual_turret"}
	}
}
{"toldi1_rocket tank"	; 2026-12-25 owner: "Fix the missing ones as you see fit": turret turned in silence; hand-traversed turret, as toldi1. Was: no row
	{on "add_movement_sound"
		{link_sound "rotate_turret"		"vehicle/turret/manual_turret"}
	}
}
{"np_sdkfz250_9"	; 2026-12-25 owner: "Fix the missing ones as you see fit": turret turned in silence (sdkfz250_sound has no rotate_turret). Was: no row
	{on "add_movement_sound"
		{link_sound "rotate_turret"		"vehicle/turret/light1"}
	}
}
{"np_sdkfz251_17"	; 2026-12-25 owner: "Fix the missing ones as you see fit": flak mount turned in silence (sdkfz250_sound has no rotate_turret). Was: no row
	{on "add_movement_sound"
		{link_sound "rotate_turret"		"vehicle/turret/light"}
	}
}
; --- copies and variants on the generic tank set
{"m3_rus_single tank"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "m3_rus": generic tank engine and track clank. Was: no row
	("m3_sound")
}
{"m3_single tank"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "m3": generic tank engine and track clank. Was: no row
	("m3_sound")
}
{"ho-ha3mgun_single tank"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "ho-ha3mgun": generic tank engine and track clank. Was: no row
	("hanomag_sound")
}
{"tacam_r2 tank"	; 2026-12-25 owner: "Fix the missing ones as you see fit": LT vz.35 chassis, same set as tacam_t60 (tank.inc "r2 tank" is dead and holds the same set): generic tank engine and track clank. Was: no row
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/tracks/t-70"}
		{link_sound "engine"		"vehicle/engine/t26"}
		{link_sound "engine_end"		"vehicle/engine/bt_end"}
		{link_sound "exhaust"		"vehicle/engine/bt_up"}
		{link_sound "idle"		"vehicle/engine/t26"}
	}
}
{"ss-d tank"	; 2026-12-25 owner: "Fix the missing ones as you see fit": covers ss-d, ss-ki, ss-ki_single (Type 97 chassis, Mitsubishi diesel, set of chi-ha120 without its turret): generic tank engine and track clank. Was: no row
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/tracks/chi-ha"}
		{link_sound "engine"		"vehicle/engine/chi-ha"}
		{link_sound "engine_end"		"vehicle/engine/mb_end"}
		{link_sound "exhaust"		"vehicle/engine/mb_up"}
		{link_sound "idle"		"vehicle/engine/chi-ha"}
	}
}
{"lancia1zm tank"	; 2026-12-25 owner: "Fix the missing ones as you see fit": wheeled armoured car played track clank and the generic tank engine and had no turret sound; armoured car set of ab41 (rotate_turret light1 inside). Was: no row
	("sdkfz_sound")
}
{"sdkfz303 tank"	; 2026-12-25 owner: "Fix the missing ones as you see fit": idle was the generic big tank engine; the 4 links of tank.inc "sdkfz303 tank" (kept as in vanilla) plus a small idle. Was: no row
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/engine/dodge_move_new"}
		{link_sound "engine"		"vehicle/wheels/valami"}
		{link_sound "engine_end"		"vehicle/engine/pz1_end"}
		{link_sound "exhaust"		"vehicle/engine/Dodge_end"}
		{link_sound "idle"		"vehicle/engine/pz1_idle"}
	}
}
; --- cars and trucks on the generic car set (vehicle/engine/car, no idle)
{"isuzutx40art car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "isuzutx40": generic car sound, no idle. Was: no row
	("opel_sound")
}
{"isuzutx40_inf car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "isuzutx40": generic car sound, no idle. Was: no row
	("opel_sound")
}
{"isuzutx40_eng car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "isuzutx40": generic car sound, no idle. Was: no row
	("opel_sound")
}
{"isuzutx40_mort car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "isuzutx40": generic car sound, no idle. Was: no row
	("opel_sound")
}
{"bedford car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": 3 t truck, truck set opel_sound: generic car sound, no idle. Was: no row
	("opel_sound")
}
{"bedford_art car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "bedford": generic car sound, no idle. Was: no row
	("opel_sound")
}
{"bedford_eng car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "bedford": generic car sound, no idle. Was: no row
	("opel_sound")
}
{"bedford_inf car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "bedford": generic car sound, no idle. Was: no row
	("opel_sound")
}
{"botond car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": truck set opel_sound: generic car sound, no idle. Was: no row
	("opel_sound")
}
{"botond2 car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "botond": generic car sound, no idle. Was: no row
	("opel_sound")
}
{"fiat626 car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": truck set opel_sound: generic car sound, no idle. Was: no row
	("opel_sound")
}
{"fiat626_art car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "fiat626": generic car sound, no idle. Was: no row
	("opel_sound")
}
{"fiat626_inf car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "fiat626": generic car sound, no idle. Was: no row
	("opel_sound")
}
{"zgkw303f car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": Maultier truck, truck set opel_sound: generic car sound, no idle. Was: no row
	("opel_sound")
}
{"isuzutx40_aa car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "isuzutx40": generic car sound, no idle; opel_sound written out to keep the flak turret sound of cannon.inc. Was: no row
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/blitz"}
		{link_sound "engine"		"vehicle/engine/Blitz"}
		{link_sound "engine_end"		"vehicle/engine/Blitz_end"}
		{link_sound "exhaust"		"vehicle/engine/Blitz_up"}
		{link_sound "idle"		"vehicle/engine/truck_idle"}
		{link_sound "rotate_turret"		"vehicle/turret/light"}
	}
}
{"gmc_fuel car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "gmc": generic car sound. Was: no row
	("gmc_sound")
}
; --- fuel trucks of the mode Conquest: the sound of the truck they are made from. 2026-12-30 owner: "We also need fuel trucks."
{"blitz3_6f_cq car"	; as "blitz3_6f"
	("opel_sound")
}
{"blitz3_6f_cq_ger2 car"	; as "blitz3_6f"
	("opel_sound")
}
{"gmc_fuel_cq car"	; as "gmc_fuel"
	("gmc_sound")
}
{"bedford_fuel car"	; as "bedford_inf"
	("opel_sound")
}
{"isuzutx40_fuel car"	; as "isuzutx40_inf"
	("opel_sound")
}
{"fiat626_fuel car"	; as "fiat626_inf"
	("opel_sound")
}
{"zis5_fuel car"	; as "zis5inf"
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/blitz"}
		{link_sound "engine"		"vehicle/engine/zis"}
		{link_sound "engine_end"		"vehicle/engine/zis_end"}
		{link_sound "exhaust"		"vehicle/engine/zis_up"}
		{link_sound "idle"		"vehicle/engine/zis"}
	}
}
{"zis5art car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "zis5": generic car sound, no idle (there is no define zis5_sound: body of car.inc "zis5 car"). Was: no row
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/blitz"}
		{link_sound "engine"		"vehicle/engine/zis"}
		{link_sound "engine_end"		"vehicle/engine/zis_end"}
		{link_sound "exhaust"		"vehicle/engine/zis_up"}
		{link_sound "idle"		"vehicle/engine/zis"}
	}
}
{"zis5inf car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "zis5": generic car sound, no idle (body of car.inc "zis5 car"). Was: no row
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/blitz"}
		{link_sound "engine"		"vehicle/engine/zis"}
		{link_sound "engine_end"		"vehicle/engine/zis_end"}
		{link_sound "exhaust"		"vehicle/engine/zis_up"}
		{link_sound "idle"		"vehicle/engine/zis"}
	}
}
{"gaz_aaa_dshk car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": GAZ-AA truck, ZiS truck set: generic car sound, no idle; keeps the flak turret sound of cannon.inc. Was: no row
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/blitz"}
		{link_sound "engine"		"vehicle/engine/zis"}
		{link_sound "engine_end"		"vehicle/engine/zis_end"}
		{link_sound "exhaust"		"vehicle/engine/zis_up"}
		{link_sound "idle"		"vehicle/engine/zis"}
		{link_sound "rotate_turret"		"vehicle/turret/light"}
	}
}
{"gazaaa4m car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": GAZ-AA truck, ZiS truck set: generic car sound, no idle; keeps the flak turret sound of cannon.inc. Was: no row
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/blitz"}
		{link_sound "engine"		"vehicle/engine/zis"}
		{link_sound "engine_end"		"vehicle/engine/zis_end"}
		{link_sound "exhaust"		"vehicle/engine/zis_up"}
		{link_sound "idle"		"vehicle/engine/zis"}
		{link_sound "rotate_turret"		"vehicle/turret/light"}
	}
}
{"willysmb_eng car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "willysmb": generic car sound, no idle (body of car.inc "willysmb car"). Was: no row
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/MB"}
		{link_sound "engine"		"vehicle/engine/MB"}
		{link_sound "engine_end"		"vehicle/engine/MB_end"}
		{link_sound "exhaust"		"vehicle/engine/MB_up"}
		{link_sound "idle"		"vehicle/engine/kubel_idle"}
	}
}
{"gaz67 car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": jeep-class 4x4, set of willysmb: generic car sound, no idle. Was: no row
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/MB"}
		{link_sound "engine"		"vehicle/engine/MB"}
		{link_sound "engine_end"		"vehicle/engine/MB_end"}
		{link_sound "exhaust"		"vehicle/engine/MB_up"}
		{link_sound "idle"		"vehicle/engine/kubel_idle"}
	}
}
{"gaz67b car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": jeep-class 4x4, set of willysmb: generic car sound, no idle. Was: no row
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/MB"}
		{link_sound "engine"		"vehicle/engine/MB"}
		{link_sound "engine_end"		"vehicle/engine/MB_end"}
		{link_sound "exhaust"		"vehicle/engine/MB_up"}
		{link_sound "idle"		"vehicle/engine/kubel_idle"}
	}
}
{"dodge car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": Dodge set of the dead car.inc "dodgewc56 car" plus truck_idle: generic car sound, no idle. Was: no row
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/dodge"}
		{link_sound "engine"		"vehicle/engine/dodge"}
		{link_sound "engine_end"		"vehicle/engine/dodge_end"}
		{link_sound "exhaust"		"vehicle/engine/dodge_up"}
		{link_sound "idle"		"vehicle/engine/truck_idle"}
	}
}
{"dodgewc55 car"	; 2026-12-25 owner: "Fix the missing ones as you see fit": Dodge set of the dead car.inc "dodgewc56 car" plus truck_idle: generic car sound, no idle. Was: no row
	{on "add_movement_sound" overload
		{link_sound "move"		"vehicle/wheels/dodge"}
		{link_sound "engine"		"vehicle/engine/dodge"}
		{link_sound "engine_end"		"vehicle/engine/dodge_end"}
		{link_sound "exhaust"		"vehicle/engine/dodge_up"}
		{link_sound "idle"		"vehicle/engine/truck_idle"}
	}
}
; --- fire sound of a burning wreck (no tank or car prop, so no flame link)
{"np_sdkfz8"	; 2026-12-25 owner: "Fix the missing ones as you see fit": a burning wreck made no fire sound. Was: no row
	{on spawn
		{link_sound "flame"		"fire/big"}
	}
}
{"np_sdkfz8_single"	; 2026-12-25 owner: "Fix the missing ones as you see fit": as "np_sdkfz8": a burning wreck made no fire sound. Was: no row
	{on spawn
		{link_sound "flame"		"fire/big"}
	}
}

; ---- near bursts from 75 mm up: blast zone, shrapnel chances and wear of trucks, guns and light vehicles ----
; 2026-12-26 owner: "Shrapnel zones are fare to weak, especially with wear to cannons and trucks"; "The new ones are to be just blast energy then moves over to shrapnel system overall". At the end so that no older line
;   changes its number in saves. Was: none
(include "robz_nearwear.inc")

; ---- Marder II and Soviet M10: net, bushes or plain, engine sounds of the Marder II ----
; 2026-12-26 owner: "Update the marder, m10, and skink to robz standards with tags, props, and conform to script". Was: marder_2.inc and m10wolverine_rus.inc in the middle of entity.set
(include "robz_vehicle_look.inc")

; ---- one burst with several core layers wears each part once ----
; 2026-12-31 owner: "Fix all but the disabled maps": {on blast_hit} of tank/safeties/safety_pool.inc sets sg_br and sg_br1 at the
;   first core layer of a burst (energy over 3.6). sg_br keeps the part marks (sg_bp_*, sg_bl_2) for the other layers of the same round, which come in the same instant.
;   0.1 s: long enough for one slow frame, short enough that the next near burst counts as a round of its own. Here at the end because
;   saves name a running timer by its number. Was: none
{"tank"
	{on blast_hit overload	; no new event name: a unit may react to 255 at most, the M16 is at 250
		{inherited}
		{if tagged "sg_br1"
			{tags remove "sg_br1"}
			{delay 0.1 {tags remove "sg_br"}}
		}
	}
}

; ---- the incendiary grenade AN-M14 ----
; 2027-01-01 owner: "Both now" (asked: sticky bomb and thermite grenade now or later?): thrown, it burns where it lies. It starts 2 s after
;   it came to the ground and is gone when it has burnt out. Put into a gun by AS64 it never comes here (robz_as_thermite in robz_late.inc). Was: none
{"grenade thermite"
	{on ground_hit
		{if stuff_activated
			{if not "activated"
				{set "activated" 1}
				{if under_water
					{hide 1}
					else
					{delay 2
						{spawn "robz_thermite"}
						{fire radius 1 time 10 heating 3}
						{volumes disable touch select}
					}
					{delay 12
						{hide 1}
					}
				}
			}
		}
	}
}

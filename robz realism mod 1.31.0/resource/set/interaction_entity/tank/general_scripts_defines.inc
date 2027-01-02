	{on spawn
		{link_sound "flame"			"fire/big"}
		{link_sound "move"			"vehicle/tracks/trackclank"}
		{link_sound "heavy_move"		"vehicle/tracks/heavy"}
		{link_sound "idle"			"vehicle/engine/tank"}

		{if not rain
			{add_view	"dustrun_big"			"on_ground"				"FXtraceR1"}
			{add_view	"dustrun_big"			"on_ground"				"FXtraceL1"}
			{add_view	"dustrun_small"			"on_grass"				"FXtraceR1"}
			{add_view	"dustrun_small"			"on_grass"				"FXtraceL1"}
			{add_view	"dustrun_sand_big" 		"on_sand"				"FXtraceR1"}
			{add_view	"dustrun_sand_big" 		"on_sand"				"FXtraceL1"}
			{add_view	"dustrun_snow_big" 		"on_snow"				"FXtraceR1"}
			{add_view	"dustrun_snow_big" 		"on_snow"				"FXtraceL1"}
			{add_view	"dustrun_small"			"on_country_road"		"FXtraceR1"}
			{add_view	"dustrun_small"			"on_country_road"		"FXtraceL1"}
		else
			{add_view	"engine_steam"			"engine_steam"			"FXfire1"}
        }

		{add_view	"tank_grit_small"		"on_ground"				"FXtraceR2"}
		{add_view	"tank_grit_small"		"on_ground"				"FXtraceL2"}
		{add_view	"tank_grit_big"			"on_ground_time_short"	"FXtraceR2"}
		{add_view	"tank_grit_big"			"on_ground_time_short"	"FXtraceL2"}

		{add_view	"tank_grit_small"		"on_grass"				"FXtraceR2"}
		{add_view	"tank_grit_small"		"on_grass"				"FXtraceL2"}
		{add_view	"tank_grit_big"			"on_grass_time_short"	"FXtraceR2"}
		{add_view	"tank_grit_big"			"on_grass_time_short"	"FXtraceL2"}

		{add_view	"drops_water"			"on_water"				"FXtraceR1"}
		{add_view	"drops_water"			"on_water"				"FXtraceL1"}
		{add_view	"tank_grit_big_mud"		"on_mud"				"FXtraceR2"}
		{add_view	"tank_grit_big_mud"		"on_mud"				"FXtraceL2"}
		{add_view	"tank_grit_big_snow"	"on_snow"				"FXtraceR2"}
		{add_view	"tank_grit_big_snow"	"on_snow"				"FXtraceL2"}
		{add_view	"drops_water_moto"		"on_puddle"				"FXtraceR1"}
		{add_view	"drops_water_moto"		"on_puddle"				"FXtraceL1"}
		{add_view	"tank_grit_small_w"		"on_puddle"				"FXtraceR2"}
		{add_view	"tank_grit_small_w"		"on_puddle"				"FXtraceL2"}

		{add_view	"powdersmoke_big"		"flashbarrel1s"			"Foresight1"}
		{add_view 	"flash_zenit"			"flashbarrel2s"			"foresight2"}

		{add_view	"smoke_white_steam"		"smoke1"				"FXfire1"}
		{add_view	"smoke_black"			"smoke2"				"FXfire2"}
		{add_view	"smoke_black"			"smoke3"				"FXfire2"}
		{add_view	"tank_die_3"			"tank_die"				"FXfire2"}	; 2026-12-24 godny merge: effect of the godny set. Was: {add_view	"tank_die_2"			"tank_die"				"FXfire2"}
		{add_view	"smoke_black"			"smoke4"				"FXfire1"}
		{add_view	"smoke_dead_small2"		"smoke4_1"				"FXfire3"}
		{add_view	"fire_cooking_smoke"		"smoke4_3"				"FXfire3"}
		{add_view	"fire_cooking_flames"		"smoke4_4"				"FXfire3"}
		{add_view	"fire_cooking_afterfire"	"smoke4_5"				"FXfire3"}
		{add_view	"fire_cooking_sparkles"		"smoke4_6"				"FXfire3"}
		{add_view	"fire_cooking_explosion_flames"	"smoke4_7"				"FXfire3"}
		{add_view	"fire_cooking_explosion"	"smoke4_8"				"FXfire3"}
		{add_view	"fire_cooking_aftersmoke"	"smoke4_9"				"FXfire3"}
		{add_view	"fire_cooking_explosion"	"smoke4_10"				"FXfire3"}
		{add_view	"fire_cooking_explosion"	"smoke4_11"				"FXfire3"}
		{add_view	"fire_cooking_explosion"	"smoke4_12"				"FXfire3"}
		{add_view	"fire_cooking_explosion"	"cooking_explosion1"			"FXfire3"}
		{add_view	"fire_cooking_presmoke"		"smoke4_17"				"FXfire3"}
		{add_view	"fire_cooking_medium_1a"	"smoke_cook_med_1a"			"FXfire3"}
		{add_view	"fire_cooking_medium_1b"	"smoke_cook_med_1b"			"FXfire3"}
		{add_view	"fire_cooking_medium_1c"	"smoke_cook_med_1c"			"FXfire3"}
		{add_view	"fire_cooking_high_1a"		"smoke_cook_high_1a"			"FXfire3"}
		{add_view	"fire_cooking_high_1b"		"smoke_cook_high_1b"			"FXfire3"}
		{add_view	"fire_cooking_barrel_smoke"	"smoke_cook_barrelsmoke"		"Foresight1"}
		{add_view	"fire_cooking_barrel_fire"	"smoke_cook_barrelfire"			"Foresight1"}
		{add_view	"fire_cooking_turret_ring"	"smoke4_turret"				"turret"}
		{add_view	"fire_cooking_turret_ring2"	"smoke4_turret2"			"turret"}
		{add_view	"fire_cooking_turret_smoke"	"smoke4_15"				"turret"}
		{add_view	"smoke_fuel_fire"		"fire_test"				"body"}
		{add_view	"smoke_fuel_fire"		"fuel_fire"				"engine"}
		{add_view	"smoke_fuel_fire_smoke"		"fuel_fire_smoke"			"engine"}
		{add_view	"smoke_tank_hull_dead"		"smoke_hullcrush"			"body"}
		{add_view	"smoke_tank_hull_dead_engine"	"smoke_hullcrush_engine"		"engine"}
		{add_view	"smoke_dead_small2a"		"smoke4_2"				"FXfire3"}
		{add_view	"smoke_dead_small2a"		"smoke4_13"				"FXfire3"}
		{add_view	"smoke_dead_small2a"		"smoke4_16"				"FXfire3"}
		{add_view	"smoke_dead_small2b"		"smoke_hatch_hit"			"FXfire3"}
		{if tagged "diesel_exhaust"
			{add_view	"exhaust_dark_big_diesel"	"exhaust"			"FXsmoke1"}
			{add_view	"exhaust_dark_big_diesel"	"exhaust"			"FXsmoke2"}
			{add_view	"exhaust_dark_big2_diesel"	"exhaust2"			"FXsmoke1"}
			{add_view	"exhaust_dark_big2_diesel"	"exhaust2"			"FXsmoke2"}
			; 2026-12-24 owner: "Check and fix": {tags remove "diesel_exhaust"} taken out here; after loading a save the tank had no tag and petrol smoke
		else
			{add_view	"exhaust_dark_big"		"exhaust"			"FXsmoke1"}
			{add_view	"exhaust_dark_big"		"exhaust"			"FXsmoke2"}
			{add_view	"exhaust_dark_big2"		"exhaust2"			"FXsmoke1"}
			{add_view	"exhaust_dark_big2"		"exhaust2"			"FXsmoke2"}
		}


		;"FXfire1"}	;engine
		;"FXfire2"}
		;"FXfire3"}	;hatch
		;"FXsmoke1"}	;engine exhaust
		;"FXsmoke2"}	;engine exhaust
		;"Foresight1"}	;gun tip

		{set "smoke3" 0}
		{set "smoke4" 0}

		{call "update_hatch_on_spawn"}
		{set "engine_running" 0}
		{view pause "exhaust2"}

		; 2026-12-23 owner: "whatever is realistic for those handlings": tag robz_gunner2_inside (grant_m3, grant_m3r) = the man in seat
		;   gunner2 sits inside: no hatch mode, no open hatch. Was: every vehicle with a seat gunner2
		{delay 0.1{if tagged "robz_gunner2_inside" else has_place "gunner2" {tags add "com_mode"}}}

	}
	("com_mode" anm(pose_mgun_pz6) mgun(mgun))
	{on "add_movement_sound"
		{link_sound "engine"		"vehicle/engine/tank"}
		{link_sound "engine_end"	"vehicle/engine/tank_end"}
		{link_sound "exhaust"		"vehicle/engine/tank_up"}

	}

	{on "gunner_hatch_open"
		{ani_wind "open" end}
	}
	; update_hatch: {if {if}}
	;   wind - {if}, [?]
	;   e.g. ("update_hatch" wind(true))
	(define "update_hatch"
		{if not operatable
			{if %wind
				{ani_wind "open" end}
			else
				{ani_play "open" +1.0 resume}
			}
		else
			{if tagged "robz_gunner2_inside"	; 2026-12-23: nobody stands in a hatch, a manned tank closes its hatches (same rows as the last else)
				{if %wind
					{ani_wind "open" begin}
				else
					{ani_play "open" -1.0 resume}
				}
			else crew_in_place "gunner2"
				{if not tagged "commander_down"
					{call "gunner_hatch_open"}
				else
					{with_linked_entity "gunner2" {ani_wind "into_hatch_common" end}}
				}
			else
				{if %wind
					{ani_wind "open" begin}
				else
					{ani_play "open" -1.0 resume}
				}
			}
		}
	)
	{on "update_hatch_on_spawn"
		("update_hatch" wind(true))
	}
	; update_hatch_event: {on {delay}}
	;   event - {on}, [?]
	;   e.g. ("update_hatch_event" event(crew in))
	(define "update_hatch_event"
		{on %event
			{delay 0.1{if tagged "robz_gunner2_inside" else crew_in_place "gunner2" {tags add "com_mode"}}}	; 2026-12-23: see on spawn above
			("update_hatch" wind(false))
		}
	)
	("update_hatch_event" event(operatable on))
	("update_hatch_event" event(operatable off))
	("update_hatch_event" event(crew in))
	("update_hatch_event" event(crew out))

	{on "emit_on_hit"
		{call "burn_emit"}
		{able select 0}

		;{view start "smoke4_1"}
		{set "smoke4_1" 1}

		{delay 8
			{if not "burn_fire"
				{able "burning" 0}
				{able repaired 1}
			}
		}
		{delay 11
			{able select 1}
			{if not "burn_fire"
				{able "burning" 0}
				{able repaired 1}
			}
		}
		{delay 20
			{if not "burn_fire"
				{able "burning" 0}
			}
		}
		{delay 120
			{view stop "smoke4_1"}
			{set "smoke4_1" 0}
		}
	}

    {on "emit_on_rocketlauncher"
		{if rand 0.5
			{call "burn_emit"}
		else
			{crew_emit}
		}
		{able select 0}
		{delay 4
			{if not "burn_fire"
				{able select 1}
				{able "burning" 0}
				{able repaired 1}
			}
		}
		{burn fx "smoke_dead_tank2" fake}
	}

	{on "stat_body_break"
		{if not broken
			{if not "notified_broken"
				{stat_notify break}
				{set "notified_broken" 1}
				{tags add "body_break"}
			}
		}
	}
	{on "notify_break"
		{if not "notified_broken"
			{set "notified_broken" 1}
			{stat_notify break}
		}
	}

    ; cut_shield_part: {if {delay_ex}}
    ;   %0 - {if}, [?], {tear}, [?]
    ;   e.g. ("cut_shield_part" args "shieldl2")
    (define "cut_shield_part"
        {if component %0
			; 2026-12-10 owner: "torn off components should always be black" the torn plate is destroyed first (robz_torn_cur, robz_redblack.inc).
			;   Was: the torn plate stayed working or broken (red).
			("robz_torn_cur")
			{delay_ex 0.11
                {tear "piece_medium_steel" bone %0
					{impulse up 2 1 dir 2 1}
				}
			}
        }
	)

    ; gun_hit: {if {if}}
    ;   rand - {if}, [?]
    ;   e.g. ("gun_hit" rand(%pierce_gun_main))
    (define "gun_hit"
		{if volume "gun"
			; 2026-12-05 owner: "Guns hit directly by comparably very large blasts or AP shells should create a tag that can cause a chance for the gun to be destroyed permanetly" (job gunrocket): the destroy roll now needs the unit tag robz_gun_bighit (robz_gun_bighit.inc, same chance);
			;   was: the destroy roll of the row value x 0.2 on every pierce of the barrel, tagged or not
			("robz_rgb_pre_barrel" p(%rand))
			{if tagged "rgb_d"
				; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" the big hit destroy roll (same chance) also takes a broken gun.
				;   Was: {if work "gun"}, a broken tagged gun stayed red.
				{if not destroyed "gun" 1
					{components "gun" destroy}
					{damage_report "gun" "component/gun_destroyed"}
				}
			else rand %rand
				{if work "gun"
					{components "gun" break}
					{damage_report "gun" "component/gun_broken"}
					; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken barrel hit again: 0.2 destroy (robz_redblack.inc).
					;   Was: nothing on a broken gun (if work only).
					else broken "gun" 1 ("robz_rb" p(gun) k(0.2) r(gun_destroyed))
				}
			}
		}
	)
	; track_hit: {if {if}}
	;   max_rand - {if}, [?]
	;   min_rand - {if}, [?]
	;   e.g. ("track_hit" max_rand(%pierce_front_back_track) min_rand(%pierce_left_right_track))
	(define "track_hit"
		{if hit_side front
 			{if rand %max_rand
				{if volume "trackleft"
                    {if work "trackleft"
						{components "trackleft" break}
						{damage_report "trackleft" "component/track_broken"}
						; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken track hit again (direct hit): 0.5 destroy (robz_redblack.inc).
						;   Was: nothing on a broken track (if work only).
						else broken "trackleft" 1 ("robz_rb" p(trackleft) k(0.5) r(empty))
                    }
				else volume "trackright"
                    {if work "trackright"
						{components "trackright" break}
						{damage_report "trackright" "component/track_broken"}
						; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken track hit again (direct hit): 0.5 destroy (robz_redblack.inc).
						;   Was: nothing on a broken track (if work only).
						else broken "trackright" 1 ("robz_rb" p(trackright) k(0.5) r(empty))
                    }
				}
			}
		else hit_side back
				{if rand %max_rand
					{if volume "trackleft"
                        {if work "trackleft"
							{components "trackleft" break}
							{damage_report "trackleft" "component/track_broken"}
							; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken track hit again (direct hit): 0.5 destroy (robz_redblack.inc).
							;   Was: nothing on a broken track (if work only).
							else broken "trackleft" 1 ("robz_rb" p(trackleft) k(0.5) r(empty))
                        }
					else volume "trackright"
                        {if work "trackright"
							{components "trackright" break}
							{damage_report "trackright" "component/track_broken"}
							; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken track hit again (direct hit): 0.5 destroy (robz_redblack.inc).
							;   Was: nothing on a broken track (if work only).
							else broken "trackright" 1 ("robz_rb" p(trackright) k(0.5) r(empty))
                        }
					}
				}
		else rand %min_rand
			{if volume "trackleft"
                {if work "trackleft"
					{components "trackleft" break}
					{damage_report "trackleft" "component/track_broken"}
					; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken track hit again (direct hit): 0.5 destroy (robz_redblack.inc).
					;   Was: nothing on a broken track (if work only).
					else broken "trackleft" 1 ("robz_rb" p(trackleft) k(0.5) r(empty))
                }
			else volume "trackright"
                {if work "trackright"
					{components "trackright" break}
					{burn fx "smoke_dead_tank2" fake}
					{damage_report "trackright" "component/track_broken"}
					; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken track hit again (direct hit): 0.5 destroy (robz_redblack.inc).
					;   Was: nothing on a broken track (if work only).
					else broken "trackright" 1 ("robz_rb" p(trackright) k(0.5) r(empty))
                }
			}
		}
	)
	; crew_shock: {if {if} {weapon_work} {delay}}
	; 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends" (job autosmoke): tag robz_stun is on from the start of the stun to its end (the same delay that
	;   gives the weapons back). Two stuns at once: the first to end removes it, as it also gives the weapons back. [T]
	;   {call "robz_asv_stun"} at the start stops a running auto smoke countdown (vehicle.inc define robz_asv).
	;   crew_shock_time - {delay}, s
	;   e.g. ("crew_shock" crew_shock_time(10))
	; 2026-12-22 owner: "do the spall plan, just dont break the other systems.": stuns no longer end each other early.
	;   Each running stun holds a tag with its seconds: st_<s> (define crew_shock), su_<s> (spall on the hull or engine),
	;   sv_<s> (spall on the turret, own delay, so own tag; review fix, same day, was su_ too); the halt of the vehicle
	;   holds sh_<s> or si_<s>. The end of a stun gives weapons, turret and driving back only when no other tag is left
	;   (robz_stun_over, define robz_stun_release below). A stun of a pierce or a near burst (tank.inc) counts as well.
	;   A NEW crew_shock_time needs its tag in both lists below, else that stun is not waited for (it still ends by itself).
	;   Was: the first stun that ran out gave everything back.
	(define "crew_shock_off"
		{if work "turret"
			{ik_enable "turret" 0}
			{tags add "turr_jummed"}
		}
		{weapon_work "gun" 0}{weapon_work "gun1_2" 0}{weapon_work "gun2" 0}{weapon_work "mgun" 0}{weapon_work "mgun1" 0}{weapon_work "mgun2" 0}{weapon_work "mgun3" 0}
	)
	(define "crew_shock"	; the whole crew: driving stops for half the time
		{if operatable
			{tags add "robz_stun st_%crew_shock_time"}
			{call "robz_asv_stun"}	; 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends" (job autosmoke)
			{if work "mover"
				{chassis_work 0}
				{tags add "stopped sh_%crew_shock_time"}
			}
			{delay (* %crew_shock_time 0.5) {tags remove "sh_%crew_shock_time"}{call "robz_stun_over"}}
			("crew_shock_off")
			{delay %crew_shock_time {tags remove "st_%crew_shock_time"}{call "robz_stun_over"}}
		}
	)
	(define "crew_shock_spall"	; the same for a spall on the hull or engine (own tags)
		{if operatable
			{tags add "robz_stun su_%crew_shock_time"}
			{call "robz_asv_stun"}	; 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends" (job autosmoke)
			{if work "mover"
				{chassis_work 0}
				{tags add "stopped si_%crew_shock_time"}
			}
			{delay (* %crew_shock_time 0.5) {tags remove "si_%crew_shock_time"}{call "robz_stun_over"}}
			("crew_shock_off")
			{delay %crew_shock_time {tags remove "su_%crew_shock_time"}{call "robz_stun_over"}}
		}
	)
	(define "crew_shock_turret"	; a spall on the turret: turret and guns stop, the driver drives on
		{if operatable
			{tags add "robz_stun sv_%crew_shock_time"}
			{call "robz_asv_stun"}	; 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends" (job autosmoke)
			("crew_shock_off")
			{delay %crew_shock_time {tags remove "sv_%crew_shock_time"}{call "robz_stun_over"}}
		}
	)
	; robz_stun_release: the end of a stun. Every stun calls it when its driving halt ends and again when it is over.
	;   2026-12-22 owner: "yes" to "Stop a short stun from ending a longer one early": a pierce (tank.inc damage_process_pierce, tags pw_, pt_, ph_ and
	;   the name of the row) and a near burst (blast_damage_contusion, tag bw_ and its energy) hold a tag of their own now and
	;   end here too, so the last stun gives everything back, whatever its cause. Was: they gave weapons, turret and driving
	;   back at their own end, also while a longer stun ran; a rifle bullet through thin plate (stun 0 s) did so at once (B-2).
	;   One event for both parts, because a unit can hold only 255 events (N-793). Was: events robz_stun_half and robz_stun_over.
	;   Tag stopped1 = the halt of a near burst (full time); it ends in blast_damage_contusion.
	;   A new penetration row with a stun, a new crew_shock_time or a new blast_energy needs its tag in these lists.
	(define "robz_stun_release"
		; driving
		{if tagged "sh_2"
			else tagged "sh_3"
			else tagged "sh_5"
			else tagged "sh_6"
			else tagged "sh_8"
			else tagged "sh_9"
			else tagged "sh_10"
			else tagged "sh_12"
			else tagged "sh_15"
			else tagged "si_5"
			else tagged "si_6"
			else tagged "si_8"
			else tagged "si_9"
			else tagged "si_10"
			else tagged "ph_ptr"
			else tagged "ph_20mm"
			else tagged "ph_shell_minimum"
			else tagged "ph_shell_small_no_filler"
			else tagged "ph_shell_small_apcr"
			else tagged "ph_shell_small"
			else tagged "ph_shell_medium_no_filler"
			else tagged "ph_shell_medium_apcr"
			else tagged "ph_shell_medium"
			else tagged "ph_heat_small"
			else tagged "ph_shell_big_no_filler"
			else tagged "ph_shell_big_apcr"
			else tagged "ph_shell_big"
			else tagged "ph_heat_medium"
			else tagged "ph_shell_verybig"
			else tagged "ph_heat_big"
			else tagged "ph_shell_maximum"
			else tagged "ph_cumulative_charge"
			else tagged "ph_cumulative_tiny"
			else tagged "ph_cumulative_small"
			else tagged "ph_cumulative"
			else tagged "ph_cumulative_big"
			else tagged "stopped"
			{tags remove "stopped"}
			{if not tagged "stopped1"
				{if work "mover"
					{if not tagged "engine_brake"
						{if "engine_on"
							{if not "wheel_teared"
								{call "update_moveable"}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": all drive parts and wheels are tested. Was: {chassis_work 1}
							}
						}
					}
				}
			}
		}
		; weapons and turret
		{if tagged "st_2"
			else tagged "st_3"
			else tagged "st_5"
			else tagged "st_6"
			else tagged "st_8"
			else tagged "st_9"
			else tagged "st_10"
			else tagged "st_12"
			else tagged "st_15"
			else tagged "su_5"
			else tagged "su_6"
			else tagged "su_8"
			else tagged "su_9"
			else tagged "su_10"
			else tagged "sv_5"
			else tagged "sv_6"
			else tagged "sv_8"
			else tagged "sv_9"
			else tagged "sv_10"
			else tagged "pw_ptr"
			else tagged "pw_20mm"
			else tagged "pw_shell_minimum"
			else tagged "pw_shell_small_no_filler"
			else tagged "pw_shell_small_apcr"
			else tagged "pw_shell_small"
			else tagged "pw_shell_medium_no_filler"
			else tagged "pw_shell_medium_apcr"
			else tagged "pw_shell_medium"
			else tagged "pw_heat_small"
			else tagged "pw_shell_big_no_filler"
			else tagged "pw_shell_big_apcr"
			else tagged "pw_shell_big"
			else tagged "pw_heat_medium"
			else tagged "pw_shell_verybig"
			else tagged "pw_heat_big"
			else tagged "pw_shell_maximum"
			else tagged "pw_cumulative_charge"
			else tagged "pw_cumulative_tiny"
			else tagged "pw_cumulative_small"
			else tagged "pw_cumulative"
			else tagged "pw_cumulative_big"
			else tagged "pt_ptr"
			else tagged "pt_20mm"
			else tagged "pt_shell_minimum"
			else tagged "pt_shell_small_no_filler"
			else tagged "pt_shell_small_apcr"
			else tagged "pt_shell_small"
			else tagged "pt_shell_medium_no_filler"
			else tagged "pt_shell_medium_apcr"
			else tagged "pt_shell_medium"
			else tagged "pt_heat_small"
			else tagged "pt_shell_big_no_filler"
			else tagged "pt_shell_big_apcr"
			else tagged "pt_shell_big"
			else tagged "pt_heat_medium"
			else tagged "pt_shell_verybig"
			else tagged "pt_heat_big"
			else tagged "pt_shell_maximum"
			else tagged "pt_cumulative_charge"
			else tagged "pt_cumulative_tiny"
			else tagged "pt_cumulative_small"
			else tagged "pt_cumulative"
			else tagged "pt_cumulative_big"
			else tagged "bw_8"
			else tagged "bw_6"
			else tagged "bw_4"
			else tagged "bw_3"
			else tagged "bw_2"
			else
			{tags remove "robz_stun robz_wpn_off"}	; 2026-12-06 (job autosmoke): stun over (the weapons come back here)
                {if not tagged "gun_brake"
					; gunmodefix-20261128: was {if "gun_mode_unit"}, a variable test that is never true (it is a tag),
					; so after crew shock the gun always came back on "gun". Now a tag test, plus the
					; gun_mode_unit_art branch for SP guns, the same as tank.inc.
					{if tagged "gun_mode_unit"
						{if not tagged "gun_changing"
							{if "gun_mode"
								{weapon_work "gun1_2" 1}
								else
								{weapon_work "gun" 1}
							}
						}
						else tagged "gun_mode_unit_art"
						{if not tagged "gun_changing"
							{if "gun_mode"
								{weapon_work "gun1_2" 1}
								else
								{weapon_work "gun" 1}
							}
						}
						else
						{weapon_work "gun" 1}
					}
                }
                {if work "gun2" {if work "guns" {weapon_work "gun2" 1}}}{if not tagged "commander_down"{weapon_work "mgun" 1}}{weapon_work "mgun1" 1}{weapon_work "mgun2" 1}{weapon_work "mgun3" 1}	; 2026-12-22 owner: "some damaged components sometimes dont trigger the function problems": no gun2 or rack after a stun if the part is broken. Was: {weapon_work "gun2" 1}
                ; 2026-12-22: the shared check decides (update_turret), so a stuck turret stays stuck after a stun. Was: freed here when the turret
                ;   drive works, unless the tag turret_brake or turret_stopped_by_body was set (update_turret tests those parts).
                {if tagged "turr_jummed"
                	{tags remove "turr_jummed"}
                	{call "update_turret"}
                }
		}
	)
	{on "robz_stun_over"
		("robz_stun_release")
	}
	{on "transmission_break"
		; 2026-12-22 owner: "Make sure all armored cars have a transmission": the number 1 needs a real, working part, so
		;   a unit without a gearbox reports nothing and keeps moving (bug B-12). Was: {if work "transmission"
		{if work "transmission" 1
			{link_sound "transmission_break""vehicle/engine/transmission_break"}
			{if "transmission_destroyed"
				{components "transmission" destroy}
				{damage_report "transmission" "<c(FF1F00)>Transmission destroyed<c(FFFFFF)>"}
			else
				{components "transmission" break}
				{damage_report "transmission" "<c(FFFF00)>Transmission damaged<c(FFFFFF)>"}
			}
			{chassis_work 0}
			{if "engine_on"
				{if work "engine"
					{if "engine_running"
					{play_sound "transmission_break" 1}
					{delay 2 2
						{stop_sound "transmission_break"}
						{set "engine_running" 0}
						{if work "engine"
							{if not "internal_damage"
								{call "engine fullstop"}
							}
						}
					}
					}
				}
			}
		; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a broken transmission broken again: destroyed when the flag transmission_destroyed is set (alert, the flag came late), else 0.5 destroy.
		;   Was: nothing on a broken transmission (if work only).
		else broken "transmission" 1
		{if "transmission_destroyed"
			{con "ROBZ-ALERT robz_rb_flag_on_broken: transmission_destroyed was set on a transmission already broken, destroyed now, in general_scripts_defines.inc transmission_break"}
			{components "transmission" destroy}
			{damage_report "transmission" "<c(FF1F00)>Transmission destroyed<c(FFFFFF)>"}
			else
			("robz_rb" p(transmission) k(0.5) r(empty))
		}
		}
	}
	{on "crew_bail_timer"
		{delay 20
		{if not "internal_damage"
			{if not "turret_destroyed"
				{if not "fuel_fire"
					{if not "ammo_cooked"
						; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A1):
						;   select and repair come back only on a live vehicle: not knocked out (tag destroyed), not exploded or
						;   burnt out (able exploded). Was: both turned back on after 20 s also on a vehicle that died meanwhile.
						{if not tagged "destroyed"
							{if not able "exploded"
								; 2026-12-22 owner: "Do both, but we need better handling for no valid door" (job hullbail): a broken hull stays out of use until
								;   it is mended ({on repair} of tank.inc gives select back); repair is always allowed again. Was: select 1 on a broken hull too.
								{if work "body" {able select 1}}
								{able repaired 1}
								; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): select is back but no crew aboard after 20 s: grey Abandoned: Can Be Recrewed, once (robz_endstate.inc). Was: none
								{if work "body" ("robz_end_abandon_check")}	; 2026-12-22 (job hullbail): nobody can use a broken hull. Was: shown on it too
							}
						}
					}
				}
			}
		}
		}
	}
	; robz_guns_off, robz_guns_back: the weapon places of a vehicle with a broken hull. robz_guns_back is the end of a stun (robz_stun_release) with
	;   a test of the gun part and of the rack ("guns": Calliope, Tulip), so a weapon broken by itself stays off.
	;   e.g. ("robz_guns_off")
	(define "robz_guns_off"
		{weapon_work "gun" 0}{weapon_work "gun1_2" 0}{weapon_work "gun2" 0}{weapon_work "gun3" 0}
		{weapon_work "mgun" 0}{weapon_work "mgun1" 0}{weapon_work "mgun2" 0}{weapon_work "mgun3" 0}{weapon_work "mgun17" 0}{weapon_work "mgun18" 0}
		{weapon_work "flamer1" 0}{weapon_work "flamer2" 0}{weapon_work "flamer3" 0}{weapon_work "flamer4" 0}{weapon_work "flamer5" 0}
	)
	(define "robz_guns_back"
		{if work "gun"
			{if not tagged "gun_brake"
				{if tagged "gun_mode_unit"
					{if not tagged "gun_changing"
						{if "gun_mode"
							{weapon_work "gun1_2" 1}
							else
							{weapon_work "gun" 1}
						}
					}
					else tagged "gun_mode_unit_art"
					{if not tagged "gun_changing"
						{if "gun_mode"
							{weapon_work "gun1_2" 1}
							else
							{weapon_work "gun" 1}
						}
					}
					else
					{weapon_work "gun" 1}
				}
			}
		}
		{if work "gun2" {if work "guns" {weapon_work "gun2" 1}}}	; merge 2026-12-23: part gun2 tested too, as at the end of a stun (robz_stun_release). Was: only the rack
		{if not tagged "commander_down" {weapon_work "mgun" 1}}
		{weapon_work "mgun1" 1}{weapon_work "mgun2" 1}{weapon_work "mgun3" 1}
	)
	; 2026-12-22 owner: "Do both, but we need better handling for no valid door" (job hullbail): the hull is broken (red), the crew has to leave.
	;   Called by {on break} of the body, by the body break roll of a shell pierce (tank.inc), by {on repair} of the body, by
	;   {on operatable on} (vehicle.inc: somebody got into the broken vehicle) and by itself.
	;   Tag robz_hull_bail: on from the break to the mend. While somebody is aboard the guns are switched off again every 0.5 s (the
	;   end of a stun, a hatch or a gun change can give them back). Tag robz_hull_bail_out, 2 s after the break: from then on
	;   everybody aboard is also sent out every 0.5 s. crew_emit does nothing for a man whose doors are all blocked, so with no
	;   free door he waits inside, unable to fire, and gets out as soon as a door clears; an AS64 with the matching fix puts him
	;   on free ground beside the hull.
	;   Was: a call to a missing handler (see {on break}), or three tries 2, 4 and 6 s after a shell broke the hull.
	;   No new event name for the 255 limit (N-793): {on "rand_burn"}, called by nothing, is commented out below for it.
	;   The Goliath, which has no crew, overloads this with nothing (tank.inc sdkfz303).
	; ALERT robz_hull_bail_crew_left: somebody is aboard 22 s after the break, most likely behind blocked doors. They keep trying.
	{on "robz_hull_bail"
		{if work "body"
			{if tagged "robz_hull_bail"
				{tags remove "robz_hull_bail robz_hull_bail_out"}
				{if not tagged "destroyed" {able select 1}}	; merge 2026-12-23: a knocked-out vehicle stays unselectable (fault B-6, as in {on repair} of tank.inc). Was: {able select 1} always
				{if work "gun" {weapon_work "gun3" 1}}	; the places that the end of a stun does not know
				{weapon_work "mgun17" 1}{weapon_work "mgun18" 1}
				{weapon_work "flamer1" 1}{weapon_work "flamer2" 1}{weapon_work "flamer3" 1}{weapon_work "flamer4" 1}{weapon_work "flamer5" 1}
				{if tagged "robz_stun" else tagged "robz_wpn_off" else ("robz_guns_back")}	; in a stun its own end gives the guns back; merge 2026-12-23: robz_wpn_off = the stun of a pierce or a near burst. Was: only robz_stun tested
			}
			else not tagged "robz_hull_bail"
			{tags add "robz_hull_bail"}
			{able select 0}
			{reset_manual_control}
			{call "robz_asv_watch"}	; a pending auto smoke launch is dropped, as in crew_bail
			("robz_guns_off")
			{delay 0.5 "robz_hull_bail" {call "robz_hull_bail"}}
			{delay 2 "robz_hull_bail_out" {if tagged "robz_hull_bail" {tags add "robz_hull_bail_out"}}}
			{delay 22 "robz_hull_bail_late"
				{if tagged "robz_hull_bail" {if operatable {con "ROBZ-ALERT robz_hull_bail_crew_left: somebody aboard 22 s after the hull broke (blocked doors?), guns stay off and they keep trying, in general_scripts_defines.inc robz_hull_bail"}}}
			}
			else operatable
			("robz_guns_off")
			{if tagged "robz_hull_bail_out" {crew_emit}}
			{delay 0.5 "robz_hull_bail" {call "robz_hull_bail"}}
		}
	}
	{on "turret_destroyed"
		{if not "turret_destroyed"
			{call "notify_break"}
			{set "turret_destroyed" 1}
			{damage_report "turret" "component/turret_destroyed"}
			{components "turret" destroy}
			{spawn "tank_die_particle" "turret"}
			{able select 0}
			{able repaired 0}
			{tags add "destroyed"}
			{if operatable
				{reset_manual_control}
				; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the one knock-out line of robz_endstate.inc, part tag end, red Knocked Out: Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": no line when the vehicle already has its end line. Was: {damage_report "crew" "<c(FF1F00)>crew bailing<c(FFFFFF)>"}
				("robz_end_ko")
				{delay 2{crew_emit}{call "engine stop view"}{stop_sound "transmission_break"}}
				{delay 4{crew_emit}{call "engine stop view"}}
				{delay 6{crew_emit}{call "engine stop view"}}
			}
			; 2026-12-04 owner: "Fix the proven faults" (review leftovers 1): the knock-out ends as a wreck, as the tank.inc knock-outs (review
			;   fixes A4) and safety_fire.inc robz_fire_ko: mp_destroy 1 s after the last crew_emit (6 s). Was: tag destroyed
			;   only, no mp_destroy, so the hull stayed whole.
			; ALERT robz_turret_ko_crew_left: the crew is still aboard (operatable) when the wreck is made. Costs one test per
			;   turret knock-out.
			{delay 7
				{if operatable {con "ROBZ-ALERT robz_turret_ko_crew_left: crew still aboard 7 s after the turret knock-out, wreck made anyway, in general_scripts_defines.inc turret_destroyed"}}
				{call "mp_destroy"}
			}
		}
	}
	; crew_bail: {delay {call} {able} {if}}
	;   e.g. ("crew_bail")
	(define "crew_bail"
		{delay 4 2
			{call "notify_break"}
			{able select 0}
			{able repaired 0}
			{call "robz_asv_watch"}	; 2026-12-06 owner: "needs to be stopped if the tank bails or the hull becomes destroyed or damaged" (job autosmoke): the crew bails, a pending auto smoke launch is dropped (no handler on vehicles without launchers: nothing). Was: none
			{if operatable
				{reset_manual_control}
				; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the fire knock-out line of robz_endstate.inc, part tag end, orange Knocked Out: On Fire, Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": on a wreck only Wreck On Fire (part tag end_fire), on a vehicle already knocked out nothing. Was: {damage_report "crew" "<c(FF1F00)>crew bailing<c(FFFFFF)>"}
				("robz_end_fire")
				{delay 2{crew_emit}{call "engine stop view"}{stop_sound "transmission_break"}}
				{delay 4{crew_emit}{call "engine stop view"}}
				{delay 6{crew_emit}{call "engine stop view"}}
			}
		}
	)
	; fuel_leak_fire: {delay {call} {components}}
	;   %0 - {delay}, s
	;   %1 - {delay}, s
	;   e.g. ("fuel_leak_fire" args 3 3)
	(define "fuel_leak_fire"
		{delay %0 %1
			{call "fuel_fire"}
			{components "engine" break}
		}
	)
	; fuel_leak_explosion: {delay {spawn} {components} {damage_report} {if}}
	;   %0 - {delay}, s
	;   %1 - {delay}, s
	;   e.g. ("fuel_leak_explosion" args 15 5)
	(define "fuel_leak_explosion"
		{delay %0 %1
			{spawn "tank_fuel_die" "engine"}
			{components "engine" destroy}
			{damage_report "engine" "component/engine_destroyed"}
			{if rand 0.4 {call "cookoff"}}
		}
	)
	{on "fuel_leak"
		{if not "fuel_leak"
			{set "fuel_leak" 1}
			;{damage_report "engine" "component/fuel_leak"}
		}
		{if "fuel_leak"
			{if rand 1
				{if not "fuel_fire"
					{set "fuel_leak" 0}
					{if rand 0.5
						{kill_delay "fuel_fire"}
					}
					{if rand 0.6
						{delay 2.5 2.5 "fuel_fire"
            				{add_view	"smoke_dead_norm"	"burn_fire"	"FXfire1"}
							{view start "fuel_fire_smoke"}
							{call "engine stop view"}
							{set "fuel_fire" 1}
							;{damage_report "engine" "component/fuel_fire"}
							{if rand 0.25 ("fuel_leak_fire" args 3 3)
							else rand 0.25 ("fuel_leak_fire" args 6 5)
							else rand 0.25 ("fuel_leak_fire" args 8 3)
							else ("fuel_leak_fire" args 12 3)
							}
						}
					else
						{delay 2.5 2.5 "fuel_fire"
							("crew_bail")
							{tags add "destroyed"}
							{set "fuel_leak" 1}
							{view start "fuel_fire"}
							{set "fuel_fire" 1}
							{components "engine" break}
							{if rand 0.25 ("fuel_leak_explosion" args 15 5)
							else rand 0.25 ("fuel_leak_explosion" args 35 10)
							else rand 0.25 ("fuel_leak_explosion" args 48 17)
							else rand 0.25 ("fuel_leak_explosion" args 63 18)
							}
							{delay 300 50
								{view stop "fuel_fire"}
								{view start "fuel_fire_smoke"}
							}
						}
					}
				}
			}
		}
	}
	; burn_fire_rng: {delay {call} {view} {if}}
	;   %0 - {delay}, s
	;   %1 - {delay}, s
	;   e.g. ("burn_fire_rng" args 3 3)
	(define "burn_fire_rng"
		{delay %0 %1
			{call "fuel_fire_2"}
			{view start "fuel_fire"}
			{call "random_fuel_explosion"}
			{if rand 0.2 {delay 4 4 {view start "burn_fire"}}
			else rand 0.2 {delay 8 5 {view start "burn_fire"}}
			else rand 0.2 {delay 15 7 {view start "burn_fire"}}
			else rand 0.2 {delay 24 12 {view start "burn_fire"}}
			else rand 0.2 {delay 36 24 {view start "burn_fire"}}
			}
		}
	)
	; fuel_fire_rng: {delay {call} {view} {if}}
	;   %0 - {delay}, s
	;   %1 - {delay}, s
	;   e.g. ("fuel_fire_rng" args 3 3)
	(define "fuel_fire_rng"
		{delay %0 %1
			{call "fuel_fire_2"}
			{view start "burn_fire"}
			{call "random_fuel_explosion"}
			{if rand 0.2 {delay 4 4 {view start "fuel_fire"}}
			else rand 0.2 {delay 8 5 {view start "fuel_fire"}}
			else rand 0.2 {delay 15 7 {view start "fuel_fire"}}
			else rand 0.2 {delay 24 12 {view start "fuel_fire"}}
			else rand 0.2 {delay 36 24 {view start "fuel_fire"}}
			}
		}
	)
	{on "fuel_fire"
	{if rand 0.5
		{if rand 0.2 ("burn_fire_rng" args 3 3)
		else rand 0.2 ("burn_fire_rng" args 6 5)
		else rand 0.2 ("burn_fire_rng" args 8 3)
		else rand 0.2 ("burn_fire_rng" args 12 3)
		else
			{delay 73 18 ;45-63-81
				{view stop "fuel_fire_smoke"}
			}
		}
	else
		{if rand 0.2 ("fuel_fire_rng" args 3 3)
		else rand 0.2 ("fuel_fire_rng" args 6 5)
		else rand 0.2 ("fuel_fire_rng" args 8 3)
		else rand 0.2 ("fuel_fire_rng" args 12 3)
		else
			{delay 73 18 ;45-63-81
				{view stop "fuel_fire_smoke"}
			}
		}
	}
	}
	; random_fuel_explosion: {delay {if}}
	;   %0 - {delay}, s
	;   %1 - {delay}, s
	;   e.g. ("random_fuel_explosion" args 4 4)
	(define "random_fuel_explosion"
		{delay %0 %1
			{if rand 0.25 {delay 4 4 {spawn "tank_fuel_die" "engine"}{components "engine" destroy}{damage_report "engine" "component/engine_destroyed"}}
				{if rand 0.4 {call "tank_type_ammo_check"}}
			else rand 0.25 {delay 8 5 {spawn "tank_fuel_die" "engine"}{components "engine" destroy}{damage_report "engine" "component/engine_destroyed"}}
				{if rand 0.4 {call "tank_type_ammo_check"}}
			else rand 0.25 {delay 15 7 {spawn "tank_fuel_die" "engine"}{components "engine" destroy}{damage_report "engine" "component/engine_destroyed"}}
				{if rand 0.4 {call "tank_type_ammo_check"}}
			else rand 0.25 {delay 24 12 {spawn "tank_fuel_die" "engine"}{components "engine" destroy}{damage_report "engine" "component/engine_destroyed"}}
				{if rand 0.4 {call "tank_type_ammo_check"}}
			else rand 0.25 {delay 36 24 {spawn "tank_fuel_die" "engine"}{components "engine" destroy}{damage_report "engine" "component/engine_destroyed"}}
				{if rand 0.4 {call "tank_type_ammo_check"}}
			}
		}
	)
	{on "random_fuel_explosion"
		{if rand 0.3 ("random_fuel_explosion" args 4 4)
		else rand 0.3 ("random_fuel_explosion" args 10 7)
		else rand 0.3 ("random_fuel_explosion" args 13 6)
		}
	}
	{on "fuel_fire_2"
		{call "burn_emit"}
		("crew_bail")
		{tags add "destroyed"}
		; 2026-12-04 owner: "Fix the proven faults" (review leftovers 1): the fire knock-out ends as a wreck, as the tank.inc knock-outs (review
		;   fixes A4): mp_destroy 1 s after the last crew_emit. crew_bail starts after 2-6 s and emits at +2, +4, +6, so
		;   the last emit comes at 12 s at most: 13 s here. Was: tag destroyed only, no mp_destroy.
		; ALERT robz_fuel_fire_ko_crew_left: the crew is still aboard (operatable) when the wreck is made. Costs one test
		;   per fire knock-out.
		{delay 13
			{if operatable {con "ROBZ-ALERT robz_fuel_fire_ko_crew_left: crew still aboard 13 s after the fire knock-out, wreck made anyway, in general_scripts_defines.inc fuel_fire_2"}}
			{call "mp_destroy"}
		}
		{set "fuel_leak" 1}
		{delay 300 50
			{if rand 0.5
				{view stop "fuel_fire"}
				{delay 20 4 {view stop "burn_fire"}}
			else
				{view stop "burn_fire"}
				{delay 20 4 {view stop "fuel_fire"}}
			}
			{view start "fuel_fire_smoke"}
		}
	}
	; small_expl_rand_cookoff: {if {spawn}}
	;   e.g. ("small_expl_rand_cookoff")
	(define "small_expl_rand_cookoff"
		{if rand 0.5
			{spawn "tank_small_ammo_explosion" "FXfire3"}
		else
			{spawn "fire_cooking_explosion" "FXfire3"}
		}
	)
	{on "cookoff_hatch"
		{if not "ammo_cooked"
			{call "notify_break"}
			{link_sound "cook_off"	"detonation/cook_off"}
			{link_sound "burnup_ammo" "detonation/burnup_ammo"}
			{link_sound "fire" "fire/fire"}
			{set "ammo_cooked" 1}
			; 2026-12-04 owner: "Yes, tanks too" (job cookoff Build 2, slow cook-off: "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."):
			;   the shares and the propellant band are kept before the box is cleared (robz_cookoff.inc robz_ck_snap). Was: none.
			{call "robz_ck_snap"}
			{clear_inventory}
			{kill_crew}
			{damage_report "ammo" "<c(FF8C00)>Ammunition on fire<c(FFFFFF)>"}
			{able select 0}
			{able repaired 0}
			{tags add "destroyed"}
			; 2026-12-11 owner: "breach box should be a gun component": the breech is part gun, so a damaged gun lets the barrel smoke and burn. Was:
			;{if not work "gun_breech"
			{if not work "gun"
				{view start "smoke_cook_barrelsmoke"}
				{view start "smoke_cook_barrelfire"}
			}
			{if rand 0.5
				{fire radius 4 time 20 heating 0.2}
				{if rand 0.35  {view start "smoke4_7"} {play_sound "cook_off" 1} ;start cooking FX, hatch
				else rand 0.30 {view start "smoke_cook_high_1a"} {play_sound "cook_off" 1} {play_sound "burnup_ammo" 1}
				else	       {view start "smoke_cook_high_1b"} {play_sound "cook_off" 1} {play_sound "burnup_ammo" 1}
				}
				{if rand 0.5
					{view start "smoke4_3"}
					{delay 2 {view stop "smoke4_3"}}
				}
				{if rand 0.3 {spawn "tank_small_ammo_explosion" "FXfire3"}}
				{if rand 0.3 ("small_expl_rand_cookoff")}
				;{play_sound "cook_off" 1} ;cook off sound
				{if rand 0.5
					{view start "smoke4_turret"} ;start cooking FX, turret ring
					{set "turret_flame" 1}
				}

				{delay 8 3 ("small_expl_rand_cookoff")}
				{delay 15 5
					{view stop "smoke4_7"} ;stop cooking FX, hatch
					{view stop "smoke_cook_high_1a"}
					{view stop "smoke_cook_high_1b"}
					{view stop "smoke4_turret"} ;stop cooking FX, turret ring
					{view stop "smoke_cook_barrelfire"}
					{view start "smoke4_5"} ;start after fire FX, hatch
					{if "turret_flame"
						{view stop "smoke4_turret"} ;stop cooking FX, turret ring
						{view start "smoke4_15"} ;start smoke FX, turret ring
					}
					{stop_sound "burnup_ammo"}
					{stop_sound "cook_off"} ;stop cook off sound
					{delay 6 3 ("small_expl_rand_cookoff")}
					{delay 9
						{view start "smoke4_9"} ;start after smoke FX, hatch
					}
				}
				{delay 250
	  				{view stop "smoke4_9"} ;stop after smoke FX, hatch
					{view start"smoke4_13"} ; start slight smoke FX, hatch
					; 2026-12-04 owner: "Yes, tanks too" (job cookoff Build 2, slow cook-off: "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."): the slow tail starts (robz_cookoff.inc robz_ck_tail). Was: none.
					{call "robz_ck_tail"}
				}
			else ;-----------------------------------------------------------------------
				{if rand 0.33 {view start "smoke_cook_med_1a"}
				else rand 0.33 {view start "smoke_cook_med_1b"}
				else	       {view start "smoke_cook_med_1c"}
				}
				{fire radius 4 time 30 heating 0.2}
				{play_sound "fire" 1}
				{if rand 0.5
					{view start "smoke4_3"}
					{delay 2 {view stop "smoke4_3"}}
				}
				{if rand 0.5
					{view start "smoke4_turret"} ;start cooking FX, turret ring
					{set "turret_flame" 1}
				}

				{if rand 0.25{set "med-high-cook" 1}{delay 4 4{call "med-high-cook"}}
				else rand 0.25{set "med-high-cook" 1}{delay 6 5{call "med-high-cook"}}
				else rand 0.25{set "med-high-cook" 1}{delay 10 3{call "med-high-cook"}}
				else rand 0.25{set "med-high-cook" 1}{delay 17 3{call "med-high-cook"}}
				}
				{if not "med-high-cook"
					{delay 30 5
						{stop_sound "fire"}
						{view stop "smoke_cook_med_1a"}
						{view stop "smoke_cook_med_1b"}
						{view stop "smoke_cook_med_1c"}
						{view stop "smoke4_turret"} ;stop cooking FX, turret ring
						{view stop "smoke_cook_barrelfire"}
						{view start "smoke4_9"} ;start after smoke FX, hatch
						{if "turret_flame"
							{view stop "smoke4_turret"} ;stop cooking FX, turret ring
							{view start "smoke4_15"} ;start smoke FX, turret ring
						}
						;{stop_sound "burnup_ammo"}
						;{stop_sound "cook_off"} ;stop cook off sound
						{delay 6 3 ("small_expl_rand_cookoff")}
					}
					{delay 250
	  					{view stop "smoke4_9"} ;stop after smoke FX, hatch
						{view start"smoke4_13"} ; start slight smoke FX, hatch
						; 2026-12-04 owner: "Yes, tanks too" (job cookoff Build 2, slow cook-off: "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."): the slow tail starts (robz_cookoff.inc robz_ck_tail). Was: none.
						{call "robz_ck_tail"}
					}
				}
			}
		}
	}
	{on "med-high-cook" ;---------------------------------------------------------
	{if "med-high-cook"
	    {if rand 0.3 {stop_sound "fire"}{call "explosion"}
	    else
		{if rand 0.35  {view start "smoke4_7"} {play_sound "cook_off" 1} ;start cooking FX, hatch
		else rand 0.30 {view start "smoke_cook_high_1a"} {play_sound "cook_off" 1} {play_sound "burnup_ammo" 1}
		else	       {view start "smoke_cook_high_1b"} {play_sound "cook_off" 1} {play_sound "burnup_ammo" 1}
		}

		{stop_sound "fire"}
		{view stop "smoke_cook_med_1a"}
		{view stop "smoke_cook_med_1b"}
		{view stop "smoke_cook_med_1c"}
		{if rand 0.5
			{view start "smoke4_3"}
			{delay 2 {view stop "smoke4_3"}}
		}
		{if rand 0.4 ("small_expl_rand_cookoff")}
		{if rand 0.5
			{view start "smoke4_turret"} ;start cooking FX, turret ring
			{set "turret_flame" 1}
		}
		{if rand 0.3 {delay 6 3 ("small_expl_rand_cookoff")}}
		{if rand 0.3 {delay 8 3 ("small_expl_rand_cookoff")}}
		{delay 12 4
			{view stop "smoke4_7"} ;stop cooking FX, hatch
			{view stop "smoke_cook_high_1a"}
			{view stop "smoke_cook_high_1b"}
			{view stop "smoke4_turret"} ;stop cooking FX, turret ring
			{view stop "smoke_cook_barrelfire"}
			{view start "smoke4_5"} ;start after fire FX, hatch
			{if "turret_flame"
				{view stop "smoke4_turret"} ;stop cooking FX, turret ring
				{view start "smoke4_15"} ;start smoke FX, turret ring
			}
			{stop_sound "burnup_ammo"}
			{stop_sound "cook_off"} ;stop cook off sound
			{delay 6 3 ("small_expl_rand_cookoff")}
			{delay 9
				{view start "smoke4_9"} ;start after smoke FX, hatch
			}
		}
		{delay 250
	  		{view stop "smoke4_9"} ;stop after smoke FX, hatch
			{view start"smoke4_13"} ; start slight smoke FX, hatch
			; 2026-12-04 owner: "Yes, tanks too" (job cookoff Build 2, slow cook-off: "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."): the slow tail starts (robz_cookoff.inc robz_ck_tail). Was: none.
			{call "robz_ck_tail"}
		}
	    }
	else ;-----------------------------------------------------------
		{delay 30 5
			{stop_sound "fire"}
			{view stop "smoke_cook_med_1a"}
			{view stop "smoke_cook_med_1b"}
			{view stop "smoke_cook_med_1c"}
			{view stop "smoke4_turret"} ;stop cooking FX, turret ring
			{view stop "smoke_cook_barrelfire"}
			{view start "smoke4_9"} ;start after smoke FX, hatch
			{if "turret_flame"
				{view stop "smoke4_turret"} ;stop cooking FX, turret ring
				{view start "smoke4_15"} ;start smoke FX, turret ring
			}
			;{stop_sound "burnup_ammo"}
			;{stop_sound "cook_off"} ;stop cook off sound
			{delay 6 3 ("small_expl_rand_cookoff")}
		}
		{delay 250
	  		{view stop "smoke4_9"} ;stop after smoke FX, hatch
			{view start"smoke4_13"} ; start slight smoke FX, hatch
			; 2026-12-04 owner: "Yes, tanks too" (job cookoff Build 2, slow cook-off: "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."): the slow tail starts (robz_cookoff.inc robz_ck_tail). Was: none.
			{call "robz_ck_tail"}
		}
	}
	}
	; smoke4_17: {delay {view} {delay}}
	;   %0 - {delay}, s
	;   %1 - {delay}, s
	;   e.g. ("smoke4_17" args 3 3)
	(define "smoke4_17"
		{delay %0 %1
			{view start "smoke4_17"}
			{view stop "smoke4_16"}
			{delay 1 0.5
				{view stop "smoke4_17"}
				{call "cookoff_hatch"}
				{call "engine stop view"}
			}
		}
	)
	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode): the gate before
	;   cookoff. Below it (robz_nx_check, vehicle.inc) the vehicle burns out (robz_nx_burnout): no cook-off FX,
	;   no explosion. Above it the old handler runs unchanged, renamed robz_nx_cookoff. Was: the old handler for every caller.
	;   Callers: pre_cookoff_call and the fuel fire chain (fuel_leak_explosion, rand 0.4): owner: "Fuel tanks should themselves not cause a fire for now. Engine fires are fine", answer 2 "Shells too".
	{on "cookoff"
		("robz_nx_check")
		{if tagged "nx_ok"
			{call "robz_nx_cookoff"}
			else
			{call "robz_nx_burnout"}
		}
	}
	{on "robz_nx_cookoff"
		{if not "ammo_cooked"
			{view start "smoke4_16"}
			{call "burn_emit"}
			("crew_bail")
			{set "internal_fire" 1}
			{if rand 0.2 {kill_crew}{spawn "tank_small_ammo_explosion" "FXfire3"}}
			{if rand 0.2
				{if rand 0.4 {spawn "tank_small_ammo_explosion" "FXfire3"}}
				{fire radius 5 time 24 heating 0.3}
				{call "engine stop view"}
				{set "ammo_cooked" 1}
				{kill_crew}
				{able select 0}
				{able repaired 0}
				; 2026-12-04 owner: "Yes, tanks too" (job cookoff Build 2, slow cook-off: "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."): snapshot before the clear (robz_ck_snap). Was: none.
				{call "robz_ck_snap"}
				{clear_inventory}
				{call "notify_break"}
				{tags add "destroyed"}
				{view start "smoke4_turret2"} ;start high flame FX, turret ring
				{view start "smoke_cook_med_1a"} ;start medium flame FX, hatch
				{delay 24
					{view stop "smoke_cook_med_1a"} ;stop medium flame FX, hatch
					{view start "smoke4_15"} ;start smoke FX, turret ring
				}
				; 2026-12-04 owner: "Yes, tanks too" (job cookoff Build 2, slow cook-off: "they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general."):
				;   the slow tail at 250 s, as the smoke steps of cookoff_hatch (robz_cookoff.inc robz_ck_tail). Was: none.
				{delay 250 {call "robz_ck_tail"}}
			else rand 0.5
				{call "cookoff_hatch"}
				{call "engine stop view"}
			else
				{if rand 0.5
					{view start "smoke_hatch_hit"}
				}
				{if rand 0.33 ("smoke4_17" args 3 3) ;0-3-6
				else rand 0.33 ("smoke4_17" args 4 2) ;2-4-6
				else ("smoke4_17" args 6 1)		;5-6-7
				}
			}
		}
	}
	; small_expl: {delay {spawn}}
	;   %0 - {delay}, s
	;   %1 - {delay}, s
	;   e.g. ("small_expl" args %2 0.1)
	(define "small_expl"
		{delay %0 %1
			{spawn "tank_small_ammo_explosion" "FXfire3"}
	)
	; small_expl_script: {if} {delay} x4
	;   %0 - {delay}, s
	;   %1 - {delay}, s
	;   %2 - {delay}, s via "small_expl"
	;   e.g. ("small_expl_script" args 1 1 1)
	(define "small_expl_script"
			{if rand 0.25
				{delay %0 %1
					("small_expl" args %2 0.1)
					("small_expl" args 1.5 0.1)
					("small_expl" args 1.8 0.1)
					("small_expl" args 2.5 0.1)
					("small_expl" args 2.7 0.1)
					("small_expl" args 2.9 0.1)
					("small_expl" args 3.1 0.1)
					("small_expl" args 3.3 0.1)
					{call "explosion"} }}}}}}}}
				}
			else rand 0.25
				{delay %0 %1
					("small_expl" args %2 0.1)
					("small_expl" args 0.3 0.1)
					("small_expl" args 0.8 0.1)
					("small_expl" args 1.0 0)
					("small_expl" args 0.2 0)
					("small_expl" args 0.3 0)
					("small_expl" args 0.2 0)
					("small_expl" args 0.1 0)
					("small_expl" args 0.1 0)
					("small_expl" args 0.1 0)
					{call "explosion"} }}}}}}}}}}
				}
			else rand 0.25
				{delay %0 %1
					("small_expl" args %2 0.1)
					("small_expl" args 0.3 0.1)
					("small_expl" args 0.5 0.1)
					("small_expl" args 0.4 0.1)
					{call "explosion"} }}}}
				}
			else rand 0.25
				{delay %0 %1
					("small_expl" args %2 0.1)
					("small_expl" args 0.2 0.1)
					("small_expl" args 0.1 0.1)
					("small_expl" args 0.1 0.1)
					{call "explosion"} }}}}
				}
			else
				{delay 5 1
					{call "explosion"}
				}
			}
	)
	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode): the gate before
	;   pre_explosion. Below it (robz_nx_check, vehicle.inc) the vehicle burns out (robz_nx_burnout): no cook-off FX,
	;   no explosion. Above it the old handler runs unchanged, renamed robz_nx_pre_explosion. Was: the old handler for every caller.
	; ALERT robz_nx_big_load_untagged: an instant explosion was asked (fill over 1.2 x the class reference) for a vehicle
	;   that is not marked as a shell carrier: check its def tag (robz_he_load). It burns out. Expected for heavy 20-25 mm
	;   loads (csaba39m, panhard_rom). Costs one tag test per refused sequence.
	{on "pre_explosion"
		("robz_nx_check")
		{if tagged "nx_ok"
			; 2026-12-05 owner: "do the ammunition reload rework if it still needs done" (job ammorework): an ammunition fire over
			;   the gate goes to the one outcome roll (safety_fire.inc robz_af_start); once rolled (tag af_roll), a later call
			;   (the old small-round or spall line on the burning wreck) does nothing. Was: {call "robz_nx_pre_explosion"}.
			{if tagged "af_roll" else {call "robz_af_start"}}
			else
			{if tagged "instant_explosion"
				{con "ROBZ-ALERT robz_nx_big_load_untagged: an instant explosion was asked for a vehicle not marked as a shell carrier, it burns out, check its def tag, in general_scripts_defines.inc pre_explosion"}
			}
			{call "robz_nx_burnout"}
		}
	}
	{on "robz_nx_pre_explosion"
	    {if tagged "instant_explosion"
		{call "explosion"}
	    else
		{if rand 0.6
		    {if rand 0.33
			{if rand 0.2 {spawn "tank_small_ammo_explosion" "FXfire3"}}
			{fire radius 4 time 4 heating 0.2}
			{call "notify_break"}
			{damage_report "ammo" "<c(FF8C00)>Ammunition on fire<c(FFFFFF)>"}
			{link_sound "cook_off"	"detonation/cook_off"}
			{link_sound "burnup_ammo" "detonation/burnup_ammo"}
			{link_sound "fire" "fire/fire"}
			{kill_crew}
			{view start "smoke_hatch_hit"}
			{if rand 0.5 {view start "smoke4_9"}}
			{delay 1.5 1
				{play_sound "fire" 1}
				{if rand 0.33 {view start "smoke_cook_med_1a"}
				else rand 0.33 {view start "smoke_cook_med_1b"}
				else {view start "smoke_cook_med_1c"}}
				{delay 1.5 0.5
					{stop_sound "fire"}
					{play_sound "cook_off" 1}
					{if rand 0.4 {delay 0.5 0.5 {view start "smoke4_turret"}}}
					{view stop "smoke_cook_med_1a"}
					{view stop "smoke_cook_med_1b"}
					{view stop "smoke_cook_med_1c"}
					{view start "smoke4_7"}
					{delay 1.5 0.5
						{play_sound "burnup_ammo" 1}
						{view stop "smoke4_7"}
						{view start "smoke_cook_high_1b"}
						{delay 1.5 0.5
							{stop_sound "cook_off"}
							{stop_sound "burnup_ammo"}
							{call "explosion"}
						}
					}
				}
			}
		    else rand 0.33
			{if rand 0.2 {spawn "tank_small_ammo_explosion" "FXfire3"}}
			{fire radius 4 time 4 heating 0.2}
			{call "notify_break"}
			{damage_report "ammo" "<c(FF8C00)>Ammunition on fire<c(FFFFFF)>"}
			{link_sound "cook_off"	"detonation/cook_off"}
			{link_sound "burnup_ammo" "detonation/burnup_ammo"}
			{link_sound "fire" "fire/fire"}
			{kill_crew}
			{view start "smoke_hatch_hit"}
			{if rand 0.5 {view start "smoke4_9"}}
			{if rand 0.1 ("small_expl_script" args 3 1 0.1)
			else rand 0.1 ("small_expl_script" args 1 1 0.4)
			else rand 0.1 ("small_expl_script" args 3 1 0.7)
			else rand 0.1 ("small_expl_script" args 1 1 1)
			else rand 0.1 ("small_expl_script" args 3 1 1.2)

			else rand 0.1 ("small_expl_script" args 1 1 0.1)
			else rand 0.1 ("small_expl_script" args 3 1 0.4)
			else rand 0.1 ("small_expl_script" args 1 1 0.7)
			else rand 0.1 ("small_expl_script" args 3 1 1)
			else rand 0.1 ("small_expl_script" args 1 1 1.2)
			}
			{delay 1.5 1
				{play_sound "fire" 1}
				{if rand 0.33 {view start "smoke_cook_med_1a"}
				else rand 0.33 {view start "smoke_cook_med_1b"}
				else {view start "smoke_cook_med_1c"}}
				{delay 1.5 0.5
					{stop_sound "fire"}
					{play_sound "cook_off" 1}
					{if rand 0.4 {delay 0.5 0.5 {view start "smoke4_turret"}}}
					{view stop "smoke_cook_med_1a"}
					{view stop "smoke_cook_med_1b"}
					{view stop "smoke_cook_med_1c"}
					{view start "smoke4_7"}
					{delay 1.5 0.5
						{play_sound "burnup_ammo" 1}
						{view stop "smoke4_7"}
						{view start "smoke_cook_high_1b"}
						{delay 1.5 0.5
							{stop_sound "cook_off"}
							{stop_sound "burnup_ammo"}
							{call "explosion"}
						}
					}
				}
			}
		   else
			{if rand 0.4 {spawn "tank_small_ammo_explosion" "FXfire3"}}
			{call "notify_break"}
			{kill_crew}
			{view start "smoke_hatch_hit"}
			{if rand 0.5 {view start "smoke4_9"}}
			{if rand 0.1 ("small_expl_script" args 3 1 0.1)
			else rand 0.1 ("small_expl_script" args 1 1 0.4)
			else rand 0.1 ("small_expl_script" args 3 1 0.7)
			else rand 0.1 ("small_expl_script" args 1 1 1)
			else rand 0.1 ("small_expl_script" args 3 1 1.2)

			else rand 0.1 ("small_expl_script" args 1 1 0.1)
			else rand 0.1 ("small_expl_script" args 3 1 0.4)
			else rand 0.1 ("small_expl_script" args 1 1 0.7)
			else rand 0.1 ("small_expl_script" args 3 1 1)
			else rand 0.1 ("small_expl_script" args 1 1 1.2)
			else {call "explosion"}
			}
                    }
		else
			{call "explosion"}
		}
	    }
	}
	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" (job noexplode): the gate before
	;   pre_cookoff_call. Below it (robz_nx_check, vehicle.inc) the vehicle burns out (robz_nx_burnout): no cook-off FX,
	;   no explosion. Above it the old handler runs unchanged, renamed robz_nx_pre_cookoff_call. Was: the old handler for every caller.
	{on "pre_cookoff_call"
		("robz_nx_check")
		{if tagged "nx_ok"
			; 2026-12-05 owner: "do the ammunition reload rework if it still needs done" (job ammorework): an ammunition fire over
			;   the gate goes to the one outcome roll (safety_fire.inc robz_af_start); once rolled (tag af_roll), a later call
			;   (the old small-round or spall line on the burning wreck) does nothing. Was: {call "robz_nx_pre_cookoff_call"}.
			{if tagged "af_roll" else {call "robz_af_start"}}
			else
			{call "robz_nx_burnout"}
		}
	}
	{on "robz_nx_pre_cookoff_call"
		{if tagged "instant_explosion"
			{call "explosion"}
		else rand 0.6
			{if not "turret_teared"
				{call "cookoff"}
			else
				{if tagged "ammo_overload"
					{call "pre_explosion"}
				else
					{call "explosion"}
				}
			}
		else
			{if tagged "ammo_overload"
				{call "pre_explosion"}
			else
				{call "explosion"}
			}
		}
	}
	; ammunition_check: {if {tags} {call} {if}}
	;   ammo - {if}, [?]
	;   e.g. ("ammunition_check" ammo(250))
	(define "ammunition_check"
		{if explosive_amount (* %ammo 1.25)	;>125%
			{tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}
		else explosive_amount %ammo		;>100%
			{tags add "ammo_overload"}{call "pre_cookoff_call"}
		else explosive_amount (* %ammo 0.9)	;>90%
			; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"
			;   (fault B-3): the fire is asked for in both halves. Was: the call stood inside the else, half of the fires did nothing
			{if rand 0.5 {tags add "ammo_overload"} else {tags add "ammo_normal_load"}}{call "pre_cookoff_call"}
		else explosive_amount (* %ammo 0.5)	;>50%
			{tags add "ammo_normal_load"}{call "pre_cookoff_call"}
		else explosive_amount (* %ammo 0.15)	;>15%
			{call "pre_cookoff_call"}
		else explosive_amount (* %ammo 0)	;>0%
		}
	)
	{on "tank_type_ammo_check"
		{if "light_tank"
			("ammunition_check" ammo(250))
		else "medium_tank"
			("ammunition_check" ammo(290))
		else "heavy_tank"
			("ammunition_check" ammo(340))
		else
			("ammunition_check" ammo(250))
		}
	}
	; ammunition_loads: {if {if}}
	;   ammo - {if}, [?]
	;   rand - {if}, [?]
	;   e.g. ("ammunition_loads" rand(0.20) ammo(250))
	(define "ammunition_loads"
		{if explosive_amount (* %ammo 2.00)	;>200%
			{if rand (* %rand 5.0){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.90)	;>190%
			{if rand (* %rand 4.64){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.80)	;>180%
			{if rand (* %rand 4.31){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.70)	;>170%
			{if rand (* %rand 3.98){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.50)	;>150%
			{if rand (* %rand 3.65){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.40)	;>140%
			{if rand (* %rand 3.32){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.30)	;>130%
			{if rand (* %rand 2.99){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.20)	;>120%
			{if rand (* %rand 2.66){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.10)	;>110%
			{if rand (* %rand 2.33){tags add "ammo_overload"}{call "pre_cookoff_call"}}
		else explosive_amount %ammo		;>100%
			{if rand (* %rand 2.0){tags add "ammo_overload"}{call "pre_cookoff_call"}}
		else explosive_amount (* %ammo 0.90)	;>90%
			; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"
			;   (fault B-3): the fire is asked for in both halves, so the chance rises evenly: x 1.64, 1.80, 2.00.
			;   Was: the call stood inside the else, half of the fires did nothing (x 0.90, less than a box at 30 percent)
			{if rand (* %rand 1.80){if rand 0.5 {tags add "ammo_overload"} else {tags add "ammo_normal_load"}}{call "pre_cookoff_call"}}
		else explosive_amount (* %ammo 0.80)	;>80%
			{if rand (* %rand 1.64){tags add "ammo_normal_load"}{call "pre_cookoff_call"}}
		else explosive_amount (* %ammo 0.70)	;>70%
			{if rand (* %rand 1.48){tags add "ammo_normal_load"}{call "pre_cookoff_call"}}
		else explosive_amount (* %ammo 0.60)	;>60%
			{if rand (* %rand 1.32){tags add "ammo_normal_load"}{call "pre_cookoff_call"}}
		else explosive_amount (* %ammo 0.50)	;>50%
			{if rand (* %rand 1.16){tags add "ammo_normal_load"}{call "pre_cookoff_call"}}
		else explosive_amount (* %ammo 0.25)	;>25%
			{if rand (* %rand 1.0){call "pre_cookoff_call"}}
		else explosive_amount (* %ammo 0.15)	;>15%
			{if rand (* %rand 0.75){call "pre_cookoff_call"}}
		else explosive_amount (* %ammo 0)	;>0%
			{if rand (* %rand 0){call "pre_cookoff_call"}}
		}
	)
	; ammunition_loads_spall: {if {if}}
	;   ammo - {if}, [?]
	;   rand - {if}, [?]
	;   e.g. ("ammunition_loads_spall" rand(0.10) ammo(360))
	(define "ammunition_loads_spall"
		{if explosive_amount (* %ammo 2.25)	;>225%
			{if rand (* %rand 5.0){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 2.00)	;>200%
			{if rand (* %rand 4.0){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.90)	;>190%
			{if rand (* %rand 3.96){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.80)	;>180%
			{if rand (* %rand 3.82){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.70)	;>170%
			{if rand (* %rand 3.68){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.50)	;>150%
			{if rand (* %rand 3.54){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.40)	;>140%
			{if rand (* %rand 3.4){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.30)	;>130%
			{if rand (* %rand 3.26){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.20)	;>120%
			{if rand (* %rand 3.12){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 1.10)	;>110%
			{if rand (* %rand 2.98){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount %ammo		;>100%
			{if rand (* %rand 2.7){tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}}
		else explosive_amount (* %ammo 0.90)	;>90%
			{if rand (* %rand 2.56){tags add "ammo_overload"}
				{if rand 0.6{tags add "instant_explosion"}{call "pre_explosion"}
				else{call "pre_cookoff_call"}}}
		else explosive_amount (* %ammo 0.80)	;>80%
			{if rand (* %rand 2.42){if rand 0.5{tags add "ammo_overload"}{call "pre_cookoff_call"}
				else{if rand 0.6{tags add "ammo_overload"}{tags add "instant_explosion"}{call "pre_explosion"}
					else{tags add "ammo_normal_load"}{call "pre_cookoff_call"}}}}
		else explosive_amount (* %ammo 0.70)	;>70%
			{if rand (* %rand 2.28){tags add "ammo_normal_load"}
				{if rand 0.6{tags add "instant_explosion"}{call "pre_explosion"}
				else{call "pre_cookoff_call"}}}
		else explosive_amount (* %ammo 0.60)	;>60%
			{if rand (* %rand 2.14){tags add "ammo_normal_load"}
				{if rand 0.6{tags add "instant_explosion"}{call "pre_explosion"}
				else{call "pre_cookoff_call"}}}
		else explosive_amount (* %ammo 0.50)	;>50%
			{if rand (* %rand 2.0){tags add "ammo_normal_load"}
				{if rand 0.4{tags add "instant_explosion"}{call "pre_explosion"}
				else{call "pre_cookoff_call"}}}
		else explosive_amount (* %ammo 0.25)	;>25%
			{if rand (* %rand 1.5){call "pre_cookoff_call"}}
		else explosive_amount (* %ammo 0.15)	;>15%
			{if rand (* %rand 1.0){call "pre_cookoff_call"}}
		else explosive_amount (* %ammo 0)	;>0%
			{if rand (* %rand 0){call "pre_cookoff_call"}}
		}
	)
	{on "mp_destroy"
		{if not tagged "body_destroyed"
			; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." and "knocked out can pop up after hull destroyed" (job popfix1, paths c and f): the wreck line of robz_endstate.inc, part tag end, red Destroyed: Wreck, once per vehicle; it sets tag robz_end at once, so a knock-out line asked in the same moment or later is not shown (tag destroyed still comes 2 s later, unchanged). Was: {damage_report "body" "component/body_broken"}
			("robz_end_wreck")
			{if not tagged "body_break"
				{components "body" break}
				{call "stat_break"}
			}
			{components "body" destroy}
			; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." and "knocked out can pop up after hull destroyed" (job popfix1, path e): the engine shows component/body_broken (now yellow Hull Armor Broken) by itself when the body part breaks here; this empty line on the same part tag within 1 s replaces it, so a wreck shows Destroyed: Wreck and not an armour line (as the explosion wipe of vehicle.inc). Was: none (the engine line said red Hull destroyed)
			{damage_report "body" "component/empty"}
			;{view start "smoke4_16"}
			;{if rand 0.5
			;	{call "cookoff_hatch"}
			;else
			;	{delay 4 2
			;		{view start "smoke4_17"}
			;		{delay 2 1
			;			{view stop "smoke4_17"}
			;			{call "cookoff_hatch"}
			;		}
			;	}
			;}
			;{damage_report "body" "component/ammo_fire"}
			;{link_sound "cook_off"		"detonation/cook_off"}
			;{clear_inventory}
			;{kill_crew}

			;{view start "smoke4_7"}
			;{view start "fire_test"}
			;{play_sound "cook_off" 1}
			;{start_sound "detonation/vehic_die_new"}
			;{if rand 0.5
			;	{view start "smoke4_14"}
			;}
			;{delay 8
			;	{view start "smoke4_8"}
			;	{start_sound "detonation/vehic_die_new"}
			;}
			;{delay 20
			;	{view start "smoke4_5"}
			;	{view stop "smoke4_7"}
			;	{stop_sound "cook_off"}
			;}
			;{delay 24
			;	{view start "smoke4_10"}
			;	{start_sound "detonation/vehic_die_new"}

			;}
			;{delay 29
			;	{view start "smoke4_9"}
			;}
			;{delay 175
  			;	{view stop "smoke4_9"}
			;	{view start"smoke4_13"}
			;}
		}

		{delay 2
			{tags add "body_destroyed"}
			{tags add "destroyed"}
			{kick_entity_manager}

		}
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": dead side-skirt rows dropped (survey 5c); skirts keep the break to tear rows. Was:
;		{if rand 0.5
;			("cut_shield_part" args "shieldl4")
;			("cut_shield_part" args "shieldl5")
;			("cut_shield_part" args "shieldr2")
;			("cut_shield_part" args "shieldr3")
;		}
;		{if rand 0.5
;			("cut_shield_part" args "shieldl2")
;			("cut_shield_part" args "shieldl3")
;			("cut_shield_part" args "shieldr4")
;			("cut_shield_part" args "shieldr1")
;		}
		{call "check_burn_emit"}

		{reset_manual_control}
		{able select 0}
		{able repaired 0}
		{unlink_trailer}
	}
	{on "upside_down"
		{reset_manual_control}
		{able select 0}
		{unlink_trailer}
		{if not burned
			{call "_burn"}
			{able repaired 0}
		}
	}
	{on "_explosion"
		{if "light_tank"
			("ammunition_loads2" ammo(250))
		else "medium_tank"
			("ammunition_loads2" ammo(300))
		else "heavy_tank"
			("ammunition_loads2" ammo(360))
		else
			("ammunition_loads2" ammo(250))
		}
		{add_view "smoke_dead_norm" "deathfx" "FXfire1"}
		{start_sound "detonation/tank_die_distant/"}
		{stop_sound "cook_off"}
		{set "ammo_cooked" 1}
		{spawn "tank_die_2" "Basis"}	; 2026-12-24 godny merge: effect of the godny set. Was: {spawn "tank_die" "Basis"}
	}
	{on "spawn_shellhole"
		{spawn "shellhole_dead_tank2" "Basis"}
	}
	{on "cut_parts"
		{if not tagged "energy_overload"
			{spawn "tank_die_3" "Basis"}	; 2026-12-24 godny merge: effect of the godny set. Was: {spawn "tank_die" "Basis"}
			;{add_view "smoke_black_big2" "deathfx" "basis"}
			{add_view "smoke_black_big2b" "deathfx2" "basis"}
			;{view start "deathfx"}
		}
		; cut_part_rand: {if {tear}}
		;   %0 - {tear}, [?]
		;   e.g. ("cut_part_rand" args "part1")
		(define "cut_part_rand"
			{if rand 0.5
				{tear "piece_medium_steel" bone %0
					{impulse up 12 1 dir 9 3 cx 9 3 cy 9 3 rnd_dir 10 no_position}
					{delay_effect 20 5 "stop"}
				}
			}
		)
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": part1..6 (0.5) only on a detonation; an energy overload kill (HE kill
		;   with no load, destroy_energy_overload) throws none. Was (every death that reached cut_parts):
;		("cut_part_rand" args "part1")
;		("cut_part_rand" args "part2")
;		("cut_part_rand" args "part3")
;		("cut_part_rand" args "part4")
;		("cut_part_rand" args "part5")
;		("cut_part_rand" args "part6")
		; ALERT robz_tear_tank_parts_no_load: part rows ran on a death that is neither a detonation (nx_ok) nor an
		;   energy overload kill (an unknown death path reaches cut_parts).
		{if not tagged "energy_overload"
			{if not tagged "nx_ok"
				{con "ROBZ-ALERT robz_tear_tank_parts_no_load: tank part rows ran on a death with no nx_ok and no energy_overload, in tank/general_scripts_defines.inc cut_parts"}
			}
			("cut_part_rand" args "part1")
			("cut_part_rand" args "part2")
			("cut_part_rand" args "part3")
			("cut_part_rand" args "part4")
			("cut_part_rand" args "part5")
			("cut_part_rand" args "part6")
		}
		{delay 90 15
			{view stop "deathfx"}
			{view start "deathfx2"}
		}
	}

	{on "check_burn_emit"
		{if not "burn_fire"
			{if not "smoke3"
				{if not "smoke4"
					{able "burning" 0}
				else
                    {delay 5
						{call "burn_emit"}
                    }
				}
			else
                {delay 5
					{call "burn_emit"}
                }
			}
		else
            {delay
				{call "burn_emit"}
            }
		}
	}
	{on fire "gun"
		; 2026-12-11 owner: "breach box should be a gun component": a damaged breech is a damaged gun now, and a broken gun does not fire (vehicle.inc
		;   with_gun and gun_mode_change stop gun and gun1_2 on break), so this roll runs only when a broken gun fires anyway.
		;   ALERT robz_breech_fire_broken_gun: the main gun fired while its part gun is not working.
		;   Was: {if not work "gun_breech" {if rand 0.5 {call "gun_breech_fire"}}}
		{if not work "gun"
			{con "ROBZ-ALERT robz_breech_fire_broken_gun: weapon gun fired while part gun is not working, in general_scripts_defines.inc on fire gun"}
			{if rand 0.5 {call "gun_breech_fire"}}
		}
        	{view start "flashbarrel1"}
		;{view start "flashbarrel1s"}
		{view start "flashbarrel1smoke"}
		{ani_play "fire"}
		{delay 0.8
			{view pause "flashbarrel1"}
		}
		{delay 0.2
			;{view pause "flashbarrel1s"}
		}
		{delay 2.5
			{view pause "flashbarrel1smoke"}
		}
	}
	{on fire "gun1_2"
		; 2026-12-11 owner: "breach box should be a gun component": a damaged breech is a damaged gun now, and a broken gun does not fire (vehicle.inc
		;   with_gun and gun_mode_change stop gun and gun1_2 on break), so this roll runs only when a broken gun fires anyway.
		;   ALERT robz_breech_fire_broken_gun: the main gun fired while its part gun is not working.
		;   Was: {if not work "gun_breech" {if rand 0.5 {call "gun_breech_fire"}}}
		{if not work "gun"
			{con "ROBZ-ALERT robz_breech_fire_broken_gun: weapon gun1_2 fired while part gun is not working, in general_scripts_defines.inc on fire gun1_2"}
			{if rand 0.5 {call "gun_breech_fire"}}
		}
        	{view start "flashbarrel1"}
		;{view start "flashbarrel1s"}
		{view start "flashbarrel1smoke"}
		{ani_play "fire"}
		{delay 0.8
			{view pause "flashbarrel1"}
		}
		{delay 0.2
			;{view pause "flashbarrel1s"}
		}
		{delay 2.5
			{view pause "flashbarrel1smoke"}
		}
	}
	{on fire "gun2"
		; 2026-12-11 owner: "breach box should be a gun component": the breech box is the main gun part now; a second gun (gun2) has no breech box
		;   and firing it does not load the main gun breech, so no breech roll here (it read the main gun breech).
		;   Was: the three lines below, live
		;{if not work "gun_breech"
			;{if rand 0.5 {call "gun_breech_fire"}}
		;}
		{view start "flashbarrel2s"}
		{delay 0.2
			{view pause "flashbarrel2s"}
		}
	}
	{on "gun_breech_fire"
		{if "turret"
			{spawn "ex_air_big" "turret"}
		else
			{spawn "ex_air_big" "body"}
		}
		{damage_report "internal" "Internal damage caused by broken gun breech"}
		{if rand 0.5
			; 2026-12-03 Owner 2026-12-03: "Also make sure all the properties, tags, and components and all their relevant scripting makes sense."
			; was {components "gun_drive" break}: no def, model or component list has gun_drive, so the roll did nothing;
			; the report beside it names the vertical drive.
			{components "vertical_drive" break}
			{if not broken "vertical_drive" 1 {if not destroyed "vertical_drive" 1 {con "ROBZ-ALERT robz_gun_breech_vertical_drive_missing: gun_breech_fire found no vertical_drive part to break, general_scripts_defines.inc"}}}
			{damage_report "vertical_drive" "<c(FFFF00)>Vertical gun drive damaged<c(FFFFFF)>"}
		}
		{if rand 0.35
			{if work "turret_drive" 1	; 2026-12-22 (fault B-13): only with a working drive part. Was: the line also came on armoured cars, which have none
				{components "turret_drive" break}
				{damage_report "turret_drive" "<c(FFFF00)>Horizontal turret drive damaged<c(FFFFFF)>"}
			}
		}
		{if rand 0.75
			{components "gun" break}
		else rand 0.3
			{components "gun" destroy}
		}
		; 2026-12-11 owner: "breach box should be a gun component": no part gun_breech any more; the gun break / destroy roll just above is the breech
		;   damage now, and a second destroy roll would roll the gun twice in one event. Was: the block below, live
		;{if rand 0.3
			;{if not "gun_breech_destroyed"
				;{set "gun_breech_destroyed" 1}
				;{components "gun_breech" destroy}
				;{damage_report "gun_breech" "<c(FF1F00)>Gun breech destroyed<c(FFFFFF)>"}
			;}
		;}
		("crew_shock" crew_shock_time(10))
                {if rand 0.75 {kill_crew "charger"}}
                {if rand 0.2 {kill_crew "driver"}}
                {if rand 0.75 {kill_crew "gunner"}}
                {if rand 0.4 {kill_crew "commander"}}
                {if rand 0.4 {kill_crew "gunner2"}}
                {if rand 0.4 {kill_crew "gunner1"}}	; 2026-12-31: seats of the 6th and 7th man, see robz_crew_more in safety_spall.inc. Was: never hit
                {if rand 0.4 {kill_crew "gunner3"}}
		{if "light_tank"
			("ammunition_loads" rand(0.20) ammo(250))
		else "medium_tank"
			("ammunition_loads" rand(0.20) ammo(300))
		else "heavy_tank"
			("ammunition_loads" rand(0.20) ammo(360))
		else
			("ammunition_loads" rand(0.20) ammo(250))
		}
	}
    {on "criticalhit" overload
		{if component "body"
			{if not hit_side front
        		{components "engine" break}
        	}
        else component "turret"
			{components "gun" break}
        }
    }
	{on "explosive_broken"
		{if not work "body"
			{delay 0.1 0.1
				{call "explosion"}
				{damage_report "body" "component/empty"}
				{damage_report "engine" "component/empty"}
				{damage_report "trackright" "component/empty"}
				{damage_report "trackleft" "component/empty"}
				{damage_report "turret" "component/empty"}
				{damage_report "gun" "component/empty"}
			}
        }
	}
    {on "burn_hatch"
		{add_view	"smoke_dead_norm2"	"smoke_hatch"	"FXfire3"}
		{view start "smoke_hatch"}
    }
    {on "burn_engine"
		{add_view	"fire_napalm"	"fire_napalm"	"engine"}
		{view start "fire_napalm"}
    }
	; 2026-12-22 owner: "Do both, but we need better handling for no valid door" (job hullbail): commented out, no line calls it; its place among the
	;   255 events of a unit (N-793) goes to {on "robz_hull_bail"}. Was: the handler below, live.
    ;{on "rand_burn"
	;	{if rand 0.1
	;		{if not burned
	;			{burn time 17}
	;			{delay 1
	;				{call "_burn"}
	;			}
	;		}
	;	}
	;}
	{on "burn_crew_mp"
		{if rand 0.6 {kill_crew "gunner"}}
		{if rand 0.6 {kill_crew "charger"}}
		{if rand 0.6 {kill_crew "commander"}}
		{if rand 0.6 {kill_crew "driver"}}
	}
    ; burn_by_engine: {on "burn_by_engine" {if}}
    ;   %0 - {if}, [?]
    ;   e.g. ("burn_by_engine" args 0.3)
    (define "burn_by_engine"
	{on "burn_by_engine"
        	{if not tagged "burned"
        		{if rand %0
        			{call "_burn"}
        		}
        	}
        }
    )

;============================================================================
    {on break_armor
        {if name "blast"
            ; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): an op_bay volume (holed body over an
            ;   open crew, top face may be 0.1 mm) breaks under any small burst; there the kill and destroy rows below need a
            ;   heavy burst (energy over 4). Every other body volume as before. Was: the volume "body" test only.
            {if volume "op_bay" {if not min_energy 4 {tags add "op_bay_soft"}}}
            ; 2026-12-10 owner: "Do all steps and test at end" (blast fix plan step 4, option A): a body plate defeated by a ground burst
            ;   (the 10 mm floor stays) wears the nearer pool and rolls crew 0.25 per seat; no hull break, no wreck
            ;   (safety_pool.inc robz_pool_floor_test, robz_pool_floor, robz_pool_floor_hold). Mines, charges, the own
            ;   burst of a direct hit and cook-off keep the rows below. Was: the rows below for every blast.
            {if not tagged "op_bay_soft" {if volume "body" ("robz_pool_floor_test")}}
            ; worker F mine block begin
            ; 2026-12-10 owner: "AT mines should still destroy tanks or at least cripple tanks based on actual historic 1st hand tests":
            ;   a mine blast (stuff mine: the ammo tags, a mine has no weapon) goes to robz_mine.inc robz_mine_break: track
            ;   strike, belly strike by class, rear belly = engine. Was: the old body rule below (crew 0.5 a seat, mp_destroy).
            {if not tagged "op_bay_soft" {if stuff "mine" ("robz_mine_break")}}
            ; worker F mine block end
            {if tagged "op_bay_soft"
                {tags remove "op_bay_soft"}
                else tagged "sg_gb"
                {tags remove "sg_gb"}
                ("robz_pool_floor")
                ("robz_pool_floor_hold")
                ; worker F mine block begin
                ; 2026-12-10 owner: "AT mines should still destroy tanks or at least cripple tanks based on actual historic 1st hand tests":
                ;   the mine rule above owns this break (rzm_x). Was: none, the old body rule ran for mines.
                else tagged "rzm_x"
                {tags remove "rzm_x"}
                ; worker F mine block end
                ; 2026-12-10 owner: "Near misses of super large (203+) should cause extensive damage to vehicles of all types, but not cause them to explode or get wrecked immeidatly. Be realistic" (worker H):
                ;   a near miss (rz_nm, robz_nearmiss.inc) takes no hull break, no crew roll and no mp_destroy here; its damage
                ;   comes at the window end (robz_nearmiss_cap.inc). Was: the old body rule below for a near miss too.
                else tagged "rz_nm"
                else volume "body"
                {if rand 0.5 {kill_crew "gunner"}}
                {if rand 0.5 {kill_crew "charger"}}
                {if rand 0.5 {kill_crew "commander"}}
                {if rand 0.5 {kill_crew "driver"}}
                {if rand 0.5 {kill_crew "gunner2"}}
                {if rand 0.5 {kill_crew "gunner1"}}	; 2026-12-31: seats of the 6th and 7th man, see robz_crew_more in safety_spall.inc. Was: never hit
                {if rand 0.5 {kill_crew "gunner3"}}

                {if not tagged "destroyed"
                    {call "mp_destroy"}
                }
            }
            ; 2026-12-11 tune to owner target (armoured car belly knock-out 0.30 at any burst height): a mine breaking an
            ;   ammunition volume (tag explosive) rolls no explosive_broken: the class roll of robz_mine.inc is the only
            ;   knock-out of a mine. Was: rand 0.5 for every blast (Sd.Kfz. 251 with the burst just under the hull: both
            ;   racks broken, explosion, burn-out, out 0.77 to 0.86 in the simulator).
            {if volume "explosive"
				; 2026-12-22 (job sumfix): the burst of a small HE hit (sm_bh) sets off no ammunition. Was: only a mine was left out
				{if stuff "mine" else tagged "sm_bh" else tagged "as_low" else rand 0.5 {call "explosive_broken"}}	; as_low: 2027-01-01 owner (close attacks), as in robz_sc_mark. Was: none
            }
        }
        ; 2026-11-30 owner: "59.1 b" (small arms vs armour, note section 7, pilot edit tank_break): a worn-through
        ;   body plate kills crew (10 in 100 per seat, units not under player control) only for rounds without the
        ;   bullet tag; a bullet kills only by its own flight or by the pierce row of its class file. If the engine gives
        ;   break_armor no stuff, the test is true and nothing changes [T]. Was: the four rolls for every round.
        ; ALERT robz_tank_break_bullet_shell (2026-11-30): a round with both the bullet and the shell tag wore a body
        ;   plate through: it is taken as a bullet (no crew loss). Costs one stuff test per break_armor.
        ; 2026-12-31 owner: "They can still wreck, just reduced especially for small arms": a hull plate that a bullet wears through breaks the hull
        ;   8 times in 10 for 12.7-15 mm and 2 times in 100 for rifle calibre; else the hull is held (robz_pool_floor_hold, safety_pool.inc).
        ;   The engine keeps one wear value for two boxes closer than 1.2 m, so a thin box inside the hull could break the hull at the
        ;   next round there. Shells are not touched. sa_wear = this break counts. Was: every worn-through hull plate broke the hull.
        {if stuff "bullet" {if volume "body"
            {if stuff "hmgun" {if rand 0.8 {tags add "sa_wear"}} else stuff "bullet15" {if rand 0.8 {tags add "sa_wear"}} else rand 0.02 {tags add "sa_wear"}}
            {if tagged "sa_wear" {tags remove "sa_wear"} else ("robz_pool_floor_hold")}
        }}
        {if stuff "bullet" {if stuff "shell" {con "ROBZ-ALERT robz_tank_break_bullet_shell: a round with bullet and shell tags wore a plate through, taken as a bullet, no crew loss, in general_scripts_defines.inc on break_armor"}}}
        ; worker F mine block begin
        ; 2026-12-10 owner: "AT mines should still destroy tanks or at least cripple tanks based on actual historic 1st hand tests":
        ;   a mine takes no crew roll here, its rolls are in robz_mine.inc. Was: the test if not stuff bullet alone.
        {if stuff "mine" else not stuff "bullet"
        ; worker F mine block end
        {if not user_control
            {if volume "body"
                {if rand 0.1 {kill_crew "gunner"}}
                {if rand 0.1 {kill_crew "charger"}}
                {if rand 0.1 {kill_crew "commander"}}
                {if rand 0.1 {kill_crew "driver"}}
            }
        }
        } ; end of the not-bullet test (2026-11-30, "59.1 b")
        {if not "no_burn_volumes"
            {if name "pierce"
                {if volume "body"
                    ;{burn fx "smoke_dead_tank1" fake}
                else volume "track"
                ;{burn fx "smoke_dead_tank1" fake}
				}
            }
        }
    }

    {on break_armor_again
        ; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a part already damaged whose armour is worn again (pierce or blast) can be destroyed: robz_rb_again (robz_redblack.inc).
        ;   Was: only the body and explosive volumes reacted to blasts here.
        ("robz_rb_again")
        {if component "engine"
            ;{call "burn_by_engine"}
        }
        {if name "blast"
            ; 2026-12-10 owner: "Do all steps and test at end" (step 4, option A): a ground burst on a body plate broken before wears the
            ;   nearer pool and rolls crew, no wreck (safety_pool.inc robz_pool_floor). Was: mp_destroy for every blast.
            ; worker F mine block begin
            ; 2026-12-10 owner: "AT mines should still destroy tanks or at least cripple tanks based on actual historic 1st hand tests":
            ;   a mine on armour already broken: robz_mine.inc robz_mine_break. Was: mp_destroy on a body plate.
            {if stuff "mine" ("robz_mine_break")}
            ; worker F mine block end
            {if volume "body"
                ("robz_pool_floor_test")
                {if tagged "sg_gb" {tags remove "sg_gb"}("robz_pool_floor")
                    ; worker F mine block begin
                    ; 2026-12-10 owner: "AT mines should still destroy tanks or at least cripple tanks based on actual historic 1st hand tests": the mine rule owns this break. Was: none
                    else tagged "rzm_x" {tags remove "rzm_x"}
                    ; worker F mine block end
                    ; 2026-12-10 owner: "Near misses of super large (203+) should cause extensive damage to vehicles of all types, but not cause them to explode or get wrecked immeidatly. Be realistic" (worker H): no mp_destroy in a near-miss window (rz_nm). Was: none
                    else tagged "rz_nm"
                    else tagged "destroyed"
                    else {call "mp_destroy"}
                }
            }
			; 2026-12-11 tune to owner target (armoured car belly knock-out 0.30 at any burst height): a mine breaking an
			;   ammunition volume (tag explosive) rolls no explosive_broken: the class roll of robz_mine.inc is the only
			;   knock-out of a mine. Was: rand 0.8 on armour broken before for every blast (Sd.Kfz. 251 with the burst just under the hull: both
			;   racks broken, explosion, burn-out, out 0.77 to 0.86 in the simulator).
			{if volume "explosive"
				; 2026-12-22 (job sumfix): the burst of a small HE hit (sm_bh) sets off no ammunition. Was: only a mine was left out
				{if stuff "mine" else tagged "sm_bh" else tagged "as_low" else rand 0.8 {call "explosive_broken"}}	; as_low: 2027-01-01 owner (close attacks). Was: none
			}
        }
    }
    {on break
		; 2026-12-10 owner: "Do all steps and test at end" (step 4, option A): the hull part broken by a ground burst under the floor rule
		;   (sg_gbt, safety_pool.inc robz_pool_floor_hold) is mended at once and shows no hull-break effects or line [T].
		;   Was: the body branch for every body break.
		; 2026-12-22 (job sumfix): mended at every layer of the burst. Was: only at the first one (if not tagged sg_gbk): the
		;   next layer of the same shell broke the hull again, it stayed broken, and the ammunition behind it blew the tank up.
		;   A real hit in the same 0.2 s (sg_bh, not a small HE one, sm_bh) still breaks the hull. Was: mended too
		{if tagged "sg_gbt"
			{if component "body"
				{if tagged "sm_bh" {tags add "sg_gbk sg_gbr"}
					else tagged "sg_bh" {tags add "sg_gbk"}
					else {tags add "sg_gbk sg_gbr"}
				}
				{if tagged "sg_gbr" {components "body" repair}{damage_report "body" "component/empty"}}
			}
		}
		{if tagged "sg_gbr" {tags remove "sg_gbr"}
		else component "body"
            {tags add "body_brake"}
            {tags add "turret_stopped_by_body"}
			{spawn "tank_die_particle" "Body"}
			; 2026-12-22 owner: "Do both, but we need better handling for no valid door" (job hullbail): the crew leaves a broken hull and its
			;   guns are off until it is mended ({on "robz_hull_bail"} below crew_bail_timer). Was: {call "emit_crew"}, a name no handler has, so
			;   after a crash, a ram or a small blast the crew stayed in a red tank that could still fire.
			;   Earlier the same day (fault B-10, owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic") the dead call was
			;   only taken out and the crew stayed in to repair the hull; the bail-out replaces that.
			{call "robz_hull_bail"}
			{view start "smoke_hullcrush"}
			{view start "smoke_hullcrush_engine"}
			{set "smoke4" 1}
			{delay 30
			 	{view stop "smoke_hullcrush"}
				{view stop "smoke_hullcrush_engine"}
			}
			;}

			;{delay 150
			;	{view stop "smoke4"}
			;	{set "smoke4" 0}
			;}
		else component "engine"
            {tags add "engine_brake"}
			{spawn "tank_die_particle" "engine"}
			{view start "smoke1"}
			{set "smoke1" 1}
			{kill_delay "robz_steam"}	; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines): named, the repair in tank.inc ends it. Was: {delay 30 without a name
			{delay 30 "robz_steam"
				{view stop "smoke1"}
				{set "smoke1" 0}
			}
			;{call "burn_by_engine"}

       else component "shield"
            ("cut_shield_part" args "shieldr1")
            ("cut_shield_part" args "shieldr2")
            ("cut_shield_part" args "shieldr3")
            ("cut_shield_part" args "shieldr4")
            ("cut_shield_part" args "shieldr5")
            ("cut_shield_part" args "shieldr6")
            ("cut_shield_part" args "shieldr7")
            ("cut_shield_part" args "shieldr8")
            ("cut_shield_part" args "shieldr9")
            ("cut_shield_part" args "shieldr10")	; 2026-12-03 (owner: "102.2 yes", fix the plain faults): shieldr10 added, models have it; was not listed
            ("cut_shield_part" args "shieldl1")
            ("cut_shield_part" args "shieldl2")
            ("cut_shield_part" args "shieldl3")
            ("cut_shield_part" args "shieldl4")
            ("cut_shield_part" args "shieldl5")
            ("cut_shield_part" args "shieldl6")
            ("cut_shield_part" args "shieldl7")	; 2026-12-03 (owner: "102.2 yes", fix the plain faults): shieldl7 added, models have it; was not listed
            ("cut_shield_part" args "shieldl8")
            ("cut_shield_part" args "shieldl9")	; 2026-12-03 (owner: "102.2 yes", fix the plain faults): shieldl9 added, models have it; was not listed
            ("cut_shield_part" args "shieldl10")	; 2026-12-03 (owner: "102.2 yes", fix the plain faults): shieldl10 added, models have it; was not listed
            ; ALERT robz_shield_part_unlisted (2026-12-03): a broken shield part numbered past this list (shieldl11, shieldr11) is not torn
            ;   off; add it to the list. Costs two part tests per shield break.
            {if component "shieldl11" {con "ROBZ-ALERT robz_shield_part_unlisted: shield part shieldl11 broke but is not in the cut_shield_part list, in general_scripts_defines.inc break"} else component "shieldr11" {con "ROBZ-ALERT robz_shield_part_unlisted: shield part shieldr11 broke but is not in the cut_shield_part list, in general_scripts_defines.inc break"}}

       else component "armor_hull"
			("cut_shield_part" args "armor_hull")
	   else component "armor_turret"
			("cut_shield_part" args "armor_turret")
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
			{delay 0.1 {if not tagged "destroyed" ("robz_wp_elev_jam")}}	; 2026-12-22: 0.1 s later, because on a death all parts break at once before the tag destroyed is set: no jam text on a dying tank
        }
    }
	{on "flamer_tank_chance"
	}

; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst):
;   robz_open_inside_hole: the last action of an {on "in_hole"} handler (it swaps target and instigator). An armed
;   grenade lying in the hole of an open-topped vehicle (prop "opened") marks the vehicle for the inside-burst rule
;   (tank/safeties/safety_open_inside.inc, handler robz_open_inside_mark). The engine sends in_hole to the grenade
;   with the vehicle as instigator (eGameEntityPhysics.cpp eCollisionPair::Collide) [V]; with_effector runs the call
;   on the vehicle [V eIA_Generic.cpp eAction_WithEffector]; in game [T].
; ALERT robz_open_inside_no_host (2026-12-04): an armed grenade lies in the hole of a tank or armoured car that has no
;   prop "opened", so no inside rule runs: an open vehicle the marking missed. Once per grenade (tag gr_nohost).
(define "robz_open_inside_hole"
	{if stuff_activated
		{if effector "opened"
			{with_effector {call "robz_open_inside_mark"}}
			else effector "tank"
			("robz_open_inside_nohost")
			else effector "armored_car"
			("robz_open_inside_nohost")
		}
	}
)
(define "robz_open_inside_nohost"
	{if not tagged "gr_nohost"
		{tags add "gr_nohost"}
		{con "ROBZ-ALERT robz_open_inside_no_host: an armed grenade lies in the hole of a tank or armoured car without the prop opened, no inside rule, in grenade.inc in_hole"}
	}
)

{"grenade"
	{on spawn
	;		{add_view "grenade_p" "trace" "root"}
	}
	{on "onThrow"
		;		{view start "trace"}
		{volumes "body" disable contact}
	}
	{on "onThrowActivate"
		{volumes "body" enable contact}
	}
	{on contact
		{if stuff_activated
			{if effector "human"
				{call "fall_down"}
				else effector "cannon"
				{link_grenade_to_nearest_human teleport}
			}
		}
	}
	{on "in_hole"
		{break_window_in_hole}
		{link_grenade_to_nearest_human}
		; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): inside mark, last action. Was: none
		("robz_open_inside_hole")
	}
	{on ground_hit
	;		{view stop "trace"}
	}
	{on "fall_down"
		{volumes disable contact}
		{fall_down}
	}
}

{"grenade training"
	{on spawn
		{tags add "grenade"}
	}
}

{"grenade contact"
	{on ground_hit
		{if stuff_activated
			{if not name "water"
				{call "ground_detonate"}
			}
		}
	}
	; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): inside mark only (no seat link for contact grenades and fire bottles). Was: {on "in_hole" overload} (empty)
	{on "in_hole" overload ("robz_open_inside_hole")}
	{on contact
		{if stuff_activated
			{call "contact_detonate"}
		}
	}
	{on "ground_detonate"
		{call "detonate"}
	}
	{on "contact_detonate"
		{call "detonate"}
	}
	{on "detonate"
		{stuff_detonate}
	}
	{on "fall_down" overload}
	{on blast
		{if min_energy 0.5
			{call "detonate"}
		}
	}
}

{"dummy_smoke"
	{on spawn
		{call "add_smoke"}
		{link_sound "smoke" "detonation/grenade_smoke/grenade_smoke"}
		{volumes disable touch select}
	}
	{on "add_smoke"
		;		{add_view "smoke_cover-up_small"	"smoke1" "root"}
		{add_view "smoke_cover-up_norm"		"smoke2" "root"}
		{add_view "smoke_cover-up_big"		"smoke3" "root"}
	}
	{on "activate"
		{play_sound "smoke" 1}
		{tags add "smoke"}
		;		{view stop "trace"}
		;		{view stop "smoke1"}
		{view start "smoke2"}
		{volumes "smoke1" enable visible}
		{spawn "smoke_zone_start"}	; 2026-12-24 owner: smoke blocks sight for spotting too: a solid zone from the first moment, it grows with the cloud (2 m, 4 m at 2 s, the full zone at 5 s)
		{update_visibility_patch}
		{delay 2
			{spawn "smoke_zone_grow"}
			{update_visibility_patch}
		}
		{delay 3
			{view stop "smoke2"}
			{view start "smoke3"}
		}
		{delay 5
			{volumes "smoke1" disable visible}
			{volumes "smoke2" enable visible}
			{spawn "smoke_zone_grenade"}
			{update_visibility_patch}
		}
		{delay 90
			{view stop "smoke3"}
			{stop_sound "smoke"}
		}
		{delay 92
			{hide 1}
		}
	}
	{on ground_hit
		{if not "activated"
			{set "activated" 1}
			{if under_water
				{hide 1}
				else
				{delay 3
					{call "activate"}
				}
			}
		}
	}
	{on contact
		{if not "activated"
			{set "activated" 1}
			{delay 3
				{call "activate"}
			}
		}
	}
}

{"grenade smoke"
	{on spawn
		{call "add_smoke"}
		{link_sound "smoke" "detonation/grenade_smoke/grenade_smoke"}
	}
	{on "add_smoke"
		;		{add_view "smoke_cover-up_small"	"smoke1" "root"}
		{add_view "smoke_cover-up_norm"		"smoke2" "root"}
		{add_view "smoke_cover-up_big"		"smoke3" "root"}
	}
	{on "onThrow"
		{volumes disable touch select}
	}
	{on "activate"
		{play_sound "smoke" 1}
		{tags add "smoke"}
		;		{view stop "trace"}
		;		{view stop "smoke1"}
		{view start "smoke2"}
		{volumes "smoke1" enable visible}
		{spawn "smoke_zone_start"}	; 2026-12-24 owner: smoke blocks sight for spotting too: a solid zone from the first moment, it grows with the cloud (2 m, 4 m at 2 s, the full zone at 5 s)
		{update_visibility_patch}
		{delay 2
			{spawn "smoke_zone_grow"}
			{update_visibility_patch}
		}
		{delay 3
			{view stop "smoke2"}
			{view start "smoke3"}
		}
		{delay 5
			{volumes "smoke1" disable visible}
			{volumes "smoke2" enable visible}
			{spawn "smoke_zone_grenade"}
			{update_visibility_patch}
		}
		{delay 90
			{view stop "smoke3"}
			{stop_sound "smoke"}
		}
		{delay 92
			{hide 1}
		}
	}
	{on ground_hit
		{if stuff_activated
			{if not "activated"
				{set "activated" 1}
				{if under_water
					{hide 1}
					else
					{delay 3
						{call "activate"}
					}
				}
			}
		}
	}
	{on contact
		{if stuff_activated
			{if not "activated"
				{set "activated" 1}
				{delay 3
					{call "activate"}
				}
			}
		}
	}
}
{"smoke_launcher_grenade"
	{on spawn
		{call "add_smoke"}
		{link_sound "smoke" "detonation/grenade_smoke/grenade_smoke"}
	}
	{on "add_smoke"
		;		{add_view "smoke_cover-up_small"	"smoke1" "root"}
		{add_view "smoke_cover-up_norm"		"smoke2" "root"}
		{add_view "smoke_cover-up_big"		"smoke3" "root"}
	}
	{on "onThrow"
		{volumes disable touch select}
	}
	{on "activate"
		{play_sound "smoke" 1}
		{tags add "smoke"}
		;		{view stop "trace"}
		;		{view stop "smoke1"}
		{view start "smoke2"}
		{volumes "smoke1" enable visible}
		{spawn "smoke_zone_start"}	; 2026-12-24 owner: smoke blocks sight for spotting too: a solid zone from the first moment, it grows with the cloud (2 m, 4 m at 2 s, the full zone at 5 s)
		{update_visibility_patch}
		{delay 2
			{spawn "smoke_zone_grow"}
			{update_visibility_patch}
		}
		{delay 3
			{view stop "smoke2"}
			{view start "smoke3"}
		}
		{delay 5
			{volumes "smoke1" disable visible}
			{volumes "smoke2" enable visible}
			{spawn "smoke_zone_grenade"}
			{update_visibility_patch}
		}
		{delay 90
			{view stop "smoke3"}
			{stop_sound "smoke"}
		}
		{delay 92
			{hide 1}
		}
	}
	{on ground_hit
		;{if stuff_activated
		{if not "activated"
			{set "activated" 1}
			{if under_water
				{hide 1}
				else
				{delay 1
					{call "activate"}
				}
			}
		}
	;}
	}
	{on contact
		;{if stuff_activated
		{if not "activated"
			{set "activated" 1}
			{delay 1
				{call "activate"}
			}
		}
	;}
	}
}
{"smoke_shell"
	{on spawn
		{call "add_smoke"}
		{link_sound "smoke" "detonation/grenade_smoke/grenade_smoke"}
		; 2026-12-24 owner: "Check and fix": activate once. Was a plain call: each load of a save gave the smoke its full time again
		;   and a second smoke zone. The saved timers go on by themselves; the else branch brings the sound back and is the reserve.
		{if not tagged "robz_smoke_on"
			{tags add "robz_smoke_on"}
			{call "activate"}
			else
			{if not tagged "robz_smoke_out"
				{play_sound "smoke" 1}
			}
			{delay 92
				{hide 1}
			}
		}
		{volumes disable touch select}
	}
	{on "add_smoke"
		;		{add_view "smoke_cover-up_small"	"smoke1" "root"}
		{add_view "smoke_cover-up_norm"		"smoke2" "root"}
		{add_view "smoke_cover-up_big"		"smoke3" "root"}
	}
	{on "activate"
		{play_sound "smoke" 1}
		{tags add "smoke"}
		;		{view stop "smoke1"}
		{view start "smoke2"}
		{volumes "smoke1" enable visible}
		{spawn "smoke_zone_start"}	; 2026-12-24 owner: smoke blocks sight for spotting too: a solid zone from the first moment, it grows with the cloud (2 m, 4 m at 2 s, the full zone at 5 s)
		{update_visibility_patch}
		{delay 2
			{spawn "smoke_zone_grow"}
			{update_visibility_patch}
		}
		{delay 3
			{view stop "smoke2"}
			{view start "smoke3"}
		}
		{delay 5
			{volumes "smoke1" disable visible}
			{volumes "smoke2" enable visible}
			{spawn "smoke_zone_grenade"}
			{update_visibility_patch}
		}
		{delay 90
			{view stop "smoke3"}
			{stop_sound "smoke"}
			{tags add "robz_smoke_out"}	; the sound does not come back when a save made in the last 2 s is loaded
		}
		{delay 92	; 2026-12-22 (owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"): B-24, was 122: the smoke stops at 90 s, its sight block stayed 30 s longer. Now as the smoke grenades
			{hide 1}
		}
	}
	{on ground_hit
		{if stuff_activated
			{if not "activated"
				{set "activated" 1}
				{if under_water
					{hide 1}
					else
					{delay 3
						{call "activate"}
					}
				}
			}
		}
	}
	{on contact
		{if stuff_activated
			{if not "activated"
				{set "activated" 1}
				{delay 3
					{call "activate"}
				}
			}
		}
	}
}
{"smoke_shell_medium"
	{on spawn
		{call "add_smoke"}
		{link_sound "smoke" "detonation/grenade_smoke/grenade_smoke"}
		; 2026-12-24 owner: "Check and fix": activate once. Was a plain call: each load of a save gave the smoke its full time again
		;   and a second smoke zone. The saved timers go on by themselves; the else branch brings the sound back and is the reserve.
		{if not tagged "robz_smoke_on"
			{tags add "robz_smoke_on"}
			{call "activate"}
			else
			{if not tagged "robz_smoke_out"
				{play_sound "smoke" 1}
			}
			{delay 122
				{hide 1}
			}
		}
		{volumes disable touch select}
	}
	{on "add_smoke"
		;		{add_view "smoke_cover-up_small"	"smoke1" "root"}
		{add_view "smoke_cover-up_norm"		"smoke2" "root"}
		{add_view "smoke_shell_fx_medium"	"smoke3" "root"}
	}
	{on "activate"
		{play_sound "smoke" 1}
		{tags add "smoke"}
		;		{view stop "smoke1"}
		{view start "smoke2"}
		{volumes "smoke1" enable visible}
		{spawn "smoke_zone_start"}	; 2026-12-24 owner: smoke blocks sight for spotting too: a solid zone from the first moment, it grows with the cloud (2 m, 4 m at 2 s, the full zone at 5 s)
		{update_visibility_patch}
		{delay 2
			{spawn "smoke_zone_grow"}
			{update_visibility_patch}
		}
		{delay 3
			{view stop "smoke2"}
			{view start "smoke3"}
		}
		{delay 5
			{volumes "smoke1" disable visible}
			{volumes "smoke2" enable visible}
			{spawn "smoke_zone_medium"}
			{update_visibility_patch}
		}
		{delay 120
			{view stop "smoke3"}
			{stop_sound "smoke"}
			{tags add "robz_smoke_out"}	; the sound does not come back when a save made in the last 2 s is loaded
		}
		{delay 122
			{hide 1}
		}
	}
	{on ground_hit
		{if stuff_activated
			{if not "activated"
				{set "activated" 1}
				{if under_water
					{hide 1}
					else
					{delay 3
						{call "activate"}
					}
				}
			}
		}
	}
	{on contact
		{if stuff_activated
			{if not "activated"
				{set "activated" 1}
				{delay 3
					{call "activate"}
				}
			}
		}
	}
}
{"smoke_shell_big"
	{on spawn
		{call "add_smoke"}
		{link_sound "smoke" "detonation/grenade_smoke/grenade_smoke"}
		; 2026-12-24 owner: "Check and fix": activate once. Was a plain call: each load of a save gave the smoke its full time again
		;   and a second smoke zone. The saved timers go on by themselves; the else branch brings the sound back and is the reserve.
		{if not tagged "robz_smoke_on"
			{tags add "robz_smoke_on"}
			{call "activate"}
			else
			{if not tagged "robz_smoke_out"
				{play_sound "smoke" 1}
			}
			{delay 122
				{hide 1}
			}
		}
		{volumes disable touch select}
	}
	{on "add_smoke"
		;		{add_view "smoke_cover-up_small"	"smoke1" "root"}
		{add_view "smoke_cover-up_norm"		"smoke2" "root"}
		{add_view "smoke_shell_fx_big"		"smoke3" "root"}
	}
	{on "activate"
		{play_sound "smoke" 1}
		{tags add "smoke"}
		;		{view stop "smoke1"}
		{view start "smoke2"}
		{volumes "smoke1" enable visible}
		{spawn "smoke_zone_start"}	; 2026-12-24 owner: smoke blocks sight for spotting too: a solid zone from the first moment, it grows with the cloud (2 m, 4 m at 2 s, the full zone at 5 s)
		{update_visibility_patch}
		{delay 2
			{spawn "smoke_zone_grow"}
			{update_visibility_patch}
		}
		{delay 3
			{view stop "smoke2"}
			{view start "smoke3"}
		}
		{delay 5
			{volumes "smoke1" disable visible}
			{volumes "smoke2" enable visible}
			{spawn "smoke_zone_big"}
			{update_visibility_patch}
		}
		{delay 120
			{view stop "smoke3"}
			{stop_sound "smoke"}
			{tags add "robz_smoke_out"}	; the sound does not come back when a save made in the last 2 s is loaded
		}
		{delay 122
			{hide 1}
		}
	}
	{on ground_hit
		{if stuff_activated
			{if not "activated"
				{set "activated" 1}
				{if under_water
					{hide 1}
					else
					{delay 3
						{call "activate"}
					}
				}
			}
		}
	}
	{on contact
		{if stuff_activated
			{if not "activated"
				{set "activated" 1}
				{delay 3
					{call "activate"}
				}
			}
		}
	}
}

{"grenade smoke yellow"
	{on "add_smoke" overload
		{add_view "smoke_yellow_small"	"smoke1" "root"}
		{add_view "smoke_yellow_norm"	"smoke2" "root"}
		{add_view "smoke_yellow_big"	"smoke3" "root"}
	}
}

{"molotov_coctail"
	{on bullet_hit
		{fire radius 1.5 time 2 heating 6 effector}
		{call "detonate"}
	}
	{on blast
		{if min_energy 0.3
			{fire radius 1.5 time 2 heating 6 effector}
			{call "detonate"}
		}
	}
	{on "ground_detonate"
		{fire radius 2 time 5}
	}
	{on "contact_detonate" overload
		{if effector "construction"
			{volumes disable bullet contact blast}
			{fire radius 1.5 time 2 heating 6 effector}
			{delay 0.1
				{call "detonate"}
			}
			else
			;	{fire radius 1.5 time 2 heating 20 effector follow}
			{fire radius 0.7 time 0.7 heating 30 effector}
			{call "detonate"}
		}
		; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): a fire bottle that breaks on an open-topped vehicle
		;   while the vehicle carries the inside mark (the bottle lay in the bay) runs the inside fire rule there
		;   (safety_open_inside.inc robz_open_inside_fire). Last action: with_effector swaps target and instigator. Was: none
		{if effector "opened"
			{with_effector {call "robz_open_inside_fire"}}
		}
	}
}

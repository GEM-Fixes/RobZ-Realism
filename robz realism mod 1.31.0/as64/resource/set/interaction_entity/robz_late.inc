; robz_late.inc, AS64's copy: script lines that only one version of AS64 reads. Included last by entity.set, nothing may follow.
; 2026-12-24 owner: "They should be remembered by a save" (the running timers of the scripts). Was: no file.
; A save names a running timer by the number of its line, counted over all scripts. A line that one AS64 reads and another skips moves every
;   timer behind it when a save goes from one to the other. So such lines stand here, and none of them starts a timer.
; Replaces the file of the same name in the mod's root, which holds no line.
; 2026-12-27 owner: "we can drop the as2 pre 1.3 back support for robz": the two tow scripts for AS64 1.2.31 are out (N-930). The original game
;   and Classic have them in dummy.inc and cannon.inc.

; ---- AS64's own burst mode in place of the scripts ----
; 2026-12-24 owner: "this is for a replacement for robz system because the robz system is jank so it needs live inside as64". AS64 with the
;   feature burstMode (Enhanced) reads this list, every other version and the original game skip it and keep the scripts. The burst_stop events
;   switched the weapon off for the pause, which dropped its aim and its target; AS64 holds only the trigger. Its button takes the place of
;   burst_mode (panel_control/right_attack.set) and serves every machine gun and autocannon, the coaxial ones too.
;   A unit starts in burst mode, as its machine guns did, unless its file sets full_auto_mode.
(mod "as64_burst_mode"
	(define "robz_as64_burst"
		{on spawn
			{if not tagged "full_auto_mode"
				{tags add "as64_burst_mode"}
			}
		}
		{on "burst_mode" overload}
		{on "burst_stop" overload}
		{on "burst_stop_mgun_short" overload}
		{on "burst_stop_mgun" overload}
		{on "burst_stop_mgun1" overload}
		{on "burst_stop_mgun2" overload}
		{on "burst_stop_mgun3" overload}
	)
	{"vehicle" ("robz_as64_burst")}
	{"cannon" ("robz_as64_burst")}
	{"mg_stan" ("robz_as64_burst")}
	{"pz_turret" ("robz_as64_burst")}
)

; ---- AS64's own trenches ----
; 2026-12-28: the rules of their pieces (damage, falling roofs, fire) come with AS64 itself, in the file fieldworks.inc of AS64+. They start
;   timers, so they stand last: every line before them keeps its number.
(mod "as64_trenches"
	(include "fieldworks.inc")
)

; ---- AS64's attacks on vehicles and guns by hand ----
; 2027-01-01 owner (close attacks): AS64 with the feature closeAssault (set/as64/assault) tells the vehicle an event when an explosive that a
;   soldier put on it goes off, just before the blast. Which attack tells which event: as64/assault/weapons/robz.set. No other version calls
;   them, and they stand here, not in the mod's root, because a unit may react to 255 events at most in the original game (N-793).
;   robz_as_low        on the track, the side, the turret ring or the gun: a medium or heavy tank is stopped, not killed. Tag as_low for 0.5 s,
;                      read by robz_sc_mark (robz_nearmiss.inc), robz_pool_floor_test (safety_pool.inc) and the ammunition rows of
;                      general_scripts_defines.inc. Not for a rear plate under 15 mm: such a vehicle counts as light and dies, as robz_sc_floor.
;   robz_as_inside     a hand grenade dropped into the crew: an open top takes the inside mark of a grenade that lies in the bay, a closed
;                      tank with an open hatch the same losses (8 times in 10 one man killed, one badly hurt), no ammunition
;   robz_as_thermite   an AN-M14 burns in the gun: only what is seen. AS64 itself breaks the gun
(mod "as64_assault"
	{"vehicle"
		{on "robz_as_low"
			{if tagged "sgr_5"
				else tagged "sgr_8"
				else tagged "sgr_10"
				else tagged "sgr_13"
				else "super_heavy_tank" {tags add "as_low"}
				else "heavy_tank" {tags add "as_low"}
				else "medium_tank" {tags add "as_low"}
			}
			{delay 0.5 {tags remove "as_low"}}
		}
		{on "robz_as_inside"
			{if not tagged "destroyed"
				{damage_report "crew" "<c(FF1F00)>Burst inside the fighting compartment<c(FFFFFF)>"}
				("crew_shock" crew_shock_time(3))
				{if rand 0.8 ("robz_oi_pick")}
			}
		}
		{on "robz_as_thermite"
			{spawn "robz_thermite" "gun"}
		}
	}
	{"opened"
		{on "robz_as_inside" overload
			{call "robz_open_inside_mark"}
		}
	}
)

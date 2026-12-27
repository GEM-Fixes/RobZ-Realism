; robz_late.inc, AS64's copy: script lines that only one version of AS64 reads. Included last by entity.set, nothing may follow.
; 2026-12-24 owner: "They should be remembered by a save" (the running timers of the scripts). Was: no file.
; A save names a running timer by the number of its line, counted over all scripts. A line that AS64 1.2.31 reads and 1.3.0 skips moves every
;   timer behind it when a save of 1.2.31 is loaded in 1.3.0. So such lines stand here, and none of them starts a timer.
; Replaces the file of the same name in the mod's root, which holds no line. The original game and Classic read these lines in dummy.inc and
;   cannon.inc, at the places marked as "keys 1". as64twin.js --check compares both.
; Goes when AS64 1.3.0 or later is the stable release (N-930): then this file and its root copy are empty.
(mod not "as64_enhanced"
{"tractor"
	{on accelerate on
		{if tagged "heavy_tow"
			else
			{spawn "tow_checker" "link2"}
		}
	}
}
{"bs3"
	{on contact
		{if effector "tow_checker"
			{unlink_trailer}
		}
	}
}
)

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

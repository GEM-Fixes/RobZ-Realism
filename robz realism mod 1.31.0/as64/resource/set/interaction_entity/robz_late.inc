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

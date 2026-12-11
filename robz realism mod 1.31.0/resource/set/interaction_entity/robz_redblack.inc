; =====================================================================================================================
; robz_redblack.inc - red to black: a broken (red) part that is hit again can be destroyed (black), by every means
; =====================================================================================================================
; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means"
;   New file, was: none. Defines only. Included by entity.set after robz_gun_wear.inc and before robz_gun_bighit.inc,
;   vehicle.inc, car.inc,
;   tank.inc and cannon.inc, which call these defines. Notes: notes/robz-red-to-black-audit.md. Every chance [E];
;   nothing here has run in the game [T].
;   2026-12-10 check (notes3): the include place above corrected; it said "after robz_gun_bighit.inc".
;
; ---- rule ----------------------------------------------------------------------------------------------------------
;   The engine only breaks parts (red); only scripts destroy them (black). Many hit rows guard the break with
;   {if work "X"}, so a red part hit again did nothing and stayed red for good. Now a hit that would have broken a
;   working part rolls the chance below on a part that is already broken. A working part is never destroyed more
;   easily than before (no first-hit change): every new roll needs the part broken first.
;
; ---- chance that a broken part hit again is destroyed (picks, see the note for alternatives) ------------------------
;   part            hit row of the part (pierce, bullet_hit)    armour worn again (break_armor_again, pierce or blast)
;   engine          0.3                                         0.5
;   trackleft/right 0.5 (track_hit, direct hits only)           0.5 (track wear: blast threshold = massive shell)
;   transmission    0.5 (flag transmission_destroyed: 1.0)      0.5
;   turret          0.3                                         0.3
;   gun             0.2 (mantlet 0.1, towed gun 0.5)            0.2
;   gun_breech      0.3                                         0.3
;   cabin, bodyback -                                           0.5 (cars)
;   wheel           blast flat band 0.5 tear                    0.5 tear (the wheel flies off, part destroyed)
;   body            not here: a black hull is the knock-out (mp_destroy, explosion, burn-out), by design
;
; ---- alerts --------------------------------------------------------------------------------------------------------
; ALERT robz_rb_destroy_failed: a broken part rolled destroy but no part with its tag is destroyed after the action
;   (tag mismatch or engine refused). Costs one test, only when the destroy roll came up.
; ALERT robz_rb_cur_failed: same, for the part of the hit itself (break_armor_again).
; ALERT robz_rb_flag_on_broken: transmission_break found the flag transmission_destroyed on a transmission that was
;   already broken (the flag was set after the first break); it is destroyed now. Costs one flag test per call on a
;   broken transmission.
; =====================================================================================================================

; robz_rb: named part. %p part tag, %k chance, %r text key after component/ (gun_destroyed, engine_destroyed, empty).
;   Called in the else-broken branch of a hit row. Nothing while any part with the tag still works (a unit with two
;   parts of one tag never loses its working one here).
(define "robz_rb"
	{if work "%p" 1
		else rand %k
		{components "%p" destroy}
		{damage_report "%p" "component/%r"}
		{if not destroyed "%p" 1
			{con "ROBZ-ALERT robz_rb_destroy_failed: a broken part rolled destroy but is not destroyed after it, check its tag, in robz_redblack.inc robz_rb"}
		}
	}
)

; robz_rb_cur: the part of the hit (no tag). %k chance, %p tag for the report, %r text key.
(define "robz_rb_cur"
	{if broken
		{if rand %k
			{component destroy}
			{damage_report "%p" "component/%r"}
			{if not destroyed
				{con "ROBZ-ALERT robz_rb_cur_failed: the broken part of a hit rolled destroy but is not destroyed after it, in robz_redblack.inc robz_rb_cur"}
			}
		}
	}
)

; robz_rb_again: first line of every {on break_armor_again} (tank, car, towed gun). The engine sends it when a hit
;   wears armour over a part that is already damaged (broken or destroyed). Body, fuel and inner parts: nothing.
(define "robz_rb_again"
	{if component "engine" ("robz_rb_cur" k(0.5) p(engine) r(engine_destroyed))
		else component "trackleft" ("robz_rb_cur" k(0.5) p(trackleft) r(empty))
		else component "trackright" ("robz_rb_cur" k(0.5) p(trackright) r(empty))
		else component "transmission" ("robz_rb_cur" k(0.5) p(transmission) r(empty))
		else component "turret" ("robz_rb_cur" k(0.3) p(turret) r(empty))
		else component "gun_breech" ("robz_rb_cur" k(0.3) p(gun_breech) r(empty))
		else component "gun" ("robz_rb_cur" k(0.2) p(gun) r(gun_destroyed))
		else component "cabin" ("robz_rb_cur" k(0.5) p(cabin) r(empty))
		else component "bodyback" ("robz_rb_cur" k(0.5) p(bodyback) r(empty))
		else component "wheel"
		{if broken
			{if rand 0.5 {call "tear_wheel"}}
		}
	}
)

; =====================================================================================================================
; torn off parts: 2026-12-10 owner: "torn off components should always be black"
;   Was: the engine sets no part state on a tear ({tear} only cuts the bone off), so a torn tank skirt or plate, a
;   torn gun shield and the barrel thrown with a gun carriage stayed working or broken (red) for good.
;   Now every tear site destroys the part first. Death paths (break_all before cut_parts) were black already.
; ALERT robz_torn_not_black: a tear site called destroy but the part is still not destroyed after it (engine refused
;   or tag mismatch). Costs one part test per tear.
; =====================================================================================================================

; robz_torn_cur: the part of the command (the hit or broken part) is torn off: destroy it. Nothing when the command
;   has no part or the part is black already (no alert either).
(define "robz_torn_cur"
	{if not destroyed
		{component destroy}
		{if not destroyed
			{con "ROBZ-ALERT robz_torn_not_black: a torn off part is not destroyed after the destroy call, in robz_redblack.inc robz_torn_cur"}
		}
	}
)

; robz_torn: a named part is torn off. %p part tag. Quiet when the unit has no part with the tag (no component).
(define "robz_torn"
	{components "%p" destroy}
	{if work "%p" 1
		{con "ROBZ-ALERT robz_torn_not_black: torn off part %p still working after the destroy call, in robz_redblack.inc robz_torn"}
		else broken "%p" 1
		{con "ROBZ-ALERT robz_torn_not_black: torn off part %p still broken after the destroy call, in robz_redblack.inc robz_torn"}
	}
)

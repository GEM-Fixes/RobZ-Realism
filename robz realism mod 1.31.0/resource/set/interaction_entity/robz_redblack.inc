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
;   (2026-12-11 owner: "breach box should be a gun component": gun_breech is part gun now, the gun row applies; row kept for the record)
;   cabin, bodyback -                                           0.5 (cars)
;   wheel           blast flat band 0.5 tear                    0.5 tear (the wheel flies off); rifle-calibre rounds: none (2026-12-22)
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
; 2026-12-22 owner: "Destroying already damaged should be the case no?": a red part may be destroyed, but the direct hit of
;   20 to 57 mm HE that made an engine or gearbox red does not destroy it as well (mark sg_nw_engine, sg_nw_transmission, 0.2 s, set by
;   tank/safeties/safety_pool.inc robz_pool_newred; no other part has the mark). Same line in robz_rb_cur. Chances unchanged. Was: none.
(define "robz_rb"
	{if work "%p" 1
		else tagged "sg_nw_%p"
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
		{if tagged "sg_nw_%p"	; 2026-12-22: red by this same hit, see robz_rb. Was: none
			else rand %k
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
		; 2026-12-11 owner: "breach box should be a gun component": the breech box is part gun, so the gun row below takes it (0.2, gun text).
		;   Was:
		;else component "gun_breech" ("robz_rb_cur" k(0.3) p(gun_breech) r(empty))
		; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": a small HE near burst (cannon.inc window
		;   cf_sn, no direct-hit mark cf_dh sg_bh sg_dh bh_hit) leaves a red gun red; a direct hit and every other unit roll as
		;   before. A shell that pierced the part gun of a towed gun (cannon.inc cf_gh, rule A of the owner line
		;   "an ap kill is probably fair it the main gun is h it hard. Come up with a realistic answer") was rolled
		;   there once, so its break_armor_again does not roll again. Was: else component "gun" ("robz_rb_cur" k(0.2) p(gun) r(gun_destroyed))
		else component "gun"
		{if tagged "cf_gh"
			else not tagged "cf_sn" ("robz_rb_cur" k(0.2) p(gun) r(gun_destroyed))
			else tagged "cf_dh" ("robz_rb_cur" k(0.2) p(gun) r(gun_destroyed))
			else tagged "sg_bh" ("robz_rb_cur" k(0.2) p(gun) r(gun_destroyed))
			else tagged "sg_dh" ("robz_rb_cur" k(0.2) p(gun) r(gun_destroyed))
			else tagged "bh_hit" ("robz_rb_cur" k(0.2) p(gun) r(gun_destroyed))
		}
		else component "cabin" ("robz_rb_cur" k(0.5) p(cabin) r(empty))
		else component "bodyback" ("robz_rb_cur" k(0.5) p(bodyback) r(empty))
		; 2026-12-22 owner: "Vehicle wheels should not go black from rounds less than 50 cal or at rifles": a rifle, rifle-calibre MG,
		;   pistol or SMG round (stuff bullet without hmgun or bullet15) leaves a flat wheel flat. Blasts, shells, AT rifles,
		;   .50 cal, 13.2 and 15 mm roll as before. Was: {if broken {if rand 0.5 {call "tear_wheel"}}} for every round
		else component "wheel"
		{if broken
			{if name "blast"
				{if rand 0.5 {call "tear_wheel"}}
				else not stuff "bullet"
				{if rand 0.5 {call "tear_wheel"}}
				else stuff "hmgun"
				{if rand 0.5 {call "tear_wheel"}}
				else stuff "bullet15"
				{if rand 0.5 {call "tear_wheel"}}
			}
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

; =====================================================================================================================
; car engine hit count: 2026-12-10 owner: "Blitz should definetly take engine damage from direct close range mg fire that can pen"
;   New block, was: none. Plan: notes/robz-heavy-he-mines-shrapnel-plan.md point 6 (owner decision 7: red at 3 rifle
;   rounds that reach the engine, black at 6, no fire). Was: a car engine pierced by bullets only rolled a break chance
;   per round (car.inc car on pierce) and never turned black. Called from car.inc {"car"} on pierce (engine volume)
;   and on repair, so every car and truck that uses the car block has it. Every number [I]; nothing here has run in
;   the game [T].
;
; ---- tunable numbers [I] (change them here only) -------------------------------------------------------------------
;   count steps per pierce of the engine volume (robz_car_ec_by_class):
;     sac_pis   pistol / SMG                    0
;     sac_rb    rifle / MG ball                 1
;     sac_rap   rifle-calibre AP                1
;     sac_rinc  rifle incendiary                1   (its fire row in car.inc is unchanged)
;     sac_hmg   HMG 12.7-15 mm                  2
;     sac_hinc  HMG incendiary                  2   (its fire row in car.inc is unchanged)
;     ptr       AT rifle                        4
;     zenite    20 mm round without ptr tag     4
;     shell     any shell                       engine destroyed at once (robz_car_ec_kill)
;   count tags ec_1 .. ec_6, one tag at a time, capped at 6 (robz_car_ec_step).
;   engine red (broken) at count 3, 4 or 5; black (destroyed) at 6 (robz_car_ec_engine).
;   The count makes no fire. The per-round break rolls of car.inc stay (early luck).
;
; ---- alerts --------------------------------------------------------------------------------------------------------
; ALERT robz_car_engine_count: the engine works but the count is 3 or more (the repair reset did not run); the count
;   is cleared and starts again from this round.
; ALERT robz_car_engine_red_failed: the count reached red but the engine still works after the break call.
; ALERT robz_car_engine_black_failed: the count reached 6 (or a shell hit) but the engine is not destroyed after the
;   destroy call.
;   A bullet with no calibre class is reported by robz_sa_car_row_missed in car.inc and adds nothing here.
; =====================================================================================================================

; robz_car_ec_step: one step up the count, capped at ec_6.
(define "robz_car_ec_step"
	{if tagged "ec_6"
		else tagged "ec_5" {tags remove "ec_5"} {tags add "ec_6"}
		else tagged "ec_4" {tags remove "ec_4"} {tags add "ec_5"}
		else tagged "ec_3" {tags remove "ec_3"} {tags add "ec_4"}
		else tagged "ec_2" {tags remove "ec_2"} {tags add "ec_3"}
		else tagged "ec_1" {tags remove "ec_1"} {tags add "ec_2"}
		else {tags add "ec_1"}
	}
)

; robz_car_ec_by_class: steps for this round (see the table above). Bullets by the robz_sa_class tag (set by the
;   caller), the rest by ammo tag. sac_pis adds nothing.
(define "robz_car_ec_by_class"
	{if tagged "sac_rb" ("robz_car_ec_step")
		else tagged "sac_rap" ("robz_car_ec_step")
		else tagged "sac_rinc" ("robz_car_ec_step")
		else tagged "sac_hmg" ("robz_car_ec_step") ("robz_car_ec_step")
		else tagged "sac_hinc" ("robz_car_ec_step") ("robz_car_ec_step")
		else stuff "ptr" ("robz_car_ec_step") ("robz_car_ec_step") ("robz_car_ec_step") ("robz_car_ec_step")
		else stuff "zenite" ("robz_car_ec_step") ("robz_car_ec_step") ("robz_car_ec_step") ("robz_car_ec_step")
	}
)

; robz_car_ec_clear: remove the count (engine repaired).
(define "robz_car_ec_clear"
	{tags remove "ec_1"} {tags remove "ec_2"} {tags remove "ec_3"}
	{tags remove "ec_4"} {tags remove "ec_5"} {tags remove "ec_6"}
)

; robz_car_ec_black: destroy the engine (break first, the destroy is sure from broken), report, check.
(define "robz_car_ec_black"
	{if work "engine" 1 {components "engine" break}}
	{components "engine" destroy}
	{damage_report "engine" "component/engine_destroyed"}
	{if not destroyed "engine" 1
		{con "ROBZ-ALERT robz_car_engine_black_failed: the engine count reached black but the engine is not destroyed after the destroy call, in robz_redblack.inc robz_car_ec_black"}
	}
)

; robz_car_ec_red: break a working engine (red).
(define "robz_car_ec_red"
	{if work "engine" 1
		{components "engine" break}
		{if work "engine" 1
			{con "ROBZ-ALERT robz_car_engine_red_failed: the engine count reached red but the engine still works after the break call, in robz_redblack.inc robz_car_ec_red"}
		}
	}
)

; robz_car_ec_engine: count this pierce of the engine volume, then red at 3 to 5, black at 6. Nothing on a black engine.
(define "robz_car_ec_engine"
	{if destroyed "engine" 1
		else
		{if work "engine" 1
			{if tagged "ec_3"
				{con "ROBZ-ALERT robz_car_engine_count: the engine works but its hit count is 3 or more (repair reset missed), count cleared, in robz_redblack.inc robz_car_ec_engine"}
				("robz_car_ec_clear")
				else tagged "ec_4"
				{con "ROBZ-ALERT robz_car_engine_count: the engine works but its hit count is 3 or more (repair reset missed), count cleared, in robz_redblack.inc robz_car_ec_engine"}
				("robz_car_ec_clear")
				else tagged "ec_5"
				{con "ROBZ-ALERT robz_car_engine_count: the engine works but its hit count is 3 or more (repair reset missed), count cleared, in robz_redblack.inc robz_car_ec_engine"}
				("robz_car_ec_clear")
				else tagged "ec_6"
				{con "ROBZ-ALERT robz_car_engine_count: the engine works but its hit count is 3 or more (repair reset missed), count cleared, in robz_redblack.inc robz_car_ec_engine"}
				("robz_car_ec_clear")
			}
		}
		("robz_car_ec_by_class")
		{if tagged "ec_6"
			("robz_car_ec_black")
			else tagged "ec_3"
			("robz_car_ec_red")
			else tagged "ec_4"
			("robz_car_ec_red")
			else tagged "ec_5"
			("robz_car_ec_red")
		}
	}
)

; robz_car_ec_kill: a shell through the engine volume: count to the cap and destroy the engine.
(define "robz_car_ec_kill"
	{if not destroyed "engine" 1
		("robz_car_ec_clear")
		{tags add "ec_6"}
		("robz_car_ec_black")
	}
)

; safety_modules.inc: module rules of the RobZ wear pool, with one report line per break (safety rework W3, 2026-11-29).
; Included in tank.inc, block {"tank"}, before safety_pool.inc. Called by robz_wp_feed of safety_pool.inc (hull
;   parts body, turret, engine, transmission) while the band tag sg_b_* and the part tag sg_p_* of the hit are set.
; 2026-12-10 owner: "Every component should have its own wear pool" (heavy HE plan point 5, build CD): the caller is
;   robz_wp_feed and a transmission part (component transmission met first) runs the fittings roll only [I].
;   Was: called by robz_pool_apply_front / _rear; no transmission part tag reached these rules.
; Owner (plan P3.2 item 4, Part 1 5.1 and 15.4): gun barrel, sight, turret ring, transmission, engine,
;   torsion bars and hull structure stay broken after a repair truck; vision blocks, periscopes, track links,
;   road wheels, antenna and radio still repair. Not run in the game.
;
; Rules - chances by band are the fitting column of plan A5.1; the rest are my picks, [I], owner to check:
;   fittings   any part, any half  d sure, h 0.8, l2 / l1 0.6, f3 0.4, f2 0.25, f1 0.10: silent, roll kept as a hook
;              (report removed 2026-12-06, job scrfix1: no script action can change vision)
;   ring jam   turret part         f3 / l1 / l2 0.15: turret_drive break, repairable (K5: ring jam from r 0.4). Was: 0.4 until 2026-12-22
;   stuck      turret part         f3 / l1 / l2 0.25: the turret stops for 30 s, then the crew has freed it (2026-12-22)
;   ring bent  turret part         h 0.3, d 0.6: turret_drive destroy, permanent
;   gun barrel turret part, front  d 0.3: gun destroy, permanent
;     direct HE hit below 95 mm (2026-12-22): 0.05 (20-57 mm) or 0.15 (75-94 mm), gun damaged only, can be repaired
;   sight      turret part, front  h 0.3, d 0.6: tag mod_sight_gone only, silent; no script action can change sight [V]
;   gearbox    hull part, front    h 0.3, d 0.6: transmission destroy through transmission_break, permanent
;     direct HE hit of 20 to 57 mm: h 0.05, d 0.15, a working gearbox is damaged (red, can be repaired), a red one is destroyed
;       2026-12-22 owner: "Destroying already damaged should be the case no?". Was (a few hours): damaged only
;   suspension hull part           h 0.2, d 0.4: tracked only, movement_limit slow (0.45 x top), permanent [T]
;   engine     engine part, rear   h 0.5, d sure: engine destroy, permanent (side pool: the same)
;     direct HE hit of 20 to 57 mm: h 0.15, d 0.35, a working engine is damaged (red, can be repaired), a red one is destroyed
;       2026-12-22 owner: "Destroying already damaged should be the case no?". Was (a few hours): damaged only
;   stall      engine or gearbox part worn to step 5 or more, direct hit, any band, 0.3: the engine stalls for 10 s (2026-12-22)
;   structure  the pool itself (safety_pool.inc), never repaired
; 2026-12-22 (fault B-13) a unit with a turret but no turret drive part (every armoured car and half-track): ring jam and bent
;   ring become a stuck turret for 30 s (jam) or 90 s (bent), freed by the crew. No line there names a part that cannot be repaired.
; Permanence: {components X destroy} is never repaired by the engine [V eRepair.cpp:272, :811]. The repair hook
;   of tank.inc tests that (alert robz_module_destroyed_repaired).
; Tags: mod_sight_gone, mod_susp_gone, mod_engine_gone (entity tags, no flag name). Flags read only, all
;   existing: gun_destroyed, turret_drive_destroyed, transmission_destroyed.

; robz_mod_fittings: welds, bolts, hatches, MG ball, vision blocks, periscopes. Report only: these repair.
(define "robz_mod_fittings"
	{if tagged "sg_b_d" {tags add "mod_hit"}
		else tagged "sg_b_h" {if rand 0.8 {tags add "mod_hit"}}
		else tagged "sg_b_l2" {if rand 0.6 {tags add "mod_hit"}}
		else tagged "sg_b_l1" {if rand 0.6 {tags add "mod_hit"}}
		else tagged "sg_b_f3" {if rand 0.4 {tags add "mod_hit"}}
		else tagged "sg_b_f2" {if rand 0.25 {tags add "mod_hit"}}
		else tagged "sg_b_f1" {if rand 0.1 {tags add "mod_hit"}}
	}
	{if tagged "mod_hit"
		{tags remove "mod_hit"}
		; 2026-12-06 owner: "The wear effects like periscope and torsion bar dont actually do anything beyond text." (job scrfix1, diagnosis wear1): no report. The script language has no action for vision or accuracy, so the text promised an effect that cannot exist. Was: {damage_report "fittings" "<c(FFFF00)>Fittings damaged: vision blocks, periscopes, hatches<c(FFFFFF)>"}
	}
)

; robz_mod_ring: turret ring. A jam breaks turret_drive, a bent ring destroys it.
; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (fault B-13): the drive part
;   must exist, else the turret sticks for 30 s. Was: also without the part: the line Turret ring bent, the turret stopped,
;   and the next update_turret (any repair, any stun end) turned it on again.
(define "robz_mod_ring_bend"
	{if not "turret_drive_destroyed"
		{set "turret_drive_destroyed" 1}
		{components "turret_drive" destroy}
		{damage_report "turret_drive" "<c(FF1F00)>Turret ring bent<c(FFFFFF)>"}
		{ik_enable "turret" 0}
	}
)
; robz_mod_turret_bent_car: a bent ring on a unit with no drive part (armoured cars, half-tracks): the turret sticks for 90 s, not 30.
;   2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"
;   (review of fault B-13): a tank loses its turret drive for good here, so 30 s was too mild. 90 s is the time of the gun elevation jam
;   (safety_pool.inc) [I], no source gives a time. A turret that sticks already starts the 90 s anew. Was: 30 s.
(define "robz_mod_turret_bent_car"
	{if work "turret" 1
		{if not tagged "robz_turr_stick" {damage_report "turret" "<c(FFFF00)>Turret stuck<c(FFFFFF)>"}}
		{tags add "robz_turr_stick"}
		{ik_enable "turret" 0}
		{kill_delay "robz_turr_free"}
		{delay 90 "robz_turr_free"
			{if tagged "robz_turr_stick"
				{tags remove "robz_turr_stick"}
				{call "update_turret"}
			}
		}
		else ("robz_mod_turret_stick")	; a broken turret: nothing more; no turret part: the alert there
	}
)
(define "robz_mod_ring"
	{if tagged "sg_b_d" {if rand 0.6 {tags add "mod_hit"}}
		else tagged "sg_b_h" {if rand 0.3 {tags add "mod_hit"}}
	}
	{if tagged "mod_hit"
		{tags remove "mod_hit"}
		{if work "turret_drive" 1 ("robz_mod_ring_bend")
			else broken "turret_drive" 1 ("robz_mod_ring_bend")
			else destroyed "turret_drive" 1 ("robz_mod_ring_bend")
			else ("robz_mod_turret_bent_car")	; no drive part
		}
		else tagged "sg_b_l2" ("robz_mod_ring_jam")
		else tagged "sg_b_l1" ("robz_mod_ring_jam")
		else tagged "sg_b_f3" ("robz_mod_ring_jam")
	}
)
; 2026-12-22 owner: "I guess we can have an increased engine stall time and turret sticks." The 0.4 is split: 0.15 lasting jam, 0.25 stuck
;   turret (0.85 x 0.294 = 0.25). Was: {if rand 0.4} lasting jam, needs a repair.
(define "robz_mod_ring_jam"
	{if rand 0.15
		{if work "turret_drive" 1	; 2026-12-22 (fault B-13), was without the 1: true on a unit with no drive part
			{components "turret_drive" break}
			{damage_report "turret_drive" "<c(FFFF00)>Turret ring jammed<c(FFFFFF)>"}
			{ik_enable "turret" 0}
			else ("robz_mod_turret_stick")	; no drive part: stuck for 30 s; a broken or destroyed drive: nothing more
		}
		else rand 0.294
		("robz_mod_turret_stick")
	}
)

; robz_mod_turret_stick: the turret stops turning for 30 s, then the crew has freed it. No part breaks. The gun still
;   fires and elevates. A new hit while it sticks does not start the 30 s again. A repaired turret drive frees it at once
;   (tank.inc, on repair). The end calls update_turret, which leaves a broken drive or a stunned crew alone.
;   In reality: a 1945 trial found that shells striking low on the Panther mantlet may jam the turret
;   (https://tankandafvnews.com/tag/panzer-v/). The 30 s is an estimate [I], no source gives a time. Not run in the game [T].
; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic": fault B-8: the timer has
;   a name and an older one is ended first (was: {delay 30 ...} without a name, it ran on after a repair and freed the next
;   stick too early). Fault B-13: a unit with a turret part but no drive part (armoured cars) sticks too (was: alert only).
; ALERT robz_turr_stick_no_drive (2026-12-22): a turret was to stick on a unit with neither a turret drive part nor a
;   turret part: nothing happens. Costs nothing on the normal path (final else).
(define "robz_mod_turret_stick_go"
	{tags add "robz_turr_stick"}
	{ik_enable "turret" 0}
	{damage_report "%part" "<c(FFFF00)>Turret stuck<c(FFFFFF)>"}
	{kill_delay "robz_turr_free"}
	{delay 30 "robz_turr_free"
		{if tagged "robz_turr_stick"
			{tags remove "robz_turr_stick"}
			{call "update_turret"}
		}
	}
)
(define "robz_mod_turret_stick"
	{if tagged "robz_turr_stick"	; stuck already
		else work "turret_drive" 1 ("robz_mod_turret_stick_go" part(turret_drive))
		else broken "turret_drive" 1	; jammed for good until a repair
		else destroyed "turret_drive" 1
		else work "turret" 1 ("robz_mod_turret_stick_go" part(turret))	; no drive part
		else broken "turret" 1	; a broken or destroyed turret does not turn anyway
		else destroyed "turret" 1
		else {con "ROBZ-ALERT robz_turr_stick_no_drive: a turret was to stick on a unit with no turret drive part and no turret part, nothing done, in safety_modules.inc robz_mod_turret_stick"}
	}
)

; robz_mod_stall: a worn engine or gearbox stalls the engine when it is hit again. p = engine or transmission, the part hit.
;   Direct HE hits only (tag sg_wdir), the part at wear step 5 to 9, chance 0.3, halt 10 s (robz_crash.inc
;   robz_engine_stall). 2026-12-22 owner: "I guess we can have an increased engine stall time and turret sticks."
;   Chance and time are estimates [I]. Not run in the game [T]. Was: none (only ramming stalled an engine).
(define "robz_mod_stall"
	{if tagged "sg_wdir"
		{tags remove "sg_es"}
		{if tagged "wp_%p_5" {tags add "sg_es"}
			else tagged "wp_%p_6" {tags add "sg_es"}
			else tagged "wp_%p_7" {tags add "sg_es"}
			else tagged "wp_%p_8" {tags add "sg_es"}
			else tagged "wp_%p_9" {tags add "sg_es"}
		}
		{if tagged "sg_es"
			{tags remove "sg_es"}
			{if work "engine" 1
				{if work "mover"
					{if not tagged "robz_stall"
						{if rand 0.3
							{damage_report "engine" "<c(FFFF00)>Engine stalled<c(FFFFFF)>"}
							("robz_engine_stall" args 10)
						}
					}
				}
			}
		}
	}
)

; robz_mod_gun: gun barrel, permanent.
(define "robz_mod_gun"
	{if not "gun_destroyed"
		{set "gun_destroyed" 1}
		{components "gun" destroy}
		{damage_report "gun" "<c(FF1F00)>Gun barrel destroyed<c(FFFFFF)>"}
	}
)

; robz_mod_sight: gun sight, permanent. No engine part: a tag only (kept for a later engine action). add_view and
;   view are effect (fx) actions and can never change a sight (job scrfix1, 2026-12-06).
(define "robz_mod_sight"
	{if not tagged "mod_sight_gone"
		{tags add "mod_sight_gone"}
		; 2026-12-06 owner: "The wear effects like periscope and torsion bar dont actually do anything beyond text." (job scrfix1, diagnosis wear1): no report. The script language has no action for vision or accuracy, so the text promised an effect that cannot exist. Was: {damage_report "sight" "<c(FF1F00)>Gun sight destroyed<c(FFFFFF)>"}
	}
)

; robz_mod_transmission: gearbox and final drives, permanent, through the existing handler transmission_break
;   (general_scripts_defines.inc: with the flag set it destroys the part, reports and stops the chassis).
; 2026-12-06 owner: "The wear effects like periscope and torsion bar dont actually do anything beyond text." (job scrfix1, diagnosis wear1): found in that check. transmission_break starts with {if work "transmission"},
;   so an already broken transmission got the flag but no destroy and stayed repairable; it is now destroyed
;   here. Was: {set "transmission_destroyed" 1}{call "transmission_break"} for every state.
; 2026-12-22 owner: "Make sure all armored cars have a transmission": and a unit without the part (truck,
;   boat) gets no flag and no report any more. {if work "x"} without a number is true when the part does not exist, with the
;   number 1 it needs a working part (bug B-12). Was: {if not "transmission_destroyed" {set "transmission_destroyed" 1}
;   {if work "transmission" {call "transmission_break"} else destroy and report}}
(define "robz_mod_transmission"
	{if work "transmission" 1
		{if not "transmission_destroyed"
			{set "transmission_destroyed" 1}
			{call "transmission_break"}
		}
		else broken "transmission" 1
		{if not "transmission_destroyed"
			{set "transmission_destroyed" 1}
			{components "transmission" destroy}
			{damage_report "transmission" "<c(FF1F00)>Transmission destroyed<c(FFFFFF)>"}
		}
	}
)

; robz_mod_transmission_small: the same for a direct HE hit of 20 to 57 mm (tag sg_c_small, by shell size, every vehicle): a
;   working gearbox is damaged (red) and can be repaired; a gearbox that was red before this hit is destroyed.
;   2026-12-22 owner: "Destroying already damaged should be the case no?". Was (a few hours): a red one stayed as it was.
;   2026-12-22 owner: "yes" to "Small HE only damages a cars gearbox and engine, and both can be repaired".
;   Chances 0.15 (band d) and 0.05 (band h) in robz_modules_front, estimates [I]. Was: 0.6 and 0.3, destroyed for good.
(define "robz_mod_transmission_small"
	{if work "transmission" 1
		{call "transmission_break"}
		else broken "transmission" 1
		{if not tagged "sg_nw_transmission" ("robz_mod_transmission")}	; mark: safety_pool.inc robz_pool_newred
	}
)

; robz_mod_suspension: suspension (torsion bars, springs, arms), permanent. No engine part: a tag, a speed cap
;   and the report.
; 2026-12-06 owner: "The wear effects like periscope and torsion bar dont actually do anything beyond text." and owner on the suspension result: "Set it to speed low and make it Drive Train Damaged: Top Speed Cut" (job scrfix1, diagnosis wear1):
;   tracked vehicles get movement_limit slow (0.45 x the governed top, eChassisVehicle.cpp:209-215 and :546-548;
;   never reset on a tank, so it outlasts repairs). Vehicles with wheel parts are skipped: car.inc
;   check_work_mover resets the limit. MaxSpeed and the speed blocks are not changed. Was: tag mod_susp_gone and
;   the report "Suspension damaged: torsion bars broken" only, no effect.
; ALERT robz_susp_no_running_gear (2026-12-06): the rule reached a vehicle with neither a wheel nor a track part.
(define "robz_mod_suspension"
	{if tagged "sg_b_d" {if rand 0.4 {tags add "mod_hit"}}
		else tagged "sg_b_h" {if rand 0.2 {tags add "mod_hit"}}
	}
	{if tagged "mod_hit"
		{tags remove "mod_hit"}
		{if not tagged "mod_susp_gone"
			{if work "wheel" 1 {tags add "mod_susp_gone"}
				else broken "wheel" 1 {tags add "mod_susp_gone"}
				else destroyed "wheel" 1 {tags add "mod_susp_gone"}
				else work "track" 1 ("robz_mod_susp_apply")
				else broken "track" 1 ("robz_mod_susp_apply")
				else destroyed "track" 1 ("robz_mod_susp_apply")
				else {tags add "mod_susp_gone"}{con "ROBZ-ALERT robz_susp_no_running_gear: a suspension break reached a vehicle with no wheel and no track part, no speed cap, in safety_modules.inc robz_mod_suspension"}
			}
		}
	}
)
; robz_mod_susp_apply: the suspension result on a tracked vehicle (job scrfix1, 2026-12-06): permanent speed cap.
(define "robz_mod_susp_apply"
	{tags add "mod_susp_gone"}
	{movement_limit slow}
	{damage_report "suspension" "<c(FF1F00)>Drive Train Damaged: Top Speed Cut<c(FFFFFF)>"}
)

; robz_mod_engine: engine, permanent.
(define "robz_mod_engine"
; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" the engine module roll also destroys a broken engine.
;   Was: {if work "engine"}, a broken engine kept its repair.
	{if not destroyed "engine" 1
		{tags add "mod_engine_gone"}
		{components "engine" destroy}
		{damage_report "engine" "<c(FF1F00)>Engine destroyed<c(FFFFFF)>"}
		{call "engine fullstop"}
	}
)

; robz_mod_engine_small: the same for a direct HE hit of 20 to 57 mm (tag sg_c_small, by shell size, every vehicle): a
;   working engine is damaged (red) and can be repaired; an engine that was red before this hit is destroyed.
;   2026-12-22 owner: "Destroying already damaged should be the case no?". Was (a few hours): a red one stayed as it was.
;   2026-12-22 owner: "yes" to "Small HE only damages a cars gearbox and engine, and both can be repaired".
(define "robz_mod_engine_small"
	{if work "engine" 1
		{components "engine" break}
		{damage_report "engine" "<c(FFFF00)>Engine damaged<c(FFFFFF)>"}
		{call "engine fullstop"}
		else broken "engine" 1
		{if not tagged "sg_nw_engine" ("robz_mod_engine")}	; mark: safety_pool.inc robz_pool_newred
	}
)
; robz_mod_engine_roll: the engine roll of the rear and side pool. HE of 20 to 57 mm: band d 0.35, band h 0.15, one step (red, then black),
;   estimates [I]. Was: every size as the else part, so 20 mm HE destroyed an engine behind thin plate for good at hit 1.
(define "robz_mod_engine_roll"
	{if tagged "sg_c_small"
		{if tagged "sg_b_d" {if rand 0.35 ("robz_mod_engine_small")}
			else tagged "sg_b_h" {if rand 0.15 ("robz_mod_engine_small")}
		}
		else tagged "sg_b_d" ("robz_mod_engine")
		else tagged "sg_b_h" {if rand 0.5 ("robz_mod_engine")}
	}
)

; robz_modules_front: the module rules of one wear event on the front pool.
; ALERT robz_module_volume_unknown (2026-11-29): a wear event reached the module rules with no part tag sg_p_*
;   (body, turret or engine): the pool part chain and this chain disagree. No module roll. Costs nothing on the
;   normal path (final else).
(define "robz_modules_front"
	{if tagged "sg_p_turret"
		("robz_mod_fittings")
		("robz_mod_ring")
		; 2026-12-22 owner: "More realistic handling of HE gun sizes vs subcomponent damage, especially guns": below 95 mm the gun is
		;   damaged (red, can be repaired), at 0.05 (20-57 mm) or 0.15 (75-94 mm). Was: {if rand 0.3 ("robz_mod_gun")} for every size
		{if tagged "sg_b_d"
			{if tagged "sg_c_small"
				{if rand 0.05 {if work "gun" 1 {components "gun" break}{damage_report "gun" "component/gun_broken"}}}
				else tagged "sg_c_mid"
				{if rand 0.15 {if work "gun" 1 {components "gun" break}{damage_report "gun" "component/gun_broken"}}}
				else rand 0.3
				("robz_mod_gun")
			}
		}
		{if tagged "sg_b_d" {if rand 0.6 ("robz_mod_sight")}
			else tagged "sg_b_h" {if rand 0.3 ("robz_mod_sight")}
		}
		else tagged "sg_p_body"
		("robz_mod_fittings")
		; 2026-12-22 owner: "yes" to "Small HE only damages a cars gearbox and engine, and both can be repaired":
		;   20 to 57 mm 0.15 / 0.05, a working gearbox is damaged (red). Was: 0.6 / 0.3 and destroyed for every size
		; 2026-12-22 owner: "Destroying already damaged should be the case no?": a gearbox that is already red is destroyed. Was (a few hours): damaged only
		{if tagged "sg_c_small"
			{if tagged "sg_b_d" {if rand 0.15 ("robz_mod_transmission_small")}
				else tagged "sg_b_h" {if rand 0.05 ("robz_mod_transmission_small")}
			}
			else tagged "sg_b_d" {if rand 0.6 ("robz_mod_transmission")}
			else tagged "sg_b_h" {if rand 0.3 ("robz_mod_transmission")}
		}
		("robz_mod_suspension")
		else tagged "sg_p_engine"
		("robz_mod_fittings")
		; 2026-12-10 owner: "Every component should have its own wear pool": a transmission part, fittings only [I]. Was: none, the alert
		("robz_mod_stall" p(engine))	; 2026-12-22: a worn engine stalls when hit. Was: none
		else tagged "sg_p_transmission"
		("robz_mod_fittings")
		("robz_mod_stall" p(transmission))	; 2026-12-22: a worn gearbox hit stalls the engine. Was: none
		else {con "ROBZ-ALERT robz_module_volume_unknown: a wear event on the front pool has no part tag, no module roll, in safety_modules.inc robz_modules_front"}
	}
)

; robz_modules_rear: the module rules of one wear event on the rear pool.
; ALERT robz_module_volume_unknown (2026-11-29): a wear event reached the module rules with no part tag sg_p_*
;   (body, turret or engine): the pool part chain and this chain disagree. No module roll. Costs nothing on the
;   normal path (final else).
(define "robz_modules_rear"
	{if tagged "sg_p_turret"
		("robz_mod_fittings")
		("robz_mod_ring")
		else tagged "sg_p_body"
		("robz_mod_fittings")
		("robz_mod_suspension")
		else tagged "sg_p_engine"
		("robz_mod_fittings")
		("robz_mod_engine_roll")	; 2026-12-22: by shell size. Was: band d sure, band h 0.5, destroyed, every size
		; 2026-12-10 owner: "Every component should have its own wear pool": a transmission part, fittings only [I]. Was: none, the alert
		("robz_mod_stall" p(engine))	; 2026-12-22: a worn engine stalls when hit. Was: none
		else tagged "sg_p_transmission"
		("robz_mod_fittings")
		("robz_mod_stall" p(transmission))	; 2026-12-22: a worn gearbox hit stalls the engine. Was: none
		else {con "ROBZ-ALERT robz_module_volume_unknown: a wear event on the rear pool has no part tag, no module roll, in safety_modules.inc robz_modules_rear"}
	}
)

; robz_modules_side (2026-12-10 owner: "Step 2 just add handling for else side into a generic 3rd wear pool"): the module rules of one wear event on the
;   third (side) pool: the rear rules (turret: fittings, ring; hull: fittings, suspension; engine: fittings, engine d sure,
;   h 0.5; HE of 20 to 57 mm 0.35 / 0.15, a working engine is damaged (red), a red one is destroyed) [I, owner to check].
;   Was: side, roof and floor hits ran robz_modules_rear.
;   2026-12-22 owner: "Destroying already damaged should be the case no?". Was (a few hours): small HE damaged only
; ALERT robz_module_volume_unknown (2026-12-10, side pool): as above. Costs nothing on the normal path (final else).
(define "robz_modules_side"
	{if tagged "sg_p_turret"
		("robz_mod_fittings")
		("robz_mod_ring")
		else tagged "sg_p_body"
		("robz_mod_fittings")
		("robz_mod_suspension")
		else tagged "sg_p_engine"
		("robz_mod_fittings")
		("robz_mod_engine_roll")	; 2026-12-22: by shell size. Was: band d sure, band h 0.5, destroyed, every size
		; 2026-12-10 owner: "Every component should have its own wear pool": a transmission part, fittings only [I]. Was: none, the alert
		("robz_mod_stall" p(engine))	; 2026-12-22: a worn engine stalls when hit. Was: none
		else tagged "sg_p_transmission"
		("robz_mod_fittings")
		("robz_mod_stall" p(transmission))	; 2026-12-22: a worn gearbox hit stalls the engine. Was: none
		else {con "ROBZ-ALERT robz_module_volume_unknown: a wear event on the side pool has no part tag, no module roll, in safety_modules.inc robz_modules_side"}
	}
)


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
;   ring jam   turret part         f3 / l1 / l2 0.4: turret_drive break, repairable (K5: ring jam from r 0.4)
;   ring bent  turret part         h 0.3, d 0.6: turret_drive destroy, permanent
;   gun barrel turret part, front  d 0.3: gun destroy, permanent
;   sight      turret part, front  h 0.3, d 0.6: tag mod_sight_gone only, silent; no script action can change sight [V]
;   gearbox    hull part, front    h 0.3, d 0.6: transmission destroy through transmission_break, permanent
;   suspension hull part           h 0.2, d 0.4: tracked only, movement_limit slow (0.45 x top), permanent [T]
;   engine     engine part, rear   h 0.5, d sure: engine destroy, permanent
;   structure  the pool itself (safety_pool.inc), never repaired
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
(define "robz_mod_ring"
	{if tagged "sg_b_d" {if rand 0.6 {tags add "mod_hit"}}
		else tagged "sg_b_h" {if rand 0.3 {tags add "mod_hit"}}
	}
	{if tagged "mod_hit"
		{tags remove "mod_hit"}
		{if not "turret_drive_destroyed"
			{set "turret_drive_destroyed" 1}
			{components "turret_drive" destroy}
			{damage_report "turret_drive" "<c(FF1F00)>Turret ring bent<c(FFFFFF)>"}
			{ik_enable "turret" 0}
		}
		else tagged "sg_b_l2" ("robz_mod_ring_jam")
		else tagged "sg_b_l1" ("robz_mod_ring_jam")
		else tagged "sg_b_f3" ("robz_mod_ring_jam")
	}
)
(define "robz_mod_ring_jam"
	{if rand 0.4
		{if work "turret_drive"
			{components "turret_drive" break}
			{damage_report "turret_drive" "<c(FFFF00)>Turret ring jammed<c(FFFFFF)>"}
			{ik_enable "turret" 0}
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
(define "robz_mod_transmission"
	{if not "transmission_destroyed"
		{set "transmission_destroyed" 1}
		{if work "transmission"
			{call "transmission_break"}
			else
			{components "transmission" destroy}
			{damage_report "transmission" "<c(FF1F00)>Transmission destroyed<c(FFFFFF)>"}
		}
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

; robz_modules_front: the module rules of one wear event on the front pool.
; ALERT robz_module_volume_unknown (2026-11-29): a wear event reached the module rules with no part tag sg_p_*
;   (body, turret or engine): the pool part chain and this chain disagree. No module roll. Costs nothing on the
;   normal path (final else).
(define "robz_modules_front"
	{if tagged "sg_p_turret"
		("robz_mod_fittings")
		("robz_mod_ring")
		{if tagged "sg_b_d" {if rand 0.3 ("robz_mod_gun")}}
		{if tagged "sg_b_d" {if rand 0.6 ("robz_mod_sight")}
			else tagged "sg_b_h" {if rand 0.3 ("robz_mod_sight")}
		}
		else tagged "sg_p_body"
		("robz_mod_fittings")
		{if tagged "sg_b_d" {if rand 0.6 ("robz_mod_transmission")}
			else tagged "sg_b_h" {if rand 0.3 ("robz_mod_transmission")}
		}
		("robz_mod_suspension")
		else tagged "sg_p_engine"
		("robz_mod_fittings")
		; 2026-12-10 owner: "Every component should have its own wear pool": a transmission part, fittings only [I]. Was: none, the alert
		else tagged "sg_p_transmission"
		("robz_mod_fittings")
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
		{if tagged "sg_b_d" ("robz_mod_engine")
			else tagged "sg_b_h" {if rand 0.5 ("robz_mod_engine")}
		}
		; 2026-12-10 owner: "Every component should have its own wear pool": a transmission part, fittings only [I]. Was: none, the alert
		else tagged "sg_p_transmission"
		("robz_mod_fittings")
		else {con "ROBZ-ALERT robz_module_volume_unknown: a wear event on the rear pool has no part tag, no module roll, in safety_modules.inc robz_modules_rear"}
	}
)

; robz_modules_side (2026-12-10 owner: "Step 2 just add handling for else side into a generic 3rd wear pool"): the module rules of one wear event on the
;   third (side) pool: the rear rules (turret: fittings, ring; hull: fittings, suspension; engine: fittings, engine d sure,
;   h 0.5) [I, owner to check]. Was: side, roof and floor hits ran robz_modules_rear.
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
		{if tagged "sg_b_d" ("robz_mod_engine")
			else tagged "sg_b_h" {if rand 0.5 ("robz_mod_engine")}
		}
		; 2026-12-10 owner: "Every component should have its own wear pool": a transmission part, fittings only [I]. Was: none, the alert
		else tagged "sg_p_transmission"
		("robz_mod_fittings")
		else {con "ROBZ-ALERT robz_module_volume_unknown: a wear event on the side pool has no part tag, no module roll, in safety_modules.inc robz_modules_side"}
	}
)


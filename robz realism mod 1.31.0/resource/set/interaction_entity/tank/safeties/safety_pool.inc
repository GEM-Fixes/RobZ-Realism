; safety_pool.inc: the hidden wear pool of RobZ Realism tanks, one pool per vehicle half (safety rework W2, 2026-11-29).
; Included in tank.inc, block {"tank"}, after safety_rungs.inc (the shared rung table from tools/safetygen).
; Owner: "31.4 drop" and the settled points O1, O3, O4 (E:/arsenal-tmp/wave9/RULES.md); plan Part 4 W1 + W2, Part 2 A5.
; Not run in the game.
;
; What it does
;   Two pools for the whole vehicle: FRONT and REAR. Hull, turret, mantlet and engine hits share them (O1). A hit
;   or blast from the front wears the front pool, measured on the front plate; everything else (rear, sides, roof)
;   wears the rear pool, measured on the rear plate (O1). 10 steps per pool, never repaired. Step 10 of either
;   pool = knocked out: the crew bails as today and the vehicle is dead (O4, mp_destroy).
;   Feeds: (1) a direct HE hit, bullet_hit with stuff "fg" - AP rounds carry the same size tags, so HE is tested
;   first - band by the shell class: sg_hit_front / sg_hit_rear; (2) a blast, blast_hit, band by the energy at the
;   volume: sg_blast_front / sg_blast_rear, only above E 3.6 (owner 2026-11-29, Set 41.1; was 3.5) or as the contact burst of a direct hit - ring guard,
;   plan 2.5. A blast side is front or back by position only (INT-07).
;   Once per part (owner 31.2 "no"): a direct HE hit marks its part for 0.1 s (sg_dh_body / _turret / _engine);
;   every blast_hit on that part in that time, one per layer, is the own burst of the shell and is skipped.
;   A blast reaching two volumes still counts on both (14.1 "keep double damage"). 2026-11-29 W3/W4: the mark is no
;   longer cleared by the first layer, so the later layers of the own burst are skipped too (was: they counted).
;   The pierce counter (penetration_safety, damage_counter, Early Bailing) stays beside this pool (31.1 "keep").
;
; Bands (from the safetygen table header, rules robz.seed.inc): wear per hit and the step it may not pass
;   f1 0.05 chance of one step, up to 8 | f2 0.15, 8 | f3 0.30, 8 | l1 0.5, 9 | l2 one step, 9 | h two steps, 10 |
;   d three steps, 10. Fittings and the spall of band h are not built here (W3, W6).
;
; Tags (entity tags only, no flag name; the flag table stays at 120 of 128):
;   pf_1 .. pf_10 front step, pr_1 .. pr_10 rear step: one tag per pool, swapped up; no tag = step 0.
;   sgf_<mm> / sgr_<mm> unit rung (defs, package W13; until then the class fallback below sets them, with sg_fb).
;   sg_okf / sg_okr rung looked up; sg_b_* band (set by safety_rungs.inc, removed here); sg_p_* part of this hit;
;   sg_dh, sg_dh_<part> direct-hit marks; sg_own, sg_go, sg_h_front, sg_h_rear scratch tags of one event.

; robz_pool_rung_front: once per unit, finds the front rung tag sgf_<mm>; without one (no W13 def tag yet)
;   the class fallback sets it: the median front rung of the class from `safetygen list`, 2026-11-29: armoured car
;   16, light 20, medium 50, heavy 90 mm; 89 / 57 / 151 / 90 defs. Class tests:
;   tag "armored_car", flags light_tank / medium_tank / heavy_tank (set on spawn in tank.inc). Costs one tag test per hit after the first.
;   ALERT robz_pool_rung_tag_missing (2026-11-29): a unit of the tank block with no rung tag and no class reached the
;   pool: its front pool takes no wear. Once per unit (sg_okf is set with the alert).
(define "robz_pool_rung_front"
	{if not tagged "sg_okf"
		{if tagged "sgf_5" {tags add "sg_okf"}
		else tagged "sgf_8" {tags add "sg_okf"}
		else tagged "sgf_10" {tags add "sg_okf"}
		else tagged "sgf_13" {tags add "sg_okf"}
		else tagged "sgf_16" {tags add "sg_okf"}
		else tagged "sgf_20" {tags add "sg_okf"}
		else tagged "sgf_25" {tags add "sg_okf"}
		else tagged "sgf_30" {tags add "sg_okf"}
		else tagged "sgf_35" {tags add "sg_okf"}
		else tagged "sgf_40" {tags add "sg_okf"}
		else tagged "sgf_45" {tags add "sg_okf"}
		else tagged "sgf_50" {tags add "sg_okf"}
		else tagged "sgf_60" {tags add "sg_okf"}
		else tagged "sgf_70" {tags add "sg_okf"}
		else tagged "sgf_80" {tags add "sg_okf"}
		else tagged "sgf_90" {tags add "sg_okf"}
		else tagged "sgf_100" {tags add "sg_okf"}
		else tagged "sgf_120" {tags add "sg_okf"}
		else tagged "sgf_150" {tags add "sg_okf"}
		else tagged "sgf_180" {tags add "sg_okf"}
		else tagged "sgf_220" {tags add "sg_okf"}
		else tagged "sgf_260" {tags add "sg_okf"}
		else tagged "armored_car" {tags add "sgf_16 sg_okf sg_fb"}
		else "heavy_tank" {tags add "sgf_90 sg_okf sg_fb"}
		else "medium_tank" {tags add "sgf_50 sg_okf sg_fb"}
		else "light_tank" {tags add "sgf_20 sg_okf sg_fb"}
		else {tags add "sg_okf"}{con "ROBZ-ALERT robz_pool_rung_tag_missing: a tank with no sgf_ rung tag and no class tag reached the wear pool, its front pool takes no wear, in safety_pool.inc robz_pool_rung_front"}
		}
	}
)

; robz_pool_rung_rear: once per unit, finds the rear rung tag sgr_<mm>; without one (no W13 def tag yet)
;   the class fallback sets it: the median rear rung of the class from `safetygen list`, 2026-11-29: armoured car
;   10, light 16, medium 30, heavy 60 mm; 89 / 57 / 151 / 90 defs. Class tests:
;   tag "armored_car", flags light_tank / medium_tank / heavy_tank (set on spawn in tank.inc). Costs one tag test per hit after the first.
;   ALERT robz_pool_rung_tag_missing (2026-11-29): a unit of the tank block with no rung tag and no class reached the
;   pool: its rear pool takes no wear. Once per unit (sg_okr is set with the alert).
(define "robz_pool_rung_rear"
	{if not tagged "sg_okr"
		{if tagged "sgr_5" {tags add "sg_okr"}
		else tagged "sgr_8" {tags add "sg_okr"}
		else tagged "sgr_10" {tags add "sg_okr"}
		else tagged "sgr_13" {tags add "sg_okr"}
		else tagged "sgr_16" {tags add "sg_okr"}
		else tagged "sgr_20" {tags add "sg_okr"}
		else tagged "sgr_25" {tags add "sg_okr"}
		else tagged "sgr_30" {tags add "sg_okr"}
		else tagged "sgr_35" {tags add "sg_okr"}
		else tagged "sgr_40" {tags add "sg_okr"}
		else tagged "sgr_45" {tags add "sg_okr"}
		else tagged "sgr_50" {tags add "sg_okr"}
		else tagged "sgr_60" {tags add "sg_okr"}
		else tagged "sgr_70" {tags add "sg_okr"}
		else tagged "sgr_80" {tags add "sg_okr"}
		else tagged "sgr_90" {tags add "sg_okr"}
		else tagged "sgr_100" {tags add "sg_okr"}
		else tagged "sgr_120" {tags add "sg_okr"}
		else tagged "sgr_150" {tags add "sg_okr"}
		else tagged "sgr_180" {tags add "sg_okr"}
		else tagged "sgr_220" {tags add "sg_okr"}
		else tagged "sgr_260" {tags add "sg_okr"}
		else tagged "armored_car" {tags add "sgr_10 sg_okr sg_fb"}
		else "heavy_tank" {tags add "sgr_60 sg_okr sg_fb"}
		else "medium_tank" {tags add "sgr_30 sg_okr sg_fb"}
		else "light_tank" {tags add "sgr_16 sg_okr sg_fb"}
		else {tags add "sg_okr"}{con "ROBZ-ALERT robz_pool_rung_tag_missing: a tank with no sgr_ rung tag and no class tag reached the wear pool, its rear pool takes no wear, in safety_pool.inc robz_pool_rung_rear"}
		}
	}
)

; robz_pool_up_front_c8: one step up the front pool, not past step 8
(define "robz_pool_up_front_c8"
	{if tagged "pf_10"	; at or above the ceiling: no step
		else tagged "pf_9"	; at or above the ceiling: no step
		else tagged "pf_8"	; at or above the ceiling: no step
		else tagged "pf_7" {tags remove "pf_7"}{tags add "pf_8"}
		else tagged "pf_6" {tags remove "pf_6"}{tags add "pf_7"}
		else tagged "pf_5" {tags remove "pf_5"}{tags add "pf_6"}
		else tagged "pf_4" {tags remove "pf_4"}{tags add "pf_5"}
		else tagged "pf_3" {tags remove "pf_3"}{tags add "pf_4"}
		else tagged "pf_2" {tags remove "pf_2"}{tags add "pf_3"}
		else tagged "pf_1" {tags remove "pf_1"}{tags add "pf_2"}
		else {tags add "pf_1"}
	}
)
; robz_pool_up_front_c9: one step up the front pool, not past step 9
(define "robz_pool_up_front_c9"
	{if tagged "pf_10"	; at or above the ceiling: no step
		else tagged "pf_9"	; at or above the ceiling: no step
		else tagged "pf_8" {tags remove "pf_8"}{tags add "pf_9"}
		else tagged "pf_7" {tags remove "pf_7"}{tags add "pf_8"}
		else tagged "pf_6" {tags remove "pf_6"}{tags add "pf_7"}
		else tagged "pf_5" {tags remove "pf_5"}{tags add "pf_6"}
		else tagged "pf_4" {tags remove "pf_4"}{tags add "pf_5"}
		else tagged "pf_3" {tags remove "pf_3"}{tags add "pf_4"}
		else tagged "pf_2" {tags remove "pf_2"}{tags add "pf_3"}
		else tagged "pf_1" {tags remove "pf_1"}{tags add "pf_2"}
		else {tags add "pf_1"}
	}
)
; robz_pool_up_front_c10: one step up the front pool, not past step 10; step 10 = knocked out
(define "robz_pool_up_front_c10"
	{if tagged "pf_10"	; at or above the ceiling: no step
		else tagged "pf_9" {tags remove "pf_9"}{tags add "pf_10"}{call "robz_pool_ko"}
		else tagged "pf_8" {tags remove "pf_8"}{tags add "pf_9"}
		else tagged "pf_7" {tags remove "pf_7"}{tags add "pf_8"}
		else tagged "pf_6" {tags remove "pf_6"}{tags add "pf_7"}
		else tagged "pf_5" {tags remove "pf_5"}{tags add "pf_6"}
		else tagged "pf_4" {tags remove "pf_4"}{tags add "pf_5"}
		else tagged "pf_3" {tags remove "pf_3"}{tags add "pf_4"}
		else tagged "pf_2" {tags remove "pf_2"}{tags add "pf_3"}
		else tagged "pf_1" {tags remove "pf_1"}{tags add "pf_2"}
		else {tags add "pf_1"}
	}
)
; robz_pool_up_rear_c8: one step up the rear pool, not past step 8
(define "robz_pool_up_rear_c8"
	{if tagged "pr_10"	; at or above the ceiling: no step
		else tagged "pr_9"	; at or above the ceiling: no step
		else tagged "pr_8"	; at or above the ceiling: no step
		else tagged "pr_7" {tags remove "pr_7"}{tags add "pr_8"}
		else tagged "pr_6" {tags remove "pr_6"}{tags add "pr_7"}
		else tagged "pr_5" {tags remove "pr_5"}{tags add "pr_6"}
		else tagged "pr_4" {tags remove "pr_4"}{tags add "pr_5"}
		else tagged "pr_3" {tags remove "pr_3"}{tags add "pr_4"}
		else tagged "pr_2" {tags remove "pr_2"}{tags add "pr_3"}
		else tagged "pr_1" {tags remove "pr_1"}{tags add "pr_2"}
		else {tags add "pr_1"}
	}
)
; robz_pool_up_rear_c9: one step up the rear pool, not past step 9
(define "robz_pool_up_rear_c9"
	{if tagged "pr_10"	; at or above the ceiling: no step
		else tagged "pr_9"	; at or above the ceiling: no step
		else tagged "pr_8" {tags remove "pr_8"}{tags add "pr_9"}
		else tagged "pr_7" {tags remove "pr_7"}{tags add "pr_8"}
		else tagged "pr_6" {tags remove "pr_6"}{tags add "pr_7"}
		else tagged "pr_5" {tags remove "pr_5"}{tags add "pr_6"}
		else tagged "pr_4" {tags remove "pr_4"}{tags add "pr_5"}
		else tagged "pr_3" {tags remove "pr_3"}{tags add "pr_4"}
		else tagged "pr_2" {tags remove "pr_2"}{tags add "pr_3"}
		else tagged "pr_1" {tags remove "pr_1"}{tags add "pr_2"}
		else {tags add "pr_1"}
	}
)
; robz_pool_up_rear_c10: one step up the rear pool, not past step 10; step 10 = knocked out
(define "robz_pool_up_rear_c10"
	{if tagged "pr_10"	; at or above the ceiling: no step
		else tagged "pr_9" {tags remove "pr_9"}{tags add "pr_10"}{call "robz_pool_ko"}
		else tagged "pr_8" {tags remove "pr_8"}{tags add "pr_9"}
		else tagged "pr_7" {tags remove "pr_7"}{tags add "pr_8"}
		else tagged "pr_6" {tags remove "pr_6"}{tags add "pr_7"}
		else tagged "pr_5" {tags remove "pr_5"}{tags add "pr_6"}
		else tagged "pr_4" {tags remove "pr_4"}{tags add "pr_5"}
		else tagged "pr_3" {tags remove "pr_3"}{tags add "pr_4"}
		else tagged "pr_2" {tags remove "pr_2"}{tags add "pr_3"}
		else tagged "pr_1" {tags remove "pr_1"}{tags add "pr_2"}
		else {tags add "pr_1"}
	}
)

; robz_pool_apply_front: the band tag set by safety_rungs.inc -> steps of the front pool, then all band tags off
(define "robz_pool_apply_front"
	{if tagged "sg_b_d" ("robz_pool_up_front_c10")("robz_pool_up_front_c10")("robz_pool_up_front_c10")
		else tagged "sg_b_h" ("robz_pool_up_front_c10")("robz_pool_up_front_c10")
		else tagged "sg_b_l2" ("robz_pool_up_front_c9")
		else tagged "sg_b_l1" {if rand 0.5 ("robz_pool_up_front_c9")}
		else tagged "sg_b_f3" {if rand 0.3 ("robz_pool_up_front_c8")}
		else tagged "sg_b_f2" {if rand 0.15 ("robz_pool_up_front_c8")}
		else tagged "sg_b_f1" {if rand 0.05 ("robz_pool_up_front_c8")}
	}
	; 2026-11-29 W3: the module rules of this wear event, while band and part tags are set (safety_modules.inc)
	("robz_modules_front")
	{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1"}
)
; robz_pool_apply_rear: the band tag set by safety_rungs.inc -> steps of the rear pool, then all band tags off
(define "robz_pool_apply_rear"
	{if tagged "sg_b_d" ("robz_pool_up_rear_c10")("robz_pool_up_rear_c10")("robz_pool_up_rear_c10")
		else tagged "sg_b_h" ("robz_pool_up_rear_c10")("robz_pool_up_rear_c10")
		else tagged "sg_b_l2" ("robz_pool_up_rear_c9")
		else tagged "sg_b_l1" {if rand 0.5 ("robz_pool_up_rear_c9")}
		else tagged "sg_b_f3" {if rand 0.3 ("robz_pool_up_rear_c8")}
		else tagged "sg_b_f2" {if rand 0.15 ("robz_pool_up_rear_c8")}
		else tagged "sg_b_f1" {if rand 0.05 ("robz_pool_up_rear_c8")}
	}
	; 2026-11-29 W3: the module rules of this wear event, while band and part tags are set (safety_modules.inc)
	("robz_modules_rear")
	{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1"}
)

; robz_pool_mark_hd (2026-11-29 W4, owner 14.2 and plan P3.2 item 7): a direct HE hit in band h or d marks sg_hd.
;   If no pierce follows (the spall roll still finds sp_pend), the hit is a burst inside the plate: tank.inc
;   then skips the spall rows (sp_lodged). The pool roll of this hit is its one heavy roll.
(define "robz_pool_mark_hd"
	{if tagged "sg_b_d" {tags add "sg_hd"}
		else tagged "sg_b_h" {tags add "sg_hd"}
	}
)

; robz_pool_part: sets sg_p_<part> and sg_p_any for a hull, turret (mantlet group) or engine volume, by name or
;   by part, as the spall gate of tank.inc. mantlet_gun is the gun group (owner: "move the mantlet to gun group"):
;   no pool. Tracks, wheels, gun, skirts, shields, inner volumes: no pool.
(define "robz_pool_part"
	{tags remove "sg_p_body sg_p_turret sg_p_engine sg_p_any"}
	{if volume "mantlet_gun"	; gun group: no pool
		else volume "mantlet" {tags add "sg_p_turret sg_p_any"}
		else volume "mantlet2" {tags add "sg_p_turret sg_p_any"}
		else volume "mantlet1" {if not volume "gun" {tags add "sg_p_turret sg_p_any"}}	; 2026-12-03 (owner: "102.2 yes", fix the plain faults): mantlet1 counts as mantlet unless the def tags it gun; was no branch
		else volume "mantled" {tags add "sg_p_turret sg_p_any"}
		else volume "hole_man" {tags add "sg_p_turret sg_p_any"}
		else volume "body" {tags add "sg_p_body sg_p_any"}
		else volume "turret" {tags add "sg_p_turret sg_p_any"}
		else volume "engine" {tags add "sg_p_engine sg_p_any"}
		else component "body" {tags add "sg_p_body sg_p_any"}
		else component "turret" {tags add "sg_p_turret sg_p_any"}
		else component "engine" {tags add "sg_p_engine sg_p_any"}
	}
)

; ---- feed 1: direct HE hit (the real face, the shell class) ----
; ALERT robz_pool_half_unknown (2026-11-29): a direct hit or blast with no side reached the pool: no wear. A bullet always
;   carries its side and a blast its position, so this should never run. Costs nothing on the normal path.
; robz_pool_direct is a define, not a handler: the tank block already has {on bullet_hit} from the define
;   com_mode (vehicle.inc, used in general_scripts_defines.inc), and a second one is an error. It is called first
;   in {on bullet_hit} of the class files tank_light / tank_medium / tank_heavy / tank_armoredcar.inc.
(define "robz_pool_direct"
	{tags remove "sg_hd"}	; 2026-11-29 W4: the lodged-burst mark of the last HE hit
	{if stuff "fg"	; HE first: AP rounds carry the same size tags
		("robz_pool_part")
		{if tagged "sg_p_any"
			("robz_pool_rung_front")
			("robz_pool_rung_rear")
			{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1 sg_h_front sg_h_rear"}
			{if hit_side front {tags add "sg_h_front"}
				else hit_side back {tags add "sg_h_rear"}
				else hit_side left {tags add "sg_h_rear"}	; O1: sides, roof and floor wear the rear pool
				else hit_side right {tags add "sg_h_rear"}
				else hit_side top {tags add "sg_h_rear"}
				else hit_side bottom {tags add "sg_h_rear"}
				else {con "ROBZ-ALERT robz_pool_half_unknown: a direct HE hit has no side, no wear, in safety_pool.inc robz_pool_direct"}
			}
			{if tagged "sg_h_front" ("sg_hit_front")("robz_pool_mark_hd")("robz_pool_apply_front")
				else tagged "sg_h_rear" ("sg_hit_rear")("robz_pool_mark_hd")("robz_pool_apply_rear")
			}
			{tags remove "sg_h_front sg_h_rear"}
			; owner 31.2 "no": this shell counts once on this part; its own burst is skipped on it for 0.1 s [T timing]
			{if tagged "sg_p_body" {tags add "sg_dh_body"}
				else tagged "sg_p_turret" {tags add "sg_dh_turret"}
				else tagged "sg_p_engine" {tags add "sg_dh_engine"}
			}
			{tags add "sg_dh"}
			{delay 0.1 {tags remove "sg_dh sg_dh_body sg_dh_turret sg_dh_engine"}}
		}
		{tags remove "sg_p_body sg_p_turret sg_p_engine sg_p_any"}
	}
)

; ---- feed 2: blast (side by position, energy at the volume) ----
; Replaces blast_safety.inc and the old blast counter (W1, O3: the old counter goes off as this pool arrives).
{on blast_hit
	("robz_pool_part")
	{if tagged "sg_p_any"
		{tags remove "sg_own sg_go"}
		{if tagged "sg_p_body" {if tagged "sg_dh_body" {tags add "sg_own"}}
			else tagged "sg_p_turret" {if tagged "sg_dh_turret" {tags add "sg_own"}}
			else tagged "sg_p_engine" {if tagged "sg_dh_engine" {tags add "sg_own"}}
		}
		{if tagged "sg_own"	; the own burst of a direct HE hit on this part: counted by feed 1 (31.2)
			else min_energy 3.6 {tags add "sg_go"}	; ring guard: only a core delivers more than 3.6 (owner 2026-11-29, Set 41.1: "raise it"; was 3.5, which let the 3.6 ring of the fg presets through)
			else tagged "sg_dh" {tags add "sg_go"}	; a contact burst of a direct hit on this vehicle, other part
		}
		{if tagged "sg_go"
			("robz_pool_rung_front")
			("robz_pool_rung_rear")
			{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1"}
			{if hit_side front ("sg_blast_front")("robz_pool_apply_front")
				else hit_side back ("sg_blast_rear")("robz_pool_apply_rear")
				else {con "ROBZ-ALERT robz_pool_half_unknown: a blast has no position, no wear, in safety_pool.inc blast_hit"}
			}
		}
		{tags remove "sg_own sg_go"}
	}
	{tags remove "sg_p_body sg_p_turret sg_p_engine sg_p_any"}
}

; ---- knocked out by wear (O4): crew bails as today, then the vehicle is dead (mp_destroy) ----
; ALERT robz_pool_ko_twice (2026-11-29): a pool reached step 10 on a unit already tagged "destroyed" - another
;   knock-out came first: no second knock-out. Costs one tag test per knock-out.
{on "robz_pool_ko"
	{if tagged "destroyed"
		{con "ROBZ-ALERT robz_pool_ko_twice: a wear pool reached step 10 on a vehicle already knocked out, in safety_pool.inc robz_pool_ko"}
		else
		; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the one knock-out line of robz_endstate.inc, part tag end, red Knocked Out: Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": no line when the vehicle already has its end line. Was: {damage_report "body" "<c(FF1F00)>Knocked Out From Armor Wear<c(FFFFFF)>"}
		("robz_end_ko")
		{reset_manual_control}
		{able select 0}
		{able repaired 0}
		{call "notify_break"}
		{tags add "destroyed"}
		{delay 3 1
			{call "engine stop view"}
			{crew_emit}
			{delay 2 {crew_emit}}
			{delay 4 {crew_emit}}
			{delay 6 {crew_emit}}
			{delay 7 {call "mp_destroy"}}	; after the last crew_emit: the engine counts the vehicle dead [T]
		}
	}
}

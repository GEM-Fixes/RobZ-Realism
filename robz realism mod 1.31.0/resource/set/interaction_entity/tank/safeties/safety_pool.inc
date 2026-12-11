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
;
; 2026-12-10 owner: "Step 2 just add handling for else side into a generic 3rd wear pool" (blast fix build b, step 2): a THIRD pool,
;   ps_1 .. ps_10, takes every direct HE hit on neither face (left, right, top, bottom; turret and mantlet too) and every
;   blast whose first volume is a named side fitting (skirt, side plate, fender). Same 10 steps, same bands, measured on
;   the rear rung (no side rung exists). Full = knocked out, as the other two. The first volume may now be a skirt, spaced
;   plate or fitting: it counts as the hull by the hit face (robz_pool_part). Was: two pools, sides and roof wore the rear
;   pool, and a first volume outside body / turret / mantlet / engine fed no pool.
; 2026-12-10 owner: "6 option a" (step 6): f1 / f2 / f3 / l1 add a fixed share of a step, kept per pool in twentieths
;   pfq_1 .. pfq_19, prq_, psq_ (1, 3, 6, 10 twentieths); l2 / h / d add 1 / 2 / 3 whole steps as before. Dice only for
;   the last step (9 to 10, 0.5); a failed roll leaves pf_hold / pr_hold / ps_hold and the next one is sure. Caps kept:
;   f bands to step 8, l bands to 9, h and d to 10. Was: f1 0.05 / f2 0.15 / f3 0.30 / l1 0.5 chance of a whole step,
;   step 10 sure. The band table above (line 22) is the old form.
; 2026-12-10 scratch tags: sg_h_side; sg_lr (last step rolled this hit); sg_sv (first volume a side fitting); sg_lw / sg_ls
;   (this blast layer wore a pool / met a side fitting; read by the floor rule); sg_bh (a shell, rocket or bomb hit this
;   vehicle in the last 0.2 s); sg_gb, sg_gbt, sg_gbk, sg_gbr, sg_gc (floor rule, step 4, below).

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
		else tagged "pf_9" ("robz_pool_last_front")	; 2026-12-10 owner: "6 option a": dice only for the last step (robz_pool_last_front). Was: {tags remove "pf_9"}{tags add "pf_10"}{call "robz_pool_ko"}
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
		else tagged "pr_9" ("robz_pool_last_rear")	; 2026-12-10 owner: "6 option a": dice only for the last step (robz_pool_last_rear). Was: {tags remove "pr_9"}{tags add "pr_10"}{call "robz_pool_ko"}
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
	; 2026-12-10 owner: "6 option a": f1 / f2 / f3 / l1 add a fixed share of a step (robz_pool_q*), no dice; l2 / h / d as before.
	;   Was: l1 {if rand 0.5 (c9)}, f3 {if rand 0.3 (c8)}, f2 {if rand 0.15 (c8)}, f1 {if rand 0.05 (c8)}
	{if tagged "sg_b_d" ("robz_pool_up_front_c10")("robz_pool_up_front_c10")("robz_pool_up_front_c10")
		else tagged "sg_b_h" ("robz_pool_up_front_c10")("robz_pool_up_front_c10")
		else tagged "sg_b_l2" ("robz_pool_up_front_c9")
		else tagged "sg_b_l1" ("robz_pool_q10_front")
		else tagged "sg_b_f3" ("robz_pool_q6_front")
		else tagged "sg_b_f2" ("robz_pool_q3_front")
		else tagged "sg_b_f1" ("robz_pool_q1_front")
	}
	; 2026-11-29 W3: the module rules of this wear event, while band and part tags are set (safety_modules.inc)
	("robz_modules_front")
	; 2026-12-10 owner: "6 option a" and "Do all steps and test at end": sg_lr off (one last-step roll per hit), sg_lw on (this blast layer wore a
	;   pool: the floor rule adds no second wear). Was: {tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1"}
	{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1 sg_lr"}
	{tags add "sg_lw"}
)
; robz_pool_apply_rear: the band tag set by safety_rungs.inc -> steps of the rear pool, then all band tags off
(define "robz_pool_apply_rear"
	; 2026-12-10 owner: "6 option a": f1 / f2 / f3 / l1 add a fixed share of a step (robz_pool_q*), no dice; l2 / h / d as before.
	;   Was: l1 {if rand 0.5 (c9)}, f3 {if rand 0.3 (c8)}, f2 {if rand 0.15 (c8)}, f1 {if rand 0.05 (c8)}
	{if tagged "sg_b_d" ("robz_pool_up_rear_c10")("robz_pool_up_rear_c10")("robz_pool_up_rear_c10")
		else tagged "sg_b_h" ("robz_pool_up_rear_c10")("robz_pool_up_rear_c10")
		else tagged "sg_b_l2" ("robz_pool_up_rear_c9")
		else tagged "sg_b_l1" ("robz_pool_q10_rear")
		else tagged "sg_b_f3" ("robz_pool_q6_rear")
		else tagged "sg_b_f2" ("robz_pool_q3_rear")
		else tagged "sg_b_f1" ("robz_pool_q1_rear")
	}
	; 2026-11-29 W3: the module rules of this wear event, while band and part tags are set (safety_modules.inc)
	("robz_modules_rear")
	; 2026-12-10 owner: "6 option a" and "Do all steps and test at end": sg_lr off (one last-step roll per hit), sg_lw on (this blast layer wore a
	;   pool: the floor rule adds no second wear). Was: {tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1"}
	{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1 sg_lr"}
	{tags add "sg_lw"}
)
; robz_pool_apply_side (2026-12-10 owner: "Step 2 just add handling for else side into a generic 3rd wear pool"): the band tag set by safety_rungs.inc -> steps of the side pool,
;   then all band tags off
(define "robz_pool_apply_side"
	; 2026-12-10 owner: "6 option a": f1 / f2 / f3 / l1 add a fixed share of a step (robz_pool_q*), no dice; l2 / h / d as before.
	{if tagged "sg_b_d" ("robz_pool_up_side_c10")("robz_pool_up_side_c10")("robz_pool_up_side_c10")
		else tagged "sg_b_h" ("robz_pool_up_side_c10")("robz_pool_up_side_c10")
		else tagged "sg_b_l2" ("robz_pool_up_side_c9")
		else tagged "sg_b_l1" ("robz_pool_q10_side")
		else tagged "sg_b_f3" ("robz_pool_q6_side")
		else tagged "sg_b_f2" ("robz_pool_q3_side")
		else tagged "sg_b_f1" ("robz_pool_q1_side")
	}
	; 2026-11-29 W3: the module rules of this wear event, while band and part tags are set (safety_modules.inc)
	("robz_modules_side")
	; 2026-12-10 owner: "6 option a" and "Do all steps and test at end": sg_lr off (one last-step roll per hit), sg_lw on (this blast layer wore a
	;   pool: the floor rule adds no second wear). Was: {tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1"}
	{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1 sg_lr"}
	{tags add "sg_lw"}
)

; robz_pool_last_front (2026-12-10 owner: "6 option a"): the step from 9 to 10 of the front pool, the only dice of the pool.
;   One roll per hit (sg_lr): 0.5 to reach step 10, else pf_hold, and the next time the step is due it is sure, so the
;   knock-out comes on that hit or the next heavy one [I, 0.5 is my pick, owner to check].
(define "robz_pool_last_front"
	{if tagged "sg_lr"	; the last step was rolled on this hit already
		else tagged "pf_hold" {tags remove "pf_9 pf_hold"}{tags add "pf_10"}{call "robz_pool_ko"}
		else rand 0.5 {tags remove "pf_9"}{tags add "pf_10"}{call "robz_pool_ko"}
		else {tags add "pf_hold sg_lr"}
	}
)
; robz_pool_last_rear (2026-12-10 owner: "6 option a"): the step from 9 to 10 of the rear pool, the only dice of the pool.
;   One roll per hit (sg_lr): 0.5 to reach step 10, else pr_hold, and the next time the step is due it is sure, so the
;   knock-out comes on that hit or the next heavy one [I, 0.5 is my pick, owner to check].
(define "robz_pool_last_rear"
	{if tagged "sg_lr"	; the last step was rolled on this hit already
		else tagged "pr_hold" {tags remove "pr_9 pr_hold"}{tags add "pr_10"}{call "robz_pool_ko"}
		else rand 0.5 {tags remove "pr_9"}{tags add "pr_10"}{call "robz_pool_ko"}
		else {tags add "pr_hold sg_lr"}
	}
)
; robz_pool_last_side (2026-12-10 owner: "6 option a"): the step from 9 to 10 of the side pool, the only dice of the pool.
;   One roll per hit (sg_lr): 0.5 to reach step 10, else ps_hold, and the next time the step is due it is sure, so the
;   knock-out comes on that hit or the next heavy one [I, 0.5 is my pick, owner to check].
(define "robz_pool_last_side"
	{if tagged "sg_lr"	; the last step was rolled on this hit already
		else tagged "ps_hold" {tags remove "ps_9 ps_hold"}{tags add "ps_10"}{call "robz_pool_ko"}
		else rand 0.5 {tags remove "ps_9"}{tags add "ps_10"}{call "robz_pool_ko"}
		else {tags add "ps_hold sg_lr"}
	}
)

; robz_pool_q1_front (2026-12-10 owner: "6 option a"): band f1 adds 1 twentieths of a step to the front pool (pfq_1 .. pfq_19),
;   a full step carries into robz_pool_up_front_c8; nothing at or above step 8.
(define "robz_pool_q1_front"
	{if tagged "pf_10"	; at or above the cap: nothing
		else tagged "pf_9"	; at or above the cap: nothing
		else tagged "pf_8"	; at or above the cap: nothing
		else tagged "pfq_19" {tags remove "pfq_19"}("robz_pool_up_front_c8")
		else tagged "pfq_18" {tags remove "pfq_18"}{tags add "pfq_19"}
		else tagged "pfq_17" {tags remove "pfq_17"}{tags add "pfq_18"}
		else tagged "pfq_16" {tags remove "pfq_16"}{tags add "pfq_17"}
		else tagged "pfq_15" {tags remove "pfq_15"}{tags add "pfq_16"}
		else tagged "pfq_14" {tags remove "pfq_14"}{tags add "pfq_15"}
		else tagged "pfq_13" {tags remove "pfq_13"}{tags add "pfq_14"}
		else tagged "pfq_12" {tags remove "pfq_12"}{tags add "pfq_13"}
		else tagged "pfq_11" {tags remove "pfq_11"}{tags add "pfq_12"}
		else tagged "pfq_10" {tags remove "pfq_10"}{tags add "pfq_11"}
		else tagged "pfq_9" {tags remove "pfq_9"}{tags add "pfq_10"}
		else tagged "pfq_8" {tags remove "pfq_8"}{tags add "pfq_9"}
		else tagged "pfq_7" {tags remove "pfq_7"}{tags add "pfq_8"}
		else tagged "pfq_6" {tags remove "pfq_6"}{tags add "pfq_7"}
		else tagged "pfq_5" {tags remove "pfq_5"}{tags add "pfq_6"}
		else tagged "pfq_4" {tags remove "pfq_4"}{tags add "pfq_5"}
		else tagged "pfq_3" {tags remove "pfq_3"}{tags add "pfq_4"}
		else tagged "pfq_2" {tags remove "pfq_2"}{tags add "pfq_3"}
		else tagged "pfq_1" {tags remove "pfq_1"}{tags add "pfq_2"}
		else {tags add "pfq_1"}
	}
)
; robz_pool_q3_front (2026-12-10 owner: "6 option a"): band f2 adds 3 twentieths of a step to the front pool (pfq_1 .. pfq_19),
;   a full step carries into robz_pool_up_front_c8; nothing at or above step 8.
(define "robz_pool_q3_front"
	{if tagged "pf_10"	; at or above the cap: nothing
		else tagged "pf_9"	; at or above the cap: nothing
		else tagged "pf_8"	; at or above the cap: nothing
		else tagged "pfq_19" {tags remove "pfq_19"}{tags add "pfq_2"}("robz_pool_up_front_c8")
		else tagged "pfq_18" {tags remove "pfq_18"}{tags add "pfq_1"}("robz_pool_up_front_c8")
		else tagged "pfq_17" {tags remove "pfq_17"}("robz_pool_up_front_c8")
		else tagged "pfq_16" {tags remove "pfq_16"}{tags add "pfq_19"}
		else tagged "pfq_15" {tags remove "pfq_15"}{tags add "pfq_18"}
		else tagged "pfq_14" {tags remove "pfq_14"}{tags add "pfq_17"}
		else tagged "pfq_13" {tags remove "pfq_13"}{tags add "pfq_16"}
		else tagged "pfq_12" {tags remove "pfq_12"}{tags add "pfq_15"}
		else tagged "pfq_11" {tags remove "pfq_11"}{tags add "pfq_14"}
		else tagged "pfq_10" {tags remove "pfq_10"}{tags add "pfq_13"}
		else tagged "pfq_9" {tags remove "pfq_9"}{tags add "pfq_12"}
		else tagged "pfq_8" {tags remove "pfq_8"}{tags add "pfq_11"}
		else tagged "pfq_7" {tags remove "pfq_7"}{tags add "pfq_10"}
		else tagged "pfq_6" {tags remove "pfq_6"}{tags add "pfq_9"}
		else tagged "pfq_5" {tags remove "pfq_5"}{tags add "pfq_8"}
		else tagged "pfq_4" {tags remove "pfq_4"}{tags add "pfq_7"}
		else tagged "pfq_3" {tags remove "pfq_3"}{tags add "pfq_6"}
		else tagged "pfq_2" {tags remove "pfq_2"}{tags add "pfq_5"}
		else tagged "pfq_1" {tags remove "pfq_1"}{tags add "pfq_4"}
		else {tags add "pfq_3"}
	}
)
; robz_pool_q6_front (2026-12-10 owner: "6 option a"): band f3 adds 6 twentieths of a step to the front pool (pfq_1 .. pfq_19),
;   a full step carries into robz_pool_up_front_c8; nothing at or above step 8.
(define "robz_pool_q6_front"
	{if tagged "pf_10"	; at or above the cap: nothing
		else tagged "pf_9"	; at or above the cap: nothing
		else tagged "pf_8"	; at or above the cap: nothing
		else tagged "pfq_19" {tags remove "pfq_19"}{tags add "pfq_5"}("robz_pool_up_front_c8")
		else tagged "pfq_18" {tags remove "pfq_18"}{tags add "pfq_4"}("robz_pool_up_front_c8")
		else tagged "pfq_17" {tags remove "pfq_17"}{tags add "pfq_3"}("robz_pool_up_front_c8")
		else tagged "pfq_16" {tags remove "pfq_16"}{tags add "pfq_2"}("robz_pool_up_front_c8")
		else tagged "pfq_15" {tags remove "pfq_15"}{tags add "pfq_1"}("robz_pool_up_front_c8")
		else tagged "pfq_14" {tags remove "pfq_14"}("robz_pool_up_front_c8")
		else tagged "pfq_13" {tags remove "pfq_13"}{tags add "pfq_19"}
		else tagged "pfq_12" {tags remove "pfq_12"}{tags add "pfq_18"}
		else tagged "pfq_11" {tags remove "pfq_11"}{tags add "pfq_17"}
		else tagged "pfq_10" {tags remove "pfq_10"}{tags add "pfq_16"}
		else tagged "pfq_9" {tags remove "pfq_9"}{tags add "pfq_15"}
		else tagged "pfq_8" {tags remove "pfq_8"}{tags add "pfq_14"}
		else tagged "pfq_7" {tags remove "pfq_7"}{tags add "pfq_13"}
		else tagged "pfq_6" {tags remove "pfq_6"}{tags add "pfq_12"}
		else tagged "pfq_5" {tags remove "pfq_5"}{tags add "pfq_11"}
		else tagged "pfq_4" {tags remove "pfq_4"}{tags add "pfq_10"}
		else tagged "pfq_3" {tags remove "pfq_3"}{tags add "pfq_9"}
		else tagged "pfq_2" {tags remove "pfq_2"}{tags add "pfq_8"}
		else tagged "pfq_1" {tags remove "pfq_1"}{tags add "pfq_7"}
		else {tags add "pfq_6"}
	}
)
; robz_pool_q10_front (2026-12-10 owner: "6 option a"): band l1 adds 10 twentieths of a step to the front pool (pfq_1 .. pfq_19),
;   a full step carries into robz_pool_up_front_c9; nothing at or above step 9.
(define "robz_pool_q10_front"
	{if tagged "pf_10"	; at or above the cap: nothing
		else tagged "pf_9"	; at or above the cap: nothing
		else tagged "pfq_19" {tags remove "pfq_19"}{tags add "pfq_9"}("robz_pool_up_front_c9")
		else tagged "pfq_18" {tags remove "pfq_18"}{tags add "pfq_8"}("robz_pool_up_front_c9")
		else tagged "pfq_17" {tags remove "pfq_17"}{tags add "pfq_7"}("robz_pool_up_front_c9")
		else tagged "pfq_16" {tags remove "pfq_16"}{tags add "pfq_6"}("robz_pool_up_front_c9")
		else tagged "pfq_15" {tags remove "pfq_15"}{tags add "pfq_5"}("robz_pool_up_front_c9")
		else tagged "pfq_14" {tags remove "pfq_14"}{tags add "pfq_4"}("robz_pool_up_front_c9")
		else tagged "pfq_13" {tags remove "pfq_13"}{tags add "pfq_3"}("robz_pool_up_front_c9")
		else tagged "pfq_12" {tags remove "pfq_12"}{tags add "pfq_2"}("robz_pool_up_front_c9")
		else tagged "pfq_11" {tags remove "pfq_11"}{tags add "pfq_1"}("robz_pool_up_front_c9")
		else tagged "pfq_10" {tags remove "pfq_10"}("robz_pool_up_front_c9")
		else tagged "pfq_9" {tags remove "pfq_9"}{tags add "pfq_19"}
		else tagged "pfq_8" {tags remove "pfq_8"}{tags add "pfq_18"}
		else tagged "pfq_7" {tags remove "pfq_7"}{tags add "pfq_17"}
		else tagged "pfq_6" {tags remove "pfq_6"}{tags add "pfq_16"}
		else tagged "pfq_5" {tags remove "pfq_5"}{tags add "pfq_15"}
		else tagged "pfq_4" {tags remove "pfq_4"}{tags add "pfq_14"}
		else tagged "pfq_3" {tags remove "pfq_3"}{tags add "pfq_13"}
		else tagged "pfq_2" {tags remove "pfq_2"}{tags add "pfq_12"}
		else tagged "pfq_1" {tags remove "pfq_1"}{tags add "pfq_11"}
		else {tags add "pfq_10"}
	}
)
; robz_pool_q1_rear (2026-12-10 owner: "6 option a"): band f1 adds 1 twentieths of a step to the rear pool (prq_1 .. prq_19),
;   a full step carries into robz_pool_up_rear_c8; nothing at or above step 8.
(define "robz_pool_q1_rear"
	{if tagged "pr_10"	; at or above the cap: nothing
		else tagged "pr_9"	; at or above the cap: nothing
		else tagged "pr_8"	; at or above the cap: nothing
		else tagged "prq_19" {tags remove "prq_19"}("robz_pool_up_rear_c8")
		else tagged "prq_18" {tags remove "prq_18"}{tags add "prq_19"}
		else tagged "prq_17" {tags remove "prq_17"}{tags add "prq_18"}
		else tagged "prq_16" {tags remove "prq_16"}{tags add "prq_17"}
		else tagged "prq_15" {tags remove "prq_15"}{tags add "prq_16"}
		else tagged "prq_14" {tags remove "prq_14"}{tags add "prq_15"}
		else tagged "prq_13" {tags remove "prq_13"}{tags add "prq_14"}
		else tagged "prq_12" {tags remove "prq_12"}{tags add "prq_13"}
		else tagged "prq_11" {tags remove "prq_11"}{tags add "prq_12"}
		else tagged "prq_10" {tags remove "prq_10"}{tags add "prq_11"}
		else tagged "prq_9" {tags remove "prq_9"}{tags add "prq_10"}
		else tagged "prq_8" {tags remove "prq_8"}{tags add "prq_9"}
		else tagged "prq_7" {tags remove "prq_7"}{tags add "prq_8"}
		else tagged "prq_6" {tags remove "prq_6"}{tags add "prq_7"}
		else tagged "prq_5" {tags remove "prq_5"}{tags add "prq_6"}
		else tagged "prq_4" {tags remove "prq_4"}{tags add "prq_5"}
		else tagged "prq_3" {tags remove "prq_3"}{tags add "prq_4"}
		else tagged "prq_2" {tags remove "prq_2"}{tags add "prq_3"}
		else tagged "prq_1" {tags remove "prq_1"}{tags add "prq_2"}
		else {tags add "prq_1"}
	}
)
; robz_pool_q3_rear (2026-12-10 owner: "6 option a"): band f2 adds 3 twentieths of a step to the rear pool (prq_1 .. prq_19),
;   a full step carries into robz_pool_up_rear_c8; nothing at or above step 8.
(define "robz_pool_q3_rear"
	{if tagged "pr_10"	; at or above the cap: nothing
		else tagged "pr_9"	; at or above the cap: nothing
		else tagged "pr_8"	; at or above the cap: nothing
		else tagged "prq_19" {tags remove "prq_19"}{tags add "prq_2"}("robz_pool_up_rear_c8")
		else tagged "prq_18" {tags remove "prq_18"}{tags add "prq_1"}("robz_pool_up_rear_c8")
		else tagged "prq_17" {tags remove "prq_17"}("robz_pool_up_rear_c8")
		else tagged "prq_16" {tags remove "prq_16"}{tags add "prq_19"}
		else tagged "prq_15" {tags remove "prq_15"}{tags add "prq_18"}
		else tagged "prq_14" {tags remove "prq_14"}{tags add "prq_17"}
		else tagged "prq_13" {tags remove "prq_13"}{tags add "prq_16"}
		else tagged "prq_12" {tags remove "prq_12"}{tags add "prq_15"}
		else tagged "prq_11" {tags remove "prq_11"}{tags add "prq_14"}
		else tagged "prq_10" {tags remove "prq_10"}{tags add "prq_13"}
		else tagged "prq_9" {tags remove "prq_9"}{tags add "prq_12"}
		else tagged "prq_8" {tags remove "prq_8"}{tags add "prq_11"}
		else tagged "prq_7" {tags remove "prq_7"}{tags add "prq_10"}
		else tagged "prq_6" {tags remove "prq_6"}{tags add "prq_9"}
		else tagged "prq_5" {tags remove "prq_5"}{tags add "prq_8"}
		else tagged "prq_4" {tags remove "prq_4"}{tags add "prq_7"}
		else tagged "prq_3" {tags remove "prq_3"}{tags add "prq_6"}
		else tagged "prq_2" {tags remove "prq_2"}{tags add "prq_5"}
		else tagged "prq_1" {tags remove "prq_1"}{tags add "prq_4"}
		else {tags add "prq_3"}
	}
)
; robz_pool_q6_rear (2026-12-10 owner: "6 option a"): band f3 adds 6 twentieths of a step to the rear pool (prq_1 .. prq_19),
;   a full step carries into robz_pool_up_rear_c8; nothing at or above step 8.
(define "robz_pool_q6_rear"
	{if tagged "pr_10"	; at or above the cap: nothing
		else tagged "pr_9"	; at or above the cap: nothing
		else tagged "pr_8"	; at or above the cap: nothing
		else tagged "prq_19" {tags remove "prq_19"}{tags add "prq_5"}("robz_pool_up_rear_c8")
		else tagged "prq_18" {tags remove "prq_18"}{tags add "prq_4"}("robz_pool_up_rear_c8")
		else tagged "prq_17" {tags remove "prq_17"}{tags add "prq_3"}("robz_pool_up_rear_c8")
		else tagged "prq_16" {tags remove "prq_16"}{tags add "prq_2"}("robz_pool_up_rear_c8")
		else tagged "prq_15" {tags remove "prq_15"}{tags add "prq_1"}("robz_pool_up_rear_c8")
		else tagged "prq_14" {tags remove "prq_14"}("robz_pool_up_rear_c8")
		else tagged "prq_13" {tags remove "prq_13"}{tags add "prq_19"}
		else tagged "prq_12" {tags remove "prq_12"}{tags add "prq_18"}
		else tagged "prq_11" {tags remove "prq_11"}{tags add "prq_17"}
		else tagged "prq_10" {tags remove "prq_10"}{tags add "prq_16"}
		else tagged "prq_9" {tags remove "prq_9"}{tags add "prq_15"}
		else tagged "prq_8" {tags remove "prq_8"}{tags add "prq_14"}
		else tagged "prq_7" {tags remove "prq_7"}{tags add "prq_13"}
		else tagged "prq_6" {tags remove "prq_6"}{tags add "prq_12"}
		else tagged "prq_5" {tags remove "prq_5"}{tags add "prq_11"}
		else tagged "prq_4" {tags remove "prq_4"}{tags add "prq_10"}
		else tagged "prq_3" {tags remove "prq_3"}{tags add "prq_9"}
		else tagged "prq_2" {tags remove "prq_2"}{tags add "prq_8"}
		else tagged "prq_1" {tags remove "prq_1"}{tags add "prq_7"}
		else {tags add "prq_6"}
	}
)
; robz_pool_q10_rear (2026-12-10 owner: "6 option a"): band l1 adds 10 twentieths of a step to the rear pool (prq_1 .. prq_19),
;   a full step carries into robz_pool_up_rear_c9; nothing at or above step 9.
(define "robz_pool_q10_rear"
	{if tagged "pr_10"	; at or above the cap: nothing
		else tagged "pr_9"	; at or above the cap: nothing
		else tagged "prq_19" {tags remove "prq_19"}{tags add "prq_9"}("robz_pool_up_rear_c9")
		else tagged "prq_18" {tags remove "prq_18"}{tags add "prq_8"}("robz_pool_up_rear_c9")
		else tagged "prq_17" {tags remove "prq_17"}{tags add "prq_7"}("robz_pool_up_rear_c9")
		else tagged "prq_16" {tags remove "prq_16"}{tags add "prq_6"}("robz_pool_up_rear_c9")
		else tagged "prq_15" {tags remove "prq_15"}{tags add "prq_5"}("robz_pool_up_rear_c9")
		else tagged "prq_14" {tags remove "prq_14"}{tags add "prq_4"}("robz_pool_up_rear_c9")
		else tagged "prq_13" {tags remove "prq_13"}{tags add "prq_3"}("robz_pool_up_rear_c9")
		else tagged "prq_12" {tags remove "prq_12"}{tags add "prq_2"}("robz_pool_up_rear_c9")
		else tagged "prq_11" {tags remove "prq_11"}{tags add "prq_1"}("robz_pool_up_rear_c9")
		else tagged "prq_10" {tags remove "prq_10"}("robz_pool_up_rear_c9")
		else tagged "prq_9" {tags remove "prq_9"}{tags add "prq_19"}
		else tagged "prq_8" {tags remove "prq_8"}{tags add "prq_18"}
		else tagged "prq_7" {tags remove "prq_7"}{tags add "prq_17"}
		else tagged "prq_6" {tags remove "prq_6"}{tags add "prq_16"}
		else tagged "prq_5" {tags remove "prq_5"}{tags add "prq_15"}
		else tagged "prq_4" {tags remove "prq_4"}{tags add "prq_14"}
		else tagged "prq_3" {tags remove "prq_3"}{tags add "prq_13"}
		else tagged "prq_2" {tags remove "prq_2"}{tags add "prq_12"}
		else tagged "prq_1" {tags remove "prq_1"}{tags add "prq_11"}
		else {tags add "prq_10"}
	}
)
; robz_pool_q1_side (2026-12-10 owner: "6 option a"): band f1 adds 1 twentieths of a step to the side pool (psq_1 .. psq_19),
;   a full step carries into robz_pool_up_side_c8; nothing at or above step 8.
(define "robz_pool_q1_side"
	{if tagged "ps_10"	; at or above the cap: nothing
		else tagged "ps_9"	; at or above the cap: nothing
		else tagged "ps_8"	; at or above the cap: nothing
		else tagged "psq_19" {tags remove "psq_19"}("robz_pool_up_side_c8")
		else tagged "psq_18" {tags remove "psq_18"}{tags add "psq_19"}
		else tagged "psq_17" {tags remove "psq_17"}{tags add "psq_18"}
		else tagged "psq_16" {tags remove "psq_16"}{tags add "psq_17"}
		else tagged "psq_15" {tags remove "psq_15"}{tags add "psq_16"}
		else tagged "psq_14" {tags remove "psq_14"}{tags add "psq_15"}
		else tagged "psq_13" {tags remove "psq_13"}{tags add "psq_14"}
		else tagged "psq_12" {tags remove "psq_12"}{tags add "psq_13"}
		else tagged "psq_11" {tags remove "psq_11"}{tags add "psq_12"}
		else tagged "psq_10" {tags remove "psq_10"}{tags add "psq_11"}
		else tagged "psq_9" {tags remove "psq_9"}{tags add "psq_10"}
		else tagged "psq_8" {tags remove "psq_8"}{tags add "psq_9"}
		else tagged "psq_7" {tags remove "psq_7"}{tags add "psq_8"}
		else tagged "psq_6" {tags remove "psq_6"}{tags add "psq_7"}
		else tagged "psq_5" {tags remove "psq_5"}{tags add "psq_6"}
		else tagged "psq_4" {tags remove "psq_4"}{tags add "psq_5"}
		else tagged "psq_3" {tags remove "psq_3"}{tags add "psq_4"}
		else tagged "psq_2" {tags remove "psq_2"}{tags add "psq_3"}
		else tagged "psq_1" {tags remove "psq_1"}{tags add "psq_2"}
		else {tags add "psq_1"}
	}
)
; robz_pool_q3_side (2026-12-10 owner: "6 option a"): band f2 adds 3 twentieths of a step to the side pool (psq_1 .. psq_19),
;   a full step carries into robz_pool_up_side_c8; nothing at or above step 8.
(define "robz_pool_q3_side"
	{if tagged "ps_10"	; at or above the cap: nothing
		else tagged "ps_9"	; at or above the cap: nothing
		else tagged "ps_8"	; at or above the cap: nothing
		else tagged "psq_19" {tags remove "psq_19"}{tags add "psq_2"}("robz_pool_up_side_c8")
		else tagged "psq_18" {tags remove "psq_18"}{tags add "psq_1"}("robz_pool_up_side_c8")
		else tagged "psq_17" {tags remove "psq_17"}("robz_pool_up_side_c8")
		else tagged "psq_16" {tags remove "psq_16"}{tags add "psq_19"}
		else tagged "psq_15" {tags remove "psq_15"}{tags add "psq_18"}
		else tagged "psq_14" {tags remove "psq_14"}{tags add "psq_17"}
		else tagged "psq_13" {tags remove "psq_13"}{tags add "psq_16"}
		else tagged "psq_12" {tags remove "psq_12"}{tags add "psq_15"}
		else tagged "psq_11" {tags remove "psq_11"}{tags add "psq_14"}
		else tagged "psq_10" {tags remove "psq_10"}{tags add "psq_13"}
		else tagged "psq_9" {tags remove "psq_9"}{tags add "psq_12"}
		else tagged "psq_8" {tags remove "psq_8"}{tags add "psq_11"}
		else tagged "psq_7" {tags remove "psq_7"}{tags add "psq_10"}
		else tagged "psq_6" {tags remove "psq_6"}{tags add "psq_9"}
		else tagged "psq_5" {tags remove "psq_5"}{tags add "psq_8"}
		else tagged "psq_4" {tags remove "psq_4"}{tags add "psq_7"}
		else tagged "psq_3" {tags remove "psq_3"}{tags add "psq_6"}
		else tagged "psq_2" {tags remove "psq_2"}{tags add "psq_5"}
		else tagged "psq_1" {tags remove "psq_1"}{tags add "psq_4"}
		else {tags add "psq_3"}
	}
)
; robz_pool_q6_side (2026-12-10 owner: "6 option a"): band f3 adds 6 twentieths of a step to the side pool (psq_1 .. psq_19),
;   a full step carries into robz_pool_up_side_c8; nothing at or above step 8.
(define "robz_pool_q6_side"
	{if tagged "ps_10"	; at or above the cap: nothing
		else tagged "ps_9"	; at or above the cap: nothing
		else tagged "ps_8"	; at or above the cap: nothing
		else tagged "psq_19" {tags remove "psq_19"}{tags add "psq_5"}("robz_pool_up_side_c8")
		else tagged "psq_18" {tags remove "psq_18"}{tags add "psq_4"}("robz_pool_up_side_c8")
		else tagged "psq_17" {tags remove "psq_17"}{tags add "psq_3"}("robz_pool_up_side_c8")
		else tagged "psq_16" {tags remove "psq_16"}{tags add "psq_2"}("robz_pool_up_side_c8")
		else tagged "psq_15" {tags remove "psq_15"}{tags add "psq_1"}("robz_pool_up_side_c8")
		else tagged "psq_14" {tags remove "psq_14"}("robz_pool_up_side_c8")
		else tagged "psq_13" {tags remove "psq_13"}{tags add "psq_19"}
		else tagged "psq_12" {tags remove "psq_12"}{tags add "psq_18"}
		else tagged "psq_11" {tags remove "psq_11"}{tags add "psq_17"}
		else tagged "psq_10" {tags remove "psq_10"}{tags add "psq_16"}
		else tagged "psq_9" {tags remove "psq_9"}{tags add "psq_15"}
		else tagged "psq_8" {tags remove "psq_8"}{tags add "psq_14"}
		else tagged "psq_7" {tags remove "psq_7"}{tags add "psq_13"}
		else tagged "psq_6" {tags remove "psq_6"}{tags add "psq_12"}
		else tagged "psq_5" {tags remove "psq_5"}{tags add "psq_11"}
		else tagged "psq_4" {tags remove "psq_4"}{tags add "psq_10"}
		else tagged "psq_3" {tags remove "psq_3"}{tags add "psq_9"}
		else tagged "psq_2" {tags remove "psq_2"}{tags add "psq_8"}
		else tagged "psq_1" {tags remove "psq_1"}{tags add "psq_7"}
		else {tags add "psq_6"}
	}
)
; robz_pool_q10_side (2026-12-10 owner: "6 option a"): band l1 adds 10 twentieths of a step to the side pool (psq_1 .. psq_19),
;   a full step carries into robz_pool_up_side_c9; nothing at or above step 9.
(define "robz_pool_q10_side"
	{if tagged "ps_10"	; at or above the cap: nothing
		else tagged "ps_9"	; at or above the cap: nothing
		else tagged "psq_19" {tags remove "psq_19"}{tags add "psq_9"}("robz_pool_up_side_c9")
		else tagged "psq_18" {tags remove "psq_18"}{tags add "psq_8"}("robz_pool_up_side_c9")
		else tagged "psq_17" {tags remove "psq_17"}{tags add "psq_7"}("robz_pool_up_side_c9")
		else tagged "psq_16" {tags remove "psq_16"}{tags add "psq_6"}("robz_pool_up_side_c9")
		else tagged "psq_15" {tags remove "psq_15"}{tags add "psq_5"}("robz_pool_up_side_c9")
		else tagged "psq_14" {tags remove "psq_14"}{tags add "psq_4"}("robz_pool_up_side_c9")
		else tagged "psq_13" {tags remove "psq_13"}{tags add "psq_3"}("robz_pool_up_side_c9")
		else tagged "psq_12" {tags remove "psq_12"}{tags add "psq_2"}("robz_pool_up_side_c9")
		else tagged "psq_11" {tags remove "psq_11"}{tags add "psq_1"}("robz_pool_up_side_c9")
		else tagged "psq_10" {tags remove "psq_10"}("robz_pool_up_side_c9")
		else tagged "psq_9" {tags remove "psq_9"}{tags add "psq_19"}
		else tagged "psq_8" {tags remove "psq_8"}{tags add "psq_18"}
		else tagged "psq_7" {tags remove "psq_7"}{tags add "psq_17"}
		else tagged "psq_6" {tags remove "psq_6"}{tags add "psq_16"}
		else tagged "psq_5" {tags remove "psq_5"}{tags add "psq_15"}
		else tagged "psq_4" {tags remove "psq_4"}{tags add "psq_14"}
		else tagged "psq_3" {tags remove "psq_3"}{tags add "psq_13"}
		else tagged "psq_2" {tags remove "psq_2"}{tags add "psq_12"}
		else tagged "psq_1" {tags remove "psq_1"}{tags add "psq_11"}
		else {tags add "psq_10"}
	}
)

; robz_pool_up_side_c8: one step up the side pool, not past step 8 (2026-12-10 owner: "Step 2 just add handling for else side into a generic 3rd wear pool", the third pool)
(define "robz_pool_up_side_c8"
	{if tagged "ps_10"	; at or above the ceiling: no step
		else tagged "ps_9"	; at or above the ceiling: no step
		else tagged "ps_8"	; at or above the ceiling: no step
		else tagged "ps_7" {tags remove "ps_7"}{tags add "ps_8"}
		else tagged "ps_6" {tags remove "ps_6"}{tags add "ps_7"}
		else tagged "ps_5" {tags remove "ps_5"}{tags add "ps_6"}
		else tagged "ps_4" {tags remove "ps_4"}{tags add "ps_5"}
		else tagged "ps_3" {tags remove "ps_3"}{tags add "ps_4"}
		else tagged "ps_2" {tags remove "ps_2"}{tags add "ps_3"}
		else tagged "ps_1" {tags remove "ps_1"}{tags add "ps_2"}
		else {tags add "ps_1"}
	}
)
; robz_pool_up_side_c9: one step up the side pool, not past step 9 (2026-12-10 owner: "Step 2 just add handling for else side into a generic 3rd wear pool", the third pool)
(define "robz_pool_up_side_c9"
	{if tagged "ps_10"	; at or above the ceiling: no step
		else tagged "ps_9"	; at or above the ceiling: no step
		else tagged "ps_8" {tags remove "ps_8"}{tags add "ps_9"}
		else tagged "ps_7" {tags remove "ps_7"}{tags add "ps_8"}
		else tagged "ps_6" {tags remove "ps_6"}{tags add "ps_7"}
		else tagged "ps_5" {tags remove "ps_5"}{tags add "ps_6"}
		else tagged "ps_4" {tags remove "ps_4"}{tags add "ps_5"}
		else tagged "ps_3" {tags remove "ps_3"}{tags add "ps_4"}
		else tagged "ps_2" {tags remove "ps_2"}{tags add "ps_3"}
		else tagged "ps_1" {tags remove "ps_1"}{tags add "ps_2"}
		else {tags add "ps_1"}
	}
)
; robz_pool_up_side_c10: one step up the side pool, not past step 10; step 10 = knocked out (2026-12-10 owner: "Step 2 just add handling for else side into a generic 3rd wear pool", the third pool)
(define "robz_pool_up_side_c10"
	{if tagged "ps_10"	; at or above the ceiling: no step
		else tagged "ps_9" ("robz_pool_last_side")
		else tagged "ps_8" {tags remove "ps_8"}{tags add "ps_9"}
		else tagged "ps_7" {tags remove "ps_7"}{tags add "ps_8"}
		else tagged "ps_6" {tags remove "ps_6"}{tags add "ps_7"}
		else tagged "ps_5" {tags remove "ps_5"}{tags add "ps_6"}
		else tagged "ps_4" {tags remove "ps_4"}{tags add "ps_5"}
		else tagged "ps_3" {tags remove "ps_3"}{tags add "ps_4"}
		else tagged "ps_2" {tags remove "ps_2"}{tags add "ps_3"}
		else tagged "ps_1" {tags remove "ps_1"}{tags add "ps_2"}
		else {tags add "ps_1"}
	}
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
; 2026-12-10 owner: "Step 2 just add handling for else side into a generic 3rd wear pool" (step 2 a): a first volume that is a skirt, spaced plate or fitting
;   (for example Pz IV H detail7 on the front) counts as the hull (sg_p_body) and wears the pool of the hit face. Named
;   side fittings also set sg_sv: a blast on them wears the side pool. Tracks, wheels, gun and inner volumes stay without
;   pool, silent. Was: the chain ended at component "engine", every other volume fed no pool.
; ALERT robz_pool_volume_unknown (2026-12-10): the first volume reached has no plate and is in no list here: no wear for
;   that hit. Costs nothing on the normal path (free final else).
(define "robz_pool_part"
	{tags remove "sg_p_body sg_p_turret sg_p_engine sg_p_any sg_sv"}	; 2026-12-10: sg_sv added. Was: without sg_sv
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
		; 2026-12-10 owner: "Step 2 just add handling for else side into a generic 3rd wear pool": the rows below are new. Was: no row (no pool, silent)
		else volume "track"	; tracks: no pool, the track has its own plate and break
		else volume "trackleft"
		else volume "trackright"
		else volume "tracklright"
		else component "wheel"	; wheels: no pool
		else volume "gun"	; gun and inner volumes: no pool
		else volume "gun_breech"
		else volume "inbody"
		else volume "inbody1"
		else volume "inbody2"
		else volume "inturret"
		else volume "incasemate"
		else volume "crew"
		else volume "explosive"
		else volume "internal_components"
		else component "gun"
		else volume "shieldl1" {tags add "sg_p_body sg_p_any sg_sv"}	; named side fittings: hull, side pool for a blast
		else volume "shieldl2" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldl3" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldl4" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldl5" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldl6" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldl7" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldl8" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldl9" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldl10" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldr1" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldr2" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldr3" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldr4" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldr5" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldr6" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldr7" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldr8" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldr9" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shieldr10" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shield_left" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "shield_right" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "zipl1" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "zipl2" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "zipl3" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "zipr1" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "zipr2" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "zipr3" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "strutl1" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "strutl2" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "strutr1" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "strutr2" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "filterl" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "filterr" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "wingl1" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "wingr1" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "wingleft1" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "wingleft2" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "wingright" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "wingright1" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "wingright2" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume "wingrleft" {tags add "sg_p_body sg_p_any sg_sv"}
		else volume_armored {tags add "sg_p_body sg_p_any"}	; any other plate (detail7, shield, box, cover ...): hull, by the hit face
		else {con "ROBZ-ALERT robz_pool_volume_unknown: the first volume reached has no plate and no pool rule, no wear, in safety_pool.inc robz_pool_part"}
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
	; 2026-12-10 owner: "Do all steps and test at end" (step 4, floor rule): a shell, rocket or bomb hitting this vehicle marks sg_bh for 0.2 s;
	;   its own burst keeps the old hull rule in general_scripts_defines.inc {on break_armor}. Shells carry no bullet tag
	;   (simulator: ammo shell fg ...). One stuff test and one timer per hit [T timing]. Was: none
	{if not stuff "bullet" {tags add "sg_bh"}{delay 0.2 {tags remove "sg_bh"}}}
	{if stuff "fg"	; HE first: AP rounds carry the same size tags
		("robz_pool_part")
		{if tagged "sg_p_any"
			("robz_pool_rung_front")
			("robz_pool_rung_rear")
			{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1 sg_h_front sg_h_rear sg_h_side"}	; 2026-12-10: sg_h_side added
			{if hit_side front {tags add "sg_h_front"}
				else hit_side back {tags add "sg_h_rear"}
				; 2026-12-10 owner: "Step 2 just add handling for else side into a generic 3rd wear pool": left, right, top and bottom wear the third pool (turret
				;   and mantlet too). Was: {tags add "sg_h_rear"} on each (O1: sides, roof and floor wore the rear pool)
				else hit_side left {tags add "sg_h_side"}
				else hit_side right {tags add "sg_h_side"}
				else hit_side top {tags add "sg_h_side"}
				else hit_side bottom {tags add "sg_h_side"}
				else {con "ROBZ-ALERT robz_pool_half_unknown: a direct HE hit has no side, no wear, in safety_pool.inc robz_pool_direct"}
			}
			{if tagged "sg_h_front" ("sg_hit_front")("robz_pool_mark_hd")("robz_pool_apply_front")
				else tagged "sg_h_rear" ("sg_hit_rear")("robz_pool_mark_hd")("robz_pool_apply_rear")
				else tagged "sg_h_side" ("sg_hit_rear")("robz_pool_mark_hd")("robz_pool_apply_side")	; 2026-12-10 owner: "Step 2 just add handling for else side into a generic 3rd wear pool": measured on the rear rung (no side rung). Was: no row
			}
			{tags remove "sg_h_front sg_h_rear sg_h_side"}
			; owner 31.2 "no": this shell counts once on this part; its own burst is skipped on it for 0.1 s [T timing]
			{if tagged "sg_p_body" {tags add "sg_dh_body"}
				else tagged "sg_p_turret" {tags add "sg_dh_turret"}
				else tagged "sg_p_engine" {tags add "sg_dh_engine"}
			}
			{tags add "sg_dh"}
			{delay 0.1 {tags remove "sg_dh sg_dh_body sg_dh_turret sg_dh_engine"}}
		}
		{tags remove "sg_p_body sg_p_turret sg_p_engine sg_p_any sg_sv"}	; 2026-12-10: sg_sv added
	}
)

; ---- feed 2: blast (side by position, energy at the volume) ----
; Replaces blast_safety.inc and the old blast counter (W1, O3: the old counter goes off as this pool arrives).
{on blast_hit
	; 2026-12-10 owner: "Do all steps and test at end" (step 4, floor rule): layer marks, cleared at each layer. Was: none
	{tags remove "sg_lw sg_ls"}
	("robz_pool_part")
	; 2026-12-10 owner: "Step 2 just add handling for else side into a generic 3rd wear pool": a layer whose first volume is a named side fitting is a side
	;   blast (sg_ls, read by the floor rule). Was: none
	{if tagged "sg_sv" {tags add "sg_ls"}}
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
			; 2026-12-10 owner: "Step 2 just add handling for else side into a generic 3rd wear pool": a side fitting first wears the side pool on the rear rung (a
			;   blast side is front or back by position only, INT-07). Was: front or back only, the fitting fed no pool
			{if tagged "sg_sv" ("sg_blast_rear")("robz_pool_apply_side")
				else hit_side front ("sg_blast_front")("robz_pool_apply_front")
				else hit_side back ("sg_blast_rear")("robz_pool_apply_rear")
				else {con "ROBZ-ALERT robz_pool_half_unknown: a blast has no position, no wear, in safety_pool.inc blast_hit"}
			}
		}
		{tags remove "sg_own sg_go"}
	}
	{tags remove "sg_p_body sg_p_turret sg_p_engine sg_p_any sg_sv"}	; 2026-12-10: sg_sv added
}

; ---- floor rule (2026-12-10 owner: "Do all steps and test at end", blast fix plan step 4 option A) ----
; robz_pool_floor_test: called in {on break_armor} and {on break_armor_again} of general_scripts_defines.inc for a blast
;   that defeats a body plate. Sets sg_gb when the plate is taken as the floor (or another hull plate) under a ground
;   burst; then the hull is not counted broken. The old rule (crew 0.5 per seat, mp_destroy) stays for: a shell or rocket
;   that hit this vehicle (sg_bh, its own burst); a mine (stuff "mine", the file-name tag of antitank.mine and
;   s_mine.antipersonnel.mine; robz_tear.inc uses the same test); thrown and placed charges (stuff "grenade", "dynamite",
;   "dynamite_ladung", "lunge_mine"); a vehicle on fire (burned: cook-off); a unit with no pool class. The 10 mm floor
;   stays. The script cannot tell the floor from the rear or side plate: a blast has only a front or back side
;   (INT-07), so any body plate defeated by such a burst takes this rule [I]. Was: none.
(define "robz_pool_floor_test"
	{tags remove "sg_gb"}
	{if tagged "sg_bh"	; own burst of a direct hit: old rule
		else stuff "mine"	; mine under the hull: old rule, lethal, path not touched [I stuff tag, T]
		else stuff "lunge_mine"
		else stuff "grenade"
		else stuff "dynamite"
		else stuff "dynamite_ladung"
		else burned	; cook-off or fire: old rule
		else tagged "armored_car" {tags add "sg_gb"}
		else "heavy_tank" {tags add "sg_gb"}
		else "medium_tank" {tags add "sg_gb"}
		else "light_tank" {tags add "sg_gb"}
	}
)
; robz_pool_floor: the floor rule. Wear on the nearer pool (band h, two steps) unless the blast_hit of this layer already
;   wore a pool (sg_lw): the side pool when the layer first met a side fitting (sg_ls), else front or rear by position
;   (a burst behind = rear pool). Then one crew roll per seat, 0.25, once per burst (sg_gc, 0.5 s) [I, my pick].
; ALERT robz_floor_no_side (2026-12-10): the floor rule found no side fitting and no front or back position: no wear.
;   Costs nothing on the normal path (free final else).
(define "robz_pool_floor"
	("robz_pool_part")
	{if tagged "sg_lw"	; this layer already wore a pool at blast_hit
		else tagged "sg_ls" {tags add "sg_b_h"}("robz_pool_apply_side")
		else hit_side front {tags add "sg_b_h"}("robz_pool_apply_front")
		else hit_side back {tags add "sg_b_h"}("robz_pool_apply_rear")
		else {con "ROBZ-ALERT robz_floor_no_side: a ground burst through a body plate has no side, no wear, in safety_pool.inc robz_pool_floor"}
	}
	{tags remove "sg_p_body sg_p_turret sg_p_engine sg_p_any sg_sv"}
	{if not tagged "sg_gc"
		{tags add "sg_gc"}
		{delay 0.5 {tags remove "sg_gc"}}
		{if rand 0.25 {kill_crew "gunner"}}
		{if rand 0.25 {kill_crew "charger"}}
		{if rand 0.25 {kill_crew "commander"}}
		{if rand 0.25 {kill_crew "driver"}}
		{if rand 0.25 {kill_crew "gunner2"}}
	}
)
; robz_pool_floor_hold: no hull break. The engine breaks the body part right after {on break_armor}; body_break is held
;   for 0.2 s so stat_break of vehicle.inc gives no kill credit and mp_destroy is not counted, and {on break} of
;   general_scripts_defines.inc mends the part at once (sg_gbt -> repair, sg_gbk). Only while the part works now.
; ALERT robz_floor_break_missing (2026-12-10): the hold was set but no body break came within 0.2 s: the hold is undone.
;   One timer per floor event.
(define "robz_pool_floor_hold"
	{if work "body"
		{if not tagged "body_break"
			{tags add "body_break sg_gbt"}
			{delay 0.2
				{tags remove "body_break sg_gbt"}
				{if tagged "sg_gbk" {tags remove "sg_gbk"}
					else {con "ROBZ-ALERT robz_floor_break_missing: the floor rule held the hull part but no hull break came, hold undone, in safety_pool.inc robz_pool_floor_hold"}
				}
			}
		}
	}
)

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

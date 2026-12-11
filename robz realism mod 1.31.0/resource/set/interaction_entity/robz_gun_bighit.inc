; =====================================================================================================================
; robz_gun_bighit.inc - gun big hit rule: when a hit on a gun may destroy it for good (defines only)
; =====================================================================================================================
; 2026-12-05 owner: "Guns hit directly by comparably very large blasts or AP shells should create a tag that can cause
;   a chance for the gun to be destroyed permanetly" (job gunrocket, part 1). New file, was: none.
; Included by entity.set after robz_gun_wear.inc and before tank.inc and cannon.inc, which call these defines.
; The blocks that give each unit its gun class and read the direct hits are in robz_gun_bighit_hits.inc (after
; robz_karl.inc). Notes: notes/robz-gun-permanent-loss.md. Every figure [E]; nothing here has run in the game [T].
;
; ---- rule ----------------------------------------------------------------------------------------------------------
;   A round that hits the gun (tank barrel volume "gun", mantlet "mantlet" or "mantlet1", towed gun volume "gun") and
;   is 2 or more size classes above the struck gun gives the unit the tag robz_gun_bighit. The tag stays.
;   Untagged gun: a gun hit only breaks the gun (repairable).
;   Tagged gun: that hit and every later gun hit first roll the permanent loss chance below, then the break.
;
; ---- hitting round class R (stuff words of the round, tested from the top, first match) --------------------------
;   R  words                                                                       calibre in the mod ammo
;   6  shell_maximum size_maximum                                                   149 mm and up, big rockets
;   5  shell_verybig heat_big size_big                                              114-128 mm, big HEAT
;   4  shell_big shell_big_apcr shell_big_no_filler heat_medium size_medium         85-105 mm
;      cumulative_big
;   3  shell_medium shell_medium_apcr shell_medium_no_filler heat_small size_small  75-77 mm AP, 75-94 mm HE
;      cumulative
;   2  shell_small shell_small_apcr shell_small_no_filler cumulative_small          50-57 mm
;   1  shell_minimum size_minimum cumulative_tiny                                   20-47 mm guns
;   0  anything else (bullet ptr 20mm: rifle, MG, AT rifle, 20 mm)                  never a big hit
;
; ---- struck gun class S (unit tag, set at spawn by robz_gun_bighit_hits.inc) ---------------------------------------
;   S  tag      units (props)                                                      typical gun
;   0  rgs_s0   towed robz_gun_g0 (MG mounts, mortars, light launchers)            MG, mortar tube
;   1  rgs_s1   armored_car, light tank, towed robz_gun_g1                         20-47 mm
;   3  rgs_s3   medium tank, towed robz_gun_g2 and robz_gun_fixed                  75-76 mm
;   4  rgs_s4   heavy tank, towed robz_gun_g3                                      88-122 mm
;   5  rgs_s5   towed robz_gun_g4                                                  150 mm and up
;   A unit with two class tags reads the larger one.
;
; ---- size line: big hit (TAG) when R >= S + 2 ----------------------------------------------------------------------
;   round R \ struck S   0       1       3       4       5
;   0                    break   break   break   break   break
;   1                    break   break   break   break   break
;   2                    TAG     break   break   break   break
;   3                    TAG     TAG     break   break   break
;   4                    TAG     TAG     break   break   break
;   5                    TAG     TAG     TAG     break   break
;   6                    TAG     TAG     TAG     TAG     break
;   75 mm AP (R3) into a 37 mm light tank gun (S1): TAG. 20 mm (R0) into an 88 mm heavy tank gun (S4): break only.
;
; ---- permanent loss chance of a tagged gun (the old figures, now only with the tag) -------------------------------
;   where          shell went through (pierce row known)                 direct hit, no pierce (shell burst on the gun)
;   tank barrel    pierce_gun_main x 0.2 (old)                           0.2
;   tank mantlet   pierce_mantlet__gun_destroy x 0.1 (old)               0.1
;   towed barrel   pierce_turret__gun_brake x 0.5 (old; AP row 0.3 = 0.15) 0.15
;   The no-pierce roll runs only for the big round itself, so a rifle bullet on a tagged barrel never rolls it.
;
; ---- runtime tags --------------------------------------------------------------------------------------------------
;   robz_gun_bighit   unit: the gun took a big hit (stays)
;   rgb_big           one test: this round is big for this gun
;   rgb_d             one hit: the permanent loss roll came up (read by the pierce branch right after)
;   rgb_pend_b / _m / _t  a big direct hit on barrel / mantlet / towed barrel waits one tick for a pierce
;
; ---- alerts --------------------------------------------------------------------------------------------------------
; ALERT robz_rgb_no_class: a gun was hit but the unit carries no rgs_ class tag (its spawn block did not run, or its
;   props match no class block); no big-hit test, the gun only breaks.
; ALERT robz_rgb_pend_stuck: a big direct hit found an old pending mark from an earlier hit (the one-tick roll did
;   not run); the old mark is dropped and this hit rolls.
; =====================================================================================================================

; ---- round class ladders: %t is the tag added when the round is in the class or above ----
(define "robz_rgb_ge6"
	{if stuff "shell_maximum" {tags add "%t"}
		else stuff "size_maximum" {tags add "%t"}
	}
)
(define "robz_rgb_ge5"
	{if stuff "shell_maximum" {tags add "%t"}
		else stuff "size_maximum" {tags add "%t"}
		else stuff "shell_verybig" {tags add "%t"}
		else stuff "heat_big" {tags add "%t"}
		else stuff "size_big" {tags add "%t"}
	}
)
(define "robz_rgb_ge3"
	{if stuff "shell_maximum" {tags add "%t"}
		else stuff "size_maximum" {tags add "%t"}
		else stuff "shell_verybig" {tags add "%t"}
		else stuff "heat_big" {tags add "%t"}
		else stuff "size_big" {tags add "%t"}
		else stuff "shell_big" {tags add "%t"}
		else stuff "shell_big_apcr" {tags add "%t"}
		else stuff "shell_big_no_filler" {tags add "%t"}
		else stuff "heat_medium" {tags add "%t"}
		else stuff "size_medium" {tags add "%t"}
		else stuff "cumulative_big" {tags add "%t"}
		else stuff "shell_medium" {tags add "%t"}
		else stuff "shell_medium_apcr" {tags add "%t"}
		else stuff "shell_medium_no_filler" {tags add "%t"}
		else stuff "heat_small" {tags add "%t"}
		else stuff "size_small" {tags add "%t"}
		else stuff "cumulative" {tags add "%t"}
	}
)
(define "robz_rgb_ge2"
	("robz_rgb_ge3" t(%t))
	{if stuff "shell_small" {tags add "%t"}
		else stuff "shell_small_apcr" {tags add "%t"}
		else stuff "shell_small_no_filler" {tags add "%t"}
		else stuff "cumulative_small" {tags add "%t"}
	}
)

; ---- robz_rgb_size: is the round of this hit big for this gun? sets rgb_big, and robz_gun_bighit when it is ----
(define "robz_rgb_size"
	{tags remove "rgb_big"}
	{if tagged "rgs_s5"
		else tagged "rgs_s4" ("robz_rgb_ge6" t(rgb_big))
		else tagged "rgs_s3" ("robz_rgb_ge5" t(rgb_big))
		else tagged "rgs_s1" ("robz_rgb_ge3" t(rgb_big))
		else tagged "rgs_s0" ("robz_rgb_ge2" t(rgb_big))
		else
		{con "ROBZ-ALERT robz_rgb_no_class: a gun was hit but the unit has no rgs_ class tag, no big-hit test, in robz_gun_bighit.inc robz_rgb_size"}
	}
	{if tagged "rgb_big" {tags add "robz_gun_bighit"}}
)

; ---- direct hit marks (called from bullet_hit in robz_gun_bighit_hits.inc) ----
; robz_rgb_mark: a big round hit the gun: mark it for the one-tick roll (%k = b barrel, m mantlet, t towed)
(define "robz_rgb_mark"
	{if tagged "rgb_pend_%k"
		{con "ROBZ-ALERT robz_rgb_pend_stuck: an old big-hit mark rgb_pend_%k was still set, dropped, in robz_gun_bighit.inc robz_rgb_mark"}
	}
	{tags add "rgb_pend_%k"}
)
; robz_rgb_late: one tick after a big direct hit; a pierce in the same tick took the mark (it rolled there)
(define "robz_rgb_late"
	{if tagged "rgb_pend_b"
		{tags remove "rgb_pend_b"}
		{if rand 0.2
			; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" the late barrel roll also takes a broken gun.
			;   Was: {if work "gun"}.
			{if not destroyed "gun" 1
				{components "gun" destroy}
				{damage_report "gun" "component/gun_destroyed"}
			}
		}
	}
	{if tagged "rgb_pend_m"
		{tags remove "rgb_pend_m"}
		{if rand 0.1
			{if not "gun_destroyed"
				{set "gun_destroyed" 1}
				{components "gun" destroy}
				{damage_report "gun" "component/gun_destroyed"}
			}
		}
	}
	{if tagged "rgb_pend_t"
		{tags remove "rgb_pend_t"}
		{if rand 0.15
			{components "gun" destroy}
		}
	}
)

; ---- pierce rolls (called in the old destroy branches: tank/general_scripts_defines.inc gun_hit, tank.inc mantlet,
;      cannon.inc gun); %p is the row value the old branch used; rgb_d set = destroy, else the old break branch ----
(define "robz_rgb_pre_barrel"
	{tags remove "rgb_d rgb_pend_b rgb_pend_m"}
	{if tagged "robz_gun_bighit" {if rand (* %p 0.2) {tags add "rgb_d"}}}
)
(define "robz_rgb_pre_mantlet"
	{tags remove "rgb_d rgb_pend_b rgb_pend_m"}
	{if tagged "robz_gun_bighit" {if rand (* %p 0.1) {tags add "rgb_d"}}}
)
(define "robz_rgb_pre_towed"
	{tags remove "rgb_d rgb_pend_t"}
	{if tagged "robz_gun_bighit" {if rand (* %p 0.5) {tags add "rgb_d"}}}
)

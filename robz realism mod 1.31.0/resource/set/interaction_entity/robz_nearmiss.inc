; =====================================================================================================================
; robz_nearmiss.inc - near misses of super large HE (203+ class) and the 150 class: extensive damage, never a wreck
; =====================================================================================================================
; 2026-12-10 owner: "Near misses of super large (203+) should cause extensive damage to vehicles of all types, but not
;   cause them to explode or get wrecked immeidatly. Be realistic"
; 2026-12-10 owner: "Double the chart numbers for the remote HE kills" (the distance table below is the chart x 2).
; 2026-12-10 owner: "Every component should have its own wear pool" and "The plan factors in combined wear from
;   multiple different blast sizes yes?" (yes: the 203 and the 150 class add into the same pools).
; Plan: notes/robz-heavy-he-mines-shrapnel-plan.md point 2. Build note: notes/robz-heavy-he-build-H.md (worker H).
; New file, was: none. Holds the defines of the near-miss rule (burst mark, bands, window end) and the LOW block
;   {"vehicle"} (direct-hit mark). entity.set: (include "robz_nearmiss.inc") right after (include "vehicle.inc"):
;   defines before every caller. The gate, the rolls and the wreck guards are in robz_nearmiss_cap.inc (after
;   cannon.inc, above every vehicle block). Every number [I]; nothing here has run in the game [T].
; 2026-12-11 owner: "The near misses do sound harsh. It should be more by chance of degredation" (round 2): the
;   sure class effects and sure pool steps are gone; each near miss rolls a chance of degradation per component
;   (table in robz_nearmiss_cap.inc). Was: the effect table and pool steps of 2026-12-10 (see the build note).
;
; ---- what the player sees ------------------------------------------------------------------------------------------
;   A 203+ or 150 shell that bursts beside a vehicle (not on it) never blows it up and never wrecks it at once.
;   Each near miss may degrade engine, tracks or wheels, turret, gun, cab, shield (worn, red, black) by chance; the
;   chance falls with distance (band) and is higher for the 203 class. Repeated near misses can knock a vehicle out
;   (quietly, no explosion): common for trucks and towed guns, uncommon for light armour, rare for tanks.
;
; ---- TUNING BLOCK [I] (bands here; chances in robz_nearmiss_cap.inc) -----------------------------------------------
;   Distances (chart x 2, scaled by charge: 203 B-4 25 kg = 1, 150 class 6 kg = 0.41):
;     class   truck   light armour K   tank M   tank K
;     c3      3.70    1.45             1.72     0.92    m
;     c2      2.30    0.90             1.07     0.57    m
;   Bands by the blast energy at the first volume (min_energy is strictly greater). A burst has up to 4 layers;
;   "two layers over 1.5" happens only inside the core (fg_maximum core 0 to 2.5 m, fg_heavy 0 to 2 m):
;     band  c3 (E0 24.1)                      c2 (E0 14)                        test
;     k1    core over 15    (0 to 0.94 m)      core over 9   (0 to 0.71 m)       nm_l2 + nm_e15 / nm_e9
;     k2    core over 11    (0.94 to 1.36 m)   core over 5   (0.71 to 1.29 m)    nm_l2 + nm_e11 / nm_e5
;     k3    rest of core    (1.36 to 2.34 m)   rest of core  (1.29 to 1.79 m)    nm_l2
;     close one layer > 1.5 (2.34 to 11.5 m)   one layer > 1.5 (1.79 to 5.7 m)   nm_l1 (nm_e10: c3 under 7.6 m)
;   Window: 1.2 s from the last layer (G rolls 0.5 s after the last part; the front crosses 7 m in 0.5 s).
;
; ---- one burst, one roll (overlap with robz_frag.inc, worker G) ----------------------------------------------------
;   A core burst (nm_l2) adds rf_t0 and rf_g0: the fragment track and fittings tables of robz_frag.inc then skip
;   that burst (their "core or direct hit: no roll" row). The close band rolls in both files, on other parts (G:
;   track, gun; here: wheels, engine, whole-vehicle K of a truck). rf_t0 / rf_g0 are removed by the roll of G, or here at
;   the window end when no G roll is pending (rf_on not set).
;
; ---- tags (entity tags) --------------------------------------------------------------------------------------------
;   rz_nm      near-miss window open: the wreck guards of robz_nearmiss_cap.inc and the caps in car.inc,
;              cannon.inc, tank/general_scripts_defines.inc hold
;   rz_nm_1    this vehicle had a near miss before (permanent): later near misses may knock out quietly
;   rz_nm_kb   a knock-out or explosion was held in this window: the full pool steps back one at the window end
;   rz_dh      direct-hit mark (0.2 s), set by bullet_hit / pierce of a shell (here and worker E); sg_bh, sg_dh of
;              safety_pool.inc and bh_hit of safety_bighe.inc (robz_bighe_direct) count too. A burst seen with one of
;              them is not a near miss (nm_dh): a direct 149+ hit never also runs the near-miss rule.
;   nm_on nm_dh nm_c1 nm_c2 nm_c3 nm_l1 nm_l2 nm_e15 nm_e11 nm_e10 nm_e9 nm_e5 nm_k1 nm_k2 nm_k3 nm_cl   scratch
;
; ---- classes of shells without a gun class tag ----------------------------------------------------------------------
;   robz_frag_class (robz_frag.inc, worker G): no gun tag = by energy: over 17.5 at the vehicle = c3, over 10.6 = c2,
;   with alert robz_he_class_by_energy. Aircraft bombs (vanilla bomb_dropper, air_bomb E 25, il2 bomb E 20) land in
;   c3 inside their core; the Goliath charge the same by its energy. Layers under 10.6 of such a burst are not seen
;   as a near miss until a layer over 10.6 arrives (order of layers [T]).
;
; ---- alerts --------------------------------------------------------------------------------------------------------
; ALERT robz_nm_wreck_blocked: a near-miss window held an explosion, a quiet wreck or a pool knock-out (named in the
;   text). The vehicle stays alive with its damage; a full pool steps back one. Costs one tag test per death call.
; ALERT robz_nm_band_gap: a classed near-miss burst ended with no band (no layer over 1.5): nothing applied. Normal
;   for far bursts; said only when a layer over 1.5 was marked but the band chain found none (should never run).
; ALERT robz_nm_family_unknown: robz_nm_apply ran on a vehicle with none of the blocks car, tank, cannon of
;   robz_nearmiss_cap.inc (no handler set nm_ok): the burst did nothing.
; ALERT robz_nm_pool_stuck: the step back found a full pool tag it could not lower.
; =====================================================================================================================

; robz_nm_dh: direct-hit mark for 0.2 s, first line of bullet_hit and pierce of the low block below. Shells only.
(define "robz_nm_dh"
	{if stuff "bullet"
		else stuff "shell"
		{tags add "rz_dh"}
		{delay 0.2 {tags remove "rz_dh"}}
	}
)

; robz_nm_mark: a layer of a classed (c3, c2) burst that is not a direct hit. Opens the window, counts the layers
;   over 1.5 and marks the highest energy.
(define "robz_nm_mark"
	{tags add "rz_nm nm_on"}
	{if min_energy 1.5 {if tagged "nm_l1" {tags add "nm_l2"} else {tags add "nm_l1"}}}
	{if min_energy 15 {tags add "nm_e15"}}
	{if min_energy 11 {tags add "nm_e11"}}
	{if min_energy 10 {tags add "nm_e10"}}
	{if min_energy 9 {tags add "nm_e9"}}
	{if min_energy 5 {tags add "nm_e5"}}
	{if tagged "nm_l2" {tags add "rf_t0 rf_g0"}}	; core: robz_frag.inc skips its track and fittings roll
)

; robz_nm_layer: the one call of the low blast_hit (once per layer).
(define "robz_nm_layer"
	{if tagged "destroyed"
		else stuff "mine"	; mines: robz_mine.inc (worker F)
		else stuff "mine_heavy"
		else stuff "mine_light"
		else stuff "bullet"
		else tagged "rz_dh" {tags add "nm_dh nm_on"}
		else tagged "sg_bh" {tags add "nm_dh nm_on"}
		else tagged "sg_dh" {tags add "nm_dh nm_on"}
		else tagged "bh_hit" {tags add "nm_dh nm_on"}	; 149+ direct hit of worker E (robz_bighe_direct, 0.05 s)
		else tagged "nm_dh"	; a later layer of the direct-hit burst: still the direct hit
		else min_energy 0.02
		("robz_frag_class" c3(nm_c3) c2(nm_c2) c1(nm_c1) w(robz_nm_layer))
		{tags remove "nm_c1"}
		{if tagged "nm_c3" ("robz_nm_mark")
			else tagged "nm_c2" ("robz_nm_mark")
		}
	}
	{if tagged "nm_on" {delay 1.2 ("robz_nm_end")}}
)

; robz_nm_band: the band of the burst (one of nm_k1 nm_k2 nm_k3 nm_cl), by the table above.
(define "robz_nm_band"
	{if tagged "nm_c3"
		{if tagged "nm_l2"
			{if tagged "nm_e15" {tags add "nm_k1"} else tagged "nm_e11" {tags add "nm_k2"} else {tags add "nm_k3"}}
			else tagged "nm_l1" {tags add "nm_cl"}
		}
		else tagged "nm_c2"
		{if tagged "nm_l2"
			{if tagged "nm_e9" {tags add "nm_k1"} else tagged "nm_e5" {tags add "nm_k2"} else {tags add "nm_k3"}}
			else tagged "nm_l1" {tags add "nm_cl"}
		}
	}
	{if tagged "nm_l1"
		{if not tagged "nm_k1" {if not tagged "nm_k2" {if not tagged "nm_k3" {if not tagged "nm_cl"
			{con "ROBZ-ALERT robz_nm_band_gap: a near-miss burst with a layer over 1.5 found no band, nothing applied, in robz_nearmiss.inc robz_nm_band"}
		}}}}
	}
)

; robz_nm_step_back: a held knock-out leaves its pool full (a full pool never steps again): one step back.
(define "robz_nm_step_back"
	{if tagged "wp_body_10" {tags remove "wp_body_10"} {tags add "wp_body_9"}}
	{if tagged "wp_turret_10" {tags remove "wp_turret_10"} {tags add "wp_turret_9"}}
	{if tagged "gw_8" {tags remove "gw_8"} {tags add "gw_7"}
		else tagged "gw_7" {tags remove "gw_7"} {tags add "gw_6"}
		else tagged "gw_6" {tags remove "gw_6"} {tags add "gw_5"}
		else tagged "gw_5" {tags remove "gw_5"} {tags add "gw_4"}
		else tagged "gw_4" {tags remove "gw_4"} {tags add "gw_3"}
		else tagged "gw_3" {tags remove "gw_3"} {tags add "gw_2"}
	}
	{if tagged "wp_body_10"
		{con "ROBZ-ALERT robz_nm_pool_stuck: the body pool is still full after the step back, in robz_nearmiss.inc robz_nm_step_back"}
	}
)

; robz_nm_end: the window end (delay, no hit context). Applies the class effects once, then clears the scratch.
(define "robz_nm_end"
	{if tagged "rz_nm"
		{if tagged "nm_dh"	; a direct hit in the same window: the direct-hit rules own it
			else tagged "destroyed"
			else
			("robz_nm_band")
			{tags remove "nm_ok"}
			{if tagged "nm_k1" {call "robz_nm_apply"}
				else tagged "nm_k2" {call "robz_nm_apply"}
				else tagged "nm_k3" {call "robz_nm_apply"}
				else tagged "nm_cl" {call "robz_nm_apply"}
				else {tags add "nm_ok"}
			}
			{if not tagged "nm_ok"
				{con "ROBZ-ALERT robz_nm_family_unknown: a near miss reached a vehicle without a car, tank or cannon near-miss handler, nothing applied, in robz_nearmiss.inc robz_nm_end"}
			}
		}
		{if tagged "rz_nm_kb" ("robz_nm_step_back")}
		{tags add "rz_nm_1"}
	}
	{if not tagged "rf_on" {tags remove "rf_t0 rf_g0 rf_c1 rf_c2 rf_c3"}}	; no fragment roll pending: its burst scratch would leak into the next burst
	{tags remove "rz_nm rz_nm_kb nm_on nm_ok nm_dh nm_c1 nm_c2 nm_c3 nm_l1 nm_l2 nm_e15 nm_e11 nm_e10 nm_e9 nm_e5"}
	{tags remove "nm_k1 nm_k2 nm_k3 nm_cl"}
)

; robz_nm_held: a death call inside the window is held (w = what was held). Used by the guards.
(define "robz_nm_held"
	{tags add "rz_nm_kb"}
	{con "ROBZ-ALERT robz_nm_wreck_blocked: a near miss held %w, the vehicle stays alive with its damage, in robz_nearmiss.inc"}
)

; robz_nm_crew: each crew seat dies at chance k.
(define "robz_nm_crew"
	{if rand %k {kill_crew "driver"}}
	{if rand %k {kill_crew "gunner"}}
	{if rand %k {kill_crew "commander"}}
	{if rand %k {kill_crew "charger"}}
	{if rand %k {kill_crew "gunner2"}}
)

; robz_nm_break: part p red when it works, black when it is red already (robz_redblack.inc rule). n = report name.
(define "robz_nm_break"
	{if work "%p" 1
		{components "%p" break}
		{damage_report "%p" "<c(FFFF00)>Near Miss: %n Damaged<c(FFFFFF)>"}
		else broken "%p" 1
		{components "%p" destroy}
		{damage_report "%p" "<c(FF1F00)>Near Miss: %n Destroyed<c(FFFFFF)>"}
	}
)

; =====================================================================================================================
; LOW BLOCK: the direct-hit mark. Below the car, tank and gun blocks (included right after vehicle.inc).
; =====================================================================================================================
{"vehicle"
	; 2026-12-11 round 2: the burst mark moved to the blast_hit overload of robz_nearmiss_cap.inc (it must run before
	;   the gate there). Was: {on blast_hit ("robz_nm_layer")}
	{on bullet_hit
		("robz_nm_dh")
	}
	{on pierce
		("robz_nm_dh")
	}
}

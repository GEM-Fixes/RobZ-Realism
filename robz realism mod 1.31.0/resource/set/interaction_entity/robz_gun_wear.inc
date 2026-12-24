; ============================================================================================================
; robz_gun_wear.inc: the hidden blast wear pool of RobZ Realism towed guns, mortars and MG stands
; 2026-12-05 owner (asked: "Old robz had a safety with cannons for blast it make sure they still died and they
;   also worse are those still in?"): "Add the wear pool". Plan item S10 (robz-safety-redesign-plan.md Part 5).
; New file, was: none. Guns had only the one-blast kill lines (cannon.inc) and the engine armour wear.
; Included in entity.set after robz_tear.inc, before cannon.inc. Defines only; the feeds are called from the
;   gun class blocks robz_gun_g0 .. robz_gun_g4 and robz_gun_fixed at the end of cannon.inc (on blast_hit).
; Not run in the game: every value here is [T].
; ============================================================================================================
;
; WHAT IT DOES
;   One pool per gun, gw_1 .. gw_8 (one tag, swapped up; no tag = step 0), never repaired, like the tank pool
;   (tank/safeties/safety_pool.inc). Every blast layer that reaches the gun and stays below its one-blast kill
;   adds wear by its own energy E (blast_hit fires once per layer, so the layers of one shell add up [I]).
;   When the pool is full the gun dies the way it dies today: {call "explosion"}. Through the nx gate of
;   vehicle.inc this is a quiet wreck for a gun without a meaningful HE load (small guns, mortars, MG stands)
;   and the existing explosion path otherwise.
;
; GATES OF EACH BLAST LAYER (in this order)
;   1 ring guard: min_energy 0.0002 (canister ring codes are below it, as in cannon.inc longtom_script).
;   2 dead gun: tagged destroyed or able exploded = no wear.
;   3 source: stuff weapon | gun | mrl | fg | grenade | throwable. A muzzle blast of a script {blastwave}
;     (own gun, neighbour gun) has no source and wears nothing. Script blasts of crates and vehicles are
;     also sourceless and wear nothing [I].
;   4 band by energy, bands as the tank pool (E_k x r^1.5), wear as the tank pool.
;
; BANDS AND WEAR (same as the tank pool; fringe bands stop 2 steps short of the knock-out)
;   f1 0.05 chance of one step | f2 0.15 | f3 0.30   (fringe, ceiling N-2)
;   l1 0.5 chance of one step  | l2 one step | h two steps | d three steps   (reach the knock-out at N)
;   Change from the tank pool: no ceiling on l1 and l2. A gun has no closed hull holding light blasts back:
;   sight, recoil system, tyres and crew sit in the open [E].
;
; TABLE (energy E at the gun, min_energy = strictly above; [E] for every line, derivation in Part 5 of the plan)
;   class E_k   N  f1      f2      f3      l1      l2      h       d       who
;   g0    1.1   4  0.0639  0.1375  0.2278  0.3889  0.5112  0.7145  1.1     under 150 kg: MG tripods and stands, 50 to 81 mm mortars (46 defs)
;   g1    2     5  0.1162  0.25    0.4141  0.7071  0.9295  1.299   2       150 to 600 kg: Pak 36, 75 mm leIG 18, 20 mm flak, 120 mm mortars, rocket launchers (31)
;   g2    3     6  0.1743  0.375   0.6212  1.061   1.394   1.949   3       0.6 to 2 t: Pak 40, ZiS-3, 25 pdr, leFH 18, 15 cm sIG 33 (40)
;   g3    4     7  0.2324  0.5     0.8283  1.414   1.859   2.598   4       2 to 8 t: Pak 43, 17 pdr, sFH 18, ML-20, 88 mm flak (35)
;   g4    4     8  0.2324  0.5     0.8283  1.414   1.859   2.598   4       over 8 t: Long Tom, 8 inch, 21 cm Morser 18, Pak 44 (16)
;   fixed 2     5  0.1162  0.25    0.4141  0.7071  0.9295  1.299   2       fixed mounts: MG stands, 20 and 37 mm flak, Karl; g1 table (12)
;   2026-12-05 owner: "186 add wear classes": each fixed def now carries a wear-only prop robz_gun_wear_g0 .. g4 (blocks at the end of
;     cannon.inc, tag gw_size_<c> on spawn) and robz_gw_feed_fixed runs the table of that class: MG stands and the
;     MG tower g0 (4 steps), 2 cm Flak 38 and Type 2 20 mm g1 (5), Flakvierling, 3.7 cm Flak 36 and M45 g2 (6).
;     The class prop robz_gun_fixed stays for the crash rules. The fixed row above is now only the fallback of a
;     fixed gun with no wear-only prop (alert robz_gw_fixed_unsized). Was: every fixed def on the g1 table.
;   E_k is todays one-blast kill line of the class: g0 = small_weapons and mgun_tripod 1.1 (cannon.inc),
;   g1 = armor_light 2.0, g2 = armor_medium 3.0, g3 and g4 = armor_heavy 4.0 (engine break of one layer,
;   properties/cannon_armor.ext). Band d starts at E_k: there the one-blast kill of today usually comes first.
;
; TAGS (entity tags only, no flag names): gw_1 .. gw_8 step; gw_go scratch of one layer; gw_unspawned_said (alert said once).
; 2026-12-05 owner: "186 add wear classes": tags gw_size_g0 .. gw_size_g4 (wear class of a fixed gun), gw_size_any (scratch), gw_size_said (alert said once).
;
; ALERTS
;   robz_gw_ko_dead      a pool reached its knock-out step on a gun already dead: no second death.
;   robz_gw_ko_failed    the knock-out called explosion but 1 s later the gun is neither exploded nor destroyed.
;   robz_gw_unspawned    a blast reached a class feed but the gun has no robz_gun_classed tag: its class block
;                        spawn did not run (the pool still runs). Unclassed guns: robz_gun_unclassed (robz_crash.inc).
;   2026-12-05 owner: "186 add wear classes":
;   robz_gw_fixed_unsized a blast reached a fixed gun with no wear-only prop robz_gun_wear_g0 .. g4: the g1 table
;                        (old fixed table) is used, add the prop to its def. Said once per gun.
;   robz_gw_two_sizes    a def carries two wear-only props robz_gun_wear_*: the first spawned tag wins in the
;                        dispatch (smallest class first), fix the def.
; ============================================================================================================


; ------------------------------------------------------------------------------------------------------------
; KNOCK-OUT
; ------------------------------------------------------------------------------------------------------------

; robz_gw_ko: the pool is full. The gun dies the way it dies today (explosion event of cannon.inc and
;   vehicle.inc: quiet wreck or explosion by the nx gate). No damage report: the pool stays hidden.
(define "robz_gw_ko"
	{if tagged "destroyed"
		{con "ROBZ-ALERT robz_gw_ko_dead: a gun wear pool reached its knock-out step on a gun already destroyed, no second death, in robz_gun_wear.inc robz_gw_ko"}
	else able "exploded"
		{con "ROBZ-ALERT robz_gw_ko_dead: a gun wear pool reached its knock-out step on a gun already exploded, no second death, in robz_gun_wear.inc robz_gw_ko"}
	else
		{call "explosion"}
		{delay 1
			{if not able "exploded"
				; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": a small HE near burst
				;   holds the explosion on purpose (cannon.inc robz_cf_held, tag cf_held), so no failure alert then.
				;   Was: {if not tagged "destroyed" {con ...}} alone.
				{if tagged "cf_held"
				else tagged "destroyed"
				else
					{con "ROBZ-ALERT robz_gw_ko_failed: a gun wear pool called explosion but the gun is neither exploded nor destroyed 1 s later, in robz_gun_wear.inc robz_gw_ko"}
				}
			}
		}
	}
)


; ------------------------------------------------------------------------------------------------------------
; SHARED GATES
; ------------------------------------------------------------------------------------------------------------

; robz_gw_gate: sets gw_go when this blast layer may wear the gun (gates 1 to 3 above).
(define "robz_gw_gate"
	{tags remove "gw_go"}
	{if not tagged "robz_gun_classed"
		{if not tagged "gw_unspawned_said"
			{tags add "gw_unspawned_said"}
			{con "ROBZ-ALERT robz_gw_unspawned: a blast reached a gun wear feed but the gun has no robz_gun_classed tag, its class block spawn did not run, in robz_gun_wear.inc robz_gw_gate"}
		}
	}
	{if min_energy 0.0002
		{if tagged "destroyed"	; dead gun: no wear
		else able "exploded"	; dead gun: no wear
		else stuff "weapon" {tags add "gw_go"}
		else stuff "gun" {tags add "gw_go"}
		else stuff "mrl" {tags add "gw_go"}
		else stuff "fg" {tags add "gw_go"}
		else stuff "grenade" {tags add "gw_go"}
		else stuff "throwable" {tags add "gw_go"}
		}
	}
)


; ------------------------------------------------------------------------------------------------------------
; CLASS g0: 4 steps, E_k 1.1, fringe ceiling 2
; ------------------------------------------------------------------------------------------------------------

; robz_gw_up_g0: one step up, step 4 = knocked out
(define "robz_gw_up_g0"
	{if tagged "gw_8"	; at or above the ceiling: no step
		else tagged "gw_7"	; at or above the ceiling: no step
		else tagged "gw_6"	; at or above the ceiling: no step
		else tagged "gw_5"	; at or above the ceiling: no step
		else tagged "gw_4"	; at or above the ceiling: no step
		else tagged "gw_3" {tags remove "gw_3"}{tags add "gw_4"}("robz_gw_ko")
		else tagged "gw_2" {tags remove "gw_2"}{tags add "gw_3"}
		else tagged "gw_1" {tags remove "gw_1"}{tags add "gw_2"}
		else {tags add "gw_1"}
	}
)
; robz_gw_upf_g0: one fringe step up, not past step 2
(define "robz_gw_upf_g0"
	{if tagged "gw_8"	; at or above the ceiling: no step
		else tagged "gw_7"	; at or above the ceiling: no step
		else tagged "gw_6"	; at or above the ceiling: no step
		else tagged "gw_5"	; at or above the ceiling: no step
		else tagged "gw_4"	; at or above the ceiling: no step
		else tagged "gw_3"	; at or above the ceiling: no step
		else tagged "gw_2"	; at or above the ceiling: no step
		else tagged "gw_1" {tags remove "gw_1"}{tags add "gw_2"}
		else {tags add "gw_1"}
	}
)
; robz_gw_feed_g0: called by cannon.inc block robz_gun_g0 on blast_hit
(define "robz_gw_feed_g0"
	("robz_gw_gate")
	{if tagged "gw_go"
		{if min_energy 1.1 ("robz_gw_up_g0")("robz_gw_up_g0")("robz_gw_up_g0")	; d: three steps
		else min_energy 0.7145 ("robz_gw_up_g0")("robz_gw_up_g0")	; h: two steps
		else min_energy 0.5112 ("robz_gw_up_g0")	; l2: one step
		else min_energy 0.3889 {if rand 0.5 ("robz_gw_up_g0")}	; l1
		else min_energy 0.2278 {if rand 0.3 ("robz_gw_upf_g0")}	; f3
		else min_energy 0.1375 {if rand 0.15 ("robz_gw_upf_g0")}	; f2
		else min_energy 0.0639 {if rand 0.05 ("robz_gw_upf_g0")}	; f1
		}
	}
	{tags remove "gw_go"}
)


; ------------------------------------------------------------------------------------------------------------
; CLASS g1: 5 steps, E_k 2, fringe ceiling 3
; ------------------------------------------------------------------------------------------------------------

; robz_gw_up_g1: one step up, step 5 = knocked out
(define "robz_gw_up_g1"
	{if tagged "gw_8"	; at or above the ceiling: no step
		else tagged "gw_7"	; at or above the ceiling: no step
		else tagged "gw_6"	; at or above the ceiling: no step
		else tagged "gw_5"	; at or above the ceiling: no step
		else tagged "gw_4" {tags remove "gw_4"}{tags add "gw_5"}("robz_gw_ko")
		else tagged "gw_3" {tags remove "gw_3"}{tags add "gw_4"}
		else tagged "gw_2" {tags remove "gw_2"}{tags add "gw_3"}
		else tagged "gw_1" {tags remove "gw_1"}{tags add "gw_2"}
		else {tags add "gw_1"}
	}
)
; robz_gw_upf_g1: one fringe step up, not past step 3
(define "robz_gw_upf_g1"
	{if tagged "gw_8"	; at or above the ceiling: no step
		else tagged "gw_7"	; at or above the ceiling: no step
		else tagged "gw_6"	; at or above the ceiling: no step
		else tagged "gw_5"	; at or above the ceiling: no step
		else tagged "gw_4"	; at or above the ceiling: no step
		else tagged "gw_3"	; at or above the ceiling: no step
		else tagged "gw_2" {tags remove "gw_2"}{tags add "gw_3"}
		else tagged "gw_1" {tags remove "gw_1"}{tags add "gw_2"}
		else {tags add "gw_1"}
	}
)
; robz_gw_feed_g1: called by cannon.inc block robz_gun_g1 on blast_hit
(define "robz_gw_feed_g1"
	("robz_gw_gate")
	{if tagged "gw_go"
		{if min_energy 2 ("robz_gw_up_g1")("robz_gw_up_g1")("robz_gw_up_g1")	; d: three steps
		else min_energy 1.299 ("robz_gw_up_g1")("robz_gw_up_g1")	; h: two steps
		else min_energy 0.9295 ("robz_gw_up_g1")	; l2: one step
		else min_energy 0.7071 {if rand 0.5 ("robz_gw_up_g1")}	; l1
		else min_energy 0.4141 {if rand 0.3 ("robz_gw_upf_g1")}	; f3
		else min_energy 0.25 {if rand 0.15 ("robz_gw_upf_g1")}	; f2
		else min_energy 0.1162 {if rand 0.05 ("robz_gw_upf_g1")}	; f1
		}
	}
	{tags remove "gw_go"}
)


; ------------------------------------------------------------------------------------------------------------
; CLASS g2: 6 steps, E_k 3, fringe ceiling 4
; ------------------------------------------------------------------------------------------------------------

; robz_gw_up_g2: one step up, step 6 = knocked out
(define "robz_gw_up_g2"
	{if tagged "gw_8"	; at or above the ceiling: no step
		else tagged "gw_7"	; at or above the ceiling: no step
		else tagged "gw_6"	; at or above the ceiling: no step
		else tagged "gw_5" {tags remove "gw_5"}{tags add "gw_6"}("robz_gw_ko")
		else tagged "gw_4" {tags remove "gw_4"}{tags add "gw_5"}
		else tagged "gw_3" {tags remove "gw_3"}{tags add "gw_4"}
		else tagged "gw_2" {tags remove "gw_2"}{tags add "gw_3"}
		else tagged "gw_1" {tags remove "gw_1"}{tags add "gw_2"}
		else {tags add "gw_1"}
	}
)
; robz_gw_upf_g2: one fringe step up, not past step 4
(define "robz_gw_upf_g2"
	{if tagged "gw_8"	; at or above the ceiling: no step
		else tagged "gw_7"	; at or above the ceiling: no step
		else tagged "gw_6"	; at or above the ceiling: no step
		else tagged "gw_5"	; at or above the ceiling: no step
		else tagged "gw_4"	; at or above the ceiling: no step
		else tagged "gw_3" {tags remove "gw_3"}{tags add "gw_4"}
		else tagged "gw_2" {tags remove "gw_2"}{tags add "gw_3"}
		else tagged "gw_1" {tags remove "gw_1"}{tags add "gw_2"}
		else {tags add "gw_1"}
	}
)
; robz_gw_feed_g2: called by cannon.inc block robz_gun_g2 on blast_hit
(define "robz_gw_feed_g2"
	("robz_gw_gate")
	{if tagged "gw_go"
		{if min_energy 3 ("robz_gw_up_g2")("robz_gw_up_g2")("robz_gw_up_g2")	; d: three steps
		else min_energy 1.949 ("robz_gw_up_g2")("robz_gw_up_g2")	; h: two steps
		else min_energy 1.394 ("robz_gw_up_g2")	; l2: one step
		else min_energy 1.061 {if rand 0.5 ("robz_gw_up_g2")}	; l1
		else min_energy 0.6212 {if rand 0.3 ("robz_gw_upf_g2")}	; f3
		else min_energy 0.375 {if rand 0.15 ("robz_gw_upf_g2")}	; f2
		else min_energy 0.1743 {if rand 0.05 ("robz_gw_upf_g2")}	; f1
		}
	}
	{tags remove "gw_go"}
)


; ------------------------------------------------------------------------------------------------------------
; CLASS g3: 7 steps, E_k 4, fringe ceiling 5
; ------------------------------------------------------------------------------------------------------------

; robz_gw_up_g3: one step up, step 7 = knocked out
(define "robz_gw_up_g3"
	{if tagged "gw_8"	; at or above the ceiling: no step
		else tagged "gw_7"	; at or above the ceiling: no step
		else tagged "gw_6" {tags remove "gw_6"}{tags add "gw_7"}("robz_gw_ko")
		else tagged "gw_5" {tags remove "gw_5"}{tags add "gw_6"}
		else tagged "gw_4" {tags remove "gw_4"}{tags add "gw_5"}
		else tagged "gw_3" {tags remove "gw_3"}{tags add "gw_4"}
		else tagged "gw_2" {tags remove "gw_2"}{tags add "gw_3"}
		else tagged "gw_1" {tags remove "gw_1"}{tags add "gw_2"}
		else {tags add "gw_1"}
	}
)
; robz_gw_upf_g3: one fringe step up, not past step 5
(define "robz_gw_upf_g3"
	{if tagged "gw_8"	; at or above the ceiling: no step
		else tagged "gw_7"	; at or above the ceiling: no step
		else tagged "gw_6"	; at or above the ceiling: no step
		else tagged "gw_5"	; at or above the ceiling: no step
		else tagged "gw_4" {tags remove "gw_4"}{tags add "gw_5"}
		else tagged "gw_3" {tags remove "gw_3"}{tags add "gw_4"}
		else tagged "gw_2" {tags remove "gw_2"}{tags add "gw_3"}
		else tagged "gw_1" {tags remove "gw_1"}{tags add "gw_2"}
		else {tags add "gw_1"}
	}
)
; robz_gw_feed_g3: called by cannon.inc block robz_gun_g3 on blast_hit
(define "robz_gw_feed_g3"
	("robz_gw_gate")
	{if tagged "gw_go"
		{if min_energy 4 ("robz_gw_up_g3")("robz_gw_up_g3")("robz_gw_up_g3")	; d: three steps
		else min_energy 2.598 ("robz_gw_up_g3")("robz_gw_up_g3")	; h: two steps
		else min_energy 1.859 ("robz_gw_up_g3")	; l2: one step
		else min_energy 1.414 {if rand 0.5 ("robz_gw_up_g3")}	; l1
		else min_energy 0.8283 {if rand 0.3 ("robz_gw_upf_g3")}	; f3
		else min_energy 0.5 {if rand 0.15 ("robz_gw_upf_g3")}	; f2
		else min_energy 0.2324 {if rand 0.05 ("robz_gw_upf_g3")}	; f1
		}
	}
	{tags remove "gw_go"}
)


; ------------------------------------------------------------------------------------------------------------
; CLASS g4: 8 steps, E_k 4, fringe ceiling 6
; ------------------------------------------------------------------------------------------------------------

; robz_gw_up_g4: one step up, step 8 = knocked out
(define "robz_gw_up_g4"
	{if tagged "gw_8"	; at or above the ceiling: no step
		else tagged "gw_7" {tags remove "gw_7"}{tags add "gw_8"}("robz_gw_ko")
		else tagged "gw_6" {tags remove "gw_6"}{tags add "gw_7"}
		else tagged "gw_5" {tags remove "gw_5"}{tags add "gw_6"}
		else tagged "gw_4" {tags remove "gw_4"}{tags add "gw_5"}
		else tagged "gw_3" {tags remove "gw_3"}{tags add "gw_4"}
		else tagged "gw_2" {tags remove "gw_2"}{tags add "gw_3"}
		else tagged "gw_1" {tags remove "gw_1"}{tags add "gw_2"}
		else {tags add "gw_1"}
	}
)
; robz_gw_upf_g4: one fringe step up, not past step 6
(define "robz_gw_upf_g4"
	{if tagged "gw_8"	; at or above the ceiling: no step
		else tagged "gw_7"	; at or above the ceiling: no step
		else tagged "gw_6"	; at or above the ceiling: no step
		else tagged "gw_5" {tags remove "gw_5"}{tags add "gw_6"}
		else tagged "gw_4" {tags remove "gw_4"}{tags add "gw_5"}
		else tagged "gw_3" {tags remove "gw_3"}{tags add "gw_4"}
		else tagged "gw_2" {tags remove "gw_2"}{tags add "gw_3"}
		else tagged "gw_1" {tags remove "gw_1"}{tags add "gw_2"}
		else {tags add "gw_1"}
	}
)
; robz_gw_feed_g4: called by cannon.inc block robz_gun_g4 on blast_hit
(define "robz_gw_feed_g4"
	("robz_gw_gate")
	{if tagged "gw_go"
		{if min_energy 4 ("robz_gw_up_g4")("robz_gw_up_g4")("robz_gw_up_g4")	; d: three steps
		else min_energy 2.598 ("robz_gw_up_g4")("robz_gw_up_g4")	; h: two steps
		else min_energy 1.859 ("robz_gw_up_g4")	; l2: one step
		else min_energy 1.414 {if rand 0.5 ("robz_gw_up_g4")}	; l1
		else min_energy 0.8283 {if rand 0.3 ("robz_gw_upf_g4")}	; f3
		else min_energy 0.5 {if rand 0.15 ("robz_gw_upf_g4")}	; f2
		else min_energy 0.2324 {if rand 0.05 ("robz_gw_upf_g4")}	; f1
		}
	}
	{tags remove "gw_go"}
)


; ------------------------------------------------------------------------------------------------------------
; CLASS fixed: 5 steps, E_k 2, fringe ceiling 3
; ------------------------------------------------------------------------------------------------------------

; robz_gw_up_fixed: one step up, step 5 = knocked out
(define "robz_gw_up_fixed"
	{if tagged "gw_8"	; at or above the ceiling: no step
		else tagged "gw_7"	; at or above the ceiling: no step
		else tagged "gw_6"	; at or above the ceiling: no step
		else tagged "gw_5"	; at or above the ceiling: no step
		else tagged "gw_4" {tags remove "gw_4"}{tags add "gw_5"}("robz_gw_ko")
		else tagged "gw_3" {tags remove "gw_3"}{tags add "gw_4"}
		else tagged "gw_2" {tags remove "gw_2"}{tags add "gw_3"}
		else tagged "gw_1" {tags remove "gw_1"}{tags add "gw_2"}
		else {tags add "gw_1"}
	}
)
; robz_gw_upf_fixed: one fringe step up, not past step 3
(define "robz_gw_upf_fixed"
	{if tagged "gw_8"	; at or above the ceiling: no step
		else tagged "gw_7"	; at or above the ceiling: no step
		else tagged "gw_6"	; at or above the ceiling: no step
		else tagged "gw_5"	; at or above the ceiling: no step
		else tagged "gw_4"	; at or above the ceiling: no step
		else tagged "gw_3"	; at or above the ceiling: no step
		else tagged "gw_2" {tags remove "gw_2"}{tags add "gw_3"}
		else tagged "gw_1" {tags remove "gw_1"}{tags add "gw_2"}
		else {tags add "gw_1"}
	}
)
; robz_gw_feed_fixed_g1: fallback of robz_gw_feed_fixed for a fixed gun with no wear class tag (g1 numbers). 2026-12-05 owner: "186 add wear classes": was robz_gw_feed_fixed, called by cannon.inc block robz_gun_fixed
(define "robz_gw_feed_fixed_g1"	; 2026-12-05 owner: "186 add wear classes": renamed, was (define "robz_gw_feed_fixed"
	("robz_gw_gate")
	{if tagged "gw_go"
		{if min_energy 2 ("robz_gw_up_fixed")("robz_gw_up_fixed")("robz_gw_up_fixed")	; d: three steps
		else min_energy 1.299 ("robz_gw_up_fixed")("robz_gw_up_fixed")	; h: two steps
		else min_energy 0.9295 ("robz_gw_up_fixed")	; l2: one step
		else min_energy 0.7071 {if rand 0.5 ("robz_gw_up_fixed")}	; l1
		else min_energy 0.4141 {if rand 0.3 ("robz_gw_upf_fixed")}	; f3
		else min_energy 0.25 {if rand 0.15 ("robz_gw_upf_fixed")}	; f2
		else min_energy 0.1162 {if rand 0.05 ("robz_gw_upf_fixed")}	; f1
		}
	}
	{tags remove "gw_go"}
)

; robz_gw_feed_fixed: called by cannon.inc block robz_gun_fixed on blast_hit. 2026-12-05 owner: "186 add wear classes": new dispatcher,
;   runs the table of the wear class tag set by the wear-only prop of the def (robz_gun_wear_g0 .. g4, cannon.inc);
;   no tag = the old fixed table (g1 numbers) and alert robz_gw_fixed_unsized once. Was: the g1 table for all.
(define "robz_gw_feed_fixed"
	{if tagged "gw_size_g0" ("robz_gw_feed_g0")
	else tagged "gw_size_g1" ("robz_gw_feed_g1")
	else tagged "gw_size_g2" ("robz_gw_feed_g2")
	else tagged "gw_size_g3" ("robz_gw_feed_g3")
	else tagged "gw_size_g4" ("robz_gw_feed_g4")
	else
		{if not tagged "gw_size_said"
			{tags add "gw_size_said"}
			{con "ROBZ-ALERT robz_gw_fixed_unsized: a blast reached a fixed gun with no wear-only prop robz_gun_wear_g0 to g4, the old fixed table (g1 numbers) is used, add the prop to its def, in robz_gun_wear.inc robz_gw_feed_fixed"}
		}
		("robz_gw_feed_fixed_g1")
	}
)

; robz_gw_size_check: run by the wear-only blocks robz_gun_wear_g0 .. g4 (cannon.inc) on spawn, before their own
;   tag goes on. 2026-12-05 owner: "186 add wear classes": new. Alert robz_gw_two_sizes when a wear class tag is already there.
;   Arg c = the class of the calling block (g0 to g4). Its own tag may be there already: loading a saved game runs the
;   spawn event of every unit again. 2026-12-24 save test of 12 missions: was without arg c, 7 false alarms after one load.
(define "robz_gw_size_check"
	{tags remove "gw_size_any"}
	{if tagged "gw_size_g0" {tags add "gw_size_any"}
	else tagged "gw_size_g1" {tags add "gw_size_any"}
	else tagged "gw_size_g2" {tags add "gw_size_any"}
	else tagged "gw_size_g3" {tags add "gw_size_any"}
	else tagged "gw_size_g4" {tags add "gw_size_any"}
	}
	{if tagged "gw_size_%c" {tags remove "gw_size_any"}}
	{if tagged "gw_size_any"
		{con "ROBZ-ALERT robz_gw_two_sizes: a gun def carries two wear-only props robz_gun_wear_g0 to g4, the smallest class wins in the dispatch, fix the def, in robz_gun_wear.inc robz_gw_size_check"}
	}
	{tags remove "gw_size_any"}
)


; safety_open.inc: open tops and open hatches of RobZ Realism tanks - near bursts hurt the exposed crew (W9).
; Included in tank.inc, block {"tank"}, after tank/general_scripts_defines.inc (it uses the define crew_shock).
; Owner 2026-11-30: "A" (start fire and open tops, W7 + W9). Plan robz-safety-redesign-plan.md A9.1-A9.6, Part 4 W9.
; Not run in the game. Every chance below is unsupported (plan A9.2, A9.3); the bands are [I].
;
; What the player sees
;   The crew of an open-topped vehicle, a commander turned out of his hatch, and a man getting in or out can be
;   killed, badly hurt or lightly hurt by a near burst. An open-topped vehicle (E4) can also be stunned for 2-3 s by
;   the pressure.
; 2026-11-30 owner: "60.6 a": the pressure stun is for open tops (E4) only; it was also rolled for E1
;   (commander turned out, chance 0.3) and E2 (man in the door, 0.5). Their wound outcomes stay.
;   An empty (evacuated) vehicle can lose its ammunition to fire or its gun sight to fragments (contents roll).
;   A closed, crewed tank (E0) is not touched by this file.
;
; Exposure states (plan A9.1), fixed at the first layer of a burst, by priority E4, E2, E3, E1:
;   state  tag / test                                         pressure  fragments  who is hit
;   E4     op_top (set on spawn by the tank.inc block          1.0       1.0        a random seat
;          {"opened tank"}; group armor_open_top not built)
;   E2     ex_door (crew in / out event, cleared after 2 s)   0.5       0.3        driver or commander
;   E3     ex_evac (operatable off, cleared by operatable on) none      contents   the contents, safety_fire.inc
;   E1     com_mode, gunner2 seated, not commander_down,      0.3       0.15       gunner2 (the man turned out)
;          not hatch_mode_down (vehicle.inc define com_mode)
;
; Bands by the blast energy at the vehicle (min_energy is "greater than"), highest layer of the burst wins.
;   The A9.2 / A9.3 radii are for the new blast curve (W10), which is not in the files (taken back, N-42); these
;   thresholds read the CURRENT fg presets (set/stuff/shell/.presets fg_medium, fg_heavy) [I]:
;   tag    min_energy  stands for                         pressure outcome           fragment outcome
;   op_b1  8           >= 500 kPa (deep in the core)      K 0.5, else S              ring
;   op_b2  5           200-500 kPa                        S 0.4, L 0.4, stun 3 s     ring
;   op_b3  3.4         100-200 kPa                        L 0.3, stun 3 s            ring
;   op_b4  1.4         35-100 kPa (the 1.5 ring layer)    L 0.05, stun 2 s           ring
;   op_b5  0.02        kill layer only (0.1 layer)        none                       S 0.05, L 0.10
;   ring = K 0.15, S 0.25, L 0.15. Below 0.02: the sourceless canister / fragment codes (0.0001-0.0002), no roll.
;
; One roll per burst (plan A9.4): every layer of the burst restarts one {delay 0.05}, so one roll runs after the last
;   layer. The roll is one chain of rand: the pressure shares first, the fragment shares next, the rest is nothing
;   (shares x the exposure factor, capped at 1; the conditional numbers are made by chains79.js). The stun is a side
;   effect of the pressure band of an open top (E4 only since 2026-11-30, "60.6 a"); it is not a wound outcome.
;   Not built: the mortar x 2 and the case-mass factor (no shell class tag on a blast), the inside burst (no volume
;   vol_open_top), the far tail band (W8). See the records of wave14 safety79.
; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst):
;   the inside burst is built in tank/safeties/safety_open_inside.inc (block {"opened"}, tags op_in / op_bay, not a
;   volume vol_open_top). The roll and pick handler bodies below are now defines (robz_open_roll_body,
;   robz_open_pick_body) so that block can give the same handlers to open vehicles outside the "tank" block; the
;   roll gives no outside outcome while the inside rule holds the burst (tag oi_lock). Was: the bodies in the handlers.
;
; 2026-12-10 owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging tracks and gun from longer ranges"
;   (plan robz-heavy-he-mines-shrapnel-plan.md point 4, worker G): the far tail band is built. The old band op_b5
;   (0.02 up to 1.4, fixed S 0.05 L 0.10) is split into op_b5 (over 0.1 up to 1.4: the fade of the 1.5 ring) and
;   op_b6 (0.02 up to 0.1: the 0.1 ring, far band). Both roll by the shell class of the burst (gun tags gc_he105,
;   gc_he150, gc_he203, energy fallback; tags op_c1..op_c3), one roll per open position, chances in the table of
;   ie/robz_frag.inc (needs that file included before tank.inc). Bands op_b1..op_b4 are unchanged. Was: op_b5 for
;   every layer from 0.02 up to 1.4, no class.
; ALERT robz_open_far_band_gap (2026-12-10): an exposed state (E4, E2, E1) reached the roll with no band tag
;   op_b1..op_b6. No outcome. Costs up to eight tag tests per roll.
; Wounds: every outcome goes through ONE call, robz_open_wound. W6 (crew injuries) takes it over.
;
; Tags (entity tags only, no flag name; the flag table stays at 120 of 128):
;   op_top                     unit state E4 (open top), never removed
;   ex_door, ex_evac           states E2, E3, set and cleared by the hooks below
;   op_on, op_e1 op_e2 op_e3 op_e4, op_b1 .. op_b5   scratch of one burst, all removed by the roll
;   ow_k, ow_s, ow_l           scratch of one wound, removed by robz_open_pick

; ---- hooks, one line in each class block of tank.inc ----
; robz_open_hooks: the E2 and E3 events. A define of handlers, used once in each of the four class blocks
;   ("armored_car", "light tank", "medium tank", "heavy tank"); the tank block already has crew in / out and
;   operatable on / off (general_scripts_defines.inc update_hatch_event), and a second one in one block is an error.
(define "robz_open_hooks"
	{on crew in {call "robz_open_door"}}
	{on crew out {call "robz_open_door"}}
	{on operatable off {tags add "ex_evac"}}
	{on operatable on {tags remove "ex_evac"}}
)

; E2: a man gets in or out. One handler, so each crew event restarts the same two timers.
; ALERT robz_open_state_stuck_door (2026-11-30): the door tag ex_door is still set 5 s after the last crew event,
;   so the 2 s clear did not run. The tag is removed here. Costs one timer per crew event.
{on "robz_open_door"
	{tags add "ex_door"}
	{delay 2 {tags remove "ex_door"}}
	{delay 5
		{if tagged "ex_door"
			{con "ROBZ-ALERT robz_open_state_stuck_door: the door tag was still set 5 s after a crew event and is now cleared, in safety_open.inc robz_open_door"}
			{tags remove "ex_door"}
		}
	}
}

; robz_open_state: fixes the exposure state of this burst (first exposed layer). Nothing is set for E0.
; ALERT robz_open_com_unknown (2026-11-30): a com_mode unit has both hatch_mode_up and hatch_mode_down, so the
;   commander state cannot be read. Treated as down (no E1). Costs two tag tests on com_mode units under a burst.
(define "robz_open_state"
	{if tagged "op_top" {tags add "op_e4 op_on"}
		else tagged "ex_door" {tags add "op_e2 op_on"}
		else tagged "ex_evac" {tags add "op_e3 op_on"}
		else tagged "com_mode"
		{if tagged "hatch_mode_up"
			{if tagged "hatch_mode_down"
				{con "ROBZ-ALERT robz_open_com_unknown: a com_mode unit has both hatch_mode_up and hatch_mode_down, commander taken as down, in safety_open.inc robz_open_state"}
			}
		}
		{if crew_in_place "gunner2"
			{if not tagged "commander_down"
				{if not tagged "hatch_mode_down" {tags add "op_e1 op_on"}}
			}
		}
	}
)

; robz_open_band: keeps the highest band of the burst over all its layers.
; 2026-12-10 owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging tracks and gun from longer ranges"
;   (point 4, worker G): op_b5 now only over 0.1, new op_b6 for 0.02 up to 0.1 (far band); every tier also clears
;   op_b6. Was: tier 8 {tags remove "op_b2 op_b3 op_b4 op_b5"}, tier 5 "op_b3 op_b4 op_b5", tier 3.4 "op_b4 op_b5",
;   tier 1.4 "op_b5", and the last tier: else {if not tagged "op_b1" .. "op_b4" {tags add "op_b5"}} for 0.02 up to 1.4.
(define "robz_open_band"
	{if min_energy 8 {tags remove "op_b2 op_b3 op_b4 op_b5 op_b6"}{tags add "op_b1"}
		else min_energy 5
		{if not tagged "op_b1" {tags remove "op_b3 op_b4 op_b5 op_b6"}{tags add "op_b2"}}
		else min_energy 3.4
		{if not tagged "op_b1" {if not tagged "op_b2" {tags remove "op_b4 op_b5 op_b6"}{tags add "op_b3"}}}
		else min_energy 1.4
		{if not tagged "op_b1" {if not tagged "op_b2" {if not tagged "op_b3" {tags remove "op_b5 op_b6"}{tags add "op_b4"}}}}
		else min_energy 0.1
		{if not tagged "op_b1" {if not tagged "op_b2" {if not tagged "op_b3" {if not tagged "op_b4" {tags remove "op_b6"}{tags add "op_b5"}}}}}
		else
		{if not tagged "op_b1" {if not tagged "op_b2" {if not tagged "op_b3" {if not tagged "op_b4" {if not tagged "op_b5" {tags add "op_b6"}}}}}}
	}
)

; robz_open_burst: the first line of {on blast_hit} in each class block of tank.inc (before the com_mode duck,
;   so a commander who ducks from this burst was still out when it came). Closed, crewed tanks pay the tag tests
;   of robz_open_state only. A knocked-out or burning vehicle gets no roll (plan A9.6).
(define "robz_open_burst"
	{if tagged "destroyed"
		else tagged "fr_ammo"
		else tagged "fr_comp"
		else min_energy 0.02
		{if not tagged "op_on" ("robz_open_state")}
		{if tagged "op_on"
			("robz_open_band")
			; 2026-12-10 owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging tracks and gun from longer ranges" (point 4, worker G):
			;   shell class of the burst for the far bands, tags op_c1..op_c3 (ie/robz_frag.inc). Was: none.
			("robz_frag_class" c3(op_c3) c2(op_c2) c1(op_c1) w(robz_open_burst))
			{delay 0.05 {call "robz_open_roll"}}
		}
	}
)

; one outcome of the roll: the wound level tag, then the seat
(define "robz_open_k" {tags add "ow_k"}{call "robz_open_pick"})
(define "robz_open_s" {tags add "ow_s"}{call "robz_open_pick"})
(define "robz_open_l" {tags add "ow_l"}{call "robz_open_pick"})

; ---- the chains (made by chains79.js from the A9.2 / A9.3 tables; "nothing" = the share with no outcome) ----
; robz_open_e4: E4 open top, pressure 1.0, fragments 1.0
(define "robz_open_e4"
	{if tagged "op_b1"	; nothing 0
		{if rand 0.5 ("robz_open_k") else ("robz_open_s")}
	else tagged "op_b2"	; nothing 0
		("crew_shock" crew_shock_time(3))
		{if rand 0.4 ("robz_open_s") else rand 0.6667 ("robz_open_l") else rand 0.75 ("robz_open_k") else ("robz_open_s")}
	else tagged "op_b3"	; nothing 0.15
		("crew_shock" crew_shock_time(3))
		{if rand 0.3 ("robz_open_l") else rand 0.2143 ("robz_open_k") else rand 0.4545 ("robz_open_s") else rand 0.5 ("robz_open_l")}
	else tagged "op_b4"	; nothing 0.4
		("crew_shock" crew_shock_time(2))
		{if rand 0.05 ("robz_open_l") else rand 0.1579 ("robz_open_k") else rand 0.3125 ("robz_open_s") else rand 0.2727 ("robz_open_l")}
	; 2026-12-10 owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging tracks and gun from longer ranges" (point 4, worker G):
	;   far bands op_b5 / op_b6 by shell class, table in ie/robz_frag.inc. Was: else tagged "op_b5" (nothing 0.85)
	;   {if rand 0.05 ("robz_open_s") else rand 0.1053 ("robz_open_l")}
	else tagged "op_b5" ("robz_frag_open_far_e4")
	else tagged "op_b6" ("robz_frag_open_far_e4")
	}
)

; robz_open_e2: E2 man in the door, pressure 0.5, fragments 0.3
(define "robz_open_e2"
	{if tagged "op_b1"	; nothing 0.335
		{if rand 0.25 ("robz_open_k") else rand 0.3333 ("robz_open_s") else rand 0.09 ("robz_open_k") else rand 0.1648 ("robz_open_s") else rand 0.1184 ("robz_open_l")}
	else tagged "op_b2"	; nothing 0.435
		; 2026-11-30 owner: "60.6 a": no pressure stun here (E4 only). Was: {if rand 0.5 ("crew_shock" crew_shock_time(3))}
		{if rand 0.2 ("robz_open_s") else rand 0.25 ("robz_open_l") else rand 0.075 ("robz_open_k") else rand 0.1351 ("robz_open_s") else rand 0.0938 ("robz_open_l")}
	else tagged "op_b3"	; nothing 0.685
		; 2026-11-30 owner: "60.6 a": no pressure stun here (E4 only). Was: {if rand 0.5 ("crew_shock" crew_shock_time(3))}
		{if rand 0.15 ("robz_open_l") else rand 0.0529 ("robz_open_k") else rand 0.0932 ("robz_open_s") else rand 0.0616 ("robz_open_l")}
	else tagged "op_b4"	; nothing 0.81
		; 2026-11-30 owner: "60.6 a": no pressure stun here (E4 only). Was: {if rand 0.5 ("crew_shock" crew_shock_time(2))}
		{if rand 0.025 ("robz_open_l") else rand 0.0462 ("robz_open_k") else rand 0.0806 ("robz_open_s") else rand 0.0526 ("robz_open_l")}
	; 2026-12-10 owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging tracks and gun from longer ranges" (point 4, worker G):
	;   far bands op_b5 / op_b6 by shell class, table in ie/robz_frag.inc. Was: else tagged "op_b5" (nothing 0.955)
	;   {if rand 0.015 ("robz_open_s") else rand 0.0305 ("robz_open_l")}
	else tagged "op_b5" ("robz_frag_open_far_e2")
	else tagged "op_b6" ("robz_frag_open_far_e2")
	}
)

; robz_open_e1: E1 commander turned out, pressure 0.3, fragments 0.15
(define "robz_open_e1"
	{if tagged "op_b1"	; nothing 0.6175
		{if rand 0.15 ("robz_open_k") else rand 0.1765 ("robz_open_s") else rand 0.0321 ("robz_open_k") else rand 0.0554 ("robz_open_s") else rand 0.0352 ("robz_open_l")}
	else tagged "op_b2"	; nothing 0.6775
		; 2026-11-30 owner: "60.6 a": no pressure stun here (E4 only). Was: {if rand 0.3 ("crew_shock" crew_shock_time(3))}
		{if rand 0.12 ("robz_open_s") else rand 0.1364 ("robz_open_l") else rand 0.0296 ("robz_open_k") else rand 0.0508 ("robz_open_s") else rand 0.0321 ("robz_open_l")}
	else tagged "op_b3"	; nothing 0.8275
		; 2026-11-30 owner: "60.6 a": no pressure stun here (E4 only). Was: {if rand 0.3 ("crew_shock" crew_shock_time(3))}
		{if rand 0.09 ("robz_open_l") else rand 0.0247 ("robz_open_k") else rand 0.0423 ("robz_open_s") else rand 0.0265 ("robz_open_l")}
	else tagged "op_b4"	; nothing 0.9025
		; 2026-11-30 owner: "60.6 a": no pressure stun here (E4 only). Was: {if rand 0.3 ("crew_shock" crew_shock_time(2))}
		{if rand 0.015 ("robz_open_l") else rand 0.0228 ("robz_open_k") else rand 0.039 ("robz_open_s") else rand 0.0243 ("robz_open_l")}
	; 2026-12-10 owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging tracks and gun from longer ranges" (point 4, worker G):
	;   far bands op_b5 / op_b6 by shell class, table in ie/robz_frag.inc. Was: else tagged "op_b5" (nothing 0.9775)
	;   {if rand 0.0075 ("robz_open_s") else rand 0.0151 ("robz_open_l")}
	else tagged "op_b5" ("robz_frag_open_far_e1")
	else tagged "op_b6" ("robz_frag_open_far_e1")
	}
)

; ---- the wound ----
; robz_open_wound: THE one call for every wound outcome of this file. W6 (crew injuries, plan A1) takes it over and
;   replaces the body; the callers stay. Level by tag (ow_k killed, ow_s serious, ow_l light), seat by %place.
; STAND-IN until W6 exists (2026-11-30), the smallest honest use of what the mod does to crews today:
;   killed  -> kill_crew of that seat (as the pierce rows of tank.inc do) and a report line
;   serious -> no wound state exists: the whole vehicle is stunned 3 s (define crew_shock) and a report line
;   light   -> a report line only
;   An empty seat gets nothing (no report).
(define "robz_open_wound"
	{if crew_in_place "%place"
		{if tagged "ow_k"
			{kill_crew "%place"}
			{damage_report "crew" "<c(FF1F00)>Near burst: a crew man killed<c(FFFFFF)>"}
			else tagged "ow_s"
			("crew_shock" crew_shock_time(3))
			{damage_report "crew" "<c(FF8C00)>Near burst: a crew man badly hurt<c(FFFFFF)>"}
			else tagged "ow_l"
			{damage_report "crew" "<c(FFFF00)>Near burst: a crew man lightly hurt<c(FFFFFF)>"}
		}
	}
)

; ---- the roll, once per burst ----
; ALERT robz_open_double_roll (2026-11-30): the roll found no burst state (op_on): a second roll ran for one burst,
;   for example a unit in two class blocks. No outcome. Costs nothing on the normal path.
; ALERT robz_open_dead_vehicle (2026-11-30): the vehicle was knocked out between the first layer of the burst and
;   the roll (a later layer or another burst within 0.05 s). No roll. Costs one tag test per roll.
; ALERT robz_open_evac_with_crew (2026-11-30): the evacuated state ex_evac is set while the vehicle is operatable
;   (a man is seated): the operatable on event did not clear it. No roll; the tag is removed.
; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): body as a define, used by the handler below and by
;   safety_open_inside.inc; oi_lock (inside rule took this burst) gives no outside outcome. Was: the body in the handler.
(define "robz_open_roll_body"
	; 2026-12-10 owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging tracks and gun from longer ranges" (point 4, worker G):
	;   ALERT robz_open_far_band_gap, see the file header. Was: none.
	{if tagged "op_on"
		{if not tagged "op_e3"
			{if not tagged "op_b1" {if not tagged "op_b2" {if not tagged "op_b3" {if not tagged "op_b4" {if not tagged "op_b5" {if not tagged "op_b6"
				{con "ROBZ-ALERT robz_open_far_band_gap: an exposed crew reached the roll with no band tag op_b1 to op_b6, no outcome, in safety_open.inc robz_open_roll"}
			}}}}}}
		}
	}
	{if not tagged "op_on"
		{con "ROBZ-ALERT robz_open_double_roll: a second exposure roll ran for one burst, no outcome, in safety_open.inc robz_open_roll"}
		else tagged "destroyed"
		{con "ROBZ-ALERT robz_open_dead_vehicle: the vehicle was knocked out before the exposure roll, no roll, in safety_open.inc robz_open_roll"}
		else tagged "oi_lock"
		else tagged "op_e3"
		{if operatable
			{con "ROBZ-ALERT robz_open_evac_with_crew: evacuated state set on a crewed vehicle, state cleared, in safety_open.inc robz_open_roll"}
			{tags remove "ex_evac"}
			else
			{call "robz_fire_contents"}	; E3: the contents roll of plan A9.3 lives in safety_fire.inc (W7)
		}
		else tagged "op_e4" ("robz_open_e4")
		else tagged "op_e2" ("robz_open_e2")
		else tagged "op_e1" ("robz_open_e1")
	}
	; 2026-12-10 owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging tracks and gun from longer ranges" (point 4, worker G): also op_b6 and the class tags op_c1..op_c3.
	;   Was: {tags remove "op_on op_e1 op_e2 op_e3 op_e4 op_b1 op_b2 op_b3 op_b4 op_b5"}
	{tags remove "op_on op_e1 op_e2 op_e3 op_e4 op_b1 op_b2 op_b3 op_b4 op_b5 op_b6 op_c1 op_c2 op_c3"}
)
{on "robz_open_roll" ("robz_open_roll_body")}

; robz_open_pick: the seat of the man hit (plan A9.4): E4 any seat, E2 the man at the door [I: driver or
;   commander], E1 the man turned out (gunner2).
; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): body as a define (see robz_open_roll_body). Was: the body in the handler.
(define "robz_open_pick_body"
	{if tagged "op_e4"
		{if rand 0.2 ("robz_open_wound" place(gunner))
			else rand 0.25 ("robz_open_wound" place(charger))
			else rand 0.3333 ("robz_open_wound" place(commander))
			else rand 0.5 ("robz_open_wound" place(driver))
			; 2026-12-31: the fifth share is split between gunner2, gunner1 and gunner3, whoever is there (robz_crew_more, safety_spall.inc). Was: gunner2 alone
			else crew_in_place "gunner1"
			{if crew_in_place "gunner3"
				{if rand 0.3333 ("robz_open_wound" place(gunner2)) else rand 0.5 ("robz_open_wound" place(gunner1)) else ("robz_open_wound" place(gunner3))}
				else rand 0.5 ("robz_open_wound" place(gunner1))
				else ("robz_open_wound" place(gunner2))
			}
			else crew_in_place "gunner3"
			{if rand 0.5 ("robz_open_wound" place(gunner3)) else ("robz_open_wound" place(gunner2))}
			else ("robz_open_wound" place(gunner2))
		}
		else tagged "op_e2"
		{if rand 0.5 ("robz_open_wound" place(driver))
			else ("robz_open_wound" place(commander))
		}
		else ("robz_open_wound" place(gunner2))
	}
	{tags remove "ow_k ow_s ow_l"}
)
{on "robz_open_pick" ("robz_open_pick_body")}

; =====================================================================================================================
; robz_frag.inc - long-range shell fragments: a chance on open crews, tracks and the gun, by shell class and band
; =====================================================================================================================
; 2026-12-10 owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging
;   tracks and gun from longer ranges" (plan notes/robz-heavy-he-mines-shrapnel-plan.md point 4, build step 4 G).
; 2026-12-10 owner addition ("Do all of it"): close the gap between 2.5 m and about 12 m for the 203+ class: in the
;   close band a track break chance and a fittings break chance of 0.12 a burst; gc_he150 0.06 in its own close band.
; New file, was: none. Defines only. Included by entity.set right after robz_redblack.inc, before vehicle.inc,
;   car.inc, tank.inc and cannon.inc, which call these defines. Every chance is [I]; nothing here has run in the game.
;
; ---- what the player sees -------------------------------------------------------------------------------------------
;   A heavy shell bursting 5 to 40 m away can still hurt a man in an open-topped vehicle, break a track (red, the
;   crew can repair it) or damage the gun (red). Fragments never destroy a part (never black). A track is only
;   torn for good by the direct-hit and mine rules, as before.
;
; ---- shell class (the GUN tag of a fired shell; the ammo tag only for mines, charges, grenades) ----------------------
;   class  tag        guns                      fallback when no tag (mod guns, bombs, scripted blasts)
;   c3     gc_he203   180 mm and up, 28/32 cm   energy at the volume over 17.5 (only a 203+ core reaches it)
;   c2     gc_he150   149-170 mm                energy at the volume over 10.6 (a 150 core; no smaller shell does)
;   c1     gc_he105   105-128 mm                none
;   c0     no tag     below 105 mm              -
;   Mines (stuff mine_heavy, mine_light) are left to robz_mine.inc: no part roll here.
;
; ---- bands by the blast energy at the part (min_energy is strictly greater), highest layer of the burst wins ---------
;   band   energy at the part        layer of the burst                    who rolls
;   core   c3 over 19, c2 over 3.5   the anti-tank core                    nobody here (points 1 and 2)
;   close  over 1.5 up to the core   c3, c2 only: the anti-apc layer       track and fittings (owner addition)
;   b5     over 0.1 up to 1.5        the 1.5 ring and its fade             track, fittings; crew band op_b5
;   b6     0.02 up to 0.1            the 0.1 ring                          track, fittings; crew band op_b6
;   c1 and c0 have no close band: every layer over 0.1 counts as b5 (table "ring 0.1+").
;   A close layer that comes while the direct-hit mark rz_dh is set (same shell, point 1) counts as core: no roll.
;
; ---- one roll per burst per vehicle ----------------------------------------------------------------------------------
;   robz_frag_part (the first line of {on blast}, which runs once per part and layer) marks which track and the gun
;   were reached and in which band; one {delay 0.5} restarts with every part and layer (the blast front runs at
;   15 m/s, 0.5 s covers 7.5 m of vehicle), then robz_frag_roll_body rolls ONE track chance and ONE fittings chance.
;   Fittings = gun, mantlet and sight; the sight has no engine part, so a fittings hit breaks the part "gun" (red).
;   The open crew far roll runs in safety_open.inc (bands op_b5, op_b6) with the crew table below.
;
; ---- tags (entity tags only, no flag name) --------------------------------------------------------------------------
;   rf_on rf_tl rf_tr rf_w0..rf_w3 rf_t0..rf_t3 rf_g0..rf_g3 rf_c1..rf_c3   scratch of one burst (parts), removed by the roll
;   op_c1..op_c3                                               scratch of one burst (crew), removed by safety_open.inc
;   Read only: destroyed, rz_dh (direct-hit mark of point 1, set elsewhere).
;
; ---- alerts ---------------------------------------------------------------------------------------------------------
; ALERT robz_he_class_by_energy: a burst with no class tag on the gun gave over 17.5 (taken as c3) or over 10.6
;   (taken as c2) at the vehicle: a mod gun, an aircraft bomb or a scripted blast without the tag. Once per burst
;   and caller. Costs nothing on tagged shells.
; ALERT robz_frag_class_unknown: the gun carries two class tags (the larger is taken), or a gc_he105 gun gave over
;   12 at a volume (more than any 105-128 core): the tag is wrong. Costs one or two stuff tests on tagged shells.
; ALERT robz_frag_part_unknown: a blast reached a track-named volume (track, trackl, trackr, tracklright) whose
;   part is neither trackleft nor trackright, or the roll found no part of the name it marked; no break.
; ALERT robz_frag_double_roll: the part roll ran without a burst mark: a second roll for one burst (the unit is in
;   two blocks that both call robz_frag_part). No outcome.
; =====================================================================================================================

; =====================================================================================================================
; TUNING TABLE (all [I], plan point 4 table (d) and the owner addition of 2026-12-10). Change the numbers here only.
; =====================================================================================================================
;   class  band    track break  fittings break   open crew wound (E4 open top; door x0.3, commander out x0.15)
;   c3     close   0.12         0.12             - (closer crew bands op_b1..op_b4 of safety_open.inc)
;   c3     b5      0.05         0.05             0.25
;   c3     b6      0.02         0.02             0.10
;   c2     close   0.06         0.06             -
;   c2     b5      0.03         0.03             0.15
;   c2     b6      0.01         0.01             0.06
;   c1     b5, b6  0.01         0.01             0.06
;   c0     b5, b6  0            0                0.03
;   Tyres (2026-12-22 (job sumfix)): b5 c3 0.10, c2 0.06, c1 0.03; b6 0.03, 0.02, 0.01; c0 0. Was: none
;   Crew wound split (one roll per open position, the seat is picked by robz_open_pick): killed 0.15, badly hurt
;   0.30, lightly hurt 0.55 of the chance [I]. The chain numbers below are those shares made conditional.

; robz_frag_track_table: ONE track roll per burst, highest band of the track
(define "robz_frag_track_table"
	{if tagged "rf_t0"	; core or direct hit: no fragment roll
		else tagged "rf_t1"	; close
		{if tagged "rf_c3" {if rand 0.12 ("robz_frag_track_hit")}
			else tagged "rf_c2" {if rand 0.06 ("robz_frag_track_hit")}
		}
		else tagged "rf_t2"	; b5
		{if tagged "rf_c3" {if rand 0.05 ("robz_frag_track_hit")}
			else tagged "rf_c2" {if rand 0.03 ("robz_frag_track_hit")}
			else tagged "rf_c1" {if rand 0.01 ("robz_frag_track_hit")}
		}
		else tagged "rf_t3"	; b6
		{if tagged "rf_c3" {if rand 0.02 ("robz_frag_track_hit")}
			else tagged "rf_c2" {if rand 0.01 ("robz_frag_track_hit")}
			else tagged "rf_c1" {if rand 0.01 ("robz_frag_track_hit")}
		}
	}
)

; robz_frag_fit_table: ONE fittings roll per burst (gun, mantlet, sight), highest band of the gun
(define "robz_frag_fit_table"
	{if tagged "rf_g0"	; core or direct hit: no fragment roll
		else tagged "rf_g1"	; close
		{if tagged "rf_c3" {if rand 0.12 ("robz_frag_break" p(gun) n(Gun))}
			else tagged "rf_c2" {if rand 0.06 ("robz_frag_break" p(gun) n(Gun))}
		}
		else tagged "rf_g2"	; b5
		{if tagged "rf_c3" {if rand 0.05 ("robz_frag_break" p(gun) n(Gun))}
			else tagged "rf_c2" {if rand 0.03 ("robz_frag_break" p(gun) n(Gun))}
			else tagged "rf_c1" {if rand 0.01 ("robz_frag_break" p(gun) n(Gun))}
		}
		else tagged "rf_g3"	; b6
		{if tagged "rf_c3" {if rand 0.02 ("robz_frag_break" p(gun) n(Gun))}
			else tagged "rf_c2" {if rand 0.01 ("robz_frag_break" p(gun) n(Gun))}
			else tagged "rf_c1" {if rand 0.01 ("robz_frag_break" p(gun) n(Gun))}
		}
	}
)

; robz_frag_wheel_table: ONE tyre roll per burst, highest band of the wheels. 2026-12-22 (job sumfix), owner: "Tires and tracks should have a much higher chance in the far damage". Was: none
(define "robz_frag_wheel_table"
	{if tagged "rf_w0"	; core or direct hit: no fragment roll
		else tagged "rf_w1"	; close
		else tagged "rf_w2"	; b5
		{if tagged "rf_c3" {if rand 0.10 ("robz_frag_break" p(wheel) n(Wheels))}
			else tagged "rf_c2" {if rand 0.06 ("robz_frag_break" p(wheel) n(Wheels))}
			else tagged "rf_c1" {if rand 0.03 ("robz_frag_break" p(wheel) n(Wheels))}
		}
		else tagged "rf_w3"	; b6
		{if tagged "rf_c3" {if rand 0.03 ("robz_frag_break" p(wheel) n(Wheels))}
			else tagged "rf_c2" {if rand 0.02 ("robz_frag_break" p(wheel) n(Wheels))}
			else tagged "rf_c1" {if rand 0.01 ("robz_frag_break" p(wheel) n(Wheels))}
		}
	}
)

; robz_frag_open_chain: one wound roll; k, s, l = killed, badly hurt, lightly hurt, each conditional on the one before.
;   robz_open_k / _s / _l are defined in tank/safeties/safety_open.inc (expanded where this is used).
(define "robz_frag_open_chain"
	{if rand %k ("robz_open_k") else rand %s ("robz_open_s") else rand %l ("robz_open_l")}
)

; robz_frag_open_far_e4: E4 open top, fragments 1.0. Band op_b5 or op_b6 of safety_open.inc, class op_c1..op_c3.
(define "robz_frag_open_far_e4"
	{if tagged "op_b5"
		{if tagged "op_c3" ("robz_frag_open_chain" k(0.0375) s(0.0779) l(0.1549))	; 0.25
			else tagged "op_c2" ("robz_frag_open_chain" k(0.0225) s(0.046) l(0.0885))	; 0.15
			else tagged "op_c1" ("robz_frag_open_chain" k(0.009) s(0.0182) l(0.0339))	; 0.06
			else ("robz_frag_open_chain" k(0.0045) s(0.009) l(0.0167))	; 0.03
		}
		else tagged "op_b6"
		{if tagged "op_c3" ("robz_frag_open_chain" k(0.015) s(0.0305) l(0.0576))	; 0.10
			else tagged "op_c2" ("robz_frag_open_chain" k(0.009) s(0.0182) l(0.0339))	; 0.06
			else tagged "op_c1" ("robz_frag_open_chain" k(0.009) s(0.0182) l(0.0339))	; 0.06
			else ("robz_frag_open_chain" k(0.0045) s(0.009) l(0.0167))	; 0.03
		}
	}
)

; robz_frag_open_far_e2: E2 man in the door, fragments 0.3
(define "robz_frag_open_far_e2"
	{if tagged "op_b5"
		{if tagged "op_c3" ("robz_frag_open_chain" k(0.0112) s(0.0228) l(0.0427))	; 0.075
			else tagged "op_c2" ("robz_frag_open_chain" k(0.0067) s(0.0136) l(0.0253))	; 0.045
			else tagged "op_c1" ("robz_frag_open_chain" k(0.0027) s(0.0054) l(0.01))	; 0.018
			else ("robz_frag_open_chain" k(0.0013) s(0.0027) l(0.005))	; 0.009
		}
		else tagged "op_b6"
		{if tagged "op_c3" ("robz_frag_open_chain" k(0.0045) s(0.009) l(0.0167))	; 0.03
			else tagged "op_c2" ("robz_frag_open_chain" k(0.0027) s(0.0054) l(0.01))	; 0.018
			else tagged "op_c1" ("robz_frag_open_chain" k(0.0027) s(0.0054) l(0.01))	; 0.018
			else ("robz_frag_open_chain" k(0.0013) s(0.0027) l(0.005))	; 0.009
		}
	}
)

; robz_frag_open_far_e1: E1 commander turned out, fragments 0.15
(define "robz_frag_open_far_e1"
	{if tagged "op_b5"
		{if tagged "op_c3" ("robz_frag_open_chain" k(0.0056) s(0.0113) l(0.021))	; 0.0375
			else tagged "op_c2" ("robz_frag_open_chain" k(0.0034) s(0.0068) l(0.0125))	; 0.0225
			else tagged "op_c1" ("robz_frag_open_chain" k(0.0013) s(0.0027) l(0.005))	; 0.009
			else ("robz_frag_open_chain" k(0.0007) s(0.0014) l(0.0025))	; 0.0045
		}
		else tagged "op_b6"
		{if tagged "op_c3" ("robz_frag_open_chain" k(0.0022) s(0.0045) l(0.0083))	; 0.015
			else tagged "op_c2" ("robz_frag_open_chain" k(0.0013) s(0.0027) l(0.005))	; 0.009
			else tagged "op_c1" ("robz_frag_open_chain" k(0.0013) s(0.0027) l(0.005))	; 0.009
			else ("robz_frag_open_chain" k(0.0007) s(0.0014) l(0.0025))	; 0.0045
		}
	}
)
; ---- end of the tuning table ----------------------------------------------------------------------------------------

; robz_frag_class: the shell class of this layer, added to the burst tags c3 / c2 / c1 (highest kept by the readers).
;   w = the caller, for the alert text. Called in blast_hit (crew) and blast (parts) events.
(define "robz_frag_class"
	{if stuff "gc_he203"
		{tags add "%c3"}
		{if stuff "gc_he150"
			{con "ROBZ-ALERT robz_frag_class_unknown: the gun carries gc_he203 and gc_he150, taken as gc_he203, in robz_frag.inc robz_frag_class (%w)"}
			else stuff "gc_he105"
			{con "ROBZ-ALERT robz_frag_class_unknown: the gun carries gc_he203 and gc_he105, taken as gc_he203, in robz_frag.inc robz_frag_class (%w)"}
		}
		else stuff "gc_he150"
		{tags add "%c2"}
		{if stuff "gc_he105"
			{con "ROBZ-ALERT robz_frag_class_unknown: the gun carries gc_he150 and gc_he105, taken as gc_he150, in robz_frag.inc robz_frag_class (%w)"}
		}
		else stuff "gc_he105"
		{tags add "%c1"}
		{if min_energy 12
			{con "ROBZ-ALERT robz_frag_class_unknown: a gc_he105 shell gave over 12 at a volume, more than any 105-128 core, check the gun tag, in robz_frag.inc robz_frag_class (%w)"}
		}
		else stuff "mine_heavy"	; mines: robz_mine.inc, class c0 here
		else stuff "mine_light"
		else stuff "throwable"	; 2026-12-22 owner: "Satchel charge can be changed, was mostly an issue about not damaging vehicles properly": a charge is no 150 or 203 mm shell, no class and no alert. Was: class by energy over 10.6
		else stuff "goliath"	; 2026-12-22 owner: "goliath not killing tank from behind/under t70 engine": the 100 kg charge is known by name, the 203 class from 9.5 energy, no alert. Was: class by energy over 10.6
		{if min_energy 9.5 {tags add "%c3"}}
		else min_energy 17.5
		{if not tagged "%c3"
			{con "ROBZ-ALERT robz_he_class_by_energy: a burst without a class tag gave over 17.5 at the vehicle, taken as gc_he203, in robz_frag.inc robz_frag_class (%w)"}
		}
		{tags add "%c3"}
		else min_energy 10.6
		{if not tagged "%c3"
			{if not tagged "%c2"
				{con "ROBZ-ALERT robz_he_class_by_energy: a burst without a class tag gave over 10.6 at the vehicle, taken as gc_he150, in robz_frag.inc robz_frag_class (%w)"}
			}
		}
		{tags add "%c2"}
	}
)

; robz_frag_band: the band of this layer at one part (track or gun); core, close, b5, b6 = the tag names to set.
(define "robz_frag_band"
	{tags add "rf_on"}
	{if tagged "rf_c3"
		{if min_energy 19 {tags add "%core"}
			else min_energy 1.5 {if tagged "rz_dh" {tags add "%core"} else {tags add "%close"}}
			else min_energy 0.1 {tags add "%b5"}
			else {tags add "%b6"}
		}
		else tagged "rf_c2"
		{if min_energy 3.5 {tags add "%core"}
			else min_energy 1.5 {if tagged "rz_dh" {tags add "%core"} else {tags add "%close"}}
			else min_energy 0.1 {tags add "%b5"}
			else {tags add "%b6"}
		}
		else
		{if min_energy 0.1 {tags add "%b5"} else {tags add "%b6"}}
	}
)

; robz_frag_part: the FIRST line of {on blast} (once per part and layer) of the tank class files, the car block and
;   the gun block (hooks listed in notes/robz-heavy-he-build-G.md). Marks the part and band, then the one roll.
(define "robz_frag_part"
	{if tagged "destroyed"
		else stuff "mine_heavy"
		else stuff "mine_light"
		else min_energy 0.02
		("robz_frag_class" c3(rf_c3) c2(rf_c2) c1(rf_c1) w(robz_frag_part))
		{if component "trackleft"
			{tags add "rf_tl"}
			("robz_frag_band" core(rf_t0) close(rf_t1) b5(rf_t2) b6(rf_t3))
			else component "trackright"
			{tags add "rf_tr"}
			("robz_frag_band" core(rf_t0) close(rf_t1) b5(rf_t2) b6(rf_t3))
			else component "wheel"	; 2026-12-22 (job sumfix). Was: none
			("robz_frag_band" core(rf_w0) close(rf_w1) b5(rf_w2) b6(rf_w3))
			else component "gun"
			("robz_frag_band" core(rf_g0) close(rf_g1) b5(rf_g2) b6(rf_g3))
			else volume "mantlet"
			("robz_frag_band" core(rf_g0) close(rf_g1) b5(rf_g2) b6(rf_g3))
			else volume "mantlet1"
			("robz_frag_band" core(rf_g0) close(rf_g1) b5(rf_g2) b6(rf_g3))
			else volume "mantlet_gun"
			("robz_frag_band" core(rf_g0) close(rf_g1) b5(rf_g2) b6(rf_g3))
			else volume "track"
			{con "ROBZ-ALERT robz_frag_part_unknown: a blast reached a volume named track whose part is neither trackleft nor trackright, no fragment roll, in robz_frag.inc robz_frag_part"}
			else volume "trackl"
			{con "ROBZ-ALERT robz_frag_part_unknown: a blast reached a volume named trackl whose part is neither trackleft nor trackright, no fragment roll, in robz_frag.inc robz_frag_part"}
			else volume "trackr"
			{con "ROBZ-ALERT robz_frag_part_unknown: a blast reached a volume named trackr whose part is neither trackleft nor trackright, no fragment roll, in robz_frag.inc robz_frag_part"}
			else volume "tracklright"
			{con "ROBZ-ALERT robz_frag_part_unknown: a blast reached a volume named tracklright whose part is neither trackleft nor trackright, no fragment roll, in robz_frag.inc robz_frag_part"}
		}
		{if tagged "rf_on"
			{delay 0.5 ("robz_frag_roll_body")}
		}
	}
)

; robz_frag_roll_body: the one roll of a burst (run by the delay above). Red only: robz_frag_break never destroys.
(define "robz_frag_roll_body"
	{if not tagged "rf_on"
		{con "ROBZ-ALERT robz_frag_double_roll: a fragment part roll ran without a burst mark, no outcome, in robz_frag.inc robz_frag_roll_body"}
		else tagged "destroyed"
		else
		("robz_frag_track_table")
		("robz_frag_wheel_table")
		("robz_frag_fit_table")
	}
	{tags remove "rf_on rf_tl rf_tr rf_w0 rf_w1 rf_w2 rf_w3 rf_t0 rf_t1 rf_t2 rf_t3 rf_g0 rf_g1 rf_g2 rf_g3 rf_c1 rf_c2 rf_c3"}
)

; robz_frag_track_hit: the track that was reached; both reached = either at 0.5.
(define "robz_frag_track_hit"
	{if tagged "rf_tl"
		{if tagged "rf_tr"
			{if rand 0.5 ("robz_frag_break" p(trackleft) n(Left Track)) else ("robz_frag_break" p(trackright) n(Right Track))}
			else
			("robz_frag_break" p(trackleft) n(Left Track))
		}
		else tagged "rf_tr"
		("robz_frag_break" p(trackright) n(Right Track))
	}
)

; robz_frag_break: breaks the named part p if it works (red); n = its name in the report line. A red or black part is left as it is: fragments never
;   make a part black (owner decision 5, 2026-12-10).
(define "robz_frag_break"
	{if work "%p" 1
		{components "%p" break}
		{damage_report "%p" "<c(FFFF00)>Shell Fragments: %n Damaged<c(FFFFFF)>"}
		else broken "%p" 1
		else destroyed "%p" 1
		else
		{con "ROBZ-ALERT robz_frag_part_unknown: the fragment roll found no part %p on this vehicle, no break, in robz_frag.inc robz_frag_break"}
	}
)

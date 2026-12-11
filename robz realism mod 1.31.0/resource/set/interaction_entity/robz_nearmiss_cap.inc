;=====================================================================================================================
; robz_nearmiss_cap.inc - near misses of the 203+ and 150 class: chance of degradation per component, wreck guards
;=====================================================================================================================
; 2026-12-10 owner: "Near misses of super large (203+) should cause extensive damage to vehicles of all types, but not
;   cause them to explode or get wrecked immeidatly. Be realistic"
; 2026-12-11 owner: "The near misses do sound harsh. It should be more by chance of degredation" (round 2, worker H).
;   Was (2026-12-10): sure class effects (engine, gun, tracks, tyres killed by band) and sure wear pool steps
;   (c3 6/5/4/2/1, c2 4/3/2/1, cap 9 then 10), which made the 2nd near miss a sure kill of guns, light armour, t70.
; 2026-12-11 owner: "Now it seems a bit too weak with the degredation" (round 3): higher chances, band factors
;   1/0.9/0.8/0.6/0.4 all hard steps, 150 class 0.75 without tracks, more parts per tank group. Was (round 2):
;   bands 1/0.85/0.7/0.45/0.2 (close = soft worn step), 150 class 0.65, lower table (see the build note).
; 2026-12-11 owner: "Tires and tracks should have a much higher chance in the far damage": round 4, tyres (wheel)
;   and tracks use their own band row 1/1/0.95/0.85/0.7 and class factors (150 class: tyres 0.85, tracks 0.4,
;   the 150 class rolls tracks again); chances at c3 k1: soft wheel 0.85, gun wheel 0.9,
;   lt tracks 0.55 each wheel 0.7, md tracks 0.4 each, hv tracks 0.3 each.
;   A broken track or flat tyre immobilises, never kills (sim: running gear rolls at chance 1, 3 bursts, 0 dead).
;   Was (round 3): running gear on the common band row 1/0.9/0.8/0.6/0.4, 150 class 0.75 and no 150 track roll,
;   soft wheel 0.7, gun wheel 0.8, lt tracks 0.4 each wheel 0.55, md tracks 0.45 each, hv tracks 0.3 each.
; 2026-12-11 owner: "Now it seems a bit too weak with the degredation": round 3 figures were tuned on a simulator that
;   rolled twice; chances raised so one roll gives the table the owner was shown (round 4b). Every chance except
;   tyres and tracks is now 1-(1-p)^2 of table x band x class (crew per seat too),
;   the hull roll also x soft 1, gun 1.06, lt 1, md 1, hv 1,
;   cap 0.95. Tyres and tracks as round 4. Was (round 4): one roll at p = table x band x class, e.g. truck
;   hull at k1 0.7 (now 0.91), close 0.28 (now 0.48); md hull k1 0.22 (now 0.39); hv hull k1 0.09 (now 0.17).
; Plan: notes/robz-heavy-he-mines-shrapnel-plan.md point 2. Build note: notes/robz-heavy-he-build-H.md (worker H).
; New file. entity.set: (include "robz_nearmiss_cap.inc") right after (include "cannon.inc"), before robz_karl.inc:
;   its {"vehicle"} block is then above every car, tank and gun block, so its overloads gate their blast rows.
; Burst mark, bands and window: robz_nearmiss.inc (defines). Every number [I]; nothing here has run in the game [T].
;
; ---- gate (block {"vehicle"} below) ----------------------------------------------------------------------------------
;   blast_hit (overload) first marks the layer (robz_nm_layer). While a near-miss window is open (rz_nm) and the
;   blast is no direct hit (nm_dh rz_dh sg_bh sg_dh bh_hit), no mine and no bullet, the events blast_hit, blast,
;   break_armor and break_armor_again of every lower block do NOT run (no {inherited}). Gated that way, on a near
;   miss only: CD wear pool blast steps (safety_pool.inc blast_hit), tank.inc blast_hit (op_ open-top rows),
;   robz_asv.inc blast_hit, G fragment rows (robz_frag_part, every {on blast} caller), E side skirt and part rows
;   of tank_*.inc {on blast} and general_scripts_defines.inc break_armor (crew, body, tracks), car.inc and
;   cannon.inc blast and break rows, robz_gun_wear.inc gun pool steps. The roll below is the only near-miss damage.
;   The part the engine breaks right after a gated break_armor is mended at once (nm_mend 0.1 s, the break
;   overload below; the hull hold of CD robz_pool_floor_hold works the same way), so no break rows run either.
;   Any other blast on the same vehicle inside the 1.2 s window is gated too (a salvo counts as one near miss, the
;   nearest layer sets the band) [I].
;   Death events inside the window: explosion held on the first near miss, a quiet wreck (robz_nx_burnout, tag
;   rz_nm_q) on later ones; mp_destroy, destroy_energy_overload, robz_nx_burnout, robz_pool_ko held on the first
;   near miss (no rz_nm_1), let through later (rz_nm_q). A held call adds rz_nm_kb (robz_nm_end, robz_nearmiss.inc).
;
; ---- TUNING BLOCK [I]: chance of degradation per component, one roll each per near miss ----------------------------
;   chance = table value (c3 = 203 class, band k1) x band factor x class factor
;   band factor: k1 1, k2 0.9, k3 0.8, cle 0.6, cl 0.4   (cle = close band with a layer over 10)
;   class factor: c3 1, c2 (150 class) 0.75
;   one step: every band hard (working -> red -> black). The soft step (worn nmw_<part>) is kept for tuning, unused.
;   running gear (wheel, trackleft, trackright): own band row k1 1, k2 1, k3 0.95, cle 0.85, cl 0.7
;   and own class factor c2: tyres 0.85, tracks 0.4 (splinters reach running gear far out; engine,
;   turret and gun need a close burst) [I]. A broken track or flat tyre is a degradation step, never a kill.
;   group  hull  crew   part chances at c3 k1 (crew = each seat)
;   soft  0.7   0.3    engine 0.75, wheel 0.85, cabin 0.7, bodyback 0.7, fuel 0.5, gun 0.5
;   gun   0.6   0      gun 0.85, wheel 0.9, shield 0.9
;   lt    0.38  0.15   engine 0.55, transmission 0.45, trackleft 0.55, trackright 0.55, wheel 0.7, turret 0.45, gun 0.45, mantlet 0.3
;   md    0.22  0.08   engine 0.5, transmission 0.4, trackleft 0.4, trackright 0.4, turret 0.4, gun 0.35, turret_drive 0.3, vertical_drive 0.25
;   hv    0.09  0.04   engine 0.35, transmission 0.3, trackleft 0.3, trackright 0.3, turret 0.25, gun 0.2, turret_drive 0.2, vertical_drive 0.15
;   groups: soft = block car (cars, trucks); gun = block cannon (towed guns); in block tank: lt = armored_car
;   (armoured cars, half-tracks) or light; hv = heavy; md = the rest. A part the vehicle lacks is skipped.
;   hull: the 1st success strains it (tag nm_hull, a report); a later success on a later near miss (rz_nm_1) is the
;   knock-out: soft = quiet wreck (destroy_energy_overload), gun = explosion event (quiet by the guard),
;   lt md hv = robz_pool_ko (crew bails, then dead). So a first near miss never knocks out; by the 3rd near miss
;   the knock-out share is about 3p^2(1-p)+p^3 (p = hull chance of that band) [I].
;
; ---- tags ---------------------------------------------------------------------------------------------------------
;   nmw_<part>  worn by a soft step (permanent)   nm_hull  hull strained (permanent)   nm_mend  engine break held
;=====================================================================================================================

; robz_nm_deg_h: hard step of part p (n = report name): red when it works, black when red (robz_nm_break).
(define "robz_nm_deg_h"
	{tags remove "nmw_%p"}
	("robz_nm_break" p(%p) n(%n))
)
; robz_nm_deg_s: soft step: working -> worn (nmw_<p>) -> red -> black.
(define "robz_nm_deg_s"
	{if work "%p" 1
		{if tagged "nmw_%p"
			{tags remove "nmw_%p"}
			("robz_nm_break" p(%p) n(%n))
			else
			{tags add "nmw_%p"}
			{damage_report "%p" "<c(FFFF00)>Near Miss: %n Worn<c(FFFFFF)>"}
		}
		else
		("robz_nm_break" p(%p) n(%n))
	}
)
; robz_nm_hull_soft: hull roll success of group soft (strain, or the knock-out on a later near miss).
(define "robz_nm_hull_soft"
	{if tagged "nm_hull"
		{if tagged "rz_nm_1"
			{damage_report "body" "<c(FF1F00)>Near Miss: Knocked Out<c(FFFFFF)>"}
			{if able "exploded" else {tags add "energy_overload"} {call "destroy_energy_overload"}}
		}
		else
		{tags add "nm_hull"}
		{damage_report "body" "<c(FFFF00)>Near Miss: Hull Strained<c(FFFFFF)>"}
	}
)
; robz_nm_hull_gun: hull roll success of group gun (strain, or the knock-out on a later near miss).
(define "robz_nm_hull_gun"
	{if tagged "nm_hull"
		{if tagged "rz_nm_1"
			{damage_report "body" "<c(FF1F00)>Near Miss: Knocked Out<c(FFFFFF)>"}
			{call "explosion"}	; guard above: a later near miss turns it into the quiet wreck (robz_nx_burnout)
		}
		else
		{tags add "nm_hull"}
		{damage_report "body" "<c(FFFF00)>Near Miss: Hull Strained<c(FFFFFF)>"}
	}
)
; robz_nm_hull_lt: hull roll success of group lt (strain, or the knock-out on a later near miss).
(define "robz_nm_hull_lt"
	{if tagged "nm_hull"
		{if tagged "rz_nm_1"
			{damage_report "body" "<c(FF1F00)>Near Miss: Knocked Out<c(FFFFFF)>"}
			{call "robz_pool_ko"}
		}
		else
		{tags add "nm_hull"}
		{damage_report "body" "<c(FFFF00)>Near Miss: Hull Strained<c(FFFFFF)>"}
	}
)
; robz_nm_hull_md: hull roll success of group md (strain, or the knock-out on a later near miss).
(define "robz_nm_hull_md"
	{if tagged "nm_hull"
		{if tagged "rz_nm_1"
			{damage_report "body" "<c(FF1F00)>Near Miss: Knocked Out<c(FFFFFF)>"}
			{call "robz_pool_ko"}
		}
		else
		{tags add "nm_hull"}
		{damage_report "body" "<c(FFFF00)>Near Miss: Hull Strained<c(FFFFFF)>"}
	}
)
; robz_nm_hull_hv: hull roll success of group hv (strain, or the knock-out on a later near miss).
(define "robz_nm_hull_hv"
	{if tagged "nm_hull"
		{if tagged "rz_nm_1"
			{damage_report "body" "<c(FF1F00)>Near Miss: Knocked Out<c(FFFFFF)>"}
			{call "robz_pool_ko"}
		}
		else
		{tags add "nm_hull"}
		{damage_report "body" "<c(FFFF00)>Near Miss: Hull Strained<c(FFFFFF)>"}
	}
)
; robz_nm_roll_soft: the rolls of group soft by class and band (generated, wave27/H/r4/gen_cap.js).
(define "robz_nm_roll_soft"
	{if tagged "nm_c3"
		{if tagged "nm_k1"
			{if rand 0.94 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.85 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.91 ("robz_nm_deg_h" p(cabin) n(Cab))}
			{if rand 0.91 ("robz_nm_deg_h" p(bodyback) n(Cargo Bed))}
			{if rand 0.75 ("robz_nm_deg_h" p(fuel) n(Fuel Tank))}
			{if rand 0.75 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.91 ("robz_nm_hull_soft")}
			("robz_nm_crew" k(0.51))
		else tagged "nm_k2"
			{if rand 0.89 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.85 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.86 ("robz_nm_deg_h" p(cabin) n(Cab))}
			{if rand 0.86 ("robz_nm_deg_h" p(bodyback) n(Cargo Bed))}
			{if rand 0.70 ("robz_nm_deg_h" p(fuel) n(Fuel Tank))}
			{if rand 0.70 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.86 ("robz_nm_hull_soft")}
			("robz_nm_crew" k(0.47))
		else tagged "nm_k3"
			{if rand 0.84 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.81 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.81 ("robz_nm_deg_h" p(cabin) n(Cab))}
			{if rand 0.81 ("robz_nm_deg_h" p(bodyback) n(Cargo Bed))}
			{if rand 0.64 ("robz_nm_deg_h" p(fuel) n(Fuel Tank))}
			{if rand 0.64 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.81 ("robz_nm_hull_soft")}
			("robz_nm_crew" k(0.42))
		else tagged "nm_cl"
		{if tagged "nm_e10"	; close band, a layer over 10
			{if rand 0.70 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.72 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.66 ("robz_nm_deg_h" p(cabin) n(Cab))}
			{if rand 0.66 ("robz_nm_deg_h" p(bodyback) n(Cargo Bed))}
			{if rand 0.51 ("robz_nm_deg_h" p(fuel) n(Fuel Tank))}
			{if rand 0.51 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.66 ("robz_nm_hull_soft")}
			("robz_nm_crew" k(0.33))
			else
			{if rand 0.51 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.60 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.48 ("robz_nm_deg_h" p(cabin) n(Cab))}
			{if rand 0.48 ("robz_nm_deg_h" p(bodyback) n(Cargo Bed))}
			{if rand 0.36 ("robz_nm_deg_h" p(fuel) n(Fuel Tank))}
			{if rand 0.36 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.48 ("robz_nm_hull_soft")}
			("robz_nm_crew" k(0.23))
		}
		}
	else tagged "nm_c2"
		{if tagged "nm_k1"
			{if rand 0.81 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.72 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.77 ("robz_nm_deg_h" p(cabin) n(Cab))}
			{if rand 0.77 ("robz_nm_deg_h" p(bodyback) n(Cargo Bed))}
			{if rand 0.61 ("robz_nm_deg_h" p(fuel) n(Fuel Tank))}
			{if rand 0.61 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.77 ("robz_nm_hull_soft")}
			("robz_nm_crew" k(0.40))
		else tagged "nm_k2"
			{if rand 0.76 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.72 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.72 ("robz_nm_deg_h" p(cabin) n(Cab))}
			{if rand 0.72 ("robz_nm_deg_h" p(bodyback) n(Cargo Bed))}
			{if rand 0.56 ("robz_nm_deg_h" p(fuel) n(Fuel Tank))}
			{if rand 0.56 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.72 ("robz_nm_hull_soft")}
			("robz_nm_crew" k(0.36))
		else tagged "nm_k3"
			{if rand 0.70 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.69 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.66 ("robz_nm_deg_h" p(cabin) n(Cab))}
			{if rand 0.66 ("robz_nm_deg_h" p(bodyback) n(Cargo Bed))}
			{if rand 0.51 ("robz_nm_deg_h" p(fuel) n(Fuel Tank))}
			{if rand 0.51 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.66 ("robz_nm_hull_soft")}
			("robz_nm_crew" k(0.33))
		else tagged "nm_cl"
			{if rand 0.40 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.51 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.38 ("robz_nm_deg_h" p(cabin) n(Cab))}
			{if rand 0.38 ("robz_nm_deg_h" p(bodyback) n(Cargo Bed))}
			{if rand 0.28 ("robz_nm_deg_h" p(fuel) n(Fuel Tank))}
			{if rand 0.28 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.38 ("robz_nm_hull_soft")}
			("robz_nm_crew" k(0.17))
		}
	}
)
; robz_nm_roll_gun: the rolls of group gun by class and band (generated, wave27/H/r4/gen_cap.js).
; 2026-12-11 owner: "Fix all of these as suggested." (cannon review 4, G1): owner "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": the 9 gun rows of this define call robz_cf_nm_gun (cannon.inc):
;   the first near miss leaves the gun red at most, a later one that sets it black ends the unit (robz_cf_black).
;   Only the cannon block below uses this define: cars, tanks and other vehicles are unchanged. A rerun of gen_cap.js
;   must keep this. Was: ("robz_nm_deg_h" p(gun) n(Gun)) in each of the 9 rows
(define "robz_nm_roll_gun"
	{if tagged "nm_c3"
		{if tagged "nm_k1"
			{if rand 0.98 ("robz_cf_nm_gun")}
			{if rand 0.90 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.99 ("robz_nm_deg_h" p(shield) n(Shield))}
			{if rand 0.89 ("robz_nm_hull_gun")}
		else tagged "nm_k2"
			{if rand 0.94 ("robz_cf_nm_gun")}
			{if rand 0.90 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.96 ("robz_nm_deg_h" p(shield) n(Shield))}
			{if rand 0.84 ("robz_nm_hull_gun")}
		else tagged "nm_k3"
			{if rand 0.90 ("robz_cf_nm_gun")}
			{if rand 0.86 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.92 ("robz_nm_deg_h" p(shield) n(Shield))}
			{if rand 0.77 ("robz_nm_hull_gun")}
		else tagged "nm_cl"
		{if tagged "nm_e10"	; close band, a layer over 10
			{if rand 0.76 ("robz_cf_nm_gun")}
			{if rand 0.77 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.79 ("robz_nm_deg_h" p(shield) n(Shield))}
			{if rand 0.63 ("robz_nm_hull_gun")}
			else
			{if rand 0.56 ("robz_cf_nm_gun")}
			{if rand 0.63 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.59 ("robz_nm_deg_h" p(shield) n(Shield))}
			{if rand 0.45 ("robz_nm_hull_gun")}
		}
		}
	else tagged "nm_c2"
		{if tagged "nm_k1"
			{if rand 0.87 ("robz_cf_nm_gun")}
			{if rand 0.77 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.89 ("robz_nm_deg_h" p(shield) n(Shield))}
			{if rand 0.74 ("robz_nm_hull_gun")}
		else tagged "nm_k2"
			{if rand 0.82 ("robz_cf_nm_gun")}
			{if rand 0.77 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.85 ("robz_nm_deg_h" p(shield) n(Shield))}
			{if rand 0.68 ("robz_nm_hull_gun")}
		else tagged "nm_k3"
			{if rand 0.76 ("robz_cf_nm_gun")}
			{if rand 0.73 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.79 ("robz_nm_deg_h" p(shield) n(Shield))}
			{if rand 0.63 ("robz_nm_hull_gun")}
		else tagged "nm_cl"
			{if rand 0.44 ("robz_cf_nm_gun")}
			{if rand 0.54 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.47 ("robz_nm_deg_h" p(shield) n(Shield))}
			{if rand 0.35 ("robz_nm_hull_gun")}
		}
	}
)
; robz_nm_roll_lt: the rolls of group lt by class and band (generated, wave27/H/r4/gen_cap.js).
(define "robz_nm_roll_lt"
	{if tagged "nm_c3"
		{if tagged "nm_k1"
			{if rand 0.80 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.70 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.55 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.55 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.70 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.70 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.70 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.51 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if rand 0.62 ("robz_nm_hull_lt")}
			("robz_nm_crew" k(0.28))
		else tagged "nm_k2"
			{if rand 0.74 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.65 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.55 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.55 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.70 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.65 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.65 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.47 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if rand 0.57 ("robz_nm_hull_lt")}
			("robz_nm_crew" k(0.25))
		else tagged "nm_k3"
			{if rand 0.69 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.59 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.52 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.52 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.66 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.59 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.59 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.42 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if rand 0.52 ("robz_nm_hull_lt")}
			("robz_nm_crew" k(0.23))
		else tagged "nm_cl"
		{if tagged "nm_e10"	; close band, a layer over 10
			{if rand 0.55 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.47 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.47 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.47 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.60 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.47 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.47 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.33 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if rand 0.40 ("robz_nm_hull_lt")}
			("robz_nm_crew" k(0.17))
			else
			{if rand 0.39 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.33 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.39 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.39 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.49 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.33 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.33 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.23 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if rand 0.28 ("robz_nm_hull_lt")}
			("robz_nm_crew" k(0.12))
		}
		}
	else tagged "nm_c2"
		{if tagged "nm_k1"
			{if rand 0.65 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.56 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.22 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.22 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.60 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.56 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.56 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.40 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if rand 0.49 ("robz_nm_hull_lt")}
			("robz_nm_crew" k(0.21))
		else tagged "nm_k2"
			{if rand 0.60 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.52 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.22 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.22 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.60 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.52 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.52 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.36 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if rand 0.45 ("robz_nm_hull_lt")}
			("robz_nm_crew" k(0.19))
		else tagged "nm_k3"
			{if rand 0.55 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.47 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.21 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.21 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.57 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.47 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.47 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.33 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if rand 0.40 ("robz_nm_hull_lt")}
			("robz_nm_crew" k(0.17))
		else tagged "nm_cl"
			{if rand 0.30 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.25 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.15 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.15 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.42 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.25 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.25 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.17 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if rand 0.22 ("robz_nm_hull_lt")}
			("robz_nm_crew" k(0.09))
		}
	}
)
; robz_nm_roll_md: the rolls of group md by class and band (generated, wave27/H/r4/gen_cap.js).
(define "robz_nm_roll_md"
	{if tagged "nm_c3"
		{if tagged "nm_k1"
			{if rand 0.75 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.64 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.40 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.40 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.64 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.58 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.51 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.44 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.39 ("robz_nm_hull_md")}
			("robz_nm_crew" k(0.15))
		else tagged "nm_k2"
			{if rand 0.70 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.59 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.40 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.40 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.59 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.53 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.47 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.40 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.36 ("robz_nm_hull_md")}
			("robz_nm_crew" k(0.14))
		else tagged "nm_k3"
			{if rand 0.64 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.54 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.38 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.38 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.54 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.48 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.42 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.36 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.32 ("robz_nm_hull_md")}
			("robz_nm_crew" k(0.12))
		else tagged "nm_cl"
		{if tagged "nm_e10"	; close band, a layer over 10
			{if rand 0.51 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.42 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.34 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.34 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.42 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.38 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.33 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.28 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.25 ("robz_nm_hull_md")}
			("robz_nm_crew" k(0.09))
			else
			{if rand 0.36 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.29 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.28 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.28 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.29 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.26 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.23 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.19 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.17 ("robz_nm_hull_md")}
			("robz_nm_crew" k(0.06))
		}
		}
	else tagged "nm_c2"
		{if tagged "nm_k1"
			{if rand 0.61 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.51 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.16 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.16 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.51 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.46 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.40 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.34 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.30 ("robz_nm_hull_md")}
			("robz_nm_crew" k(0.12))
		else tagged "nm_k2"
			{if rand 0.56 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.47 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.16 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.16 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.47 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.42 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.36 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.31 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.27 ("robz_nm_hull_md")}
			("robz_nm_crew" k(0.11))
		else tagged "nm_k3"
			{if rand 0.51 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.42 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.15 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.15 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.42 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.38 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.33 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.28 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.25 ("robz_nm_hull_md")}
			("robz_nm_crew" k(0.09))
		else tagged "nm_cl"
			{if rand 0.28 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.23 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.11 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.11 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.23 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.20 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.17 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.14 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.13 ("robz_nm_hull_md")}
			("robz_nm_crew" k(0.05))
		}
	}
)
; robz_nm_roll_hv: the rolls of group hv by class and band (generated, wave27/H/r4/gen_cap.js).
(define "robz_nm_roll_hv"
	{if tagged "nm_c3"
		{if tagged "nm_k1"
			{if rand 0.58 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.51 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.30 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.30 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.44 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.36 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.36 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.28 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.17 ("robz_nm_hull_hv")}
			("robz_nm_crew" k(0.08))
		else tagged "nm_k2"
			{if rand 0.53 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.47 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.30 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.30 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.40 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.33 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.33 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.25 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.16 ("robz_nm_hull_hv")}
			("robz_nm_crew" k(0.07))
		else tagged "nm_k3"
			{if rand 0.48 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.42 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.28 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.28 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.36 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.29 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.29 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.23 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.14 ("robz_nm_hull_hv")}
			("robz_nm_crew" k(0.06))
		else tagged "nm_cl"
		{if tagged "nm_e10"	; close band, a layer over 10
			{if rand 0.38 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.33 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.26 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.26 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.28 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.23 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.23 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.17 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.11 ("robz_nm_hull_hv")}
			("robz_nm_crew" k(0.05))
			else
			{if rand 0.26 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.23 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.21 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.21 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.19 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.15 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.15 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.12 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.07 ("robz_nm_hull_hv")}
			("robz_nm_crew" k(0.03))
		}
		}
	else tagged "nm_c2"
		{if tagged "nm_k1"
			{if rand 0.46 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.40 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.12 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.12 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.34 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.28 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.28 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.21 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.13 ("robz_nm_hull_hv")}
			("robz_nm_crew" k(0.06))
		else tagged "nm_k2"
			{if rand 0.42 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.36 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.12 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.12 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.31 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.25 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.25 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.19 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.12 ("robz_nm_hull_hv")}
			("robz_nm_crew" k(0.05))
		else tagged "nm_k3"
			{if rand 0.38 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.33 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.11 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.11 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.28 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.23 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.23 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.17 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.11 ("robz_nm_hull_hv")}
			("robz_nm_crew" k(0.05))
		else tagged "nm_cl"
			{if rand 0.20 ("robz_nm_deg_h" p(engine) n(Engine))}
			{if rand 0.17 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			{if rand 0.08 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
			{if rand 0.08 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			{if rand 0.14 ("robz_nm_deg_h" p(turret) n(Turret))}
			{if rand 0.12 ("robz_nm_deg_h" p(gun) n(Gun))}
			{if rand 0.12 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			{if rand 0.09 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			{if rand 0.05 ("robz_nm_hull_hv")}
			("robz_nm_crew" k(0.02))
		}
	}
)

;=====================================================================================================================
; GATE AND GUARDS (above every vehicle block)
;=====================================================================================================================
{"vehicle"
	{on blast_hit overload
		("robz_nm_layer")	; the burst mark (robz_nearmiss.inc), before the gate
		{if tagged "rz_nm"
			{if tagged "nm_dh" {inherited}
				else tagged "rz_dh" {inherited}
				else tagged "sg_bh" {inherited}
				else tagged "sg_dh" {inherited}
				else tagged "bh_hit" {inherited}
				else stuff "mine" {inherited}
				else stuff "mine_heavy" {inherited}
				else stuff "mine_light" {inherited}
				else stuff "bullet" {inherited}
			}
			else
			{inherited}
		}
	}
	{on blast overload
		{if tagged "rz_nm"
			{if tagged "nm_dh" {inherited}
				else tagged "rz_dh" {inherited}
				else tagged "sg_bh" {inherited}
				else tagged "sg_dh" {inherited}
				else tagged "bh_hit" {inherited}
				else stuff "mine" {inherited}
				else stuff "mine_heavy" {inherited}
				else stuff "mine_light" {inherited}
				else stuff "bullet" {inherited}
			}
			else
			{inherited}
		}
	}
	{on break_armor overload
		{if tagged "rz_nm"
			{if tagged "nm_dh" {inherited}
				else tagged "rz_dh" {inherited}
				else tagged "sg_bh" {inherited}
				else tagged "sg_dh" {inherited}
				else tagged "bh_hit" {inherited}
				else stuff "mine" {inherited}
				else stuff "mine_heavy" {inherited}
				else stuff "mine_light" {inherited}
				else stuff "bullet" {inherited}
				else
				{tags add "nm_mend"}	; the engine break that follows is mended (break overload below)
				{delay 0.1 {tags remove "nm_mend"}}
			}
			else
			{inherited}
		}
	}
	{on break_armor_again overload
		{if tagged "rz_nm"
			{if tagged "nm_dh" {inherited}
				else tagged "rz_dh" {inherited}
				else tagged "sg_bh" {inherited}
				else tagged "sg_dh" {inherited}
				else tagged "bh_hit" {inherited}
				else stuff "mine" {inherited}
				else stuff "mine_heavy" {inherited}
				else stuff "mine_light" {inherited}
				else stuff "bullet" {inherited}
				else
				{tags add "nm_mend"}	; the engine break that follows is mended (break overload below)
				{delay 0.1 {tags remove "nm_mend"}}
			}
			else
			{inherited}
		}
	}
	{on break overload	; a part the engine broke under a gated near-miss blast: mended at once, no break rows run
		{if tagged "nm_mend" {component repair} else {inherited}}
	}
	{on "explosion" overload
		{if tagged "rz_nm"
			{if tagged "rz_nm_1"	; worn by an earlier near miss: a quiet wreck instead of the explosion
				{tags add "rz_nm_q"}
				{call "robz_nx_burnout"}
				else
				("robz_nm_held" w(an explosion))
			}
			else tagged "rz_nm_q"	; a vehicle a near miss wore out: its later death stays quiet
			{call "robz_nx_burnout"}
			else
			{inherited}
		}
	}
	{on "mp_destroy" overload
		{if tagged "rz_nm"
			{if tagged "rz_nm_1" {tags add "rz_nm_q"} {inherited} else ("robz_nm_held" w(mp_destroy))}
			else
			{inherited}
		}
	}
	{on "destroy_energy_overload" overload
		{if tagged "rz_nm"
			{if tagged "rz_nm_1" {tags add "rz_nm_q"} {inherited} else {tags remove "energy_overload"} ("robz_nm_held" w(a quiet blast wreck))}
			else
			{inherited}
		}
	}
	{on "robz_nx_burnout" overload
		{if tagged "rz_nm"
			{if tagged "rz_nm_1" {tags add "rz_nm_q"} {inherited} else ("robz_nm_held" w(a burn-out wreck))}
			else
			{inherited}
		}
	}
	{on "robz_pool_ko" overload
		{if tagged "rz_nm"
			{if tagged "rz_nm_1" {tags add "rz_nm_q"} {inherited} else ("robz_nm_held" w(a wear pool knock-out))}
			else
			{inherited}
		}
	}
}

;=====================================================================================================================
; ROLLS: robz_nm_apply (called by robz_nm_end of robz_nearmiss.inc, no hit context; class and band tags set)
;=====================================================================================================================
{"car"
	{on "robz_nm_apply"
		{tags add "nm_ok"}
		("robz_nm_roll_soft")
	}
}
{"cannon"
	{on "robz_nm_apply"
		{tags add "nm_ok"}
		("robz_nm_roll_gun")
	}
}
{"tank"
	{on "robz_nm_apply"
		{tags add "nm_ok"}
		{if tagged "armored_car" ("robz_nm_roll_lt")
			else tagged "light" ("robz_nm_roll_lt")
			else tagged "heavy" ("robz_nm_roll_hv")
			else ("robz_nm_roll_md")
		}
	}
}

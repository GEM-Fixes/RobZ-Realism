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
; ---- 2026-12-22: tanks and light armour (groups lt, md, hv) go by what the blast reached --------------------------------
; 2026-12-22 owner: "Engine, turret, and transmission are probably a too common. Especially without direct line
;   of sight from the blast to those parts", "Question it realistically"; the owner then said to build it (N-865).
;   The table below replaces the lt, md, hv lines of the tuning block further down.
;   Cars, trucks and towed guns (soft, gun) are unchanged. Reasons, sources, doubts: notes/robz-near-miss-realism.md.
;   A part breaks often only when the blast reached it (marks set by robz_nm_reach and robz_nm_through, robz_nearmiss.inc):
;     engine        over 4 energy at the engine box, and the blast broke the plate of that box
;     transmission  over 4 inside the hull, or the engine reached
;     turret        over 5 at the turret;  gun  over 1.5 at the gun
;     drives        over 4 inside the turret or casemate, or the turret reached and its plate broken
;     crew          over 4 inside the hull or turret, or the turret plate broken; open tops always
;     side plate of 60 mm and more (tags sgs_60 and up): engine, transmission, drives, crew count as not reached
;   Tracks: the side the blast reached first is the burst side; bow and stern bursts are "side unknown".
;   Percent, one roll per part and near miss. Written by nm-edits.js; a rerun of gen_cap.js must not replace these rolls.
;   All figures are estimates [I]; the order of the parts follows the firing trials named in the note.
;   distance to (m)                 0.9 1.4 2.3 7.6  12   | 0.7 1.3 1.8 5.7
;                                   203 class             | 150 class
;
; light tanks, armoured cars, half-tracks (lt)
;   engine          reached         55  48  40  20  10   |  40  34  28  12
;                   not reached     20  14   8   2   0   |  13   9   5   1
;   transmission    reached         35  28  20   7   3   |  24  19  14   4
;                   not reached     10   6   3   0   0   |   6   4   2   0
;   turret          reached         18  13   8   2   0   |  12   9   5   1
;                   not reached      4   2   1   0   0   |   2   1   0   0
;   gun             reached         45  40  33  20  12   |  32  28  23  10
;                   not reached     15  13  11   6   4   |  10   9   7   3
;   mantlet         always          20  16  12   6   3   |  14  11   8   3
;   hull strain     always          45  38  30  15   7   |  32  26  20   7
;   crew, each man  reached         25  22  18  10   5   |  17  15  12   5
;                   not reached     10   7   4   1   0   |   6   4   2   0
;   track           burst side      82  80  76  72  63   |  62  57  52  42
;                   far side        25  18  12   6   3   |  16  11   7   2
;                   side unknown    56  55  52  48  40   |  38  35  32  24
;   tyres           as before       70  70  66  60  49   |  60  60  57  42
;   Was, every direction: engine 80/74/69/55/39, transmission 70/65/59/47/33, turret 70/65/59/47/33,
;     gun 70/65/59/47/33, each track 55/55/52/47/39,
;     (as written; in fact these units took the medium rolls until 2026-12-22, N-859)
;     hull 62/57/52/40/28, crew 28/25/23/17/12 (203 class)
;
; medium tanks (md)
;   engine          reached         30  25  18   7   3   |  21  17  12   4
;                   not reached      6   4   2   0   0   |   4   2   1   0
;   transmission    reached         12   8   4   1   0   |   8   5   3   0
;                   not reached      4   2   1   0   0   |   2   1   0   0
;   turret          reached         10   6   3   0   0   |   7   4   2   0
;                   not reached      2   1   0   0   0   |   1   0   0   0
;   turret drive    reached          8   5   3   0   0   |   5   3   2   0
;                   not reached      3   2   1   0   0   |   2   1   0   0
;   elevation drive reached          6   4   2   0   0   |   4   2   1   0
;                   not reached      2   1   0   0   0   |   1   0   0   0
;   gun             reached         30  26  22  14   9   |  20  17  14   7
;                   not reached     10   8   6   3   2   |   6   5   4   2
;   hull strain     always          20  16  12   5   2   |  14  11   8   2
;   crew, each man  reached         12  10   8   4   2   |   8   6   5   2
;                   not reached      4   3   2   0   0   |   2   1   1   0
;   track           burst side      75  72  68  62  52   |  55  50  45  34
;                   far side        20  15  10   5   3   |  12   8   5   2
;                   side unknown    45  43  41  36  30   |  31  28  25  18
;   Was, every direction: engine 75/70/64/51/36, transmission 64/59/54/42/29, turret 64/59/54/42/29,
;     turret_drive 51/47/42/33/23, vertical_drive 44/40/36/28/19, gun 58/53/48/38/26, each track 40/40/38/34/28,
;     hull 39/36/32/25/17, crew 15/14/12/9/6 (203 class)
;
; heavy tanks (hv)
;   engine          reached         18  15  10   4   1   |  12   9   6   2
;                   not reached      4   3   1   0   0   |   2   1   0   0
;   transmission    reached          8   5   2   0   0   |   5   3   1   0
;                   not reached      2   1   0   0   0   |   1   0   0   0
;   turret          reached          7   4   2   0   0   |   4   2   1   0
;                   not reached      1   0   0   0   0   |   0   0   0   0
;   turret drive    reached          5   3   2   0   0   |   3   2   1   0
;                   not reached      2   1   0   0   0   |   1   0   0   0
;   elevation drive reached          4   3   1   0   0   |   2   1   0   0
;                   not reached      1   1   0   0   0   |   0   0   0   0
;   gun             reached         24  20  17  10   6   |  16  13  11   5
;                   not reached      8   7   5   3   2   |   5   4   3   1
;   hull strain     always          10   8   6   2   1   |   6   5   3   1
;   crew, each man  reached          8   6   4   2   1   |   5   4   3   1
;                   not reached      3   2   1   0   0   |   1   1   0   0
;   track           burst side      65  62  58  52  42   |  45  41  37  25
;                   far side        15  11   8   4   2   |   9   6   4   1
;                   side unknown    38  36  33  28  22   |  25  23  20  13
;   Was, every direction: engine 58/53/48/38/26, transmission 51/47/42/33/23, turret 44/40/36/28/19,
;     turret_drive 36/33/29/23/15, vertical_drive 28/25/23/17/12, gun 36/33/29/23/15, each track 30/30/28/26/21,
;     (as written; in fact these units took the medium rolls until 2026-12-22, N-859)
;     hull 17/16/14/11/7, crew 8/7/6/5/3 (203 class)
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
;   (old) lt    0.38  0.15   engine 0.55, transmission 0.45, trackleft 0.55, trackright 0.55, wheel 0.7, turret 0.45, gun 0.45, mantlet 0.3
;   (old) md    0.22  0.08   engine 0.5, transmission 0.4, trackleft 0.4, trackright 0.4, turret 0.4, gun 0.35, turret_drive 0.3, vertical_drive 0.25
;   (old) hv    0.09  0.04   engine 0.35, transmission 0.3, trackleft 0.3, trackright 0.3, turret 0.25, gun 0.2, turret_drive 0.2, vertical_drive 0.15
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
	{if tagged "nw_win" else tagged "nm_hull"	; 2026-12-26: robz_nearwear.inc wears this unit instead. Was: tagged "nm_hull"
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
	{if tagged "nw_win" else tagged "nm_hull"	; 2026-12-26: robz_nearwear.inc wears this unit instead. Was: tagged "nm_hull"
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
	{if tagged "nw_win" else tagged "nm_hull"	; 2026-12-26: robz_nearwear.inc wears this unit instead. Was: tagged "nm_hull"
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
	{if tagged "nw_win" else tagged "nm_hull"	; 2026-12-26: robz_nearwear.inc wears this unit instead. Was: tagged "nm_hull"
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
	{if tagged "nw_win" else tagged "nm_hull"	; 2026-12-26: robz_nearwear.inc wears this unit instead. Was: tagged "nm_hull"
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
; robz_nm_roll_lt: light tanks, armoured cars, half-tracks. Written by nm-edits.js (2026-12-22) from the table in the head of this file.
(define "robz_nm_roll_lt"
	{if tagged "nm_c3"
		{if tagged "nm_k1"	; to 0.94 m
			{if tagged "nm_ren"
				{if rand 0.55 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.20 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.35 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.10 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.18 ("robz_nm_deg_h" p(turret) n(Turret))}
				else
				{if rand 0.04 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rgu"
				{if rand 0.45 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.15 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if rand 0.20 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if tagged "nm_sl"
				{if rand 0.82 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.25 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.25 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.82 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.56 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.56 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.70 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.45 ("robz_nm_hull_lt")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.25))
				else
				("robz_nm_crew" k(0.10))
			}
			else tagged "nm_k2"	; to 1.36 m
			{if tagged "nm_ren"
				{if rand 0.48 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.14 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.28 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.06 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.13 ("robz_nm_deg_h" p(turret) n(Turret))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rgu"
				{if rand 0.40 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.13 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if rand 0.16 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if tagged "nm_sl"
				{if rand 0.80 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.18 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.18 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.80 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.55 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.55 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.70 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.38 ("robz_nm_hull_lt")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.22))
				else
				("robz_nm_crew" k(0.07))
			}
			else tagged "nm_k3"	; to 2.34 m
			{if tagged "nm_ren"
				{if rand 0.40 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.08 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.20 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.03 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.08 ("robz_nm_deg_h" p(turret) n(Turret))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rgu"
				{if rand 0.33 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.11 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if rand 0.12 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if tagged "nm_sl"
				{if rand 0.76 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.12 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.12 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.76 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.52 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.52 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.66 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.30 ("robz_nm_hull_lt")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.18))
				else
				("robz_nm_crew" k(0.04))
			}
			else tagged "nm_cl"	; to 11.5 m
			{if tagged "nm_e10"	; to 7.6 m
				{if tagged "nm_ren"
					{if rand 0.20 ("robz_nm_deg_h" p(engine) n(Engine))}
					else
					{if rand 0.02 ("robz_nm_deg_h" p(engine) n(Engine))}
				}
				{if tagged "nm_rtr"
					{if rand 0.07 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				}
				{if tagged "nm_rtu"
					{if rand 0.02 ("robz_nm_deg_h" p(turret) n(Turret))}
				}
				{if tagged "nm_rgu"
					{if rand 0.20 ("robz_nm_deg_h" p(gun) n(Gun))}
					else
					{if rand 0.06 ("robz_nm_deg_h" p(gun) n(Gun))}
				}
				{if rand 0.06 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
				{if tagged "nm_sl"
					{if rand 0.72 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.06 ("robz_nm_deg_h" p(trackright) n(Right Track))}
					else tagged "nm_sr"
					{if rand 0.06 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.72 ("robz_nm_deg_h" p(trackright) n(Right Track))}
					else
					{if rand 0.48 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.48 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				}
				{if rand 0.60 ("robz_nm_deg_h" p(wheel) n(Wheels))}
				{if rand 0.15 ("robz_nm_hull_lt")}
				{if tagged "nm_rcr"
					("robz_nm_crew" k(0.10))
					else
					("robz_nm_crew" k(0.01))
				}
				else
				{if tagged "nm_ren"
					{if rand 0.10 ("robz_nm_deg_h" p(engine) n(Engine))}
				}
				{if tagged "nm_rtr"
					{if rand 0.03 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				}
				{if tagged "nm_rgu"
					{if rand 0.12 ("robz_nm_deg_h" p(gun) n(Gun))}
					else
					{if rand 0.04 ("robz_nm_deg_h" p(gun) n(Gun))}
				}
				{if rand 0.03 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
				{if tagged "nm_sl"
					{if rand 0.63 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.03 ("robz_nm_deg_h" p(trackright) n(Right Track))}
					else tagged "nm_sr"
					{if rand 0.03 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.63 ("robz_nm_deg_h" p(trackright) n(Right Track))}
					else
					{if rand 0.40 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.40 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				}
				{if rand 0.49 ("robz_nm_deg_h" p(wheel) n(Wheels))}
				{if rand 0.07 ("robz_nm_hull_lt")}
				{if tagged "nm_rcr"
					("robz_nm_crew" k(0.05))
				}
			}
		}
		else tagged "nm_c2"
		{if tagged "nm_k1"	; to 0.71 m
			{if tagged "nm_ren"
				{if rand 0.40 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.13 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.24 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.06 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.12 ("robz_nm_deg_h" p(turret) n(Turret))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rgu"
				{if rand 0.32 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.10 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if rand 0.14 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if tagged "nm_sl"
				{if rand 0.62 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.16 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.16 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.62 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.38 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.38 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.60 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.32 ("robz_nm_hull_lt")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.17))
				else
				("robz_nm_crew" k(0.06))
			}
			else tagged "nm_k2"	; to 1.29 m
			{if tagged "nm_ren"
				{if rand 0.34 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.09 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.19 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.04 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.09 ("robz_nm_deg_h" p(turret) n(Turret))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rgu"
				{if rand 0.28 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.09 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if rand 0.11 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if tagged "nm_sl"
				{if rand 0.57 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.11 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.11 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.57 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.35 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.35 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.60 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.26 ("robz_nm_hull_lt")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.15))
				else
				("robz_nm_crew" k(0.04))
			}
			else tagged "nm_k3"	; to 1.79 m
			{if tagged "nm_ren"
				{if rand 0.28 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.05 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.14 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.05 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rgu"
				{if rand 0.23 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.07 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if rand 0.08 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if tagged "nm_sl"
				{if rand 0.52 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.07 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.07 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.52 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.32 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.32 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.57 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.20 ("robz_nm_hull_lt")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.12))
				else
				("robz_nm_crew" k(0.02))
			}
			else tagged "nm_cl"	; to 5.7 m
			{if tagged "nm_ren"
				{if rand 0.12 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.04 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.01 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rgu"
				{if rand 0.10 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.03 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if rand 0.03 ("robz_nm_deg_h" p(mantlet) n(Mantlet))}
			{if tagged "nm_sl"
				{if rand 0.42 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.02 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.02 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.42 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.24 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.24 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.42 ("robz_nm_deg_h" p(wheel) n(Wheels))}
			{if rand 0.07 ("robz_nm_hull_lt")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.05))
			}
		}
	}
)
; robz_nm_roll_md: medium tanks. Written by nm-edits.js (2026-12-22) from the table in the head of this file.
(define "robz_nm_roll_md"
	{if tagged "nm_c3"
		{if tagged "nm_k1"	; to 0.94 m
			{if tagged "nm_ren"
				{if rand 0.30 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.06 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.12 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.04 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.10 ("robz_nm_deg_h" p(turret) n(Turret))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rdr"
				{if rand 0.08 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.06 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
				else
				{if rand 0.03 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.02 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			}
			{if tagged "nm_rgu"
				{if rand 0.30 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.10 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.75 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.20 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.20 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.75 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.45 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.45 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.20 ("robz_nm_hull_md")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.12))
				else
				("robz_nm_crew" k(0.04))
			}
			else tagged "nm_k2"	; to 1.36 m
			{if tagged "nm_ren"
				{if rand 0.25 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.04 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.08 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.06 ("robz_nm_deg_h" p(turret) n(Turret))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rdr"
				{if rand 0.05 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.04 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.01 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			}
			{if tagged "nm_rgu"
				{if rand 0.26 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.08 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.72 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.15 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.15 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.72 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.43 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.43 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.16 ("robz_nm_hull_md")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.10))
				else
				("robz_nm_crew" k(0.03))
			}
			else tagged "nm_k3"	; to 2.34 m
			{if tagged "nm_ren"
				{if rand 0.18 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.04 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.03 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rdr"
				{if rand 0.03 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.02 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			}
			{if tagged "nm_rgu"
				{if rand 0.22 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.06 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.68 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.10 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.10 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.68 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.41 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.41 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.12 ("robz_nm_hull_md")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.08))
				else
				("robz_nm_crew" k(0.02))
			}
			else tagged "nm_cl"	; to 11.5 m
			{if tagged "nm_e10"	; to 7.6 m
				{if tagged "nm_ren"
					{if rand 0.07 ("robz_nm_deg_h" p(engine) n(Engine))}
				}
				{if tagged "nm_rtr"
					{if rand 0.01 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				}
				{if tagged "nm_rgu"
					{if rand 0.14 ("robz_nm_deg_h" p(gun) n(Gun))}
					else
					{if rand 0.03 ("robz_nm_deg_h" p(gun) n(Gun))}
				}
				{if tagged "nm_sl"
					{if rand 0.62 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.05 ("robz_nm_deg_h" p(trackright) n(Right Track))}
					else tagged "nm_sr"
					{if rand 0.05 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.62 ("robz_nm_deg_h" p(trackright) n(Right Track))}
					else
					{if rand 0.36 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.36 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				}
				{if rand 0.05 ("robz_nm_hull_md")}
				{if tagged "nm_rcr"
					("robz_nm_crew" k(0.04))
				}
				else
				{if tagged "nm_ren"
					{if rand 0.03 ("robz_nm_deg_h" p(engine) n(Engine))}
				}
				{if tagged "nm_rgu"
					{if rand 0.09 ("robz_nm_deg_h" p(gun) n(Gun))}
					else
					{if rand 0.02 ("robz_nm_deg_h" p(gun) n(Gun))}
				}
				{if tagged "nm_sl"
					{if rand 0.52 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.03 ("robz_nm_deg_h" p(trackright) n(Right Track))}
					else tagged "nm_sr"
					{if rand 0.03 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.52 ("robz_nm_deg_h" p(trackright) n(Right Track))}
					else
					{if rand 0.30 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.30 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				}
				{if rand 0.02 ("robz_nm_hull_md")}
				{if tagged "nm_rcr"
					("robz_nm_crew" k(0.02))
				}
			}
		}
		else tagged "nm_c2"
		{if tagged "nm_k1"	; to 0.71 m
			{if tagged "nm_ren"
				{if rand 0.21 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.04 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.08 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.07 ("robz_nm_deg_h" p(turret) n(Turret))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rdr"
				{if rand 0.05 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.04 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.01 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			}
			{if tagged "nm_rgu"
				{if rand 0.20 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.06 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.55 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.12 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.12 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.55 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.31 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.31 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.14 ("robz_nm_hull_md")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.08))
				else
				("robz_nm_crew" k(0.02))
			}
			else tagged "nm_k2"	; to 1.29 m
			{if tagged "nm_ren"
				{if rand 0.17 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.05 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.04 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rdr"
				{if rand 0.03 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.02 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			}
			{if tagged "nm_rgu"
				{if rand 0.17 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.05 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.50 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.08 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.08 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.50 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.28 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.28 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.11 ("robz_nm_hull_md")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.06))
				else
				("robz_nm_crew" k(0.01))
			}
			else tagged "nm_k3"	; to 1.79 m
			{if tagged "nm_ren"
				{if rand 0.12 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.03 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.02 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rdr"
				{if rand 0.02 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.01 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			}
			{if tagged "nm_rgu"
				{if rand 0.14 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.04 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.45 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.05 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.05 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.45 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.25 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.25 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.08 ("robz_nm_hull_md")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.05))
				else
				("robz_nm_crew" k(0.01))
			}
			else tagged "nm_cl"	; to 5.7 m
			{if tagged "nm_ren"
				{if rand 0.04 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rgu"
				{if rand 0.07 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.34 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.02 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.02 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.34 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.18 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.18 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.02 ("robz_nm_hull_md")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.02))
			}
		}
	}
)
; robz_nm_roll_hv: heavy tanks. Written by nm-edits.js (2026-12-22) from the table in the head of this file.
(define "robz_nm_roll_hv"
	{if tagged "nm_c3"
		{if tagged "nm_k1"	; to 0.94 m
			{if tagged "nm_ren"
				{if rand 0.18 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.04 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.08 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.07 ("robz_nm_deg_h" p(turret) n(Turret))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rdr"
				{if rand 0.05 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.04 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.01 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			}
			{if tagged "nm_rgu"
				{if rand 0.24 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.08 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.65 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.15 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.15 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.65 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.38 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.38 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.10 ("robz_nm_hull_hv")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.08))
				else
				("robz_nm_crew" k(0.03))
			}
			else tagged "nm_k2"	; to 1.36 m
			{if tagged "nm_ren"
				{if rand 0.15 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.03 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.05 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.04 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rdr"
				{if rand 0.03 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.03 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.01 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			}
			{if tagged "nm_rgu"
				{if rand 0.20 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.07 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.62 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.11 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.11 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.62 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.36 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.36 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.08 ("robz_nm_hull_hv")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.06))
				else
				("robz_nm_crew" k(0.02))
			}
			else tagged "nm_k3"	; to 2.34 m
			{if tagged "nm_ren"
				{if rand 0.10 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.02 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.02 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rdr"
				{if rand 0.02 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.01 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			}
			{if tagged "nm_rgu"
				{if rand 0.17 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.05 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.58 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.08 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.08 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.58 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.33 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.33 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.06 ("robz_nm_hull_hv")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.04))
				else
				("robz_nm_crew" k(0.01))
			}
			else tagged "nm_cl"	; to 11.5 m
			{if tagged "nm_e10"	; to 7.6 m
				{if tagged "nm_ren"
					{if rand 0.04 ("robz_nm_deg_h" p(engine) n(Engine))}
				}
				{if tagged "nm_rgu"
					{if rand 0.10 ("robz_nm_deg_h" p(gun) n(Gun))}
					else
					{if rand 0.03 ("robz_nm_deg_h" p(gun) n(Gun))}
				}
				{if tagged "nm_sl"
					{if rand 0.52 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.04 ("robz_nm_deg_h" p(trackright) n(Right Track))}
					else tagged "nm_sr"
					{if rand 0.04 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.52 ("robz_nm_deg_h" p(trackright) n(Right Track))}
					else
					{if rand 0.28 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.28 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				}
				{if rand 0.02 ("robz_nm_hull_hv")}
				{if tagged "nm_rcr"
					("robz_nm_crew" k(0.02))
				}
				else
				{if tagged "nm_ren"
					{if rand 0.01 ("robz_nm_deg_h" p(engine) n(Engine))}
				}
				{if tagged "nm_rgu"
					{if rand 0.06 ("robz_nm_deg_h" p(gun) n(Gun))}
					else
					{if rand 0.02 ("robz_nm_deg_h" p(gun) n(Gun))}
				}
				{if tagged "nm_sl"
					{if rand 0.42 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.02 ("robz_nm_deg_h" p(trackright) n(Right Track))}
					else tagged "nm_sr"
					{if rand 0.02 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.42 ("robz_nm_deg_h" p(trackright) n(Right Track))}
					else
					{if rand 0.22 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
					{if rand 0.22 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				}
				{if rand 0.01 ("robz_nm_hull_hv")}
				{if tagged "nm_rcr"
					("robz_nm_crew" k(0.01))
				}
			}
		}
		else tagged "nm_c2"
		{if tagged "nm_k1"	; to 0.71 m
			{if tagged "nm_ren"
				{if rand 0.12 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.02 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.05 ("robz_nm_deg_h" p(transmission) n(Transmission))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.04 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rdr"
				{if rand 0.03 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.02 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			}
			{if tagged "nm_rgu"
				{if rand 0.16 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.05 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.45 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.09 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.09 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.45 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.25 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.25 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.06 ("robz_nm_hull_hv")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.05))
				else
				("robz_nm_crew" k(0.01))
			}
			else tagged "nm_k2"	; to 1.29 m
			{if tagged "nm_ren"
				{if rand 0.09 ("robz_nm_deg_h" p(engine) n(Engine))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.03 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.02 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rdr"
				{if rand 0.02 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
				{if rand 0.01 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
			}
			{if tagged "nm_rgu"
				{if rand 0.13 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.04 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.41 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.06 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.06 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.41 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.23 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.23 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.05 ("robz_nm_hull_hv")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.04))
				else
				("robz_nm_crew" k(0.01))
			}
			else tagged "nm_k3"	; to 1.79 m
			{if tagged "nm_ren"
				{if rand 0.06 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rtr"
				{if rand 0.01 ("robz_nm_deg_h" p(transmission) n(Transmission))}
			}
			{if tagged "nm_rtu"
				{if rand 0.01 ("robz_nm_deg_h" p(turret) n(Turret))}
			}
			{if tagged "nm_rdr"
				{if rand 0.01 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
			}
			{if tagged "nm_rgu"
				{if rand 0.11 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.03 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.37 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.04 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.04 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.37 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.20 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.20 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.03 ("robz_nm_hull_hv")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.03))
			}
			else tagged "nm_cl"	; to 5.7 m
			{if tagged "nm_ren"
				{if rand 0.02 ("robz_nm_deg_h" p(engine) n(Engine))}
			}
			{if tagged "nm_rgu"
				{if rand 0.05 ("robz_nm_deg_h" p(gun) n(Gun))}
				else
				{if rand 0.01 ("robz_nm_deg_h" p(gun) n(Gun))}
			}
			{if tagged "nm_sl"
				{if rand 0.25 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.01 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else tagged "nm_sr"
				{if rand 0.01 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.25 ("robz_nm_deg_h" p(trackright) n(Right Track))}
				else
				{if rand 0.13 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
				{if rand 0.13 ("robz_nm_deg_h" p(trackright) n(Right Track))}
			}
			{if rand 0.01 ("robz_nm_hull_hv")}
			{if tagged "nm_rcr"
				("robz_nm_crew" k(0.01))
			}
		}
	}
)

;=====================================================================================================================
; GATE AND GUARDS (above every vehicle block)
;=====================================================================================================================
; robz_nm_gate_break: a gated near-miss blast broke a plate (one define for both break_armor gates, 2026-12-22, was written out twice)
(define "robz_nm_gate_break"
	{tags add "nm_mend"}	; the engine break that follows is mended (break overload below)
	("robz_nm_through")	; 2026-12-22: this blast broke the plate (robz_nearmiss.inc). Was: nothing
	{delay 0.1 {tags remove "nm_mend"}}
)
; 2026-12-22 (job sumfix): in the four gates the class tags gc_he203 and gc_he150 come before the tag bullet, which gun.pattern gives
;   to direct-fire guns too. Was: the bullet row alone, those guns went round the near-miss rule.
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
				else stuff "gc_he203"
				else stuff "gc_he150"
				else stuff "gc_he105"	; 2026-12-22 (job sumfix): and all guns (build_in). Was: let through
				else stuff "build_in"
				else stuff "bullet" {inherited}
			}
			else
			{inherited}
		}
	}
	{on blast overload
		("robz_nm_part")	; 2026-12-22 (job sumfix): opens or ends the window from any part (robz_nearmiss.inc). Was: none
		("robz_sc_mark")	; 2026-12-22 (job sumfix): hand charge on the hull (robz_nearmiss.inc). Was: none
		("robz_sc_track")	; 2026-12-22 owner: "One satchel": breaks the track beside it at once, N-902 (robz_nearmiss.inc). Was: none
		{if tagged "rz_nm"
			{if tagged "nm_dh" {inherited}
				else tagged "rz_dh" {inherited}
				else tagged "sg_bh" {inherited}
				else tagged "sg_dh" {inherited}
				else tagged "bh_hit" {inherited}
				else stuff "mine" {inherited}
				else stuff "mine_heavy" {inherited}
				else stuff "mine_light" {inherited}
				else stuff "gc_he203" ("robz_nm_reach")
				else stuff "gc_he150" ("robz_nm_reach")
				else stuff "gc_he105" ("robz_nm_reach")
				else stuff "build_in" ("robz_nm_reach")
				else stuff "bullet" {inherited}
				else ("robz_nm_reach")	; 2026-12-22: marks what the blast reached (robz_nearmiss.inc). Was: nothing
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
				else stuff "gc_he203" ("robz_nm_gate_break")
				else stuff "gc_he150" ("robz_nm_gate_break")
				else stuff "gc_he105" ("robz_nm_gate_break")
				else stuff "build_in" ("robz_nm_gate_break")
				else stuff "bullet" {inherited}
				else ("robz_nm_gate_break")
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
				else stuff "gc_he203" ("robz_nm_gate_break")
				else stuff "gc_he150" ("robz_nm_gate_break")
				else stuff "gc_he105" ("robz_nm_gate_break")
				else stuff "build_in" ("robz_nm_gate_break")
				else stuff "bullet" {inherited}
				else ("robz_nm_gate_break")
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
				else burned {inherited}	; on fire: cook-off is not held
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
			{if tagged "rz_nm_1" {tags add "rz_nm_q"} {inherited} else burned {inherited} else ("robz_nm_held" w(mp_destroy))}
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
			{if tagged "rz_nm_1" {tags add "rz_nm_q"} {inherited} else burned {inherited} else ("robz_nm_held" w(a burn-out wreck))}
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
; robz_nm_family: called by robz_nm_goliath, robz_nm_shell, robz_nm_small; marks cars (nm_vc) and light units (nm_vl: light tanks, armoured cars, half-tracks,
;   towed guns). 2026-12-22 (N-859). Was: tagged "car" / "light" / "cannon", which are props and never tags: never true.
; robz_nm_far: a near burst in the outer ring (over 1 energy, no band): running gear and open crews only, red never black.
; 2026-12-11 owner: "Tires and tracks should have a much higher chance in the far damage"; 2026-12-22 (job sumfix): ring table. Was: nothing.
;   ring to about            203 class 22 m   150 class 13 m   105 class 9 m   75 to 100 mm 4.8 to 6 m
;   light    burst side           15               10               6               5      percent a burst
;            far side              5                4               2               2
;            side unknown         10                7               4               4
;            tyres                28               18              10               8
;   medium   burst side            8                5               2               0
;            far side              2                1               1               0
;   heavy    burst side            5                3               1               0
;            far side              1                1               0               0
;   open vehicle, each man         3                2               1               1
;   trucks   tyres                30               20              12     30 of 100 bursts roll the 150 class close band
;   towed guns: nothing here (cannon.inc cf_sn). All figures [I].
(define "robz_nm_far_part"
	{if rand %k {if work "%p" 1 {components "%p" break} {damage_report "%p" "<c(FFFF00)>Near Miss: %n Damaged<c(FFFFFF)>"}}}
)
(define "robz_nm_far_tracks"	; a burst side, b far side, m side unknown
	{if tagged "nm_sl" ("robz_nm_far_part" p(trackleft) n(Left Track) k(%a)) ("robz_nm_far_part" p(trackright) n(Right Track) k(%b))
		else tagged "nm_sr" ("robz_nm_far_part" p(trackright) n(Right Track) k(%a)) ("robz_nm_far_part" p(trackleft) n(Left Track) k(%b))
		else ("robz_nm_far_part" p(trackleft) n(Left Track) k(%m)) ("robz_nm_far_part" p(trackright) n(Right Track) k(%m))
	}
)
{"car"
	{on "robz_nm_family" {tags add "nm_vc"}}
	{on "robz_nm_far"
		{if tagged "nm_c3" ("robz_nm_far_part" p(wheel) n(Wheels) k(0.30))
			else tagged "nm_c2" ("robz_nm_far_part" p(wheel) n(Wheels) k(0.20))
			else tagged "nm_d1" ("robz_nm_far_part" p(wheel) n(Wheels) k(0.12))
			else rand 0.3 {tags add "nm_c2 nm_cl"} ("robz_nm_roll_soft")
		}
	}
	{on "robz_nm_apply"
		{tags add "nm_ok"}
		("robz_nm_roll_soft")
	}
}
{"cannon"
	{on "robz_nm_family" {tags add "nm_vl nm_vg"}}	; nm_vg = towed gun
	{on "robz_nm_apply"
		{tags add "nm_ok"}
		("robz_nm_roll_gun")
	}
}
{"tank"
	; 2026-12-22 (job sumfix): Goliath within 20 energy (robz_nm_goliath). Was: none
	{on "robz_nm_goliath_ko" {if not tagged "destroyed" {call "mp_destroy"}}}
	{on "robz_nm_far"
		{if tagged "op_top"	; open vehicle (safety_open_inside.inc)
			{if tagged "nm_c3" ("robz_nm_crew" k(0.03)) else tagged "nm_c2" ("robz_nm_crew" k(0.02)) else ("robz_nm_crew" k(0.01))}
		}
		{if tagged "armored_car" {tags add "nm_vl"} else "light_tank" {tags add "nm_vl"}}
		{if tagged "nm_vl"
			{tags remove "nm_vl"}
			{if tagged "nm_c3" ("robz_nm_far_tracks" a(0.15) b(0.05) m(0.10)) ("robz_nm_far_part" p(wheel) n(Wheels) k(0.28))
				else tagged "nm_c2" ("robz_nm_far_tracks" a(0.10) b(0.04) m(0.07)) ("robz_nm_far_part" p(wheel) n(Wheels) k(0.18))
				else tagged "nm_d1" ("robz_nm_far_tracks" a(0.06) b(0.02) m(0.04)) ("robz_nm_far_part" p(wheel) n(Wheels) k(0.10))
				else ("robz_nm_far_tracks" a(0.05) b(0.02) m(0.04)) ("robz_nm_far_part" p(wheel) n(Wheels) k(0.08))
			}
			else "medium_tank"
			{if tagged "nm_c3" ("robz_nm_far_tracks" a(0.08) b(0.02) m(0.05))
				else tagged "nm_c2" ("robz_nm_far_tracks" a(0.05) b(0.01) m(0.03))
				else tagged "nm_d1" ("robz_nm_far_tracks" a(0.02) b(0.01) m(0.02))
			}
			else tagged "nm_c3" ("robz_nm_far_tracks" a(0.05) b(0.01) m(0.03))
			else tagged "nm_c2" ("robz_nm_far_tracks" a(0.03) b(0.01) m(0.02))
			else tagged "nm_d1" ("robz_nm_far_tracks" a(0.01) b(0) m(0.01))
		}
	}
	{on "robz_nm_family"
		{if tagged "armored_car" {tags add "nm_vl"} else "light_tank" {tags add "nm_vl"}}
	}
	; 2026-12-22 (N-859): the class comes from the flags set on spawn in tank.inc, as in safety_pool.inc. Was: tagged "light" and
	;   tagged "heavy", which are props and never tags, so light and heavy tanks took the medium rolls.
	{on "robz_nm_apply"
		{tags add "nm_ok"}
		{if tagged "armored_car" ("robz_nm_roll_lt")
			else "super_heavy_tank" ("robz_nm_roll_hv")
			else "heavy_tank" ("robz_nm_roll_hv")
			else "light_tank" ("robz_nm_roll_lt")
			else "medium_tank" ("robz_nm_roll_md")
			else ("robz_nm_roll_md")
			{con "ROBZ-ALERT robz_nm_class_unknown: a near miss on a tank without a class flag (light, medium, heavy), medium rolls used, in robz_nearmiss_cap.inc robz_nm_apply"}
		}
	}
}

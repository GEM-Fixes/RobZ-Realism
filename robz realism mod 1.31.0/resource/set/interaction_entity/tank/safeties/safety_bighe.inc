; safety_bighe.inc: direct hits of 149 mm HE and up on tanks and armoured cars (RobZ Realism, heavy HE plan point 1).
; Included in tank.inc, block {"tank"}, after safety_fire.inc (it calls defines of safety_pool.inc, safety_modules.inc
;   and general_scripts_defines.inc). Called by ("robz_bighe_direct") in {on bullet_hit} of tank_light, tank_medium,
;   tank_heavy and tank_armoredcar.inc, right after ("robz_pool_direct"). Not run in the game: every number is [I], [T].
;
; 2026-12-10 build E, owner: "very large hits 149+ with direct hits should be more consistent and cause more damage."
;   Owner decisions (plan notes/robz-heavy-he-mines-shrapnel-plan.md, decisions 1 and 2): heavy front 150 out at
;   4 / 4 / 5 hits (fast / middle / slow), side 2 / 2 / 3, turret near the side; drop the per-hit knock-out lottery and
;   keep a knock-out only for a real perforation. Owner, same day: "a medium tank should on average die to a 150 direct
;   hit, but with some variation" (out on hit 1 in about 60-70 % of runs, else by hit 2 or 3); light tanks out on hit 1
;   nearly always; damage still scales with shell size and type.
;   Was: no file. A 149+ direct hit wore the pool like any HE (cap 9 or 10 by band) and rolled the knock-out lottery of
;   tank.inc damage_process_bullet_hit (internal_damage row, about 0.17 a hit on a Tiger): Tiger front 150 out at
;   1 / 4 / 14 hits, Tiger side or turret 150 out at 21 to 26 hits after the part pools came in (armorsim S4).
;
; What it does, on every direct HE hit (stuff fg) of a 149 mm class shell:
;   class   c1 shell_maximum (149-170 mm), c2 size_maximum (203-210 mm), c3 shell_super (280 mm and up, Karl, bombs);
;           tested c3, c2, c1 (shell_super rounds also carry shell_maximum).
;   group   the pool the hit wears on top of the normal feed: turret pool when the first part met was the turret,
;           mantlet, gun, gun2 or turret drive and the unit has a turret part; else the body pool (body, engine,
;           transmission, tracks, wheels, fittings, no pool volume).
;   minimum band (below): steps added to that group pool (cap 10); a full body pool = knocked out, a full turret pool =
;           turret destroyed and knocked out (safety_pool.inc robz_wp_full_body / _turret).
;   sure part damage: the part behind the hit (table PARTS below), crew shock to all, one crew roll.
;   The knock-out lottery for these shells is off in tank.inc (rows marked 2026-12-10 build E); a real perforation
;   still runs the pierce rows (damage_process_pierce) unchanged.
;
; Tags (entity tags only, no flag name): bh_c1 bh_c2 bh_c3 (class), bh_on, bh_gt (turret group), bh_ff (front face),
;   bh_fs (left or right face), bh_fr (rear face), bh_hit (this shell ran, 0.05 s), bh_nopart (no pool part met),
;   bh_crew (the crew roll hit).
;
; Alerts (ROBZ-ALERT on the console):
;   robz_bighe_double         a second run for the same shell inside 0.05 s (the unit is in two calling class blocks,
;                             or two 149+ shells struck in one tick): the second run is skipped
;   robz_bighe_class_unknown  a 149+ hit on a unit with no class tag or flag (armored_car, light_tank, medium_tank,
;                             heavy_tank, super_heavy_tank): the medium rule is used
;   robz_bighe_part_unknown   the first volume met fed no pool part (no sg_dh_<part> mark of robz_pool_direct): body
;                             group used, no part roll
;
; ======================================================================================================================
; TUNING [I, picks of build E, tuned in armorsim S4 against the owner targets; owner to check]
; ======================================================================================================================
;   minimum band, steps added to the group pool per hit (q = twentieths of a step):
;   vehicle class        c1 front hull       c1 other faces, turret   c2 front hull        c2 other        c3 any face
;   -------------------  ------------------  -----------------------  -------------------  --------------  -----------
;   light, armoured car  knocked out         knocked out              knocked out          knocked out     knocked out
;   medium               KO 0.65, else 6     KO 0.65, else 6          knocked out          knocked out     knocked out
;   heavy                hold 0.3 + 2 steps  side, turret: hold 0.3   KO 0.5, else 6       knocked out     KO 0.8 / 8
;                        + 10 q              + 6 steps; rear 4 steps
;   super heavy          1 step + 10 q       3 steps                  4 steps              KO 0.5, else 6  KO 0.5 / 6
;   (c3 front hull of heavy: KO 0.8 else 8 steps; super heavy front: KO 0.5 else 6; c3 elsewhere knocked out.)
;   The normal feed (safety_pool.inc robz_pool_direct) adds its own band on the part met first, so the totals differ
;   by face: Tiger front 150 = the feed band + 2 steps 10 q a hit; Tiger side meets the track first.
;   The 9 -> 10 step of body and turret rolls 0.5 once per hit (hold: then sure), as every pool add.
;   KO = the group pool filled sure (the last-step hold is set first). hold h = the hold wh_<group> set with chance h
;   before the add: the 9 -> 10 step of this or a later hit is then sure (Tiger front out at hit 4 about 9 runs in 10).
;   PARTS, per hit, by first part met and face (b = break chance of a working part, d = destroy chance):
;     turret, mantlet, gun     gun                    c1 b 0.6 d 0.2   c2 / c3 b 1.0 d 0.5   (+ sight tag at d)
;     turret drive             turret drive           same numbers
;     hull, front face         transmission           same numbers
;     hull, left / right face  track of that side     same numbers
;     hull, rear face          engine                 break sure, d c1 0.1, c2 / c3 0.5
;     hull, top or bottom      no part roll
;   crew: shock to all (c1 12 s, c2 / c3 15 s); one crew roll, c1 0.25, c2 / c3 0.5: driver on a front hull hit,
;     gunner on a turret group hit, charger on a side hit, none on rear or top.
; HIST (src s2, plan point 1 (d)): 122 and 152 mm HE on the Tiger II front did not penetrate but burst welds and would
;   have destroyed the transmission; 152 mm HE breached a Panther turret; one 100 mm HE hit broke three track links.
;   No direct trial of 149+ against a tank was found: the hits-to-out targets stay [I].

; ---- knock-out and adds on a group pool (g = body or turret) ----
; robz_bighe_ko: the group pool goes full, sure (the hold makes the last step sure).
(define "robz_bighe_ko"
	{tags add "wh_%g"}
	("robz_wp_add" p(%g) steps(10) cap(10))
)
; robz_bighe_ko_or: knock-out with chance k, else s whole steps.
(define "robz_bighe_ko_or"
	{if rand %k ("robz_bighe_ko" g(%g))
		else ("robz_wp_add" p(%g) steps(%s) cap(10))
	}
)

; robz_bighe_side: side and turret hits of a heavy: hold of the last step with chance h first (the 9 to 10 step of
;   this or a later hit is then sure), then s whole steps. Tiger side: out at hit 2 about 3 runs in 4, else hit 3.
(define "robz_bighe_side"
	{if rand %h {tags add "wh_%g"}}
	("robz_wp_add" p(%g) steps(%s) cap(10))
)

; ---- minimum band by vehicle class (TUNING table above) ----
(define "robz_bighe_medium"
	{if tagged "bh_c1" ("robz_bighe_ko_or" g(%g) k(0.65) s(6))
		else ("robz_bighe_ko" g(%g))
	}
)
(define "robz_bighe_heavy"
	{if tagged "bh_c1"
		{if tagged "bh_ff" {if rand 0.3 {tags add "wh_%g"}}("robz_wp_add" p(%g) steps(2) cap(10))("robz_wp_addq" p(%g) q(10) cap(10))
			else tagged "bh_fr" ("robz_wp_add" p(%g) steps(4) cap(10))
			else ("robz_bighe_side" g(%g) h(0.3) s(6))
		}
		else tagged "bh_c2"
		{if tagged "bh_ff" ("robz_bighe_ko_or" g(%g) k(0.5) s(6))
			else ("robz_bighe_ko" g(%g))
		}
		else
		{if tagged "bh_ff" ("robz_bighe_ko_or" g(%g) k(0.8) s(8))
			else ("robz_bighe_ko" g(%g))
		}
	}
)
(define "robz_bighe_super"
	{if tagged "bh_c1"
		{if tagged "bh_ff" ("robz_wp_add" p(%g) steps(1) cap(10))("robz_wp_addq" p(%g) q(10) cap(10))
			else ("robz_wp_add" p(%g) steps(3) cap(10))
		}
		else tagged "bh_c2"
		{if tagged "bh_ff" ("robz_wp_add" p(%g) steps(4) cap(10))
			else ("robz_bighe_ko_or" g(%g) k(0.5) s(6))
		}
		else
		{if tagged "bh_ff" ("robz_bighe_ko_or" g(%g) k(0.5) s(6))
			else ("robz_bighe_ko" g(%g))
		}
	}
)
; ALERT robz_bighe_class_unknown (2026-12-10): see the header. Costs nothing on the normal path (final else).
(define "robz_bighe_class"
	{if tagged "armored_car" ("robz_bighe_ko" g(%g))
		else "light_tank" ("robz_bighe_ko" g(%g))
		else "medium_tank" ("robz_bighe_medium" g(%g))
		else "super_heavy_tank" ("robz_bighe_super" g(%g))
		else "heavy_tank" ("robz_bighe_heavy" g(%g))
		else
		{con "ROBZ-ALERT robz_bighe_class_unknown: a 149 mm class direct hit on a unit with no class tag or flag, medium rule used, in safety_bighe.inc robz_bighe_class"}
		("robz_bighe_medium" g(%g))
	}
)

; ---- sure part damage (PARTS table above) ----
; robz_bighe_gun: destroy d (robz_mod_gun of safety_modules.inc: flag gun_destroyed, permanent), else break b.
(define "robz_bighe_gun"
	{if rand %d ("robz_mod_gun")("robz_mod_sight")
		else rand %b
		{if work "gun" 1
			{components "gun" break}
			{damage_report "gun" "component/gun_broken"}
		}
	}
)
(define "robz_bighe_drive"
	{if rand %d
		{if not "turret_drive_destroyed"
			{set "turret_drive_destroyed" 1}
			{components "turret_drive" destroy}
			{damage_report "turret_drive" "<c(FF1F00)>Horizontal turret drive destroyed<c(FFFFFF)>"}
			{ik_enable "turret" 0}
		}
		else rand %b
		{if work "turret_drive" 1
			{components "turret_drive" break}
			{damage_report "turret_drive" "<c(FFFF00)>Horizontal turret drive damaged<c(FFFFFF)>"}
			{ik_enable "turret" 0}
		}
	}
)
; transmission: destroy through robz_mod_transmission (flag transmission_destroyed, permanent), break through the
;   existing handler transmission_break (general_scripts_defines.inc).
(define "robz_bighe_trans"
	{if rand %d ("robz_mod_transmission")
		else rand %b
		{if work "transmission" 1 {call "transmission_break"}}
	}
)
; track of the hit side (p = trackleft or trackright): black is final (torn-off parts end black, robz_redblack.inc).
(define "robz_bighe_track"
	{if rand %d
		{if not destroyed "%p" 1
			{if work "%p" 1 {components "%p" break}}
			{components "%p" destroy}
			{damage_report "%p" "<c(FF1F00)>Track destroyed<c(FFFFFF)>"}
		}
		else rand %b
		{if work "%p" 1
			{components "%p" break}
			{damage_report "%p" "<c(FFFF00)>Track broken<c(FFFFFF)>"}
		}
	}
)
; engine on a rear hit: break sure, destroy d (robz_mod_engine, permanent).
(define "robz_bighe_engine"
	{if rand %d ("robz_mod_engine")
		else
		{if work "engine" 1
			{components "engine" break}
			{call "engine fullstop"}
		}
	}
)
(define "robz_bighe_parts_by"
	; no part roll (body {tags remove "bh_skip"}, a tag never set): a second gun (its own pool did the work), a track
	;   or wheel met first (the feed filled its pool), no pool part (alert given)
	{if tagged "sg_dh_gun" ("robz_bighe_gun" b(%b) d(%d))
		else tagged "sg_dh_mantlet" ("robz_bighe_gun" b(%b) d(%d))
		else tagged "sg_dh_turret" ("robz_bighe_gun" b(%b) d(%d))
		else tagged "sg_dh_turret_drive" ("robz_bighe_drive" b(%b) d(%d))
		else tagged "sg_dh_gun2" {tags remove "bh_skip"}
		else tagged "sg_dh_trackleft" {tags remove "bh_skip"}
		else tagged "sg_dh_trackright" {tags remove "bh_skip"}
		else tagged "sg_dh_wheel" {tags remove "bh_skip"}
		else tagged "bh_nopart" {tags remove "bh_skip"}
		else tagged "bh_ff" ("robz_bighe_trans" b(%b) d(%d))
		else tagged "bh_fr" ("robz_bighe_engine" d(%e))
		else tagged "bh_fs"
		{if hit_side left ("robz_bighe_track" p(trackleft) b(%b) d(%d))
			else ("robz_bighe_track" p(trackright) b(%b) d(%d))
		}
	}
)

; ---- the entry ----
; ALERT robz_bighe_double and robz_bighe_part_unknown (2026-12-10): see the header. Each costs one tag test per 149+ hit.
(define "robz_bighe_direct"
	{if stuff "fg"
		{tags remove "bh_c1 bh_c2 bh_c3 bh_on bh_gt bh_ff bh_fs bh_fr bh_nopart"}
		{if stuff "shell_super" {tags add "bh_c3 bh_on"}
			else stuff "size_maximum" {tags add "bh_c2 bh_on"}
			else stuff "shell_maximum" {tags add "bh_c1 bh_on"}
		}
		{if tagged "bh_on"
			{if tagged "bh_hit"
				{con "ROBZ-ALERT robz_bighe_double: a 149 mm class direct hit ran twice inside 0.05 s on one unit (two calling class blocks or two shells in one tick), second run skipped, in safety_bighe.inc robz_bighe_direct"}
				else
				{tags add "bh_hit"}
				{delay 0.05 {tags remove "bh_hit"}}
				; group: turret pool only on a unit that has a turret part
				{tags add "bh_nopart"}
				{if tagged "sg_dh_turret" {tags add "bh_gt"}
					else tagged "sg_dh_mantlet" {tags add "bh_gt"}
					else tagged "sg_dh_gun" {tags add "bh_gt"}
					else tagged "sg_dh_gun2" {tags add "bh_gt"}
					else tagged "sg_dh_turret_drive" {tags add "bh_gt"}
				}
				{if tagged "bh_gt" {tags remove "bh_nopart"}
					else tagged "sg_dh_body" {tags remove "bh_nopart"}
					else tagged "sg_dh_engine" {tags remove "bh_nopart"}
					else tagged "sg_dh_transmission" {tags remove "bh_nopart"}
					else tagged "sg_dh_trackleft" {tags remove "bh_nopart"}
					else tagged "sg_dh_trackright" {tags remove "bh_nopart"}
					else tagged "sg_dh_wheel" {tags remove "bh_nopart"}
				}
				{if tagged "bh_nopart"
					{con "ROBZ-ALERT robz_bighe_part_unknown: a 149 mm class direct hit met no pool part first, body pool used and no part roll, in safety_bighe.inc robz_bighe_direct"}
				}
				{if tagged "bh_gt"
					{if not work "turret" 1
						{if not broken "turret" 1 {tags remove "bh_gt"}}
					}
				}
				; face
				{if hit_side front {tags add "bh_ff"}
					else hit_side left {tags add "bh_fs"}
					else hit_side right {tags add "bh_fs"}
					else hit_side back {tags add "bh_fr"}
				}
				{if tagged "bh_gt" {tags remove "bh_ff bh_fr"}}	; turret group: the side numbers on every face (owner: turret near the side)
				; minimum band on the group pool
				{if tagged "bh_gt" ("robz_bighe_class" g(turret))
					else ("robz_bighe_class" g(body))
				}
				; sure part damage, fittings, crew (bh_ff was cleared for the turret group: the gun roll keys on the part)
				{if tagged "bh_c1" ("robz_bighe_parts_by" b(0.6) d(0.2) e(0.1))
					else ("robz_bighe_parts_by" b(1.0) d(0.5) e(0.5))
				}
				{if tagged "bh_c1"
					("crew_shock" crew_shock_time(12))
					{if rand 0.25 {tags add "bh_crew"}}
					else
					("crew_shock" crew_shock_time(15))
					{if rand 0.5 {tags add "bh_crew"}}
				}
				{if tagged "bh_crew"
					{tags remove "bh_crew"}
					{if tagged "bh_gt" {kill_crew "gunner"}
						else tagged "bh_ff" {kill_crew "driver"}
						else tagged "bh_fs" {kill_crew "charger"}
					}
				}
			}
		}
		{tags remove "bh_c1 bh_c2 bh_c3 bh_on bh_gt bh_ff bh_fs bh_fr bh_nopart"}
	}
)

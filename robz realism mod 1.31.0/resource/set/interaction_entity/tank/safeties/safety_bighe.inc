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
;   bh_crew (the crew roll hit), bh_thin / bh_mid / bh_thick (2026-12-22: plate hit up to 37 / 65 / 164 mm,
;   set by safety_pool.inc), bq_gt bq_ff bq_fs (2026-12-22: the crew roll waits for the spall), bh_cm and bq_cm (2026-12-22:
;   hit on the gun or mantlet of a casemate; this hit knocked it out). Read: sg_ff (plate on the nose, safety_pool.inc).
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
;   2026-12-26: from 183 mm up every hull hit knocks out, from 280 mm up every hit; the rows below for c2 and c3 are the old numbers
;   heavy                hold 0.3 + 2 steps  side, turret: hold 0.3   KO 0.5, else 6       knocked out     KO 0.8 / 8
;                        + 10 q              + 6 steps; rear 4 steps
;   super heavy          1 step + 10 q       3 steps                  4 steps              KO 0.5, else 6  KO 0.5 / 6
;   2026-12-22: on a plate up to 37 mm every row reads knocked out; on 38 to 65 mm every vehicle uses the medium row;
;   a super heavy hull front of 66 to 164 mm takes the heavy numbers (2 steps + 10 q, was 1 step + 10 q) from c1.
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
;     2026-12-22: mantlet or gun of a casemate and knocked out by this hit: gunner, charger and commander 0.5 each instead.
;     2026-12-22: not when the hit spalled or broke the turret, that rolled the crew already (safety_spall.inc).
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
		else tagged "sg_dh_trackleft" else tagged "sg_dh_trackright" else tagged "sg_dh_wheel" else ("robz_bighe_ko" g(%g))	; 2026-12-26 owner: "Do R3, R4, R9": 183 to 210 mm on a track or wheel: robz_nearwear.inc rolls. Was: always knocked out
	}
)
(define "robz_bighe_heavy"
	; 2026-12-26 owner: "Do R3, R4, R9": nw_fk = this 149 to 170 mm shell knocks out at once (rolled in robz_nearwear.inc, 0.40). bh_c3 never comes here (bh_thin). The branches changed places: the number of actions is the same.
	;   Was: 149 to 170 mm never on the first hit; bh_c2 front 0.5 else 6 steps, else sure; bh_c3 front 0.8 else 8 steps, else sure
	{if tagged "bh_c2"
		{if tagged "sg_dh_trackleft" else tagged "sg_dh_trackright" else tagged "sg_dh_wheel" else tagged "bh_ff" ("robz_bighe_ko_or" g(%g) k(1.1) s(6))	; 2026-12-26 owner: "A direct hull 203 should also kill every time": 1.1 = sure; a track or wheel: robz_nearwear.inc rolls
			else ("robz_bighe_ko" g(%g))
		}
		else tagged "nw_fk"
		{if tagged "bh_none" ("robz_bighe_ko_or" g(%g) k(0.8) s(8))	; bh_none is never set, the row stays for the numbers in saves
			else ("robz_bighe_ko" g(%g))
		}
		else
		{if tagged "bh_ff" {if rand 0.3 {tags add "wh_%g"}}("robz_wp_add" p(%g) steps(2) cap(10))("robz_wp_addq" p(%g) q(10) cap(10))
			else tagged "bh_fr" ("robz_wp_add" p(%g) steps(4) cap(10))
			else ("robz_bighe_side" g(%g) h(0.3) s(6))
		}
	}
)
(define "robz_bighe_super"
	{if tagged "bh_c1"
		{if tagged "bh_ff"
			; 2026-12-22: 66 to 164 mm plate: the heavy numbers, never weaker than 122 mm there. Was: 1 step + 10 q on every plate
			{if tagged "bh_thick" {if rand 0.3 {tags add "wh_%g"}}("robz_wp_add" p(%g) steps(1) cap(10))}
			("robz_wp_add" p(%g) steps(1) cap(10))("robz_wp_addq" p(%g) q(10) cap(10))
			else ("robz_wp_add" p(%g) steps(3) cap(10))
		}
		else tagged "bh_c2"
		; 2026-12-26 owner: "A direct hull 203 should also kill every time": k = 1.1 on the hull (sure), 0.5 on the turret. Was: hull front 4 steps, all else 0.5. bh_none is never set, the row stays for the numbers in saves
		{if tagged "sg_dh_trackleft" else tagged "sg_dh_trackright" else tagged "sg_dh_wheel" else tagged "bh_none" ("robz_wp_add" p(%g) steps(4) cap(10))
			else ("robz_bighe_ko_or" g(%g) k(%k) s(6))
		}
		else
		{if tagged "bh_ff" ("robz_bighe_ko_or" g(%g) k(0.5) s(6))
			else ("robz_bighe_ko" g(%g))
		}
	}
)
; ALERT robz_bighe_class_unknown (2026-12-10): see the header. Costs nothing on the normal path (final else).
; 2026-12-22 owner: "Armor should degrade more no? And not be invincible from mid sized hits no?", "Do the he system fixes.": the plate that was hit counts first, so a 150 mm shell is
;   never weaker than a 122 mm one there: bh_thin (plate up to 37 mm) = knocked out, bh_mid (38 to 65 mm, a 150 mm shell
;   breaks it) = the medium row on every vehicle; bh_thick (66 to 164 mm): see robz_bighe_super. Marks from robz_wp_big_plate (safety_pool.inc), only on a hull part or mantlet. Was: vehicle class alone
(define "robz_bighe_class"
	{if tagged "armored_car" ("robz_bighe_ko" g(%g))
		else "light_tank" ("robz_bighe_ko" g(%g))
		else tagged "bh_thin" ("robz_bighe_ko" g(%g))
		else tagged "bh_mid" ("robz_bighe_medium" g(%g))
		else "medium_tank" ("robz_bighe_medium" g(%g))
		else "super_heavy_tank" ("robz_bighe_super" g(%g) k(%k))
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
		else tagged "sg_dh_roller" {tags remove "bh_skip"}	; 2026-12-30: mine rollers. Was: bh_nopart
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
		{tags remove "bh_c1 bh_c2 bh_c3 bh_on bh_gt bh_ff bh_fs bh_fr bh_nopart bh_cm"}
		{if stuff "shell_super" {tags add "bh_c3 bh_on bh_thin"}	; 2026-12-26 owner: "How is a heavy tank surviving a karl or other similar size shells with direct hits": bh_thin = knocked out on every face, super heavy too. Was: front 0.8 (heavy), 0.5 (super heavy)
			else stuff "size_maximum" {tags add "bh_c2 bh_on"}
			else stuff "shell_maximum" {tags add "bh_c1 bh_on"}
		}
		; 2026-12-30 owner: "How would you handle the other items that lack wear": a 149 to 170 mm shell on the mine rollers wears or breaks the
		;   rollers (their own pool), the hull stands behind them. The same on rocket tubes and rails above the turret (part guns): the shell
		;   breaks the launcher, its burst does the rest. Larger shells keep the rules below. Was: counted as a hit on the hull, with the alert
		;   robz_bighe_part_unknown
		{if tagged "bh_c1" {if tagged "sg_dh_roller" {tags remove "bh_c1 bh_on"} else component "guns" {tags remove "bh_c1 bh_on"}}}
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
					else tagged "sg_dh_trackleft" {tags remove "bh_nopart nw_fk"}	; 2026-12-26 owner: "Do R3, R4, R9": nw_fk only for a plate
					else tagged "sg_dh_trackright" {tags remove "bh_nopart nw_fk"}
					else tagged "sg_dh_wheel" {tags remove "bh_nopart nw_fk"}
					else tagged "sg_dh_roller" {tags remove "bh_nopart nw_fk"}	; 2026-12-30: mine rollers. Was: the alert below
				}
				{if tagged "bh_nopart"
					{con "ROBZ-ALERT robz_bighe_part_unknown: a 149 mm class direct hit met no pool part first, body pool used and no part roll, in safety_bighe.inc robz_bighe_direct"}
				}
				{if tagged "bh_gt"
					{if not work "turret" 1
						{if not broken "turret" 1 {tags remove "bh_gt"}}
					}
					; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"
					;   (fault B-7): without a real turret (flag turret) a hit on mantlet, gun or drive is a hull hit with the numbers of its
					;   face; a hit on a turret volume stays. Was: the part alone, and casemates have a part turret too
					;   Tag bh_cm = such a hit on a vehicle whose hull pool is not full yet: if this hit fills it, the men behind the gun roll below.
					{if not "turret"
						{if not tagged "sg_dh_turret"
							{tags remove "bh_gt"}
							{if not tagged "wp_body_10" {tags add "bh_cm"}}
						}
					}
				}
				; face
				{if tagged "sg_ff" {tags add "bh_ff"}	; 2026-12-22: a plate on the nose of the M26E4 (safety_pool.inc robz_pool_nose_plate)
					else hit_side front {tags add "bh_ff"}
					else hit_side left {tags add "bh_fs"}
					; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"
					;   (fault B-4): on a unit with the tag sg_rf (M26, T-70, SU-76) the label right is the nose, as in safety_pool.inc.
					;   Only hull plates are labelled that way: a track or wheel met first keeps the side numbers, as on the left flank.
					;   Was: always the side numbers there. A turret hit loses bh_ff again below.
					else hit_side right
					{if tagged "sg_rf"
						{if tagged "sg_dh_trackright" {tags add "bh_fs"}
							else tagged "sg_dh_trackleft" {tags add "bh_fs"}
							else tagged "sg_dh_wheel" {tags add "bh_fs"}
							else {tags add "bh_ff"}
						}
						else {tags add "bh_fs"}
					}
					else hit_side back {tags add "bh_fr"}
				}
				{if tagged "bh_gt" {tags remove "bh_ff bh_fr"}}	; turret group: the side numbers on every face (owner: turret near the side)
				; minimum band on the group pool
				{if tagged "bh_gt" ("robz_bighe_class" g(turret) k(0.5))
					else ("robz_bighe_class" g(body) k(1.1))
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
				; 2026-12-22 owner: "do the spall plan, just dont break the other systems.": one crew roll per hit. The roll waits
				;   for the spall (tank.inc, delay 0): a spall rolled the crew (sp_men) or a broken turret did (sp_tbrk): none here.
				;   Tags bq_gt bq_ff bq_fs carry the place. Was: killed at once, on top of a spall
				; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (review of
				;   fault B-7): a hit on the mantlet of a casemate that knocks it out rolls gunner, loader and commander, 0.5 each, the numbers of
				;   a broken turret (tank.inc on break). Until today the part turret broke there and rolled them. Tag bq_cm. Still one roll per hit
				{tags remove "bq_gt bq_ff bq_fs bq_cm"}
				{if tagged "bh_cm" {if tagged "wp_body_10" {tags add "bq_cm"}}}
				{if tagged "bh_crew"
					{tags remove "bh_crew"}
					{if tagged "bh_gt" {tags add "bq_gt"}
						else tagged "sg_dh_mantlet" {tags add "bq_gt"}	; 2026-12-22 (fault B-7): the gunner sits behind the gun of a casemate too, as before
						else tagged "sg_dh_gun" {tags add "bq_gt"}
						else tagged "sg_dh_turret_drive" {tags add "bq_gt"}
						else tagged "bh_ff" {tags add "bq_ff"}
						else tagged "bh_fs" {tags add "bq_fs"}
					}
				}
				{delay 0
					{delay 0	; one step later than the spall roll, whatever the order of the two
						{if tagged "sp_men"
							else tagged "sp_tbrk"
							else tagged "wp_turret_10"	; 2026-12-22 review fix: a full turret pool rolled gunner, loader and commander, also when the player drives (no sp_tbrk then). Was: none
							else tagged "bq_cm"
							{if rand 0.5 {kill_crew "gunner"}}
							{if rand 0.5 {kill_crew "charger"}}
							{if rand 0.5 {kill_crew "commander"}}
							else tagged "bq_gt" {kill_crew "gunner"}
							else tagged "bq_ff" {kill_crew "driver"}
							else tagged "bq_fs" {kill_crew "charger"}
						}
						{tags remove "bq_gt bq_ff bq_fs bq_cm sp_men"}
					}
				}
			}
		}
		{tags remove "bh_c1 bh_c2 bh_c3 bh_on bh_gt bh_ff bh_fs bh_fr bh_nopart bh_thin bh_mid bh_thick bh_cm sg_ff"}
	}
)

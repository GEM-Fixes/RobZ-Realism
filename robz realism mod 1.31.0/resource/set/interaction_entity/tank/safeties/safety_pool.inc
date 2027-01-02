; safety_pool.inc: the hidden wear pools of RobZ Realism tanks, ONE POOL PER PART (heavy HE plan point 5, 2026-12-10).
; Included in tank.inc, block {"tank"}, after safety_modules.inc and safety_rungs.inc (rung tables from tools/safetygen).
; Not run in the game. Build note: notes/robz-heavy-he-build-CD.md (the interface for other scripts is section 1 there).
;
; 2026-12-10 owner: "Every component should have its own wear pool"; "HE should wear by first volume side hit similar to before but refined"; wear from
;   different shell sizes must add up in the same pool (owner, same day). Plan: notes/robz-heavy-he-mines-shrapnel-plan.md
;   point 5, owner decision 6 (one pool per part, the face kept as a weight inside the body and turret pools).
;   Was: three hull pools pf_ (front), pr_ (rear), ps_ (side, roof, floor), shares pfq_ / prq_ / psq_, holds pf_hold /
;   pr_hold / ps_hold (2026-11-29 W2 and blast fix build b, 951 lines, kept in E:/RobZ Realism/backups/heavyhe/CD/).
;   A first volume that was a track, wheel or gun fed no pool; 20 mm HE could fill a pool; a glacis hit fed the side pool.
;
; What it does
;   One pool per part, 10 steps each: body, turret, mantlet, engine, transmission, trackleft, trackright, gun, gun2,
;   turret_drive, wheel (armoured car wheels share one pool; gun2 = a physically separate second gun only, another
;   fire mode of the same barrel is the gun). Mantlet, mantlet1/2, mantled, hole_man = mantlet (own pool, on the
;   face rung like the hull); mantlet_gun also = mantlet (every mantlet* volume); gun_breech = gun; cupolas = turret (their component); inner volumes, skirts,
;   spaced plates and fittings = body. A shell feeds the pool of the first volume it meets.
;   A burst feeds the pool of EVERY component it reaches, once each, by the energy there ({on blast} below; 2026-12-30 owner: "Can we add handling for blast per component without compromising hitting weak points?").
;   Was: only the first volume of each blast layer.
;   roller = the mine rollers of the block "mine_exploder" (tank.inc), 2026-12-30. Was: no pool, a blast broke them 1 time in 10.
;   Band (how hard the hit was against the plate):
;     body, turret, engine, transmission, mantlet: the plate of that part on the side that was hit, from the unit tags
;       (hull sgf_ sgs_ sgr_, turret sgtf_ sgts_ sgtr_, mantlet = turret front). A blast is front or back by position, a
;       named side fitting = side plate, roof and floor = rear plate.
;       Was (until 2026-12-22): hull and turret shared the front and rear plate of the hull; the side counted as rear.
;     track, wheel, gun, turret_drive: the plate rung of that part by vehicle class (robz_wp_rung_part, sgx_<mm>).
;   Direct HE hit (bullet_hit, stuff fg): band by the shell class (sg_hit_front / _rear / _part); blast: band by the
;   energy at the volume (sg_blast_front / _rear / _part), only above E 3.6 or as the contact burst of a direct hit.
;   Class floor: size_minimum (20 to 50 mm HE) cannot lift the body or turret pool past step 6 unless the
;   plate hit is under 15 mm (5 8 10 13). shell_maximum, size_maximum and shell_super lift every cap to 10.
;   Gun shells of 75 to 128 mm, direct hit (2026-12-22 owner: "Armor should degrade more no? And not be invincible from
;   mid sized hits no?"): no stop on any plate. Wear = k x (plate the shell breaks / plate hit) ^ 1.3 steps, x 1.75 when it can break the plate,
;   from the tags sg_w_* of sg_hit_part (safety_rungs.inc). Plate the shell breaks: 29 mm (75 to 94 mm shell, k 3),
;   38 mm (95 to 105 mm, k 5), 49 mm (114 to 128 mm, k 7). A hit on the engine or transmission wears that part and the body.
;   Mortar bombs, rockets and blasts keep the band table.
;   Was: step 8 at most on thick plate; 75 to 88 mm by vehicle class (light tank full table, others half).
;   Mixed sizes add up: every hit adds to the same pool; a cap stops only that hit, wear already there stays.
;   Full pool (step 10), robz_wp_full_<part>:
;     body           knocked out (robz_pool_ko)
;     turret         turret destroyed, crew roll 0.5 per turret seat, knocked out (robz_pool_ko)
;     engine         working: break (red), engine stops, pool back to 0; broken: destroy (black, robz_mod_engine)
;     transmission   working: break (red) via transmission_break, pool back to 0; broken: destroy (robz_mod_transmission)
;     trackleft/right working: break (red), pool back to 0; broken: destroy (black)
;     gun            working: break (red), pool back to 0; broken: destroy (black, robz_mod_gun)
;     turret_drive   working: break (red), turret stops, pool back to 0; broken: destroy (black)
;     mantlet        elevation jam (gun_rot frozen, 90 s) and gun break (red), pool back to 0; gun broken: destroy
;     gun2           working: break (red), pool back to 0; broken: destroy (black)
;     wheel          the wheel of the hit is destroyed (black), pool back to 0 for the next wheel
;     roller         break (red): the drums come off, the tank lives; pool back to 0, the crew can repair it (tank.inc mine_exploder)
;   Red to black by other hits stays in robz_redblack.inc; torn parts end black there (robz_torn).
;
; Tags (entity tags only, no flag name; the flag table is unchanged)
;   wp_<part>_1 .. wp_<part>_10  step of the pool of that part (one tag at a time, swapped up; none = step 0)
;   wq_<part>_1 .. wq_<part>_19  share of the next step in twentieths; wh_<part> hold of the last step (body, turret)
;   wp_mig  the one-time map of the old pf_ / pr_ / ps_ tags ran on this unit (robz_wp_migrate)
;   scratch of one event: sg_p_<part>, sg_p_any (hull part: body, turret, engine, transmission: module rules),
;     sg_p_face (hull part or mantlet: rung of the vehicle face), sg_wp_any (any pool part), sg_mw (mantlet worn),
;     sg_sv (side fitting), sg_h_front / sg_h_rear / sg_h_side / sg_hf (face), sg_b_* (band, from safety_rungs.inc),
;     sgx_<mm> (part plate rung), sg_c_small / sg_c_mid / sg_c_big (shell class, 0.1 s), sg_cap6 / sg_cap10 / sg_capr (cap mode), sg_wdir
;     (direct hit), sg_lr (last step rolled this hit), sg_wtear (a wheel pool came full), sg_dh / sg_dh_<part> (own-burst
;     marks, 0.1 s), sg_c_gun (gun shell of 75 to 128 mm, 0.1 s), sg_lev (wear by plate), sg_w_* (that wear), sg_hs (side
;     plate), sg_also_b / sg_also_t (body / turret worn too), sg_own, sg_go, sg_ls (layer met a side fitting: floor rule), sg_bh, sg_hd,
;     sg_bp_<part> (this burst already wore the part, 0.5 s), sg_bl_2 (this burst wore the body by two steps or more), sg_nomod (a further
;     part of a burst: no module or jam roll), sg_dhs (the shell of this burst hit a side plate, 0.1 s),
;     sg_gb, sg_gbt, sg_gbk, sg_gbr, sg_gc (floor rule), sg_okf / sg_okr / sg_fb (rung lookup), sg_wpu (plate alert given).
;
; Entry defines for other scripts (workers E 149+ direct, G fragments, H near misses; notes build CD section 1):
;   ("robz_wp_add" p(<part>) steps(<1-10>) cap(<6|8|9|10>))     whole steps
;   ("robz_wp_addq" p(<part>) q(<1|2|3|5|6|10>) cap(<6|8|9|10>))  twentieths of a step
;   ("robz_wp_band" p(<part>))      the part step table on the band tag sg_b_* the caller set; band tags removed after
;   ("robz_wp_rung" p(<part>))      plate rung sgx_<mm> of a track, wheel, gun or turret_drive part
;   ("robz_wp_wheel_tear")          in the hit context after a wheel add: destroy the wheel whose pool came full
;   One last-step roll per hit: {tags remove "sg_lr"} once before the adds of a new hit.
;
; Alerts (ROBZ-ALERT on the console): robz_wp_part_unknown, robz_wp_plate_unknown, robz_wp_old_tags, robz_wp_full_no_part,
;   robz_pool_volume_unknown, robz_pool_half_unknown, robz_pool_rung_tag_missing, robz_floor_no_side,
;   robz_floor_break_missing, robz_pool_ko_twice, robz_pool_side_tag_missing, robz_pool_turret_tag_missing,
;   robz_wp_level_missing, robz_wp_burst_no_side, robz_wp_roller_no_rung. Each is described where it is raised.

; ======================================================================================================================
; TUNING: every number of the part pools is in this block [I, picks of build CD, owner to check]
; ======================================================================================================================
;
; step tables (band -> wear added to the pool of the part met first; q = twentieths of a step)
;   band   hull parts (cap)   track, wheel direct   gun, turret_drive direct   track, wheel, gun, drive by blast
;   d      3 steps  (10)      10 steps (full)       5 steps                    4 steps
;   h      2 steps  (10)      4 steps               3 steps                    2 steps
;   l2     1 step   (9)       1 step                2 steps                    1 step
;   l1     10 q     (9)       10 q                  1 step                     10 q
;   f3     6 q      (8)       6 q                   10 q                       6 q
;   f2     3 q      (8)       3 q                   5 q                        3 q
;   f1     1 q      (8)       1 q                   2 q                        1 q
;   hull caps: sg_cap6 (small HE on body or turret, plate 15 mm or more) all 6; sg_cap10 (149 mm class and up) all 10.
;   reduced hull table sg_capr (2026-12-10 build E, size_small on medium and up, cap 10): d 1 step + 10 q, h 1 step + 3 q,
;     l2 10 q + 5 q, l1 6 q, f3 3 q, f2 2 q, f1 1 q [I] (only d, h, l2 are reached: thinner wear takes the cap 6 rule).
;   non-hull parts: cap 10 for every band (they break, they do not knock out).
;   HIST (src s2): one 100 mm HE hit on Tiger II running gear broke three links ("would have been knocked out"): a 105 mm
;   class direct hit on a track is band d on every track rung below, so it fills the track pool in one hit.
;   WHERE TO TUNE: the step tables live in the handlers robz_wp_steps_<part> (section STEP TABLES, after the pool step
;   defines, because a define must stand before its first use); the part plate rungs in robz_wp_rung_track / _gun just
;   below; the 0.5 last-step roll in robz_wp_top_body / _turret; the turret crew roll in robz_wp_full_turret.

; robz_wp_rung_track / robz_wp_rung_gun: plate rung of a track (wheel) or of the gun (turret drive) by vehicle class.
;   track: armoured car wheel 16, light 25, medium 30, heavy 35 mm; gun and turret drive: armoured car 20, light 25,
;   medium 30, heavy 40 mm [I]. Class tests as robz_pool_rung_front: tag armored_car, flags light_tank / medium_tank /
;   heavy_tank (set on spawn in tank.inc).
; ALERT robz_wp_plate_unknown (2026-12-10): a part pool of a unit with no class tag or flag: the medium rung is used. Once
;   per unit (sg_wpu). Costs nothing on the normal path (final else).
(define "robz_wp_rung_track"
	{if tagged "armored_car" {tags add "sgx_16"}
		else "super_heavy_tank" {tags add "sgx_35"}	; 2026-12-10 worker T audit: super heavy class, heavy rung
		else "heavy_tank" {tags add "sgx_35"}
		else "medium_tank" {tags add "sgx_30"}
		else "light_tank" {tags add "sgx_25"}
		else {tags add "sgx_30"}{if not tagged "sg_wpu" {tags add "sg_wpu"}{con "ROBZ-ALERT robz_wp_plate_unknown: a part pool on a unit with no class tag, the medium track rung is used, in safety_pool.inc robz_wp_rung_track"}}
	}
)
(define "robz_wp_rung_gun"
	{if tagged "armored_car" {tags add "sgx_20"}
		else "super_heavy_tank" {tags add "sgx_40"}	; 2026-12-10 worker T audit: super heavy class, heavy rung
		else "heavy_tank" {tags add "sgx_40"}
		else "medium_tank" {tags add "sgx_30"}
		else "light_tank" {tags add "sgx_25"}
		else {tags add "sgx_30"}{if not tagged "sg_wpu" {tags add "sg_wpu"}{con "ROBZ-ALERT robz_wp_plate_unknown: a part pool on a unit with no class tag, the medium gun rung is used, in safety_pool.inc robz_wp_rung_gun"}}
	}
)

; ======================================================================================================================
; MANTLET AND GUN ELEVATION (2026-12-10, owner: "mantlet should be its own component", "mantlet penetration and wear should be able to break gun elevation and the gun itself")
; ======================================================================================================================
; robz_elev_update: one answer to "may the gun elevate": the vertical drive works and no jam runs.
;   2026-12-22 owner: "some damaged components sometimes dont trigger the function problems". New. A unit without the part
;   vertical_drive counts as working (engine: work with no such part is true).
(define "robz_elev_update"
	{if work "vertical_drive"
		{if tagged "robz_elev_jam"
			{ik_enable "gun_rot" 0}
			else
			{ik_enable "gun_rot" 1}
		}
		else
		{ik_enable "gun_rot" 0}
	}
)
; robz_wp_elev_jam_go: the jam itself, freed by the crew after ELEV_FREE (90 s) or by a gun repair (tank.inc).
(define "robz_wp_elev_jam_go"
	{tags add "robz_elev_jam"}
	{ik_enable "gun_rot" 0}
	{damage_report "gun" "<c(FFFF00)>Gun elevation jammed<c(FFFFFF)>"}
	; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"
	;   (fault B-8): the timer has a name and an older one is ended first, here and on a gun repair (tank.inc). Was: {delay 90 ...}
	;   without a name: after a repair the old timer ran on and freed the next jam too early
	{kill_delay "robz_elev_free"}{kill_delay "robz_load_elev"}	; 2026-12-24 (N-925): the timer set after loading a save (robz_load.inc) ends too, it cannot free this new jam. Was: robz_elev_free only
	{delay 90 "robz_elev_free" {if tagged "robz_elev_jam" {tags remove "robz_elev_jam"}{if not destroyed "gun" 1 ("robz_elev_update")}}}	; ELEV_FREE [I]; 2026-12-22: was {ik_enable "gun_rot" 1}, also with a broken vertical drive
)
; Elevation jam with no engine change: {ik_enable "gun_rot" 0} freezes the elevation bone (modweb interaction/act-flow:
;   "ik_enable bone 0|1, 0 frozen"; tank.inc jams the turret and the vertical drive the same way). Mantlet wear stays
;   in tags: the mantlet PART is never broken or destroyed here (worker T: on 61 units the mantlet sits on the turret or
;   body bone, a broken mantlet part may show that bone as wrecked [T]); its results go on the gun. The gun keeps
;   firing and traversing: only the elevation stops. The crew frees it after ELEV_FREE seconds, or a gun repair frees
;   it at once (tank.inc {on repair}, request in build note CD) [I, T]. No script condition can test that a bone
;   exists: a unit with no gun_rot bone shows "Bone ... not found" in game.log only (modweb logs/warnings).
; TUNING [I] (bigger shell or bigger blast = higher chance):
;   ELEV_FREE 90 s: the crew frees a jam (delay in robz_wp_elev_jam)
;   mantlet wear, pool at step 5 to 9, per wear event: band d 0.30, h 0.20, l2 0.10, l1 0.05, f3 f2 f1 none
;   mantlet pierce (tank.inc mantlet branch, ("robz_mantlet_pierce")): shell_super / size_maximum / shell_maximum 0.60,
;     shell_verybig 0.45, shell_big 0.35, size_small 0.25, size_minimum 0.15, any other round 0.10; HE (fg) +0.10
;     as a second roll. Gun broken or destroyed on a pierce: the existing rows pierce_mantlet__gun_brake / _destroy.
;   full mantlet pool: elevation jam and gun break (red); next full pool on a broken gun: gun destroyed (black).
; ALERT robz_elev_jam_no_gun (2026-12-10): a jam on a unit with no gun part (not working, broken or destroyed): no
;   jam. Costs nothing on the normal path (final else).
(define "robz_wp_elev_jam"
	{if tagged "robz_elev_jam"	; jammed already
		else destroyed "gun" 1	; a dead gun has nothing to jam
		else work "gun" 1 ("robz_wp_elev_jam_go")
		else broken "gun" 1 ("robz_wp_elev_jam_go")
		else {con "ROBZ-ALERT robz_elev_jam_no_gun: a gun elevation jam on a unit with no gun part, no jam, in safety_pool.inc robz_wp_elev_jam"}
	}
)
; robz_wp_mantlet_wear: in robz_wp_feed after the mantlet step table, band tag still set.
(define "robz_wp_mantlet_wear"
	{tags remove "sg_mw"}
	{if tagged "wp_mantlet_5" {tags add "sg_mw"}
		else tagged "wp_mantlet_6" {tags add "sg_mw"}
		else tagged "wp_mantlet_7" {tags add "sg_mw"}
		else tagged "wp_mantlet_8" {tags add "sg_mw"}
		else tagged "wp_mantlet_9" {tags add "sg_mw"}
	}
	{if tagged "sg_mw"
		{tags remove "sg_mw"}
		{if tagged "sg_b_d" {if rand 0.30 ("robz_wp_elev_jam")}
			else tagged "sg_b_h" {if rand 0.20 ("robz_wp_elev_jam")}
			else tagged "sg_b_l2" {if rand 0.10 ("robz_wp_elev_jam")}
			else tagged "sg_b_l1" {if rand 0.05 ("robz_wp_elev_jam")}
		}
	}
)
; robz_mantlet_pierce: one elevation jam roll for a shell that pierced the mantlet (bullet_hit context, ammo tags).
;   Called from tank.inc damage_process_pierce, branch volume "mantlet" (text in build note CD).
(define "robz_mantlet_pierce"
	{if stuff "shell_super" {if rand 0.60 ("robz_wp_elev_jam")}
		else stuff "size_maximum" {if rand 0.60 ("robz_wp_elev_jam")}
		else stuff "shell_maximum" {if rand 0.60 ("robz_wp_elev_jam")}
		else stuff "shell_verybig" {if rand 0.45 ("robz_wp_elev_jam")}
		else stuff "shell_big" {if rand 0.35 ("robz_wp_elev_jam")}
		else stuff "size_small" {if rand 0.25 ("robz_wp_elev_jam")}
		else stuff "size_minimum" {if rand 0.15 ("robz_wp_elev_jam")}
		else rand 0.10 ("robz_wp_elev_jam")
	}
	{if stuff "fg" {if rand 0.10 ("robz_wp_elev_jam")}}
)

; ======================================================================================================================
; ENTRY DEFINES (the interface; build note CD section 1). p = part name as in the header.
; ======================================================================================================================
; robz_wp_wheel_tear: in a hit or blast context, after a wheel add: the current wheel part is destroyed if its pool came
;   full (sg_wtear). Black, as every torn part (robz_redblack.inc rule).
(define "robz_wp_wheel_tear"
	{if tagged "sg_wtear"
		{tags remove "sg_wtear"}
		{if not destroyed {component destroy}}
	}
)
; robz_wp_reset: pool of part p back to step 0 (after a break: the next full pool destroys).
(define "robz_wp_reset" {tags remove "wp_%p_1 wp_%p_2 wp_%p_3 wp_%p_4 wp_%p_5 wp_%p_6 wp_%p_7 wp_%p_8 wp_%p_9 wp_%p_10 wq_%p_1 wq_%p_2 wq_%p_3 wq_%p_4 wq_%p_5 wq_%p_6 wq_%p_7 wq_%p_8 wq_%p_9 wq_%p_10 wq_%p_11 wq_%p_12 wq_%p_13 wq_%p_14 wq_%p_15 wq_%p_16 wq_%p_17 wq_%p_18 wq_%p_19 wh_%p"})

; ======================================================================================================================
; POOL STEPS (generated by E:/arsenal-tmp/wave27/CD/gen_pool.js; one copy for all parts, part = %p)
; ======================================================================================================================
; robz_wp_reach: step 9 to 10, then what a full pool does
(define "robz_wp_reach"
	{tags remove "wp_%p_9 wh_%p"}
	{tags add "wp_%p_10"}
	{call "robz_wp_full_%p"}
)
; robz_wp_top_<part>: the step from 9 to 10. Body and turret (a full pool knocks the vehicle out): one roll per hit
;   (sg_lr), 0.5 to reach step 10, else the hold wh_<part> and the next time the step is due it is sure. Kept from the
;   old pools (blast fix step 6, owner "6 option a") [I, 0.5]. Other parts: sure.
(define "robz_wp_top_body"
	{if tagged "sg_lr"	; the last step was rolled on this hit already
		else tagged "wh_body" ("robz_wp_reach" p(body))
		else rand 0.5 ("robz_wp_reach" p(body))
		else {tags add "wh_body sg_lr"}
	}
)
(define "robz_wp_top_turret"
	{if tagged "sg_lr"	; the last step was rolled on this hit already
		else tagged "wh_turret" ("robz_wp_reach" p(turret))
		else rand 0.5 ("robz_wp_reach" p(turret))
		else {tags add "wh_turret sg_lr"}
	}
)
(define "robz_wp_top_mantlet" ("robz_wp_reach" p(mantlet)))
(define "robz_wp_top_engine" ("robz_wp_reach" p(engine)))
(define "robz_wp_top_transmission" ("robz_wp_reach" p(transmission)))
(define "robz_wp_top_trackleft" ("robz_wp_reach" p(trackleft)))
(define "robz_wp_top_trackright" ("robz_wp_reach" p(trackright)))
(define "robz_wp_top_gun" ("robz_wp_reach" p(gun)))
(define "robz_wp_top_gun2" ("robz_wp_reach" p(gun2)))
(define "robz_wp_top_turret_drive" ("robz_wp_reach" p(turret_drive)))
(define "robz_wp_top_wheel" ("robz_wp_reach" p(wheel)))
(define "robz_wp_top_roller" ("robz_wp_reach" p(roller)))	; 2026-12-30 owner: "How would you handle the other items that lack wear". Was: none

; robz_wp_up_c6: one step up the pool of part p, not past step 6
(define "robz_wp_up_c6"
	{if tagged "wp_%p_10"	; at or above the cap: no step
		else tagged "wp_%p_9"	; at or above the cap: no step
		else tagged "wp_%p_8"	; at or above the cap: no step
		else tagged "wp_%p_7"	; at or above the cap: no step
		else tagged "wp_%p_6"	; at or above the cap: no step
		else tagged "wp_%p_5" {tags remove "wp_%p_5"}{tags add "wp_%p_6"}
		else tagged "wp_%p_4" {tags remove "wp_%p_4"}{tags add "wp_%p_5"}
		else tagged "wp_%p_3" {tags remove "wp_%p_3"}{tags add "wp_%p_4"}
		else tagged "wp_%p_2" {tags remove "wp_%p_2"}{tags add "wp_%p_3"}
		else tagged "wp_%p_1" {tags remove "wp_%p_1"}{tags add "wp_%p_2"}
		else {tags add "wp_%p_1"}
	}
)
; robz_wp_up_c8: one step up the pool of part p, not past step 8
(define "robz_wp_up_c8"
	{if tagged "wp_%p_10"	; at or above the cap: no step
		else tagged "wp_%p_9"	; at or above the cap: no step
		else tagged "wp_%p_8"	; at or above the cap: no step
		else tagged "wp_%p_7" {tags remove "wp_%p_7"}{tags add "wp_%p_8"}
		else tagged "wp_%p_6" {tags remove "wp_%p_6"}{tags add "wp_%p_7"}
		else tagged "wp_%p_5" {tags remove "wp_%p_5"}{tags add "wp_%p_6"}
		else tagged "wp_%p_4" {tags remove "wp_%p_4"}{tags add "wp_%p_5"}
		else tagged "wp_%p_3" {tags remove "wp_%p_3"}{tags add "wp_%p_4"}
		else tagged "wp_%p_2" {tags remove "wp_%p_2"}{tags add "wp_%p_3"}
		else tagged "wp_%p_1" {tags remove "wp_%p_1"}{tags add "wp_%p_2"}
		else {tags add "wp_%p_1"}
	}
)
; robz_wp_up_c9: one step up the pool of part p, not past step 9
(define "robz_wp_up_c9"
	{if tagged "wp_%p_10"	; at or above the cap: no step
		else tagged "wp_%p_9"	; at or above the cap: no step
		else tagged "wp_%p_8" {tags remove "wp_%p_8"}{tags add "wp_%p_9"}
		else tagged "wp_%p_7" {tags remove "wp_%p_7"}{tags add "wp_%p_8"}
		else tagged "wp_%p_6" {tags remove "wp_%p_6"}{tags add "wp_%p_7"}
		else tagged "wp_%p_5" {tags remove "wp_%p_5"}{tags add "wp_%p_6"}
		else tagged "wp_%p_4" {tags remove "wp_%p_4"}{tags add "wp_%p_5"}
		else tagged "wp_%p_3" {tags remove "wp_%p_3"}{tags add "wp_%p_4"}
		else tagged "wp_%p_2" {tags remove "wp_%p_2"}{tags add "wp_%p_3"}
		else tagged "wp_%p_1" {tags remove "wp_%p_1"}{tags add "wp_%p_2"}
		else {tags add "wp_%p_1"}
	}
)
; robz_wp_up_c10: one step up the pool of part p, not past step 10; 9 to 10 through robz_wp_top_<part>
(define "robz_wp_up_c10"
	{if tagged "wp_%p_10"	; at or above the cap: no step
		else tagged "wp_%p_9" ("robz_wp_top_%p")
		else tagged "wp_%p_8" {tags remove "wp_%p_8"}{tags add "wp_%p_9"}
		else tagged "wp_%p_7" {tags remove "wp_%p_7"}{tags add "wp_%p_8"}
		else tagged "wp_%p_6" {tags remove "wp_%p_6"}{tags add "wp_%p_7"}
		else tagged "wp_%p_5" {tags remove "wp_%p_5"}{tags add "wp_%p_6"}
		else tagged "wp_%p_4" {tags remove "wp_%p_4"}{tags add "wp_%p_5"}
		else tagged "wp_%p_3" {tags remove "wp_%p_3"}{tags add "wp_%p_4"}
		else tagged "wp_%p_2" {tags remove "wp_%p_2"}{tags add "wp_%p_3"}
		else tagged "wp_%p_1" {tags remove "wp_%p_1"}{tags add "wp_%p_2"}
		else {tags add "wp_%p_1"}
	}
)
; robz_wp_s<n>: n whole steps, each through robz_wp_up_c<cap>
(define "robz_wp_s1" ("robz_wp_up_c%cap" p(%p)))
(define "robz_wp_s2" ("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p)))
(define "robz_wp_s3" ("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p)))
(define "robz_wp_s4" ("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p)))
(define "robz_wp_s5" ("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p)))
(define "robz_wp_s6" ("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p)))
(define "robz_wp_s7" ("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p)))
(define "robz_wp_s8" ("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p)))
(define "robz_wp_s9" ("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p)))
(define "robz_wp_s10" ("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p))("robz_wp_up_c%cap" p(%p)))
; robz_wp_q1_c6: 1 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c6; nothing at or above step 6
(define "robz_wp_q1_c6"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wp_%p_8"	; at or above the cap: nothing
		else tagged "wp_%p_7"	; at or above the cap: nothing
		else tagged "wp_%p_6"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_19"}
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_18"}
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_17"}
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_16"}
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_15"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_14"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_13"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_12"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_11"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_10"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_9"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_8"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_7"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_6"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_5"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_4"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_3"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_2"}
		else {tags add "wq_%p_1"}
	}
)
; robz_wp_q2_c6: 2 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c6; nothing at or above step 6
(define "robz_wp_q2_c6"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wp_%p_8"	; at or above the cap: nothing
		else tagged "wp_%p_7"	; at or above the cap: nothing
		else tagged "wp_%p_6"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_1"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_19"}
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_18"}
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_17"}
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_16"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_15"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_14"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_13"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_12"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_11"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_10"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_9"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_8"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_7"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_6"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_5"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_4"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_3"}
		else {tags add "wq_%p_2"}
	}
)
; robz_wp_q3_c6: 3 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c6; nothing at or above step 6
(define "robz_wp_q3_c6"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wp_%p_8"	; at or above the cap: nothing
		else tagged "wp_%p_7"	; at or above the cap: nothing
		else tagged "wp_%p_6"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_2"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_1"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_19"}
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_18"}
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_17"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_16"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_15"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_14"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_13"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_12"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_11"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_10"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_9"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_8"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_7"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_6"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_5"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_4"}
		else {tags add "wq_%p_3"}
	}
)
; robz_wp_q5_c6: 5 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c6; nothing at or above step 6
(define "robz_wp_q5_c6"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wp_%p_8"	; at or above the cap: nothing
		else tagged "wp_%p_7"	; at or above the cap: nothing
		else tagged "wp_%p_6"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_4"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_3"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_2"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_1"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_19"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_18"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_17"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_16"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_15"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_14"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_13"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_12"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_11"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_10"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_9"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_8"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_7"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_6"}
		else {tags add "wq_%p_5"}
	}
)
; robz_wp_q6_c6: 6 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c6; nothing at or above step 6
(define "robz_wp_q6_c6"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wp_%p_8"	; at or above the cap: nothing
		else tagged "wp_%p_7"	; at or above the cap: nothing
		else tagged "wp_%p_6"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_5"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_4"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_3"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_2"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_1"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_19"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_18"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_17"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_16"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_15"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_14"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_13"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_12"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_11"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_10"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_9"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_8"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_7"}
		else {tags add "wq_%p_6"}
	}
)
; robz_wp_q10_c6: 10 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c6; nothing at or above step 6
(define "robz_wp_q10_c6"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wp_%p_8"	; at or above the cap: nothing
		else tagged "wp_%p_7"	; at or above the cap: nothing
		else tagged "wp_%p_6"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_9"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_8"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_7"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_6"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_5"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_4"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_3"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_2"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_1"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}("robz_wp_up_c6" p(%p))
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_19"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_18"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_17"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_16"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_15"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_14"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_13"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_12"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_11"}
		else {tags add "wq_%p_10"}
	}
)
; robz_wp_q1_c8: 1 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c8; nothing at or above step 8
(define "robz_wp_q1_c8"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wp_%p_8"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_19"}
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_18"}
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_17"}
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_16"}
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_15"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_14"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_13"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_12"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_11"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_10"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_9"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_8"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_7"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_6"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_5"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_4"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_3"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_2"}
		else {tags add "wq_%p_1"}
	}
)
; robz_wp_q2_c8: 2 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c8; nothing at or above step 8
(define "robz_wp_q2_c8"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wp_%p_8"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_1"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_19"}
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_18"}
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_17"}
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_16"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_15"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_14"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_13"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_12"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_11"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_10"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_9"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_8"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_7"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_6"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_5"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_4"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_3"}
		else {tags add "wq_%p_2"}
	}
)
; robz_wp_q3_c8: 3 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c8; nothing at or above step 8
(define "robz_wp_q3_c8"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wp_%p_8"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_2"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_1"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_19"}
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_18"}
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_17"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_16"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_15"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_14"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_13"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_12"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_11"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_10"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_9"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_8"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_7"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_6"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_5"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_4"}
		else {tags add "wq_%p_3"}
	}
)
; robz_wp_q5_c8: 5 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c8; nothing at or above step 8
(define "robz_wp_q5_c8"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wp_%p_8"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_4"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_3"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_2"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_1"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_19"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_18"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_17"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_16"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_15"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_14"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_13"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_12"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_11"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_10"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_9"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_8"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_7"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_6"}
		else {tags add "wq_%p_5"}
	}
)
; robz_wp_q6_c8: 6 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c8; nothing at or above step 8
(define "robz_wp_q6_c8"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wp_%p_8"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_5"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_4"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_3"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_2"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_1"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_19"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_18"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_17"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_16"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_15"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_14"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_13"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_12"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_11"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_10"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_9"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_8"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_7"}
		else {tags add "wq_%p_6"}
	}
)
; robz_wp_q10_c8: 10 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c8; nothing at or above step 8
(define "robz_wp_q10_c8"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wp_%p_8"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_9"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_8"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_7"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_6"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_5"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_4"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_3"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_2"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_1"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}("robz_wp_up_c8" p(%p))
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_19"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_18"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_17"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_16"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_15"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_14"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_13"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_12"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_11"}
		else {tags add "wq_%p_10"}
	}
)
; robz_wp_q1_c9: 1 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c9; nothing at or above step 9
(define "robz_wp_q1_c9"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_19"}
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_18"}
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_17"}
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_16"}
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_15"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_14"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_13"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_12"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_11"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_10"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_9"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_8"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_7"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_6"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_5"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_4"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_3"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_2"}
		else {tags add "wq_%p_1"}
	}
)
; robz_wp_q2_c9: 2 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c9; nothing at or above step 9
(define "robz_wp_q2_c9"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_1"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_19"}
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_18"}
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_17"}
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_16"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_15"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_14"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_13"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_12"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_11"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_10"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_9"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_8"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_7"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_6"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_5"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_4"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_3"}
		else {tags add "wq_%p_2"}
	}
)
; robz_wp_q3_c9: 3 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c9; nothing at or above step 9
(define "robz_wp_q3_c9"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_2"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_1"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_19"}
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_18"}
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_17"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_16"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_15"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_14"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_13"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_12"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_11"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_10"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_9"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_8"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_7"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_6"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_5"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_4"}
		else {tags add "wq_%p_3"}
	}
)
; robz_wp_q5_c9: 5 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c9; nothing at or above step 9
(define "robz_wp_q5_c9"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_4"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_3"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_2"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_1"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_19"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_18"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_17"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_16"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_15"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_14"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_13"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_12"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_11"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_10"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_9"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_8"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_7"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_6"}
		else {tags add "wq_%p_5"}
	}
)
; robz_wp_q6_c9: 6 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c9; nothing at or above step 9
(define "robz_wp_q6_c9"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_5"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_4"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_3"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_2"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_1"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_19"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_18"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_17"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_16"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_15"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_14"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_13"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_12"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_11"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_10"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_9"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_8"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_7"}
		else {tags add "wq_%p_6"}
	}
)
; robz_wp_q10_c9: 10 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c9; nothing at or above step 9
(define "robz_wp_q10_c9"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wp_%p_9"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_9"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_8"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_7"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_6"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_5"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_4"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_3"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_2"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_1"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}("robz_wp_up_c9" p(%p))
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_19"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_18"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_17"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_16"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_15"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_14"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_13"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_12"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_11"}
		else {tags add "wq_%p_10"}
	}
)
; robz_wp_q1_c10: 1 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c10; nothing at or above step 10
(define "robz_wp_q1_c10"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_19"}
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_18"}
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_17"}
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_16"}
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_15"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_14"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_13"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_12"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_11"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_10"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_9"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_8"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_7"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_6"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_5"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_4"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_3"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_2"}
		else {tags add "wq_%p_1"}
	}
)
; robz_wp_q2_c10: 2 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c10; nothing at or above step 10
(define "robz_wp_q2_c10"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_1"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_19"}
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_18"}
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_17"}
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_16"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_15"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_14"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_13"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_12"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_11"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_10"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_9"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_8"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_7"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_6"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_5"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_4"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_3"}
		else {tags add "wq_%p_2"}
	}
)
; robz_wp_q3_c10: 3 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c10; nothing at or above step 10
(define "robz_wp_q3_c10"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_2"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_1"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_19"}
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_18"}
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_17"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_16"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_15"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_14"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_13"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_12"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_11"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_10"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_9"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_8"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_7"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_6"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_5"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_4"}
		else {tags add "wq_%p_3"}
	}
)
; robz_wp_q5_c10: 5 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c10; nothing at or above step 10
(define "robz_wp_q5_c10"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_4"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_3"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_2"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_1"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_19"}
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_18"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_17"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_16"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_15"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_14"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_13"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_12"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_11"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_10"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_9"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_8"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_7"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_6"}
		else {tags add "wq_%p_5"}
	}
)
; robz_wp_q6_c10: 6 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c10; nothing at or above step 10
(define "robz_wp_q6_c10"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_5"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_4"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_3"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_2"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_1"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_19"}
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_18"}
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_17"}
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}{tags add "wq_%p_16"}
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_15"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_14"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_13"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_12"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_11"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_10"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_9"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_8"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_7"}
		else {tags add "wq_%p_6"}
	}
)
; robz_wp_q10_c10: 10 twentieths of a step to part p (wq_), a full step carries into robz_wp_up_c10; nothing at or above step 10
(define "robz_wp_q10_c10"
	{if tagged "wp_%p_10"	; at or above the cap: nothing
		else tagged "wq_%p_19" {tags remove "wq_%p_19"}{tags add "wq_%p_9"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_18" {tags remove "wq_%p_18"}{tags add "wq_%p_8"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_17" {tags remove "wq_%p_17"}{tags add "wq_%p_7"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_16" {tags remove "wq_%p_16"}{tags add "wq_%p_6"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_15" {tags remove "wq_%p_15"}{tags add "wq_%p_5"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_14" {tags remove "wq_%p_14"}{tags add "wq_%p_4"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_13" {tags remove "wq_%p_13"}{tags add "wq_%p_3"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_12" {tags remove "wq_%p_12"}{tags add "wq_%p_2"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_11" {tags remove "wq_%p_11"}{tags add "wq_%p_1"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_10" {tags remove "wq_%p_10"}("robz_wp_up_c10" p(%p))
		else tagged "wq_%p_9" {tags remove "wq_%p_9"}{tags add "wq_%p_19"}
		else tagged "wq_%p_8" {tags remove "wq_%p_8"}{tags add "wq_%p_18"}
		else tagged "wq_%p_7" {tags remove "wq_%p_7"}{tags add "wq_%p_17"}
		else tagged "wq_%p_6" {tags remove "wq_%p_6"}{tags add "wq_%p_16"}
		else tagged "wq_%p_5" {tags remove "wq_%p_5"}{tags add "wq_%p_15"}
		else tagged "wq_%p_4" {tags remove "wq_%p_4"}{tags add "wq_%p_14"}
		else tagged "wq_%p_3" {tags remove "wq_%p_3"}{tags add "wq_%p_13"}
		else tagged "wq_%p_2" {tags remove "wq_%p_2"}{tags add "wq_%p_12"}
		else tagged "wq_%p_1" {tags remove "wq_%p_1"}{tags add "wq_%p_11"}
		else {tags add "wq_%p_10"}
	}
)

; robz_wp_add: add whole steps (1..10) to the pool of part p, not past step cap (6, 8, 9 or 10).
(define "robz_wp_add" ("robz_wp_s%steps" p(%p) cap(%cap)))
; robz_wp_addq: add q twentieths of a step (q = 1, 2, 3, 5, 6 or 10) to the pool of part p, not past step cap.
(define "robz_wp_addq" ("robz_wp_q%q_c%cap" p(%p)))
; ======================================================================================================================
; RUNGS OF THE VEHICLE FACES (unchanged from 2026-11-29)
; ======================================================================================================================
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

; robz_wp_rung_part: the plate rung sgx_<mm> of the track, wheel, gun or turret drive part of this event (sg_p_*).
; ALERT robz_wp_part_unknown (2026-12-10): no part tag of a non-hull pool reached the rung lookup: no rung, no wear.
;   Costs nothing on the normal path (final else).
(define "robz_wp_rung_part"
	{tags remove "sgx_16 sgx_20 sgx_25 sgx_30 sgx_35 sgx_40"}
	{if tagged "sg_p_trackleft" ("robz_wp_rung_track")
		else tagged "sg_p_trackright" ("robz_wp_rung_track")
		else tagged "sg_p_wheel" ("robz_wp_rung_track")
		else tagged "sg_p_gun" ("robz_wp_rung_gun")
		else tagged "sg_p_gun2" ("robz_wp_rung_gun")
		else tagged "sg_p_turret_drive" ("robz_wp_rung_gun")
		else tagged "sg_p_roller" {if volume "roller" {tags add "sgx_30"} else {tags add "sgx_70"}}	; 2026-12-30: T-34 discs 30 mm, Sherman discs 76 mm (the plates of the units). Was: none
		else {con "ROBZ-ALERT robz_wp_part_unknown: a part rung was asked with no track, wheel, gun or turret_drive part tag, no wear, in safety_pool.inc robz_wp_rung_part"}
	}
)

; robz_wp_rung: the plate rung tag sgx_<mm> of part p (track, wheel, gun, turret_drive); remove sgx_* after use.
(define "robz_wp_rung"
	{tags add "sg_p_%p"}
	("robz_wp_rung_part")
	{tags remove "sg_p_%p"}
)
; robz_wp_band: the step table of part p on the band tag the caller set; then the band and mode tags are removed.
(define "robz_wp_band"
	{call "robz_wp_steps_%p"}
	{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1 sg_lr sg_cap6 sg_cap10 sg_capr"}
)
; ======================================================================================================================
; STEP TABLES and FULL POOLS (tuning numbers, see the TUNING block at the top)
; ======================================================================================================================
; robz_wp_steps_<part>: the step table of each part, run by {call} so the table expands once per part (size of the
;   script). Reads the band tag sg_b_* and the mode tags sg_cap6 / sg_cap10 / sg_wdir.
; ---- 2026-12-22 owner: "Armor should degrade more no? And not be invincible from mid sized hits no?", "Do the he system fixes." ----
; robz_wp_plate: the plate tag %t_<mm> of this unit (safetygen) as the scratch rung sgx_<mm>; sg_px = found.
(define "robz_wp_plate"
		{if tagged "%t_5" {tags add "sgx_5 sg_px"}
		else tagged "%t_8" {tags add "sgx_8 sg_px"}
		else tagged "%t_10" {tags add "sgx_10 sg_px"}
		else tagged "%t_13" {tags add "sgx_13 sg_px"}
		else tagged "%t_16" {tags add "sgx_16 sg_px"}
		else tagged "%t_20" {tags add "sgx_20 sg_px"}
		else tagged "%t_25" {tags add "sgx_25 sg_px"}
		else tagged "%t_30" {tags add "sgx_30 sg_px"}
		else tagged "%t_35" {tags add "sgx_35 sg_px"}
		else tagged "%t_40" {tags add "sgx_40 sg_px"}
		else tagged "%t_45" {tags add "sgx_45 sg_px"}
		else tagged "%t_50" {tags add "sgx_50 sg_px"}
		else tagged "%t_60" {tags add "sgx_60 sg_px"}
		else tagged "%t_70" {tags add "sgx_70 sg_px"}
		else tagged "%t_80" {tags add "sgx_80 sg_px"}
		else tagged "%t_90" {tags add "sgx_90 sg_px"}
		else tagged "%t_100" {tags add "sgx_100 sg_px"}
		else tagged "%t_120" {tags add "sgx_120 sg_px"}
		else tagged "%t_150" {tags add "sgx_150 sg_px"}
		else tagged "%t_180" {tags add "sgx_180 sg_px"}
		else tagged "%t_220" {tags add "sgx_220 sg_px"}
		else tagged "%t_260" {tags add "sgx_260 sg_px"}
	}
)
; robz_wp_plate_pick: the plate of the hull part or mantlet of this event, from sg_p_* and the face tag sg_h_*:
;   mantlet = turret front; turret = its own front, side or rear; everything else = the hull front, side or rear.
;   sg_hs = a real side (left, right or a side fitting); roof and floor read the rear plate as before. Run by {call}, once per event.
;   Was: front hits the front tag, every other face the rear tag, hull and turret alike.
; ALERT robz_pool_turret_tag_missing (2026-12-22): a turret was hit and the unit has no turret plate tag (safetygen not run on it):
;   its hull plate is used. Once per unit (sg_okt).
; ALERT robz_pool_side_tag_missing (2026-12-22): a unit has a rear tag of its own but no side tag: its rear plate is used. Once per
;   unit (sg_oks). A unit on the class plate (sg_fb) is not told again.
{on "robz_wp_plate_pick"
	{if tagged "sg_p_mantlet" ("robz_wp_plate" t(sgtf))
		else tagged "sg_p_turret"
		{if tagged "sg_h_front" ("robz_wp_plate" t(sgtf))
			else tagged "sg_hs" ("robz_wp_plate" t(sgts))
			else ("robz_wp_plate" t(sgtr))
		}
		{if not tagged "sg_px" {if not tagged "sg_okt" {if not tagged "sg_fb"
			{tags add "sg_okt"}
			{con "ROBZ-ALERT robz_pool_turret_tag_missing: a unit has no turret plate tag, its hull plate is used, in safety_pool.inc robz_wp_plate_pick"}
		}}}
	}
	{if not tagged "sg_px"
		{if tagged "sg_h_front" ("robz_wp_plate" t(sgf))
			else tagged "sg_hs" ("robz_wp_plate" t(sgs))
			else ("robz_wp_plate" t(sgr))
		}
	}
	{if not tagged "sg_px"
		{if tagged "sg_hs" {if not tagged "sg_oks" {if not tagged "sg_fb"
			{tags add "sg_oks"}
			{con "ROBZ-ALERT robz_pool_side_tag_missing: a unit has no side plate tag, its rear plate is used, in safety_pool.inc robz_wp_plate_pick"}
		}}}
		("robz_wp_plate" t(sgr))
	}
	{tags remove "sg_px"}
}
; robz_wp_plate_off: all scratch tags of the plate and of the wear of one event off.
(define "robz_wp_plate_off"
	{tags remove "sgx_5 sgx_8 sgx_10 sgx_13 sgx_16 sgx_20 sgx_25 sgx_30 sgx_35 sgx_40 sgx_45 sgx_50 sgx_60 sgx_70 sgx_80 sgx_90 sgx_100 sgx_120 sgx_150 sgx_180 sgx_220 sgx_260 sg_px sg_hs sg_lev sg_also_b sg_also_t sg_w_on sg_w_sure sg_w_s8 sg_w_s4 sg_w_s2 sg_w_s1 sg_w_q10 sg_w_q6 sg_w_q5 sg_w_q3 sg_w_q2 sg_w_q1"}
)
; robz_wp_levels: wear of a direct hit of a 75 to 128 mm gun shell on part p: whole steps sg_w_s<n> plus twentieths sg_w_q<n>,
;   all added up, set by sg_hit_part of safety_rungs.inc from shell size and plate. sg_w_sure: far more than a full pool, the
;   last step is then sure (hold wh_<part>). No stop below step 10: every hit counts, enough hits always finish the pool.
;   Was: the band tables below, with sg_capr, sg_cap6 and the stops at step 8 and 9.
(define "robz_wp_levels"
	{if tagged "sg_w_sure" {tags add "wh_%p"}}
	{if tagged "sg_w_s8" ("robz_wp_add" p(%p) steps(8) cap(10))}
	{if tagged "sg_w_s4" ("robz_wp_add" p(%p) steps(4) cap(10))}
	{if tagged "sg_w_s2" ("robz_wp_add" p(%p) steps(2) cap(10))}
	{if tagged "sg_w_s1" ("robz_wp_add" p(%p) steps(1) cap(10))}
	{if tagged "sg_w_q10" ("robz_wp_addq" p(%p) q(10) cap(10))}
	{if tagged "sg_w_q6" ("robz_wp_addq" p(%p) q(6) cap(10))}
	{if tagged "sg_w_q5" ("robz_wp_addq" p(%p) q(5) cap(10))}
	{if tagged "sg_w_q3" ("robz_wp_addq" p(%p) q(3) cap(10))}
	{if tagged "sg_w_q2" ("robz_wp_addq" p(%p) q(2) cap(10))}
	{if tagged "sg_w_q1" ("robz_wp_addq" p(%p) q(1) cap(10))}
)
; robz_wp_big_plate: plate mark of a direct hit of 149 mm and up for safety_bighe.inc: bh_thin = up to 37 mm, bh_mid = 38 to 65 mm,
;   bh_thick = 66 to 164 mm. So a 150 mm shell is never weaker than a 122 mm one on the same plate. Was: none
(define "robz_wp_big_plate"
	{if tagged "sgx_5" {tags add "bh_thin"}
		else tagged "sgx_8" {tags add "bh_thin"}
		else tagged "sgx_10" {tags add "bh_thin"}
		else tagged "sgx_13" {tags add "bh_thin"}
		else tagged "sgx_16" {tags add "bh_thin"}
		else tagged "sgx_20" {tags add "bh_thin"}
		else tagged "sgx_25" {tags add "bh_thin"}
		else tagged "sgx_30" {tags add "bh_thin"}
		else tagged "sgx_35" {tags add "bh_thin"}
		else tagged "sgx_40" {tags add "bh_mid"}
		else tagged "sgx_45" {tags add "bh_mid"}
		else tagged "sgx_50" {tags add "bh_mid"}
		else tagged "sgx_60" {tags add "bh_mid"}
		else tagged "sgx_70" {tags add "bh_thick"}
		else tagged "sgx_80" {tags add "bh_thick"}
		else tagged "sgx_90" {tags add "bh_thick"}
		else tagged "sgx_100" {tags add "bh_thick"}
		else tagged "sgx_120" {tags add "bh_thick"}
		else tagged "sgx_150" {tags add "bh_thick"}
	}
)
{on "robz_wp_steps_body"
	{if tagged "sg_lev" ("robz_wp_levels" p(body))
		else tagged "sg_cap6"
		{if tagged "sg_b_d" ("robz_wp_add" p(body) steps(3) cap(6))
			else tagged "sg_b_h" ("robz_wp_add" p(body) steps(2) cap(6))
			else tagged "sg_b_l2" ("robz_wp_add" p(body) steps(1) cap(6))
			else tagged "sg_b_l1" ("robz_wp_addq" p(body) q(10) cap(6))
			else tagged "sg_b_f3" ("robz_wp_addq" p(body) q(6) cap(6))
			else tagged "sg_b_f2" ("robz_wp_addq" p(body) q(3) cap(6))
			else tagged "sg_b_f1" ("robz_wp_addq" p(body) q(1) cap(6))
		}
		else tagged "sg_cap10"
		{if tagged "sg_b_d" ("robz_wp_add" p(body) steps(3) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(body) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(body) steps(1) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(body) q(10) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(body) q(6) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(body) q(3) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(body) q(1) cap(10))
		}
		else tagged "sg_capr"	; 2026-12-10 build E (owner: "side hits should still do wear"): size_small on medium and up, reduced table, cap 10. Was: none
		{if tagged "sg_b_d" ("robz_wp_add" p(body) steps(1) cap(10))("robz_wp_addq" p(body) q(10) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(body) steps(1) cap(10))("robz_wp_addq" p(body) q(3) cap(10))
			else tagged "sg_b_l2" ("robz_wp_addq" p(body) q(10) cap(10))("robz_wp_addq" p(body) q(5) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(body) q(6) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(body) q(3) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(body) q(2) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(body) q(1) cap(10))
		}
		else
		{if tagged "sg_b_d" ("robz_wp_add" p(body) steps(3) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(body) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(body) steps(1) cap(9))
			else tagged "sg_b_l1" ("robz_wp_addq" p(body) q(10) cap(9))
			else tagged "sg_b_f3" ("robz_wp_addq" p(body) q(6) cap(8))
			else tagged "sg_b_f2" ("robz_wp_addq" p(body) q(3) cap(8))
			else tagged "sg_b_f1" ("robz_wp_addq" p(body) q(1) cap(8))
		}
	}
}
{on "robz_wp_steps_turret"
	{if tagged "sg_lev" ("robz_wp_levels" p(turret))	; 2026-12-22: 75 to 128 mm gun shell, see robz_wp_levels. Was: none
		else tagged "sg_cap6"
		{if tagged "sg_b_d" ("robz_wp_add" p(turret) steps(3) cap(6))
			else tagged "sg_b_h" ("robz_wp_add" p(turret) steps(2) cap(6))
			else tagged "sg_b_l2" ("robz_wp_add" p(turret) steps(1) cap(6))
			else tagged "sg_b_l1" ("robz_wp_addq" p(turret) q(10) cap(6))
			else tagged "sg_b_f3" ("robz_wp_addq" p(turret) q(6) cap(6))
			else tagged "sg_b_f2" ("robz_wp_addq" p(turret) q(3) cap(6))
			else tagged "sg_b_f1" ("robz_wp_addq" p(turret) q(1) cap(6))
		}
		else tagged "sg_cap10"
		{if tagged "sg_b_d" ("robz_wp_add" p(turret) steps(3) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(turret) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(turret) steps(1) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(turret) q(10) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(turret) q(6) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(turret) q(3) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(turret) q(1) cap(10))
		}
		else tagged "sg_capr"	; 2026-12-10 build E (owner: "side hits should still do wear"): size_small on medium and up, reduced table, cap 10. Was: none
		{if tagged "sg_b_d" ("robz_wp_add" p(turret) steps(1) cap(10))("robz_wp_addq" p(turret) q(10) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(turret) steps(1) cap(10))("robz_wp_addq" p(turret) q(3) cap(10))
			else tagged "sg_b_l2" ("robz_wp_addq" p(turret) q(10) cap(10))("robz_wp_addq" p(turret) q(5) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(turret) q(6) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(turret) q(3) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(turret) q(2) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(turret) q(1) cap(10))
		}
		else
		{if tagged "sg_b_d" ("robz_wp_add" p(turret) steps(3) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(turret) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(turret) steps(1) cap(9))
			else tagged "sg_b_l1" ("robz_wp_addq" p(turret) q(10) cap(9))
			else tagged "sg_b_f3" ("robz_wp_addq" p(turret) q(6) cap(8))
			else tagged "sg_b_f2" ("robz_wp_addq" p(turret) q(3) cap(8))
			else tagged "sg_b_f1" ("robz_wp_addq" p(turret) q(1) cap(8))
		}
	}
}
{on "robz_wp_steps_mantlet"	; turret front plate, hull step numbers, cap 10 for every band
	{if tagged "sg_lev" ("robz_wp_levels" p(mantlet))	; 2026-12-22: 75 to 128 mm gun shell, see robz_wp_levels. Was: none
		else tagged "sg_b_d" ("robz_wp_add" p(mantlet) steps(3) cap(10))
		else tagged "sg_b_h" ("robz_wp_add" p(mantlet) steps(2) cap(10))
		else tagged "sg_b_l2" ("robz_wp_add" p(mantlet) steps(1) cap(10))
		else tagged "sg_b_l1" ("robz_wp_addq" p(mantlet) q(10) cap(10))
		else tagged "sg_b_f3" ("robz_wp_addq" p(mantlet) q(6) cap(10))
		else tagged "sg_b_f2" ("robz_wp_addq" p(mantlet) q(3) cap(10))
		else tagged "sg_b_f1" ("robz_wp_addq" p(mantlet) q(1) cap(10))
	}
}
{on "robz_wp_steps_engine"
	{if tagged "sg_lev" ("robz_wp_levels" p(engine))	; 2026-12-22: 75 to 128 mm gun shell, see robz_wp_levels. Was: none
		else tagged "sg_cap6"
		{if tagged "sg_b_d" ("robz_wp_add" p(engine) steps(3) cap(6))
			else tagged "sg_b_h" ("robz_wp_add" p(engine) steps(2) cap(6))
			else tagged "sg_b_l2" ("robz_wp_add" p(engine) steps(1) cap(6))
			else tagged "sg_b_l1" ("robz_wp_addq" p(engine) q(10) cap(6))
			else tagged "sg_b_f3" ("robz_wp_addq" p(engine) q(6) cap(6))
			else tagged "sg_b_f2" ("robz_wp_addq" p(engine) q(3) cap(6))
			else tagged "sg_b_f1" ("robz_wp_addq" p(engine) q(1) cap(6))
		}
		else tagged "sg_cap10"
		{if tagged "sg_b_d" ("robz_wp_add" p(engine) steps(3) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(engine) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(engine) steps(1) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(engine) q(10) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(engine) q(6) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(engine) q(3) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(engine) q(1) cap(10))
		}
		else tagged "sg_capr"	; 2026-12-10 build E (owner: "side hits should still do wear"): size_small on medium and up, reduced table, cap 10. Was: none
		{if tagged "sg_b_d" ("robz_wp_add" p(engine) steps(1) cap(10))("robz_wp_addq" p(engine) q(10) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(engine) steps(1) cap(10))("robz_wp_addq" p(engine) q(3) cap(10))
			else tagged "sg_b_l2" ("robz_wp_addq" p(engine) q(10) cap(10))("robz_wp_addq" p(engine) q(5) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(engine) q(6) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(engine) q(3) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(engine) q(2) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(engine) q(1) cap(10))
		}
		else
		{if tagged "sg_b_d" ("robz_wp_add" p(engine) steps(3) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(engine) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(engine) steps(1) cap(9))
			else tagged "sg_b_l1" ("robz_wp_addq" p(engine) q(10) cap(9))
			else tagged "sg_b_f3" ("robz_wp_addq" p(engine) q(6) cap(8))
			else tagged "sg_b_f2" ("robz_wp_addq" p(engine) q(3) cap(8))
			else tagged "sg_b_f1" ("robz_wp_addq" p(engine) q(1) cap(8))
		}
	}
}
{on "robz_wp_steps_transmission"
	{if tagged "sg_lev" ("robz_wp_levels" p(transmission))	; 2026-12-22: 75 to 128 mm gun shell, see robz_wp_levels. Was: none
		else tagged "sg_cap6"
		{if tagged "sg_b_d" ("robz_wp_add" p(transmission) steps(3) cap(6))
			else tagged "sg_b_h" ("robz_wp_add" p(transmission) steps(2) cap(6))
			else tagged "sg_b_l2" ("robz_wp_add" p(transmission) steps(1) cap(6))
			else tagged "sg_b_l1" ("robz_wp_addq" p(transmission) q(10) cap(6))
			else tagged "sg_b_f3" ("robz_wp_addq" p(transmission) q(6) cap(6))
			else tagged "sg_b_f2" ("robz_wp_addq" p(transmission) q(3) cap(6))
			else tagged "sg_b_f1" ("robz_wp_addq" p(transmission) q(1) cap(6))
		}
		else tagged "sg_cap10"
		{if tagged "sg_b_d" ("robz_wp_add" p(transmission) steps(3) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(transmission) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(transmission) steps(1) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(transmission) q(10) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(transmission) q(6) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(transmission) q(3) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(transmission) q(1) cap(10))
		}
		else tagged "sg_capr"	; 2026-12-10 build E (owner: "side hits should still do wear"): size_small on medium and up, reduced table, cap 10. Was: none
		{if tagged "sg_b_d" ("robz_wp_add" p(transmission) steps(1) cap(10))("robz_wp_addq" p(transmission) q(10) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(transmission) steps(1) cap(10))("robz_wp_addq" p(transmission) q(3) cap(10))
			else tagged "sg_b_l2" ("robz_wp_addq" p(transmission) q(10) cap(10))("robz_wp_addq" p(transmission) q(5) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(transmission) q(6) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(transmission) q(3) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(transmission) q(2) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(transmission) q(1) cap(10))
		}
		else
		{if tagged "sg_b_d" ("robz_wp_add" p(transmission) steps(3) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(transmission) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(transmission) steps(1) cap(9))
			else tagged "sg_b_l1" ("robz_wp_addq" p(transmission) q(10) cap(9))
			else tagged "sg_b_f3" ("robz_wp_addq" p(transmission) q(6) cap(8))
			else tagged "sg_b_f2" ("robz_wp_addq" p(transmission) q(3) cap(8))
			else tagged "sg_b_f1" ("robz_wp_addq" p(transmission) q(1) cap(8))
		}
	}
}
{on "robz_wp_steps_trackleft"
	{if tagged "sg_wdir"	; direct hit
		{if tagged "sg_b_d" ("robz_wp_add" p(trackleft) steps(10) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(trackleft) steps(4) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(trackleft) steps(1) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(trackleft) q(10) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(trackleft) q(6) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(trackleft) q(3) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(trackleft) q(1) cap(10))
		}
		else	; blast, fragment, near miss
		{if tagged "sg_b_d" ("robz_wp_add" p(trackleft) steps(4) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(trackleft) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(trackleft) steps(1) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(trackleft) q(10) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(trackleft) q(6) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(trackleft) q(3) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(trackleft) q(1) cap(10))
		}
	}
}
{on "robz_wp_steps_trackright"
	{if tagged "sg_wdir"	; direct hit
		{if tagged "sg_b_d" ("robz_wp_add" p(trackright) steps(10) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(trackright) steps(4) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(trackright) steps(1) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(trackright) q(10) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(trackright) q(6) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(trackright) q(3) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(trackright) q(1) cap(10))
		}
		else	; blast, fragment, near miss
		{if tagged "sg_b_d" ("robz_wp_add" p(trackright) steps(4) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(trackright) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(trackright) steps(1) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(trackright) q(10) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(trackright) q(6) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(trackright) q(3) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(trackright) q(1) cap(10))
		}
	}
}
{on "robz_wp_steps_gun"
	{if tagged "sg_wdir"	; direct hit
		{if tagged "sg_b_d" ("robz_wp_add" p(gun) steps(5) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(gun) steps(3) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(gun) steps(2) cap(10))
			else tagged "sg_b_l1" ("robz_wp_add" p(gun) steps(1) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(gun) q(10) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(gun) q(5) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(gun) q(2) cap(10))
		}
		else	; blast, fragment, near miss
		{if tagged "sg_b_d" ("robz_wp_add" p(gun) steps(4) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(gun) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(gun) steps(1) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(gun) q(10) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(gun) q(6) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(gun) q(3) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(gun) q(1) cap(10))
		}
	}
}
{on "robz_wp_steps_gun2"
	{if tagged "sg_wdir"	; direct hit
		{if tagged "sg_b_d" ("robz_wp_add" p(gun2) steps(5) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(gun2) steps(3) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(gun2) steps(2) cap(10))
			else tagged "sg_b_l1" ("robz_wp_add" p(gun2) steps(1) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(gun2) q(10) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(gun2) q(5) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(gun2) q(2) cap(10))
		}
		else	; blast, fragment, near miss
		{if tagged "sg_b_d" ("robz_wp_add" p(gun2) steps(4) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(gun2) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(gun2) steps(1) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(gun2) q(10) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(gun2) q(6) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(gun2) q(3) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(gun2) q(1) cap(10))
		}
	}
}
{on "robz_wp_steps_turret_drive"
	{if tagged "sg_wdir"	; direct hit
		{if tagged "sg_b_d" ("robz_wp_add" p(turret_drive) steps(5) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(turret_drive) steps(3) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(turret_drive) steps(2) cap(10))
			else tagged "sg_b_l1" ("robz_wp_add" p(turret_drive) steps(1) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(turret_drive) q(10) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(turret_drive) q(5) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(turret_drive) q(2) cap(10))
		}
		else	; blast, fragment, near miss
		{if tagged "sg_b_d" ("robz_wp_add" p(turret_drive) steps(4) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(turret_drive) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(turret_drive) steps(1) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(turret_drive) q(10) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(turret_drive) q(6) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(turret_drive) q(3) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(turret_drive) q(1) cap(10))
		}
	}
}
{on "robz_wp_steps_wheel"
	{if tagged "sg_wdir"	; direct hit
		{if tagged "sg_b_d" ("robz_wp_add" p(wheel) steps(10) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(wheel) steps(4) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(wheel) steps(1) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(wheel) q(10) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(wheel) q(6) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(wheel) q(3) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(wheel) q(1) cap(10))
		}
		else	; blast, fragment, near miss
		{if tagged "sg_b_d" ("robz_wp_add" p(wheel) steps(4) cap(10))
			else tagged "sg_b_h" ("robz_wp_add" p(wheel) steps(2) cap(10))
			else tagged "sg_b_l2" ("robz_wp_add" p(wheel) steps(1) cap(10))
			else tagged "sg_b_l1" ("robz_wp_addq" p(wheel) q(10) cap(10))
			else tagged "sg_b_f3" ("robz_wp_addq" p(wheel) q(6) cap(10))
			else tagged "sg_b_f2" ("robz_wp_addq" p(wheel) q(3) cap(10))
			else tagged "sg_b_f1" ("robz_wp_addq" p(wheel) q(1) cap(10))
		}
	}
}

; robz_wp_full_<part>: what a full pool does (table in the header). Run by {call}: no hit context, named parts only.
; ALERT robz_wp_full_no_part (2026-12-10): a pool of a part the unit does not have came full (a volume tagged with a part
;   name that has no component of that name). Nothing happens, the pool stays full. Costs nothing on the normal path.
{on "robz_wp_full_body"
	{call "robz_pool_ko"}
}
{on "robz_wp_full_turret"
	{if not destroyed "turret" 1
		{components "turret" destroy}
		{damage_report "turret" "component/turret_destroyed"}
	}
	{if rand 0.5 {kill_crew "gunner"}}	; crew roll per turret seat [I]
	{if rand 0.5 {kill_crew "charger"}}
	{if rand 0.5 {kill_crew "commander"}}
	{call "robz_pool_ko"}
}
; engine and gearbox, every shell size: a full pool makes a working part red (it can be repaired) and starts again at 0; the next full
;   pool destroys the red part for good.
; 2026-12-22 owner: "Destroying already damaged should be the case no?": this holds for HE of 20 to 57 mm too.
;   Kept from the same day, owner: "yes" to "Small HE only damages a cars gearbox and engine, and both can be repaired": such a shell never
;   takes a WORKING engine or gearbox to destroyed in one hit (robz_pool_newred). Was (a few hours): such a shell left a red part red for
;   good and the pool stayed at step 9.
{on "robz_wp_full_engine"
	{if work "engine" 1
		{components "engine" break}
		{damage_report "engine" "<c(FFFF00)>Engine damaged<c(FFFFFF)>"}
		{call "engine fullstop"}
		("robz_wp_reset" p(engine))
		else broken "engine" 1
		; 2026-12-22 owner: "Destroying already damaged should be the case no?": small HE too destroys a red engine, but not in the hit that made it red
		;   (sg_nw_engine, robz_pool_newred): then the pool waits at step 9. Was (same day, a few hours): small HE never destroyed it
		{if tagged "sg_nw_engine" {tags remove "wp_engine_10"}{tags add "wp_engine_9"}
			else ("robz_mod_engine")
		}
		else destroyed "engine" 1
		else {con "ROBZ-ALERT robz_wp_full_no_part: the engine pool came full but the unit has no engine part, in safety_pool.inc robz_wp_full_engine"}
	}
}
{on "robz_wp_full_transmission"
	{if work "transmission" 1
		{call "transmission_break"}	; flag transmission_destroyed not set: break (red), chassis stops
		("robz_wp_reset" p(transmission))
		else broken "transmission" 1
		; 2026-12-22 owner: "Destroying already damaged should be the case no?": small HE too destroys a red transmission, but not in the hit that made it red
		;   (sg_nw_transmission, robz_pool_newred): then the pool waits at step 9. Was (same day, a few hours): small HE never destroyed it
		{if tagged "sg_nw_transmission" {tags remove "wp_transmission_10"}{tags add "wp_transmission_9"}
			else ("robz_mod_transmission")
		}
		else destroyed "transmission" 1
		else {con "ROBZ-ALERT robz_wp_full_no_part: the transmission pool came full but the unit has no transmission part, in safety_pool.inc robz_wp_full_transmission"}
	}
}
{on "robz_wp_full_trackleft"
	{if work "trackleft" 1
		{components "trackleft" break}
		{damage_report "trackleft" "component/track_broken"}
		("robz_wp_reset" p(trackleft))
		else broken "trackleft" 1
		{components "trackleft" destroy}
		{damage_report "trackleft" "component/empty"}
		else destroyed "trackleft" 1
		else {con "ROBZ-ALERT robz_wp_full_no_part: the trackleft pool came full but the unit has no trackleft part, in safety_pool.inc robz_wp_full_trackleft"}
	}
}
{on "robz_wp_full_trackright"
	{if work "trackright" 1
		{components "trackright" break}
		{damage_report "trackright" "component/track_broken"}
		("robz_wp_reset" p(trackright))
		else broken "trackright" 1
		{components "trackright" destroy}
		{damage_report "trackright" "component/empty"}
		else destroyed "trackright" 1
		else {con "ROBZ-ALERT robz_wp_full_no_part: the trackright pool came full but the unit has no trackright part, in safety_pool.inc robz_wp_full_trackright"}
	}
}
{on "robz_wp_full_gun"
	{if work "gun" 1
		{components "gun" break}
		{damage_report "gun" "component/gun_broken"}
		("robz_wp_reset" p(gun))
		else broken "gun" 1 ("robz_mod_gun")
		else destroyed "gun" 1
		else {con "ROBZ-ALERT robz_wp_full_no_part: the gun pool came full but the unit has no gun part, in safety_pool.inc robz_wp_full_gun"}
	}
}
{on "robz_wp_full_turret_drive"
	{if work "turret_drive" 1
		{components "turret_drive" break}
		{damage_report "turret_drive" "<c(FFFF00)>Horizontal turret drive damaged<c(FFFFFF)>"}
		{ik_enable "turret" 0}
		("robz_wp_reset" p(turret_drive))
		else broken "turret_drive" 1
		{set "turret_drive_destroyed" 1}
		{components "turret_drive" destroy}
		{damage_report "turret_drive" "<c(FF1F00)>Horizontal turret drive destroyed<c(FFFFFF)>"}
		{ik_enable "turret" 0}
		else destroyed "turret_drive" 1
		else {con "ROBZ-ALERT robz_wp_full_no_part: the turret_drive pool came full but the unit has no turret_drive part, in safety_pool.inc robz_wp_full_turret_drive"}
	}
}
; 2026-12-10 owner: "mantlet should be its own component", "mantlet penetration and wear should be able to break gun elevation and the gun itself": a full mantlet pool breaks the gun (red) and jams the elevation; the next full
;   mantlet pool destroys a broken gun (black, robz_mod_gun). Was: no mantlet pool (mantlet hits fed the turret pool).
{on "robz_wp_full_mantlet"
	("robz_wp_elev_jam")
	{if work "gun" 1
		{components "gun" break}
		{damage_report "gun" "component/gun_broken"}
		else broken "gun" 1 ("robz_mod_gun")
		else destroyed "gun" 1
		else {con "ROBZ-ALERT robz_wp_full_no_part: the mantlet pool came full but the unit has no gun part, in safety_pool.inc robz_wp_full_mantlet"}
	}
	("robz_wp_reset" p(mantlet))
}
; 2026-12-10 owner: "alternative fire modes do not need their own components": gun2 is a physically separate gun only.
{on "robz_wp_full_gun2"
	{if work "gun2" 1
		{components "gun2" break}
		{damage_report "gun2" "component/gun_broken"}
		("robz_wp_reset" p(gun2))
		else broken "gun2" 1
		{components "gun2" destroy}
		{damage_report "gun2" "component/gun_destroyed"}
		else destroyed "gun2" 1
		else {con "ROBZ-ALERT robz_wp_full_no_part: the gun2 pool came full but the unit has no gun2 part, in safety_pool.inc robz_wp_full_gun2"}
	}
}
{on "robz_wp_full_wheel"	; the wheel of the hit is destroyed in the hit context (robz_wp_wheel_tear), next wheel from 0
	{tags add "sg_wtear"}
	("robz_wp_reset" p(wheel))
}

; ======================================================================================================================
; MIGRATION (2026-12-10, owner: "Every component should have its own wear pool"): one-time map of the old pool tags on a live unit
; ======================================================================================================================
; robz_wp_migrate: first event of each unit (then the tag wp_mig): a unit from a 1.31.0 save may carry pf_ / pr_ / ps_
;   tags. The highest old step of the three pools becomes the body pool step; old shares and holds are dropped [I].
;   An old step 10 maps to wp_body_10 without a second knock-out (that unit was knocked out already).
; ALERT robz_wp_old_tags (2026-12-10): old pool tags found on a live unit and mapped. Once per unit. Costs one tag test per
;   event after the first.
(define "robz_wp_migrate"
	{if tagged "wp_mig"
		else
		{tags add "wp_mig"}
		{if tagged "pf_10" {tags add "wp_body_10 sg_migf"}
			else tagged "pr_10" {tags add "wp_body_10 sg_migf"}
			else tagged "ps_10" {tags add "wp_body_10 sg_migf"}
			else tagged "pf_9" {tags add "wp_body_9 sg_migf"}
			else tagged "pr_9" {tags add "wp_body_9 sg_migf"}
			else tagged "ps_9" {tags add "wp_body_9 sg_migf"}
			else tagged "pf_8" {tags add "wp_body_8 sg_migf"}
			else tagged "pr_8" {tags add "wp_body_8 sg_migf"}
			else tagged "ps_8" {tags add "wp_body_8 sg_migf"}
			else tagged "pf_7" {tags add "wp_body_7 sg_migf"}
			else tagged "pr_7" {tags add "wp_body_7 sg_migf"}
			else tagged "ps_7" {tags add "wp_body_7 sg_migf"}
			else tagged "pf_6" {tags add "wp_body_6 sg_migf"}
			else tagged "pr_6" {tags add "wp_body_6 sg_migf"}
			else tagged "ps_6" {tags add "wp_body_6 sg_migf"}
			else tagged "pf_5" {tags add "wp_body_5 sg_migf"}
			else tagged "pr_5" {tags add "wp_body_5 sg_migf"}
			else tagged "ps_5" {tags add "wp_body_5 sg_migf"}
			else tagged "pf_4" {tags add "wp_body_4 sg_migf"}
			else tagged "pr_4" {tags add "wp_body_4 sg_migf"}
			else tagged "ps_4" {tags add "wp_body_4 sg_migf"}
			else tagged "pf_3" {tags add "wp_body_3 sg_migf"}
			else tagged "pr_3" {tags add "wp_body_3 sg_migf"}
			else tagged "ps_3" {tags add "wp_body_3 sg_migf"}
			else tagged "pf_2" {tags add "wp_body_2 sg_migf"}
			else tagged "pr_2" {tags add "wp_body_2 sg_migf"}
			else tagged "ps_2" {tags add "wp_body_2 sg_migf"}
			else tagged "pf_1" {tags add "wp_body_1 sg_migf"}
			else tagged "pr_1" {tags add "wp_body_1 sg_migf"}
			else tagged "ps_1" {tags add "wp_body_1 sg_migf"}
		}
		{if tagged "sg_migf"
			{tags remove "sg_migf pf_1 pf_2 pf_3 pf_4 pf_5 pf_6 pf_7 pf_8 pf_9 pf_10 pfq_1 pfq_2 pfq_3 pfq_4 pfq_5 pfq_6 pfq_7 pfq_8 pfq_9 pfq_10 pfq_11 pfq_12 pfq_13 pfq_14 pfq_15 pfq_16 pfq_17 pfq_18 pfq_19 pf_hold pr_1 pr_2 pr_3 pr_4 pr_5 pr_6 pr_7 pr_8 pr_9 pr_10 prq_1 prq_2 prq_3 prq_4 prq_5 prq_6 prq_7 prq_8 prq_9 prq_10 prq_11 prq_12 prq_13 prq_14 prq_15 prq_16 prq_17 prq_18 prq_19 pr_hold ps_1 ps_2 ps_3 ps_4 ps_5 ps_6 ps_7 ps_8 ps_9 ps_10 psq_1 psq_2 psq_3 psq_4 psq_5 psq_6 psq_7 psq_8 psq_9 psq_10 psq_11 psq_12 psq_13 psq_14 psq_15 psq_16 psq_17 psq_18 psq_19 ps_hold"}
			{con "ROBZ-ALERT robz_wp_old_tags: old wear pool tags pf_ pr_ ps_ found on a live unit, mapped to the body pool, in safety_pool.inc robz_wp_migrate"}
		}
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

; robz_wp_spill: a track, wheel, gun, gun2 or turret drive that is destroyed (black) already has nothing left to wear:
;   the hit goes on to the body pool on the face rung. Without it a unit whose first volume on a face is a dead track
;   (Tiger side, 150 mm: armorsim S4) never wears out from that face [I, build CD pick].
; 2026-12-10 owner: "Every component should have its own wear pool", plan point 5 ("rows that never end because track or gun is met first"). Was: none (new).
(define "robz_wp_spill"
	{if tagged "sg_p_trackleft" {if destroyed "trackleft" 1 {tags add "sg_spill"}}
		else tagged "sg_p_trackright" {if destroyed "trackright" 1 {tags add "sg_spill"}}
		else tagged "sg_p_wheel" {if destroyed {tags add "sg_spill"}}
		else tagged "sg_p_gun" {if destroyed "gun" 1 {tags add "sg_spill"}}
		else tagged "sg_p_gun2" {if destroyed "gun2" 1 {tags add "sg_spill"}}
		else tagged "sg_p_turret_drive" {if destroyed "turret_drive" 1 {tags add "sg_spill"}}
	}
	{if tagged "sg_spill"
		{tags remove "sg_spill sg_p_body sg_p_turret sg_p_mantlet sg_p_engine sg_p_transmission sg_p_trackleft sg_p_trackright sg_p_gun sg_p_gun2 sg_p_turret_drive sg_p_wheel"}
		{tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	}
)

; robz_pool_part: sets sg_p_<part> of the FIRST volume met, sg_wp_any for every pool part and sg_p_any for a hull part
;   (body, turret, engine, transmission). Named side fittings also set sg_sv (a blast on them is a side blast).
; 2026-12-10 owner: "Every component should have its own wear pool": every part has a pool now. Was (2026-12-10 build b): mantlet = turret, body, turret, engine and
;   fittings fed a pool; tracks, wheels, gun, turret drive, transmission and inner volumes fed none (silent).
;   2026-12-10 owner: "mantlet should be its own component", "mantlet penetration and wear should be able to break gun elevation and the gun itself": mantlet volumes and the mantlet part = mantlet pool. Was: mantlet = turret.
;   mantlet_gun also = mantlet (worker T: every mantlet* volume, also those in the gun part); gun_breech = gun; inner volumes,
;   internal_components and vertical_drive = body (plan point 5); a volume named "track" or "tracklright" with no track
;   component cannot tell the side: no pool, silent; crew and explosive volumes: no pool, silent.
; ALERT robz_pool_volume_unknown (2026-12-10): the first volume reached is in no list here. Since 2026-12-30 it wears the body;
;   the alert says that the name should go into a list below. Was: no wear. Costs nothing on the normal path (free final else).
; robz_pool_nose_plate: 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (review of
;   fault B-4): on a unit with the tag sg_rf the plates shield1 to shield4 are welded on the hull front and shield5 stands in front of the
;   mantlet (only the M26E4 has them). Their labels read left, back or top, so its nose wore as the side or the rear. Tag sg_ff = such a
;   hull front plate, read by robz_pool_direct below and by safety_bighe.inc. Was: body by the hit label.
(define "robz_pool_nose_plate"
	{if volume "shield5" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}
		else
		{tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
		{if volume "shield1" {tags add "sg_ff"}
			else volume "shield2" {tags add "sg_ff"}
			else volume "shield3" {tags add "sg_ff"}
			else volume "shield4" {tags add "sg_ff"}
		}
	}
)
(define "robz_pool_part"
	{tags remove "sg_p_body sg_p_turret sg_p_mantlet sg_p_engine sg_p_transmission sg_p_trackleft sg_p_trackright sg_p_gun sg_p_gun2 sg_p_turret_drive sg_p_wheel sg_p_roller sg_p_any sg_p_face sg_wp_any sg_sv sg_ff"}
	{if volume "mantlet_gun" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}	; worker T 2026-12-10: every mantlet* volume feeds the mantlet pool, also those in the gun or turret part
	else volume "mantlet" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}	; own pool (owner: "mantlet should be its own component")
	else volume "mantlet2" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}
	else volume "mantlet1" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}
	else volume "mantled" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}
	else volume "hole_man" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}
	else component "mantlet" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}
	else volume "gun2" {tags add "sg_p_gun2 sg_wp_any"}	; a physically separate second gun (owner: "alternative fire modes do not need their own components")
	else component "gun2" {tags add "sg_p_gun2 sg_wp_any"}
	else volume "body" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "turret" {tags add "sg_p_turret sg_p_any sg_p_face sg_wp_any"}
	else volume "engine" {tags add "sg_p_engine sg_p_any sg_p_face sg_wp_any"}
	else component "trackleft" {tags add "sg_p_trackleft sg_wp_any"}
	else component "trackright" {tags add "sg_p_trackright sg_wp_any"}
	else volume "trackleft" {tags add "sg_p_trackleft sg_wp_any"}
	else volume "trackright" {tags add "sg_p_trackright sg_wp_any"}
	else volume "track"	; no side known: no pool
	else volume "tracklright"
	else component "wheel" {tags add "sg_p_wheel sg_wp_any"}
	else component "roller" {tags add "sg_p_roller sg_wp_any"}	; 2026-12-30 owner: "How would you handle the other items that lack wear": mine rollers, own pool. Was: no pool
	else volume "gun" {tags add "sg_p_gun sg_wp_any"}
	else volume "gun_breech" {tags add "sg_p_gun sg_wp_any"}
	; 2026-12-11 owner: "breach box should be a gun component": no part gun_breech any more (the box is part gun); the volume line above still
	;   feeds the gun pool, one pool step per hit as before. Was:
	;else component "gun_breech" {tags add "sg_p_gun sg_wp_any"}
	else component "gun" {tags add "sg_p_gun sg_wp_any"}
	else component "turret_drive" {tags add "sg_p_turret_drive sg_wp_any"}
	else component "transmission" {tags add "sg_p_transmission sg_p_any sg_p_face sg_wp_any"}
	else component "body" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else component "turret" {tags add "sg_p_turret sg_p_any sg_p_face sg_wp_any"}
	else component "engine" {tags add "sg_p_engine sg_p_any sg_p_face sg_wp_any"}
	else volume "crew"	; crew and charge volumes: no pool
	else volume "explosive"
	else volume "inturret" {tags add "sg_p_turret sg_p_any sg_p_face sg_wp_any"}	; inner volumes: the pool of their part
	else volume "inbody" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "inbody1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "inbody2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "incasemate" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "internal_components" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "vertical_drive" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "shieldl1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}	; named side fittings: body, side blast
	else volume "shieldl2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldl3" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldl4" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldl5" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldl6" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldl7" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldl8" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldl9" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldl10" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldr1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldr2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldr3" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldr4" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldr5" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldr6" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldr7" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldr8" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldr9" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shieldr10" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shield_left" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "shield_right" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "zipl1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "zipl2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "zipl3" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "zipr1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "zipr2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "zipr3" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "strutl1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "strutl2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "strutr1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "strutr2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "filterl" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "filterr" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "wingl1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "wingr1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "wingleft1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "wingleft2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "wingright" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "wingright1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "wingright2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	else volume "wingrleft" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any sg_sv"}
	; 2026-12-30 owner: "Trace it" (alert robz_pool_volume_unknown, seen with the HE round of the M18 recoilless): every plate without a line above
	;   gave the alert and no wear, for every HE round. The test here was volume_armored; the engine reads only the worn armor of a man with it
	;   (helmet, vest), never the plates of a vehicle, so it was always false. Now the plates are named: all volumes of the units in the buy
	;   lists. A new one goes into the right group below. Was:
	;else volume_armored {if tagged "sg_rf" ("robz_pool_nose_plate") else {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}}	; any other plate (detail7, shield, box, cover ...): body, by the hit face
	else component "guns"	; no pool: rocket tubes above the turret, then parts that stand clear of the armor or have no plate
	else volume "ram"
	else volume "bumper"
	else volume "glass"
	else volume "window1"
	else volume "window2"
	else volume "roller"
	else volume "wheel"
	else volume "wheel_work"
	else volume "support"
	else volume "support1"
	else volume "armor_turret" {tags add "sg_p_turret sg_p_any sg_p_face sg_wp_any"}	; plates and guns on the turret
	else volume "kupola" {tags add "sg_p_turret sg_p_any sg_p_face sg_wp_any"}
	else volume "mgun_coaxial" {tags add "sg_p_turret sg_p_any sg_p_face sg_wp_any"}
	else volume "shield1" {if tagged "sg_rf" ("robz_pool_nose_plate") else {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}}	; shield1 to shield5 on the M26E4: nose and mantlet plates
	else volume "shield2" {if tagged "sg_rf" ("robz_pool_nose_plate") else {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}}
	else volume "shield3" {if tagged "sg_rf" ("robz_pool_nose_plate") else {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}}
	else volume "shield4" {if tagged "sg_rf" ("robz_pool_nose_plate") else {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}}
	else volume "shield5" {if tagged "sg_rf" ("robz_pool_nose_plate") else {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}}
	else volume "detail1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}	; any other plate, box, cover, shield or machine gun: body, by the hit face
	else volume "detail2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "detail2_1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "detail3" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "detail4" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "detail5" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "detail6" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "detail7" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "detail8" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "zip1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "zip2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "box" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "box2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "box3" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "tools_box1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "tools_box2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "barrel1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "barrel2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "barrel3" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "barrel4" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "bucket" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "fuel" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "roll" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "armor_hull" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "armor1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "armor2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "armorf" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "plate1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "plate2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "ballast1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "ballast2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "bodyback" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "cabin" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "cabin2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "turret1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "stand" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "mortar" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "cover1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "cover2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "cover01" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "cover02" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "door3" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "door4" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "doorleft" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "doorright" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "shield" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "shield_front" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "shield_flamml" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "shield_flammr" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "mgun_shield" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "mgun_shield1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "mgun_shield2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "gunrot" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "gun2_rot" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "hull_gun" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "mgun" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "mgun1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "mgun2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "mgun3" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "mgun01" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "hull_mgun" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "back_mgun" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "flamer1" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
	else volume "flamer2" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
		else
		{tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
		{con "ROBZ-ALERT robz_pool_volume_unknown: the first volume reached is in no list, worn as the body, in safety_pool.inc robz_pool_part"}
	}
	("robz_wp_spill")
)
; ======================================================================================================================
; FEED
; ======================================================================================================================
; robz_wp_class: class of a direct HE hit from the ammo tags (bullet_hit only: in a blast stuff tests the gun tags).
;   sg_c_big: shell_super, size_maximum, shell_maximum (149 mm class and up); sg_c_mid: size_small; sg_c_small: size_minimum.
(define "robz_wp_class"
	{tags remove "sg_c_small sg_c_mid sg_c_big sg_c_gun"}
	{if stuff "shell_super" {tags add "sg_c_big"}
		else stuff "size_maximum" {tags add "sg_c_big"}
		else stuff "shell_maximum" {tags add "sg_c_big"}
		; 2026-12-22: sg_c_gun = a gun shell of 75 to 128 mm (itemin2hands; mortar bombs and rockets lack it): wear by plate. Was: none
		else stuff "shell_verybig" {if stuff "itemin2hands" {tags add "sg_c_gun"}}
		else stuff "shell_big" {if stuff "itemin2hands" {tags add "sg_c_gun"}}
		else stuff "size_small" {tags add "sg_c_mid"}{if stuff "itemin2hands" {tags add "sg_c_gun"}}	; 2026-12-10 build E (owner: "side hits should still do wear"): own class. Was: sg_c_small
		else stuff "size_minimum" {tags add "sg_c_small"}
	}
)
; robz_wp_cap_small: class floor. Small HE on body or turret: cap 6 unless the face rung is under 15 mm (5 8 10 13).
(define "robz_wp_cap_small"
	; 2026-12-22: the plate of the part that was hit. Was: sgf_ on a front hit, else sgr_
	{if tagged "sgx_5" else tagged "sgx_8" else tagged "sgx_10" else tagged "sgx_13" else {tags add "sg_cap6"}}
)
; 2026-12-10 build E, owner: "side hits should still do wear" (every HE hit on a side plate wears the part it meets,
;   small shells little; 20 mm HE must not take a tank out by wear alone). Was: size_small and size_minimum both
;   sg_c_small, cap 6 on body and turret: a Pz IV H never went out from 75 mm HE side hits (armorsim S4).
; robz_wp_cap_mid: size_small (75-88 mm HE) on body or turret. A shell that reaches the plate (band d, h, l2): light
;   tank and armoured car full hull table, cap 10; medium and heavier the reduced table sg_capr (d 1 step + 3 q, h 15 q,
;   l2 10 q), cap 10 [I]. Band l1 and thinner wear: the old small cap (robz_wp_cap_small, 6).
(define "robz_wp_cap_mid_hit"
	{if tagged "armored_car" {tags add "sg_cap10"}
		else "light_tank" {tags add "sg_cap10"}
		else {tags add "sg_capr"}
	}
)
(define "robz_wp_cap_mid"
	{if tagged "sg_b_d" ("robz_wp_cap_mid_hit")
		else tagged "sg_b_h" ("robz_wp_cap_mid_hit")
		else tagged "sg_b_l2" ("robz_wp_cap_mid_hit")
		else ("robz_wp_cap_small")
	}
)
; robz_wp_feed: one wear event on the pool of the part of this event (sg_p_*), band tag sg_b_* and face tag set by the
;   caller. Cap mode by class, the step table of the part, the module rules of a hull part by face (safety_modules.inc),
;   a full wheel pool destroys the wheel of the event; then band and mode tags off.
; ALERT robz_wp_part_unknown (2026-12-10): sg_wp_any set but no part tag: robz_pool_part and this chain disagree, no wear.
;   Costs nothing on the normal path (final else).
(define "robz_wp_feed"
	{tags remove "sg_cap6 sg_cap10 sg_capr sg_lr sg_wtear"}
	; 2026-12-22 owner: "Armor should degrade more no? And not be invincible from mid sized hits no?", "Do the he system fixes.": a direct hit of a 75 to 128 mm gun shell on a hull part
	;   or mantlet wears by shell size and plate (sg_lev). Was: 75 to 94 mm by vehicle class, halved on medium and heavy tanks.
	;   Engine and transmission plates are hull plates: the hit wears that part and the body (sg_also_b). A mantlet hit wears the mantlet;
	;   once the gun no longer works it wears the turret too (sg_also_t; the body when the unit has no turret). Was: never the vehicle.
	; ALERT robz_wp_level_missing (2026-12-22): such a hit found no wear tag (no plate tag, or an old safety_rungs.inc): no wear.
	{tags remove "sg_lev sg_also_b sg_also_t"}
	{if tagged "sg_c_gun" {if tagged "sg_wdir" {if tagged "sg_p_face" {tags add "sg_lev"}}}}
	{if tagged "sg_lev"
		{if not tagged "sg_w_on"
			{con "ROBZ-ALERT robz_wp_level_missing: a direct hit of a 75 to 128 mm shell found no wear tag, no wear, in safety_pool.inc robz_wp_feed"}
		}
		{if tagged "sg_p_mantlet"
			{if not work "gun" 1
				; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"
				;   (fault B-7): only a unit with a real turret (flag turret, tank.inc block turret). Was: the part alone; casemates have a
				;   part turret too (tank_unarmed.ext), so a StuG wore a turret it does not have
				{if not "turret" {tags add "sg_also_b"}
					else work "turret" 1 {tags add "sg_also_t"}
					else broken "turret" 1 {tags add "sg_also_t"}
					else {tags add "sg_also_b"}
				}
			}
		}
	}
	{if tagged "sg_wdir"	; 149 mm and up as well, so a 150 mm hit there is never weaker than a 122 mm one
		{if tagged "sg_lev" {tags add "sg_also_e"} else tagged "sg_c_big" {tags add "sg_also_e"}}
		{if tagged "sg_also_e"
			{tags remove "sg_also_e"}
			{if tagged "sg_p_engine" {tags add "sg_also_b"} else tagged "sg_p_transmission" {tags add "sg_also_b"}}
		}
	}
	{if tagged "sg_lev"
		else tagged "sg_c_big" {tags add "sg_cap10"}
		else tagged "sg_c_small" {if tagged "sg_p_body" ("robz_wp_cap_small") else tagged "sg_p_turret" ("robz_wp_cap_small")}
		else tagged "sg_c_mid" {if tagged "sg_p_body" ("robz_wp_cap_mid") else tagged "sg_p_turret" ("robz_wp_cap_mid")}	; 2026-12-10 build E (owner: "side hits should still do wear"). Was: size_small = sg_c_small, cap 6
	}
	{if tagged "sg_p_body" {call "robz_wp_steps_body"}
		else tagged "sg_p_turret" {call "robz_wp_steps_turret"}
		else tagged "sg_p_mantlet" {call "robz_wp_steps_mantlet"}
		else tagged "sg_p_engine" {call "robz_wp_steps_engine"}
		else tagged "sg_p_transmission" {call "robz_wp_steps_transmission"}
		else tagged "sg_p_trackleft" {call "robz_wp_steps_trackleft"}
		else tagged "sg_p_trackright" {call "robz_wp_steps_trackright"}
		else tagged "sg_p_gun" {call "robz_wp_steps_gun"}
		else tagged "sg_p_gun2" {call "robz_wp_steps_gun2"}
		else tagged "sg_p_turret_drive" {call "robz_wp_steps_turret_drive"}
		else tagged "sg_p_wheel" {call "robz_wp_steps_wheel"}
		else tagged "sg_p_roller" {call "robz_wp_steps_roller"}	; 2026-12-30: in tank.inc, block mine_exploder. Was: none
		else {con "ROBZ-ALERT robz_wp_part_unknown: a wear event has no part tag, no wear, in safety_pool.inc robz_wp_feed"}
	}
	; 2026-12-22: the vehicle behind the engine, transmission or mantlet plate, see above. Was: none
	{if tagged "sg_also_b" {call "robz_wp_steps_body"}
		else tagged "sg_also_t" {call "robz_wp_steps_turret"}
	}
	; 2026-11-29 W3: the module rules of this wear event, while band and part tags are set (safety_modules.inc); hull parts only
	; 2026-12-30: one burst rolls for modules once, on its first part. A further part (sg_nomod) only wears. Was: no test, there was only one part
	{if tagged "sg_nomod"
		else tagged "sg_p_any"
		{if tagged "sg_h_front" ("robz_modules_front")
			else tagged "sg_h_rear" ("robz_modules_rear")
			else tagged "sg_h_side" ("robz_modules_side")
		}
	}
	; 2026-12-10 owner: "mantlet should be its own component", "mantlet penetration and wear should be able to break gun elevation and the gun itself": a part-worn mantlet pool (step 5 to 9) rolls an elevation jam by band
	{if tagged "sg_nomod" else tagged "sg_p_mantlet" ("robz_wp_mantlet_wear")}	; 2026-12-30: as the module rolls. Was: every mantlet wear
	("robz_wp_wheel_tear")
	{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1 sg_lr sg_cap6 sg_cap10 sg_capr"}
	; 2026-12-30: the mark sg_lw is gone, the floor rule asks for the body alone now (sg_bl_2). Was: {tags add "sg_lw"}
)

; robz_pool_newred: marks an engine and a gearbox that still work when a direct HE hit of 20 to 57 mm (ammo tag size_minimum) arrives.
;   While the mark sg_nw_engine or sg_nw_transmission is on (0.2 s, the hit and its own burst) the part can turn red but not black. Every
;   direct hit, AP too, clears the marks first (robz_pool_direct), so quick fire on a red part destroys it. Read by robz_wp_full_engine, robz_wp_full_transmission,
;   safety_modules.inc (small HE rolls) and robz_redblack.inc (robz_rb, robz_rb_cur).
;   2026-12-22 owner: "Destroying already damaged should be the case no?": a red part may be destroyed, a working one not in one hit.
;   Was: none; the shell made the engine red and its own plate break then rolled 0.5 to destroy it (Sd.Kfz. 251: about 1 first hit in 8).
(define "robz_pool_newred"
	{if stuff "size_minimum"
		{if work "engine" 1 {tags add "sg_nw_engine"}}
		{if work "transmission" 1 {tags add "sg_nw_transmission"}}
		{delay 0.2 {tags remove "sg_nw_engine sg_nw_transmission"}}
	}
)

; ---- feed 1: direct HE hit (the real face, the shell class) ----
; robz_sm_mark: 2026-12-22 owner rule (job sumfix): HE of 20 to 57 mm only damages, it cannot finish a vehicle through 15 mm of plate or
;   more. Such a hit marks sm_bh for 0.2 s unless the plate is under 15 mm (t = sgx the plate that was
;   hit, sgr the rear plate rung of the unit for engine, turret drive and other parts without a face [I]). While it is on,
;   the burst breaks no hull, rolls no crew and sets off no ammunition (robz_pool_floor_test, robz_pool_floor, {on break}
;   and the explosive rows of general_scripts_defines.inc); wear and part damage stay.
;   Was: none, the burst went through the deck into an inner 0.1 mm face and mp_destroy ran: one 20 mm shell on the
;   engine deck of a Sherman knocked it out in 25 of 100 hits. AP, HEAT and HE of 75 mm and up are not touched.
(define "robz_sm_mark"
	{if stuff "size_minimum"
		{if tagged "%t_5" else tagged "%t_8" else tagged "%t_10" else tagged "%t_13"
			else
			{tags add "sm_bh"}
			{delay 0.2 {tags remove "sm_bh"}}
		}
	}
)
; robz_pool_direct is a define, not a handler: the tank block already has {on bullet_hit} from the define com_mode
;   (vehicle.inc). It is called first in {on bullet_hit} of tank_light / tank_medium / tank_heavy / tank_armoredcar.inc.
; 2026-12-10 owner: "Every component should have its own wear pool": the pool of the first volume met, hull parts on the face rung (front = front rung, every other face =
;   rear rung), other parts on their own plate rung; class floor and lift (robz_wp_class). Was (build b): three hull pools
;   by face (front, rear, side on the rear rung), only body, turret, mantlet, engine and fittings.
; ALERT robz_pool_half_unknown (2026-11-29): a direct hit with no side reached the pool: no wear. Should never run.
(define "robz_pool_direct"
	; 2026-12-22 owner: "Destroying already damaged should be the case no?": the marks of the last small HE hit end with any new hit.
	;   Was (a few hours): only a new HE hit cleared them, so AP inside 0.2 s could not destroy the red part
	{tags remove "sg_nw_engine sg_nw_transmission"}
	{tags remove "sg_hd"}	; 2026-11-29 W4: the lodged-burst mark of the last HE hit
	; 2026-12-10 (blast fix step 4, floor rule): a shell, rocket or bomb hitting this vehicle marks sg_bh for 0.2 s
	{if not stuff "bullet" {tags add "sg_bh"}{delay 0.2 {tags remove "sg_bh"}}}
	{tags remove "sg_br"}	; 2026-12-31 owner: "Fix all but the disabled maps": a hit is a new round, its burst clears the part marks ({on blast_hit}). Was: none
	{tags remove "sm_bh"}	; 2026-12-22 (job sumfix): small HE mark, ends with any new hit. Was: none
	{if stuff "fg"	; HE first: AP rounds carry the same size tags
		("robz_pool_newred")	; 2026-12-22. Was: none
		("robz_wp_migrate")
		("robz_pool_part")
		{if tagged "sg_wp_any"
			{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1 sg_h_front sg_h_rear sg_h_side sg_hf"}
			("robz_wp_plate_off")
			{tags remove "bh_thin bh_mid bh_thick"}	; 2026-12-22: plate mark for safety_bighe.inc. Was: none
			{tags add "sg_wdir"}
			("robz_wp_class")
			; 2026-12-22: sg_hs = a side plate; sg_rf = on this unit the label right is the nose. Was: left and right read the rear plate
			{if tagged "sg_sv" {tags add "sg_h_side sg_hs sg_hf"}
				else tagged "sg_ff" {tags add "sg_h_front sg_hf"}	; 2026-12-22: a plate on the nose, see robz_pool_nose_plate
				else hit_side front {tags add "sg_h_front sg_hf"}
				else hit_side back {tags add "sg_h_rear sg_hf"}
				else hit_side left {tags add "sg_h_side sg_hs sg_hf"}
				else hit_side right
				{if tagged "sg_rf" {if tagged "sg_p_turret" {tags add "sg_h_side sg_hs sg_hf"} else {tags add "sg_h_front sg_hf"}}
					else {tags add "sg_h_side sg_hs sg_hf"}
				}
				else hit_side top {tags add "sg_h_side sg_hf"}	; roof or a glacis labelled top: rear rung (thin plate) [I]
				else hit_side bottom {tags add "sg_h_side sg_hf"}
				else {con "ROBZ-ALERT robz_pool_half_unknown: a direct HE hit has no side, no wear, in safety_pool.inc robz_pool_direct"}
			}
			{if tagged "sg_hf"
				{if tagged "sg_p_face"
					("robz_pool_rung_front")
					("robz_pool_rung_rear")
					{call "robz_wp_plate_pick"}	; 2026-12-22: the plate of the part. Was: sg_hit_front or sg_hit_rear
					("robz_sm_mark" t(sgx))	; 2026-12-22 (job sumfix): see robz_sm_mark. Was: none
					{if tagged "sg_c_big" ("robz_wp_big_plate")}
					else
					("robz_sm_mark" t(sgr))	; 2026-12-22 (job sumfix): see robz_sm_mark. Was: none
					("robz_wp_rung_part")
				}
				("sg_hit_part")
				("robz_pool_mark_hd")
				{if tagged "sg_hs" {tags add "sg_dhs"} else {tags remove "sg_dhs"}}	; 2026-12-30: the burst of this shell stands at a side plate, read by {on blast}. Was: none
				("robz_wp_feed")
			}
			; 2026-12-22: the vehicle was worn too: its own burst does not count again on that part. Was: none
			{if tagged "sg_lev" {if tagged "sg_also_b" {tags add "sg_dh_body"} else tagged "sg_also_t" {tags add "sg_dh_turret"}}}
			{tags remove "sg_h_front sg_h_rear sg_h_side sg_hf sg_wdir"}
			("robz_wp_plate_off")
			; owner 31.2 "no": this shell counts once on this part; its own burst is skipped on it for 0.1 s [T timing]
			{if tagged "sg_p_body" {tags add "sg_dh_body"}
				else tagged "sg_p_turret" {tags add "sg_dh_turret"}
				else tagged "sg_p_mantlet" {tags add "sg_dh_mantlet"}
				else tagged "sg_p_engine" {tags add "sg_dh_engine"}
				else tagged "sg_p_transmission" {tags add "sg_dh_transmission"}
				else tagged "sg_p_trackleft" {tags add "sg_dh_trackleft"}
				else tagged "sg_p_trackright" {tags add "sg_dh_trackright"}
				else tagged "sg_p_gun" {tags add "sg_dh_gun"}
				else tagged "sg_p_gun2" {tags add "sg_dh_gun2"}
				else tagged "sg_p_turret_drive" {tags add "sg_dh_turret_drive"}
				else tagged "sg_p_wheel" {tags add "sg_dh_wheel"}
				else tagged "sg_p_roller" {tags add "sg_dh_roller"}	; 2026-12-30. Was: none
			}
			{tags add "sg_dh"}
			{delay 0.1 {tags remove "sg_dh sg_dh_body sg_dh_turret sg_dh_mantlet sg_dh_engine sg_dh_transmission sg_dh_trackleft sg_dh_trackright sg_dh_gun sg_dh_gun2 sg_dh_turret_drive sg_dh_wheel sg_dh_roller sg_dhs sg_c_small sg_c_mid sg_c_big sg_c_gun"}}	; the class stays for the contact burst
		}
		{tags remove "sg_p_body sg_p_turret sg_p_mantlet sg_p_engine sg_p_transmission sg_p_trackleft sg_p_trackright sg_p_gun sg_p_gun2 sg_p_turret_drive sg_p_wheel sg_p_roller sg_p_any sg_p_face sg_wp_any sg_sv"}
	}
)

; ---- feed 2: blast (side by position, energy at the volume) ----
; robz_wp_bp_part: once per burst and part. Marks the part of this event (sg_p_*) with sg_bp_<part>; a part marked before sets sg_own.
;   2026-12-30 owner: "Can we add handling for blast per component without compromising hitting weak points?". Was: none
(define "robz_wp_bp_part"
	{if tagged "sg_p_body" {if tagged "sg_bp_body" {tags add "sg_own"} else {tags add "sg_bp_body"}}
		else tagged "sg_p_turret" {if tagged "sg_bp_turret" {tags add "sg_own"} else {tags add "sg_bp_turret"}}
		else tagged "sg_p_mantlet" {if tagged "sg_bp_mantlet" {tags add "sg_own"} else {tags add "sg_bp_mantlet"}}
		else tagged "sg_p_engine" {if tagged "sg_bp_engine" {tags add "sg_own"} else {tags add "sg_bp_engine"}}
		else tagged "sg_p_transmission" {if tagged "sg_bp_transmission" {tags add "sg_own"} else {tags add "sg_bp_transmission"}}
		else tagged "sg_p_trackleft" {if tagged "sg_bp_trackleft" {tags add "sg_own"} else {tags add "sg_bp_trackleft"}}
		else tagged "sg_p_trackright" {if tagged "sg_bp_trackright" {tags add "sg_own"} else {tags add "sg_bp_trackright"}}
		else tagged "sg_p_gun" {if tagged "sg_bp_gun" {tags add "sg_own"} else {tags add "sg_bp_gun"}}
		else tagged "sg_p_gun2" {if tagged "sg_bp_gun2" {tags add "sg_own"} else {tags add "sg_bp_gun2"}}
		else tagged "sg_p_turret_drive" {if tagged "sg_bp_turret_drive" {tags add "sg_own"} else {tags add "sg_bp_turret_drive"}}
		else tagged "sg_p_wheel" {if tagged "sg_bp_wheel" {tags add "sg_own"} else {tags add "sg_bp_wheel"}}
	}
)
; robz_wp_bl_mark: before the feed, band tag set: a wear of two steps or more on the body, read by robz_pool_floor. 2026-12-30. Was: none
(define "robz_wp_bl_mark"
	{if tagged "sg_p_body" {if tagged "sg_b_d" {tags add "sg_bl_2"} else tagged "sg_b_h" {tags add "sg_bl_2"}}}
)
; 2026-12-10 owner: "Every component should have its own wear pool": the pool of the first volume of each blast layer; hull parts on the face rung by position (a named side
;   fitting = rear rung), other parts on their plate rung. Was (build b): front, rear or side pool of the hull only.
{on blast_hit
	{tags remove "sg_lw sg_ls"}	; 2026-12-10 (floor rule): layer marks, cleared at each layer; sg_lw only stands in saves from before 2026-12-30
	; 2026-12-30: a new core burst: the part marks of the last burst end; a part that the shell itself hit counts as worn. Was: none
	; 2026-12-31 owner: "Fix all but the disabled maps": a charge or rocket with two core layers runs this handler
	;   once per layer in the same instant (edamageblastwave.cpp:671-711, HitTarget), and the second layer cleared the marks of the first, so
	;   one burst wore the same part twice. sg_br = this burst is open: its later layers keep the marks. It ends after 0.1 s ({on blast_hit
	;   overload} at the end of robz_load.inc) or with the next hit on the vehicle (robz_pool_direct). Was: every core layer cleared them
	{tags remove "sg_br2"}
	{if min_energy 3.6 {if tagged "sg_br" {tags add "sg_br2"}}}	; sg_br2 = a second core layer of the open burst
	{if tagged "sg_br2"
		else min_energy 3.6
		{tags add "sg_br sg_br1"}	; sg_br1 = start the 0.1 s
		{tags remove "sg_bl_2 sg_bp_body sg_bp_turret sg_bp_mantlet sg_bp_engine sg_bp_transmission sg_bp_trackleft sg_bp_trackright sg_bp_gun sg_bp_gun2 sg_bp_turret_drive sg_bp_wheel"}
		{if tagged "sg_dh"
			{if tagged "sg_dh_body" {tags add "sg_bp_body"}}
			{if tagged "sg_dh_turret" {tags add "sg_bp_turret"}}
			{if tagged "sg_dh_mantlet" {tags add "sg_bp_mantlet"}}
			{if tagged "sg_dh_engine" {tags add "sg_bp_engine"}}
			{if tagged "sg_dh_transmission" {tags add "sg_bp_transmission"}}
			{if tagged "sg_dh_trackleft" {tags add "sg_bp_trackleft"}}
			{if tagged "sg_dh_trackright" {tags add "sg_bp_trackright"}}
			{if tagged "sg_dh_gun" {tags add "sg_bp_gun"}}
			{if tagged "sg_dh_gun2" {tags add "sg_bp_gun2"}}
			{if tagged "sg_dh_turret_drive" {tags add "sg_bp_turret_drive"}}
			{if tagged "sg_dh_wheel" {tags add "sg_bp_wheel"}}
		}
	}
	("robz_wp_migrate")
	("robz_pool_part")
	{if tagged "sg_sv" {tags add "sg_ls"}}
	{if tagged "sg_wp_any"
		{tags remove "sg_own sg_go"}
		{if tagged "sg_p_body" {if tagged "sg_dh_body" {tags add "sg_own"}}
			else tagged "sg_p_turret" {if tagged "sg_dh_turret" {tags add "sg_own"}}
			else tagged "sg_p_mantlet" {if tagged "sg_dh_mantlet" {tags add "sg_own"}}
			else tagged "sg_p_engine" {if tagged "sg_dh_engine" {tags add "sg_own"}}
			else tagged "sg_p_transmission" {if tagged "sg_dh_transmission" {tags add "sg_own"}}
			else tagged "sg_p_trackleft" {if tagged "sg_dh_trackleft" {tags add "sg_own"}}
			else tagged "sg_p_trackright" {if tagged "sg_dh_trackright" {tags add "sg_own"}}
			else tagged "sg_p_gun" {if tagged "sg_dh_gun" {tags add "sg_own"}}
			else tagged "sg_p_gun2" {if tagged "sg_dh_gun2" {tags add "sg_own"}}
			else tagged "sg_p_turret_drive" {if tagged "sg_dh_turret_drive" {tags add "sg_own"}}
			else tagged "sg_p_wheel" {if tagged "sg_dh_wheel" {tags add "sg_own"}}
			else tagged "sg_p_roller" {tags add "sg_own"}	; 2026-12-30: robz_roller_wear counts every blast on the rollers (tank.inc). Was: no pool
		}
		{if tagged "sg_br2" ("robz_wp_bp_part")}	; 2026-12-31 owner: "Fix all but the disabled maps": a part that the first core layer wore is not worn again. Was: none
		{if tagged "sg_own"	; the own burst of a direct HE hit on this part: counted by feed 1 (31.2)
			else min_energy 3.6 {tags add "sg_go"}	; ring guard: only a core delivers more than 3.6 (owner 2026-11-29, Set 41.1)
			else tagged "sg_dh" {tags add "sg_go"}	; a contact burst of a direct hit on this vehicle, other part
		}
		{if tagged "sg_go"
			{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1 sg_h_front sg_h_rear sg_h_side sg_hf"}
			("robz_wp_plate_off")
			{if tagged "sg_sv" {tags add "sg_h_side sg_hs sg_hf"}	; 2026-12-22: the side plate. Was: the rear plate
				else hit_side front {tags add "sg_h_front sg_hf"}
				else hit_side back {tags add "sg_h_rear sg_hf"}
				else {con "ROBZ-ALERT robz_pool_half_unknown: a blast has no position, no wear, in safety_pool.inc blast_hit"}
			}
			{if tagged "sg_hf"
				{if tagged "sg_p_face"
					("robz_pool_rung_front")
					("robz_pool_rung_rear")
					{call "robz_wp_plate_pick"}	; 2026-12-22: the plate of the part. Was: sg_blast_front or sg_blast_rear
					else
					("robz_wp_rung_part")
				}
				("sg_blast_part")
				("robz_wp_bl_mark")	; 2026-12-30. Was: none
				("robz_wp_feed")
			}
			{tags remove "sg_h_front sg_h_rear sg_h_side sg_hf"}
			("robz_wp_plate_off")
			{if min_energy 3.6 ("robz_wp_bp_part")}	; 2026-12-30: this part is worn, {on blast} skips it. Was: none
		}
		{tags remove "sg_own sg_go"}
	}
	{tags remove "sg_br2"}	; 2026-12-31
	{tags remove "sg_p_body sg_p_turret sg_p_mantlet sg_p_engine sg_p_transmission sg_p_trackleft sg_p_trackright sg_p_gun sg_p_gun2 sg_p_turret_drive sg_p_wheel sg_p_roller sg_p_any sg_p_face sg_wp_any sg_sv"}
}

; ---- feed 3: the other components that the same burst reaches ----
; 2026-12-30 owner: "Can we add handling for blast per component without compromising hitting weak points?"
;   The engine runs {on blast} once per part and layer with the energy that is left there behind the plates in front, nearest part first
;   (edamageblastwave.cpp:303-363). So each component wears by its own energy and its own plate, by the same tables as the first one.
;   Was: only the first volume of a layer wore ({on blast_hit}); a burst between track and hull wore the track and never the hull.
;   Weak points: this only adds wear. A blast that breaks a plate, the floor rule, the mine rules and the crew rules run as before. A strong
;   part that is met first no longer takes the wear of the part behind it.
;   Once per burst and component: sg_bp_<part>, 0.5 s (the blast front needs 0.4 s for 6 m). A part that the shell itself hit is
;   marked by {on blast_hit}. Only the plates of the component itself count here, not skirts, boxes and other fittings without a part, so
;   many small plates never add up.
;   Not here: small HE that hit the vehicle (sm_bh), mines (robz_mine.inc), wrecks, rings and fragments (E 3.6 or less), near bursts of guns from 75 mm
;   up (robz_nearmiss.inc has its own rules per part), rollers (robz_roller_wear). No module or jam roll (sg_nomod).
; ALERT robz_wp_burst_no_side (2026-12-30): a burst reached a component but has no front or back position: no wear there. Should never run.
{on blast
	{if min_energy 3.6	; first test: every ring and fragment layer ends here
		{delay 0.5 {tags remove "sg_bl_2 sg_bp_body sg_bp_turret sg_bp_mantlet sg_bp_engine sg_bp_transmission sg_bp_trackleft sg_bp_trackright sg_bp_gun sg_bp_gun2 sg_bp_turret_drive sg_bp_wheel sg_br"}}	; the marks also end when the rows below do nothing. 2026-12-31: sg_br too, if a load lost its timer. Was: without it
		{if tagged "sm_bh"
			else tagged "destroyed"
			else stuff "mine"
			else
			{tags remove "sg_p_body sg_p_turret sg_p_mantlet sg_p_engine sg_p_transmission sg_p_trackleft sg_p_trackright sg_p_gun sg_p_gun2 sg_p_turret_drive sg_p_wheel sg_p_roller sg_p_any sg_p_face sg_wp_any sg_sv sg_own"}
			{if volume "mantlet_gun" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}	; the same groups as robz_pool_part, by component only
				else volume "mantlet" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}
				else volume "mantlet2" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}
				else volume "mantlet1" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}
				else volume "mantled" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}
				else volume "hole_man" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}
				else component "mantlet" {tags add "sg_p_mantlet sg_p_face sg_wp_any"}
				else component "body" {tags add "sg_p_body sg_p_any sg_p_face sg_wp_any"}
				else component "turret" {tags add "sg_p_turret sg_p_any sg_p_face sg_wp_any"}
				else component "trackleft" {tags add "sg_p_trackleft sg_wp_any"}
				else component "trackright" {tags add "sg_p_trackright sg_wp_any"}
				else component "wheel" {tags add "sg_p_wheel sg_wp_any"}
				else component "engine" {tags add "sg_p_engine sg_p_any sg_p_face sg_wp_any"}
				else component "transmission" {tags add "sg_p_transmission sg_p_any sg_p_face sg_wp_any"}
				else component "gun2" {tags add "sg_p_gun2 sg_wp_any"}
				else component "gun" {tags add "sg_p_gun sg_wp_any"}
				else component "turret_drive" {tags add "sg_p_turret_drive sg_wp_any"}
			}
			{if tagged "sg_wp_any"
				("robz_wp_bp_part")
				{if not tagged "sg_own"
					{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1 sg_h_front sg_h_rear sg_h_side sg_hf"}
					("robz_wp_plate_off")
					{if tagged "sg_dhs" {tags add "sg_h_side sg_hs sg_hf"}	; the shell stood at a side plate
						else hit_side front {tags add "sg_h_front sg_hf"}
						else hit_side back {tags add "sg_h_rear sg_hf"}
						else {con "ROBZ-ALERT robz_wp_burst_no_side: a burst on a component has no position, no wear, in safety_pool.inc on blast"}
					}
					{if tagged "sg_hf"
						{if tagged "sg_p_face"
							("robz_pool_rung_front")
							("robz_pool_rung_rear")
							{call "robz_wp_plate_pick"}
							else
							("robz_wp_rung_part")
						}
						("sg_blast_part")
						("robz_wp_bl_mark")
						{tags add "sg_nomod"}
						("robz_wp_feed")
						{tags remove "sg_nomod"}
					}
					{tags remove "sg_h_front sg_h_rear sg_h_side sg_hf"}
					("robz_wp_plate_off")
				}
				{tags remove "sg_p_body sg_p_turret sg_p_mantlet sg_p_engine sg_p_transmission sg_p_trackleft sg_p_trackright sg_p_gun sg_p_gun2 sg_p_turret_drive sg_p_wheel sg_p_roller sg_p_any sg_p_face sg_wp_any sg_sv sg_own"}
			}
		}
	}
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
; 2026-12-22 (job sumfix): the burst of a small HE hit (sm_bh) takes the floor rule too. Was: old rule, lethal.
;   Hand charges (satchel, dynamite, kasapanos of 2 and 4 kg) beside a medium or heavy tank take it as well, robz_sc_floor. Was: old rule, lethal.
(define "robz_sc_floor"
	; 2026-12-22 owner rule (job sumfix): a satchel charge beside a medium tank tears the track, death only with the charge on the engine
	;   deck or under the belly; light vehicles die. sc_ct = the charge itself reached the hull with over 6 energy
	;   (robz_sc_mark, robz_nearmiss.inc: closer than about 0.45 m). Was: lethal as soon as any inner plate broke, so a
	;   T-34 died from a charge 1 m away through the gaps of the track and the 16 mm sponson floor.
	{if tagged "sc_ct"
		else tagged "sgr_5"	; a carriage with a rear plate under 15 mm counts as a light vehicle (Nimrod, Wespe, Hummel, M7, M19)
		else tagged "sgr_8"
		else tagged "sgr_10"
		else tagged "sgr_13"
		else "super_heavy_tank" {tags add "sg_gb"}
		else "heavy_tank" {tags add "sg_gb"}
		else "medium_tank" {tags add "sg_gb"}
	}
)
(define "robz_pool_floor_test"
	{tags remove "sg_gb"}
	{if tagged "sm_bh" {tags add "sg_gb"}
		else tagged "sg_bh"	; own burst of a direct hit: old rule
		else stuff "mine"	; mine under the hull: old rule, lethal, path not touched [I stuff tag, T]
		else stuff "lunge_mine"
		else tagged "as_low" {tags add "sg_gb"}	; 2027-01-01 owner (close attacks): an explosive placed on track, side, turret ring or gun of a medium or heavy tank (robz_late.inc of the as64 folder), magnets and sticky bombs too: floor rule. Was: none
		else stuff "satchel" ("robz_sc_floor")
		else stuff "dynamite_ladung" ("robz_sc_floor")
		else stuff "dynamite" ("robz_sc_floor")
		; 2026-12-22 (job sumfix): kasapanos (the hand grenade) falls to the row grenade, as the RPG-40 and the No. 82. Was: robz_sc_floor, the rule for charges,
		;   whose inner ring over 6 energy a grenade of 5 never has, so it could not kill
		else stuff "kasapanos_2kg" ("robz_sc_floor")
		else stuff "kasapanos_4kg" ("robz_sc_floor")
		else stuff "grenade"
		else stuff "goliath" {if not tagged "nm_dh" {tags add "sg_gb"}}	; 2026-12-22 owner: "goliath not killing tank from behind/under t70 engine": inside its kill reach (nm_dh, robz_nearmiss.inc) the old rule, lethal; farther out the floor rule. Was: floor rule, wear only
		else burned	; cook-off or fire: old rule
		else tagged "armored_car" {tags add "sg_gb"}
		; 2026-12-10 worker T audit (no Maus in the main mod, taught anyway): super heavy class. Was: none
		else "super_heavy_tank" {tags add "sg_gb"}
		else "heavy_tank" {tags add "sg_gb"}
		else "medium_tank" {tags add "sg_gb"}
		else "light_tank" {tags add "sg_gb"}
	}
)
; robz_pool_floor: the floor rule. Wear on the body pool (band h, two steps, at the face rung of the layer: a side
;   fitting first = rear rung, else front or rear by position) unless this burst already wore the body by two steps or more
;   (sg_bl_2; 2026-12-30, was: unless the layer had worn any pool, so a track met first took the wear of a floor that broke). Then one crew roll per seat, 0.25, once per burst (sg_gc, 0.5 s) [I].
; 2026-12-10 owner: "Every component should have its own wear pool": the body pool. Was: the side, front or rear pool by the same choice.
; ALERT robz_floor_no_side (2026-12-10): the floor rule found no side fitting and no front or back position: no wear.
;   Costs nothing on the normal path (free final else).
(define "robz_pool_floor"
	("robz_pool_part")
	{if tagged "sg_bl_2"	; 2026-12-30: this burst already wore the body by two steps or more. Was: sg_lw, any pool
		else tagged "sm_bh"	; 2026-12-22 (job sumfix): a small HE hit wore its part at bullet_hit. Was: none
		else tagged "sg_wp_any"
		{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1 sg_h_front sg_h_rear sg_h_side sg_hf sg_c_small sg_c_mid sg_c_big"}
		{if tagged "sg_ls" {tags add "sg_h_side sg_hf"}
			else hit_side front {tags add "sg_h_front sg_hf"}
			else hit_side back {tags add "sg_h_rear sg_hf"}
			else {con "ROBZ-ALERT robz_floor_no_side: a ground burst through a body plate has no side, no wear, in safety_pool.inc robz_pool_floor"}
		}
		{if tagged "sg_hf" {tags add "sg_b_h sg_bl_2"}("robz_wp_feed")}
		{tags remove "sg_h_front sg_h_rear sg_h_side sg_hf"}
	}
	{tags remove "sg_p_body sg_p_turret sg_p_mantlet sg_p_engine sg_p_transmission sg_p_trackleft sg_p_trackright sg_p_gun sg_p_gun2 sg_p_turret_drive sg_p_wheel sg_p_roller sg_p_any sg_p_face sg_wp_any sg_sv"}
	{if tagged "sm_bh"	; 2026-12-22 (job sumfix): no crew roll for small HE that did not pass the plate. Was: none
		else not tagged "sg_gc"
		{tags add "sg_gc"}
		{delay 0.5 {tags remove "sg_gc sg_bl_2"}}	; 2026-12-30: sg_bl_2. Was: sg_gc alone
		{if rand 0.25 {kill_crew "gunner"}}
		{if rand 0.25 {kill_crew "charger"}}
		{if rand 0.25 {kill_crew "commander"}}
		{if rand 0.25 {kill_crew "driver"}}
		{if rand 0.25 {kill_crew "gunner2"}}
		{if rand 0.25 {kill_crew "gunner1"}}	; 2026-12-31: seats of the 6th and 7th man, see robz_crew_more in safety_spall.inc. Was: never hit
		{if rand 0.25 {kill_crew "gunner3"}}
	}
)
; robz_pool_floor_hold: no hull break. The engine breaks the body part right after {on break_armor}; body_break is held
;   for 0.2 s so stat_break of vehicle.inc gives no kill credit and mp_destroy is not counted, and {on break} of
;   general_scripts_defines.inc mends the part at once (sg_gbt -> repair, sg_gbk). Only while the part works now.
; ALERT robz_floor_hull_left (2026-12-22, job sumfix): the hold ended and the hull is broken all the same, without a real hit in
;   that time: the next burst can set off the ammunition. Should never run.
; ALERT robz_floor_break_missing (2026-12-10): the hold was set but no body break came within 0.2 s: the hold is undone.
;   One timer per floor event.
(define "robz_pool_floor_hold"
	{if work "body"
		{if not tagged "body_break"
			{tags add "body_break sg_gbt"}
			{delay 0.2
				{tags remove "body_break sg_gbt"}
				{if not work "body"
					{if tagged "sg_bh" else tagged "destroyed"
						else {con "ROBZ-ALERT robz_floor_hull_left: the floor rule held the hull but it is broken all the same, in safety_pool.inc robz_pool_floor_hold"}
					}
				}
				{if tagged "sg_gbk" {tags remove "sg_gbk"}
					else {con "ROBZ-ALERT robz_floor_break_missing: the floor rule held the hull part but no hull break came, hold undone, in safety_pool.inc robz_pool_floor_hold"}
				}
			}
		}
	}
)

; ---- knocked out by wear (O4): crew bails as today, then the vehicle is dead (mp_destroy); 2026-12-10: called by
;   robz_wp_full_body and robz_wp_full_turret (was: step 10 of the front, rear or side pool) ----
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

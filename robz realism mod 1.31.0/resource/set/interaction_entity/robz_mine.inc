; =====================================================================================================================
; robz_mine.inc - anti-tank mines: a track strike cripples, a belly strike knocks out by class, a rear belly kills the engine
; =====================================================================================================================
; 2026-12-10 owner: "AT mines should still destroy tanks or at least cripple tanks based on actual historic 1st hand tests"
;   (plan notes/robz-heavy-he-mines-shrapnel-plan.md point 3, owner decision 4 accepted; build step 4 F).
; New file, was: none. Defines only. Included by entity.set right after robz_frag.inc (so after robz_redblack.inc)
;   and before car.inc and tank.inc, whose handlers call these defines. Callers:
;     tank/general_scripts_defines.inc {"tank"} on break_armor and on break_armor_again (marked "worker F mine block"):
;       every tank, half-track and armoured car of the tank block.
;     car.inc {"car"} on blast_hit, on break_armor, on break_armor_again: requested (notes/robz-heavy-he-build-F.md),
;       until then cars and trucks keep their old blast rows.
;   Defines expand at the call site, so the defines of safety_pool.inc, safety_modules.inc and general_scripts_defines
;   used here (robz_wp_add, robz_pool_floor_hold, robz_mod_susp_apply) resolve inside the tank block. [V eSDLReader.cpp:331]
;   Every number below is [I]; nothing here has run in the game [T].
;
; ---- what the player sees -------------------------------------------------------------------------------------------
;   Track over a mine: the track is torn (black), the running gear is bent (permanent top speed cut), the driver and
;   bow gunner may be hurt. Never a knock-out.
;   Mine under the front or middle of the belly: knock-out by class (light 0.3, medium 0.1, heavy 0.03, super heavy
;   0.01); otherwise the hull holds, the transmission breaks (red), the hull wear pool takes 3 steps, crew rolls.
;   Mine under the rear belly (the engine half): engine destroyed (black), no knock-out.
;   Half-tracks and armoured cars: a wheel strike tears the wheel (always, black: wheel tear block at the end) and hurts the
;   men above it; a track or belly strike as a light tank.
;
; ---- how the strike is told (what a script can read in a mine blast) -------------------------------------------------
;   - stuff tests the AMMO tags here: a mine blast has no weapon (edamageblastwave.cpp:317-319). antitank.mine carries
;     mine_heavy (step 1 A); s_mine.antipersonnel.mine carries antipersonnel. [V tags, T game]
;   - The FIRST armour the burst breaks decides (break_armor comes per volume, nearest first; tag rzm_b marks the burst
;     for 0.3 s and later volumes of the same burst only hold the hull): track part = track strike; wheel = wheel
;     strike; engine volume or a body plate whose point is behind the model origin (hit_side back by position,
;     INT-07) = rear belly; a body plate in front of it = belly. [I]
;   - Cannot be told: which link of the track or how far off the track centre the fuse was; a mine that breaks
;     nothing and finds no hull part within 0.8 m (robz_mine_under, 2026-12-22) does nothing here (the armour held); the real floor from the side or rear hull plate (a blast has only
;     front or back); where the engine bay begins (the model origin is the line, not the engine volume, when the
;     body plate is met first); a second mine stacked under the first.
;
; ---- tunable numbers [I] (change them here only) ---------------------------------------------------------------------
;   knock-out chance of a belly strike (robz_mine_ko_roll), by class flag or tag:
;     light_tank 0.30   medium_tank 0.10   heavy_tank 0.03   super_heavy_tank 0.01   armored_car (half-track and
;     armoured car) 0.30   no class 0.10 (alert robz_mine_class_unknown)
;   on a knock-out each seat dies 0.5 (the old body rule, kept for the knock-out only).
;   driver wound chance (plan 0.4 light, 0.3 medium, 0.2 heavy and super heavy; wheeled 0.6): no wound action
;     exists for a crew seat, so one wound in four kills (src s1: about 1 killed to 3 wounded) and the rest is the
;     stun of the class blast rows: kill chance light 0.10, medium 0.075, heavy 0.05, super heavy 0.05, armored_car
;     0.15. Rolled for driver and gunner2 (bow gunner) on track and belly strikes, for driver on wheel and rear strikes.
;   belly strike without knock-out: hull wear pool + 3 steps, cap 9 (a mine never fills the pool: the class roll
;     above is the only knock-out of a mine) (robz_wp_add, safety_pool.inc); transmission break (red).
;   light mine (mine_light, no file has it yet) on heavy_tank or super_heavy_tank tracks: the track stays as the
;     engine left it (red), no tear (src s1: the US M1 had trouble breaking Tiger tracks).
;   anti-personnel mine: no rule here beyond holding the hull (no knock-out, no crew roll); the engine's own track
;     break stays (red).
;   trucks and cars (robz_mine_car): belly knock-out 0.5 (soft skin), driver kill 0.15 on every strike. A vehicle of the car block
;     with a track part (half-track, zgkw303f) takes the half-track 0.30 (2026-12-22, was: 0.5).
;
; ---- tags (entity tags only, no flag name) --------------------------------------------------------------------------
;   rzm_b  burst mark, 0.3 s       rzm_x  the old body rule of general_scripts_defines stands aside (cleared there)
;   rzm_h, rzm_l, rzm_ap  mine class of this burst (cleared at the end)       rzm_ko  knock-out rolled (cleared)
;   rzm_kl, rzm_km, rzm_kh, rzm_kc  crew kill chance class of this strike (cleared at the end)
;   rzm_nt  light mine on a heavy or super heavy track: no tear (cleared after the track rule)
;
;   rzm_ub  this part is a hull part (robz_mine_under, cleared there)
;   rzm_cb  a car or truck lived through a belly strike, 0.3 s (robz_mine_car, read by robz_mine_car_rockets)
;   rzm_hf  the vehicle is in the list of high floors (robz_mine_high_floor, cleared in robz_mine_under)
;   rzm_u  a hull part stood within 0.8 m of the mine (robz_mine_under, 0.1 s)   rzm_ur  the same, rear half of a tank
;   rzm_lv  cannon.inc nebelwerfer: a rocket vehicle stood over the mine (cleared there)
;   rzm_tk  track strike, 0.3 s (robz_mine_track)      rzm_ld  the load roll of this burst is done, 0.3 s
;
; ---- load rolls [I] (2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines)) ----
;   rockets in outside frames (Sd.Kfz. 251 Stuka zu Fuss, Sd.Kfz. 4 Panzerwerfer) and on trucks (BM-13, BM-8-48, BM-31, zgkw303f): 0.10 when
;   the core reaches the hull (robz_mine_rockets), on trucks when the hull stands within 0.8 m (robz_mine_car_rockets). The frames or the launcher sit about 1 m over the floor, cases thin, but TNT and propellant need
;   a hit by fragments or a fire: a small extra. Only with a load that may explode (nx_ok), else no roll.
;   flame fuel in tanks on the hull floor (Wasp, Sd.Kfz. 251/16, SS-Ki flame tank ss-d): 0.20 on a belly strike, 0.10 on a track or wheel strike
;   (robz_mine_fuel): the floor plate tears the tank open; the fuel burns, no blast (robz_nx_flame).
;   On top of the class roll: belly 1 - 0.70 x 0.90 = 0.37 with rockets, 1 - 0.70 x 0.80 = 0.44 with flame fuel.
;   Was: a sure loss, the rocket and flame blocks called explosion for every burst on the hull.
;
; ---- alerts ---------------------------------------------------------------------------------------------------------
; ALERT robz_mine_class_unknown: a mine blast without mine_heavy, mine_light or antipersonnel tag: taken as
;   mine_heavy. Also: a mine reached a vehicle with no class flag or tag: knock-out chance 0.10, crew class medium.
; ALERT robz_mine_volume_unknown: the first armour a mine broke is no track, wheel, engine or body part and has no
;   front or back: hull held, nothing else.
; ALERT robz_mine_ko: a belly strike knocked the vehicle out (report line for tests, not a fault).
; ALERT robz_mine_load: the load roll set off the rockets or the flame fuel (report line for tests, not a fault).
; ALERT robz_mine_no_hull_death: a belly knock-out was rolled but the vehicle has no hull death of its class (mp_destroy); the
;   quiet wreck of robz_mine_wreck follows (np_sdkfz8 has no tank block, expected there only).
; ALERT robz_mine_beside: a mine within 0.8 m of the hull broke no plate and the vehicle is not in the list robz_mine_high_floor: normal
;   for a mine beside the vehicle; for a mine under it the vehicle needs a row in the list.
; ALERT robz_mine_part_not_black: the track or engine a mine destroyed is not destroyed after the call.
; =====================================================================================================================

; robz_mine_class: mine class of this burst from the ammo tags.
(define "robz_mine_class"
	{tags remove "rzm_h rzm_l rzm_ap"}
	{if stuff "mine_heavy" {tags add "rzm_h"}
		else stuff "mine_light" {tags add "rzm_l"}
		else stuff "antipersonnel" {tags add "rzm_ap"}
		else
		{tags add "rzm_h"}
		{con "ROBZ-ALERT robz_mine_class_unknown: a mine blast has no mine_heavy, mine_light or antipersonnel tag, taken as mine_heavy, in robz_mine.inc robz_mine_class"}
	}
)

; robz_mine_crew_class: crew kill class of the vehicle (tunable block above).
(define "robz_mine_crew_class"
	{tags remove "rzm_kl rzm_km rzm_kh rzm_kc"}
	{if "super_heavy_tank" {tags add "rzm_kh"}
		else "heavy_tank" {tags add "rzm_kh"}
		else "medium_tank" {tags add "rzm_km"}
		else "light_tank" {tags add "rzm_kl"}
		else tagged "armored_car" {tags add "rzm_kc"}
		else
		{tags add "rzm_km"}
		{con "ROBZ-ALERT robz_mine_class_unknown: a mine reached a vehicle with no class flag or tag, crew class medium, in robz_mine.inc robz_mine_crew_class"}
	}
)

; robz_mine_kill: one kill roll for seat %s by the crew class of this strike.
(define "robz_mine_kill"
	{if tagged "rzm_kl" {if rand 0.10 {kill_crew "%s"}}
		else tagged "rzm_km" {if rand 0.075 {kill_crew "%s"}}
		else tagged "rzm_kh" {if rand 0.05 {kill_crew "%s"}}
		else tagged "rzm_kc" {if rand 0.15 {kill_crew "%s"}}
	}
)

; robz_mine_ko_roll: knock-out roll of a belly strike by class; sets rzm_ko.
(define "robz_mine_ko_roll"
	{tags remove "rzm_ko"}
	{if "super_heavy_tank" {if rand 0.01 {tags add "rzm_ko"}}
		else "heavy_tank" {if rand 0.03 {tags add "rzm_ko"}}
		else "medium_tank" {if rand 0.10 {tags add "rzm_ko"}}
		else "light_tank" {if rand 0.30 {tags add "rzm_ko"}}
		else tagged "armored_car" {if rand 0.30 {tags add "rzm_ko"}}
		else {if rand 0.10 {tags add "rzm_ko"}}
	}
)

; robz_mine_hold: the hull is not counted broken by this burst (safety_pool.inc robz_pool_floor_hold: the body part
;   the engine breaks after break_armor is mended at once). Body volumes only.
(define "robz_mine_hold"
	{if volume "body" ("robz_pool_floor_hold")}
)

; robz_mine_track: track strike. Heavy mine: the track part of the hit is destroyed (torn, black), the running gear
;   is bent (robz_mod_susp_apply: permanent top speed cut, stands for the torn road wheels: tank models have no road
;   wheel part). Light mine on heavy or super heavy: nothing more (the engine break stays red).
(define "robz_mine_track"
	{tags add "rzm_tk"}	; 2026-12-22 (N-894): read by robz_mine_fuel. Was: none
	{delay 0.3 {tags remove "rzm_tk"}}
	{if tagged "rzm_l" {if "heavy_tank" {tags add "rzm_nt"} else "super_heavy_tank" {tags add "rzm_nt"}}}
	{if tagged "rzm_nt" {tags remove "rzm_nt"}
		else
		("robz_torn_cur")
		{damage_report "%p" "component/track_broken"}
		{if not destroyed
			{con "ROBZ-ALERT robz_mine_part_not_black: the track a mine tore is not destroyed after the call, in robz_mine.inc robz_mine_track"}
		}
		{if not tagged "rzm_l" {if not tagged "mod_susp_gone" ("robz_mod_susp_apply")}}
	}
	("robz_mine_kill" s(driver))
	("robz_mine_kill" s(gunner2))
	("robz_mine_kill" s(gunner1))	; 2026-12-31: seats of the 6th and 7th man, see robz_crew_more in safety_spall.inc. Was: never hit
	("robz_mine_kill" s(gunner3))
)

; robz_mine_rear: rear belly strike. Engine destroyed (black), hull held, driver roll. No knock-out, no fire row.
(define "robz_mine_rear"
	("robz_mine_hold")
	{if not destroyed "engine" 1
		{components "engine" destroy}
		{damage_report "engine" "component/engine_destroyed"}
		{if not destroyed "engine" 1
			{con "ROBZ-ALERT robz_mine_part_not_black: the engine a mine destroyed is not destroyed after the call, in robz_mine.inc robz_mine_rear"}
		}
	}
	("robz_mine_kill" s(driver))
)

; robz_mine_belly: belly strike (front or middle). Knock-out by class, else hull held, transmission break,
;   hull wear pool + 3 (cap 9), driver and bow gunner rolls.
(define "robz_mine_belly"
	("robz_mine_ko_roll")
	{if tagged "rzm_ko"
		{tags remove "rzm_ko"}
		{con "ROBZ-ALERT robz_mine_ko: a mine under the belly knocked the vehicle out (class roll), in robz_mine.inc robz_mine_belly"}
		{if rand 0.5 {kill_crew "gunner"}}
		{if rand 0.5 {kill_crew "charger"}}
		{if rand 0.5 {kill_crew "commander"}}
		{if rand 0.5 {kill_crew "driver"}}
		{if rand 0.5 {kill_crew "gunner2"}}
		{if rand 0.5 {kill_crew "gunner1"}}	; 2026-12-31: seats of the 6th and 7th man, see robz_crew_more in safety_spall.inc. Was: never hit
		{if rand 0.5 {kill_crew "gunner3"}}
		{if not tagged "destroyed" {call "mp_destroy"}}
			; 2026-12-22 (N-894): np_sdkfz8 has no tank block, so mp_destroy finds no handler there: the quiet wreck. Was: it drove on
			;   0.5 s later, because the hull death of the others does not show in the same instant
			{delay 0.5
				{if not tagged "destroyed" {if not destroyed "body" 1
					{con "ROBZ-ALERT robz_mine_no_hull_death: a mine under the belly knocked the vehicle out but its class has no hull death, quiet wreck, in robz_mine.inc robz_mine_belly"}
					("robz_mine_wreck")
				}}
			}
		else
		("robz_mine_hold")
		{if work "transmission" 1 {components "transmission" break}{damage_report "transmission" "component/empty"}}
		{tags remove "sg_lr"}
		("robz_wp_add" p(body) steps(3) cap(9))
		("robz_mine_kill" s(driver))
		("robz_mine_kill" s(gunner2))
		("robz_mine_kill" s(gunner1))	; 2026-12-31: seats of the 6th and 7th man, see robz_crew_more in safety_spall.inc. Was: never hit
		("robz_mine_kill" s(gunner3))
	}
)

; robz_mine_break: ENTRY for the tank block. First line of the mine branch in {on break_armor} and
;   {on break_armor_again} of general_scripts_defines.inc (name blast, stuff mine). Sets rzm_x on a body volume so
;   the old body rule there stands aside (it clears rzm_x).
(define "robz_mine_break"
	{if volume "body" {tags add "rzm_x"}}
	{if tagged "destroyed"
		; 2026-12-22 (owner: "yes" to the mine repair): the inner crew space is no armour, so it no longer decides the strike; the next
		;   real plate of the burst does. Was: no rows here, a mine under the Sd.Kfz. 251 met inbody first, gave the alert
		;   robz_mine_volume_unknown and the belly roll (0.30) never ran.
		else volume "inbody"
		else volume "inbody1"
		else volume "inbody2"
		else volume "op_in"	; 2026-12-22 (N-894): inner floor boxes of open vehicles (tag op_in, ot_floor of the Wasp), same reason. Was: alert volume unknown, no belly roll
		else component "roller"	; 2026-12-30: mine rollers have their own pool (tank.inc, block mine_exploder). Was: alert volume unknown
		else tagged "rzm_b"	; a later volume of the same burst: hull held only
		("robz_mine_hold")
		else
		{tags add "rzm_b"}
		{delay 0.3 {tags remove "rzm_b"}}
		("robz_mine_class")
		("robz_mine_crew_class")
		{if tagged "rzm_ap" ("robz_mine_hold")
			else component "trackleft" ("robz_mine_track" p(trackleft))
			else component "trackright" ("robz_mine_track" p(trackright))
			else component "wheel" ("robz_mine_kill" s(driver))	; the wheel tear is in the wheeled blast rows of car.inc
			else volume "engine" ("robz_mine_rear")
			else volume "body"
			; 2026-12-11 tune to owner target (armoured car belly knock-out 0.30 at any burst height): half-tracks and
			;   armoured cars (tag armored_car, engine in front) send every body plate to robz_mine_belly; robz_mine_rear
			;   only for the engine volume itself (row above). Was: front or back by hit_side for every class, back ->
			;   robz_mine_rear (engine destroyed, burn-out: 251 under the hull out 0.77 to 0.86 in the simulator).
			{if tagged "armored_car" ("robz_mine_belly")
				else hit_side back ("robz_mine_rear")
				else hit_side front ("robz_mine_belly")
				else ("robz_mine_hold")
				{con "ROBZ-ALERT robz_mine_volume_unknown: a mine broke a body plate with no front or back, hull held, in robz_mine.inc robz_mine_break"}
			}
			else
			{con "ROBZ-ALERT robz_mine_volume_unknown: the first armour a mine broke is no track, wheel, engine or body, nothing done, in robz_mine.inc robz_mine_break"}
		}
		{tags remove "rzm_h rzm_l rzm_ap rzm_kl rzm_km rzm_kh rzm_kc"}
	}
)

; robz_mine_under: 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines).
;   Called per hull part from {on blast} of the four class files (tank/tank_*.inc). The marker layer of antitank.mine
;   (energy 0.01 to 0.8 m) finds a hull floor the core (0.51 m) does not reach. 0.1 s later, when no armour was broken
;   (rzm_b) and no wheel or track was struck (rzm_wd) by the same burst, the belly rule of the class runs, for a tank
;   whose rear half was met the rear rule. Was: such a mine did nothing at all.
;   2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines, review): only for the vehicles of robz_mine_high_floor. A blast tells
;   no left or right side, so a mine beside a car with a low floor (Humber at 0.7 m, Staghound at 0.3 m) took the belly rule too: 0.33 lost.
;   Under a low floor the core itself breaks the plate, so these need no marker. Was: every vehicle of the tank block.
;   Cannot be told: a mine beside a vehicle of the list within 0.8 m of the hull (the high side of its hull, about 0.3 m beside).

; robz_mine_high_floor: sets rzm_hf on a vehicle whose floor lies over 0.51 m above the ground, at the middle or at one end.
;   Measured on the hull volumes of every btr, car and tank def, 2026-12-22. The word is the name tag of the def (LOADGATE line).
;   A new vehicle with a high floor needs a row here (alert robz_mine_beside comes for a mine under it).
(define "robz_mine_high_floor"
	{tags remove "rzm_hf"}
	{if tagged "robz_pm_lancia1zm" {tags add "rzm_hf"}
		else tagged "robz_pm_m16" {tags add "rzm_hf"}
		else tagged "robz_pm_m20" {tags add "rzm_hf"}
		else tagged "robz_pm_m8grayhound" {tags add "rzm_hf"}
		else tagged "robz_pm_m2halftrack" {tags add "rzm_hf"}
		else tagged "robz_pm_m2halftrack_2" {tags add "rzm_hf"}
		else tagged "robz_pm_m4halftrack" {tags add "rzm_hf"}
		else tagged "robz_pm_np_m15a1" {tags add "rzm_hf"}
		else tagged "robz_pm_np_m5" {tags add "rzm_hf"}
		else tagged "robz_pm_np_t15" {tags add "rzm_hf"}
		else tagged "robz_pm_np_t19" {tags add "rzm_hf"}
		else tagged "robz_pm_np_t48" {tags add "rzm_hf"}
		else tagged "robz_pm_np_t48_en" {tags add "rzm_hf"}
		else tagged "robz_pm_np_t48_us" {tags add "rzm_hf"}
		else tagged "robz_pm_np_sdkfz250_1" {tags add "rzm_hf"}
		else tagged "robz_pm_np_sdkfz250_10" {tags add "rzm_hf"}
		else tagged "robz_pm_np_sdkfz250_7" {tags add "rzm_hf"}
		else tagged "robz_pm_np_sdkfz250_9" {tags add "rzm_hf"}
		else tagged "robz_pm_np_sdkfz8_flak" {tags add "rzm_hf"}
		else tagged "robz_pm_np_sdkfz8" {tags add "rzm_hf"}
		else tagged "robz_pm_np_sdkfz8_single" {tags add "rzm_hf"}
		else tagged "robz_pm_k50_tractor" {tags add "rzm_hf"}
		else tagged "robz_pm_sdkfz232" {tags add "rzm_hf"}
		else tagged "robz_pm_sdkfz7" {tags add "rzm_hf"}
		else tagged "robz_pm_sdkfz7_2" {tags add "rzm_hf"}
		else tagged "robz_pm_sdkfz8" {tags add "rzm_hf"}
		else tagged "robz_pm_steyr_rso" {tags add "rzm_hf"}
		else tagged "robz_pm_bt42" {tags add "rzm_hf"}
		else tagged "robz_pm_bt7_35" {tags add "rzm_hf"}
		else tagged "robz_pm_bt7_35k" {tags add "rzm_hf"}
		else tagged "robz_pm_bt7_37_0" {tags add "rzm_hf"}
		else tagged "robz_pm_bt7_37_1" {tags add "rzm_hf"}
		else tagged "robz_pm_grille" {tags add "rzm_hf"}
		else tagged "robz_pm_grille_42" {tags add "rzm_hf"}	; 2026-12-30 year split, owner: "Check shells by year for every unit and split where needed"
		else tagged "robz_pm_marder_3m" {tags add "rzm_hf"}
		else tagged "robz_pm_marder_3m_ss" {tags add "rzm_hf"}
		else tagged "robz_pm_matildamk1" {tags add "rzm_hf"}
		else tagged "robz_pm_m4a3m" {tags add "rzm_hf"}
		else tagged "robz_pm_m4a3m_eng" {tags add "rzm_hf"}
		else tagged "robz_pm_m4a3m_eng_single" {tags add "rzm_hf"}
		else tagged "robz_pm_jagdtiger" {tags add "rzm_hf"}
		else tagged "robz_pm_jagdtiger_ger2" {tags add "rzm_hf"}
		else tagged "robz_pm_m26e4" {tags add "rzm_hf"}
		else tagged "robz_pm_m26e4_ace" {tags add "rzm_hf"}
	}
)
(define "robz_mine_under"
	{if stuff "mine_heavy"
		{if min_energy 0.011	; review 2026-12-22: the marker layer is the only one of 0.01. Was: {if min_energy 1.05
			else min_energy 0.009
			{tags remove "rzm_ub"}
			{if volume "body" {tags add "rzm_ub"}
				else volume "body3" {tags add "rzm_ub"}	; Sd.Kfz. 232: its lowest hull volume has no row in the def, so no tag body
			}
			{if tagged "rzm_ub"
				{tags remove "rzm_ub"}
				{if tagged "destroyed"
					else tagged "rzm_u"
					else
					{tags add "rzm_u"}
					{if tagged "armored_car" else hit_side back {tags add "rzm_ur"}}
					{delay 0.1
						{tags remove "rzm_u"}
						{if tagged "destroyed"
							else tagged "rzm_b"
							else tagged "rzm_wd"
							else
							("robz_mine_high_floor")
							{if tagged "rzm_hf"
								{tags remove "rzm_hf"}
								{tags add "rzm_b"}
								{delay 0.3 {tags remove "rzm_b"}}
								("robz_mine_crew_class")
								{if tagged "rzm_ur" ("robz_mine_rear")
									else
									("robz_mine_belly")
								}
								{tags remove "rzm_kl rzm_km rzm_kh rzm_kc"}
								else
								{con "ROBZ-ALERT robz_mine_beside: a mine within 0.8 m of the hull broke no plate and the vehicle is not in the list of high floors, nothing done, in robz_mine.inc robz_mine_under"}
							}
						}
						{tags remove "rzm_ur"}
					}
				}
			}
		}
	}
)

; robz_mine_rockets, robz_mine_fuel: 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines).
;   Load rolls of a mine, numbers and reasons in the header. Callers: cannon.inc nebelwerfer, car.inc katusha and
;   np_sdkfz251_1w ({on blast}, hull part, energy over 3); robz_mine_car_rockets for every car or truck with a launcher (tag robz_rl_on,
;   review 2026-12-22, was: the BM-13 alone); new/tank_sounds.inc wasp and np_sdkfz251_16, tank.inc ss-d ({on break_armor}).
(define "robz_mine_rockets"
	{if tagged "destroyed"
		else tagged "rzm_ld"
		else
		{tags add "rzm_ld"}
		{delay 0.3 {tags remove "rzm_ld"}}
		{if rand 0.10
			("robz_nx_check")
			{if tagged "nx_ok"
				{con "ROBZ-ALERT robz_mine_load: a mine set off the rockets aboard, in robz_mine.inc robz_mine_rockets"}
				{call "explosion"}
			}
		}
	}
)
(define "robz_mine_fuel_burn"
	{con "ROBZ-ALERT robz_mine_load: a mine set the flame fuel alight, in robz_mine.inc robz_mine_fuel"}
	{call "robz_nx_flame"}
)
(define "robz_mine_fuel"
	{if tagged "destroyed"
		else tagged "rzm_ld"
		else
		{tags add "rzm_ld"}
		{delay 0.3 {tags remove "rzm_ld"}}
		{if tagged "rzm_tk" {if rand 0.10 ("robz_mine_fuel_burn")}
			else tagged "rzm_wd" {if rand 0.10 ("robz_mine_fuel_burn")}
			else rand 0.20 ("robz_mine_fuel_burn")
		}
	}
)

; robz_mine_car_rockets: 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines, review). Called per part from
;   {on blast} of the car block: BM-8-48, BM-31 and zgkw303f roll for their rockets like the BM-13 (once per burst, rzm_ld). Only on a
;   belly strike that was survived (rzm_cb), and only by the core or by the marker layer (hull within 0.8 m: the floors of the BM-8-48 and
;   the BM-31 are out of reach of the core), so a mine metres away rolls nothing here. Was: only the block katusha (BM-13) had a roll.
(define "robz_mine_car_rockets"
	{if tagged "rzm_cb"
		{if tagged "robz_rl_on"
			{if stuff "mine_heavy"
				{if min_energy 3 ("robz_mine_rockets")
					else min_energy 0.011
					else min_energy 0.009 ("robz_mine_rockets")
				}
			}
		}
	}
)

; robz_mine_car: ENTRY for cars and trucks ({"car"} on blast_hit, requested). Replaces blast_body for a mine:
;   wheel strike = the wheel tear of the wheeled blast rows + driver roll; engine volume first = engine destroyed;
;   any other first volume (body, cabin, bodyback, fuel, inventory) = knock-out 0.5 through blast_body, else driver
;   roll. Once per burst (rzm_b).
; 2026-12-22 review finding, after the owner "yes" to the wheel row (robz_mine_wheel_ko): the track part is tested first here too, as in
;   robz_mine_wheel_ko: a half-track of the car block 0.30, as armored_car in robz_mine_ko_roll. Was: 0.5 for every vehicle here,
;   so the zgkw303f took the truck row.
; 2026-12-22 (N-894): a vehicle that is car and light tank at once (Sd.Kfz. 301 Wanze) is left to robz_mine_break: two rules
;   rolled for it (track strike 0.30 instead of none, second death, alert robz_pool_ko_twice). A track part first (zgkw303f)
;   is torn, driver roll, no knock-out, as robz_mine_track. Was: both rows missing, the belly roll ran.
(define "robz_mine_car"
	{if tagged "destroyed"
		else "light_tank"
		else tagged "rzm_b"
		else
		{tags add "rzm_b"}
		{delay 0.3 {tags remove "rzm_b"}}
		("robz_mine_class")
		{tags add "rzm_kc"}
		{if tagged "rzm_ap"
			else volume "wheel" ("robz_mine_kill" s(driver))
			else component "trackleft" ("robz_torn_cur"){damage_report "trackleft" "component/track_broken"}("robz_mine_kill" s(driver))
			else component "trackright" ("robz_torn_cur"){damage_report "trackright" "component/track_broken"}("robz_mine_kill" s(driver))
			else volume "engine"
			{if not destroyed "engine" 1
				{components "engine" destroy}
				{damage_report "engine" "component/engine_destroyed"}
				{if not destroyed "engine" 1
					{con "ROBZ-ALERT robz_mine_part_not_black: the engine a mine destroyed is not destroyed after the call, in robz_mine.inc robz_mine_car"}
				}
			}
			("robz_mine_kill" s(driver))
			else
			{tags remove "rzm_ht rzm_ko"}
			{if work "trackleft" 1 {tags add "rzm_ht"}
				else broken "trackleft" 1 {tags add "rzm_ht"}
				else destroyed "trackleft" 1 {tags add "rzm_ht"}
				else work "trackright" 1 {tags add "rzm_ht"}
				else broken "trackright" 1 {tags add "rzm_ht"}
				else destroyed "trackright" 1 {tags add "rzm_ht"}
			}
			{if tagged "rzm_ht" {if rand 0.30 {tags add "rzm_ko"}}
				else rand 0.5 {tags add "rzm_ko"}
			}
			{tags remove "rzm_ht"}
			{if tagged "rzm_ko"
				{tags remove "rzm_ko"}
				{con "ROBZ-ALERT robz_mine_ko: a mine under a car, truck or half-track knocked it out (roll 0.5 or 0.30), in robz_mine.inc robz_mine_car"}
				{call "blast_body"}
				else
				("robz_mine_kill" s(driver))
				; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines, review): marks the belly strike for robz_mine_car_rockets. Was: none
				{tags add "rzm_cb"}
				{delay 0.3 {tags remove "rzm_cb"}}
			}
		}
		{tags remove "rzm_h rzm_l rzm_ap rzm_kc"}
	}
)

; =====================================================================================================================
; wheel tear of an AT mine: 2026-12-10 owner: "at mine should destroy and tear the wheel if it has one" (worker H)
;   New block, was: none (a mine tore a wheel only by the energy rows of robz_tear.inc robz_tear_vehicle_wheel_blast:
;   over 2.5 tear, 1.5 to 2.5 flat). Now the wheel an AT mine reaches first is always torn off and destroyed (black).
;   Callers: car.inc {on blast} of the blocks wheeled vehicle, wheeled_6, wheeled_8 (cars, trucks, armoured cars,
;   half-tracks), cannon.inc {on blast overload} of block cannon (towed guns), moto.inc {on blast} (motorcycles).
;
; ---- tunable choices [I] ---------------------------------------------------------------------------------------------
;   mine_heavy (antitank.mine) and an untagged mine: tear, always.
;   mine_light (no file has it yet): tear too [I] (a light AT mine still blows a road wheel off a car or truck).
;   antipersonnel: no tear [I] (a few hundred grams: a flat tyre by the energy rows at most).
;   Energy floor 1.5 at the wheel (the flat floor of robz_tear.inc): a mine bursting metres away tears nothing.
;
; ---- which wheel (one per burst; the blast reaches the parts nearest first [T]) ----------------------------------------
;   The first part of the burst at or over the floor decides:
;     a wheel          that wheel is torn                                    (strike on the wheel)
;     a track          no wheel tear (track strike of a half-track: robz_mine_track tears the track)
;     body, engine     the next wheel the burst reaches is torn, at any energy (the nearest wheel) [T]
;   Tags: rzm_wd (burst decided, 0.3 s), rzm_wh (hull struck first, 0.3 s), rzm_wn (this part is the wheel to tear; cleared by the caller).
; ALERT robz_mine_part_not_black: the wheel a mine tore is not destroyed after the tear (same alert name as the
;   track and engine rows above).
; =====================================================================================================================

(define "robz_mine_wheel_done"
	{tags add "rzm_wd"}
	{delay 0.3 {tags remove "rzm_wd"}}
)
; robz_mine_wheel_pick2: the first part over the floor decides (table above). A hull or engine part first (rzm_wh,
;   0.3 s): the next wheel the burst reaches is torn at any energy (the mine core rarely reaches a wheel from under the
;   middle of the hull; the outer layer of the same burst reaches all wheels, the first one listed is taken) [T].
(define "robz_mine_wheel_pick2"
	{if tagged "rzm_wd"	; this burst decided already
		else component "wheel"
		{if min_energy 1.5
			("robz_mine_wheel_done")
			{tags add "rzm_wn rzm_wf"}	; 2026-12-11 owner: "At mine under a wheel should definitely kill a truck and a high chance to kill armored cars.": rzm_wf = wheel strike. Was: rzm_wn only
			else tagged "rzm_wh"
			("robz_mine_wheel_done")
			{tags add "rzm_wn"}
		}
		else min_energy 1.5
		{if component "trackleft" ("robz_mine_wheel_done")
			else component "trackright" ("robz_mine_wheel_done")
			else component "track" ("robz_mine_wheel_done")
			else
			{tags add "rzm_wh"}
			{delay 0.3 {tags remove "rzm_wh"}}
		}
	}
)
; robz_mine_wheel_pick: per part of a blast; sets rzm_wn when this part is the wheel an AT mine tears.
(define "robz_mine_wheel_pick"
	{tags remove "rzm_wn rzm_wf"}	; 2026-12-11: rzm_wf too. Was: rzm_wn only
	{if tagged "destroyed"
		else stuff "antipersonnel"
		else stuff "mine_heavy" ("robz_mine_wheel_pick2")
		else stuff "mine_light" ("robz_mine_wheel_pick2")
		else stuff "mine" ("robz_mine_wheel_pick2")	; untagged mine: as mine_heavy (robz_mine_class)
	}
)
; robz_mine_wheel_check: after the tear, in the same part context.
(define "robz_mine_wheel_check"
	{damage_report "wheel" "<c(FF1F00)>Mine: Wheel Torn Off<c(FFFFFF)>"}
	{if not destroyed
		{con "ROBZ-ALERT robz_mine_part_not_black: the wheel a mine tore is not destroyed after the tear, in robz_mine.inc robz_mine_wheel_check"}
	}
)
; robz_mine_wheel_ko: 2026-12-11 owner: "At mine under a wheel should definitely kill a truck and a high chance to kill armored cars." (worker H).
;   New, was: none (the wheel was torn and the vehicle lived unless another row killed it). Knock-out of a wheel
;   strike (rzm_wf: the wheel was the first part over the floor; hull-first bursts keep the belly rolls of F).
;   Tunable [I]:            mine_heavy (and untagged)   mine_light
;     car, truck (car)      1                           1
;     armoured car          0.70                        0.35
;     half-track            0.40                        0.20 (coordinator gave none: half of 0.40) [I]
;   half-track = any vehicle with a track part (2026-12-22, was: only with the tag armored_car, so the zgkw303f counted as a truck);
;   armoured car = tag armored_car without a track part; car, truck = the rest.
;   Crew by the existing rolls: robz_pool_ko (crew bails) for armour, blast_body of car.inc for cars and trucks,
;   plus the driver roll of robz_mine_car (F).
; ALERT robz_mine_ko: a wheel strike knocked the vehicle out (report line for tests, not a fault).
;   motorcycle                1                           1 (its own plate rule in moto.inc wrecks it anyway)
; 2026-12-22 (owner: "yes" to the mine repair): every vehicle without the tag armored_car and without a track part takes the car row. Was: the row asked
;   tagged "car", which is a word of the props line and never a tag, so no car or truck was ever knocked out by a wheel strike.
; ALERT robz_mine_ko_family: the knock-out of a wheel strike was called, but the vehicle is still alive: a vehicle class with
;   no knock-out of its own. Was: a vehicle with neither tag car nor armored_car (printed for every car and truck).

; robz_mine_wreck: quiet wreck when the knock-out event of the class does not exist (np_sdkfz8 is an armoured car without the
;   tank block, a motorcycle has no blast_body). Quiet for a vehicle that is dead, explodes or stands under a near miss.
;   2026-12-22, was: none, the np_sdkfz8 printed its knock-out line and drove on.
(define "robz_mine_wreck"
	{if tagged "destroyed"
		else able "exploded"
		else tagged "nx_ok"
		else tagged "rz_nm"
		else
		{tags add "energy_overload"}
		{call "destroy_energy_overload"}
		{if not tagged "destroyed"
			{con "ROBZ-ALERT robz_mine_ko_family: a mine under a wheel called the knock-out but the vehicle is still alive, in robz_mine.inc robz_mine_wreck"}
		}
	}
)
(define "robz_mine_wheel_ko_a"
	{con "ROBZ-ALERT robz_mine_ko: a mine under a wheel knocked out an armoured car or half-track, in robz_mine.inc robz_mine_wheel_ko"}
	{if tagged "armored_car" {call "robz_pool_ko"} else {call "blast_body"}}	; 2026-12-22: a half-track of the car class (zgkw303f) has no robz_pool_ko
	("robz_mine_wreck")
)
(define "robz_mine_wheel_ko"
	{if tagged "rzm_wf"
		{tags remove "rzm_wf rzm_ht"}
		{if tagged "destroyed"
			else stuff "antipersonnel"
			else
			{if work "trackleft" 1 {tags add "rzm_ht"}
				else broken "trackleft" 1 {tags add "rzm_ht"}
				else destroyed "trackleft" 1 {tags add "rzm_ht"}
				else work "trackright" 1 {tags add "rzm_ht"}
				else broken "trackright" 1 {tags add "rzm_ht"}
				else destroyed "trackright" 1 {tags add "rzm_ht"}
			}
			{if tagged "rzm_ht"
				{if stuff "mine_light" {if rand 0.20 ("robz_mine_wheel_ko_a")}
					else rand 0.40 ("robz_mine_wheel_ko_a")
				}
				else tagged "armored_car"
				{if stuff "mine_light" {if rand 0.35 ("robz_mine_wheel_ko_a")}
					else rand 0.70 ("robz_mine_wheel_ko_a")
				}
				else	; 2026-12-22 (owner: "yes" to the mine repair): cars, trucks, motorcycles. Was: tagged "car" (never true), then an alert and no knock-out
				{con "ROBZ-ALERT robz_mine_ko: a mine under a wheel knocked out a car or truck, in robz_mine.inc robz_mine_wheel_ko"}
				{call "blast_body"}
				("robz_mine_wreck")
			}
			{tags remove "rzm_ht"}
		}
	}
)
; robz_mine_wheel_blast: ENTRY for {on blast} of the wheeled blocks of car.inc (replaces the energy rows call there).
(define "robz_mine_wheel_blast"
	("robz_mine_wheel_pick")
	{if tagged "rzm_wn"
		{tags remove "rzm_wn"}
		{call "tear_wheel"}
		("robz_mine_wheel_check")
		("robz_mine_wheel_ko")	; 2026-12-11 owner: "At mine under a wheel should definitely kill a truck and a high chance to kill armored cars." Was: none
		else
		("robz_tear_vehicle_wheel_blast")
	}
)
; robz_mine_wheel_blast_moto: ENTRY for moto.inc (no tear_wheel handler there: the shared torn wheel piece).
(define "robz_mine_wheel_blast_moto"
	("robz_mine_wheel_pick")
	{if tagged "rzm_wn"
		{tags remove "rzm_wn"}
		("robz_tear_wheel_piece")
		("robz_mine_wheel_check")
	}
)

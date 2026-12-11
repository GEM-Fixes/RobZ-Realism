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
;     nothing does nothing here (the armour held); the real floor from the side or rear hull plate (a blast has only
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
;   trucks and cars (robz_mine_car): belly knock-out 0.5 (soft skin), driver kill 0.15 on every strike.
;
; ---- tags (entity tags only, no flag name) --------------------------------------------------------------------------
;   rzm_b  burst mark, 0.3 s       rzm_x  the old body rule of general_scripts_defines stands aside (cleared there)
;   rzm_h, rzm_l, rzm_ap  mine class of this burst (cleared at the end)       rzm_ko  knock-out rolled (cleared)
;   rzm_kl, rzm_km, rzm_kh, rzm_kc  crew kill chance class of this strike (cleared at the end)
;   rzm_nt  light mine on a heavy or super heavy track: no tear (cleared after the track rule)
;
; ---- alerts ---------------------------------------------------------------------------------------------------------
; ALERT robz_mine_class_unknown: a mine blast without mine_heavy, mine_light or antipersonnel tag: taken as
;   mine_heavy. Also: a mine reached a vehicle with no class flag or tag: knock-out chance 0.10, crew class medium.
; ALERT robz_mine_volume_unknown: the first armour a mine broke is no track, wheel, engine or body part and has no
;   front or back: hull held, nothing else.
; ALERT robz_mine_ko: a belly strike knocked the vehicle out (report line for tests, not a fault).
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
		{if not tagged "destroyed" {call "mp_destroy"}}
		else
		("robz_mine_hold")
		{if work "transmission" 1 {components "transmission" break}{damage_report "transmission" "component/empty"}}
		{tags remove "sg_lr"}
		("robz_wp_add" p(body) steps(3) cap(9))
		("robz_mine_kill" s(driver))
		("robz_mine_kill" s(gunner2))
	}
)

; robz_mine_break: ENTRY for the tank block. First line of the mine branch in {on break_armor} and
;   {on break_armor_again} of general_scripts_defines.inc (name blast, stuff mine). Sets rzm_x on a body volume so
;   the old body rule there stands aside (it clears rzm_x).
(define "robz_mine_break"
	{if volume "body" {tags add "rzm_x"}}
	{if tagged "destroyed"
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

; robz_mine_car: ENTRY for cars and trucks ({"car"} on blast_hit, requested). Replaces blast_body for a mine:
;   wheel strike = the wheel tear of the wheeled blast rows + driver roll; engine volume first = engine destroyed;
;   any other first volume (body, cabin, bodyback, fuel, inventory) = knock-out 0.5 through blast_body, else driver
;   roll. Once per burst (rzm_b).
(define "robz_mine_car"
	{if tagged "destroyed"
		else tagged "rzm_b"
		else
		{tags add "rzm_b"}
		{delay 0.3 {tags remove "rzm_b"}}
		("robz_mine_class")
		{tags add "rzm_kc"}
		{if tagged "rzm_ap"
			else volume "wheel" ("robz_mine_kill" s(driver))
			else volume "engine"
			{if not destroyed "engine" 1
				{components "engine" destroy}
				{damage_report "engine" "component/engine_destroyed"}
				{if not destroyed "engine" 1
					{con "ROBZ-ALERT robz_mine_part_not_black: the engine a mine destroyed is not destroyed after the call, in robz_mine.inc robz_mine_car"}
				}
			}
			("robz_mine_kill" s(driver))
			else rand 0.5
			{con "ROBZ-ALERT robz_mine_ko: a mine under a car or truck knocked it out (roll 0.5), in robz_mine.inc robz_mine_car"}
			{call "blast_body"}
			else
			("robz_mine_kill" s(driver))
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
;   armoured car = tag armored_car without a track part; half-track = armored_car with a track part.
;   Crew by the existing rolls: robz_pool_ko (crew bails) for armour, blast_body of car.inc for cars and trucks,
;   plus the driver roll of robz_mine_car (F).
; ALERT robz_mine_ko: a wheel strike knocked the vehicle out (report line for tests, not a fault).
; ALERT robz_mine_ko_family: a wheel strike on a vehicle with neither tag car nor armored_car: no knock-out.
(define "robz_mine_wheel_ko_a"
	{con "ROBZ-ALERT robz_mine_ko: a mine under a wheel knocked out an armoured car or half-track, in robz_mine.inc robz_mine_wheel_ko"}
	{call "robz_pool_ko"}
)
(define "robz_mine_wheel_ko"
	{if tagged "rzm_wf"
		{tags remove "rzm_wf rzm_ht"}
		{if tagged "destroyed"
			else stuff "antipersonnel"
			else tagged "armored_car"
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
				else stuff "mine_light" {if rand 0.35 ("robz_mine_wheel_ko_a")}
				else rand 0.70 ("robz_mine_wheel_ko_a")
			}
			{tags remove "rzm_ht"}
			else tagged "car"
			{con "ROBZ-ALERT robz_mine_ko: a mine under a wheel knocked out a car or truck, in robz_mine.inc robz_mine_wheel_ko"}
			{call "blast_body"}
			else
			{con "ROBZ-ALERT robz_mine_ko_family: a mine wheel strike on a vehicle with no car or armored_car tag, no knock-out, in robz_mine.inc robz_mine_wheel_ko"}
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

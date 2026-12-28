{"car"
	{on spawn
		{link_sound "flame" "fire/big"}

		{if not rain
			{add_view	"dustrun_small"			"on_grass"			"FXtraceR1"}
			{add_view	"dustrun_small"			"on_grass"			"FXtraceL1"}
			{add_view	"dustrun_sand_small"	"on_sand"			"FXtraceR1"}
			{add_view	"dustrun_sand_small"	"on_sand"			"FXtraceL1"}
			{add_view	"dustrun_snow_small"	"on_snow"			"FXtraceR1"}
			{add_view	"dustrun_snow_small"	"on_snow"			"FXtraceL1"}
			{add_view	"dustrun_small"			"on_country_road"	"FXtraceR1"}
			{add_view	"dustrun_small"			"on_country_road"	"FXtraceL1"}
			{add_view	"dustrun_small"			"on_ground"			"FXtraceR1"}
			{add_view	"dustrun_small"			"on_ground"			"FXtraceL1"}
			else
			{add_view	"engine_steam"			"engine_steam"		"FXfire1"}
		}
		{add_view	"drops_water"			"on_water"			"FXtraceR1"}
		{add_view	"drops_water"			"on_water"			"FXtraceL1"}
		;		{add_view	"drops_water"			"on_mud"			"FXtraceR1"}
		;		{add_view	"drops_water"			"on_mud"			"FXtraceL1"}
		{add_view	"drops_water_moto"		"on_puddle"			"FXtraceR1"}
		{add_view	"drops_water_moto"		"on_puddle"			"FXtraceL1"}

		{add_view	"smoke_black"			"smoke1"			"FXfire1"}
		; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-17): smoke1 is
		;   the smoke of a broken cabin. Six units have no bone FXfire1 (horch, kubel, universal, bm8-48, botond, botond2): theirs
		;   comes from the engine. Was: no line
		{if not bone "FXfire1" {add_view "smoke_black" "smoke1" "engine"}}
		{add_view	"smoke_black"			"smoke2"			"engine"}
		{add_view	"steam"					"steam"				"FXsteam"}
		{add_view	"exhaust_dark_small"	"exhaust"			"FXsmoke1"}
		{add_view	"exhaust_dark_small"	"exhaust"			"FXsmoke2"}
	}

	{on "add_movement_sound"
		{link_sound "move"			"vehicle/wheels/car"}
		{link_sound "move_end"		"vehicle/wheels/car_end"}
		{link_sound "engine"		"vehicle/engine/car"}
		{link_sound "engine_end"	"vehicle/engine/car_end"}
		{link_sound "exhaust"		"vehicle/engine/car_up"}
	}
	{on pierce
		; 2026-11-30 owner: "59.1 b", "59.3 b": small arms (stuff tag bullet: pistol, SMG, rifle, MG, HMG) take
		; this branch first: an engine pass stops the engine 10 in 100 (repairable); an incendiary bullet (tag inc)
		; also starts a fire 10 in 100. Was: the lines after the else below for every round (30 in 100 engine
		; kill plus fire on any pass). Shells, 20 mm and the AT rifles (tags small zenite ptr, no bullet tag) keep
		; those lines unchanged. Design: notes/robz-small-arms-vs-armour.md sections 6.1 and 11.
		{if stuff "bullet"
			; ALERT robz_smallarms_shell_tag (notes/robz-script-alerts.md): one test
			{if stuff "shell" {con "ROBZ-ALERT robz_smallarms_shell_tag: a round with both bullet and shell tags took the small arms branch, car.inc car on pierce"}}
			; 2026-12-04 owner: "Fix the cars as well": the bullet row is split by calibre class (robz_sa_class.inc reads the ammo
			;   tags). Values [E] per pass through the engine volume: engine break / fire (call _burn, the trigger of the old row).
			;   sac_pis  pistol / SMG                         0.03 / 0.00
			;   sac_rb   rifle / MG ball (Kurz, .30 Carbine)  0.10 / 0.00
			;   sac_rap  rifle-calibre AP                     0.15 / 0.00
			;   sac_rinc rifle incendiary / API               0.10 / 0.10
			;   sac_hmg  HMG 12.7-15 mm                       0.30 / 0.05
			;   sac_hinc HMG 12.7-15 mm incendiary            0.30 / 0.20
			;   Crew, tyre and glass rows are elsewhere and unchanged. Was: engine break 0.10 for every bullet, fire 0.10
			;   for a bullet tagged inc: {if volume "engine" {if rand 0.1 break} {if stuff "inc" {if rand 0.1 _burn}}}
			("robz_sa_class")
			{if volume "engine"
				{if tagged "sac_pis"
					{if rand 0.03 {components "engine" break}}
				}
				{if tagged "sac_rb"
					{if rand 0.1 {components "engine" break}}
				}
				{if tagged "sac_rap"
					{if rand 0.15 {components "engine" break}}
				}
				{if tagged "sac_rinc"
					{if rand 0.1 {components "engine" break}}
					; ROBZ-FF BEGIN (wave 27 build I) 2026-12-10 owner: "greatly increase fire chance on engine hits via incendiary ammo",
					;   "engine penetrations that is. Go by realistic numbers": engine fire per penetrating engine hit petrol 0.20,
					;   diesel 0.08 (robz_fuelfire.inc tuning block 1). Was: {if rand 0.1 {call "_burn"}} for every vehicle.
					("robz_ff_engine_rinc")
					; ROBZ-FF END
				}
				{if tagged "sac_hmg"
					{if rand 0.3 {components "engine" break}}
					{if rand 0.05 {call "_burn"}}
				}
				{if tagged "sac_hinc"
					{if rand 0.3 {components "engine" break}}
					; ROBZ-FF BEGIN (wave 27 build I) 2026-12-10 owner: "greatly increase fire chance on engine hits via incendiary ammo",
					;   "engine penetrations that is. Go by realistic numbers": engine fire per penetrating engine hit petrol 0.40,
					;   diesel 0.16 (robz_fuelfire.inc tuning block 1). Was: {if rand 0.2 {call "_burn"}} for every vehicle.
					("robz_ff_engine_hinc")
					; ROBZ-FF END
				}
				; 2026-12-10 owner: "Blitz should definetly take engine damage from direct close range mg fire that can pen"
				;   (plan point 6): every bullet that pierces the engine volume adds to the engine hit count by class
				;   (robz_car_ec_engine, robz_redblack.inc): red at 3, black at 6, no fire from the count. The break rolls
				;   above stay (early luck). Was: the rows above only, the engine never turned black from bullets.
				("robz_car_ec_engine")
			}
			; ALERT robz_sa_car_row_missed: no calibre class tag on a bullet pierce, so no row above ran
			{if not tagged "sac_pis" {if not tagged "sac_rb" {if not tagged "sac_rap" {if not tagged "sac_rinc" {if not tagged "sac_hmg" {if not tagged "sac_hinc"
				{con "ROBZ-ALERT robz_sa_car_row_missed: a bullet pierce got no calibre class tag, no bullet row ran, in car.inc car pierce"}
			}}}}}}
			("robz_sa_class_clear")
			else stuff "ptr"
			; 2026-12-04 owner: "Fix the cars as well": AT rifle row [E] (tag ptr, no bullet tag): engine break 0.50 and fire 0.10 per pass through
			;   the engine volume; body break 0.50 as the zenite row below. Was: the rows below (zenite: engine break every
			;   pass, fire 0.40, after a 0.30 roll of break plus fire for any round).
			{if volume "engine"
				{if rand 0.5 {components "engine" break}}
				{if rand 0.1 {call "_burn"}}
				; 2026-12-10 owner: "Blitz should definetly take engine damage from direct close range mg fire that can pen"
				;   (plan point 6): an AT rifle round adds 4 to the engine hit count (robz_car_ec_engine). Was: the two rows above only.
				("robz_car_ec_engine")
			}
			{if rand 0.5 {components "body" break}}
			else
		{if volume "engine"
			{if rand 0.3
				{components "engine" break}
				{call "_burn"}
				else stuff "zenite"
				{components "engine" break}
				{if rand 0.4
					{call "_burn"}
				}
				else stuff "shell"
				{components "engine" break}
				{if rand 0.6
					{call "_burn"}
				}
			}
			; 2026-12-10 owner: "Blitz should definetly take engine damage from direct close range mg fire that can pen"
			;   (plan point 6): a shell through the engine volume destroys the engine (black, robz_car_ec_kill); a 20 mm round
			;   (zenite, no ptr tag) adds 4 to the engine hit count. Fire rows above unchanged. Was: break only, never black.
			{if stuff "shell"
				("robz_car_ec_kill")
				else stuff "zenite"
				("robz_car_ec_engine")
			}
		}
		{if stuff "zenite"
			{if rand 0.5
				{components "body" break}
			}
			else stuff "shell"
			{components "body" break}
		}
		} ; end of the small arms if (2026-11-30, owner "59.1 b")
	}

	{on break_armor
		{if name "pierce"
			{if volume "fuel"
				; ROBZ-FF BEGIN (wave 27 build I) 2026-12-10 owner: "fuel tanks should probably have their own fire control since most of
				;   them are outside and had controls for this.": a round without the bullet tag (AT rifle, 20 mm, shells) that
				;   pierces the fuel tank rolls its own fuel fire (robz_fuelfire.inc tuning block 2). Was: no fire (2026-12-04 rule).
				{if not stuff "bullet" ("robz_ff_fuel_other")}
				; ROBZ-FF END
				; 2026-11-30 owner: "59.1 b": a worn-through fuel tank: incendiary bullets and every
				; round without the bullet tag keep the old roll (pierce_fuel: 50 in 100 fire); ball and AP bullets
				; reach pierce_fuel in one roll of five (10 in 100 fire in all), as the pilot.
				; Was: call pierce_fuel for every round. If break_armor gives no stuff, the old roll stays.
				{if stuff "bullet"
					; ALERT robz_smallarms_shell_tag: one test
					{if stuff "shell" {con "ROBZ-ALERT robz_smallarms_shell_tag: a round with both bullet and shell tags took the small arms branch, car.inc car on break_armor fuel"}}
					; 2026-12-04 owner: "Fix the cars as well": fuel tank fire by calibre class [E]. pierce_fuel burns 50 in 100, so each roll here is
					;   twice the fire chance: sac_rb 0.2 (fire 0.10, the ball chance on the fuel tank volume, kept), sac_rinc 0.2
					;   (0.10), sac_hmg 0.1 (0.05), sac_hinc 0.4 (0.20), sac_pis and sac_rap none; AT rifle (ptr) 0.2 (0.10).
					;   Was: inc always pierce_fuel (fire 0.50), every other bullet rand 0.2 (0.10), ptr always (0.50).
					; 2026-12-04 owner: "Fuel tanks should themselves not cause a fire for now. Engine fires are fine"; Set 153 answer 2 "Shells too"
					;   (job nofuelfire): no hit on the fuel tank volume starts a fire. Every pierce_fuel call of this handler is commented out:
					;   the bullet class rows here, the AT rifle row and the row for every other round (shells, 20 mm, no stuff) below.
					;   pierce_fuel had no other effect (rand 0.5: fuel volume off, tank_die_particle, burn), so no leak or fuel loss is lost.
					;   Engine fires stay ({"car"} on pierce, engine volume). The class call and its alert stay so the rows can come back.
					;   Was (fire per worn-through hit): sac_rb rand 0.2 (0.10), sac_rinc 0.2 (0.10), sac_hmg 0.1 (0.05), sac_hinc 0.4 (0.20),
					;   sac_pis and sac_rap none, ptr 0.2 (0.10), every other round always (0.50):
					("robz_sa_class")
					; ROBZ-FF BEGIN (wave 27 build I) 2026-12-10 owner: "fuel tanks should probably have their own fire control since most of
					;   them are outside and had controls for this." This replaces the rule of 2026-12-04 ("Fuel tanks should themselves
					;   not cause a fire for now"): a bullet that pierces the fuel tank rolls its own fuel fire by class and fuel type,
					;   0.30 of those fires are contained (robz_fuelfire.inc tuning block 2). Was: no fire (rows below commented out).
					("robz_ff_fuel_bullet")
					; ROBZ-FF END
					;{if tagged "sac_rb" {if rand 0.2 {call "pierce_fuel"}}}
					;{if tagged "sac_rinc" {if rand 0.2 {call "pierce_fuel"}}}
					;{if tagged "sac_hmg" {if rand 0.1 {call "pierce_fuel"}}}
					;{if tagged "sac_hinc" {if rand 0.4 {call "pierce_fuel"}}}
					; ALERT robz_sa_car_row_missed: no calibre class tag on a bullet pierce, so no row above ran
					{if not tagged "sac_pis" {if not tagged "sac_rb" {if not tagged "sac_rap" {if not tagged "sac_rinc" {if not tagged "sac_hmg" {if not tagged "sac_hinc"
						{con "ROBZ-ALERT robz_sa_car_row_missed: a bullet pierce got no calibre class tag, no bullet row ran, in car.inc car break_armor fuel"}
					}}}}}}
					("robz_sa_class_clear")
					; 2026-12-04 owner: "Fuel tanks should themselves not cause a fire for now. Engine fires are fine"; Set 153 answer 2 "Shells too" (job nofuelfire): no fire from the AT rifle or
					;   any other round on the fuel tank volume. Was:
					;else stuff "ptr"
					;{if rand 0.2 {call "pierce_fuel"}}
					;else
					;{call "pierce_fuel"}
				}
			}
			else name "blast"
			{if stuff "mine"	; 2026-12-10 owner (AT mines): robz_mine_car owns a mine. Was: blast_body by volume
			else volume "body"
				{if min_energy 3
					{call "blast_body"}
				}
				else volume "inventory"
				{if min_energy 3
					{call "blast_body"}
				}
				else volume "engine"
				{if min_energy 3
					{call "blast_body"}
					else min_energy 2
					{if rand 0.5
						{call "blast_body"}
					}
				}
				else volume "cabin"
				{if min_energy 3
					{call "blast_body"}
				}
				else volume "bodyback"
				{if min_energy 3
					{call "blast_body"}
				}
			}
		}
	}
	{on blast_hit
		; 2026-12-10 owner: "AT mines should still destroy tanks or at least cripple tanks based on actual historic 1st hand tests":
		;   a mine goes to robz_mine.inc robz_mine_car (wheel = driver roll, engine = engine black, else knock-out 0.5). Was: blast_body over 2
		{if stuff "mine" ("robz_mine_car")
			else tagged "nw_g" else min_energy 2	; 2026-12-26: a shell from 75 mm up: robz_nearwear.inc rolls. Was: over 0.5 the body always broke, but not nearer
			{call "blast_body"}
			else min_energy 0.5
			{components "body" break}
		}
	}
	; 2026-12-10 owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging tracks and gun from
	;   longer ranges" (worker G hook, placed by worker H): the fragment part roll of robz_frag.inc. Was: no blast handler in block car.
	{on blast
		("robz_frag_part")
		("robz_mine_car_rockets")	; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines, review): rocket trucks roll for their rockets (robz_mine.inc). Was: none
	}
	{on break_armor_again
		; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a part already damaged whose armour is worn again (pierce or blast) can be destroyed: robz_rb_again (robz_redblack.inc).
		;   Was: blast on body volumes only.
		("robz_rb_again")
		{if name "blast"
			{if stuff "mine"	; 2026-12-10 owner (AT mines): robz_mine_car owns a mine. Was: blast_body by volume
			else volume "body"
				{if min_energy 2
					{call "blast_body"}
				}
				else volume "inventory"
				{if min_energy 2
					{call "blast_body"}
				}
				else volume "engine"
				{if min_energy 2
					{call "blast_body"}
				}
				else volume "cabin"
				{if min_energy 2
					{call "blast_body"}
				}
				else volume "bodyback"
				{if min_energy 2
					{call "blast_body"}
				}
			}
		}
	}
	{on "burst_mode"
		{if tagged "full_auto_mode"
			{tags remove "full_auto_mode"}
			{tags add "coax_burst_mode"}
			{damage_report "mgun" "Unit changed to burst mode"}
			else
			{tags add "full_auto_mode"}
			{tags remove "coax_burst_mode"}
			{damage_report "mgun" "Unit changed to full auto mode"}
		}
	}
	{on bullet_hit
		{if stuff "rocketlauncher"
			{if volume "cabin"
				{if rand 0.2
					{call "blast_body"}
					else
					{components "body" break}
				}
				else volume "body"
				{if rand 0.2
					{call "blast_body"}
					else
					{components "body" break}
				}
				else volume "engine"
				{if rand 0.5
					{call "burn"}
					else rand 0.2
					{call "blast_body"}
				}
			}
		}
		{if volume "glass"
			{call "break_glass"}
			else volume "cabin"
			{call "break_glass"}
		}
	}
	{on "blast_body"
		{if min_energy 40
			{impulse up 1.5 0.5 dir 1.5 0.5}
			else min_energy 25
			{impulse up 0.8 0.3 dir 0.8 0.3}
		}
		; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A2):
		;   through the explosion gate first (vehicle.inc robz_nx_check), as tank.inc armored_car blast_hit. A car that
		;   may not explode (no nx_ok) is wrecked quietly by the energy overload (destroy_energy_overload), as a
		;   blast kill of a car without a load; a car already dead stays as it is. Covers every blast_body caller (the
		;   blast_hit row over energy 2 and the blast rows of break_armor). Was: {call "explosion"} for every car, which
		;   burnt out a car without a load.
		; ALERT robz_car_blast_ko_failed: the quiet wreck ran but the car is not tagged destroyed. Should never run.
		; 2026-12-10 owner: "Near misses of super large (203+) should cause extensive damage to vehicles of all types, but not cause them to explode or get wrecked immeidatly. Be realistic" (worker H):
		;   a near miss (tag rz_nm, robz_nearmiss.inc) never blows up or wrecks a car here; its damage and wear come at
		;   the window end (robz_nearmiss_cap.inc robz_nm_apply). Was: the explosion gate and the quiet wreck for every blast.
		{if tagged "rz_nm"
			else tagged "nw_g" else	; 2026-12-26: as in blast_hit
		("robz_nx_check")
		{if tagged "nx_ok"
			{call "explosion"}
			else able "exploded"
			else tagged "destroyed"
			else
			{tags add "energy_overload"}
			{call "destroy_energy_overload"}
			{if not tagged "destroyed"
				{con "ROBZ-ALERT robz_car_blast_ko_failed: the quiet blast wreck ran but the car is not tagged destroyed, in car.inc blast_body"}
			}
		}
		}	; end of the near-miss test (worker H)
	}
	{on "pierce_fuel"
		; 2026-12-04 owner: "Fuel tanks should themselves not cause a fire for now. Engine fires are fine"; Set 153 answer 2 "Shells too" (job nofuelfire): no row calls
		;   this handler now; it is kept unchanged so the fuel tank rows can come back.
		; ALERT robz_pierce_fuel_called: something still called pierce_fuel; the fire roll below still runs
		{con "ROBZ-ALERT robz_pierce_fuel_called: pierce_fuel ran though no fuel tank row calls it now, fire roll 0.5 still runs, in car.inc car pierce_fuel"}
		{if rand 0.5
			{volumes "fuel" disable bullet contact blast}
			{spawn "tank_die_particle"}
			{call "burn"}
		}
	}
	{on "break_glass"
		{volumes "glass" disable bullet contact}
		{spawn "glass_hit2" "glass" x}
		{delay 0.1
			;	 		{con "cut glass"}
			{bone cut "glass"}
		}
	}
	{on contact
		; 2026-12-04 owner: "Make the vehicle crash more realistic and universal": the shared crash rule
		;   (robz_crash.inc, robz_crash_car: open car below 1500 kg, closed car, truck from 2500 kg; 2026-12-17: a def
		;   tag robz_crash_as_truck, _closed or _open goes first) decides.
		;   Was: a tank, armoured cars too as they carry the tank tag, or a train moving toward the car faster than
		;   5 km/h crushed it (call crush); nothing else hurt a car in a crash.
		("robz_crash_car")
		; unchanged: a big part (debris) touching at 3 to 5 km/h breaks the touched part, as before
		{if not impregnable
			{if not effector_velocity 5
				{if effector_velocity 3
					{if effector "big part"
						{component break}
					}
				}
			}
		}
	}
	{on break
		{if component "cabin"
			{spawn "car_die_particle"}
			{volumes "cabin" disable bullet}
			{volumes "glass" disable bullet contact}
			{crew_enable group "crew" 0}
			; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-17): a car
			;   has smoke1 and smoke2 only. Was: {view start "smoke3"} {delay 10 {view stop "smoke3"}}, which showed nothing
			{view start "smoke1"}
			{delay 10 {view stop "smoke1"}}
			else component "body"
			{spawn "car_die_particle"}
			{reset_manual_control}
			{able select 0}
			{call "notify_break"}
			{delay 2 1
				{crew_emit}
				{delay 2{crew_emit}}
				{delay 4{crew_emit}}
				{delay 6{crew_emit}}
			}
			else component "engine"
			{spawn "car_die_particle"}
			{view start "smoke2"}
			{delay 40 {view stop "smoke2"}}
			{view start "steam"}
			{delay 2  {view stop "steam"}}
		}
	}
	{on repair
		{if component "cabin"
			{crew_enable group "crew" 1}
			; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-17): each repair
			;   ends the smoke of its own part: cabin smoke1, engine smoke2 (below). Was: {view stop "smoke2"} here, none at the engine
			{view stop "smoke1"}
			else component "body"
			{able select 1}
			; 2026-12-10 owner: "Blitz should definetly take engine damage from direct close range mg fire that can pen"
			;   (plan point 6): a repaired engine starts its hit count again (robz_car_ec_clear). Was: no engine row here.
			else component "engine"
			{view stop "smoke2"}	; 2026-12-22 (B-17), see the cabin row above. Was: no line, up to 40 s of smoke from a repaired engine
			("robz_car_ec_clear")
		}
	}

	{on "burn"
		{if not burned
			{call "_burn"}
		}
	}
	{on "_burn"
		{able select 0}
		{able repaired 0}
	}
	{on "check_burn_emit"
		{call "burn_emit"}
	}
	; ROBZ-FF BEGIN (wave 27 build I) 2026-12-10 owner: "are all the incendiary ammo ... have the right heating effects?":
	;   an outside fire (flame, molotov, WP, the fire effect of incendiary rounds) that reaches the engine calls fuel_fire
	;   (vehicle.inc burn_volume, rand 0.3, not on a wreck), but only the tank blocks had that handler, so on a car it did
	;   nothing. Now it burns the car out: petrol always, diesel 0.4 (as safety_fire.inc) [I] [T].
	;   Was: no fuel_fire handler in the car block (silent no-op). To undo, comment out this handler.
	{on "fuel_fire"
		("robz_ff_fuel_mark")
		{if tagged "ffx_dsl" {if rand 0.4 {call "burn"}} else {call "burn"}}
		{tags remove "ffx_dsl"}
	}
	; ROBZ-FF END
	{on "_explosion"
		{add_view "smoke_dead_norm" "deathfx" "fxfire1"}
		{if not "crush"
			{spawn "tank_die" "Basis"}
			{spawn "tank_die_particle"}
			{impulse up 2.5 1.5 dir 2 1}
		}
	}
	{on "spawn_shellhole"
		;		{spawn "crater_big" "Basis" no_normal terrain_texmod}
		{spawn "shellhole_dead_car2" "Basis"}
	}
	{on "tear"
		{spawn	"spheredust_small"}
		{component destroy}
		{if volume "bodyback"
			{volume disable visible bullet contact}
		}
		{tear "piece_medium_steel" bone from_volume
			{impulse up 2 1 dir 2 1}
			;			{burn first_volume fx "smoke_black" time 10 5}
			{add_view "smoke_black" "smoke" "basis"}
			{view start "smoke"}
			{delay_effect 10 5 "pause"}
		}
	}
	{on "slice_load"
		{if name "car_part"
			{with_effector
				{add_view "smoke_black" "smoke" "basis"}
			}
		}
	}
	{on "cut_parts"
		{if not tagged "energy_overload"
			{add_view "smoke_dead_norm" "deathfx" "fxfire1"}
			{view start "deathfx"}
		}
		; cut_part_v2: {tear "piece_medium_steel" {impulse} {delay_effect}}
		;   %0 - {tear}, [?]
		;   e.g. ("cut_part_v2" args "part1")
		(define "cut_part_v2"
			{tear "piece_medium_steel" bone %0
				{impulse up 4 1 dir 5 2 cx 5 2 cy 5 2 rnd_dir 6 no_position}
				;				{burn first_volume fx "smoke_dead_wheel" time 20 5}
				;				{add_view "smoke_dead_wheel" "smoke" "basis"}
				;				{view start "smoke"}
				{delay_effect 20 5 "stop"}
			}
		)
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": a crush or collision death throws no parts (the crush guard cannon.inc has).
		;   Was (the rows below ran on every death, crush included):
;		("cut_part_v2" args "part1")
;		("cut_part_v2" args "part2")
;		("cut_part_v2" args "part3")
;		("cut_part_v2" args "part4")
;		("cut_part_v2" args "part5")
;		("cut_part_v2" args "part6")
		; ALERT robz_tear_car_death_ungated: part rows ran on a death that is neither a detonation (nx_ok) nor an
		;   energy overload kill nor a crush (an unknown death path reaches cut_parts).
		{if not "crush"
			{if not tagged "nx_ok"
				{if not tagged "energy_overload"
					{con "ROBZ-ALERT robz_tear_car_death_ungated: car part rows ran on a death with no nx_ok, no energy_overload and no crush, in car.inc car cut_parts"}
				}
			}
			("cut_part_v2" args "part1")
			("cut_part_v2" args "part2")
			("cut_part_v2" args "part3")
			("cut_part_v2" args "part4")
			("cut_part_v2" args "part5")
			("cut_part_v2" args "part6")
		}
		;cut teared bones after SetSkeleton
		; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"): both branches removed, no script, def
		;   or mission in RobZ over vanilla sets the flags cabine_teared or engine_teared (tested here only). No alert: an alert would keep both
		;   flag names in the engine flag table. Was:
		;{if "cabine_teared"
		;			{bone cut "cabin"}
		;		}
		;		{if "engine_teared"
		;			{bone cut "engine"}
		;		}
		{delay 14 5 {view stop "deathfx"}}
	}
	{on "crush"
		{component destroy}
		{if volume "body"
			{set "crush" 1}
			{call "explosion"}
		}
	}
}

{"wheeled vehicle"
	{on move on
		; 2026-12-03 (owner 122.2 "maybe a script that stops vehicles from moving if an appreciable number of tires are damaged"): a destroyed wheel (torn off, or a flat
		;   tyre shredded by driving on it) no longer sets wheel_teared here; check_work_mover counts flat and destroyed
		;   tyres together; tear_wheel still sets wheel_teared. Was: {set "wheel_teared" 1} at 1 destroyed wheel(s)
		{if destroyed "wheel" 1
			{impulse up 0.1}
			{call "check_work_mover"}
		}
	}
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": wheel blast rows from robz_tear.inc (the same for 4, 6, 8 wheels):
	;   blast E over 3 or mine E over 2.5 tears, E 1.5-3 (mine 1.5-2.5) lets the tyre down. Was (a mine under E 2.5 did
	;   nothing, a blast flat was a component break with no wheel-part check):
;	{on blast
;		{if volume "wheel"
;			{if stuff "mine"
;				{if min_energy 2.5
;					{call "tear_wheel"}
;				}
;				else min_energy 3
;				{call "tear_wheel"}
;				else min_energy 1.5
;				{component break}
;			}
;		}
;	}
	; ALERT robz_tear_wheel_no_part (robz_tear_flat)
	{on blast
		; 2026-12-10 owner: "at mine should destroy and tear the wheel if it has one" (worker H): the wheel an AT mine reaches first is torn
		;   off and black, always (robz_mine.inc robz_mine_wheel_blast); other wheels and blasts keep the energy rows. Was: the energy rows alone.
		("robz_mine_wheel_blast")
	}
	{on pierce
		{if volume "wheel"
			{if stuff "shell"
				; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": a shell through a tyre lets it down (flat, robz_tear_flat), it does
				;   not throw the wheel; only a blast tears a wheel off. Was (any shell over 20 mm tore the wheel):
;				{if not stuff "zenite"
;					{call "tear_wheel"}
				{if not stuff "zenite"
					("robz_tear_flat")
					else
					; 2026-12-03 (owner 122.2 "keep a script to cause shot tires by classes to go damaged and then from damaged after a period of time"):
					;   a 20 mm (zenite) round through a tyre holes it like a bullet (robz_tyre_hole, end of file); was nothing here
					{call "robz_tyre_hole"}
				}
				else
				; 2026-12-03 (owner 122.2 "keep a script to cause shot tires by classes to go damaged and then from damaged after a period of time"):
				;   a bullet or fragment through a tyre starts a deflation by tyre class (robz_tyre_hole, end of file); was
				;   nothing here (only the armour wear of the wheel area broke the wheel)
				{call "robz_tyre_hole"}
			}
		}
	}
	{on break_armor
		;		{con "break_armor"}
		{if component "wheel"
			{if name "pierce"
				{component break}
			}
		}
	}
	{on "dont_move"
		{set "wheel_teared" 1}
		{call "check_work_mover"}
		{crew_enable place "driver" 0}
	}
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": the one tear_wheel for 4, 6 and 8 wheels (robz_tear.inc robz_tear_vehicle_wheel):
	;   4 wheels: one torn wheel stops the vehicle (unchanged); a half-track front wheel only slows it (steering lost). Was:
;	{on "tear_wheel"
;		{set "wheel_teared" 1}
;		{spawn	"spheredust_small"}
;		{component destroy}
;		;		{con "effect tear wheel"}
;		{tear "piece_medium_steel" bone from_volume id "wheel"
;			{volumes disable bullet contact blast}	;prevent destroing at spawn moment
;			{impulse up 6 4 dir 7 3}
;		;{burn first_volume fx "smoke_dead_wheel" time 10 5}
;		;{add_view "smoke_dead_wheel" "smoke" "basis"}
;		;{fire radius 0.5 time 12 follow}
;		;{view start "smoke"}
;		;{delay_effect 10 5 "pause"}
;		}
;		{impulse up 0.3}
;	}
	; ALERT robz_tear_wheel_class_low (robz_tear_vehicle_wheel)
	{on "tear_wheel"
		("robz_tear_vehicle_wheel" args 1 5)
	}
	{on break
		{if component "wheel"
			; 2026-12-03 (owner 122.2 "keep a script to cause shot tires by classes to go damaged and then from damaged after a period of time"):
			;   a flat tyre on a moving vehicle is shredded after a while (robz_tyre_flat, end of file); was no call
			{call "robz_tyre_flat"}
			{if not linked
				{if not velocity 0.5
					{impulse up 0.05}
				}
			}
		}
	}
	; 2026-12-03 (owner 122.2): a field-repaired wheel drops its hole, leak and run tags (robz_tyre_fixed); new handler, was none
	{on repair
		{if component "wheel"
			{call "robz_tyre_fixed"}
		}
	}
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": a death by explosion (nx_ok, no crush) throws each wheel at 0.25
	;   (robz_tear.inc robz_tear_death_wheels, the old dead rand_tear_wheel made live); burn-out, crush and collision
	;   throw none. Was: none (rand_tear_wheel defined, never called).
	; ALERT robz_tear_death_no_wheel (robz_tear_death_wheels)
	{on "cut_parts"
		("robz_tear_death_wheels")
	}
	{on "check_work_mover" overload
		; 2026-12-03 (owner 122.2 "maybe a script that stops vehicles from moving if an appreciable number of tires are damaged"):
		;   flat tyres (wheel part broken) and destroyed wheels count together [E]: 4 wheels: 1 flat = slow, 2 = stops.
		;   Half-track (a track part works): the front tyres steer only, any flat or destroyed tyre = slow.
		;   movement_limit caps forward AND reverse at the class slow speed (engine: the gear ratio is ignored under a
		;   limit), so with a flat the vehicle also reverses at the slow speed, which can be faster than its normal
		;   reverse (RearGears); no data-side way found to cap reverse alone. Was: 1 broken = normal, 2 broken = slow,
		;   no working wheel = slow, destroyed wheels stopped it through wheel_teared (move on).
		{if "wheel_teared"
			{chassis_work 0}
			else
			{if not work "mover"
				{chassis_work 0}
				else not work "track"
				{chassis_work 0}
				else work "track" 1
				{chassis_work 1}
				{if broken "wheel" 1
					{movement_limit slow}
					else destroyed "wheel" 1
					{movement_limit slow}
					else
					{movement_limit fast}
				}
				else destroyed "wheel" 2
				{chassis_work 0}
				else destroyed "wheel" 1
				{if broken "wheel" 1
					{chassis_work 0}
					else
					{chassis_work 1}
					{movement_limit slow}
				}
				else
				{if broken "wheel" 2
					{chassis_work 0}
					else broken "wheel" 1
					{chassis_work 1}
					{movement_limit slow}
					else
					{chassis_work 1}
					{movement_limit fast}
				}
			}
		}
		{if tagged "robz_stall" {chassis_work 0}}	; 2026-12-22: a stalled engine (robz_crash.inc robz_engine_stall) stays off for its full time. Was: none
		; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-5): a part or
		;   wheel that breaks or is repaired during a stun does not end the driving halt (stopped = crew stun, stopped1 = near burst). Was: none
		{if tagged "stopped" {chassis_work 0}}
		{if tagged "stopped1" {chassis_work 0}}
		; 2026-12-22 owner: "The engine off bug": no driving while the engine is switched off (tag robz_engine_off, vehicle.inc enginetoggle)
		;   or dead; torn wheels call this event directly, past the engine test of update_moveable. Was: none
		{if tagged "robz_engine_off" {chassis_work 0}}
		{if not work "engine" {chassis_work 0}}
	}
	{on "_explosion"
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": the dead rand_tear_wheel is replaced by robz_tear_death_wheels (cut_parts
		;   above). Was (never called; it used the volume name as the bone name):
;		; rand_tear_wheel: {if {components} {tear}}
;		;   %0 - {components}, [?], {tear}, [?]
;		;   e.g. none (not called)
;		(define "rand_tear_wheel"
;			{if rand 0.5
;				;				{con "rnd tear wheel"}
;				{components %0 destroy}
;				{tear "piece_medium_steel" bone %0 id "wheel"
;					{volumes disable bullet contact blast}	;prevent destroing at spawn moment
;					{impulse up 7 4 dir 7 4}
;					;					{burn first_volume fx "smoke_dead_wheel" time 10 5}
;					{add_view "smoke_dead_wheel" "smoke" "basis"}
;					{view start "smoke"}
;					{delay_effect 10 5 "pause"}
;				}
;			}
;		)
;	;		("rand_tear_wheel" args "wheelleft1")
;	;		("rand_tear_wheel" args "wheelleft2")
;	;		("rand_tear_wheel" args "wheelright1")
;	;		("rand_tear_wheel" args "wheelright2")
	}
}
{"wheeled_6 vehicle"
	{on move on
		; 2026-12-03 (owner 122.2 "maybe a script that stops vehicles from moving if an appreciable number of tires are damaged"): a destroyed wheel (torn off, or a flat
		;   tyre shredded by driving on it) no longer sets wheel_teared here; check_work_mover counts flat and destroyed
		;   tyres together; tear_wheel still sets wheel_teared. Was: {set "wheel_teared" 1} at 2 destroyed wheel(s)
		{if destroyed "wheel" 2
			{impulse up 0.1}
			{call "check_work_mover"}
		}
	}
	{on "stop_on"
		{if destroyed "wheel" 1
			{impulse up 0.1}
		}
	}
	;{on destroy
	;	{if component "wheel"
	;		{call "tear_wheel"}
	;	}
	;}
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": wheel blast rows from robz_tear.inc (the same for 4, 6, 8 wheels):
	;   blast E over 3 or mine E over 2.5 tears, E 1.5-3 (mine 1.5-2.5) lets the tyre down. Was (a mine under E 2.5 did
	;   nothing, a blast flat was a component break with no wheel-part check):
;	{on blast
;		{if volume "wheel"
;			{if stuff "mine"
;				{if min_energy 2.5
;					{call "tear_wheel"}
;				}
;				else min_energy 3
;				{call "tear_wheel"}
;				else min_energy 1.5
;				{component break}
;			}
;		}
;	}
	; ALERT robz_tear_wheel_no_part (robz_tear_flat)
	{on blast
		; 2026-12-10 owner: "at mine should destroy and tear the wheel if it has one" (worker H): the wheel an AT mine reaches first is torn
		;   off and black, always (robz_mine.inc robz_mine_wheel_blast); other wheels and blasts keep the energy rows. Was: the energy rows alone.
		("robz_mine_wheel_blast")
	}
	{on pierce
		{if volume "wheel"
			{if stuff "shell"
				; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": a shell through a tyre lets it down (flat, robz_tear_flat), it does
				;   not throw the wheel; only a blast tears a wheel off. Was (any shell over 20 mm tore the wheel):
;				{if not stuff "zenite"
;					{call "tear_wheel"}
				{if not stuff "zenite"
					("robz_tear_flat")
					else
					; 2026-12-03 (owner 122.2 "keep a script to cause shot tires by classes to go damaged and then from damaged after a period of time"):
					;   a 20 mm (zenite) round through a tyre holes it like a bullet (robz_tyre_hole, end of file); was nothing here
					{call "robz_tyre_hole"}
				}
				else
				; 2026-12-03 (owner 122.2 "keep a script to cause shot tires by classes to go damaged and then from damaged after a period of time"):
				;   a bullet or fragment through a tyre starts a deflation by tyre class (robz_tyre_hole, end of file); was
				;   nothing here (only the armour wear of the wheel area broke the wheel)
				{call "robz_tyre_hole"}
			}
		}
	}
	{on break_armor
		;		{con "break_armor"}
		{if component "wheel"
			{if name "pierce"
				{component break}
			}
		}
	}
	{on "dont_move"
		{set "wheel_teared" 1}
		{call "check_work_mover"}
		{crew_enable place "driver" 0}
	}
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": the one tear_wheel for 4, 6 and 8 wheels (robz_tear.inc robz_tear_vehicle_wheel):
	;   6 wheels: the 1st torn wheel slows it, the 2nd stops it (unchanged); a half-track front wheel only slows it (steering lost). Was:
;	{on "tear_wheel"
;		{if destroyed "wheel" 1
;			{set "wheel_teared" 1}
;			{spawn	"spheredust_small"}
;			{component destroy}
;			{tear "piece_medium_steel" bone from_volume id "wheel"
;				{volumes disable bullet contact blast}	;prevent destroing at spawn moment
;				{impulse up 6 4 dir 7 3}
;			}
;			{impulse up 0.3}
;			{delay 1 {impulse up 0.1}}
;			else
;			{spawn	"spheredust_small"}
;			{component destroy}
;			{tear "piece_medium_steel" bone from_volume id "wheel"
;				{volumes disable bullet contact blast}	;prevent destroing at spawn moment
;				{impulse up 6 4 dir 7 3}
;			}
;			{impulse up 0.3}
;		}
;	}
	; ALERT robz_tear_wheel_class_low (robz_tear_vehicle_wheel)
	{on "tear_wheel"
		("robz_tear_vehicle_wheel" args 2 7)
	}
	{on break
		{if component "wheel"
			; 2026-12-03 (owner 122.2 "keep a script to cause shot tires by classes to go damaged and then from damaged after a period of time"):
			;   a flat tyre on a moving vehicle is shredded after a while (robz_tyre_flat, end of file); was no call
			{call "robz_tyre_flat"}
			{if not linked
				{if not velocity 0.5
					{impulse up 0.05}
				}
			}
		}
	}
	; 2026-12-03 (owner 122.2): a field-repaired wheel drops its hole, leak and run tags (robz_tyre_fixed); new handler, was none
	{on repair
		{if component "wheel"
			{call "robz_tyre_fixed"}
		}
	}
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": a death by explosion (nx_ok, no crush) throws each wheel at 0.25
	;   (robz_tear.inc robz_tear_death_wheels, the old dead rand_tear_wheel made live); burn-out, crush and collision
	;   throw none. Was: none (rand_tear_wheel defined, never called).
	; ALERT robz_tear_death_no_wheel (robz_tear_death_wheels)
	{on "cut_parts"
		("robz_tear_death_wheels")
	}
	{on "check_work_mover" overload
		; 2026-12-03 (owner 122.2 "maybe a script that stops vehicles from moving if an appreciable number of tires are damaged"):
		;   flat tyres (wheel part broken) and destroyed wheels count together [E]: 6 wheels: 2 flat = slow, 3 = stops.
		;   Half-track (a track part works): the front tyres steer only, any flat or destroyed tyre = slow.
		;   movement_limit caps forward AND reverse at the class slow speed (engine: the gear ratio is ignored under a
		;   limit), so with a flat the vehicle also reverses at the slow speed, which can be faster than its normal
		;   reverse (RearGears); no data-side way found to cap reverse alone. Was: 1 broken = normal, 2 broken = slow,
		;   no working wheel = slow, destroyed wheels stopped it through wheel_teared (move on).
		{if "wheel_teared"
			{chassis_work 0}
			else
			{if not work "mover"
				{chassis_work 0}
				else not work "track"
				{chassis_work 0}
				else work "track" 1
				{chassis_work 1}
				{if broken "wheel" 1
					{movement_limit slow}
					else destroyed "wheel" 1
					{movement_limit slow}
					else
					{movement_limit fast}
				}
				else destroyed "wheel" 3
				{chassis_work 0}
				else destroyed "wheel" 2
				{if broken "wheel" 1
					{chassis_work 0}
					else
					{chassis_work 1}
					{movement_limit slow}
				}
				else destroyed "wheel" 1
				{if broken "wheel" 2
					{chassis_work 0}
					else broken "wheel" 1
					{chassis_work 1}
					{movement_limit slow}
					else
					{chassis_work 1}
					{movement_limit fast}
				}
				else
				{if broken "wheel" 3
					{chassis_work 0}
					else broken "wheel" 2
					{chassis_work 1}
					{movement_limit slow}
					else
					{chassis_work 1}
					{movement_limit fast}
				}
			}
		}
		{if tagged "robz_stall" {chassis_work 0}}	; 2026-12-22: a stalled engine (robz_crash.inc robz_engine_stall) stays off for its full time. Was: none
		; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-5): a part or
		;   wheel that breaks or is repaired during a stun does not end the driving halt (stopped = crew stun, stopped1 = near burst). Was: none
		{if tagged "stopped" {chassis_work 0}}
		{if tagged "stopped1" {chassis_work 0}}
		; 2026-12-22 owner: "The engine off bug": no driving while the engine is switched off (tag robz_engine_off, vehicle.inc enginetoggle)
		;   or dead; torn wheels call this event directly, past the engine test of update_moveable. Was: none
		{if tagged "robz_engine_off" {chassis_work 0}}
		{if not work "engine" {chassis_work 0}}
	}
}
{"wheeled_8 vehicle"
	{on move on
		; 2026-12-03 (owner 122.2 "maybe a script that stops vehicles from moving if an appreciable number of tires are damaged"): a destroyed wheel (torn off, or a flat
		;   tyre shredded by driving on it) no longer sets wheel_teared here; check_work_mover counts flat and destroyed
		;   tyres together; tear_wheel still sets wheel_teared. Was: {set "wheel_teared" 1} at 3 destroyed wheel(s)
		{if destroyed "wheel" 3
			{impulse up 0.1}
			{call "check_work_mover"}
		}
	}
	{on "stop_on"
		{if destroyed "wheel" 1
			{impulse up 0.1}
		}
	}
	;{on destroy
	;	{if component "wheel"
	;		{call "tear_wheel"}
	;	}
	;}
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": wheel blast rows from robz_tear.inc (the same for 4, 6, 8 wheels):
	;   blast E over 3 or mine E over 2.5 tears, E 1.5-3 (mine 1.5-2.5) lets the tyre down. Was (a mine under E 2.5 did
	;   nothing, a blast flat was a component break with no wheel-part check):
;	{on blast
;		{if volume "wheel"
;			{if stuff "mine"
;				{if min_energy 2.5
;					{call "tear_wheel"}
;				}
;				else min_energy 3
;				{call "tear_wheel"}
;				else min_energy 1.5
;				{component break}
;			}
;		}
;	}
	; ALERT robz_tear_wheel_no_part (robz_tear_flat)
	{on blast
		; 2026-12-10 owner: "at mine should destroy and tear the wheel if it has one" (worker H): the wheel an AT mine reaches first is torn
		;   off and black, always (robz_mine.inc robz_mine_wheel_blast); other wheels and blasts keep the energy rows. Was: the energy rows alone.
		("robz_mine_wheel_blast")
	}
	{on pierce
		{if volume "wheel"
			{if stuff "shell"
				; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": a shell through a tyre lets it down (flat, robz_tear_flat), it does
				;   not throw the wheel; only a blast tears a wheel off. Was (any shell over 20 mm tore the wheel):
;				{if not stuff "zenite"
;					{call "tear_wheel"}
				{if not stuff "zenite"
					("robz_tear_flat")
					else
					; 2026-12-03 (owner 122.2 "keep a script to cause shot tires by classes to go damaged and then from damaged after a period of time"):
					;   a 20 mm (zenite) round through a tyre holes it like a bullet (robz_tyre_hole, end of file); was nothing here
					{call "robz_tyre_hole"}
				}
				else
				; 2026-12-03 (owner 122.2 "keep a script to cause shot tires by classes to go damaged and then from damaged after a period of time"):
				;   a bullet or fragment through a tyre starts a deflation by tyre class (robz_tyre_hole, end of file); was
				;   nothing here (only the armour wear of the wheel area broke the wheel)
				{call "robz_tyre_hole"}
			}
		}
	}
	{on break_armor
		;		{con "break_armor"}
		{if component "wheel"
			{if name "pierce"
				{component break}
			}
		}
	}
	{on "dont_move"
		{set "wheel_teared" 1}
		{call "check_work_mover"}
		{crew_enable place "driver" 0}
	}
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": the one tear_wheel for 4, 6 and 8 wheels (robz_tear.inc robz_tear_vehicle_wheel):
	;   8 wheels: the 1st torn wheel slows it, the 2nd stops it (was: the 3rd); a half-track front wheel only slows it (steering lost). Was:
;	{on "tear_wheel"
;		{if destroyed "wheel" 2
;			{set "wheel_teared" 1}
;			{spawn	"spheredust_small"}
;			{component destroy}
;			{tear "piece_medium_steel" bone from_volume id "wheel"
;				{volumes disable bullet contact blast}	;prevent destroing at spawn moment
;				{impulse up 6 4 dir 7 3}
;			}
;			{impulse up 0.3}
;			{delay 1 {impulse up 0.1}}
;			else
;			{spawn	"spheredust_small"}
;			{component destroy}
;			{tear "piece_medium_steel" bone from_volume id "wheel"
;				{volumes disable bullet contact blast}	;prevent destroing at spawn moment
;				{impulse up 6 4 dir 7 3}
;			}
;			{impulse up 0.3}
;		}
;	}
	; ALERT robz_tear_wheel_class_low (robz_tear_vehicle_wheel)
	{on "tear_wheel"
		("robz_tear_vehicle_wheel" args 2 9)
	}
	{on break
		{if component "wheel"
			; 2026-12-03 (owner 122.2 "keep a script to cause shot tires by classes to go damaged and then from damaged after a period of time"):
			;   a flat tyre on a moving vehicle is shredded after a while (robz_tyre_flat, end of file); was no call
			{call "robz_tyre_flat"}
			{if not linked
				{if not velocity 0.5
					{impulse up 0.05}
				}
			}
		}
	}
	; 2026-12-03 (owner 122.2): a field-repaired wheel drops its hole, leak and run tags (robz_tyre_fixed); new handler, was none
	{on repair
		{if component "wheel"
			{call "robz_tyre_fixed"}
		}
	}
	; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": a death by explosion (nx_ok, no crush) throws each wheel at 0.25
	;   (robz_tear.inc robz_tear_death_wheels, the old dead rand_tear_wheel made live); burn-out, crush and collision
	;   throw none. Was: none (rand_tear_wheel defined, never called).
	; ALERT robz_tear_death_no_wheel (robz_tear_death_wheels)
	{on "cut_parts"
		("robz_tear_death_wheels")
	}
	{on "check_work_mover" overload
		; 2026-12-03 (owner 122.2 "maybe a script that stops vehicles from moving if an appreciable number of tires are damaged"):
		;   flat tyres (wheel part broken) and destroyed wheels count together [E]: 8 wheels: 3 flat = slow, 5 = stops.
		;   Half-track (a track part works): the front tyres steer only, any flat or destroyed tyre = slow.
		;   movement_limit caps forward AND reverse at the class slow speed (engine: the gear ratio is ignored under a
		;   limit), so with a flat the vehicle also reverses at the slow speed, which can be faster than its normal
		;   reverse (RearGears); no data-side way found to cap reverse alone. Was: 1 broken = normal, 2 broken = slow,
		;   no working wheel = slow, destroyed wheels stopped it through wheel_teared (move on).
		{if "wheel_teared"
			{chassis_work 0}
			else
			{if not work "mover"
				{chassis_work 0}
				else not work "track"
				{chassis_work 0}
				else work "track" 1
				{chassis_work 1}
				{if broken "wheel" 1
					{movement_limit slow}
					else destroyed "wheel" 1
					{movement_limit slow}
					else
					{movement_limit fast}
				}
				else destroyed "wheel" 5
				{chassis_work 0}
				else destroyed "wheel" 4
				{if broken "wheel" 1
					{chassis_work 0}
					else
					{chassis_work 1}
					{movement_limit slow}
				}
				else destroyed "wheel" 3
				{if broken "wheel" 2
					{chassis_work 0}
					else
					{chassis_work 1}
					{movement_limit slow}
				}
				else destroyed "wheel" 2
				{if broken "wheel" 3
					{chassis_work 0}
					else broken "wheel" 1
					{chassis_work 1}
					{movement_limit slow}
					else
					{chassis_work 1}
					{movement_limit fast}
				}
				else destroyed "wheel" 1
				{if broken "wheel" 4
					{chassis_work 0}
					else broken "wheel" 2
					{chassis_work 1}
					{movement_limit slow}
					else
					{chassis_work 1}
					{movement_limit fast}
				}
				else
				{if broken "wheel" 5
					{chassis_work 0}
					else broken "wheel" 3
					{chassis_work 1}
					{movement_limit slow}
					else
					{chassis_work 1}
					{movement_limit fast}
				}
			}
		}
		{if tagged "robz_stall" {chassis_work 0}}	; 2026-12-22: a stalled engine (robz_crash.inc robz_engine_stall) stays off for its full time. Was: none
		; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-5): a part or
		;   wheel that breaks or is repaired during a stun does not end the driving halt (stopped = crew stun, stopped1 = near burst). Was: none
		{if tagged "stopped" {chassis_work 0}}
		{if tagged "stopped1" {chassis_work 0}}
		; 2026-12-22 owner: "The engine off bug": no driving while the engine is switched off (tag robz_engine_off, vehicle.inc enginetoggle)
		;   or dead; torn wheels call this event directly, past the engine test of update_moveable. Was: none
		{if tagged "robz_engine_off" {chassis_work 0}}
		{if not work "engine" {chassis_work 0}}
	}
}
{"truck"
;	{on blast overload
;		{if volume "body"
;			{if min_energy 4
;				{call "blast_body"}
;				{con "truck 3"}
;			else min_energy 1.1
;				{if rand 0.25
;					{call "blast_body"}
;				{con "truck 1.1"}
;				}
;			else stuff "grenade"
;				{if rand 0.25
;					{call "blast_body"}
;					{con "truck 0.5"}
;				}
;			}
;		}
;	}
}

{"katusha car"
	{on fire "gun"
		{spawn "startsmoke_big"}
		{spawn "startdust_big" "FXdust"}
	}
	{on "__explosion"
		{set "big_explosion" 0}
		{if explosive_amount 50
			{blastwave c4 20 r0 10 r1 25}
			{spawn "train_die" "basis"}
			{set "big_explosion" 1}
			{con "big explosive"}
		}
	}
	; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-11): the big crater
	;   when the rockets go up with the vehicle. __explosion above is never called (its call in vehicle.inc _explosion is commented
	;   out, in the original game too; the blast itself comes from robz_loadgate.inc), so big_explosion was never set. The load box
	;   is empty by now (break_all), so the answer of the explosion gate is read: nx_ok = enough rockets aboard, nx_step5 to 7 =
	;   a blast of 40 kg or more (same rule as the Ha-To and the Sturmtiger in tank.inc); a smaller load leaves the normal hole. No
	;   big crater under a crushed or a quietly wrecked vehicle. Was: {if "big_explosion" ...}
	;   Review of the same day: step 5 and 6 leave crater_big (4 m across the rim), only step 7 crater_extra_big (12 m), which is
	;   far too large for 40 to 80 kg. Was: crater_extra_big for all three
	{on "spawn_shellhole"
		{if tagged "nx_ok"
			{if not "crush"
				{if not tagged "energy_overload"
					{if tagged "nx_step7"
						{spawn "crater_extra_big" "basis" terrain_texmod}
						{spawn "shellhole_big_dead" "basis"}
						else tagged "nx_step6"
						{spawn "crater_big" "basis" terrain_texmod}
						{spawn "shellhole_big_dead" "basis"}
						else tagged "nx_step5"
						{spawn "crater_big" "basis" terrain_texmod}
						{spawn "shellhole_big_dead" "basis"}
					}
				}
			}
		}
	}
	{on blast
		{if volume "body"
			; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines): a mine: class
			;   roll of robz_mine_car plus the roll for the rockets (robz_mine.inc). Was: the row below, a sure loss over energy 3
			{if stuff "mine" {if min_energy 3 ("robz_mine_rockets")}
			else min_energy 3
				{call "blast_body"}
			;else min_energy 1
			;	{if rand 0.6
			;		{call "blast_body"}
			;	}
			;else stuff "grenade"
			;	{if rand 0.4
			;		{call "blast_body"}
			;	}
			}
		}
	}
}

{"fuel_tank"
	{on blast_hit
		{if min_energy 2
			{call "explosion"}
			else min_energy 0.5
			{if rand 0.5
				{call "explosion"}
			}
		}
	}
	{on break_armor
		{call "pierce_bodyback"}
	}
	{on break_armor_again
		{call "pierce_bodyback"}
	}
	{on "pierce_bodyback"
		{if name "pierce"
			{if not able "exploded"
				{if volume "bodyback"
					{if stuff "bullet"
						{burn fx "drops_water_small_short" fake}
					}
				}
			}
		}
	}
	; 2026-12-04 owner: "units that do not have meaningful amounts of explosives like half tracks should not explode" and
	;   owner: "Fuel tanks should themselves not cause a fire for now. Engine fires are fine"; answer 2 "Shells too" (job noexplode): a fuel truck
	;   does not explode from its fuel cargo. With no def tag the gate (vehicle.inc explosion) sends it to burn-out; here
	;   it burns fiercely: the FX tank_fuel_die (no damage) and one fire, radius 6 time 20 heating 0.5 [E]. Was: the
	;   _explosion below (fuel_die, blastwave c4 5 r0 4 r1 15, fire radius 8 time 15 heating 10), kept for a tagged truck.
	{on "robz_nx_burnout"
		{if not tagged "nx_fierce"
			{tags add "nx_fierce"}
			{spawn "tank_fuel_die" "basis"}
			{fire radius 6 time 20 heating 0.5}
		}
	}
	; ALERT robz_nx_fuel_truck_exploded: a fuel truck passed the explosion gate (a def tag robz_he_load or robz_he_stock,
	;   or a class flag): the fuel blast below runs. No fuel truck is meant to carry such a tag.
	{on "_explosion"
		{con "ROBZ-ALERT robz_nx_fuel_truck_exploded: a fuel truck passed the explosion gate, the fuel blast runs, check its def tags, in car.inc fuel_tank _explosion"}
		{spawn "fuel_die"}
		{blastwave c4 5 r0 4 r1 15}
		{fire radius 8 time 15 heating 10}
	}
}

{"dead_vehicle"
	{on blast
		{if volume "body"
			{if min_energy 2.5
				{call "explosion"}
			}
		}
	}
	{on "explosion"
		{if not "exploded"
			{set "exploded" 1}
			{call "_explosion"}
		}
	}
	{on "_explosion"
		{start_sound "crush/big/vehicle"}
		{delay_ex 0
			{set_skeleton "_x" sync}
			{ani_play "death"}
			{call "cut_parts"}
		}
	}
	{on "cut_parts"
		{add_view "smoke_dead_wheel" "smoke" "basis"}
		{view start "smoke"}
		{delay 20 10
			{view stop "smoke"}
		}
		; cut_part_v2: {tear "piece_medium_steel" {impulse} {delay_effect}}
		;   %0 - {tear}, [?]
		;   e.g. ("cut_part_v2" args "part1")
		(define "cut_part_v2"
			{tear "piece_medium_steel" bone %0
				{impulse up 4 1 dir 5 2 cx 5 2 cy 5 2 rnd_dir 6 no_position}
				;				{add_view "smoke_dead_wheel" "smoke" "basis"}
				;				{view start "smoke"}
				{delay_effect 20 5 "stop"}
			}
		)
		("cut_part_v2" args "part1")
		("cut_part_v2" args "part2")
		("cut_part_v2" args "part3")
		("cut_part_v2" args "part4")
		("cut_part_v2" args "part5")
		("cut_part_v2" args "part6")
	}
}

{"buldozer"
	{on move on
		{ani_play "liftup" +1}
	}
	{on move off
		{ani_play "liftup" -1 resume}
	}
}
; break_glass2: {volumes "glass%1"} {spawn "glass_hit2"} {delay}
;   %1 - text in {volumes}, text in {spawn}, text in {bone}
;   e.g. ("break_glass2" args 1 _front1)
(define "break_glass2"
	{volumes "glass%1" disable bullet contact blast}
	{spawn "glass_hit2" "glass%1" x}
	{delay 0.1
		{bone cut "glass%1"}
	}
)

{"mittlever car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/sdkfz250"	}
		{link_sound "engine"			"vehicle/engine/sdkfz250"		}
		{link_sound "engine_end"		"vehicle/engine/sdkfz250_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light1"	}
		{link_sound "exhaust"			"vehicle/engine/sdkfz250_up"	}
		{link_sound "idle"			"vehicle/engine/sdkfz_idle"}
	}
}
; sdkfz250_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("sdkfz250_sound")
(define "sdkfz250_sound"
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc (full godny mod, workshop 3449886519). Was: none
		{link_sound "move_end"		"vehicle/engine/sdkfz251_up"}	; 2026-12-24 godny merge: new sound slot move_end, the rev of stopping (vehicle.inc). Was: none
		{link_sound "move"				"vehicle/tracks/sdkfz251"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/tracks/sdkfz250"
		{link_sound "engine"			"vehicle/engine/sdkfz251"		}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/sdkfz250"
		{link_sound "engine_end"		"vehicle/engine/sdkfz251_end"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/sdkfz250_end"
		{link_sound "exhaust"			"vehicle/engine/sdkfz251_up"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/sdkfz250_up"
		{link_sound "idle"			"vehicle/engine/sdkfz251_idle"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/sdkfz_idle"
	}
)
{"sdkfz251"	; no unit has this name or prop (dead in the godny mod too); kept in step with sdkfz250_sound
	{on "add_movement_sound" overload
		{tags add "rev_sounds"}	; 2026-12-24 godny merge: engine rev at most once every 1.5 s, read in vehicle.inc (full godny mod, workshop 3449886519). Was: none
		{link_sound "move_end"		"vehicle/engine/sdkfz251_up"}	; 2026-12-24 godny merge: new sound slot move_end, the rev of stopping (vehicle.inc). Was: none
		{link_sound "move"				"vehicle/tracks/sdkfz251"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/tracks/sdkfz250"
		{link_sound "engine"			"vehicle/engine/sdkfz251"		}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/sdkfz250"
		{link_sound "engine_end"		"vehicle/engine/sdkfz251_end"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/sdkfz250_end"
		{link_sound "exhaust"			"vehicle/engine/sdkfz251_up"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/sdkfz250_up"
		{link_sound "idle"			"vehicle/engine/sdkfz251_idle"	}	; 2026-12-24 godny merge: sound of the godny set. Was: "vehicle/engine/sdkfz_idle"
	}
}
{"np_sdkfz250_1"
	("sdkfz250_sound")
}
{"np_sdkfz250_7"
	{on spawn
		{link_sound "rotate_turret" "vehicle/turret/mortar"}
		{link_sound "rotate_gun" "vehicle/turret/medium"}
		{add_view	"flash_cannon_small"		"flashbarrel1"	"Foresight1"}
		{add_view	"powdersmoke_big"		"flashbarrel1s"		"Foresight1"}
		{add_view	"smoke_zenit"		    "smkafire"		"Foresight1"} ; 2026-12-25 owner: "Fix the missing ones as you see fit": no def named smoke_zenite exists, so the muzzle smoke never showed. Was: {add_view "smoke_zenite" "smkafire" "Foresight1"}
	}
	("sdkfz250_sound")
	{on fire "gun"
		{view start "flashbarrel1"}
		{view start "flashbarrel1s"}
		{view start "smkafire"}
		{delay 0.8
			{view pause "flashbarrel1"}
		}
		{delay 0.2
			{view pause "flashbarrel1s"}
		}
		{delay 2.5
			{view stop "smkafire"}
		}
	}
}
{"np_sdkfz250_9"
	("sdkfz250_sound")
}
{"np_sdkfz250_10"
	("sdkfz250_sound")

}
{"np_sdkfz250_11"
	("sdkfz250_sound")
}
{"np_sdkfz251_1"
	("sdkfz250_sound")
}
{"np_sdkfz251_4"
	("sdkfz250_sound")
}
{"np_sdkfz251_9"
	("sdkfz250_sound")
}
{"np_sdkfz251_10"
	("sdkfz250_sound")
	{on fire "gun2"
		{ani_play "fire2"}
	}
}
{"np_sdkfz251_17"
	("sdkfz250_sound")
}
{"np_sdkfz251_1w"
	("sdkfz250_sound")
	{on fire "gun"
		{spawn "startsmoke_big"}
		{spawn "startdust_big" "FXdust"}
	}
	{on fire "gun2"
		{ani_play "fire"}
		{spawn "startsmoke_big"}
		{spawn "startdust_big" "FXdust"}
	}
	{on fire "gun3"
		{ani_play "fire"}
		{spawn "startsmoke_big"}
		{spawn "startdust_big" "FXdust"}
	}
	{on "__explosion"
		{set "big_explosion" 0}
		{if explosive_amount 50
			{blastwave c4 20 r0 10 r1 25}
			{spawn "train_die" "basis"}
			{set "big_explosion" 1}
			{con "big explosive"}
		}
	}
	; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-11): the big crater
	;   when the rockets go up with the vehicle. __explosion above is never called (its call in vehicle.inc _explosion is commented
	;   out, in the original game too; the blast itself comes from robz_loadgate.inc), so big_explosion was never set. The load box
	;   is empty by now (break_all), so the answer of the explosion gate is read: nx_ok = enough rockets aboard, nx_step5 to 7 =
	;   a blast of 40 kg or more (same rule as the Ha-To and the Sturmtiger in tank.inc); a smaller load leaves the normal hole. No
	;   big crater under a crushed or a quietly wrecked vehicle. Was: {if "big_explosion" ...}
	;   Review of the same day: step 5 and 6 leave crater_big (4 m across the rim), only step 7 crater_extra_big (12 m), which is
	;   far too large for 40 to 80 kg. Was: crater_extra_big for all three
	{on "spawn_shellhole"
		{if tagged "nx_ok"
			{if not "crush"
				{if not tagged "energy_overload"
					{if tagged "nx_step7"
						{spawn "crater_extra_big" "basis" terrain_texmod}
						{spawn "shellhole_big_dead" "basis"}
						else tagged "nx_step6"
						{spawn "crater_big" "basis" terrain_texmod}
						{spawn "shellhole_big_dead" "basis"}
						else tagged "nx_step5"
						{spawn "crater_big" "basis" terrain_texmod}
						{spawn "shellhole_big_dead" "basis"}
					}
				}
			}
		}
	}
	{on blast
		{if volume "body"
			; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines): a mine: class
			;   roll of robz_mine.inc plus the roll for the rockets. Was: the rows below, a sure loss over energy 3
			{if stuff "mine" {if min_energy 3 ("robz_mine_rockets")}
				else min_energy 3
				{call "blast_body"}
				else min_energy 1
				{if rand 0.6
					{call "blast_body"}
				}
				else stuff "grenade"
				{if rand 0.4
					{call "blast_body"}
				}
			}
		}
	}
}
{"np_sdkfz8"
	("sdkfz250_sound")
	; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines): this half-track has no
	;   tank block, so a mine only left its track red. Now the track is torn off (black), driver roll, no knock-out. Was: none
	{on blast
		{if stuff "mine_heavy"
			{if min_energy 1.5
				{if component "trackleft" {if not destroyed ("robz_torn_cur"){damage_report "trackleft" "component/track_broken"}}
					else component "trackright" {if not destroyed ("robz_torn_cur"){damage_report "trackright" "component/track_broken"}}
				}
			}
		}
	}
	{on bullet_hit
		{if volume "glass_front"
			("break_glass2" args 1 _front)
		}
	}
}
{"zis5 car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/blitz"	}
		{link_sound "engine"			"vehicle/engine/zis"   	}
		{link_sound "engine_end"		"vehicle/engine/zis_end"	}
		{link_sound "exhaust"			"vehicle/engine/zis_up"	}
		{link_sound "idle"			"vehicle/engine/zis"	}
	}
}
{"np_bm31 car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/blitz"	}
		{link_sound "engine"			"vehicle/engine/zis"   	}
		{link_sound "engine_end"		"vehicle/engine/zis_end"	}
		{link_sound "exhaust"			"vehicle/engine/zis_up"	}
		{link_sound "idle"			"vehicle/engine/zis"	}
	}
}
{"bm8-48 car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/blitz"	}
		{link_sound "engine"			"vehicle/engine/zis"   	}
		{link_sound "engine_end"		"vehicle/engine/zis_end"	}
		{link_sound "exhaust"			"vehicle/engine/zis_up"	}
		{link_sound "idle"			"vehicle/engine/zis"	}
	}
}
{"bm13 car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/blitz"	}
		{link_sound "engine"			"vehicle/engine/zis"   	}
		{link_sound "engine_end"		"vehicle/engine/zis_end"	}
		{link_sound "rotate_turret" 	"vehicle/turret/light"	}
		{link_sound "exhaust"			"vehicle/engine/zis_up"	}
		{link_sound "idle"			"vehicle/engine/zis"	}
	}
}
{"zis5eng car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/blitz"	}
		{link_sound "engine"			"vehicle/engine/zis"   	}
		{link_sound "engine_end"		"vehicle/engine/zis_end"	}
		{link_sound "exhaust"			"vehicle/engine/zis_up"	}
		{link_sound "idle"			"vehicle/engine/zis"   	}
	}
}
{"zis42 car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/t34"	}
		{link_sound "engine"			"vehicle/engine/zis"   	}
		{link_sound "engine_end"		"vehicle/engine/zis_end"	}
		{link_sound "exhaust"			"vehicle/engine/zis_up"	}
		{link_sound "idle"			"vehicle/engine/zis"   	}
	}
}
{"dodgewc56 car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/dodge"		}
		{link_sound "engine"			"vehicle/engine/dodge" 		}
		{link_sound "engine_end"		"vehicle/engine/dodge_end" 	}
		{link_sound "exhaust"			"vehicle/engine/dodge_up"	}
	}
}
; kubel_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("kubel_sound")
(define "kubel_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/kubel"	}
		{link_sound "engine"			"vehicle/engine/kubel"   	}
		{link_sound "engine_end"		"vehicle/engine/kubel_end"	}
		{link_sound "exhaust"			"vehicle/engine/kubel_up"	}
		{link_sound "idle"			"vehicle/engine/kubel_idle"	}
	}
)
{"kubel car"
	("kubel_sound")
}
{"kubel_mgun car"
	("kubel_sound")
}
{"kubel_mgun_34 car"
	("kubel_sound")
}
{"willysmb car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/MB"	}
		{link_sound "engine"			"vehicle/engine/MB" 		}
		{link_sound "engine_end"		"vehicle/engine/MB_end" 	}
		{link_sound "exhaust"			"vehicle/engine/MB_up"		}
		{link_sound "idle"			"vehicle/engine/kubel_idle"   	}
	}
}
{"np_willysmb car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/MB"	}
		{link_sound "engine"			"vehicle/engine/MB" 		}
		{link_sound "engine_end"		"vehicle/engine/MB_end" 	}
		{link_sound "exhaust"			"vehicle/engine/MB_up"		}
		{link_sound "idle"			"vehicle/engine/kubel_idle"   	}
	}
	{on bullet_hit
		{if volume "glass_front1"
			("break_glass2" args 1 _front1)
			else volume "glass_front2"
			("break_glass2" args 1 _front2)
		}
	}
}
{"np_willysmb_50 car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/MB"	}
		{link_sound "engine"			"vehicle/engine/MB" 		}
		{link_sound "engine_end"		"vehicle/engine/MB_end" 	}
		{link_sound "exhaust"			"vehicle/engine/MB_up"		}
		{link_sound "idle"			"vehicle/engine/kubel_idle"   	}
	}
	{on bullet_hit
		{if volume "glass_front1"
			("break_glass2" args 1 _front1)
			else volume "glass_front2"
			("break_glass2" args 1 _front2)
		}
	}
}
{"np_willys50 car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/MB"	}
		{link_sound "engine"			"vehicle/engine/MB" 		}
		{link_sound "engine_end"		"vehicle/engine/MB_end" 	}
		{link_sound "exhaust"			"vehicle/engine/MB_up"		}
		{link_sound "idle"			"vehicle/engine/kubel_idle"   	}
	}
}
{"np_willysat car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/MB"	}
		{link_sound "engine"			"vehicle/engine/MB" 		}
		{link_sound "engine_end"		"vehicle/engine/MB_end" 	}
		{link_sound "exhaust"			"vehicle/engine/MB_up"		}
		{link_sound "idle"			"vehicle/engine/kubel_idle"   	}
	}
}
{"np_willysmb_en car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/MB"	}
		{link_sound "engine"			"vehicle/engine/MB" 		}
		{link_sound "engine_end"		"vehicle/engine/MB_end" 	}
		{link_sound "exhaust"			"vehicle/engine/MB_up"		}
		{link_sound "idle"			"vehicle/engine/kubel_idle"   	}
	}
	{on bullet_hit
		{if volume "glass_front1"
			("break_glass2" args 1 _front1)
			else volume "glass_front2"
			("break_glass2" args 1 _front2)
		}
	}
}
; horch_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("horch_sound")
(define "horch_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/horch"	}
		{link_sound "engine"			"vehicle/engine/horch" 		}
		{link_sound "engine_end"		"vehicle/engine/horch_end" 	}
		{link_sound "exhaust"			"vehicle/engine/horch_up"	}
		{link_sound "idle"				"vehicle/engine/kubel_idle"   	}
	}
)
{"horch car"
	("horch_sound")
}
{"kfz15 car"
	("horch_sound")
}
{"kfz15_gun car"
	("horch_sound")
}
; gmc_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("gmc_sound")
(define "gmc_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/gmc"		}
		{link_sound "move_end"			"vehicle/wheels/gmc_end"	}
		{link_sound "engine"			"vehicle/engine/m3a1" 		}
		{link_sound "engine_end"		"vehicle/engine/m3a1_end" 	}
		{link_sound "exhaust"			"vehicle/engine/m3a1_up"	}
		{link_sound "idle"			"vehicle/engine/m3a1"   	}
	}
)
{"gmc_cckw car"
	("gmc_sound")
}
{"gmc_inf car"
	("gmc_sound")
}
{"gmc_art car"
	("gmc_sound")
}
{"gmc car"
	("gmc_sound")
}
{"gmc_eng car"
	("gmc_sound")
}
; opel_sound: {on "add_movement_sound" {link_sound}}
;   e.g. ("opel_sound")
(define "opel_sound"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/wheels/blitz"	}
		{link_sound "engine"			"vehicle/engine/Blitz"   	}
		{link_sound "engine_end"		"vehicle/engine/Blitz_end"	}
		{link_sound "exhaust"			"vehicle/engine/Blitz_up"	}
		{link_sound "idle"			"vehicle/engine/truck_idle"   	}
	}
)
{"blitz3_6"
	("opel_sound")
}
{"blitz3_6inf"
	("opel_sound")
}
{"blitz3_6art"
	("opel_sound")
}
{"blitz3_6eng"
	("opel_sound")
}
{"blitz3_6f"
	("opel_sound")
}
{"blitz3_6m"
	("opel_sound")
}
{"isuzutx40"
	("opel_sound")
}
{"sdkfz10_5 car"
	{on "add_movement_sound" overload
		{link_sound "move"				"vehicle/tracks/sdkfz10"	 }
		{link_sound "engine"			"vehicle/engine/sdkfz10"	 }
		{link_sound "engine_end"		"vehicle/engine/sdkfz234_end" }
		{link_sound "rotate_turret" 	"vehicle/turret/light1"		 }
		{link_sound "exhaust"			"vehicle/engine/sdkfz234_up" }
	}
}

{"car_with_dust"
	{on spawn
		{add_view	"dustrun_small"			"on_ground"			"FXtraceR1"}
		{add_view	"dustrun_small"			"on_ground"			"FXtraceL1"}
	}
	{on "start_fx_ground"
		{view start "on_ground"}
	}
	{on "stop_fx_ground"
		{view pause "on_ground"}
	}
}

{"soldier_us_afr_palmer_dodge"
	{on "lights_on"
		{add_view 	"headlight"		"light"		"headlightL"}
		{add_view 	"headlight"		"light"		"headlightR"}
		{add_view 	"light_vehicle"	"light"		"fxlight"}
		{view start "light"}
		{view show "light"}
	}
}
{"truck_mortar"
	{on fire "gun"
		{spawn "startsmoke" inv_normal}
	}
}
; break_glass2: {volumes "glass%1"} {spawn "glass_hit2"} {delay}
;   %1 - text in {volumes}, text in {spawn}, text in {bone}
;   e.g. ("break_glass2" args 1 _front1)
(define "break_glass2"
	{volumes "glass%1" disable bullet contact blast}
	{spawn "glass_hit2" "glass%1" x}
	{delay 0.1
		{bone cut "glass%1"}
	}
)
{"schwimmwagen car"
	("kubel_sound")
	{on bullet_hit
		{if volume "glass_front1"
			("break_glass2" args 1 _front)
		}
	}
	{on "update_bulbs"
		{if "in_water"
			{if not "eng_water"
				{set "eng_water" 1}
				{ani_play "engine"}
			}
			{if not velocity 0.001
				{view start "on_stead"}
				{view pause "on_move"}
				{ani_stop "swim"}
				{ani_stop "propeller"}
				{ani_play "drift" loop}

				else
				{view start "on_move"}
				{view pause "on_stead"}
				{ani_stop "drift"}
				{ani_play "swim" loop}
				{ani_play "propeller" loop}
			}
			else
			{if "eng_water"
				{set "eng_water" 0}
				{ani_play "engine_stop"}
			}
			{ani_stop "swim"}
			{ani_stop "drift"}
			{ani_stop "propeller"}
			{view pause "on_stead"}
			{view pause "on_move"}
		}
	}
}
; =====================================================================================================================
; Tyre damage, added 2026-12-03 (owner 122.2: "whatever you think is realistic, maybe keep a script to cause shot tires
;   by classes to go damaged and then from damaged after a period of time. Also maybe a script that stops vehicles from
;   moving if an appreciable number of tires are damaged."). Called from the wheeled vehicle, wheeled_6 and wheeled_8
;   blocks above (pierce, break, repair). Only chassis "wheel" (cars, trucks, armoured cars, half-tracks); towed guns
;   keep the old wheel rules.
; Tyre class from a def tag: robz_tyre_combat (combat or bullet-resistant tyres, 39 defs), robz_tyre_solid (solid tyres,
;   no def yet), no tag = pneumatic tyre. Figures [E]:
;   pneumatic: one hole lets it down in 5 to 19 s (flat = the wheel part broken: field repair 10 s fixes it)
;   combat:    holes 1 and 2 do nothing, the 3rd starts a slow leak: flat in 60 to 180 s
;   solid:     bullets never let it down (only the wear break of the wheel area, blasts and shells)
;   a flat tyre is shredded off the rim after 4 checks with the vehicle over 5 km/h:
;   2026-12-03 (owner: "shredded can be repaired, only when it fully broken can it not."): a shredded tyre stays a broken wheel part with tag
;   robz_tyre_shred_<wheel>, so a field repair fixes it; only a wheel torn off (tear_wheel, wear break) is destroyed.
;   Was: wheel destroyed, no field repair.
;   pneumatic one check every 15 s (about 60 s of driving), combat every 150 s (about 10 min of driving).
; Per wheel tags (tags, no flag names): robz_tyre_h1_<wheel> robz_tyre_h2_<wheel> (combat holes), robz_tyre_leak_<wheel>
;   (deflating or flat), robz_tyre_r1_<wheel> r2 r3 (checks driven while flat), robz_tyre_shred_<wheel> (shredded).
;   A field repair removes them all.
; Alerts (notes/robz-script-alerts.md): robz_tyre_unknown_wheel, robz_tyre_two_classes, robz_tyre_tags_left.
; =====================================================================================================================
; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (event budget: at most 255 events per unit).
;   The tyre events now belong to the three wheeled blocks only (end of file), because only those blocks call them.
;   Was: all of this stood in one block {"vehicle"}, so every tracked tank carried 18 tyre events that it never used.
; robz_tyre_hole_w: a bullet, fragment or 20 mm hole in the tyre of wheel %wh (called with the pierce command)
;   wh - wheel part name, e.g. ("robz_tyre_hole_w" wh(wheelleft1))
(define "robz_tyre_hole_w"
	{if not tagged "robz_tyre_leak_%wh"
		{if tagged "robz_tyre_combat"
			{if tagged "robz_tyre_h2_%wh"
				{tags add "robz_tyre_leak_%wh"}
				{delay 120 60
					{if tagged "robz_tyre_leak_%wh"
						{if work "%wh" 1
							{components "%wh" break}
							{damage_report "%wh" "Tyre flat"}
						}
					}
				}
				else tagged "robz_tyre_h1_%wh"
				{tags add "robz_tyre_h2_%wh"}
				else
				{tags add "robz_tyre_h1_%wh"}
			}
			else not tagged "robz_tyre_solid"
			{tags add "robz_tyre_leak_%wh"}
			{delay 12 7
				{if tagged "robz_tyre_leak_%wh"
					{if work "%wh" 1
						{components "%wh" break}
						{damage_report "%wh" "Tyre flat"}
					}
				}
			}
		}
	}
)
; robz_tyre_flat_w: wheel %wh just went flat (broken): start the run-flat checks
(define "robz_tyre_flat_w"
	{if broken "%wh" 1
		{if not tagged "robz_tyre_solid"
			{tags add "robz_tyre_leak_%wh"}
			{if tagged "robz_tyre_combat"
				{delay_effect 150 "robz_tyre_run_%wh"}
				else
				{delay_effect 15 "robz_tyre_run_%wh"}
			}
		}
	}
)
; robz_tyre_fixed_w: wheel %wh repaired: drop its tags
(define "robz_tyre_fixed_w"
	{tags remove "robz_tyre_h1_%wh robz_tyre_h2_%wh robz_tyre_leak_%wh robz_tyre_r1_%wh robz_tyre_r2_%wh robz_tyre_r3_%wh robz_tyre_shred_%wh"}	; 2026-12-03 (owner: "shredded can be repaired, only when it fully broken can it not."): shred tag added to the list
)
; robz_tyre_run_w: one run-flat check of wheel %wh (timer, no hit context: the wheel is named)
(define "robz_tyre_run_w"
	{on "robz_tyre_run_%wh"
		{if broken "%wh" 1
			{if velocity 5
				{if tagged "robz_tyre_r3_%wh"
					; 2026-12-03 (owner: "shredded can be repaired, only when it fully broken can it not."): was {components "%wh" destroy}
					{tags add "robz_tyre_shred_%wh"}
					{damage_report "%wh" "Flat tyre shredded"}
					else tagged "robz_tyre_r2_%wh"
					{tags add "robz_tyre_r3_%wh"}
					else tagged "robz_tyre_r1_%wh"
					{tags add "robz_tyre_r2_%wh"}
					else
					{tags add "robz_tyre_r1_%wh"}
				}
			}
			; 2026-12-03 (owner: "shredded can be repaired, only when it fully broken can it not."): the checks stop once the tyre is shredded; was: if broken "%wh" 1
			{if not tagged "robz_tyre_shred_%wh"
				{if tagged "robz_tyre_combat"
					{delay_effect 150 "robz_tyre_run_%wh"}
					else
					{delay_effect 15 "robz_tyre_run_%wh"}
				}
			}
			else work "%wh" 1
			; ALERT robz_tyre_tags_left (notes/robz-script-alerts.md): one test per stale check
			{if tagged "robz_tyre_r1_%wh"
				{con "ROBZ-ALERT robz_tyre_tags_left: wheel %wh works again but still has run-flat tags (repair event missed), car.inc vehicle robz_tyre_run"}
			}
		}
	}
)

; robz_tyre_events: all tyre events of a wheeled vehicle
(define "robz_tyre_events"
	{on "robz_tyre_hole"
		{if chassis "wheel"
			; ALERT robz_tyre_two_classes (notes/robz-script-alerts.md): a def with both tyre class tags; combat wins
			{if tagged "robz_tyre_combat"
				{if tagged "robz_tyre_solid"
					{con "ROBZ-ALERT robz_tyre_two_classes: tags robz_tyre_combat and robz_tyre_solid on one vehicle, combat used, car.inc vehicle robz_tyre_hole"}
				}
			}
			{if component "wheelleft1"
				("robz_tyre_hole_w" wh(wheelleft1))
			else component "wheelright1"
				("robz_tyre_hole_w" wh(wheelright1))
			else component "wheelleft2"
				("robz_tyre_hole_w" wh(wheelleft2))
			else component "wheelright2"
				("robz_tyre_hole_w" wh(wheelright2))
			else component "wheelleft3"
				("robz_tyre_hole_w" wh(wheelleft3))
			else component "wheelright3"
				("robz_tyre_hole_w" wh(wheelright3))
			else component "wheelleft4"
				("robz_tyre_hole_w" wh(wheelleft4))
			else component "wheelright4"
				("robz_tyre_hole_w" wh(wheelright4))
			else component "wheelleft"
				("robz_tyre_hole_w" wh(wheelleft))
			else component "wheelright"
				("robz_tyre_hole_w" wh(wheelright))
			else component "wheelleft1_volume"
				("robz_tyre_hole_w" wh(wheelleft1_volume))
			else component "wheelright1_volume"
				("robz_tyre_hole_w" wh(wheelright1_volume))
			else component "wheel1"
				("robz_tyre_hole_w" wh(wheel1))
			else component "wheel2"
				("robz_tyre_hole_w" wh(wheel2))
			else component "wheel3"
				("robz_tyre_hole_w" wh(wheel3))
			else
			; ALERT robz_tyre_unknown_wheel (notes/robz-script-alerts.md): a wheel part not in the list above
			{con "ROBZ-ALERT robz_tyre_unknown_wheel: a wheel part (or a wheel volume without a part) not in the tyre list, car.inc vehicle robz_tyre_hole"}
			}
		}
	}
	{on "robz_tyre_flat"
		{if chassis "wheel"
			{if component "wheelleft1"
				("robz_tyre_flat_w" wh(wheelleft1))
			else component "wheelright1"
				("robz_tyre_flat_w" wh(wheelright1))
			else component "wheelleft2"
				("robz_tyre_flat_w" wh(wheelleft2))
			else component "wheelright2"
				("robz_tyre_flat_w" wh(wheelright2))
			else component "wheelleft3"
				("robz_tyre_flat_w" wh(wheelleft3))
			else component "wheelright3"
				("robz_tyre_flat_w" wh(wheelright3))
			else component "wheelleft4"
				("robz_tyre_flat_w" wh(wheelleft4))
			else component "wheelright4"
				("robz_tyre_flat_w" wh(wheelright4))
			else component "wheelleft"
				("robz_tyre_flat_w" wh(wheelleft))
			else component "wheelright"
				("robz_tyre_flat_w" wh(wheelright))
			else component "wheelleft1_volume"
				("robz_tyre_flat_w" wh(wheelleft1_volume))
			else component "wheelright1_volume"
				("robz_tyre_flat_w" wh(wheelright1_volume))
			else component "wheel1"
				("robz_tyre_flat_w" wh(wheel1))
			else component "wheel2"
				("robz_tyre_flat_w" wh(wheel2))
			else component "wheel3"
				("robz_tyre_flat_w" wh(wheel3))
			else
			; ALERT robz_tyre_unknown_wheel (notes/robz-script-alerts.md): a wheel part not in the list above
			{con "ROBZ-ALERT robz_tyre_unknown_wheel: a wheel part (or a wheel volume without a part) not in the tyre list, car.inc vehicle robz_tyre_flat"}
			}
		}
	}
	{on "robz_tyre_fixed"
		{if chassis "wheel"
			{if component "wheelleft1"
				("robz_tyre_fixed_w" wh(wheelleft1))
			else component "wheelright1"
				("robz_tyre_fixed_w" wh(wheelright1))
			else component "wheelleft2"
				("robz_tyre_fixed_w" wh(wheelleft2))
			else component "wheelright2"
				("robz_tyre_fixed_w" wh(wheelright2))
			else component "wheelleft3"
				("robz_tyre_fixed_w" wh(wheelleft3))
			else component "wheelright3"
				("robz_tyre_fixed_w" wh(wheelright3))
			else component "wheelleft4"
				("robz_tyre_fixed_w" wh(wheelleft4))
			else component "wheelright4"
				("robz_tyre_fixed_w" wh(wheelright4))
			else component "wheelleft"
				("robz_tyre_fixed_w" wh(wheelleft))
			else component "wheelright"
				("robz_tyre_fixed_w" wh(wheelright))
			else component "wheelleft1_volume"
				("robz_tyre_fixed_w" wh(wheelleft1_volume))
			else component "wheelright1_volume"
				("robz_tyre_fixed_w" wh(wheelright1_volume))
			else component "wheel1"
				("robz_tyre_fixed_w" wh(wheel1))
			else component "wheel2"
				("robz_tyre_fixed_w" wh(wheel2))
			else component "wheel3"
				("robz_tyre_fixed_w" wh(wheel3))
			else
			; ALERT robz_tyre_unknown_wheel (notes/robz-script-alerts.md): a wheel part not in the list above
			{con "ROBZ-ALERT robz_tyre_unknown_wheel: a wheel part (or a wheel volume without a part) not in the tyre list, car.inc vehicle robz_tyre_fixed"}
			}
		}
	}
	("robz_tyre_run_w" wh(wheelleft1))
	("robz_tyre_run_w" wh(wheelright1))
	("robz_tyre_run_w" wh(wheelleft2))
	("robz_tyre_run_w" wh(wheelright2))
	("robz_tyre_run_w" wh(wheelleft3))
	("robz_tyre_run_w" wh(wheelright3))
	("robz_tyre_run_w" wh(wheelleft4))
	("robz_tyre_run_w" wh(wheelright4))
	("robz_tyre_run_w" wh(wheelleft))
	("robz_tyre_run_w" wh(wheelright))
	("robz_tyre_run_w" wh(wheelleft1_volume))
	("robz_tyre_run_w" wh(wheelright1_volume))
	("robz_tyre_run_w" wh(wheel1))
	("robz_tyre_run_w" wh(wheel2))
	("robz_tyre_run_w" wh(wheel3))
)

; one block per wheel count; a vehicle has exactly one of these words in its props
{"wheeled vehicle" ("robz_tyre_events")}
{"wheeled_6 vehicle" ("robz_tyre_events")}
{"wheeled_8 vehicle" ("robz_tyre_events")}

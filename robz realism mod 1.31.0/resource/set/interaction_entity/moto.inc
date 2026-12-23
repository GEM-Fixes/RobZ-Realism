{"moto"
	{on spawn
		{link_sound "flame" "fire/big"}

		{if not rain
			{add_view	"dustrun_small"			"on_ground"			"FXtrace2"}
			{add_view	"dustrun_small"			"on_ground"			"FXtrace3"}
			{add_view	"dustrun_small"			"on_grass"			"FXtrace2"}
			{add_view	"dustrun_small"			"on_grass"			"FXtrace3"}
			{add_view	"dustrun_small"			"on_country_road"	"FXtrace2"}
			{add_view	"dustrun_small"			"on_country_road"	"FXtrace3"}
			{add_view	"dustrun_sand_small"	"on_sand"			"FXtrace2"}
			{add_view	"dustrun_sand_small"	"on_sand"			"FXtrace3"}
			{add_view	"dustrun_snow_small"	"on_snow"			"FXtrace2"}
			{add_view	"dustrun_snow_small"	"on_snow"			"FXtrace3"}
		}
		{add_view	"drops_water"			"on_water"			"FXtrace1"}
		;		{add_view	"drops_water"			"on_mud"			"FXtrace1"}
		{add_view	"drops_water_moto"		"on_puddle"			"FXtrace1"}

		{add_view	"smoke_black"			"smoke4"			"basis"}
		{add_view	"exhaust_dark_small"	"exhaust"			"FXsmoke1"}
	}
	{on "add_movement_sound"
		{link_sound "move"			"vehicle/wheels/bmw"}
		{link_sound "move_end"		"vehicle/wheels/bmw_end"}
		{link_sound "engine"		"vehicle/engine/bmw"}
		{link_sound "engine_end"	"vehicle/engine/moto_end"}
		{link_sound "exhaust"		"vehicle/engine/bmw_up"}
		{link_sound "idle"		"vehicle/engine/bmw"   	}
	}

	; 2026-12-04 owner: "Make the vehicle crash more realistic and universal": walls of concrete or steel now follow the
	;   shared crash rule (robz_crash.inc, row wall), called from on contact below. Was: this event, called from
	;   on contact for an effector concrete or steel: above 30 km/h a construction or shed exploded the bike,
	;   above 20 km/h the touched part broke. Nothing calls it now; the stub stays so a stray call shows.
	{on "test_heavy_contact"
		{con "ROBZ-ALERT robz_crash_old_heavy_contact: test_heavy_contact was called, the crash rule moved to robz_crash.inc, moto.inc moto"}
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
	{on pierce
		{if volume "engine"
			; 2026-11-30 owner: "59.1 b", "59.3 b": small arms (tag bullet) first: an engine pass stops the engine
			; 10 in 100 (repairable); an incendiary bullet (tag inc) also starts a fire 10 in 100. Was: no script
			; effect for bullets (the chain began with zenite). The zenite and shell lines below are unchanged.
			{if stuff "bullet"
				; ALERT robz_smallarms_shell_tag (notes/robz-script-alerts.md): one test
				{if stuff "shell" {con "ROBZ-ALERT robz_smallarms_shell_tag: a round with both bullet and shell tags took the small arms branch, moto.inc moto on pierce"}}
				; 2026-12-04 owner: "Fix the cars as well": split by calibre class (robz_sa_class.inc). Values [E] per pass through the
				;   engine volume: engine break / fire (call _burn), the same as the car rows:
				;   sac_pis  pistol / SMG                         0.03 / 0.00
				;   sac_rb   rifle / MG ball (Kurz, .30 Carbine)  0.10 / 0.00
				;   sac_rap  rifle-calibre AP                     0.15 / 0.00
				;   sac_rinc rifle incendiary / API               0.10 / 0.10
				;   sac_hmg  HMG 12.7-15 mm                       0.30 / 0.05
				;   sac_hinc HMG 12.7-15 mm incendiary            0.30 / 0.20
				;   Was: engine break 0.10 for every bullet, fire 0.10 for a bullet tagged inc.
				("robz_sa_class")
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
					("robz_ff_engine_rinc")	; 2026-12-10 owner (incendiary fire, worker I item 3, placed by worker H): petrol / diesel engine fire define of robz_fuelfire.inc. Was: {if rand 0.1 {call "_burn"}}
				}
				{if tagged "sac_hmg"
					{if rand 0.3 {components "engine" break}}
					{if rand 0.05 {call "_burn"}}
				}
				{if tagged "sac_hinc"
					{if rand 0.3 {components "engine" break}}
					("robz_ff_engine_hinc")	; 2026-12-10 owner (incendiary fire, worker I item 3, placed by worker H): petrol / diesel engine fire define of robz_fuelfire.inc. Was: {if rand 0.2 {call "_burn"}}
				}
				; ALERT robz_sa_moto_row_missed: no calibre class tag on a bullet pierce, so no row above ran
				{if not tagged "sac_pis" {if not tagged "sac_rb" {if not tagged "sac_rap" {if not tagged "sac_rinc" {if not tagged "sac_hmg" {if not tagged "sac_hinc"
					{con "ROBZ-ALERT robz_sa_moto_row_missed: a bullet pierce got no calibre class tag, no bullet row ran, in moto.inc moto pierce"}
				}}}}}}
				("robz_sa_class_clear")
				else stuff "ptr"
				; 2026-12-04 owner: "Fix the cars as well": AT rifle row [E] (tag ptr): engine break 0.50, fire 0.10. The zenite body row below
				;   still runs for it. Was: the zenite row (engine break every pass, fire 0.40).
				{if rand 0.5 {components "engine" break}}
				{if rand 0.1 {call "_burn"}}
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
		}
		{if stuff "zenite"
			{if rand 0.7
				{components "body" break}
			}
		}
	}
	{on contact
		; 2026-12-04 owner: "Make the vehicle crash more realistic and universal": the shared crash rule
		;   (robz_crash.inc, table robz_crash_moto) decides. It keeps the change of the same day (owner: "Make the
		;   bikes not explode when touching eachother, or way too easily in general"): bike against bike breaks
		;   nothing, a tank or train crushes, another vehicle breaks the touched part from 20 km/h, no explosion.
		;   New: speeds are closing speeds; a crush needs 10 km/h of the striker, was 5; an armoured car still
		;   crushes; above 40 km/h the rider may be thrown off, chance 0.25 to die; a wall of concrete or steel
		;   breaks the touched part from 20 km/h, was: test_heavy_contact, explosion from 30 km/h. Was: the
		;   branches moto, tank, railway, vehicle, concrete and steel written here, alert robz_moto_contact_class.
		("robz_crash_moto")
	}
	{on "test_contact_off"
		{volumes disable contact touch}
	}
	{on "test_contact_on"
		{volumes enable contact touch}
	}
	{on break
		{if component "body"
			{spawn "tank_die_particle"}
			{crew_enable group "crew" 0}
			; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-17): a bike has
			;   the view smoke4 (on spawn above); a repaired body ends it at once (vehicle.inc update_moveable). Was: smoke3, which showed nothing
			{view start "smoke4"}
			{reset_manual_control}
			{able select 0}
			{call "notify_break"}
			{delay 2 1
				{crew_emit}
				{delay 2{crew_emit}}
				{delay 4{crew_emit}}
				{delay 6{crew_emit}}
			}
			{delay 10 {view stop "smoke4"}}	; was: smoke3
			else component "engine"
			{spawn "tank_die_particle"}
		}
	}
	{on repair
		{if component "body"
			{crew_enable group "crew" 1}
			{able select 1}
		}
	}
	{on blast_hit
		{if min_energy 0.8
			{impulse up 2 1 dir 2 1}
			else min_energy 0.5
			{impulse up 1 1 dir 1 1}
		}
	}
	; 2026-12-10 owner: "at mine should destroy and tear the wheel if it has one" (worker H): the wheel an AT mine reaches first is torn off and
	;   black, always (robz_mine.inc robz_mine_wheel_blast_moto). Was: no blast handler in block moto.
	{on blast
		("robz_mine_wheel_blast_moto")
	}
	; robz_moto_blast_wreck: a blast that breaks a plate wrecks the bike from energy 3 up. Used for the first hit and, from 2026-12-22,
	;   for a part that is damaged already (break_armor_again below). The rows are unchanged.
	(define "robz_moto_blast_wreck"
			;			{if volume "body"
			; 2026-12-04 owner: "Make the bikes not explode when touching eachother, or way too easily in general"
			; a blast explodes the bike only from energy 3 up (the car figure, car.inc); weaker blasts break the part only. was: any blast
			; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A2):
			;   through the explosion gate first (vehicle.inc robz_nx_check), as car.inc blast_body. A bike that may not
			;   explode (no nx_ok) is wrecked quietly (destroy_energy_overload). Was: {call "explosion"} for every bike.
			; ALERT robz_moto_blast_ko_failed: the quiet wreck ran but the bike is not tagged destroyed. Should never run.
			{if min_energy 3
				("robz_nx_check")
				{if tagged "nx_ok"
					{call "explosion"}
					else able "exploded"
					else tagged "destroyed"
					else
					{tags add "energy_overload"}
					{call "destroy_energy_overload"}
					{if not tagged "destroyed"
						{con "ROBZ-ALERT robz_moto_blast_ko_failed: the quiet blast wreck ran but the bike is not tagged destroyed, in moto.inc break_armor"}
					}
				}
			}
		;			}
	)
	{on break_armor
		{component break}
		{if name "blast"
			("robz_moto_blast_wreck")
		}
	}
	; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-18): a part that is
	;   red already takes further hits. The engine sends break_armor_again for it, never break_armor. A red engine or wheel can go black by
	;   the shared rule (robz_redblack.inc, as cars and tanks); a blast from energy 3 up wrecks the bike as on the first hit, with
	;   the same crew result. Bullets never wreck it here. A mine counts too: robz_mine.inc wrecks a bike by its wheel only, one under the
	;   middle needs this row, as on the first hit (review of the same day, was left out). Was: no handler, so a red bike shrugged
	;   off every further shell on the same part.
	{on break_armor_again
		("robz_rb_again")
		{if name "blast"
			("robz_moto_blast_wreck")
		}
	}
	;	{on "_burn"
	;		{add_view "smoke_dead_norm" "burn_fire" "basis"}
	;		{view start "burn_fire"}
	;	}
	; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (B-19): a bike catches
	;   fire once, as every other vehicle (vehicle.inc _burn: tags burned, exploded). After 5 s it burns out (robz_nx_burnout: 12 s of flame,
	;   crew off, wreck), once. Was: no test, so each new ignition moved the 5 s end, the burn-out lit it a second time and a
	;   burnt wreck could flare up again.
	{on "_burn" overload
		{if not tagged "burned"
			{if not able "exploded"
				{tags add "burned"}
				{add_view "smoke_dead_norm" "burn_fire" "basis"}
				;		{add_view	"smoke_black" "burn_fire" "FXfire1"}
				{play_sound "flame" 1}
				{view start "burn_fire"}
				{explosive 1}
				{delay 5 1
					{explosive 0}
					{view stop "burn_fire"}
					{stop_sound "flame"}
					{call "explosion"}
				}
				{burn time 7}
			}
		}
	}
	{on "burn"
		{if not burned
			{call "_burn"}
		}
	}
	{on "check_burn_emit"
		{call "burn_emit"}
	}

	{on "_explosion"
		{area disable}
		{if not "crush"
			{spawn "car_die" "Basis"}
			{spawn "tank_die_particle" "Basis"}
			{impulse up 4 2 dir 2 1}
		}
	}

	{on "spawn_shellhole"
		;		{spawn "shellhole_road_moto" "Basis"}
		{spawn "shellhole_dead_moto2" "Basis"}
	}

	{on "slice_load"
		{if name "wheel"
			{with_effector
				{add_view "smoke_dead_wheel" "smoke" "basis"}
			}
		}
	}
	{on "cut_parts"
		{add_view "smoke_dead_moto" "deathfx" "body"}
		{view start "deathfx"}

		; cut_part_burn: {tear "piece_medium_steel" {impulse} {burn} {delay_effect}}
		;   %0 - {tear}, [?]
		;   e.g. ("cut_part_burn" args "part1")
		(define "cut_part_burn"
			{tear "piece_medium_steel" bone %0
				{impulse up 4 1 dir 5 2 cx 5 2 cy 5 2 rnd_dir 6 no_position}
				{burn first_volume fx "smoke_dead_wheel" time 20 5}
				;				{add_view "smoke_dead_wheel" "smoke" "basis"}
				;				{view start "smoke"}
				{delay_effect 20 5 "stop"}
			}
		)
		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": the local tear_wheel define (0.2) is replaced by robz_tear_death_wheel (0.25,
		;   robz_tear.inc), the same for every wheeled vehicle. Was:
;		; tear_wheel: {if {components} {tear}}
;		;   %0 - name of {components}, text in {tear}
;		;   e.g. ("tear_wheel" args wheel1)
;		(define "tear_wheel"
;			{if rand 0.2
;				{components "%0" destroy}
;				{tear "piece_medium_steel" bone "%0" id "wheel"
;					{volumes disable bullet contact blast}	;prevent destroing at spawn moment
;					{impulse up 6 4 dir 7 3}
;					{add_view "smoke_dead_wheel" "smoke" "basis"}
;					{view start "smoke"}
;					{delay_effect 10 5 "pause"}
;				}
;			}
;		)
;
		{volumes disable contact}
		{delay 14 {view stop "deathfx"}}

		; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally": wheels 0.25 each (was 0.2), and a crush or collision death throws
		;   no wheel and no part (the crush guard cannon.inc has). Was (every death, crush included):
;		("tear_wheel" args wheel1)
;		("tear_wheel" args wheel2)
;		("tear_wheel" args wheel3)
;
;		("cut_part_burn" args "part1")
;		("cut_part_burn" args "part2")
;		("cut_part_burn" args "part3")
;		("cut_part_burn" args "part4")
;		("cut_part_burn" args "part5")
;		("cut_part_burn" args "part6")
		; ALERT robz_tear_moto_death_ungated: wheel and part rows ran on a death that is neither a detonation (nx_ok)
		;   nor an energy overload kill nor a crush.
		{if not "crush"
			{if not tagged "nx_ok"
				{if not tagged "energy_overload"
					{con "ROBZ-ALERT robz_tear_moto_death_ungated: motorcycle wheel and part rows ran on a death with no nx_ok, no energy_overload and no crush, in moto.inc moto cut_parts"}
				}
			}
			("robz_tear_death_wheel" args wheel1)
			("robz_tear_death_wheel" args wheel2)
			("robz_tear_death_wheel" args wheel3)
			("cut_part_burn" args "part1")
			("cut_part_burn" args "part2")
			("cut_part_burn" args "part3")
			("cut_part_burn" args "part4")
			("cut_part_burn" args "part5")
			("cut_part_burn" args "part6")
		}
	}
}

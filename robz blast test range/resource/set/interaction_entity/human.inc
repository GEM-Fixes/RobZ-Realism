; TEST COPY of RobZ set/interaction_entity/human.inc + the F-long handler (blast test range, 2026-11-30)
; ---- F-long blast rework, W2 switch (2026-11-30) ----------------------------------------------------------------------
; W2, owner 2026-11-30: "51.1 a" (default ON). A strong layer (energy above the ladder band) that reaches a man
; who had no ladder event in the same burst goes to the old handler blast_hit_main, as before the rework. That
; covers light cover that stops the weak ladder but not the strong layers, every round not on the ladder (HEAT, AP,
; mines, charges, script blasts, other mods) and men past the ladder end. How the handler knows that no ladder
; event came: the ladder layer is listed first in every converted round, the engine updates the blasts of one burst
; in that order in one tick (edamage.cpp UpdateEffects, AddEffect), so a ladder event sets the tag blast_f_lock
; before the strong events of the same burst arrive; no tag = no ladder event [I, T].
; To switch W2 OFF: make the body below empty. Then strong layers do nothing to a man, which also removes ALL
; blast damage of rounds not on the ladder (HEAT, AP, mines, charges): do not ship W2 OFF without group tags.
(define "robz_blast_f_w2"
	{if not tagged "blast_f_lock" {call "blast_hit_main"} else tagged "robz_kd_far" {call "robz_kd_heavy"}}	; 2026-12-03 owner: "Integrate the knock down chance from blast we factored in" (knockdown_v1.js): a strong layer on a man spared past the universal band rolls the heavy knock down (robz_kd_heavy); was {if not tagged "blast_f_lock" {call "blast_hit_main"}}
)
; ---- KNOCK DOWN v1 2026-12-03 (knockdown_v1.js) ----------------------------------------------------------------------
; owner: "Integrate the knock down chance from blast we factored in. It can become a universal knock down, specific or both. Also see if percentage of variable health current health vs max can be used to cause knock down."
; Health probe [V code eIA_Actor.cpp:189-245, eInteractionInfo.cpp:87-88]: no condition reads health; a health_damage_count
; of 40 runs its killed slot when current health is 40 or less, the -40 at once gives the 40 back (the SDL reader takes a
; sign, eSDLParser.cpp:62). Side effect [V code eSceneStats.cpp:569-580, eHumanBrain.cpp:867-892]: morale of the man
; falls to his health % less 40 points and is held 10 s; the firer gains morale. To switch the health rule OFF: make
; the body below empty (then only bleeding counts as injured, knockdown_v3.js).
(define "robz_kd_health"
	{if tagged "robz_kd_lowhp" {tags remove "robz_kd_lowhp"} {con "ROBZ-ALERT robz_kd_low_stale: the low health tag robz_kd_lowhp was still set when a new health probe began, in human.inc define robz_kd_health"}}	; 2026-12-03 owner: "Integrate the knock down chance from blast we factored in" (knockdown_v1.js): ALERT robz_kd_low_stale
	{health_damage_count 40 {effects "" "" "" "robz_kd_low" ""}}	; 2026-12-03 owner: "Integrate the knock down chance from blast we factored in" (knockdown_v1.js): probe, killed slot = current health 40 or less
	{health_damage_count -40 {effects "" "" "" "" ""}}	; 2026-12-03 owner: "Integrate the knock down chance from blast we factored in" (knockdown_v1.js): gives the 40 of the probe back at once
)
{"human"
	{inflammation_time 0.25}
	{on spawn
		{add_view	"cigarettesmoke"		"smoke"		"head"}
		{add_view	"drops_water_small2"	"on_water"	"foot3r"}
		{add_view	"drops_water_small2"	"on_water"	"foot3l"}
		{add_view	"drops_water_small3"	"swim"		"foot3r"}
		{add_view	"drops_water_small3"	"swim"		"foot3l"}
		{add_view	"drops_water_small3"	"swim"		"hand2r"}
		{add_view	"drops_water_small3"	"swim"		"hand2l"}
		{add_view	"wash_human_small"		"swim_move"	"head"}
		{add_view	"drops_puddle_small"	"on_puddle"	"foot3r"}
		{add_view	"drops_puddle_small"	"on_puddle"	"foot3l"}
		{add_view	"drops_puddle_small"	"die_in_swamp"	"foot3r"}
		{add_view	"drops_puddle_small"	"die_in_swamp"	"foot3l"}

		{add_view	"marker_healing" 		"marker_healing" "head"}
		{add_view	"marker_repair" 		"marker_repair" "head"}
		{add_view	"marker_ammo_out" 		"marker_ammo_out" "head"}
		{add_view	"marker_ammo_refill" 	"marker_ammo_refill" "head"}
		{add_view	"marker_personage" 		"marker_personage" "head"}

		{link_sound "move_ground" "human/move/ground"}
		{link_sound "move_road"   "human/move/road"}
		{link_sound "move_sand"   "human/move/sand"}
		{link_sound "move_snow"   "human/move/snow"}
		{link_sound "move_grass"  "human/move/grass"}

		{link_sound "swim" "human/move/swim"}

		{if able "burning"
			{call "add_burn_fx"}
			{view start "burn_fire"}
		}
		(include "human_texmods.inc")

	}
	{on "throw_smoke"
		{spawn "grenade_m15_smoke_dummy" "foresight2" x
			{impulse forward 28 dir 30 rnd_dir 0.05 com}
			{gravity 30}
		}
	}
	{on "throw_smoke_on_self"
		{spawn "grenade_m15_smoke_dummy" "foresight2" x
			{impulse forward 0.3 dir 0.3 rnd_dir 0.05 com}
			{gravity 30}
		}
	}

	{on contact
		{if not impregnable
			{kill_flags reset}
			{volumes disable contact}
			{delay 2
				{volumes enable contact}
			}
			{if effector "killzone_medium"
				{if not linked "vehicle"
					{spawn "blood_hit_explosion"}
					{call "explosion_fg"}
				}
			}
			{if effector "killzone_big"
				{if not linked "vehicle"
					{spawn "blood_hit_explosion"}
					{call "explosion_fg"}
				}
			}
			{if effector "killzone_maximum"
				{if not linked "vehicle"
					{spawn "blood_hit_explosion"}
					{call "explosion_fg"}
				}
			}
			{if effector "tank"
				{if not user_control
					{health_damage_crush "die" "crush"}
					else
					{health_damage_crush "die" "crush"}
				}
				else effector "vehicle"
				{if not dead
					{if not user_control
						{call "die"}
						else
						{call "die"}
					}
					else
					{spawn "bloodsparks_small"}
				}
				else effector "bullet"
				{if tagged "stab"
					{health_damage_count 1000
						{effects "" "hit" "damage" "die_from_knife" "die_from_knife"}
					}
				}
				else effector "knife"
				{if contact_velocity 5
					{health_damage_count 500
						{effects "" "hit" "damage" "die_from_knife" "die_from_knife"}
					}
				}
				(include "/properties/robz/interaction.inc")
				; health_damage_rand: {health_damage_count {effects}}
				;   c - {health_damage_count}, [?]
				;   offset - {health_damage_count}, [?]
				;   e.g. ("health_damage_rand" c(%dmg) offset(0.75))
				(define "health_damage_rand"
					{health_damage_count (* %c %offset)
						{effects "" "hit" "damage" "die" "die"}
					}
				)
				else effector "axe"
				{if contact_velocity 5
					("health_damage" c(500))
				}
				; contact_part_v2: {if {if}}
				;   e - top-level text
				;   v - {if}, [?]
				;   d - {health_damage_count}, [?] via "health_damage"
				;   e.g. ("contact_part_v2" e("big part")  v(3) ud(20) d(120))
				(define "contact_part_v2"
					else effector %e
					{if contact_velocity %v
						{if difficulty "easy"
							{if user_control
								("health_damage" c(%d))
								else
								("health_damage" c(%d))
							}
							else
							("health_damage" c(%d))
						}

						("health_damage" c(%d))
					}

				)
				("contact_part_v2" e("building_part")	v(3)	ud(20)	d(120))
				("contact_part_v2" e("big part")		v(3)	ud(20)	d(120))
				("contact_part_v2" e("medium part")	v(6)	ud(10)	d(80))
				("contact_part_v2" e("small part")		v(10)	ud(3)	d(40))
				else effector "chicken"
				{health_damage_count 0
					{effects "" "hit" "hit" "hit" "hit"}
				}
				else effector "wire"
				{health_damage_count 20
					{effects "" "hit" "damage" "die" "die"}
				}
				else effector "flame_piece"
				{health_damage_count 15
					{effects "" "hit" "hit" "die" "die"}
				}
				else effector "wp_piece"
				{health_damage_count 15
					{effects "" "hit" "hit" "die" "die"}
				}
				{call "_burn"}
				else effector "canister"
				{health_damage_count 500
					{effects "" "hit" "hit" "die" "die"}
				}
				else effector "volume_sphere"
				{health_damage_count 500
					{effects "" "hit" "hit" "die" "die"}
				}
				else effector "volume_sphere2"
				{health_damage_count 500
					{effects "" "hit" "hit" "die" "die"}
				}
			}
		}
	}
	{on bullet_hit
		{call "bleed_quiet_reset"}	; bleedfix-20261128: a bullet hit restarts the bleeding quiet time
		{kill_flags reset}
		;{spawn "ex_bul_sm"}		; to generate hit signal
		{if stuff "canister"	; TEST canister_v2 2026-11-30 (owner: "The actual bullet should not be killing stuff"): the canister shell does nothing to the man it strikes; the rings of its carriers do the killing
			{kill_flags reset}
			else stuff "shell fg"
			{bullet_detonate}
			else stuff "bazooka"
			{bullet_detonate}
			{call "process_bullet_hit"}
			else stuff "bullet"
			{if volume_armored
				{bullet_detonate}
			}
			{call "process_bullet_hit"}
			else
			{call "process_bullet_hit"}
		}
	}
	{on blow
		{if not name "knife"
			{start_sound "human/blow"}
		}
	}
	{on blow opponent
		{if name "knife"
			{health_damage_blow
				{effects "" "hit" "hit" "die_from_knife" "die_from_knife"}
			}
			else
			{if name "head"
				{spawn "bloodsparks_small02" "head"}
			}
			{health_damage_blow
				{effects "" "hit" "hit" "die" "die"}
			}
		}
	}
	; rand_damage: {if {health_damage_count}}
	;   %0 - {health_damage_count}, [?]
	;   %1 - {health_damage_count}, [?]
	;   %2 - {health_damage_count}, [?]
	;   %3 - {health_damage_count}, [?]
	;   %4 - {health_damage_count}, [?]
	;   e.g. ("rand_damage" args 15 20 25 30 35)
	(define "rand_damage"
		{if rand 0.2 {health_damage_count %0 {effects "" "hit" "damage" "die" "die"}}
			else rand 0.2 {health_damage_count %1 {effects "" "hit" "damage" "die" "die"}}
			else rand 0.2 {health_damage_count %2 {effects "" "hit" "damage" "die" "die"}}
			else rand 0.2 {health_damage_count %3 {effects "" "hit" "damage" "die" "die"}}
			else {health_damage_count %4 {effects "" "hit" "damage" "die" "die"}}
		}
	)
	; rand_damage2: {if}
	;   dmg - {health_damage_count}, [?] via "health_damage_rand"
	;   e.g. ("rand_damage2" dmg(35))
	(define "rand_damage2"
		{if rand 0.1 ("health_damage_rand" c(%dmg) offset(0.75) )
			else rand 0.1 ("health_damage_rand" c(%dmg) offset(0.80) )
			else rand 0.1 ("health_damage_rand" c(%dmg) offset(0.85) )
			else rand 0.1 ("health_damage_rand" c(%dmg) offset(0.90) )
			else rand 0.1 ("health_damage_rand" c(%dmg) offset(0.95) )
			else rand 0.1 ("health_damage_rand" c(%dmg) offset(1.00) )
			else rand 0.1 ("health_damage_rand" c(%dmg) offset(1.05) )
			else rand 0.1 ("health_damage_rand" c(%dmg) offset(1.10) )
			else rand 0.1 ("health_damage_rand" c(%dmg) offset(1.20) )
			else ("health_damage_rand" c(%dmg) offset(1.25) )
		}
	)
	{on "process_bullet_hit"
		{if hit_side front	{kill_flags front}
			else hit_side back	{kill_flags back}
			else				{kill_flags front back}
		}
		{if velocity 7		{kill_flags run}
			else velocity 0.1	{kill_flags go}
		}
		{kill_flags piercing}
		{if	stuff "rifle"	{kill_flags rifle}}
		{if	stuff "assault_rifle"	{kill_flags rifle}}
		{if	stuff "stg"	{kill_flags rifle}}
		{if	stuff "carbine"	{kill_flags rifle}}
		{if	stuff "mgun"	{kill_flags mgun}}
		{if	stuff "smg"	{kill_flags smg}}
		{if	stuff "pistol"	{kill_flags pistol}}
		{if not stuff "hmgun"
			{if not stuff "zenite"
				{if not stuff "size_minimum"
					{if stuff "shell pierce" {call "explosion"}}
					else
					{call "die"}
				}
			;else
			;	{call "die"}
			}
		}
		{health_damage_pierce
			{effects	"hit-scream"
				"hit-light" "hit-heavy"
				"die" "hit-explosion"
				"throw-off" "throw-off-and-die"
			}
			{explosive_treshold 70}
			{table {180 1} {200 2.5} {500 3} {5000 5}}
		}
		{if volume "head"
			{if not dead
				{if volume_armored
					{play_sound "hit/small/helmet"}
					{spawn "metal_hit_bul"}
					{if stuff "pistol" {if rand 0.7 ("health_damage" c(400))}
						else stuff "smg" {if rand 0.7 ("health_damage" c(400))}
						else stuff "rifle" {if rand 0.95 ("health_damage" c(500))}
						else stuff "mgun" {if rand 0.95 ("health_damage" c(500))}
						else stuff "7-62_pistol" {if rand 0.8 ("health_damage" c(400))}
						else stuff "8_pistol" {if rand 0.7 ("health_damage" c(400))}
						else stuff "9_pistol" {if rand 0.7 ("health_damage" c(400))}
						else stuff "45_pistol" {if rand 0.7 ("health_damage" c(400))}
						else stuff "30_carbine" {if rand 0.8 ("health_damage" c(400))}
						else stuff "7-92_kurz" {if rand 0.85 ("health_damage" c(500))}
						else stuff "6-5_rifle" {if rand 0.85 ("health_damage" c(500))}
						else stuff "7-62_rifle" {if rand 0.95 ("health_damage" c(500))}
						else stuff "7-7_rifle" {if rand 0.95 ("health_damage" c(500))}
						else stuff "7-92_rifle" {if rand 0.95 ("health_damage" c(500))}
						else ("health_damage" c(500))
					}
					else
					("health_damage" c(500))
				}
			}
			{spawn "bloodspark_small03"}
			{spawn "blood_hit"}
			{if rand 0.2
				{call "head_splat"}
			}
			{if rand 0.15
				{set "take_off_head" 1}
				{take_off "head"
					{impulse up 5 2 dir 7 3}
				}
			}
		}
		{if volume "body"
			{if stuff "pistol" {if rand 0.05 {call "body_bleed"}}}
			{if stuff "smg" {if rand 0.05 {call "body_bleed"}}}
			{if stuff "stg" {if rand 0.1 {call "body_bleed"}}}
			{if stuff "carbine" {if rand 0.05 {call "body_bleed"}}}
			{if stuff "6_5rifle" {if rand 0.1 {call "body_bleed"}}}
			{if stuff "sniper" {if rand 0.15 {call "body_bleed"}}}
			{if stuff "6_5mgun" {if rand 0.1 {call "body_bleed"}}}
			{if stuff "rifle" {if rand 0.15 {call "body_bleed"}}}
			{if stuff "mgun" {if rand 0.15 {call "body_bleed"}}}
			{if stuff "hmgun" {if rand 0.2 {call "body_bleed"}}}
			{if stuff "bullet15" {if rand 0.4 {call "body_bleed"}}}

			{if stuff "7-62_pistol" {if rand 0.06 {call "body_bleed"}}}
			{if stuff "8_pistol" {if rand 0.05 {call "body_bleed"}}}
			{if stuff "9_pistol" {if rand 0.06 {call "body_bleed"}}}
			{if stuff "45_pistol" {if rand 0.08 {call "body_bleed"}}}
			{if stuff "30_carbine" {if rand 0.05 {call "body_bleed"}}}
			{if stuff "7-92_kurz" {if rand 0.12 {call "body_bleed"}}}
			{if stuff "6-5_rifle" {if rand 0.1 {call "body_bleed"}}}
			{if stuff "7-62_rifle" {if rand 0.15 {call "body_bleed"}}}
			{if stuff "7-7_rifle" {if rand 0.15 {call "body_bleed"}}}
			{if stuff "7-92_rifle" {if rand 0.15 {call "body_bleed"}}}
			{if dead
				{if stuff "stg" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "carbine" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "6_5rifle" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "sniper" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "6_5mgun" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "rifle" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "mgun" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "hmgun" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "bullet15" {spawn "bloodspark_small03"}{spawn "blood_hit"}}

				{if stuff "45_pistol" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "30_carbine" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "7-92_kurz" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "6-5_rifle" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "7-62_rifle" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "7-7_rifle" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
				{if stuff "7-92_rifle" {spawn "bloodspark_small03"}{spawn "blood_hit"}}
			}
			{if not dead
				{if stuff "pistol"
					{if rand 0.3
						("rand_damage" args 50 60 70 75 90)
						else
						("rand_damage" args 15 20 25 30 35)
					}
					{if rand 0.05 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "smg"
					{if rand 0.3
						("rand_damage" args 50 60 70 75 90)
						else
						("rand_damage" args 15 20 25 30 35)
					}
					{if rand 0.05 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "7-62_pistol"
					{if rand 0.3
						("rand_damage" args 50 60 70 75 90)
						else
						("rand_damage" args 15 20 25 30 35)
					}
					{if rand 0.04 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "8_pistol"
					{if rand 0.3
						("rand_damage" args 45 55 65 70 85)
						else
						("rand_damage" args 15 20 25 30 35)
					}
					{if rand 0.04 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "9_pistol"
					{if rand 0.3
						("rand_damage" args 50 60 70 75 90)
						else
						("rand_damage" args 15 20 25 30 35)
					}
					{if rand 0.05 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "45_pistol"
					{if rand 0.35
						("rand_damage" args 50 60 70 80 90)
						else
						("rand_damage" args 20 25 30 35 40)
					}
					{if rand 0.07 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "30_carbine"
					{spawn "blood_hit"}
					{if rand 0.3
						("rand_damage" args 50 60 70 80 90)
						else
						("rand_damage" args 15 20 25 30 35)
					}
					{if rand 0.07 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "7-92_kurz"
					{spawn "blood_hit"}
					{if rand 0.5
						("rand_damage" args 60 70 80 90 100)
						else
						("rand_damage" args 20 30 40 50 60)
					}
					{if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "stg"
					{spawn "blood_hit"}
					{if rand 0.5
						("rand_damage" args 60 70 80 90 100)
						else
						("rand_damage" args 20 30 40 50 60)
					}
					{if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "carbine"
					{spawn "blood_hit"}
					{if rand 0.3
						("rand_damage" args 50 60 70 80 90)
						else
						("rand_damage" args 20 25 30 35 40)
					}
					{if rand 0.07 {tags add "human_bleeding"}{call "bleeding"}}
					else stuff "6_5rifle"
					{spawn "blood_hit"}
					{if rand 0.4
						("rand_damage" args 60 70 80 90 100)
						else
						("rand_damage" args 20 30 40 50 60)
					}
					{if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}
					else stuff "rifle"
					{spawn "blood_hit"}
					{if rand 0.7
						("rand_damage" args 70 80 90 100 110)
						else
						("rand_damage" args 30 40 50 60 65)
					}
					{if rand 0.15 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "6-5_rifle"
					{spawn "blood_hit"}
					{if rand 0.4
						("rand_damage" args 60 70 80 90 100)
						else
						("rand_damage" args 20 30 40 50 60)
					}
					{if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "7-62_rifle"
					{spawn "blood_hit"}
					{if rand 0.65
						("rand_damage" args 65 75 85 95 105)
						else
						("rand_damage" args 30 40 50 60 65)
					}
					{if rand 0.15 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "7-7_rifle"
					{spawn "blood_hit"}
					{if rand 0.675
						("rand_damage" args 67 77 87 97 107)
						else
						("rand_damage" args 30 40 50 60 65)
					}
					{if rand 0.15 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "7-92_rifle"
					{spawn "blood_hit"}
					{if rand 0.7
						("rand_damage" args 70 80 90 100 110)
						else
						("rand_damage" args 30 40 50 60 65)
					}
					{if rand 0.15 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "rifle_fg"
					{spawn "blood_hit"}
					{if rand 0.9
						("rand_damage" args 130 140 150 160 170)
						else
						("rand_damage" args 70 80 90 100 110)
					}
					{if rand 0.4 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "sniper"
					{spawn "blood_hit"}
					{if rand 0.7
						("rand_damage" args 70 80 90 100 110)
						else
						("rand_damage" args 30 40 50 60 65)
					}
					{if rand 0.15 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "6_5mgun"
					{spawn "blood_hit"}
					{if rand 0.4
						("rand_damage" args 60 70 80 90 100)
						else
						("rand_damage" args 20 30 40 50 60)
					}
					{if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}
					else stuff "mgun"
					{spawn "blood_hit"}
					{if rand 0.7
						("rand_damage" args 70 80 90 100 110)
						else
						("rand_damage" args 30 40 50 60 65)
					}
					{if rand 0.15 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "hmgun"
					{spawn "blood_hit"}
					{if rand 0.9
						("rand_damage" args 110 125 150 175 200)
						else
						("rand_damage" args 75 90 100 110 125)
					}
					{if rand 0.3 {tags add "human_bleeding"}{call "bleeding"}}
				}
				{if stuff "bullet15"
					{spawn "blood_hit"}
					("health_damage" c(250))
				}
			}
		}
		{if volume "foot1l"
			{if not dead
				{if stuff "pistol" 		{if rand 0.3 ("rand_damage2" dmg(25))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "stg"    		{if rand 0.5 ("rand_damage2" dmg(35))} {if rand 0.07 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "6_5mm"    	{if rand 0.5 ("rand_damage2" dmg(35))} {if rand 0.07 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "smg"    		{if rand 0.3 ("rand_damage2" dmg(25))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "7-62_pistol" {if rand 0.3 ("rand_damage2" dmg(25))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "8_pistol"    {if rand 0.3 ("rand_damage2" dmg(25))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "9_pistol"    {if rand 0.3 ("rand_damage2" dmg(25))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "45_pistol"   {if rand 0.4 ("rand_damage2" dmg(35))} {if rand 0.04 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "carbine"  	{if rand 0.4 ("rand_damage2" dmg(35))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "30_carbine"  {if rand 0.4 ("rand_damage2" dmg(35))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "7-92_kurz"  	{if rand 0.4 ("rand_damage2" dmg(45))} {if rand 0.07 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "rifle"  		{if rand 0.5 ("rand_damage2" dmg(50))} {if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "6-5_rifle"  	{if rand 0.5 ("rand_damage2" dmg(35))} {if rand 0.07 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "7-62_rifle"  {if rand 0.5 ("rand_damage2" dmg(50))} {if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "7-7_rifle"  	{if rand 0.5 ("rand_damage2" dmg(50))} {if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "7-92_rifle"  {if rand 0.5 ("rand_damage2" dmg(50))} {if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "sniper" 		{if rand 0.5 ("rand_damage2" dmg(50))} {if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "mgun"   		{if rand 0.5 ("rand_damage2" dmg(50))} {if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "hmgun"  		{if rand 0.7 ("rand_damage2" dmg(125))} {if rand 0.15 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "bullet15"  	{if rand 0.9 ("rand_damage2" dmg(200))} {if rand 0.20 {tags add "human_bleeding"}{call "bleeding"}}}
			}
		}
		{if volume "foot1r"
			{if not dead
				{if stuff "pistol" 		{if rand 0.3 ("rand_damage2" dmg(25))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "stg"    		{if rand 0.5 ("rand_damage2" dmg(35))} {if rand 0.07 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "6_5mm"    	{if rand 0.5 ("rand_damage2" dmg(35))} {if rand 0.07 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "smg"    		{if rand 0.3 ("rand_damage2" dmg(25))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "7-62_pistol" {if rand 0.3 ("rand_damage2" dmg(25))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "8_pistol"    {if rand 0.3 ("rand_damage2" dmg(25))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "9_pistol"    {if rand 0.3 ("rand_damage2" dmg(25))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "45_pistol"   {if rand 0.4 ("rand_damage2" dmg(35))} {if rand 0.04 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "carbine"  	{if rand 0.4 ("rand_damage2" dmg(35))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "30_carbine"  {if rand 0.4 ("rand_damage2" dmg(35))} {if rand 0.03 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "7-92_kurz"  	{if rand 0.4 ("rand_damage2" dmg(45))} {if rand 0.07 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "rifle"  		{if rand 0.5 ("rand_damage2" dmg(50))} {if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "6-5_rifle"  	{if rand 0.5 ("rand_damage2" dmg(35))} {if rand 0.07 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "7-62_rifle"  {if rand 0.5 ("rand_damage2" dmg(50))} {if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "7-7_rifle"  	{if rand 0.5 ("rand_damage2" dmg(50))} {if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "7-92_rifle"  {if rand 0.5 ("rand_damage2" dmg(50))} {if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "sniper" 		{if rand 0.5 ("rand_damage2" dmg(50))} {if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "mgun"   		{if rand 0.5 ("rand_damage2" dmg(50))} {if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "hmgun"  		{if rand 0.7 ("rand_damage2" dmg(125))} {if rand 0.15 {tags add "human_bleeding"}{call "bleeding"}}}
				{if stuff "bullet15"  	{if rand 0.9 ("rand_damage2" dmg(200))} {if rand 0.20 {tags add "human_bleeding"}{call "bleeding"}}}
			}
		}
	}
	{on "head_splat"
		{delay 0.1
			{if dead
				{if not "bled_out"
					{if "take_off_head"
						{burn fx "bloodspark_bleeding_short"}
						{delay 3 {spawn "bloodspark_bleeding" "head"}}
					}
					{set "bled_out" 1}
					;{burn fx "bloodspark_bleeding"}
					{spawn "bloodspark_splat"}
					{delay 3
						{spawn "ground_blood_spreading" "head"}
						{delay 30 {spawn "ground_blood_spreaded" "head"}}
					}
		}}}
	}
	{on "body_bleed"
		{delay 0.1
			{if dead
				{if not "bled_out"
					{set "bled_out" 1}
					;{burn fx "bloodspark_bleeding"}
					{spawn "bloodspark_splat"}
					{delay 3
						{spawn "ground_blood_spreading"}
						{delay 30
							{spawn "ground_blood_spreaded"}
						}
					}
				}
			}
		}
	}
	; bleedfix-20261128: bleeding rebuilt (owner approved 2026-11-28).
	; "bleeding" starts the loop only once (guard tag human_bleed_loop), so later bleed rolls
	; no longer push back the pending 5 s tick. Report and voice now come at the hit.
	; It also takes 7 HP at the start so a man at full health is under the 95 % Heal gate at once
	; (7 is the smallest that stays under 95 % until the first tick, with regen 0.25 HP/s).
	; Drain is unchanged: 10 HP every 5 s in "bleed_tick".
	; Every way out goes through "bleed_end": bandage (start_healing), self-stop
	; (bleed_quiet_check), death, vehicle, AI control. AI men and men in vehicles do not bleed.
	{on "bleeding"
		{if user_control
			{if not linked "vehicle"
				{if not tagged "human_bleed_loop"
					{tags add "human_bleed_loop"}
					{damage_report "body" "<c(dd0000)>bleeding"}
					{talk "injuring"}
					{con "robz_bleed start"}
					{call "bleed_quiet_reset"}
					{call "bleed_tick"}
					("health_damage" c(7))
				}
				else
				{call "bleed_end"}
			}
			else
			{call "bleed_end"}
		}
	}
	; bleedfix-20261128: one bleed tick every 5 s, 10 HP. Named delay so "bleed_end" can kill it.
	; The loop ends when the man is dead, no longer tagged, AI-controlled or in a vehicle.
	{on "bleed_tick"
		{delay 5 "bleed_tick_timer"
			{if dead
				{con "robz_bleed died"}
				{call "bleed_end"}
				else not tagged "human_bleeding"
				{call "bleed_end"}
				else not user_control
				{call "bleed_end"}
				else linked "vehicle"
				{call "bleed_end"}
				else
				("health_damage" c(10))
				{damage_report "body" "<c(dd0000)>bleeding"}
				{call "bleed_tick"}
			}
		}
	}
	; bleedfix-20261128: self-stop, the owner's rule. Bleeding stops by itself when the man has
	; been still (any stance), has not fired and has not been hit, all for the quiet time.
	; Every bullet hit, blast hit, own shot, move start and move stop calls "bleed_quiet_reset",
	; which restarts this one named delay. No bandage is used and no health comes back.
	; QUIET TIME = 6 seconds. To change it, change the 6 after "delay" below (the only place).
	{on "bleed_quiet_reset"
		{if tagged "human_bleed_loop"
			{delay 6 "bleed_quiet_timer"
				{call "bleed_quiet_check"}
			}
		}
	}
	; bleedfix-20261128: the quiet time is over. Still moving (faster than 0.5 km/h, or tagged
	; "moving" by {on move on}) -> wait one more quiet time. Else stop and tell the player why.
	{on "bleed_quiet_check"
		{if tagged "human_bleed_loop"
			{if not dead
				{if velocity 0.5
					{call "bleed_quiet_reset"}
					else tagged "moving"
					{call "bleed_quiet_reset"}
					else
					{damage_report "body" "<c(00aa00)>bleeding stopped - kept still"}
					{con "robz_bleed quiet"}
					{call "bleed_end"}
				}
			}
		}
	}
	; bleedfix-20261128: the one way out of bleeding; leaves no tag and no timer behind.
	{on "bleed_end"
		{tags remove "human_bleeding"}
		{tags remove "human_bleed_loop"}
		{kill_delay "bleed_tick_timer"}
		{kill_delay "bleed_quiet_timer"}
	}
	; canister build 2026-11-29: blast_hit dispatcher. A blast with any source (shell, grenade, mine, bomb: stuff "" is true
	; whenever there is a source, eTags.cpp:29-32, eIA_If.cpp:332-345 [V]) or of energy 0.0002 and up goes to the old
	; handler "blast_hit_main", unchanged. A sourceless blast of energy 0.0001-0.0002 is a ring of a canister carrier
	; (dummy.inc canister_carrier_*): it rolls a kill with the chance coded in its energy and does nothing else [I, T].
	{on blast_hit overload
		{if stuff ""	{call "blast_f"}	; any blast with a source: the F-long handler (blast rework 2026-11-30); was {call "blast_hit_main"}
				{if stuff "canister" {if not min_energy 0.0002 {con "ROBZ-ALERT robz_canister_ring_with_source: a blast of 0.0002 or less carrying the canister round as its source reached a man: a ring with a source goes to blast_hit_main and kills nobody, in human.inc blast_hit"}}}	; ALERT robz_canister_ring_with_source 2026-11-29 (owner: "1 yes", alerts that cost a small test or one timer per shot), notes/robz-script-alerts.md: the canister round has no blast of its own, so a canister-tagged blast here is a ring that carries a source. One test per sourced blast; runs after the call, changes nothing
				{if stuff "shrapnel" {if not min_energy 0.0002 {con "ROBZ-ALERT robz_shrapnel_ring_with_source: a blast of 0.0002 or less carrying the shrapnel round as its source reached a man: a ring with a source goes to blast_hit_main and kills nobody, in human.inc blast_hit"}}}	; ALERT 2026-11-29 (shrapnel build 2026-11-29): as the canister alert above
			else min_energy 0.0002	{call "blast_hit_main"}	; sourceless, stronger than any ring code: as before 2026-11-29
			else min_energy 0.0001	{call "canister_ring"}	; ring codes 0.000105-0.000195 2026-11-29
			else min_energy 0.00005	{call "shrapnel_ring"}	; TEST shrapnel_v2 2026-11-30 (owner: "build the shrapnel plan"): sphere codes 0.0000525-0.000095 of shrapnel plan 2
			else	{call "blast_hit_main"}	; weaker than any ring code: as before 2026-11-29
		}
	}
	; canister ring bands (2026-11-29): code E = 0.0001 x (1 + p), p = 0.05-0.95 in steps of 0.05; each threshold sits
	; halfway between two codes. One roll per layer that holds the man (ringcalc.js).
	{on "canister_ring"
		{if min_energy 0.0001925 {if min_energy 0.0001975 {con "ROBZ-ALERT robz_canister_ring_code_above_band: sourceless blast of 0.0001975-0.0002 on a man, above the top ring code 0.000195, taken as p 0.95, in human.inc canister_ring"}} {if rand 0.95 {call "canister_kill"}}	; code 0.000195 = p 0.95. ALERT robz_canister_ring_code_above_band 2026-11-29 (owner: "1 yes", alerts that cost a small test or one timer per shot), notes/robz-script-alerts.md: one min_energy test per top-band hit, before the roll (min_energy draws no random number)
			else min_energy 0.0001875 {if rand 0.90 {call "canister_kill"}}	; code 0.00019 = p 0.90
			else min_energy 0.0001825 {if rand 0.85 {call "canister_kill"}}	; code 0.000185 = p 0.85
			else min_energy 0.0001775 {if rand 0.80 {call "canister_kill"}}	; code 0.00018 = p 0.80
			else min_energy 0.0001725 {if rand 0.75 {call "canister_kill"}}	; code 0.000175 = p 0.75
			else min_energy 0.0001675 {if rand 0.70 {call "canister_kill"}}	; code 0.00017 = p 0.70
			else min_energy 0.0001625 {if rand 0.65 {call "canister_kill"}}	; code 0.000165 = p 0.65
			else min_energy 0.0001575 {if rand 0.60 {call "canister_kill"}}	; code 0.00016 = p 0.60
			else min_energy 0.0001525 {if rand 0.55 {call "canister_kill"}}	; code 0.000155 = p 0.55
			else min_energy 0.0001475 {if rand 0.50 {call "canister_kill"}}	; code 0.00015 = p 0.50
			else min_energy 0.0001425 {if rand 0.45 {call "canister_kill"}}	; code 0.000145 = p 0.45
			else min_energy 0.0001375 {if rand 0.40 {call "canister_kill"}}	; code 0.00014 = p 0.40
			else min_energy 0.0001325 {if rand 0.35 {call "canister_kill"}}	; code 0.000135 = p 0.35
			else min_energy 0.0001275 {if rand 0.30 {call "canister_kill"}}	; code 0.00013 = p 0.30
			else min_energy 0.0001225 {if rand 0.25 {call "canister_kill"}}	; code 0.000125 = p 0.25
			else min_energy 0.0001175 {if rand 0.20 {call "canister_kill"}}	; code 0.00012 = p 0.20
			else min_energy 0.0001125 {if rand 0.15 {call "canister_kill"}}	; code 0.000115 = p 0.15
			else min_energy 0.0001075 {if rand 0.10 {call "canister_kill"}}	; code 0.00011 = p 0.10
			else min_energy 0.0001045 {if rand 0.05 {call "canister_kill"}}	; code 0.000105 = p 0.05. TEST canister_v5 2026-11-30 (owner: "73.3 rarer"): fine ring codes past the range end: this band began at 0.0001025
			else min_energy 0.0001035 {if rand 0.04 {call "canister_kill"}}	; code 0.000104 = p 0.04. TEST canister_v5 2026-11-30 (owner: "73.3 rarer"): fine ring codes past the range end
			else min_energy 0.0001025 {if rand 0.03 {call "canister_kill"}}	; code 0.000103 = p 0.03. TEST canister_v5 2026-11-30 (owner: "73.3 rarer"): fine ring codes past the range end
			else min_energy 0.0001015 {if rand 0.02 {call "canister_kill"}}	; code 0.000102 = p 0.02. TEST canister_v5 2026-11-30 (owner: "73.3 rarer"): fine ring codes past the range end
			else min_energy 0.0001005 {if rand 0.01 {call "canister_kill"}}	; code 0.000101 = p 0.01. TEST canister_v5 2026-11-30 (owner: "73.3 rarer"): fine ring codes past the range end
			else	; ALERT robz_canister_ring_no_band (2026-11-29, notes/robz-script-alerts.md): energy 0.0001-0.0001005 (was 0.0001-0.0001025 before the fine codes of canister_v5 2026-11-30), below the lowest ring code; reached only when no band above holds
			{con "ROBZ-ALERT robz_canister_ring_no_band: sourceless blast of 0.0001-0.0001005 on a man matches no ring band, in human.inc canister_ring"}
		}
	}
	; TEST shrapnel_v2 2026-11-30 (owner: "build the shrapnel plan"): ball cone of shrapnel plan 2 (robz_shrapnel2.inc). A sourceless blast of
	; 0.00005-0.0001 is one sphere of the cone: code E = 0.00005 x (1 + p), p = 0.05-0.90 in steps of 0.05; each
	; threshold sits halfway between two codes. One roll per man per burst: the first sphere that holds him
	; rolls, the tag robz_shr_rolled shuts out the other spheres and a second landed probe for 1 s. Limit: a
	; second shrapnel shell on the same man within 1 s does nothing. The kill is the canister one.
	{on "shrapnel_ring"
		{if not tagged "robz_shr_rolled"
			{tags add "robz_shr_rolled"}
			{delay 1 {tags remove "robz_shr_rolled"}}
			{if min_energy 0.00009375 {if min_energy 0.00009625 {con "ROBZ-ALERT robz_shrapnel_ring_code_above_band: sourceless blast of 0.00009625-0.0001 on a man, above the top sphere code 0.000095, taken as p 0.90, in human.inc shrapnel_ring"}} {if rand 0.90 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.90"} {call "canister_kill"}}	; code 0.000095 = p 0.90. ALERT robz_shrapnel_ring_code_above_band (2026-11-30, notes/robz-script-alerts.md)
				else min_energy 0.00009125 {if rand 0.85 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.85"} {call "canister_kill"}}	; code 0.0000925 = p 0.85
				else min_energy 0.00008875 {if rand 0.80 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.80"} {call "canister_kill"}}	; code 0.00009 = p 0.80
				else min_energy 0.00008625 {if rand 0.75 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.75"} {call "canister_kill"}}	; code 0.0000875 = p 0.75
				else min_energy 0.00008375 {if rand 0.70 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.70"} {call "canister_kill"}}	; code 0.000085 = p 0.70
				else min_energy 0.00008125 {if rand 0.65 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.65"} {call "canister_kill"}}	; code 0.0000825 = p 0.65
				else min_energy 0.00007875 {if rand 0.60 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.60"} {call "canister_kill"}}	; code 0.00008 = p 0.60
				else min_energy 0.00007625 {if rand 0.55 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.55"} {call "canister_kill"}}	; code 0.0000775 = p 0.55
				else min_energy 0.00007375 {if rand 0.50 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.50"} {call "canister_kill"}}	; code 0.000075 = p 0.50
				else min_energy 0.00007125 {if rand 0.45 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.45"} {call "canister_kill"}}	; code 0.0000725 = p 0.45
				else min_energy 0.00006875 {if rand 0.40 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.40"} {call "canister_kill"}}	; code 0.00007 = p 0.40
				else min_energy 0.00006625 {if rand 0.35 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.35"} {call "canister_kill"}}	; code 0.0000675 = p 0.35
				else min_energy 0.00006375 {if rand 0.30 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.30"} {call "canister_kill"}}	; code 0.000065 = p 0.30
				else min_energy 0.00006125 {if rand 0.25 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.25"} {call "canister_kill"}}	; code 0.0000625 = p 0.25
				else min_energy 0.00005875 {if rand 0.20 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.20"} {call "canister_kill"}}	; code 0.00006 = p 0.20
				else min_energy 0.00005625 {if rand 0.15 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.15"} {call "canister_kill"}}	; code 0.0000575 = p 0.15
				else min_energy 0.00005375 {if rand 0.10 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.10"} {call "canister_kill"}}	; code 0.000055 = p 0.10
				else min_energy 0.00005125 {if rand 0.05 {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p 0.05"} {call "canister_kill"}}	; code 0.0000525 = p 0.05
				else	; ALERT robz_shrapnel_ring_no_band (2026-11-30, notes/robz-script-alerts.md): energy 0.00005-0.00005125, below the lowest sphere code
				{con "ROBZ-ALERT robz_shrapnel_ring_no_band: sourceless blast of 0.00005-0.00005125 on a man matches no sphere band, in human.inc shrapnel_ring"}
			}
		}
	}
	; one ring kill (2026-11-29): the same damage as a canister ball strike (effector "canister" in process_bullet_hit above)
	{on "canister_kill"
		{if tagged "rb_l76_men"	; TEST canister_v4 2026-11-30 (owner: "Cannister is also still killing way passed its max range"): print where a ring kill lands on the 76 mm lane. Test print robz_ring_kill_row, notes/robz-script-alerts.md. Changes nothing
			{if not dead
				{if tagged "rb_l76_r01" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 01, 20.0 m from the muzzle"}
				else tagged "rb_l76_r02" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 02, 27.5 m from the muzzle"}
				else tagged "rb_l76_r03" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 03, 35.0 m from the muzzle"}
				else tagged "rb_l76_r04" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 04, 42.5 m from the muzzle"}
				else tagged "rb_l76_r05" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 05, 50.0 m from the muzzle"}
				else tagged "rb_l76_r06" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 06, 57.5 m from the muzzle"}
				else tagged "rb_l76_r07" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 07, 65.0 m from the muzzle"}
				else tagged "rb_l76_r08" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 08, 72.5 m from the muzzle"}
				else tagged "rb_l76_r09" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 09, 80.0 m from the muzzle"}
				else tagged "rb_l76_r10" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 10, 87.5 m from the muzzle"}
				else tagged "rb_l76_r11" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 11, 95.0 m from the muzzle"}
				else tagged "rb_l76_r12" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 12, 102.5 m from the muzzle"}
				else tagged "rb_l76_r13" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 13, 110.0 m from the muzzle"}
				else tagged "rb_l76_r14" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 14, 117.5 m from the muzzle"}
				else tagged "rb_l76_r15" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 15, 125.0 m from the muzzle"}
				else tagged "rb_l76_r16" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 16, 132.5 m from the muzzle"}
				else tagged "rb_l76_r17" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 17, 140.0 m from the muzzle"}
				else tagged "rb_l76_r18" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 18, 147.5 m from the muzzle"}
				else tagged "rb_l76_r19" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 19, 155.0 m from the muzzle"}
				else tagged "rb_l76_r20" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 20, 162.5 m from the muzzle"}
				else tagged "rb_l76_r21" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 21, 170.0 m from the muzzle"}
				else tagged "rb_l76_r22" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 22, 177.5 m from the muzzle"}
				else tagged "rb_l76_r23" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row 23, 185.0 m from the muzzle"}
				}
			}
		}
		{if tagged "rb_s3_men"	; TEST shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): print where a ball kill lands on the lanes of shrapnel_v3. Test print robz_ring_kill_row. Changes nothing
			{if not dead
				{if tagged "rb_s3_76i_men"
					{if tagged "rb_s3_76i_r01" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 76i shrapnel lane, row 01, 120 m from the gun"}
					else tagged "rb_s3_76i_r02" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 76i shrapnel lane, row 02, 145 m from the gun"}
					else tagged "rb_s3_76i_r03" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 76i shrapnel lane, row 03, 170 m from the gun"}
					else tagged "rb_s3_76i_r04" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 76i shrapnel lane, row 04, 195 m from the gun"}
					else tagged "rb_s3_76i_r05" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 76i shrapnel lane, row 05, 220 m from the gun"}
					else tagged "rb_s3_76i_r06" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 76i shrapnel lane, row 06, 245 m from the gun"}
					else tagged "rb_s3_76i_r07" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 76i shrapnel lane, row 07, 270 m from the gun"}
					else tagged "rb_s3_76i_r08" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 76i shrapnel lane, row 08, 295 m from the gun"}
					else tagged "rb_s3_76i_r09" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 76i shrapnel lane, row 09, 320 m from the gun"}
					else tagged "rb_s3_76i_r10" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 76i shrapnel lane, row 10, 345 m from the gun"}
					}
				else tagged "rb_s3_122i_men"
					{if tagged "rb_s3_122i_r01" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122i shrapnel lane, row 01, 150 m from the gun"}
					else tagged "rb_s3_122i_r02" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122i shrapnel lane, row 02, 175 m from the gun"}
					else tagged "rb_s3_122i_r03" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122i shrapnel lane, row 03, 200 m from the gun"}
					else tagged "rb_s3_122i_r04" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122i shrapnel lane, row 04, 225 m from the gun"}
					else tagged "rb_s3_122i_r05" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122i shrapnel lane, row 05, 250 m from the gun"}
					else tagged "rb_s3_122i_r06" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122i shrapnel lane, row 06, 275 m from the gun"}
					else tagged "rb_s3_122i_r07" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122i shrapnel lane, row 07, 300 m from the gun"}
					else tagged "rb_s3_122i_r08" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122i shrapnel lane, row 08, 325 m from the gun"}
					else tagged "rb_s3_122i_r09" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122i shrapnel lane, row 09, 350 m from the gun"}
					else tagged "rb_s3_122i_r10" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122i shrapnel lane, row 10, 375 m from the gun"}
					}
				else tagged "rb_s3_122d_men"
					{if tagged "rb_s3_122d_r01" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122d shrapnel lane, row 01, 20 m from the gun"}
					else tagged "rb_s3_122d_r02" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122d shrapnel lane, row 02, 35 m from the gun"}
					else tagged "rb_s3_122d_r03" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122d shrapnel lane, row 03, 50 m from the gun"}
					else tagged "rb_s3_122d_r04" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122d shrapnel lane, row 04, 65 m from the gun"}
					else tagged "rb_s3_122d_r05" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122d shrapnel lane, row 05, 80 m from the gun"}
					else tagged "rb_s3_122d_r06" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122d shrapnel lane, row 06, 95 m from the gun"}
					else tagged "rb_s3_122d_r07" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122d shrapnel lane, row 07, 110 m from the gun"}
					else tagged "rb_s3_122d_r08" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122d shrapnel lane, row 08, 125 m from the gun"}
					else tagged "rb_s3_122d_r09" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122d shrapnel lane, row 09, 140 m from the gun"}
					else tagged "rb_s3_122d_r10" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122d shrapnel lane, row 10, 155 m from the gun"}
					else tagged "rb_s3_122d_r11" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122d shrapnel lane, row 11, 170 m from the gun"}
					else tagged "rb_s3_122d_r12" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 122d shrapnel lane, row 12, 185 m from the gun"}
					}
				else tagged "rb_s3_105d_men"
					{if tagged "rb_s3_105d_r01" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 105d shrapnel lane, row 01, 20 m from the gun"}
					else tagged "rb_s3_105d_r02" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 105d shrapnel lane, row 02, 35 m from the gun"}
					else tagged "rb_s3_105d_r03" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 105d shrapnel lane, row 03, 50 m from the gun"}
					else tagged "rb_s3_105d_r04" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 105d shrapnel lane, row 04, 65 m from the gun"}
					else tagged "rb_s3_105d_r05" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 105d shrapnel lane, row 05, 80 m from the gun"}
					else tagged "rb_s3_105d_r06" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 105d shrapnel lane, row 06, 95 m from the gun"}
					else tagged "rb_s3_105d_r07" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 105d shrapnel lane, row 07, 110 m from the gun"}
					else tagged "rb_s3_105d_r08" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 105d shrapnel lane, row 08, 125 m from the gun"}
					else tagged "rb_s3_105d_r09" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 105d shrapnel lane, row 09, 140 m from the gun"}
					else tagged "rb_s3_105d_r10" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 105d shrapnel lane, row 10, 155 m from the gun"}
					else tagged "rb_s3_105d_r11" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 105d shrapnel lane, row 11, 170 m from the gun"}
					else tagged "rb_s3_105d_r12" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the 105d shrapnel lane, row 12, 185 m from the gun"}
					}
				}
			}
		}
		{health_damage_count 500
			{effects "" "hit" "hit" "die" "die"}
		}
	}
	; ==== F-long blast rework (2026-11-30), owner: "Begin implementing the now current version of the blast rework".
	; Every blast with a source comes here (dispatcher above). Bands on the energy E of the first volume reached:
	;   E above 0.006001       strong layer: nothing to a man, except through W2 (define robz_blast_f_w2, top of file)
	;   0.00599 < E <= 0.006001  core (the ladder flat part): outright kill at any health
	;   0 < E <= 0.00599      ladder: one roll of the rung chance; a roll that comes up kills outright, a spared man
	;                           loses 150 x chance HP. Kill rule, owner 2026-11-30: the core and the rungs "need to kill
	;                           any infantry at any health".
	; One shared rung table for all rounds: the stuff condition reads the launcher, not the ammo, for gun and mortar
	; shells (eBullet.cpp Detonate, eIA_If.cpp stuff), so a per-round group tag cannot be read; each round sets its own
	; core edge and ladder end instead (flib.js, fbuild.js). Guards keep the old path: dead, in a vehicle or building,
	; impregnable. Not run in the game [T].
	{on "blast_f"
		{if dead	{call "blast_hit_main"}	; guard: as before the rework
			else linked	{call "blast_hit_main"}	; guard: in a vehicle or a building, as before
			else impregnable	{call "blast_hit_main"}	; guard: mission units that cannot be harmed, as before
			else min_energy 0.006001	("robz_blast_f_w2")	; strong layer: W2 (51.1 a)
			else min_energy 0.00599	{call "blast_f_core"}	; core band
			else	{call "blast_f_ladder"}	; ladder band
		}
	}
	; one roll per man per burst: the lock lasts 0.05 s, the layers of one shell reach a man in the same tick; a
	; second shell that bursts at the same distance inside 0.05 s is merged into the first and gets no roll [T]
	{on "blast_f_lock_on"
		{tags add "blast_f_lock"}
		{delay 0.05 {tags remove "blast_f_lock"}}
		{if user_control {con "ROBZ-ALERT robz_blast_f_player: a player-controlled man took the F ladder path; the outright kill and the spare damage are untested there, in human.inc blast_f_lock_on"}}	; ALERT robz_blast_f_player (2026-11-30, notes/robz-script-alerts.md): one test per roll
	}
	{on "blast_f_locked"	; ALERT robz_blast_f_two_ladder (2026-11-30, notes/robz-script-alerts.md): a second core or ladder event on the same man inside the lock: the ramp fringe of a strong layer, or two shells at the same instant; no roll
		{con "ROBZ-ALERT robz_blast_f_two_ladder: a second ladder-band blast reached a man inside the per-burst lock and was dropped, in human.inc blast_f_locked"}
	}
	{on "blast_f_core"
		{if tagged "blast_f_lock"	{call "blast_f_locked"}
			else	{call "blast_f_lock_on"} {call "blast_f_kill"}
		}
	}
	{on "blast_f_ladder"
		{if tagged "blast_f_lock"	{call "blast_f_locked"}
			else	{call "blast_f_lock_on"} {call "blast_f_flags"} {call "blast_f_rungs"}
		}
	}
	{on "blast_f_flags"	; kill flags as blast_hit_main sets them
		{kill_flags reset}
		{if hit_side front	{kill_flags front}
			else hit_side back	{kill_flags back}
			else			{kill_flags front back}
		}
		{kill_flags blast}
	}
	; outright kill (8.6.1 K1): health_damage keeps the friendly-fire test and the kill credit of the burst
	{on "blast_f_kill"
		{call "blast_f_flags"}
		("health_damage" c(100000))
		{delay 0.1 {if not dead {if not senseless {con "ROBZ-ALERT robz_blast_f_core_alive: a man is alive 0.1 s after an F core kill or a rung roll that came up, in human.inc blast_f_kill"}}}}	; ALERT robz_blast_f_core_alive (2026-11-30, notes/robz-script-alerts.md): one timer per kill; a knocked-out hero (senseless) does not count
	}
	; a spared man: the bleed roll of blast_hit_main, once per burst
	{on "blast_f_spared"
		{call "bleed_quiet_reset"}
		{if rand 0.1
			{tags add "human_bleeding"}
			{call "bleeding"}
		}
		{call "robz_kd_roll"}	; 2026-12-03 owner: "Integrate the knock down chance from blast we factored in" (knockdown_v1.js): the knock down roll of a spared man, once per burst (the lock of blast_f_core and blast_f_ladder)
	}
	; ==== KNOCK DOWN v1 2026-12-03 (knockdown_v1.js) =====================================================================
	; owner: "Integrate the knock down chance from blast we factored in. It can become a universal knock down, specific or both. Also see if percentage of variable health current health vs max can be used to cause knock down."
	; ==== KNOCK DOWN v3 2026-12-03 (knockdown_v3.js) (rebuilt by knockdown_v3.js; edit the script, not this block) ==========
	; owner: "I would use the 1-2 psi rule and make an equivalent to the energy. It should only apply to those running or injured. Those standing take it at 3/4. Those in cover, crouching, laying, or otherwise take it at 1/3 range."
	; Rule [I]: Kinney-Graham, surface burst: 2 psi at 9.7 x W^(1/3) m, 1 psi at 16.4 x W^(1/3) m (W kg TNT). Range
	; by class: running or injured 1, standing 3/4, lying or other 1/3. Each edge is turned into the ladder share
	; x = (r - c) / (rz - c) (ladder energy E = 0.006 x (1 - x), linear from the core edge c to the ladder end rz,
	; flib.js), median over the rounds of 0.5 kg filler and up (spread about +-0.05 in x); the handler cannot read the
	; round because stuff reads the launcher (edamageblastwave.cpp:317-319), so one table serves all rounds.
	; Chance: 0.80 inside 2 psi, then 0.60 0.45 0.30 0.20 0.10 in five equal steps to the 1 psi edge, none past it.
	; Running: x 0.37 / 0.79 (76 mm 8.2 / 14.2 m, 105 mm 13.5 / 22.6 m); walking x 0.27 / 0.66 (76 mm 6.8 / 12.3 m);
	; standing x 0.20 / 0.53 (76 mm 5.8 / 10.5 m). These are for a standing upright man; posture is left to the engine.
	; Owner 2026-12-03: "one scale". The engine shrinks the blast for kneeling, lying and cover men by the factor of
	; set/difficulty (GetShieldFactor, edamageblastwave.cpp:368-389, used at :177 as GetDamageAt(factor x distance)),
	; so the lying or other class (1/3 range) is removed: it counted lying twice. Factors: posture_v1.js.
	; Owner 2026-12-03: "adjust to the running speed actual. Add a halfway point. For those walking between running and
	; walking": running above 10 km/h, walking above 5 km/h (human.ext Run block);
	; crouching and cover "keep them as standing" (the engine factor still applies to them).
	; Small rounds 20-57 mm roll on the same table; the v2 marker files were removed again (owner 2026-12-03: "remove them").
	; Classes: swimming -> no roll; velocity above 10 km/h -> running; tag human_bleeding or the health probe
	; (40 HP or less) -> injured; velocity above 5 km/h -> walking; else standing. Crouching and cover cannot be read (no condition): they count as
	; standing. Knock down = knock_down: {knockdown 12 3}, 9-15 s senseless, weapon and grenades kept, a rocket
	; launcher or other held item dropped, unseated (eIA_Actor.cpp:650-665, eHuman.cpp:186-209, 351-372) [V code].
	; Not run in the game [T].
	{on "robz_kd_roll"	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): picks the class of a spared man, once per burst
		{if dead	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): killed by the spared damage, no roll
			else senseless	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): already down
			else stuff "throwable"	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): hand grenades: 1-2 psi of a hand grenade lies at or inside the F core, no roll
			else swimming	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): swimming, no roll (owner 2026-12-03 "one scale": no range class; knock_down in water is not wanted)
			else velocity 10	{call "robz_kd_b_run"}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): running, full range
			else tagged "human_bleeding"	{call "robz_kd_b_injured"}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): injured (bleeding), full range
			else	("robz_kd_health") {if tagged "robz_kd_lowhp" {tags remove "robz_kd_lowhp"} {call "robz_kd_b_injured"} else velocity 5 {call "robz_kd_b_walk"} else {call "robz_kd_b_stand"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): injured (40 HP or less) full range, else walking 7/8, else standing 3/4 range
		}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js)
	}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js)
	{on "robz_kd_b_run"	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): class running (full range), band x 0-0.79
		{if min_energy 0.00378	{if rand 0.80 {con "ROBZ-TEST robz_knockdown: class running (full range), inside 2 psi, ladder E 0.00378-0.00599 (x 0.00-0.37), chance 0.80"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.00-0.37 chance 0.80
			else min_energy 0.003276	{if rand 0.60 {con "ROBZ-TEST robz_knockdown: class running (full range), 2-1 psi step 1, ladder E 0.003276-0.00378 (x 0.37-0.45), chance 0.60"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.37-0.45 chance 0.60
			else min_energy 0.002772	{if rand 0.45 {con "ROBZ-TEST robz_knockdown: class running (full range), 2-1 psi step 2, ladder E 0.002772-0.003276 (x 0.45-0.54), chance 0.45"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.45-0.54 chance 0.45
			else min_energy 0.002268	{if rand 0.30 {con "ROBZ-TEST robz_knockdown: class running (full range), 2-1 psi step 3, ladder E 0.002268-0.002772 (x 0.54-0.62), chance 0.30"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.54-0.62 chance 0.30
			else min_energy 0.001764	{if rand 0.20 {con "ROBZ-TEST robz_knockdown: class running (full range), 2-1 psi step 4, ladder E 0.001764-0.002268 (x 0.62-0.71), chance 0.20"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.62-0.71 chance 0.20
			else min_energy 0.00126	{if rand 0.10 {con "ROBZ-TEST robz_knockdown: class running (full range), 2-1 psi step 5, ladder E 0.00126-0.001764 (x 0.71-0.79), chance 0.10"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.71-0.79 chance 0.10
		}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): past x 0.79 (1 psi edge of the class) no knock down
	}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js)
	{on "robz_kd_b_injured"	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): class injured (full range), band x 0-0.79
		{if min_energy 0.00378	{if rand 0.80 {con "ROBZ-TEST robz_knockdown: class injured (full range), inside 2 psi, ladder E 0.00378-0.00599 (x 0.00-0.37), chance 0.80"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.00-0.37 chance 0.80
			else min_energy 0.003276	{if rand 0.60 {con "ROBZ-TEST robz_knockdown: class injured (full range), 2-1 psi step 1, ladder E 0.003276-0.00378 (x 0.37-0.45), chance 0.60"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.37-0.45 chance 0.60
			else min_energy 0.002772	{if rand 0.45 {con "ROBZ-TEST robz_knockdown: class injured (full range), 2-1 psi step 2, ladder E 0.002772-0.003276 (x 0.45-0.54), chance 0.45"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.45-0.54 chance 0.45
			else min_energy 0.002268	{if rand 0.30 {con "ROBZ-TEST robz_knockdown: class injured (full range), 2-1 psi step 3, ladder E 0.002268-0.002772 (x 0.54-0.62), chance 0.30"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.54-0.62 chance 0.30
			else min_energy 0.001764	{if rand 0.20 {con "ROBZ-TEST robz_knockdown: class injured (full range), 2-1 psi step 4, ladder E 0.001764-0.002268 (x 0.62-0.71), chance 0.20"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.62-0.71 chance 0.20
			else min_energy 0.00126	{if rand 0.10 {con "ROBZ-TEST robz_knockdown: class injured (full range), 2-1 psi step 5, ladder E 0.00126-0.001764 (x 0.71-0.79), chance 0.10"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.71-0.79 chance 0.10
		}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): past x 0.79 (1 psi edge of the class) no knock down
	}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js)
	{on "robz_kd_b_walk"	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): class walking (7/8 range), band x 0-0.66
		{if min_energy 0.00438	{if rand 0.80 {con "ROBZ-TEST robz_knockdown: class walking (7/8 range), inside 2 psi, ladder E 0.00438-0.00599 (x 0.00-0.27), chance 0.80"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.00-0.27 chance 0.80
			else min_energy 0.003912	{if rand 0.60 {con "ROBZ-TEST robz_knockdown: class walking (7/8 range), 2-1 psi step 1, ladder E 0.003912-0.00438 (x 0.27-0.35), chance 0.60"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.27-0.35 chance 0.60
			else min_energy 0.003444	{if rand 0.45 {con "ROBZ-TEST robz_knockdown: class walking (7/8 range), 2-1 psi step 2, ladder E 0.003444-0.003912 (x 0.35-0.43), chance 0.45"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.35-0.43 chance 0.45
			else min_energy 0.002976	{if rand 0.30 {con "ROBZ-TEST robz_knockdown: class walking (7/8 range), 2-1 psi step 3, ladder E 0.002976-0.003444 (x 0.43-0.50), chance 0.30"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.43-0.50 chance 0.30
			else min_energy 0.002508	{if rand 0.20 {con "ROBZ-TEST robz_knockdown: class walking (7/8 range), 2-1 psi step 4, ladder E 0.002508-0.002976 (x 0.50-0.58), chance 0.20"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.50-0.58 chance 0.20
			else min_energy 0.00204	{if rand 0.10 {con "ROBZ-TEST robz_knockdown: class walking (7/8 range), 2-1 psi step 5, ladder E 0.00204-0.002508 (x 0.58-0.66), chance 0.10"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.58-0.66 chance 0.10
		}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): past x 0.66 (1 psi edge of the class) no knock down
	}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js)
	{on "robz_kd_b_stand"	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): class standing (3/4 range), band x 0-0.53
		{if min_energy 0.0048	{if rand 0.80 {con "ROBZ-TEST robz_knockdown: class standing (3/4 range), inside 2 psi, ladder E 0.0048-0.00599 (x 0.00-0.20), chance 0.80"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.00-0.20 chance 0.80
			else min_energy 0.004404	{if rand 0.60 {con "ROBZ-TEST robz_knockdown: class standing (3/4 range), 2-1 psi step 1, ladder E 0.004404-0.0048 (x 0.20-0.27), chance 0.60"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.20-0.27 chance 0.60
			else min_energy 0.004008	{if rand 0.45 {con "ROBZ-TEST robz_knockdown: class standing (3/4 range), 2-1 psi step 2, ladder E 0.004008-0.004404 (x 0.27-0.33), chance 0.45"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.27-0.33 chance 0.45
			else min_energy 0.003612	{if rand 0.30 {con "ROBZ-TEST robz_knockdown: class standing (3/4 range), 2-1 psi step 3, ladder E 0.003612-0.004008 (x 0.33-0.40), chance 0.30"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.33-0.40 chance 0.30
			else min_energy 0.003216	{if rand 0.20 {con "ROBZ-TEST robz_knockdown: class standing (3/4 range), 2-1 psi step 4, ladder E 0.003216-0.003612 (x 0.40-0.46), chance 0.20"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.40-0.46 chance 0.20
			else min_energy 0.00282	{if rand 0.10 {con "ROBZ-TEST robz_knockdown: class standing (3/4 range), 2-1 psi step 5, ladder E 0.00282-0.003216 (x 0.46-0.53), chance 0.10"} {call "robz_kd_do"}}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): x 0.46-0.53 chance 0.10
		}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): past x 0.53 (1 psi edge of the class) no knock down
	}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js)
	{on "robz_kd_heavy"	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): stub, the v1 heavy far band is dropped (1 psi lies inside every ladder); the W2 define still calls it on tag robz_kd_far
		{tags remove "robz_kd_far"} {con "ROBZ-ALERT robz_kd_heavy_stale: the dropped heavy far band was called (tag robz_kd_far set by something), no roll, in human.inc robz_kd_heavy"}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js): ALERT robz_kd_heavy_stale
	}	; 2026-12-03 owner: "I would use the 1-2 psi rule and make an equivalent to the energy" (knockdown_v3.js)
	{on "robz_kd_low"	; 2026-12-03 owner: "Integrate the knock down chance from blast we factored in" (knockdown_v1.js): killed slot of the health probe: current health 40 or less
		{tags add "robz_kd_lowhp"}	; 2026-12-03 owner: "Integrate the knock down chance from blast we factored in" (knockdown_v1.js)
		{con "ROBZ-TEST robz_kd_lowhp: health probe found 40 HP or less on a man in the knock down band"}	; 2026-12-03 owner: "Integrate the knock down chance from blast we factored in" (knockdown_v1.js)
	}	; 2026-12-03 owner: "Integrate the knock down chance from blast we factored in" (knockdown_v1.js)
	{on "robz_kd_do"	; 2026-12-03 owner: "Integrate the knock down chance from blast we factored in" (knockdown_v1.js): the knock down, through the existing handler
		{if not dead {if not senseless {call "knock_down"} {delay 0.1 {if not dead {if not senseless {if not water_level -0.1 {con "ROBZ-ALERT robz_kd_not_down: a man was not down 0.1 s after a knock down from blast (not dead, not senseless, not in water), in human.inc robz_kd_do"}}}}}}}	; 2026-12-03 owner: "Integrate the knock down chance from blast we factored in" (knockdown_v1.js): ALERT robz_kd_not_down
	}	; 2026-12-03 owner: "Integrate the knock down chance from blast we factored in" (knockdown_v1.js)
	; 32 rungs, E0 0.006, from flib.js (shared table, 2026-11-30); chance = band mean of the shared F-long curve
	{on "blast_f_rungs"
		{if min_energy 0.0056265	; rungs 1-8
				{if min_energy 0.0059835	{if rand 0.983 {call "blast_f_kill"} else ("health_damage" c(147)) {call "blast_f_spared"}}	; rung 1: E 0.0059835-0.006, chance 0.983, spared 147 HP
				else min_energy 0.0059505	{if rand 0.953 {call "blast_f_kill"} else ("health_damage" c(143)) {call "blast_f_spared"}}	; rung 2: E 0.0059505-0.0059835, chance 0.953, spared 143 HP
				else min_energy 0.0059115	{if rand 0.922 {call "blast_f_kill"} else ("health_damage" c(138)) {call "blast_f_spared"}}	; rung 3: E 0.0059115-0.0059505, chance 0.922, spared 138 HP
				else min_energy 0.0058635	{if rand 0.891 {call "blast_f_kill"} else ("health_damage" c(134)) {call "blast_f_spared"}}	; rung 4: E 0.0058635-0.0059115, chance 0.891, spared 134 HP
				else min_energy 0.0058125	{if rand 0.859 {call "blast_f_kill"} else ("health_damage" c(129)) {call "blast_f_spared"}}	; rung 5: E 0.0058125-0.0058635, chance 0.859, spared 129 HP
				else min_energy 0.0057555	{if rand 0.829 {call "blast_f_kill"} else ("health_damage" c(124)) {call "blast_f_spared"}}	; rung 6: E 0.0057555-0.0058125, chance 0.829, spared 124 HP
				else min_energy 0.0056925	{if rand 0.797 {call "blast_f_kill"} else ("health_damage" c(120)) {call "blast_f_spared"}}	; rung 7: E 0.0056925-0.0057555, chance 0.797, spared 120 HP
				else min_energy 0.0056265	{if rand 0.765 {call "blast_f_kill"} else ("health_damage" c(115)) {call "blast_f_spared"}}	; rung 8: E 0.0056265-0.0056925, chance 0.765, spared 115 HP
			}
		else min_energy 0.0049575	; rungs 9-16
				{if min_energy 0.0055575	{if rand 0.734 {call "blast_f_kill"} else ("health_damage" c(110)) {call "blast_f_spared"}}	; rung 9: E 0.0055575-0.0056265, chance 0.734, spared 110 HP
				else min_energy 0.0054855	{if rand 0.703 {call "blast_f_kill"} else ("health_damage" c(105)) {call "blast_f_spared"}}	; rung 10: E 0.0054855-0.0055575, chance 0.703, spared 105 HP
				else min_energy 0.0054075	{if rand 0.672 {call "blast_f_kill"} else ("health_damage" c(101)) {call "blast_f_spared"}}	; rung 11: E 0.0054075-0.0054855, chance 0.672, spared 101 HP
				else min_energy 0.0053265	{if rand 0.641 {call "blast_f_kill"} else ("health_damage" c(96)) {call "blast_f_spared"}}	; rung 12: E 0.0053265-0.0054075, chance 0.641, spared 96 HP
				else min_energy 0.0052425	{if rand 0.610 {call "blast_f_kill"} else ("health_damage" c(92)) {call "blast_f_spared"}}	; rung 13: E 0.0052425-0.0053265, chance 0.610, spared 92 HP
				else min_energy 0.0051525	{if rand 0.579 {call "blast_f_kill"} else ("health_damage" c(87)) {call "blast_f_spared"}}	; rung 14: E 0.0051525-0.0052425, chance 0.579, spared 87 HP
				else min_energy 0.0050565	{if rand 0.547 {call "blast_f_kill"} else ("health_damage" c(82)) {call "blast_f_spared"}}	; rung 15: E 0.0050565-0.0051525, chance 0.547, spared 82 HP
				else min_energy 0.0049575	{if rand 0.516 {call "blast_f_kill"} else ("health_damage" c(77)) {call "blast_f_spared"}}	; rung 16: E 0.0049575-0.0050565, chance 0.516, spared 77 HP
			}
		else min_energy 0.0038925	; rungs 17-24
				{if min_energy 0.0048525	{if rand 0.484 {call "blast_f_kill"} else ("health_damage" c(73)) {call "blast_f_spared"}}	; rung 17: E 0.0048525-0.0049575, chance 0.484, spared 73 HP
				else min_energy 0.0047415	{if rand 0.453 {call "blast_f_kill"} else ("health_damage" c(68)) {call "blast_f_spared"}}	; rung 18: E 0.0047415-0.0048525, chance 0.453, spared 68 HP
				else min_energy 0.0046245	{if rand 0.422 {call "blast_f_kill"} else ("health_damage" c(63)) {call "blast_f_spared"}}	; rung 19: E 0.0046245-0.0047415, chance 0.422, spared 63 HP
				else min_energy 0.0044985	{if rand 0.391 {call "blast_f_kill"} else ("health_damage" c(59)) {call "blast_f_spared"}}	; rung 20: E 0.0044985-0.0046245, chance 0.391, spared 59 HP
				else min_energy 0.0043665	{if rand 0.360 {call "blast_f_kill"} else ("health_damage" c(54)) {call "blast_f_spared"}}	; rung 21: E 0.0043665-0.0044985, chance 0.360, spared 54 HP
				else min_energy 0.0042195	{if rand 0.329 {call "blast_f_kill"} else ("health_damage" c(49)) {call "blast_f_spared"}}	; rung 22: E 0.0042195-0.0043665, chance 0.329, spared 49 HP
				else min_energy 0.0040635	{if rand 0.297 {call "blast_f_kill"} else ("health_damage" c(45)) {call "blast_f_spared"}}	; rung 23: E 0.0040635-0.0042195, chance 0.297, spared 45 HP
				else min_energy 0.0038925	{if rand 0.266 {call "blast_f_kill"} else ("health_damage" c(40)) {call "blast_f_spared"}}	; rung 24: E 0.0038925-0.0040635, chance 0.266, spared 40 HP
			}
		else min_energy 0	; rungs 25-32
				{if min_energy 0.0037005	{if rand 0.235 {call "blast_f_kill"} else ("health_damage" c(35)) {call "blast_f_spared"}}	; rung 25: E 0.0037005-0.0038925, chance 0.235, spared 35 HP
				else min_energy 0.0034845	{if rand 0.204 {call "blast_f_kill"} else ("health_damage" c(31)) {call "blast_f_spared"}}	; rung 26: E 0.0034845-0.0037005, chance 0.204, spared 31 HP
				else min_energy 0.0032355	{if rand 0.172 {call "blast_f_kill"} else ("health_damage" c(26)) {call "blast_f_spared"}}	; rung 27: E 0.0032355-0.0034845, chance 0.172, spared 26 HP
				else min_energy 0.0029385	{if rand 0.141 {call "blast_f_kill"} else ("health_damage" c(21)) {call "blast_f_spared"}}	; rung 28: E 0.0029385-0.0032355, chance 0.141, spared 21 HP
				else min_energy 0.0025695	{if rand 0.110 {call "blast_f_kill"} else ("health_damage" c(17)) {call "blast_f_spared"}}	; rung 29: E 0.0025695-0.0029385, chance 0.110, spared 17 HP
				else min_energy 0.0020745	{if rand 0.078 {call "blast_f_kill"} else ("health_damage" c(12)) {call "blast_f_spared"}}	; rung 30: E 0.0020745-0.0025695, chance 0.078, spared 12 HP
				else min_energy 0.0012795	{if rand 0.046 {call "blast_f_kill"} else ("health_damage" c(7)) {call "blast_f_spared"}}	; rung 31: E 0.0012795-0.0020745, chance 0.046, spared 7 HP
				else min_energy 0	{if rand 0.019 {call "blast_f_kill"} else ("health_damage" c(3)) {call "blast_f_spared"}}	; rung 32: E 0.-0.0012795, chance 0.019, spared 3 HP
			}
		else	; ALERT robz_blast_f_band_gap (2026-11-30, notes/robz-script-alerts.md): no rung holds the energy; free (final else)
			{con "ROBZ-ALERT robz_blast_f_band_gap: a ladder-band blast matched no rung, in human.inc blast_f_rungs"}
		}
	}
	{on "blast_hit_main"	; was {on blast_hit overload}; now called by the dispatcher above (canister build 2026-11-29)
		{call "bleed_quiet_reset"}	; bleedfix-20261128: a blast hit restarts the bleeding quiet time
		{if rand 0.1
			{tags add "human_bleeding"}
			{call "bleeding"}
		}
		{if min_energy 0.99
			("health_damage" c(300))
			else min_energy 0.79
			("health_damage" c(250))
			else min_energy 0.59
			("health_damage" c(200))
		}
		{if stuff "kamikaze"
			{take_off "body"
				{impulse up 1 1 dir 1 1}
			}
			{blastwave c4 2 r0 3 r1 4 offset 0 0 0}
			{call "die"}
			("health_damage" c(250))
			{con "kamikaze"}
		}
		{if min_energy 3.5
			{call "explosion_fg"}
		}

		{kill_flags reset}
		{if hit_side front	{kill_flags front}
			else hit_side back	{kill_flags back}
			else				{kill_flags front back}
		}
		{kill_flags blast}

		{health_damage_blast
			{effects	"hit-scream"
				"hit-light" "hit-heavy"
				"die" "hit-explosion"
				"throw-off" "throw-off-and-die"
			}
			{table {0.5 0.5} {2 1} {10 3} {24 6}}
		}
	}
	{on "die_throw_high"
		{set "die_after_throw" 1}
		{spawn "ground_blood_big"}
		{if rand 0.15 {spawn "ground_blood01"}}
		{if rand 0.1 {spawn "ground_blood02"}}
		{if rand 0.2 {spawn "ground_blood03"}}
		{call "die_scream"}
		{call "throw_high"}
	}

	{on "hit-scream"
		{if not "talk"
			{set "talk" 1}
			{talk "injuring"}
			{delay 10 2
				{set "talk" 0}
			}
		}
	}

	{on "hit-light"
		{if not dead{if rand 0.03 {knockdown 2 1}}}
		{if rand 0.65 {spawn "bloodspark_small01"}}
		{if rand 0.55 {spawn "bloodspark_small02"}}
		{if rand 0.4 {spawn "bloodsparks01"}}
		{if rand 0.2 {spawn "bloodsparks02"}}
		{if rand 0.1 {spawn "ground_blood_big"}}
		{if rand 0.1 {spawn "ground_blood01"}}
		{if rand 0.1 {spawn "ground_blood02"}}
		{if rand 0.2 {spawn "ground_blood03"}}
		{if rand 0.1 {spawn "mainspark_small03"}}
	}

	{on "hit-heavy"
		{if not dead
		;{if stuff "shell apcr" {if rand 0.35 {call "explosion"}}
		;else
		;{if stuff "shell ap" {if rand 0.2 {call "explosion"}}
		;else
		;{if stuff "fg_medium" {if rand 0.35 {call "explosion"}}
		;else
		;{if stuff "fg_heavy" {if rand 0.5 {call "explosion"}}
		;else
		;{if stuff "dynamite" {if rand 0.65 {call "explosion"}}
		;else
		;{if stuff "shell fg" {if rand 0.25 {call "explosion"}}
		;else
		;{if stuff "apcr" {if rand 0.4 {call "explosion"}}
		;else
		;{if stuff "ap" {if rand 0.25 {call "explosion"}}
		;else
		;{if stuff "fg" {if rand 0.2 {call "explosion"}}
		;else
		;	{if rand 0.05 {knockdown 2 1}}
		;            }}}
		;            }}}
		;            }}}
		}
		{if rand 0.7 {spawn "bloodspark_small01"}}
		{if rand 0.65 {spawn "bloodspark_small02"}}
		{if rand 0.55 {spawn "bloodsparks01"}}
		{if rand 0.5 {spawn "bloodsparks02"}}
		{if rand 0.1 {spawn "ground_blood_big"}}
		{if rand 0.2 {spawn "ground_blood01"}}
		{if rand 0.3 {spawn "ground_blood02"}}
		{if rand 0.2 {spawn "ground_blood03"}}
		{if rand 0.2 {spawn "mainspark_small03"}}
	}
	{on "hit-explosion"
		{if tagged "no_explosion"
			{call "die"}
			else
			{call "die_scream"}
		;{call "explosion"}
		}
	}
	{on "throw-off"
		{set "die_after_throw" 0}
		{call "throw_high"}
	}
	{on "throw-off-and-die"
		{set "die_after_throw" 1}
		{call "die_scream"}
		{call "throw_high"}
	}

	{on "hit"
		{call "hit-scream"}
	}
	{on "damage"
		{if rand 0.1 {spawn "ground_blood01"}}
		{if rand 0.1 {spawn "ground_blood02"}}
		{if rand 0.1 {spawn "ground_blood03"}}
		{call "hit"}
	}

	{on "throw_high"
		{if senseless
			{if not dead
				{if not user_control
					{call "die"}
				}
			}
			else
			{if not dead
				{if linked "vehicle"
					{if "die_after_throw"
						{throw_off up 1.3 0.5 dir 5.5 2 forward 4 turn 0 360 die force}
						else
						{throw_off up 1.3 0.5 dir 5.5 2 forward 4 turn 0 360 force}
					}
					else
					{if "die_after_throw"
						{throw_off up 4 0.8 dir 3.5 0.5 forward 0 0 die}
						else
						{throw_off up 4 0.8 dir 3.5 0.5 forward 0 0}
					}
				}
				else
			;{call "explosion"}
			}
		}
	}
	{on "throw_off_end"
		{if not user_control
			{health_damage_count 50
				{effects "" "hit" "damage" "die" "die"}
			}
		}
		{call "knock_down"}
	}
	{on "throw_off_end_die"
		{call "die"}
	}
	{on "throw_off_from_tower"
		{throw_off up 1 forward 2 die force}
	}
	{on "throw_off_from_ladder"
		{throw_off up 1 forward -2 die force}
	}
	{on "throw_off_from_ship"
		{throw_off up 4 dir 3 1 die force}
	}
	{on "throw_off_from_vehicle"
		{if difficulty "multiplayer"
			{throw_off up 1.3 0.5 dir 5.5 2 forward 4 turn 0 360 force die}
			else
			{if user_control
				{throw_off up 1.3 0.5 dir 5.5 2 forward 4 turn 0 360 force}
				else
				{throw_off up 1.3 0.5 dir 5 1 forward 4 turn 0 360 rnd_die 0.7 force}
			}
		}
	}
	{on "linker_simulation"
		{if effector "airborne"
			else effector "cannon"
			;			{throw_off up 2.25 0.75 forward 2.25 0.75 turn 0 360 force}
			else altitude 3
			{throw_off up 1 forward 2 die force}
		}
	}

	{on "knock_down"
		{if tagged "jam_working" {call "jam_ani_stop"}}	; jamweapon-20261128: knocked down: jam work pauses
		{if not water_level -0.1
			{knockdown 12 3}
		}
	}

	{on "die"
		{if tagged "jam_working" {call "jam_ani_stop"}}	; jamweapon-20261128: death: jam animation off
		{call "bleed_end"}	; bleedfix-20261128: death ends bleeding at once (bleed_tick also checks dead)
		{if not dead
			{spawn "bloodsparks_small"}
			{if linked
				{if linked "shipflak"
					{call "throw_off_from_ship"}
					else linked "doublecolt"
					{call "throw_off_from_ship"}
					else linked "car"
					{if place "driver"
						{throw_off up 1.6 forward 2 turn -90 die force rotate_to_dir}
						else place "commander"
						{throw_off up 1.6 forward 2 turn +90 die force rotate_to_dir}
						else
						{call "die_with_blood"}
					}
					else altitude 2
					{if boarding
						{call "throw_off_from_ladder"}
						else
						{call "throw_off_from_tower"}
					}
					else linked "cannon"
					{call "die_with_blood"}
					else
					{call "throw_off_from_vehicle"}
				}
				else
				{call "die_with_blood"}
			}
		}
	}
	{on "die_with_blood"
		{if not senseless
			{if rand 0.5 {spawn "ground_blood01"}}
			{if rand 0.3 {spawn "ground_blood02"}}
			{if rand 0.2 {spawn "ground_blood03"}}
			{if rand 0.1 {spawn "ground_blood01"}}
			{if rand 0.1 {spawn "ground_blood02"}}
		}
		{call "die_without_blood"}
	}
	{on "die_without_blood"
		;		{con "die"}
		{view pause "swim"}
		{call "die_scream"}
		{if not kill_flags blast
			{kill_flags piercing}
		}
		{die}
		;		{able collect 1}
		{delay 3
			{volumes enable contact}
		}
	;		{delay 30 {delete}}
	}
	{on "die_scream"
		{if not "die_sound"
			{set "die_sound" 1}
			{talk "death_cry"}
			{signal mandie 5}
		}
	}
	{on "die_from_knife"
		{set "die_from_knife" 1}
		{call "die"}
	}

	{on ground_hit
		{if rand 0.8 {spawn "ground_blood01"}}
		{if rand 0.7 {spawn "ground_blood02"}}
		{if rand 0.6 {spawn "ground_blood03"}}
	}

	; piece_explosion: {spawn {impulse}}
	;   %0 - {spawn}, [?]
	;   %1 - {spawn}, [?]
	;   e.g. none (not called)
	(define "piece_explosion"
		{spawn %0 %1
			{impulse	up 1 0.5 dir 8 4
				cx 0 12 cy 0 12
				fx 0 60 fy 0 60 fz 80 40
			}
		}
	)
	; piece_crush: {spawn {impulse}}
	;   %0 - {spawn}, [?]
	;   %1 - {spawn}, [?]
	;   e.g. none (not called)
	(define "piece_crush"
		{spawn %0 %1
			{impulse	up 0.1 0.1
				fx 0 7 fy 0 7 fz 0 7
			}
		}
	)
	; spawn_pieces: {if} x5
	;   %0 - {if}, [?]
	;   e.g. none (not called)
	(define "spawn_pieces"
		;left hand
		{if rand 0.2
			(%0 args "#hand00" "hand1l")
			else rand 0.2
			(%0 args "#hand01" "hand1l")
			else rand 0.2
			(%0 args "#hand02" "hand1l")
		}
		;right hand
		{if rand 0.2
			(%0 args "#hand00" "hand1r")
			else rand 0.2
			(%0 args "#hand01" "hand1r")
			else rand 0.2
			(%0 args "#hand02" "hand1r")
		}

		;left foot
		{if rand 0.3
			(%0 args "#leg00" "foot1l")
		}
		;right foot
		{if rand 0.3
			(%0 args "#leg00" "foot1r")
		}

		;head
		{if rand 0.3
			(%0 args "#head00" "head")
			else rand 0.3
			(%0 args "#head01" "head")
		}
	)
	; gore_piece_low: {spawn {impulse}}
	;   %0 - {spawn}, [?]
	;   e.g. ("gore_piece_low" args "_torse01")
	(define "gore_piece_low"
		{spawn %0 {impulse up 1 0.5 dir 1 0.1 cx 4 1 cy 4 1 rnd_dir 2 0.1}} ;8 4
	)
	; gore_piece_high: {spawn {impulse}}
	;   %0 - {spawn}, [?]
	;   e.g. ("gore_piece_high" args "_torse01")
	(define "gore_piece_high"
		{spawn %0 {impulse up 8 1 dir 8 1 cx 6 2 cy 6 2 rnd_dir 8 1 }} ;8 4
	)
	;{impulse up 4 1 dir 3 1.5 cx 5 2 cy 5 2 rnd_dir 10 0.5 no_position}
	;{impulse up 5 2.3 dir 3 1.5 cx 5 2 cy 5 2 rnd_dir 10 0.5 no_position}
	;{impulse up 4 2 dir 6 2}

	; gore_piece_rand_low: {if {spawn}}
	;   %0 - {spawn}, [?]
	;   %1 - {spawn}, [?]
	;   e.g. none literal (built by "gore_piece%0")
	(define "gore_piece_rand_low"
		{if rand 0.5 {spawn %0 {impulse up 1 0.5 dir 1 0.1 cx 4 1 cy 4 1 rnd_dir 2 0.1}} ;{impulse up 1 0.5 dir 8 4}
			else {spawn %1 {impulse up 1 0.5 dir 1 0.1 cx 4 1 cy 4 1 rnd_dir 2 0.1}}
		}
	)
	; gore_piece_rand_high: {if {spawn}}
	;   %0 - {spawn}, [?]
	;   %1 - {spawn}, [?]
	;   e.g. none literal (built by "gore_piece%0")
	(define "gore_piece_rand_high"
		{if rand 0.5 {spawn %0 {impulse up 8 0.5 dir 8 1 cx 6 2 cy 6 2 rnd_dir 8 1 }}
			else {spawn %1 {impulse up 8 0.5 dir 8 1 cx 6 2 cy 6 2 rnd_dir 8 1 }}
		}
	)
	; spawn_pieces_leg_script: {if {if}}
	;   %0 - part of the macro name called
	;   e.g. ("spawn_pieces_leg_script" args _low)
	(define "spawn_pieces_leg_script"
		{if rand 0.6
			{if rand 0.33 ("gore_piece%0" args "_foot01")
				else rand 0.33 ("gore_piece%0" args "_foot02")
				else ("gore_piece%0" args "_foot03")
			}
			{if rand 0.5 ("gore_piece_rand%0" args "_halflimb01" "_halflimb02")
				else ("gore_piece_rand%0" args "_halflimb01" "_halflimb02")("gore_piece_rand%0" args "_halflimb01" "_halflimb02")
			}
			else
			{if rand 0.25 ("gore_piece%0" args "_leg01")
				else rand 0.25 ("gore_piece%0" args "_leg02")
				else rand 0.25 ("gore_piece%0" args "_leg03")
				else ("gore_piece%0" args "_leg04")
			}
		}
	)
	; spawn_pieces_leg: calls "spawn_pieces_leg_script"
	;   e.g. ("spawn_pieces_leg")
	(define "spawn_pieces_leg" ("spawn_pieces_leg_script" args _low))
	; spawn_pieces_leg_high: calls "spawn_pieces_leg_script"
	;   e.g. ("spawn_pieces_leg_high")
	(define "spawn_pieces_leg_high" ("spawn_pieces_leg_script" args _high))

	; spawn_pieces_hand_script: {if} x2
	;   %0 - part of the macro name called
	;   e.g. ("spawn_pieces_hand_script" args _low)
	(define "spawn_pieces_hand_script"
		{if rand 0.2 ("gore_piece%0" args "_hand01")
			else rand 0.2 ("gore_piece%0" args "_hand02")
			else rand 0.2 ("gore_piece%0" args "_hand03")
			else rand 0.2 ("gore_piece%0" args "_hand04")
			else ("gore_piece%0" args "_hand05")
		}
		{if rand 0.3 ("gore_piece_rand%0" args "_halflimb01" "_halflimb02")
			else rand 0.5 ("gore_piece_rand%0" args "_halflimb01" "_halflimb02")("gore_piece_rand%0" args "_halflimb01" "_halflimb02")
		}
	)
	; spawn_pieces_hand: calls "spawn_pieces_hand_script"
	;   e.g. ("spawn_pieces_hand")
	(define "spawn_pieces_hand" ("spawn_pieces_hand_script" args _low))
	; spawn_pieces_hand_high: calls "spawn_pieces_hand_script"
	;   e.g. ("spawn_pieces_hand_high")
	(define "spawn_pieces_hand_high" ("spawn_pieces_hand_script" args _high))

	; spawn_pieces_head_script: {if}
	;   %0 - part of the macro name called
	;   e.g. ("spawn_pieces_head_script" args _low)
	(define "spawn_pieces_head_script"
		{if rand 0.2 ("gore_piece%0" args "_head01")
			else rand 0.2 ("gore_piece%0" args "_head02")
			else rand 0.2 ("gore_piece%0" args "_head03")
			else rand 0.2 ("gore_piece%0" args "_head04")
			else ("gore_piece%0" args "_head05")
		}
	)
	; spawn_pieces_head: calls "spawn_pieces_head_script"
	;   e.g. ("spawn_pieces_head")
	(define "spawn_pieces_head" ("spawn_pieces_head_script" args _low))
	; spawn_pieces_head_high: calls "spawn_pieces_head_script"
	;   e.g. ("spawn_pieces_head_high")
	(define "spawn_pieces_head_high" ("spawn_pieces_head_script" args _high))

	; spawn_pieces_gore_script: {if {if}}
	;   %0 - part of the macro name called
	;   e.g. ("spawn_pieces_gore_script" args _low)
	(define "spawn_pieces_gore_script"
		{if rand 0.6
			{if rand 0.11 ("gore_piece%0" args "_guts01")
				else rand 0.11 ("gore_piece%0" args "_guts01a")
				else rand 0.11 ("gore_piece%0" args "_guts01b")
				else rand 0.11 ("gore_piece%0" args "_guts02")
				else rand 0.11 ("gore_piece%0" args "_guts02a")
				else rand 0.11 ("gore_piece%0" args "_guts02b")
				else rand 0.11 ("gore_piece%0" args "_guts03")
				else rand 0.11 ("gore_piece%0" args "_guts03a")
				else ("gore_piece%0" args "_guts03b")
			}
			else
			{if rand 0.33 ("gore_piece%0" args "_sguts01")
				else rand 0.33 ("gore_piece%0" args "_sguts02")
				else ("gore_piece%0" args "_sguts03")
			}
		}
	)
	; spawn_pieces_gore: calls "spawn_pieces_gore_script"
	;   e.g. ("spawn_pieces_gore")
	(define "spawn_pieces_gore" ("spawn_pieces_gore_script" args _low))
	; spawn_pieces_gore_high: calls "spawn_pieces_gore_script"
	;   e.g. ("spawn_pieces_gore_high")
	(define "spawn_pieces_gore_high" ("spawn_pieces_gore_script" args _high))

	{on "explosion"
		{if personage
			{call "die"}
			else
			{spawn "bloodsparks_big"}
			{call "delete"}

			;{if rand 0.15 ;full, no head
			;	{if rand 0.33 ("gore_piece" args "_full01")
			;	else rand 0.33 ("gore_piece" args "_full02")
			;	else ("gore_piece" args "_full03")
			;	}
			;	("spawn_pieces_head")
			;else rand 0.35 ;full, no legs
			;	{if rand 0.16 ("gore_piece" args "_corp01")
			;	else rand 0.16 ("gore_piece" args "_corp02")
			;	else rand 0.16 ("gore_piece" args "_corp03")
			;	else rand 0.16 ("gore_piece" args "_xlcorp01")
			;	else rand 0.16 ("gore_piece" args "_xlcorp02")
			;	else ("gore_piece" args "_xlcorp03")
			;	}
			;	("spawn_pieces_leg")("spawn_pieces_leg")
			;else ;torso, no limbs

			{if not "exploded"
				{set "exploded" 1}
				{if rand 0.33 ("gore_piece_low" args "_torse01")
					else rand 0.33 ("gore_piece_low" args "_torse02")
					else ("gore_piece_low" args "_torse03")
				}
				{if rand 0.4
					{if rand 0.33 ("gore_piece_low" args "_lowtor01")
						else rand 0.33 ("gore_piece_low" args "_lowtor02")
						else ("gore_piece_low" args "_lowtor03")
					}
					{if rand 0.2 ("spawn_pieces_gore")}
					{if rand 0.2 ("spawn_pieces_gore")}
					else
					{if rand 0.3("spawn_pieces_leg")}
					{if rand 0.3("spawn_pieces_leg")}
					{if rand 0.2 ("spawn_pieces_gore")}
					{if rand 0.2 ("spawn_pieces_gore")}
				}
				{if rand 0.3("spawn_pieces_hand")}
				{if rand 0.3("spawn_pieces_hand")}
				{if rand 0.3("spawn_pieces_head")}
				{if rand 0.2 ("spawn_pieces_gore")}
				{if rand 0.2 ("spawn_pieces_gore")}
				{if rand 0.2 ("spawn_pieces_gore")}
			}
		;}
		}
	}
	{on "explosion_fg"
		{if personage
			{call "die"}
			else
			{spawn "blood_hit"}
			{call "delete"}
			{if not "exploded"
				{set "exploded" 1}
				{if rand 0.33 ("gore_piece_high" args "_torse01")
					else rand 0.33 ("gore_piece_high" args "_torse02")
					else ("gore_piece_high" args "_torse03")
				}
				{if rand 0.4
					{if rand 0.33 ("gore_piece_high" args "_lowtor01")
						else rand 0.33 ("gore_piece_high" args "_lowtor02")
						else ("gore_piece_high" args "_lowtor03")
					}
					{if rand 0.2 ("spawn_pieces_gore_high")}
					{if rand 0.2 ("spawn_pieces_gore_high")}
					else
					{if rand 0.3("spawn_pieces_leg_high")}
					{if rand 0.3("spawn_pieces_leg_high")}
					{if rand 0.2 ("spawn_pieces_gore_high")}
					{if rand 0.2 ("spawn_pieces_gore_high")}
				}
				{if rand 0.3("spawn_pieces_hand_high")}
				{if rand 0.3("spawn_pieces_hand_high")}
				{if rand 0.3("spawn_pieces_head_high")}
				{if rand 0.2 ("spawn_pieces_gore_high")}
				{if rand 0.2 ("spawn_pieces_gore_high")}
				{if rand 0.2 ("spawn_pieces_gore_high")}
			}
		}
	}

	{on "crush"
		{if personage
			{call "die"}
			else
			;("spawn_pieces" args "piece_crush")
			{call "explosion"}
		}
	}
	{on "delete"
		{if not dead
			{stat_notify die}
		}
		{delete}
	}
	{on "burn_volume"
		{if volume "body"
			{call "_burn"}
		}
	}
	{on "_burn"
		{if not burned
			{able "burning" 1}
			{able select 0}
			("try_get_off" args 1.0)
			("try_get_off" args 2.0)
			("try_get_off" args 3.0)
			("try_get_off" args 4.0)
			("try_get_off" args 5.0)
			{tex_morph "burned" 10}
			{call "add_burn_fx"}
			{view start "burn_fire"}
			{delay_effect 0.5 0.2 "burn_scream"}
			{delay 6 2 "burn_die"
				{able "burning" 0}
				{kill_flags reset}
				{kill_flags piercing}
				{if not dead
					{able personage 0}
					{call "die"}
				}
				{view stop "burn_fire"}
				{if terrain_fx "puddle"
					{call "stop_burn"}
					else
					{add_view "smoke_dead_small1" "burn_fire_b" 	"body"}
					{add_view "smoke_dead_small1" "burn_fire_hl"	"hand1l"}
					{add_view "smoke_dead_small1" "burn_fire_hr"	"hand1r"}
					{add_view "smoke_dead_small1" "burn_fire_fl"	"foot2l"}
					{add_view "smoke_dead_small1" "burn_fire_fr"	"foot2r"}
					{view start "burn_fire_b"}
					{view start "burn_fire_hl"}
					{view start "burn_fire_hr"}
					{view start "burn_fire_fl"}
					{view start "burn_fire_fr"}
					{delay 7.5 1.5	{view stop "burn_fire_b"}}
					{delay 3.5 2.0	{view stop "burn_fire_hl"}}
					{delay 3.8 1.5	{view stop "burn_fire_hr"}}
					{delay 4.3 1.5	{view stop "burn_fire_fl"}}
					{delay 4.5 1.5	{view stop "burn_fire_fr"}}
				}
			}
			{burn time 17} ; total burn time
		}
	}
	{on "add_burn_fx"
		{add_view "smoke_dead_small" "burn_fire"	"body"}
		{add_view "smoke_dead_small" "burn_fire"	"hand1l"}
		{add_view "smoke_dead_small" "burn_fire"	"hand1r"}
		{add_view "smoke_dead_small" "burn_fire"	"foot2l"}
		{add_view "smoke_dead_small" "burn_fire"	"foot2r"}
	}
	{on "burn_scream"
		{if not dead
			{if not senseless
				{if not "quench"
					{talk "death_cry"}
					;					{start_sound "human/die"}
					{delay_effect 1.2 0.5 "burn_scream"}
					else
					{kill_delay "burn_die"}
					{view stop "burn_fire"}
					{set "quench" 0}
					{able "burning" 0}
				}
			}
		}
	}
	{on "smoke"
		{smoke}
	}
	{on "smoking"
		;		{con "smoke start"}
		{view start "smoke"}
		{delay 0.3 0.1
			{view pause "smoke"}
		;			{con "smoke end"}
		}
	}

	;SONNE2 JAM BEGIN;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;MAIN_MENU BEGIN ;to change jam ratio for different weapon types such as smg mgun search set_weapontype
	{on "jam_enable"
		{set "gun_jamming_enabled" 1} ;Disable/Enable Gun Jamming.
	}
	{on "gun_jam_mod_menu"
		{set "ingame_jam_modifiers" 1} ;randomly gives decreased or increased proabability of jamming after it is fixed.
		;Winter Season Modifiers, prevented both from being enabled so you don't get rekt.
		{set "winter_season" 0} ;makes all guns jam +.0065% more. ;\
		{if not "winter_season" ;siberia_winter_season can be enabled if winter_season is disabled ; \
			{set "siberia_winter_season" 0}} ;makes all guns jam +.0155% more. must have Winter_Season disabled for it to work. ; \ ;wait ;Did you see that? ;look closer ^ ; ITS THE ILLUMINATII OH MY F"KING GOD NOO! ;-SONNE2 1994-2015 REKT.
		{set "winter_sound" 1} ;winter sound misc. if winter_season's is enabled ;

		;Terrain Influence
		{set "terrain_influence" 1} ;when soldiers are LYING DOWN >:D, on snow or swamps,sand,mud, and shallow water they will be more at risk of jamming until they squat or stand up. TAKE THAT LYING UNITS!!! lol sorry I just couldn't help myself, this thingamajig had to be done, I hate it when the units just lie their and do nothing camp, shoot and kill my soldiers, this is a nice present to those bastards! SAY HAELLO TO MY LITTLE SCRIPT! |'_'|

		{set "random_fix_timer" 1} ;Random jam fix timers disable to set to manual timer search for set_manualtimer

		;HangFire
		{set "hangfire" 1} ;randomly forces a delay to gunfire, could be potentially dangerous, as the surplus ammo could damage the barrel doing damage to the soldier's hands.
		{set "jam_loop_animation" 1} ;jamweapon-20261128: 1 = the clearing animation keeps going while he works on the gun (the script starts the one-shot again, no engine loop); 0 = one-shot. Takes the place of cant_move (was 1: legs locked while clearing), which nothing reads now, so the flag count stays the same.
		{set "jam_fix_animations" 1} ;units get a reloading animation when trying to fix the weapon jam.
		{if "winter_season" {if rand 0.0065 {tags add "js"}{tags add "winterjam"} }}
		{if "siberia_winter_season" {if rand 0.0155 {tags add "js"}{tags add "winterjam"} }}
	}
	{on "jam_modifiers_menu"
		{if "ingame_jam_modifiers" {if tagged "jamca" {if tagged "js" {if rand 0.7 {tags remove "js"}{tags remove "winterjam"}{delay 0.2{damage_report "body" "<c(00ff18)>."}}}}}} ;decrease jam
		{if "ingame_jam_modifiers" {if tagged "jamre" {if tagged "js" {if rand 0.0055 {tags add "js"}{delay 0.2{damage_report "body" "<c(ff0000)>."}}}}}} ;increase jam
	}
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;MAIN MENU END

	;TERRAIN JAM INFLUENCE WHILE LYING;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;

	{on "terrain_influence_1"
		{if "terrain_influence"
			{if lying ;don't lie down on these terrain types or else you run the risk of jamming your gun!!! @@ you can turn it off in the menu, but I'd leave it on as it will balance the game, lying units will no longer be invincible camping schallywags.
				{if terrain_fx "snow" {if rand 0.0055 {tags add "js"}{start_sound "human/move/snow"} {damage_report "body" "<c(9e8af6)>snow jammed the gun"}}}
				{if terrain_fx "sand" {if rand 0.0045 {tags add "js"} {start_sound "human/move/sand"}{damage_report "body" "<c(e5c200)>sand fell into the ejection port"}}}
				{if terrain_fx "shallow_water" {if rand 0.0025 {tags add "js"} {start_sound "human/move/swim"}{damage_report "body" "<c(bdbdbd)>water fell into the ejection port"}}}
				{if terrain_fx "swamp" {if rand 0.0045 {tags add "js"}{start_sound "human/move/swim"} {damage_report "body" "<c(5d4e00)>water and dirt fell into the ejection port"}}}
				{if terrain_fx "mud" {if rand 0.0045 {tags add "js"}{start_sound "human/move/snow"} {damage_report "body" "<c(ff892a)>mud fell into the ejection port"}}}
	}}}

	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;


	; tags_remove: so weapons switch their jamming data on weapon switch. (makes {if {tags}})
	;   iftag - {if}, [?]
	;   tagrem - {tags}, [?]
	;   e.g. ("tags_remove" iftag("riflew") tagrem("pistolw mgunw smgw shotgunw sniperw"))
	(define "tags_remove"
		{if tagged %iftag
			{tags remove %tagrem
	}})


	{on "link_weapon"

		{if stuff "pistol" ;pistol
			{tags add "pistolw"} ;;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			{tags add "jammable"};;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			("tags_remove" iftag("pistolw") tagrem("smgw riflew sniperw shotgunw mgunw"))
			{add_view "shell_smg" "shell" "fxshell"}
			{add_view "flash_gun_small" "flashbarrel" "foresight3"}

			else stuff "smg" ;smg
			{tags add "smgw"} ;;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			{tags add "jammable"};;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			("tags_remove" iftag("smgw") tagrem("pistolw mgunw riflew shotgunw sniperw"))
			{add_view "flash_gun_small" "flashbarrel" "foresight3"}
			{add_view "shell_smg" "shell" "fxshell"}

			else stuff "rifle" ;rifle
			{tags add "riflew"} ;;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			{tags add "jammable"} ;;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			{add_view "flash_gun_big" "flashbarrel" "foresight3"}
			{add_view "shell_mgun" "shell" "fxshell"}
			("tags_remove" iftag("riflew") tagrem("pistolw mgunw smgw shotgunw sniperw"))
			else stuff "ptr" ;rifle
			{tags add "ptrw"} ;;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			("tags_remove" iftag("ptrw") tagrem("pistolw riflew jammable mgunw smgw shotgunw sniperw"))

			else stuff "sniper" ;sniper
			{tags add "riflew"} ;;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			{tags add "jammable"} ;;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			{add_view "flash_gun_big" "flashbarrel" "foresight3"}
			{add_view "shell_mgun" "shell" "fxshell"}
			("tags_remove" iftag("riflew") tagrem("pistolw mgunw smgw shotgunw sniperw"))
			else stuff "shotgun" ;shotgun
			{tags add "shotgunw"} ;;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			{tags add "jammable"} ;;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			("tags_remove" iftag("shotgunw") tagrem("pistolw mgunw smgw riflew sniperw"))
			{add_view "flash_shotgun" "flashbarrel" "foresight3"}
			{add_view "shell_shotgun" "shell" "foresight3"}

			else stuff "m12_shotgun" ;shotgun
			{tags add "shotgunw"} ;;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			{tags add "jammable"} ;;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			("tags_remove" iftag("shotgunw") tagrem("pistolw mgunw smgw riflew sniperw"))
			{add_view "flash_shotgun" "flashbarrel" "foresight3"}

			else stuff "mgun" ;mgun
			{tags add "mgunw"} ;;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			{tags add "jammable"} ;;;;;;;;;;;JAMMABLE;;;;;;;;;;;
			("tags_remove" iftag("mgunw") tagrem("pistolw smgw riflew sniperw shotgunw"))
			{add_view "flash_gun_big" "flashbarrel" "foresight3"}
			{add_view "shell_mgun" "shell" "fxshell"}

			else stuff "flame_thrower"
			{tags remove "jammable pistolw smgw riflew sniperw shotgunw mgunw"} ;;;;;;;;;;;NOTJAMMABLE;;;;;;;;;;; jamweapon-20261128: was add mgunw + a remove keyed on flamew (never set), so a flamethrower kept the last gun's jammable tag
			{add_view "flamer_fire" "flame" "foresight3"}
			{add_view "flamer_fire_barrel" "fire" "foresight3"}
			{view show "fire"}
			{view start "fire"}
			else
			{tags remove "jammable pistolw smgw riflew sniperw shotgunw mgunw"}	; jamweapon-20261128: not a gun that jams; was left with the last gun's tags
			{view hide "flashbarrel"}
			{view pause "flashbarrel"}
			{view pause "flame"}

		}
		; bolt-action rifles cycle the bolt after each shot (from Bolt-Action Animation mod)
		{if stuff "bolt"
			{tags add "bolt_action"}
			else
			{tags remove "bolt_action"}
		}
		; bolt animation speed class (fastest first: vets inherit their base rifle's slower class tag)
		{tags remove "bolt_r075"} {tags remove "bolt_r084"} {tags remove "bolt_r100"} {tags remove "bolt_r105"} {tags remove "bolt_r125"} {tags remove "bolt_r140"} {tags remove "bolt_r220"} {tags remove "bolt_r280"}
		{if stuff "bolt_r075"
			{tags add "bolt_r075"}
			else stuff "bolt_r084"
			{tags add "bolt_r084"}
			else stuff "bolt_r100"
			{tags add "bolt_r100"}
			else stuff "bolt_r105"
			{tags add "bolt_r105"}
			else stuff "bolt_r125"
			{tags add "bolt_r125"}
			else stuff "bolt_r140"
			{tags add "bolt_r140"}
			else stuff "bolt_r220"
			{tags add "bolt_r220"}
			else stuff "bolt_r280"
			{tags add "bolt_r280"}
		}
		; jamweapon-20261128: which gun model is in hand now, and is it jammed? jam_cur sets
		; cur_<model> (human_jam_models.inc), jam_recheck switches hand_right off for a
		; jammed model and on for any other. Work and its animation stop on a gun change;
		; drawing a jammed gun shows "jammed" at once.
		{call "jam_cur"}
		{if tagged "jam_working" {call "jam_ani_stop"}}
		{call "jam_recheck"}
		{if tagged "jam_held" {call "jam_tick_arm"}{damage_report "body" "<c(9e8af6)>jammed"}{tags remove "jw1 jw2"}}
	}






	;WEAPON TYPE JAM WHICH WEAPON TYPE WILL JAM MORE OFTEN?;;;;;;;;;;;;;;;;;;;;;;;
	;weapon_type;;;;;;;jam_type;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;
	;set how often certain types of weapons will jam set_weapontype (0.0001)) ;.001% chance (0.0005)) ;.005% chance
	{on "pistoljam"{if "gun_jamming_enabled" {if bone "foresight3" {if rand 0.0007 {tags add "js"} }}}} ; the tag js pulls the weapon into the jamming proccess. EG. Narrator:FINISH HIM! Weapon:X_x-*pierce*-------
	{on "smgjam" {if "gun_jamming_enabled" {if bone "foresight3" {if rand 0.0007 {tags add "js"} }}}}
	{on "riflejam" {if "gun_jamming_enabled" {if bone "foresight3" {if rand 0.0009 {tags add "js"} }}}}
	{on "sniperjam" {if "gun_jamming_enabled" {if bone "foresight3" {if rand 0.0009 {tags add "js"} }}}}
	{on "shotgunjam"{if "gun_jamming_enabled" {if bone "foresight3" {if rand 0.001 {tags add "js"} }}}}
	{on "mgunjam"{if "gun_jamming_enabled" {if bone "foresight3" {if rand 0.001 {tags add "js"} }}}}
	;;;;;;;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;;;;;;
	; =============================================================================
	; jamweapon-20261128: WEAPON JAM, gun-only block (owner approved 2026-11-28)
	; =============================================================================
	; Why: a jam used to lock the legs (chassis_work 0) and play a looping animation
	; for 3.7-15 s, so a jammed man stood still under fire and died. Now only the
	; jammed gun MODEL is blocked: he can move, go prone, take cover, throw grenades,
	; draw another gun, board vehicles. Clearing is worked off in 1 s steps, only
	; while he stands still with that gun in hand; steps already done are kept when
	; he moves or is knocked out, and go on from there when he is free again.
	; Tags on the soldier (strings, not set-flags, so the 128-flag table is untouched):
	;   cur_<model>  the gun model in hand now (human_jam_models.inc, from link_weapon)
	;   jam_<model>  that model is jammed (kept on the soldier, not on the gun item)
	;   jam_held     the gun in hand is jammed: hand_right is switched off
	;   jam_some     at least one model is still jammed: the 1 s tick keeps running
	;   jam_ticking  the 1 s tick is armed (guard: never two ticks)
	;   jam_free     this second he may work: jammed gun in hand, not moving, not
	;                knocked out, not in a vehicle or gun seat, not swimming
	;   jam_count    a clearing countdown runs; jr15 ... jr1 = work seconds left
	;   jam_working  he is working on the gun now ("clearing jam" shown when it starts)
	;   jam_anim     the clearing animation runs; jam_ani2 = 1 s of it gone (restart
	;                next second); jam_a_lie / jam_a_sq / jam_a_st = the stance it fits
	;   jw1 jw2      seconds since the last "keep still" reminder (every 3 s)
	; What the player sees: "jammed" + a dry click at the moment of the jam and when
	; he draws a jammed gun; "jammed - keep still to clear" every 3 s while the
	; jammed gun is in hand and he cannot work; "clearing jam" when work starts or
	; resumes; the clearing animation while he works; "jam fixed" at the end.
	; Switch jam_loop_animation (mod menu): 1 = the animation keeps going while he
	; works, 0 = one-shot per work spell (as first built).
	; The animation never holds him: a script ani_play is a free animator the soldier
	; logic does not wait for (engine gem/anim/eBoneAnimationSystem.cpp:105,
	; game/entity/eHumanFsm.cpp:181). It is still never an engine loop: the script
	; starts the 1.6 s one-shot again every 2 work seconds and stops it at once on
	; move, gun change, seat, knock-down, death and when the jam is cleared.
	; Limits (mod only, no engine change): the jam sits on soldier + model, not on
	; the item. A dropped jammed gun works for the next man; a second gun of the
	; same model is blocked too; two jammed models share one countdown.
	; After clearing the gun fires again at once, but a fire order that failed
	; during the jam is not given back: AI men pick targets again by themselves, a
	; player may have to give an attack order again.
	; =============================================================================
	(include "human_jam_models.inc")

	; jamweapon-20261128: jam_start - this shot rolled a jam (tag js). Chances per shot are
	; unchanged: pistol/smg 0.0007, rifle/sniper 0.0009, shotgun/mgun 0.001, plus the
	; prone terrain extras. Marks the model in hand as jammed, picks the clearing
	; time, switches the hand off at once, arms the 1 s tick. The legs stay free.
	{on "jam_start"
		{tags remove "js"}
		{tags remove "fixed jam"}	; tags of the old jam script, in case a save from before holds them
		{damage_report "body" "<c(9e8af6)>jammed"}{start_sound "gui/misc_gui_select"}	; at once: text + dry click
		{tags remove "jw1 jw2"}
		{call "jam_mark"}
		{call "jam_need"}
		{call "jam_recheck"}
		{call "jam_tick_arm"}
	}

	; jamweapon-20261128: jam_need - start a clearing countdown if none runs yet.
	; random_fix_timer 1 (default): the old random fix timers with the same chances
	; and the same order of rand calls, now as WORK seconds: 15 (10 %), 6, 7, 8, 9, 10,
	; 4, 4, 15 (the old 3.7 s rounds to 4). Mean about 8.6 s, as before.
	; random_fix_timer 0: manual_fix_timer gives 15 work seconds.
	{on "jam_need"
		{if not tagged "jam_count"
			{tags add "jam_count"}
			{if "random_fix_timer"
				{if rand 0.1
					{tags add "jr15"}
					else rand 0.2
					{tags add "jr6"}
					else rand 0.3
					{tags add "jr7"}
					else rand 0.4
					{tags add "jr8"}
					else rand 0.5
					{tags add "jr9"}
					else rand 0.6
					{tags add "jr10"}
					else rand 0.3
					{tags add "jr4"}	; was 3.7 s
					else rand 0.2
					{tags add "jr4"}
					else
					{tags add "jr15"}
				}
				else
				{call "manual_fix_timer"}
			}
		}
	}
	{on "manual_fix_timer" ;MANUAL TIMER set_manualtimer - jamweapon-20261128: was a 15 s delay, now 15 work seconds
		{tags add "jr15"}
	}

	; jamweapon-20261128: jam_recheck - is the gun in hand jammed? hand_right off if yes,
	; on if no. Both ways on every call: the on/off state belongs to the hand, not to
	; the gun, and stays across weapon switches. While a hangfire runs (it may hold
	; the hand off for 0.1-0.5 s) the hand is left off; hangfire_pt2 calls this again.
	{on "jam_recheck"
		{tags remove "jam_held"}
		{call "jam_held_find"}
		{if tagged "jam_held"
			{weapon_work "hand_right" 0}
			else not tagged "hangfire"
			{weapon_work "hand_right" 1}
		}
	}

	; jamweapon-20261128: jam_tick_arm - arm the 1 s tick unless it is armed already. The
	; delay below is the only tick timer (the engine keys a timer by its action), so
	; calling this again can never start a second tick.
	{on "jam_tick_arm"
		{if not tagged "jam_ticking"
			{tags add "jam_ticking"}
			{delay 1 "jam_tick" {call "jam_tick"}}
		}
	}

	; jamweapon-20261128: jam_tick - once a second while any model is jammed.
	; Work (one second off the countdown) only while free: jammed gun in hand, not
	; moving, not knocked out, not in a vehicle or gun seat, not swimming. Otherwise it
	; pauses and nothing is lost: the next free second goes on from the same jr tag
	; (resume). Seats are tested by the host tag vehicle / car / cannon, not plain linked,
	; so a man inside a house (if a house counts as boarded) can still clear his gun.
	; Dead: the tick stops; his tags stay on the body (harmless).
	{on "jam_tick"
		{tags remove "jam_ticking"}
		{if not dead
			{call "jam_recheck"}
			{tags remove "jam_free"}
			{if tagged "jam_held" {if not tagged "moving" {if not senseless {if not linked "vehicle" {if not linked "car" {if not linked "cannon" {if not swimming
				{tags add "jam_free"}
			}}}}}}}
			{if tagged "jam_free"
				{call "jam_need"}	; a second jammed model may need a new countdown
				{call "jam_work_fx"}
				{call "jam_step"}
				else
				{if tagged "jam_working" {call "jam_ani_stop"}}
				{if tagged "jam_held"
					{if not senseless {if not linked "vehicle" {if not linked "car" {if not linked "cannon" {call "jam_wait_note"}}}}}
					else
					{tags remove "jw1 jw2"}
				}
			}
			{tags remove "jam_some"}
			{call "jam_some_find"}
			{if tagged "jam_some" {call "jam_tick_arm"}}
		}
	}

	; jamweapon-20261128: jam_step - one work second off the countdown; jr1 = cleared.
	{on "jam_step"
		{if tagged "jr1"
			{tags remove "jr1 jam_count"}{call "jam_fix"}
			else tagged "jr2"
			{tags remove "jr2"}{tags add "jr1"}
			else tagged "jr3"
			{tags remove "jr3"}{tags add "jr2"}
			else tagged "jr4"
			{tags remove "jr4"}{tags add "jr3"}
			else tagged "jr5"
			{tags remove "jr5"}{tags add "jr4"}
			else tagged "jr6"
			{tags remove "jr6"}{tags add "jr5"}
			else tagged "jr7"
			{tags remove "jr7"}{tags add "jr6"}
			else tagged "jr8"
			{tags remove "jr8"}{tags add "jr7"}
			else tagged "jr9"
			{tags remove "jr9"}{tags add "jr8"}
			else tagged "jr10"
			{tags remove "jr10"}{tags add "jr9"}
			else tagged "jr11"
			{tags remove "jr11"}{tags add "jr10"}
			else tagged "jr12"
			{tags remove "jr12"}{tags add "jr11"}
			else tagged "jr13"
			{tags remove "jr13"}{tags add "jr12"}
			else tagged "jr14"
			{tags remove "jr14"}{tags add "jr13"}
			else tagged "jr15"
			{tags remove "jr15"}{tags add "jr14"}
			else
			{tags remove "jam_count"}	; no jr tag left (should not happen): the next work second starts a new countdown
		}
	}

	; jamweapon-20261128: jam_work_fx - what the player sees in a work second.
	; "clearing jam" when work starts or resumes. jam_fix_animations 1 (default):
	; the clearing animation that fits the stance (prone, cover, standing).
	; jam_loop_animation 1 (default): it keeps going while he works - the one-shot
	; (81 frames at 50 per s = 1.6 s) is started again every 2 work seconds, and at
	; once in the fitting form when his stance changed. 0: one-shot per work spell.
	; Reload sound on 30 % of the work seconds, as the old script did.
	{on "jam_work_fx"
		{if not tagged "jam_working"
			{tags add "jam_working"}
			{damage_report "body" "<c(9e8af6)>clearing jam"}
		}
		{tags remove "jw1 jw2"}
		{if "jam_fix_animations"
			{if tagged "jam_anim"
				{if "jam_loop_animation" {call "jam_ani_again"}{call "jam_ani_check"}}
				else
				{tags add "jam_anim"}
				{call "jam_ani_play"}
			}
		}
		{if rand 0.3 {start_sound "weapon/reload"}}
	}
	; jamweapon-20261128: jam_ani_play - (re)start the clearing one-shot that fits the stance.
	{on "jam_ani_play"
		{ani_stop "stand_reload_piat"}
		{ani_stop "squat_reload_piat"}
		{ani_stop "lie_reload_piat"}
		{tags remove "jam_ani2 jam_a_lie jam_a_sq jam_a_st"}
		{if lying
			{ani_play "lie_reload_piat" 1.0}{tags add "jam_a_lie"}
			else tagged "cover_stand"
			{ani_play "squat_reload_piat" 1.0}{tags add "jam_a_sq"}
			else
			{ani_play "stand_reload_piat" 1.0}{tags add "jam_a_st"}
		}
	}
	; jamweapon-20261128: jam_ani_again - every 2nd work second the one-shot starts again.
	{on "jam_ani_again"
		{if tagged "jam_ani2"
			{call "jam_ani_play"}
			else
			{tags add "jam_ani2"}
		}
	}
	; jamweapon-20261128: jam_ani_check - stance changed since the start: the fitting one now.
	{on "jam_ani_check"
		{if lying
			{if not tagged "jam_a_lie" {call "jam_ani_play"}}
			else tagged "cover_stand"
			{if not tagged "jam_a_sq" {call "jam_ani_play"}}
			else
			{if not tagged "jam_a_st" {call "jam_ani_play"}}
		}
	}
	; jamweapon-20261128: jam_ani_stop - work stops: animation off at once, "clearing jam"
	; is shown again when work resumes.
	{on "jam_ani_stop"
		{tags remove "jam_working jam_anim jam_ani2 jam_a_lie jam_a_sq jam_a_st"}
		{ani_stop "stand_reload_piat"}
		{ani_stop "squat_reload_piat"}
		{ani_stop "lie_reload_piat"}
	}
	; jamweapon-20261128: jam_wait_note - jammed gun in hand, he cannot work (moving,
	; swimming): a reminder every 3 s, never every second.
	{on "jam_wait_note"
		{if tagged "jw2"
			{tags remove "jw2"}
			{damage_report "body" "<c(9e8af6)>jammed - keep still to clear"}
			else tagged "jw1"
			{tags remove "jw1"}{tags add "jw2"}
			else
			{tags add "jw1"}
		}
	}

	; jamweapon-20261128: jam_fix - the countdown reached 0: the model in hand is cleared.
	; Always restores: there is no fixed or jam tag any more that could stay stuck.
	; The jam tag of that model goes, the hand comes on again (jam_recheck). The old
	; attack_save / attack_load are dropped: they only move the kill-credit record,
	; not orders. ingame_jam_modifiers as before: 10 % jamca (fewer jams), else 10 %
	; jamre (more jams), else 5 % jamfi (this soldier never jams again).
	{on "jam_fix" ;FIXING THE JAM
		{call "jam_unmark"}
		{call "jam_ani_stop"}
		{call "jam_recheck"}
		{call "spawn_shell"}{start_sound "weapon/reload"} ;the evil shell has been removed.
		{talk "jubilation"} ;soldier "get ready for medals!"
		{if not dead {if able "select" {if not senseless
			{damage_report "body" "<c(00ff00)>jam fixed"}
			{if "ingame_jam_modifiers"
				{if rand 0.1
					{damage_report "body" "<c(00ff00)>gun fixed: less jam"}{tags add "jamca"} ;jamca as in cautious
					else rand 0.1
					{damage_report "body" "<c(dd0000)>gun damaged: increased jam"}{tags add "jamre"} ;jamre as in reckless,
					else rand 0.05
					{damage_report "body" "<c(00ff00)>gun repaired: no more jamming at all"}{tags add "jamfi"} ;yay no more jamming!
				}
			}
		}}}
	}
	{on "hangfire" ;zik
		{tags add "hangfire"}
		{if rand 0.5 {weapon_work "hand_right" 0}} ;due to surplus ammo the gun will click but have a delay before firing, this could be potentially dangerous
		{if not tagged "jamre"{damage_report "body" "<c(dd0000)>hangfire"}}
		{if tagged "jamre"{damage_report "body" "<c(dd0000)>hangfire caused by damaged gun"}}
		{start_sound "gui/misc_gui_select"}
		{call "hangfire_chance"}
	}
	{on "hangfire_pt2"
		{if rand 0.2 ("health_damage" c(50)) } ;hangfire damage to hands
		{delay 0.3 {talk "injuring"}}
		{if tagged "hfixed"
			{tags remove "hangfire"}
			{tags remove "hfixed"}
			{call "jam_recheck"}	; jamweapon-20261128: was weapon_work hand_right 1; stays off if the gun in hand is jammed
			{call "hand_right"} }
	}
	{on "hangfire_chance"
		{if rand 0.1
			{delay 0.2 {tags add "hfixed"}{call "hangfire_pt2"}}
			else rand 0.1
			{delay 0.3 {tags add "hfixed"}{call "hangfire_pt2"}}
			else rand 0.1
			{delay 0.4 {tags add "hfixed"}{call "hangfire_pt2"}}
			else rand 0.1
			{delay 0.1 {tags add "hfixed"}{call "hangfire_pt2"}}
			else rand 0.1
			{delay 0.2 {tags add "hfixed"}{call "hangfire_pt2"}}
			else rand 0.1
			{delay 0.3 {tags add "hfixed"}{call "hangfire_pt2"}}
			else rand 0.1
			{delay 0.5 {tags add "hfixed"}{call "hangfire_pt2"}}
			else rand 0.1
			{delay 0.3 {tags add "hfixed"}{call "hangfire_pt2"}}
			else
			{delay 0.4 {tags add "hfixed"}{call "hangfire_pt2"}}
	}}

	{on fire "hand_right"
		{call "bleed_quiet_reset"}	; bleedfix-20261128: firing restarts the bleeding quiet time (keep this line at the top)
		; bolt-action cycling (from Bolt-Action Animation mod), speed matched to each rifle's recoveryTime
		; animation length at 30 fps: standing 1.90s, prone 1.37s; speed = length / (recoveryTime - 0.2)
		{if tagged "bolt_r075"	; recoveryTime 0.75s
			{delay 0.2 "start_bolt"
				{if tagged "cover_stand"
					{ani_wind "stand_assault-fire_rifle_up" end}
					{ani_wind "stand_assault-fire_rifle_down" end}
					{ani_play "bolt_gun" 3.45}
					else not lying
					{ani_play "bolt_gun" 3.45}
					else
					{ani_play "bolt_gun_lie" 2.48}
				}
				{delay 0.55 "reset_recoil_ani"
					{if not tagged "moving"
						{if lying
							{ani_wind "lie_from_squat_gun" end}
							else tagged "cover_stand"
							{ani_wind "cover_from_snipe_gun" begin}
						}
					}
				}
			}
			else tagged "bolt_r084"	; recoveryTime 0.84s
			{delay 0.2 "start_bolt"
				{if tagged "cover_stand"
					{ani_wind "stand_assault-fire_rifle_up" end}
					{ani_wind "stand_assault-fire_rifle_down" end}
					{ani_play "bolt_gun" 2.97}
					else not lying
					{ani_play "bolt_gun" 2.97}
					else
					{ani_play "bolt_gun_lie" 2.14}
				}
				{delay 0.64 "reset_recoil_ani"
					{if not tagged "moving"
						{if lying
							{ani_wind "lie_from_squat_gun" end}
							else tagged "cover_stand"
							{ani_wind "cover_from_snipe_gun" begin}
						}
					}
				}
			}
			else tagged "bolt_r100"	; recoveryTime 1.00s
			{delay 0.2 "start_bolt"
				{if tagged "cover_stand"
					{ani_wind "stand_assault-fire_rifle_up" end}
					{ani_wind "stand_assault-fire_rifle_down" end}
					{ani_play "bolt_gun" 2.37}
					else not lying
					{ani_play "bolt_gun" 2.37}
					else
					{ani_play "bolt_gun_lie" 1.71}
				}
				{delay 0.80 "reset_recoil_ani"
					{if not tagged "moving"
						{if lying
							{ani_wind "lie_from_squat_gun" end}
							else tagged "cover_stand"
							{ani_wind "cover_from_snipe_gun" begin}
						}
					}
				}
			}
			else tagged "bolt_r105"	; recoveryTime 1.05s
			{delay 0.2 "start_bolt"
				{if tagged "cover_stand"
					{ani_wind "stand_assault-fire_rifle_up" end}
					{ani_wind "stand_assault-fire_rifle_down" end}
					{ani_play "bolt_gun" 2.24}
					else not lying
					{ani_play "bolt_gun" 2.24}
					else
					{ani_play "bolt_gun_lie" 1.61}
				}
				{delay 0.85 "reset_recoil_ani"
					{if not tagged "moving"
						{if lying
							{ani_wind "lie_from_squat_gun" end}
							else tagged "cover_stand"
							{ani_wind "cover_from_snipe_gun" begin}
						}
					}
				}
			}
			else tagged "bolt_r125"	; recoveryTime 1.25s
			{delay 0.2 "start_bolt"
				{if tagged "cover_stand"
					{ani_wind "stand_assault-fire_rifle_up" end}
					{ani_wind "stand_assault-fire_rifle_down" end}
					{ani_play "bolt_gun" 1.81}
					else not lying
					{ani_play "bolt_gun" 1.81}
					else
					{ani_play "bolt_gun_lie" 1.30}
				}
				{delay 1.05 "reset_recoil_ani"
					{if not tagged "moving"
						{if lying
							{ani_wind "lie_from_squat_gun" end}
							else tagged "cover_stand"
							{ani_wind "cover_from_snipe_gun" begin}
						}
					}
				}
			}
			else tagged "bolt_r140"	; recoveryTime 1.40s
			{delay 0.2 "start_bolt"
				{if tagged "cover_stand"
					{ani_wind "stand_assault-fire_rifle_up" end}
					{ani_wind "stand_assault-fire_rifle_down" end}
					{ani_play "bolt_gun" 1.58}
					else not lying
					{ani_play "bolt_gun" 1.58}
					else
					{ani_play "bolt_gun_lie" 1.14}
				}
				{delay 1.20 "reset_recoil_ani"
					{if not tagged "moving"
						{if lying
							{ani_wind "lie_from_squat_gun" end}
							else tagged "cover_stand"
							{ani_wind "cover_from_snipe_gun" begin}
						}
					}
				}
			}
			else tagged "bolt_r220"	; recoveryTime 2.20s
			{delay 0.2 "start_bolt"
				{if tagged "cover_stand"
					{ani_wind "stand_assault-fire_rifle_up" end}
					{ani_wind "stand_assault-fire_rifle_down" end}
					{ani_play "bolt_gun" 0.95}
					else not lying
					{ani_play "bolt_gun" 0.95}
					else
					{ani_play "bolt_gun_lie" 0.68}
				}
				{delay 2.00 "reset_recoil_ani"
					{if not tagged "moving"
						{if lying
							{ani_wind "lie_from_squat_gun" end}
							else tagged "cover_stand"
							{ani_wind "cover_from_snipe_gun" begin}
						}
					}
				}
			}
			else tagged "bolt_r280"	; recoveryTime 2.80s
			{delay 0.2 "start_bolt"
				{if tagged "cover_stand"
					{ani_wind "stand_assault-fire_rifle_up" end}
					{ani_wind "stand_assault-fire_rifle_down" end}
					{ani_play "bolt_gun" 0.73}
					else not lying
					{ani_play "bolt_gun" 0.73}
					else
					{ani_play "bolt_gun_lie" 0.53}
				}
				{delay 2.60 "reset_recoil_ani"
					{if not tagged "moving"
						{if lying
							{ani_wind "lie_from_squat_gun" end}
							else tagged "cover_stand"
							{ani_wind "cover_from_snipe_gun" begin}
						}
					}
				}
			}
			else tagged "bolt_action"	; fallback: original mod speed
			{delay 0.2 "start_bolt"
				{if tagged "cover_stand"
					{ani_wind "stand_assault-fire_rifle_up" end}
					{ani_wind "stand_assault-fire_rifle_down" end}
					{ani_play "bolt_gun" 0.75}
					else not lying
					{ani_play "bolt_gun" 0.75}
					else
					{ani_play "bolt_gun_lie" 0.75}
				}
				{delay 1.5 "reset_recoil_ani"
					{if not tagged "moving"
						{if lying
							{ani_wind "lie_from_squat_gun" end}
							else tagged "cover_stand"
							{ani_wind "cover_from_snipe_gun" begin}
						}
					}
				}
			}
		}

		; jamweapon-20261128: dropped the trigger click on tag jam: a jammed gun is switched off now and cannot fire
		{if tagged "jammable" ;only jammable weapons are to be jammed.


			{call "jam_enable"} ;checks whether gun jamming is enabled or not.



			{if "gun_jamming_enabled"

				{call "gun_jam_mod_menu"} ;to configure jamming options
				{if tagged "smgw" {call "smgjam"}}
				{if tagged "riflew" {call "riflejam"}}
				{if tagged "pistolw" {call "pistoljam"}}
				{if tagged "mgunw" {call "mgunjam"}}
				{if tagged "shotgunw" {call "shotgunjam"}}
				{call "terrain_influence_1"} ;to check the other jam values
				{call "jam_modifiers_menu"} ;to check the other jam values

				{if "hangfire"
					{if not tagged "jamre"{if rand 0.0002 {call"hangfire"}}} ;HANGFIRE 0.0002 chance
					{if tagged "jamre"{if rand 0.0021 {call"hangfire"}}} ;damaged gun
			}}
			;LET THE RUSTLING BEGIN JAMMING BEGINS HERE
			;{delay 0.0001
			{if not tagged "hangfire"
				{if not tagged "jamfi" {if tagged "js"	; jamweapon-20261128: the fixed guard is gone (it could stay stuck and stop all later jams)
							{call "jam_start"}	; jamweapon-20261128: mark the model, gun off, start the countdown; legs stay free
							; the clicks and the talk below are kept as they were; the "jammed" text is in jam_start now
							{delay 0.3 {if able "select" {if rand 0.5 {start_sound "gui/misc_gui_select"}}}} ;Put able select so the dead won't try to fix their pb and jam in the morning, ahem I meant weapon jam.
							{delay 0.6 {if able "select" {if rand 0.5 {start_sound "gui/misc_gui_select"}}}} ;also the sound is the soldier trying to pull the trigger and failing to shoot. For AS1 and 2, for mow you'll have to make your own trigger sound.
							{delay 0.8 {if able "select" {if rand 0.5 {start_sound "gui/misc_gui_select"}}}} ;the soldier repeats pulling the trigger, thinking he/she may have a fatigued finger, giving as much force the next time.
							{delay 1.4 {if able "select" {if rand 0.5 {start_sound "gui/misc_gui_select"}}}}
							; jamweapon-20261128: "jammed" is shown at once in jam_start now (it was here, 1.6 s late)
							{delay 1.6 {delay 5 1 {if tagged "jamca" {if rand 0.1 {damage_report "body" "<c(9e8af6)>it still jammed!?"}} {tags remove "jamca"}}{if tagged "jamre" {if rand 0.1 {damage_report "body" "<c(9e8af6)>jammed again huh"}} {tags remove "jamre"}}}}
							{delay 2.0 {talk "injuring"}} ;Jimmies have been rustled.
							{delay 2.1 {if able "select" {if rand 0.8 {start_sound "gui/misc_gui_select"}}}}
							{delay 2.2 {if able "select" {if rand 0.7 {start_sound "gui/misc_gui_select"}}}}
							{delay 2.3 {if able "select" {if rand 0.6 {start_sound "gui/misc_gui_select"}}}}
							{delay 2.4 {if able "select" {if rand 1.0 {if tagged "winterjam" {damage_report "body" "<c(9eccff)>by the winter"}{talk "injuring"}{if "winter_sound" {start_sound "world/winter/04"}{tags remove "winterjam"}}}}}}
							{delay 3.4 {if able "select" {if rand 0.5 {start_sound "gui/misc_gui_select"}{delay 3.5 {talk "things_look_blue"}}}}} ;RUSTLED JIMMIES CONFIRMED
							; jamweapon-20261128: removed here: the looping clearing animation at 3.5 s, the 14 checks
							; that ended it without giving the gun and legs back, and the random fix
							; timers. Clearing is now counted in jam_tick / jam_step (see jam_start).
					} } }};}

		{view show "flashbarrel"}
		{view start "flashbarrel"}
		{view start "shell"}
		{view start "flame"}
		{kill_delay "fire"}
		{delay 0.1 "shell"
			{view pause "shell"}
		}
		{delay 0.1 "fire"
			{view hide "flashbarrel"}
			{view pause "flashbarrel"}
		}
		{delay 0.5 "fire"
			{view pause "flame"}
		}
		{spawn "bazooka_shot" "fxshot" x}
		{if not tagged "ptrw" {if bone "foresight3" {if not tagged "jam_held"{if tagged "smgw"{call "spawn_shell"}} {if tagged "mgunw"{call "spawn_shell"}} {if tagged "riflew"{call "spawn_shell"}} {if tagged "pistolw"{call "spawn_shell"}} {if tagged "sniperw"{call "spawn_shell"}} {if tagged "shotgunw"{call "spawn_shell"}}}}}
	}



	;;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;
	;;;comment on moddb page if you encounter bugs;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;
	;SONNE2 SPACE JAM END ;;;;;;;;;;;;;;;;;;;; ;;;;;;;;;;;;;;;;;;;;; ;;;;;;;X_x;;;;;;;;;;;;;; ;;;;;;;SHENMUE 3 FOR THE WIN!!!!!

	("terrain_fx_human" args "water" 			water)
	("terrain_fx_human" args "puddle"			puddle)
	("terrain_fx_human" args "shallow_water"	puddle)
	("terrain_fx_human" args "mud" 				mud)

	{on terrain_pp "swamp" enter
		{delay 0							; without delay will crash in Die()
			{call "die_without_blood"}
			{view start "die_in_swamp"}
			{delay 10
				{view stop "die_in_swamp"}
				{delete}
			}
		}
	}

	{on "diving"
		{delay 0.3
			{spawn "spherewater_big"}
		}
	}
	{on swim on
		{view pause "on_water"}
		{view start "swim"}
		{call "stop_burn"}
		{kill_delay "after_swim"}
	}
	{on swim off
		{delay 1.5 "after_swim"
			{view pause "swim"}
		}
	}
	{on "reload"
		{kill_delay "start_bolt"}
	}
	{on move on
		{call "bleed_quiet_reset"}	; bleedfix-20261128: moving restarts the bleeding quiet time
		{ani_stop "bolt_gun"}
		{ani_stop "bolt_gun_lie"}
		{kill_delay "reset_recoil_ani"}
		{tags add "moving"}
		{if tagged "jam_working" {call "jam_ani_stop"}}	; jamweapon-20261128: moving pauses jam clearing; its animation stops at once
		{if swimming
			{view start "swim_move"}
		}
	}
	{on "stop_move_sounds"
		{stop_sound "move_road"}
		{stop_sound "move_ground"}
		{stop_sound "move_snow"}
		{stop_sound "move_sand"}
		{stop_sound "move_grass"}
		{stop_sound "swim"}
	}
	{on movement_mode_changed
		{call "stop_move_sounds"}
		{if name "fast"
			{if swimming
				{play_sound "swim" 1}
				else not lying
				{if terrain_fx "road"
					{play_sound "move_road" 1}
					else terrain_fx "country_road"
					{play_sound "move_road" 1}
					else terrain_fx "ice"
					{play_sound "move_snow" 1}
					else terrain_fx "snow"
					{play_sound "move_snow" 1}
					else terrain_fx "sand"
					{play_sound "move_sand" 1}
					else terrain_fx "grass"
					{play_sound "move_grass" 1}
					else
					{play_sound "move_ground" 1}
				}
			}
		}
	}
	{on move off
		{call "bleed_quiet_reset"}	; bleedfix-20261128: the quiet time counts from when he stops
		{tags remove "moving"}
		{view pause "swim_move"}
		{call "stop_move_sounds"}
	}
	{on "stop_burn"
		{if burned
			{burn stop_retry}
			{set "quench" 1}
		}
	}
	{on "falldown"
		{if altitude 3
			{throw_off up 1 forward 0.01 die force}
			else altitude 1
			{throw_off up 1 forward 0.01 force}
			else
			{throw_on_ground}
		}
	}
	{on board in
		{if tagged "jam_working" {call "jam_ani_stop"}}	; jamweapon-20261128: seat taken: jam work pauses (inside a house it resumes the next second)
		{if linked "vehicle" {call "bleed_end"}}	; bleedfix-20261128: boarding a vehicle ends bleeding at once (bleed_tick also checks)
		{view pause "swim"}
	}
	{on board out
		{if effector "mtb_d3"
			{if name "emit1" "emit2" "emit3" "emit4"
				{delay 0.7
					{spawn "spherewater_big"}
				}
			}
		}
	}
	; bleedfix-20261128: any heal that starts stops the bleeding at once. Was {delay 5}, which
	; gave one more tick and also wiped a new wound taken inside those 5 s.
	{on "start_healing"
		{view start "marker_healing"}
		{if tagged "human_bleed_loop"
			{damage_report "body" "<c(00aa00)>bleeding stopped - bandaged"}
			{con "robz_bleed bandaged"}
		}
		{call "bleed_end"}
	}
	{on "stop_healing"
		{view pause "marker_healing"}
	}
	{on "start_repair"
		{view start "marker_repair"}
	}
	{on "stop_repair"
		{view pause "marker_repair"}
	}
	{on "start_ammo_out"
		{view start "marker_ammo_out"}
	}
	{on "stop_ammo_out"
		{view pause "marker_ammo_out"}
	}
	{on "start_ammo_refill"
		{view start "marker_ammo_refill"}
		{delay 2.5
			{view pause "marker_ammo_refill"}
		}
	}
	{on "start_personage"
		{view start "marker_personage"}
	}
	{on "stop_personage"
		{view pause "marker_personage"}
	}
	{on "capture"
		{tags add "capturer"}
	}
	{on "install_cover"
		{if not terrain_fx "bridge_wood"
			{if not terrain_fx "shallow_water"
				{spawn "spheredust_norm" "basis"}
				{spawn "cover_skirmisher" "basis" x terrain_texmod}
			}
		}
	}
}

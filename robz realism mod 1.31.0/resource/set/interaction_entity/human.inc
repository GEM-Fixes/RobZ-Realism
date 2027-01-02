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
		; 2026-12-24 owner: "Check and fix": face and uniform are rolled once per man. Was: rolled again on each load of a save. The test
		;   stands inside the delay because a man in a seat gets his saved tags only after spawn.
		{delay 0.05
			{if not tagged "robz_look_set"
				{tags add "robz_look_set"}
				(include "human_texmods.inc")
			}
		}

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
	; 2026-12-05 owner: "Auto smoke is meant to auto deploy when hit or shot at."
	;   Auto smoke (wave 23 autosmoke). Tags only, no flag names. All of it [T].
	;   robz_auto_smoke, _2, _3   grenades readied by the auto smoke button (1, 2, 3); a ladder, _2 never without
	;                             robz_auto_smoke, _3 never without _2
	;   robz_auto_smoke_cd        set for 20 s after an auto deployment [E]; the named delay robz_auto_smoke_cd_timer
	;                             removes it
	;   arm: run by the order of auto_throw_smoke_mass.set after the grenade left the pouch. Hit gate: called at the end
	;   of bullet_hit and of the blast_hit dispatcher (2026-12-05 owner: "Build the auto smoke out based on plan.": blasts only from energy 0.1, the 20 mm HE floor). Deploy: 0.5 s (spread 0.3, the engine random as the other
	;   delays here) after the hit, the same spawn as throw_smoke_on_self. A man shot at but not hit gets no event:
	;   the engine sends none to a man for a near miss (eInteractionEvent.h list, limits HUM-09 [V code]).
	; 2026-12-06 owner: "the auto smoke needs to delay in its response of at least 5 seconds" "For infantry they must not be dead or knocked out"; corrected the same day: "The smoke countdown does not start until the stun or knockdown ends"
	;   (job autosmoke) The throw comes at the end of a 5.0-5.6 s countdown (was 0.5 s after the hit). The countdown
	;   starts at the hit, or, if he is knocked down (senseless), when he comes to; a knockdown in the countdown stops it
	;   and it starts again when he comes to (robz_auto_smoke_tick every 0.5 s while pending, tag robz_auto_smoke_held).
	;   Dead, or put in a vehicle, in the wait: dropped (robz_auto_smoke_cancel); still down 40 s [E] after the hit
	;   (knocked out): dropped. The readied grenade is kept when dropped (the count now goes down at the throw, was at
	;   the hit). Tags robz_auto_smoke_wait (throw pending), robz_auto_smoke_held. Cooldown 20 s from the throw. [T]
	{on "robz_auto_smoke_arm"
		{if dead {con "ROBZ-ALERT robz_auto_smoke_arm_dead: the auto smoke order readied a grenade on a dead man, in human.inc robz_auto_smoke_arm"}}	; ALERT robz_auto_smoke_arm_dead (notes/robz-script-alerts.md)
		{if tagged "robz_auto_smoke_3"	; full: no place for a fourth, it goes off at his feet now rather than being lost
			{damage_report "body" "component/robz_auto_smoke_full"}	; 2026-12-05 owner: "Are all the actions have proper descriptions now?" "And are localized": text moved to localization dlg_ingame/mod/component.inc, was the plain text Auto smoke: 3 ready already, this one used now
			{call "throw_smoke_on_self"}
			else tagged "robz_auto_smoke_2"
			{tags add "robz_auto_smoke_3"}
			{damage_report "body" "component/robz_auto_smoke_on_3"}	; 2026-12-05 owner: "Are all the actions have proper descriptions now?" "And are localized": text moved to localization dlg_ingame/mod/component.inc, was the plain text Auto smoke ON: 3 grenades ready
			else tagged "robz_auto_smoke"
			{tags add "robz_auto_smoke_2"}
			{damage_report "body" "component/robz_auto_smoke_on_2"}	; 2026-12-05 owner: "Are all the actions have proper descriptions now?" "And are localized": text moved to localization dlg_ingame/mod/component.inc, was the plain text Auto smoke ON: 2 grenades ready
			else
			{tags add "robz_auto_smoke"}
			{damage_report "body" "component/robz_auto_smoke_on_1"}	; 2026-12-05 owner: "Are all the actions have proper descriptions now?" "And are localized": text moved to localization dlg_ingame/mod/component.inc, was the plain text Auto smoke ON: 1 grenade ready
		}
		{if tagged "robz_auto_smoke_3" {if not tagged "robz_auto_smoke_2" {con "ROBZ-ALERT robz_auto_smoke_ladder_gap: robz_auto_smoke_3 is set without robz_auto_smoke_2, in human.inc robz_auto_smoke_arm"}}}	; ALERT robz_auto_smoke_ladder_gap (notes/robz-script-alerts.md)
	}
	{on "robz_auto_smoke_hit"
		{if tagged "robz_auto_smoke"
			{if not tagged "robz_auto_smoke_cd"
				{if not dead
					{if not linked "fw3_tunnel" {if not linked "vehicle"	; 2027-01-01 AS64's own tunnels: no auto smoke for a man below (fw3_tunnel is the host of the men in a tunnel; no other version has it). 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends" (job autosmoke): a knocked-down man now starts the wait too. Was: also {if not senseless}, no smoke for him
						{tags add "robz_auto_smoke_cd"}	; 2026-12-06 owner: "the auto smoke needs to delay in its response of at least 5 seconds" (job autosmoke): held through the wait, the 20 s run starts at the throw. Was: {delay 20 "robz_auto_smoke_cd_timer"} here, 20 s from the hit
						{tags add "robz_auto_smoke_wait"}	; a throw is pending. Was: none
						{delay 40 "robz_auto_smoke_wait_cap"	; 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends" (job autosmoke): still down 40 s [E] after the hit = knocked out: no smoke, the grenade stays readied. Was: none
							{if tagged "robz_auto_smoke_wait" {call "robz_auto_smoke_cancel"}}
						}
						{if senseless {tags add "robz_auto_smoke_held"}	; 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends" (job autosmoke): knocked down at the hit, the countdown starts when he comes to
							else {delay_effect 5.3 0.3 "robz_auto_smoke_deploy"}	; 2026-12-06 owner: "the auto smoke needs to delay in its response of at least 5 seconds" (job autosmoke, applies to infantry too): countdown 5.0 to 5.6 s. Was: {delay_effect 0.5 0.3} (0.2 to 0.8 s after the hit), and the readied count went down here (now at the throw)
						}
						{delay_effect 0.5 "robz_auto_smoke_tick"}
					}}
				}
			}
			else tagged "robz_auto_smoke_2"	; ALERT robz_auto_smoke_ladder_gap (notes/robz-script-alerts.md): one test per hit on a man without the base tag
			{con "ROBZ-ALERT robz_auto_smoke_ladder_gap: robz_auto_smoke_2 is set without robz_auto_smoke, no auto smoke, in human.inc robz_auto_smoke_hit"}
		}
	}
	{on "robz_auto_smoke_tick"	; 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends" "For infantry they must not be dead or knocked out" (job autosmoke): every 0.5 s while a throw is pending; a knockdown stops the countdown, it starts again when he comes to. Was: none
		{if tagged "robz_auto_smoke_wait"
			{if dead {call "robz_auto_smoke_cancel"}
				else linked "vehicle" {call "robz_auto_smoke_cancel"}
				else linked "fw3_tunnel" {call "robz_auto_smoke_cancel"}	; 2027-01-01 he went into a tunnel during the wait
				else senseless
				{kill_delay "robz_auto_smoke_deploy"}
				{tags add "robz_auto_smoke_held"}
				{delay_effect 0.5 "robz_auto_smoke_tick"}
				else tagged "robz_auto_smoke_held"
				{tags remove "robz_auto_smoke_held"}
				{delay_effect 5.3 0.3 "robz_auto_smoke_deploy"}	; the 5.0 to 5.6 s countdown from the knockdown end
				{delay_effect 0.5 "robz_auto_smoke_tick"}
				else
				{delay_effect 0.5 "robz_auto_smoke_tick"}
			}
		}
	}
	{on "robz_auto_smoke_deploy"
		{if not tagged "robz_auto_smoke_cd" {con "ROBZ-ALERT robz_auto_smoke_deploy_no_cooldown: robz_auto_smoke_deploy ran without the cooldown tag (called from somewhere else, or the 20 s ran out first), in human.inc robz_auto_smoke_deploy"}}	; ALERT robz_auto_smoke_deploy_no_cooldown (notes/robz-script-alerts.md)
		{if dead {call "robz_auto_smoke_cancel"}	; 2026-12-06 owner: "For infantry they must not be dead or knocked out" (job autosmoke): checked again at the throw. Was: {if not dead {call "throw_smoke_on_self"}}, the count already taken at the hit
			else linked "vehicle" {call "robz_auto_smoke_cancel"}	; got into a vehicle in the wait: no smoke, the grenade stays readied
			else senseless {tags add "robz_auto_smoke_held"}	; 2026-12-06 owner: "The smoke countdown does not start until the stun or knockdown ends": knocked down at the last moment, no throw; the tick starts the countdown again when he comes to
			else tagged "robz_auto_smoke"
			{if tagged "robz_auto_smoke_3" {tags remove "robz_auto_smoke_3"}	; one readied grenade used (was taken at the hit)
				else tagged "robz_auto_smoke_2" {tags remove "robz_auto_smoke_2"}
				else {tags remove "robz_auto_smoke"}
			}
			{tags remove "robz_auto_smoke_wait"}
			{tags remove "robz_auto_smoke_held"}
			{kill_delay "robz_auto_smoke_tick"}
			{kill_delay "robz_auto_smoke_wait_cap"}
			{delay 20 "robz_auto_smoke_cd_timer"	; the 20 s cooldown [E], now from the throw. Was: from the hit
				{tags remove "robz_auto_smoke_cd"}
			}
			{call "throw_smoke_on_self"}
			else
			{con "ROBZ-ALERT robz_auto_smoke_none_at_throw: the auto smoke throw found no readied grenade (tag robz_auto_smoke gone in the wait), no smoke, in human.inc robz_auto_smoke_deploy"}	; ALERT robz_auto_smoke_none_at_throw (notes/robz-script-alerts.md): free, final else
			{call "robz_auto_smoke_cancel"}
		}
	}
	{on "robz_auto_smoke_cancel"	; 2026-12-06 owner: "For infantry they must not be dead or knocked out" (job autosmoke): drop the pending throw, keep the readied grenade, free the cooldown. Was: none
		{kill_delay "robz_auto_smoke_deploy"}
		{kill_delay "robz_auto_smoke_tick"}
		{kill_delay "robz_auto_smoke_wait_cap"}
		{tags remove "robz_auto_smoke_wait"}
		{tags remove "robz_auto_smoke_held"}
		{tags remove "robz_auto_smoke_cd"}
	}

	; 2027-01-01 close combat: a knife, an axe or a sword in the hand keeps its contact volume (the engine takes it away from guns
	;   and two-handed things only, eHuman.cpp EVENT_BOARDED), and contact_velocity measures how fast the two men meet. So a man who
	;   ran into a knife in somebody's hand, a friend's too, died of it. Only a thrown one counts now: it is a body in flight
	;   (simulating). The second with_effector makes the man the target again. A touch no longer switches his contact volumes off for
	;   2 s either. Was: two branches further down, without simulating.
	(define "robz_thrown_blade"
		{if not impregnable
			{if contact_velocity 5
				{with_effector
					{if simulating
						{with_effector
							{kill_flags reset}
							{volumes disable contact}
							{delay 2
								{volumes enable contact}
							}
							{health_damage_count 500
								{effects "" "hit" "damage" %die %die}
							}
						}
					}
				}
			}
		}
	)
	{on contact
		{if effector "knife"
			("robz_thrown_blade" die("die_from_knife"))
			else effector "axe"
			("robz_thrown_blade" die("die"))
			else not impregnable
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
						{call "bleed_minor"}	; minorbleed 2026-12-04 (owner: "All damage over 10 should cause a new minor bleeding class"): parts take 40-120 HP. Was: none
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
				{call "bleed_minor"}	; minorbleed 2026-12-04 (owner: "All damage over 10 should cause a new minor bleeding class"): wire takes 20 HP. Was: none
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
		{if stuff "shell fg"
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
		{call "robz_auto_smoke_hit"}	; 2026-12-05 owner: "Auto smoke is meant to auto deploy when hit or shot at.": after the damage, so a man the bullet killed does not deploy. Was: none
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
				{spawn "bloodsparks_small2" "head"}	; 2026-12-05 owner: "Clear up log errors": was bloodsparks_small02, no entity of that name (log: can not spawn entity)
			}
			{health_damage_blow
				{effects "" "hit" "hit" "die" "die"}
			}
		}
		; minorbleed 2026-12-04 (owner: "All damage over 10 should cause a new minor bleeding class"): min_energy reads the blow
		;   damage here (the command value that health_damage_blow takes, eHumanFight.cpp:270-278 [V code]). Was: none
		{if min_energy 10 {call "bleed_minor"}}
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
		; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"): removed, no ammunition, weapon or def in RobZ over vanilla
		;   carries the tag assault_rifle (file-name tags, {tag} and {from} inheritance counted). Was:
		;{if	stuff "assault_rifle"	{kill_flags rifle}}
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
					; 2026-12-25 owner: "Fix the missing ones as you see fit": play_sound on a slot that is never linked, so the helmet sound never played; the next line now spawns metal_hit_helmet, which plays it in place of the metal ping. Was: {play_sound "hit/small/helmet"}
					{spawn "metal_hit_helmet"} ; 2026-12-25 owner: "Fix the missing ones as you see fit": helmet hit sound in place of the metal hit sound. Was: {spawn "metal_hit_bul"}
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
						; 2026-12-03 (owner: "102.2 yes", fix the plain faults): 6_5mgun and 6_5rifle ammo carry the tag 6_5mm, not 6-5_rifle, so a
						;   helmet hit took the else c(500) every time; the 6_5mm line gives them the 6-5_rifle figures (0.85, c500). Was: no 6_5mm line.
						else stuff "6_5mm" {if rand 0.85 ("health_damage" c(500))}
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
			; 2026-12-03 (owner: "102.2 yes", fix the plain faults): one roll per round, the heavier class wins. 13x96 carries hmgun and 7-7_rifle
			;   and rolled the hmgun 0.2 bleed and this 0.15 bleed; an hmgun round now skips this line (empty hmgun branch). Chances unchanged.
			;   Was: {if stuff "7-7_rifle" {if rand 0.15 {call "body_bleed"}}}
			{if stuff "hmgun" else stuff "7-7_rifle" {if rand 0.15 {call "body_bleed"}}}
			; ALERT robz_human_two_bullet_classes (2026-12-03, owner: "102.2 yes", fix the plain faults): a round with hmgun and a second class tag other than
			;   7-7_rifle would still roll twice in the body and feet lists (13x96 hmgun 7-7_rifle is handled). Costs one tag test per body hit.
			{if stuff "hmgun" {if stuff "7-62_rifle" {con "ROBZ-ALERT robz_human_two_bullet_classes: a round carries hmgun and 7-62_rifle, body and feet damage roll twice, in human.inc process_bullet_hit"} else stuff "7-92_rifle" {con "ROBZ-ALERT robz_human_two_bullet_classes: a round carries hmgun and 7-92_rifle, body and feet damage roll twice, in human.inc process_bullet_hit"} else stuff "6-5_rifle" {con "ROBZ-ALERT robz_human_two_bullet_classes: a round carries hmgun and 6-5_rifle, body and feet damage roll twice, in human.inc process_bullet_hit"} else stuff "rifle" {con "ROBZ-ALERT robz_human_two_bullet_classes: a round carries hmgun and rifle, body and feet damage roll twice, in human.inc process_bullet_hit"} else stuff "mgun" {con "ROBZ-ALERT robz_human_two_bullet_classes: a round carries hmgun and mgun, body and feet damage roll twice, in human.inc process_bullet_hit"} else stuff "6_5mm" {con "ROBZ-ALERT robz_human_two_bullet_classes: a round carries hmgun and 6_5mm, feet damage rolls twice, in human.inc process_bullet_hit"}}}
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
			; minorbleed 2026-12-04 (owner 2026-12-04: "All damage over 10 should cause a new minor bleeding class at 1/4 damage rate.
			;   Minor bleeding can worsen to major bleeding if the tag is prompted multiple times"): each class row below keeps its major
			;   bleed roll (chance unchanged); when it does not roll major, the hit starts minor bleeding. Every row here takes 15 HP or more.
			;   Was: {if rand X {tags add "human_bleeding"}{call "bleeding"}} ("bleeding" now adds the tag itself).
			{if not dead
				{if stuff "pistol"
					{if rand 0.3
						("rand_damage" args 50 60 70 75 90)
						else
						("rand_damage" args 15 20 25 30 35)
					}
					{if rand 0.05 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "smg"
					{if rand 0.3
						("rand_damage" args 50 60 70 75 90)
						else
						("rand_damage" args 15 20 25 30 35)
					}
					{if rand 0.05 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "7-62_pistol"
					{if rand 0.3
						("rand_damage" args 50 60 70 75 90)
						else
						("rand_damage" args 15 20 25 30 35)
					}
					{if rand 0.04 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "8_pistol"
					{if rand 0.3
						("rand_damage" args 45 55 65 70 85)
						else
						("rand_damage" args 15 20 25 30 35)
					}
					{if rand 0.04 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "9_pistol"
					{if rand 0.3
						("rand_damage" args 50 60 70 75 90)
						else
						("rand_damage" args 15 20 25 30 35)
					}
					{if rand 0.05 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "45_pistol"
					{if rand 0.35
						("rand_damage" args 50 60 70 80 90)
						else
						("rand_damage" args 20 25 30 35 40)
					}
					{if rand 0.07 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "30_carbine"
					{spawn "blood_hit"}
					{if rand 0.3
						("rand_damage" args 50 60 70 80 90)
						else
						("rand_damage" args 15 20 25 30 35)
					}
					{if rand 0.07 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "7-92_kurz"
					{spawn "blood_hit"}
					{if rand 0.5
						("rand_damage" args 60 70 80 90 100)
						else
						("rand_damage" args 20 30 40 50 60)
					}
					{if rand 0.1 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "stg"
					{spawn "blood_hit"}
					{if rand 0.5
						("rand_damage" args 60 70 80 90 100)
						else
						("rand_damage" args 20 30 40 50 60)
					}
					{if rand 0.1 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "carbine"
					{spawn "blood_hit"}
					{if rand 0.3
						("rand_damage" args 50 60 70 80 90)
						else
						("rand_damage" args 20 25 30 35 40)
					}
					{if rand 0.07 {call "bleeding"} else {call "bleed_minor"}}
					else stuff "6_5rifle"
					{spawn "blood_hit"}
					{if rand 0.4
						("rand_damage" args 60 70 80 90 100)
						else
						("rand_damage" args 20 30 40 50 60)
					}
					{if rand 0.1 {call "bleeding"} else {call "bleed_minor"}}
					else stuff "rifle"
					{spawn "blood_hit"}
					{if rand 0.7
						("rand_damage" args 70 80 90 100 110)
						else
						("rand_damage" args 30 40 50 60 65)
					}
					{if rand 0.15 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "6-5_rifle"
					{spawn "blood_hit"}
					{if rand 0.4
						("rand_damage" args 60 70 80 90 100)
						else
						("rand_damage" args 20 30 40 50 60)
					}
					{if rand 0.1 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "7-62_rifle"
					{spawn "blood_hit"}
					{if rand 0.65
						("rand_damage" args 65 75 85 95 105)
						else
						("rand_damage" args 30 40 50 60 65)
					}
					{if rand 0.15 {call "bleeding"} else {call "bleed_minor"}}
				}
				; 2026-12-03 (owner: "102.2 yes", fix the plain faults): one roll per round, the heavier class wins. An hmgun round (13x96 also
				;   carries 7-7_rifle) takes only the hmgun damage roll below; the empty hmgun branch skips this one. Figures unchanged.
				;   Was: {if stuff "7-7_rifle" with the same body}
				{if stuff "hmgun"
					else stuff "7-7_rifle"
					{spawn "blood_hit"}
					{if rand 0.675
						("rand_damage" args 67 77 87 97 107)
						else
						("rand_damage" args 30 40 50 60 65)
					}
					{if rand 0.15 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "7-92_rifle"
					{spawn "blood_hit"}
					{if rand 0.7
						("rand_damage" args 70 80 90 100 110)
						else
						("rand_damage" args 30 40 50 60 65)
					}
					{if rand 0.15 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "rifle_fg"
					{spawn "blood_hit"}
					{if rand 0.9
						("rand_damage" args 130 140 150 160 170)
						else
						("rand_damage" args 70 80 90 100 110)
					}
					{if rand 0.4 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "sniper"
					{spawn "blood_hit"}
					{if rand 0.7
						("rand_damage" args 70 80 90 100 110)
						else
						("rand_damage" args 30 40 50 60 65)
					}
					{if rand 0.15 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "6_5mgun"
					{spawn "blood_hit"}
					{if rand 0.4
						("rand_damage" args 60 70 80 90 100)
						else
						("rand_damage" args 20 30 40 50 60)
					}
					{if rand 0.1 {call "bleeding"} else {call "bleed_minor"}}
					else stuff "mgun"
					{spawn "blood_hit"}
					{if rand 0.7
						("rand_damage" args 70 80 90 100 110)
						else
						("rand_damage" args 30 40 50 60 65)
					}
					{if rand 0.15 {call "bleeding"} else {call "bleed_minor"}}
				}
				; hmgmen 2026-12-22 (owner: "50 cal needs to do more damage troops surviving up the 3 hits from it"): a torso hit by 12.7 to
				;   15 mm does 500, as the head row does: it kills men up to 500 HP in the open, 350 HP behind cover (x 0.7). The bleeding
				;   line is for the few breeds above that (health 400% to 600%). Was: hmgun 90 % rand_damage 110 125 150 175 200, else
				;   75 90 100 110 125, then the same bleeding line; bullet15 health_damage 250, no bleeding line
				{if stuff "hmgun"
					{spawn "blood_hit"}
					("health_damage" c(500))
					{if rand 0.3 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "bullet15"
					{spawn "blood_hit"}
					("health_damage" c(500))
					{if rand 0.3 {call "bleeding"} else {call "bleed_minor"}}
				}
			}
		}
		; minorbleed 2026-12-04 (owner 2026-12-04: "All damage over 10 should cause a new minor bleeding class at 1/4 damage rate."): the major roll now comes first (chance unchanged),
		;   then the damage roll; minor bleeding starts only when the damage was applied (rand_damage2 takes 0.75 x 25 = 18.75 HP or more).
		;   Was: {if rand R ("rand_damage2" dmg(N))} {if rand B {tags add "human_bleeding"}{call "bleeding"}}
		{if volume "foot1l"
			{if not dead
				{if stuff "pistol" 		{if rand 0.03 {call "bleeding"}} {if rand 0.3 ("rand_damage2" dmg(25)) {call "bleed_minor"}}}
				{if stuff "stg"    		{if rand 0.07 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(35)) {call "bleed_minor"}}}
				{if stuff "6_5mm"    	{if rand 0.07 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(35)) {call "bleed_minor"}}}
				{if stuff "smg"    		{if rand 0.03 {call "bleeding"}} {if rand 0.3 ("rand_damage2" dmg(25)) {call "bleed_minor"}}}
				{if stuff "7-62_pistol" {if rand 0.03 {call "bleeding"}} {if rand 0.3 ("rand_damage2" dmg(25)) {call "bleed_minor"}}}
				{if stuff "8_pistol"    {if rand 0.03 {call "bleeding"}} {if rand 0.3 ("rand_damage2" dmg(25)) {call "bleed_minor"}}}
				{if stuff "9_pistol"    {if rand 0.03 {call "bleeding"}} {if rand 0.3 ("rand_damage2" dmg(25)) {call "bleed_minor"}}}
				{if stuff "45_pistol"   {if rand 0.04 {call "bleeding"}} {if rand 0.4 ("rand_damage2" dmg(35)) {call "bleed_minor"}}}
				{if stuff "carbine"  	{if rand 0.03 {call "bleeding"}} {if rand 0.4 ("rand_damage2" dmg(35)) {call "bleed_minor"}}}
				{if stuff "30_carbine"  {if rand 0.03 {call "bleeding"}} {if rand 0.4 ("rand_damage2" dmg(35)) {call "bleed_minor"}}}
				{if stuff "7-92_kurz"  	{if rand 0.07 {call "bleeding"}} {if rand 0.4 ("rand_damage2" dmg(45)) {call "bleed_minor"}}}
				{if stuff "rifle"  		{if rand 0.1 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(50)) {call "bleed_minor"}}}
				{if stuff "6-5_rifle"  	{if rand 0.07 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(35)) {call "bleed_minor"}}}
				{if stuff "7-62_rifle"  {if rand 0.1 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(50)) {call "bleed_minor"}}}
				; 2026-12-03 (owner: "102.2 yes", fix the plain faults): one roll per round, the heavier class wins (13x96 hmgun 7-7_rifle takes
				;   only the hmgun line). Was: {if stuff "7-7_rifle" ...} alone, figures unchanged.
				{if stuff "hmgun" else stuff "7-7_rifle"  	{if rand 0.1 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(50)) {call "bleed_minor"}}}
				{if stuff "7-92_rifle"  {if rand 0.1 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(50)) {call "bleed_minor"}}}
				{if stuff "sniper" 		{if rand 0.1 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(50)) {call "bleed_minor"}}}
				{if stuff "mgun"   		{if rand 0.1 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(50)) {call "bleed_minor"}}}
				; hmgmen 2026-12-22 (owner: "50 cal needs to do more damage troops surviving up the 3 hits from it"): every hit counts.
				;   Was: hmgun bleeding 0.15, damage chance 0.7, dmg(125); bullet15 bleeding 0.20, damage chance 0.9, dmg(200)
				{if stuff "hmgun"  		{if rand 0.5 {call "bleeding"}} ("rand_damage2" dmg(200)) {call "bleed_minor"}}
				{if stuff "bullet15"  	{if rand 0.5 {call "bleeding"}} ("rand_damage2" dmg(250)) {call "bleed_minor"}}
			}
		}
		; minorbleed 2026-12-04 (owner 2026-12-04: "All damage over 10 should cause a new minor bleeding class at 1/4 damage rate."): the major roll now comes first (chance unchanged),
		;   then the damage roll; minor bleeding starts only when the damage was applied (rand_damage2 takes 0.75 x 25 = 18.75 HP or more).
		;   Was: {if rand R ("rand_damage2" dmg(N))} {if rand B {tags add "human_bleeding"}{call "bleeding"}}
		{if volume "foot1r"
			{if not dead
				{if stuff "pistol" 		{if rand 0.03 {call "bleeding"}} {if rand 0.3 ("rand_damage2" dmg(25)) {call "bleed_minor"}}}
				{if stuff "stg"    		{if rand 0.07 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(35)) {call "bleed_minor"}}}
				{if stuff "6_5mm"    	{if rand 0.07 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(35)) {call "bleed_minor"}}}
				{if stuff "smg"    		{if rand 0.03 {call "bleeding"}} {if rand 0.3 ("rand_damage2" dmg(25)) {call "bleed_minor"}}}
				{if stuff "7-62_pistol" {if rand 0.03 {call "bleeding"}} {if rand 0.3 ("rand_damage2" dmg(25)) {call "bleed_minor"}}}
				{if stuff "8_pistol"    {if rand 0.03 {call "bleeding"}} {if rand 0.3 ("rand_damage2" dmg(25)) {call "bleed_minor"}}}
				{if stuff "9_pistol"    {if rand 0.03 {call "bleeding"}} {if rand 0.3 ("rand_damage2" dmg(25)) {call "bleed_minor"}}}
				{if stuff "45_pistol"   {if rand 0.04 {call "bleeding"}} {if rand 0.4 ("rand_damage2" dmg(35)) {call "bleed_minor"}}}
				{if stuff "carbine"  	{if rand 0.03 {call "bleeding"}} {if rand 0.4 ("rand_damage2" dmg(35)) {call "bleed_minor"}}}
				{if stuff "30_carbine"  {if rand 0.03 {call "bleeding"}} {if rand 0.4 ("rand_damage2" dmg(35)) {call "bleed_minor"}}}
				{if stuff "7-92_kurz"  	{if rand 0.07 {call "bleeding"}} {if rand 0.4 ("rand_damage2" dmg(45)) {call "bleed_minor"}}}
				{if stuff "rifle"  		{if rand 0.1 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(50)) {call "bleed_minor"}}}
				{if stuff "6-5_rifle"  	{if rand 0.07 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(35)) {call "bleed_minor"}}}
				{if stuff "7-62_rifle"  {if rand 0.1 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(50)) {call "bleed_minor"}}}
				; 2026-12-03 (owner: "102.2 yes", fix the plain faults): one roll per round, the heavier class wins (13x96 hmgun 7-7_rifle takes
				;   only the hmgun line). Was: {if stuff "7-7_rifle" ...} alone, figures unchanged.
				{if stuff "hmgun" else stuff "7-7_rifle"  	{if rand 0.1 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(50)) {call "bleed_minor"}}}
				{if stuff "7-92_rifle"  {if rand 0.1 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(50)) {call "bleed_minor"}}}
				{if stuff "sniper" 		{if rand 0.1 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(50)) {call "bleed_minor"}}}
				{if stuff "mgun"   		{if rand 0.1 {call "bleeding"}} {if rand 0.5 ("rand_damage2" dmg(50)) {call "bleed_minor"}}}
				; hmgmen 2026-12-22 (owner: "50 cal needs to do more damage troops surviving up the 3 hits from it"): every hit counts.
				;   Was: hmgun bleeding 0.15, damage chance 0.7, dmg(125); bullet15 bleeding 0.20, damage chance 0.9, dmg(200)
				{if stuff "hmgun"  		{if rand 0.5 {call "bleeding"}} ("rand_damage2" dmg(200)) {call "bleed_minor"}}
				{if stuff "bullet15"  	{if rand 0.5 {call "bleeding"}} ("rand_damage2" dmg(250)) {call "bleed_minor"}}
			}
		}
		; hmgmen 2026-12-22 (owner: "50 cal needs to do more damage troops surviving up the 3 hits from it"): lower legs (foot2l,
		;   foot2r), the only volumes with no block above. Was: none, only the engine pierce of 75 HP x range curve counted there.
		{if volume "head" else volume "body" else volume "foot1l" else volume "foot1r" else
			{if not dead
				{if stuff "hmgun"  		{if rand 0.5 {call "bleeding"}} ("rand_damage2" dmg(125)) {call "bleed_minor"}}
				{if stuff "bullet15"  	{if rand 0.5 {call "bleeding"}} ("rand_damage2" dmg(150)) {call "bleed_minor"}}
			}
		}
		; bleedrows 2026-12-05 (owner 2026-12-05: "these are generally already lethal but they can get bleeding"): rounds with no class tag
		;   (no damage roll row) now give the man who lives through the hit the bleeding step of the class rows: major
		;   bleeding by the chance below, else minor bleeding. No damage roll, no foot damage, the damage is the engine pierce
		;   as before. One step per hit, any volume (head hits by these rounds take 500 HP and kill). Chances [E] from the
		;   nearest class row: ptr20 / ptr (every anti-tank rifle round, ptr.ammo and ptr_fg.ammo) 0.3 as hmgun; shotgun
		;   (m12_shotgun, shotgun.ammo) 0.15 as rifle; stab (bayonet, durability_melee.ammo) 0.15 as rifle; beam (beam
		;   rifle, 20 HP a hit) 0.05 as pistol. Was: none, these rounds never started bleeding.
		{if not dead
			{if stuff "ptr20"		{call "robz_bleed_noroll_check"} {if rand 0.3 {call "bleeding"} else {call "bleed_minor"}}
				else stuff "ptr"		{call "robz_bleed_noroll_check"} {if rand 0.3 {call "bleeding"} else {call "bleed_minor"}}
				else stuff "shotgun"	{call "robz_bleed_noroll_check"} {if rand 0.15 {call "bleeding"} else {call "bleed_minor"}}
				else stuff "stab"		{call "robz_bleed_noroll_check"} {if rand 0.15 {call "bleeding"} else {call "bleed_minor"}}
				else stuff "beam"		{call "robz_bleed_noroll_check"} {if rand 0.05 {call "bleeding"} else {call "bleed_minor"}}
			}
		}
	}
	; bleedrows 2026-12-05 (owner 2026-12-05: "these are generally already lethal but they can get bleeding"): called only on hits by the no-roll
	;   rounds above. ALERT robz_bleed_noroll_has_class (notes/robz-script-alerts.md): such a round also carries a class
	;   tag, so the class row and the no-roll step both roll bleeding on one hit. Was: none.
	{on "robz_bleed_noroll_check"
		{if stuff "pistol" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag pistol, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "smg" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag smg, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "stg" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag stg, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "carbine" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag carbine, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "6_5rifle" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag 6_5rifle, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "sniper" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag sniper, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "6_5mgun" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag 6_5mgun, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "rifle" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag rifle, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "mgun" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag mgun, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "hmgun" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag hmgun, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "bullet15" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag bullet15, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "7-62_pistol" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag 7-62_pistol, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "8_pistol" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag 8_pistol, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "9_pistol" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag 9_pistol, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "45_pistol" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag 45_pistol, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "30_carbine" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag 30_carbine, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "7-92_kurz" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag 7-92_kurz, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "6-5_rifle" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag 6-5_rifle, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "7-62_rifle" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag 7-62_rifle, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "7-7_rifle" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag 7-7_rifle, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "7-92_rifle" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag 7-92_rifle, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "rifle_fg" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag rifle_fg, bleeding rolls twice, in human.inc process_bullet_hit"}
		else stuff "6_5mm" {con "ROBZ-ALERT robz_bleed_noroll_has_class: a no-roll round (ptr20 ptr shotgun stab beam) also carries the class tag 6_5mm, bleeding rolls twice, in human.inc process_bullet_hit"}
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
	; minorbleed 2026-12-04 (owner 2026-12-04: "All damage over 10 should cause a new minor bleeding class at 1/4 damage rate.
	;   Minor bleeding can worsen to major bleeding if the tag is prompted multiple times. Both end the same way.
	;   They cannot stack."): "bleeding" is now the MAJOR start (start rolls and the 7 HP as before). It adds the
	;   tags itself, skips a dead man, and on a man with minor bleeding switches it to major at once with the same
	;   7 HP (one tick timer, never a second loop). A man with major bleeding: nothing (as before).
	;   Was: callers did {tags add "human_bleeding"} first; no dead check; no class tags.
	{on "bleeding"
		{if user_control
			{if not linked "vehicle"
				{if not dead
					{if not tagged "human_bleed_loop"
						{tags add "human_bleed_loop"}
						{tags add "human_bleeding"}
						{tags add "human_bleed_major"}
						{damage_report "body" "<c(dd0000)>bleeding"}
						{talk "injuring"}
						{con "robz_bleed start"}
						{call "bleed_quiet_reset"}
						{call "bleed_tick"}
						("health_damage" c(7))
						else tagged "human_bleed_minor"
						{call "bleed_worsen"}
						("health_damage" c(7))
					}
					else
					{call "bleed_end"}
				}
				else
				{call "bleed_end"}
			}
			else
			{call "bleed_end"}
		}
	}
	; minorbleed 2026-12-04: the MINOR start. Called by every hit that took more than 10 HP and did not start major
	;   bleeding: bullet body and foot rows, a fragment roll, a blow over 10, wire, falling parts, the hangfire hand wound.
	;   Fire, burns, drowning, falls and the lethal rows (400 HP and up) do not call it. Minor never starts while major
	;   runs. A new start while minor runs counts toward the switch ("bleed_minor_again"). One count per hit: the lock
	;   tag human_bleed_count_lock is held 0.05 s, so a round with two class tags counts once.
	{on "bleed_minor"
		{if user_control
			{if not linked "vehicle"
				{if not dead
					{if not tagged "human_bleed_count_lock"
						{tags add "human_bleed_count_lock"}
						{delay 0.05 "bleed_count_lock_timer"
							{tags remove "human_bleed_count_lock"}
						}
						{if not tagged "human_bleed_loop"
							{tags add "human_bleed_loop"}
							{tags add "human_bleeding"}
							{tags add "human_bleed_minor"}
							{damage_report "body" "<c(ee7700)>minor bleeding"}
							{con "robz_bleed minor start"}
							{call "bleed_quiet_reset"}
							{call "bleed_tick"}
							else tagged "human_bleed_minor"
							{call "bleed_minor_again"}
						}
					}
				}
			}
		}
	}
	; minorbleed 2026-12-04: WORSENING, the one place to tune it [E]. Minor turns major on the 3rd minor start in all:
	;   the first start plus 2 more qualifying hits while it runs. human_bleed_minor_2 = two starts seen. To change the
	;   number, add or remove one count rung (one tag) here and name that tag in "bleed_worsen" and "bleed_end".
	;   Reading [I] of the owner words "if the tag is prompted multiple times".
	{on "bleed_minor_again"
		{if tagged "human_bleed_minor_2"
			{call "bleed_worsen"}
			else
			{tags add "human_bleed_minor_2"}
			{con "robz_bleed minor again"}
		}
	}
	; minorbleed 2026-12-04: minor becomes major. The tick timer runs on; its next tick takes the major amount.
	{on "bleed_worsen"
		{tags remove "human_bleed_minor"}
		{tags remove "human_bleed_minor_2"}
		{tags add "human_bleed_major"}
		{damage_report "body" "<c(dd0000)>bleeding - worse"}
		{talk "injuring"}
		{con "robz_bleed worse"}
	}
	; bleedfix-20261128: one bleed tick every 5 s. Named delay so "bleed_end" can kill it.
	; The loop ends when the man is dead, no longer tagged, AI-controlled or in a vehicle.
	; minorbleed 2026-12-04: the amount goes by class. MAJOR 10 HP per tick (as before). MINOR 2.5 HP per tick = 1/4
	;   (owner: "at 1/4 damage rate"; health_damage_count reads a float, eIA_Actor.cpp:788-790 [V code]).
	;   Was: ("health_damage" c(10)) on every tick, no class.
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
				else tagged "human_bleed_major"
				; ALERT robz_bleed_both_classes (minorbleed 2026-12-04, notes/robz-script-alerts.md): both class tags at once; major counts
				{if tagged "human_bleed_minor" {con "ROBZ-ALERT robz_bleed_both_classes: a man carries human_bleed_major and human_bleed_minor at once, the tick takes the major amount, in human.inc bleed_tick"}}
				; ALERT robz_bleed_count_over_limit (minorbleed 2026-12-04): the minor start count outlived the switch to major
				{if tagged "human_bleed_minor_2" {con "ROBZ-ALERT robz_bleed_count_over_limit: the minor start count tag human_bleed_minor_2 is still set while major bleeding runs, in human.inc bleed_tick"}}
				("health_damage" c(10))
				{damage_report "body" "<c(dd0000)>bleeding"}
				{call "bleed_tick"}
				else tagged "human_bleed_minor"
				("health_damage" c(2.5))
				{damage_report "body" "<c(ee7700)>minor bleeding"}
				{call "bleed_tick"}
				else	; ALERT robz_bleed_tick_no_class (minorbleed 2026-12-04): bleeding runs with no class tag; it is ended
				{con "ROBZ-ALERT robz_bleed_tick_no_class: a bleed tick found human_bleeding but neither human_bleed_major nor human_bleed_minor, bleeding ended, in human.inc bleed_tick"}
				{call "bleed_end"}
			}
		}
	}
	; bleedfix-20261128: self-stop, the owner's rule. Bleeding stops by itself when the man has
	; been still (any stance), has not fired and has not been hit, all for the quiet time.
	; Every bullet hit, blast hit, own shot, move start and move stop calls "bleed_quiet_reset",
	; which restarts this one named delay. No bandage is used and no health comes back.
	; QUIET TIME = 10 seconds. To change it, change the 10 after "delay" below (the only place).
	; 2026-12-04 owner: "Auto bleed stop should happen after 10 seconds of not doing anything": was 6.
	{on "bleed_quiet_reset"
		{if tagged "human_bleed_loop"
			{delay 10 "bleed_quiet_timer"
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
					else tagged "as64_in_melee"	; AS64 moves him in close combat without {on move on}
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
	; minorbleed 2026-12-04 (owner: "Both end the same way"): heal, vehicle, death, AI control and the quiet self-stop all
	;   come here for both classes; the class and count tags are cleared too. Was: only human_bleeding and human_bleed_loop.
	{on "bleed_end"
		{tags remove "human_bleeding"}
		{tags remove "human_bleed_loop"}
		{tags remove "human_bleed_major"}
		{tags remove "human_bleed_minor"}
		{tags remove "human_bleed_minor_2"}
		{kill_delay "bleed_tick_timer"}
		{kill_delay "bleed_quiet_timer"}
		; ALERT robz_bleed_end_tag_left (minorbleed 2026-12-04, notes/robz-script-alerts.md): a bleeding tag survived the removal above
		{if tagged "human_bleeding" {con "ROBZ-ALERT robz_bleed_end_tag_left: human_bleeding is still set after bleed_end, in human.inc bleed_end"}
			else tagged "human_bleed_loop" {con "ROBZ-ALERT robz_bleed_end_tag_left: human_bleed_loop is still set after bleed_end, in human.inc bleed_end"}
			else tagged "human_bleed_major" {con "ROBZ-ALERT robz_bleed_end_tag_left: human_bleed_major is still set after bleed_end, in human.inc bleed_end"}
			else tagged "human_bleed_minor" {con "ROBZ-ALERT robz_bleed_end_tag_left: human_bleed_minor is still set after bleed_end, in human.inc bleed_end"}
			else tagged "human_bleed_minor_2" {con "ROBZ-ALERT robz_bleed_end_tag_left: human_bleed_minor_2 is still set after bleed_end, in human.inc bleed_end"}
		}
	}
	; minorbleed 2026-12-04 (owner: "The blast zones fragmentation percent chance should also chance bleeding based on the
	;   established realistic amounts of receiving some shrapnel"): one roll per burst at the nearest zone marked by
	;   blast_hit_main. Chance = the chance a man in that zone takes at least one casualty fragment (79 J): the real law
	;   P = exp(-(r/R)^2) of notes/robz-blast-curve-proposal.md 7.2, averaged over the ground of each zone for 18 rounds
	;   (grenades to 203 mm) on the layers of today, the median taken [W]. Zone by layer energy: near 0.3-0.59 (0.45),
	;   mid 0.1-0.3 (0.37), far 0.1 and less (0.30). A fragment wound = minor bleeding; "frag_wound" makes 22 % of them
	;   major, so a major start per blast hit stays at or under the 10 % of before (near 0.45 x 0.22 = 0.099).
	;   Was: {if rand 0.1} major on every blast hit.
	{on "frag_roll"
		{tags remove "human_frag_wait"}
		{if not dead
			{if tagged "human_frag_near" {if rand 0.45 {call "frag_wound"}}
				else tagged "human_frag_mid" {if rand 0.37 {call "frag_wound"}}
				else tagged "human_frag_far" {if rand 0.30 {call "frag_wound"}}
				else	; ALERT robz_frag_roll_no_zone (minorbleed 2026-12-04, notes/robz-script-alerts.md): the roll found no zone mark
				{con "ROBZ-ALERT robz_frag_roll_no_zone: frag_roll ran with no human_frag_near, mid or far tag, no fragment roll, in human.inc frag_roll"}
			}
		}
		{tags remove "human_frag_near"}
		{tags remove "human_frag_mid"}
		{tags remove "human_frag_far"}
	}
	; minorbleed 2026-12-04: MAJOR SHARE of fragment wounds = 0.22 [I] (the one place): keeps a major start per blast hit
	;   at or under the 10 % of before in every zone.
	{on "frag_wound"
		{if rand 0.22 {call "bleeding"} else {call "bleed_minor"}}
	}
	; canister build 2026-11-29: blast_hit dispatcher. A blast with any source (shell, grenade, mine, bomb: stuff "" is true
	; whenever there is a source, eTags.cpp:29-32, eIA_If.cpp:332-345 [V]) or of energy 0.0002 and up goes to the old
	; handler "blast_hit_main", unchanged. A sourceless blast of energy 0.0001-0.0002 is a ring of a canister carrier
	; (dummy.inc canister_carrier_*): it rolls a kill with the chance coded in its energy and does nothing else [I, T].
	{on blast_hit overload
		{if stuff ""	{call "blast_hit_main"}	; any blast with a source: as before 2026-11-29
				{if stuff "canister" {if not min_energy 0.0002 {con "ROBZ-ALERT robz_canister_ring_with_source: a blast of 0.0002 or less carrying the canister round as its source reached a man: a ring with a source goes to blast_hit_main and kills nobody, in human.inc blast_hit"}}}	; ALERT robz_canister_ring_with_source 2026-11-29 (owner: "1 yes", alerts that cost a small test or one timer per shot), notes/robz-script-alerts.md: the canister round has no blast of its own, so a canister-tagged blast here is a ring that carries a source. One test per sourced blast; runs after the call, changes nothing
				{if stuff "shrapnel" {if not min_energy 0.0002 {con "ROBZ-ALERT robz_shrapnel_ring_with_source: a blast of 0.0002 or less carrying the shrapnel round as its source reached a man: a ring with a source goes to blast_hit_main and kills nobody, in human.inc blast_hit"}}}	; ALERT 2026-11-29 (shrapnel build 2026-11-29): as the canister alert above
			else min_energy 0.0002	{call "blast_hit_main"}	; sourceless, stronger than any ring code: as before 2026-11-29
			else min_energy 0.0001	{call "canister_ring"}	; ring codes 0.000105-0.000195 2026-11-29
			else	{call "blast_hit_main"}	; weaker than any ring code: as before 2026-11-29
		}
		{if min_energy 0.099 {call "robz_auto_smoke_hit"}}	; 2026-12-05 owner: "Build the auto smoke out based on plan." (autosmoke2 part 1; earlier: "The auto smoke should trigger on 20mm + energy blasts."): only a blast of 0.1 and up (strictly above 0.099) deploys: 0.1 is the lowest in-radius figure of the 20 mm HE blast (20x105B HE, fg_minimum_low 0.8: 0.1 out to 4.8 m; 20 mm AA HE reaches 0.1 at 2.0 m) [T]; canister ring codes (0.0001-0.0002) and weaker blasts no longer deploy. Bullet hits deploy as before. Was: {call "robz_auto_smoke_hit"} on any blast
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
			else min_energy 0.0001025 {if rand 0.05 {call "canister_kill"}}	; code 0.000105 = p 0.05
			else	; ALERT robz_canister_ring_no_band (2026-11-29, notes/robz-script-alerts.md): energy 0.0001-0.0001025, below the lowest ring code; reached only when no band above holds
			{con "ROBZ-ALERT robz_canister_ring_no_band: sourceless blast of 0.0001-0.0001025 on a man matches no ring band, in human.inc canister_ring"}
		}
	}
	; one ring kill (2026-11-29): the same damage as a canister ball strike (effector "canister" in process_bullet_hit above)
	{on "canister_kill"
		{health_damage_count 500
			{effects "" "hit" "hit" "die" "die"}
		}
	}
	{on "blast_hit_main"	; was {on blast_hit overload}; now called by the dispatcher above (canister build 2026-11-29)
		{call "bleed_quiet_reset"}	; bleedfix-20261128: a blast hit restarts the bleeding quiet time
		; minorbleed 2026-12-04 (owner: "The blast zones fragmentation percent chance should also chance bleeding based on the
		;   established realistic amounts of receiving some shrapnel"): the flat roll is gone; the fragment zone mark is at the end
		;   of this handler and "frag_roll" rolls once per burst. Was: {if rand 0.1 {tags add "human_bleeding"}{call "bleeding"}}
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
		; minorbleed 2026-12-04: fragment zone mark, after the damage (a man the blast killed gets no roll). Player men outside
		;   vehicles only (no one else bleeds). Zone by the energy this layer brings; above 0.59 the flat step above kills.
		;   Every layer of one burst marks; "frag_roll" rolls once, 0.05 s later, at the nearest zone marked.
		{if user_control
			{if not linked "vehicle"
				{if not dead
					{if not min_energy 0.59
						{if min_energy 0.3 {tags add "human_frag_near"}
							else min_energy 0.1 {tags add "human_frag_mid"}
							else {tags add "human_frag_far"}
						}
						{if not tagged "human_frag_wait"
							{tags add "human_frag_wait"}
							{delay 0.05 "frag_roll_timer"
								{call "frag_roll"}
							}
						}
					}
				}
			}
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
			{if tagged "as64_in_melee"	; a man killed in AS64's close combat: AS64 shows the blood at the wound; here only its sound. Was: {spawn "bloodsparks_small"} always
				{start_sound "human/hit/"}
				else
				{spawn "bloodsparks_small"}
			}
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
			{if able "select" {tags add "robz_burn_select"}}	; 2026-12-22 (owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"): B-25, remembers that he could be selected, burn_scream gives it back when water saves him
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
					; 2026-12-22 (owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"): B-25, a man saved by water can be selected again, only if he could be before the fire. Was: nothing, he stayed out of reach for good
					{if tagged "robz_burn_select"
						{tags remove "robz_burn_select"}
						{able select 1}
					}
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
		; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A12b): the increase adds js only when it is not set yet. Was {if tagged "js"},
		;   which added a tag already present, so a damaged gun never jammed more.
		{if "ingame_jam_modifiers" {if tagged "jamre" {if not tagged "js" {if rand 0.0055 {tags add "js"}{delay 0.2{damage_report "body" "<c(ff0000)>."}}}}}} ;increase jam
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
		; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A12c): ptrw is cleared on every weapon link and set again only
		;   for an anti-tank rifle below; no other branch removed it, so a soldier who once held one never threw a spent case.
		;   Was: none.
		{tags remove "ptrw"}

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
			; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"): branch removed, no weapon, ammunition or
			;   def in RobZ over vanilla carries bolt_r280 (inherited tags counted), so the entity tag was never added.
			;   Was: else stuff "bolt_r280" {tags add "bolt_r280"}
			; ALERT robz_dead_tag_returned (2026-12-03): a weapon carries bolt_r280 again; its bolt branch (recoveryTime 2.80 s) was removed,
			;   so the gun takes the bolt_action fallback speed. Costs one tag test, only for a weapon that matched no class above.
			else stuff "bolt_r280" {con "ROBZ-ALERT robz_dead_tag_returned: a weapon carries bolt_r280, its removed bolt branch is needed again, in human.inc link_weapon"}
		}
		; jamweapon-20261128: which gun model is in hand now, and is it jammed? jam_cur sets
		; cur_<model> (human_jam_models.inc), jam_recheck switches hand_right off for a
		; jammed model and on for any other. Work and its animation stop on a gun change;
		; drawing a jammed gun shows "jammed" at once.
		; mountonly 2026-12-22 (owner: "50 cal should be blocked from firing in a single soldiers hands"): a gun tagged mount_only (.50 M2,
		;   AN/M2, DShK, 13.2 Hotchkiss) can be carried, not fired: jam_recheck below keeps hand_right off while it is in hand.
		;   Tripods and vehicles fire from their own weapon place and do not run this. Was: none.
		{if stuff "mount_only"
			{tags add "mount_only"}
			{damage_report "body" "<c(9e8af6)>needs a mount to fire"}
			else
			{tags remove "mount_only"}
		}
		{call "jam_cur"}
		{call "bayonet_link"}	; human_bayonet.inc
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
	(include "human_bayonet.inc")	; 2027-01-01 close combat: the bayonets at the muzzle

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
			else tagged "mount_only"	; mountonly 2026-12-22 (owner: "50 cal should be blocked from firing in a single soldiers hands"): was no such branch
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
			{if tagged "jam_held" {if not tagged "as64_in_melee" {if not tagged "moving" {if not senseless {if not linked "vehicle" {if not linked "car" {if not linked "cannon" {if not swimming	; as64_in_melee: he fights hand to hand (AS64)
				{tags add "jam_free"}
			}}}}}}}}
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
		{if rand 0.3 {start_sound "weapon/reload/jam"}} ; 2026-12-25 owner: "Fix the missing ones as you see fit": the jam sound picked a random file of all reload sounds, cannon breeches included; now a small-arms bolt or magazine sound. Was: {start_sound "weapon/reload"}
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
		{call "spawn_shell"}{start_sound "weapon/reload/jam"} ;the evil shell has been removed. ; 2026-12-25 owner: "Fix the missing ones as you see fit": the jam-clear sound picked a random file of all reload sounds, cannon breeches included. Was: {start_sound "weapon/reload"}
		{talk "jubilation"} ;soldier "get ready for medals!"
		{if not dead {if able "select" {if not senseless
			{damage_report "body" "<c(00ff00)>jam fixed"}
			; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A12a): the pending clear of this jam is cancelled and the
			;   old modifier is used up here, then the new roll stands until the next jam. Was: no cancel, the clear came later.
			{kill_delay "robz_jam_mod_clear"}
			{tags remove "jamca"}
			{tags remove "jamre"}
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
		; minorbleed 2026-12-04 (owner: "All damage over 10 should cause a new minor bleeding class"): the 50 HP hand wound starts minor bleeding.
		;   Was: {if rand 0.2 ("health_damage" c(50)) }
		{if rand 0.2 ("health_damage" c(50)) {call "bleed_minor"}} ;hangfire damage to hands
		{delay 0.3 {talk "injuring"}}
		{if tagged "hfixed"
			{tags remove "hangfire"}
			{tags remove "hfixed"}
			{call "jam_recheck"}	; jamweapon-20261128: was weapon_work hand_right 1; stays off if the gun in hand is jammed
			}	; 2026-12-05 owner: "fix issues and build tools as needed" (job sortfix): no {on hand_right} handler exists, the call did nothing (the jam_recheck call above does the work); was {call "hand_right"} } (call turned into this comment)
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
		; ALERT robz_mount_only_fired (2026-12-22, notes/robz-script-alerts.md): a man fired a gun that needs a mount; jam_recheck should have switched the hand off
		{if tagged "mount_only" {con "ROBZ-ALERT robz_mount_only_fired: a soldier fired a mount-only gun from his hands, in human.inc on fire hand_right"}}
		; bolt-action cycling (from Bolt-Action Animation mod), speed matched to each rifle's recoveryTime
		; animation length at 30 fps: standing 1.90s, prone 1.37s; speed = length / (recoveryTime - 0.2)
		{if tagged "as64_in_melee"	; AS64's close combat plays his clips: no bolt clip over his blow
			{kill_delay "start_bolt"}
			else tagged "bolt_r075"	; recoveryTime 0.75s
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
			; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"): branch removed with the bolt_r280 stuff test
			;   (the entity tag bolt_r280 is never added any more). Was, line by line:
;			else tagged "bolt_r280"	; recoveryTime 2.80s
;			{delay 0.2 "start_bolt"
;				{if tagged "cover_stand"
;					{ani_wind "stand_assault-fire_rifle_up" end}
;					{ani_wind "stand_assault-fire_rifle_down" end}
;					{ani_play "bolt_gun" 0.73}
;					else not lying
;					{ani_play "bolt_gun" 0.73}
;					else
;					{ani_play "bolt_gun_lie" 0.53}
;				}
;				{delay 2.60 "reset_recoil_ani"
;					{if not tagged "moving"
;						{if lying
;							{ani_wind "lie_from_squat_gun" end}
;							else tagged "cover_stand"
;							{ani_wind "cover_from_snipe_gun" begin}
;						}
;					}
;				}
;			}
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
							; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A12a):
							;   the clear of the jam modifiers is one named delay (robz_jam_mod_clear, same 6.6 s +- 1 s); jam_fix cancels
							;   it, so a modifier rolled by the fix of this jam is no longer removed by the clear of this same jam. Was:
							;   {delay 1.6 {delay 5 1 ...}} unnamed, which removed the new jamca or jamre of a fix made within 6.6 s.
							{delay 6.6 1 "robz_jam_mod_clear" {if tagged "jamca" {if rand 0.1 {damage_report "body" "<c(9e8af6)>it still jammed!?"}} {tags remove "jamca"}}{if tagged "jamre" {if rand 0.1 {damage_report "body" "<c(9e8af6)>jammed again huh"}} {tags remove "jamre"}}}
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
	; AS64's close combat takes his body: the bolt and jam clips stop, or they would run over his blow. AS64 calls this and
	; gives him the tag as64_in_melee until it is over; the original game and an older AS64 do neither.
	{on "as64_melee_begin"
		{view show "bayonet_fight"}	; human_bayonet.inc; its end event takes the bayonet off
		{kill_delay "start_bolt"}
		{kill_delay "reset_recoil_ani"}
		{ani_stop "bolt_gun"}
		{ani_stop "bolt_gun_lie"}
		{if tagged "jam_working" {call "jam_ani_stop"}}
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

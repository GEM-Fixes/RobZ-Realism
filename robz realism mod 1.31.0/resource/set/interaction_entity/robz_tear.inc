; ============================================================================================================
; robz_tear.inc - one piece tear rule for guns and wheels: what comes off, by cause (RobZ Realism 1.31.0, AS64)
; ============================================================================================================
; 2026-12-04 owner: "Also make sure the piece tear script applies as much as possible realistically and ubiformally".
;   New file, defines only; included once by entity.set after robz_sa_class.inc and before vehicle.inc, so every
;   user (car.inc, moto.inc, cannon.inc) sees the defines. Nothing here runs by itself. Was: none.
; Rule (all chances [E]): a blast lifts or rips light, exposed parts; a solid shot breaks or holes things but does
;   not throw them; an ammunition or HE-load detonation throws heavy parts; a burn-out throws nothing.
;   Towed guns (cannon.inc cannon):
;     shield (own bone)      blast E 2.5-6: 0.5   E over 6: 1.0   AP: break only
;     wheel                  blast E 1.5-2.5: flat   E 2.5-6: 0.4 else flat   E over 6: 1.0   shell pierce: flat
;     trail leg standl/r*    blast E 2.5-6: 0.3   E over 6: 0.8   shell 75 mm and up pierce: 0.3
;     upper carriage turret* blast E over 9: 0.3 (owner Q1)   detonation death: 0.5 (up 6)   never otherwise
;     part1..6 (wreck)       detonation death: 0.5 each; quiet wreck after a blast (owner Q2): 0.5 each
;   Wheels of cars, trucks, armoured cars, half-tracks (car.inc):
;     bullet, fragment, 20 mm through a tyre: hole (robz_tyre_hole, unchanged); shell pierce: flat
;     blast E 1.5-3 or mine E 1.5-2.5: flat; blast E over 3 or mine E over 2.5: tear
;     tear on 4 wheels: stops; on 6 or 8 wheels: slow, the 2nd torn wheel stops; half-track front wheel: slow
;     death by explosion (explosion gate passed, tag nx_ok): each wheel 0.25 (motorcycles too); burn-out, crush,
;     collision: none
; Users:   cannon.inc (cannon, mortar, flak18a, flak36a), car.inc (car, wheeled vehicle, wheeled_6, wheeled_8),
;          moto.inc (moto)
; Tags:    robz_torn_<bone> (a named bone was torn here), robz_tear_blast (a blast hit in the last 0.5 s),
;          robz_tear_qblast (quiet gun wreck that followed a blast), robz_tear_no_wheel (def tag: the wheels ride a
;          carriage bone, flat only), robz_tear_nb_said, robz_tear_np_said, robz_tear_wc_said, robz_tear_nl_said,
;          robz_tear_dw_said (one alert per entity)
; Alerts:  robz_tear_no_bone        a named tear found no bone of that name on the model (model gap)
;          robz_tear_wheel_no_part  a wheel-tagged volume has no wheel part, so a flat cannot be set
;          robz_tear_wheel_class_low more wheels destroyed than the wheel class block allows (wrong class block)
;          robz_tear_gun_no_link    a gun lost a wheel but its model has no tow link bone link1
;          robz_tear_death_no_wheel a vehicle died by explosion and none of the known wheel bones is on its wreck
; Records: E:/arsenal-tmp/wave23/tear.records.md
; ------------------------------------------------------------------------------------------------------------

; robz_tear_bone: tear one named bone of a live unit, once; alert when the model has no such bone.
;   %0 bone name, %1 piece class. Used for trail legs and upper carriages of guns.
;   e.g. ("robz_tear_bone" args standl piece_large_steel); args are bare words, never quoted
(define "robz_tear_bone"
	{if not tagged "robz_torn_%0"
		{if bone "%0" visible
			{tags add "robz_torn_%0"}
			{spawn "spheredust_small"}
			; 2026-12-10 owner: "torn off components should always be black" destroy with the not-black alert (robz_torn_cur).
			;   Was: {component destroy} with no check.
			("robz_torn_cur")
			{tear "%1" bone "%0"
				{volumes disable bullet contact blast}
				{impulse up 6 4 dir 7 3}
			}
			{impulse up 0.3}
			else bone "%0"
			{tags add "robz_torn_%0"}
			else
			{if not tagged "robz_tear_nb_said"
				{tags add "robz_tear_nb_said"}
				{con "ROBZ-ALERT robz_tear_no_bone: a tear row found no bone %0 on this model, nothing torn (model gap, once per unit), in robz_tear.inc robz_tear_bone"}
			}
		}
	}
)

; robz_tear_shield: tear a gun shield on its own bone, once. %0 shield volume name: the bone of that name is torn;
;   when the model has no such bone, the main shield bone "shield" is torn instead (shield plates on the shield bone,
;   e.g. 155mm_mle1917 shield1). Quiet when neither bone is there (the shield rides the carriage bone and stays
;   break-only, by design: 49 guns, model gap).
;   e.g. ("robz_tear_shield" args shield_front)
(define "robz_tear_shield"
	{if bone "%0" visible
		{if not tagged "robz_torn_%0"
			{tags add "robz_torn_%0"}
			; 2026-12-10 owner: "torn off components should always be black" the shield part is destroyed before the tear (robz_torn, robz_redblack.inc).
			;   Was: the torn shield stayed working or broken (red).
			("robz_torn" p(shield))
			{tear "piece_large_steel" bone "%0" id "shield"
				{volumes disable bullet contact blast}
				{impulse up 0.5 0.5 dir 3 1.5 cx 1 1 cy 1 1 no_position}
			}
		}
		else bone "shield" visible
		{if not tagged "robz_torn_shield"
			{tags add "robz_torn_shield"}
			; 2026-12-10 owner: "torn off components should always be black" the shield part is destroyed before the tear (robz_torn, robz_redblack.inc).
			;   Was: the torn shield stayed working or broken (red).
			("robz_torn" p(shield))
			{tear "piece_large_steel" bone "shield" id "shield"
				{volumes disable bullet contact blast}
				{impulse up 0.5 0.5 dir 3 1.5 cx 1 1 cy 1 1 no_position}
			}
		}
	}
)

; robz_tear_gun_shield_blast: shield rows of the gun blast table. %0 shield volume and bone name.
(define "robz_tear_gun_shield_blast"
	{if min_energy 6
		("robz_tear_shield" args %0)
		else min_energy 2.5
		{if rand 0.5
			("robz_tear_shield" args %0)
		}
	}
)

; robz_tear_gun_stand: tear one trail leg, mark its side, and drop the gun body (link1) when both sides are gone.
;   %0 leg bone, %1 own side tag (standl_tear or standr_tear), %2 other side tag.
;   The link1 rows are the 2026-12-03 rows of cannon.inc (alert robz_stand_link_twice kept), moved here.
(define "robz_tear_gun_stand"
	{if not tagged "robz_torn_%0"
		("robz_tear_bone" args %0 piece_large_steel)
		{if tagged "robz_torn_%0"
			{tags add "%1"}
			{if tagged "%2"
				{if tagged "stand_link_torn"
					{con "ROBZ-ALERT robz_stand_link_twice: the gun body link1 is torn a second time after leg %0, the first tear did not remove it, in robz_tear.inc robz_tear_gun_stand"}
				}
				{tags add "stand_link_torn"}
				{tear "piece_medium_steel" bone "link1"
					{impulse up 0 1}
					{delete}
				}
			}
		}
	}
)

; robz_tear_gun_stand_blast: trail leg rows of the gun blast table. %0 leg volume and bone, %1 own side tag, %2 other.
(define "robz_tear_gun_stand_blast"
	{if volume "%0"
		{if min_energy 6
			{if rand 0.8
				("robz_tear_gun_stand" args %0 %1 %2)
			}
			else min_energy 2.5
			{if rand 0.3
				("robz_tear_gun_stand" args %0 %1 %2)
			}
		}
	}
)

; robz_tear_gun_stand_pierce: trail leg row for a shell of 75 mm and up through the leg. %0..%2 as above.
(define "robz_tear_gun_stand_pierce"
	{if volume "%0"
		{if stuff "shell_medium"
			{if rand 0.3 ("robz_tear_gun_stand" args %0 %1 %2)}
			else stuff "shell_big"
			{if rand 0.3 ("robz_tear_gun_stand" args %0 %1 %2)}
			else stuff "shell_big_no_filler"
			{if rand 0.3 ("robz_tear_gun_stand" args %0 %1 %2)}
			else stuff "shell_verybig"
			{if rand 0.3 ("robz_tear_gun_stand" args %0 %1 %2)}
			else stuff "shell_maximum"
			{if rand 0.3 ("robz_tear_gun_stand" args %0 %1 %2)}
		}
	}
)

; robz_tear_gun_turret_blast: owner Q1 row for towed guns: a very large blast (E over 9) may throw the upper
;   carriage (0.3). %0 carriage volume and bone (turret, turret1..turret4).
(define "robz_tear_gun_turret_blast"
	{if volume "%0"
		{if min_energy 9
			{if rand 0.3
				("robz_tear_bone" args %0 piece_large_steel)
				; 2026-12-10 owner: "torn off components should always be black" the barrel goes with the carriage: once the gun bone is gone, part gun is destroyed (0.1 s later, the tear runs on a 0 s timer).
				;   Was: the thrown barrel stayed working or broken (red).
				{delay 0.1 {if not bone "gun" ("robz_torn" p(gun))}}
			}
		}
	}
)

; robz_tear_flat: a wheel hit that does not tear it lets the tyre down (wheel part broken). Alert when the hit
;   volume has no wheel part (def gap: wheel tag without a wheel component).
(define "robz_tear_flat"
	{if component "wheel"
		{if work
			{component break}
			; 2026-12-10 owner: "batch make sure all components can transition from red damaged to black destroyed by all means" a flat wheel hit by the flat band again: 0.5 torn off (tear_wheel, part destroyed).
			;   Was: nothing on a flat wheel (if work only).
			else broken
			{if rand 0.5 {call "tear_wheel"}}
		}
		else
		{if not tagged "robz_tear_np_said"
			{tags add "robz_tear_np_said"}
			{con "ROBZ-ALERT robz_tear_wheel_no_part: a wheel volume has no wheel part, no flat set (def gap, once per unit), in robz_tear.inc robz_tear_flat"}
		}
	}
)

; robz_tear_wheel_piece: the torn wheel itself (the wheel bone of the hit volume flies off). Shared by guns and
;   vehicles; the rows are the old car.inc tear_wheel rows.
(define "robz_tear_wheel_piece"
	{spawn "spheredust_small"}
	; 2026-12-10 owner: "torn off components should always be black" destroy with the not-black alert (robz_torn_cur).
	;   Was: {component destroy} with no check.
	("robz_torn_cur")
	{tear "piece_medium_steel" bone from_volume id "wheel"
		{volumes disable bullet contact blast}
		{impulse up 6 4 dir 7 3}
	}
	{impulse up 0.3}
)

; robz_tear_vehicle_wheel: the one tear_wheel for 4, 6 and 8 wheels. %0 destroyed wheels (this one included) that
;   stop the vehicle: 1 for 4 wheels, 2 for 6 and 8 wheels. %1 destroyed wheels that cannot happen in this class
;   (5, 7, 9): the alert says the def sits in the wrong wheel block. A half-track (a working track part) is never
;   stopped by a wheel: it loses steering and runs slow (check_work_mover).
(define "robz_tear_vehicle_wheel"
	("robz_tear_wheel_piece")
	{if not work "track" 1
		{if destroyed "wheel" %0
			{set "wheel_teared" 1}
			{delay 1 {impulse up 0.1}}
		}
	}
	{if destroyed "wheel" %1
		{if not tagged "robz_tear_wc_said"
			{tags add "robz_tear_wc_said"}
			{con "ROBZ-ALERT robz_tear_wheel_class_low: %1 or more wheels destroyed, more than this wheel class block allows (wrong wheeled block, once per unit), in robz_tear.inc robz_tear_vehicle_wheel"}
		}
	}
	{call "check_work_mover"}
)

; robz_tear_vehicle_wheel_blast: wheel rows of a vehicle blast. Mine: E over 2.5 tears, E 1.5-2.5 flat.
;   Other blast: E over 3 tears, E 1.5-3 flat.
(define "robz_tear_vehicle_wheel_blast"
	{if volume "wheel"
		{if stuff "mine"
			{if min_energy 2.5
				{call "tear_wheel"}
				else min_energy 1.5
				("robz_tear_flat")
			}
			else min_energy 3
			{call "tear_wheel"}
			else min_energy 1.5
			("robz_tear_flat")
		}
	}
)

; robz_tear_death_wheel: one wheel of a wreck flies off at 0.25 on a death by explosion. %0 wheel bone.
;   Quiet when the wreck model has no such bone.
(define "robz_tear_death_wheel"
	{if bone "%0" visible
		{if rand 0.25
			{tear "piece_medium_steel" bone "%0" id "wheel"
				{volumes disable bullet contact blast}
				{impulse up 6 4 dir 7 3}
				{delay_effect 10 5 "pause"}
			}
		}
	}
)

; robz_tear_death_wheels: all wheel bone spellings used by RobZ cars, trucks, armoured cars and half-tracks.
;   Runs only on a death by explosion (tag nx_ok) and never on crush. Alert once when none of them is on the wreck.
(define "robz_tear_death_wheels"
	{if tagged "nx_ok"
		{if not "crush"
			("robz_tear_death_wheel" args wheell)
			("robz_tear_death_wheel" args wheelr)
			("robz_tear_death_wheel" args wheell1)
			("robz_tear_death_wheel" args wheell2)
			("robz_tear_death_wheel" args wheell3)
			("robz_tear_death_wheel" args wheell4)
			("robz_tear_death_wheel" args wheelr1)
			("robz_tear_death_wheel" args wheelr2)
			("robz_tear_death_wheel" args wheelr3)
			("robz_tear_death_wheel" args wheelr4)
			; 2026-12-06 owner: "Add rear wheels to the wheel check": the alert now looks at all ten wheel bones the rows above use
			;   (was front bones only, so the BM-13 wreck with wheell2 wheell3 gave a false alert).
			{if not bone "wheell"
				{if not bone "wheelr"
					{if not bone "wheell1"
						{if not bone "wheelr1"
							{if not bone "wheell2"
								{if not bone "wheelr2"
									{if not bone "wheell3"
										{if not bone "wheelr3"
											{if not bone "wheell4"
												{if not bone "wheelr4"
													{if not tagged "robz_tear_dw_said"
														{tags add "robz_tear_dw_said"}
														{con "ROBZ-ALERT robz_tear_death_no_wheel: a vehicle died by explosion and its wreck has none of the bones wheell wheelr wheell1 to wheell4 wheelr1 to wheelr4, no wheel thrown, in robz_tear.inc robz_tear_death_wheels"}
													}
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
)

; robz_tear_ghost_wheel: a wheel torn off before death comes back on the wreck model as a hidden bone whose volume still holds the
;   wreck up (floating wreck). Cuts that hidden bone and with it the volume. A wheel that is still there is visible and stays.
;   2026-12-22 owner: "floating when losing all wheels on us jeep". Was: nothing, the hidden wheel volumes stayed.
;   No alert: a missing bone is the normal case here. %0 wheel bone, bare word.
(define "robz_tear_ghost_wheel"
	{if bone "%0"
		{if not bone "%0" visible
			{bone cut "%0"}
		}
	}
)

; robz_tear_ghost_wheels: every wheel bone name of cars, trucks and armoured cars. Call after set_skeleton "_xx" and after cut_parts.
(define "robz_tear_ghost_wheels"
	("robz_tear_ghost_wheel" args wheell)
	("robz_tear_ghost_wheel" args wheelr)
	("robz_tear_ghost_wheel" args wheell1)
	("robz_tear_ghost_wheel" args wheell2)
	("robz_tear_ghost_wheel" args wheell3)
	("robz_tear_ghost_wheel" args wheell4)
	("robz_tear_ghost_wheel" args wheelr1)
	("robz_tear_ghost_wheel" args wheelr2)
	("robz_tear_ghost_wheel" args wheelr3)
	("robz_tear_ghost_wheel" args wheelr4)
	("robz_tear_ghost_wheel" args wheelleft1)
	("robz_tear_ghost_wheel" args wheelleft2)
	("robz_tear_ghost_wheel" args wheelleft3)
	("robz_tear_ghost_wheel" args wheelleft4)
	("robz_tear_ghost_wheel" args wheelright1)
	("robz_tear_ghost_wheel" args wheelright2)
	("robz_tear_ghost_wheel" args wheelright3)
	("robz_tear_ghost_wheel" args wheelright4)
)

; robz_tear_gun_part: one wreck part of a gun at 0.5 (the old cannon.inc cut_part_call rows, now 0.5, was 1.0).
;   %0 part bone, quoted by the caller.
(define "robz_tear_gun_part"
	{if rand 0.5
		{tear "piece_medium_steel" bone %0
			{impulse up 8 1 dir 5 2 cx 5 2 cy 5 2 rnd_dir 10 no_position}
			{call "check_delete_part"}
		}
	}
)

; robz_tear_gun_parts: part1..6 of a gun wreck, 0.5 each, piece_medium_steel for every gun class incl. mortars.
(define "robz_tear_gun_parts"
	("robz_tear_gun_part" args "part1")
	("robz_tear_gun_part" args "part2")
	("robz_tear_gun_part" args "part3")
	("robz_tear_gun_part" args "part4")
	("robz_tear_gun_part" args "part5")
	("robz_tear_gun_part" args "part6")
)

; robz_tear_gun_death_turret: HE-load detonation of a gun throws the upper carriage of the wreck at 0.5 (up 6).
;   %0 carriage bone. Quiet when the wreck has no such bone.
(define "robz_tear_gun_death_turret"
	{if bone "%0" visible
		{if rand 0.5
			{tear "piece_large_steel" bone "%0"
				{volumes disable bullet contact blast}
				{impulse up 6 4 dir 7 3}
			}
		}
	}
)

; robz_tear_recut: a bone torn while the unit lived is cut again on the wreck model (the model swap brings it
;   back). %0 bone name.
(define "robz_tear_recut"
	{if tagged "robz_torn_%0"
		{if bone "%0"	; 2026-12-22: was visible; the swapped model hides the torn bone, so the cut never ran
			{bone cut "%0"}
		}
	}
)

; robz_tear_gun_recut: every named bone the gun rows can tear.
(define "robz_tear_gun_recut"
	("robz_tear_recut" args shield)
	("robz_tear_recut" args shield1)
	("robz_tear_recut" args shield2)
	("robz_tear_recut" args shield3)
	("robz_tear_recut" args shield4)
	("robz_tear_recut" args shield7)
	("robz_tear_recut" args shield5)
	("robz_tear_recut" args shield6)
	("robz_tear_recut" args shield8)
	("robz_tear_recut" args shield9)
	("robz_tear_recut" args shield10)
	("robz_tear_recut" args shield11)
	("robz_tear_recut" args shield12)
	("robz_tear_recut" args shield13)
	("robz_tear_recut" args shield_front)
	("robz_tear_recut" args shield_left)
	("robz_tear_recut" args shield_right)
	("robz_tear_recut" args shield_left1)
	("robz_tear_recut" args shield_right1)
	("robz_tear_recut" args standl)
	("robz_tear_recut" args standr)
	("robz_tear_recut" args standl1)
	("robz_tear_recut" args standl2)
	("robz_tear_recut" args standr1)
	("robz_tear_recut" args standr2)
	("robz_tear_recut" args turret)
	("robz_tear_recut" args turret1)
	("robz_tear_recut" args turret2)
	("robz_tear_recut" args turret3)
	("robz_tear_recut" args turret4)
)

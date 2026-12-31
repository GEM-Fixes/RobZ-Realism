{on pierce
	; 2026-12-24 godny merge: marks a pierce of real armour for the hit sound of {on bullet_hit} (define hit_sounds_pierce in tank.inc). Was: none
	("hit_sounds_pierce")
	;///////////////////////////////////////////////////////// bullet
	; 2026-12-04 owner: "Rounds and scripts": the bullet row is split by calibre class (robz_sa_class in tank.inc reads the ammo tags).
	;   Class values [E], the same in all four tank class files: engine brake / crew kill (each roll that was 0.20) / engine fire.
	;   sac_pis  pistol / SMG                                  0.05 / 0.05 / 0.00
	;   sac_rb   rifle / MG ball (also Kurz and .30 Carbine)   0.10 / 0.10 / 0.00
	;   sac_rap  rifle-calibre AP                              0.15 / 0.10 / 0.00
	;   sac_rinc rifle incendiary / API                        0.15 / 0.10 / 0.10
	;   sac_hmg  HMG 12.7-15 mm                                0.30 / 0.20 / 0.00
	;   sac_hinc HMG 12.7-15 mm incendiary                     0.30 / 0.20 / 0.10
	;   Every other argument is the old row unchanged. Was one row for every bullet: engine_brake 0.30, engine_burn 0.10, fire_engine 0.10, crew body charger body driver turret gunner_main turret commander turret gunner2 0.20.
	; 2026-12-31 owner: "These rounds should mostly kill, crew, stun, and cause component damage" and "Up the 50/dshk  it should only be a bit weaker than it was":
	;   hull break and wreck chance of each bullet row lowered (pierce_body__body_brake, pierce_body__body_destroy; the old value is beside each
	;   new one), little for 12.7-15 mm, much for rifle calibre. The crew stun of a bullet is robz_sa_stun (robz_sa_class.inc), below the rows.
	("robz_sa_class")
	{if tagged "sac_pis"
		; sac_pis pistol / SMG: engine brake 0.05, crew 0.05, engine fire 0.00
		("damage_process_pierce"
			staff(bullet)

			;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
			pierce_gun_main(0)
			pierce_front_back_track(0)
			pierce_left_right_track(0)
			pierce_inventory__explosive(0)

			pierce_crew_bail(0)
			pierce_internal_damage(0)
			pierce_body__ammo_fire(0)
			pierce_turret__ammo_fire(0)
			; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
			fire_old_ammo(0)

			pierce_transmission_break(0)
			pierce_turret_drive_break(0)
			pierce_gun_drive_break(0)
			pierce_gun_breech(0)
			;--------------------------
			pierce_body__burn(0)
			pierce_body__body_brake(0)	; was 0.05
			pierce_body__body_destroy(0)	; was 0.01
			;--------------------------
			crew_shock_time(0)
			;--------------------------
			pierce_turret__explosive(0)
			pierce_turret__tear(0)
			pierce_turret__turret_destroy(0)

			pierce_mantlet__gun_destroy(0)
			pierce_turret__gun_destroy(0)

			pierce_turret_front__turret_brake(0.08)
			pierce_turret_back__turret_brake(0.08)
			pierce_turret_left_right__turret_brake(0.08)

			pierce_turret_front__gun_brake(0.05) pierce_mantlet__gun_brake(0.05)
			pierce_turret_back__gun_brake(0.03)
			pierce_turret_left_right__gun_brake(0.03)

			;---------------------------
			pierce_engine__engine_brake(0.05)
			pierce_engine__engine_burn(0.00)
			; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
			fire_engine(0.00)
			pierce_engine__fuel_leak(0)
			shell_shatter(0)

			;Probability crew die
			;--------------------------
			pierce_body__kill_charger(0.05)
			pierce_body__kill_gunner_main(0)
			pierce_body__kill_driver(0.05)
			pierce_body__kill_commander(0)
			pierce_body__kill_gunner2(0)
			;--------------------------
			pierce_turret__kill_charger(0)
			pierce_turret__kill_gunner_main(0.05)
			pierce_turret__kill_driver(0)
			pierce_turret__kill_commander(0.05)
			pierce_turret__kill_gunner2(0.05)
		)
	}
	{if tagged "sac_rb"
		; sac_rb rifle / MG ball (also Kurz and .30 Carbine): engine brake 0.10, crew 0.10, engine fire 0.00; argument notes as in the sac_pis row
		("damage_process_pierce"
			staff(bullet)

			pierce_gun_main(0)
			pierce_front_back_track(0)
			pierce_left_right_track(0)
			pierce_inventory__explosive(0)

			pierce_crew_bail(0)
			pierce_internal_damage(0)
			pierce_body__ammo_fire(0)
			pierce_turret__ammo_fire(0)
			fire_old_ammo(0)

			pierce_transmission_break(0)
			pierce_turret_drive_break(0)
			pierce_gun_drive_break(0)
			pierce_gun_breech(0)
			pierce_body__burn(0)
			pierce_body__body_brake(0.005)	; was 0.05
			pierce_body__body_destroy(0.001)	; was 0.01
			crew_shock_time(0)
			pierce_turret__explosive(0)
			pierce_turret__tear(0)
			pierce_turret__turret_destroy(0)

			pierce_mantlet__gun_destroy(0)
			pierce_turret__gun_destroy(0)

			pierce_turret_front__turret_brake(0.08)
			pierce_turret_back__turret_brake(0.08)
			pierce_turret_left_right__turret_brake(0.08)

			pierce_turret_front__gun_brake(0.05) pierce_mantlet__gun_brake(0.05)
			pierce_turret_back__gun_brake(0.03)
			pierce_turret_left_right__gun_brake(0.03)

			pierce_engine__engine_brake(0.10)
			pierce_engine__engine_burn(0.00)
			fire_engine(0.00)
			pierce_engine__fuel_leak(0)
			shell_shatter(0)

			pierce_body__kill_charger(0.10)
			pierce_body__kill_gunner_main(0)
			pierce_body__kill_driver(0.10)
			pierce_body__kill_commander(0)
			pierce_body__kill_gunner2(0)
			pierce_turret__kill_charger(0)
			pierce_turret__kill_gunner_main(0.10)
			pierce_turret__kill_driver(0)
			pierce_turret__kill_commander(0.10)
			pierce_turret__kill_gunner2(0.10)
		)
	}
	{if tagged "sac_rap"
		; sac_rap rifle-calibre AP: engine brake 0.15, crew 0.10, engine fire 0.00; argument notes as in the sac_pis row
		("damage_process_pierce"
			staff(bullet)

			pierce_gun_main(0)
			pierce_front_back_track(0)
			pierce_left_right_track(0)
			pierce_inventory__explosive(0)

			pierce_crew_bail(0)
			pierce_internal_damage(0)
			pierce_body__ammo_fire(0)
			pierce_turret__ammo_fire(0)
			fire_old_ammo(0)

			pierce_transmission_break(0)
			pierce_turret_drive_break(0)
			pierce_gun_drive_break(0)
			pierce_gun_breech(0)
			pierce_body__burn(0)
			pierce_body__body_brake(0.01)	; was 0.05
			pierce_body__body_destroy(0.002)	; was 0.01
			crew_shock_time(0)
			pierce_turret__explosive(0)
			pierce_turret__tear(0)
			pierce_turret__turret_destroy(0)

			pierce_mantlet__gun_destroy(0)
			pierce_turret__gun_destroy(0)

			pierce_turret_front__turret_brake(0.08)
			pierce_turret_back__turret_brake(0.08)
			pierce_turret_left_right__turret_brake(0.08)

			pierce_turret_front__gun_brake(0.05) pierce_mantlet__gun_brake(0.05)
			pierce_turret_back__gun_brake(0.03)
			pierce_turret_left_right__gun_brake(0.03)

			pierce_engine__engine_brake(0.15)
			pierce_engine__engine_burn(0.00)
			fire_engine(0.00)
			pierce_engine__fuel_leak(0)
			shell_shatter(0)

			pierce_body__kill_charger(0.10)
			pierce_body__kill_gunner_main(0)
			pierce_body__kill_driver(0.10)
			pierce_body__kill_commander(0)
			pierce_body__kill_gunner2(0)
			pierce_turret__kill_charger(0)
			pierce_turret__kill_gunner_main(0.10)
			pierce_turret__kill_driver(0)
			pierce_turret__kill_commander(0.10)
			pierce_turret__kill_gunner2(0.10)
		)
	}
	{if tagged "sac_rinc"
		; sac_rinc rifle incendiary / API: engine brake 0.15, crew 0.10, engine fire 0.10; argument notes as in the sac_pis row
		("damage_process_pierce"
			staff(bullet)

			pierce_gun_main(0)
			pierce_front_back_track(0)
			pierce_left_right_track(0)
			pierce_inventory__explosive(0)

			pierce_crew_bail(0)
			pierce_internal_damage(0)
			pierce_body__ammo_fire(0)
			pierce_turret__ammo_fire(0)
			fire_old_ammo(0)

			pierce_transmission_break(0)
			pierce_turret_drive_break(0)
			pierce_gun_drive_break(0)
			pierce_gun_breech(0)
			pierce_body__burn(0)
			pierce_body__body_brake(0.01)	; was 0.05
			pierce_body__body_destroy(0.002)	; was 0.01
			crew_shock_time(0)
			pierce_turret__explosive(0)
			pierce_turret__tear(0)
			pierce_turret__turret_destroy(0)

			pierce_mantlet__gun_destroy(0)
			pierce_turret__gun_destroy(0)

			pierce_turret_front__turret_brake(0.08)
			pierce_turret_back__turret_brake(0.08)
			pierce_turret_left_right__turret_brake(0.08)

			pierce_turret_front__gun_brake(0.05) pierce_mantlet__gun_brake(0.05)
			pierce_turret_back__gun_brake(0.03)
			pierce_turret_left_right__gun_brake(0.03)

			pierce_engine__engine_brake(0.15)
			pierce_engine__engine_burn(0.10)
			fire_engine(0.20)	; 2026-12-10 (merge for worker I) owner: "greatly increase fire chance on engine hits via incendiary ammo" - "engine penetrations that is. Go by realistic numbers". Was: 0.10
			pierce_engine__fuel_leak(0)
			shell_shatter(0)

			pierce_body__kill_charger(0.10)
			pierce_body__kill_gunner_main(0)
			pierce_body__kill_driver(0.10)
			pierce_body__kill_commander(0)
			pierce_body__kill_gunner2(0)
			pierce_turret__kill_charger(0)
			pierce_turret__kill_gunner_main(0.10)
			pierce_turret__kill_driver(0)
			pierce_turret__kill_commander(0.10)
			pierce_turret__kill_gunner2(0.10)
		)
	}
	{if tagged "sac_hmg"
		; sac_hmg HMG 12.7-15 mm: engine brake 0.30, crew 0.20, engine fire 0.00; argument notes as in the sac_pis row
		("damage_process_pierce"
			staff(bullet)

			pierce_gun_main(0)
			pierce_front_back_track(0)
			pierce_left_right_track(0)
			pierce_inventory__explosive(0)

			pierce_crew_bail(0)
			pierce_internal_damage(0)
			pierce_body__ammo_fire(0)
			pierce_turret__ammo_fire(0)
			fire_old_ammo(0)

			pierce_transmission_break(0)
			pierce_turret_drive_break(0)
			pierce_gun_drive_break(0)
			pierce_gun_breech(0)
			pierce_body__burn(0)
			pierce_body__body_brake(0.045)	; was 0.05
			pierce_body__body_destroy(0.009)	; was 0.01
			crew_shock_time(0)
			pierce_turret__explosive(0)
			pierce_turret__tear(0)
			pierce_turret__turret_destroy(0)

			pierce_mantlet__gun_destroy(0)
			pierce_turret__gun_destroy(0)

			pierce_turret_front__turret_brake(0.08)
			pierce_turret_back__turret_brake(0.08)
			pierce_turret_left_right__turret_brake(0.08)

			pierce_turret_front__gun_brake(0.05) pierce_mantlet__gun_brake(0.05)
			pierce_turret_back__gun_brake(0.03)
			pierce_turret_left_right__gun_brake(0.03)

			pierce_engine__engine_brake(0.30)
			pierce_engine__engine_burn(0.00)
			fire_engine(0.00)
			pierce_engine__fuel_leak(0)
			shell_shatter(0)

			pierce_body__kill_charger(0.20)
			pierce_body__kill_gunner_main(0)
			pierce_body__kill_driver(0.20)
			pierce_body__kill_commander(0)
			pierce_body__kill_gunner2(0)
			pierce_turret__kill_charger(0)
			pierce_turret__kill_gunner_main(0.20)
			pierce_turret__kill_driver(0)
			pierce_turret__kill_commander(0.20)
			pierce_turret__kill_gunner2(0.20)
		)
	}
	{if tagged "sac_hinc"
		; sac_hinc HMG 12.7-15 mm incendiary: engine brake 0.30, crew 0.20, engine fire 0.10; argument notes as in the sac_pis row
		("damage_process_pierce"
			staff(bullet)

			pierce_gun_main(0)
			pierce_front_back_track(0)
			pierce_left_right_track(0)
			pierce_inventory__explosive(0)

			pierce_crew_bail(0)
			pierce_internal_damage(0)
			pierce_body__ammo_fire(0)
			pierce_turret__ammo_fire(0)
			fire_old_ammo(0)

			pierce_transmission_break(0)
			pierce_turret_drive_break(0)
			pierce_gun_drive_break(0)
			pierce_gun_breech(0)
			pierce_body__burn(0)
			pierce_body__body_brake(0.045)	; was 0.05
			pierce_body__body_destroy(0.009)	; was 0.01
			crew_shock_time(0)
			pierce_turret__explosive(0)
			pierce_turret__tear(0)
			pierce_turret__turret_destroy(0)

			pierce_mantlet__gun_destroy(0)
			pierce_turret__gun_destroy(0)

			pierce_turret_front__turret_brake(0.08)
			pierce_turret_back__turret_brake(0.08)
			pierce_turret_left_right__turret_brake(0.08)

			pierce_turret_front__gun_brake(0.05) pierce_mantlet__gun_brake(0.05)
			pierce_turret_back__gun_brake(0.03)
			pierce_turret_left_right__gun_brake(0.03)

			pierce_engine__engine_brake(0.30)
			pierce_engine__engine_burn(0.10)
			fire_engine(0.40)	; 2026-12-10 (merge for worker I) owner: "greatly increase fire chance on engine hits via incendiary ammo" - "engine penetrations that is. Go by realistic numbers". Was: 0.10
			pierce_engine__fuel_leak(0)
			shell_shatter(0)

			pierce_body__kill_charger(0.20)
			pierce_body__kill_gunner_main(0)
			pierce_body__kill_driver(0.20)
			pierce_body__kill_commander(0)
			pierce_body__kill_gunner2(0)
			pierce_turret__kill_charger(0)
			pierce_turret__kill_gunner_main(0.20)
			pierce_turret__kill_driver(0)
			pierce_turret__kill_commander(0.20)
			pierce_turret__kill_gunner2(0.20)
		)
	}
	{if stuff "bullet" {if not tagged "sac_pis" {if not tagged "sac_rb" {if not tagged "sac_rap" {if not tagged "sac_rinc" {if not tagged "sac_hmg" {if not tagged "sac_hinc"
		{con "ROBZ-ALERT robz_sa_row_missed: a bullet pierce got no calibre class tag, no bullet row ran, in tank_light.inc on pierce"}
	}}}}}}}
	("robz_sa_stun")	; 2026-12-31: short crew stun of a bullet that goes through hull or turret (robz_sa_class.inc). Was: no stun from bullets
	("robz_sa_class_clear")
	;///////////////////////////////////////////////////////// ptr
	; 2026-12-04 owner: "Rounds and scripts": AT rifle / 20 mm AT rifle class [E]: engine brake 0.50, crew 0.25 for each 0.20 roll, engine fire 0.05.
	;   No AT rifle round carries an inc tag (ptr.ammo is shared), so the incendiary 0.10 cannot be told apart. Was engine_brake 1.00, engine_burn 0.10, fire_engine 0.10, crew 0.20 rolls.
	("damage_process_pierce"
		staff(ptr)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(0.60)
		pierce_left_right_track(0.50)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.20)
		pierce_internal_damage(0.05)
		pierce_body__ammo_fire(0.02)
		pierce_turret__ammo_fire(0.02)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(1)

		pierce_transmission_break(0.10)
		pierce_turret_drive_break(0.10)
		pierce_gun_drive_break(0.10)
		pierce_gun_breech(0.10)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.05)
		pierce_body__body_destroy(0)
		;--------------------------
		crew_shock_time(3.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0)

		pierce_mantlet__gun_destroy(0)
		pierce_turret__gun_destroy(0)

		pierce_turret_front__turret_brake(0.10)
		pierce_turret_back__turret_brake(0.10)
		pierce_turret_left_right__turret_brake(0.10)

		pierce_turret_front__gun_brake(0.10) pierce_mantlet__gun_brake(0.15)
		pierce_turret_back__gun_brake(0.10)
		pierce_turret_left_right__gun_brake(0.10)

		;---------------------------
		pierce_engine__engine_brake(0.50)
		pierce_engine__engine_burn(0.05)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.05)
		pierce_engine__fuel_leak(0.4)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.25)
		pierce_body__kill_gunner_main(0)
		pierce_body__kill_driver(0.25)
		pierce_body__kill_commander(0)
		pierce_body__kill_gunner2(0)
		;--------------------------
		pierce_turret__kill_charger(0)
		pierce_turret__kill_gunner_main(0.25)
		pierce_turret__kill_driver(0)
		pierce_turret__kill_commander(0.25)
		pierce_turret__kill_gunner2(0.25)
	)
	;///////////////////////////////////////////////////////// 20mm
	("damage_process_pierce"
		staff(20mm)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(0.5)
		pierce_front_back_track(0.60)
		pierce_left_right_track(0.50)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.10)
		pierce_internal_damage(0.10)
		pierce_body__ammo_fire(0.03)
		pierce_turret__ammo_fire(0.03)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(1)

		pierce_transmission_break(0.08)
		pierce_turret_drive_break(0.10)
		pierce_gun_drive_break(0.10)
		pierce_gun_breech(0.07)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.05)
		pierce_body__body_destroy(0)
		;--------------------------
		crew_shock_time(4.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0.05)

		pierce_mantlet__gun_destroy(0)
		pierce_turret__gun_destroy(0)

		pierce_turret_front__turret_brake(0.02)
		pierce_turret_back__turret_brake(0.02)
		pierce_turret_left_right__turret_brake(0.02)

		pierce_turret_front__gun_brake(0.05) pierce_mantlet__gun_brake(0.10)
		pierce_turret_back__gun_brake(0.05)
		pierce_turret_left_right__gun_brake(0.05)

		;---------------------------
		pierce_engine__engine_brake(0.60)
		pierce_engine__engine_burn(0.10)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.10)
		pierce_engine__fuel_leak(0.10)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.10)
		pierce_body__kill_gunner_main(0)
		pierce_body__kill_driver(0.10)
		pierce_body__kill_commander(0)
		pierce_body__kill_gunner2(0)
		;--------------------------
		pierce_turret__kill_charger(0)
		pierce_turret__kill_gunner_main(0.10)
		pierce_turret__kill_driver(0)
		pierce_turret__kill_commander(0.10)
		pierce_turret__kill_gunner2(0.10)
	)
	;///////////////////////////////////////////////////////// 37to47
	("damage_process_pierce"
		staff(shell_minimum)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(0.90)
		pierce_left_right_track(0.80)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.50)
		pierce_internal_damage(0.20)
		pierce_body__ammo_fire(0.05)
		pierce_turret__ammo_fire(0.05)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.25)
		pierce_turret_drive_break(0.25)
		pierce_gun_drive_break(0.20)
		pierce_gun_breech(0.20)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.05)
		pierce_body__body_destroy(0)
		;--------------------------
		crew_shock_time(6.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0.10)

		pierce_mantlet__gun_destroy(0.05)
		pierce_turret__gun_destroy(0)

		pierce_turret_front__turret_brake(0.20)
		pierce_turret_back__turret_brake(0.20)
		pierce_turret_left_right__turret_brake(0.20)

		pierce_turret_front__gun_brake(0.20) pierce_mantlet__gun_brake(0.25)
		pierce_turret_back__gun_brake(0.20)
		pierce_turret_left_right__gun_brake(0.20)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.25)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(0.6)
		shell_shatter(0.15)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.25)
		pierce_body__kill_gunner_main(0.10)
		pierce_body__kill_driver(1.00)
		pierce_body__kill_commander(0.10)
		pierce_body__kill_gunner2(0.10)
		;--------------------------
		pierce_turret__kill_charger(0.10)
		pierce_turret__kill_gunner_main(1.00)
		pierce_turret__kill_driver(0.10)
		pierce_turret__kill_commander(0.25)
		pierce_turret__kill_gunner2(0.25)
	)
	;///////////////////////////////////////////////////////// 50to57 no HE filler
	("damage_process_pierce"
		staff(shell_small_no_filler)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(1.00)
		pierce_left_right_track(0.90)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.45)
		pierce_internal_damage(0.35)
		pierce_body__ammo_fire(0.04)
		pierce_turret__ammo_fire(0.04)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.35)
		pierce_turret_drive_break(0.35)
		pierce_gun_drive_break(0.30)
		pierce_gun_breech(0.30)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.10)
		pierce_body__body_destroy(0.05)
		;--------------------------
		crew_shock_time(8.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0.15)

		pierce_mantlet__gun_destroy(0.08)
		pierce_turret__gun_destroy(0.03)

		pierce_turret_front__turret_brake(0.25)
		pierce_turret_back__turret_brake(0.25)
		pierce_turret_left_right__turret_brake(0.25)

		pierce_turret_front__gun_brake(0.25) pierce_mantlet__gun_brake(0.30)
		pierce_turret_back__gun_brake(0.25)
		pierce_turret_left_right__gun_brake(0.25)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.30)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(0.2)
		shell_shatter(0.1)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.30)
		pierce_body__kill_gunner_main(0.15)
		pierce_body__kill_driver(1.00)
		pierce_body__kill_commander(0.15)
		pierce_body__kill_gunner2(0.15)
		;--------------------------
		pierce_turret__kill_charger(0.15)
		pierce_turret__kill_gunner_main(1.00)
		pierce_turret__kill_driver(0.15)
		pierce_turret__kill_commander(0.30)
		pierce_turret__kill_gunner2(0.30)
	)
	;///////////////////////////////////////////////////////// 50to57 APRC
	("damage_process_pierce"
		staff(shell_small_apcr)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(1.00)
		pierce_left_right_track(0.90)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.30)
		pierce_internal_damage(0.25)
		pierce_body__ammo_fire(0.02)
		pierce_turret__ammo_fire(0.02)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(1)

		pierce_transmission_break(0.30)
		pierce_turret_drive_break(0.30)
		pierce_gun_drive_break(0.25)
		pierce_gun_breech(0.25)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.05)
		pierce_body__body_destroy(0)
		;--------------------------
		crew_shock_time(8.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0.05)

		pierce_mantlet__gun_destroy(0.08)
		pierce_turret__gun_destroy(0.03)

		pierce_turret_front__turret_brake(0.25)
		pierce_turret_back__turret_brake(0.25)
		pierce_turret_left_right__turret_brake(0.25)

		pierce_turret_front__gun_brake(0.25) pierce_mantlet__gun_brake(0.30)
		pierce_turret_back__gun_brake(0.25)
		pierce_turret_left_right__gun_brake(0.25)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.30)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(0.7)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.30)
		pierce_body__kill_gunner_main(0.15)
		pierce_body__kill_driver(1.00)
		pierce_body__kill_commander(0.15)
		pierce_body__kill_gunner2(0.15)
		;--------------------------
		pierce_turret__kill_charger(0.15)
		pierce_turret__kill_gunner_main(1.00)
		pierce_turret__kill_driver(0.15)
		pierce_turret__kill_commander(0.30)
		pierce_turret__kill_gunner2(0.30)
	)
	;///////////////////////////////////////////////////////// 50to57
	("damage_process_pierce"
		staff(shell_small)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(1.00)
		pierce_left_right_track(0.90)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.60)
		pierce_internal_damage(0.40)
		pierce_body__ammo_fire(0.1)
		pierce_turret__ammo_fire(0.1)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.45)
		pierce_turret_drive_break(0.45)
		pierce_gun_drive_break(0.35)
		pierce_gun_breech(0.35)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.15)
		pierce_body__body_destroy(0.05)
		;--------------------------
		crew_shock_time(8.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0.15)

		pierce_mantlet__gun_destroy(0.08)
		pierce_turret__gun_destroy(0.03)

		pierce_turret_front__turret_brake(0.25)
		pierce_turret_back__turret_brake(0.25)
		pierce_turret_left_right__turret_brake(0.25)

		pierce_turret_front__gun_brake(0.25) pierce_mantlet__gun_brake(0.30)
		pierce_turret_back__gun_brake(0.25)
		pierce_turret_left_right__gun_brake(0.25)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.30)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(0.7)
		shell_shatter(0.1)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.30)
		pierce_body__kill_gunner_main(0.15)
		pierce_body__kill_driver(1.00)
		pierce_body__kill_commander(0.15)
		pierce_body__kill_gunner2(0.15)
		;--------------------------
		pierce_turret__kill_charger(0.15)
		pierce_turret__kill_gunner_main(1.00)
		pierce_turret__kill_driver(0.15)
		pierce_turret__kill_commander(0.30)
		pierce_turret__kill_gunner2(0.30)
	)
	;///////////////////////////////////////////////////////// 75-76 no HE filler
	("damage_process_pierce"
		staff(shell_medium_no_filler)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(0.50)
		pierce_left_right_track(0.40)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.65)
		pierce_internal_damage(0.55)
		pierce_body__ammo_fire(0.10)
		pierce_turret__ammo_fire(0.08)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.55)
		pierce_turret_drive_break(0.55)
		pierce_gun_drive_break(0.50)
		pierce_gun_breech(0.50)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.20)
		pierce_body__body_destroy(0.10)
		;--------------------------
		crew_shock_time(10.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0.20)

		pierce_mantlet__gun_destroy(0.13)
		pierce_turret__gun_destroy(0.08)

		pierce_turret_front__turret_brake(0.30)
		pierce_turret_back__turret_brake(0.30)
		pierce_turret_left_right__turret_brake(0.30)

		pierce_turret_front__gun_brake(0.30) pierce_mantlet__gun_brake(0.35)
		pierce_turret_back__gun_brake(0.30)
		pierce_turret_left_right__gun_brake(0.30)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.30)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(0.5)
		shell_shatter(0.075)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.20)
		pierce_body__kill_gunner_main(0.15)
		pierce_body__kill_driver(0.75)
		pierce_body__kill_commander(0.15)
		pierce_body__kill_gunner2(0.15)
		;--------------------------
		pierce_turret__kill_charger(0.15)
		pierce_turret__kill_gunner_main(0.90)
		pierce_turret__kill_driver(0.15)
		pierce_turret__kill_commander(0.20)
		pierce_turret__kill_gunner2(0.20)
	)
	;///////////////////////////////////////////////////////// 75to76 APCR/HVAP/APDS
	("damage_process_pierce"
		staff(shell_medium_apcr)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(0.50)
		pierce_left_right_track(0.40)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.50)
		pierce_internal_damage(0.35)
		pierce_body__ammo_fire(0.05)
		pierce_turret__ammo_fire(0.05)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.45)
		pierce_turret_drive_break(0.45)
		pierce_gun_drive_break(0.40)
		pierce_gun_breech(0.40)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.03)
		pierce_body__body_destroy(0.03)
		;--------------------------
		crew_shock_time(10.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0.10)

		pierce_mantlet__gun_destroy(0.15)
		pierce_turret__gun_destroy(0.10)

		pierce_turret_front__turret_brake(0.10)
		pierce_turret_back__turret_brake(0.10)
		pierce_turret_left_right__turret_brake(0.10)

		pierce_turret_front__gun_brake(0.18) pierce_mantlet__gun_brake(0.23)
		pierce_turret_back__gun_brake(0.13)
		pierce_turret_left_right__gun_brake(0.13)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.2)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(0.3)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.30)
		pierce_body__kill_gunner_main(0.20)
		pierce_body__kill_driver(1.00)
		pierce_body__kill_commander(0.20)
		pierce_body__kill_gunner2(0.20)
		;--------------------------
		pierce_turret__kill_charger(0.20)
		pierce_turret__kill_gunner_main(1.00)
		pierce_turret__kill_driver(0.20)
		pierce_turret__kill_commander(0.35)
		pierce_turret__kill_gunner2(0.35)
	)
	;///////////////////////////////////////////////////////// 75to76
	("damage_process_pierce"
		staff(shell_medium)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(1.00)
		pierce_left_right_track(1.00)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.70)
		pierce_internal_damage(0.60)
		pierce_body__ammo_fire(0.13)
		pierce_turret__ammo_fire(0.10)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.65)
		pierce_turret_drive_break(0.65)
		pierce_gun_drive_break(0.60)
		pierce_gun_breech(0.60)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.15)
		pierce_body__body_destroy(0.15)
		;--------------------------
		crew_shock_time(10.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0.05)
		pierce_turret__turret_destroy(0.15)

		pierce_mantlet__gun_destroy(0.25)
		pierce_turret__gun_destroy(0.20)

		pierce_turret_front__turret_brake(0.30)
		pierce_turret_back__turret_brake(0.30)
		pierce_turret_left_right__turret_brake(0.30)

		pierce_turret_front__gun_brake(0.30) pierce_mantlet__gun_brake(0.35)
		pierce_turret_back__gun_brake(0.30)
		pierce_turret_left_right__gun_brake(0.30)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.35)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(0.8)
		shell_shatter(0.075)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.35)
		pierce_body__kill_gunner_main(0.20)
		pierce_body__kill_driver(1.00)
		pierce_body__kill_commander(0.20)
		pierce_body__kill_gunner2(0.20)
		;--------------------------
		pierce_turret__kill_charger(0.20)
		pierce_turret__kill_gunner_main(1.00)
		pierce_turret__kill_driver(0.20)
		pierce_turret__kill_commander(0.35)
		pierce_turret__kill_gunner2(0.35)
	)
	;///////////////////////////////////////////////////////// 75to76 HEAT
	("damage_process_pierce"
		staff(heat_small)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(0.50)
		pierce_left_right_track(0.40)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.70)
		pierce_internal_damage(0.60)
		pierce_body__ammo_fire(0.15)
		pierce_turret__ammo_fire(0.15)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.35)
		pierce_turret_drive_break(0.35)
		pierce_gun_drive_break(0.30)
		pierce_gun_breech(0.30)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0)
		pierce_body__body_destroy(0)
		;--------------------------
		crew_shock_time(10.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0)

		pierce_mantlet__gun_destroy(0)
		pierce_turret__gun_destroy(0)

		pierce_turret_front__turret_brake(0.10)
		pierce_turret_back__turret_brake(0.10)
		pierce_turret_left_right__turret_brake(0.10)

		pierce_turret_front__gun_brake(0.15) pierce_mantlet__gun_brake(0.15)
		pierce_turret_back__gun_brake(0.15)
		pierce_turret_left_right__gun_brake(0.15)

		;---------------------------
		pierce_engine__engine_brake(0.50)
		pierce_engine__engine_burn(0.50)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(0.8)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.55)
		pierce_body__kill_gunner_main(0.55)
		pierce_body__kill_driver(1.00)
		pierce_body__kill_commander(0.55)
		pierce_body__kill_gunner2(0.55)
		;--------------------------
		pierce_turret__kill_charger(0.85)
		pierce_turret__kill_gunner_main(1.00)
		pierce_turret__kill_driver(0.55)
		pierce_turret__kill_commander(0.65)
		pierce_turret__kill_gunner2(0.65)
	)
	;///////////////////////////////////////////////////////// 85to105 no HE filler
	; 2026-11-29 (owner: "Add the big caliber no filler and fit it in design"): solid shot of the big class (25-pdr AP, 3.7-inch AP).
	; Odds = the 85to105 block x the 75-76 step of this file (shell_medium_no_filler / shell_medium); ratio above 1
	; kept at 1, turret tear 0 as in every no-filler block. Not run in the game [T]. robz-blast-redesign-spec.md 7.
	("damage_process_pierce"
		staff(shell_big_no_filler)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1)
		pierce_front_back_track(0.5)
		pierce_left_right_track(0.4)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.84)
		pierce_internal_damage(0.83)
		pierce_body__ammo_fire(0.14)
		pierce_turret__ammo_fire(0.1)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.76)
		pierce_turret_drive_break(0.76)
		pierce_gun_drive_break(0.71)
		pierce_gun_breech(0.71)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.2)
		pierce_body__body_destroy(0.13)
		;--------------------------
		crew_shock_time(12)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0.2)

		pierce_mantlet__gun_destroy(0.16)
		pierce_turret__gun_destroy(0.1)

		pierce_turret_front__turret_brake(0.4)
		pierce_turret_back__turret_brake(0.4)
		pierce_turret_left_right__turret_brake(0.4)

		pierce_turret_front__gun_brake(0.3) pierce_mantlet__gun_brake(0.35)
		pierce_turret_back__gun_brake(0.3)
		pierce_turret_left_right__gun_brake(0.3)

		;---------------------------
		pierce_engine__engine_brake(1)
		pierce_engine__engine_burn(0.34)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(0.63)
		shell_shatter(0.025)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.23)
		pierce_body__kill_gunner_main(0.19)
		pierce_body__kill_driver(0.75)
		pierce_body__kill_commander(0.19)
		pierce_body__kill_gunner2(0.19)
		;--------------------------
		pierce_turret__kill_charger(0.19)
		pierce_turret__kill_gunner_main(0.9)
		pierce_turret__kill_driver(0.19)
		pierce_turret__kill_commander(0.23)
		pierce_turret__kill_gunner2(0.23)
	)
	;///////////////////////////////////////////////////////// 85to105 APCR
	("damage_process_pierce"
		staff(shell_big_apcr)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(0.60)
		pierce_left_right_track(0.50)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.60)
		pierce_internal_damage(0.40)
		pierce_body__ammo_fire(0.1)
		pierce_turret__ammo_fire(0.1)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.60)
		pierce_turret_drive_break(0.60)
		pierce_gun_drive_break(0.55)
		pierce_gun_breech(0.55)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0)
		pierce_body__body_destroy(0)
		;--------------------------
		crew_shock_time(12.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0.13)

		pierce_mantlet__gun_destroy(0.25)
		pierce_turret__gun_destroy(0.15)

		pierce_turret_front__turret_brake(0.20)
		pierce_turret_back__turret_brake(0.20)
		pierce_turret_left_right__turret_brake(0.20)

		pierce_turret_front__gun_brake(0.25) pierce_mantlet__gun_brake(0.30)
		pierce_turret_back__gun_brake(0.20)
		pierce_turret_left_right__gun_brake(0.20)

		;---------------------------
		pierce_engine__engine_brake(0.75)
		pierce_engine__engine_burn(0.20)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(0.30)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.45)
		pierce_body__kill_gunner_main(0.45)
		pierce_body__kill_driver(1.00)
		pierce_body__kill_commander(0.40)
		pierce_body__kill_gunner2(0.75)
		;--------------------------
		pierce_turret__kill_charger(0.75)
		pierce_turret__kill_gunner_main(1.00)
		pierce_turret__kill_driver(0.45)
		pierce_turret__kill_commander(0.65)
		pierce_turret__kill_gunner2(0.45)
	)
	;///////////////////////////////////////////////////////// 85to105
	("damage_process_pierce"
		staff(shell_big)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(1.00)
		pierce_left_right_track(1.00)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.90)
		pierce_internal_damage(0.90)
		pierce_body__ammo_fire(0.18)
		pierce_turret__ammo_fire(0.13)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.90)
		pierce_turret_drive_break(0.90)
		pierce_gun_drive_break(0.85)
		pierce_gun_breech(0.85)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.20)
		pierce_body__body_destroy(0.20)
		;--------------------------
		crew_shock_time(12.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0.20)
		pierce_turret__turret_destroy(0.20)

		pierce_mantlet__gun_destroy(0.30)
		pierce_turret__gun_destroy(0.25)

		pierce_turret_front__turret_brake(0.40)
		pierce_turret_back__turret_brake(0.40)
		pierce_turret_left_right__turret_brake(0.40)

		pierce_turret_front__gun_brake(0.30) pierce_mantlet__gun_brake(0.35)
		pierce_turret_back__gun_brake(0.30)
		pierce_turret_left_right__gun_brake(0.30)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.40)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(1)
		shell_shatter(0.025)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.40)
		pierce_body__kill_gunner_main(0.25)
		pierce_body__kill_driver(1.00)
		pierce_body__kill_commander(0.25)
		pierce_body__kill_gunner2(0.25)
		;--------------------------
		pierce_turret__kill_charger(0.25)
		pierce_turret__kill_gunner_main(1.00)
		pierce_turret__kill_driver(0.25)
		pierce_turret__kill_commander(0.40)
		pierce_turret__kill_gunner2(0.40)
	)
	;///////////////////////////////////////////////////////// 85to105, ger 37to50 HEAT
	("damage_process_pierce"
		staff(heat_medium)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(0.50)
		pierce_left_right_track(0.40)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.95)
		pierce_internal_damage(0.90)
		pierce_body__ammo_fire(0.20)
		pierce_turret__ammo_fire(0.18)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.40)
		pierce_turret_drive_break(0.40)
		pierce_gun_drive_break(0.35)
		pierce_gun_breech(0.35)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.3)
		pierce_body__body_destroy(0)
		;--------------------------
		crew_shock_time(12.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0)

		pierce_mantlet__gun_destroy(0)
		pierce_turret__gun_destroy(0)

		pierce_turret_front__turret_brake(0.10)
		pierce_turret_back__turret_brake(0.10)
		pierce_turret_left_right__turret_brake(0.10)

		pierce_turret_front__gun_brake(0.2) pierce_mantlet__gun_brake(0.2)
		pierce_turret_back__gun_brake(0.2)
		pierce_turret_left_right__gun_brake(0.2)

		;---------------------------
		pierce_engine__engine_brake(0.50)
		pierce_engine__engine_burn(0.50)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(1)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.65)
		pierce_body__kill_gunner_main(0.65)
		pierce_body__kill_driver(1.00)
		pierce_body__kill_commander(0.65)
		pierce_body__kill_gunner2(0.65)
		;--------------------------
		pierce_turret__kill_charger(0.95)
		pierce_turret__kill_gunner_main(1.00)
		pierce_turret__kill_driver(0.65)
		pierce_turret__kill_commander(0.75)
		pierce_turret__kill_gunner2(0.75)
	)
	;///////////////////////////////////////////////////////// 122to128
	("damage_process_pierce"
		staff(shell_verybig)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(1.00)
		pierce_left_right_track(1.00)
		pierce_inventory__explosive(0)

		pierce_crew_bail(1)
		pierce_internal_damage(1)
		pierce_body__ammo_fire(0.2)
		pierce_turret__ammo_fire(0.18)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(1.00)
		pierce_turret_drive_break(1.00)
		pierce_gun_drive_break(0.95)
		pierce_gun_breech(0.95)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.05)
		pierce_body__body_destroy(0.80)
		;--------------------------
		crew_shock_time(14.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0.50)
		pierce_turret__turret_destroy(0.80)

		pierce_mantlet__gun_destroy(0.80)
		pierce_turret__gun_destroy(0.60)

		pierce_turret_front__turret_brake(0.60)
		pierce_turret_back__turret_brake(0.60)
		pierce_turret_left_right__turret_brake(0.60)

		pierce_turret_front__gun_brake(0.45) pierce_mantlet__gun_brake(0.50)
		pierce_turret_back__gun_brake(0.45)
		pierce_turret_left_right__gun_brake(0.45)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.45)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(1)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.45)
		pierce_body__kill_gunner_main(0.30)
		pierce_body__kill_driver(1.00)
		pierce_body__kill_commander(0.30)
		pierce_body__kill_gunner2(0.30)
		;--------------------------
		pierce_turret__kill_charger(0.30)
		pierce_turret__kill_gunner_main(1.00)
		pierce_turret__kill_driver(0.30)
		pierce_turret__kill_commander(0.45)
		pierce_turret__kill_gunner2(0.45)
	)
	;///////////////////////////////////////////////////////// 120to152 HEAT
	("damage_process_pierce"
		staff(heat_big)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(0.90)
		pierce_left_right_track(0.60)
		pierce_inventory__explosive(0)

		pierce_crew_bail(1.00)
		pierce_internal_damage(1.00)
		pierce_body__ammo_fire(0.30)
		pierce_turret__ammo_fire(0.25)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.70)
		pierce_turret_drive_break(0.70)
		pierce_gun_drive_break(0.65)
		pierce_gun_breech(0.65)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.3)
		pierce_body__body_destroy(0.6)
		;--------------------------
		crew_shock_time(12.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0)

		pierce_mantlet__gun_destroy(0)
		pierce_turret__gun_destroy(0)

		pierce_turret_front__turret_brake(0.30)
		pierce_turret_back__turret_brake(0.30)
		pierce_turret_left_right__turret_brake(0.30)

		pierce_turret_front__gun_brake(0.4) pierce_mantlet__gun_brake(0.4)
		pierce_turret_back__gun_brake(0.4)
		pierce_turret_left_right__gun_brake(0.4)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.50)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(1)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.80)
		pierce_body__kill_gunner_main(0.80)
		pierce_body__kill_driver(1.00)
		pierce_body__kill_commander(0.80)
		pierce_body__kill_gunner2(0.80)
		;--------------------------
		pierce_turret__kill_charger(1.00)
		pierce_turret__kill_gunner_main(1.00)
		pierce_turret__kill_driver(0.80)
		pierce_turret__kill_commander(0.90)
		pierce_turret__kill_gunner2(0.90)
	)
	;///////////////////////////////////////////////////////// 150to152
	("damage_process_pierce"
		staff(shell_maximum)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(1.00)
		pierce_front_back_track(1.00)
		pierce_left_right_track(1.00)
		pierce_inventory__explosive(0)

		pierce_crew_bail(1)
		pierce_internal_damage(1)
		pierce_body__ammo_fire(0.25)
		pierce_turret__ammo_fire(0.25)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(1.00)
		pierce_turret_drive_break(1.00)
		pierce_gun_drive_break(1.00)
		pierce_gun_breech(1.00)
		;--------------------------
		pierce_body__burn(0)
		pierce_body__body_brake(0.00)
		pierce_body__body_destroy(1.00)
		;--------------------------
		crew_shock_time(15.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(1.00)
		pierce_turret__turret_destroy(0)

		pierce_mantlet__gun_destroy(1.00)
		pierce_turret__gun_destroy(0.80)

		pierce_turret_front__turret_brake(1.00)
		pierce_turret_back__turret_brake(1.00)
		pierce_turret_left_right__turret_brake(1.00)

		pierce_turret_front__gun_brake(1.00) pierce_mantlet__gun_brake(1.00)
		pierce_turret_back__gun_brake(1.00)
		pierce_turret_left_right__gun_brake(1.00)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.50)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(1)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.50)
		pierce_body__kill_gunner_main(0.35)
		pierce_body__kill_driver(1.00)
		pierce_body__kill_commander(0.35)
		pierce_body__kill_gunner2(0.35)
		;--------------------------
		pierce_turret__kill_charger(0.35)
		pierce_turret__kill_gunner_main(1.00)
		pierce_turret__kill_driver(0.35)
		pierce_turret__kill_commander(0.50)
		pierce_turret__kill_gunner2(0.50)
	)


	;///////////////////////////////////////////////////////// cumulative
	("damage_process_pierce"
		staff(cumulative_charge)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(0)
		pierce_front_back_track(1.00)
		pierce_left_right_track(1.00)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0)
		pierce_internal_damage(0.60)
		pierce_body__ammo_fire(0)
		pierce_turret__ammo_fire(0)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.20)
		pierce_turret_drive_break(0.25)
		pierce_gun_drive_break(0.15)
		pierce_gun_breech(0.15)
		;--------------------------
		pierce_body__burn(0.70)
		pierce_body__body_brake(0.30)
		pierce_body__body_destroy(1.00)
		;--------------------------
		crew_shock_time(8.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0)

		pierce_mantlet__gun_destroy(0)
		pierce_turret__gun_destroy(0)

		pierce_turret_front__turret_brake(0.40)
		pierce_turret_back__turret_brake(0.40)
		pierce_turret_left_right__turret_brake(0.40)

		pierce_turret_front__gun_brake(1.00) pierce_mantlet__gun_brake(1.00)
		pierce_turret_back__gun_brake(0.60)
		pierce_turret_left_right__gun_brake(0.60)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.90)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(1)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.60)
		pierce_body__kill_gunner_main(0.30)
		pierce_body__kill_driver(0.60)
		pierce_body__kill_commander(0.30)
		pierce_body__kill_gunner2(0.30)
		;--------------------------
		pierce_turret__kill_charger(0.30)
		pierce_turret__kill_gunner_main(0.60)
		pierce_turret__kill_driver(0.30)
		pierce_turret__kill_commander(0.60)
		pierce_turret__kill_gunner2(0.60)
	)
	;///////////////////////////////////////////////////////// cumulative_tiny
	("damage_process_pierce"
		staff(cumulative_tiny)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(0)
		pierce_front_back_track(1.00)
		pierce_left_right_track(1.00)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.60)
		pierce_internal_damage(0.60)
		pierce_body__ammo_fire(0.10)
		pierce_turret__ammo_fire(0.05)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.10)
		pierce_turret_drive_break(0.15)
		pierce_gun_drive_break(0.10)
		pierce_gun_breech(0.10)
		;--------------------------
		pierce_body__burn(0.50)
		pierce_body__body_brake(0)
		pierce_body__body_destroy(0)
		;--------------------------
		crew_shock_time(7.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0)

		pierce_mantlet__gun_destroy(0)
		pierce_turret__gun_destroy(0)

		pierce_turret_front__turret_brake(0.1)
		pierce_turret_back__turret_brake(0.1)
		pierce_turret_left_right__turret_brake(0.1)

		pierce_turret_front__gun_brake(0.2) pierce_mantlet__gun_brake(0.2)
		pierce_turret_back__gun_brake(0.2)
		pierce_turret_left_right__gun_brake(0.2)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.70)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(0.8)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.40)
		pierce_body__kill_gunner_main(0.10)
		pierce_body__kill_driver(0.40)
		pierce_body__kill_commander(0.10)
		pierce_body__kill_gunner2(0.10)
		;--------------------------
		pierce_turret__kill_charger(0.10)
		pierce_turret__kill_gunner_main(0.40)
		pierce_turret__kill_driver(0.10)
		pierce_turret__kill_commander(0.40)
		pierce_turret__kill_gunner2(0.40)
	)
	;///////////////////////////////////////////////////////// cumulative_small
	("damage_process_pierce"
		staff(cumulative_small)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(0)
		pierce_front_back_track(1.00)
		pierce_left_right_track(1.00)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.70)
		pierce_internal_damage(0.70)
		pierce_body__ammo_fire(0.14)
		pierce_turret__ammo_fire(0.09)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.15)
		pierce_turret_drive_break(0.20)
		pierce_gun_drive_break(0.15)
		pierce_gun_breech(0.15)
		;--------------------------
		pierce_body__burn(0.60)
		pierce_body__body_brake(0)
		pierce_body__body_destroy(0)
		;--------------------------
		crew_shock_time(8.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0)

		pierce_mantlet__gun_destroy(0)
		pierce_turret__gun_destroy(0)

		pierce_turret_front__turret_brake(0.1)
		pierce_turret_back__turret_brake(0.1)
		pierce_turret_left_right__turret_brake(0.1)

		pierce_turret_front__gun_brake(0.2) pierce_mantlet__gun_brake(0.2)
		pierce_turret_back__gun_brake(0.2)
		pierce_turret_left_right__gun_brake(0.2)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.80)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(0.9)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.50)
		pierce_body__kill_gunner_main(0.20)
		pierce_body__kill_driver(0.50)
		pierce_body__kill_commander(0.20)
		pierce_body__kill_gunner2(0.20)
		;--------------------------
		pierce_turret__kill_charger(0.20)
		pierce_turret__kill_gunner_main(0.50)
		pierce_turret__kill_driver(0.20)
		pierce_turret__kill_commander(0.50)
		pierce_turret__kill_gunner2(0.50)
	)
	;///////////////////////////////////////////////////////// cumulative
	("damage_process_pierce"
		staff(cumulative)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(0)
		pierce_front_back_track(1.00)
		pierce_left_right_track(1.00)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.80)
		pierce_internal_damage(0.80)
		pierce_body__ammo_fire(0.18)
		pierce_turret__ammo_fire(0.13)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.20)
		pierce_turret_drive_break(0.25)
		pierce_gun_drive_break(0.20)
		pierce_gun_breech(0.20)
		;--------------------------
		pierce_body__burn(0.70)
		pierce_body__body_brake(0)
		pierce_body__body_destroy(0)
		;--------------------------
		crew_shock_time(9.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0)

		pierce_mantlet__gun_destroy(0)
		pierce_turret__gun_destroy(0)

		pierce_turret_front__turret_brake(0.1)
		pierce_turret_back__turret_brake(0.1)
		pierce_turret_left_right__turret_brake(0.1)

		pierce_turret_front__gun_brake(0.2) pierce_mantlet__gun_brake(0.2)
		pierce_turret_back__gun_brake(0.2)
		pierce_turret_left_right__gun_brake(0.2)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.90)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(1)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.60)
		pierce_body__kill_gunner_main(0.30)
		pierce_body__kill_driver(0.60)
		pierce_body__kill_commander(0.30)
		pierce_body__kill_gunner2(0.30)
		;--------------------------
		pierce_turret__kill_charger(0.30)
		pierce_turret__kill_gunner_main(0.60)
		pierce_turret__kill_driver(0.30)
		pierce_turret__kill_commander(0.60)
		pierce_turret__kill_gunner2(0.60)
	)
	;///////////////////////////////////////////////////////// cumulative_big
	("damage_process_pierce"
		staff(cumulative_big)

		;Probability component brake\destroy (Name_of_Event__Consequences) for this stuff=========
		pierce_gun_main(0)
		pierce_front_back_track(1.00)
		pierce_left_right_track(1.00)
		pierce_inventory__explosive(0)

		pierce_crew_bail(0.80)
		pierce_internal_damage(0.90)
		pierce_body__ammo_fire(0.22)
		pierce_turret__ammo_fire(0.17)
		; 2026-11-30 owner: "60.2 c for now, note it": 1 = old ammunition_loads line (small round), 0 = rack-zone rule, was none
		fire_old_ammo(0)

		pierce_transmission_break(0.25)
		pierce_turret_drive_break(0.30)
		pierce_gun_drive_break(0.25)
		pierce_gun_breech(0.25)
		;--------------------------
		pierce_body__burn(0.90)
		pierce_body__body_brake(0)
		pierce_body__body_destroy(0)
		;--------------------------
		crew_shock_time(10.00)
		;--------------------------
		pierce_turret__explosive(0)
		pierce_turret__tear(0)
		pierce_turret__turret_destroy(0)

		pierce_mantlet__gun_destroy(0)
		pierce_turret__gun_destroy(0)

		pierce_turret_front__turret_brake(0.1)
		pierce_turret_back__turret_brake(0.1)
		pierce_turret_left_right__turret_brake(0.1)

		pierce_turret_front__gun_brake(0.2) pierce_mantlet__gun_brake(0.2)
		pierce_turret_back__gun_brake(0.2)
		pierce_turret_left_right__gun_brake(0.2)

		;---------------------------
		pierce_engine__engine_brake(1.00)
		pierce_engine__engine_burn(0.95)
		; 2026-11-30 owner: "60.3 a": engine fire chance on petrol (diesel x 0.4, worn +0.05), was 0.25 for every class
		fire_engine(0.25)
		pierce_engine__fuel_leak(1)
		shell_shatter(0)

		;Probability crew die
		;--------------------------
		pierce_body__kill_charger(0.70)
		pierce_body__kill_gunner_main(0.40)
		pierce_body__kill_driver(0.70)
		pierce_body__kill_commander(0.40)
		pierce_body__kill_gunner2(0.40)
		;--------------------------
		pierce_turret__kill_charger(0.40)
		pierce_turret__kill_gunner_main(0.70)
		pierce_turret__kill_driver(0.40)
		pierce_turret__kill_commander(0.70)
		pierce_turret__kill_gunner2(0.70)
	)

}; end of pierce
;=================================================================================================================================================
{on bullet_hit
	; 2026-11-29 W2 (owner: "31.4 drop"; O1 two pools): the direct HE feed of the wear pool, safety_pool.inc. Here and
	;   not in the tank block: that block has {on bullet_hit} from com_mode already. Runs on HE only (stuff fg).
	("robz_pool_direct")
	; 2026-12-10 build E, owner: "very large hits 149+ with direct hits should be more consistent and cause more damage."
	;   minimum band and sure part damage of 149 mm class direct hits (safety_bighe.inc). Was: none
	("robz_bighe_direct")
	; 2026-12-24 godny merge: one hit sound per shell hit, penetration or ricochet (define hit_sounds in tank.inc). Was: the
	;   per-size sounds of damage_process_bullet_hit
	("hit_sounds")
	;{if stuff "size_minimum"
	;    ("blind" args 1)
	;else stuff "size_small"
	;    ("blind" args 2)
	;else stuff "size_big"
	;    ("blind" args 3)
	;}

	;{if stuff "big shell extra"
	;    ;{ani_play "hit"}
	;else stuff "big shell"
	;    ;{ani_play "hit"}
	;}
	;///////////////////////////////////////////////////////// 150to152
	; 2026-12-06 effdiag (owner: "you are mostly looking for the new script effects added in 1.31"): the shared hit blocks of damage_process_bullet_hit (Hit: popups, hit
	;   sounds, dust) run once per hit under entity tag rhl_once; it is cleared here and after the last row. Was: no tag.
	; ALERT robz_hl_once_stale (2026-12-06): rhl_once still set when a new hit starts: the clear after the last row did
	;   not run. Costs one tag test per hit.
	{if tagged "rhl_once" {tags remove "rhl_once"} {con "ROBZ-ALERT robz_hl_once_stale: tag rhl_once was still set at a new hit, the hit popup of this hit is shown anyway, in tank_light.inc bullet_hit"}}
	; 2026-12-22 owner: "do the spall plan, just dont break the other systems."
	;   In the rows below hit_tank__inter_spall is the chance of a spall (unchanged) and crew_shock_time its shock. What a spall
	;   does to the crew and to parts is in safeties/safety_spall.inc: hit_tank__kill_* and hit_body__ammo_fire here are no
	;   longer read on a tank (only armoured cars read theirs). Was: read for every spall.
	("damage_process_bullet_hit"
		staff(shell_maximum fg)

		hit_body__explosive(0)
		hit_body__engine_burn(0)
		hit_body__body_destroy(1)
		hit_body__body_brake(0)

		hit_tank__inter_spall(0)
		hit_tank__kill_charger(0)
		hit_tank__kill_gunner(0)
		hit_tank__kill_driver(0)
		hit_tank__kill_commander(0)
		hit_tank__kill_gunner2(0)

		hit_body__ammo_fire(0)
		hit_turret__ammo_fire(0)
		;--------------------------
		hit_body__engine_brake(0)
		crew_shock_time(11)
		;--------------------------
		hit_turret__explosive(0)
		hit_turret_front__gun_brake(0)
		hit_turret__turret_destroy(0.80)
		hit_turret__turret_brake(0)
		imp(0)
		hit_tank__tank_destroy(1.00)
		hit_engine__engine_brake(0)
	)
	("damage_process_bullet_hit"
		staff(shell_verybig fg)

		hit_body__explosive(0)
		hit_body__engine_burn(0)
		hit_body__body_destroy(1)
		hit_body__body_brake(0)

		hit_tank__inter_spall(0)
		hit_tank__kill_charger(0)
		hit_tank__kill_gunner(0)
		hit_tank__kill_driver(0)
		hit_tank__kill_commander(0)
		hit_tank__kill_gunner2(0)

		hit_body__ammo_fire(0)
		hit_turret__ammo_fire(0)
		;--------------------------
		hit_body__engine_brake(0)
		crew_shock_time(10)
		;--------------------------
		hit_turret__explosive(0)
		hit_turret_front__gun_brake(0)
		hit_turret__turret_destroy(0.50)
		hit_turret__turret_brake(0)
		imp(0)
		hit_tank__tank_destroy(1.00)
		hit_engine__engine_brake(0)
	)
	("damage_process_bullet_hit"
		staff(shell_big fg)

		hit_body__explosive(0)
		hit_body__engine_burn(0)
		hit_body__body_destroy(0.8)
		hit_body__body_brake(0)

		hit_tank__inter_spall(0.7)
		hit_tank__kill_charger(0.7)
		hit_tank__kill_gunner(0.7)
		hit_tank__kill_driver(0.7)
		hit_tank__kill_commander(0.7)
		hit_tank__kill_gunner2(0.7)

		hit_body__ammo_fire(0.20)
		hit_turret__ammo_fire(0.20)
		;--------------------------
		hit_body__engine_brake(0)
		crew_shock_time(8)
		;--------------------------
		hit_turret__explosive(0)
		hit_turret_front__gun_brake(0)
		hit_turret__turret_destroy(0.20)
		hit_turret__turret_brake(0.70)
		imp(0)
		hit_tank__tank_destroy(1.00)
		hit_engine__engine_brake(0)
	)
	("damage_process_bullet_hit"
		staff(highvel_verybig)

		hit_body__explosive(0)
		hit_body__engine_burn(0.1)
		hit_body__body_destroy(0)
		hit_body__body_brake(0)

		hit_tank__inter_spall(0.80)
		hit_tank__kill_charger(0.6)
		hit_tank__kill_gunner(0.6)
		hit_tank__kill_driver(0.6)
		hit_tank__kill_commander(0.6)
		hit_tank__kill_gunner2(0.6)

		hit_body__ammo_fire(0.15)
		hit_turret__ammo_fire(0.10)
		;--------------------------
		hit_body__engine_brake(0.4)
		crew_shock_time(9)
		;--------------------------
		hit_turret__explosive(0)
		hit_turret_front__gun_brake(0)
		hit_turret__turret_destroy(0)
		hit_turret__turret_brake(0)
		imp(0)
		hit_tank__tank_destroy(0)
		hit_engine__engine_brake(0)
	)
	("damage_process_bullet_hit"
		staff(highvel_big)

		hit_body__explosive(0)
		hit_body__engine_burn(0.1)
		hit_body__body_destroy(0)
		hit_body__body_brake(0)

		hit_tank__inter_spall(0.40)
		hit_tank__kill_charger(0.5)
		hit_tank__kill_gunner(0.5)
		hit_tank__kill_driver(0.5)
		hit_tank__kill_commander(0.5)
		hit_tank__kill_gunner2(0.5)

		hit_body__ammo_fire(0.15)
		hit_turret__ammo_fire(0.10)
		;--------------------------
		hit_body__engine_brake(0.4)
		crew_shock_time(8)
		;--------------------------
		hit_turret__explosive(0)
		hit_turret_front__gun_brake(0)
		hit_turret__turret_destroy(0)
		hit_turret__turret_brake(0)
		imp(0)
		hit_tank__tank_destroy(0)
		hit_engine__engine_brake(0)
	)
	("damage_process_bullet_hit"
		staff(highvel_medium)

		hit_body__explosive(0)
		hit_body__engine_burn(0.1)
		hit_body__body_destroy(0)
		hit_body__body_brake(0)

		hit_tank__inter_spall(0.25)
		hit_tank__kill_charger(0.3)
		hit_tank__kill_gunner(0.3)
		hit_tank__kill_driver(0.3)
		hit_tank__kill_commander(0.3)
		hit_tank__kill_gunner2(0.3)

		hit_body__ammo_fire(0.10)
		hit_turret__ammo_fire(0.05)
		;--------------------------
		hit_body__engine_brake(0.2)
		crew_shock_time(6)
		;--------------------------
		hit_turret__explosive(0)
		hit_turret_front__gun_brake(0)
		hit_turret__turret_destroy(0)
		hit_turret__turret_brake(0)
		imp(0)
		hit_tank__tank_destroy(0)
		hit_engine__engine_brake(0)
	)
	("damage_process_bullet_hit"
		staff(highvel_small)

		hit_body__explosive(0)
		hit_body__engine_burn(0)
		hit_body__body_destroy(0)
		hit_body__body_brake(0)

		hit_tank__inter_spall(0.20)
		hit_tank__kill_charger(0.20)
		hit_tank__kill_gunner(0.20)
		hit_tank__kill_driver(0.20)
		hit_tank__kill_commander(0.20)
		hit_tank__kill_gunner2(0.20)

		hit_body__ammo_fire(0.10)
		hit_turret__ammo_fire(0.05)
		;--------------------------
		hit_body__engine_brake(0)
		crew_shock_time(5)
		;--------------------------
		hit_turret__explosive(0)
		hit_turret_front__gun_brake(0)
		hit_turret__turret_destroy(0)
		hit_turret__turret_brake(0)
		imp(0)
		hit_tank__tank_destroy(0)
		hit_engine__engine_brake(0)
	)
	; 2026-12-06 owner (Set 226, N-501, launcherfix): "yes" to: comment out the second, weaker staff(shell_big fg)
	;   row and keep the first, as done for tank_heavy.inc. A shell_big fg hit rolled spall, seat kills and ammo fire
	;   twice. Was: this row active (spall 0.25, kills 0.3, ammo fire 0.15 / 0.10, crew shock 8).
;	("damage_process_bullet_hit"
;		staff(shell_big fg)
;
;		hit_body__explosive(0)
;		hit_body__engine_burn(0)
;		hit_body__body_destroy(0)
;		hit_body__body_brake(0)
;
;		hit_tank__inter_spall(0.25)
;		hit_tank__kill_charger(0.3)
;		hit_tank__kill_gunner(0.3)
;		hit_tank__kill_driver(0.3)
;		hit_tank__kill_commander(0.3)
;		hit_tank__kill_gunner2(0.3)
;
;		hit_body__ammo_fire(0.15)
;		hit_turret__ammo_fire(0.10)
;		;--------------------------
;		hit_body__engine_brake(0)
;		crew_shock_time(8)
;		;--------------------------
;		hit_turret__explosive(0)
;		hit_turret_front__gun_brake(0)
;		hit_turret__turret_destroy(0)
;		hit_turret__turret_brake(0)
;		imp(0)
;		hit_tank__tank_destroy(0)
;		hit_engine__engine_brake(0)
;	)
	{tags remove "rhl_once"}	; 2026-12-06 effdiag: clear the once-per-hit tag of the shared hit blocks (was: no tag)
}; end of bullet_hit

{on blast ;higher energy must be first
	; 2026-12-10 (merge for worker G) owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging tracks and gun from longer ranges":
	;   fragment roll on open parts, tracks and gun (robz_frag.inc). Was: none
	("robz_frag_part")
	("robz_mine_under")	; 2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (N-894 mines): a mine under a high floor (robz_mine.inc). Was: none
	("blast_damage_contusion"
		blast_rand_contusion(1.00)
		blast_energy(8)
		blast_crew_shock_time(6.00)
	)
	("blast_damage_contusion"
		blast_rand_contusion(1.00)
		blast_energy(6)
		blast_crew_shock_time(5.00)
	)
	("blast_damage_contusion"
		blast_rand_contusion(1.00)
		blast_energy(4)
		blast_crew_shock_time(1.00)
	)
}

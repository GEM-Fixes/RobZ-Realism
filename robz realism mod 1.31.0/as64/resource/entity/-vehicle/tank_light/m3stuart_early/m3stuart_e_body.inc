; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/tank_light/m3stuart_early/m3stuart_e_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
;© 2008 Zeke Wolff & Ngvede.
(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l3w3.ebm") sx(0.2587) sy(0.4357) ox(-5))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by m3stuart_early m3stuart_eng, hull 4.34 x 2.28 m [I] from the model, box 5.49 x 3.26 m, class l3w3, centre -0.25 m fore; was (include "/properties/selection/vehicle.inc" scale(1.0))
{patherId "tank.light"}
{collider "tank.light"}
{props "light" "turret_rotator" "vision_vehicle_low" "muzzle_minimum" "switch_mgun_coax"}

("vol_body_part_lower" name(body))
("vol_body_part_lower" name(body2))
("vol_body_part_lower" name(body3))
	; 2026-12-11 owner: "9 rename": Turret renamed to turret with the .mdl volume. Was: "Turret"
	{volume "turret"	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): own plates for every slot (the class macro sides are 0)
		{thickness 31.8	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): turret side, [G] Gates of Hell m3_stuart_early.ext:58; base
			{front	31.8}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): turret rear (front slot faces back), [G] Gates of Hell m3_stuart_early.ext:58; was read 38 (area turret)
			{rear	38.1}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): turret front (rear slot faces forward), [G] Gates of Hell m3_stuart_early.ext:60; was read 25 (area turret)
			{left	31.8}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): turret side, [G] Gates of Hell m3_stuart_early.ext:58; was read 25 (area turret)
			{right	31.8}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): turret side, [G] Gates of Hell m3_stuart_early.ext:58; was read 25 (area turret)
			{top	31.8}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): turret floor at the ring (top slot faces down), [G] Gates of Hell m3_stuart_early.ext:64; was read 13 (area turret)
			{bottom	12.7}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): turret roof (bottom slot faces up), [G] Gates of Hell m3_stuart_early.ext:59; was read 13 (area turret)
		}
	}
	{volume "body3"	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): own plates for every slot (the class macro sides are 0)
		{thickness 25.4	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): engine compartment side (engine2), [G] Gates of Hell m3_stuart_early.ext:53; base
			{front	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): inner face (joint inside the hull), 0.1; was read 29 (area body)
			{rear	25.4}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): upper rear plate (engine2), [G] Gates of Hell m3_stuart_early.ext:53; was read 25 (area body)
			{left	25.4}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): engine compartment side (engine2), [G] Gates of Hell m3_stuart_early.ext:53; was read 25 (area body)
			{right	25.4}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): engine compartment side (engine2), [G] Gates of Hell m3_stuart_early.ext:53; was read 25 (area body)
			{top	12.7}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): engine deck, [G] Gates of Hell m3_stuart_early.ext:54; was read 13 (area body)
			; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0562 belly faces of body3 show from below, 10 = GoH stuart superstructure bottom 10 [G]. Was: 0.1
			{bottom	10}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): inner face (joint inside the hull), 0.1; was read 13 (area body)
		}
	}
	{volume "body2"	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): own plates for every slot (the class macro sides are 0)
		{thickness 25.4	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): superstructure side, [G] Gates of Hell m3_stuart_early.ext:27; base
			{front	38.1}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): superstructure front, [G] Gates of Hell m3_stuart_early.ext:29; was read 29 (area body)
			; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0562 sponson rear corners are outside faces, 10 = GoH stuart rear 10 [G]. Was: 0.1
			{rear	10}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): inner face (joint inside the hull), 0.1; was read 25 (area body)
			{left	25.4}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): superstructure side, [G] Gates of Hell m3_stuart_early.ext:27; was read 25 (area body)
			{right	25.4}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): superstructure side, [G] Gates of Hell m3_stuart_early.ext:27; was read 25 (area body)
			{top	12.7}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): superstructure roof, [G] Gates of Hell m3_stuart_early.ext:28; was read 13 (area body)
			; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0562 belly faces of body2 show from below, 10 = GoH stuart superstructure bottom 10 [G]. Was: 0.1
			{bottom	10}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): inner face (joint inside the hull), 0.1; was read 13 (area body)
		}
	}
	{volume "body"	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): own plates for every slot (the class macro sides are 0)
		{thickness 25.4	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): lower hull side, [G] Gates of Hell m3_stuart_early.ext:19; base
			{front	44.4}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): nose, [G] Gates of Hell m3_stuart_early.ext:21; was read 29 (area body)
			{rear	25.4}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): lower rear plate (engine1), [G] Gates of Hell m3_stuart_early.ext:46; was read 25 (area body)
			{left	25.4}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): lower hull side, [G] Gates of Hell m3_stuart_early.ext:19; was read 25 (area body)
			{right	25.4}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): lower hull side, [G] Gates of Hell m3_stuart_early.ext:19; was read 25 (area body)
			{top	15.8}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): front deck / top of the lower hull, [G] Gates of Hell m3_stuart_early.ext:20; was read 13 (area body)
			{bottom	10}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): belly, [G] Gates of Hell m3_stuart_early.ext:23; was read 13 (area body)
		}
	}

; 2026-12-11 owner: "1 move": breech box 0.30 x 0.25 x 0.25 m by the calibre norm of BREECH.md (37 mm); read by the gun_breech block of new_components (tank_unarmed.ext), so it stands before the class macro [I]. Was: {Box 10 10 10}
(define "robz_breech_box" {Box 6 5 5})
("armor_light" turret(0 0 0 0) body(0 0 0 0))	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): sides 0, own plates read (eGameEntityArmor.cpp:135); was turret(38 25 25 13) body(29 25 25 13)
; 2026-12-11 owner: "No game test" / "1 move": gun_breech moved from the model origin (1 m under the gun) to the breech: elevating bone gun_rot, on the bore axis, box over the last 0.30 m of the gun behind the trunnion, measured from the mesh with E:/arsenal-tmp/wave28/FIX/coord/breech.js, recipe BREECH.md [I]. Was: bone additional_components/gun_breech at the model origin
{volume "gun_breech" {Bone "gun_rot"} {Position 3 -0.07 0.01}}
; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): gun barrel 20, [G] Gates of Hell m3_stuart_early.ext:10; was 15 (class macro armor_light). Same-name settings merge, the later {thickness} wins
{armor {setting "gun" {thickness 20}}}
; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0563 missing mantlet: 38.1 = GoH stuart turret4 mantlet 38.1 [G]; turret plate behind it. Was: none
("armor_mantlet" t(38.1))
("us_3x_sight")

("crew_4_human")
{boarder
	{anm "left"
		{forward	{begin	"board_tank_left"}}
		{reverse 	{end	"emit_tank_1_hold"}}
	}
	{anm "right"
		{forward	{begin	"board_tank_right"}}
		{reverse 	{end	"emit_tank_1_hold"}}
	}
}

{extender "inventory"
	{box
		{size 6 12}	; 2026-12-22 owner: "Increase the inventory sizes uniformally by class then to fix these issues": tank box, 12 rows; was {size 6 7}
		{item "bullet37 us ap" 70}
		{item "bullet37 us fg" 32}
		{item "ammo springfield_belt" 2600}	; 2026-12-04 owner: "use actual sources for where AP was given out" [H] D1 USMC Weapons 1942, 13 %: 400 AP below, was 3000
		{item "ammo springfield_belt ap" 400}
		{item "grenade mk1" 6}
		{item "ammo thompson_m1a1_mag" 450}
		{item "thompson" filled}
		{item "smoke grenade" 4}
	}
}

{Weaponry
	{place "gun"
		{weapon "37mm_m6" filling "bullet37 us ap" 1}
		{gunner "gunner"}
		{charger "commander"}
		("abm_stabilized")
	}
	{place "mgun"
		{type "mgun_coaxial"}
		{weapon "browning_m19_optic" filled}
		{foresight "foresight3"}
		{gunner "gunner"}
		{charger "commander"}
		("abm_mgun")
		{basic}
	}
	{place "mgun1"
		{type "mgun_hull"}
		{weapon "browning_m19" filled}
		{foresight "foresight4"}
		{gunner "charger"}	; 2026-12-23 owner: "some units only have a gun as a secondary slot weapon": was gunner3, a seat this tank does not have, so the bow gun never fired. The fourth man is the bow gunner of the real tank
		{charger "charger"}	; as above, was gunner3
		("abm_mgun")
	}
	{place "mgun2"
		{type "mgun_hull"}
		{weapon "browning_m19" filled}
		{foresight "foresight5"}
		{gunner "driver"}
		{charger "driver"}
		{barrels 2}
		("abm_mgun")
	}
}

{mass 12700}	; 2026-12-16 brief 4 (owner: entity mass = the real weight, both modes, N-820): 12700 kg = 12.7 t, the real weight (loco.report.tsv, the wave 23 speedset's sources; the drive model's DriveMass), for m3stuart_early.def, m3stuart_eng.def; was: {mass 15200}
{Chassis
	("tank_trace" fx("tracks_sm") step(0.3) len(0.3))
	{Locomotion ("locomotion")
		{MaxSpeed 38.67}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 38.67 km/h = 2/3 x real 58 km/h [H]; was {MaxSpeed 58} (set 2026-12-04 from {maxspeed   38})
		{maxSpeedAtMaxTurn 6}
		{StartTime 32.3}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 19.7 hp/t (250 hp [H], 12.7 t [H]): pull in top gear = 0.75 x P / (m x 0.83 x V real 58 km/h, middle of the top gear) = 0.82 m/s2, less rolling 0.05 x g [E]; StartTime = game top / (pull - rolling); was {StartTime  25}
		{TurnTime   14}
		{TurnStart  1.1}
		{TurnRadius 7}
		{TurnStop   0.6}
		{BrakeTime  1.5}
		{StopTime 2}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 21.9 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from m3stuart_early.def, m3stuart_eng.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.05 x g [E] = 0.49 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime   2}
		{Gears 0.097 0.234 0.41 0.66 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of synchromesh 5F1R M3 light tank, LVT (synchro5_light), 5 forward [E]: real 5.6 13.6 23.8 38.3 58 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real); was {Gears  0.1 0.2 0.3 1}
		{RearGears 0.194}	; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), synchro5_light, 1 gear [E]: real 7.5 km/h (old share x real top 58 km/h) = game 7.5 km/h, share = real / MaxSpeed 38.67; was {RearGears 0.129} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of synchro5_light, 1 gear [E]: real 7.5 km/h as share of the top forward speed; was {RearGears  0.25}
		{MaxSlope 31}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 31 deg [H1] (60.1 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		(mod "as64_enhanced" {Power 250} {RollingResistance 0.05} {DriveBrakeTime 3.13})	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 250 hp [H1] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 250 hp x 2/3 = 166.667, the speed scale); RollingResistance 0.05 x g = the 2026-12-04 physical StopTime 21.9 s as rolling drag ((MaxSpeed 38.67 / 3.6) / 21.9 / g); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 3.13 s = MaxSpeed 38.67 km/h / 3.6 / (0.35 x g), fallback rule 0.35 g tracked (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 1.5 (outside this list; Classic keeps it); {DriveMass 12700} dropped: the entity {mass} is now that weight (brief 4), was: {DriveMass 12700}
	}
	{FuelBag
		{volume 212 }	; liters
		{rate	29}   ; liters per kilometer
		{remain 212 }
		{fuel "fuel"}
	}
	{speed {Normal 38.67} {Fast 38.67}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 58 km/h); was {speed {Normal 58} {Fast 58}} (set 2026-12-04 from {speed {Normal 38} {Slow 38}})

}
{Extension "m3stuartus.mdl"}

{bone  "turret"
	{speed 0.003}     ;24° per second = 15 seconds / 360°
}
{bone "gun_rot"
	{speed 0.001}
}
; 2026-12-23 owner: "some units only have a gun as a secondary slot weapon": the bow gunner looks
; along his gun in the hull (was the turret sight). The commander loads the 37 mm
{sensor
	{visor "bow" {bone "foresight4"} {vision "tank_driver"}}
}
{placer
	{place "charger" {visor "bow"}}
}

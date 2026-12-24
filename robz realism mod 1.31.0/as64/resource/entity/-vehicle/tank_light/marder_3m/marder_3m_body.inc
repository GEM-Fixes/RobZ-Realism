; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/tank_light/marder_3m/marder_3m_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/robz_selbox_vehicle_xy.inc" tex("robz_selbox_l3w3.ebm") sx(0.2706) sy(0.5167) ox(3.2) oy(1.4))	; 2026-12-04 selbox (owner: "bren tripod is off center but otherwise looks good"): line shared by marder_3m_ss marder_3m, hull 5.29 x 2.42 m [I] from the model, box 6.51 x 3.41 m, class l3w3, centre 0.16 m fore, centre 0.07 m along model Y; was (include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l3w3.ebm") sx(0.2706) sy(0.5167) ox(3.2)) earlier: 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by marder_3m_ss marder_3m, hull 5.29 x 2.42 m [I] from the model, box 6.51 x 3.41 m, class l3w3, centre 0.16 m fore; was (include "/properties/selection/vehicle.inc" scale(1.0))
{props "light" "-turret" "opened" "vision_vehicle_medium" "muzzle_medium_sides"}
{extension "crew.ext"}

; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): own plates per hull part, read because the body area below is 0
;   now (eGameEntityArmor.cpp:135). marder_2.mdl: body10, body9, body7, body8 and the engine are the same .vol files as
;   grille.mdl (Geschuetzwagen 38 M chassis); form b on body10.vol and body9.vol as on the Grille. body1 is a box whose side
;   names do not follow the directions (front = its top face, top = its bottom face, left = rear, right = front, rear and
;   bottom = the two sides); body1_vol01 is a byte-identical copy of body1 (0.1, so the plate counts once).
;   Was ("vol_body_part_lower" name(body1)) ... (name(body10)): every slot from the body area 50 15 15 10.
{volume "body1"	; floor of the fighting compartment (box, side names turned)
	{tags "body"}
	{component "body"}
	{thickness 15	; 2026-11-30 armour split ("yes begin doing it"): the two sides (rear and bottom slots), [G] Gates of Hell marder3m.ext:53
		{front	8}	; 2026-11-30 armour split ("yes begin doing it"): its top face = compartment floor, [G] Gates of Hell marder3m.ext:54; was 50 (area body)
		{left	10}	; 2026-11-30 armour split ("yes begin doing it"): its rear face, [G] Gates of Hell marder3m.ext:48; was 15 (area body)
		{right	6}	; 2026-11-30 armour split ("yes begin doing it"): its front face, [G] Gates of Hell marder3m.ext:55; was 15 (area body)
		{top	0.1}	; 2026-11-30 armour split ("yes begin doing it"): its bottom face, inside body9 (not exposed); was 10 (area body)
	}
}
{volume "body2"	; right wall of the fighting compartment (thin plate)
	{tags "body"}
	{component "body"}
	{thickness 10	; 2026-11-30 armour split ("yes begin doing it"): fighting compartment wall, [G] Gates of Hell marder3m.ext:14-20 (shield plates 10)
		{right	10}	; 2026-11-30 armour split ("yes begin doing it"): outer face, [G] Gates of Hell marder3m.ext:14-20; was 15 (area body)
		{bottom	0.1}	; 2026-11-30 armour split ("yes begin doing it"): inner face of the same thin plate (counted once); was 10 (area body)
	}
}
{volume "body3"	; rear wall of the fighting compartment (thin plate)
	{tags "body"}
	{component "body"}
	{thickness 10	; 2026-11-30 armour split ("yes begin doing it"): fighting compartment wall, [G] Gates of Hell marder3m.ext:14-20 (shield plates 10)
		{rear	10}	; 2026-11-30 armour split ("yes begin doing it"): outer face, [G] Gates of Hell marder3m.ext:14-20; was 15 (area body)
		{right	0.1}	; 2026-11-30 armour split ("yes begin doing it"): inner face of the same thin plate (counted once); was 15 (area body)
	}
}
{volume "body4"	; left wall of the fighting compartment (thin plate)
	{tags "body"}
	{component "body"}
	{thickness 10	; 2026-11-30 armour split ("yes begin doing it"): fighting compartment wall, [G] Gates of Hell marder3m.ext:14-20 (shield plates 10)
		{rear	0.1}	; 2026-11-30 armour split ("yes begin doing it"): inner face of the same thin plate (counted once); was 15 (area body)
		{right	10}	; 2026-11-30 armour split ("yes begin doing it"): outer face, [G] Gates of Hell marder3m.ext:14-20; was 15 (area body)
	}
}
{volume "body5"	; front wall, left half (thin plate)
	{tags "body"}
	{component "body"}
	{thickness 10	; 2026-11-30 armour split ("yes begin doing it"): fighting compartment wall, [G] Gates of Hell marder3m.ext:14-20 (shield plates 10)
		{front	10}	; 2026-11-30 armour split ("yes begin doing it"): outer face, [G] Gates of Hell marder3m.ext:14-20; was 50 (area body)
		{rear	0.1}	; 2026-11-30 armour split ("yes begin doing it"): inner face of the same thin plate (counted once); was 15 (area body)
	}
}
{volume "body6"	; front wall, right half (thin plate)
	{tags "body"}
	{component "body"}
	{thickness 10	; 2026-11-30 armour split ("yes begin doing it"): fighting compartment wall, [G] Gates of Hell marder3m.ext:14-20 (shield plates 10)
		{front	10}	; 2026-11-30 armour split ("yes begin doing it"): outer face, [G] Gates of Hell marder3m.ext:14-20; was 50 (area body)
		{rear	0.1}	; 2026-11-30 armour split ("yes begin doing it"): inner face of the same thin plate (counted once); was 15 (area body)
	}
}
{volume "body7"	; mud guard
	{tags "body"}
	{component "body"}
	{thickness 4	; 2026-11-30 armour split ("yes begin doing it"): mud guard, thin sheet; Gates of Hell notes "mud guards 4mm" (m5a1_stuart.ext, cromwell6.ext) [I]
	}
}
{volume "body8"	; mud guard
	{tags "body"}
	{component "body"}
	{thickness 4	; 2026-11-30 armour split ("yes begin doing it"): mud guard, thin sheet; Gates of Hell notes "mud guards 4mm" (m5a1_stuart.ext, cromwell6.ext) [I]
	}
}
{volume "body9"	; rear lower hull
	{tags "body"}
	{component "body"}
	{thickness 15	; 2026-11-30 armour split ("yes begin doing it"): hull sides, [G] Gates of Hell marder3m.ext:45
		{front	0.1}	; 2026-11-30 armour split ("yes begin doing it"): inner face at the engine; was 50 (area body)
		{rear	10}	; 2026-11-30 armour split ("yes begin doing it"): rear plate (form b, own slot), [G] Gates of Hell marder3m.ext:48; was 15 (area body)
		{top	6}	; 2026-11-30 armour split ("yes begin doing it"): floor of the fighting compartment, [G] Gates of Hell marder3m.ext:47; was 10 (area body)
		{bottom	8}	; 2026-11-30 armour split ("yes begin doing it"): belly, [G] Gates of Hell marder3m.ext:49; was 10 (area body)
	}
}
{volume "body10"	; front hull and driver cab
	{tags "body"}
	{component "body"}
	{thickness 15	; 2026-11-30 armour split ("yes begin doing it"): hull sides (right slot, both walls after form b), [G] Gates of Hell marder3m.ext:32
		{front	15}	; 2026-11-30 armour split ("yes begin doing it"): nose and cab front, [G] Gates of Hell marder3m.ext:33; was 50 (area body)
		{rear	0.1}	; 2026-11-30 armour split ("yes begin doing it"): inner face at the engine (form b moved the wall out); was 15 (area body)
		{top	10}	; 2026-11-30 armour split ("yes begin doing it"): glacis, [G] Gates of Hell marder3m.ext:34 (cab roof 8, :41, shares the slot: listed); was 10 (area body)
		{bottom	8}	; 2026-11-30 armour split ("yes begin doing it"): belly, [G] Gates of Hell marder3m.ext:36; was 10 (area body)
	}
}
{volume "body1_vol01"	; forward strip of the compartment floor box (text Box, normal side names)
	{tags "body"}
	{component "body"}
	; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0572 W0576 body1_vol01 is now a Box over the strip in front of body1 (marder_2.mdl), so it reads the body1 plates with normal side names: sides 15 [G] marder3m.ext:53, floor 8 (top) [G] :54, front face 6 [G] :55, rear 0.1 (inside body1), bottom 0.1 (inside body9). Was: 0.1 on every side (copy of body1)
	{thickness 15
		{front	6}
		{top	8}
		{rear	0.1}
		{bottom	0.1}
	}
}


; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): body area 0, own plates above. Was turret(11 11 0 0) body(50 15 15 10).
; 2026-12-11 owner: "1 move": breech box 0.5 x 0.35 x 0.35 m by the calibre norm of BREECH.md (75 mm); read by the gun_breech block of new_components (tank_unarmed.ext), so it stands before the class macro [I]. Was: {Box 10 10 10}
(define "robz_breech_box" {Box 10 7 7})
("armor_medium_custom" turret(11 11 0 0) body(0 0 0 0))	; was turret(11 11 0 0) body(50 15 15 10)
; 2026-12-11 owner: "No game test" / "1 move": gun_breech moved from the model origin (1.05 m under the gun) to the breech: elevating bone gun_rot, on the bore axis, box centre 1.22 m behind the trunnion (open casemate), measured with breech.js, recipe BREECH.md [I]. Was: bone additional_components/gun_breech at the model origin
{volume "gun_breech" {Bone "gun_rot"} {Position -24.4 -0.29 -0.05}}
; 2026-11-29 (owner: "yes", per-unit track figure; "5.2 change to gates", "Assume goh is right"): tracks 15, [G] marder3m.ext:22 (marder2.ext:19 also 15); was 20
;   (class macro armor_medium_custom, properties/tank_unarmed.ext). The own slot of trackleft / trackright is hidden while the
;   area is non-zero (eGameEntityArmor.cpp:135-137), so the "track" area is named again here: same-name settings merge
;   and the later {thickness} wins (eGameEntityArmor.cpp:316-329, :433-448); patterns, durability, threshold stay.
{armor {setting "track" {thickness 15}}}
("armor_engine"  t(10))
("ger_5x8_sight")

{sensor
	{visor "main"
		{bone "visor1"}
	}
}
{extender "inventory"
	{box
		{item "ammo bullet75 gerp apcbc" 14}
		{item "ammo bullet75 gerp fg" 8}
		{item "ammo bullet75 gerp apcr" 2}
		{item "ammo bullet75 gerp heatc" 3}
		{item "mg42_inf" filled}
		{item "ammo mg_mauser belt" 400}	; 2026-12-04 owner: "use actual sources for where AP was given out" [H2] D5 9. Pz.Div. 1941-42, 40 %: 200 AP below, was 600
		{item "ammo mg_mauser belt ap" 200}
	}
}
{Weaponry
	("restore_ik_time")
	{place "gun"
		{RestoreIKAfterAim}
		{weapon "75mm_pak40" filling "ammo bullet75 gerp apcbc" 1}
		("abm_medium")
	}
}

("tracks")

; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst):
;   open compartment (otlight): hole volumes hole_open (new in the .mdl) and holed body9, body1, body1_vol01, so a thrown
;   grenade is caught inside (engine in_hole) and rests on the crew floor; plates, shields and closed driver parts unchanged
;   tags per opentop2/contract.md: op_bay = holed body volume whose top is the open roof over the crew, op_in = interior box inside the open compartment
("vol_body_hole_only" name(hole_open))
{volume "body9" {able {holed}} {tags "op_bay" "open_top"}}
{volume "body1" {able {holed}} {tags "op_bay" "open_top"}}
{volume "body1_vol01" {able {holed}} {tags "op_bay" "open_top"}}
{volume "inventory" {tags "op_in"}}
	; 2026-12-04 owner: "Do all of it for all" (open tops, shell path test otfinal): ot_floor = floor box of the open compartment (model volume), op_in so a falling
	;   round bursts inside
	; 2026-12-04 owner: "The floor should just be made to not interact with bullets no? Why are we artificially raising thicknesses": inside floor box
	;   thickness back from 27 (otfinal) to its value before (new otfinal boxes: 1). A round piercing an op_in volume
	;   now runs no pierce rows at all (safety_open_inside.inc, block opened, on pierce overload), so no thickness is
	;   needed to stop bullets. ot_floor 1 (new box of otfinal, written then with 27)
	{volume "ot_floor" {able clear {bullet} {blast} {NoWoundDecal}} {tags "op_in"} {thickness 1}}
{Extension "marder_2.mdl"}
{mass 10500}
{Chassis
	("tank_trace" fx("tracks_mid") step(0.56) len(0.3))
	{Locomotion ("locomotion")
		{MaxSpeed 28}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 28 km/h = 2/3 x real 42 km/h [H]; was {MaxSpeed 42} (set 2026-12-04 from {maxspeed   24})
		{maxSpeedAtMaxTurn 5}
		{StartTime 21.9}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 14.3 hp/t (150 hp [H1], 10.5 t [H]): pull in top gear = 0.75 x P / (m x 0.81 x V real 42 km/h, middle of the top gear) = 0.85 m/s2, less rolling 0.05 x g [E]; StartTime = game top / (pull - rolling); was {StartTime  25}
		{TurnStart  1.7}
		{TurnTime   15}
		{TurnRadius 10}
		{TurnStop   0.9}
		{BrakeTime  1}
		{StopTime 2}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 15.9 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from marder_3m.def, marder_3m_ss.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.05 x g [E] = 0.49 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime   2}
		{Gears 0.119 0.219 0.381 0.619 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of Praga-Wilson Typ CV preselector 5F1R (praga_wilson_cv), 5 forward [E]: real 5 9.2 16 26 42 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real); was {Gears   0.1 0.2 0.3 1}
		{RearGears 0.179}	; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), praga_wilson_cv, 1 gear [E]: real 5 km/h (old share x real top 42 km/h) = game 5 km/h, share = real / MaxSpeed 28; was {RearGears 0.119} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of praga_wilson_cv, 1 gear [E]: real 5 km/h as share of the top forward speed; was {RearGears  0.3}
		{MaxSlope 30}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 30 deg [H] (57.7 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		(mod "as64_enhanced" {Power 150} {RollingResistance 0.05} {DriveBrakeTime 2.27})	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 150 hp [H] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 150 hp x 2/3 = 100, the speed scale); RollingResistance 0.05 x g = the 2026-12-04 physical StopTime 15.9 s as rolling drag ((MaxSpeed 28 / 3.6) / 15.9 / g); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2.27 s = MaxSpeed 28 km/h / 3.6 / (0.35 x g), fallback rule 0.35 g tracked (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 1 (outside this list; Classic keeps it); {DriveMass 10500} dropped: the entity {mass} is now that weight (brief 4), was: {DriveMass 10500}
	}
	{FuelBag
		{volume 220 }
		{rate	14 }
		{remain 220 }
		{fuel "fuel"}
	}
	{speed {Normal 28} {Fast 28}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 42 km/h); was {speed {Normal 42} {Fast 42}} (set 2026-12-04 from {speed {Normal 18}})
	{DisableMoveWhileFiring}
}
{bone "turret"
	{speed 0.002}
}
{bone "gun_rot"
	{speed 0.002}
}

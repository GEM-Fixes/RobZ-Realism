; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/btr/ho-ha3mgun/ho-ha3mgun_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
(include "/properties/robz/volumes.inc")
(include "/properties/armoredcar.ext")
(include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l4w2.ebm") sx(0.246) sy(0.5992) ox(-5.4))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by ho-ha3mgun_single ho-ha3mgun, hull 6.25 x 2.13 m [I] from the model, box 7.55 x 3.10 m, class l4w2, centre -0.27 m fore; was (include "/properties/selection/vehicle.inc" scale(1.0))
{Extension "ho-ha3mgun.mdl"}
{extension "crew.ext"}
; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): prop opened added, open-topped vehicle mark
{props "opened" "vehicle" "armored_car" "tank" "turret" "wheeled_6" "explosion_throw_crew" "vision_vehicle_medium" "switch_mgun"}
{targetSelector "tank"}

{extender "enumerator"}
(include "/properties/resupply_generic.inc")
("halftrack_ammo_jap_inf")
; --- Godny hitbox armor (ported from GodnyMod: ho-ha3mgun.def) ---
{volume "sticky"	;как я понял, нужно этот волум на дно класть, чтобы гранаты не отскакивали от этого волума и не проваливались через дно
	{tags "grenade_fg_target"}
	{able clear {contact} {touch}}
	{component "sticky_body"}
}
{volume "body"	;днище корпуса
	{tags "body"}
	{component "body"}
	{thickness 8	; 2026-11-30 (owner: "yes begin doing it", armour split): base; [M] lower hull 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8)
		{front	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] lower hull 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{rear	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] lower hull 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{left	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] lower hull 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{right	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] lower hull 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{top	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split): inner face (under body1, body2, body5); was read 8
		{bottom	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] lower hull 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
	}
}
{volume "body1"	;кабина, передняя часть
	{tags "body"}
	{component "body"}
	{thickness 8	; 2026-11-30 (owner: "yes begin doing it", armour split): base; [M] cab 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8)
		{front	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] cab front (slot also holds the joint with the engine volumes) 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 12
		{rear	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split): inner face (joint with body2); was read 8
		{left	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] cab 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{right	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] cab 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{top	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] cab 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 6
		{bottom	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split): inner face (on body); was read 6
	}
}
{volume "body2"	;кабина, лоб корпуса
	{tags "body"}
	{component "body"}
	{able {holed}}
	{thickness 8	; 2026-11-30 (owner: "yes begin doing it", armour split): base; [M] cab 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8)
		{front	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] cab front upper plate 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 12
		{rear	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] cab 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{left	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] cab 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{right	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split): inner face (Godny, joint with body1); was read 0.1
		{top	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] cab 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 6
		{bottom	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split): inner face (on body); was read 6
	}
	; Godny note of the old line kept: внутренняя стенка
}
{volume "body3"	;моторное верх
	{tags "body"}
	{component "body"}
	{thickness 8	; 2026-11-30 (owner: "yes begin doing it", armour split): base; [M] engine hood 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8)
		{front	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] engine hood 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 12
		{rear	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split): inner face (against body1); was read 8
		{left	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] engine hood 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{right	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] engine hood 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{top	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] engine hood 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{bottom	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split): inner face (joint with body4); was read 6
	}
	; Godny note of the old line kept: гласис
}
{volume "body4"	;моторное низ
	{tags "body"}
	{component "body"}
	{thickness 8	; 2026-11-30 (owner: "yes begin doing it", armour split): base; [M] lower engine 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8)
		{front	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] lower engine 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 12
		{rear	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split): inner face (inside body1); was read 8
		{left	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] lower engine 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{right	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] lower engine 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{top	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split): inner face (joint with body3); was read 6
		{bottom	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] lower engine 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 6
	}
}
{volume "body5"	;десантное
	{tags "body"}
	{component "body"}
	{able {holed}}
	{thickness 8	; 2026-11-30 (owner: "yes begin doing it", armour split): base; [M] troop compartment 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8)
		{front	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] troop compartment 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{rear	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] troop compartment 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{left	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] troop compartment 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{right	8}	; 2026-11-30 (owner: "yes begin doing it", armour split): [M] troop compartment 8 (MACE ho_ha.ext :17 :22 :27 :32, all hull volumes 8); was read 8
		{top	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split): open top of the troop compartment (owner: open tops read 0.1); was read 6
		{bottom	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split): inner face (on body); was read 6
	}
}
{volume "engine"
	{thickness 5}	; 2026-12-11 owner: "8 if the face is enclosed by other polygons then engines should just be some realistic number": the engine box is interior (enclosed by the hull volumes, armorview interior true), so it takes a realistic engine figure, light armour 5 (coordinator figure ANSWERS.md A8) [I], not a hull figure. Was: {thickness 10}
}
{Volume "fuel"
	{thickness 1}
}
{volume "door3"
	{tags "door3"}
	{component "door3"}
	{thickness 8}
}
{volume "door4"
	{tags "door4"}
	{component "door4"}
	{thickness 8}
}
{volume "doorleft"
	{tags "doorl"}
	{component "doorl"}
	{thickness 8	; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0026 side door 8 [M] (MACE ho_ha.ext doorl 8). Was: {thickness 6
		{left	8}
	}
}
{volume "doorright"
	{tags "doorr"}
	{component "doorr"}
	{thickness 8	; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0026 side door 8 [M] (MACE ho_ha.ext doorr 8). Was: {thickness 6
		{right	8}
	}
}
("vol_body_hole_only" name(hole_bod))
; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0024 sponson floor strips under the upper hull overhang, hull plate 8 (MACE ho_ha.ext all hull volumes 8) [M][I]. Was: none
{volume "body6"
	{tags "body"}
	{component "body"}
	{thickness 8}
}
{volume "body7"
	{tags "body"}
	{component "body"}
	{thickness 8}
}
; --- end Godny hitbox armor ---
;{volume "cabin"	; 2026-12-03 (owner: "get all the entities done"): dead line, ho-ha3mgun.mdl has no volume cabin; kept as a comment, was live
	;{tags "cabin"}
	;{component "cabin"}
	;{thickness 15}
;}
;{volume "door"	; 2026-12-03 (owner: "get all the entities done"): dead line, ho-ha3mgun.mdl has no volume door; kept as a comment, was live
	;{tags "door"}
	;{component "door"}
	;{thickness 15}
;}
;{volume "cargo"	; 2026-12-03 (owner: "get all the entities done"): dead line, ho-ha3mgun.mdl has no volume cargo; kept as a comment, was live
	;{tags "cargo"}
	;{component "cargo"}
	;{thickness 15}
;}
("armor_light_btr" args 1.0)



{sensor
	{visor "main" {bone "visor1"} {vision "vehicle_main"}}
	{visor "gunner1" {bone "mgun1"}}
	{visor "gunner2" {bone "mgun2"}}
	{visor "gunner3" {bone "mgun3"}}
	{visor "view-around"
		{vision "none"}
		{bone "basis"}
	}
}
{placer
	{place "driver" {visor "main"}}
	{place "gunner1" {useVision} {visor "gunner1"}}
	{place "gunner2" {useVision} {visor "gunner2"}}
	{place "gunner3" {useVision} {visor "gunner3"}}
}


("wheel" args "wheelright1")
("wheel" args "wheelleft1")
("tracks")

{extender "inventory"
	{weapon "mgun"
		{mask clear}
	}
	{weapon "mgun1"
		{mask "weapon mgun"}
	}
	{box
		{item "type3at_a" "grenade" 10}
		{item "type99" "grenade" 25}
		{item "smoke" "grenade" 10}
		{item "bandage" 10}
		{item "dynamite"}
		{item "type99_mg" filled {user "mgun1"}}
		{item "type99_mag" "ammo" 2400}
	}
}
{Weaponry
	{place "mgun1"
		{type "mgun_main"}
		{LinkBone "mgun1"}
		{LinkAnimation "off"}
		{gunner "gunner1"}
		{charger "gunner1"}
		{foresight "foresight4"}
		("abm_mgun")
		{basic}
	}
	{place "mgun2"
		{type "mgun_right"}
		{LinkBone "mgun2"}
		{LinkAnimation "off"}
		{weapon "type99_mg" filled}
		{gunner "gunner2"}
		{charger "gunner2"}
		{foresight "foresight5"}
		("abm_mgun")
		{basic}
	}
	{place "mgun3"
		{type "mgun_left"}
		{LinkBone "mgun3"}
		{LinkAnimation "off"}
		{weapon "type99_mg" filled}
		{gunner "gunner3"}
		{charger "gunner3"}
		{foresight "foresight6"}
		("abm_mgun")
		{basic}
	}

}

(include "/properties/robz/vehicle.inc")

{Chassis
	; left track must be first
	("tank_trace_track" fx("tracks_mid") step(0.52) len(1.0) boneleft("FXtraceL2") boneright("FXtraceR2"))
	("car_trace" fx("tracewheel02") step(0.09) wheell("wlf") wheelr("wrf") bonel("FXtraceL1") boner("FXtraceR1"))
	{Locomotion ("locomotion")
		{MaxSpeed 33.33}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 33.33 km/h = 2/3 x real 50 km/h [H]; was {MaxSpeed 50} (set 2026-12-04 from {MaxSpeed	35})
		{maxSpeedAtMaxTurn 6}
		{StartTime 11}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 20.6 hp/t (134 hp [H1], 6.5 t [H1]): pull in top gear = 0.85 x P / (m x 0.8 x V real 50 km/h, middle of the top gear) = 1.18 m/s2, less rolling 0.035 x g [E]; StartTime = game top / (pull - rolling); was {StartTime	30}
		{BrakeTime	1.5}
		{StopTime 2.5}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 27 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from ho-ha3mgun.def, ho-ha3mgun_single.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.035 x g [E] = 0.34 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime	2.5}
		{TurnRadius	8}
		{Gears 0.078 0.157 0.323 0.592 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of 4F1R x 2 ranges 8F2R off-road truck SPA Dovunque 35, Lancia 3Ro, SOMUA (truck_4x2range_generic), 5 forward [E]: real 4.7 9.4 19.4 35.5 60 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real); was {Gears  0.1 0.2 0.3 1}
		{RearGears 0.192}	; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), truck_4x2range_generic, 1 gear [E]: real 6.4 km/h (old share x real top 50 km/h) = game 6.4 km/h, share = real / MaxSpeed 33.33; was {RearGears 0.128} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of truck_4x2range_generic, 1 gear [E]: real 7.7 km/h as share of the top forward speed; was {RearGears  0.25}

		{MaxSlope 20}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 20 deg [E], wheeled class figure, drive not known, no figure for this vehicle; the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		(mod "as64_enhanced" {Power 134} {DriveClass "halftrack"} {RollingResistance 0.035} {DriveGears 0.094 0.188 0.388 0.71 1.2} {DriveBrakeTime 2.25})	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 134 hp [E] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 134 hp x 2/3 = 89.333, the speed scale); DriveClass halftrack; RollingResistance 0.035 x g = the 2026-12-04 physical StopTime 27 s as rolling drag ((MaxSpeed 33.33 / 3.6) / 27 / g); Gears = the whole truck_4x2range_generic box, 5 gears, real km/h / real top 50 (governed: last gear 60 km/h above the top), 1 added low gear(s) kept (Classic keeps {Gears 0.078 0.157 0.323 0.592 1}); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2.25 s = MaxSpeed 33.33 km/h / 3.6 / (0.42 x g), fallback rule 0.42 g halftrack (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 1.5 (outside this list; Classic keeps it); {DriveMass 6500} dropped: the entity {mass} is now that weight (brief 4), was: {DriveMass 6500}
	}
	{speed {Normal 33.33} {Fast 33.33}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 50 km/h); was {speed {Normal 50} {Fast 50}} (set 2026-12-04 from {speed {Normal 35} {Slow 35}})
	{FuelBag
		{volume 200 }
		{rate	10 }
		{remain 200 }
		{fuel "fuel"}
	}
}

{mass 6500}	; 2026-12-16 brief 4 (owner: entity mass = the real weight, both modes, N-820): 6500 kg = 6.5 t, the real weight (loco.report.tsv, the wave 23 speedset's sources; the drive model's DriveMass), for ho-ha3mgun.def, ho-ha3mgun_single.def; was: {mass 8200}
; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): open compartment holes, interior tags, seat bones
{volume "body2" {tags "op_bay" "open_top"}}
{volume "body5" {tags "op_bay" "open_top"}}
{volume "inbody" {tags "op_in"}}
{volume "inventory" {tags "op_in"}}
{volume "inventory1" {tags "op_in"}}
{volume "sticky" {tags "op_in"}}

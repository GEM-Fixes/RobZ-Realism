; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/btr/sdkfz251_1/sdkfz251_1_late_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
(include "/properties/robz/volumes.inc")
(include "/properties/armoredcar.ext")
(include "/properties/selection/robz_selbox_vehicle.inc" tex("robz_selbox_l3w2.ebm") sx(0.2389) sy(0.5603))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by sdkfz251_1_late_single sdkfz251_1_late_ss sdkfz251_1_late, hull 5.80 x 2.05 m [I] from the model, box 7.06 x 3.01 m, class l3w2; was (include "/properties/selection/vehicle.inc" scale(1.0))
{Extension "sdkfz251_d.mdl"}
{extension "crew.ext"}
{props "vehicle" "armored_car" "tank" "turret" "wheeled_8" "explosion_throw_crew" "vision_vehicle_medium" "switch_mgun" "sdkfz251_1" "opened"}
{volume "body" {tags "open_top"}}	; 2026-12-24 owner: "For robz wp should be lower in targeting unless the vehicle is open topped": open_top marks a part under the open roof for target/ammo.set
; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): "opened" marks the
;   open top; bay_floor and the interior boxes listed get op_in (inside burst, contract.md); hole_bod already holds
;   the bay (otbtr_b)
; 2026-12-04 owner: "The floor should just be made to not interact with bullets no? Why are we artificially raising thicknesses": inside floor box
;   thickness back from 27 (otfinal) to its value before (new otfinal boxes: 1). A round piercing an op_in volume
;   now runs no pierce rows at all (safety_open_inside.inc, block opened, on pierce overload), so no thickness is
;   needed to stop bullets. bay_floor 1 (as before otfinal)
{volume "bay_floor" {able clear {bullet}} {tags "op_in"} {thickness 1}}
{volume "inbody" {tags "op_in"}}
{volume "inventory" {tags "op_in"}}
{volume "inventory1" {tags "op_in"}}

{extender "enumerator"
	{digit_folder "ger"}
}
(include "/properties/resupply_generic.inc")
("halftrack_ammo_ger_inf")
{extender "shield"
	{on}
}
; --- Godny hitbox armor (ported from GodnyMod: sdkfz251_1.def) ---
("vol_sticky_grenade_target" name(sticky))
; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0111 the floor box "body" under the hull read the armoredcar.ext default 4; belly 8 (BALANCE 251/1 belly 8, line 5248). Was: no entry (4)
{volume "body" {thickness 8}}
{volume "body1"	;дно десантного
	{tags "body"}
	{component "body"}
	{able {holed}}
	{thickness 8
		{front	0.1}	;внутренняя стенка
		;	{rear	8}
		{top	0.1}	; 2026-11-30 armour split ("yes begin doing it"): inner face under body2; was 6
		{bottom	8}	; 2026-11-30 armour split ("yes begin doing it"): belly, [G] sdkfz251d_1.ext:18 (lower hull 8); was 6
	}
}
{volume "body2"	;верх десантного
	{tags "body"}
	{component "body"}
	{able {holed}}
	{thickness 8
		{front	10}	; 2026-11-30 armour split ("yes begin doing it"): upper hull front, [G] sdkfz251d_1.ext:24; was 8
		;	{rear	8}
		{top	0.1}	; 2026-11-30 armour split ("yes begin doing it"): open-topped compartment, no roof plate; was 6
		{bottom	0.1}	; 2026-11-30 armour split ("yes begin doing it"): inner face on body1; was 6
	}
}
{volume "body3"	;верх моторного
	{tags "body"}
	{component "body"}
	{thickness 8
		{front	0.1}	;внутренняя стенка
		{rear	0.1}	;внутренняя стенка
		{top	10}	;гласис	; 2026-11-30 armour split ("yes begin doing it"): hood top, [G] sdkfz251d_1.ext:36; was 8
		{bottom	0.1}	; 2026-11-30 armour split ("yes begin doing it"): inner face on body4; was 6
	}
}
{volume "body4"	;низ моторного
	{tags "body"}
	{component "body"}
	{thickness 8
		{front	14.5}
		{rear	0.1}	; 2026-11-30 armour split ("yes begin doing it"): inner face at body1; was 8 (line was commented out)
		{top	0.1}	;внутренняя стенка
		{bottom	8}	; 2026-11-30 armour split ("yes begin doing it"): belly, [G] sdkfz251d_1.ext:29 (engine1 base 8); was 6
	}
}
{Volume "mgun_shield"
	{component "mgun_shield"}
	{thickness 8	; 2026-12-22 owner: "Do the other 251s the same" (front 16, sides stay): same 8 mm; the base game mgun_shield.vol names every face front, the copy in this folder names them top, so HE wear is 8 ; 2026-11-30 armour split ("yes begin doing it"): MG shield, [G] sdkfz251d_1.ext:40; was 10
	}
}
("vol_body_hole_only" name(hole_bod))
{volume "engine"
	{thickness 5}	; 2026-12-11 owner: "8 if the face is enclosed by other polygons then engines should just be some realistic number": the engine box is fully enclosed (interior in all six sheet views, armorview 2026-12-11), the plates around it carry the hull figures; light armour engine figure 5 (ANSWERS.md A8 default) [I]. Was: {thickness 10}
}
{volume "inventory"	;правая боеукладка
	{thickness 3
		{bottom	0.1}
	}
}
{volume "inventory1"	;левая боеукладка
	{thickness 3
		{bottom	0.1}
	}
}
{volume "detail3"	;трак на морде
	{component "detail3"}
	{thickness 8}
}
{volume "zipl1"
	{component "zipl1"}
	{thickness 6}
}
{volume "zipr1"
	{component "zipr1"}
	{thickness 6}
}
; --- end Godny hitbox armor ---
{component "sticky_body"}

;("vol_body_plate_lower" name(body5) mm(15))	; 2026-12-03 (owner: "get all the entities done"): dead line, its model (body, body1-4, engine) has no volume body5; kept as a comment, was live
;("vol_body_plate_lower" name(body6) mm(15))	; 2026-12-03 (owner: "get all the entities done"): dead line, its model (body, body1-4, engine) has no volume body6; kept as a comment, was live
;{volume "engine1"	; 2026-12-03 (owner: "get all the entities done"): dead line, its model has no volume engine1; kept as a comment, was live
	;{tags "engine"}
	;{component "engine"}
	;{thickness 20}
;}
;{volume "engine2"	; 2026-12-03 (owner: "get all the entities done"): dead line, its model has no volume engine2; kept as a comment, was live
	;{tags "engine"}
	;{component "engine"}
	;{thickness 20}
;}
;{Volume "fuel"	; 2026-12-03 (owner: "get all the entities done"): dead line, its model has no volume fuel; kept as a comment, was live
	;{thickness 1}
;}
("armor_medium" args 1.0)

("crew_2_human")
("crew_human" place(seat1) bone(seat01) door(emit3) animation(passenger1))
("crew_human" place(seat2) bone(seat02) door(emit4) animation(passenger2))
("crew_human" place(seat3) bone(seat03) door(emit5) animation(passenger1))
("crew_human" place(seat4) bone(seat04) door(emit6) animation(passenger2))
("crew_human" place(seat5) bone(seat05) door(emit7) animation(passenger1))
("crew_human" place(seat6) bone(seat06) door(emit8) animation(passenger2))
("crew_human" place(seat7) bone(seat07) door(emit9) animation(passenger1))
("crew_human" place(seat8) bone(seat08) door(emit10) animation(passenger2))


{placer
	{place "driver"		{group "driver"} {visor "driver"}}
	{place "gunner"		{group "driver"} {visor "main"} {turnoff {targetable 0}}}
	; 2026-12-04 seat fix, link bone missing in the model: commander named link bone commander, which
	;   sdkfz251_d.mdl lacks, so ePlacer::BreakSeats broke the seat at spawn (dead seat). The commander sits under the
	;   cab armour beside the driver: no link bone = valid inside seat, not targetable, like the inside crew macros.
	{place "commander" {LinkBone ""}}
}



; 2026-12-05 vehloads2, owner: "For weapon loads adjust german mg ammo, fix the defects. Look at GoH and mace for the other ammo loads you did not find a source on. Otherwise make an educated guess." (vehloads2 header): MG on board 2010 (box + loaded in the weapons; MG AP belt 40 %); as sdkfz251_1
{extender "inventory"
	{weapon "mgun"
		{mask "weapon mgun"}
	}
	{Box
		{item "m24x5" "grenade" 10}
		{item "m24" "grenade" 25}
		{item "smoke" "grenade" 10}
		{item "bandage" 10}
		{item "dynamite"}
		{item "mg42" filled {user "mgun"}}
		{item "mg_mauser drum ammo" 2010}	; 2026-12-05 vehloads2: was 2500
		{item "panzerfaust_60 weapon" 2 filled}
	}
}
{Weaponry
	{place "mgun"
		{type "mgun_main"}
		{LinkBone "mgun2"}
		{LinkAnimation "off"}
		{charger "gunner"}
		{gunner "gunner"}
		("abm_mgun")
	}
}

("wheel" args "wheelright1")
("wheel" args "wheelleft1")
("tracks")

{Chassis
	{Locomotion ("locomotion")
		{MaxSpeed 35}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 35 km/h = 2/3 x real 52.5 km/h [H]; was {MaxSpeed 52.5} (set 2026-12-04 from {MaxSpeed	33})
		{maxSpeedAtMaxTurn 6}
		{StartTime 32.8}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 11.6 hp/t (100 hp [H1], 8.61 t [H]): pull in top gear = 0.85 x P / (m x 0.79 x V real 52.5 km/h, middle of the top gear) = 0.64 m/s2, less rolling 0.035 x g [E]; StartTime = game top / (pull - rolling); was {StartTime	30}
		{BrakeTime	1.5}
		{StopTime 2.5}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 28.3 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from sdkfz251_1_late.def, sdkfz251_1_late_single.def, sdkfz251_1_late_ss.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.035 x g [E] = 0.34 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime	2.5}
		{TurnRadius	8}
		{Gears 0.1 0.2 0.377 0.577 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of Hanomag U 50 4F1R x 2 ranges 8F2R, Sd.Kfz. 11 / 251 (hanomag_u50), 5 forward [E]: real 5.3 10.5 19.8 30.3 52.5 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real); was {Gears  0.1 0.2 0.3 1}
		{RearGears 0.265}	; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), hanomag_u50, 1 gear [E]: real 9.3 km/h (old share x real top 52.5 km/h) = game 9.3 km/h, share = real / MaxSpeed 35; was {RearGears 0.177} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of hanomag_u50, 1 gear [E]: real 9.3 km/h as share of the top forward speed; was {RearGears  0.25}
		{MaxSlope 24}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 24 deg [H1] (44.5 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		(mod "as64_enhanced" {Power 100} {DriveClass "halftrack"} {DriveMass 8610} {RollingResistance 0.035} {DriveBrakeTime 2.36})	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 100 hp [H1] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 100 hp x 2/3 = 66.667, the speed scale); DriveClass halftrack; DriveMass 8610 kg = 8.61 t (loco.report; the entity {mass} 8500 stays for the physics); RollingResistance 0.035 x g = the 2026-12-04 physical StopTime 28.3 s as rolling drag ((MaxSpeed 35 / 3.6) / 28.3 / g); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2.36 s = MaxSpeed 35 km/h / 3.6 / (0.42 x g), fallback rule 0.42 g halftrack (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 1.5 (outside this list; Classic keeps it)
	}
	{FuelBag
		{volume 160}
		{rate	10}
		{remain 160 }
		{fuel "fuel"}
	}
	{speed {Normal 35} {Fast 35}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 52.5 km/h); was {speed {Normal 52.5} {Fast 52.5}} (set 2026-12-04 from {speed {Normal 33} {Slow 33}})
	; left track must be first
	("tank_trace" fx("tracks_mid") step(0.5) len(0.86) boneleft("FXtraceL2") boneright("FXtraceR2"))
	("car_trace" fx("tracewheel02") step(0.09) wheell("wlf") wheelr("wrf") bonel("FXtraceL1") boner("FXtraceR1"))
}
{mass 8500}

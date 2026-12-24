; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/car/np_sdkfz8/np_sdkfz8_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
(include "/properties/robz/volumes.inc")
(include "/properties/armoredcar.ext")
{volume "transmission" {Position 25.4 0 -1}}	; 2026-12-22 owner: "Make sure all armored cars have a transmission": gearbox box behind the front engine, under the front of the crew space (box and part in armoredcar.ext). Was: none (box at the bone body, mid hull)
(include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l4w3.ebm") sx(0.273) sy(0.6937) ox(-2))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by np_sdkfz8_single np_sdkfz8, hull 7.35 x 2.44 m [I] from the model, box 8.74 x 3.44 m, class l4w3, centre -0.10 m fore; was (include "/properties/selection/vehicle.inc" scale(1.1))
{props "vehicle" "armored_car" "wheeled_8" "vision_vehicle_medium" "opened"}
{volume "body" {tags "open_top"}}	; 2026-12-24 owner: "For robz wp should be lower in targeting unless the vehicle is open topped": open_top marks a part under the open roof for target/ammo.set
; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): "opened" marks the
;   open top; bay and hole_bay are the open compartment catch box and its hole (model volumes); bay_floor and the
;   interior boxes listed get op_in (inside burst, contract.md); shield opened by the hole; open tractor, all seats;
;   the canvas hood (shield, 0.3 mm) opened over the crew (otbtr_b)
{volume "bay" {able clear {holed} {contact} {nolook}}}
("vol_body_hole_only" name(hole_bay))
{volume "shield" {able {holed}}}
; 2026-12-04 owner: "The floor should just be made to not interact with bullets no? Why are we artificially raising thicknesses": inside floor box
;   thickness back from 27 (otfinal) to its value before (new otfinal boxes: 1). A round piercing an op_in volume
;   now runs no pierce rows at all (safety_open_inside.inc, block opened, on pierce overload), so no thickness is
;   needed to stop bullets. bay_floor 1 (as before otfinal)
{volume "bay_floor" {able clear {bullet}} {tags "op_in"} {thickness 1}}
{collider "truck"}
("armor_medium" args 1.0)
{tag "heavy_tow"}

{boarder
	{anm "passengers"
		{forward	{begin	"board_SdKfz251-1"} {end "seat_passenger"}}
		{reverse 	{end	"emit_tank_1"}}
	}
	{anm "passengers1"
		{forward	{begin	"board_SdKfz251-1"} {end "seat_passenger"}}
		{reverse 	{end	"emit_body"}}
	}
	{anm "driver"
		{forward	{begin	"board_SdKfz251-1"} {end "seat_driver_car"}}
		{reverse 	{end	"emit_body" 1}}
	}
	{anm "commander"
		{forward	{begin	"board_SdKfz251-1"} {end "seat_passenger"}}
		{reverse 	{end	"emit_body" 1}}
	}
}
(include "/properties/robz/crew.inc")

{placer
	{place "driver" {visor "driver"}}
	{place "commander" {visor "main"}}
}
("crew_human_no_targetable" place(driver)	door(emit1) bone(driver) animation(driver)		group(crew))
("crew_human_no_targetable" place(commander)	door(emit2) bone(commander) animation(commander)	group(crew))
("crew_human_no_targetable" place(seat2)	door(emit3) bone(seat02) animation(passengers1)	group(passengers))
("crew_human_no_targetable" place(seat3)	door(emit4) bone(seat03) animation(passengers)	group(passengers))
("crew_human_no_targetable" place(seat4)	door(emit4) bone(seat04) animation(passengers1)	group(passengers))
("crew_human_no_targetable" place(seat5)	door(emit5) bone(seat05) animation(passengers)	group(passengers))
("crew_human_no_targetable" place(seat6)	door(emit6) bone(seat06) animation(passengers1)	group(passengers))
("crew_human_no_targetable" place(seat7)	door(emit6) bone(seat07) animation(passengers1)	group(passengers))

("wheel" args "wheelright1")
("wheel" args "wheelleft1")
("tracks")


{Extension "np_sdkfz8.mdl"}
{mass 15000}
{Chassis
	{Locomotion ("locomotion")
		{MaxSpeed 34}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 34 km/h = 2/3 x real 51 km/h [H]; was {MaxSpeed 51} (set 2026-12-04 from {MaxSpeed	30})
		{maxSpeedAtMaxTurn 6}
		{StartTime 25.5}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 12.6 hp/t (185 hp [H1], 14.7 t [H1]): pull in top gear = 0.85 x P / (m x 0.79 x V real 51 km/h, middle of the top gear) = 0.71 m/s2, less rolling 0.035 x g [E]; StartTime = game top / (pull - rolling); was {StartTime	20}
		{BrakeTime	1.5}
		{StopTime 2.5}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 27.5 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from np_sdkfz8.def, np_sdkfz8_single.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.035 x g [E] = 0.34 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime	2.5}
		{TurnRadius	8}
		{Gears 0.1 0.2 0.378 0.578 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of ZF 4F1R x 2 ranges 8F2R, Sd.Kfz. 8 DB 10 (zf_12t), 5 forward [E]: real 5.1 10.2 19.3 29.5 51 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real); was {Gears  0.2 0.3 0.4 1}
		{RearGears 0.267}	; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), zf_12t, 1 gear [E]: real 9.1 km/h (old share x real top 51 km/h) = game 9.1 km/h, share = real / MaxSpeed 34; was {RearGears 0.178} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of zf_12t, 1 gear [E]: real 9.1 km/h as share of the top forward speed; was {RearGears  0.25}
		{MaxSlope 24}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 24 deg [H1] (44.5 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		(mod "as64_enhanced" {Power 185} {DriveClass "halftrack"} {DriveMass 14700} {RollingResistance 0.035} {DriveBrakeTime 2.29})	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 185 hp [H1] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 185 hp x 2/3 = 123.333, the speed scale); DriveClass halftrack; DriveMass 14700 kg = 14.7 t (loco.report; the entity {mass} 15000 stays for the physics); RollingResistance 0.035 x g = the 2026-12-04 physical StopTime 27.5 s as rolling drag ((MaxSpeed 34 / 3.6) / 27.5 / g); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2.29 s = MaxSpeed 34 km/h / 3.6 / (0.42 x g), fallback rule 0.42 g halftrack (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 1.5 (outside this list; Classic keeps it)
	}
	{FuelBag
		{volume 250}
		{rate	14}
		{remain 250 }
		{fuel "fuel"}
	}
	{speed {Normal 34} {Fast 34}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 51 km/h); was {speed {Normal 51} {Fast 51}} (set 2026-12-04 from {speed {Normal 30} {Slow 30}})
}

{extender "inventory"
	{Box
		{item "can" 2}
		{item "dynamite" 1}
	}
}
(include "/properties/robz/vehicle.inc")

{Chassis
	; left track must be first
	("tank_trace_track" fx("tracks_mid") step(0.52) len(1.0) boneleft("FXtraceL2") boneright("FXtraceR2"))
	("car_trace" fx("tracewheel02") step(0.09) wheell("wlf") wheelr("wrf") bonel("FXtraceL1") boner("FXtraceR1"))
}

{Placer
	{place "attach01"
		{entity "mauzer"}
		{Linkbone "attach01"}
		{handlebone "basis"}
		{obstacle disable}
	}
	{place "attach02"
		{entity "mauzer"}
		{Linkbone "attach02"}
		{handlebone "basis"}
		{obstacle disable}
	}
	{place "attach03"
		{entity "mauzer"}
		{Linkbone "attach03"}
		{handlebone "basis"}
		{obstacle disable}
	}
	{place "attach04"
		{entity "mauzer"}
		{Linkbone "attach04"}
		{handlebone "basis"}
		{obstacle disable}
	}
	{place "attach05"
		{entity "ammo_box_ger_art"}
		{Linkbone "attach05"}
		{handlebone "basis"}
		{obstacle disable}
	}
	{place "attach06"
		{entity "can"}
		{Linkbone "attach06"}
		{handlebone "basis"}
		{obstacle disable}
	}
	{place "attach07"
		{entity "can"}
		{Linkbone "attach07"}
		{handlebone "basis"}
		{obstacle disable}
	}
}
; define_place_squat_lie: {placer {place}} {Volume "%place" {tags} {able}}
;   place - name of {place}, name of {linkbone}, name of {Volume}
;   e.g. none (not called)
(define "define_place_squat_lie"
	{placer
		{place "%place"
			{linkbone "%place"}
			{attach squat_lie}
			{turnoff {shadow}}
			{obstacle disable}
		}
	}
	{Volume "%place"
		{tags "attach" "attach_%place"}
		{able clear {bullet 0} {touch 1}}
	}
)
{extender "shield"
	(mod "mp"
		{off}
	)
}
{component "shield"
	{RepairTime 10}
}
{volume "shield"
	{thickness 0.3}
}
("vol_body_plate" name(body) mm(2))	; 2026-12-03 armour split ("blitz numbers"): unarmoured tractor body and cab sheet, [G family Opel Blitz] Gates of Hell car.ext:198 body(2.0); was 8
("vol_body_plate" name(body2) mm(2))	; 2026-12-03 armour split ("blitz numbers"): unarmoured tractor body and cab sheet, [G family Opel Blitz] Gates of Hell car.ext:198 body(2.0); was 8
("vol_body_plate" name(body3) mm(2))	; 2026-12-03 armour split ("blitz numbers"): unarmoured tractor body and cab sheet, [G family Opel Blitz] Gates of Hell car.ext:198 body(2.0); was 8
{component "engine"
	{RepairTime 60}	; 2026-12-22 owner: "yes" to "engine repair time 15 s -> 60 s": as armoredcar.ext. Was: 10
}
{volume "engine"
	{thickness 1.5}	; 2026-12-03 armour split ("blitz numbers"): engine, [G family Opel Blitz] Gates of Hell car.ext:198 engine(1.5); was 10
}
; 2026-12-03 armour split ("blitz numbers"): wheel area of armoredcar.ext 5 -> 0.5, [G family Opel Blitz] Gates of Hell vehicle.ext:546 wheel 0.5; was 5. Tracks 20 kept (no Blitz figure)
{armor {setting "wheel" {thickness 0.5}}}
; 2026-12-03 armour check (owner on np_sdkfz8 tracks: "move to track standard"): the split German half-tracks (btr/np_sdkfz251_1, np_sdkfz250_11, sdkfz8, np_sdkfz8_flak, armorview sheets of 2026-12-03) read trackleft / trackright 20 from the ("tracks") macro of properties/vehicle.ext:71-81 with no own line; this def reads the same 20 from the same macro (line 44), so it is on the standard already; no figure changed

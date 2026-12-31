; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/car/np_sdkfz251_1/np_sdkfz251_1_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
(include "/properties/robz/volumes.inc")
(include "/properties/armoredcar.ext")
(include "/properties/selection/robz_selbox_vehicle.inc" tex("robz_selbox_l3w2.ebm") sx(0.2524) sy(0.5659))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): hull 5.86 x 2.20 m [I] from the model, box 7.13 x 3.18 m, class l3w2; was (include "/properties/selection/vehicle.inc" scale(1.0))
{Extension "sdkfz251_1.mdl"}
{bone "foresight4" {Matrix34 -1 0 0 0 -0.999995 0.00327491 0 0.00327491 0.999995 -8 2.10789 0.274943}}	; 2026-12-05 owner: "Build the checker and fix" (selffire): rear MG bore turned to the rear: foresight4 in sdkfz251_1.mdl pointed forward from the rear mount through the standing rear gunner (selffire: hit in every aim, 0.4 m from the muzzle) while the gun mesh and the gunner face rear; rear MG mount fired to the rear and up [H]; was the model matrix with X forward
{bone "mgun1_rot" {limits -15 10}}	; 2026-12-05 owner: "Build the checker and fix" (selffire): with the bore turned, mgun1_rot plus now lowers the rear barrel: -15 10 keeps the drawn rear arc of -10 down to +15 up [E]; was the model limits -10 15
{extension "crew.ext"}
{props "vehicle" "armored_car" "tank" "turret" "wheeled_8" "explosion_throw_crew" "vision_vehicle_medium" "open_door2" "opened"}
{volume "body" {tags "open_top"}}	; 2026-12-24 owner: "For robz wp should be lower in targeting unless the vehicle is open topped": open_top marks a part under the open roof for target/ammo.set
; 2026-12-04 halftrack fix X05 (owner: "Make sure all the half-tracks are setup correctly."): half-track wheel block wheeled_8 (car.inc: tracks keep it moving, a flat tyre makes it slow) as the parent def; was "wheeled"
; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): "opened" marks the
;   open top; bay and hole_bay are the open compartment catch box and its hole (model volumes); bay_floor and the
;   interior boxes listed get op_in (inside burst, contract.md); driver and co-driver keep the body5 roof (hole ends
;   0.3 m behind them) (otbtr_b)
{volume "bay" {able clear {holed} {contact} {nolook}}}
("vol_body_hole_only" name(hole_bay))
; 2026-12-04 owner: "The floor should just be made to not interact with bullets no? Why are we artificially raising thicknesses": inside floor box
;   thickness back from 27 (otfinal) to its value before (new otfinal boxes: 1). A round piercing an op_in volume
;   now runs no pierce rows at all (safety_open_inside.inc, block opened, on pierce overload), so no thickness is
;   needed to stop bullets. bay_floor 1 (as before otfinal)
{volume "bay_floor" {able clear {bullet}} {tags "op_in"} {thickness 1}}

{extender "enumerator"
	{digit_folder "ger2"}
}
; 2026-11-30 armour split ("Then keep working on the armor updates"): same hull and vols as btr/np_sdkfz251_1 (split in wave 18, records E:/arsenal-tmp/wave18/splits/gerhalf.records.md); the same figures here.
; 2026-11-30 armour split ("Then keep working on the armor updates"): hull plates of the Sd.Kfz. 251 from [G] sdkfz251d_1.ext:17-36 (lower hull 8,
;   nose 14.5, upper front 10, hood front 14.5, hood top 10). The armour macro of armoredcar.ext sets no area figure, so these own
;   figures are read. Slots mapped on the model (E:/arsenal-tmp/wave18/splits/gerhalf/geo). Was 15 on every plate.
{volume "body"	; lower hull tub
	{tags "body"}
	{component "body"}
	{thickness 8	; 2026-12-22 owner: "Do the other 251s the same": side names corrected in the .vol, the slots are now left and right (hull sides), bottom (belly) and rear (lower rear). Before that: 2026-11-30 armour split ("Then keep working on the armor updates"): hull sides (top and front slots), belly (rear slot) and lower rear (left slot), [G] sdkfz251d_1.ext:18; was 15
		{front	14.5}	; 2026-12-22 owner: "Do the other 251s the same": same plate, side name corrected in body.vol. Was: {right 14.5} ; 2026-11-30 armour split ("Then keep working on the armor updates"): lower nose, [G] sdkfz251d_1.ext:19; was 15
		{top	0.1}	; 2026-12-22 owner: "Do the other 251s the same": same plate, side name corrected in body.vol. Was: {bottom 0.1} ; 2026-11-30 armour split ("Then keep working on the armor updates"): inner face: top of the tub is the compartment floor (open top above); was 15
	}
}
{volume "body2"	; engine hood
	{tags "body"}
	{component "body"}
	{thickness 8	; 2026-12-22 owner: "Do the other 251s the same": side names corrected in the .vol, the slots are now left and right. Before that: 2026-11-30 armour split ("Then keep working on the armor updates"): hood sides (top and front slots), [G] sdkfz251d_1.ext:34; was 15
		{bottom	0.1}	; 2026-12-22 owner: "Do the other 251s the same": same plate, side name corrected in body2.vol. Was: {rear 0.1} ; 2026-11-30 armour split ("Then keep working on the armor updates"): inner face under the hood; was 15
		{rear	0.1}	; 2026-12-22 owner: "Do the other 251s the same": same plate, side name corrected in body2.vol. Was: {left 0.1} ; 2026-11-30 armour split ("Then keep working on the armor updates"): inner face at the driver compartment; was 15
		{front	14.5}	; 2026-12-22 owner: "Do the other 251s the same": same plate, side name corrected in body2.vol. Was: {right 14.5} ; 2026-11-30 armour split ("Then keep working on the armor updates"): upper nose plate, [G] sdkfz251d_1.ext:35; was 15
		{top	10}	; 2026-12-22 owner: "Do the other 251s the same": same plate, side name corrected in body2.vol. Was: {bottom 10} ; 2026-11-30 armour split ("Then keep working on the armor updates"): engine deck (this slot faces up), [G] sdkfz251d_1.ext:36; was 15
	}
}
("vol_body_plate_lower" name(body3) mm(8))	; 2026-11-30 armour split ("Then keep working on the armor updates"): side plate, [G] sdkfz251d_1.ext:18; was 15
("vol_body_plate_lower" name(body4) mm(8))	; 2026-11-30 armour split ("Then keep working on the armor updates"): side plate, [G] sdkfz251d_1.ext:18; was 15
("vol_body_plate_lower" name(body5) mm(10))	; 2026-11-30 armour split ("Then keep working on the armor updates"): driver front plate (upper hull front), [G] sdkfz251d_1.ext:24; was 15
("vol_body_plate_lower" name(body6) mm(8))	; 2026-11-30 armour split ("Then keep working on the armor updates"): side plate, [G] sdkfz251d_1.ext:18; was 15
("vol_body_plate_lower" name(body7) mm(8))	; 2026-11-30 armour split ("Then keep working on the armor updates"): side plate, [G] sdkfz251d_1.ext:18; was 15
("vol_body_plate_lower" name(body8) mm(8))	; 2026-11-30 armour split ("Then keep working on the armor updates"): rear plate, [G] sdkfz251d_1.ext:18; was 15
("vol_body_plate_lower" name(body9) mm(8))	; 2026-11-30 armour split ("Then keep working on the armor updates"): rear plate, [G] sdkfz251d_1.ext:18; was 15
("vol_body_plate_lower" name(body10) mm(8))	; 2026-11-30 armour split ("Then keep working on the armor updates"): rear plate, [G] sdkfz251d_1.ext:18; was 15
("vol_body_plate_lower" name(body11) mm(8))	; 2026-11-30 armour split ("Then keep working on the armor updates"): rear plate, [G] sdkfz251d_1.ext:18; was 15
("vol_body_plate_lower" name(body12) mm(8))	; 2026-11-30 armour split ("Then keep working on the armor updates"): rear plate, [G] sdkfz251d_1.ext:18; was 15
("vol_body_plate_lower" name(body13) mm(8))	; 2026-11-30 armour split ("Then keep working on the armor updates"): rear plate, [G] sdkfz251d_1.ext:18; was 15
{volume "engine"
	{tags "engine"}
	{component "engine"}
	{thickness 8	; 2026-11-30 armour split ("Then keep working on the armor updates"): nose box sides, [G] sdkfz251d_1.ext:29 (engine1, engine2 base); was 15
		{front	14.5}	; 2026-11-30 armour split ("Then keep working on the armor updates"): nose, [G] sdkfz251d_1.ext:30; was 15
		{top	10}	; 2026-11-30 armour split ("Then keep working on the armor updates"): top, [G] sdkfz251d_1.ext:36; was 15
		{bottom	0.1}	; 2026-11-30 armour split ("Then keep working on the armor updates"): inner face over the hull tub (the nose box is the outer face here, so it takes the nose plates; the built tanks keep the plate figure on an engine box behind a hull plate); was 15
	}
}
("vol_body_plate" name(body_l) mm(8))	; 2026-11-30 armour split ("Then keep working on the armor updates"): side stowage box, [G] sdkfz251d_1.ext:54 (armor1, armor2); was 10
("vol_body_plate" name(body_r) mm(8))	; 2026-11-30 armour split ("Then keep working on the armor updates"): side stowage box, [G] sdkfz251d_1.ext:54 (armor1, armor2); was 10
("vol_body_plate" name(mgun_turret) mm(10))
("vol_body_plate" name(shield) mm(8))	; 2026-12-22 owner: "Do the other 251s the same": same 8 mm; its faces were named front in mgun_shield.vol, now top, so HE wear stays at 8 ; 2026-11-30 armour split ("Then keep working on the armor updates"): MG shield, [G] sdkfz251d_1.ext:40; was 15
{component "body"
	{RepairTime 15}
}
{component "engine"
	{RepairTime 60}	; 2026-12-22 owner: "yes" to "engine repair time 15 s -> 60 s": as armoredcar.ext. Was: 20
}
("armor_medium" args 1.0)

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
		{item "mg34" filled {user "mgun"}}
		{item "mg_mauser" "drum" "ammo" 2500}	; 2026-12-30 owner: "Validate that allow weapons can resupply through the exact code" - was 7x57, rifle rounds the MG 34 cannot fire; now as the btr copy
	}
}
{Weaponry
	{place "mgun"
		{type "mgun_main"}
		{LinkBone "mgun"}
		{LinkAnimation "off"}
		{foresight "foresight3"}
		{charger "gunner"}
		{basic}
		("abm_mgun")
	}
	{place "mgun1"
		{type "mgun_main"}
		{weapon "mg34" filled}
		{LinkBone "mgun1"}
		{LinkAnimation "off"}
		{charger "gunner1"}
		{gunner "gunner1"}
		{foresight "foresight4"}
		{basic}
		("abm_mgun")
	}
}

("wheel" args "wheelright")	; 2026-12-04 halftrack fix X01 (owner: "Make sure all the half-tracks are setup correctly."): part of the model is wheelright; was ("wheel" args "wheelright1")
("wheel" args "wheelleft")	; 2026-12-04 halftrack fix X01 (owner: "Make sure all the half-tracks are setup correctly."): part of the model is wheelleft; was ("wheel" args "wheelleft1")
; 2026-12-04 halftrack fix X01 (owner: "Make sure all the half-tracks are setup correctly."): the model names its front wheel volumes wheelleft1 / wheelright1,
;   the parts are wheelleft / wheelright (as np_sdkfz250_7.def); was none
{volume "wheelleft1" {thickness 0.5} {tags "wheel"} {component "wheelleft"} {able {NoWoundDecal}}}
{volume "wheelright1" {thickness 0.5} {tags "wheel"} {component "wheelright"} {able {NoWoundDecal}}}
("tracks")

{Chassis
	{Locomotion ("locomotion")
		{MaxSpeed 35}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 35 km/h = 2/3 x real 52.5 km/h [H]; was {MaxSpeed 52.5} (set 2026-12-04 from {MaxSpeed	33})
		{maxSpeedAtMaxTurn 16}
		{StartTime 32.8}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 11.6 hp/t (100 hp [H1], 8.61 t [H]): pull in top gear = 0.85 x P / (m x 0.79 x V real 52.5 km/h, middle of the top gear) = 0.64 m/s2, less rolling 0.035 x g [E]; StartTime = game top / (pull - rolling); was {StartTime 20}
		{BrakeTime	1.5}
		{StopTime 2.5}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 28.3 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from np_sdkfz251_1.def, np_sdkfz251_1_late_single.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.035 x g [E] = 0.34 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime	2.5}
		{TurnRadius	8}
				{Gears 0.1 0.2 0.377 0.577 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of Hanomag U 50 4F1R x 2 ranges 8F2R, Sd.Kfz. 11 / 251 (hanomag_u50), 5 forward [E]: real 5.3 10.5 19.8 30.3 52.5 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real); was 0.1 0.5 0.8 1 from resource/properties/armoredcar.ext:150 (via resource/entity/-vehicle/car/np_sdkfz251_1/np_sdkfz251_1.def:3)
			{RearGears 0.265}	; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), hanomag_u50, 1 gear [E]: real 9.3 km/h (old share x real top 52.5 km/h) = game 9.3 km/h, share = real / MaxSpeed 35; was {RearGears 0.177} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of hanomag_u50, 1 gear [E]: real 9.3 km/h as share of the top forward speed; was 0.35 from resource/properties/armoredcar.ext:151 (via resource/entity/-vehicle/car/np_sdkfz251_1/np_sdkfz251_1.def:3)
		{MaxSlope 24}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 24 deg [H1] (44.5 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		{Power 100} {DriveClass "halftrack"} {DriveMass 8610} {RollingResistance 0.035} {DriveBrakeTime 2.36}	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 100 hp [H1] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 100 hp x 2/3 = 66.667, the speed scale); DriveClass halftrack; DriveMass 8610 kg = 8.61 t (loco.report; the entity {mass} 8500 stays for the physics); RollingResistance 0.035 x g = the 2026-12-04 physical StopTime 28.3 s as rolling drag ((MaxSpeed 35 / 3.6) / 28.3 / g); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2.36 s = MaxSpeed 35 km/h / 3.6 / (0.42 x g), fallback rule 0.42 g halftrack (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 1.5 (outside this list; Classic keeps it)
	}
	{FuelBag
		{volume 160}
		{rate	40}
		{remain 160 }
		{fuel "fuel"}
	}
	{speed {Normal 35} {Fast 35}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 52.5 km/h); was {speed {Normal 52.5} {Fast 52.5}} (set 2026-12-04 from {speed {Normal 12} {Slow 20}})
	; left track must be first
	("tank_trace" fx("tracks_mid") step(0.5) len(0.86) boneleft("FXtraceL2") boneright("FXtraceR2"))
	("car_trace" fx("tracewheel02") step(0.09) wheell("wlf") wheelr("wrf") bonel("FXtraceL1") boner("FXtraceR1"))
}
{mass 8500}

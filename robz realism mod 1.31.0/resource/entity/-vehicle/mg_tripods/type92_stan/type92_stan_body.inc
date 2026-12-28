(include "/properties/robz/volumes.inc")
(include "/properties/cannon_mgun.ext")
{collider "cannon_small"}
{props"cannon_small" "round_sandbag2" "vision_cannon_minimum" "mgun_tripod"}

{Weaponry
	{place "mgun"
		{type "mgun_main"}
		;{LinkBone ""}
		{weapon "type92_hmg" filled}
		{Rotate}	; 2026-12-25 owner: "Fix the stands": past its arc the crew turns the gun; the line was missing
	}
}
{extender "inventory"
	{box
		{item "ammo type92_strip" 500}	; 2026-12-05 owner: "Adjust breda safat and type 92 heavy mg to max ammo of 250." job mgcap: 220 + strip 30 in the gun = 250 (type92_stan, type92_stan_mohpa); gun load + box = 250 at start; resupply fills gun + box up to the box stock (eSupplyZoneExtender.cpp:394-401); was 480	; 2026-12-05 owner: "no the safat and type 92 keep the same total ammo as the laffetes have but their magazine size was to go to 250" (job mgcap2): gun 250 + box 500 = 750 = MG 34 Lafette total (mg34_lafette_body.inc: gun 250, box 400 + 100 AP) (type92_stan, type92_stan_mohpa); was 220
		{item "plant" 5}
	}
}

{Extension "type92_stan.mdl"}
; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": A6 "6 add them": barrel volume gun, text Cylinder r 0.8 length 12 along bone mgun +x,
;   measured from the weapon item mesh type1hmg (linked at bone mgun by cannon_mgun.ext, item root taken as the bone [I]): muzzle x 20.13 back to x 8.13 units, centre line from the barrel bins;
;   component and tags gun (cannon.inc gun rows match the name gun), thickness 6, the MG barrel figure. Was: no barrel volume
{Volume "gun" {Cylinder 0.8 12} {Bone "mgun"} {Matrix34 0 1 0 0 0 1 1 0 0 14.1263 -2.1826 -0.028}}
{volume "gun" {tags "gun"} {component "gun"} {thickness 6}}

{boarder
	{anm "gunner"
		{forward	{end "pose_vicers_gunner" 10}}
	}
	{anm "commander"
		{forward	{end "lie_take_item_end" 10}}
	}
	{anm "driver1"
		{forward {end "mgun_browning_driver_r" 10}}
	}
	{anm "driver2"
		{forward {end "mortar_driver_l" 10}}
	}

}

{sensor
	{visor "main"
		{vision "cannon_mgun"}
		{bone "turret"}
	}
}

{extender "cannon"
	{animation
		{move "mgun_browning_driver_r" "mortar_driver_l"}
		{reload  "" "squat_reload_gun end lie_take_item_end"}
	}
	{move {obstacle "close"}}
	{attack {obstacle "open"}}
	{rotate_ik_Limit 0}
}

{Volume "body1"
	{tags "body"}
	{able{obstacle 0}}
	; {thickness 1} 2026-12-03 owner: "get all the entities done": own 1 was hidden by the body area (armor setting body above); the area figure stands, said once
	{component "body"}
}
{Volume "body2" {tags "body"} {able {obstacle 0} {blast 0}} {component "body"}}
; 2026-12-03 owner: "get all the entities done": was ("vol_body_plate_no_obstacle_blast" name(body2) mm(1)), own 1 hidden by the body area (armor setting body above); same volume without the dead figure
{Volume "body3" {tags "body"} {able {obstacle 0} {blast 0}} {component "body"}}
; 2026-12-03 owner: "get all the entities done": was ("vol_body_plate_no_obstacle_blast" name(body3) mm(1)), own 1 hidden by the body area (armor setting body above); same volume without the dead figure
{Volume "body4" {tags "body"} {able {obstacle 0} {blast 0}} {component "body"}}
; 2026-12-03 owner: "get all the entities done": was ("vol_body_plate_no_obstacle_blast" name(body4) mm(1)), own 1 hidden by the body area (armor setting body above); same volume without the dead figure

{Texmod "dunkelgelb"}

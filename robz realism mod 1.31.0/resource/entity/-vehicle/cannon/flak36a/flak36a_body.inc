(include "/properties/cannon.ext")
{Extension "Flak36a.mdl"}
(include "/properties/selection/robz_selbox_cannon.inc" tex("robz_selbox_l3w3.ebm") sx(0.5262) sy(0.527))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by flak36a_fin flak36a, hull 5.41 x 5.40 m [I] from the model, box 6.64 x 6.63 m, class l3w3; was (include "/properties/selection/cannon.inc" scale(0.7))
{props "vehicle" "cannon" "wheeled" "vision_cannon_high" "muzzle_large" "gun_mode_change"}
{PatherID "cannon.large"}
{collider "cannon_heavy"}
; 2026-11-30 armour split ("Then keep working on the armor updates"): ("armor_heavy") written out with Gates of Hell figures, source goh 88mm_flak18.def / 88mm_flak36.def;
; threshold and durability numbers kept from armor_heavy; areas: turret, gun, shield, wheel, body
{armor
	{setting "turret"
		{thickness 7}	; 2026-11-30 armour split ("Then keep working on the armor updates"): unchanged 7, no real figure for the top carriage (goh has only the class figure 8), owner 2026-12-03 "use actual"
		{threshold  {blast {value 7}}}
		{durability {blast {value 20}}}
		{volumes "turret*"}
	}
	{setting "gun"
		{thickness 30}	; 2026-11-30 armour split ("Then keep working on the armor updates"): barrel [G] :25, was 7
		{threshold  {blast {value 5.6}}}
		{durability {blast {value 16}}}
		{volumes "gun*"}
	}
	{setting "shield"
		{thickness 10}	; 2026-11-30 armour split ("Then keep working on the armor updates"): gun shield front 10 (hinge side 6 not mapped) [G] :26,:33-37, was 10
		{durability
			{blast {value 21}}
			{pierce {value 999}}
		}
		{volumes "shield*"}
	}
	{setting "wheel"
		{thickness 0.5}	; 2026-11-30 armour split ("Then keep working on the armor updates"): tyre [G] :20-23, was 14
		{durability {pierce {koef 10}}}	; 2026-12-03 (owner: "Fix set 126 and 127", Set 126 gun wheels by type): wheel pierce wear koef 10 [E], as the class wheel area in cannon_armor.ext (this block does not use the class macro); a rifle round that harms the wheel wears 1/10 to 1/20 of it; was none (thickness x steel 1: one or two rifle hits broke the wheel)
		{volumes "wheel*"}
	}
	{setting "body"
		{thickness 10}	; 2026-11-30 armour split ("Then keep working on the armor updates"): unchanged 10, no real figure for the carriage and platform (goh has only the class figure 8), owner 2026-12-03 "use actual"
		{threshold  {blast {value 7}}}
		{durability {blast {value 20}}}
		{volumes "body*"}
	}
}

{placer
	{place "gunner" {visor "main"} {useVision 0}}
}

{Volume "body1"
	;{thickness 30}	; 2026-12-03 ("get all the entities done"): leftover own 30 hidden by the area body 10 that the sheet reads; kept by 85.1 "use actual"; no source for 30; was own 30
	{tags "body"}
	{component "body"}
}
{Volume "body2"
	;{thickness 30}	; 2026-12-03 ("get all the entities done"): leftover own 30 hidden by the area body 10 that the sheet reads; kept by 85.1 "use actual"; no source for 30; was own 30
	{tags "body"}
	{component "body"}
}
{Volume "turret"
	;{thickness 10}	; 2026-12-03 ("get all the entities done"): leftover own 10 hidden by the area turret 7 that the sheet reads; kept by 85.1 "use actual"; was own 10
}
{volume "shield_front"
	;{thickness 25}	; 2026-12-03 ("get all the entities done"): leftover own 25 hidden by the area shield 10 [G] 88mm_flak36.def that the sheet reads; the [G] figure stands; was own 25
}
{Volume "gun"
	;{thickness 10}	; 2026-12-03 ("get all the entities done"): leftover own 10 hidden by the area gun 30 [G] 88mm_flak36.def that the sheet reads; the [G] figure stands; was own 10
}

{component "shield_front"
	{RepairTime 20}
}
{extender "shield"
	{on}
}

("wheel" args "wheelright1")
("wheel" args "wheelright2")
("wheel" args "wheelleft1")
("wheel" args "wheelleft2")
("ger_5x8_sight_no_visor1")

("crew_wheeled_gun")
{boarder
	{anm "gunner"
		{forward	{end "pose_flak41_gunlayer" 10}}
	}
	{anm "commander"
		{forward	{end "pose_pdr25_gunlayer" 10}}
	}
	{anm "driver1"
		{forward {end "cannon_pak40_pusher_left" 10}}
	}
	{anm "driver2"
		{forward {end "cannon_pak40_pusher_right" 10}}
	}
	{anm "seat1"
		{forward {end "pose_seat_cannon_left" 10}}
	}
	{anm "seat2"
		{forward {end "pose_seat_cannon_right" 10}}
	}
}

{extender "inventory"
	{box
		{item "bullet88 ger apcbc" 5}
		{item "bullet88 ger fg" 6}
		{item "bullet88 ger apcr" 4}
		{item "bullet88 ger heat" 5}
	}
}
{Weaponry
	{place "gun"
		{weapon "88mm_flak36" filling "bullet88 ger apcbc" 1}
		("abm_field_gun")
	}
	{place "gun1_2"
		{type "gun_change_arty"}
		{weapon "88mm_flak36_2"}
		{basic}
		{rotate}
		{charger "gunner"}
		{StationaryFiring}
		("abm_howitzer")
	}
}

{extender "cannon"
	{animation
		{aim "Cannon_flak41_gunlayer" ""}
		{fire	"Cannon_flak41_gunlayer_fire-alert" "cannon_pdr25_gunlayer_fire-alert"}
		{move "cannon_pak40_pusher_left" "cannon_pak40_pusher_right"}
		;			{reload  "" "cannon_flak41_charger"}
		{switch "close"}
	}
	{move {obstacle "close"}}
	{attack {obstacle "open"}}
}
{Chassis "track"
	("car_trace" fx("tracewheel02") step(0.1) wheell("wlf") wheelr("wrf") bonel("FXtraceL1") boner("FXtraceR1"))
	("car_trace" fx("tracewheel02") step(0.1) wheell("wlf") wheelr("wrf") bonel("FXtraceL2") boner("FXtraceR2"))
	("car_trace" fx("tracewheel02") step(0.1) wheell("wlf") wheelr("wrf") bonel("FXtraceL3") boner("FXtraceR3"))
	("loco_nomove")
}
{sensor
	{visor "main"
		{vision "cannon_main"}
	}
}
{bone "turret"
	{speed 0.002}
}
{bone "gun_rot"
	{speed 0.0005}
}
{mass 7650}	; 2026-12-16 owner: "Do towed guns, approximate unknown weights after looking harder": 8.8 cm Flak 36: travelling weight 7650 kg [H1] (https://www.quartermastersection.com/german/artillery/543/8.8cmFlak3637); was {mass 7800}

(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/vehicle.inc" scale(1.2))
{props "medium" "-turret" "vision_vehicle_medium" "muzzle_medium" "vehicle_camo_2var3"}

{extender "enumerator"
	{digit_folder "ger"}
}

("vol_body_plate_component_first" name(body1) mm(60))
; 2026-11-29 (owner: "split them", "Assume goh is right"): body2 = lower hull, own plates from Gates of Hell hetzer.ext (real mm 1:1);
;   was ("vol_body_plate_component_first" name(body2) mm(60)), every slot 60 and hidden by the area 60 15 15 6
{volume "body2" {component "body"} {tags "body"}
	{thickness 16.1	; sides: cast: nominal 20 mm x 0.8063 (Gates of Hell cast-steel factor, owner: "Build the cast factor in but comment it") = 16.1, GoH body2 :40,:47
		{front	60}	; lower front 44 deg + upper 59 deg, rolled, GoH body1 :35-36
		{top	6}	; hidden join under body, kept at today's 6
		{rear	20}	; hull rear, rolled, GoH engine1 base :71
		{bottom	8.1}	; belly: cast: nominal 10 mm x 0.8063 (Gates of Hell cast-steel factor, owner: "Build the cast factor in but comment it") = 8.1, GoH body2 :44,:47
	}
}

; 2026-11-29 (owner: "split them", "Assume goh is right"): body area values all 0 so the own slot values of body, body2, body3 count
;   (eGameEntityArmor.cpp:135 "if (area != 0.0f)"); was armor(60 15 15 6)
("armor_spa_light"  armor(0 0 0 0))
; 2026-11-29 (owner: "split them", "Assume goh is right"): body = superstructure, own plates from Gates of Hell hetzer.ext; was none (area counted)
;   body.vol re-tagged (form b, vol.volSides): triangles 4,5 (engine deck slope 67 deg) top -> free rear slot
{volume "body"
	{thickness 16.1	; sides 39-41 deg: cast: nominal 20 mm x 0.8063 (Gates of Hell cast-steel factor, owner: "Build the cast factor in but comment it") = 16.1, GoH body4 :57,:64 (engine part rolled 20 shares the slot)
		{front	60}	; upper glacis 60 deg, rolled, GoH body3 :51
		{top	6.5}	; flat roof: cast: nominal 8 mm x 0.8063 (Gates of Hell cast-steel factor, owner: "Build the cast factor in but comment it") = 6.5, GoH body4 :59,:64
		{rear	8}	; engine deck slope (rear slot after the re-tag), rolled, GoH engine2 top :81
		{bottom	6}	; hidden join over body2, kept at today's 6
	}
}
; 2026-11-29 (owner: "split them", "Assume goh is right"): body3 = gun mount behind the mantlet; was none (area counted)
{volume "body3"
	{thickness 48.4	; cast: nominal 60 mm x 0.8063 (Gates of Hell cast-steel factor, owner: "Build the cast factor in but comment it") = 48.4, GoH body5 "Structure behind mantlet (Cast Armor)" :66-68
		{rear	15}	; hidden join with body (faces down and back), kept at today's 15
	}
}
; 2026-11-29 (owner: "split them", "Assume goh is right"): mantlet cast: nominal 60 mm x 0.8063 (Gates of Hell cast-steel factor, owner: "Build the cast factor in but comment it") = 48.4, GoH mantlet1-4 :86-109; was t(60)
("armor_mantlet" t(48.4))
; 2026-11-29 (owner: "split them", "Assume goh is right"): skirts (spaced plates, own shield* volumes) 5 mm, GoH hetzer.ext:11-16 "Schurzen"; was 10
("shield" args 5)
("ger_5x8_sight")

{extender "shield"
	{on}
}

{component "shieldl1" {tags "shield"}}
{component "shieldl2" {tags "shield"}}
{component "shieldl3" {tags "shield"}}
{component "shieldr1" {tags "shield"}}
{component "shieldr2" {tags "shield"}}
{component "shieldr3" {tags "shield"}}

{Volume "mantlet"
	{tags "gun"}
	{component "gun"}
	{thickness 48.4}	; 2026-11-29 (owner: "split them", "Assume goh is right"): cast: nominal 60 mm x 0.8063 (Gates of Hell cast-steel factor, owner: "Build the cast factor in but comment it") = 48.4, as the area; was 60
}

("crew_3_human")

{boarder
	{anm "left"
		{forward	{begin	"board_hetzer"} {end "seat_armor"}}
		{reverse 	{end	"emit_tank_1"}}
	}
	{anm "right"
		{forward	{begin	"board_hetzer"} {end "seat_gunner_stand"}}
		{reverse 	{end	"emit_tank_2_hold"}}
	}
}

("crew_human" place(gunner3) door1(emit1) door2(emit2) visor(top))
{sensor
	{visor "top"
		{vision "vehicle_top_turret"}
		{bone "foresight3"}
	}
}

{extender "inventory"
	{weapon "mgun"
		{mask "weapon mgun"}
	}
	{box
		{item "bullet75 ger apcbc" 29}
		{item "bullet75 ger fg" 20}
		{item "bullet75 ger apcr" 4}
		{item "bullet75 ger heatc" 5}
		{item "mg42" filled {user "mgun"}}
		{item "ammo mg_mauser belt" 1200}
	}
}

{Weaponry
	("restore_ik_time")
	{place "gun"
		{RestoreIKAfterAim}
		{weapon "75mm_pak39" filling "ammo bullet75 ger apcbc" 1}
		("abm_medium")
	}
	{place "mgun"
		{type "mgun_aa"}
		{gunner "gunner3"}
		{charger "gunner3"}
		{LinkBone "mgun"}
		{LinkAnimation "off"}
		("abm_mgun")
		{basic}
	}
}

{mass 15750}
{Chassis
	("tank_trace" fx("tracks_mid") step(0.52) len(1.80))
	{Locomotion ("locomotion")
		{MaxSpeed   26}
		{maxSpeedAtMaxTurn 4}
		{StartTime  30}
		{TurnStart  1.2}
		{TurnTime   24}
		{TurnRadius 10}
		{TurnStop   0.6}
		{BrakeTime  2}
		{StopTime   3}
		{Gears 0.07 0.14 0.21 1}
		{RearGears  0.15}
	}
	{FuelBag
		{volume 320}
		{rate	29}
		{remain 320}
		{fuel "fuel"}
	}
	{speed
		{Normal  26}
		{Slow  26}
	}
}

{Extension "hetzer.mdl"}

{bone "gun_rot1"
	{limits -7 7}
	{speed 0.002}
}
{bone "gun_rot"
	{speed 0.002}
	{limits -8 11}
}
{bone "mgun_turret"
	{speed 0.002}
}

(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/vehicle.inc"  scale(1.2))
{collider "tank.heavy"}
{props "heavy" "turret_rotator" "vision_vehicle_maximum" "muzzle_large_sides" "vehicle_camo_2var2"}

{extender "enumerator"
	{digit_folder "ger"}
}

; --- Godny hitbox armor (ported from GodnyMod: pz6bh.def) ---
{volume "body1"	;нижн€€ часть корпуса
	{tags "body"}
	{component "body"}
	{thickness 80
		{front	150}	;влд
		;	{rear	80}
		{top	0.1}	;внутренн€€ стенка
		; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): body1 bottom = belly, 25 [G] tiger2h.ext:48 (engine1 :66 also 25); was 40 (hidden, read 40)
		{bottom	25}
		; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): body1 right = lower glacis, 100 [G] tiger2h.ext:45 (body1 front "Lower Nose"); was 120 (hidden by the macro, read 80)
		{right	100}	;нлд
	}
}
{volume "body2"	;верхн€€ часть корпуса
	{tags "body"}
	{component "body"}
	{thickness 80
		{front	150}	;влд
		{rear	10}	;внутренн€€ стенка мто
		{top	40}
		{bottom	40}
	}
}
{volume "body3"	;моторное верх
	{tags "body"}
	{component "body"}
	{thickness 80
		{front	0.1}	;внутренн€€ и нижн€€ стенки
		;	{rear	80}
		{top	30}	;крышка моторного
		{bottom	40}
	}
}
{volume "turret"
	{tags "turret"}
	{component "turret"}
	{able {holed}}
	{thickness 80
		{front	180}
		{rear	80}
		{top	40}
		{bottom	25}
		{right	40}	;верхний передний скос
	}
}
("vol_turret_hole_only" name(hole_man))
{volume "mantlet"
	{thickness 180
		;	{front	180}
		{rear	15}	;орудие дает небольшую броню
	}
}
{volume "engine"
	{thickness 10}
}
; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): turret_drive, the internal 10 x 10 x 10 box of tank_unarmed.ext:252, falls in the turret area ("turret*")
;   and has no own thickness, so with the turret macro side at 0 it would read 0 on left and right;
;   it keeps the values it read before the split here (185 / 40 / 80 / 80 / 80 / 40); was the macro, no own block
{volume "turret_drive"
	{thickness 80
		{front	185}
		{top	40}
		{bottom	40}
	}
}
; --- end Godny hitbox armor ---
; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): turret side and body1 side and top args 0 so the own {thickness} slots above are used (eGameEntityArmor.cpp:135); turret right = turret front roof 40 [G] tiger2h.ext:82, turret side 80 [G] :80, body1 lower side 80 [G] :44; was turret(185 80 80 40) body_mm(150 80 80 40)
("armor_heavy_advanced" turret(185 0 80 40) body_mm(150 0 80 0) body2(150 80 80 40) body3(100 80 80 40))
; 2026-11-29 (owner: "The mantlet should assume the full thickness over both sections"; "Build the cast factor in but comment it"): mantlet takes the full thickness over both sections (owner 2026-11-29, so HEAT does not over perform): Gates of Hell base 110, full 200 [G] tiger2h.ext:96-102; entered 161.3 (cast: nominal 200 mm x 0.8063 (Gates of Hell cast-steel factor, tiger2h.ext:101) = 161.3); was 150
("armor_mantlet" t(161.3))
("armor_engine"  t(40 80 80 40))
("ger_2-5x_sight")
("ger_5x_sight")



; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"; "Spaced plates are their own thing"): skirts and fenders, own shield* volumes, 5 [G] tiger2h.ext:7,20-29; was 8
("shield" args 5)
{extender "shield"
	{on}
}

{component "shieldl1" {tags "shield"}}
{component "shieldl2" {tags "shield"}}
{component "shieldl3" {tags "shield"}}
{component "shieldl4" {tags "shield"}}
{component "shieldl5" {tags "shield"}}
{component "shieldl6" {tags "shield"}}
{component "shieldl7" {tags "shield"}}
{component "shieldr1" {tags "shield"}}
{component "shieldr2" {tags "shield"}}
{component "shieldr3" {tags "shield"}}
{component "shieldr4" {tags "shield"}}
{component "shieldr5" {tags "shield"}}
{component "shieldr6" {tags "shield"}}
{component "shieldr7" {tags "shield"}}

{boarder
	{anm "left"
		{forward	{begin	"board_sherman_left"} {end "seat_gunner_stand"}}
		{reverse 	{end	"emit_tank_2_hold"}}
	}
	{anm "right"
		{forward	{begin	"board_sherman_right"} {end "seat_gunner_stand"}}
		{reverse 	{end	"emit_tank_2_hold"}}
	}
	{anm "armor"
		{forward	{begin	"board_HighArmor"} 	{end "seat_armor"}}
		{reverse 	{end	"emit_tank_2"}}
	}
	{anm "armor1"
		{forward	{begin	"board_HighArmor"} {end "seat_armor"}}
		{reverse 	{end	"emit_body"}}
	}
}

("crew_4_human")
("crew_human_visible" 	place(gunner2)	door1(emit1) door2(emit2) visor(main))

("gunner_visible")

("seat_human" place(seat1) bone(seat01) door(emit3)  animation(armor1))
("seat_human" place(seat2) bone(seat02) door(emit4)  animation(armor))
("seat_human" place(seat3) bone(seat03) door(emit5)  animation(armor))
("seat_human" place(seat4) bone(seat04) door(emit6)  animation(armor1))

{extender "inventory"
	{box
		{item "bullet88 gerl apcbc" 40}
		{item "bullet88 gerl fg" 40}
		{item "bullet88 gerl heat" 5}
		{item "mg42" filled {user "mgun"}}
		{item "ammo mg_mauser belt" 5850}
	}
}
{Weaponry
	("restore_ik_time")
	{place "gun"
		{RestoreIKAfterAim}
		{weapon "88mm_kwk43" filling "ammo bullet88 gerl apcbc" 1}
		("abm_medium")
	}
	{place "mgun"
		{type "mgun_aa"}
		{gunner "gunner2"}
		{charger "gunner2"}
		{LinkBone "mgun_rot"}
		{LinkAnimation "off"}
		("abm_mgun")
	}
	{place "mgun1"
		{type "mgun_hull"}
		{weapon "mg34_optic" filled}
		{foresight "foresight4"}
		{gunner "driver"}
		{charger "driver"}
		("abm_mgun")
	}
	{place "mgun2"
		{type "mgun_coaxial"}
		{weapon "mg34_optic" filled}
		{foresight "foresight5"}
		("abm_mgun")
		{basic}
	}
}

{mass 69800}
{Chassis
	("tank_trace" fx("tracks_big") step(0.47) len(0.8))
	{Locomotion ("locomotion")
		{MaxSpeed	24}
		{maxSpeedAtMaxTurn 2.5}
		{StartTime	75}
		{TurnTime	35}
		{TurnStart  2}
		{BrakeTime  3.0}
		{StopTime   4.0}
		{TurnRadius 11}
		{TurnStop   1}
		{Gears      0.1 0.18 0.28 1.0}
		{RearGears  0.1 0.2}
	}
	{FuelBag
		{volume 860 }
		{rate	72 } ;liter per km
		{remain 860 }
		{fuel "fuel"}
	}
	{speed
		{Normal  24}
		{Slow  24}
	}
}

{Extension "pz6bh.mdl"}

{bone "turret"
	{speed 0.002}
}
{bone "gun_rot"
	{speed 0.0005}
}


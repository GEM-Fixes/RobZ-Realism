(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/vehicle.inc" scale(1.2))
{props "medium" "-turret" "opened" "vision_vehicle_high" "muzzle_large_sides"}

{extender "enumerator"
	{digit_folder "ger"}
}

; --- Godny hitbox armor (ported from GodnyMod: nashorn.def) ---
("vol_sticky_grenade_target" name(sticky))
{volume "body1"	;передн€€ (носова€) часть корпуса
	{component "body"}
	{tags "body"}
	{thickness 20
		{front	30}	;нлд
		{rear	10.1}	;внутренн€€ стенка
		;	{top	20}
		{bottom	10}
		{right	15}	;гласис
	}
}
{volume "body2"	;задн€€ нижн€€ часть корпуса
	{component "body"}
	{tags "body"}
	{thickness 20
		{front	10.1}	;внутренн€€ стенка
		;	{rear	20}
		{top	10.1}	;внутренн€€ стенка
		{bottom	10}
	}
}
{volume "body3"	;рубка
	{component "body"}
	{tags "body"}
	{able {holed}}
	{thickness 10
		{right	10.1}	;внутренн€€ стенка
	}
}
{volume "body4"	;передн€€ нижн€€ часть рубки - изгиб
	{component "body"}
	{tags "body"}
	{thickness 10
		{front	0.1}	;внутренн€€ стенка
		{rear	0.1}	;внутренн€€ стенка
	}
}
{volume "body5"	;мехвод
	{component "body"}
	{tags "body"}
	{thickness 20
		{front	30}
		;	{rear	20}
		;	{top	20}
		{bottom	0.1}	;внутренн€€ стенка
	}
}
{Volume "turret"
	{component "turret"}
	{tags "turret"}
	{thickness 20
		{rear	5}	;внутренн€€ стенка
	}
}
{volume "mantlet"
	{thickness 30
		;	{front	30}
		{rear	10}	;орудие дает небольшую броню
	}
}
("vol_body_hole_only" name(hole_bod))
("vol_body_hole_only" name(hole_man))
{volume "engine"
	{thickness 10}
}
{volume "inventory"
	{thickness 2}
}
; --- end Godny hitbox armor ---
{component "sticky_body"}
("armor_spa_heavy" armor(30 20 20 15))
("shield" args 15)
("ger_5x8_sight")

{boarder
	{anm "driver"
		{forward	{begin	"board_hummel_driver"} {end "seat_gunner_stand"} {base "open_driver"}}
		{reverse 	{end	"board_hummel_driver" -1} {base "open_driver" }}
	}
	{anm "charger"
		{forward	{begin	"board_hummel"} {end "pose_pak40_gunlayer"} {base "open_back_door"}}
		{reverse 	{end	"emit_body" 1} {base "open_back_door" -1}}
	}
	{anm "gunner"
		{forward	{begin	"board_hummel"} {end "pose_pak40_charger"} {base "open_back_door"}}
		{reverse 	{end	"emit_body" 1} {base "open_back_door" -1}}
	}
	{anm "commander"
		{forward	{begin	"board_hummel"} {end "pose_pak40_gunlayer"} {base "open_back_door"}}
		{reverse 	{end	"emit_body" 1} {base "open_back_door" -1}}
	}
}

(include "/properties/robz/crew.inc")

{placer
	{place "driver" {group "crew"} {visor "driver"}}
}
{placer
	{place "gunner" {visor "main"}}
}
{boarder
	{door "emit0"}
	{door "emit1"}
	{link "emit0" "driver" {anm "driver"} {forward putoff} {reverse puton}}
}

("crew_human_two_doors" place(commander)	door1(emit1))
("crew_human_two_doors" place(gunner)	    door1(emit1))
("crew_human_two_doors" place(charger)	door1(emit1))

{extender "inventory"
	{box
		{item "bullet88 gerl apcbc" 35}
		{item "bullet88 gerl fg" 26}
		{item "bullet88 gerl apcr" 4}
	}
}
{Weaponry
	("restore_ik_time")
	{place "gun"
		{RestoreIKAfterAim}
		{weapon "88mm_pak43" filling "ammo bullet88 gerl apcbc" 1}
		; 2026-11-30 owner: "44.1 block of class" gun abm_medium to abm_low_v4
		("abm_low_v4")
	}
}

{mass 24000}
{Chassis
	("tank_trace" fx("tracks_mid") step(0.56) len(0.167))
	{Locomotion ("locomotion")
		{MaxSpeed	 27}
		{maxSpeedAtMaxTurn 4}
		{StartTime	  45}
		{TurnTime  	  19}
		{TurnStart  1.4}
		{BrakeTime    1}
		{StopTime     2}
		{TurnRadius   8}
		{TurnStop   0.8}
		{Gears  0.1 0.2 0.3 1}
		{RearGears 0.28}
	}
	{FuelBag
		{volume 470 }
		{rate	36 }
		{remain 470 }
		{fuel "fuel"}
	}
	{speed
		{Normal  27}
		{Slow  27}
	}
	{DisableMoveWhileFiring}
}
{Extension "nashorn.mdl"}

{bone "gun_rot"
	{speed 0.001}
}
{bone "turret"
	{speed 0.001}
}


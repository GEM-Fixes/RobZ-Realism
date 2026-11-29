(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/vehicle.inc"  scale(1.2))
{collider "tank.heavy"}
{props "heavy" "-turret" "vision_vehicle_high" "muzzle_large_sides" "vehicle_camo_2var2"}

{extender "enumerator"
	{digit_folder "ger2"}
}

; --- Godny hitbox armor (ported from GodnyMod: jagdpanther.def) ---
{volume "body1"	;нижн€€ часть корпуса
	{tags "body"}
	{component "body"}
	{thickness 40	;нижний борт 40мм
		{front	80}	;влд
		;	{rear	40}
		{top	0.1}	;внутренн€€ стенка
		; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): body1 bottom = belly, 25 [G] jagdpanther.ext:43 (front hull; rear belly 16 at :63 shares this slot); was 30 (hidden, read 25)
		{bottom	25}
		; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): body1 right = lower glacis, 50 [G] jagdpanther.ext:40 (body1 front "Lower Nose"); was 60 (hidden by the macro, read 50)
		{right	50}	;нлд
	}
}
{volume "body2"	;верхн€€ часть корпуса - рубка
	{tags "body"}
	{component "body"}
	{able {holed}}
	{thickness 50
		{front	80}
		{rear	40}
		{top	25}
		{bottom	17}
		{right	10}	;внутренн€€ стенка мто
	}
}
{volume "body3"	;моторное верх
	{tags "body"}
	{component "body"}
	{thickness 50
		{front	10}	;внутренн€€ стенка
		{rear	40}
		; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): body3 top = engine deck roof, 25 [G] jagdpanther.ext:69; was 17 (hidden, read 25)
		{top	25}
		{bottom	17}
	}
}
("vol_body_hole_only" name(hole_man))
{volume "mantlet"
	{thickness 100
		;	{front	100}
		{rear	15}	;орудие дает небольшую броню
	}
}
{volume "engine"
	{thickness 10}
}
; --- end Godny hitbox armor ---
; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): side and top args 0 so the own {thickness} slots above are used (eGameEntityArmor.cpp:135); body1 lower side 40 [G] :39, body2 casemate side 50 [G] :47, body2 roof 25 [G] :56, body3 side 50 [G] :67; was armor(80 50 40 25)
("armor_spa_heavy" armor(80 0 40 0))
; 2026-11-29 (owner: "The mantlet should assume the full thickness over both sections"): mantlet takes the full thickness over both sections (owner 2026-11-29, so HEAT does not over perform): Gates of Hell base 120, full 250 [G] jagdpanther.ext:73-77 (thickness 120, front 250, no CastSteel, rolled); entered 250; was 100
("armor_mantlet" t(250))
; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"; "Spaced plates are their own thing"): Schuerzen, own shield* volumes, 5 [G] jagdpanther.ext:7,14-23; was 10
("shield" args 5)
("ger_5x8_sight")

{extender "shield"
	{on}
}

{component "shieldl1" {tags "shield"}}
{component "shieldl2" {tags "shield"}}
{component "shieldl3" {tags "shield"}}
{component "shieldl4" {tags "shield"}}
{component "shieldl5" {tags "shield"}}
{component "shieldr1" {tags "shield"}}
{component "shieldr2" {tags "shield"}}
{component "shieldr3" {tags "shield"}}
{component "shieldr4" {tags "shield"}}
{component "shieldr5" {tags "shield"}}

("crew_4_human")

{boarder
	{anm "left"
		{forward	{begin	"board_tank_right"} {end "seat_gunner_stand"}}
		{reverse 	{end	"emit_tank_2_hold"}}
	}
	{anm "right"
		{forward	{begin	"board_tank_left"} {end "seat_gunner_stand"}}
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

{sensor
	{visor "main"
		{vision "tank_main-h"}
		{bone "gun"}
	}
}

;	("gunner_visible")

("seat_human" place(seat1) bone(seat01) door(emit5)  animation(armor1))
("seat_human" place(seat2) bone(seat02) door(emit6)  animation(armor))
("seat_human" place(seat3) bone(seat03) door(emit3)  animation(armor))
("seat_human" place(seat4) bone(seat04) door(emit4)  animation(armor1))

{extender "inventory"
	{box
		{item "bullet88 gerl apcbc" 29}
		{item "bullet88 gerl fg" 27}
		{item "bullet88 gerl apcr" 4}
		{item "bullet88 gerl heat" 5}
		{item "ammo mg_mauser belt" 600}
	}
}
{Weaponry
	("restore_ik_time")
	{place "gun"
		{RestoreIKAfterAim}
		{weapon "88mm_pak43" filling "ammo bullet88 gerl apcbc" 1}
		("abm_high")
	}
	{place "mgun"
		{type "mgun_hull"}
		{weapon "mg34_optic" filled}
		{foresight "foresight3"}
		{gunner "driver"}
		{charger "driver"}
		("abm_mgun")
		{basic}
	}
}

{mass 45500}
{Chassis
	("tank_trace" fx("tracks_big") step(0.47) len(1.18))
	{Locomotion ("locomotion")
		{MaxSpeed   34}
		{maxSpeedAtMaxTurn 4}
		{StartTime  50}
		{TurnStart  1.8}
		{TurnTime   20}
		{TurnRadius 10}
		{TurnStop   1}
		{BrakeTime  2}
		{StopTime   3}
		{Gears   0.1 0.2 0.3 1}
		{RearGears  0.12}
	}
	{FuelBag
		{volume 720}
		{rate	75}
		{remain 720}
		{fuel "fuel"}
	}
	{speed
		{Normal  34}
		{Slow  34}
	}
}

{Extension "jagdpanther.mdl"}

{bone "gun_rot1"
	{speed 0.001}
}
{bone "turret"
	{speed 0.001}
}
{bone "mgun"
	{speed2 80}
}

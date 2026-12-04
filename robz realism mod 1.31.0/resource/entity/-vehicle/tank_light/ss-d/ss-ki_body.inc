(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/robz_selbox_vehicle.inc" tex("robz_selbox_l3w2.ebm") sx(0.2302) sy(0.477))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by ss-ki_single ss-ki, hull 4.82 x 1.94 m [I] from the model, box 6.01 x 2.90 m, class l3w2; was (include "/properties/selection/vehicle.inc" scale(1.2))
{props "medium" "tractor" "heavy tow" "ss-d" "mine_exploder" "vision_vehicle_medium" "flamer_tank"}
{targetSelector "tank_bullet"}
{targetClass "tank" "bullet"}
{patherId "tank.light"}
{tag "heavy_tow"}
{extender "enumerator"}

; --- Godny hitbox armor (ported from GodnyMod: ss-d.def) ---
{volume "body"	;нижн€€ часть корпуса
	{tags "body"}
	{component "body"}
	{thickness 8	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] lower hull sides, MACE body1 base 8 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:19); was own 25, read front 25 / other 15 (area body)
		{front	25}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] lower hull front, MACE body1 front 25 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:20); was own 25, read 25 (area body)
		{rear	0.1}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): inner face (hull rear inside engine.vol (body5)), not exposed; was own 25, read 15 (area body)
		{top	0.1}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): inner face (hull top under body1 to body4), not exposed; was own 10, read 15 (area body)
		{bottom	10}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] hull floor, MACE body1 bottom 10 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:22); was own 10, read 15 (area body)
	}
}
{volume "body1"	;верхн€€ передн€€ часть корпуса
	{tags "body"}
	{component "body"}
	{thickness 8	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] upper hull sides, MACE body1 base 8 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:19); was own 25, read front 25 / other 15 (area body)
		{front	25}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] upper front plate, MACE body1 front 25 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:20); was own 25, read 25 (area body)
		{rear	0.1}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): inner face (rear face against body3 / body4), not exposed; was own 25, read 15 (area body)
		{top	10}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] roof, MACE body1 top 10 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:21); was own 10, read 15 (area body)
		{bottom	0.1}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): inner face (floor on the hull top), not exposed; was own 10, read 15 (area body)
	}
}
{volume "body2"	;верхн€€ задн€€ часть корпуса
	{tags "body"}
	{component "body"}
	{thickness 8	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] superstructure sides, MACE body2 base 8 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:27); was own 25, read front 25 / other 15 (area body)
		{front	0.1}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): inner face (front face against body3 / body4), not exposed; was own 25, read 25 (area body)
		{rear	25}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] superstructure rear, MACE body2 rear 25 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:31); was own 25, read 15 (area body)
		{top	10}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] roof, MACE body2 top 10 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:29); was own 10, read 15 (area body)
		{bottom	0.1}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): inner face (floor on the hull top), not exposed; was own 10, read 15 (area body)
	}
}
{volume "body3"	;лева€ консоль
	{tags "body"}
	{component "body"}
	{thickness 8	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] sponson outer side (right), MACE body3 base 8 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:36); was own 25, read front 25 / other 15 (area body)
		{front	25}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] sponson front, MACE body3 front 25 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:37); was own 25, read 25 (area body)
		{rear	25}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] sponson rear, MACE body3 rear 25 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:40); was own 25, read 15 (area body)
		{left	0.1}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): inner face (faces against body4, body1, body2 and the hull top), not exposed; was own 25, read 15 (area body)
		{top	10}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] sponson roof, MACE body3 top 10 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:38); was own 10, read 15 (area body)
		{bottom	10}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] sponson floor over the track, MACE body3 bottom 10 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:39); was own 10, read 15 (area body)
	}
}
{volume "body4"	;права€ консоль
	{tags "body"}
	{component "body"}
	{thickness 8	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] sponson outer side (left), MACE body3 base 8 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:36); was own 25, read front 25 / other 15 (area body)
		{front	25}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] sponson front, MACE body3 front 25 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:37); was own 25, read 25 (area body)
		{rear	25}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] sponson rear, MACE body3 rear 25 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:40); was own 25, read 15 (area body)
		{right	0.1}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): inner face (faces against body3, body1, body2 and the hull top), not exposed; was own 25, read 15 (area body)
		{top	10}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] sponson roof, MACE body3 top 10 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:38); was own 10, read 15 (area body)
		{bottom	10}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] sponson floor over the track, MACE body3 bottom 10 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:39); was own 10, read 15 (area body)
	}
}
{volume "body5"	;задн€€ часть корпуса
	{tags "body"}
	{component "body"}
	{thickness 8	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] engine compartment rear and sides, MACE engine1 to engine3 base 8 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:45); was own 25, read front 25 / other 15 (area body)
		{front	0.1}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): inner face (front face inside the lower hull (body)), not exposed; was own 25, read 25 (area body)
		{top	10}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] engine deck, MACE engine1 to engine3 top 10 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:46); was own 10, read 15 (area body)
		{bottom	10}	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): [M] lower rear plate and belly, MACE engine1 to engine3 bottom 10 (MACE +japan/tank_medium/ss_ki/ss_ki.ext:47); was own 10, read 15 (area body)
	}
}
{Volume "engine"
	;{thickness 10}	; 2026-12-03 (owner: "get all the entities done"): leftover own line of "engine", hidden on every slot by the engine area (reads 20 20 20 20 20 20); commented out, read values unchanged
}
{volume "fork"
	{able clear {bullet} {select} {contact_ground} {touch} {contact}}
	{thickness 800}
}
{volume "fork1"
	{able clear {bullet} {select} {contact_ground} {touch} {contact}}
	{thickness 800}
}
; --- end Godny hitbox armor ---
;("vol_body_part_lower" name(body6))	; 2026-12-03 (owner: "get all the entities done"): dead line, the model (ss-d.mdl) has no volume "body6"; commented out, was active
("armor_spa_light" armor(0 0))	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): area 0, own plates read (eGameEntityArmor.cpp:135); was armor(25 15)
("shield" args 10)

{extender "inventory"
	{box
		{item "tank_balloon" filled}
		{item "ammo type97_mag" 1600}
	}
}

("crew_4_human")

{boarder
	{anm "left"
		{forward	{begin	"board_tank_left"} {end "seat_armor"}}
		{reverse 	{end	"emit_tank_1"}}
	}
	{anm "right"
		{forward	{begin	"board_tank_right"} {end "pose_mgun_pz6"}}
		{reverse 	{end	"emit_tank_2_hold"}}
	}
	{anm "armor"
		{forward	{begin	"board_HighArmor"} 	{end "pose_seat_armor_1"}}
		{reverse 	{end	"emit_tank_2"}}
	}
	{anm "armor1"
		{forward	{begin	"board_HighArmor"} {end "pose_seat_armor_1"}}
		{reverse 	{end	"emit_body"}}
	}
}
("seat_human" place(seat1) bone(seat01) door(emit3)  animation(armor1))
("seat_human" place(seat2) bone(seat02) door(emit4)  animation(armor))
("seat_human" place(seat3) bone(seat03) door(emit5)  animation(armor))
("seat_human" place(seat4) bone(seat04) door(emit6)  animation(armor1))

{Weaponry
	{place "flamer1"
		{type "secondary_flamer"}
		{weapon "flame_thrower_ssd" filled}
		{foresight "foresight9"}
		{gunner "commander"}
		{charger "commander"}
		{basic}
	}
	{place "flamer2"
		{type "secondary_flamer"}
		{weapon "flame_thrower_ssd" filled}
		{foresight "foresight10"}
		{gunner "gunner"}
		{charger "gunner"}
		{basic}
	}
	{place "flamer5"
		{type "secondary_flamer"}
		{weapon "flame_thrower_ssd" filled}
		{foresight "foresight11"}
		{gunner "charger"}
		{charger "charger"}
		{basic}
	}
	{place "mgun"
		{type "mgun_hull"}
		{weapon "type97_mg" filled}
		{foresight "foresight3"}
		{gunner "commander"}
		{charger "commander"}
		("abm_mgun")
		{basic}
	}
	{place "mgun1"
		{type "mgun_right"}
		{weapon "type97_mg" filled}
		{foresight "foresight4"}
		{gunner "gunner"}
		{charger "gunner"}
		("abm_mgun")
	}
}

{mass 23000}
{Chassis
	("tank_trace" fx("tracks_mid") step(0.52) len(0.2))
	{Locomotion ("locomotion")
		{MaxSpeed 37}	; 2026-12-04 speedset (owner: "139.1 full speed"): top speed 37 km/h [H1]; was {maxspeed   18}
		{maxSpeedAtMaxTurn 6}
		{StartTime  15}
		{TurnTime   15}
		{TurnStart  2}
		{TurnRadius 8}
		{TurnStop   1}
		{BrakeTime  1.5}
		{StopTime   2.5}
		{Gears   0.4 1}
		{RearGears  0.3}
	}
	{FuelBag
		{volume 390 }
		{rate	 20 }
		{remain 390 }
		{fuel "fuel"}
	}
	{speed {Normal 37} {Fast 37}}	; 2026-12-04 speedset (owner: "139.1 full speed"): one top speed; was {speed {Normal 18} {Slow 18}}
}
{Extension "ss-d.mdl"}

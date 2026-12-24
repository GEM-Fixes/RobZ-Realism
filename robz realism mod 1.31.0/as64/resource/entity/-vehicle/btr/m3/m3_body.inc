; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/btr/m3/m3_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
(include "/properties/robz/volumes.inc")
(include "/properties/armoredcar.ext")
(include "/properties/selection/robz_selbox_vehicle.inc" tex("robz_selbox_l3w2.ebm") sx(0.2365) sy(0.5317))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by m3_rus_single m3_rus m3_single m3, hull 5.46 x 2.02 m [I] from the model, box 6.70 x 2.98 m, class l3w2; was (include "/properties/selection/vehicle.inc" scale(1.0))
{Extension "m3.mdl"}
{extension "crew.ext"}
; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): prop opened added, open-topped vehicle mark
{props "opened" "vehicle" "armored_car" "tank" "turret" "wheeled_6" "explosion_throw_crew" "vision_vehicle_medium" "switch_mgun"}

{extender "enumerator"}
(include "/properties/resupply_generic.inc")
("halftrack_ammo_rus_inf")
; --- Godny hitbox armor (ported from GodnyMod: m3.def) ---
("vol_sticky_grenade_target" name(sticky))
{volume "body"		;рама
	{tags "body"}
	{component "body"}
	{thickness 6.35}
}
{volume "body1"	;передн€€ часть корпуса - отделение управлени€
	{component "body"}
	{tags "body"}
	{able {holed}}
	{thickness 6.35
			{rear	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): inner face, cab opens into the rear compartment; was own 6.35, read 6.35 own
			{top	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): open cab top (owner rule: open tops 0.1); was own 6.35, read 6.35 own
		{front	12.7}
		;	{rear	6.35}
		;	{top	6.35}
		;	{bottom	6.35}
		{right	0.1}	;внутренн€€ стенка
	}
}
{volume "body2"		;задн€€ часть корпуса - десантное
	{tags "body"}
	{component "body"}
	{able {holed}}
	{thickness 6.35
			{top	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): open rear compartment top (owner rule: open tops 0.1); was own 6.35, read 6.35 own
		{front	0.1}	;внутренн€€ стенка
	;	{rear	6.35}
	;	{top	6.35}
	;	{bottom	6.35}
	}
}
{volume "body3"		;моторное
	{tags "body"}
	{component "body"}
	{thickness 6.35
		{front	12.7}
	;	{rear	6.35}
	;	{top	6.35}
	;	{bottom	6.35}
	}
}
{volume "body4"		;нижн€€ задн€€ часть корпуса (хвостик)
	{tags "body"}
	{component "body"}
	{thickness 6.35
		;	{front	6.35}
		;	{rear	6.35}
		{top	0.1}	;внутренн€€ стенка
	;	{bottom	6.35}
	}
}
{volume "body5"		;пулеметный бортик
	{tags "body"}
	{component "body"}
	{able {holed}}
	{thickness 6.35
			{top	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): open MG pulpit top (owner rule: open tops 0.1); was own 6.35, read 6.35 own
		;	{front	6.35}
		;	{rear	6.35}
		;	{top	6.35}
		{bottom	0.1}	;внутренн€€ стенка
	}
}
("vol_body_hole_only" name(hole_bod))
{volume "engine"
	{thickness 5}	; 2026-12-11 owner: "8 if the face is enclosed by other polygons then engines should just be some realistic number": the engine box is interior (enclosed by the hull volumes, armorview interior true), so it takes a realistic engine figure, light armour 5 (coordinator figure ANSWERS.md A8) [I], not a hull figure. Was: {thickness 10}
}
{volume "roll"
	{thickness 15}
}
{volume "inventory"	;права€ боеукладка
	{thickness 0.2	; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0048 stowage base 0.2 (RULES B16: inventory of non-tanks 0.2-5), outer wall 5 kept [R]. Was: {thickness 0.1
		{left	5}
	}
}
{volume "inventory1"	;лева€ боеукладка
	{thickness 0.2	; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0048 stowage base 0.2 (RULES B16), outer wall 5 kept [R]. Was: {thickness 0.1
		{right	5}
	}
}
; --- end Godny hitbox armor ---
{component "sticky_body"}

;("vol_body_plate_lower" name(body6) mm(15))	; 2026-12-03 (owner: "get all the entities done"): dead line, its model (body, body1-5) has no volume body6; kept as a comment, was live
;("vol_body_plate_lower" name(body7) mm(15))	; 2026-12-03 (owner: "get all the entities done"): dead line, its model (body, body1-5) has no volume body7; kept as a comment, was live
;{Volume "fuel"	; 2026-12-03 (owner: "get all the entities done"): dead line, its model has no volume fuel; kept as a comment, was live
	;{thickness 1}
;}

("armor_light_btr" args 1.0)

("wheel" args "wheelright1")
("wheel" args "wheelleft1")
("tracks")

{extender "inventory"
	{weapon "mgun"
		{mask "weapon mgun"}
	}
	{Box
		{item "rpg40" "grenade" 10}
		{item "f1" "grenade" 25}
		{item "smoke" "grenade" 10}
		{item "bandage" 10}
		{item "dynamite"}
		{item "browning" filling "ammo hmgun ap" 100 {user "mgun"}}
		{item "ammo hmgun" 200}	; 2026-12-04 owner: "use actual sources for where AP was given out" [H2] S4 SAR .50 feeding, 80 %: 800 hmgun ap below, was 1000 hmgun ap
		{item "ammo hmgun ap" 800}
		{item "rus_mg_belt" "ammo" 2100}	; 2026-12-04 owner: "use actual sources for where AP was given out" [H2] D3 Red Army cartridges 1946, 17 %: 400 AP below, was 2500
		{item "ammo rus_mg_belt ap" 400}
	}
}

{Weaponry
	{place "mgun"
		{type "mgun_main"}
		{LinkBone "mgun"}
		{LinkAnimation "off"}
		{charger "gunner"}
		("abm_mgun_heavy_v2")
		{basic}
	}
}

{sensor
	{visor "main"
		{bone "mgun"}
	}
}

{Chassis
	{Locomotion ("locomotion")
		{MaxSpeed 45.33}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 45.33 km/h = 2/3 x real 68 km/h [H]; was {MaxSpeed 72} (set 2026-12-04 from {MaxSpeed 35}	; 2026-12-04 halftrack fix X15 (owner: "Make sure all the half-tracks are setup correctly."): M3 max allowable 45 mph = 72 km/h [H TM 9-2800 (1943), M3 page], same model as m3_usa (72); was {MaxSpeed 68})
		{maxSpeedAtMaxTurn 6}
		{StartTime 38.3}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 15.8 hp/t (141 hp [H], 8.92 t [H]): pull in top gear = 0.85 x P / (m x 0.79 x V real 68 km/h, middle of the top gear) = 0.67 m/s2, less rolling 0.035 x g [E]; StartTime = game top / (pull - rolling); was {StartTime	30}
		{Gears 0.1 0.2 0.377 0.578 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of IHC 4F1R + two-speed transfer M5/M5A1/M14/M17 (m5ht_ihc), 5 forward [E]: real 6.8 13.5 25.5 39.1 67.6 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real); was {Gears  0.1 0.2 0.3 1}
		{RearGears 0.343}	; 2026-12-12 speedset (owner: "Manuals and IL-2"): sourced reverse at the full real speed (forward stays 2/3), m5ht_ihc, 1 gear [H] TM 9-707: 9.6 mph at 42 mph top: real 15.5 km/h at real top 68 km/h = game 15.5 km/h (was 12.1), share = real / MaxSpeed 45.33; was {RearGears 0.268} ; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), m5ht_ihc, 1 gear [E]: real 12.2 km/h (old share x real top 68 km/h) = game 12.1 km/h, share = real / MaxSpeed 45.33; was {RearGears 0.179} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of m5ht_ihc, 1 gear [E]: real 12.1 km/h as share of the top forward speed; was {RearGears 0.25}
			{StopTime 4}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 30 (speedset rolling resistance rule, 2026-12-04); 1.30.10 had no line here, the value was inherited from properties/armoredcar.ext ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.035 x g [E] = 0.34 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it, capped at 30 s [E]: it is also the coasting slow-down, so the low gears pull a little more than real; was 4 from resource/properties/armoredcar.ext:148 (via resource/entity/-vehicle/btr/m3/m3.def:3)
		{MaxSlope 31}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 31 deg [H] (60.1 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		(mod "as64_enhanced" {Power 141} {DriveClass "halftrack"} {DriveMass 8920} {DriveBrakeTime 3.06})	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 141 hp [H] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 141 hp x 2/3 = 94, the speed scale); DriveClass halftrack; DriveMass 8920 kg = 8.92 t (loco.report; the entity {mass} 8010 stays for the physics); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 3.06 s = MaxSpeed 45.33 km/h / 3.6 / (0.42 x g), fallback rule 0.42 g halftrack (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 2 from the ("locomotion") macro of properties/armoredcar.ext (Classic keeps it)
	}
	{FuelBag
		{volume 230 }
		{rate	11 }
		{remain 230 }
		{fuel "fuel"}
	}
	{speed {Normal 45.33} {Fast 45.33}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 68 km/h); was {speed {Normal 68} {Fast 68}} (set 2026-12-04 from {speed {Normal 35} {Slow 35}})
	; left track must be first
	("tank_trace" fx("tracks_sm") step(0.3) len(0.4) boneleft("wheell4") boneright("wheelr4"))
	("car_trace" fx("tracewheel01") step(0.09) wheell("wlf") wheelr("wrf") bonel("FXtraceL1") boner("FXtraceR1"))
}
{mass 8010}	; 2026-12-04 halftrack fix X13 (owner: "Make sure all the half-tracks are setup correctly."): M3 gross 17,650 lb = 8006 kg [H TM 9-2800 (1943)]; was {mass 7000}
{bone "mgun_rot"
	{speed 0.005}
}

; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst): open compartment holes, interior tags, seat bones
{volume "body1" {tags "op_bay" "open_top"}}
{volume "body2" {tags "op_bay" "open_top"}}
{volume "body5" {tags "op_bay" "open_top"}}
{volume "inventory" {tags "op_in"}}
{volume "inventory1" {tags "op_in"}}
{volume "sticky" {tags "op_in"}}

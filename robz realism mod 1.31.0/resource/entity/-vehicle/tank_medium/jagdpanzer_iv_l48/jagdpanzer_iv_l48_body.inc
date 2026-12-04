(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l3w3.ebm") sx(0.3095) sy(0.569) ox(2))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by jagdpanzer_iv_l48_ss jagdpanzer_iv_l48, hull 5.90 x 2.87 m [I] from the model, box 7.17 x 3.90 m, class l3w3, centre 0.10 m fore; was (include "/properties/selection/vehicle.inc" scale(1.2))
{props "medium" "-turret" "vision_vehicle_high" "muzzle_medium_sides"}

{extender "enumerator"}

; 2026-11-29 (owner: "40.1 approved", armour split; "Assume goh is right"): each body volume gets the real plates.
;   Version: early Jagdpanzer IV (60 mm front, Gates of Hell jagdpanzer4_l48_early.ext; 80 mm from about May 1944). The unit is sold
;   from the 1944 sets (ger and ger_ss vehicles_44 / vehicles_45) beside jagdpanzer_iv, which carries the late 80 mm
;   figures (T-15); this model is the early series, so it keeps the early 60. The macro top / bottom value is 0 below,
;   so the own top and bottom here are read (eGameEntityArmor.cpp:135-137); front, sides, rear come from the macro.
;   Inner walls (faces inside the hull, against another volume) are 0.1 as on the split jagdpanzer_iv.
;   body1 casemate: front 60, sides 40, rear 30, roof 20, floor over the tracks 20 (jagdpanzer4_l48_early.ext:31-55); was own 40, read 60 / 40 / 20 / 22 / 22
{Volume "body1" {tags "body"} {component "body"} {thickness 40 {front 60} {rear 30} {top 20} {bottom 20}}}
;   body2 thin strip under the casemate: front 60 (casemate front plate strip), sides 30, top and bottom inner 0.1; was own 40, read 60 / 30 / 22 / 22
{Volume "body2" {tags "body"} {component "body"} {thickness 30 {front 60} {top 0.1} {bottom 0.1}}}
;   body3 upper hull: upper nose plate 60, sides 30, hull roof ahead of the casemate 20, bottom inner 0.1; was own 40, read 60 / 30 / 22 / 22
{Volume "body3" {tags "body"} {component "body"} {thickness 30 {front 60} {top 20} {bottom 0.1}}}
;   body4 lower hull: lower nose plate 50 (jagdpanzer4_l48_early.ext:35 rear slot "front lower plate"), sides 30, belly 20, top and rear inner 0.1;
;   was own 40, read 60 / 30 / 20 / 22 / 22
{Volume "body4" {tags "body"} {component "body"} {thickness 30 {front 50} {rear 0.1} {top 0.1} {bottom 20}}}
;   body5 gun housing (all its faces carry the front slot): 75 (jagdpanzer4_l48_early.ext body4 "gun tower"); was own 40, read 60
{Volume "body5" {tags "body"} {component "body"} {thickness 75}}
{Volume "engine1"
	{tags "engine"}
	{component "engine"}
	; 2026-11-29 (owner: "40.1 approved", armour split; "Assume goh is right"): engine bay upper part: engine deck 20 (jagdpanzer4_l48_early.ext engine2 top),
	;   floor over the tracks 20 (engine1 bottom); front, sides, rear from the macro below; was own 40, read 22 top and bottom
	{thickness 30 {top 20} {bottom 20}}
}
{Volume "engine2"
	{tags "engine"}
	{component "engine"}
	; 2026-11-29 (owner: "40.1 approved", armour split; "Assume goh is right"): engine bay lower part: belly 20 (jagdpanzer4_l48_early.ext engine1 bottom),
	;   top inner 0.1 (under engine1 and body2); was own 40, read 22 top and bottom
	{thickness 30 {top 0.1} {bottom 20}}
}

; 2026-11-29 (owner: "40.1 approved", armour split; "Assume goh is right"): macro values front / sides / rear per body area from jagdpanzer4_l48_early.ext:31-62;
;   top 0 everywhere so the own top and bottom above are read; body4 rear 0 (inner wall, own 0.1); body5 only front (own 75).
;   was body_mm(60 40 20 22) body2(60 30 20 22) body3(60 30 20 22) body4(60 30 20 22) body5(60 30 20 22)
("armor_jagdpanzer" body_mm(60 40 30 0) body2(60 30 30 0) body3(60 30 30 0) body4(50 30 0 0) body5(75 0 0 0))
; 2026-11-29 (owner: "40.1 approved", armour split; "Assume goh is right"): gun mantlet,
;   cast: nominal 75 mm x 0.9066 (Gates of Hell cast-steel formula at a 75 mm shell: (0.8063 - 0.0197) + 0.0016 x 75, capped at 1; owner 2026-11-29 "As recommended") = 68.0,
;   jagdpanzer4_l48_early.ext mantlet 75 CastSteel; the gun housing (body5) and the casemate front sit behind it and are not added in; was 80
("armor_mantlet" t(68.0))
; 2026-11-29 (owner: "40.1 approved", armour split; "Assume goh is right"): engine bay front wall 10 (inner), sides 30, rear plates 22, top 0 so the own deck / belly
;   values of engine1 / engine2 are read (jagdpanzer4_l48_early.ext engine1 / engine2); was t(30 40 40 22)
("armor_engine"  t(10 30 22 0))
("ger_5x8_sight")

{Volume "mantlet"
	{tags "gun"}
	{component "gun"}
	; 2026-12-03 (owner: "get all the entities done"): old own mantlet thickness (thickness 80) never read: the class area mantlet gives every slot (68); turned into a comment, was a live line
	;{thickness 80}
}
; 2026-11-29 (owner: "40.1 approved", armour split; "Assume goh is right"): the mantlet has a plate behind it (gun housing body5 75 and the casemate
;   front 60), so it is part of the gun as on the other split tanks (T-27): the tag "mantlet_gun" takes it out of the spall and
;   turret hit rows (tank.inc), "-turret" drops the turret tag armor_mantlet sets; was: tags "mantlet turret gun"
{volume "mantlet" {tags "-turret mantlet_gun"}}

("crew_4_human")

; 2026-11-29 (owner: "40.1 approved", armour split; "Assume goh is right"): side skirts 5 (jagdpanzer4_l48_early.ext:11-17, "schurzen 5mm"); was 10
("shield" args 5)

{extender "shield"
	{on}
}
{component "shieldl1" {tags "shield"}}
{component "shieldl2" {tags "shield"}}
{component "shieldl3" {tags "shield"}}
{component "shieldl4" {tags "shield"}}
{component "shieldr1" {tags "shield"}}
{component "shieldr2" {tags "shield"}}
{component "shieldr3" {tags "shield"}}
{component "shieldr4" {tags "shield"}}

("gunner_visible")
{boarder
	{anm "left"
		{forward	{begin	"board_Kv"}}
		{reverse 	{end	"emit_tank_1_hold"}}
	}
	{anm "right"
		{forward	{begin	"board_tank_right"} {end "pose_mgun_pz6"}}
		{reverse 	{end	"emit_tank_2_hold"}}
	}

}

{extender "inventory"
	{weapon "mgun" {mask clear}}
	{box
		{item "ammo bullet75 ger apcbc" 35}
		{item "ammo bullet75 ger fg" 34}
		{item "ammo bullet75 ger apcr" 4}
		{item "ammo bullet75 ger heatc" 5}
		{item "mg42" filled {user "mgun"}}
		{item "ammo mg_mauser belt" 500}	; 2026-12-04 owner: "use actual sources for where AP was given out" [H2] D5 9. Pz.Div. 1941-42, 40 %: 400 AP below, was 900
		{item "ammo mg_mauser belt ap" 400}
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
		{type "mgun_hull"}
		{foresight "foresight3"}
		{gunner "driver"}
		{charger "driver"}
		("abm_mgun")
		{basic}
	}
}
{mass 24500}
{Chassis
	("tank_trace" fx("tracks_mid") step(0.52) len(0.7))
	{Locomotion ("locomotion")
		{MaxSpeed 40}	; 2026-12-04 speedset (owner: "139.1 full speed"): top speed 40 km/h [H]; was {MaxSpeed	 27}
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
	{speed {Normal 40} {Fast 40}}	; 2026-12-04 speedset (owner: "139.1 full speed"): one top speed; was {speed {Normal 27} {Slow 27}}
}


{Extension "jpz4l48.mdl"}
{bone "gun_rot"
	{speed 0.002}
}
{bone "gun_rot2"
	{speed 0.002}
}


; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/tank_medium/jagdpanzer_iv_l48/jagdpanzer_iv_l48_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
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
	; 2026-12-11 owner: "1 move": breech box 0.5 x 0.35 x 0.35 m by the calibre norm of BREECH.md (75 mm Pak 39); read by the gun_breech block of new_components (tank_unarmed.ext), so it stands before the class macro [I]. Was: {Box 10 10 10}
	(define "robz_breech_box" {Box 10 7 7})
("armor_jagdpanzer" body_mm(60 40 30 0) body2(60 30 30 0) body3(60 30 30 0) body4(50 30 0 0) body5(75 0 0 0))
	; 2026-12-11 owner: "No game test" / "1 move": gun_breech moved from the model origin (0.42 m under the gun) to the breech: elevating bone gun_rot, on the bore axis, box front face at the trunnion, measured from the mesh with E:/arsenal-tmp/wave28/FIX/coord/breech.js, recipe BREECH.md [I]. Was: bone additional_components/gun_breech at the model origin
	{volume "gun_breech" {Bone "gun_rot"} {Position -5 0.72 -0.08}}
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
; 2026-12-06 (owner: "move the mantlet to gun group , remove it from the spalling"): tags now one string per tag (1 block in this file); was one string, whose "-" word the engine ignores (eTags.cpp:103-120), so the volume kept its turret tag
{volume "mantlet" {tags "-turret" "mantlet_gun"}}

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

; 2026-12-31 owner: "Some vehicles have incorrect amount of seats in general. Especially tanks. Check them historically":
;   real crew 4: commander, gunner, loader, driver [sourced]; the seat gunner2 (a man in a hatch, no card filled it) taken out. Was: ("gunner_visible"), 5 seats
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

; 2026-12-05 vehloads2, owner: "For weapon loads adjust german mg ammo, fix the defects. Look at GoH and mace for the other ammo loads you did not find a source on. Otherwise make an educated guess." (vehloads2 header): MG on board 1200 (box + loaded in the weapons; MG AP belt 40 %); [H] Jagdpanzer IV: 1200 rounds of 7.92 mm (Quartermaster Section, Wikipedia)
{extender "inventory"
	{weapon "mgun" {mask clear}}
	{box
		{item "ammo bullet75 ger apcbc" 35}
		{item "ammo bullet75 ger fg" 34}
		{item "ammo bullet75 ger apcr" 4}
		{item "ammo bullet75 ger heatc" 5}
		{item "mg42" filled {user "mgun"}}
		{item "ammo mg_mauser belt" 700}	; 2026-12-05 vehloads2: was 500; earlier: 2026-12-04 owner: "use actual sources for where AP was given out" [H2] D5 9. Pz.Div. 1941-42, 40 %: 400 AP below, was 900
		{item "ammo mg_mauser belt ap" 500}	; 2026-12-05 vehloads2: was 400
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
		{MaxSpeed 26.67}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 26.67 km/h = 2/3 x real 40 km/h [H]; was {MaxSpeed 40} (set 2026-12-04 from {MaxSpeed	 27})
		{maxSpeedAtMaxTurn 4}
		{StartTime 22}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 11 hp/t (265 hp [H1], 24 t [H1]): pull in top gear = 0.75 x P / (m x 0.74 x V real 40 km/h, middle of the top gear) = 0.75 m/s2, less rolling 0.042 x g [E]; StartTime = game top / (pull - rolling); was {StartTime	  45}
		{TurnTime  	  19}
		{TurnStart  1.4}
		{BrakeTime    1}
		{StopTime 2}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 18 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from jagdpanzer_iv_l48.def, jagdpanzer_iv_l48_ss.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.042 x g [E] (class figure 0.05 lowered to 75 percent of the power at the real top speed) = 0.41 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime     2}
		{TurnRadius   8}
		{TurnStop   0.8}
		{Gears 0.107 0.2 0.324 0.486 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of ZF SSG 76 6F 1R synchromesh (ssg76), 6 forward [E]: real 4.5 8.4 13.6 20.4 29.4 42 km/h, share of top; 6 gears, engine takes 5: 1st, top and 3 spread between; game per gear = share x MaxSpeed (2/3 x real); was {Gears  0.1 0.2 0.3 1}
		{RearGears 0.207}	; 2026-12-12 speedset (owner: "Manuals and IL-2"): sourced reverse at the full real speed (forward stays 2/3), ssg76, 1 gear [H] IL-2 sheet (game studio) Pz IV G: 6.7 at 48.5 top: real 5.5 km/h at real top 40 km/h = game 5.5 km/h (was 4.4), share = real / MaxSpeed 26.67; was {RearGears 0.165} ; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), ssg76, 1 gear [E]: real 4.4 km/h (old share x real top 40 km/h) = game 4.4 km/h, share = real / MaxSpeed 26.67; was {RearGears 0.11} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of ssg76, 1 gear [E]: real 4.6 km/h as share of the top forward speed; was {RearGears 0.28}
		{MaxSlope 30}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 30 deg [H1] (57.7 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		{Power 265} {DriveMass 24000} {RollingResistance 0.042} {DriveGears 0.113 0.21 0.34 0.51 0.735 1.05} {DriveBrakeTime 2.16}	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 265 hp [H1] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 265 hp x 2/3 = 176.667, the speed scale); DriveMass 24000 kg = 24 t (loco.report; the entity {mass} 24500 stays for the physics); RollingResistance 0.042 x g = the 2026-12-04 physical StopTime 18 s as rolling drag ((MaxSpeed 26.67 / 3.6) / 18 / g); Gears = the whole ssg76 box, 6 gears, real km/h / real top 40 (governed: last gear 42 km/h above the top) (Classic keeps {Gears 0.107 0.2 0.324 0.486 1}); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2.16 s = MaxSpeed 26.67 km/h / 3.6 / (0.35 x g), fallback rule 0.35 g tracked (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 1 (outside this list; Classic keeps it)
	}
	{FuelBag
		{volume 470 }
		{rate	36 }
		{remain 470 }
		{fuel "fuel"}
	}
	{speed {Normal 26.67} {Fast 26.67}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 40 km/h); was {speed {Normal 40} {Fast 40}} (set 2026-12-04 from {speed {Normal 27} {Slow 27}})
}


{Extension "jpz4l48.mdl"}
{bone "gun_rot"
	{speed 0.002}
}
{bone "gun_rot2"
	{speed 0.002}
}


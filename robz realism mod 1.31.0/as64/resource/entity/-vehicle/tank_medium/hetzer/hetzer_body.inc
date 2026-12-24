; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/tank_medium/hetzer/hetzer_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l3w3.ebm") sx(0.2754) sy(0.4619) ox(-1.2))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by hetzer_ss hetzer, hull 4.65 x 2.47 m [I] from the model, box 5.82 x 3.47 m, class l3w3, centre -0.06 m fore; was (include "/properties/selection/vehicle.inc" scale(1.2))
{props "medium" "-turret" "vision_vehicle_medium" "muzzle_medium" "vehicle_camo_2var3"}

{extender "enumerator"
	{digit_folder "ger"}
}

; 2026-12-03 (owner: "get all the entities done"): the model hetzer.mdl has no volume body1, so this line was dead (never read); turned into a comment, was a live line
;("vol_body_plate_component_first" name(body1) mm(60))
; 2026-11-29 (owner: "split them", "Assume goh is right"): body2 = lower hull, own plates from Gates of Hell hetzer.ext (real mm 1:1);
;   was ("vol_body_plate_component_first" name(body2) mm(60)), every slot 60 and hidden by the area 60 15 15 6
{volume "body2" {component "body"} {tags "body"}
	{thickness 16.4	; sides: cast: nominal 20 mm x 0.8186 (Gates of Hell cast-steel formula at a 75 mm shell: (0.8063 - 0.0197) + 0.0016 x 20, capped at 1; owner 2026-11-29 "As recommended"; owner: "Build the cast factor in but comment it") = 16.4,
		;   GoH body2 :40,:47
		{front	60}	; lower front 44 deg + upper 59 deg, rolled, GoH body1 :35-36
		{top	6}	; hidden join under body, kept at today's 6
		{rear	20}	; hull rear, rolled, GoH engine1 base :71
		{bottom	8.0}	; belly: cast: nominal 10 mm x 0.8026 (Gates of Hell cast-steel formula at a 75 mm shell: (0.8063 - 0.0197) + 0.0016 x 10, capped at 1; owner 2026-11-29 "As recommended"; owner: "Build the cast factor in but comment it") = 8.0,
			;   GoH body2 :44,:47
	}
}

; 2026-11-29 (owner: "split them", "Assume goh is right"): body area values all 0 so the own slot values of body, body2, body3 count
;   (eGameEntityArmor.cpp:135 "if (area != 0.0f)"); was armor(60 15 15 6)
; 2026-12-11 owner: "do as you think for these" (coordinator, changes-14-w2.md question 1) / "1 move": breech box 0.5 x 0.35 x 0.35 m by the calibre
;   norm of BREECH.md (75 mm Pak 39), here before the class macro: this inc reads tank.ext again, so a define in
;   hetzer.def / hetzer_ss.def was reset and had no effect [I]. Was: macro {Box 10 10 10} (0.5 m cube)
(define "robz_breech_box" {Box 10 7 7})
("armor_spa_light"  armor(0 0 0 0))
; 2026-11-29 (owner: "yes", per-unit track figure; "5.2 change to gates", "Assume goh is right"): tracks 15, [G] hetzer.ext:24; was 20
;   (class macro armor_spa_light, properties/tank_unarmed.ext). The own slot of trackleft / trackright is hidden while the
;   area is non-zero (eGameEntityArmor.cpp:135-137), so the "track" area is named again here: same-name settings merge
;   and the later {thickness} wins (eGameEntityArmor.cpp:316-329, :433-448); patterns, durability, threshold stay.
{armor {setting "track" {thickness 15}}}
; 2026-11-29 (owner: "split them", "Assume goh is right"): body = superstructure, own plates from Gates of Hell hetzer.ext; was none (area counted)
;   body.vol re-tagged (form b, vol.volSides): triangles 4,5 (engine deck slope 67 deg) top -> free rear slot
{volume "body"
	{thickness 16.4	; sides 39-41 deg: cast: nominal 20 mm x 0.8186 (Gates of Hell cast-steel formula at a 75 mm shell: (0.8063 - 0.0197) + 0.0016 x 20, capped at 1; owner 2026-11-29 "As recommended"; owner: "Build the cast factor in but comment it") = 16.4,
		;   GoH body4 :57,:64 (engine part rolled 20 shares the slot)
		{front	60}	; upper glacis 60 deg, rolled, GoH body3 :51
		{top	6.4}	; flat roof: cast: nominal 8 mm x 0.7994 (Gates of Hell cast-steel formula at a 75 mm shell: (0.8063 - 0.0197) + 0.0016 x 8, capped at 1; owner 2026-11-29 "As recommended"; owner: "Build the cast factor in but comment it") = 6.4,
			;   GoH body4 :59,:64
		{rear	8}	; engine deck slope (rear slot after the re-tag), rolled, GoH engine2 top :81
		{bottom	6}	; hidden join over body2, kept at today's 6
	}
}
; 2026-11-29 (owner: "split them", "Assume goh is right"): body3 = gun mount behind the mantlet; was none (area counted)
{volume "body3"
	{thickness 53.0	; cast: nominal 60 mm x 0.8826 (Gates of Hell cast-steel formula at a 75 mm shell: (0.8063 - 0.0197) + 0.0016 x 60, capped at 1; owner 2026-11-29 "As recommended"; owner: "Build the cast factor in but comment it") = 53.0,
		;   GoH body5 "Structure behind mantlet (Cast Armor)" :66-68
		{rear	15}	; hidden join with body (faces down and back), kept at today's 15
	}
}
; 2026-11-29 (owner: "split them",
;   "Assume goh is right"): mantlet cast: nominal 60 mm x 0.8826 (Gates of Hell cast-steel formula at a 75 mm shell: (0.8063 - 0.0197) + 0.0016 x 60, capped at 1; owner 2026-11-29 "As recommended"; owner: "Build the cast factor in but comment it") = 53.0,
;   GoH mantlet1-4 :86-109; was t(60)
("armor_mantlet" t(53.0))
; 2026-11-29 (owner: "move the mantlet to gun group , remove it from the spalling"): mantlet has a plate behind it
;   (body3 gun mount 53.0, body front 60; model ray check E:/arsenal-tmp/wave6/mantlet/behind/), so it is part of the gun: the volume tag "mantlet_gun"
;   takes it out of the spall rows and the turret hit rows (tank.inc damage_process_bullet_hit); a pierce runs the mantlet = gun
;   branch only (damage_process_pierce); "-turret" drops a turret tag if one is set; was: counted as turret (BALANCE.md 0zq)
; 2026-12-06 (owner: "move the mantlet to gun group , remove it from the spalling"): tags now one string per tag (1 block in this file); was one string, whose "-" word the engine ignores (eTags.cpp:103-120), so the volume kept its turret tag
{volume "mantlet" {tags "-turret" "mantlet_gun"}}
; 2026-12-11 owner: "Do as you think best for all the mantlet changes. Just make sure none of the 0.1 backing turret dummy plates are exposed to blasts or hits by themselves": new 0.1 plate_mantlet (hetzer__plate_mantlet.vol, body bone, gun opening 35 percent of the mantlet face, estimate [I]): the body3 is cut open behind the mantlet down to this plate, so the mantlet alone is the armour over the gun opening; the body3 keeps 53.0 round it; blast off ({able {blast 0}}: the blast wave skips a volume without the blast able, edamageblastwave.cpp:285); first tag mantlet_plate has no armour area, so the own 0.1 is read on every face; window sized so the mantlet covers it with a 10 percent inset or more at every elevation: 24 percent of the plan size; full-sphere ray check (2 deg, gun at 10 poses: rest, gun_rot -8, gun_rot 11, gun_rot -3.25, gun_rot 1.5, gun_rot 6.25, gun_rot -8 / gun_rot1 -7, gun_rot -8 / gun_rot1 7, gun_rot 11 / gun_rot1 -7, gun_rot 11 / gun_rot1 7): 0 of 5199900 rays reach it without passing the mantlet or a real plate first, gap rays 0. Was: no volume
{volume "plate_mantlet" {tags "mantlet_plate" "body"} {component "body"} {thickness 0.1} {able {blast 0}}}
; 2026-12-11 owner: "Just make sure none of the 0.1 backing turret dummy plates are exposed to blasts or hits by themselves": casemate re-check (BUILD.md ADDED (5)) on the mod files as written, traverse min / 0 / max x elevation min / 0 / max, poses rest, gun_rot -8, gun_rot 11, gun_rot -8 / gun_rot1 -7, gun_rot -8 / gun_rot1 7, gun_rot 0 / gun_rot1 -7, gun_rot 0 / gun_rot1 7, gun_rot 11 / gun_rot1 -7, gun_rot 11 / gun_rot1 7: 0 of 3673800 rays reach the plate first (2600 directions, plate interior targets; E:/arsenal-tmp/wave28/MANTL/build-F/scr/livecheck.js). Was: checked at the traverse corners only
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
; 2026-11-29 wave8 boxes last (owner: "keep the shields"; "if they can stop an he shell or affect pen keep them"): new volume detail5, the roof MG shield (front plate
;   and side wings of the remote MG), a box on the MG bone added to the .mdl; Gates of Hell hetzer.ext:21-22 shield4 /
;   shield5 "MG Shield" 10 (rolled, taken as it is; the two GoH plates in one box); name in no area, own slots, on the
;   tank.inc no-shatter list; no bone of this name, so a cut finds no bone and does nothing; was: no volume
{volume "detail5"	{thickness 10}}

{Volume "mantlet"
	{tags "gun"}
	{component "gun"}
	{thickness 53.0}	; 2026-11-29 (owner: "split them",
		;   "Assume goh is right"): cast: nominal 60 mm x 0.8826 (Gates of Hell cast-steel formula at a 75 mm shell: (0.8063 - 0.0197) + 0.0016 x 60, capped at 1; owner 2026-11-29 "As recommended"; owner: "Build the cast factor in but comment it") = 53.0,
		;   as the area; was 60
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

; 2026-12-05 vehloads, owner: "Use historical loads for the vehicles." (vehloads header): on board 41 (box + loaded in the weapons); [H] Jagdpanzer 38 Hetzer: 41 rounds, MG 1200 (Wikipedia); items in hetzer_body.inc
{extender "inventory"
	{weapon "mgun"
		{mask "weapon mgun"}
	}
	{box
		{item "bullet75 ger apcbc" 18}	; 2026-12-05 vehloads, owner: "Use historical loads for the vehicles.": was 29
		{item "bullet75 ger fg" 13}	; 2026-12-05 vehloads, owner: "Use historical loads for the vehicles.": was 20
		{item "bullet75 ger apcr" 4}
		{item "bullet75 ger heatc" 5}
		{item "mg42" filled {user "mgun"}}
		{item "ammo mg_mauser belt" 700}	; 2026-12-04 owner: "use actual sources for where AP was given out" [H2] D5 9. Pz.Div. 1941-42, 40 %: 500 AP below, was 1200
		{item "ammo mg_mauser belt ap" 500}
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
		{MaxSpeed 28}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 28 km/h = 2/3 x real 42 km/h [H1]; was {MaxSpeed 42} (set 2026-12-04 from {MaxSpeed   26})
		{maxSpeedAtMaxTurn 4}
		{StartTime 34.6}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 10 hp/t (160 hp [H1], 16 t [H]): pull in top gear = 0.75 x P / (m x 0.82 x V real 42 km/h, middle of the top gear) = 0.59 m/s2, less rolling 0.037 x g [E]; StartTime = game top / (pull - rolling); was {StartTime  30}
		{TurnStart  1.2}
		{TurnTime   24}
		{TurnRadius 10}
		{TurnStop   0.6}
		{BrakeTime  2}
		{StopTime 3}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 21.4 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from hetzer.def, hetzer_ss.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.037 x g [E] (class figure 0.05 lowered to 75 percent of the power at the real top speed) = 0.36 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime   3}
		{Gears 0.105 0.214 0.381 0.631 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of Praga-Wilson Typ CV 5F 1R preselector (praga_wilson), 5 forward [E]: real 4.4 9 16 26.5 42 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real); was {Gears 0.07 0.14 0.21 1}
		{RearGears 0.143}	; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), praga_wilson, 1 gear [E]: real 4 km/h (old share x real top 42 km/h) = game 4 km/h, share = real / MaxSpeed 28; was {RearGears 0.095} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of praga_wilson, 1 gear [E]: real 4 km/h as share of the top forward speed; was {RearGears  0.15}
		{MaxSlope 25}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 25 deg [H1] (46.6 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		(mod "as64_enhanced" {Power 160} {DriveMass 16000} {RollingResistance 0.037} {DriveBrakeTime 2.27})	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 160 hp [H1] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 160 hp x 2/3 = 106.667, the speed scale); DriveMass 16000 kg = 16 t (loco.report; the entity {mass} 15750 stays for the physics); RollingResistance 0.037 x g = the 2026-12-04 physical StopTime 21.4 s as rolling drag ((MaxSpeed 28 / 3.6) / 21.4 / g); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2.27 s = MaxSpeed 28 km/h / 3.6 / (0.35 x g), fallback rule 0.35 g tracked (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 2 (outside this list; Classic keeps it)
	}
	{FuelBag
		{volume 320}
		{rate	29}
		{remain 320}
		{fuel "fuel"}
	}
	{speed {Normal 28} {Fast 28}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 42 km/h); was {speed {Normal 42} {Fast 42}} (set 2026-12-04 from {speed {Normal 26} {Slow 26}})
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

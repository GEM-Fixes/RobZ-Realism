; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/tank_medium/nashorn/nashorn_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l4w3.ebm") sx(0.3254) sy(0.6349) ox(-1))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by nashorn_ss nashorn, hull 6.67 x 3.06 m [I] from the model, box 8.00 x 4.10 m, class l4w3, centre -0.05 m fore; was (include "/properties/selection/vehicle.inc" scale(1.2))
{props "medium" "-turret" "opened" "vision_vehicle_high" "muzzle_large_sides"}

{extender "enumerator"
	{digit_folder "ger"}
}

; --- Godny hitbox armor (ported from GodnyMod: nashorn.def) ---
("vol_sticky_grenade_target" name(sticky))
{volume "body1"	;передн€€ (носова€) часть корпуса
	{component "body"}
	{tags "body"}
	{thickness 20	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): hull sides 20 (left slot, both sides), [G] Gates of Hell nashorn.ext:37 base 20; was 20 (body area)
		{front	30}	;нлд
		{rear	10.1}	;внутренн€€ стенка
		;	{top	20}
		{top	15}	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): hull roof strip under the cab, [G] Gates of Hell nashorn.ext:39; was 15 (body area)
		{bottom	15}	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): belly, [G] Gates of Hell nashorn.ext:40; was 15 (body area; own 10 was hidden)
		{right	15}	;гласис
	}
}
{volume "body2"	;задн€€ нижн€€ часть корпуса
	{component "body"}
	{tags "body"}
	{thickness 20
		{front	10.1}	;внутренн€€ стенка
		;	{rear	20}
		{rear	10}	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): hull rear plate, [G] Gates of Hell nashorn.ext:68 (engine1 rear 10); was 20 (body area)
		{top	10.1}	;внутренн€€ стенка
		{bottom	15}	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): belly and rear belly slope, [G] Gates of Hell nashorn.ext:46, :70; was 15 (body area; own 10 was hidden)
	}
}
{volume "body3"	;рубка
	{component "body"}
	{tags "body"}
	{able {holed}}
	{thickness 10	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): open fighting compartment walls 10 (sides, front corners), [G] Gates of Hell nashorn.ext:8-16 (superstructure plates "tshield" 10); was 20 (body area)
		{front	10}	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): compartment front plate, [G] Gates of Hell nashorn.ext:8-16 (tshield 10); was 30 (body area)
		{rear	10}	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): compartment rear plate, [G] Gates of Hell nashorn.ext:8-16 (tshield 10); was 20 (body area)
		{top	0.1}	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): the open top of the compartment: no roof plate (real vehicle open-topped) [I]; was 15 (body area)
		{bottom	10}	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): compartment floor over the tracks (the rest is the hidden join over body2), compartment plate figure [I]; was 15 (body area)
		{right	10.1}	;внутренн€€ стенка
	}
}
{volume "body4"	;передн€€ нижн€€ часть рубки - изгиб
	{component "body"}
	{tags "body"}
	{thickness 10
		{front	0.1}	;внутренн€€ стенка
		{bottom	0.1}	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): inner face on the body1 glacis (not exposed); was 15 (body area)
		{rear	0.1}	;внутренн€€ стенка
	}
}
{volume "body5"	;мехвод
	{component "body"}
	{tags "body"}
	{thickness 15	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): driver cab sides, [G] Gates of Hell nashorn.ext:56 (body4 base 15); was 20 (body area)
		{front	30}
		;	{rear	20}
		;	{top	20}
		{top	15}	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): driver cab roof, [G] Gates of Hell nashorn.ext:56 (body4 base 15); was 15 (body area)
		{bottom	0.1}	;внутренн€€ стенка
	}
}
{Volume "turret"
	{component "turret"}
	{tags "turret"}
	{thickness 15	; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): gun shield, [G] Gates of Hell nashorn.ext:17-19 (gun_shield 15); was 20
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
; 2026-12-11 owner: "8 if the face is enclosed by other polygons then engines should just be some realistic number": the engine box has no face in any of the six views (armorview interior true, it lies inside the hull volumes), so a realistic engine figure, not hull figures: 10 = the A8 figure for tanks [I] (no interior engine figure in RULES / BALANCE); the old block (GoH nashorn.ext engine1 / engine2 faces, hull figures 10-20) is kept below as a comment. Was: thickness 20, front 10, rear 10, left 15, right 10
{volume "engine" {thickness 10}}
;{volume "engine"
	;; 2026-11-30 (owner: "yes begin doing it", armour split wave 18b; "Assume goh is right"): engine box (inside the hull, every face covered; the box is turned: slot top / bottom face the hull sides, slot left the belly, slot right the deck), own slots carry the Gates of Hell engine plates nashorn.ext:66-77; was own 10 hidden, read the class engine area 30 on every face
	;{thickness 20	; sides (slots top and bottom): hull side 20 [G] nashorn.ext:67 (engine1 base; the engine housing above, engine2 base 15 :74, shares the face)
		;{front	10}	; bulkhead to the driver compartment 10 [G] :69 (engine1 front)
		;{rear	10}	; bulkhead to the rear hull 10 [G] :68, :76 (engine1 / engine2 rear)
		;{left	15}	; belly face 15 [G] :70 (engine1 bottom)
		;{right	10}	; deck face 10 [G] :75 (engine2 top)
	;}
;}
{volume "inventory"
	{thickness 2}
}
; --- end Godny hitbox armor ---
{component "sticky_body"}
; 2026-11-30 armour split (owner: "yes begin doing it"; "Assume goh is right"): body area all 0 so the own slots of body1-5 count (as the built hetzer)
; 2026-12-11 owner: "1 move": breech box 0.5 x 0.35 x 0.35 m by the calibre norm of BREECH.md (88 mm Pak 43); read by the gun_breech block of new_components (tank_unarmed.ext), so it stands before the class macro [I]. Was: {Box 10 10 10}
(define "robz_breech_box" {Box 10 7 7})
("armor_spa_heavy" armor(0 0 0 0))	; was armor(30 20 20 15)
; 2026-12-11 owner: "No game test" / "1 move": gun_breech moved from the model origin (1.33 m under the gun) to the breech: elevating bone gun_rot, on the bore axis, box over the rear end of the breech mesh, 0.95 to 1.45 m behind the trunnion, measured from the mesh with E:/arsenal-tmp/wave28/FIX/coord/breech.js, recipe BREECH.md (nashorn and nashorn_ss read this file) [I]. Was: bone additional_components/gun_breech at the model origin
{volume "gun_breech" {Bone "gun_rot"} {Position -24.03 -2.71 0.34}}
; 2026-11-30 (owner: "yes begin doing it", armour split wave 18b; "Assume goh is right"): engine area 0 so the engine box shows its own slots (its engine block above); armor_spa_heavy sets the engine area after armor_engine, so it is named again here (same-name settings merge, the later {thickness} wins, eGameEntityArmor.cpp:316-329, as su152.def); was 30 (class engine area of armor_spa_heavy)
{armor {setting "engine" {thickness 0}}}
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

; 2026-12-05 vehloads, owner: "Use historical loads for the vehicles." (vehloads header): on board 40 (box + loaded in the weapons); [H] Nashorn: 40 rounds, 8 each side of the gun + 24 under the rear floor (tankhistoria; panzerworld 40)
{extender "inventory"
	{box
		{item "bullet88 gerl apcbc" 20}	; 2026-12-05 vehloads, owner: "Use historical loads for the vehicles.": was 35
		{item "bullet88 gerl fg" 15}	; 2026-12-05 vehloads, owner: "Use historical loads for the vehicles.": was 26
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
		{MaxSpeed 26.67}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 26.67 km/h = 2/3 x real 40 km/h [H]; was {MaxSpeed 40} (set 2026-12-04 from {MaxSpeed	 27})
		{maxSpeedAtMaxTurn 4}
		{StartTime 19.7}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 12.5 hp/t (300 hp [H], 24 t [H]): pull in top gear = 0.75 x P / (m x 0.74 x V real 40 km/h, middle of the top gear) = 0.85 m/s2, less rolling 0.048 x g [E]; StartTime = game top / (pull - rolling); was {StartTime	  45}
		{TurnTime  	  19}
		{TurnStart  1.4}
		{BrakeTime    1}
		{StopTime 2}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 15.7 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from nashorn.def, nashorn_ss.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.048 x g [E] (class figure 0.05 lowered to 75 percent of the power at the real top speed) = 0.47 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime     2}
		{TurnRadius   8}
		{TurnStop   0.8}
		{Gears 0.107 0.2 0.324 0.486 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of ZF SSG 76 6F 1R synchromesh (ssg76), 6 forward [E]: real 4.5 8.4 13.6 20.4 29.4 42 km/h, share of top; 6 gears, engine takes 5: 1st, top and 3 spread between; game per gear = share x MaxSpeed (2/3 x real); was {Gears  0.1 0.2 0.3 1}
		{RearGears 0.207}	; 2026-12-12 speedset (owner: "Manuals and IL-2"): sourced reverse at the full real speed (forward stays 2/3), ssg76, 1 gear [H] IL-2 sheet (game studio) Pz IV G: 6.7 at 48.5 top: real 5.5 km/h at real top 40 km/h = game 5.5 km/h (was 4.4), share = real / MaxSpeed 26.67; was {RearGears 0.165} ; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), ssg76, 1 gear [E]: real 4.4 km/h (old share x real top 40 km/h) = game 4.4 km/h, share = real / MaxSpeed 26.67; was {RearGears 0.11} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of ssg76, 1 gear [E]: real 4.6 km/h as share of the top forward speed; was {RearGears 0.28}
		{MaxSlope 30}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 30 deg [H1] (57.7 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		(mod "as64_enhanced" {Power 300} {RollingResistance 0.048} {DriveGears 0.113 0.21 0.34 0.51 0.735 1.05} {DriveBrakeTime 2.16})	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 300 hp [H1] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 300 hp x 2/3 = 200, the speed scale); RollingResistance 0.048 x g = the 2026-12-04 physical StopTime 15.7 s as rolling drag ((MaxSpeed 26.67 / 3.6) / 15.7 / g); Gears = the whole ssg76 box, 6 gears, real km/h / real top 40 (governed: last gear 42 km/h above the top) (Classic keeps {Gears 0.107 0.2 0.324 0.486 1}); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2.16 s = MaxSpeed 26.67 km/h / 3.6 / (0.35 x g), fallback rule 0.35 g tracked (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 1 (outside this list; Classic keeps it); {DriveMass 24000} dropped: the entity {mass} is now that weight (brief 4), was: {DriveMass 24000}
	}
	{FuelBag
		{volume 470 }
		{rate	36 }
		{remain 470 }
		{fuel "fuel"}
	}
	{speed {Normal 26.67} {Fast 26.67}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 40 km/h); was {speed {Normal 40} {Fast 40}} (set 2026-12-04 from {speed {Normal 27} {Slow 27}})
	{DisableMoveWhileFiring}
}
; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst), job otmedium:
;   open compartment already holed (body3 + hole_bod); tags op_bay / op_in per contract.md.
{volume "body3" {tags "op_bay" "open_top"}}
{volume "inventory" {tags "op_in"}}
{volume "inventory1" {tags "op_in"}}
; 2026-12-04 owner: "Do all of it for all" (open tops: marking, holes, seat bones, inside burst), job otmedium:
;   ot_floor = interior floor box on the compartment floor (op_in), over the hull top body2.
; 2026-12-04 owner: "The floor should just be made to not interact with bullets no? Why are we artificially raising thicknesses": inside floor box
;   thickness back from 27 (otfinal) to its value before (new otfinal boxes: 1). A round piercing an op_in volume
;   now runs no pierce rows at all (safety_open_inside.inc, block opened, on pierce overload), so no thickness is
;   needed to stop bullets. ot_floor 2 (as before otfinal)
{volume "ot_floor" {able clear {bullet} {blast} {NoWoundDecal}} {tags "op_in"} {thickness 2}}
{Extension "nashorn.mdl"}

{bone "gun_rot"
	{speed 0.001}
}
{bone "turret"
	{speed 0.001}
}


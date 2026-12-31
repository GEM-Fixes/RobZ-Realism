; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/tank_medium/pz3n/pz3n_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l3w3.ebm") sx(0.3119) sy(0.5317) ox(-2.4))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by pz3n_ss pz3n, hull 5.46 x 2.90 m [I] from the model, box 6.70 x 3.93 m, class l3w3, centre -0.12 m fore; was (include "/properties/selection/vehicle.inc" scale(1.2))
{props "medium" "turret_rotator" "vision_vehicle_high" "muzzle_small"}

{extender "enumerator"
	{digit_folder "ger"}
}

; --- Godny hitbox armor (ported from GodnyMod: pz3n.def) ---
{volume "body1"	;нижн€€ часть корпуса
	{tags "body"}
	{component "body"}
	; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): lower hull side 30 now read from the own base (body side 0); the belly edge shares the left slot
	;   (form b, left as it is), [G] Gates of Hell panzer3n.ext:47; was 30 (body area)
	{thickness 30	;борта и нижние гласисы - скосы
		{front	50}	;слд и нлд
		;	{rear	30}
		; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): top is an inner wall, now read (body top 0), Godny value kept; was 22 (body area)
		{top	0.1}	;внутренн€€ стенка
		{bottom	16}	; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): belly, [G] Gates of Hell panzer3n.ext:51; was 22 (body area), own 15
		; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): glacis, [G] Gates of Hell panzer3n.ext:49 (top 25 "Glacis"); was 30 (body area)
		{right	25}	;гласис
	}
}
{volume "body2"	;верхн€€ часть корпуса
	{tags "body"}
	{component "body"}
	; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): superstructure side 30 now read from the own base, [G] Gates of Hell panzer3n.ext:55; was 30 (body area)
	{thickness 30
		{front	50}
		;	{rear	10}	;внутренн€€ стенка мто	2026-12-03 (owner 2026-12-03: "get all the entities done, dont stop"): leftover own figure, hidden by the "body" area (rear 10 reads 50; eGameEntityArmor.cpp:135), now a comment; the figure read does not change
		{top	16}	; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): hull roof, [G] Gates of Hell panzer3n.ext:57; was 22 (body area), own 10
		; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): inner floor, now read (body top 0), Godny value kept; was 22 (body area)
		{bottom	0.1}	;внутренн€ стенка
	}
}
{volume "body3"	;моторное верх
	{tags "body"}
	{component "body"}
	; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): engine bay side 30 now read from the own base, [G] Gates of Hell panzer3n.ext:62 (engine); was 30 (body area)
	{thickness 30	;борта и скос между верхней и задними стенками мто
		;	{front	0.1}	;внутренн€€ и нижн€€ стенки	2026-12-03 (owner 2026-12-03: "get all the entities done, dont stop"): leftover own figure, hidden by the "body" area (front 0.1 reads 50; eGameEntityArmor.cpp:135), now a comment; the figure read does not change
		;	{rear	30}
		{top	16}	; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): engine deck, [G] Gates of Hell panzer3n.ext:64; was 22 (body area), own 15
		{bottom	16}	; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): floor of the rear overhang, [G] Gates of Hell panzer3n.ext:66; was 22 (body area), own 10
	}
}
{Volume "turret"
	{component "turret"}
	{tags "turret"}
	{able {holed}}
	{thickness 30
		{front	50}
		;	{rear	30}
		;	{top	16}	2026-12-03 (owner 2026-12-03: "get all the entities done, dont stop"): leftover own figure, hidden by the "turret" area (top 16 reads 10; eGameEntityArmor.cpp:135), now a comment; the figure read does not change
		{bottom	10}
	}
}
{Volume "turret1"
	{component "turret"}
	{tags "turret"}
	{able {holed}}
	{thickness 30
		;	{front	30}
		;	{rear	30}
		;	{top	16}	2026-12-03 (owner 2026-12-03: "get all the entities done, dont stop"): leftover own figure, hidden by the "turret" area (top 16 reads 10; eGameEntityArmor.cpp:135), now a comment; the figure read does not change
		{bottom	10}
	}
}
("vol_turret_hole_only" name(hole_man))
{volume "mantlet"
	; 2026-12-03 (owner 2026-12-03: "get all the entities done, dont stop"): leftover own figure, hidden by the "mantlet" area (front 50 reads 30, top 50 reads 30, left 50 reads 30, right 50 reads 30, bottom 50 reads 30; eGameEntityArmor.cpp:135), now a comment; the figure read does not change
	;	{thickness 50
		;	{front	50}
		;	{rear	15}	;орудие дает небольшую броню	2026-12-03 (owner 2026-12-03: "get all the entities done, dont stop"): leftover own figure, hidden by the "mantlet" area (rear 15 reads 30; eGameEntityArmor.cpp:135), now a comment; the figure read does not change
	;	}
}
{volume "engine"
	;	{thickness 10}	2026-12-03 (owner 2026-12-03: "get all the entities done, dont stop"): leftover own figure, hidden by the "engine" area (front 10 reads 30, top 10 reads 20, left 10 reads 30, right 10 reads 30, rear 10 reads 50, bottom 10 reads 20; eGameEntityArmor.cpp:135), now a comment; the figure read does not change
}
{volume "zip1"
	{component "zip1"}
	; 2026-11-29 (owner: "if they have a hit box and or armor then they need to be in the split"): zip1 turret bin = Gates of Hell basket 5, [G] panzer3n.ext:90-91; was 6
	{thickness 5
		{front	0.1}	;внутренн€€ стенка
	}
}
{volume "detail6"
	{tags "detail6"}
	{component "detail6"}
	; 2026-11-29 (owner: "if they have a hit box and or armor then they need to be in the split"): detail6 spare track 10 = Gates of Hell shield_track 20 x CastSteel 0.5 (study 1.5 / 5.4), [G] panzer3n.ext:12; was 7.5
	{thickness 10}
}
; 2026-11-29 wave8 boxes (owner: "if they can stop an he shell or affect pen keep them"): new volume "cupola" (a box on the turret bone, added
;   to the .mdl), the commander cupola; tag turret (owner: "yes" (new cupola boxes count as turret)); the name falls in no armour area, so these own
;   slots are what it reads. Source Gates of Hell panzer3n.ext:85-89: cupola 50, top 10, rolled (no CastSteel line), taken as they are;
;   was: no volume
{volume "cupola" {tags "turret"} {thickness 50 {top 10}}}
; --- end Godny hitbox armor ---
; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): body side and top 0 so the own plates in the
;   Godny block are read (eGameEntityArmor.cpp:135; E:\arsenal-tmp\wave5\armour\MACRO0.md). Front 50 and rear 50
;   stay on the area ([G] Gates of Hell panzer3n.ext front 50, engine rear 50). Turret 50 30 30 10 = Gates of Hell, not changed.
;   Mantlet: layered, see the armor_mantlet line below.
; 2026-12-11 owner: "1 move": breech box 0.5 x 0.35 x 0.35 m by the calibre norm of BREECH.md (75 mm KwK 37); read by the gun_breech block of new_components (tank_unarmed.ext), so it stands before the class macro [I]. Was: {Box 10 10 10}
(define "robz_breech_box" {Box 10 7 7})
("armor_medium" turret(50 30 30 10) body(50 0 50 0))	; was body(50 30 50 22)
; 2026-12-11 owner: "No game test" / "1 move": gun_breech moved from the model origin (0.86 m under the gun) to the breech: elevating bone gun_rot, on the bore axis, box moved back along the bore until its front face is 0.2 m behind the trunnion: at the trunnion it showed through the narrow turret front (armorview left / top / right), so it now sits inside the turret volume, measured from the mesh with E:/arsenal-tmp/wave28/FIX/coord/breech.js, recipe BREECH.md (pz3n_ss reads this file; breech.js found no barrel on the short gun mesh, so the bore axis is the gun bone of pz3n.mdl, y -0.21 z -0.90 in the gun_rot frame) [I]. Was: bone additional_components/gun_breech at the model origin
{volume "gun_breech" {Bone "gun_rot"} {Position -9 -0.21 -0.9}}
{volume "mgun1" {thickness 6}}	; 2026-12-11 owner: "6 add them": new MG barrel volume (hull MG34, Cylinder in the mdl on bone mgun1), MG barrel 6 = the A6 MG barrel figure, no figure in the def [I]. Name matches no area (own value read). Was: none
{volume "mgun2" {thickness 6}}	; 2026-12-11 owner: "6 add them": new MG barrel volume (coaxial MG34, Cylinder in the mdl on bone mgun2), MG barrel 6 = the A6 MG barrel figure, no figure in the def [I]. Name matches no area (own value read). Was: none
; 2026-12-11 owner: "8 if the face is enclosed by other polygons then engines should just be some realistic number": the engine box has no face in any of the six views (armorview interior true, it lies inside the hull volumes), so a realistic engine figure, not hull figures: 10 = the A8 figure for tanks [I] (no interior engine figure in RULES / BALANCE). Was: t(30 30 50 20)
("armor_engine"  t(10))
; layered: mantlet 30 in front of turret1 (box) and the turret front 50 ([G] panzer3n.ext:69-77, turret1 front 50, turret2 50) (owner 2026-11-29: "use layered plates")
;   2026-11-29 (owner: "split them", armour split; "Assume goh is right"): mantlet, Gates of Hell base 30 (front 50 is
;   where it lies over the turret front plate), [G] Gates of Hell panzer3n.ext:78-84, not cast; was 50
("armor_mantlet" t(30))
; 2026-11-29 (owner: "move the mantlet to gun group , remove it from the spalling"): mantlet has a plate behind it
;   (turret1 and turret front 50; model ray check E:/arsenal-tmp/wave6/mantlet/behind/), so it is part of the gun: the volume tag "mantlet_gun"
;   takes it out of the spall rows and the turret hit rows (tank.inc damage_process_bullet_hit); a pierce runs the mantlet = gun
;   branch only (damage_process_pierce); "-turret" drops a turret tag if one is set; was: counted as turret (BALANCE.md 0zq)
; 2026-12-06 (owner: "move the mantlet to gun group , remove it from the spalling"): tags now one string per tag (1 block in this file); was one string, whose "-" word the engine ignores (eTags.cpp:103-120), so the volume kept its turret tag
{volume "mantlet" {tags "-turret" "mantlet_gun"}}
	; 2026-12-11 owner: "Do as you think best for all the mantlet changes. Just make sure none of the 0.1 backing turret dummy plates are exposed to blasts or hits by themselves": new plate_mantlet (pz3n.mdl, pz3n__port_plate.vol, on the elevating bone gun_rot so it moves with the mantlet; component turret):
	;   the turret volume is cut open behind the mantlet (port, opening 40 % of the mantlet face, inset 10 % or more), so the mantlet alone is the armour over the gun port; 0.1 on every side;
	;   blast off ({able {blast 0}}: the blast wave skips a volume without the blast able, edamageblastwave.cpp:285); full-sphere ray check (2 deg steps, gun at 0 / min / max and 3 elevations between): 0 rays reach it without the mantlet or a real plate first. Was: no volume
	{volume "plate_mantlet" {tags "turret" "mantlet_plate"} {component "turret"} {thickness 0.1} {able {blast 0}}}
	; 2026-12-11 owner: "amend the polygon shape and add another most likely. So have another agent make sure it all aligns perfectly": new plate_ring (gap filler round plate_mantlet on gun_rot), the turret front figure 50 on every face (no 0.1 face), component turret. Was: no volume
	{volume "plate_ring" {tags "turret"} {component "turret"} {thickness 50}}
("shield" args 5)	; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): hull and turret skirts (shieldl1-l7, shieldr1-r6) 5 mm, [G] Gates of Hell panzer3n.ext:17-35; was 8.
;   shieldl8, shieldr7, shieldr9 (small front pieces, not identified) share this area and go 8 -> 5 too.

; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): spaced plate in front of the driver plate, own volume,
;   [G] Gates of Hell panzer3n.ext:97-101 (armor_hull 20). pz3n.mdl volume "shieldr8" renamed "armor_hull" (model editor vol.rename)
;   so this block applies; was 8 (it read the shield area)
{volume "armor_hull"
	{thickness 20}
}

{extender "shield"
	{on}
}
{component "shieldl1" {tags "shield"}}
{component "shieldl2" {tags "shield"}}
{component "shieldl3" {tags "shield"}}
{component "shieldl4" {tags "shield"}}
{component "shieldl5" {tags "shield"}}
{component "shieldl6" {tags "shield"}}
{component "shieldl8" {tags "shield"}}
{component "shieldr1" {tags "shield"}}
{component "shieldr2" {tags "shield"}}
{component "shieldr3" {tags "shield"}}
{component "shieldr4" {tags "shield"}}
{component "shieldr5" {tags "shield"}}
{component "shieldr6" {tags "shield"}}
{component "shieldr7" {tags "shield"}}
{component "armor_hull" {tags "armor_hull"}}
{component "shieldr9" {tags "shield"}}

("crew_4_human")
; 2026-12-31 owner: "Some vehicles have incorrect amount of seats in general. Especially tanks. Check them historically":
;   real crew 5: commander, gunner, loader, driver, radio operator [sourced]; seat gunner2 added last (inside, not visible), so a card with fewer men leaves it empty. Was: 4 seats
("crew_human" place(gunner2) door1(emit1) door2(emit2) visor(main))
{tag "robz_gunner2_inside"}	; read by tank/general_scripts_defines.inc: this man sits inside, no hatch mode

{boarder
	{anm "left"
		{forward	{begin	"board_tank_right"} {end "pose_mgun_pz6"}}
		{reverse 	{end	"emit_tank_2_hold"}}
	}
	{anm "right"
		{forward	{begin	"board_tank_left"} {end "pose_mgun_pz6"}}
		{reverse 	{end	"emit_tank_2_hold"}}
	}
	{anm "armor"
		{forward	{begin	"board_lowArmor"} 	{end "pose_seat_armor_2"}}
		{reverse 	{end	"emit_tank_2"}}
	}
	{anm "armor1"
		{forward	{begin	"board_lowArmor"} {end "pose_seat_armor_2"}}
		{reverse 	{end	"emit_body"}}
	}
	{anm "armor2"
		{forward	{begin	"board_lowArmor"} {end "pose_seat_armor_1"}}
		{reverse 	{end	"emit_body"}}
	}
}

("seat_human" place(seat1) bone(seat01) door(emit3)  animation(armor))
("seat_human" place(seat2) bone(seat02) door(emit4)  animation(armor1))
("seat_human" place(seat3) bone(seat03) door(emit5)  animation(armor2))
("seat_human" place(seat4) bone(seat04) door(emit6)  animation(armor1))

; 2026-12-05 vehloads2, owner: "For weapon loads adjust german mg ammo, fix the defects. Look at GoH and mace for the other ammo loads you did not find a source on. Otherwise make an educated guess." (vehloads2 header): MG on board 3450 (box + loaded in the weapons; MG AP belt 40 %); [H] Pz III N: 3450 rounds of 7.92 mm (de.wikipedia, Quartermaster Section)
{extender "inventory"
	{box
		{item "ammo bullet75 gers apc" 24}
		{item "ammo bullet75 gers fg" 28}	; 2026-11-29 (rounds-axis-2): HE 31 -> 28 + smoke 3 (GoH panzer3n 4 of 79), total kept
		{item "ammo bullet75 gers sm" 3}
		{item "ammo bullet75 gers heatc" 8}
		{item "ammo mg_mauser belt" 1750}	; 2026-12-05 vehloads2: was 1350; earlier: 2026-12-04 owner: "use actual sources for where AP was given out" [H2] D5 9. Pz.Div. 1941-42, 40 %: 900 AP below, was 2250
		{item "ammo mg_mauser belt ap" 1400}	; 2026-12-05 vehloads2: was 900
	}
}
{Weaponry
	("restore_ik_time")
	{place "gun"
		{RestoreIKAfterAim}
		{weapon "75mm_kwk37" filling "ammo bullet75 gers fg" 1}
		("abm_medium")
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

{mass 21000}
{Chassis
	("tank_trace" fx("tracks_mid") step(0.52) len(0.21))
	{Locomotion ("locomotion")
		{MaxSpeed 26.67}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 26.67 km/h = 2/3 x real 40 km/h [H]; was {MaxSpeed 40} (set 2026-12-04 from {MaxSpeed   30})
		{maxSpeedAtMaxTurn 6}
		{StartTime 18.8}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 13 hp/t (300 hp [H], 23 t [H]): pull in top gear = 0.75 x P / (m x 0.74 x V real 40 km/h, middle of the top gear) = 0.88 m/s2, less rolling 0.05 x g [E]; StartTime = game top / (pull - rolling); was {StartTime 	 35}
		{TurnTime  	 15}
		{TurnStart 1.4}
		{BrakeTime   1}
		{StopTime 2}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 15.1 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from pz3n.def, pz3n_ss.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.05 x g [E] = 0.49 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime    2}
		{TurnRadius  8}
		{TurnStop   0.7}
		{Gears 0.108 0.2 0.325 0.485 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of ZF SSG 77 6F 1R synchromesh (ssg77), 6 forward [E]: real 4.3 8 13 19.4 28 40 km/h, share of top; 6 gears, engine takes 5: 1st, top and 3 spread between; game per gear = share x MaxSpeed (2/3 x real); was {Gears  0.1 0.2 0.3 1}
		{RearGears 0.207}	; 2026-12-12 speedset (owner: "Manuals and IL-2"): sourced reverse at the full real speed (forward stays 2/3), ssg77, 1 gear [H] IL-2 sheets (game studio) Pz III M and StuG III G: 5.9 at 42.8 top: real 5.5 km/h at real top 40 km/h = game 5.5 km/h (was 4.4), share = real / MaxSpeed 26.67; was {RearGears 0.165} ; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), ssg77, 1 gear [E]: real 4.4 km/h (old share x real top 40 km/h) = game 4.4 km/h, share = real / MaxSpeed 26.67; was {RearGears 0.11} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of ssg77, 1 gear [E]: real 4.4 km/h as share of the top forward speed; was {RearGears 0.28}
		{MaxSlope 30}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 30 deg [H] (57.7 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		{Power 300} {DriveMass 23000} {RollingResistance 0.05} {DriveGears 0.107 0.2 0.325 0.485 0.7 1} {DriveBrakeTime 2.16}	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 300 hp [H] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 300 hp x 2/3 = 200, the speed scale); DriveMass 23000 kg = 23 t (loco.report; the entity {mass} 21000 stays for the physics); RollingResistance 0.05 x g = the 2026-12-04 physical StopTime 15.1 s as rolling drag ((MaxSpeed 26.67 / 3.6) / 15.1 / g); Gears = the whole ssg77 box, 6 gears, real km/h / real top 40 (Classic keeps {Gears 0.108 0.2 0.325 0.485 1}); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2.16 s = MaxSpeed 26.67 km/h / 3.6 / (0.35 x g), fallback rule 0.35 g tracked (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 1 (outside this list; Classic keeps it)
	}
	{FuelBag
		{volume 320 }
		{rate	24 }
		{remain 320 }
		{fuel "fuel"}
	}
	{speed {Normal 26.67} {Fast 26.67}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 40 km/h); was {speed {Normal 40} {Fast 40}} (set 2026-12-04 from {speed {Normal 30} {Slow 30}})
}

{Extension "pz3n.mdl"}

{bone "turret"
	{speed 0.002}
}
{bone "gun_rot"
	{speed 0.0008}
}

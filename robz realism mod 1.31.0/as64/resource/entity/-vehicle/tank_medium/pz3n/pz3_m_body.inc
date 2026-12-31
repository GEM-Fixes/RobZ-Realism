; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/tank_medium/pz3n/pz3_m_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l3w3.ebm") sx(0.3119) sy(0.5317) ox(-2.4))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by pz3_m_ss pz3_m, hull 5.46 x 2.90 m [I] from the model, box 6.70 x 3.93 m, class l3w3, centre -0.12 m fore; was (include "/properties/selection/vehicle.inc" scale(1.2))
{props "medium" "turret_rotator" "vision_vehicle_high" "muzzle_small"}

{extender "enumerator"
	{digit_folder "ger"}
}

; 2026-11-29 follow-up (owner: "40.1 approved"; "split them"; "Assume goh is right"): armour split as the J, L and flamer (E:/arsenal-tmp/wave11/splits/pz3.records.md).
;   Own plates per hull part, read because the body macro below has side and top 0 (eGameEntityArmor.cpp:135;
;   E:/arsenal-tmp/wave5/armour/MACRO0.md). In pz3_m.mdl body1 is the upper hull (superstructure) and body2 the lower hull.
;   Form b on pz3_m__body1.vol / __body2.vol (E:/arsenal-tmp/wave11/splits/follow/apply_vol.js, same moves as the flamer):
;   both side walls on the left slot; body1 right = floor of the rear overhang, body2 right = glacis. Gates of Hell body1
;   "Hull" = RobZ body2, its body2 "Superstructure" = RobZ body1. Front 50 as the J (the 30 mm welded-on nose plate is
;   the flamer only, panzer3_flamm.ext:24; panzer3m.ext:45 front 50). Was body1 {thickness 30 {top 16} {bottom 22}},
;   body2 {thickness 30 {top 22} {bottom 16}}, the rest from the body area 50 30 50 (glacis on the side slot, 30).
{volume "body1"	; upper hull (superstructure)
	{tags "body"}
	{component "body"}
	{thickness 30	; side walls (left slot, both sides), [G] Gates of Hell panzer3m.ext:51-56 base 30; was 30 (body area)
		{front	50}	; driver plate, [G] Gates of Hell panzer3m.ext:53; was 50 (body area)
		{top	16}	; hull roof, engine deck and its rear slope, [G] Gates of Hell panzer3m.ext:54, :61; was 16 (own, unchanged)
		{right	16}	; floor of the rear overhang (form b, own slot), [G] Gates of Hell panzer3m.ext:63 (engine bottom); was 22 (own bottom slot)
		{rear	50}	; upper rear plate and rear deck slope, [G] Gates of Hell panzer3m.ext:62 (engine rear 50); was 50 (body area)
		{bottom	0.1}	; inner face over body2 (not exposed), as the J, L and flamer and the Godny inner walls of pz3.def; was 22 (own)
	}
}
{volume "body2"	; lower hull
	{tags "body"}
	{component "body"}
	{thickness 30	; side walls (left slot, both sides), [G] Gates of Hell panzer3m.ext:43-49 base 30; was 30 (body area)
		{front	50}	; upper and lower nose, [G] Gates of Hell panzer3m.ext:45 (Hull front 50); was 50 (body area)
		{top	0.1}	; inner face under body1 (not exposed), as the J, L and flamer; was 22 (own)
		{right	25}	; glacis (form b, own slot), [G] Gates of Hell panzer3m.ext:46 (top 25 "Glacis"); was 30 (body area, left slot)
		{rear	50}	; lower rear plate, [G] Gates of Hell panzer3m.ext:62 (engine rear 50); was 50 (body area)
		{bottom	16}	; belly, [G] Gates of Hell panzer3m.ext:48; was 16 (own, unchanged)
	}
}

; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): body top 0 so the own top and bottom above are read
;   (eGameEntityArmor.cpp:135; E:\arsenal-tmp\wave5\armour\MACRO0.md). Turret 50 30 30 10 = [G] Gates of Hell panzer3m.ext:66-74, not changed.
; 2026-11-29 follow-up (owner: "40.1 approved"; "split them"; "Assume goh is right"): body side 30 -> 0 so the own side, glacis and overhang slots of body1 and body2 are read;
;   front 50 and rear 50 stay on the area (as the J); was body(50 30 50 0)
; 2026-12-11 owner: "1 move": breech box 0.4 x 0.3 x 0.3 m by the calibre norm of BREECH.md (50 mm KwK 39); read by the gun_breech block of new_components (tank_unarmed.ext), so it stands before the class macro [I]. Was: {Box 10 10 10}
(define "robz_breech_box" {Box 8 6 6})
("armor_medium" turret(50 30 30 10) body(50 0 50 0))	; was body(50 30 50 22) before today
; 2026-12-11 owner: "No game test" / "1 move": gun_breech moved from the model origin (0.86 m under the gun) to the breech: elevating bone gun_rot, on the bore axis, box moved back along the bore until its front face is 0.2 m behind the trunnion: at the trunnion it showed through the narrow turret front (armorview left / top / right), so it now sits inside the turret volume, measured from the mesh with E:/arsenal-tmp/wave28/FIX/coord/breech.js, recipe BREECH.md (pz3_m and pz3_m_ss read this file; breech.js misread the barrel mesh gun_m.ply, so the bore axis is the gun bone of pz3_m.mdl, the same gun_rot / gun bones as pz3_l.mdl, measured there) [I]. Was: bone additional_components/gun_breech at the model origin
{volume "gun_breech" {Bone "gun_rot"} {Position -8 -0.21 -0.89}}
{volume "mgun1" {thickness 6}}	; 2026-12-11 owner: "6 add them": new MG barrel volume (hull MG34, Cylinder in the mdl on bone mgun1), MG barrel 6 = the A6 MG barrel figure, no figure in the def [I]. Name matches no area (own value read). Was: none
{volume "mgun2" {thickness 6}}	; 2026-12-11 owner: "6 add them": new MG barrel volume (coaxial MG34, Cylinder in the mdl on bone mgun2), MG barrel 6 = the A6 MG barrel figure, no figure in the def [I]. Name matches no area (own value read). Was: none
; 2026-12-11 owner: "8 if the face is enclosed by other polygons then engines should just be some realistic number": the engine box has no face in any of the six views (armorview interior true, it lies inside the hull volumes), so a realistic engine figure, not hull figures: 10 = the A8 figure for tanks [I] (no interior engine figure in RULES / BALANCE). Was: t(30 30 50 20)
("armor_engine"  t(10))
("armor_mantlet" t(30))	; was t(50); the model has no "mantlet" volume (its mantlet is "mantled", below), same figure kept here
; layered: mantlet 30 in front of turret (front slot 50, [G] Gates of Hell panzer3m.ext:66-74, turret front 50, turret1 50)
;   (owner 2026-11-29: "use layered plates"): Gates of Hell mantlet1 base 30 ([G] panzer3m.ext:75-81, front 50 is where it
;   lies over the turret front plate), not cast; entered 30 on every slot of "mantled"; was 0.
;   2026-11-29 (owner: "split them", armour split; "Assume goh is right"): pz3_m.mdl names its mantlet "mantled", which the "mantlet*" area
;   does not cover: it had no armour (0 on every slot). Own volume block with the mantlet tags:
{volume "mantled"
	{tags "mantlet"}
	{component "mantlet"}
	{thickness 30}
}
; 2026-11-29 (owner: "move the mantlet to gun group , remove it from the spalling"): mantled has a plate behind it
;   (turret front 50; model ray check E:/arsenal-tmp/wave6/mantlet/behind/), so it is part of the gun: the volume tag "mantlet_gun"
;   takes it out of the spall rows and the turret hit rows (tank.inc damage_process_bullet_hit); a pierce runs the mantlet = gun
;   branch only (damage_process_pierce); "-turret" drops a turret tag if one is set; was: counted as turret (BALANCE.md 0zq)
; 2026-12-06 (owner: "move the mantlet to gun group , remove it from the spalling"): tags now one string per tag (1 block in this file); was one string, whose "-" word the engine ignores (eTags.cpp:103-120), so the volume kept its turret tag
{volume "mantled" {tags "-turret" "mantlet" "mantlet_gun"}}
	; 2026-12-11 owner: "Do as you think best for all the mantlet changes. Just make sure none of the 0.1 backing turret dummy plates are exposed to blasts or hits by themselves": new plate_mantlet (pz3_m.mdl, pz3_m__port_plate.vol, on the elevating bone gun_rot so it moves with the mantlet; component turret):
	;   the turret volume is cut open behind the mantlet (port, opening 40 % of the mantlet face, inset 10 % or more), so the mantlet alone is the armour over the gun port; 0.1 on every side;
	;   blast off ({able {blast 0}}: the blast wave skips a volume without the blast able, edamageblastwave.cpp:285); full-sphere ray check (2 deg steps, gun at 0 / min / max and 3 elevations between): 0 rays reach it without the mantlet or a real plate first. Was: no volume
	{volume "plate_mantlet" {tags "turret" "mantlet_plate"} {component "turret"} {thickness 0.1} {able {blast 0}}}
	; 2026-12-11 owner: "amend the polygon shape and add another most likely. So have another agent make sure it all aligns perfectly": new plate_ring (gap filler round plate_mantlet on gun_rot), the turret front figure 50 on every face (no 0.1 face), component turret. Was: no volume
	{volume "plate_ring" {tags "turret"} {component "turret"} {thickness 50}}
("shield" args 5)	; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): hull and turret skirts (shieldl1-l7, shieldr1-r6) 5 mm, [G] Gates of Hell panzer3m.ext:14-32; was 8.
;   shieldl8, shieldr7, shieldr9 (small front pieces, not identified) share this area and go 8 -> 5 too.

; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): spaced plates kept 20 as own volumes, [G] Gates of Hell panzer3m.ext:90-98 (armor_mantlet 20, armor_hull 20)
{volume "armor_turret"
	{thickness 20}
}
{volume "armor_hull"
	{thickness 20}
}

; 2026-11-29 wave8 boxes (owner: "if they can stop an he shell or affect pen keep them"): new volume "cupola" (a box on the turret bone, added
;   to the .mdl), the commander cupola; tag turret (owner: "yes" (new cupola boxes count as turret)); the name falls in no armour area, so these own
;   slots are what it reads. Source Gates of Hell panzer3m.ext:82-86: cupola 50, top 10, rolled (no CastSteel line), taken as they are;
;   was: no volume
{volume "cupola" {tags "turret"} {thickness 50 {top 10}}}
; 2026-11-29 wave8 boxes (owner: "if they can stop an he shell or affect pen keep them"): new volume "zip1" (a box on the turret bone, added to
;   pz3_m.mdl), the turret stowage bin, as pz3n.mdl zip1; Gates of Hell panzer3m.ext:87-89 basket 5 on every side (no 0.1 front:
;   no new slot under 1 mm); the name falls in no armour area; was: no volume
{volume "zip1" {component "zip1"} {thickness 5}}
; 2026-11-29 wave8 boxes (owner: "if they can stop an he shell or affect pen keep them"): new volume "detail6" (a box on its own bone detail6,
;   added to pz3_m.mdl, same box as pz3n.mdl detail6: the bone and mesh are the same), the nose spare track, as pz3n detail6: 10 = Gates of Hell shield_track 20 x CastSteel 0.5
;   (study 1.5 / 5.4), [G] panzer3m.ext:13 (shield4, the nose one by place); was: mesh, no volume
{volume "detail6" {tags "detail6"} {component "detail6"} {thickness 10}}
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
{component "armor_turret" {tags "armor_turret"}}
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

; 2026-12-05 vehloads, owner: "Use historical loads for the vehicles." (vehloads header): on board 84 (box + loaded in the weapons); as pz3
; 2026-12-05 vehloads2, owner: "For weapon loads adjust german mg ammo, fix the defects. Look at GoH and mace for the other ammo loads you did not find a source on. Otherwise make an educated guess." (vehloads2 header): MG on board 3750 (box + loaded in the weapons; MG AP belt 40 %); [H] Pz III F to M: 3750 rounds of 7.92 mm (de.wikipedia table) [G] GoH 3750; QMS gives L 4950 and J 2700
{extender "inventory"
	{box
		{item "ammo bullet50 gerl apc" 39}	; 2026-12-05 vehloads, owner: "Use historical loads for the vehicles.": was 43
		{item "ammo bullet50 gerl fg" 40}	; 2026-12-05 vehloads, owner: "Use historical loads for the vehicles.": was 44
		{item "ammo bullet50 gerl apcr" 4}
		{item "ammo mg_mauser belt" 1950}	; 2026-12-05 vehloads2: was 1350; earlier: 2026-12-04 owner: "use actual sources for where AP was given out" [H2] D5 9. Pz.Div. 1941-42, 40 %: 900 AP below, was 2250
		{item "ammo mg_mauser belt ap" 1500}	; 2026-12-05 vehloads2: was 900
	}
}
{Weaponry
	("restore_ik_time")
	{place "gun"
		{RestoreIKAfterAim}
		{weapon "50mm_kwk39" filling "ammo bullet50 gerl apc" 1}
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
		{StopTime 2}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 15.1 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from pz3_m.def, pz3_m_ss.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.05 x g [E] = 0.49 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime    2}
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

{Extension "pz3_m.mdl"}

{bone "turret"
	{speed 0.002}
}
{bone "gun_rot"
	{speed 0.001}
}

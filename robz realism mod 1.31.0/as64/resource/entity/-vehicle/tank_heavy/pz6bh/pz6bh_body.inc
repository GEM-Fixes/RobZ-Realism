; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/tank_heavy/pz6bh/pz6bh_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l4w3.ebm") sx(0.3706) sy(0.6873) ox(-2.6))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by pz6bh_ss pz6bh, hull 7.28 x 3.58 m [I] from the model, box 8.66 x 4.67 m, class l4w3, centre -0.13 m fore; was (include "/properties/selection/vehicle.inc" scale(1.2))
{collider "tank.heavy"}
{props "heavy" "turret_rotator" "vision_vehicle_maximum" "muzzle_large_sides" "vehicle_camo_2var2"}

{extender "enumerator"
	{digit_folder "ger"}
}

; --- Godny hitbox armor (ported from GodnyMod: pz6bh.def) ---
{volume "body1"	;нижн€€ часть корпуса
	{tags "body"}
	{component "body"}
	{thickness 80
		{front	150}	;влд
		;	{rear	80}
		{top	0.1}	;внутренн€€ стенка
		; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): body1 bottom = belly, 25 [G] tiger2h.ext:48 (engine1 :66 also 25); was 40 (hidden, read 40)
		{bottom	25}
		; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): body1 right = lower glacis, 100 [G] tiger2h.ext:45 (body1 front "Lower Nose"); was 120 (hidden by the macro, read 80)
		{right	100}	;нлд
	}
}
{volume "body2"	;верхн€€ часть корпуса
	{tags "body"}
	{component "body"}
	{thickness 80
		{front	150}	;влд
		{rear	0.1}	;внутренн€€ стенка мто	; 2026-12-03 (owner: "get all the entities done, dont stop"): hidden: the class area reads 80 on the rear side of body2 (area wins over the own slot, eGameEntityArmor.cpp:135), so this own value was read by nothing; was rear 10, read value unchanged ; 2026-12-03 (owner 105.1: "fix"): inner face (superstructure rear against the engine deck box body3, covered over its whole area in the model) 0.1 now read; read 80 before (area body2 rear); was a comment (old own 10)
		{top	40}
		{bottom	40}
	}
}
{volume "body3"	;моторное верх
	{tags "body"}
	{component "body"}
	{thickness 80
		{front	0.1}	;внутренн€€ и нижн€€ стенки	; 2026-12-03 (owner: "get all the entities done, dont stop"): hidden: the class area reads 100 on the front side of body3 (area wins over the own slot, eGameEntityArmor.cpp:135), so this own value was read by nothing; was front 0.1, read value unchanged ; 2026-12-03 (owner 105.1: "fix"): inner face (engine deck box front against body2, covered over its whole area) 0.1 now read; read 100 before (area body3 front)
		;	{rear	80}
		;{top	30}	;крышка моторного	; 2026-12-03 (owner: "get all the entities done, dont stop"): hidden: the class area reads 40 on the top side of body3 (area wins over the own slot, eGameEntityArmor.cpp:135), so this own value was read by nothing; was top 30, read value unchanged
		{bottom	40}
	}
}
{volume "turret"
	{tags "turret"}
	{component "turret"}
	{able {holed}}
	{thickness 80
		;{front	180}	; 2026-12-03 (owner: "get all the entities done, dont stop"): hidden: the class area reads 185 on the front side of turret (area wins over the own slot, eGameEntityArmor.cpp:135), so this own value was read by nothing; was front 180, read value unchanged
		{rear	80}
		{top	40}
		;{bottom	25}	; 2026-12-03 (owner: "get all the entities done, dont stop"): hidden: the class area reads 40 on the bottom side of turret (area wins over the own slot, eGameEntityArmor.cpp:135), so this own value was read by nothing; was bottom 25, read value unchanged
		{right	40}	;верхний передний скос
	}
}
("vol_turret_hole_only" name(hole_man))
{volume "mantlet"
	; 2026-12-03 (owner: "get all the entities done, dont stop"): hidden: the class area reads front 105.9, top 105.9, left 105.9, right 105.9, rear 105.9, bottom 105.9 on every side of mantlet (area wins over the own slot, eGameEntityArmor.cpp:135), so this own block was read by nothing; was thickness 180, rear 15, read values unchanged
	;{thickness 180
	;	;	{front	180}
	;	{rear	15}	;орудие дает небольшую броню
	;}
}
{volume "engine"
	;{thickness 10}	; 2026-12-03 (owner: "get all the entities done, dont stop"): hidden: the class area reads front 40, top 40, left 80, right 80, rear 80, bottom 40 on every side (area wins over the own slot, eGameEntityArmor.cpp:135), so this own value was read by nothing; was {thickness 10} on engine, read values unchanged
}
; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): turret_drive, the internal 10 x 10 x 10 box of tank_unarmed.ext:252, falls in the turret area ("turret*")
;   and has no own thickness, so with the turret macro side at 0 it would read 0 on left and right;
;   it keeps the values it read before the split here (185 / 40 / 80 / 80 / 80 / 40); was the macro, no own block
; 2026-11-29 (owner, asked "The turret drive is an internal box that reads turret armour (up to 102). Set it to 0 like other internal modules?": "3.2 0"): turret_drive own slots 0, so it reads 0 like internal_components / transmission
;   (no own value, no area) wherever its turret area side is 0; was own 80, front 185, top 40, bottom 40
;   front / top / rear / bottom still read the turret area (185 / 40 / 80 / 40): the area wins over the own slot
;   (eGameEntityArmor.cpp:135-137) and is picked by the name "turret*" (:477-487); a def cannot make them 0
{volume "turret_drive"	{thickness 0}}	; was 80, front 185, top 40, bottom 40; internal part, owner 2026-11-29: "0 for now store otherwise"
; --- end Godny hitbox armor ---
; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): turret side and body1 side and top args 0 so the own {thickness} slots above are used (eGameEntityArmor.cpp:135); turret right = turret front roof 40 [G] tiger2h.ext:82, turret side 80 [G] :80, body1 lower side 80 [G] :44; was turret(185 80 80 40) body_mm(150 80 80 40)
; 2026-12-11 owner: "1 move": breech box 0.50 x 0.35 x 0.35 m by the calibre norm of BREECH.md (88 mm); read by the gun_breech block of new_components (tank_unarmed.ext), so it stands before the class macro [I]. Was: {Box 10 10 10}
(define "robz_breech_box" {Box 10 7 7})
("armor_heavy_advanced" turret(185 0 80 40) body_mm(150 0 80 0) body2(150 80 0 40) body3(0 80 80 40)) ; 2026-12-03 (owner 105.1: "fix"): inner-face fix: area body2 rear 0 and area body3 front 0, so body2 rear and body3 front read their own 0.1 (inner faces, model check E:/arsenal-tmp/wave22/tanks/scripts/inner.js); every outer face reads as before; was body2(150 80 80 40) body3(100 80 80 40)
; 2026-12-11 owner: "No game test" / "1 move": gun_breech moved from the model origin (1.28 m under the gun) to the breech: elevating bone gun_rot, on the bore axis, 0.25 m to 0.75 m behind the trunnion (breech.js gave -5; there the box front showed through the turret front, as on the pz4h trial, so moved back 5 units), measured with breech.js, recipe BREECH.md [I]. Was: bone additional_components/gun_breech at the model origin
{volume "gun_breech" {Bone "gun_rot"} {Position -10 -0.23 -0.55}}
; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"); "Build the cast factor in but comment it": mantlet,
;   layered: mantlet 105.9 in front of turret 185 (owner 2026-11-29: "use layered plates");
;   cast: nominal 110 mm x 0.9626 (Gates of Hell cast-steel formula at a 75 mm shell: (0.8063 - 0.0197) + 0.0016 x 110, capped at 1; owner 2026-11-29 "As recommended") = 105.9,
;   base [G] tiger2h.ext:96-102 (CastSteel :101;
;   its face figure 200 is not used: the plate behind takes the shell next, eBullet.cpp:696-720, :893); was 161.3 (full-thickness rule, replaced)
("armor_mantlet" t(105.9))
; 2026-11-29 (owner: "move the mantlet to gun group , remove it from the spalling"): mantlet has a plate behind it
;   (turret front 185; model ray check E:/arsenal-tmp/wave6/mantlet/behind/), so it is part of the gun: the volume tag "mantlet_gun"
;   takes it out of the spall rows and the turret hit rows (tank.inc damage_process_bullet_hit); a pierce runs the mantlet = gun
;   branch only (damage_process_pierce); "-turret" drops a turret tag if one is set; was: counted as turret (BALANCE.md 0zq)
; 2026-12-06 (owner: "move the mantlet to gun group , remove it from the spalling"): tags now one string per tag (1 block in this file); was one string, whose "-" word the engine ignores (eTags.cpp:103-120), so the volume kept its turret tag
{volume "mantlet" {tags "-turret" "mantlet_gun"}}
; 2026-12-11 owner: "There is a way to make a plate behind those mantlets you skiped. You can use multiple polygons"; owner: "Just make sure none of the 0.1 backing turret dummy plates are exposed to blasts or hits by themselves": new 0.1 mm turret plate (pz6bh.mdl plate_mantlet.vol, bone turret) = the turret part behind the mantlet; blast off ({able {blast 0}}: the blast wave skips a volume without the blast able, edamageblastwave.cpp:285); targeted ray check (FASTER.md: 196 points on every plate face, 734 directions: front hemisphere 5 deg steps, above, below, sides; gun at 0 / -7 / 15 / 7 / -15 deg): 0 of 719320 rays reach it first. Was: no volume
{volume "plate_mantlet" {tags "turret" "mantlet_plate"} {component "turret"} {thickness 0.1} {able {blast 0}}}
; 2026-12-11 owner: "There is a way to make a plate behind those mantlets you skiped. You can use multiple polygons": filler volumes round the plate opening, they close the slot between the turret face and the mantlet so the 0.1 plate is reached only through the mantlet or a filler; every face reads the real front figure, turret front 185 of this def (armor_heavy_advanced turret 185, figure as written, not changed). Was: no volume
{volume "fill_mantlet1" {tags "turret"} {component "turret"} {thickness 185}}
{volume "fill_mantlet2" {tags "turret"} {component "turret"} {thickness 185}}
{volume "fill_mantlet3" {tags "turret"} {component "turret"} {thickness 185}}
{volume "fill_mantlet4" {tags "turret"} {component "turret"} {thickness 185}}
; 2026-12-11 owner: "8 if the face is enclosed by other polygons then engines should just be some realistic number": the engine box is interior (armorview: no face seen from any of the six sides, the hull plates enclose it), so it reads a realistic engine figure, 10 on tanks [I] (ANSWERS A8; RULES / BALANCE give no interior engine figure). Was: t(40 80 80 40), front 40, sides and rear 80
("armor_engine"  t(10))
("ger_2-5x_sight")
("ger_5x_sight")



; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"; "Spaced plates are their own thing"): skirts and fenders, own shield* volumes, 5 [G] tiger2h.ext:7,20-29; was 8
; 2026-11-29 wave7 boxes (owner: "5.1 if they can stop an he shell or affect pen keep them"): new volume "cupola" (a box on the turret
;   bone, added to the .mdl), the commander cupola; tag turret (study open point 5: a cupola hit counts as a turret hit);
;   the name falls in no armour area, so these own slots are what it reads. Source Gates of Hell tiger2h.ext:103-110: cupola 150, top 40, bottom 25, cast: 150 x 1 (capped) = 150.0, top 40 x 0.8506 = 34.0, bottom 25 x 0.8266 = 20.7 (cast formula (0.8063 - 0.0197) + 0.0016 x mm, capped at 1; owner 2026-11-29 "As recommended"); was: no volume
{volume "cupola" {tags "turret"} {thickness 150.0 {top 34.0} {bottom 20.7}}}
("shield" args 5)
{extender "shield"
	{on}
}

{component "shieldl1" {tags "shield"}}
{component "shieldl2" {tags "shield"}}
{component "shieldl3" {tags "shield"}}
{component "shieldl4" {tags "shield"}}
{component "shieldl5" {tags "shield"}}
{component "shieldl6" {tags "shield"}}
{component "shieldl7" {tags "shield"}}
{component "shieldr1" {tags "shield"}}
{component "shieldr2" {tags "shield"}}
{component "shieldr3" {tags "shield"}}
{component "shieldr4" {tags "shield"}}
{component "shieldr5" {tags "shield"}}
{component "shieldr6" {tags "shield"}}
{component "shieldr7" {tags "shield"}}

{boarder
	{anm "left"
		{forward	{begin	"board_sherman_left"} {end "seat_gunner_stand"}}
		{reverse 	{end	"emit_tank_2_hold"}}
	}
	{anm "right"
		{forward	{begin	"board_sherman_right"} {end "seat_gunner_stand"}}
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

("crew_4_human")
("crew_human_visible" 	place(gunner2)	door1(emit1) door2(emit2) visor(main))

("gunner_visible")

("seat_human" place(seat1) bone(seat01) door(emit3)  animation(armor1))
("seat_human" place(seat2) bone(seat02) door(emit4)  animation(armor))
("seat_human" place(seat3) bone(seat03) door(emit5)  animation(armor))
("seat_human" place(seat4) bone(seat04) door(emit6)  animation(armor1))

; 2026-12-05 vehloads2, owner: "For weapon loads adjust german mg ammo, fix the defects. Look at GoH and mace for the other ammo loads you did not find a source on. Otherwise make an educated guess." (vehloads2 header): MG on board 5850 (box + loaded in the weapons; MG AP belt 40 %); [H] Tiger II: 5850 rounds of 7.92 mm (Jentz and Doyle 1997 via Wikipedia; Quartermaster Section); GoH 4800
{extender "inventory"
	{box
		{item "bullet88 gerl apcbc" 40}
		{item "bullet88 gerl fg" 40}
		{item "bullet88 gerl heat" 5}
		{item "mg42" filled {user "mgun"}}
		{item "ammo mg_mauser belt" 3200}	; 2026-12-05 vehloads2: was 3550; earlier: 2026-12-04 owner: "use actual sources for where AP was given out" [H2] D5 9. Pz.Div. 1941-42, 40 %: 2300 AP below, was 5850
		{item "ammo mg_mauser belt ap" 2350}	; 2026-12-05 vehloads2: was 2300
	}
}
{Weaponry
	("restore_ik_time")
	{place "gun"
		{RestoreIKAfterAim}
		{weapon "88mm_kwk43" filling "ammo bullet88 gerl apcbc" 1}
		("abm_medium")
	}
	{place "mgun"
		{type "mgun_aa"}
		{gunner "gunner2"}
		{charger "gunner2"}
		{LinkBone "mgun_rot"}
		{LinkAnimation "off"}
		("abm_mgun")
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

{mass 69800}
{Chassis
	("tank_trace" fx("tracks_big") step(0.47) len(0.8))
	{Locomotion ("locomotion")
		{MaxSpeed 27.67}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 27.67 km/h = 2/3 x real 41.5 km/h [H1]; was {MaxSpeed 41.5} (set 2026-12-04 from {MaxSpeed	24})
		{maxSpeedAtMaxTurn 2.5}
		{StartTime 25.3}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 10 hp/t (700 hp [H], 69.8 t [H]): pull in top gear = 0.75 x P / (m x 0.73 x V real 41.5 km/h, middle of the top gear) = 0.67 m/s2, less rolling 0.037 x g [E]; StartTime = game top / (pull - rolling); was {StartTime	75}
		{TurnTime	35}
		{TurnStart  2}
		{BrakeTime  3.0}
		{StopTime 4.0}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 21.2 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from pz6bh.def, pz6bh_ss.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.037 x g [E] (class figure 0.05 lowered to 75 percent of the power at the real top speed) = 0.36 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime   4.0}
		{TurnRadius 11}
		{TurnStop   1}
		{Gears 0.063 0.137 0.202 0.46 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of Maybach Olvar OG 40 12 16 B (olvar_tiger2), 8 forward [E]: real 2.6 3.9 5.7 8.4 12.9 19.1 27.9 41.5 km/h, share of top; 8 gears, engine takes 5: 1st, top and 3 spread between; game per gear = share x MaxSpeed (2/3 x real); was {Gears      0.1 0.18 0.28 1.0}
		{RearGears 0.123 0.183 0.27 0.4}	; 2026-12-12 speedset (owner: "Manuals and IL-2"): sourced reverse at the full real speed (forward stays 2/3), olvar_tiger2, 4 gears [H1] IL-2 sheet (game studio) Tiger I shares: 3.7 5.5 8.1 12.0 at 45 top, Tiger II box assumed alike: real 3.4 5.1 7.5 11.1 km/h at real top 41.5 km/h = game 3.4 5.1 7.5 11.1 km/h (was 2.4 3.7 5.3 7.8), share = real / MaxSpeed 27.67; was {RearGears 0.087 0.134 0.192 0.282} ; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), olvar_tiger2, 4 gears [E]: real 2.4 3.7 5.3 7.8 km/h (old share x real top 41.5 km/h) = game 2.4 3.7 5.3 7.8 km/h, share = real / MaxSpeed 27.67; was {RearGears 0.058 0.089 0.128 0.188} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of olvar_tiger2, 4 gears [E]: real 2.4 3.7 5.3 7.8 km/h as share of the top forward speed; was {RearGears  0.1 0.2}
		{MaxSlope 35}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 35 deg [H] (70 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		(mod "as64_enhanced" {Power 700} {RollingResistance 0.037} {DriveGears 0.063 0.094 0.137 0.202 0.311 0.46 0.672 1} {DriveBrakeTime 2.24})	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 700 hp [H] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 700 hp x 2/3 = 466.667, the speed scale); RollingResistance 0.037 x g = the 2026-12-04 physical StopTime 21.2 s as rolling drag ((MaxSpeed 27.67 / 3.6) / 21.2 / g); Gears = the whole olvar_tiger2 box, 8 gears, real km/h / real top 41.5 (Classic keeps {Gears 0.063 0.137 0.202 0.46 1}); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2.24 s = MaxSpeed 27.67 km/h / 3.6 / (0.35 x g), fallback rule 0.35 g tracked (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 3 (outside this list; Classic keeps it); {DriveMass 69800} dropped: the entity {mass} is now that weight (brief 4), was: {DriveMass 69800}
	}
	{FuelBag
		{volume 860 }
		{rate	72 } ;liter per km
		{remain 860 }
		{fuel "fuel"}
	}
	{speed {Normal 27.67} {Fast 27.67}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 41.5 km/h); was {speed {Normal 41.5} {Fast 41.5}} (set 2026-12-04 from {speed {Normal 24} {Slow 24}})
}

{Extension "pz6bh.mdl"}

{bone "turret"
	{speed 0.002}
}
{bone "gun_rot"
	{speed 0.0005}
}


; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/tank_light/ss-d/ss-ki_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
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
	; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0598 estimated real thickness, blast immunity is the able line above (owner 2026-12-10 "These should be estimated thickneses but be immune to blast damages", MINECLEAR.md) [I]. Was: 800
	{thickness 15}
}
{volume "fork1"
	{able clear {bullet} {select} {contact_ground} {touch} {contact}}
	; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0598 estimated real thickness, blast immunity is the able line above (owner 2026-12-10 "These should be estimated thickneses but be immune to blast damages", MINECLEAR.md) [I]. Was: 800
	{thickness 15}
}
; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0598 fork2 had no def block (blast target at 0 mm); same able line as fork, estimated 10 (MINECLEAR.md) [I]. Was: no block
{volume "fork2"
	{able clear {bullet} {select} {contact_ground} {touch} {contact}}
	{thickness 10}
}
; 2026-12-11 owner: "Fix all of the model issues by established rules, reference to the mesh shape, and reference to goh": W0598 fork3 had no def block (blast target at 0 mm); same able line as fork, estimated 10 (MINECLEAR.md) [I]. Was: no block
{volume "fork3"
	{able clear {bullet} {select} {contact_ground} {touch} {contact}}
	{thickness 10}
}
; --- end Godny hitbox armor ---
;("vol_body_part_lower" name(body6))	; 2026-12-03 (owner: "get all the entities done"): dead line, the model (ss-d.mdl) has no volume "body6"; commented out, was active
("armor_spa_light" armor(0 0))	; 2026-11-30 (owner: "77.8 yes", SS-Ki split; slots follow the re-tagged .vol faces; riveted hull, MACE cast mark not copied): area 0, own plates read (eGameEntityArmor.cpp:135); was armor(25 15)
; 2026-12-11 owner: "8 if the face is enclosed by other polygons then engines should just be some realistic number": the engine box is interior (no face shows in any of the six armorview views), so it reads an engine figure, not hull plates: 10 on every face (inner engine faces 10, BALANCE wave 18b) [I]. Was: 20 on every face (class tank_unarmed.ext spa engine area)
("armor_engine" t(10))
; 2026-12-11 owner: "1 move": no main gun (flame throwers and MGs only), so no breech box to hit: gun_breech is no target and clear (robz_breech_none, BREECH.md step 6) [I]. Was: 0.5 m box at the model origin, read 15 / 25
("robz_breech_none")
("shield" args 10)

{extender "inventory"
	{box
		{item "tank_balloon" filled}
		{item "ammo type97_mag" 1600}
	}
}

("crew_4_human")
; 2026-12-31 owner: "Some vehicles have incorrect amount of seats in general. Especially tanks. Check them historically":
;   real crew 5: driver, commander, 3 weapon/engineer crew (roles estimated) [sourced]; seat gunner2 added last (inside, not visible), so a card with fewer men leaves it empty. Was: 4 seats
("crew_human" place(gunner2) door1(emit1) door2(emit2) visor(main))
{tag "robz_gunner2_inside"}	; read by tank/general_scripts_defines.inc: this man sits inside, no hatch mode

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
		{Rotate}	; 2026-12-25 owner: "Fix those guns": flamethrower that points ahead: past its arc the crew turns the vehicle; the line was missing. The others point to the sides and stay without it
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

{mass 13000}	; 2026-12-16 brief 4 (owner: entity mass = the real weight, both modes, N-820): 13000 kg = 13 t, the real weight (loco.report.tsv, the wave 23 speedset's sources; the drive model's DriveMass), for ss-ki.def, ss-ki_single.def; was: {mass 23000}
{Chassis
	("tank_trace" fx("tracks_mid") step(0.52) len(0.2))
	{Locomotion ("locomotion")
		{MaxSpeed 24.67}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 24.67 km/h = 2/3 x real 37 km/h [H1]; was {MaxSpeed 37} (set 2026-12-04 from {maxspeed   18})
		{maxSpeedAtMaxTurn 6}
		{StartTime 22.3}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 11.2 hp/t (145 hp [H], 13 t [H]): pull in top gear = 0.75 x P / (m x 0.8 x V real 37 km/h, middle of the top gear) = 0.76 m/s2, less rolling 0.046 x g [E]; StartTime = game top / (pull - rolling); was {StartTime  15}
		{TurnTime   15}
		{TurnStart  2}
		{TurnRadius 8}
		{TurnStop   1}
		{BrakeTime  1.5}
		{StopTime 2.5}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 15.2 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from ss-ki.def, ss-ki_single.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.046 x g [E] (class figure 0.05 lowered to 75 percent of the power at the real top speed) = 0.45 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime   2.5}
		{Gears 0.075 0.15 0.329 0.6 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of Type 97 Chi-Ha 4F1R high-low range 8F2R (chiha_4x2), 5 forward [E]: real 2.9 5.7 12.5 22.8 38 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real); was {Gears   0.4 1}
		{RearGears 0.225}	; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), chiha_4x2, 1 gear [E]: real 5.6 km/h (old share x real top 37 km/h) = game 5.6 km/h, share = real / MaxSpeed 24.67; was {RearGears 0.15} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of chiha_4x2, 1 gear [E]: real 5.7 km/h as share of the top forward speed; was {RearGears  0.3}
		{MaxSlope 30}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 30 deg [E], fully tracked class figure (60 percent), no figure for this vehicle; the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		{Power 145} {RollingResistance 0.046} {DriveGears 0.077 0.154 0.338 0.616 1.027} {DriveBrakeTime 2}	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 145 hp [E] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 145 hp x 2/3 = 96.667, the speed scale); RollingResistance 0.046 x g = the 2026-12-04 physical StopTime 15.2 s as rolling drag ((MaxSpeed 24.67 / 3.6) / 15.2 / g); Gears = the whole chiha_4x2 box, 5 gears, real km/h / real top 37 (governed: last gear 38 km/h above the top), 1 added low gear(s) kept (Classic keeps {Gears 0.075 0.15 0.329 0.6 1}); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2 s = MaxSpeed 24.67 km/h / 3.6 / (0.35 x g), fallback rule 0.35 g tracked (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 1.5 (outside this list; Classic keeps it); {DriveMass 13000} dropped: the entity {mass} is now that weight (brief 4), was: {DriveMass 13000}
	}
	{FuelBag
		{volume 390 }
		{rate	 20 }
		{remain 390 }
		{fuel "fuel"}
	}
	{speed {Normal 24.67} {Fast 24.67}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 37 km/h); was {speed {Normal 37} {Fast 37}} (set 2026-12-04 from {speed {Normal 18} {Slow 18}})
}
; 2026-12-11 owner: "6 add them": Type 97 (hull, right) mgun barrel volume (new in the model), MG barrel 6 mm (ANSWERS.md A6; precedent DP / Maxim 6, BALANCE barrel rule) [E]. Was: none
{volume "mgun" {thickness 6}}
; 2026-12-11 owner: "6 add them": Type 97 (hull, right) mgun1 barrel volume (new in the model), MG barrel 6 mm (ANSWERS.md A6; precedent DP / Maxim 6, BALANCE barrel rule) [E]. Was: none
{volume "mgun1" {thickness 6}}
{Extension "ss-d.mdl"}
; 2026-12-23 owner: "some units only have a gun as a secondary slot weapon": view along the side
; machine gun. No seat names it, so it is on whenever a man is aboard. Was: nobody looked to that side
{sensor
	{visor "side" {bone "foresight4"} {vision "tank_back"}}
}

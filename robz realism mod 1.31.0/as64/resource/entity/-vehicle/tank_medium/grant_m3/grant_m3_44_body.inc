; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/tank_medium/grant_m3/grant_m3_44_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
; grant_m3_44_body.inc: copy of grant_m3_body.inc for the 1944 and 1945 sets only (year split 2026-12-30, owner: "Check shells by year for every unit and split where needed").
; M61 APC-HE in place of M72 AP for the 75 mm gun.
; Keep the rest of this file the same as grant_m3_body.inc.
(include "/properties/tank.ext")
(include "/properties/selection/robz_selbox_vehicle_xy.inc" tex("robz_selbox_l4w3.ebm") sx(0.3135) sy(0.6032) ox(-1) oy(-2.4))	; 2026-12-04 selbox (owner: "bren tripod is off center but otherwise looks good"): line shared by grant_m3 grant_m3r, hull 6.30 x 2.92 m [I] from the model, box 7.60 x 3.95 m, class l4w3, centre -0.05 m fore, centre -0.12 m along model Y; was (include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l4w3.ebm") sx(0.3135) sy(0.6032) ox(-1)) earlier: 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by grant_m3 grant_m3r, hull 6.30 x 2.92 m [I] from the model, box 7.60 x 3.95 m, class l4w3, centre -0.05 m fore; was (include "/properties/selection/vehicle.inc" scale(1.2))
{props "medium" "-turret" "turret_rotator" "vision_vehicle_high" "muzzle_medium"}

{extender "enumerator"}

; 2026-12-11 owner: "1 move": breech box 0.50 x 0.35 x 0.35 m by the calibre norm of BREECH.md (75 mm); read by the gun_breech block of new_components (tank_unarmed.ext), so it stands before the class macro [I]. Was: {Box 10 10 10}
(define "robz_breech_box" {Box 10 7 7})
("armor_medium_custom" turret(0 0 0 0) body(0 0 0 0) body2(0 0 0 0) body3(0 0 0 0) body4(0 0 0 0) body5(0 0 0 0))	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): sides 0, own plates read (eGameEntityArmor.cpp:135); was turret(76 51 51 32) body(51 38 38 51) body2(51 38 38 25) body3(51 38 38 25) body4(38 38 38 25) body5(51 38 38 25)
; 2026-12-11 owner: "No game test" / "1 move": gun_breech moved from the model origin (1.76 m under the gun) to the breech of the main gun, the 75 mm in the hull sponson (the 37 mm turret gun has no breech box; one gun_breech part per tank): elevating bone gun_rot, on the bore axis, box centre -0.25 m from the trunnion (box front face at the trunnion or the rear of the breech mesh), measured with breech.js, recipe BREECH.md [I]. Was: bone additional_components/gun_breech at the model origin
{volume "gun_breech" {Bone "gun_rot"} {Position 5 -0.3 0.09}}
; 2026-12-11 owner: "8 if the face is enclosed by other polygons then engines should just be some realistic number": the engine box lies inside the hull (interior on the armour sheet: enclosed by the hull plates on every side), so the shell meets the hull plate first; the engine reads a realistic engine figure, not the hull figure again, 10 on tanks per ANSWERS.md A8 [I]. Was: ("armor_engine"  t(40 38 38 25))
("armor_engine"  t(10 10 10 10))
; 2026-12-11 owner: "3 give value": gun_breech read 0 (area gun 0 in grant_m3.def and grant_m3r.def, no own slot); it gets the main gun figure, 26 as the 75 mm barrel (own gun line of both defs), like m3grant [I]. Was: 0
{volume "gun_breech" {thickness 26}}
{volume "mgun01" {thickness 6}}	; 2026-12-11 owner: "6 add them": new coaxial MG barrel volume (in the .mdl), 6 = MG barrel 6 mm (ANSWERS.md A6) [E]. Was: none
{volume "mgun" {thickness 6}}	; 2026-12-11 owner: "6 add them": new cupola MG barrel volume (in the .mdl), 6 = MG barrel 6 mm (ANSWERS.md A6) [E]. Was: none
("armor_mantlet" t(38.1))	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): 75 mm sponson gun shield, [G] Gates of Hell m3_lee.ext:87 (barrel11 38.1); was 76
; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): the mantlet has a plate behind it (sponson front 38.1), so it is part of the gun
;   (owner 2026-11-29: "move the mantlet to gun group , remove it from the spalling"): "-turret" drops the turret tag,
;   "mantlet_gun" sends a pierce to the gun rows only (tank.inc); was: counted as turret or as nothing
; 2026-12-06 (owner: "move the mantlet to gun group , remove it from the spalling"): tags now one string per tag (1 block in this file); was one string, whose "-" word the engine ignores (eTags.cpp:103-120), so the volume kept its turret tag
{volume "mantlet" {tags "-turret" "mantlet_gun"}}
("us_3x_sight")

; --- Godny hitbox armor (ported from GodnyMod: grant_m3.def) ---
{volume "body1"	;нижняя часть корпуса
	{component "body"}
	{tags "body"}
	{thickness 38.1	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): lower hull side, [G] Gates of Hell m3_lee.ext:22; base, own value now read on left, right; was read left 38 (area body), right 38 (area body)
		{front	44.1}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): cast nose (transmission cover), [G] Gates of Hell m3_lee.ext:23; cast: nominal 50.8 mm x 0.8679 = 44.1; was own 50.8, read 51 (area body)
		;	{rear	38.1}
		{top	22}	;крыша ходовой голая около орудийного спонсона	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): top of the lower hull, [G] Gates of Hell m3_lee.ext:24; was own 25.4, read 51 (area body)
		{bottom	25}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): belly, [G] Gates of Hell m3_lee.ext:26; was own 12.7, read 51 (area body)
	}
}
{volume "body2"	;правая верхняя часть корпуса со спонсоном
	{component "body"}
	{tags "body"}
	{able {holed}}
	{thickness 38.1	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): sponson side (body3), [G] Gates of Hell m3_lee.ext:36; base, own value now read on right; was read right 38 (area body)
		;	{front	38.1}
		;	{rear	38.1}
		{top	12.7}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): superstructure roof, [G] Gates of Hell m3_lee.ext:37; own value now read; was own 12.7, read 51 (area body)
		{bottom	25}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): sponson floor, [G] Gates of Hell m3_lee.ext:38; was own 12.7, read 51 (area body)
		{left	0.1}	;стык body2 и body3	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): inner face (joint inside the hull), 0.1; own value now read; was own 0.1, read 38 (area body)
	}
}
{volume "body3"	;левая верхняя часть корпуса
	{component "body"}
	{tags "body"}
	{thickness 38.1	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): superstructure side, [G] Gates of Hell m3_lee.ext:30; base, own value now read on left; was read left 38 (area body)
		{front	50.8}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): upper front plate (body4 front), [G] Gates of Hell m3_lee.ext:43; own value now read; was own 50.8, read 51 (area body)
		;	{rear	38.1}
		{top	12.7}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): superstructure roof, [G] Gates of Hell m3_lee.ext:31; own value now read; was own 12.7, read 51 (area body)
		{bottom	25}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): sponson floor, [G] Gates of Hell m3_lee.ext:32; was own 12.7, read 51 (area body)
		{right	0.1}	;стык body2 и body3	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): inner face (joint inside the hull), 0.1; own value now read; was own 0.1, read 38 (area body)
	}
}
{volume "body4"	;передняя нижняя часть мехвода
	{component "body"}
	{tags "body"}
	{thickness 38.1	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): driver glacis (body5), [G] Gates of Hell m3_lee.ext:48; base, own value now read on left, right, top; was read left 38 (area body), right 38 (area body), top 51 (area body)
		;	{front	38.1}	;гласис
		{rear	0.1}	;стык body3 и body4	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): inner face (joint inside the hull), 0.1; own value now read; was own 0.1, read 38 (area body)
		{bottom	0.1}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): inner face (joint inside the hull), 0.1; was own 8, read 51 (area body)
	}
}
{volume "body5"	;моторное верх
	{component "body"}
	{tags "body"}
	{thickness 38.1	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): engine compartment side (engine2), [G] Gates of Hell m3_lee.ext:58; base, own value now read on left, right; was read left 38 (area body), right 38 (area body)
		{front	0.1}	;стык body2 и body5	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): inner face (joint inside the hull), 0.1; own value now read; was own 0.1, read 51 (area body)
		;	{rear	38.1}
		{top	12.7}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): engine deck, [G] Gates of Hell m3_lee.ext:60; own value now read; was own 12.7, read 51 (area body)
		{bottom	25}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): engine sponson floor (as body2 floor), [G] Gates of Hell m3_lee.ext:32; was own 12.7, read 51 (area body)
	}
}
{volume "turret"
	{component "turret"}
	{tags "turret"}
	{thickness 44.1	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): cast 37 mm turret side, rear and front, [G] Gates of Hell m3_lee.ext:71; cast: nominal 50.8 mm x 0.8679 = 44.1; base; was 38.1
		{front	44.1}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): cast 37 mm turret side, rear and front, [G] Gates of Hell m3_lee.ext:71; cast: nominal 50.8 mm x 0.8679 = 44.1; was own 50.8, read 76 (area turret)
		;	{rear	38.1}
		{top	18.3}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): cast turret roof and cupola, [G] Gates of Hell m3_lee.ext:72; cast: nominal 22.2 mm x 0.8221 = 18.3; was own 25.4, read 32 (area turret)
		{bottom	44.1}	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): turret floor at the ring, [G] Gates of Hell m3_lee.ext:71; cast: nominal 50.8 mm x 0.8679 = 44.1; was own 12.7, read 32 (area turret)
		{right	32.3}	;наклонный лоб/маска орудия	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): cast turret front slope at the gun (turret2 front), [G] Gates of Hell m3_lee.ext:77; cast: nominal 38.1 mm x 0.8476 = 32.3; was own 38.1, read 51 (area turret)
	}
}
{Volume "mantlet"
	{tags "gun"}
	{component "gun"}
	; 2026-12-03 (owner: "get all the entities done"): old own mantlet thickness (thickness 38.1 rear 15 top 12.7 bottom 12.7) never read: the class area mantlet gives every slot (38.1); turned into a comment, was a live line
	;{thickness 38.1
		;;	{front	38.1}
		;{rear	15}	;орудие дает небольшую броню
		;{top	12.7}
		;{bottom	12.7}
	;}
}
{Volume "hole_bod"	;дырка под орудие
	{able clear {hole}}
	{component "body"}
}
; 2026-12-03 (owner: "get all the entities done"): old own engine lines (thickness 10) never read: the class area engine gives every slot (40/25/38); turned into a comment, was a live line
;{volume "engine"
	;{thickness 10}
;}
; --- end Godny hitbox armor ---
("crew_inside_left")
("crew_human" place(gunner)		door1(emit1) door2(emit2) visor(main))
("crew_human" place(driver)		door1(emit1) door2(emit2) visor(driver))
; 2026-12-23 owner: "whatever is realistic for those handlings": on the M3 the commander fired the cupola machine gun from
;   inside, the 37 mm and the gun beside it had their own gunner. Seat gunner2 is that gunner: inside, no open hatch.
;   Was: four men, the commander on all three turret guns with the 37 mm telescope, the loader with the cupola view.
("crew_human" place(charger)	door1(emit1) door2(emit2) visor(main))
("crew_human" place(commander)	door1(emit1) door2(emit2) visor(mgun))
("crew_human" place(gunner2)	door1(emit1) door2(emit2) visor(main-l))
; 2026-12-31 owner: "Some vehicles have incorrect amount of seats in general. Especially tanks. Check them historically":
;   real crew 7: commander, 37 mm gunner, 37 mm loader, 75 mm gunner, 75 mm loader, driver, radio operator [sourced]; seats gunner1, gunner3 added last (inside, not visible), so a card with fewer men leaves it empty. Was: 5 seats
("crew_human" place(gunner1) door1(emit1) door2(emit2) visor(main))
("crew_human" place(gunner3) door1(emit1) door2(emit2) visor(main))
{tag "robz_gunner2_inside"}	; read by tank/general_scripts_defines.inc: no hatch mode, a bullet hit does not stop the cupola gun

{sensor
	; 2026-12-23 owner: "Make sure all the vehicles have the correct robz sight macros as well": the 75 mm (main) and the 37 mm (main-l) both have
	; the 3 x telescope now. Was tank_main-m and tank_main-l, which replaced the us_3x_sight called above. Driver and 75 mm points were swapped:
	; visor1 sits on the 75 mm, visor2 on the hull
	{visor "driver"
		{vision "tank_driver"}
		{bone "visor2"}
	}
	{visor "main"
		{vision "tank_main_us_3x"}
		{bone "visor1"}
	}
	{visor "main-l"
		{vision "tank_main_us_3x"}
		{bone "visor3"}
	}
	{visor "mgun"
		{vision "vehicle_top_mgun"}
		{bone "visor4"}
	}
}

{boarder
	{anm "left"
		{forward	{begin	"board_tank_left"}}
		{reverse 	{end	"emit_tank_2_hold"}}
	}
	{anm "right"
		{forward	{begin	"board_tank_right"}}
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

("seat_human" place(seat1) bone(seat01) door(emit3)  animation(armor1))
("seat_human" place(seat2) bone(seat02) door(emit4)  animation(armor))
("seat_human" place(seat3) bone(seat03) door(emit5)  animation(armor))
("seat_human" place(seat4) bone(seat04) door(emit6)  animation(armor1))

{extender "inventory"
	{box
		{item "ammo bullet75 us eng apcbc" 50}	; 2026-12-30 owner: "Check shells by year for every unit and split where needed". Was: "ammo bullet75 us ap" 50
		{item "ammo bullet75 us fg" 27}
		{item "bullet37 us ap" 30}
		{item "bullet37 us fg" 27}
		{item "ammo springfield_belt" 2100}	; 2026-12-04 owner: "use actual sources for where AP was given out" [H] D1 USMC Weapons 1942, 13 %: 300 AP below, was 2400
		{item "ammo springfield_belt ap" 300}
	}
}
{Weaponry
	("restore_ik_time")
	{place "gun"
		{RestoreIKAfterAim}
		{weapon "75mm_m3" filling "ammo bullet75 us eng apcbc" 1}
		("abm_stabilized")
	}
	{place "gun2"
		{type "secondary_main"}
		{weapon "37mm_m5" filling "bullet37 us ap" 1}
		{foresight "foresight2"}
		{gunner "gunner2"}	; 2026-12-23 owner: "whatever is realistic for those handlings": the 37 mm gunner, was commander
		{charger "gunner2"}
		("abm_stabilized")
		{basic}
	}
	{place "mgun"
		{type "mgun_aa"}
		{weapon "browning_m19" filled}
		{foresight "foresight3"}
		{gunner "commander"}
		{charger "commander"}	; 2026-12-23 owner: "whatever is realistic for those handlings": was the loader of the 75 mm
		("abm_mgun")
		{basic}
	}
	{place "mgun2"
		{type "mgun_coaxial"}
		{weapon "browning_m19_optic" filled}
		{foresight "foresight5"}
		{gunner "gunner2"}	; 2026-12-23 owner: "whatever is realistic for those handlings": the 37 mm gunner, was commander
		{charger "gunner2"}
		("abm_mgun")
	}
	{place "mgun1"
		{type "mgun_hull"}
		{weapon "browning_m19" filled}
		{foresight "foresight4"}
		{gunner "driver"}
		{charger "driver"}
		("abm_mgun")
	}
}

{mass 28600}
{Chassis
	("tank_trace" fx("tracks_sm") step(0.3) len(0.65))
	{Locomotion ("locomotion")
		{MaxSpeed 26}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 26 km/h = 2/3 x real 39 km/h [H]; was {MaxSpeed 39} (set 2026-12-04 from {maxspeed   26})
		{maxSpeedAtMaxTurn 5}
		{StartTime 17}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 14.7 hp/t (400 hp [H], 27.2 t [H]): pull in top gear = 0.75 x P / (m x 0.83 x V real 39 km/h, middle of the top gear) = 0.92 m/s2, less rolling 0.05 x g [E]; StartTime = game top / (pull - rolling); was {StartTime  40}
		{TurnTime   19}
		{TurnStart  1.8}
		{TurnRadius 10}
		{TurnStop   0.8}
		{BrakeTime  1.5}
		{StopTime 2.5}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 14.7 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from grant_m3.def, grant_m3r.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.05 x g [E] = 0.49 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime   2.5}
		{Gears 0.098 0.236 0.41 0.657 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of Spicer synchromesh 5F 1R M3/M4 medium family (m4_synchro), 5 forward [H]: real 4.1 9.9 17.2 27.6 42 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real); was {Gears   0.1 0.2 0.3 1}
		{RearGears 0.194}	; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), m4_synchro, 1 gear [H]: real 5 km/h (old share x real top 39 km/h) = game 5 km/h, share = real / MaxSpeed 26; was {RearGears 0.129} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of m4_synchro, 1 gear [H]: real 5.4 km/h as share of the top forward speed; was {RearGears  0.3}
		{MaxSlope 31}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 31 deg [H] (60.1 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		{Power 400} {DriveMass 27200} {RollingResistance 0.05} {DriveGears 0.105 0.254 0.441 0.708 1.077} {DriveBrakeTime 2.1}	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 400 hp [H] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 400 hp x 2/3 = 266.667, the speed scale); DriveMass 27200 kg = 27.2 t (loco.report; the entity {mass} 28600 stays for the physics); RollingResistance 0.05 x g = the 2026-12-04 physical StopTime 14.7 s as rolling drag ((MaxSpeed 26 / 3.6) / 14.7 / g); Gears = the whole m4_synchro box, 5 gears, real km/h / real top 39 (governed: last gear 42 km/h above the top) (Classic keeps {Gears 0.098 0.236 0.41 0.657 1}); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2.1 s = MaxSpeed 26 km/h / 3.6 / (0.35 x g), fallback rule 0.35 g tracked (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 1.5 (outside this list; Classic keeps it)
	}
	{FuelBag
		{volume 660 }
		{rate	33 }
		{remain 660 }
		{fuel "fuel"}
	}
	{speed {Normal 26} {Fast 26}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 39 km/h); was {speed {Normal 39} {Fast 39}} (set 2026-12-04 from {speed {Normal 26} {Slow 26}})
}

{Extension "grant_m3.mdl"}

{bone "turret"
	{speed 0.003}
}
{bone "gun2_rot"
	{limits -9 9}
	{speed 0.001}
}
{bone "gun_rot1"	; sponson traverse (Godny model)
	{limits -15 15}
	{speed 0.001}
}
{bone "gun_rot"	; sponson elevation (Godny model)
	{limits -20 9}
	{speed 0.001}
}
{bone "mgun"
	{limits 10}
}


; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/tank_medium/jagdpanther/jagdpanther_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
(include "/properties/robz/volumes.inc")
(include "/properties/tank.ext")
(include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l4w3.ebm") sx(0.3437) sy(0.6389) ox(-1.8))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by jagdpanther_ss jagdpanther, hull 6.71 x 3.27 m [I] from the model, box 8.05 x 4.33 m, class l4w3, centre -0.09 m fore; was (include "/properties/selection/vehicle.inc" scale(1.2))
{collider "tank.heavy"}
{props "heavy" "-turret" "vision_vehicle_high" "muzzle_large_sides" "vehicle_camo_2var2"}

{extender "enumerator"
	{digit_folder "ger2"}
}

; --- Godny hitbox armor (ported from GodnyMod: jagdpanther.def) ---
{volume "body1"	;нижн€€ часть корпуса
	{tags "body"}
	{component "body"}
	{thickness 40	;нижний борт 40мм
		{front	80}	;влд ; 2026-12-03 (owner 110.3: "yes"): own front 80 now read (body area front 0); reading unchanged 80
		;	{rear	40}
		{top	0.1}	;внутренн€€ стенка
		; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): body1 bottom = belly, 25 [G] jagdpanther.ext:43 (front hull; rear belly 16 at :63 shares this slot); was 30 (hidden, read 25)
		{bottom	25}
		; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): body1 right = lower glacis, 50 [G] jagdpanther.ext:40 (body1 front "Lower Nose"); was 60 (hidden by the macro, read 50)
		{right	50}	;нлд
	}
}
{volume "body2"	;верхн€€ часть корпуса - рубка
	{tags "body"}
	{component "body"}
	{able {holed}}
	{thickness 50
		{front	80} ; 2026-12-03 (owner 110.3: "yes"): own front 80 now read (body area front 0); reading unchanged 80
		{rear	40}
		{top	25}
		{bottom	17}
		{right	10}	;внутренн€€ стенка мто
	}
}
{volume "body3"	;моторное верх
	{tags "body"}
	{component "body"}
	{thickness 50
		; 2026-12-03 (owner: "get all the entities done"): old own body3 front 10 never read: the class area line of this def gives this slot 80 (the area figure is the one with the source); turned into a comment, was a live line
		{front	0.1}	;внутренн€€ стенка ; 2026-12-03 (owner 110.3: "yes"): inner face (engine deck box front against the casemate rear wall, covered by body2 over its whole area in the model) 0.1; read 80 before (body area front); was a comment (old own 10)
		{rear	40}
		; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): body3 top = engine deck roof, 25 [G] jagdpanther.ext:69; was 17 (hidden, read 25)
		{top	25}
		{bottom	17}
	}
}
("vol_body_hole_only" name(hole_man))
; 2026-12-03 (owner: "get all the entities done"): old own mantlet lines (thickness 100 rear 15) never read: the class area mantlet gives every slot (120); turned into a comment, was a live line
;{volume "mantlet"
	;{thickness 100
		;;	{front	100}
		;{rear	15}	;орудие дает небольшую броню
	;}
;}
; 2026-12-03 (owner: "get all the entities done"): old own engine lines (thickness 10) never read: the class area engine gives every slot (30); turned into a comment, was a live line
;{volume "engine"
	;{thickness 10}
;}
; 2026-11-29 wave8 boxes (owner: "if they can stop an he shell or affect pen keep them"): new volumes "detail1" (left, 3 runs) and "detail2"
;   (right, 2 runs), boxes on the body bone added to jagdpanther.mdl: the spare tracks on the sloped rear hull sides.
;   Gates of Hell jagdpanther.ext:11-12 ("shield_track" args "shield1" / "shield2" 20), shield_track = CastSteel 0.5, so
;   20 x 0.5 = 10 (as stug3g detail7). Not named shield*: the ("shield" args 5) area below would make them read 5;
;   names in the tank.inc pierce list; was: no volume
{volume "detail1" {thickness 10}}
{volume "detail2" {thickness 10}}
; --- end Godny hitbox armor ---
; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): side and top args 0 so the own {thickness} slots above are used (eGameEntityArmor.cpp:135); body1 lower side 40 [G] :39, body2 casemate side 50 [G] :47, body2 roof 25 [G] :56, body3 side 50 [G] :67; was armor(80 50 40 25)
; 2026-12-11 owner: "do as you think for these" (coordinator, changes-14-w2.md question 1) / "1 move": breech box 0.5 x 0.35 x 0.35 m (bore along the
;   bone z axis) by the calibre norm of BREECH.md (88 mm Pak 43), here before the class macro: this inc reads tank.ext
;   again, so a define in jagdpanther.def / jagdpanther_ss.def was reset and had no effect [I]. Was: macro {Box 10 10 10}
(define "robz_breech_box" {Box 7 7 10})
("armor_spa_heavy" armor(0 0 40 0)) ; 2026-12-03 (owner 110.3: "yes"): inner-face fix: body area front 0, every body volume reads its own front: body1 80 and body2 80 (outer, own lines, reading unchanged), body3 front 0.1 (inner face, model check E:/arsenal-tmp/wave22/tanks/scripts/inner.js); was armor(80 0 40 0)
; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"): mantlet, layered: mantlet 120 in front of body2 (casemate front) 80 (owner 2026-11-29: "use layered plates"); Gates of Hell base 120,
;   rolled [G] jagdpanther.ext:73-77 (its face figure 250 is not used: the plate behind takes the shell next, eBullet.cpp:696-720, :893);
;   was 250 (full-thickness rule, replaced for a mantlet with a plate behind it)
; 2026-12-11 owner: "Use sourced values"; owner: "Remember that any changed numbers still need to keep the earlier applied cast numbers": mantlet 94.7 = cast: nominal 100 mm x 0.9466 = 94.7 (Jagdpanther gun mantlet 100 mm in two sources [V], DB; A1 cast factor kept). Was: 120
("armor_mantlet" t(94.7))
; 2026-11-29 (owner: "move the mantlet to gun group , remove it from the spalling"): mantlet has a plate behind it
;   (body2 casemate front 80; model ray check E:/arsenal-tmp/wave6/mantlet/behind/), so it is part of the gun: the volume tag "mantlet_gun"
;   takes it out of the spall rows and the turret hit rows (tank.inc damage_process_bullet_hit); a pierce runs the mantlet = gun
;   branch only (damage_process_pierce); "-turret" drops a turret tag if one is set; was: counted as turret (BALANCE.md 0zq)
; 2026-12-06 (owner: "move the mantlet to gun group , remove it from the spalling"): tags now one string per tag (1 block in this file); was one string, whose "-" word the engine ignores (eTags.cpp:103-120), so the volume kept its turret tag
{volume "mantlet" {tags "-turret" "mantlet_gun"}}
; 2026-11-29 (owner: "split them", armour split; "Assume goh is right"; "Spaced plates are their own thing"): Schuerzen, own shield* volumes, 5 [G] jagdpanther.ext:7,14-23; was 10
("shield" args 5)
("ger_5x8_sight")

{extender "shield"
	{on}
}

{component "shieldl1" {tags "shield"}}
{component "shieldl2" {tags "shield"}}
{component "shieldl3" {tags "shield"}}
{component "shieldl4" {tags "shield"}}
{component "shieldl5" {tags "shield"}}
{component "shieldr1" {tags "shield"}}
{component "shieldr2" {tags "shield"}}
{component "shieldr3" {tags "shield"}}
{component "shieldr4" {tags "shield"}}
{component "shieldr5" {tags "shield"}}

("crew_4_human")
; 2026-12-31 owner: "Some vehicles have incorrect amount of seats in general. Especially tanks. Check them historically":
;   real crew 5: commander, gunner, loader, driver, radio operator [sourced]; seat gunner2 added last (inside, not visible), so a card with fewer men leaves it empty. Was: 4 seats
("crew_human" place(gunner2) door1(emit1) door2(emit2) visor(main))
{tag "robz_gunner2_inside"}	; read by tank/general_scripts_defines.inc: this man sits inside, no hatch mode

{boarder
	{anm "left"
		{forward	{begin	"board_tank_right"} {end "seat_gunner_stand"}}
		{reverse 	{end	"emit_tank_2_hold"}}
	}
	{anm "right"
		{forward	{begin	"board_tank_left"} {end "seat_gunner_stand"}}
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

{sensor
	{visor "main"
		{vision "tank_main-h"}
		{bone "gun"}
	}
}

;	("gunner_visible")

("seat_human" place(seat1) bone(seat01) door(emit5)  animation(armor1))
("seat_human" place(seat2) bone(seat02) door(emit6)  animation(armor))
("seat_human" place(seat3) bone(seat03) door(emit3)  animation(armor))
("seat_human" place(seat4) bone(seat04) door(emit4)  animation(armor1))

; 2026-12-05 vehloads, owner: "Use historical loads for the vehicles." (vehloads header): on board 57 (box + loaded in the weapons); [H] Jagdpanther: 57 rounds, MG 600 (Wikipedia)
; 2026-12-05 vehloads2, owner: "For weapon loads adjust german mg ammo, fix the defects. Look at GoH and mace for the other ammo loads you did not find a source on. Otherwise make an educated guess." (vehloads2 header): MG on board 600 (box + loaded in the weapons; MG AP belt 40 %); [H] Jagdpanther: 600 rounds of 7.92 mm (Wikipedia)
{extender "inventory"
	{box
		{item "bullet88 gerl apcbc" 24}	; 2026-12-05 vehloads, owner: "Use historical loads for the vehicles.": was 29
		{item "bullet88 gerl fg" 23}	; 2026-12-05 vehloads, owner: "Use historical loads for the vehicles.": was 27
		{item "bullet88 gerl apcr" 4}
		{item "bullet88 gerl heat" 5}
		{item "ammo mg_mauser belt" 200}	; 2026-12-05 vehloads2: was 400; earlier: 2026-12-04 owner: "use actual sources for where AP was given out" [H2] D5 9. Pz.Div. 1941-42, 40 %: 200 AP below, was 600
		{item "ammo mg_mauser belt ap" 250}	; 2026-12-05 vehloads2: was 200
	}
}
{Weaponry
	("restore_ik_time")
	{place "gun"
		{RestoreIKAfterAim}
		{weapon "88mm_pak43" filling "ammo bullet88 gerl apcbc" 1}
		; 2026-11-30 owner: "44.1 block of class" gun abm_high to abm_low_v4
		("abm_low_v4")
	}
	{place "mgun"
		{type "mgun_hull"}
		{weapon "mg34_optic" filled}
		{foresight "foresight3"}
		{gunner "driver"}
		{charger "driver"}
		("abm_mgun")
		{basic}
	}
}

{mass 45500}
{Chassis
	("tank_trace" fx("tracks_big") step(0.47) len(1.18))
	{Locomotion ("locomotion")
		{MaxSpeed 30.67}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 30.67 km/h = 2/3 x real 46 km/h [H1]; was {MaxSpeed 46} (set 2026-12-04 from {MaxSpeed   34})
		{maxSpeedAtMaxTurn 4}
		{StartTime 21.5}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 15.4 hp/t (700 hp [H], 45.5 t [H]): pull in top gear = 0.75 x P / (m x 0.76 x V real 46 km/h, middle of the top gear) = 0.89 m/s2, less rolling 0.05 x g [E]; StartTime = game top / (pull - rolling); was {StartTime  50}
		{TurnStart  1.8}
		{TurnTime   20}
		{TurnRadius 10}
		{TurnStop   1}
		{BrakeTime  2}
		{StopTime 3}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 17.4 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from jagdpanther.def, jagdpanther_ss.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.05 x g [E] = 0.49 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime   3}
		{Gears 0.075 0.145 0.236 0.518 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of ZF AK 7-200 7F 1R synchromesh (ak7200), 7 forward [E]: real 4.1 8 13 19.5 28.5 39.5 55 km/h, share of top; 7 gears, engine takes 5: 1st, top and 3 spread between; game per gear = share x MaxSpeed (2/3 x real); was {Gears   0.1 0.2 0.3 1}
		{RearGears 0.111}	; 2026-12-12 speedset (owner: "Manuals and IL-2"): sourced reverse at the full real speed (forward stays 2/3), ak7200, 1 gear [H] IL-2 sheet (game studio) Panther D: 4.1 at 55.2 top: real 3.4 km/h at real top 46 km/h = game 3.4 km/h (was 3.4), share = real / MaxSpeed 30.67; was {RearGears 0.112} ; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), ak7200, 1 gear [E]: real 3.5 km/h (old share x real top 46 km/h) = game 3.4 km/h, share = real / MaxSpeed 30.67; was {RearGears 0.075} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of ak7200, 1 gear [E]: real 4.1 km/h as share of the top forward speed; was {RearGears  0.12}
		{MaxSlope 30}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 30 deg [H1] (57.7 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		{Power 700} {RollingResistance 0.05} {DriveGears 0.089 0.174 0.283 0.424 0.62 0.859 1.196} {DriveBrakeTime 2.48}	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 700 hp [H1] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 700 hp x 2/3 = 466.667, the speed scale); RollingResistance 0.05 x g = the 2026-12-04 physical StopTime 17.4 s as rolling drag ((MaxSpeed 30.67 / 3.6) / 17.4 / g); Gears = the whole ak7200 box, 7 gears, real km/h / real top 46 (governed: last gear 55 km/h above the top) (Classic keeps {Gears 0.075 0.145 0.236 0.518 1}); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2.48 s = MaxSpeed 30.67 km/h / 3.6 / (0.35 x g), fallback rule 0.35 g tracked (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 2 (outside this list; Classic keeps it); {DriveMass 45500} dropped: the entity {mass} is now that weight (brief 4), was: {DriveMass 45500}
	}
	{FuelBag
		{volume 720}
		{rate	75}
		{remain 720}
		{fuel "fuel"}
	}
	{speed {Normal 30.67} {Fast 30.67}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 46 km/h); was {speed {Normal 46} {Fast 46}} (set 2026-12-04 from {speed {Normal 34} {Slow 34}})
}

{Extension "jagdpanther.mdl"}

{bone "gun_rot1"
	{speed 0.001}
}
{bone "turret"
	{speed 0.001}
}
{bone "mgun"
	{speed2 80}
}

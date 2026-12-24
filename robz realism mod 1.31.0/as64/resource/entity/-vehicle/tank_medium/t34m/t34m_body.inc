; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/tank_medium/t34m/t34m_body.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
(include "/properties/tank.ext")
(include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l3w3.ebm") sx(0.3079) sy(0.5714) ox(-2.8))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by t34m_single t34m, hull 5.93 x 2.85 m [I] from the model, box 7.20 x 3.88 m, class l3w3, centre -0.14 m fore; was (include "/properties/selection/vehicle.inc" scale(1.2))
{props "medium" "mine_exploder" "vision_vehicle_high" "tractor" "heavy tow"}
{tag "heavy_tow"}
{extender "enumerator"}

("armor_medium" turret(0) body(0 0 0 0))	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): body sides 0, own plates read (eGameEntityArmor.cpp:135); hull figures Gates of Hell t3476_43 (T-34 hull, the tractor has no Gates of Hell model); was body(45 45 45 20)
; 2026-12-11 owner: "8 if the face is enclosed by other polygons then engines should just be some realistic number": engine box fully inside the hull (armorview: interior, no face seen from outside), so a realistic engine figure, not the hull plate: 10 as the inner engine boxes of BALANCE.md (Panzer IV E, SU-100, captured KV-1: 10) [I]. Was: ("armor_engine"  t(45 45 45 20)) (line kept below as a comment)
("armor_engine" t(10))
;("armor_engine"  t(45 45 45 20))
; 2026-12-11 owner: "1 move": no main gun (hull DT only), so no breech box to hit; skip form of BREECH.md step 6. Was: gun_breech box at the model origin reading the gun area 25
("robz_breech_none")
{volume "mgun1" {thickness 6}}	; 2026-12-11 owner: "6 add them": new hull MG barrel volume "mgun1" (model t34m.mdl, bone mgun1), 6 = MG barrel figure of ANSWERS.md A6. Was: none
("rus_2-5x_sight")

; --- Godny hitbox armor (ported from GodnyMod: t34m.def) ---
{volume "body1"	;нижн€€ часть корпуса
	{component "body"}
	{tags "body"}
	{thickness 45
		{front	45}
		; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): rear lower rear plate 40, [G] Gates of Hell t3476_43.ext:67; was 45
		{rear	40}
		; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): top inner top under body2, not a plate 0.1, method (exit face test); was 20 (own 16)
		{top	0.1}
		{bottom	20}
	}
}
{volume "body2"	;верхн€€ часть корпуса
	{component "body"}
	{tags "body"}
	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): base upper hull side 40, [G] Gates of Hell t3476_43.ext:38; read on left, right; was left 45, right 45 (own base 45)
	{thickness 40
		{front	45}
		; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): rear inner bulkhead 10, [G] Gates of Hell t3476_43.ext:38; was 45
		{rear	10}
		; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): top hull roof 16, [G] Gates of Hell t3476_43.ext:38; was 20 (own 16)
		{top	16}
		; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): bottom inner floor of the superstructure 16, [G] Gates of Hell t3476_43.ext:38; was 20
		{bottom	16}
	}
}
{volume "body3"	;моторное верх
	{tags "body"}
	{component "body"}
	; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): base engine bay side 40, [G] Gates of Hell t3476_43.ext:75; read on left, right; was left 45, right 45 (own base 45)
	{thickness 40
		; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): front inner bulkhead 10, [G] Gates of Hell t3476_43.ext:75; was 45
		{front	10}
		; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): rear upper rear plate 40, [G] Gates of Hell t3476_43.ext:67; was 45
		{rear	40}
		; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): top engine deck 16, [G] Gates of Hell t3476_43.ext:75; was 20 (own 10)
		{top	16}	;мто
		; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): bottom inner floor of the engine bay 13, [G] Gates of Hell t3476_43.ext:75; was 20
		{bottom	13}
	}
}
{volume "engine"
	;	{thickness 10}	2026-12-03 (owner 2026-12-03: "get all the entities done, dont stop"): leftover own figure, hidden by the "engine" area (front 10 reads 45, top 10 reads 20, left 10 reads 45, right 10 reads 45, rear 10 reads 45, bottom 10 reads 20; eGameEntityArmor.cpp:135), now a comment; the figure read does not change
}
; 2026-11-30 owner: "57.2 add realistic shears and thicknesses to that and the t34m" - PT-3 roller discs: was 150 mm with no part; now 30 mm
; (estimate [I]: PT-3 weighs 4.8 t, two groups of discs, disc 1.26 m across in this model) and part roller
{volume "roller"
	{thickness 30}
	{component "roller"}
}
; 2026-11-30 owner: "57.2 add realistic shears and thicknesses to that and the t34m" - the roller part (repair 30 s [I]); tank.inc mine_exploder hides the drum while broken
{component "roller"
	{RepairTime 30}
}
; --- end Godny hitbox armor ---
{boarder
	{anm "left"
		{forward	{begin	"board_SdKfz-232_left"}}
		{reverse 	{end	"emit_tank_2_hold"}}
	}
	{anm "right"
		{forward	{begin	"board_SdKfz-232_right"}}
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
("crew_human" place(driver)	door1(emit1) door2(emit2) visor(driver))
; 2026-12-23 owner: "also add a gunner seat to the t34m": he fires the hull machine gun and
; looks through its 2.5 x sight (rus_2-5x_sight above). The driver comes first, so one man alone can still drive. The cards bring 2 men
("crew_human" place(gunner)	door1(emit1) door2(emit2) visor(main))
{sensor
	{visor "main" {bone "foresight4"}}	; on the machine gun; was visor1, which this model does not have
}
("seat_human" place(seat1) bone(seat01) door(emit3)  animation(armor1))
("seat_human" place(seat2) bone(seat02) door(emit4)  animation(armor))
("seat_human" place(seat3) bone(seat03) door(emit5)  animation(armor))
("seat_human" place(seat4) bone(seat04) door(emit6)  animation(armor1))

{extender "inventory"
	{box
		{item "ammo dt29_mag" 1980}	; 2026-12-04 owner: "use actual sources for where AP was given out" [H2] D3 Red Army cartridges 1946, 17 %: 420 AP below, was 2400
		{item "ammo dt29_mag ap" 420}
		{item "dynamite" 2}
	}
}
{Weaponry
	{place "mgun1"
		{type "mgun_hull"}
		{weapon "dt" filled}
		{foresight "foresight4"}
		{gunner "gunner"}	; 2026-12-23 was driver
		{charger "gunner"}	; 2026-12-23 was driver
		("abm_mgun")
	}
}

{mass 25500}
{Chassis
	("tank_trace" fx("tracks_mid") step(0.52) len(0.28))
	{Locomotion ("locomotion")
		{MaxSpeed 36}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 36 km/h = 2/3 x real 54 km/h [E]; was {MaxSpeed 54} (set 2026-12-04 from {maxspeed   36})
		{maxSpeedAtMaxTurn 5}
		{StartTime 20.4}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): power to weight 19.2 hp/t (500 hp [H], 26 t [E]): pull in top gear = 0.75 x P / (m x 0.73 x V real 54 km/h, middle of the top gear) = 0.98 m/s2, less rolling 0.05 x g [E]; StartTime = game top / (pull - rolling); was {StartTime	       30}
		{TurnTime	        15}
		{TurnStart        1.5}
		{BrakeTime        4}
		{StopTime 1.5}	; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it". Was: 20.4 (speedset rolling resistance rule, 2026-12-04); 1.30.10 value from t34m.def, t34m_single.def ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): rolling resistance 0.05 x g [E] = 0.49 m/s2, the engine also uses it as the coasting slow-down; StopTime = game top / it; was {StopTime         1.5}
		{TurnRadius         8}
		{TurnStop         0.7}
		{Gears 0.139 0.278 0.463 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of T-34 4F 1R sliding-mesh (t34_4sp), 4 forward [E]: real 7.5 15 25 54 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real); was {Gears      0.1 0.25 0.35 1.0}
		{RearGears 0.214}	; 2026-12-12 speedset (owner: "Manuals and IL-2"): sourced reverse at the full real speed (forward stays 2/3), t34_4sp, 1 gear [H] T-34-85 manual 1949, 4-speed: 6.90 at 48.3 top: real 7.7 km/h at real top 54 km/h = game 7.7 km/h (was 7.5), share = real / MaxSpeed 36; was {RearGears 0.209} ; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), t34_4sp, 1 gear [E]: real 7.5 km/h (old share x real top 54 km/h) = game 7.5 km/h, share = real / MaxSpeed 36; was {RearGears 0.139} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of t34_4sp, 1 gear [E]: real 7.5 km/h as share of the top forward speed; was {RearGears       0.27}
		{MaxSlope 35}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 35 deg [E] (70 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		(mod "as64_enhanced" {Power 500} {DriveMass 26000} {RollingResistance 0.05} {DriveBrakeTime 2.91})	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power = 500 hp [E] x 1, the real figure (2026-12-16 owner: "Horsepower should be full, but top speed stays the same restricted"; was 500 hp x 2/3 = 333.333, the speed scale); DriveMass 26000 kg = 26 t (loco.report; the entity {mass} 25500 stays for the physics); RollingResistance 0.05 x g = the 2026-12-04 physical StopTime 20.4 s as rolling drag ((MaxSpeed 36 / 3.6) / 20.4 / g); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 2.91 s = MaxSpeed 36 km/h / 3.6 / (0.35 x g), fallback rule 0.35 g tracked (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 4 (outside this list; Classic keeps it)
	}
	{FuelBag
		{volume 790 }
		{rate	23 }
		{remain 790 }
		{fuel "fuel"}
	}
	{speed {Normal 36} {Fast 36}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 54 km/h); was {speed {Normal 54} {Fast 54}} (set 2026-12-04 from {speed {Normal 36} {Slow 36}})
}

{Extension "t34m.mdl"}


; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/tank_heavy/churchill_mk_vii/churchill_mk_vii.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
;{game_entity
(include "/properties/tank.ext")
(include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l4w3.ebm") sx(0.3405) sy(0.673) ox(-4))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by churchill_mk_ix churchill_mk_v_cs churchill_mk_vii, hull 7.11 x 3.23 m [I] from the model, box 8.48 x 4.29 m, class l4w3, centre -0.20 m fore; was (include "/properties/selection/vehicle.inc" scale(1.2))
{collider "tank.heavy"}
{props "heavy" "turret_rotator" "vision_vehicle_maximum" "muzzle_medium"}

{extender "enumerator"}


{Volume "body1"
	{tags "body"}
	{component "body"}
}
{Volume "body2"
	{tags "body"}
	{component "body"}
}
{Volume "body3"
	{tags "body"}
	{component "body"}
}

; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): class macro sides set to 0 so the own per-slot plates below are read (eGameEntityArmor.cpp:135); own plates now in each def that includes this file; was ("armor_heavy" turret(152 95 95 20) body(152 95 51 20) body2(57 95 51 20) body3(140 95 51 25))
("armor_heavy" turret(0 0 0 0) body(0 0 0 0) body2(57 95 51 20) body3(140 95 51 25))
; 2026-11-30 (owner: "yes begin doing it", armour split; "Assume goh is right"): class macro sides set to 0 so the own per-slot plates below are read (eGameEntityArmor.cpp:135); engine plates now own in each def; was ("armor_engine"  t(10 95 51 20))
("armor_engine"  t(0 0 0 0))
("armor_mantlet" t(110))
("eng_3x_sight")

("shield" args 8)
{extender "shield"
	{on}
}

{component "shieldl1" {tags "shield"}}
{component "shieldl2" {tags "shield"}}
{component "shieldr1" {tags "shield"}}
{component "shieldr2" {tags "shield"}}



("crew_4_human")

{boarder
	{anm "left"
		{forward	{begin	"board_tank_left"} {end "pose_mgun_pz6"}}
		{reverse 	{end	"emit_tank_1_hold"}}
	}
	{anm "right"
		{forward	{begin	"board_tank_right"} {end "pose_mgun_pz6"}}
		{reverse 	{end	"emit_tank_1_hold"}}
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

("crew_human_visible" 	place(gunner2)	door1(emit1) door2(emit2) visor(main))

("seat_human" place(seat1) bone(seat01) door(emit3)  animation(armor1))
("seat_human" place(seat2) bone(seat02) door(emit4)  animation(armor))
("seat_human" place(seat3) bone(seat03) door(emit5)  animation(armor))
("seat_human" place(seat4) bone(seat04) door(emit6)  animation(armor1))

{mass 40500}
{Chassis
	("tank_trace" fx("tracks_mid") step(0.52) len(0.2))
	{Locomotion ("locomotion")
		{MaxSpeed %maxspeed}	; 2026-12-04 speed hand edit (owner: "139.1 full speed"): top speed per variant from the include line of each def (Mk VII 20.1 [H], Mk IX 22 [E], Mk V CS 24.9 [H]); was {MaxSpeed 15}
		{maxSpeedAtMaxTurn 4}
		{StartTime  %starttime}	; 2026-12-04 speed23 hand edit (owner: "Add their historical gear ratios and slope modifiers and limits as well"): per variant from the include line of each def (Mk VII, Mk IX, Mk V CS; see the line there); was {StartTime  25}
		{TurnStart  1.8}
		{TurnTime   30}
		{TurnRadius 9}
		{TurnStop   0.8}
		{BrakeTime  2}
		{StopTime   %stoptime}	; 2026-12-04 speed23 hand edit (owner: "Add their historical gear ratios and slope modifiers and limits as well"): per variant from the include line of each def (Mk VII, Mk IX, Mk V CS; see the line there); was {StopTime   3}
		{Gears 0.141 0.321 0.578 1}	; 2026-12-04 speed23 hand edit (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of Merritt-Brown H4 4F 1R, regenerative steer (mb_h4_churchill), 4 forward [E]: real 3.5 8 14.4 24.9 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real); was {Gears 0.1 0.2 0.3 1}
		{RearGears 0.087}	; 2026-12-12 speedset (owner: "Manuals and IL-2"): sourced reverse at the full real speed (forward stays 2/3), mb_h4_churchill, 1 gear [H] IL-2 sheet (game studio) Churchill IV: 1.7 at 29.3 top: real 1.3 km/h at real top 22.01 km/h = game 1.3 km/h (was 2.6), share = real / MaxSpeed 14.67; was {RearGears 0.18} ; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), mb_h4_churchill, 1 gear [E]: real 2.6 km/h (old share x real top 22.01 km/h) = game 2.6 km/h, share = real / MaxSpeed 14.67; was {RearGears  0.12} ; 2026-12-04 speed23 hand edit (owner: "Add their historical gear ratios and slope modifiers and limits as well"): reverse of mb_h4_churchill, 1 gear [E]: real 3 km/h as share of the top forward speed; was {RearGears  0.1 0.3}
		{MaxSlope 34}	; 2026-12-04 speed23 hand edit (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 34 deg [H1] (67.5 percent), the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default 30 deg
		(mod "as64_enhanced" {Power %dpower} {DriveMass %dmass} {RollingResistance %drolling} {DriveGears %dgears} {DriveBrakeTime %dbrake})	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power, DriveMass, RollingResistance and Gears per vehicle from the include line of each def (dpower, dmass, drolling, dgears); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime per vehicle from the include line of each def (dbrake): no sourced brake figure, fallback rule 0.35 g; was: BrakeTime 2 (outside this list; Classic keeps it)
	}
	{FuelBag
		{volume 680 }
		{rate	76 }
		{remain 680 }
		{fuel "fuel"}
	}
	{speed {Normal %maxspeed} {Fast %maxspeed}}	; 2026-12-04 speed hand edit (owner: "139.1 full speed"): one top speed, Slow left to the engine (0.45 x top); was {speed {Normal 10} {Slow 16}}
}

;}


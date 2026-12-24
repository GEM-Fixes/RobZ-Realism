; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/car/guzzi-sa500/guzzi-sa500.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
;SDL
(include "/properties/moto.ext")
; 2026-11-30 owner: "59.1 b": wheels (moto.ext area wheel*) 5 -> 2 mm, tyre and spoked rim [I]; same rule as car wheels
{armor {setting "wheel" {thickness 2}}}
; 2026-12-03 armour split ("bmw numbers"): area body (moto.ext setting "body", volumes body* engine*) 1 -> 1.5, as the BMW motorcycles: [G] Gates of Hell moto.ext:101 body(1.5) engine(1.5) (bmw_r71, m72); was 1 (vanilla moto.ext:160)
{armor {setting "body" {thickness 1.5}}}
(include "/properties/selection/robz_selbox_vehicle_xy.inc" tex("robz_selbox_l2w1.ebm") sx(0.1429) sy(0.2675) ox(-1.6) oy(-6.8))	; 2026-12-04 selbox (owner: "bren tripod is off center but otherwise looks good"): hull 2.38 x 0.62 m [I] from the model, box 3.37 x 1.80 m (minimum size), class l2w1, centre -0.08 m fore, centre -0.34 m along model Y; was (include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l2w1.ebm") sx(0.1429) sy(0.2675) ox(-1.6)) earlier: 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): hull 2.38 x 0.62 m [I] from the model, box 3.37 x 1.80 m (minimum size), class l2w1, centre -0.08 m fore; was (include "/properties/selection/vehicle.inc" scale(0.7))
{props "explosion_throw_crew" "turn_over" "vision_vehicle_minimum"}
{able "emit_on_attack"}
(mod "mp"
	{able "-emit_on_attack"}
)
{collider "tank.light"}
{PatherId "vehicle.small"}

{sensor
	{Visor "main"
		{vision "vehicle_main"}
		{bone "visor1"}
	}
	{Visor "crew"
		{vision "moto_crew"}
		{bone "visor2"}
	}
	(mod "mp"
		{visor "view-around"
			{vision "moto_around"}
			{bone "basis"}
		}
	)
}

{Placer
	{place "driver" {Group "driver"} {LinkBone "driver"} {visor "main"} {turnoff {sensor}{shadow}}}
	;{place "gunner" {Group "driver"} {LinkBone "gunner"}	{visor "crew"} {turnoff {sensor}{shadow}}}
	{place "passenger" {Group "driver"} {LinkBone "passenger"} {turnoff {sensor}{shadow}}}
}
{boarder
	{door "emit1"}
	{door "emit2"}
	{door "emit3"}

	{anm "driver" {forward  {end "seat_driver_moto"}}}
	{anm "gunner" {forward  {end "seat_gunner_moto"}}}
	{anm "passenger" {forward  {end "seat_passenger"}}}

	{link "emit1" "driver"    {anm "driver"} {forward putoff} {reverse puton}}
	{link "emit2" "passenger" {anm "passenger"} {forward putoff} {reverse puton}}
	{link "emit3" "gunner"	  {anm "gunner"} {forward putoff} {reverse puton}}
}

("wheel" args "wheel1")
("wheel" args "wheel2")
("wheel" args "wheel3")

{extender "inventory"
	{Box
	;{item "ammo 6x52" 144}
	}
}
{mass 200}
{Chassis
	{Locomotion ("locomotion")
		{MaxSpeed 60}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 60 km/h = 2/3 x real 90 km/h [H1]; was {MaxSpeed 90} (set 2026-12-04 from {MaxSpeed	49	})
		(mod "mp"
			{MaxSpeed 60}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): top speed 60 km/h = 2/3 x real 90 km/h [H1]; was {maxspeed 90} ; 2026-12-04 speed hand edit (owner: "139.1 full speed"): multiplayer top speed 90 km/h [H1]; was {maxspeed   45}
		)			;    ᨬ  쭠  ᪮    , kmph
		{maxSpeedAtMaxTurn 17}
		{StartTime	10	}		;  ६  ࠧ            . ᪮      0, seconds
		{BrakeTime	2	}		;  ६   ମ            . ᪮       0, seconds
		{StopTime	4	}		;  ६    ⠭       ᫥  ⪫ 祭        ⥫        . ᪮       0, seconds
		{TurnRadius	3	}		;    . ࠤ    ࠧ    , meter
		{Gears 0.331 0.551 0.771 1}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): gears of motorcycle 4F, no reverse BMW R12, M-72, Guzzi Alce (moto_4sp), 4 forward [E]: real 28.1 46.8 65.5 85 km/h, share of top; game per gear = share x MaxSpeed (2/3 x real); was {Gears		0.35 0.5 0.7 1.0} ;   ।         -     ஡     ।
		{RearGears 0.071}	; 2026-12-12 speedset (owner: "amend all entity reverse speeds to their full realistic value and to handle the issues found here just now"): reverse at the full real speed (1:1, forward stays 2/3), moto_4sp (no reverse, push), 1 gear [E]: real 4.2 km/h (old share x real top 90 km/h) = game 4.3 km/h, share = real / MaxSpeed 60; was {RearGears 0.047} ; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): no reverse gear on the real bike [H]; the engine always has one (eChassisVehicle.cpp:1349-1356, default = full speed), so a walking pace of about 4 km/h real [E], the rider pushing back; was {RearGears	0.33 0.5} ;   ।         -     ஡     ।
		{SteerOn	30}			; ᪮                 ,  ࠤ ᮢ   ᥪ㭤
		{SteerOff	40}         ; ᪮                       .    ﭨ ,  ࠤ ᮢ   ᥪ㭤
		{SplineRadius 2}		;   ࠭ 祭   ࠤ              ᯫ     ,    ஢
		{MaxSlope 20}	; 2026-12-04 speedset (owner: "Add their historical gear ratios and slope modifiers and limits as well"): steepest slope 20 deg [E], wheeled class figure, drive not known, no figure for this vehicle; the pull falls to zero there (eChassisVehicle.cpp:681-684, 1107-1113); was the engine default
		(mod "as64_enhanced" {Power 13.2} {DriveMass 180} {RollingResistance 0.02} {DriveClass "moto"} {DriveBrakeTime 3.4})	; as64-keys 1: 2026-12-23 (owner: "Fix the other vehicles then too."): Power = 13.2 hp [H] (Moto Guzzi Alce), DriveMass 180 kg [H] (179 to 187), RollingResistance 0.02 as the other bikes, no hp before | 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): no hp in loco.report: level 1 (StartTime pull); DriveClass moto; was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime 3.4 s = MaxSpeed 60 km/h / 3.6 / (0.5 x g), fallback rule 0.5 g moto (no sourced brake figure in RobZ notes, loco.report.tsv, gearboxes.md or the def); was: BrakeTime 2 (outside this list; Classic keeps it)
	}
	{FuelBag
		{volume 50 }	; liters
		{rate	10 }   	; liters per kilometer
		{remain 50 }
		{fuel "fuel"}
	}
	{speed {Normal 60} {Fast 60}}	; 2026-12-04 speedset (owner: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real"): one top speed (2/3 x real 90 km/h); was {speed {Normal 90} {Fast 90}} (set 2026-12-04 from {speed {Slow 7}})
}


{Extension "guzzi-sa500.mdl"}
{bone "gun_rot"
	{limits -45 35}
}

; as64-keys copy: read by AS64+ (Enhanced) instead of resource/entity/-vehicle/car/moto/moto.inc. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "as64-keys N"
;SDL
(include "/properties/moto.ext")
; 2026-11-30 owner: "59.1 b": wheels (moto.ext area wheel*) 5 -> 2 mm, tyre and spoked rim [I]; same rule as car wheels
{armor {setting "wheel" {thickness 2}}}
; 2026-11-30 armour split ("Then keep working on the armor updates"): body and engine area (moto.ext setting "body", volumes body* engine*) was 1 (vanilla moto.ext:160), now 1.5 = [G] Gates of Hell moto.ext:101 moto_thickness body(1.5) engine(1.5), read by bmw_r71 and m72 (the same family as this BMW R12 sidecar model, which every def here uses)
{armor {setting "body" {thickness 1.5}}}
(include "/properties/selection/robz_selbox_vehicle_xy.inc" tex("robz_selbox_l2w2.ebm") sx(0.1992) sy(0.2754) ox(-2.4) oy(3.8))	; 2026-12-04 selbox (owner: "bren tripod is off center but otherwise looks good"): line shared by hd m72 r12_34 r12_ger2 r12 type97, hull 2.47 x 1.58 m [I] from the model, box 3.47 x 2.51 m, class l2w2, centre -0.12 m fore, centre 0.19 m along model Y; was (include "/properties/selection/robz_selbox_vehicle_off.inc" tex("robz_selbox_l2w2.ebm") sx(0.1992) sy(0.2754) ox(-2.4)) earlier: 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by hd m72 r12_34 r12_ger2 r12 type97, hull 2.47 x 1.58 m [I] from the model, box 3.47 x 2.51 m, class l2w2, centre -0.12 m fore; was (include "/properties/selection/vehicle.inc" scale(0.7))
{props "explosion_throw_crew" "turn_over" "vision_vehicle_low"}
{patherId "moto"}

{sensor
	{Visor "main"
		{vision "vehicle_main"}
		{bone "visor1"}
	}
	{Visor "crew"
		{vision "moto_crew"}
		{bone "visor2"}
	}
	{visor "view-around"
		{vision "moto_around"}
		{bone "basis"}
	}
}

{Placer
	{place "driver" {Group "driver"} {LinkBone "driver"} {visor "main"} {turnoff {sensor}{shadow}}}
	{place "gunner" {Group "driver"} {LinkBone "gunner"}	{visor "crew"} {turnoff {sensor}{shadow}}}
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
	{weapon "mgun"
		{mask "weapon mgun"}
	}
}
{mass %dmass}	; 2026-12-16 brief 4 (owner: entity mass = the real weight, both modes, N-820): the real weight per bike from the include line of each def (dmass, loco.report.tsv); was: {mass 200}
{Chassis
	{Locomotion ("locomotion")
		{MaxSpeed %maxspeed}	; 2026-12-04 speed hand edit (owner: "139.1 full speed"): top speed per bike from the include line of each def (hd 105 [H1], r12 85 [H1], m72 85 [E], type97 90 [H1]); was {MaxSpeed 45}
		{maxSpeedAtMaxTurn 12}
		{StartTime	%starttime}	; 2026-12-04 speed23 hand edit (owner: "Add their historical gear ratios and slope modifiers and limits as well"): per bike from the include line of each def (hd, r12, r12_34, m72, type97; see the line there); was {StartTime	10	} время разгона до макс. скорости с 0, seconds
		{BrakeTime	2	}		; время торможения с макс. скорости до 0, seconds
		{StopTime	%stoptime}	; 2026-12-04 speed23 hand edit (owner: "Add their historical gear ratios and slope modifiers and limits as well"): per bike from the include line of each def (hd, r12, r12_34, m72, type97; see the line there); was {StopTime	4	} время остановки после отключения двигателя с макс. скорости до 0, seconds
		{TurnRadius	3	}		; мин. радиус разворота, meter
		{Gears		%gears}	; 2026-12-04 speed23 hand edit (owner: "Add their historical gear ratios and slope modifiers and limits as well"): per bike from the include line of each def (hd, r12, r12_34, m72, type97; see the line there); was {Gears		0.35 0.5 0.7 1.0} передаточные коэф-ты коробки передач
		{RearGears	%reargears}	; 2026-12-04 speed23 hand edit (owner: "Add their historical gear ratios and slope modifiers and limits as well"): per bike from the include line of each def (hd, r12, r12_34, m72, type97; see the line there); was {RearGears	0.35} 0.5}	; передаточные коэф-ты коробки передач
		{SteerOn	30}			; скорость поворота колес, градусов в секунду
		{SteerOff	40}         ; скорость возврата колес в исх. состояние, градусов в секунду
		{SplineRadius 2}		; ограничение радиуса поворота на сплайнах, метров
		{MaxSlope	%maxslope}	; 2026-12-04 speed23 hand edit (owner: "Add their historical gear ratios and slope modifiers and limits as well"): per bike from the include line of each def (hd, r12, r12_34, m72, type97; see the line there); was the engine default 30 deg
		(mod "as64_enhanced" {Power %dpower} {RollingResistance %drolling} {DriveGears %dgears} {DriveClass "moto"} {DriveBrakeTime %dbrake})	; as64-keys 1: 2026-12-22 AS64+ only, not in the root file; was in (mod "as64_enhanced" ...) | 2026-12-16 drive model (owner brief 3: "build the realistic vehicle drive model", AS64+ Enhanced only; vanilla, Classic and the game skip this block): Power, DriveMass, RollingResistance and Gears per vehicle from the include line of each def (dpower, dmass, drolling, dgears); was: no drive model keys | 2026-12-16 brief 4 (owner: "use the vehicle's actual, sourced brake performance ... fallback rule"): BrakeTime per vehicle from the include line of each def (dbrake): no sourced brake figure, fallback rule 0.5 g; was: BrakeTime 2 (outside this list; Classic keeps it); {DriveMass %dmass} dropped: the entity {mass} is now dmass (brief 4), was: {DriveMass %dmass}
	}
	{FuelBag
		{volume 50 }	; liters
		{rate	8 }   	; liters per kilometer
		{remain 50 }
		{fuel "fuel"}
	}
	{speed {Normal %maxspeed} {Fast %maxspeed}}	; 2026-12-04 speed hand edit (owner: "139.1 full speed"): one top speed, Slow left to the engine (0.45 x top); was {speed {Normal 12} {Slow 25}}
}

{Weaponry
	{place "mgun"
		{type "mgun_main"}
		{LinkBone "mgun"}
		{LinkAnimation "off"}
		{charger "gunner"}
		("abm_mgun")
	}
}
{Extension "bmw-r12.mdl"}
{bone "gun_rot"
	{limits -20 20}
	{speed 0.005}
}

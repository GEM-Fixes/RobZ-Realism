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
		{MaxSpeed 90}	; 2026-12-04 speedset (owner: "139.1 full speed"): top speed 90 km/h [H1]; was {MaxSpeed	49	}
		(mod "mp"
			{maxspeed 90}	; 2026-12-04 speed hand edit (owner: "139.1 full speed"): multiplayer top speed 90 km/h [H1]; was {maxspeed   45}
		)			;    ᨬ  쭠  ᪮    , kmph
		{maxSpeedAtMaxTurn 17}
		{StartTime	10	}		;  ६  ࠧ            . ᪮      0, seconds
		{BrakeTime	2	}		;  ६   ମ            . ᪮       0, seconds
		{StopTime	4	}		;  ६    ⠭       ᫥  ⪫ 祭        ⥫        . ᪮       0, seconds
		{TurnRadius	3	}		;    . ࠤ    ࠧ    , meter
		{Gears		0.35 0.5 0.7 1.0} ;   ।         -     ஡     ।
		{RearGears	0.33 0.5}	;   ।         -     ஡     ।
		{SteerOn	30}			; ᪮                 ,  ࠤ ᮢ   ᥪ㭤
		{SteerOff	40}         ; ᪮                       .    ﭨ ,  ࠤ ᮢ   ᥪ㭤
		{SplineRadius 2}		;   ࠭ 祭   ࠤ              ᯫ     ,    ஢
	}
	{FuelBag
		{volume 50 }	; liters
		{rate	10 }   	; liters per kilometer
		{remain 50 }
		{fuel "fuel"}
	}
	{speed {Normal 90} {Fast 90}}	; 2026-12-04 speedset (owner: "139.1 full speed"): one top speed; was {speed {Slow 7}}
}


{Extension "guzzi-sa500.mdl"}
{bone "gun_rot"
	{limits -45 35}
}

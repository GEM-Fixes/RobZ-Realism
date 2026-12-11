(include "/properties/cannon.ext")
	; 2026-12-11 owner: "Fix all of these as suggested." (gun batch 04 / 05 / 06 naming rows, cannon worker): part trail for the volumes named below. Was: no such part
	{component "trail" {RepairTime 20}}
{props "vehicle" "cannon" "wheeled" "round_sandbag2" "vision_cannon_medium" "muzzle_small"}

("armor_medium")


("wheel" args "wheelr")	; 2026-12-03 ("get all the entities done"): name fix, the model has the volume wheelr (this line said wheelright, which the model does not have); was wheelright
("wheel" args "wheell")	; 2026-12-03 ("get all the entities done"): name fix, the model has the volume wheell (this line said wheelleft, which the model does not have); was wheelleft

("crew_wheeled_gun")
{boarder
	{anm "gunner"
		{forward	{end "pose_m8_gunlayer" 10}}
	}
	{anm "commander"
		{forward	{end "pose_m8_charger" 10}}
	}
	{anm "driver1"
		{forward {end "cannon_pak40_pusher_left" 10}}
	}
	{anm "driver2"
		{forward {end "cannon_pak40_pusher_right" 10}}
	}
	{anm "seat1"
		{forward {end "seat_passenger" 10}}
	}
	{anm "seat2"
		{forward {end "seat_passenger" 10}}
	}
}
(mod "mp"
	("crew_human" place(commander1)		bone(commander1)		door(emit2) animation(commander1))
	("crew_human" place(commander2)		bone(commander2)		door(emit3) animation(commander2))
	("crew_human" place(driver3)		bone(driver3)			door(emit3) animation(driver3))
	("crew_human" place(driver4)		bone(driver4)			door(emit4) animation(driver4))
	{boarder
		{anm "commander1"
			{forward	{end "pose_squat_watch_binocular" 10}}
		}
		{anm "commander2"
			{forward	{end "pose_m8_charger" 10}}
		}
		{anm "driver3"
			{forward {end "mgun_browning_driver_l" 10}}
		}
		{anm "driver4"
			{forward {end "mgun_browning_driver_r" 10}}
		}
	}
	{placer
		{place "commander1" {group "crew"}}
		{place "commander2" {group "crew"}}
	}
)
{extender "inventory"
	{box
		{item "bullet76_rus fg" 100}
		{item "sandbag_kit2"}
	}
}
{Weaponry
	{place "gun"
		{weapon "76mm_1909" filling "bullet76_rus fg" 1}
		{RestoreIKAfterAim}
		{Rotate}
		("abm_field_gun")
	}
}
{mass 627}
{armor {setting "shield" {thickness 3.5}}}	; 2026-12-03 ("get all the entities done"): gun shield 3.5 mm [H] quartermastersection.com 76 mm M1909 mountain gun (gun shield 3.5 mm) and bulgarianartillery.it Schneider-Danglis 75 mm M.1909 (the same design, 3.5 mm); was 4 (class armor_medium s 4)
; earlier: 2026-12-03 ("get all the entities done"): wooden spoked wheels with steel tyres 10 mm, [G] vehicle.ext solid_wheel 10 (the figure Gates of Hell gives such wheels; flag); was 14 (class armor_medium w 14, no source)
{armor {setting "wheel" {thickness 1}}}	; 2026-12-03 (owner: "Fix set 126 and 127", Set 126 gun wheels by type): steel-rimmed wooden spoked wheel 1 [E]: mostly gaps, wood behind the rim; the volume reads steel, so 1 mm steel = about 65 mm wood (wood steel equivalent 0.015); [I] 76 mm mountain gun M1909 wooden spoked wheels with steel tyres (the old line says so); was 10
{Extension "76mm_m1909.mdl"}
(include "/properties/selection/robz_selbox_cannon_off.inc" tex("robz_selbox_l3w1.ebm") sx(0.173) sy(0.4024) ox(-29))	; 2026-12-04 selbox (owner: "GoH has a selection box that scales to the actual size of the unit, can we bring that over and implement it?" and "do 1-5 and implement it."): line shared by 76mm_m1909_bul 76mm_m1909, hull 3.95 x 1.28 m [I] from the model, box 5.07 x 2.18 m, class l3w1, centre -1.45 m fore; was (include "/properties/selection/cannon.inc" scale(0.7))
{bone "basis"
	{limits}
}
(mod not "mp"
	{extender "cannon"
		{animation
			{switch "close"}
			{move "cannon_pak40_pusher_left" "cannon_pak40_pusher_right"}
			{aim "cannon_m8_gunlayer" ""}
			{fire  "Cannon_gunlayer_fire-alert" "cannon_m8_charger_fire"}
			{reload  "" "Cannon_m8_charger"}
		}
		{move {obstacle "close"}}
		{attack {obstacle "open"}}
	}
)
(mod "mp"
	{extender "cannon"
		{animation
			{switch "close"}
			{move "cannon_pak40_pusher_left" "cannon_pak40_pusher_right" "mgun_browning_driver_l" "mgun_browning_driver_r"}
			{aim "cannon_m8_gunlayer" "" "" ""}
			{fire  "Cannon_gunlayer_fire-alert" "cannon_m8_charger_fire" "" "Cannon_zis3_charger_fire 0.2"}
			{reload  "" "Cannon_m8_charger" "" "cannon_pak40_charger"}
		}
		{move {workers "driver1" "driver2" "driver3" "driver4"} {obstacle "close"}}
		{attack {workers "gunner" "commander" "commander1" "commander2"} {obstacle "open"}}
		{rotate_ik_Limit 0}
	}
)
{Chassis "track"
	("car_trace" fx("tracewheel05") step(0.07) wheell("wlf") wheelr("wrf") bonel("FXtraceL1") boner("FXtraceR1"))
	("loco_medium")
}
{bone "gun_rot"
	{speed 0.006}
}
{bone "traverse"	; cannonarc2-20261128: shield + cradle traverse joint (new in 76mm_m1909.mdl), as leFH 18 turret
	{limits -12 12}	; cannonarc2-20261128: fixed arc +-12 deg, from the Skoda 75 mm M.15 mountain gun in this mod
	{speed 0.0005}	; cannonarc2-20261128: as leFH 18 / sFH 18 turret
}	; cannonarc2-20261128

{Texmod "bo4"}
	; 2026-12-11 owner: "Fix all of these as suggested." (cannon worker): the volume lines below stand last in the entity so that they follow any macro that sets the same volume earlier
	; 2026-12-11 owner: "Fix all of these as suggested." (gun batch 04 / 05 / 06 naming rows, cannon worker): W0180, volume turret is the pole trail (x -2.77 to -0.42 m): part trail (rule C, nothing to the gun), name kept (scripts test it). Was: no def line (part by the first tag)
	{volume "turret" {component "trail"}}

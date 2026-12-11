(include "/properties/cannon_mgun.ext")
{props "vision_cannon_low" "cannon" "cannon_small" "mgun_tripod"}
{collider "cannon_small"}

{Weaponry
	{place "mgun"
		{type "mgun_main"}
		{weapon "mg34_mount_optic" filled}
		{Rotate}
	}
}
{sensor
	{visor "main"
		{vision "cannon_mgun"}
		{bone "turret"}
	}
}
{extender "inventory"
	{box
		{item "ammo mg_mauser belt" 400}	; 2026-12-04 owner: "use actual sources for where AP was given out" [E] estimate, 10 %: 100 AP below, was 500
		{item "ammo mg_mauser belt ap" 100}
		{item "plant" 5}
	}
}
{extender "cannon"
	{rotate_ik_Limit 0}
}
{Weaponry
	{place "mgun"
		{LinkBone "mgun"}
		{LinkAnimation "off"}
		{charger "gunner"}
	}
}
("ger_3x11_sight")
{extender "cannon"
	{animation
		{reload "" "vicers_mgun_charger"}
		{move "mortar_driver_l" "mortar_driver_r"}
	}
}
{boarder
	{anm "gunner"
		{forward	{end "pose_kpvt_gunlayer" 10}}
	}
	{anm "commander"
		{forward	{end "pose_vicers_commander" 10}}
	}
}
{Extension "mg34_lafette.mdl"}
; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed": A6 "6 add them": barrel volume gun, text Cylinder r 0.5 length 10 along bone mgun +x,
;   measured from the weapon item mesh mg34_st (linked at bone mgun by cannon_mgun.ext, item root taken as the bone [I]): muzzle x 18.48 back to x 8.48 units, centre line from the barrel bins;
;   component and tags gun (cannon.inc gun rows match the name gun), thickness 6, the MG barrel figure. Was: no barrel volume
{Volume "gun" {Cylinder 0.5 10} {Bone "mgun"} {Matrix34 0 1 0 0 0 1 1 0 0 13.4797 -1.4544 0.2813}}
{volume "gun" {tags "gun"} {component "gun"} {thickness 6}}
{bone "turret"
	{limits -40 40}
}

{Volume "body"
}
{Volume "stan1"
	{thickness 5}	; 2026-12-03 (owner 104.1: "check realistic figure"): stan1 tripod leg 7 -> 5 [E]: a steel tube or pressed steel leg, a shot through it crosses two thin walls, so a few mm of steel; the one game figure for MG tripod legs is MACE Type 92 tripod leg1-3 5 [M] (stationary_type_92_hmg_short.def:6-14); one figure for every MG tripod leg; was 7
	; 2026-12-03 owner 93.2: "old carriage": stan1 tripod leg read 0 (no figure), now 7
}
{Volume "stan2"
	{thickness 5}	; 2026-12-03 (owner 104.1: "check realistic figure"): stan2 tripod leg 7 -> 5 [E]: a steel tube or pressed steel leg, a shot through it crosses two thin walls, so a few mm of steel; the one game figure for MG tripod legs is MACE Type 92 tripod leg1-3 5 [M] (stationary_type_92_hmg_short.def:6-14); one figure for every MG tripod leg; was 7
	; 2026-12-03 owner 93.2: "old carriage": stan2 tripod leg read 0 (no figure), now 7
}
{Volume "stan3"
	{thickness 5}	; 2026-12-03 (owner 104.1: "check realistic figure"): stan3 tripod leg 7 -> 5 [E]: a steel tube or pressed steel leg, a shot through it crosses two thin walls, so a few mm of steel; the one game figure for MG tripod legs is MACE Type 92 tripod leg1-3 5 [M] (stationary_type_92_hmg_short.def:6-14); one figure for every MG tripod leg; was 7
	; 2026-12-03 owner 93.2: "old carriage": stan3 tripod leg read 0 (no figure), now 7
}

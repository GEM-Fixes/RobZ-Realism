; 2026-12-03 owner "Rocks should not be 1000 they need to be the accurate thicknesses": copy of the base game file (Men of War Assault Squad 2 resource paks, same path), it had no mod copy;
; only the dated lines differ from the base game text
{collider "construction"}
{obstacleID "unbreakable"}
{props "concrete" "stone"}
{mass 1000}
{volume defaultmaterial "rock"}	; 2026-12-03 owner "Rocks should not be 1000 they need to be the accurate thicknesses": added, was none (props concrete, steelEquivalent 0.07 read); natural stone reads material rock 0.06 (set/material.set) [V code eGameEntityVolumes.cpp:61-71]
{armor {setting "body" {ray_cast_thickness} {volumes "rock*" "body*"}}}	; 2026-12-03 owner "Rocks should not be 1000 they need to be the accurate thicknesses": added, was none (own figure read: 1000, or 500 and 50 in the stone defs); reads the path through the stone x rock 0.06 [V code eGameEntityArmor.cpp:94-115]; masks lower case, the engine lower-cases volume names [V code eTags.h:49]; catches rock, rock08, body, body01-10 of every def that includes this file

{Volume "rock"
	{thickness 20}	; 2026-12-03 owner "Rocks should not be 1000 they need to be the accurate thicknesses": was 1000; not read under the ray cast, the engine uses it only when the trace fails (20 units = 1 m = 60 mm rock) [V code eGameEntityArmor.cpp:104-112]
}
{Volume "body1"
	{tags "body"}
	{thickness 20}	; 2026-12-03 owner "Rocks should not be 1000 they need to be the accurate thicknesses": was 1000; not read under the ray cast, the engine uses it only when the trace fails (20 units = 1 m = 60 mm rock) [V code eGameEntityArmor.cpp:104-112]
}
{Volume "body"
	{tags "body"}
	{thickness 20}	; 2026-12-03 owner "Rocks should not be 1000 they need to be the accurate thicknesses": was 1000; not read under the ray cast, the engine uses it only when the trace fails (20 units = 1 m = 60 mm rock) [V code eGameEntityArmor.cpp:104-112]
}

{lodclass "decor_medium"}
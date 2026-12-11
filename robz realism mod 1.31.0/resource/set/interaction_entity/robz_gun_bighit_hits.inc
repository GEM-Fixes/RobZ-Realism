; =====================================================================================================================
; robz_gun_bighit_hits.inc - gun big hit rule: unit gun classes and direct hits (blocks)
; =====================================================================================================================
; 2026-12-05 owner: "Guns hit directly by comparably very large blasts or AP shells should create a tag that can cause
;   a chance for the gun to be destroyed permanetly" (job gunrocket, part 1). New file, was: none.
; Included by entity.set after robz_karl.inc, so these blocks are a level above the tank and gun blocks. No overload:
;   the engine runs every lower level first (the old damage), then these. The rule and its tables are in
;   robz_gun_bighit.inc (defines). Every figure [E]; nothing here has run in the game [T].
;
; ---- gun class tags given at spawn ---------------------------------------------------------------------------------
;   block (props)        tag      class
;   "armored_car"        rgs_s1   20-47 mm
;   "light tank"         rgs_s1   20-47 mm
;   "robz_gun_g1"        rgs_s1   towed 150-600 kg (Pak 36, leIG, 20 mm flak, rocket launchers)
;   "medium tank"        rgs_s3   75-76 mm
;   "robz_gun_g2"        rgs_s3   towed 0.6-2 t (Pak 40, ZiS-3)
;   "robz_gun_fixed"     rgs_s3   fixed mounts
;   "heavy tank"         rgs_s4   88-122 mm
;   "robz_gun_g3"        rgs_s4   towed (Pak 43, 88 mm flak)
;   "robz_gun_g4"        rgs_s5   towed heavy guns, 150 mm and up
;   "robz_gun_g0"        rgs_s0   MG mounts, mortars, light launchers
;
; ---- direct hits ---------------------------------------------------------------------------------------------------
;   "tank"   bullet_hit on mantlet / mantlet1 / gun: big-hit test; a big round marks the hit for the one-tick roll
;   "cannon" bullet_hit on gun: the same for the towed barrel
;   The pierce branches (gun_hit, tank.inc mantlet, cannon.inc gun) roll in the same tick and take the mark, so a shell
;   that goes through rolls once; a shell that bursts on the gun rolls in robz_rgb_late.
; =====================================================================================================================

{"armored_car"
	{on spawn
		{tags add "rgs_s1"}
	}
}
{"light tank"
	{on spawn
		{tags add "rgs_s1"}
	}
}
{"medium tank"
	{on spawn
		{tags add "rgs_s3"}
	}
}
{"heavy tank"
	{on spawn
		{tags add "rgs_s4"}
	}
}
{"robz_gun_g0"
	{on spawn
		{tags add "rgs_s0"}
	}
}
{"robz_gun_g1"
	{on spawn
		{tags add "rgs_s1"}
	}
}
{"robz_gun_g2"
	{on spawn
		{tags add "rgs_s3"}
	}
}
{"robz_gun_fixed"
	{on spawn
		{tags add "rgs_s3"}
	}
}
{"robz_gun_g3"
	{on spawn
		{tags add "rgs_s4"}
	}
}
{"robz_gun_g4"
	{on spawn
		{tags add "rgs_s5"}
	}
}

{"tank"
	{on bullet_hit
		{tags remove "rgb_big"}
		{if volume "mantlet"
			("robz_rgb_size")
			{if tagged "rgb_big" ("robz_rgb_mark" k(m))}
			else volume "mantlet1"
			("robz_rgb_size")
			{if tagged "rgb_big" ("robz_rgb_mark" k(m))}
			else volume "gun"
			("robz_rgb_size")
			{if tagged "rgb_big" ("robz_rgb_mark" k(b))}
		}
		{if tagged "rgb_big"
			{tags remove "rgb_big"}
			{delay 0 ("robz_rgb_late")}
		}
	}
}

{"cannon"
	{on bullet_hit
		{tags remove "rgb_big"}
		{if volume "gun"
			("robz_rgb_size")
			{if tagged "rgb_big" ("robz_rgb_mark" k(t))}
		}
		{if tagged "rgb_big"
			{tags remove "rgb_big"}
			; 2026-12-11 owner: "Fix all suggested with cannons, but small caliber he do need a direct hit to be destroyed" (cannon review 3, F2): the late roll can set the gun black: robz_cf_black (cannon.inc) sends it to robz_cf_out. Tank block above unchanged.
			;   Was: {delay 0 ("robz_rgb_late")}
			{delay 0 ("robz_rgb_late") {call "robz_cf_black"}}
		}
	}
}

; robz_hit_fx: the spark, dust or burst of a round on the first material it hits: effects only, no wound and no roll.
; 2026-12-22 owner: "Build both" (asked: sparks and dust for bullets out of penetration): moved here unchanged from {on bullet_hit} below, so
;   {on "bullet_spent"} in robz_bullet_spent.inc of the as64 folder shows the same. Put no wound, break or roll in here.
(define "robz_hit_fx"
		{if not under_water
			; ALERT robz_dead_tag_returned (2026-12-03, owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
			;   a round carries plasma or size4 again; their branches were removed from this handler. Costs two tag tests per call.
			{if stuff "plasma" {con "ROBZ-ALERT robz_dead_tag_returned: a round carries plasma, its removed branches are needed again, in generic.inc bullet_hit"} else stuff "size4" {con "ROBZ-ALERT robz_dead_tag_returned: a round carries size4, its removed branches are needed again, in generic.inc bullet_hit"}}
			;flesh
			{if material "flesh"
				{if stuff "zenite"
					;{spawn "ex_air_norm"}
					else stuff "beam"
					{spawn "ex_bul_beam"}
					; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
					;   plasma branch removed, no ammunition, weapon or def in RobZ over vanilla carries the tag (inherited tags counted). Was:
					;else stuff "plasma"
					;					{spawn "ex_bul_plasma_air"}
					else stuff "wp grenade" {if not air {if terrain_fx "water" {spawn "ex_wp"} else terrain_fx "shallow_water" {spawn "ex_wp"} else terrain_fx "deep_water" {spawn "ex_wp"} else terrain_fx "swamp" {spawn "ex_wp"}}} else stuff "cumulative shell fg grenade" {if not air {if terrain_fx "water" {spawn "ex_grenade_sm"} else terrain_fx "shallow_water" {spawn "ex_grenade_sm"} else terrain_fx "deep_water" {spawn "ex_grenade_sm"} else terrain_fx "swamp" {spawn "ex_grenade_sm"}}} else stuff "fg grenade" {if not air {if terrain_fx "water" {spawn "ex_air_big"} else terrain_fx "shallow_water" {spawn "ex_air_big"} else terrain_fx "deep_water" {spawn "ex_air_big"} else terrain_fx "swamp" {spawn "ex_air_big"}}} else stuff "grenade" else stuff "mortar smoke" else stuff "mortar wp_small" {if air {spawn "ex_wp_small"} else terrain_fx "water" {spawn "ex_wp_small"} else terrain_fx "shallow_water" {spawn "ex_wp_small"} else terrain_fx "deep_water" {spawn "ex_wp_small"} else terrain_fx "swamp" {spawn "ex_wp_small"}} else stuff "mortar"	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: else stuff "grenade" else stuff "mortar smoke" else stuff "mortar wp_small" {if air {spawn "ex_wp_small"}} else stuff "mortar" || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": grenade-tag rounds (mortars, rifle grenades) played ex_air_big here and their terrain burst at any height (air.inc ex_air_big, ground ex_grenade_*); the smoke mortar and the WP mortars played an HE burst on a body. Now: grenade and smoke empty (the terrain block gives it), WP mortar its WP puff above 1 m only. Was: else stuff "mortar"
					{if air {spawn "ex_air_big"} else terrain_fx "water" {spawn "ex_air_big"} else terrain_fx "shallow_water" {spawn "ex_air_big"} else terrain_fx "deep_water" {spawn "ex_air_big"} else terrain_fx "swamp" {spawn "ex_air_big"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_air_big"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": mortar without the grenade tag: below 1 m the terrain block plays the burst of the same size at this point (eBullet Detonate after bullet_hit), so there only the look here; above 1 m this is the only burst. Was: {spawn "ex_air_big"}
					; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
					;   size4 branch removed, no ammunition, weapon or def in RobZ over vanilla carries the tag (inherited tags counted). Was:
					;else stuff "size4"
					;					{spawn "ex_air_big2"}
					else stuff "heat_small"
					{if air {spawn "ex_heat_small_hit"} else terrain_fx "water" {spawn "ex_heat_small_hit"} else terrain_fx "shallow_water" {spawn "ex_heat_small_hit"} else terrain_fx "deep_water" {spawn "ex_heat_small_hit"} else terrain_fx "swamp" {spawn "ex_heat_small_hit"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_heat_small"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": HEAT on a body showed the steel spark burst with the old metal_heat sound and the ground ex_heat_* below 1 m on top; now the new HEAT burst above 1 m, the ground one below. Was: {spawn "metal_hit_heat_small"}
					else stuff "heat_medium"
					{if air {spawn "ex_heat_medium_hit"} else terrain_fx "water" {spawn "ex_heat_medium_hit"} else terrain_fx "shallow_water" {spawn "ex_heat_medium_hit"} else terrain_fx "deep_water" {spawn "ex_heat_medium_hit"} else terrain_fx "swamp" {spawn "ex_heat_medium_hit"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_heat_medium"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": HEAT on a body showed the steel spark burst with the old metal_heat sound and the ground ex_heat_* below 1 m on top; now the new HEAT burst above 1 m, the ground one below. Was: {spawn "metal_hit_heat_medium"}
					else stuff "heat_big"
					{if air {spawn "ex_heat_big_hit"} else terrain_fx "water" {spawn "ex_heat_big_hit"} else terrain_fx "shallow_water" {spawn "ex_heat_big_hit"} else terrain_fx "deep_water" {spawn "ex_heat_big_hit"} else terrain_fx "swamp" {spawn "ex_heat_big_hit"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_heat_big"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": HEAT on a body showed the steel spark burst with the old metal_heat sound and the ground ex_heat_* below 1 m on top; now the new HEAT burst above 1 m, the ground one below. Was: {spawn "metal_hit_heat_big"}
					else stuff "wp_small"
					{if air {if not stuff "grenade" {spawn "ex_wp_small"}} else terrain_fx "water" {spawn "ex_wp_small"} else terrain_fx "shallow_water" {spawn "ex_wp_small"} else terrain_fx "deep_water" {spawn "ex_wp_small"} else terrain_fx "swamp" {spawn "ex_wp_small"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_small"}
					else stuff "wp_medium"
					{if air {if not stuff "grenade" {spawn "ex_wp_medium"}} else terrain_fx "water" {spawn "ex_wp_medium"} else terrain_fx "shallow_water" {spawn "ex_wp_medium"} else terrain_fx "deep_water" {spawn "ex_wp_medium"} else terrain_fx "swamp" {spawn "ex_wp_medium"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_medium"}
					else stuff "wp ammo big"
					{if air {if not stuff "grenade" {spawn "ex_wp_big"}} else terrain_fx "water" {spawn "ex_wp_big"} else terrain_fx "shallow_water" {spawn "ex_wp_big"} else terrain_fx "deep_water" {spawn "ex_wp_big"} else terrain_fx "swamp" {spawn "ex_wp_big"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_big"}
					else stuff "wp ammo"
					{if air {if not stuff "grenade" {spawn "ex_wp"}} else terrain_fx "water" {spawn "ex_wp"} else terrain_fx "shallow_water" {spawn "ex_wp"} else terrain_fx "deep_water" {spawn "ex_wp"} else terrain_fx "swamp" {spawn "ex_wp"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp"}
					else stuff "medium_deep_fx bomb" {if air {spawn "ex_air_big"} else terrain_fx "water" {spawn "ex_air_big"} else terrain_fx "shallow_water" {spawn "ex_air_big"} else terrain_fx "deep_water" {spawn "ex_air_big"} else terrain_fx "swamp" {spawn "ex_air_big"}} else stuff "small_deep_fx bomb" {if air {spawn "ex_air_big"} else terrain_fx "water" {spawn "ex_air_big"} else terrain_fx "shallow_water" {spawn "ex_air_big"} else terrain_fx "deep_water" {spawn "ex_air_big"} else terrain_fx "swamp" {spawn "ex_air_big"}} else stuff "big shell fg bomb" {if not air {if terrain_fx "water" {spawn "ex_air_big"} else terrain_fx "shallow_water" {spawn "ex_air_big"} else terrain_fx "deep_water" {spawn "ex_air_big"} else terrain_fx "swamp" {spawn "ex_air_big"}}} else stuff "size_maximum" {if not air {if terrain_fx "water" {spawn "ex_air_big"} else terrain_fx "shallow_water" {spawn "ex_air_big"} else terrain_fx "deep_water" {spawn "ex_air_big"} else terrain_fx "swamp" {spawn "ex_air_big"}}} else stuff "shell size_minimum fg" {if air {spawn "ex_fg_minimum"} else terrain_fx "water" {spawn "ex_fg_minimum"} else terrain_fx "shallow_water" {spawn "ex_fg_minimum"} else terrain_fx "deep_water" {spawn "ex_fg_minimum"} else terrain_fx "swamp" {spawn "ex_fg_minimum"}} else stuff "size_small fg" {if air {spawn "ex_air_big"} else terrain_fx "water" {spawn "ex_air_big"} else terrain_fx "shallow_water" {spawn "ex_air_big"} else terrain_fx "deep_water" {spawn "ex_air_big"} else terrain_fx "swamp" {spawn "ex_air_big"}} else stuff "shell fg small" {spawn "ex_air_big"} else stuff "shell fg"	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: else stuff "medium_deep_fx bomb" {if air {spawn "ex_air_big"}} else stuff "small_deep_fx bomb" {if air {spawn "ex_air_big"}} else stuff "big shell fg bomb" else stuff "size_maximum" else stuff "size_small fg" {if air {spawn "ex_air_big"}} else stuff "shell fg small" {spawn "ex_air_big"} else stuff "shell fg" || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": bombs and size_maximum played ex_air_big here and their terrain burst at any height (air.inc ex_bomb_big / ex_air_big2); now empty. Barrage helpers with "shell fg small" and no size tag have no terrain burst, so they keep ex_air_big. Was: else stuff "shell fg". Review: the M-13 and Panzerwerfer 42 rows go before the bomb row, because air.inc gives those two rockets no burst above 1 m.
					{if air {spawn "ex_air_big"} else terrain_fx "water" {spawn "ex_air_big"} else terrain_fx "shallow_water" {spawn "ex_air_big"} else terrain_fx "deep_water" {spawn "ex_air_big"} else terrain_fx "swamp" {spawn "ex_air_big"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_air_big"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": HE shells on a body: below 1 m the terrain block plays the burst of the same size at this point (eBullet Detonate after bullet_hit), so there only the look here; above 1 m this is the only burst. Was: {spawn "ex_air_big"}
					else stuff "cumulative_tiny bazooka" {if air {spawn "ex_grenade_sm"} else terrain_fx "water" {spawn "ex_grenade_sm"} else terrain_fx "shallow_water" {spawn "ex_grenade_sm"} else terrain_fx "deep_water" {spawn "ex_grenade_sm"} else terrain_fx "swamp" {spawn "ex_grenade_sm"}} else stuff "ap2 bazooka" {if air {spawn "ex_fg_minimum"} else terrain_fx "water" {spawn "ex_fg_minimum"} else terrain_fx "shallow_water" {spawn "ex_fg_minimum"} else terrain_fx "deep_water" {spawn "ex_fg_minimum"} else terrain_fx "swamp" {spawn "ex_fg_minimum"}} else stuff "ap3 bazooka" {if air {spawn "ex_fg_minimum"} else terrain_fx "water" {spawn "ex_fg_minimum"} else terrain_fx "shallow_water" {spawn "ex_fg_minimum"} else terrain_fx "deep_water" {spawn "ex_fg_minimum"} else terrain_fx "swamp" {spawn "ex_fg_minimum"}} else stuff "bazooka"
					{if air {spawn "ex_air_big"} else terrain_fx "water" {spawn "ex_air_big"} else terrain_fx "shallow_water" {spawn "ex_air_big"} else terrain_fx "deep_water" {spawn "ex_air_big"} else terrain_fx "swamp" {spawn "ex_air_big"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_air_big"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": launchers on a body: below 1 m the terrain block plays the burst of the same size at this point (eBullet Detonate after bullet_hit), so there only the look here; above 1 m this is the only burst (ground ex_grenade_sm). Was: {spawn "ex_air_big"}
					else stuff "rifle_fg"
					{spawn "ex_bul_heavy_inc"}
				}
				;steel
				else material "steel"
				; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
				;   plasma branch removed, no ammunition, weapon or def in RobZ over vanilla carries the tag (inherited tags counted). Was: the chain
				;   opened with stuff "plasma" {spawn "ex_bul_plasma_air"}, then else stuff "beam".
				{if stuff "beam"
					{spawn "ex_bul_beam"}
					else stuff "wp_small"
					{if air {if not stuff "grenade" {spawn "ex_wp_small"}} else terrain_fx "water" {spawn "ex_wp_small"} else terrain_fx "shallow_water" {spawn "ex_wp_small"} else terrain_fx "deep_water" {spawn "ex_wp_small"} else terrain_fx "swamp" {spawn "ex_wp_small"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_small"}
					else stuff "wp_medium"
					{if air {if not stuff "grenade" {spawn "ex_wp_medium"}} else terrain_fx "water" {spawn "ex_wp_medium"} else terrain_fx "shallow_water" {spawn "ex_wp_medium"} else terrain_fx "deep_water" {spawn "ex_wp_medium"} else terrain_fx "swamp" {spawn "ex_wp_medium"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_medium"}
					else stuff "wp ammo big"
					{if air {if not stuff "grenade" {spawn "ex_wp_big"}} else terrain_fx "water" {spawn "ex_wp_big"} else terrain_fx "shallow_water" {spawn "ex_wp_big"} else terrain_fx "deep_water" {spawn "ex_wp_big"} else terrain_fx "swamp" {spawn "ex_wp_big"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_big"}
					else stuff "wp ammo"
					{if air {if not stuff "grenade" {spawn "ex_wp"}} else terrain_fx "water" {spawn "ex_wp"} else terrain_fx "shallow_water" {spawn "ex_wp"} else terrain_fx "deep_water" {spawn "ex_wp"} else terrain_fx "swamp" {spawn "ex_wp"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp"}
					else stuff "bullet hmgun inc"
					{spawn "metal_hit_bul_inc"}
					else stuff "bullet hmgun"
					{spawn "metal_hit_bul_heavy"}
					else stuff "rifle_fg"
					{spawn "metal_hit_bul"}
					{spawn "ex_bul_heavy_inc"}
					else stuff "bullet"
					{spawn "metal_hit_bul"}
					else stuff "mortar"
					{spawn "metal_hit_br"}
					else stuff "zenite"
					{spawn "metal_hit_zenite"}
					{spawn "ex_air_sm"}
					else stuff "rocketlauncher"
					{spawn "metal_hit_bazooka"}
					; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
					;   size4 branch removed, no ammunition, weapon or def in RobZ over vanilla carries the tag (inherited tags counted). Was:
					;else stuff "size4"
					;					{spawn "metal_hit_fg_big"}
					else stuff "heat_small"
					{spawn "metal_hit_heat_small"}
					else stuff "heat_medium"
					{spawn "metal_hit_heat_medium"}
					else stuff "heat_big"
					{spawn "metal_hit_heat_big"}
					; 2026-12-24 owner: "explosion fx for bm 13 16 is not right": burst on a vehicle by the size of the rocket. Was: "shell fg" below (metal_hit_fg, the burst of a small HE shell)
					else stuff "small_deep_fx shell_big fg"	; 2026-12-31 owner: burst size by filler: 2.3 to 3.2 kg rocket
					{if air {spawn "metal_hit_fg_medium_rocket"} else terrain_fx "water" {spawn "metal_hit_fg_medium_rocket"} else terrain_fx "shallow_water" {spawn "metal_hit_fg_medium_rocket"} else terrain_fx "deep_water" {spawn "metal_hit_fg_medium_rocket"} else terrain_fx "swamp" {spawn "metal_hit_fg_medium_rocket"} else {spawn "metal_hit_fg_medium_quiet"}}
					else stuff "small_deep_fx shell_verybig fg"	; 2026-12-31 owner: burst size by filler: 2.3 to 3.2 kg rocket
					{if air {spawn "metal_hit_fg_medium_rocket"} else terrain_fx "water" {spawn "metal_hit_fg_medium_rocket"} else terrain_fx "shallow_water" {spawn "metal_hit_fg_medium_rocket"} else terrain_fx "deep_water" {spawn "metal_hit_fg_medium_rocket"} else terrain_fx "swamp" {spawn "metal_hit_fg_medium_rocket"} else {spawn "metal_hit_fg_medium_quiet"}}
					else stuff "shell_big_mortar fg"	; 2026-12-31 owner: burst size by filler: 107 to 150 mm mortar
					{if air {spawn "metal_hit_fg_medium"} else terrain_fx "water" {spawn "metal_hit_fg_medium"} else terrain_fx "shallow_water" {spawn "metal_hit_fg_medium"} else terrain_fx "deep_water" {spawn "metal_hit_fg_medium"} else terrain_fx "swamp" {spawn "metal_hit_fg_medium"} else {spawn "metal_hit_fg_medium_quiet"}}
					else stuff "bullet114 fg"	; 2026-12-31 owner: burst size by filler: 114 mm as 105 mm
					{if air {spawn "metal_hit_fg_medium"} else terrain_fx "water" {spawn "metal_hit_fg_medium"} else terrain_fx "shallow_water" {spawn "metal_hit_fg_medium"} else terrain_fx "deep_water" {spawn "metal_hit_fg_medium"} else terrain_fx "swamp" {spawn "metal_hit_fg_medium"} else {spawn "metal_hit_fg_medium_quiet"}}
					else stuff "bullet114_fin fg"	; 2026-12-31 owner: burst size by filler: 114 mm as 105 mm
					{if air {spawn "metal_hit_fg_medium"} else terrain_fx "water" {spawn "metal_hit_fg_medium"} else terrain_fx "shallow_water" {spawn "metal_hit_fg_medium"} else terrain_fx "deep_water" {spawn "metal_hit_fg_medium"} else terrain_fx "swamp" {spawn "metal_hit_fg_medium"} else {spawn "metal_hit_fg_medium_quiet"}}
					else stuff "medium_deep_fx"	; M-13 (132 mm): medium, as its burst on the ground and as the Nebelwerfer 42 (owner choice 2026-12-24)
					{if air {spawn "metal_hit_fg_medium_rocket"} else terrain_fx "water" {spawn "metal_hit_fg_medium_rocket"} else terrain_fx "shallow_water" {spawn "metal_hit_fg_medium_rocket"} else terrain_fx "deep_water" {spawn "metal_hit_fg_medium_rocket"} else terrain_fx "swamp" {spawn "metal_hit_fg_medium_rocket"} else {spawn "metal_hit_fg_medium_quiet"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "metal_hit_fg_medium"} else {spawn "metal_hit_fg_medium_quiet"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": metal_hit_fg_medium now plays the wob burst; below 1 m the terrain block plays the burst of the same size at this point (eBullet Detonate after bullet_hit), so there only the look here; above 1 m this is the only burst. Was: {spawn "metal_hit_fg_medium"}
					else stuff "small_deep_fx"	; Panzerwerfer 42: the 15 cm Wgr 41, same rocket as nebel41.fg ("shell size_small fg" below)
					{if air {spawn "metal_hit_fg_small_rocket"} else terrain_fx "water" {spawn "metal_hit_fg_small_rocket"} else terrain_fx "shallow_water" {spawn "metal_hit_fg_small_rocket"} else terrain_fx "deep_water" {spawn "metal_hit_fg_small_rocket"} else terrain_fx "swamp" {spawn "metal_hit_fg_small_rocket"} else {spawn "metal_hit_fg_quiet"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "metal_hit_fg_small"} else {spawn "metal_hit_fg_quiet"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": metal_hit_fg_small now plays the wob burst; below 1 m the terrain block plays the burst of the same size at this point (eBullet Detonate after bullet_hit), so there only the look here; above 1 m this is the only burst. Was: {spawn "metal_hit_fg_small"}
					else stuff "shell size_minimum fg"
					{if air {spawn "metal_hit_fg_minimum"} else terrain_fx "water" {spawn "metal_hit_fg_minimum"} else terrain_fx "shallow_water" {spawn "metal_hit_fg_minimum"} else terrain_fx "deep_water" {spawn "metal_hit_fg_minimum"} else terrain_fx "swamp" {spawn "metal_hit_fg_minimum"} else {spawn "metal_hit_fg_minimum_quiet"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "metal_hit_fg_minimum"} else {spawn "metal_hit_fg_minimum_quiet"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": metal_hit_fg_minimum now plays the wob burst; below 1 m the terrain block plays the burst of the same size at this point (eBullet Detonate after bullet_hit), so there only the look here; above 1 m this is the only burst. Was: {spawn "metal_hit_fg_minimum"}
					else stuff "shell size_small fg"
					{if air {spawn "metal_hit_fg_small"} else terrain_fx "water" {spawn "metal_hit_fg_small"} else terrain_fx "shallow_water" {spawn "metal_hit_fg_small"} else terrain_fx "deep_water" {spawn "metal_hit_fg_small"} else terrain_fx "swamp" {spawn "metal_hit_fg_small"} else {spawn "metal_hit_fg_quiet"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "metal_hit_fg_small"} else {spawn "metal_hit_fg_quiet"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": metal_hit_fg_small now plays the wob burst; below 1 m the terrain block plays the burst of the same size at this point (eBullet Detonate after bullet_hit), so there only the look here; above 1 m this is the only burst. Was: {spawn "metal_hit_fg_small"}
					else stuff "shell size_medium fg"
					{if air {spawn "metal_hit_fg_medium"} else terrain_fx "water" {spawn "metal_hit_fg_medium"} else terrain_fx "shallow_water" {spawn "metal_hit_fg_medium"} else terrain_fx "deep_water" {spawn "metal_hit_fg_medium"} else terrain_fx "swamp" {spawn "metal_hit_fg_medium"} else {spawn "metal_hit_fg_medium_quiet"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "metal_hit_fg_medium"} else {spawn "metal_hit_fg_medium_quiet"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": metal_hit_fg_medium now plays the wob burst; below 1 m the terrain block plays the burst of the same size at this point (eBullet Detonate after bullet_hit), so there only the look here; above 1 m this is the only burst. Was: {spawn "metal_hit_fg_medium"}
					else stuff "shell size_big fg"
					{if air {spawn "metal_hit_fg_big"} else terrain_fx "water" {spawn "metal_hit_fg_big"} else terrain_fx "shallow_water" {spawn "metal_hit_fg_big"} else terrain_fx "deep_water" {spawn "metal_hit_fg_big"} else terrain_fx "swamp" {spawn "metal_hit_fg_big"} else {spawn "metal_hit_fg_big_quiet"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "metal_hit_fg_big"} else {spawn "metal_hit_fg_big_quiet"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": metal_hit_fg_big now plays the wob burst; below 1 m the terrain block plays the burst of the same size at this point (eBullet Detonate after bullet_hit), so there only the look here; above 1 m this is the only burst. Was: {spawn "metal_hit_fg_big"}
					else stuff "shell size_maximum fg"
					{if air {spawn "metal_hit_fg_big_quiet"} else terrain_fx "water" {spawn "metal_hit_fg_big"} else terrain_fx "shallow_water" {spawn "metal_hit_fg_big"} else terrain_fx "deep_water" {spawn "metal_hit_fg_big"} else terrain_fx "swamp" {spawn "metal_hit_fg_big"} else {spawn "metal_hit_fg_big_quiet"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {spawn "metal_hit_fg_big_quiet"} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": size_maximum played two bursts at any height: the terrain block gives its burst above 1 m too (air.inc size_maximum) and below 1 m (ground block), so only the look here. Was: {spawn "metal_hit_fg_big"}
					else stuff "shell shell_small_apcr"
					{spawn "metal_hit_br_small_apcr"}
					else stuff "shell shell_small_no_filler"
					{spawn "metal_hit_br_small_ap"}
					else stuff "shell shell_small apcr"	; 2026-12-24 godny merge: APCR hit visual by size (blast stays in {on pierce}, same size as the fall-through)
					{spawn "metal_hit_br_small_apcr"}
					else stuff "shell shell_small"
					{spawn "metal_hit_br_small"}
					else stuff "big shell fg bomb" {if air {spawn "metal_hit_fg_quiet"} else terrain_fx "water" {spawn "metal_hit_fg"} else terrain_fx "shallow_water" {spawn "metal_hit_fg"} else terrain_fx "deep_water" {spawn "metal_hit_fg"} else terrain_fx "swamp" {spawn "metal_hit_fg"} else {spawn "metal_hit_fg_quiet"}} else stuff "shell fg grenade" {if air {spawn "metal_hit_fg_quiet"} else terrain_fx "water" {spawn "metal_hit_fg"} else terrain_fx "shallow_water" {spawn "metal_hit_fg"} else terrain_fx "deep_water" {spawn "metal_hit_fg"} else terrain_fx "swamp" {spawn "metal_hit_fg"} else {spawn "metal_hit_fg_quiet"}} else stuff "shell_super fg" {if air {spawn "metal_hit_fg"} else terrain_fx "water" {spawn "metal_hit_fg"} else terrain_fx "shallow_water" {spawn "metal_hit_fg"} else terrain_fx "deep_water" {spawn "metal_hit_fg"} else terrain_fx "swamp" {spawn "metal_hit_fg"} else {spawn "metal_hit_fg_quiet"}} else stuff "shell fg"	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: else stuff "big shell fg bomb" {spawn "metal_hit_fg_quiet"} else stuff "shell fg grenade" {spawn "metal_hit_fg_quiet"} else stuff "shell_super fg" {if air {spawn "metal_hit_fg"} else {spawn "metal_hit_fg_quiet"}} else stuff "shell fg" || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": bombs and rifle grenades played the bomb sound here and their own terrain burst at any height (air.inc and the ground block: ex_bomb_big, ex_air_big), and the 60 cm doubled the ground burst below 1 m; now only the look for those. Was: else stuff "shell fg"
					{spawn "metal_hit_fg"}
					else stuff "shell size_minimum apcr"	; 2026-12-24 godny merge: APCR hit visual by size (blast stays in {on pierce}, same size as the fall-through)
					{spawn "metal_hit_br_small_apcr"}
					;{blastwave c4 1 r0 1.5 r1 3}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell size_minimum"
					{spawn "metal_hit_br_small_ap"}
					;{blastwave c4 1 r0 1.5 r1 3}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_medium_apcr"
					{spawn "metal_hit_br_apcr"}
					;{blastwave c4 1 r0 3 r1 5}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_medium_no_filler"
					{spawn "metal_hit_br_ap"}
					;{blastwave c4 1 r0 3 r1 5}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_medium apcr"	; 2026-12-24 godny merge: APCR hit visual by size (blast stays in {on pierce}, same size as the fall-through)
					{spawn "metal_hit_br_apcr"}
					;{blastwave c4 1 r0 3 r1 5}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_medium"
					{spawn "metal_hit_br"}
					;{blastwave c4 1 r0 3 r1 5}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_big_apcr"
					{spawn "metal_hit_br_big_apcr"}
					;{blastwave c4 1 r0 4 r1 6}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_big apcr"	; 2026-12-24 godny merge: APCR hit visual by size (blast stays in {on pierce}, same size as the fall-through)
					{spawn "metal_hit_br_big_apcr"}
					;{blastwave c4 1 r0 4 r1 6}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_big_no_filler"	; 2026-11-29 (owner: "Add the big caliber no filler and fit it in design"): same hit as shell_big, as medium no-filler keeps the shell_medium blast
					{spawn "metal_hit_br_big"}
					;{blastwave c4 1 r0 4 r1 6}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_big"
					{spawn "metal_hit_br_big"}
					;{blastwave c4 1 r0 4 r1 6}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_verybig apcr"	; 2026-12-24 godny merge: APCR hit visual by size (blast stays in {on pierce}, same size as the fall-through)
					{spawn "metal_hit_br_big_apcr"}
					;{blastwave c4 1 r0 6 r1 9}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_big_apds"	; 2026-12-24 godny merge: APCR hit visual by size (blast stays in {on pierce}, same size as the fall-through)
					{spawn "metal_hit_br_big_apcr"}
					;{blastwave c4 1 r0 6 r1 9}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell"
					{spawn "metal_hit_br_max"}
					;{blastwave c4 1 r0 6 r1 9}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
				}
				else material "steelball"
				{spawn "metal_hit_bul"}
				;wood
				else material "wood"
				; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
				;   plasma branch removed, no ammunition, weapon or def in RobZ over vanilla carries the tag (inherited tags counted). Was: the chain
				;   opened with stuff "plasma" {spawn "ex_bul_plasma_air"}, then else stuff "beam".
				{if stuff "beam"
					{spawn "ex_bul_beam"}
					else stuff "wp_small"
					{if air {if not stuff "grenade" {spawn "ex_wp_small"}} else terrain_fx "water" {spawn "ex_wp_small"} else terrain_fx "shallow_water" {spawn "ex_wp_small"} else terrain_fx "deep_water" {spawn "ex_wp_small"} else terrain_fx "swamp" {spawn "ex_wp_small"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_small"}
					else stuff "wp_medium"
					{if air {if not stuff "grenade" {spawn "ex_wp_medium"}} else terrain_fx "water" {spawn "ex_wp_medium"} else terrain_fx "shallow_water" {spawn "ex_wp_medium"} else terrain_fx "deep_water" {spawn "ex_wp_medium"} else terrain_fx "swamp" {spawn "ex_wp_medium"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_medium"}
					else stuff "wp ammo big"
					{if air {if not stuff "grenade" {spawn "ex_wp_big"}} else terrain_fx "water" {spawn "ex_wp_big"} else terrain_fx "shallow_water" {spawn "ex_wp_big"} else terrain_fx "deep_water" {spawn "ex_wp_big"} else terrain_fx "swamp" {spawn "ex_wp_big"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_big"}
					else stuff "wp ammo"
					{if air {if not stuff "grenade" {spawn "ex_wp"}} else terrain_fx "water" {spawn "ex_wp"} else terrain_fx "shallow_water" {spawn "ex_wp"} else terrain_fx "deep_water" {spawn "ex_wp"} else terrain_fx "swamp" {spawn "ex_wp"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp"}
					else stuff "rifle_fg"
					{spawn "wood_hit_bul"}
					{spawn "ex_bul_heavy_inc"}
					else stuff "bullet"
					{spawn "wood_hit_bul"}
					else stuff "mortar"
					{spawn "wood_hit_fg"}
					else stuff "zenite"
					{spawn "wood_hit_bul"}
					else stuff "heat_small"
					{if air {spawn "ex_heat_small_hit"} else terrain_fx "water" {spawn "ex_heat_small_hit"} else terrain_fx "shallow_water" {spawn "ex_heat_small_hit"} else terrain_fx "deep_water" {spawn "ex_heat_small_hit"} else terrain_fx "swamp" {spawn "ex_heat_small_hit"} else {spawn "wood_hit_br"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_heat_small"} else {spawn "wood_hit_br"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": HEAT on wood showed the steel spark burst with the old metal_heat sound; now the new HEAT burst above 1 m; below 1 m the ground ex_heat_* plays, so only the wood hit look here. Was: {spawn "metal_hit_heat_small"}
					else stuff "heat_medium"
					{if air {spawn "ex_heat_medium_hit"} else terrain_fx "water" {spawn "ex_heat_medium_hit"} else terrain_fx "shallow_water" {spawn "ex_heat_medium_hit"} else terrain_fx "deep_water" {spawn "ex_heat_medium_hit"} else terrain_fx "swamp" {spawn "ex_heat_medium_hit"} else {spawn "wood_hit_br"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_heat_medium"} else {spawn "wood_hit_br"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": HEAT on wood showed the steel spark burst with the old metal_heat sound; now the new HEAT burst above 1 m; below 1 m the ground ex_heat_* plays, so only the wood hit look here. Was: {spawn "metal_hit_heat_medium"}
					else stuff "heat_big"
					{if air {spawn "ex_heat_big_hit"} else terrain_fx "water" {spawn "ex_heat_big_hit"} else terrain_fx "shallow_water" {spawn "ex_heat_big_hit"} else terrain_fx "deep_water" {spawn "ex_heat_big_hit"} else terrain_fx "swamp" {spawn "ex_heat_big_hit"} else {spawn "wood_hit_br"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_heat_big"} else {spawn "wood_hit_br"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": HEAT on wood showed the steel spark burst with the old metal_heat sound; now the new HEAT burst above 1 m; below 1 m the ground ex_heat_* plays, so only the wood hit look here. Was: {spawn "metal_hit_heat_big"}
					else stuff "medium_deep_fx bomb" {if air {spawn "ex_mort_big"} else terrain_fx "water" {spawn "ex_mort_big"} else terrain_fx "shallow_water" {spawn "ex_mort_big"} else terrain_fx "deep_water" {spawn "ex_mort_big"} else terrain_fx "swamp" {spawn "ex_mort_big"} else {spawn "wood_hit_br"}} else stuff "small_deep_fx bomb" {if air {spawn "ex_mort_big"} else terrain_fx "water" {spawn "ex_mort_big"} else terrain_fx "shallow_water" {spawn "ex_mort_big"} else terrain_fx "deep_water" {spawn "ex_mort_big"} else terrain_fx "swamp" {spawn "ex_mort_big"} else {spawn "wood_hit_br"}} else stuff "big shell fg bomb" {spawn "wood_hit_br"} else stuff "shell_big_mortar" {if air {spawn "ex_mort_big_wood"} else terrain_fx "water" {spawn "ex_mort_big_wood"} else terrain_fx "shallow_water" {spawn "ex_mort_big_wood"} else terrain_fx "deep_water" {spawn "ex_mort_big_wood"} else terrain_fx "swamp" {spawn "ex_mort_big_wood"} else {spawn "wood_hit_br_small"}} else stuff "shell size_minimum fg" {if air {spawn "ex_fg_minimum_hit"} else terrain_fx "water" {spawn "ex_fg_minimum"} else terrain_fx "shallow_water" {spawn "ex_fg_minimum"} else terrain_fx "deep_water" {spawn "ex_fg_minimum"} else terrain_fx "swamp" {spawn "ex_fg_minimum"} else {if stuff "small" {spawn "wood_hit_br_small"} else {spawn "wood_hit_br"}}} else stuff "shell small fg" {if air {spawn "ex_mort_sm_wood"} else terrain_fx "water" {spawn "ex_mort_sm_wood"} else terrain_fx "shallow_water" {spawn "ex_mort_sm_wood"} else terrain_fx "deep_water" {spawn "ex_mort_sm_wood"} else terrain_fx "swamp" {spawn "ex_mort_sm_wood"} else {spawn "wood_hit_br_small"}} else stuff "shell small"	; 2026-12-25 owner: "Fix the shell hits and the sounds": M-13, Panzerwerfer 42, 107-150 mm mortars and the small rockets keep their burst over water-type ground below 1 m (only a splash there); bombs unchanged. Was: else stuff "medium_deep_fx bomb" {if air {spawn "ex_mort_big"} else {spawn "wood_hit_br"}} else stuff "small_deep_fx bomb" {if air {spawn "ex_mort_big"} else {spawn "wood_hit_br"}} else stuff "big shell fg bomb" {spawn "wood_hit_br"} else stuff "shell_big_mortar" {if air {spawn "ex_mort_big_wood"} else {spawn "wood_hit_br_small"}} else stuff "shell small fg" {if air {spawn "ex_mort_sm_wood"} else {spawn "wood_hit_br_small"}} else stuff "shell small" || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": 107-150 mm mortars, BM-8, Calliope and the Nebelwerfer 41 on wood more than 1 m up gave only the vanilla splinters (no burst): now ex_mort_big_wood / ex_mort_sm_wood above 1 m (below 1 m the ground burst plays). Bombs: the terrain block gives ex_bomb_big at any height, so only the splinters (they played ex_mort_big on top). Was: else stuff "shell small". Review: the M-13 and Panzerwerfer 42 rows go before the bomb row, because air.inc gives those two rockets no burst above 1 m.
					{spawn "wood_hit_br_small"}
					else stuff "shell fg grenade" {if air {spawn "wood_hit_br"} else terrain_fx "water" {spawn "ex_mort_big"} else terrain_fx "shallow_water" {spawn "ex_mort_big"} else terrain_fx "deep_water" {spawn "ex_mort_big"} else terrain_fx "swamp" {spawn "ex_mort_big"} else {spawn "wood_hit_br"}} else stuff "size_maximum" {if air {spawn "wood_hit_br"} else terrain_fx "water" {spawn "ex_mort_big"} else terrain_fx "shallow_water" {spawn "ex_mort_big"} else terrain_fx "deep_water" {spawn "ex_mort_big"} else terrain_fx "swamp" {spawn "ex_mort_big"} else {spawn "wood_hit_br"}} else stuff "shell fg"	; 2026-12-25 owner: "Fix the shell hits and the sounds": rifle grenades, the 120 mm HE grenade and size_maximum rounds: air.inc bursts this round above 1 m and the ground block below 1 m, so only the hit look here, but over water-type ground (only a splash there) the burst stays. Was: else stuff "shell fg"
					{if air {if stuff "size_small" {spawn "ex_fg_small_hit"} else stuff "size_medium" {spawn "ex_fg_medium_hit"} else stuff "size_big" {spawn "ex_fg_big_hit"} else {spawn "ex_mort_big"}} else terrain_fx "water" {spawn "ex_mort_big"} else terrain_fx "shallow_water" {spawn "ex_mort_big"} else terrain_fx "deep_water" {spawn "ex_mort_big"} else terrain_fx "swamp" {spawn "ex_mort_big"} else {spawn "wood_hit_br"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": HE on wood played ex_mort_big at any height: below 1 m the ground block plays the burst of this round at this point, so only the hit look there; above 1 m and over water-type ground (water, shallow_water, deep_water, swamp: only a splash there) the burst stays. Was: {spawn "ex_mort_big"}
					else stuff "shell"
					{spawn "wood_hit_br"}
				}
				;concrete
				else material "concrete"
				; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
				;   plasma branch removed, no ammunition, weapon or def in RobZ over vanilla carries the tag (inherited tags counted). Was: the chain
				;   opened with stuff "plasma" {spawn "ex_bul_plasma_air"}, then else stuff "beam".
				{if stuff "beam"
					{spawn "ex_bul_beam"}

					else stuff "wp_small"
					{if air {if not stuff "grenade" {spawn "ex_wp_small"}} else terrain_fx "water" {spawn "ex_wp_small"} else terrain_fx "shallow_water" {spawn "ex_wp_small"} else terrain_fx "deep_water" {spawn "ex_wp_small"} else terrain_fx "swamp" {spawn "ex_wp_small"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_small"}
					else stuff "wp_medium"
					{if air {if not stuff "grenade" {spawn "ex_wp_medium"}} else terrain_fx "water" {spawn "ex_wp_medium"} else terrain_fx "shallow_water" {spawn "ex_wp_medium"} else terrain_fx "deep_water" {spawn "ex_wp_medium"} else terrain_fx "swamp" {spawn "ex_wp_medium"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_medium"}
					else stuff "wp ammo big"
					{if air {if not stuff "grenade" {spawn "ex_wp_big"}} else terrain_fx "water" {spawn "ex_wp_big"} else terrain_fx "shallow_water" {spawn "ex_wp_big"} else terrain_fx "deep_water" {spawn "ex_wp_big"} else terrain_fx "swamp" {spawn "ex_wp_big"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_big"}
					else stuff "wp ammo"
					{if air {if not stuff "grenade" {spawn "ex_wp"}} else terrain_fx "water" {spawn "ex_wp"} else terrain_fx "shallow_water" {spawn "ex_wp"} else terrain_fx "deep_water" {spawn "ex_wp"} else terrain_fx "swamp" {spawn "ex_wp"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp"}
					else stuff "rifle_fg"
					{spawn "stone_hit_bul"}
					{spawn "ex_bul_heavy_inc"}
					else stuff "bullet"
					{spawn "stone_hit_bul"}
					{spawn "ex_air_sm"}
					else stuff "zenite"
					{spawn "stone_hit_bul"}
					{spawn "ex_air_sm"}
					else stuff "heat_small"
					{if air {spawn "ex_heat_small_hit"} else terrain_fx "water" {spawn "ex_heat_small_hit"} else terrain_fx "shallow_water" {spawn "ex_heat_small_hit"} else terrain_fx "deep_water" {spawn "ex_heat_small_hit"} else terrain_fx "swamp" {spawn "ex_heat_small_hit"} else {spawn "stone_hit_br"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_heat_small"} else {spawn "stone_hit_br"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": HEAT on concrete showed the steel spark burst with the old metal_heat sound; now the new HEAT burst above 1 m; below 1 m the ground ex_heat_* plays, so only the stone hit look here. Was: {spawn "metal_hit_heat_small"}
					else stuff "heat_medium"
					{if air {spawn "ex_heat_medium_hit"} else terrain_fx "water" {spawn "ex_heat_medium_hit"} else terrain_fx "shallow_water" {spawn "ex_heat_medium_hit"} else terrain_fx "deep_water" {spawn "ex_heat_medium_hit"} else terrain_fx "swamp" {spawn "ex_heat_medium_hit"} else {spawn "stone_hit_br"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_heat_medium"} else {spawn "stone_hit_br"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": HEAT on concrete showed the steel spark burst with the old metal_heat sound; now the new HEAT burst above 1 m; below 1 m the ground ex_heat_* plays, so only the stone hit look here. Was: {spawn "metal_hit_heat_medium"}
					else stuff "heat_big"
					{if air {spawn "ex_heat_big_hit"} else terrain_fx "water" {spawn "ex_heat_big_hit"} else terrain_fx "shallow_water" {spawn "ex_heat_big_hit"} else terrain_fx "deep_water" {spawn "ex_heat_big_hit"} else terrain_fx "swamp" {spawn "ex_heat_big_hit"} else {spawn "stone_hit_br"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_heat_big"} else {spawn "stone_hit_br"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": HEAT on concrete showed the steel spark burst with the old metal_heat sound; now the new HEAT burst above 1 m; below 1 m the ground ex_heat_* plays, so only the stone hit look here. Was: {spawn "metal_hit_heat_big"}
					else stuff "small_deep_fx"
					{if air {spawn "ex_stone_hit_br"} else terrain_fx "water" {spawn "ex_stone_hit_br"} else terrain_fx "shallow_water" {spawn "ex_stone_hit_br"} else terrain_fx "deep_water" {spawn "ex_stone_hit_br"} else terrain_fx "swamp" {spawn "ex_stone_hit_br"} else {spawn "stone_hit_br"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": small rockets (small_deep_fx) on concrete played their burst at any height: below 1 m the ground block plays the burst of this round at this point, so only the hit look there; above 1 m and over water-type ground (water, shallow_water, deep_water, swamp: only a splash there) the burst stays. Was: {spawn "ex_stone_hit_br"}
					else stuff "medium_deep_fx" {if air {spawn "ex_stone_hit_br_big"} else terrain_fx "water" {spawn "ex_stone_hit_br_big"} else terrain_fx "shallow_water" {spawn "ex_stone_hit_br_big"} else terrain_fx "deep_water" {spawn "ex_stone_hit_br_big"} else terrain_fx "swamp" {spawn "ex_stone_hit_br_big"} else {spawn "stone_hit_br"}} else stuff "big shell fg bomb small" {if air {spawn "stone_hit_br"} else terrain_fx "water" {spawn "ex_stone_hit_br_small"} else terrain_fx "shallow_water" {spawn "ex_stone_hit_br_small"} else terrain_fx "deep_water" {spawn "ex_stone_hit_br_small"} else terrain_fx "swamp" {spawn "ex_stone_hit_br_small"} else {spawn "stone_hit_br"}} else stuff "big shell fg bomb" {if air {spawn "stone_hit_br"} else terrain_fx "water" {spawn "ex_stone_hit_br_big"} else terrain_fx "shallow_water" {spawn "ex_stone_hit_br_big"} else terrain_fx "deep_water" {spawn "ex_stone_hit_br_big"} else terrain_fx "swamp" {spawn "ex_stone_hit_br_big"} else {spawn "stone_hit_br"}} else stuff "size_maximum" {if air {spawn "stone_hit_br"} else terrain_fx "water" {spawn "ex_stone_hit_br_big"} else terrain_fx "shallow_water" {spawn "ex_stone_hit_br_big"} else terrain_fx "deep_water" {spawn "ex_stone_hit_br_big"} else terrain_fx "swamp" {spawn "ex_stone_hit_br_big"} else {spawn "stone_hit_br"}} else stuff "big shell fg grenade" {if air {spawn "stone_hit_br"} else terrain_fx "water" {spawn "ex_stone_hit_br_big"} else terrain_fx "shallow_water" {spawn "ex_stone_hit_br_big"} else terrain_fx "deep_water" {spawn "ex_stone_hit_br_big"} else terrain_fx "swamp" {spawn "ex_stone_hit_br_big"} else {spawn "stone_hit_br"}} else stuff "artillery_explosion small" {spawn "ex_stone_hit_br_small"} else stuff "outburst_small_nc" {spawn "ex_stone_hit_br_small"} else stuff "shell small fg"	; 2026-12-25 owner: "Fix the shell hits and the sounds": M-13 and Nebelwerfer 42 (medium_deep_fx: air.inc gives none) burst above 1 m only; bombs, size_maximum and the 120 mm HE grenade: air.inc bursts this round above 1 m and the ground block below 1 m, so only the hit look here, but over water-type ground (only a splash there) the burst stays; the script explosions artillery_explosion.small and outburst_small_nc keep the burst at any height (most grounds give them none). Was: else stuff "shell small fg"
					{if air {spawn "ex_stone_hit_br_small"} else terrain_fx "water" {spawn "ex_stone_hit_br_small"} else terrain_fx "shallow_water" {spawn "ex_stone_hit_br_small"} else terrain_fx "deep_water" {spawn "ex_stone_hit_br_small"} else terrain_fx "swamp" {spawn "ex_stone_hit_br_small"} else {spawn "stone_hit_br"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": 107-150 mm mortars and the Nebelwerfer 41: below 1 m the ground block plays the burst of this round at this point, so only the hit look there; above 1 m and over water-type ground (water, shallow_water, deep_water, swamp: only a splash there) the burst stays. Was: {spawn "ex_stone_hit_br_small"}
					else stuff "shell size_small fg"
					{if air {spawn "ex_stone_hit_br"} else terrain_fx "water" {spawn "ex_stone_hit_br"} else terrain_fx "shallow_water" {spawn "ex_stone_hit_br"} else terrain_fx "deep_water" {spawn "ex_stone_hit_br"} else terrain_fx "swamp" {spawn "ex_stone_hit_br"} else {spawn "stone_hit_br"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": 60-88 mm HE (size_small): below 1 m the ground block plays the burst of this round at this point, so only the hit look there; above 1 m and over water-type ground (water, shallow_water, deep_water, swamp: only a splash there) the burst stays. Was: {spawn "ex_stone_hit_br"}
					else stuff "big shell fg"
					{if air {spawn "ex_stone_hit_br_big"} else terrain_fx "water" {spawn "ex_stone_hit_br_big"} else terrain_fx "shallow_water" {spawn "ex_stone_hit_br_big"} else terrain_fx "deep_water" {spawn "ex_stone_hit_br_big"} else terrain_fx "swamp" {spawn "ex_stone_hit_br_big"} else {spawn "stone_hit_br"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": 100 mm and larger HE: below 1 m the ground block plays the burst of this round at this point, so only the hit look there; above 1 m and over water-type ground (water, shallow_water, deep_water, swamp: only a splash there) the burst stays. Was: {spawn "ex_stone_hit_br_big"}
					else stuff "shell size_minimum fg" {if air {spawn "ex_stone_hit_br_small"} else terrain_fx "water" {spawn "ex_stone_hit_br_small"} else terrain_fx "shallow_water" {spawn "ex_stone_hit_br_small"} else terrain_fx "deep_water" {spawn "ex_stone_hit_br_small"} else terrain_fx "swamp" {spawn "ex_stone_hit_br_small"} else {spawn "stone_hit_br"}} else stuff "shell_super fg" {if air {spawn "ex_stone_hit_br_big"} else terrain_fx "water" {spawn "ex_stone_hit_br_big"} else terrain_fx "shallow_water" {spawn "ex_stone_hit_br_big"} else terrain_fx "deep_water" {spawn "ex_stone_hit_br_big"} else terrain_fx "swamp" {spawn "ex_stone_hit_br_big"} else {spawn "stone_hit_br"}} else stuff "shell small"	; 2026-12-25 owner: "Fix the shell hits and the sounds": 28-57 mm HE and the 60 cm: the burst also over water-type ground below 1 m (only a splash there), as the other HE rows. Was: else stuff "shell size_minimum fg" {if air {spawn "ex_stone_hit_br_small"} else {spawn "stone_hit_br"}} else stuff "shell_super fg" {if air {spawn "ex_stone_hit_br_big"} else {spawn "stone_hit_br"}} else stuff "shell small" || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": 28-57 mm HE and the 60 cm on concrete more than 1 m up gave only the vanilla stone_hit_br (no burst): now the new stone burst of the size above 1 m (below 1 m the ground burst plays, so the old look there). The medium mortars were left: all carry the grenade tag and get ex_air_big from air.inc. Was: else stuff "shell small"
					{spawn	"stone_hit_br_small"}
					else
					{spawn	"stone_hit_br"}
				}
				;sand
				else material "sand"
				{if stuff "zenite"
					{spawn "ex_air_sm"}
					{spawn "sand_hit_bul"}
					else stuff "wp_small"
					{if air {if not stuff "grenade" {spawn "ex_wp_small"}} else terrain_fx "water" {spawn "ex_wp_small"} else terrain_fx "shallow_water" {spawn "ex_wp_small"} else terrain_fx "deep_water" {spawn "ex_wp_small"} else terrain_fx "swamp" {spawn "ex_wp_small"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_small"}
					else stuff "wp_medium"
					{if air {if not stuff "grenade" {spawn "ex_wp_medium"}} else terrain_fx "water" {spawn "ex_wp_medium"} else terrain_fx "shallow_water" {spawn "ex_wp_medium"} else terrain_fx "deep_water" {spawn "ex_wp_medium"} else terrain_fx "swamp" {spawn "ex_wp_medium"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_medium"}
					else stuff "wp ammo big"
					{if air {if not stuff "grenade" {spawn "ex_wp_big"}} else terrain_fx "water" {spawn "ex_wp_big"} else terrain_fx "shallow_water" {spawn "ex_wp_big"} else terrain_fx "deep_water" {spawn "ex_wp_big"} else terrain_fx "swamp" {spawn "ex_wp_big"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp_big"}
					else stuff "wp ammo"
					{if air {if not stuff "grenade" {spawn "ex_wp"}} else terrain_fx "water" {spawn "ex_wp"} else terrain_fx "shallow_water" {spawn "ex_wp"} else terrain_fx "deep_water" {spawn "ex_wp"} else terrain_fx "swamp" {spawn "ex_wp"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": the WP puff played here and in the terrain block below 1 m (and above 1 m for "wp grenade" rounds in air.inc); now only above 1 m for rounds air.inc does not cover, and below 1 m over water-type ground where the terrain plays no puff. Was: {spawn "ex_wp"}
					else stuff "heat_small"
					{if air {spawn "ex_heat_small_hit"} else terrain_fx "water" {spawn "ex_heat_small_hit"} else terrain_fx "shallow_water" {spawn "ex_heat_small_hit"} else terrain_fx "deep_water" {spawn "ex_heat_small_hit"} else terrain_fx "swamp" {spawn "ex_heat_small_hit"} else {spawn "sand_hit_small"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_heat_small"} else {spawn "sand_hit_small"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": HEAT on sand showed the steel spark burst with the old metal_heat sound; now the new HEAT burst above 1 m; below 1 m the ground ex_heat_* plays, so only the sand hit look here. Was: {spawn "metal_hit_heat_small"}
					else stuff "heat_medium"
					{if air {spawn "ex_heat_medium_hit"} else terrain_fx "water" {spawn "ex_heat_medium_hit"} else terrain_fx "shallow_water" {spawn "ex_heat_medium_hit"} else terrain_fx "deep_water" {spawn "ex_heat_medium_hit"} else terrain_fx "swamp" {spawn "ex_heat_medium_hit"} else {spawn "sand_hit_small"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_heat_medium"} else {spawn "sand_hit_small"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": HEAT on sand showed the steel spark burst with the old metal_heat sound; now the new HEAT burst above 1 m; below 1 m the ground ex_heat_* plays, so only the sand hit look here. Was: {spawn "metal_hit_heat_medium"}
					else stuff "heat_big"
					{if air {spawn "ex_heat_big_hit"} else terrain_fx "water" {spawn "ex_heat_big_hit"} else terrain_fx "shallow_water" {spawn "ex_heat_big_hit"} else terrain_fx "deep_water" {spawn "ex_heat_big_hit"} else terrain_fx "swamp" {spawn "ex_heat_big_hit"} else {spawn "sand_hit_small"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": over water the terrain block only splashes, so the target keeps its burst there below 1 m. Was: {if air {spawn "ex_heat_big"} else {spawn "sand_hit_small"}} || earlier note: 2026-12-25 owner: "Fix the missing ones as you see fit": HEAT on sand showed the steel spark burst with the old metal_heat sound; now the new HEAT burst above 1 m; below 1 m the ground ex_heat_* plays, so only the sand hit look here. Was: {spawn "metal_hit_heat_big"}
					else stuff "mortar smoke" {spawn "ex_mort_sm"} else stuff "mortar grenade" {if air {spawn "sand_hit_small"} else terrain_fx "water" {spawn "ex_mort_sm"} else terrain_fx "shallow_water" {spawn "ex_mort_sm"} else terrain_fx "deep_water" {spawn "ex_mort_sm"} else terrain_fx "swamp" {spawn "ex_mort_sm"} else {spawn "sand_hit_small"}} else stuff "mortar"	; 2026-12-25 owner: "Fix the shell hits and the sounds": light mortars (grenade tag): air.inc bursts this round above 1 m and the ground block below 1 m, so only the hit look here, but over water-type ground (only a splash there) the burst stays; the 2 inch smoke round has no terrain burst, so it keeps ex_mort_sm as before. Was: else stuff "mortar"
					{if air {spawn "ex_mort_sm"} else terrain_fx "water" {spawn "ex_mort_sm"} else terrain_fx "shallow_water" {spawn "ex_mort_sm"} else terrain_fx "deep_water" {spawn "ex_mort_sm"} else terrain_fx "swamp" {spawn "ex_mort_sm"} else {spawn "sand_hit_small"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": other light mortars: below 1 m the ground block plays the burst of this round at this point, so only the hit look there; above 1 m and over water-type ground (water, shallow_water, deep_water, swamp: only a splash there) the burst stays. Was: {spawn "ex_mort_sm"}
					else stuff "medium_deep_fx" {if air {spawn "ex_mort_big"} else terrain_fx "water" {spawn "ex_mort_big"} else terrain_fx "shallow_water" {spawn "ex_mort_big"} else terrain_fx "deep_water" {spawn "ex_mort_big"} else terrain_fx "swamp" {spawn "ex_mort_big"} else {spawn "sand_hit_small"}} else stuff "small_deep_fx" {if air {spawn "ex_mort_big"} else terrain_fx "water" {spawn "ex_mort_big"} else terrain_fx "shallow_water" {spawn "ex_mort_big"} else terrain_fx "deep_water" {spawn "ex_mort_big"} else terrain_fx "swamp" {spawn "ex_mort_big"} else {spawn "sand_hit_small"}} else stuff "artillery_explosion small" {spawn "ex_mort_big"} else stuff "outburst_small_nc" {spawn "ex_mort_big"} else stuff "big shell fg bomb" {if air {spawn "sand_hit_small"} else terrain_fx "water" {spawn "ex_mort_big"} else terrain_fx "shallow_water" {spawn "ex_mort_big"} else terrain_fx "deep_water" {spawn "ex_mort_big"} else terrain_fx "swamp" {spawn "ex_mort_big"} else {spawn "sand_hit_small"}} else stuff "size_maximum" {if air {spawn "sand_hit_small"} else terrain_fx "water" {spawn "ex_mort_big"} else terrain_fx "shallow_water" {spawn "ex_mort_big"} else terrain_fx "deep_water" {spawn "ex_mort_big"} else terrain_fx "swamp" {spawn "ex_mort_big"} else {spawn "sand_hit_small"}} else stuff "shell size_minimum fg" {if air {spawn "ex_fg_minimum_hit"} else terrain_fx "water" {spawn "ex_fg_minimum"} else terrain_fx "shallow_water" {spawn "ex_fg_minimum"} else terrain_fx "deep_water" {spawn "ex_fg_minimum"} else terrain_fx "swamp" {spawn "ex_fg_minimum"} else {spawn "sand_hit_small"}} else stuff "shell fg grenade" {if air {spawn "sand_hit_small"} else terrain_fx "water" {spawn "ex_mort_big"} else terrain_fx "shallow_water" {spawn "ex_mort_big"} else terrain_fx "deep_water" {spawn "ex_mort_big"} else terrain_fx "swamp" {spawn "ex_mort_big"} else {spawn "sand_hit_small"}} else stuff "shell fg"	; 2026-12-25 owner: "Fix the shell hits and the sounds": rockets with *_deep_fx (air.inc gives none) burst above 1 m only; bombs, size_maximum and rifle grenades: air.inc bursts this round above 1 m and the ground block below 1 m, so only the hit look here, but over water-type ground (only a splash there) the burst stays; artillery_explosion.small and outburst_small_nc keep the burst at any height (most grounds give them none). Was: else stuff "shell fg"
					{if air {if stuff "size_small" {spawn "ex_fg_small_hit"} else stuff "size_medium" {spawn "ex_fg_medium_hit"} else stuff "size_big" {spawn "ex_fg_big_hit"} else {spawn "ex_mort_big"}} else terrain_fx "water" {spawn "ex_mort_big"} else terrain_fx "shallow_water" {spawn "ex_mort_big"} else terrain_fx "deep_water" {spawn "ex_mort_big"} else terrain_fx "swamp" {spawn "ex_mort_big"} else {spawn "sand_hit_small"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": HE on sand played ex_mort_big at any height: below 1 m the ground block plays the burst of this round at this point, so only the hit look there; above 1 m and over water-type ground (water, shallow_water, deep_water, swamp: only a splash there) the burst stays. Was: {spawn "ex_mort_big"}
					else stuff "cumulative_tiny bazooka" {if air {spawn "ex_grenade_sm"} else terrain_fx "water" {spawn "ex_grenade_sm"} else terrain_fx "shallow_water" {spawn "ex_grenade_sm"} else terrain_fx "deep_water" {spawn "ex_grenade_sm"} else terrain_fx "swamp" {spawn "ex_grenade_sm"} else {spawn "sand_hit_small"}} else stuff "ap2 bazooka" {if air {spawn "ex_fg_minimum"} else terrain_fx "puddle" {spawn "ex_fg_minimum"} else terrain_fx "water" {spawn "ex_fg_minimum"} else terrain_fx "shallow_water" {spawn "ex_fg_minimum"} else terrain_fx "deep_water" {spawn "ex_fg_minimum"} else terrain_fx "swamp" {spawn "ex_fg_minimum"} else {spawn "sand_hit_small"}} else stuff "ap3 bazooka" {if air {spawn "ex_fg_minimum"} else terrain_fx "puddle" {spawn "ex_fg_minimum"} else terrain_fx "water" {spawn "ex_fg_minimum"} else terrain_fx "shallow_water" {spawn "ex_fg_minimum"} else terrain_fx "deep_water" {spawn "ex_fg_minimum"} else terrain_fx "swamp" {spawn "ex_fg_minimum"} else {spawn "sand_hit_small"}} else stuff "bazooka"
					{if air {spawn "ex_air_big"} else terrain_fx "puddle" {if stuff "ap2" {spawn "ex_air_big"} else stuff "ap3" {spawn "ex_air_big"} else {spawn "sand_hit_small"}} else terrain_fx "water" {spawn "ex_air_big"} else terrain_fx "shallow_water" {spawn "ex_air_big"} else terrain_fx "deep_water" {spawn "ex_air_big"} else terrain_fx "swamp" {spawn "ex_air_big"} else {spawn "sand_hit_small"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": launchers on sand played ex_air_big at any height: below 1 m the ground block plays the burst of this round at this point, so only the hit look there; above 1 m and over water-type ground (water, shallow_water, deep_water, swamp: only a splash there) the burst stays; the k98 ap2/ap3 grenades also on puddle (puddle gives them none). Was: {spawn "ex_air_big"}
					else stuff "rifle_fg"
					{spawn "sand_hit_small"}
					{spawn "ex_bul_heavy_inc"}
					else
					{spawn "sand_hit_small"}
				}
				;ice
				else material "ice"
				{if stuff "shell fg zenite" {if air {spawn "ex_mort_sm_snow"} else terrain_fx "puddle" {spawn "ex_mort_sm_snow"} else terrain_fx "water" {spawn "ex_mort_sm_snow"} else terrain_fx "shallow_water" {spawn "ex_mort_sm_snow"} else terrain_fx "deep_water" {spawn "ex_mort_sm_snow"} else terrain_fx "swamp" {spawn "ex_mort_sm_snow"} else {spawn "snow_hit_small"}} else stuff "medium_deep_fx" {if air {spawn "ex_mort_sm_snow"} else terrain_fx "water" {spawn "ex_mort_sm_snow"} else terrain_fx "shallow_water" {spawn "ex_mort_sm_snow"} else terrain_fx "deep_water" {spawn "ex_mort_sm_snow"} else terrain_fx "swamp" {spawn "ex_mort_sm_snow"} else {spawn "snow_hit_small"}} else stuff "small_deep_fx" {if air {spawn "ex_mort_sm_snow"} else terrain_fx "water" {spawn "ex_mort_sm_snow"} else terrain_fx "shallow_water" {spawn "ex_mort_sm_snow"} else terrain_fx "deep_water" {spawn "ex_mort_sm_snow"} else terrain_fx "swamp" {spawn "ex_mort_sm_snow"} else {spawn "snow_hit_small"}} else stuff "artillery_explosion small" {spawn "ex_mort_sm_snow"} else stuff "outburst_small_nc" {spawn "ex_mort_sm_snow"} else stuff "big shell fg bomb" {if air {spawn "snow_hit_small"} else terrain_fx "water" {spawn "ex_mort_sm_snow"} else terrain_fx "shallow_water" {spawn "ex_mort_sm_snow"} else terrain_fx "deep_water" {spawn "ex_mort_sm_snow"} else terrain_fx "swamp" {spawn "ex_mort_sm_snow"} else {spawn "snow_hit_small"}} else stuff "size_maximum" {if air {spawn "snow_hit_small"} else terrain_fx "water" {spawn "ex_mort_sm_snow"} else terrain_fx "shallow_water" {spawn "ex_mort_sm_snow"} else terrain_fx "deep_water" {spawn "ex_mort_sm_snow"} else terrain_fx "swamp" {spawn "ex_mort_sm_snow"} else {spawn "snow_hit_small"}} else stuff "shell size_minimum fg" {if air {spawn "ex_fg_minimum_w"} else terrain_fx "water" {spawn "ex_fg_minimum_w"} else terrain_fx "shallow_water" {spawn "ex_fg_minimum_w"} else terrain_fx "deep_water" {spawn "ex_fg_minimum_w"} else terrain_fx "swamp" {spawn "ex_fg_minimum_w"} else {spawn "snow_hit_small"}} else stuff "shell fg grenade" {if air {spawn "snow_hit_small"} else terrain_fx "water" {spawn "ex_mort_sm_snow"} else terrain_fx "shallow_water" {spawn "ex_mort_sm_snow"} else terrain_fx "deep_water" {spawn "ex_mort_sm_snow"} else terrain_fx "swamp" {spawn "ex_mort_sm_snow"} else {spawn "snow_hit_small"}} else stuff "shell fg"	; 2026-12-25 owner: "Fix the shell hits and the sounds": 20-40 mm AA HE (puddle gives them none, so they keep it there too) and rockets with *_deep_fx burst above 1 m; bombs, size_maximum and rifle grenades: air.inc bursts this round above 1 m and the ground block below 1 m, so only the hit look here, but over water-type ground (only a splash there) the burst stays; artillery_explosion.small and outburst_small_nc keep the burst at any height. Was: {if stuff "shell fg"
					{if air {spawn "ex_mort_sm_snow"} else terrain_fx "water" {spawn "ex_mort_sm_snow"} else terrain_fx "shallow_water" {spawn "ex_mort_sm_snow"} else terrain_fx "deep_water" {spawn "ex_mort_sm_snow"} else terrain_fx "swamp" {spawn "ex_mort_sm_snow"} else {spawn "snow_hit_small"}}	; 2026-12-25 owner: "Fix the shell hits and the sounds": HE on ice played ex_mort_sm_snow at any height: below 1 m the ground block plays the burst of this round at this point, so only the hit look there; above 1 m and over water-type ground (water, shallow_water, deep_water, swamp: only a splash there) the burst stays. Was: {spawn "ex_mort_sm_snow"}
					else
					{spawn "snow_hit_small"}
				}
			}
		}
)

; robz_he_material_fx: debris of what an HE shell hits, beside its burst; effects only. The files are fxvariety.py's (AS64).
(define "robz_he_material_fx"
		{if stuff "shell fg"
			{if volume "bole"	; a tree's trunk, in every tree of the game and of the mod
			{if stuff "shell size_minimum fg" {spawn "he_hit_tree_minimum"} else stuff "shell size_small fg" {spawn "he_hit_tree_small"} else stuff "shell size_medium fg" {spawn "he_hit_tree_medium"}} {if not terrain_fx "snow" {if stuff "shell size_minimum fg" {spawn "he_hit_leaves_minimum"} else stuff "shell size_small fg" {spawn "he_hit_leaves_small"} else stuff "shell size_medium fg" {spawn "he_hit_leaves_medium"}}}
			else material "wood"
			{if stuff "shell size_minimum fg" {spawn "he_hit_wood_minimum"} else stuff "shell size_small fg" {spawn "he_hit_wood_small"} else stuff "shell size_medium fg" {spawn "he_hit_wood_medium"}}
			else material "concrete"
			{if stuff "shell size_minimum fg" {spawn "he_hit_concrete_minimum"} else stuff "shell size_small fg" {spawn "he_hit_concrete_small"} else stuff "shell size_medium fg" {spawn "he_hit_concrete_medium"}}
			else material "rock"
			{if stuff "shell size_minimum fg" {spawn "he_hit_rock_minimum"} {if air {spawn "ex_fg_minimum_hit"}} else stuff "shell size_small fg" {spawn "he_hit_rock_small"} {if air {spawn "ex_fg_small_hit"}} else stuff "shell size_medium fg" {spawn "he_hit_rock_medium"} {if air {spawn "ex_fg_medium_hit"}}}
			else material "sand"
			{if stuff "shell size_minimum fg" {spawn "he_hit_sand_minimum"} else stuff "shell size_small fg" {spawn "he_hit_sand_small"} else stuff "shell size_medium fg" {spawn "he_hit_sand_medium"}}
			else material "steel"
			{if stuff "shell size_minimum fg" {spawn "he_hit_steel_minimum"} else stuff "shell size_small fg" {spawn "he_hit_steel_small"} else stuff "shell size_medium fg" {spawn "he_hit_steel_medium"}}
			else material "straw"
			{if stuff "shell size_minimum fg" {spawn "he_hit_straw_minimum"} {if air {spawn "ex_fg_minimum_hit"}} else stuff "shell size_small fg" {spawn "he_hit_straw_small"} {if air {spawn "ex_fg_small_hit"}} else stuff "shell size_medium fg" {spawn "he_hit_straw_medium"} {if air {spawn "ex_fg_medium_hit"}}}
			else material "glass"
			{if stuff "shell size_minimum fg" {spawn "he_hit_glass_minimum"} {if air {spawn "ex_fg_minimum_hit"}} else stuff "shell size_small fg" {spawn "he_hit_glass_small"} {if air {spawn "ex_fg_small_hit"}} else stuff "shell size_medium fg" {spawn "he_hit_glass_medium"} {if air {spawn "ex_fg_medium_hit"}}}
			}
			else air	; a shaped charge breaks off less; lower down the rules above have a burst with debris
			{if material "wood"
			{if stuff "heat_small" {spawn "he_hit_wood_minimum"} else stuff "heat_medium" {spawn "he_hit_wood_minimum"} else stuff "heat_big" {spawn "he_hit_wood_small"}}
			else material "concrete"
			{if stuff "heat_small" {spawn "he_hit_concrete_minimum"} else stuff "heat_medium" {spawn "he_hit_concrete_minimum"} else stuff "heat_big" {spawn "he_hit_concrete_small"}}
			else material "rock"
			{if stuff "heat_small" {spawn "he_hit_rock_minimum"} else stuff "heat_medium" {spawn "he_hit_rock_minimum"} else stuff "heat_big" {spawn "he_hit_rock_small"}}
			else material "sand"
			{if stuff "heat_small" {spawn "he_hit_sand_minimum"} else stuff "heat_medium" {spawn "he_hit_sand_minimum"} else stuff "heat_big" {spawn "he_hit_sand_small"}}
			else material "straw"
			{if stuff "heat_small" {spawn "he_hit_straw_minimum"} else stuff "heat_medium" {spawn "he_hit_straw_minimum"} else stuff "heat_big" {spawn "he_hit_straw_small"}}
			else material "glass"
			{if stuff "heat_small" {spawn "he_hit_glass_minimum"} else stuff "heat_medium" {spawn "he_hit_glass_minimum"} else stuff "heat_big" {spawn "he_hit_glass_small"}}
			}
		}
)

{"generic"
	{on bullet_hit
		("robz_hit_fx")
		{if not under_water ("robz_he_material_fx")}
	}
	; 2026-11-30 owner: "54.4 b": the spall blast of AP-type rounds on steel, moved here from {on bullet_hit} above.
	; {on pierce} runs once for each plate the round goes through (eBullet.cpp:888-891); a hit that does not
	; go through, and the strikes before and after a ricochet, give no spall blast now. Same class order and
	; blast sizes as the bullet_hit steel chain; classes without a blast keep an empty branch so they never
	; fall through to the "shell" catch-all (eIA_If.cpp:146-167 and eIA_Generic.cpp:559-567: empty is allowed).
	{on pierce
		{if not under_water
			; ALERT robz_dead_tag_returned (2026-12-03, owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
			;   a round carries plasma or size4 again; their branches were removed from this handler. Costs two tag tests per call.
			{if stuff "plasma" {con "ROBZ-ALERT robz_dead_tag_returned: a round carries plasma, its removed branches are needed again, in generic.inc pierce"} else stuff "size4" {con "ROBZ-ALERT robz_dead_tag_returned: a round carries size4, its removed branches are needed again, in generic.inc pierce"}}
			{if material "steel"
				; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
				;   plasma branch removed (empty here), no ammunition, weapon or def in RobZ over vanilla carries the tag. Was: the chain opened
				;   with stuff "plasma", then else stuff "beam".
				{if stuff "beam"
				else stuff "wp_small"
				else stuff "wp_medium"
				else stuff "wp ammo big"
				else stuff "wp ammo"
				else stuff "bullet hmgun inc"
				else stuff "bullet hmgun"
				else stuff "rifle_fg"
				else stuff "bullet"
				else stuff "mortar"
				else stuff "zenite"
				else stuff "rocketlauncher"
				; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
				;   size4 branch removed (empty here), no ammunition, weapon or def in RobZ over vanilla carries the tag. Was:
				;				else stuff "size4"
				else stuff "heat_small"
				else stuff "heat_medium"
				else stuff "heat_big"
				else stuff "shell size_minimum fg"
				else stuff "shell size_small fg"
				else stuff "shell size_medium fg"
				else stuff "shell size_big fg"
				else stuff "shell size_maximum fg"
				else stuff "shell shell_small_apcr"
				else stuff "shell shell_small_no_filler"
				else stuff "shell shell_small"
				else stuff "shell fg"
				else stuff "shell size_minimum"
				{blastwave c4 1 r0 1.5 r1 3}
				else stuff "shell shell_medium_apcr"
				{blastwave c4 1 r0 3 r1 5}
				else stuff "shell shell_medium_no_filler"
				{blastwave c4 1 r0 3 r1 5}
				else stuff "shell shell_medium"
				{blastwave c4 1 r0 3 r1 5}
				else stuff "shell shell_big_apcr"
				{blastwave c4 1 r0 4 r1 6}
				else stuff "shell shell_big_no_filler"
				{blastwave c4 1 r0 4 r1 6}
				else stuff "shell shell_big"
				{blastwave c4 1 r0 4 r1 6}
				else stuff "shell"
				{blastwave c4 1 r0 6 r1 9}
				; ALERT robz_ap_steel_blast_smoke_round (notes/robz-script-alerts.md): one test, on this rare path only
				{if stuff "sm" {con "ROBZ-ALERT robz_ap_steel_blast_smoke_round: a smoke round went through steel and got the catch-all spall blast (6-9 m), in generic.inc on pierce"}}
				}
			}
		}
	}
}
{"bullet"
;{on spawn
;	{delay 0
;		{volumes disable bullet}
;		{volumes enable contact}
;						;prevent destroing at spawn moment
;	}
;	{delay 4
;		;{stop_sound "tracer"}
;		;{volumes enable bullet}
;	}
;	{impulse up 0 0}
;	{link_sound "tracer" "weapon/shot/tracer"}
;	{play_sound "tracer"}
;}
}

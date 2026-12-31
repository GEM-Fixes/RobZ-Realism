;SDL
{"road"
	{on hit
		{spawn "spheredust_small_short"}
	}
	{on detonate
		{if stuff "molotov_coctail"
			{spawn "ex_molot"}
			{spawn "fire_molot_ground"}
			{spawn "fire_shellhole"}
			else stuff "big smoke"
			{spawn "ex_arm_big"}
			{spawn "smoke_shell"}
			; 2026-12-22 (owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"): B-23, the 2 inch
			;   smoke round (tags mortar smoke) by its {tag} words. It made smoke here before too, by the branch sm below: the words
			;   of the file name (mortar50.eng.sm.ammo) are tags as well.
			else stuff "mortar smoke"
			{spawn "smoke_shell"}
			else stuff "medium_smoke"
			{spawn "ex_arm_big"}
			{spawn "smoke_shell_medium"}
			else stuff "big_smoke"
			{spawn "ex_arm_big"}
			{spawn "smoke_shell_big"}
			;------------------ Normand Pack
			else stuff "big sm"		;for smoke shell
			{spawn "ex_arm_big"}
			{spawn "smoke_shell"}
			else stuff "sm"		;for smoke shell
			{spawn "smoke_shell"}
			else stuff "nbk"
			{spawn "smoke_shell"}
;			else stuff "mortar_ab_light"	; 2026-12-05 owner: "Do all suggested. Fix the ones you left unchanged as you think best." (job leftfix): no stuff in the mod or the base game carries the tag mortar_ab_light, the branch never ran; kept as comment, was a live branch
;			{spawn "mortar_ab_light_ground"}
			;------------------ Normand Pack
			;------------------ HEAT FX
			else stuff "heat_small"
			{spawn "ex_heat_small"}
			{spawn "crater_small_land" terrain_texmod}
			else stuff "heat_medium"
			{spawn "ex_heat_medium"}
			{spawn "crater_small_land" terrain_texmod}
			else stuff "heat_big"
			{spawn "ex_heat_big"}
			{spawn "crater_small" terrain_texmod}
			;------------------ HEAT FX
			;------------------ radioman arty call-in -------------------

			else stuff "mortar_flaer"
			{spawn "mortar_explosion_flaer"}
			else stuff "mortar_explosion"
			{spawn "ex_fg_medium_mortar"}
			{spawn "grenade_at_shellhole" terrain_texmod}

			else stuff "mortar_60_flare"
			{spawn "mortar_explosion_60"}
			else stuff "artillery_105_flare"
			{spawn "artillery_explosion_105"}
			else stuff "artillery_155_flare"
			{spawn "artillery_explosion_155"}
			else stuff "artillery_240_flare"
			{spawn "artillery_explosion_240"}
			else stuff "airstrike_rp3_flare"
			{spawn "airstrike_rp3"}
			else stuff "artillery_explosion_240"
			{spawn "ex_fg_maximum"}
			{spawn "crater_big" terrain_texmod}

			;------------------ radioman arty call-in -------------------
			else stuff "ap2 shell"
			{spawn "ex_fg_minimum"}
			else stuff "ap3 shell"
			{spawn "ex_fg_minimum"}
			else stuff "small_deep_fx shell_big fg"	; 2026-12-31 owner: burst size by filler: 2.3 to 3.2 kg rocket as a 120 mm mortar
			{spawn "ex_fg_big_mortar"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "small_deep_fx shell_verybig fg"	; 2026-12-31 owner: burst size by filler: 2.3 to 3.2 kg rocket as a 120 mm mortar
			{spawn "ex_fg_big_mortar"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "shell_verybig bomb"	; 2026-12-31 owner: burst size by filler: 5 in aircraft rocket, 3.4 kg
			{spawn "ex_fg_big_mortar"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "bullet114 fg"	; 2026-12-31 owner: burst size by filler: 114 mm as 105 mm, 1.8 to 2 kg
			{spawn "ex_fg_medium"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "bullet114_fin fg"	; 2026-12-31 owner: burst size by filler: 114 mm as 105 mm, 1.8 to 2 kg
			{spawn "ex_fg_medium"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "wp grenade"
			{spawn "ex_wp"}
			else stuff "bullet15"
			{spawn "ex_bul_heavy"}
			else stuff "incendiary_med"
			{spawn "ex_incendiary_med"}
			else stuff "nebel incendiary"
			{spawn "ex_incendiary"}
			else stuff "mortar_fg_medium"	; 2026-12-31 owner: burst size by filler: 81 to 90 mm mortar as a 75 mm shell
			{spawn "ex_fg_small"}
			{spawn "grenade_at_shellhole" terrain_texmod}
			else stuff "small_deep_fx"
			{spawn "ex_fg_small_deep"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "medium_deep_fx"
			{spawn "ex_fg_medium_deep"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "artillery_explosion_mega"
			{spawn "ex_fg_mega"}
			{spawn "crater_norm_land_big" terrain_texmod}
			else stuff "sturmtiger ammo"
			{spawn "ex_fg_380"}
			{spawn "crater_big" terrain_texmod}
			else stuff "bullet600 ammo"
			{spawn "ex_fg_mega"}
			{spawn "crater_norm_land_big" terrain_texmod}
			else stuff "shell_super fg"	; 2026-12-31 owner: burst size by filler: bombs of 120 kg, 300 mm rocket (29 kg)
			{spawn "ex_fg_maximum"}
			{spawn "crater_big" terrain_texmod}
			else stuff "wp_small"
			{spawn "ex_wp_small"}
			else stuff "wp_medium"
			{spawn "ex_wp_medium"}
			else stuff "wp ammo big"
			{spawn "ex_wp_big"}
			else stuff "wp ammo"
			{spawn "ex_wp"}
			else stuff "dynamite"
			{spawn "ex_satchel"}	; 2026-12-25 owner: "Fix the shell hits and the sounds": a charge of 2 to 3 kg is not a 100 kg bomb: sound of a 15 cm shell, same look. Was: {spawn "ex_bomb_big"}
			{spawn "shellhole_big_road"}
			else stuff "grenade big"
			{spawn "ex_grenade_big"}
			{spawn "grenade_at_shellhole" terrain_texmod}
			else stuff "grenade"
			{spawn "ex_grenade_sm"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "beam"
			{spawn "ex_bul_beam"}
			else stuff "plasma"
			{spawn "ex_bul_plasma"}
			else stuff "small bullet"
			{spawn "ex_bul_sm"}
			else stuff "zenite fg"
			{spawn "ex_fg_zenite"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "zenite"
			{spawn "ex_bul_zenit"}
			{spawn "shellhole_small"}
			else stuff "bullet20 airplane"	; 2026-12-31 owner: "Fix all but the disabled maps": 20 and 23 mm aircraft guns (shell/bullet20.airplane.ammo has no tag zenite), as "zenite" above. Was: no branch, hit unseen and silent
			{spawn "ex_bul_zenit"}
			{spawn "shellhole_small"}
			else stuff "bullet hmgun inc"
			{spawn "ex_bul_heavy"}
			{spawn "ex_bul_heavy_inc"}
			else stuff "bullet hmgun"
			{spawn "ex_bul_heavy"}
			else stuff "rifle_fg"
			{spawn "ex_bul_big"}
			{spawn "ex_bul_heavy_inc"}
			else stuff "bullet"
			{spawn "ex_bul_big"}
			else stuff "mortar"
			{spawn "ex_mort_big"}
			{spawn "shellhole_big_road"}
			else stuff "shell_big_mortar"
			{spawn "ex_fg_big_mortar"}
			{spawn "crater_norm_land" terrain_texmod}
;			else stuff "big mortar_smoke"	; 2026-12-05 owner: "Do all suggested. Fix the ones you left unchanged as you think best." (job leftfix): no stuff in the mod or the base game carries the tag mortar_smoke, the branch never ran; kept as comment, was a live branch
;			{spawn "mortar_smoke"}
;			{spawn "spheredust_small_short"}
			else stuff "mortar"
			{spawn "ex_bomb_big"}
			{spawn "shellhole_big_road"}
			else stuff "shell size_minimum fg"
			{spawn "ex_fg_minimum"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "shell size_minimum"
			{spawn "ex_ap_minimum"}
			{spawn "shellhole_small"}
			else stuff "shell big size_small fg"
			{spawn "ex_fg_small"}
			{spawn "crater_small" terrain_texmod}
			else stuff "shell size_small fg"
			{spawn "ex_fg_small"}
			{spawn "crater_small_land" terrain_texmod}
			else stuff "shell size_small"
			{spawn "ex_ap_small"}
			{spawn "shellhole_small"}
			else stuff "shell size_medium fg"
			{spawn "ex_fg_medium"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "shell size_medium"
			{spawn "ex_ap_medium"}
			{spawn "shellhole_medium"}
			else stuff "shell size_big fg"
			{spawn "ex_fg_big"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "shell size_big"
			{spawn "ex_ap_big"}
			{spawn "shellhole_big"}
			else stuff "shell size_maximum"
			{spawn "ex_fg_maximum"}
			{spawn "crater_big" terrain_texmod}
			else stuff "ap shell"
			{spawn "ex_grenade_sm"}
			else stuff "big shell extra"
			{spawn "ex_bomb_big"}
			{spawn "crater_norm_road" terrain_texmod}
			else stuff "big shell fg bomb no_crater small"
			{spawn "shockwave"}
			{spawn "ex_anti_big"}
			{spawn "shellhole7"}
			else stuff "big shell fg bomb no_crater"
			{spawn "ex_bomb_big"}
			{spawn "shellhole7"}
			else stuff "big shell fg bomb"
			{spawn "ex_bomb_big"}
			{spawn "crater_norm_road" terrain_texmod}
			else stuff "mine s_mine"
			{spawn "ex_mine_ap_air"}
			else stuff "mine antipersonnel"
			{spawn "ex_mine_ap"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "mine antitank"	; 2026-12-31 owner: burst size by filler: 4 kg mine as a 120 mm mortar
			{spawn "ex_fg_big_mortar"}
			{spawn "shellhole_big_road"}
			else stuff "mine clockwork"
			{spawn "ex_anti_big"}
			{spawn "shellhole_big_road"}
			else stuff "dynamite_clockwork"
			{spawn "ex_bomb_big"}
			{spawn "shellhole_big_road"}
			else stuff "tnt_bag"
			{spawn "ex_bomb_big"}
			{spawn "shellhole_big_road"}
			else stuff "flaerammo"
			{spawn "artillery_explosion_flaer"}
		}
	}
}

{"country_road" ;willage road
	{on hit
		{if min_mass 100
			{if effector "tree"
				{spawn "tree_crush"}
				else
				{spawn "spheredust_small"}
			}
			else min_mass 10
			{spawn "spheredust_small_short"}
		}
	}
	{on detonate
		{if stuff "molotov_coctail"
			{spawn "ex_molot"}
			{spawn "fire_molot_ground"}
			{spawn "fire_shellhole"}
			else stuff "big smoke"
			{spawn "ex_arm_big"}
			{spawn "smoke_shell"}
			; 2026-12-22 (owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"): B-23, the 2 inch
			;   smoke round (tags mortar smoke) by its {tag} words. It made smoke here before too, by the branch sm below: the words
			;   of the file name (mortar50.eng.sm.ammo) are tags as well.
			else stuff "mortar smoke"
			{spawn "smoke_shell"}
			else stuff "medium_smoke"
			{spawn "ex_arm_big"}
			{spawn "smoke_shell_medium"}
			else stuff "big_smoke"
			{spawn "ex_arm_big"}
			{spawn "smoke_shell_big"}
			;------------------ Normand Pack
			else stuff "big sm"		;for smoke shell
			{spawn "ex_arm_big"}
			{spawn "smoke_shell"}
			else stuff "sm"		;for smoke shell
			{spawn "smoke_shell"}
			else stuff "nbk"
			{spawn "smoke_shell"}
;			else stuff "mortar_ab_light"	; 2026-12-05 owner: "Do all suggested. Fix the ones you left unchanged as you think best." (job leftfix): no stuff in the mod or the base game carries the tag mortar_ab_light, the branch never ran; kept as comment, was a live branch
;			{spawn "mortar_ab_light_ground"}
			;------------------ Normand Pack
			;------------------ HEAT FX
			else stuff "heat_small"
			{spawn "ex_heat_small"}
			{spawn "crater_small_land" terrain_texmod}
			else stuff "heat_medium"
			{spawn "ex_heat_medium"}
			{spawn "crater_small_land" terrain_texmod}
			else stuff "heat_big"
			{spawn "ex_heat_big"}
			{spawn "crater_small" terrain_texmod}
			;------------------ HEAT FX
			;------------------ radioman arty call-in -------------------

			else stuff "mortar_flaer"
			{spawn "mortar_explosion_flaer"}
			else stuff "mortar_explosion"
			{spawn "ex_fg_medium_mortar"}
			{spawn "grenade_at_shellhole" terrain_texmod}

			else stuff "mortar_60_flare"	; 2026-12-31 owner: "Fix all but the disabled maps": the 60 mm mortar call-in on a country road, as on the road. Was: no branch, the flare was lost
			{spawn "mortar_explosion_60"}
			else stuff "artillery_105_flare"
			{spawn "artillery_explosion_105"}
			else stuff "artillery_155_flare"
			{spawn "artillery_explosion_155"}
			else stuff "artillery_240_flare"
			{spawn "artillery_explosion_240"}
			else stuff "airstrike_rp3_flare"
			{spawn "airstrike_rp3"}
			else stuff "artillery_explosion_240"
			{spawn "ex_fg_maximum"}
			{spawn "crater_big" terrain_texmod}

			;------------------ radioman arty call-in -------------------
			else stuff "ap2 shell"
			{spawn "ex_fg_minimum"}
			else stuff "ap3 shell"
			{spawn "ex_fg_minimum"}
			else stuff "small_deep_fx shell_big fg"	; 2026-12-31 owner: burst size by filler: 2.3 to 3.2 kg rocket as a 120 mm mortar
			{spawn "ex_fg_big_mortar"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "small_deep_fx shell_verybig fg"	; 2026-12-31 owner: burst size by filler: 2.3 to 3.2 kg rocket as a 120 mm mortar
			{spawn "ex_fg_big_mortar"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "shell_verybig bomb"	; 2026-12-31 owner: burst size by filler: 5 in aircraft rocket, 3.4 kg
			{spawn "ex_fg_big_mortar"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "bullet114 fg"	; 2026-12-31 owner: burst size by filler: 114 mm as 105 mm, 1.8 to 2 kg
			{spawn "ex_fg_medium"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "bullet114_fin fg"	; 2026-12-31 owner: burst size by filler: 114 mm as 105 mm, 1.8 to 2 kg
			{spawn "ex_fg_medium"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "wp grenade"
			{spawn "ex_wp"}
			else stuff "bullet15"
			{spawn "ex_bul_heavy"}
			else stuff "incendiary_med"
			{spawn "ex_incendiary_med"}
			else stuff "nebel incendiary"
			{spawn "ex_incendiary"}
			else stuff "mortar_fg_medium"	; 2026-12-31 owner: burst size by filler: 81 to 90 mm mortar as a 75 mm shell
			{spawn "ex_fg_small"}
			{spawn "grenade_at_shellhole" terrain_texmod}
			else stuff "small_deep_fx"
			{spawn "ex_fg_small_deep"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "medium_deep_fx"
			{spawn "ex_fg_medium_deep"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "artillery_explosion_mega"
			{spawn "ex_fg_mega"}
			{spawn "crater_norm_land_big" terrain_texmod}
			else stuff "sturmtiger ammo"
			{spawn "ex_fg_380"}
			{spawn "crater_big" terrain_texmod}
			else stuff "bullet600 ammo"
			{spawn "ex_fg_mega"}
			{spawn "crater_norm_land_big" terrain_texmod}
			else stuff "shell_super fg"	; 2026-12-31 owner: burst size by filler: bombs of 120 kg, 300 mm rocket (29 kg)
			{spawn "ex_fg_maximum"}
			{spawn "crater_big" terrain_texmod}
			else stuff "wp_small"
			{spawn "ex_wp_small"}
			else stuff "wp_medium"
			{spawn "ex_wp_medium"}
			else stuff "wp ammo big"
			{spawn "ex_wp_big"}
			else stuff "wp ammo"
			{spawn "ex_wp"}
			else stuff "dynamite"
			{spawn "ex_satchel"}	; 2026-12-25 owner: "Fix the shell hits and the sounds": a charge of 2 to 3 kg is not a 100 kg bomb: sound of a 15 cm shell, same look. Was: {spawn "ex_bomb_big"}
			{spawn "shellhole_big"}
			else stuff "grenade big"
			{spawn "ex_grenade_big"}
			{spawn "grenade_at_shellhole" terrain_texmod}
			else stuff "grenade"
			{spawn "ex_grenade_sm"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "beam"
			{spawn "ex_bul_beam"}
			else stuff "plasma"
			{spawn "ex_bul_plasma"}
			else stuff "small bullet"
			{spawn "ex_bul_sm"}
			else stuff "zenite fg"
			{spawn "ex_fg_zenite"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "zenite"
			{spawn "ex_bul_zenit"}
			{spawn "shellhole_small"}
			else stuff "bullet20 airplane"	; 2026-12-31 owner: "Fix all but the disabled maps": 20 and 23 mm aircraft guns (shell/bullet20.airplane.ammo has no tag zenite), as "zenite" above. Was: no branch, hit unseen and silent
			{spawn "ex_bul_zenit"}
			{spawn "shellhole_small"}
			else stuff "bullet hmgun inc"
			{spawn "ex_bul_heavy"}
			{spawn "ex_bul_heavy_inc"}
			else stuff "bullet hmgun"
			{spawn "ex_bul_heavy"}
			else stuff "rifle_fg"
			{spawn "ex_bul_big"}
			{spawn "ex_bul_heavy_inc"}
			else stuff "bullet"
			{spawn "ex_bul_big"}
			else stuff "big mortar"
			{spawn "ex_mort_big"}
			{spawn "shellhole_big"}
			else stuff "mortar"
			{spawn "ex_bomb_big"}
			{spawn "shellhole_medium"}
			else stuff "shell_big_mortar"
			{spawn "ex_fg_big_mortar"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "shell size_minimum fg"
			{spawn "ex_fg_minimum"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "shell size_minimum"
			{spawn "ex_ap_minimum"}
			{spawn "shellhole_small"}
			else stuff "shell size_small fg"
			{spawn "ex_fg_small"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "shell size_small"
			{spawn "ex_ap_small"}
			{spawn "shellhole_small"}
			else stuff "shell size_medium fg"
			{spawn "ex_fg_medium"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "shell size_medium"
			{spawn "ex_ap_medium"}
			{spawn "shellhole_medium"}
			else stuff "shell size_big fg"
			{spawn "ex_fg_big"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "shell size_big"
			{spawn "ex_ap_medium"}
			{spawn "shellhole_medium"}
			else stuff "shell size_maximum"
			{spawn "ex_fg_maximum"}
			{spawn "crater_big" terrain_texmod}
			else stuff "ap shell"
			{spawn "ex_grenade_sm"}
			else stuff "big shell extra"
			{spawn "ex_bomb_big" offset 0 0 20}
			{spawn "crater_norm" terrain_texmod}
			else stuff "big shell extra305"
			{spawn "ex_cannon400" offset 0 0 20}
			{spawn "crater_big" terrain_texmod}
			else stuff "big shell fg bomb no_crater small"
			{spawn "shockwave"}
			{spawn "ex_anti_big"}
			{spawn "shellhole4d3"}
			else stuff "big shell fg bomb no_crater"
			{spawn "ex_bomb_big"}
			{spawn "shellhole4d2"}
			else stuff "big shell fg bomb"
			{spawn "ex_bomb_big"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "mine s_mine"
			{spawn "ex_mine_ap_air"}
			else stuff "mine antipersonnel"
			{spawn "ex_mine_ap"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "mine antitank"	; 2026-12-31 owner: burst size by filler: 4 kg mine as a 120 mm mortar
			{spawn "ex_fg_big_mortar"}
			{spawn "shellhole_big"}
			else stuff "mine clockwork"
			{spawn "ex_anti_big"}
			{spawn "shellhole_big"}
			else stuff "dynamite_clockwork"
			{spawn "ex_bomb_big"}
			{spawn "shellhole_big"}
			else stuff "tnt_bag"
			{spawn "ex_bomb_big"}
			{spawn "shellhole_big"}
			else stuff "flaerammo"
			{spawn "artillery_explosion_flaer"}
		}
	}
}

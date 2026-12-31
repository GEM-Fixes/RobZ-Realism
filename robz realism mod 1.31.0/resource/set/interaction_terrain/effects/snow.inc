{"snow"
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
			{spawn "ex_heat_small_w"}
			{spawn "crater_small_land" terrain_texmod}
			else stuff "heat_medium"
			{spawn "ex_heat_medium_w"}
			{spawn "crater_small_land" terrain_texmod}
			else stuff "heat_big"
			{spawn "ex_heat_big_w"}
			{spawn "crater_small" terrain_texmod}
			;------------------ HEAT FX
			;------------------ radioman arty call-in -------------------

			else stuff "mortar_flaer"
			{spawn "mortar_explosion_flaer"}
			else stuff "mortar_explosion"
			{spawn "ex_fg_medium_mortar_w"}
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
			{spawn "ex_fg_maximum_w"}
			{spawn "crater_big" terrain_texmod}

			;------------------ radioman arty call-in -------------------
			else stuff "ap2 shell"
			{spawn "ex_fg_minimum_w"}
			else stuff "ap3 shell"
			{spawn "ex_fg_minimum_w"}
			else stuff "small_deep_fx shell_big fg"	; 2026-12-31 owner: burst size by filler: 2.3 to 3.2 kg rocket as a 120 mm mortar
			{spawn "ex_fg_big_mortar_w"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "small_deep_fx shell_verybig fg"	; 2026-12-31 owner: burst size by filler: 2.3 to 3.2 kg rocket as a 120 mm mortar
			{spawn "ex_fg_big_mortar_w"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "shell_verybig bomb"	; 2026-12-31 owner: burst size by filler: 5 in aircraft rocket, 3.4 kg
			{spawn "ex_fg_big_mortar_w"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "bullet114 fg"	; 2026-12-31 owner: burst size by filler: 114 mm as 105 mm, 1.8 to 2 kg
			{spawn "ex_fg_medium_w"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "bullet114_fin fg"	; 2026-12-31 owner: burst size by filler: 114 mm as 105 mm, 1.8 to 2 kg
			{spawn "ex_fg_medium_w"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "wp grenade"
			{spawn "ex_wp"}
			else stuff "artillery_explosion_mega"
			{spawn "ex_fg_mega_w"}
			{spawn "crater_norm_land_big" terrain_texmod}
			else stuff "sturmtiger ammo"
			{spawn "ex_fg_380"}
			{spawn "crater_big" terrain_texmod}
			else stuff "bullet600 ammo"
			{spawn "ex_fg_mega_w"}
			{spawn "crater_norm_land_big" terrain_texmod}
			else stuff "shell_super fg"	; 2026-12-31 owner: burst size by filler: bombs of 120 kg, 300 mm rocket (29 kg)
			{spawn "ex_fg_maximum_w"}
			{spawn "crater_big" terrain_texmod}
			else stuff "incendiary_med"
			{spawn "ex_incendiary_med"}
			else stuff "nebel incendiary"
			{spawn "ex_incendiary"}
			else stuff "mortar_fg_medium"	; 2026-12-31 owner: burst size by filler: 81 to 90 mm mortar as a 75 mm shell
			{spawn "ex_fg_small_w"}
			{spawn "grenade_at_shellhole" terrain_texmod}
			else stuff "wp_small"
			{spawn "ex_wp_small"}
			else stuff "wp_medium"
			{spawn "ex_wp_medium"}
			else stuff "wp ammo big"
			{spawn "ex_wp_big"}
			else stuff "wp ammo"
			{spawn "ex_wp"}
			else stuff "dynamite"
			{spawn "ex_satchel_snow"}	; 2026-12-25 owner: "Fix the shell hits and the sounds": a charge of 2 to 3 kg is not a 100 kg bomb: sound of a 15 cm shell, same look. Was: {spawn "ex_bomb_big_snow"}
			{spawn "shellhole_big"}
			else stuff "grenade big"
			{spawn "ex_grenade_big_w"}
			{spawn "grenade_at_shellhole" terrain_texmod}
			else stuff "grenade"
			{spawn "ex_grenade_sm_w"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "beam"
			{spawn "ex_bul_beam"}
			else stuff "plasma"
			{spawn "ex_bul_plasma"}
			else stuff "small bullet"
			{spawn "ex_bul_sm_snow"}
			else stuff "zenite fg"
			{spawn "ex_fg_zenite_w"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "zenite"
			{spawn "ex_bul_zenit_snow"}
			{spawn "shellhole_small"}
			else stuff "bullet20 airplane"	; 2026-12-31 owner: "Fix all but the disabled maps": 20 and 23 mm aircraft guns (shell/bullet20.airplane.ammo has no tag zenite), as "zenite" above. Was: no branch, hit unseen and silent
			{spawn "ex_bul_zenit_snow"}
			{spawn "shellhole_small"}
			else stuff "rifle_fg"
			{spawn "ex_bul_big_snow"}
			{spawn "ex_bul_heavy_inc"}
			else stuff "bullet"
			{spawn "ex_bul_big_snow"}
			else stuff "big mortar"
			{spawn "ex_mort_big_snow"}
			{spawn "shellhole_big"}
;			else stuff "mortar_smoke"	; 2026-12-05 owner: "Do all suggested. Fix the ones you left unchanged as you think best." (job leftfix): no stuff in the mod or the base game carries the tag mortar_smoke, the branch never ran; kept as comment, was a live branch
;			{spawn "mortar_smoke"}
;			{spawn "ex_bul_sm_snow"}
			else stuff "mortar"
			{spawn "ex_bomb_big_snow"}
			{spawn "shellhole_medium"}
			else stuff "shell_big_mortar"
			{spawn "ex_fg_big_mortar_w"}
			{spawn "crater_norm_land" terrain_texmod}
			; 2026-12-24 owner: "explosion fx for bm 13 16 is not right": rockets without a size_ tag, same burst as on open ground. Was: the aircraft bomb burst of "big shell fg bomb" below (ex_bomb_big_snow)
			else stuff "medium_deep_fx bomb"	; M-13 (BM-13, BM-13-16)
			{spawn "ex_fg_medium_deep_w"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "medium_deep_fx"	; the other rockets
			{spawn "ex_fg_medium_deep_w"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "small_deep_fx bomb"	; Panzerwerfer 42
			{spawn "ex_fg_small_deep_w"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "small_deep_fx"	; the other rockets
			{spawn "ex_fg_small_deep_w"}
			{spawn "crater_small_land" terrain_texmod}
			else stuff "shell size_minimum fg"
			{spawn "ex_fg_minimum_w"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "shell size_minimum"
			{spawn "ex_ap_minimum"}
			else stuff "shell big size_small fg"
			{spawn "ex_fg_small_w"}
			{spawn "crater_small" terrain_texmod}
			else stuff "shell size_small fg"
			{spawn "ex_fg_small_w"}
			{spawn "crater_small_land" terrain_texmod}
			else stuff "shell size_small"
			{spawn "ex_ap_small"}
			{spawn "shellhole_small"}
			else stuff "shell size_medium fg"
			{spawn "ex_fg_medium_w"}
			{spawn "crater_norm_land" terrain_texmod}
			else stuff "shell size_medium"
			{spawn "ex_ap_medium"}
			{spawn "shellhole_small"}
			else stuff "shell size_big fg"
			{spawn "ex_fg_big_w"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "shell size_big"
			{spawn "ex_ap_medium"}
			{spawn "shellhole_medium"}
			else stuff "shell size_maximum"
			{spawn "ex_fg_maximum_w"}
			{spawn "crater_big" terrain_texmod}
			else stuff "big shell extra"
			{spawn "ex_bomb_big_snow" offset 0 0 20}
			{spawn "crater_norm" terrain_texmod}
			else stuff "big shell fg bomb no_crater small"
			{spawn "shockwave"}
			{spawn "ex_mort_big_snow"}
			{spawn "shellhole6_win1"}
			else stuff "big shell fg bomb no_crater"
			{spawn "ex_bomb_big_snow"}
			{spawn "shellhole6_win2"}
			else stuff "big shell fg bomb"
			{spawn "ex_bomb_big_snow"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "big shell fg"
			{spawn "shockwave"}
			{spawn "ex_mort_big_snow"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "big shell ap"
			{spawn "ex_mort_sm_snow"}
			else stuff "small shell fg"
			{spawn "shockwave"}
			{spawn "ex_anti_small"}
			{spawn "snow_hit_big"}
			{spawn "shellhole_big_ground"}
			else stuff "ap shell fg"	; 2026-12-25 owner: "Fix the missing ones as you see fit": the launcher brixia45.fg (tags ap shell fg) reached "shell fg" below and made the big HE burst; same burst as the other launchers and ground.inc:193.
			{spawn "ex_grenade_sm"}
			{spawn "snow_hit_big"}
			else stuff "shell fg"
			{spawn "shockwave"}
			{spawn "ex_mort_big_snow"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "shell ap"
			{spawn "ex_grenade_sm"}	; 2026-12-25 owner: "Fix the missing ones as you see fit": launchers and AT rifle grenades (shell ap without a size tag) made the smoke shell puff ex_arm_sm; same burst as ground.inc:194. snow_hit_big spray kept. Was: {spawn "ex_arm_sm"}
			{spawn "snow_hit_big"}
			else stuff "mine antipersonnel"
			{spawn "ex_grenade_sm_w"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "mine antitank"	; 2026-12-31 owner: burst size by filler: 4 kg mine as a 120 mm mortar
			{spawn "ex_fg_big_mortar_w"}
			{spawn "shellhole_big"}
			else stuff "mine clockwork"
			{spawn "ex_mort_big_snow"}
			{spawn "grenade_at_shellhole" terrain_texmod}
			else stuff "dynamite_clockwork"
			{spawn "ex_bomb_big_snow"}
			{spawn "shellhole_big"}
			else stuff "tnt_bag"
			{spawn "ex_bomb_big_snow"}
			{spawn "shellhole_big"}
			else stuff "flaerammo"
			{spawn "artillery_explosion_flaer"}
		}
	}
}

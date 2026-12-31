;SDL
{"bridge"
	{on hit
		{spawn "spheredust_small_short"}
	}
	{on detonate
		{if stuff "molotov_coctail"
			{spawn "ex_molot"}
			{spawn "fire_molot_ground"}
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
			else stuff "sm"			;for smoke shell
			{spawn "smoke_shell"}
			else stuff "nbk"
			{spawn "smoke_shell"}
;			else stuff "mortar_ab_light"	; 2026-12-05 owner: "Do all suggested. Fix the ones you left unchanged as you think best." (job leftfix): no stuff in the mod or the base game carries the tag mortar_ab_light, the branch never ran; kept as comment, was a live branch
;			{spawn "mortar_ab_light_ground"}
			;------------------ Normand Pack
			;------------------ HEAT FX
			else stuff "heat_small"
			{spawn "ex_heat_small"}
			else stuff "heat_medium"
			{spawn "ex_heat_medium"}
			else stuff "heat_big"
			{spawn "ex_heat_big"}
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
			else stuff "small_deep_fx shell_verybig fg"	; 2026-12-31 owner: burst size by filler: 2.3 to 3.2 kg rocket as a 120 mm mortar
			{spawn "ex_fg_big_mortar"}
			else stuff "shell_verybig bomb"	; 2026-12-31 owner: burst size by filler: 5 in aircraft rocket, 3.4 kg
			{spawn "ex_fg_big_mortar"}
			else stuff "bullet114 fg"	; 2026-12-31 owner: burst size by filler: 114 mm as 105 mm, 1.8 to 2 kg
			{spawn "ex_fg_medium"}
			else stuff "bullet114_fin fg"	; 2026-12-31 owner: burst size by filler: 114 mm as 105 mm, 1.8 to 2 kg
			{spawn "ex_fg_medium"}
			else stuff "shell_big_mortar"	; 2026-12-31 owner: burst size by filler: 107 to 150 mm mortar as on open ground
			{spawn "ex_fg_big_mortar"}
			else stuff "wp grenade"
			{spawn "ex_wp"}
			else stuff "bullet15"
			{spawn "ex_bul_heavy"}
			else stuff "mortar_fg_medium"	; 2026-12-31 owner: burst size by filler: 81 to 90 mm mortar as a 75 mm shell
			{spawn "shockwave"}
			{spawn "ex_fg_small"}
			else stuff "incendiary_med"
			{spawn "ex_incendiary_med"}
			else stuff "nebel incendiary"
			{spawn "ex_incendiary"}
			else stuff "small_deep_fx"
			{spawn "ex_fg_small_deep"}
			;{spawn "crater_norm_land" terrain_texmod}
			else stuff "medium_deep_fx"
			{spawn "ex_fg_medium_deep"}
			;{spawn "crater_norm" terrain_texmod}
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
			{spawn "shockwave"}
			{spawn "ex_fg_maximum"}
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
			else stuff "grenade big"
			{spawn "ex_grenade_big"}
			else stuff "grenade"
			{spawn "ex_grenade_sm"}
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
;			else stuff "mortar_smoke"	; 2026-12-05 owner: "Do all suggested. Fix the ones you left unchanged as you think best." (job leftfix): no stuff in the mod or the base game carries the tag mortar_smoke, the branch never ran; kept as comment, was a live branch
;			{spawn "mortar_smoke"}
;			{spawn "spheredust_small_short"}
			else stuff "mortar"
			{spawn "ex_bomb_big"}
			else stuff "shell size_minimum fg"
			{spawn "ex_fg_minimum"}
			else stuff "shell size_minimum"
			{spawn "ex_ap_minimum"}
			{spawn "shellhole_small"}
			else stuff "shell size_small fg"
			{spawn "shockwave"}
			{spawn "ex_fg_small"}
			else stuff "shell size_small"
			{spawn "shockwave"}
			{spawn "ex_ap_small"}
			{spawn "shellhole_small"}
			else stuff "shell size_medium fg"
			{spawn "ex_fg_medium"}
			;{spawn "crater_norm" terrain_texmod}
			else stuff "shell size_medium"
			{spawn "ex_ap_medium"}
			{spawn "shellhole_medium"}
			else stuff "shell size_big fg"
			{spawn "ex_fg_big"}
			;{spawn "crater_norm" terrain_texmod}
			else stuff "shell size_big"
			{spawn "ex_ap_medium"}
			{spawn "shellhole_medium"}
			else stuff "shell size_maximum"
			{spawn "shockwave"}
			{spawn "ex_fg_maximum"}
			else stuff "ap shell"
			{spawn "ex_grenade_sm"}
			else stuff "big shell extra"
			{spawn "ex_bomb_big"}
			else stuff "big shell fg bomb"
			{spawn "ex_bomb_big"}
			else stuff "mine s_mine"
			{spawn "ex_mine_ap_air"}
			else stuff "mine antipersonnel"
			{spawn "ex_mine_ap"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "mine antitank"	; 2026-12-31 owner: burst size by filler: 4 kg mine as a 120 mm mortar
			{spawn "ex_fg_big_mortar"}
			else stuff "mine clockwork"
			{spawn "ex_anti_big"}
			else stuff "dynamite_clockwork"
			{spawn "ex_bomb_big"}
			else stuff "tnt_bag"
			{spawn "ex_bomb_big"}
			else stuff "flaerammo"
			{spawn "artillery_explosion_flaer"}
		}
	}
}

{"bridge_wood"
	{on hit
		{spawn "spheredust_small_short"}
	}
	{on detonate
		{if stuff "molotov_coctail"
			{spawn "ex_molot"}
			{spawn "fire_molot_ground"}
			; 2026-12-22 (owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"): B-23, the small
			;   smoke rounds as on the other grounds. Was: on wood 76 and 81 mm smoke, the 8 cm smoke rocket and the
			;   smoke gun did nothing, 2 inch smoke made an HE burst.
			else stuff "big smoke"
			{spawn "ex_arm_big"}
			{spawn "smoke_shell"}
			else stuff "mortar smoke"
			{spawn "smoke_shell"}
			else stuff "medium_smoke"
			{spawn "ex_arm_big"}
			{spawn "smoke_shell_medium"}
			else stuff "big_smoke"
			{spawn "ex_arm_big"}
			{spawn "smoke_shell_big"}
			else stuff "big sm"		;for smoke shell
			{spawn "ex_arm_big"}
			{spawn "smoke_shell"}
			else stuff "sm"		;for smoke shell
			{spawn "smoke_shell"}
			else stuff "nbk"
			{spawn "smoke_shell"}
			else stuff "mortar_flaer"	; 2026-12-31 owner: "Fix all but the disabled maps": the two mortar call-ins on a wooden bridge, as on the other bridge. Was: no branch, the flare was lost
			{spawn "mortar_explosion_flaer"}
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
			else stuff "sturmtiger ammo"
			{spawn "ex_fg_380"}
			{spawn "crater_big" terrain_texmod}
			else stuff "ap2 shell"
			{spawn "ex_fg_minimum"}
			else stuff "ap3 shell"
			{spawn "ex_fg_minimum"}
			else stuff "shell_super fg"	; 2026-12-31 owner: burst size by filler: bombs of 120 kg, 300 mm rocket (29 kg)
			{spawn "shockwave"}
			{spawn "ex_fg_maximum"}
			else stuff "small_deep_fx shell_big fg"	; 2026-12-31 owner: burst size by filler: 2.3 to 3.2 kg rocket as a 120 mm mortar
			{spawn "shockwave"}
			{spawn "ex_mort_big_wood"}
			else stuff "small_deep_fx shell_verybig fg"	; 2026-12-31 owner: burst size by filler: 2.3 to 3.2 kg rocket as a 120 mm mortar
			{spawn "shockwave"}
			{spawn "ex_mort_big_wood"}
			else stuff "shell_verybig bomb"	; 2026-12-31 owner: burst size by filler: 5 in aircraft rocket, 3.4 kg
			{spawn "shockwave"}
			{spawn "ex_mort_big_wood"}
			else stuff "bullet114 fg"	; 2026-12-31 owner: burst size by filler: 114 mm as 105 mm, 1.8 to 2 kg
			{spawn "shockwave"}
			{spawn "ex_mort_big_wood"}
			else stuff "bullet114_fin fg"	; 2026-12-31 owner: burst size by filler: 114 mm as 105 mm, 1.8 to 2 kg
			{spawn "shockwave"}
			{spawn "ex_mort_big_wood"}
			else stuff "shell_big_mortar"	; 2026-12-31 owner: burst size by filler: 107 to 150 mm mortar as on open ground
			{spawn "shockwave"}
			{spawn "ex_mort_big_wood"}
			else stuff "wp grenade"
			{spawn "ex_wp"}
			else stuff "wp_small"
			{spawn "ex_wp_small"}
			else stuff "wp_medium"
			{spawn "ex_wp_medium"}
			else stuff "wp ammo big"
			{spawn "ex_wp_big"}
			else stuff "wp ammo"
			{spawn "ex_wp"}
			else stuff "bullet15"
			{spawn "ex_bul_heavy"}
			else stuff "incendiary_med"
			{spawn "ex_incendiary_med"}
			else stuff "nebel incendiary"
			{spawn "ex_incendiary"}
			; 2026-12-25 owner: "Fix the missing ones as you see fit": dynamite before "grenade big"/"grenade" as ground.inc:118, and the 81/82/90 mm mortars as ground.inc:92. Was: dynamite, its charge and the satchel made the hand grenade burst; these mortars made ex_grenade_big (a HEAT sample)
			else stuff "dynamite"	; 2026-12-25 sndfix
			{spawn "ex_satchel_wood"}	; 2026-12-25 owner: "Fix the shell hits and the sounds": a charge of 2 to 3 kg is not a 100 kg bomb: sound of a 15 cm shell, same look. Was: {spawn "ex_bomb_big_wood"}
			else stuff "dynamite_clockwork"	; 2026-12-25 owner: "Fix the missing ones as you see fit": the clockwork dynamite (tag dynamite_clockwork only) gave nothing on the wooden bridge; same burst as dynamite here and ground.inc:223.
			{spawn "ex_bomb_big_wood"}
			else stuff "mortar_fg_medium"	; 2026-12-31 owner: burst size by filler: 81 to 90 mm mortar as a 75 mm shell
			{spawn "shockwave"}
			{spawn "ex_mort_sm_wood"}
			else stuff "grenade big"
			{spawn "ex_grenade_big"}
			else stuff "grenade"
			{spawn "ex_grenade_sm"}
			else stuff "small bullet"
			{spawn "ex_bul_sm"}
			else stuff "zenite"
			{spawn "ex_bul_zenit"}
			else stuff "bullet20 airplane"	; 2026-12-31 owner: "Fix all but the disabled maps": 20 and 23 mm aircraft guns (shell/bullet20.airplane.ammo has no tag zenite), as "zenite" above. Was: no branch, hit unseen and silent
			{spawn "ex_bul_zenit"}
			else stuff "rifle_fg"
			{spawn "wood_hit_bul"}
			{spawn "ex_bul_heavy_inc"}
			else stuff "bullet"
			{spawn "wood_hit_bul"}
			else stuff "big mortar"
			{spawn "ex_mort_big_wood"}
			else stuff "mortar"
			{spawn "ex_bomb_big_wood"}
			else stuff "big shell extra"
			{spawn "ex_bomb_big_wood"}
			; 2026-12-24 owner: "explosion fx for bm 13 16 is not right": no base game burst on a wooden bridge. Was: "big shell fg bomb" below (ex_bomb_big_wood, the look of the base game)
			else stuff "medium_deep_fx bomb"	; M-13 (BM-13, BM-13-16)
			{spawn "ex_mort_big_wood"}
			else stuff "small_deep_fx bomb"	; Panzerwerfer 42, as nebel41.fg
			{spawn "shockwave"}
			{spawn "ex_mort_sm_wood"}
			else stuff "big shell fg bomb"
			{spawn "ex_bomb_big_wood"}
			; 2026-12-25 owner: "Fix the missing ones as you see fit": HEAT and the size steps of ground.inc on the wooden deck (wood bursts, no craters). Was: every HE shell from 20 mm up reached "big shell fg"/"shell fg" below (ex_anti_big_wood, the single mega-bomb sample wob_he_s6), HEAT and APCR gave nothing, AP an HE burst
			else stuff "heat_small"	; 2026-12-25 sndfix
			{spawn "ex_heat_small"}
			else stuff "heat_medium"	; 2026-12-25 sndfix
			{spawn "ex_heat_medium"}
			else stuff "heat_big"	; 2026-12-25 sndfix
			{spawn "ex_heat_big"}
			else stuff "shell size_minimum fg"	; 2026-12-25 sndfix
			{spawn "ex_fg_minimum"}
			else stuff "shell size_minimum"	; 2026-12-25 sndfix
			{spawn "ex_ap_minimum"}
			else stuff "shell size_small fg"	; 2026-12-25 sndfix
			{spawn "shockwave"}
			{spawn "ex_mort_sm_wood"}
			else stuff "shell size_small"	; 2026-12-25 sndfix
			{spawn "ex_ap_small"}
			else stuff "shell size_medium fg"	; 2026-12-25 sndfix
			{spawn "shockwave"}
			{spawn "ex_mort_big_wood"}
			else stuff "shell size_medium"	; 2026-12-25 sndfix
			{spawn "ex_ap_medium"}
			else stuff "shell size_big fg"	; 2026-12-25 sndfix
			{spawn "shockwave"}
			{spawn "ex_fg_big"}
			else stuff "shell size_big"	; 2026-12-25 sndfix
			{spawn "ex_ap_medium"}
			else stuff "shell size_maximum"	; 2026-12-25 sndfix
			{spawn "shockwave"}
			{spawn "ex_fg_maximum"}
			else stuff "big shell fg"
			{spawn "shockwave"}
			{spawn "ex_anti_big_wood"}
			else stuff "big shell ap"
			{spawn "ex_ap_medium"}	; 2026-12-25 owner: "Fix the missing ones as you see fit": big AP shells without a size tag made an HE burst; AP impact as ground.inc:188. Was: {spawn "ex_mort_big_wood"}
			else stuff "small shell fg"
			{spawn "shockwave"}
			{spawn "ex_mort_sm_wood"}
			else stuff "ap shell fg"	; 2026-12-25 owner: "Fix the missing ones as you see fit": the launcher brixia45.fg (tags ap shell fg) reached "shell fg" below and made the big HE burst; same burst as the other launchers and ground.inc:193.
			{spawn "ex_grenade_sm"}
			else stuff "shell fg"
			{spawn "shockwave"}
			{spawn "ex_anti_big_wood"}
			else stuff "shell ap"
			{spawn "ex_grenade_sm"}	; 2026-12-25 owner: "Fix the missing ones as you see fit": launchers and AT rifle grenades (shell ap without a size tag) made an HE mortar burst; same burst as ground.inc:194 and the stone bridge. Was: {spawn "ex_mort_sm_wood"}
			else stuff "mine s_mine"
			{spawn "ex_mine_ap_air"}
			else stuff "mine antipersonnel"
			{spawn "ex_mine_ap"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "mine antitank"
			{spawn "ex_mort_big_wood"}
			else stuff "mine clockwork"
			{spawn "ex_anti_big_wood"}
;			else stuff "dynamite"	; 2026-12-25 owner: "Fix the missing ones as you see fit": moved above "grenade big" (dynamite carries the tag grenade, so this never ran).
;			{spawn "ex_bomb_big_wood"}	; 2026-12-25 owner: "Fix the missing ones as you see fit": moved above "grenade big" (dynamite carries the tag grenade, so this never ran).
			else stuff "flaerammo"
			{spawn "artillery_explosion_flaer"}
		}
	}
}

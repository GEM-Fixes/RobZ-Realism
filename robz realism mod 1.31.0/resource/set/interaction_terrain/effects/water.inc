;SDL

; water_bullets: {if {spawn}}
;   e.g. ("water_bullets")
(define "water_bullets"
	{if stuff "zenite"
		{spawn "ex_bul_big_w"}
		else stuff "bullet20 airplane"	; 2026-12-31 owner: "Fix all but the disabled maps": 20 and 23 mm aircraft guns (shell/bullet20.airplane.ammo has no tag zenite), as "zenite" above. Was: no branch, hit unseen and silent
		{spawn "ex_bul_big_w"}
		else stuff "bullet"
		{spawn "ex_bul_sm_w"}
		else stuff "big shell extra"
		{spawn "ex_water_extra_big"}
		else stuff "shell size_big fg"
		{spawn "ex_water_extra_big"}
		else stuff "shell size_maximum"
		{spawn "ex_water_extra_big"}
		else stuff "big shell ap"
		{spawn "ex_water_big"}
		else stuff "big shell fg"
		{spawn "ex_water_big"}
		else stuff "shell ap"
		{spawn "ex_water_sm"}
		else stuff "big mortar"	; 2026-12-11 owner: "Some ground hit fx seem to happen multiple times and or are assigned to be disproportionately large" / "Do the proposed fixes to the fx." (job groundfx): base game order, only big mortars get the extra big splash. Was: else stuff "mortar"
		{spawn "ex_water_extra_big"}
;		else stuff "mortar_smoke"	; 2026-12-05 owner: "Do all suggested. Fix the ones you left unchanged as you think best." (job leftfix): no stuff in the mod or the base game carries the tag mortar_smoke, the branch never ran; kept as comment, was a live branch
;		{spawn "ex_bul_sm_w"}
;		{spawn "drops_puddle_small2"}
;		{spawn "dustrun_snow_small2"}
		else stuff "mortar"	; 2026-12-11 owner: "Some ground hit fx seem to happen multiple times and or are assigned to be disproportionately large" / "Do the proposed fixes to the fx." (job groundfx): base game order, other mortars get ex_water_big. Was: else stuff "big mortar"
		{spawn "ex_water_big"}
	}
)

; shallow_water_bullets: {if {spawn}}
;   e.g. ("shallow_water_bullets")
(define "shallow_water_bullets"
	{if stuff "zenite"
		{spawn "ex_bul_big_w"}
		else stuff "bullet20 airplane"	; 2026-12-31 owner: "Fix all but the disabled maps": 20 and 23 mm aircraft guns (shell/bullet20.airplane.ammo has no tag zenite), as "zenite" above. Was: no branch, hit unseen and silent
		{spawn "ex_bul_big_w"}
		else stuff "bullet"
		{spawn "ex_bul_sm_w"}
		else stuff "big shell extra"
		{spawn "ex_water_extra_big"}
		else stuff "big shell ap"
		{spawn "ex_watersh_big"}
		else stuff "big shell fg"
		{spawn "ex_watersh_big"}
		else stuff "shell ap"
		{spawn "ex_water_sm"}
		else stuff "big mortar"	; 2026-12-11 owner: "Some ground hit fx seem to happen multiple times and or are assigned to be disproportionately large" / "Do the proposed fixes to the fx." (job groundfx): base game order, only big mortars get the extra big splash. Was: else stuff "mortar"
		{spawn "ex_water_extra_big"}
		else stuff "mortar"	; 2026-12-11 owner: "Some ground hit fx seem to happen multiple times and or are assigned to be disproportionately large" / "Do the proposed fixes to the fx." (job groundfx): base game order, other mortars get ex_watersh_big. Was: else stuff "big mortar"
		{spawn "ex_watersh_big"}
	}
)

; water_hits: {if {spawn}}
;   e.g. ("water_hits")
(define "water_hits"
	{if min_mass 50
		{spawn "spherewater_big"}
		else min_mass 0.5
		{spawn "spherewater_small"}
		else effector "human"
		{spawn "spherewater_big"}
		else effector "steel"
		{spawn "spherewater_small"}
	}
; {if min_mass 100
;   {spawn "spheredust_small"}
; else min_mass 10
;   {spawn "spheredust_small_short"}
; }
)

; water_detonate: {if {spawn}}
;   e.g. ("water_detonate")
(define "water_detonate"
	{if stuff "molotov_coctail"
		{spawn "spherewater_small"}
		else stuff "dynamite"
		{spawn "ex_water_big"}
		else stuff "grenade big"
		{spawn "ex_water_big"}
		else stuff "grenade"
		{spawn "ex_water_sm"}
		else stuff "mine antipersonnel"
		{spawn "ex_water_sm"}
		else stuff "mine antitank"
		{spawn "ex_water_big"}
		else stuff "mine clockwork"
		{spawn "ex_water_big"}
		else stuff "dynamite_clockwork"
		{spawn "ex_water_big"}
		else stuff "tnt_bag"
		{spawn "ex_water_big"}
		; 2026-12-25 owner: "Fix the missing ones as you see fit": one splash per round, sized as in water_bullets/shallow_water_bullets. Was: only "shell fg" -> ex_water_big here (20-57 mm HE the big splash); AP, APCR, HEAT, 20-40 mm and bullets no splash
		else stuff "shell size_minimum fg"	; 2026-12-25 owner: "Fix the missing ones as you see fit": review: before "zenite", so 20-40 mm zenite HE (size_minimum fg) gets the small splash like 28-57 mm HE, not the bullet ripple. Was: after "shell size_big fg"
		{spawn "ex_water_sm"}
		else stuff "zenite"	; 2026-12-25 sndfix
		{spawn "ex_bul_big_w"}
		else stuff "bullet20 airplane"	; 2026-12-31 owner: "Fix all but the disabled maps": 20 and 23 mm aircraft guns (shell/bullet20.airplane.ammo has no tag zenite), as "zenite" above. Was: no branch, hit unseen and silent
		{spawn "ex_bul_big_w"}
		else stuff "bullet"	; 2026-12-25 sndfix
		{spawn "ex_bul_sm_w"}
		else stuff "big shell extra"	; 2026-12-25 sndfix
		{spawn "ex_water_extra_big"}
		else stuff "shell size_maximum"	; 2026-12-25 sndfix
		{spawn "ex_water_extra_big"}
		else stuff "shell size_big fg"	; 2026-12-25 sndfix
		{spawn "ex_water_extra_big"}
		else stuff "heat_big"	; 2026-12-25 sndfix
		{spawn "ex_water_big"}
		else stuff "big shell"	; 2026-12-25 sndfix
		{spawn "ex_water_big"}
		else stuff "big mortar"	; 2026-12-25 sndfix
		{spawn "ex_water_extra_big"}
		else stuff "mortar"	; 2026-12-25 sndfix
		{spawn "ex_water_big"}
		else stuff "ap shell fg"	; 2026-12-25 owner: "Fix the missing ones as you see fit": the launcher brixia45.fg (tags ap shell fg) reached "shell fg" below and made the big splash; small splash as the other launchers.
		{spawn "ex_water_sm"}
		else stuff "shell fg"
		{spawn "ex_water_big"}
		else stuff "shell"	; 2026-12-25 sndfix
		{spawn "ex_water_sm"} else stuff "wp ammo big" {spawn "ex_water_big"}	; 2026-12-25 owner: "Fix the shell hits and the sounds": WP 107/120 mm mortars and mortar76.wp ("wp ammo big", no shell or mortar tag) made no splash in water; now the splash of the 107/120 mm HE mortars (ex_water_big). Was: {spawn "ex_water_sm"}
	}
)

; shallow_water_detonate: {if {spawn}}
;   e.g. ("shallow_water_detonate")
(define "shallow_water_detonate"
		; 2026-12-31 owner: "Fix all but the disabled maps": the call-in flares work in shallow water: the shells of the strike
		;   come from the sky and need no dry ground. Deep water still swallows the flare. Was: no branch, the flare was lost
	{if stuff "mortar_flaer"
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
		else stuff "molotov_coctail"
		{spawn "spherewater_small"}
		else stuff "dynamite"
		{spawn "ex_watersh_big"}
		else stuff "grenade big"
		{spawn "ex_watersh_big"}
		else stuff "grenade"
		{spawn "ex_water_sm"}
		else stuff "mine antipersonnel"
		{spawn "ex_water_sm"}
		else stuff "mine antitank"
		{spawn "ex_watersh_big"}
		else stuff "mine clockwork"
		{spawn "ex_watersh_big"}
		else stuff "dynamite_clockwork"
		{spawn "ex_watersh_big"}
		else stuff "tnt_bag"
		{spawn "ex_watersh_big"}
		; 2026-12-25 owner: "Fix the missing ones as you see fit": one splash per round, sized as in water_bullets/shallow_water_bullets. Was: only "shell fg" -> ex_watersh_big here (20-57 mm HE the big splash); AP, APCR, HEAT, 20-40 mm and bullets no splash (in shallow water these got a second splash from water_bullets)
		else stuff "shell size_minimum fg"	; 2026-12-25 owner: "Fix the missing ones as you see fit": review: before "zenite", so 20-40 mm zenite HE (size_minimum fg) gets the small splash like 28-57 mm HE, not the bullet ripple. Was: after "shell size_big fg"
		{spawn "ex_water_sm"}
		else stuff "zenite"	; 2026-12-25 sndfix
		{spawn "ex_bul_big_w"}
		else stuff "bullet20 airplane"	; 2026-12-31 owner: "Fix all but the disabled maps": 20 and 23 mm aircraft guns (shell/bullet20.airplane.ammo has no tag zenite), as "zenite" above. Was: no branch, hit unseen and silent
		{spawn "ex_bul_big_w"}
		else stuff "bullet"	; 2026-12-25 sndfix
		{spawn "ex_bul_sm_w"}
		else stuff "big shell extra"	; 2026-12-25 sndfix
		{spawn "ex_water_extra_big"}
		else stuff "shell size_maximum"	; 2026-12-25 sndfix
		{spawn "ex_water_extra_big"}
		else stuff "shell size_big fg"	; 2026-12-25 sndfix
		{spawn "ex_water_extra_big"}
		else stuff "heat_big"	; 2026-12-25 sndfix
		{spawn "ex_watersh_big"}
		else stuff "big shell"	; 2026-12-25 sndfix
		{spawn "ex_watersh_big"}
		else stuff "big mortar"	; 2026-12-25 sndfix
		{spawn "ex_water_extra_big"}
		else stuff "mortar"	; 2026-12-25 sndfix
		{spawn "ex_watersh_big"}
		else stuff "ap shell fg"	; 2026-12-25 owner: "Fix the missing ones as you see fit": the launcher brixia45.fg (tags ap shell fg) reached "shell fg" below and made the big splash; small splash as the other launchers.
		{spawn "ex_water_sm"}
		else stuff "shell fg"
		{spawn "ex_watersh_big"}
		else stuff "shell"	; 2026-12-25 sndfix
		{spawn "ex_water_sm"} else stuff "wp ammo big" {spawn "ex_watersh_big"}	; 2026-12-25 owner: "Fix the shell hits and the sounds": WP 107/120 mm mortars and mortar76.wp made no splash in shallow water; now the splash of the 107/120 mm HE mortars (ex_watersh_big). Was: {spawn "ex_water_sm"}
	}
)

{"shallow_water"
	{on bullet  ("shallow_water_bullets") }
	{on hit   ("water_hits")    }
	{on detonate
		("shallow_water_detonate")
;		("water_bullets")	; 2026-12-25 owner: "Fix the missing ones as you see fit": one splash per round: shallow_water_detonate now holds every size, this second chain gave a second splash.
	}
}
{"water"
	{on bullet  ("water_bullets") }
	{on hit   ("water_hits")    }
	{on detonate("water_detonate")  }
}
{"underwater"
	; {on hit   {con "underwater hit"}    }
	{on detonate
		("water_detonate")
		{if stuff "shell"
			{spawn "shellhole_big_ground"}
		}
	}
}

{"puddle"
	{on hit
		{if min_mass 100
			{spawn "spheredust_small"}
			else min_mass 10
			{spawn "spheredust_small_short"}
		}
	}
	{on detonate
		{if stuff "molotov_coctail"
			{spawn "ex_molot"}
			{spawn "fire_molot_ground"}
			{spawn "fire_shellhole"}
			;------------------ smoke and white phosphorus
			; 2026-12-22 (owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"): B-23, smoke and WP
			;   rounds as on rock and the other grounds. Was: no branch here, so 2 inch smoke and WP of 50 to 82 mm mortars and the
			;   rifle grenade made an HE burst with a crater, WP shells and 75 and 105 mm smoke an AP hit, the others nothing.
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
			else stuff "big sm"
			{spawn "ex_arm_big"}
			{spawn "smoke_shell"}
			else stuff "sm"
			{spawn "smoke_shell"}
			else stuff "shell_super fg"	; 2026-12-31 owner: burst size by filler: bombs of 120 kg, 300 mm rocket (29 kg)
			{spawn "ex_fg_maximum"}
			{spawn "crater_big" terrain_texmod}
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
			else stuff "shell_big_mortar"	; 2026-12-31 owner: burst size by filler: 107 to 150 mm mortar as on open ground
			{spawn "ex_fg_big_mortar"}
			{spawn "crater_norm" terrain_texmod}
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
			;------------------ smoke and white phosphorus
			;------------------ radioman arty call-in -------------------
			; 2026-12-31 owner: "Fix all but the disabled maps": the call-in flares work in a puddle. Was: no branch, the flare was lost
			else stuff "mortar_flaer"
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
			;------------------ radioman arty call-in -------------------
			else stuff "dynamite"
			{spawn "ex_satchel"}	; 2026-12-25 owner: "Fix the shell hits and the sounds": a charge of 2 to 3 kg is not a 100 kg bomb: sound of a 15 cm shell, same look. Was: {spawn "ex_bomb_big"}
			{spawn "shellhole_big"}
			else stuff "mortar_fg_medium"	; 2026-12-31 owner: burst size by filler: 81 to 90 mm mortar as a 75 mm shell
			{spawn "ex_fg_small"}
			{spawn "grenade_at_shellhole"}
			else stuff "grenade big"
			{spawn "ex_grenade_big"}
			{spawn "grenade_at_shellhole"}
			else stuff "grenade"
			{spawn "ex_grenade_sm"}
			{spawn "grenade_shellhole"}
			else stuff "small bullet"
			{spawn "ex_bul_sm_w"}
			else stuff "zenite"
			{spawn "ex_bul_big_w"}
			else stuff "bullet20 airplane"	; 2026-12-31 owner: "Fix all but the disabled maps": 20 and 23 mm aircraft guns (shell/bullet20.airplane.ammo has no tag zenite), as "zenite" above. Was: no branch, hit unseen and silent
			{spawn "ex_bul_big_w"}
			else stuff "bullet"
			{spawn "ex_bul_sm_w"}
			else stuff "big mortar"
			{spawn "ex_mort_big"}
			{spawn "shellhole_big"}
			else stuff "mortar"
			{spawn "ex_bomb_big"}
			{spawn "shellhole_medium"}
			; 2026-12-24 owner: "explosion fx for bm 13 16 is not right": rockets without a size_ tag, same burst as on open ground. Was: the aircraft bomb burst of "big shell fg bomb" below
			else stuff "medium_deep_fx bomb"	; M-13 (BM-13, BM-13-16)
			{spawn "ex_fg_medium_deep"}
			{spawn "crater_norm"}
			else stuff "small_deep_fx bomb"	; Panzerwerfer 42
			{spawn "ex_fg_small_deep"}
			{spawn "crater_norm"}
			else stuff "shell size_minimum fg"
			{spawn "ex_fg_minimum"}
			{spawn "grenade_shellhole" terrain_texmod}
			else stuff "shell size_minimum"
			{spawn "ex_ap_minimum"}
			else stuff "shell size_small fg"
			{spawn "ex_fg_small"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "shell size_small"
			{spawn "ex_ap_small"}
			else stuff "shell size_medium fg"
			{spawn "ex_fg_medium"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "shell size_medium"
			{spawn "ex_ap_medium"}
			else stuff "shell size_big fg"
			{spawn "ex_fg_big"}
			{spawn "crater_norm" terrain_texmod}
			else stuff "shell size_big"
			{spawn "ex_ap_medium"}
			else stuff "shell size_maximum"
			{spawn "ex_fg_maximum"}
			{spawn "crater_big" terrain_texmod}
			else stuff "big shell extra"
			{spawn "ex_bomb_big" offset 0 0 20}
			{spawn "crater_norm"}
			else stuff "big shell fg bomb no_crater small"
			{spawn "shockwave"}
			{spawn "ex_anti_big"}
			{spawn "shellhole4d3"}
			else stuff "big shell fg bomb no_crater"
			{spawn "ex_bomb_big"}
			{spawn "shellhole4d2"}
			else stuff "big shell fg bomb"
			{spawn "ex_bomb_big"}
			{spawn "crater_norm"}
			else stuff "big shell fg"
			{spawn "shockwave"}
			{spawn "ex_anti_big"}
			{spawn "crater_norm"}
			else stuff "big shell ap"
			{spawn "ex_arm_big"}
			{spawn "shellhole_big_ground"}
			else stuff "small shell fg"
			{spawn "shockwave"}
			{spawn "ex_anti_small"}
			{spawn "shellhole_big_ground"}
			else stuff "ap shell fg"	; 2026-12-25 owner: "Fix the missing ones as you see fit": the launcher brixia45.fg (tags ap shell fg) reached "shell fg" below and made the big HE burst; same burst as the other launchers and ground.inc:193.
			{spawn "ex_grenade_sm"}
			{spawn "shellhole_big_ground"}
			else stuff "shell fg"
			{spawn "shockwave"}
			{spawn "ex_anti_big"}
			{spawn "crater_norm"}
			else stuff "shell ap"
			{spawn "ex_grenade_sm"}	; 2026-12-25 owner: "Fix the missing ones as you see fit": launchers and AT rifle grenades (shell ap without a size tag) made the smoke shell puff ex_arm_sm; same burst as ground.inc:194. Was: {spawn "ex_arm_sm"}
			{spawn "shellhole_big_ground"}
			else stuff "mine antipersonnel"
			{spawn "ex_grenade_big"}
			{spawn "shellhole_medium"}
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
		}
	}
}

; swamp_terrain: {on} x3
;   e.g. ("swamp_terrain")
(define "swamp_terrain"
	{on hit   ("water_hits")    }
	{on bullet  ("water_bullets") }
	{on detonate("water_detonate")
;		("water_bullets")	; 2026-12-25 owner: "Fix the missing ones as you see fit": one splash per round: water_detonate now holds every size, this second chain gave a second splash.
		{if stuff "shell"
			{spawn "shellhole_big_ground"}
		}
	}
)

{"swamp"
	("swamp_terrain")
}


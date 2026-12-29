;SDL
{"air"
	{on detonate

		{if stuff "molotov_coctail"
			{spawn "ex_molot"}
			else stuff "wp grenade"
			{spawn "ex_wp"}
			else stuff "dynamite"
			{spawn "ex_satchel"}	; 2026-12-25 owner: "Fix the shell hits and the sounds": a charge of 2 to 3 kg is not a 100 kg bomb: sound of a 15 cm shell, same look. Was: {spawn "ex_bomb_big"}
			else stuff "cumulative shell fg grenade"
			{spawn "ex_grenade_sm"}
			else stuff "ap shell fg grenade"
			{spawn "ex_grenade_sm"}
			else stuff "grenade"
			{spawn "ex_air_big"}
			; 2026-12-24 owner: "explosion fx for bm 13 16 is not right": a rocket that hits a vehicle or a building more than 1 m up shows only the hit effect of generic.inc robz_hit_fx, as the
			;   rockets with a size_ tag do. Was: the aircraft bomb burst below on top of it
			else stuff "medium_deep_fx bomb"
			else stuff "small_deep_fx bomb"
			else stuff "big shell fg bomb"
			{spawn "ex_bomb_big"}
			else stuff "size_maximum"
			{spawn "ex_fg_maximum"}	; 2026-12-25 owner: "Fix the missing ones as you see fit": 203-600 mm and 20/30 cm rockets bursting more than 1 m up played ex_air_big2 (wob_he_s3), the same round on the ground plays ex_fg_maximum (wob_he_s5). Was: {spawn "ex_air_big2"}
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
		}
	}
}

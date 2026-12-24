; ============================================================================================================
; robz_godny_human.inc - soldier parts of the "robz changes" workshop item (3276952902, godny, Dec 2026)
; ============================================================================================================
; 2026-12-24 godny merge: layered gun sounds of hand-held weapons and the winter and desert uniforms. Was: none.
; Owner 2026-12-24: "Sounds uniforms and textures can all be brought over from the workshop linked".
;
; Why a file of its own: a save names a running timer by the number of its line, counted over all scripts (robz_load.inc,
;   head). The item put these lines into the middle of human.inc; here they stand after every older line. Included at
;   the end of robz_load.inc. A second block "human" is one level higher: its handlers run after those of human.inc.
;
; Changes against the item:
;   - sound names of their own per gun ("ls_mg42_burst_a_mid", was "ls_mid" for every gun): link_sound adds a sound and
;     never replaces one, play_sound plays the first of a name, so after a change of weapon the first gun was heard
;     (engine game/interaction/eIA_Generic.cpp:418-423, 486-503) [I, from the code].
;   - "winter_new" is given 0.3 s after spawn, after the face of human_texmods.inc (0.15 s): one texture variant at a time,
;     the later one wins. Was: at spawn, so a snow-map trigger in the first 0.15 s lost the winter texture.
;   - a load of a save: the uniform bones come back from the tags "texmod_w" / "texmod_d" (a man on foot is saved without
;     his bones, game/eSceneSerialize.cpp:385-389; the texture variant and the tags are saved). Was: "winter_new" again on
;     every load, so the snow-map trigger rolled a new pattern each time.
;   - {if bone "skinw"} / {if bone "skind"} before {bone cut "skins"}: a skin without them would lose its body.
;
; Map side: the triggers "winter_uniform" / "desert_uniform" of the snow and desert maps (*.mi) send the effects once a
;   second to every active, living man with the tag "winter_new". Weapon side: the props "ls_<gun>" in set/stuff.
; ------------------------------------------------------------------------------------------------------------

{"human"
	{on spawn
		; 2026-12-24 godny merge: uniforms. A new man gets "winter_new" for the map trigger; a loaded man gets his uniform bones back.
		{delay 0.3
			{if tagged "texmod_w"
				{bone cut "skins"}
				{bone show "skinw"}
				else tagged "texmod_d"
				{bone cut "skins"}
				{bone show "skind"}
				else
				{tags add "winter_new"}	; the "winter_uniform" / "desert_uniform" triggers of the snow and desert maps look for it
			}
		}
	}
	; 2026-12-24 godny merge: uniforms (item human.inc, guards and load tags added)
	{on "desert_uniform"	;called by the "desert_uniform" trigger of the desert maps
		{if tagged "winter_new"
			{tags remove "winter_new"}
			{if bone "skind"	; a skin without the desert body keeps its own (a cut "skins" with no "skind" leaves no body)
				{tags add "texmod_d"}	; for a load of a save: the bones of a man on foot are not saved, the texture is
				{bone cut "skins"}
				{bone show "skind"}
				{tex_mod "a1"}
				{if rand 0.12 {delay 0.1 {tex_mod "a2"}}
				else rand 0.13 {delay 0.1 {tex_mod "a3"}}
				else rand 0.14 {delay 0.1 {tex_mod "a4"}}
				else rand 0.16 {delay 0.1 {tex_mod "a5"}}
				else rand 0.18 {delay 0.1 {tex_mod "a6"}}
				else rand 0.21 {delay 0.1 {tex_mod "a7"}}
				else rand 0.25 {delay 0.1 {tex_mod "a8"}}
				else rand 0.33 {delay 0.1 {tex_mod "a9"}}
				else rand 0.50 {delay 0.1 {tex_mod "a10"}}
				}
			}
		}
	}
	{on "winter_uniform"	;called by the "winter_uniform" trigger of the snow maps
		{if tagged "winter_new"
			{tags remove "winter_new"}
			{if bone "skinw"	; a skin without the winter body keeps its own (a cut "skins" with no "skinw" leaves no body)
				{tags add "texmod_w"}	; for a load of a save: the bones of a man on foot are not saved, the texture is
				{bone cut "skins"}
				{bone show "skinw"}
				{tex_mod "1"}
				{if rand 0.9
					{if rand 0.1 {delay 0.1 {tex_mod "w3"}}
					else rand 0.1 {delay 0.1 {tex_mod "w4"}}
					else rand 0.1 {delay 0.1 {tex_mod "w5"}}
					else rand 0.1 {delay 0.1 {tex_mod "w6"}}
					else rand 0.1 {delay 0.1 {tex_mod "w7"}}
					else rand 0.1 {delay 0.1 {tex_mod "w8"}}
					else rand 0.1 {delay 0.1 {tex_mod "w9"}}
					else rand 0.1 {delay 0.1 {tex_mod "w10"}}
					else rand 0.1 {delay 0.1 {tex_mod "w11"}}
					else rand 0.1 {delay 0.1 {tex_mod "w12"}}
					}
				}
			}
		}
	}

	; 2026-12-24 godny merge: layered sounds: remember which gun is in hand and link its sounds
	{on "link_weapon"
		; layered sounds: remember which gun is in hand
		{tags remove "ls_besa_burst_b ls_1919_burst_b ls_bar_burst_b ls_besa_burst_c ls_breda_37_burst_a ls_breda_37_burst_c ls_breda_37_burst_b ls_breda_m31_c ls_breda_safat_b ls_bren_burst_c ls_browning_burst_b ls_browning_burst_c ls_ds_burst_b ls_dshk_burst_b ls_dshk_burst_c ls_dt_burst_b ls_dt_burst_c ls_fg42_shot_b ls_fg42_shot_c ls_besa_burst_a ls_johnson_m1941_burst_b ls_lewis_burst_c ls_maxim_burst_a ls_maxim_burst_b ls_maxim_burst_c ls_mg34_burst_a ls_mg34_burst_b ls_mg42_burst_a ls_sg_43_burst_b ls_solothurn_31m_b ls_solothurn_31m_c ls_type11_lmg_burst_c ls_type1hmg_burst_c ls_type92_mg13_burst_c ls_type96_lmg_burst_c ls_type97_lmg_burst_c ls_type99_lmg_burst_b ls_zb30_burst_c ls_colt_d ls_nagan_d ls_nagan_s ls_tt_d ls_valter_d ls_carcano_m91_s ls_enfield_s_s ls_enfield_shot_s ls_g43_shot_s ls_johnson_shot_s ls_m1903a4_s_s ls_m1903a4_shot_s ls_m1_shot_s ls_m1carbine_shot_b ls_m1carbine_shot_c ls_mauzer_s_s ls_mauzer_shot_s ls_mosin_s_s ls_mosin_shot_s ls_ptr_ptrs_s ls_ptr_type97at_s ls_shotgun_s ls_svt40_shot_s ls_type38_shot_s ls_type44_shot_s ls_type97sniper_shot_s ls_type99_shot_s ls_type99sniper_shot_s ls_danuvia_39m_burst_b ls_danuvia_43m_burst_b ls_m3a_burst_c ls_mkb42_burst_c ls_mp28_burst_c ls_mp38_burst_c ls_mp40_burst_b ls_mp40_burst_c ls_mp44_burst_c ls_mp44_burst_s ls_orita_burst_c ls_ppd40_burst_b ls_pps43_burst_b ls_ppsh_burst_b ls_sten_burst_b ls_sten_burst_c ls_tacsmg_burst_b ls_thompson_burst_b ls_type100smgearly_burst_b ls_type100smglate_burst_c ls_type2smg_burst_b"}
		{if stuff "ls_besa_burst_b"
			{tags add "ls_besa_burst_b"}
			{link_sound "ls_besa_burst_b_mid" "weapon/shot/layered/mguns/besa_burst_b/mid/"}
			{link_sound "ls_besa_burst_b_far" "weapon/shot/layered/mguns/besa_burst_b/far/"}
			{link_sound "ls_besa_burst_b_tail" "weapon/shot/layered/mguns/besa_burst_b/tail/"}
			{link_sound "ls_besa_burst_b_mid_tail" "weapon/shot/layered/mguns/besa_burst_b/mid_tail/"}
			{link_sound "ls_besa_burst_b_far_tail" "weapon/shot/layered/mguns/besa_burst_b/far_tail/"}
		else stuff "ls_1919_burst_b"
			{tags add "ls_1919_burst_b"}
			{link_sound "ls_1919_burst_b_mid" "weapon/shot/layered/mguns/1919_burst_b/mid/"}
			{link_sound "ls_1919_burst_b_far" "weapon/shot/layered/mguns/1919_burst_b/far/"}
			{link_sound "ls_1919_burst_b_tail" "weapon/shot/layered/mguns/1919_burst_b/tail/"}
			{link_sound "ls_1919_burst_b_mid_tail" "weapon/shot/layered/mguns/1919_burst_b/mid_tail/"}
			{link_sound "ls_1919_burst_b_far_tail" "weapon/shot/layered/mguns/1919_burst_b/far_tail/"}
		else stuff "ls_bar_burst_b"
			{tags add "ls_bar_burst_b"}
			{link_sound "ls_bar_burst_b_mid" "weapon/shot/layered/mguns/bar_burst_b/mid/"}
			{link_sound "ls_bar_burst_b_far" "weapon/shot/layered/mguns/bar_burst_b/far/"}
			{link_sound "ls_bar_burst_b_tail" "weapon/shot/layered/mguns/bar_burst_b/tail/"}
			{link_sound "ls_bar_burst_b_mid_tail" "weapon/shot/layered/mguns/bar_burst_b/mid_tail/"}
			{link_sound "ls_bar_burst_b_far_tail" "weapon/shot/layered/mguns/bar_burst_b/far_tail/"}
		else stuff "ls_besa_burst_c"
			{tags add "ls_besa_burst_c"}
			{link_sound "ls_besa_burst_c_mid" "weapon/shot/layered/mguns/besa_burst_c/mid/"}
			{link_sound "ls_besa_burst_c_far" "weapon/shot/layered/mguns/besa_burst_c/far/"}
			{link_sound "ls_besa_burst_c_tail" "weapon/shot/layered/mguns/besa_burst_c/tail/"}
			{link_sound "ls_besa_burst_c_mid_tail" "weapon/shot/layered/mguns/besa_burst_c/mid_tail/"}
			{link_sound "ls_besa_burst_c_far_tail" "weapon/shot/layered/mguns/besa_burst_c/far_tail/"}
		else stuff "ls_breda_37_burst_a"
			{tags add "ls_breda_37_burst_a"}
			{link_sound "ls_breda_37_burst_a_mid" "weapon/shot/layered/mguns/breda_37_burst_a/mid/"}
			{link_sound "ls_breda_37_burst_a_far" "weapon/shot/layered/mguns/breda_37_burst_a/far/"}
			{link_sound "ls_breda_37_burst_a_tail" "weapon/shot/layered/mguns/breda_37_burst_a/tail/"}
			{link_sound "ls_breda_37_burst_a_mid_tail" "weapon/shot/layered/mguns/breda_37_burst_a/mid_tail/"}
			{link_sound "ls_breda_37_burst_a_far_tail" "weapon/shot/layered/mguns/breda_37_burst_a/far_tail/"}
		else stuff "ls_breda_37_burst_c"
			{tags add "ls_breda_37_burst_c"}
			{link_sound "ls_breda_37_burst_c_mid" "weapon/shot/layered/mguns/breda_37_burst_c/mid/"}
			{link_sound "ls_breda_37_burst_c_far" "weapon/shot/layered/mguns/breda_37_burst_c/far/"}
			{link_sound "ls_breda_37_burst_c_tail" "weapon/shot/layered/mguns/breda_37_burst_c/tail/"}
			{link_sound "ls_breda_37_burst_c_mid_tail" "weapon/shot/layered/mguns/breda_37_burst_c/mid_tail/"}
			{link_sound "ls_breda_37_burst_c_far_tail" "weapon/shot/layered/mguns/breda_37_burst_c/far_tail/"}
		else stuff "ls_breda_37_burst_b"
			{tags add "ls_breda_37_burst_b"}
			{link_sound "ls_breda_37_burst_b_mid" "weapon/shot/layered/mguns/breda_37_burst_b/mid/"}
			{link_sound "ls_breda_37_burst_b_far" "weapon/shot/layered/mguns/breda_37_burst_b/far/"}
			{link_sound "ls_breda_37_burst_b_tail" "weapon/shot/layered/mguns/breda_37_burst_b/tail/"}
			{link_sound "ls_breda_37_burst_b_mid_tail" "weapon/shot/layered/mguns/breda_37_burst_b/mid_tail/"}
			{link_sound "ls_breda_37_burst_b_far_tail" "weapon/shot/layered/mguns/breda_37_burst_b/far_tail/"}
		else stuff "ls_breda_m31_c"
			{tags add "ls_breda_m31_c"}
			{link_sound "ls_breda_m31_c_mid" "weapon/shot/layered/mguns/breda_m31_c/mid/"}
			{link_sound "ls_breda_m31_c_far" "weapon/shot/layered/mguns/breda_m31_c/far/"}
			{link_sound "ls_breda_m31_c_tail" "weapon/shot/layered/mguns/breda_m31_c/tail/"}
			{link_sound "ls_breda_m31_c_mid_tail" "weapon/shot/layered/mguns/breda_m31_c/mid_tail/"}
			{link_sound "ls_breda_m31_c_far_tail" "weapon/shot/layered/mguns/breda_m31_c/far_tail/"}
		else stuff "ls_breda_safat_b"
			{tags add "ls_breda_safat_b"}
			{link_sound "ls_breda_safat_b_mid" "weapon/shot/layered/mguns/breda_safat_b/mid/"}
			{link_sound "ls_breda_safat_b_far" "weapon/shot/layered/mguns/breda_safat_b/far/"}
			{link_sound "ls_breda_safat_b_tail" "weapon/shot/layered/mguns/breda_safat_b/tail/"}
			{link_sound "ls_breda_safat_b_mid_tail" "weapon/shot/layered/mguns/breda_safat_b/mid_tail/"}
			{link_sound "ls_breda_safat_b_far_tail" "weapon/shot/layered/mguns/breda_safat_b/far_tail/"}
		else stuff "ls_bren_burst_c"
			{tags add "ls_bren_burst_c"}
			{link_sound "ls_bren_burst_c_mid" "weapon/shot/layered/mguns/bren_burst_c/mid/"}
			{link_sound "ls_bren_burst_c_far" "weapon/shot/layered/mguns/bren_burst_c/far/"}
			{link_sound "ls_bren_burst_c_tail" "weapon/shot/layered/mguns/bren_burst_c/tail/"}
			{link_sound "ls_bren_burst_c_mid_tail" "weapon/shot/layered/mguns/bren_burst_c/mid_tail/"}
			{link_sound "ls_bren_burst_c_far_tail" "weapon/shot/layered/mguns/bren_burst_c/far_tail/"}
		else stuff "ls_browning_burst_b"
			{tags add "ls_browning_burst_b"}
			{link_sound "ls_browning_burst_b_mid" "weapon/shot/layered/mguns/browning_burst_b/mid/"}
			{link_sound "ls_browning_burst_b_far" "weapon/shot/layered/mguns/browning_burst_b/far/"}
			{link_sound "ls_browning_burst_b_tail" "weapon/shot/layered/mguns/browning_burst_b/tail/"}
			{link_sound "ls_browning_burst_b_mid_tail" "weapon/shot/layered/mguns/browning_burst_b/mid_tail/"}
			{link_sound "ls_browning_burst_b_far_tail" "weapon/shot/layered/mguns/browning_burst_b/far_tail/"}
		else stuff "ls_browning_burst_c"
			{tags add "ls_browning_burst_c"}
			{link_sound "ls_browning_burst_c_mid" "weapon/shot/layered/mguns/browning_burst_c/mid/"}
			{link_sound "ls_browning_burst_c_far" "weapon/shot/layered/mguns/browning_burst_c/far/"}
			{link_sound "ls_browning_burst_c_tail" "weapon/shot/layered/mguns/browning_burst_c/tail/"}
			{link_sound "ls_browning_burst_c_mid_tail" "weapon/shot/layered/mguns/browning_burst_c/mid_tail/"}
			{link_sound "ls_browning_burst_c_far_tail" "weapon/shot/layered/mguns/browning_burst_c/far_tail/"}
		else stuff "ls_ds_burst_b"
			{tags add "ls_ds_burst_b"}
			{link_sound "ls_ds_burst_b_mid" "weapon/shot/layered/mguns/ds_burst_b/mid/"}
			{link_sound "ls_ds_burst_b_far" "weapon/shot/layered/mguns/ds_burst_b/far/"}
			{link_sound "ls_ds_burst_b_tail" "weapon/shot/layered/mguns/ds_burst_b/tail/"}
			{link_sound "ls_ds_burst_b_mid_tail" "weapon/shot/layered/mguns/ds_burst_b/mid_tail/"}
			{link_sound "ls_ds_burst_b_far_tail" "weapon/shot/layered/mguns/ds_burst_b/far_tail/"}
		else stuff "ls_dshk_burst_b"
			{tags add "ls_dshk_burst_b"}
			{link_sound "ls_dshk_burst_b_mid" "weapon/shot/layered/mguns/dshk_burst_b/mid/"}
			{link_sound "ls_dshk_burst_b_far" "weapon/shot/layered/mguns/dshk_burst_b/far/"}
			{link_sound "ls_dshk_burst_b_tail" "weapon/shot/layered/mguns/dshk_burst_b/tail/"}
			{link_sound "ls_dshk_burst_b_mid_tail" "weapon/shot/layered/mguns/dshk_burst_b/mid_tail/"}
			{link_sound "ls_dshk_burst_b_far_tail" "weapon/shot/layered/mguns/dshk_burst_b/far_tail/"}
		else stuff "ls_dshk_burst_c"
			{tags add "ls_dshk_burst_c"}
			{link_sound "ls_dshk_burst_c_mid" "weapon/shot/layered/mguns/dshk_burst_c/mid/"}
			{link_sound "ls_dshk_burst_c_far" "weapon/shot/layered/mguns/dshk_burst_c/far/"}
			{link_sound "ls_dshk_burst_c_tail" "weapon/shot/layered/mguns/dshk_burst_c/tail/"}
			{link_sound "ls_dshk_burst_c_mid_tail" "weapon/shot/layered/mguns/dshk_burst_c/mid_tail/"}
			{link_sound "ls_dshk_burst_c_far_tail" "weapon/shot/layered/mguns/dshk_burst_c/far_tail/"}
		else stuff "ls_dt_burst_b"
			{tags add "ls_dt_burst_b"}
			{link_sound "ls_dt_burst_b_mid" "weapon/shot/layered/mguns/dt_burst_b/mid/"}
			{link_sound "ls_dt_burst_b_far" "weapon/shot/layered/mguns/dt_burst_b/far/"}
			{link_sound "ls_dt_burst_b_tail" "weapon/shot/layered/mguns/dt_burst_b/tail/"}
			{link_sound "ls_dt_burst_b_mid_tail" "weapon/shot/layered/mguns/dt_burst_b/mid_tail/"}
			{link_sound "ls_dt_burst_b_far_tail" "weapon/shot/layered/mguns/dt_burst_b/far_tail/"}
		else stuff "ls_dt_burst_c"
			{tags add "ls_dt_burst_c"}
			{link_sound "ls_dt_burst_c_mid" "weapon/shot/layered/mguns/dt_burst_c/mid/"}
			{link_sound "ls_dt_burst_c_far" "weapon/shot/layered/mguns/dt_burst_c/far/"}
			{link_sound "ls_dt_burst_c_tail" "weapon/shot/layered/mguns/dt_burst_c/tail/"}
			{link_sound "ls_dt_burst_c_mid_tail" "weapon/shot/layered/mguns/dt_burst_c/mid_tail/"}
			{link_sound "ls_dt_burst_c_far_tail" "weapon/shot/layered/mguns/dt_burst_c/far_tail/"}
		else stuff "ls_fg42_shot_b"
			{tags add "ls_fg42_shot_b"}
			{link_sound "ls_fg42_shot_b_mid" "weapon/shot/layered/mguns/fg42_shot_b/mid/"}
			{link_sound "ls_fg42_shot_b_far" "weapon/shot/layered/mguns/fg42_shot_b/far/"}
			{link_sound "ls_fg42_shot_b_tail" "weapon/shot/layered/mguns/fg42_shot_b/tail/"}
			{link_sound "ls_fg42_shot_b_mid_tail" "weapon/shot/layered/mguns/fg42_shot_b/mid_tail/"}
			{link_sound "ls_fg42_shot_b_far_tail" "weapon/shot/layered/mguns/fg42_shot_b/far_tail/"}
		else stuff "ls_fg42_shot_c"
			{tags add "ls_fg42_shot_c"}
			{link_sound "ls_fg42_shot_c_mid" "weapon/shot/layered/mguns/fg42_shot_c/mid/"}
			{link_sound "ls_fg42_shot_c_far" "weapon/shot/layered/mguns/fg42_shot_c/far/"}
			{link_sound "ls_fg42_shot_c_tail" "weapon/shot/layered/mguns/fg42_shot_c/tail/"}
			{link_sound "ls_fg42_shot_c_mid_tail" "weapon/shot/layered/mguns/fg42_shot_c/mid_tail/"}
			{link_sound "ls_fg42_shot_c_far_tail" "weapon/shot/layered/mguns/fg42_shot_c/far_tail/"}
		else stuff "ls_besa_burst_a"
			{tags add "ls_besa_burst_a"}
			{link_sound "ls_besa_burst_a_mid" "weapon/shot/layered/mguns/besa_burst_a/mid/"}
			{link_sound "ls_besa_burst_a_far" "weapon/shot/layered/mguns/besa_burst_a/far/"}
			{link_sound "ls_besa_burst_a_tail" "weapon/shot/layered/mguns/besa_burst_a/tail/"}
			{link_sound "ls_besa_burst_a_mid_tail" "weapon/shot/layered/mguns/besa_burst_a/mid_tail/"}
			{link_sound "ls_besa_burst_a_far_tail" "weapon/shot/layered/mguns/besa_burst_a/far_tail/"}
		else stuff "ls_johnson_m1941_burst_b"
			{tags add "ls_johnson_m1941_burst_b"}
			{link_sound "ls_johnson_m1941_burst_b_mid" "weapon/shot/layered/mguns/johnson_m1941_burst_b/mid/"}
			{link_sound "ls_johnson_m1941_burst_b_far" "weapon/shot/layered/mguns/johnson_m1941_burst_b/far/"}
			{link_sound "ls_johnson_m1941_burst_b_tail" "weapon/shot/layered/mguns/johnson_m1941_burst_b/tail/"}
			{link_sound "ls_johnson_m1941_burst_b_mid_tail" "weapon/shot/layered/mguns/johnson_m1941_burst_b/mid_tail/"}
			{link_sound "ls_johnson_m1941_burst_b_far_tail" "weapon/shot/layered/mguns/johnson_m1941_burst_b/far_tail/"}
		else stuff "ls_lewis_burst_c"
			{tags add "ls_lewis_burst_c"}
			{link_sound "ls_lewis_burst_c_mid" "weapon/shot/layered/mguns/lewis_burst_c/mid/"}
			{link_sound "ls_lewis_burst_c_far" "weapon/shot/layered/mguns/lewis_burst_c/far/"}
			{link_sound "ls_lewis_burst_c_tail" "weapon/shot/layered/mguns/lewis_burst_c/tail/"}
			{link_sound "ls_lewis_burst_c_mid_tail" "weapon/shot/layered/mguns/lewis_burst_c/mid_tail/"}
			{link_sound "ls_lewis_burst_c_far_tail" "weapon/shot/layered/mguns/lewis_burst_c/far_tail/"}
		else stuff "ls_maxim_burst_a"
			{tags add "ls_maxim_burst_a"}
			{link_sound "ls_maxim_burst_a_mid" "weapon/shot/layered/mguns/maxim_burst_a/mid/"}
			{link_sound "ls_maxim_burst_a_far" "weapon/shot/layered/mguns/maxim_burst_a/far/"}
			{link_sound "ls_maxim_burst_a_tail" "weapon/shot/layered/mguns/maxim_burst_a/tail/"}
			{link_sound "ls_maxim_burst_a_mid_tail" "weapon/shot/layered/mguns/maxim_burst_a/mid_tail/"}
			{link_sound "ls_maxim_burst_a_far_tail" "weapon/shot/layered/mguns/maxim_burst_a/far_tail/"}
		else stuff "ls_maxim_burst_b"
			{tags add "ls_maxim_burst_b"}
			{link_sound "ls_maxim_burst_b_mid" "weapon/shot/layered/mguns/maxim_burst_b/mid/"}
			{link_sound "ls_maxim_burst_b_far" "weapon/shot/layered/mguns/maxim_burst_b/far/"}
			{link_sound "ls_maxim_burst_b_tail" "weapon/shot/layered/mguns/maxim_burst_b/tail/"}
			{link_sound "ls_maxim_burst_b_mid_tail" "weapon/shot/layered/mguns/maxim_burst_b/mid_tail/"}
			{link_sound "ls_maxim_burst_b_far_tail" "weapon/shot/layered/mguns/maxim_burst_b/far_tail/"}
		else stuff "ls_maxim_burst_c"
			{tags add "ls_maxim_burst_c"}
			{link_sound "ls_maxim_burst_c_mid" "weapon/shot/layered/mguns/maxim_burst_c/mid/"}
			{link_sound "ls_maxim_burst_c_far" "weapon/shot/layered/mguns/maxim_burst_c/far/"}
			{link_sound "ls_maxim_burst_c_tail" "weapon/shot/layered/mguns/maxim_burst_c/tail/"}
			{link_sound "ls_maxim_burst_c_mid_tail" "weapon/shot/layered/mguns/maxim_burst_c/mid_tail/"}
			{link_sound "ls_maxim_burst_c_far_tail" "weapon/shot/layered/mguns/maxim_burst_c/far_tail/"}
		else stuff "ls_mg34_burst_a"
			{tags add "ls_mg34_burst_a"}
			{link_sound "ls_mg34_burst_a_mid" "weapon/shot/layered/mguns/mg34_burst_a/mid/"}
			{link_sound "ls_mg34_burst_a_far" "weapon/shot/layered/mguns/mg34_burst_a/far/"}
			{link_sound "ls_mg34_burst_a_tail" "weapon/shot/layered/mguns/mg34_burst_a/tail/"}
			{link_sound "ls_mg34_burst_a_mid_tail" "weapon/shot/layered/mguns/mg34_burst_a/mid_tail/"}
			{link_sound "ls_mg34_burst_a_far_tail" "weapon/shot/layered/mguns/mg34_burst_a/far_tail/"}
		else stuff "ls_mg34_burst_b"
			{tags add "ls_mg34_burst_b"}
			{link_sound "ls_mg34_burst_b_mid" "weapon/shot/layered/mguns/mg34_burst_b/mid/"}
			{link_sound "ls_mg34_burst_b_far" "weapon/shot/layered/mguns/mg34_burst_b/far/"}
			{link_sound "ls_mg34_burst_b_tail" "weapon/shot/layered/mguns/mg34_burst_b/tail/"}
			{link_sound "ls_mg34_burst_b_mid_tail" "weapon/shot/layered/mguns/mg34_burst_b/mid_tail/"}
			{link_sound "ls_mg34_burst_b_far_tail" "weapon/shot/layered/mguns/mg34_burst_b/far_tail/"}
		else stuff "ls_mg42_burst_a"
			{tags add "ls_mg42_burst_a"}
			{link_sound "ls_mg42_burst_a_mid" "weapon/shot/layered/mguns/mg42_burst_a/mid/"}
			{link_sound "ls_mg42_burst_a_far" "weapon/shot/layered/mguns/mg42_burst_a/far/"}
			{link_sound "ls_mg42_burst_a_tail" "weapon/shot/layered/mguns/mg42_burst_a/tail/"}
			{link_sound "ls_mg42_burst_a_mid_tail" "weapon/shot/layered/mguns/mg42_burst_a/mid_tail/"}
			{link_sound "ls_mg42_burst_a_far_tail" "weapon/shot/layered/mguns/mg42_burst_a/far_tail/"}
		else stuff "ls_sg_43_burst_b"
			{tags add "ls_sg_43_burst_b"}
			{link_sound "ls_sg_43_burst_b_mid" "weapon/shot/layered/mguns/sg_43_burst_b/mid/"}
			{link_sound "ls_sg_43_burst_b_far" "weapon/shot/layered/mguns/sg_43_burst_b/far/"}
			{link_sound "ls_sg_43_burst_b_tail" "weapon/shot/layered/mguns/sg_43_burst_b/tail/"}
			{link_sound "ls_sg_43_burst_b_mid_tail" "weapon/shot/layered/mguns/sg_43_burst_b/mid_tail/"}
			{link_sound "ls_sg_43_burst_b_far_tail" "weapon/shot/layered/mguns/sg_43_burst_b/far_tail/"}
		else stuff "ls_solothurn_31m_b"
			{tags add "ls_solothurn_31m_b"}
			{link_sound "ls_solothurn_31m_b_mid" "weapon/shot/layered/mguns/solothurn_31m_b/mid/"}
			{link_sound "ls_solothurn_31m_b_far" "weapon/shot/layered/mguns/solothurn_31m_b/far/"}
			{link_sound "ls_solothurn_31m_b_tail" "weapon/shot/layered/mguns/solothurn_31m_b/tail/"}
			{link_sound "ls_solothurn_31m_b_mid_tail" "weapon/shot/layered/mguns/solothurn_31m_b/mid_tail/"}
			{link_sound "ls_solothurn_31m_b_far_tail" "weapon/shot/layered/mguns/solothurn_31m_b/far_tail/"}
		else stuff "ls_solothurn_31m_c"
			{tags add "ls_solothurn_31m_c"}
			{link_sound "ls_solothurn_31m_c_mid" "weapon/shot/layered/mguns/solothurn_31m_c/mid/"}
			{link_sound "ls_solothurn_31m_c_far" "weapon/shot/layered/mguns/solothurn_31m_c/far/"}
			{link_sound "ls_solothurn_31m_c_tail" "weapon/shot/layered/mguns/solothurn_31m_c/tail/"}
			{link_sound "ls_solothurn_31m_c_mid_tail" "weapon/shot/layered/mguns/solothurn_31m_c/mid_tail/"}
			{link_sound "ls_solothurn_31m_c_far_tail" "weapon/shot/layered/mguns/solothurn_31m_c/far_tail/"}
		else stuff "ls_type11_lmg_burst_c"
			{tags add "ls_type11_lmg_burst_c"}
			{link_sound "ls_type11_lmg_burst_c_mid" "weapon/shot/layered/mguns/type11_lmg_burst_c/mid/"}
			{link_sound "ls_type11_lmg_burst_c_far" "weapon/shot/layered/mguns/type11_lmg_burst_c/far/"}
			{link_sound "ls_type11_lmg_burst_c_tail" "weapon/shot/layered/mguns/type11_lmg_burst_c/tail/"}
			{link_sound "ls_type11_lmg_burst_c_mid_tail" "weapon/shot/layered/mguns/type11_lmg_burst_c/mid_tail/"}
			{link_sound "ls_type11_lmg_burst_c_far_tail" "weapon/shot/layered/mguns/type11_lmg_burst_c/far_tail/"}
		else stuff "ls_type1hmg_burst_c"
			{tags add "ls_type1hmg_burst_c"}
			{link_sound "ls_type1hmg_burst_c_mid" "weapon/shot/layered/mguns/type1hmg_burst_c/mid/"}
			{link_sound "ls_type1hmg_burst_c_far" "weapon/shot/layered/mguns/type1hmg_burst_c/far/"}
			{link_sound "ls_type1hmg_burst_c_tail" "weapon/shot/layered/mguns/type1hmg_burst_c/tail/"}
			{link_sound "ls_type1hmg_burst_c_mid_tail" "weapon/shot/layered/mguns/type1hmg_burst_c/mid_tail/"}
			{link_sound "ls_type1hmg_burst_c_far_tail" "weapon/shot/layered/mguns/type1hmg_burst_c/far_tail/"}
		else stuff "ls_type92_mg13_burst_c"
			{tags add "ls_type92_mg13_burst_c"}
			{link_sound "ls_type92_mg13_burst_c_mid" "weapon/shot/layered/mguns/type92_mg13_burst_c/mid/"}
			{link_sound "ls_type92_mg13_burst_c_far" "weapon/shot/layered/mguns/type92_mg13_burst_c/far/"}
			{link_sound "ls_type92_mg13_burst_c_tail" "weapon/shot/layered/mguns/type92_mg13_burst_c/tail/"}
			{link_sound "ls_type92_mg13_burst_c_mid_tail" "weapon/shot/layered/mguns/type92_mg13_burst_c/mid_tail/"}
			{link_sound "ls_type92_mg13_burst_c_far_tail" "weapon/shot/layered/mguns/type92_mg13_burst_c/far_tail/"}
		else stuff "ls_type96_lmg_burst_c"
			{tags add "ls_type96_lmg_burst_c"}
			{link_sound "ls_type96_lmg_burst_c_mid" "weapon/shot/layered/mguns/type96_lmg_burst_c/mid/"}
			{link_sound "ls_type96_lmg_burst_c_far" "weapon/shot/layered/mguns/type96_lmg_burst_c/far/"}
			{link_sound "ls_type96_lmg_burst_c_tail" "weapon/shot/layered/mguns/type96_lmg_burst_c/tail/"}
			{link_sound "ls_type96_lmg_burst_c_mid_tail" "weapon/shot/layered/mguns/type96_lmg_burst_c/mid_tail/"}
			{link_sound "ls_type96_lmg_burst_c_far_tail" "weapon/shot/layered/mguns/type96_lmg_burst_c/far_tail/"}
		else stuff "ls_type97_lmg_burst_c"
			{tags add "ls_type97_lmg_burst_c"}
			{link_sound "ls_type97_lmg_burst_c_mid" "weapon/shot/layered/mguns/type97_lmg_burst_c/mid/"}
			{link_sound "ls_type97_lmg_burst_c_far" "weapon/shot/layered/mguns/type97_lmg_burst_c/far/"}
			{link_sound "ls_type97_lmg_burst_c_tail" "weapon/shot/layered/mguns/type97_lmg_burst_c/tail/"}
			{link_sound "ls_type97_lmg_burst_c_mid_tail" "weapon/shot/layered/mguns/type97_lmg_burst_c/mid_tail/"}
			{link_sound "ls_type97_lmg_burst_c_far_tail" "weapon/shot/layered/mguns/type97_lmg_burst_c/far_tail/"}
		else stuff "ls_type99_lmg_burst_b"
			{tags add "ls_type99_lmg_burst_b"}
			{link_sound "ls_type99_lmg_burst_b_mid" "weapon/shot/layered/mguns/type99_lmg_burst_b/mid/"}
			{link_sound "ls_type99_lmg_burst_b_far" "weapon/shot/layered/mguns/type99_lmg_burst_b/far/"}
			{link_sound "ls_type99_lmg_burst_b_tail" "weapon/shot/layered/mguns/type99_lmg_burst_b/tail/"}
			{link_sound "ls_type99_lmg_burst_b_mid_tail" "weapon/shot/layered/mguns/type99_lmg_burst_b/mid_tail/"}
			{link_sound "ls_type99_lmg_burst_b_far_tail" "weapon/shot/layered/mguns/type99_lmg_burst_b/far_tail/"}
		else stuff "ls_zb30_burst_c"
			{tags add "ls_zb30_burst_c"}
			{link_sound "ls_zb30_burst_c_mid" "weapon/shot/layered/mguns/zb30_burst_c/mid/"}
			{link_sound "ls_zb30_burst_c_far" "weapon/shot/layered/mguns/zb30_burst_c/far/"}
			{link_sound "ls_zb30_burst_c_tail" "weapon/shot/layered/mguns/zb30_burst_c/tail/"}
			{link_sound "ls_zb30_burst_c_mid_tail" "weapon/shot/layered/mguns/zb30_burst_c/mid_tail/"}
			{link_sound "ls_zb30_burst_c_far_tail" "weapon/shot/layered/mguns/zb30_burst_c/far_tail/"}
		else stuff "ls_colt_d"
			{tags add "ls_colt_d"}
			{link_sound "ls_colt_d_mid" "weapon/shot/layered/pistols/colt_d/mid/"}
			{link_sound "ls_colt_d_far" "weapon/shot/layered/pistols/colt_d/far/"}
			{link_sound "ls_colt_d_tail" "weapon/shot/layered/pistols/colt_d/tail/"}
			{link_sound "ls_colt_d_mid_tail" "weapon/shot/layered/pistols/colt_d/mid_tail/"}
			{link_sound "ls_colt_d_far_tail" "weapon/shot/layered/pistols/colt_d/far_tail/"}
		else stuff "ls_nagan_d"
			{tags add "ls_nagan_d"}
			{link_sound "ls_nagan_d_mid" "weapon/shot/layered/pistols/nagan_d/mid/"}
			{link_sound "ls_nagan_d_far" "weapon/shot/layered/pistols/nagan_d/far/"}
			{link_sound "ls_nagan_d_tail" "weapon/shot/layered/pistols/nagan_d/tail/"}
			{link_sound "ls_nagan_d_mid_tail" "weapon/shot/layered/pistols/nagan_d/mid_tail/"}
			{link_sound "ls_nagan_d_far_tail" "weapon/shot/layered/pistols/nagan_d/far_tail/"}
		else stuff "ls_nagan_s"
			{tags add "ls_nagan_s"}
			{link_sound "ls_nagan_s_mid" "weapon/shot/layered/pistols/nagan_s/mid/"}
			{link_sound "ls_nagan_s_far" "weapon/shot/layered/pistols/nagan_s/far/"}
		else stuff "ls_tt_d"
			{tags add "ls_tt_d"}
			{link_sound "ls_tt_d_mid" "weapon/shot/layered/pistols/tt_d/mid/"}
			{link_sound "ls_tt_d_far" "weapon/shot/layered/pistols/tt_d/far/"}
			{link_sound "ls_tt_d_tail" "weapon/shot/layered/pistols/tt_d/tail/"}
			{link_sound "ls_tt_d_mid_tail" "weapon/shot/layered/pistols/tt_d/mid_tail/"}
			{link_sound "ls_tt_d_far_tail" "weapon/shot/layered/pistols/tt_d/far_tail/"}
		else stuff "ls_valter_d"
			{tags add "ls_valter_d"}
			{link_sound "ls_valter_d_mid" "weapon/shot/layered/pistols/valter_d/mid/"}
			{link_sound "ls_valter_d_far" "weapon/shot/layered/pistols/valter_d/far/"}
			{link_sound "ls_valter_d_tail" "weapon/shot/layered/pistols/valter_d/tail/"}
			{link_sound "ls_valter_d_mid_tail" "weapon/shot/layered/pistols/valter_d/mid_tail/"}
			{link_sound "ls_valter_d_far_tail" "weapon/shot/layered/pistols/valter_d/far_tail/"}
		else stuff "ls_carcano_m91_s"
			{tags add "ls_carcano_m91_s"}
			{link_sound "ls_carcano_m91_s_mid" "weapon/shot/layered/rifles/carcano_m91_s/mid/"}
			{link_sound "ls_carcano_m91_s_far" "weapon/shot/layered/rifles/carcano_m91_s/far/"}
		else stuff "ls_enfield_s_s"
			{tags add "ls_enfield_s_s"}
			{link_sound "ls_enfield_s_s_mid" "weapon/shot/layered/rifles/enfield_s_s/mid/"}
			{link_sound "ls_enfield_s_s_far" "weapon/shot/layered/rifles/enfield_s_s/far/"}
			{link_sound "ls_enfield_s_s_tail" "weapon/shot/layered/rifles/enfield_s_s/tail/"}
			{link_sound "ls_enfield_s_s_mid_tail" "weapon/shot/layered/rifles/enfield_s_s/mid_tail/"}
			{link_sound "ls_enfield_s_s_far_tail" "weapon/shot/layered/rifles/enfield_s_s/far_tail/"}
		else stuff "ls_enfield_shot_s"
			{tags add "ls_enfield_shot_s"}
			{link_sound "ls_enfield_shot_s_mid" "weapon/shot/layered/rifles/enfield_shot_s/mid/"}
			{link_sound "ls_enfield_shot_s_far" "weapon/shot/layered/rifles/enfield_shot_s/far/"}
			{link_sound "ls_enfield_shot_s_tail" "weapon/shot/layered/rifles/enfield_shot_s/tail/"}
			{link_sound "ls_enfield_shot_s_mid_tail" "weapon/shot/layered/rifles/enfield_shot_s/mid_tail/"}
			{link_sound "ls_enfield_shot_s_far_tail" "weapon/shot/layered/rifles/enfield_shot_s/far_tail/"}
		else stuff "ls_g43_shot_s"
			{tags add "ls_g43_shot_s"}
			{link_sound "ls_g43_shot_s_mid" "weapon/shot/layered/rifles/g43_shot_s/mid/"}
			{link_sound "ls_g43_shot_s_far" "weapon/shot/layered/rifles/g43_shot_s/far/"}
			{link_sound "ls_g43_shot_s_tail" "weapon/shot/layered/rifles/g43_shot_s/tail/"}
			{link_sound "ls_g43_shot_s_mid_tail" "weapon/shot/layered/rifles/g43_shot_s/mid_tail/"}
			{link_sound "ls_g43_shot_s_far_tail" "weapon/shot/layered/rifles/g43_shot_s/far_tail/"}
		else stuff "ls_johnson_shot_s"
			{tags add "ls_johnson_shot_s"}
			{link_sound "ls_johnson_shot_s_mid" "weapon/shot/layered/rifles/johnson_shot_s/mid/"}
			{link_sound "ls_johnson_shot_s_far" "weapon/shot/layered/rifles/johnson_shot_s/far/"}
		else stuff "ls_m1903a4_s_s"
			{tags add "ls_m1903a4_s_s"}
			{link_sound "ls_m1903a4_s_s_mid" "weapon/shot/layered/rifles/m1903a4_s_s/mid/"}
			{link_sound "ls_m1903a4_s_s_far" "weapon/shot/layered/rifles/m1903a4_s_s/far/"}
		else stuff "ls_m1903a4_shot_s"
			{tags add "ls_m1903a4_shot_s"}
			{link_sound "ls_m1903a4_shot_s_mid" "weapon/shot/layered/rifles/m1903a4_shot_s/mid/"}
			{link_sound "ls_m1903a4_shot_s_far" "weapon/shot/layered/rifles/m1903a4_shot_s/far/"}
		else stuff "ls_m1_shot_s"
			{tags add "ls_m1_shot_s"}
			{link_sound "ls_m1_shot_s_mid" "weapon/shot/layered/rifles/m1_shot_s/mid/"}
			{link_sound "ls_m1_shot_s_far" "weapon/shot/layered/rifles/m1_shot_s/far/"}
			{link_sound "ls_m1_shot_s_tail" "weapon/shot/layered/rifles/m1_shot_s/tail/"}
			{link_sound "ls_m1_shot_s_mid_tail" "weapon/shot/layered/rifles/m1_shot_s/mid_tail/"}
			{link_sound "ls_m1_shot_s_far_tail" "weapon/shot/layered/rifles/m1_shot_s/far_tail/"}
		else stuff "ls_m1carbine_shot_b"
			{tags add "ls_m1carbine_shot_b"}
			{link_sound "ls_m1carbine_shot_b_mid" "weapon/shot/layered/rifles/m1carbine_shot_b/mid/"}
			{link_sound "ls_m1carbine_shot_b_far" "weapon/shot/layered/rifles/m1carbine_shot_b/far/"}
			{link_sound "ls_m1carbine_shot_b_tail" "weapon/shot/layered/rifles/m1carbine_shot_b/tail/"}
			{link_sound "ls_m1carbine_shot_b_mid_tail" "weapon/shot/layered/rifles/m1carbine_shot_b/mid_tail/"}
			{link_sound "ls_m1carbine_shot_b_far_tail" "weapon/shot/layered/rifles/m1carbine_shot_b/far_tail/"}
		else stuff "ls_m1carbine_shot_c"
			{tags add "ls_m1carbine_shot_c"}
			{link_sound "ls_m1carbine_shot_c_mid" "weapon/shot/layered/rifles/m1carbine_shot_c/mid/"}
			{link_sound "ls_m1carbine_shot_c_far" "weapon/shot/layered/rifles/m1carbine_shot_c/far/"}
			{link_sound "ls_m1carbine_shot_c_tail" "weapon/shot/layered/rifles/m1carbine_shot_c/tail/"}
			{link_sound "ls_m1carbine_shot_c_mid_tail" "weapon/shot/layered/rifles/m1carbine_shot_c/mid_tail/"}
			{link_sound "ls_m1carbine_shot_c_far_tail" "weapon/shot/layered/rifles/m1carbine_shot_c/far_tail/"}
		else stuff "ls_mauzer_s_s"
			{tags add "ls_mauzer_s_s"}
			{link_sound "ls_mauzer_s_s_mid" "weapon/shot/layered/rifles/mauzer_s_s/mid/"}
			{link_sound "ls_mauzer_s_s_far" "weapon/shot/layered/rifles/mauzer_s_s/far/"}
		else stuff "ls_mauzer_shot_s"
			{tags add "ls_mauzer_shot_s"}
			{link_sound "ls_mauzer_shot_s_mid" "weapon/shot/layered/rifles/mauzer_shot_s/mid/"}
			{link_sound "ls_mauzer_shot_s_far" "weapon/shot/layered/rifles/mauzer_shot_s/far/"}
		else stuff "ls_mosin_s_s"
			{tags add "ls_mosin_s_s"}
			{link_sound "ls_mosin_s_s_mid" "weapon/shot/layered/rifles/mosin_s_s/mid/"}
			{link_sound "ls_mosin_s_s_far" "weapon/shot/layered/rifles/mosin_s_s/far/"}
			{link_sound "ls_mosin_s_s_tail" "weapon/shot/layered/rifles/mosin_s_s/tail/"}
			{link_sound "ls_mosin_s_s_mid_tail" "weapon/shot/layered/rifles/mosin_s_s/mid_tail/"}
			{link_sound "ls_mosin_s_s_far_tail" "weapon/shot/layered/rifles/mosin_s_s/far_tail/"}
		else stuff "ls_mosin_shot_s"
			{tags add "ls_mosin_shot_s"}
			{link_sound "ls_mosin_shot_s_mid" "weapon/shot/layered/rifles/mosin_shot_s/mid/"}
			{link_sound "ls_mosin_shot_s_far" "weapon/shot/layered/rifles/mosin_shot_s/far/"}
		else stuff "ls_ptr_ptrs_s"
			{tags add "ls_ptr_ptrs_s"}
			{link_sound "ls_ptr_ptrs_s_mid" "weapon/shot/layered/rifles/ptr_ptrs_s/mid/"}
			{link_sound "ls_ptr_ptrs_s_far" "weapon/shot/layered/rifles/ptr_ptrs_s/far/"}
		else stuff "ls_ptr_type97at_s"
			{tags add "ls_ptr_type97at_s"}
			{link_sound "ls_ptr_type97at_s_mid" "weapon/shot/layered/rifles/ptr_type97at_s/mid/"}
			{link_sound "ls_ptr_type97at_s_far" "weapon/shot/layered/rifles/ptr_type97at_s/far/"}
		else stuff "ls_shotgun_s"
			{tags add "ls_shotgun_s"}
			{link_sound "ls_shotgun_s_mid" "weapon/shot/layered/rifles/shotgun_s/mid/"}
			{link_sound "ls_shotgun_s_far" "weapon/shot/layered/rifles/shotgun_s/far/"}
		else stuff "ls_svt40_shot_s"
			{tags add "ls_svt40_shot_s"}
			{link_sound "ls_svt40_shot_s_mid" "weapon/shot/layered/rifles/svt40_shot_s/mid/"}
			{link_sound "ls_svt40_shot_s_far" "weapon/shot/layered/rifles/svt40_shot_s/far/"}
			{link_sound "ls_svt40_shot_s_tail" "weapon/shot/layered/rifles/svt40_shot_s/tail/"}
			{link_sound "ls_svt40_shot_s_mid_tail" "weapon/shot/layered/rifles/svt40_shot_s/mid_tail/"}
			{link_sound "ls_svt40_shot_s_far_tail" "weapon/shot/layered/rifles/svt40_shot_s/far_tail/"}
		else stuff "ls_type38_shot_s"
			{tags add "ls_type38_shot_s"}
			{link_sound "ls_type38_shot_s_mid" "weapon/shot/layered/rifles/type38_shot_s/mid/"}
			{link_sound "ls_type38_shot_s_far" "weapon/shot/layered/rifles/type38_shot_s/far/"}
		else stuff "ls_type44_shot_s"
			{tags add "ls_type44_shot_s"}
			{link_sound "ls_type44_shot_s_mid" "weapon/shot/layered/rifles/type44_shot_s/mid/"}
			{link_sound "ls_type44_shot_s_far" "weapon/shot/layered/rifles/type44_shot_s/far/"}
		else stuff "ls_type97sniper_shot_s"
			{tags add "ls_type97sniper_shot_s"}
			{link_sound "ls_type97sniper_shot_s_mid" "weapon/shot/layered/rifles/type97sniper_shot_s/mid/"}
			{link_sound "ls_type97sniper_shot_s_far" "weapon/shot/layered/rifles/type97sniper_shot_s/far/"}
		else stuff "ls_type99_shot_s"
			{tags add "ls_type99_shot_s"}
			{link_sound "ls_type99_shot_s_mid" "weapon/shot/layered/rifles/type99_shot_s/mid/"}
			{link_sound "ls_type99_shot_s_far" "weapon/shot/layered/rifles/type99_shot_s/far/"}
		else stuff "ls_type99sniper_shot_s"
			{tags add "ls_type99sniper_shot_s"}
			{link_sound "ls_type99sniper_shot_s_mid" "weapon/shot/layered/rifles/type99sniper_shot_s/mid/"}
			{link_sound "ls_type99sniper_shot_s_far" "weapon/shot/layered/rifles/type99sniper_shot_s/far/"}
		else stuff "ls_danuvia_39m_burst_b"
			{tags add "ls_danuvia_39m_burst_b"}
			{link_sound "ls_danuvia_39m_burst_b_mid" "weapon/shot/layered/smgs/danuvia_39m_burst_b/mid/"}
			{link_sound "ls_danuvia_39m_burst_b_far" "weapon/shot/layered/smgs/danuvia_39m_burst_b/far/"}
			{link_sound "ls_danuvia_39m_burst_b_tail" "weapon/shot/layered/smgs/danuvia_39m_burst_b/tail/"}
			{link_sound "ls_danuvia_39m_burst_b_mid_tail" "weapon/shot/layered/smgs/danuvia_39m_burst_b/mid_tail/"}
			{link_sound "ls_danuvia_39m_burst_b_far_tail" "weapon/shot/layered/smgs/danuvia_39m_burst_b/far_tail/"}
		else stuff "ls_danuvia_43m_burst_b"
			{tags add "ls_danuvia_43m_burst_b"}
			{link_sound "ls_danuvia_43m_burst_b_mid" "weapon/shot/layered/smgs/danuvia_43m_burst_b/mid/"}
			{link_sound "ls_danuvia_43m_burst_b_far" "weapon/shot/layered/smgs/danuvia_43m_burst_b/far/"}
			{link_sound "ls_danuvia_43m_burst_b_tail" "weapon/shot/layered/smgs/danuvia_43m_burst_b/tail/"}
			{link_sound "ls_danuvia_43m_burst_b_mid_tail" "weapon/shot/layered/smgs/danuvia_43m_burst_b/mid_tail/"}
			{link_sound "ls_danuvia_43m_burst_b_far_tail" "weapon/shot/layered/smgs/danuvia_43m_burst_b/far_tail/"}
		else stuff "ls_m3a_burst_c"
			{tags add "ls_m3a_burst_c"}
			{link_sound "ls_m3a_burst_c_mid" "weapon/shot/layered/smgs/m3a_burst_c/mid/"}
			{link_sound "ls_m3a_burst_c_far" "weapon/shot/layered/smgs/m3a_burst_c/far/"}
			{link_sound "ls_m3a_burst_c_tail" "weapon/shot/layered/smgs/m3a_burst_c/tail/"}
			{link_sound "ls_m3a_burst_c_mid_tail" "weapon/shot/layered/smgs/m3a_burst_c/mid_tail/"}
			{link_sound "ls_m3a_burst_c_far_tail" "weapon/shot/layered/smgs/m3a_burst_c/far_tail/"}
		else stuff "ls_mkb42_burst_c"
			{tags add "ls_mkb42_burst_c"}
			{link_sound "ls_mkb42_burst_c_mid" "weapon/shot/layered/smgs/mkb42_burst_c/mid/"}
			{link_sound "ls_mkb42_burst_c_far" "weapon/shot/layered/smgs/mkb42_burst_c/far/"}
			{link_sound "ls_mkb42_burst_c_tail" "weapon/shot/layered/smgs/mkb42_burst_c/tail/"}
			{link_sound "ls_mkb42_burst_c_mid_tail" "weapon/shot/layered/smgs/mkb42_burst_c/mid_tail/"}
			{link_sound "ls_mkb42_burst_c_far_tail" "weapon/shot/layered/smgs/mkb42_burst_c/far_tail/"}
		else stuff "ls_mp28_burst_c"
			{tags add "ls_mp28_burst_c"}
			{link_sound "ls_mp28_burst_c_mid" "weapon/shot/layered/smgs/mp28_burst_c/mid/"}
			{link_sound "ls_mp28_burst_c_far" "weapon/shot/layered/smgs/mp28_burst_c/far/"}
			{link_sound "ls_mp28_burst_c_tail" "weapon/shot/layered/smgs/mp28_burst_c/tail/"}
			{link_sound "ls_mp28_burst_c_mid_tail" "weapon/shot/layered/smgs/mp28_burst_c/mid_tail/"}
			{link_sound "ls_mp28_burst_c_far_tail" "weapon/shot/layered/smgs/mp28_burst_c/far_tail/"}
		else stuff "ls_mp38_burst_c"
			{tags add "ls_mp38_burst_c"}
			{link_sound "ls_mp38_burst_c_mid" "weapon/shot/layered/smgs/mp38_burst_c/mid/"}
			{link_sound "ls_mp38_burst_c_far" "weapon/shot/layered/smgs/mp38_burst_c/far/"}
			{link_sound "ls_mp38_burst_c_tail" "weapon/shot/layered/smgs/mp38_burst_c/tail/"}
			{link_sound "ls_mp38_burst_c_mid_tail" "weapon/shot/layered/smgs/mp38_burst_c/mid_tail/"}
			{link_sound "ls_mp38_burst_c_far_tail" "weapon/shot/layered/smgs/mp38_burst_c/far_tail/"}
		else stuff "ls_mp40_burst_b"
			{tags add "ls_mp40_burst_b"}
			{link_sound "ls_mp40_burst_b_mid" "weapon/shot/layered/smgs/mp40_burst_b/mid/"}
			{link_sound "ls_mp40_burst_b_far" "weapon/shot/layered/smgs/mp40_burst_b/far/"}
			{link_sound "ls_mp40_burst_b_tail" "weapon/shot/layered/smgs/mp40_burst_b/tail/"}
			{link_sound "ls_mp40_burst_b_mid_tail" "weapon/shot/layered/smgs/mp40_burst_b/mid_tail/"}
			{link_sound "ls_mp40_burst_b_far_tail" "weapon/shot/layered/smgs/mp40_burst_b/far_tail/"}
		else stuff "ls_mp40_burst_c"
			{tags add "ls_mp40_burst_c"}
			{link_sound "ls_mp40_burst_c_mid" "weapon/shot/layered/smgs/mp40_burst_c/mid/"}
			{link_sound "ls_mp40_burst_c_far" "weapon/shot/layered/smgs/mp40_burst_c/far/"}
			{link_sound "ls_mp40_burst_c_tail" "weapon/shot/layered/smgs/mp40_burst_c/tail/"}
			{link_sound "ls_mp40_burst_c_mid_tail" "weapon/shot/layered/smgs/mp40_burst_c/mid_tail/"}
			{link_sound "ls_mp40_burst_c_far_tail" "weapon/shot/layered/smgs/mp40_burst_c/far_tail/"}
		else stuff "ls_mp44_burst_c"
			{tags add "ls_mp44_burst_c"}
			{link_sound "ls_mp44_burst_c_mid" "weapon/shot/layered/smgs/mp44_burst_c/mid/"}
			{link_sound "ls_mp44_burst_c_far" "weapon/shot/layered/smgs/mp44_burst_c/far/"}
			{link_sound "ls_mp44_burst_c_tail" "weapon/shot/layered/smgs/mp44_burst_c/tail/"}
			{link_sound "ls_mp44_burst_c_mid_tail" "weapon/shot/layered/smgs/mp44_burst_c/mid_tail/"}
			{link_sound "ls_mp44_burst_c_far_tail" "weapon/shot/layered/smgs/mp44_burst_c/far_tail/"}
		else stuff "ls_mp44_burst_s"
			{tags add "ls_mp44_burst_s"}
			{link_sound "ls_mp44_burst_s_mid" "weapon/shot/layered/smgs/mp44_burst_s/mid/"}
			{link_sound "ls_mp44_burst_s_far" "weapon/shot/layered/smgs/mp44_burst_s/far/"}
			{link_sound "ls_mp44_burst_s_tail" "weapon/shot/layered/smgs/mp44_burst_s/tail/"}
			{link_sound "ls_mp44_burst_s_mid_tail" "weapon/shot/layered/smgs/mp44_burst_s/mid_tail/"}
			{link_sound "ls_mp44_burst_s_far_tail" "weapon/shot/layered/smgs/mp44_burst_s/far_tail/"}
		else stuff "ls_orita_burst_c"
			{tags add "ls_orita_burst_c"}
			{link_sound "ls_orita_burst_c_mid" "weapon/shot/layered/smgs/orita_burst_c/mid/"}
			{link_sound "ls_orita_burst_c_far" "weapon/shot/layered/smgs/orita_burst_c/far/"}
			{link_sound "ls_orita_burst_c_tail" "weapon/shot/layered/smgs/orita_burst_c/tail/"}
			{link_sound "ls_orita_burst_c_mid_tail" "weapon/shot/layered/smgs/orita_burst_c/mid_tail/"}
			{link_sound "ls_orita_burst_c_far_tail" "weapon/shot/layered/smgs/orita_burst_c/far_tail/"}
		else stuff "ls_ppd40_burst_b"
			{tags add "ls_ppd40_burst_b"}
			{link_sound "ls_ppd40_burst_b_mid" "weapon/shot/layered/smgs/ppd40_burst_b/mid/"}
			{link_sound "ls_ppd40_burst_b_far" "weapon/shot/layered/smgs/ppd40_burst_b/far/"}
			{link_sound "ls_ppd40_burst_b_tail" "weapon/shot/layered/smgs/ppd40_burst_b/tail/"}
			{link_sound "ls_ppd40_burst_b_mid_tail" "weapon/shot/layered/smgs/ppd40_burst_b/mid_tail/"}
			{link_sound "ls_ppd40_burst_b_far_tail" "weapon/shot/layered/smgs/ppd40_burst_b/far_tail/"}
		else stuff "ls_pps43_burst_b"
			{tags add "ls_pps43_burst_b"}
			{link_sound "ls_pps43_burst_b_mid" "weapon/shot/layered/smgs/pps43_burst_b/mid/"}
			{link_sound "ls_pps43_burst_b_far" "weapon/shot/layered/smgs/pps43_burst_b/far/"}
			{link_sound "ls_pps43_burst_b_tail" "weapon/shot/layered/smgs/pps43_burst_b/tail/"}
			{link_sound "ls_pps43_burst_b_mid_tail" "weapon/shot/layered/smgs/pps43_burst_b/mid_tail/"}
			{link_sound "ls_pps43_burst_b_far_tail" "weapon/shot/layered/smgs/pps43_burst_b/far_tail/"}
		else stuff "ls_ppsh_burst_b"
			{tags add "ls_ppsh_burst_b"}
			{link_sound "ls_ppsh_burst_b_mid" "weapon/shot/layered/smgs/ppsh_burst_b/mid/"}
			{link_sound "ls_ppsh_burst_b_far" "weapon/shot/layered/smgs/ppsh_burst_b/far/"}
			{link_sound "ls_ppsh_burst_b_tail" "weapon/shot/layered/smgs/ppsh_burst_b/tail/"}
			{link_sound "ls_ppsh_burst_b_mid_tail" "weapon/shot/layered/smgs/ppsh_burst_b/mid_tail/"}
			{link_sound "ls_ppsh_burst_b_far_tail" "weapon/shot/layered/smgs/ppsh_burst_b/far_tail/"}
		else stuff "ls_sten_burst_b"
			{tags add "ls_sten_burst_b"}
			{link_sound "ls_sten_burst_b_mid" "weapon/shot/layered/smgs/sten_burst_b/mid/"}
			{link_sound "ls_sten_burst_b_far" "weapon/shot/layered/smgs/sten_burst_b/far/"}
			{link_sound "ls_sten_burst_b_tail" "weapon/shot/layered/smgs/sten_burst_b/tail/"}
			{link_sound "ls_sten_burst_b_mid_tail" "weapon/shot/layered/smgs/sten_burst_b/mid_tail/"}
			{link_sound "ls_sten_burst_b_far_tail" "weapon/shot/layered/smgs/sten_burst_b/far_tail/"}
		else stuff "ls_sten_burst_c"
			{tags add "ls_sten_burst_c"}
			{link_sound "ls_sten_burst_c_mid" "weapon/shot/layered/smgs/sten_burst_c/mid/"}
			{link_sound "ls_sten_burst_c_far" "weapon/shot/layered/smgs/sten_burst_c/far/"}
			{link_sound "ls_sten_burst_c_tail" "weapon/shot/layered/smgs/sten_burst_c/tail/"}
			{link_sound "ls_sten_burst_c_mid_tail" "weapon/shot/layered/smgs/sten_burst_c/mid_tail/"}
			{link_sound "ls_sten_burst_c_far_tail" "weapon/shot/layered/smgs/sten_burst_c/far_tail/"}
		else stuff "ls_tacsmg_burst_b"
			{tags add "ls_tacsmg_burst_b"}
			{link_sound "ls_tacsmg_burst_b_mid" "weapon/shot/layered/smgs/tacsmg_burst_b/mid/"}
			{link_sound "ls_tacsmg_burst_b_far" "weapon/shot/layered/smgs/tacsmg_burst_b/far/"}
			{link_sound "ls_tacsmg_burst_b_tail" "weapon/shot/layered/smgs/tacsmg_burst_b/tail/"}
			{link_sound "ls_tacsmg_burst_b_mid_tail" "weapon/shot/layered/smgs/tacsmg_burst_b/mid_tail/"}
			{link_sound "ls_tacsmg_burst_b_far_tail" "weapon/shot/layered/smgs/tacsmg_burst_b/far_tail/"}
		else stuff "ls_thompson_burst_b"
			{tags add "ls_thompson_burst_b"}
			{link_sound "ls_thompson_burst_b_mid" "weapon/shot/layered/smgs/thompson_burst_b/mid/"}
			{link_sound "ls_thompson_burst_b_far" "weapon/shot/layered/smgs/thompson_burst_b/far/"}
			{link_sound "ls_thompson_burst_b_tail" "weapon/shot/layered/smgs/thompson_burst_b/tail/"}
			{link_sound "ls_thompson_burst_b_mid_tail" "weapon/shot/layered/smgs/thompson_burst_b/mid_tail/"}
			{link_sound "ls_thompson_burst_b_far_tail" "weapon/shot/layered/smgs/thompson_burst_b/far_tail/"}
		else stuff "ls_type100smgearly_burst_b"
			{tags add "ls_type100smgearly_burst_b"}
			{link_sound "ls_type100smgearly_burst_b_mid" "weapon/shot/layered/smgs/type100smgearly_burst_b/mid/"}
			{link_sound "ls_type100smgearly_burst_b_far" "weapon/shot/layered/smgs/type100smgearly_burst_b/far/"}
			{link_sound "ls_type100smgearly_burst_b_tail" "weapon/shot/layered/smgs/type100smgearly_burst_b/tail/"}
			{link_sound "ls_type100smgearly_burst_b_mid_tail" "weapon/shot/layered/smgs/type100smgearly_burst_b/mid_tail/"}
			{link_sound "ls_type100smgearly_burst_b_far_tail" "weapon/shot/layered/smgs/type100smgearly_burst_b/far_tail/"}
		else stuff "ls_type100smglate_burst_c"
			{tags add "ls_type100smglate_burst_c"}
			{link_sound "ls_type100smglate_burst_c_mid" "weapon/shot/layered/smgs/type100smglate_burst_c/mid/"}
			{link_sound "ls_type100smglate_burst_c_far" "weapon/shot/layered/smgs/type100smglate_burst_c/far/"}
			{link_sound "ls_type100smglate_burst_c_tail" "weapon/shot/layered/smgs/type100smglate_burst_c/tail/"}
			{link_sound "ls_type100smglate_burst_c_mid_tail" "weapon/shot/layered/smgs/type100smglate_burst_c/mid_tail/"}
			{link_sound "ls_type100smglate_burst_c_far_tail" "weapon/shot/layered/smgs/type100smglate_burst_c/far_tail/"}
		else stuff "ls_type2smg_burst_b"
			{tags add "ls_type2smg_burst_b"}
			{link_sound "ls_type2smg_burst_b_mid" "weapon/shot/layered/smgs/type2smg_burst_b/mid/"}
			{link_sound "ls_type2smg_burst_b_far" "weapon/shot/layered/smgs/type2smg_burst_b/far/"}
			{link_sound "ls_type2smg_burst_b_tail" "weapon/shot/layered/smgs/type2smg_burst_b/tail/"}
			{link_sound "ls_type2smg_burst_b_mid_tail" "weapon/shot/layered/smgs/type2smg_burst_b/mid_tail/"}
			{link_sound "ls_type2smg_burst_b_far_tail" "weapon/shot/layered/smgs/type2smg_burst_b/far_tail/"}
		}
	}

	; 2026-12-24 godny merge: layered sounds: mid and far heads on every shot, one tail per layer when the burst stops
	{on fire "hand_right"
		; layered sounds: mid and far heads on every shot, one tail per layer when the burst stops
		; only with a gun in the hand: throwing a grenade is a shot from hand_right too, and it has no muzzle bone
		{if bone "foresight3"
			{if tagged "ls_besa_burst_b"
				{play_sound "ls_besa_burst_b_mid"}
				{play_sound "ls_besa_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.19 "layered_tail"
					{play_sound "ls_besa_burst_b_tail"}
					{play_sound "ls_besa_burst_b_mid_tail"}
					{play_sound "ls_besa_burst_b_far_tail"}
				}
			else tagged "ls_1919_burst_b"
				{play_sound "ls_1919_burst_b_mid"}
				{play_sound "ls_1919_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.19 "layered_tail"
					{play_sound "ls_1919_burst_b_tail"}
					{play_sound "ls_1919_burst_b_mid_tail"}
					{play_sound "ls_1919_burst_b_far_tail"}
				}
			else tagged "ls_bar_burst_b"
				{play_sound "ls_bar_burst_b_mid"}
				{play_sound "ls_bar_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.178 "layered_tail"
					{play_sound "ls_bar_burst_b_tail"}
					{play_sound "ls_bar_burst_b_mid_tail"}
					{play_sound "ls_bar_burst_b_far_tail"}
				}
			else tagged "ls_besa_burst_c"
				{play_sound "ls_besa_burst_c_mid"}
				{play_sound "ls_besa_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.243 "layered_tail"
					{play_sound "ls_besa_burst_c_tail"}
					{play_sound "ls_besa_burst_c_mid_tail"}
					{play_sound "ls_besa_burst_c_far_tail"}
				}
			else tagged "ls_breda_37_burst_a"
				{play_sound "ls_breda_37_burst_a_mid"}
				{play_sound "ls_breda_37_burst_a_far"}
				{kill_delay "layered_tail"}
				{delay 0.117 "layered_tail"
					{play_sound "ls_breda_37_burst_a_tail"}
					{play_sound "ls_breda_37_burst_a_mid_tail"}
					{play_sound "ls_breda_37_burst_a_far_tail"}
				}
			else tagged "ls_breda_37_burst_c"
				{play_sound "ls_breda_37_burst_c_mid"}
				{play_sound "ls_breda_37_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.243 "layered_tail"
					{play_sound "ls_breda_37_burst_c_tail"}
					{play_sound "ls_breda_37_burst_c_mid_tail"}
					{play_sound "ls_breda_37_burst_c_far_tail"}
				}
			else tagged "ls_breda_37_burst_b"
				{play_sound "ls_breda_37_burst_b_mid"}
				{play_sound "ls_breda_37_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.19 "layered_tail"
					{play_sound "ls_breda_37_burst_b_tail"}
					{play_sound "ls_breda_37_burst_b_mid_tail"}
					{play_sound "ls_breda_37_burst_b_far_tail"}
				}
			else tagged "ls_breda_m31_c"
				{play_sound "ls_breda_m31_c_mid"}
				{play_sound "ls_breda_m31_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.243 "layered_tail"
					{play_sound "ls_breda_m31_c_tail"}
					{play_sound "ls_breda_m31_c_mid_tail"}
					{play_sound "ls_breda_m31_c_far_tail"}
				}
			else tagged "ls_breda_safat_b"
				{play_sound "ls_breda_safat_b_mid"}
				{play_sound "ls_breda_safat_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.15 "layered_tail"
					{play_sound "ls_breda_safat_b_tail"}
					{play_sound "ls_breda_safat_b_mid_tail"}
					{play_sound "ls_breda_safat_b_far_tail"}
				}
			else tagged "ls_bren_burst_c"
				{play_sound "ls_bren_burst_c_mid"}
				{play_sound "ls_bren_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.215 "layered_tail"
					{play_sound "ls_bren_burst_c_tail"}
					{play_sound "ls_bren_burst_c_mid_tail"}
					{play_sound "ls_bren_burst_c_far_tail"}
				}
			else tagged "ls_browning_burst_b"
				{play_sound "ls_browning_burst_b_mid"}
				{play_sound "ls_browning_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.15 "layered_tail"
					{play_sound "ls_browning_burst_b_tail"}
					{play_sound "ls_browning_burst_b_mid_tail"}
					{play_sound "ls_browning_burst_b_far_tail"}
				}
			else tagged "ls_browning_burst_c"
				{play_sound "ls_browning_burst_c_mid"}
				{play_sound "ls_browning_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.222 "layered_tail"
					{play_sound "ls_browning_burst_c_tail"}
					{play_sound "ls_browning_burst_c_mid_tail"}
					{play_sound "ls_browning_burst_c_far_tail"}
				}
			else tagged "ls_ds_burst_b"
				{play_sound "ls_ds_burst_b_mid"}
				{play_sound "ls_ds_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.15 "layered_tail"
					{play_sound "ls_ds_burst_b_tail"}
					{play_sound "ls_ds_burst_b_mid_tail"}
					{play_sound "ls_ds_burst_b_far_tail"}
				}
			else tagged "ls_dshk_burst_b"
				{play_sound "ls_dshk_burst_b_mid"}
				{play_sound "ls_dshk_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.19 "layered_tail"
					{play_sound "ls_dshk_burst_b_tail"}
					{play_sound "ls_dshk_burst_b_mid_tail"}
					{play_sound "ls_dshk_burst_b_far_tail"}
				}
			else tagged "ls_dshk_burst_c"
				{play_sound "ls_dshk_burst_c_mid"}
				{play_sound "ls_dshk_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.243 "layered_tail"
					{play_sound "ls_dshk_burst_c_tail"}
					{play_sound "ls_dshk_burst_c_mid_tail"}
					{play_sound "ls_dshk_burst_c_far_tail"}
				}
			else tagged "ls_dt_burst_b"
				{play_sound "ls_dt_burst_b_mid"}
				{play_sound "ls_dt_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.178 "layered_tail"
					{play_sound "ls_dt_burst_b_tail"}
					{play_sound "ls_dt_burst_b_mid_tail"}
					{play_sound "ls_dt_burst_b_far_tail"}
				}
			else tagged "ls_dt_burst_c"
				{play_sound "ls_dt_burst_c_mid"}
				{play_sound "ls_dt_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.205 "layered_tail"
					{play_sound "ls_dt_burst_c_tail"}
					{play_sound "ls_dt_burst_c_mid_tail"}
					{play_sound "ls_dt_burst_c_far_tail"}
				}
			else tagged "ls_fg42_shot_b"
				{play_sound "ls_fg42_shot_b_mid"}
				{play_sound "ls_fg42_shot_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.158 "layered_tail"
					{play_sound "ls_fg42_shot_b_tail"}
					{play_sound "ls_fg42_shot_b_mid_tail"}
					{play_sound "ls_fg42_shot_b_far_tail"}
				}
			else tagged "ls_fg42_shot_c"
				{play_sound "ls_fg42_shot_c_mid"}
				{play_sound "ls_fg42_shot_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.243 "layered_tail"
					{play_sound "ls_fg42_shot_c_tail"}
					{play_sound "ls_fg42_shot_c_mid_tail"}
					{play_sound "ls_fg42_shot_c_far_tail"}
				}
			else tagged "ls_besa_burst_a"
				{play_sound "ls_besa_burst_a_mid"}
				{play_sound "ls_besa_burst_a_far"}
				{kill_delay "layered_tail"}
				{delay 0.126 "layered_tail"
					{play_sound "ls_besa_burst_a_tail"}
					{play_sound "ls_besa_burst_a_mid_tail"}
					{play_sound "ls_besa_burst_a_far_tail"}
				}
			else tagged "ls_johnson_m1941_burst_b"
				{play_sound "ls_johnson_m1941_burst_b_mid"}
				{play_sound "ls_johnson_m1941_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.137 "layered_tail"
					{play_sound "ls_johnson_m1941_burst_b_tail"}
					{play_sound "ls_johnson_m1941_burst_b_mid_tail"}
					{play_sound "ls_johnson_m1941_burst_b_far_tail"}
				}
			else tagged "ls_lewis_burst_c"
				{play_sound "ls_lewis_burst_c_mid"}
				{play_sound "ls_lewis_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.205 "layered_tail"
					{play_sound "ls_lewis_burst_c_tail"}
					{play_sound "ls_lewis_burst_c_mid_tail"}
					{play_sound "ls_lewis_burst_c_far_tail"}
				}
			else tagged "ls_maxim_burst_a"
				{play_sound "ls_maxim_burst_a_mid"}
				{play_sound "ls_maxim_burst_a_far"}
				{kill_delay "layered_tail"}
				{delay 0.078 "layered_tail"
					{play_sound "ls_maxim_burst_a_tail"}
					{play_sound "ls_maxim_burst_a_mid_tail"}
					{play_sound "ls_maxim_burst_a_far_tail"}
				}
			else tagged "ls_maxim_burst_b"
				{play_sound "ls_maxim_burst_b_mid"}
				{play_sound "ls_maxim_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.19 "layered_tail"
					{play_sound "ls_maxim_burst_b_tail"}
					{play_sound "ls_maxim_burst_b_mid_tail"}
					{play_sound "ls_maxim_burst_b_far_tail"}
				}
			else tagged "ls_maxim_burst_c"
				{play_sound "ls_maxim_burst_c_mid"}
				{play_sound "ls_maxim_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.222 "layered_tail"
					{play_sound "ls_maxim_burst_c_tail"}
					{play_sound "ls_maxim_burst_c_mid_tail"}
					{play_sound "ls_maxim_burst_c_far_tail"}
				}
			else tagged "ls_mg34_burst_a"
				{play_sound "ls_mg34_burst_a_mid"}
				{play_sound "ls_mg34_burst_a_far"}
				{kill_delay "layered_tail"}
				{delay 0.11 "layered_tail"
					{play_sound "ls_mg34_burst_a_tail"}
					{play_sound "ls_mg34_burst_a_mid_tail"}
					{play_sound "ls_mg34_burst_a_far_tail"}
				}
			else tagged "ls_mg34_burst_b"
				{play_sound "ls_mg34_burst_b_mid"}
				{play_sound "ls_mg34_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.15 "layered_tail"
					{play_sound "ls_mg34_burst_b_tail"}
					{play_sound "ls_mg34_burst_b_mid_tail"}
					{play_sound "ls_mg34_burst_b_far_tail"}
				}
			else tagged "ls_mg42_burst_a"
				{play_sound "ls_mg42_burst_a_mid"}
				{play_sound "ls_mg42_burst_a_far"}
				{kill_delay "layered_tail"}
				{delay 0.11 "layered_tail"
					{play_sound "ls_mg42_burst_a_tail"}
					{play_sound "ls_mg42_burst_a_mid_tail"}
					{play_sound "ls_mg42_burst_a_far_tail"}
				}
			else tagged "ls_sg_43_burst_b"
				{play_sound "ls_sg_43_burst_b_mid"}
				{play_sound "ls_sg_43_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.15 "layered_tail"
					{play_sound "ls_sg_43_burst_b_tail"}
					{play_sound "ls_sg_43_burst_b_mid_tail"}
					{play_sound "ls_sg_43_burst_b_far_tail"}
				}
			else tagged "ls_solothurn_31m_b"
				{play_sound "ls_solothurn_31m_b_mid"}
				{play_sound "ls_solothurn_31m_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.167 "layered_tail"
					{play_sound "ls_solothurn_31m_b_tail"}
					{play_sound "ls_solothurn_31m_b_mid_tail"}
					{play_sound "ls_solothurn_31m_b_far_tail"}
				}
			else tagged "ls_solothurn_31m_c"
				{play_sound "ls_solothurn_31m_c_mid"}
				{play_sound "ls_solothurn_31m_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.222 "layered_tail"
					{play_sound "ls_solothurn_31m_c_tail"}
					{play_sound "ls_solothurn_31m_c_mid_tail"}
					{play_sound "ls_solothurn_31m_c_far_tail"}
				}
			else tagged "ls_type11_lmg_burst_c"
				{play_sound "ls_type11_lmg_burst_c_mid"}
				{play_sound "ls_type11_lmg_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.222 "layered_tail"
					{play_sound "ls_type11_lmg_burst_c_tail"}
					{play_sound "ls_type11_lmg_burst_c_mid_tail"}
					{play_sound "ls_type11_lmg_burst_c_far_tail"}
				}
			else tagged "ls_type1hmg_burst_c"
				{play_sound "ls_type1hmg_burst_c_mid"}
				{play_sound "ls_type1hmg_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.243 "layered_tail"
					{play_sound "ls_type1hmg_burst_c_tail"}
					{play_sound "ls_type1hmg_burst_c_mid_tail"}
					{play_sound "ls_type1hmg_burst_c_far_tail"}
				}
			else tagged "ls_type92_mg13_burst_c"
				{play_sound "ls_type92_mg13_burst_c_mid"}
				{play_sound "ls_type92_mg13_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.243 "layered_tail"
					{play_sound "ls_type92_mg13_burst_c_tail"}
					{play_sound "ls_type92_mg13_burst_c_mid_tail"}
					{play_sound "ls_type92_mg13_burst_c_far_tail"}
				}
			else tagged "ls_type96_lmg_burst_c"
				{play_sound "ls_type96_lmg_burst_c_mid"}
				{play_sound "ls_type96_lmg_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.211 "layered_tail"
					{play_sound "ls_type96_lmg_burst_c_tail"}
					{play_sound "ls_type96_lmg_burst_c_mid_tail"}
					{play_sound "ls_type96_lmg_burst_c_far_tail"}
				}
			else tagged "ls_type97_lmg_burst_c"
				{play_sound "ls_type97_lmg_burst_c_mid"}
				{play_sound "ls_type97_lmg_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.222 "layered_tail"
					{play_sound "ls_type97_lmg_burst_c_tail"}
					{play_sound "ls_type97_lmg_burst_c_mid_tail"}
					{play_sound "ls_type97_lmg_burst_c_far_tail"}
				}
			else tagged "ls_type99_lmg_burst_b"
				{play_sound "ls_type99_lmg_burst_b_mid"}
				{play_sound "ls_type99_lmg_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.178 "layered_tail"
					{play_sound "ls_type99_lmg_burst_b_tail"}
					{play_sound "ls_type99_lmg_burst_b_mid_tail"}
					{play_sound "ls_type99_lmg_burst_b_far_tail"}
				}
			else tagged "ls_zb30_burst_c"
				{play_sound "ls_zb30_burst_c_mid"}
				{play_sound "ls_zb30_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.222 "layered_tail"
					{play_sound "ls_zb30_burst_c_tail"}
					{play_sound "ls_zb30_burst_c_mid_tail"}
					{play_sound "ls_zb30_burst_c_far_tail"}
				}
			else tagged "ls_colt_d"
				{play_sound "ls_colt_d_mid"}
				{play_sound "ls_colt_d_far"}
				{kill_delay "layered_tail"}
				{delay 0.43 "layered_tail"
					{play_sound "ls_colt_d_tail"}
					{play_sound "ls_colt_d_mid_tail"}
					{play_sound "ls_colt_d_far_tail"}
				}
			else tagged "ls_nagan_d"
				{play_sound "ls_nagan_d_mid"}
				{play_sound "ls_nagan_d_far"}
				{kill_delay "layered_tail"}
				{delay 0.304 "layered_tail"
					{play_sound "ls_nagan_d_tail"}
					{play_sound "ls_nagan_d_mid_tail"}
					{play_sound "ls_nagan_d_far_tail"}
				}
			else tagged "ls_nagan_s"
				{play_sound "ls_nagan_s_mid"}
				{play_sound "ls_nagan_s_far"}
			else tagged "ls_tt_d"
				{play_sound "ls_tt_d_mid"}
				{play_sound "ls_tt_d_far"}
				{kill_delay "layered_tail"}
				{delay 0.304 "layered_tail"
					{play_sound "ls_tt_d_tail"}
					{play_sound "ls_tt_d_mid_tail"}
					{play_sound "ls_tt_d_far_tail"}
				}
			else tagged "ls_valter_d"
				{play_sound "ls_valter_d_mid"}
				{play_sound "ls_valter_d_far"}
				{kill_delay "layered_tail"}
				{delay 0.304 "layered_tail"
					{play_sound "ls_valter_d_tail"}
					{play_sound "ls_valter_d_mid_tail"}
					{play_sound "ls_valter_d_far_tail"}
				}
			else tagged "ls_carcano_m91_s"
				{play_sound "ls_carcano_m91_s_mid"}
				{play_sound "ls_carcano_m91_s_far"}
			else tagged "ls_enfield_s_s"
				{play_sound "ls_enfield_s_s_mid"}
				{play_sound "ls_enfield_s_s_far"}
				{kill_delay "layered_tail"}
				{delay 0.12 "layered_tail"
					{play_sound "ls_enfield_s_s_tail"}
					{play_sound "ls_enfield_s_s_mid_tail"}
					{play_sound "ls_enfield_s_s_far_tail"}
				}
			else tagged "ls_enfield_shot_s"
				{play_sound "ls_enfield_shot_s_mid"}
				{play_sound "ls_enfield_shot_s_far"}
				{kill_delay "layered_tail"}
				{delay 0.12 "layered_tail"
					{play_sound "ls_enfield_shot_s_tail"}
					{play_sound "ls_enfield_shot_s_mid_tail"}
					{play_sound "ls_enfield_shot_s_far_tail"}
				}
			else tagged "ls_g43_shot_s"
				{play_sound "ls_g43_shot_s_mid"}
				{play_sound "ls_g43_shot_s_far"}
				{kill_delay "layered_tail"}
				{delay 0.12 "layered_tail"
					{play_sound "ls_g43_shot_s_tail"}
					{play_sound "ls_g43_shot_s_mid_tail"}
					{play_sound "ls_g43_shot_s_far_tail"}
				}
			else tagged "ls_johnson_shot_s"
				{play_sound "ls_johnson_shot_s_mid"}
				{play_sound "ls_johnson_shot_s_far"}
			else tagged "ls_m1903a4_s_s"
				{play_sound "ls_m1903a4_s_s_mid"}
				{play_sound "ls_m1903a4_s_s_far"}
			else tagged "ls_m1903a4_shot_s"
				{play_sound "ls_m1903a4_shot_s_mid"}
				{play_sound "ls_m1903a4_shot_s_far"}
			else tagged "ls_m1_shot_s"
				{play_sound "ls_m1_shot_s_mid"}
				{play_sound "ls_m1_shot_s_far"}
				{kill_delay "layered_tail"}
				{delay 0.12 "layered_tail"
					{play_sound "ls_m1_shot_s_tail"}
					{play_sound "ls_m1_shot_s_mid_tail"}
					{play_sound "ls_m1_shot_s_far_tail"}
				}
			else tagged "ls_m1carbine_shot_b"
				{play_sound "ls_m1carbine_shot_b_mid"}
				{play_sound "ls_m1carbine_shot_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.154 "layered_tail"
					{play_sound "ls_m1carbine_shot_b_tail"}
					{play_sound "ls_m1carbine_shot_b_mid_tail"}
					{play_sound "ls_m1carbine_shot_b_far_tail"}
				}
			else tagged "ls_m1carbine_shot_c"
				{play_sound "ls_m1carbine_shot_c_mid"}
				{play_sound "ls_m1carbine_shot_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.222 "layered_tail"
					{play_sound "ls_m1carbine_shot_c_tail"}
					{play_sound "ls_m1carbine_shot_c_mid_tail"}
					{play_sound "ls_m1carbine_shot_c_far_tail"}
				}
			else tagged "ls_mauzer_s_s"
				{play_sound "ls_mauzer_s_s_mid"}
				{play_sound "ls_mauzer_s_s_far"}
			else tagged "ls_mauzer_shot_s"
				{play_sound "ls_mauzer_shot_s_mid"}
				{play_sound "ls_mauzer_shot_s_far"}
			else tagged "ls_mosin_s_s"
				{play_sound "ls_mosin_s_s_mid"}
				{play_sound "ls_mosin_s_s_far"}
				{kill_delay "layered_tail"}
				{delay 0.12 "layered_tail"
					{play_sound "ls_mosin_s_s_tail"}
					{play_sound "ls_mosin_s_s_mid_tail"}
					{play_sound "ls_mosin_s_s_far_tail"}
				}
			else tagged "ls_mosin_shot_s"
				{play_sound "ls_mosin_shot_s_mid"}
				{play_sound "ls_mosin_shot_s_far"}
			else tagged "ls_ptr_ptrs_s"
				{play_sound "ls_ptr_ptrs_s_mid"}
				{play_sound "ls_ptr_ptrs_s_far"}
			else tagged "ls_ptr_type97at_s"
				{play_sound "ls_ptr_type97at_s_mid"}
				{play_sound "ls_ptr_type97at_s_far"}
			else tagged "ls_shotgun_s"
				{play_sound "ls_shotgun_s_mid"}
				{play_sound "ls_shotgun_s_far"}
			else tagged "ls_svt40_shot_s"
				{play_sound "ls_svt40_shot_s_mid"}
				{play_sound "ls_svt40_shot_s_far"}
				{kill_delay "layered_tail"}
				{delay 0.12 "layered_tail"
					{play_sound "ls_svt40_shot_s_tail"}
					{play_sound "ls_svt40_shot_s_mid_tail"}
					{play_sound "ls_svt40_shot_s_far_tail"}
				}
			else tagged "ls_type38_shot_s"
				{play_sound "ls_type38_shot_s_mid"}
				{play_sound "ls_type38_shot_s_far"}
			else tagged "ls_type44_shot_s"
				{play_sound "ls_type44_shot_s_mid"}
				{play_sound "ls_type44_shot_s_far"}
			else tagged "ls_type97sniper_shot_s"
				{play_sound "ls_type97sniper_shot_s_mid"}
				{play_sound "ls_type97sniper_shot_s_far"}
			else tagged "ls_type99_shot_s"
				{play_sound "ls_type99_shot_s_mid"}
				{play_sound "ls_type99_shot_s_far"}
			else tagged "ls_type99sniper_shot_s"
				{play_sound "ls_type99sniper_shot_s_mid"}
				{play_sound "ls_type99sniper_shot_s_far"}
			else tagged "ls_danuvia_39m_burst_b"
				{play_sound "ls_danuvia_39m_burst_b_mid"}
				{play_sound "ls_danuvia_39m_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.158 "layered_tail"
					{play_sound "ls_danuvia_39m_burst_b_tail"}
					{play_sound "ls_danuvia_39m_burst_b_mid_tail"}
					{play_sound "ls_danuvia_39m_burst_b_far_tail"}
				}
			else tagged "ls_danuvia_43m_burst_b"
				{play_sound "ls_danuvia_43m_burst_b_mid"}
				{play_sound "ls_danuvia_43m_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.158 "layered_tail"
					{play_sound "ls_danuvia_43m_burst_b_tail"}
					{play_sound "ls_danuvia_43m_burst_b_mid_tail"}
					{play_sound "ls_danuvia_43m_burst_b_far_tail"}
				}
			else tagged "ls_m3a_burst_c"
				{play_sound "ls_m3a_burst_c_mid"}
				{play_sound "ls_m3a_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.243 "layered_tail"
					{play_sound "ls_m3a_burst_c_tail"}
					{play_sound "ls_m3a_burst_c_mid_tail"}
					{play_sound "ls_m3a_burst_c_far_tail"}
				}
			else tagged "ls_mkb42_burst_c"
				{play_sound "ls_mkb42_burst_c_mid"}
				{play_sound "ls_mkb42_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.222 "layered_tail"
					{play_sound "ls_mkb42_burst_c_tail"}
					{play_sound "ls_mkb42_burst_c_mid_tail"}
					{play_sound "ls_mkb42_burst_c_far_tail"}
				}
			else tagged "ls_mp28_burst_c"
				{play_sound "ls_mp28_burst_c_mid"}
				{play_sound "ls_mp28_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.222 "layered_tail"
					{play_sound "ls_mp28_burst_c_tail"}
					{play_sound "ls_mp28_burst_c_mid_tail"}
					{play_sound "ls_mp28_burst_c_far_tail"}
				}
			else tagged "ls_mp38_burst_c"
				{play_sound "ls_mp38_burst_c_mid"}
				{play_sound "ls_mp38_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.222 "layered_tail"
					{play_sound "ls_mp38_burst_c_tail"}
					{play_sound "ls_mp38_burst_c_mid_tail"}
					{play_sound "ls_mp38_burst_c_far_tail"}
				}
			else tagged "ls_mp40_burst_b"
				{play_sound "ls_mp40_burst_b_mid"}
				{play_sound "ls_mp40_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.19 "layered_tail"
					{play_sound "ls_mp40_burst_b_tail"}
					{play_sound "ls_mp40_burst_b_mid_tail"}
					{play_sound "ls_mp40_burst_b_far_tail"}
				}
			else tagged "ls_mp40_burst_c"
				{play_sound "ls_mp40_burst_c_mid"}
				{play_sound "ls_mp40_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.222 "layered_tail"
					{play_sound "ls_mp40_burst_c_tail"}
					{play_sound "ls_mp40_burst_c_mid_tail"}
					{play_sound "ls_mp40_burst_c_far_tail"}
				}
			else tagged "ls_mp44_burst_c"
				{play_sound "ls_mp44_burst_c_mid"}
				{play_sound "ls_mp44_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.222 "layered_tail"
					{play_sound "ls_mp44_burst_c_tail"}
					{play_sound "ls_mp44_burst_c_mid_tail"}
					{play_sound "ls_mp44_burst_c_far_tail"}
				}
			else tagged "ls_mp44_burst_s"
				{play_sound "ls_mp44_burst_s_mid"}
				{play_sound "ls_mp44_burst_s_far"}
				{kill_delay "layered_tail"}
				{delay 0.12 "layered_tail"
					{play_sound "ls_mp44_burst_s_tail"}
					{play_sound "ls_mp44_burst_s_mid_tail"}
					{play_sound "ls_mp44_burst_s_far_tail"}
				}
			else tagged "ls_orita_burst_c"
				{play_sound "ls_orita_burst_c_mid"}
				{play_sound "ls_orita_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.222 "layered_tail"
					{play_sound "ls_orita_burst_c_tail"}
					{play_sound "ls_orita_burst_c_mid_tail"}
					{play_sound "ls_orita_burst_c_far_tail"}
				}
			else tagged "ls_ppd40_burst_b"
				{play_sound "ls_ppd40_burst_b_mid"}
				{play_sound "ls_ppd40_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.131 "layered_tail"
					{play_sound "ls_ppd40_burst_b_tail"}
					{play_sound "ls_ppd40_burst_b_mid_tail"}
					{play_sound "ls_ppd40_burst_b_far_tail"}
				}
			else tagged "ls_pps43_burst_b"
				{play_sound "ls_pps43_burst_b_mid"}
				{play_sound "ls_pps43_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.167 "layered_tail"
					{play_sound "ls_pps43_burst_b_tail"}
					{play_sound "ls_pps43_burst_b_mid_tail"}
					{play_sound "ls_pps43_burst_b_far_tail"}
				}
			else tagged "ls_ppsh_burst_b"
				{play_sound "ls_ppsh_burst_b_mid"}
				{play_sound "ls_ppsh_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.167 "layered_tail"
					{play_sound "ls_ppsh_burst_b_tail"}
					{play_sound "ls_ppsh_burst_b_mid_tail"}
					{play_sound "ls_ppsh_burst_b_far_tail"}
				}
			else tagged "ls_sten_burst_b"
				{play_sound "ls_sten_burst_b_mid"}
				{play_sound "ls_sten_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.19 "layered_tail"
					{play_sound "ls_sten_burst_b_tail"}
					{play_sound "ls_sten_burst_b_mid_tail"}
					{play_sound "ls_sten_burst_b_far_tail"}
				}
			else tagged "ls_sten_burst_c"
				{play_sound "ls_sten_burst_c_mid"}
				{play_sound "ls_sten_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.205 "layered_tail"
					{play_sound "ls_sten_burst_c_tail"}
					{play_sound "ls_sten_burst_c_mid_tail"}
					{play_sound "ls_sten_burst_c_far_tail"}
				}
			else tagged "ls_tacsmg_burst_b"
				{play_sound "ls_tacsmg_burst_b_mid"}
				{play_sound "ls_tacsmg_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.137 "layered_tail"
					{play_sound "ls_tacsmg_burst_b_tail"}
					{play_sound "ls_tacsmg_burst_b_mid_tail"}
					{play_sound "ls_tacsmg_burst_b_far_tail"}
				}
			else tagged "ls_thompson_burst_b"
				{play_sound "ls_thompson_burst_b_mid"}
				{play_sound "ls_thompson_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.167 "layered_tail"
					{play_sound "ls_thompson_burst_b_tail"}
					{play_sound "ls_thompson_burst_b_mid_tail"}
					{play_sound "ls_thompson_burst_b_far_tail"}
				}
			else tagged "ls_type100smgearly_burst_b"
				{play_sound "ls_type100smgearly_burst_b_mid"}
				{play_sound "ls_type100smgearly_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.15 "layered_tail"
					{play_sound "ls_type100smgearly_burst_b_tail"}
					{play_sound "ls_type100smgearly_burst_b_mid_tail"}
					{play_sound "ls_type100smgearly_burst_b_far_tail"}
				}
			else tagged "ls_type100smglate_burst_c"
				{play_sound "ls_type100smglate_burst_c_mid"}
				{play_sound "ls_type100smglate_burst_c_far"}
				{kill_delay "layered_tail"}
				{delay 0.243 "layered_tail"
					{play_sound "ls_type100smglate_burst_c_tail"}
					{play_sound "ls_type100smglate_burst_c_mid_tail"}
					{play_sound "ls_type100smglate_burst_c_far_tail"}
				}
			else tagged "ls_type2smg_burst_b"
				{play_sound "ls_type2smg_burst_b_mid"}
				{play_sound "ls_type2smg_burst_b_far"}
				{kill_delay "layered_tail"}
				{delay 0.15 "layered_tail"
					{play_sound "ls_type2smg_burst_b_tail"}
					{play_sound "ls_type2smg_burst_b_mid_tail"}
					{play_sound "ls_type2smg_burst_b_far_tail"}
				}
			}
		}
	}
}

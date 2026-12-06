	; =============================================================================
	; human_jam_models.inc - jamweapon-20261128: GENERATED, do not edit by hand
	; =============================================================================
	; Made by:   E:\RobZ Realism\notes\tools\jam-models-gen.js
	;            from resource\set\stuff (1363 files read)
	; Run again: when a hand weapon (pistol, smg, rifle, sniper, shotgun, mgun)
	;            is added, renamed or removed, or its from / tag lines change.
	; Included:  from human.inc, inside the human entity block, next to the jam handlers.
	; Models:    232 bound (mgun 91, pistol 23, rifle 80, smg 38), plus "other" for any
	;            jammable gun not in this list (vanilla-only or another mod).
	; Tags:      cur_<model> = this model is in hand now; jam_<model> = it is jammed.
	; Order:     most specific test first, so a gun never takes another model's key.
	; =============================================================================

	; jam_cur: which model is in hand (called from link_weapon; call keeps the event stuff)
	{on "jam_cur"
		{tags remove "cur_kampfpistole_weapon cur_12_7mm_dshk cur_1xsmokegun cur_2xsmokegun cur_3xsmokegun cur_airstrike_rp3_flaregun cur_artillery_105_flaregun cur_artillery_155_flaregun cur_artillery_240_flaregun cur_bar"}
		{tags remove "cur_bar_rifle cur_beam_rifle cur_beretta_m1934 cur_besa cur_besa_mount cur_besa_optic cur_bodeo_m1889 cur_boyes cur_breda cur_breda_30"}
		{tags remove "cur_breda_37 cur_breda_37_x2 cur_breda_38 cur_breda_38_optic cur_breda_38_x2 cur_breda_safat88 cur_bren cur_bren_mount cur_brixia45_m35 cur_browning"}
		{tags remove "cur_browning_an_m2 cur_browning_m19 cur_browning_m1919a4 cur_browning_m19_hull cur_browning_m19_mount cur_browning_m19_optic cur_browning_m19a6 cur_browning_m2hb cur_carcano_m91 cur_carcano_m91_scoped"}
		{tags remove "cur_colt cur_danuvia_39m cur_danuvia_43m cur_de_lisle cur_dp cur_ds cur_ds_mount cur_dshk cur_dt cur_dt_mount"}
		{tags remove "cur_dt_optic cur_em2 cur_em2_vet cur_em3 cur_em3_mark1 cur_em3_vet cur_feg_35m cur_feg_43m cur_fg42 cur_fg42_rifle"}
		{tags remove "cur_fg42_sc cur_fiat_14 cur_fiat_65 cur_fnab_m1943 cur_frommer_37m cur_g41 cur_g41b cur_g43 cur_g43_scope cur_garand"}
		{tags remove "cur_garand_grenade cur_gebauer cur_gebauer_optic cur_glisenti cur_hdm cur_hotchkiss1914 cur_hotchkiss1914t cur_hotchkiss1914t_pol cur_hotchkiss_132 cur_johnson"}
		{tags remove "cur_johnson_m1941 cur_johnson_m1941_rifle cur_k98_gewehrgranat cur_kampfpistole_z cur_lewis_gun cur_lsm26 cur_luger cur_m12_shotgun cur_m1903 cur_m1903_vet"}
		{tags remove "cur_m1903a4 cur_m1903a4_vet cur_m1_carbine cur_m1a1_carbine cur_m2_carbine cur_m38_carcano cur_m3_carbine cur_m3a cur_m50reising cur_m9138_carcano"}
		{tags remove "cur_m91_carcano cur_mab_38a cur_mannlicher_m1895 cur_mauzer cur_mauzer_s cur_mauzer_s_vet cur_mauzer_vet cur_maxim cur_maxim_inv cur_maxim_mount"}
		{tags remove "cur_maxim_quad cur_mg13 cur_mg13_x2 cur_mg34 cur_mg34_mount_optic cur_mg34_optic cur_mg34_stan cur_mg34_x2 cur_mg37 cur_mg42"}
		{tags remove "cur_mg42_120 cur_mg42_inf cur_mg42_inf_250 cur_mg42_mount_optic cur_mg42_mount_optic_vet cur_mg42_optic cur_mkb42 cur_mortar_60_flaregun cur_mortar_flaergun cur_mortar_flaergun_tank"}
		{tags remove "cur_mortar_legrw_36 cur_mortar_mkvii cur_mosin cur_mosin_fin cur_mosin_fin_vet cur_mosin_s cur_mosin_s_elite cur_mosin_s_fin cur_mosin_s_vet cur_mosin_vet"}
		{tags remove "cur_mp28 cur_mp28_50 cur_mp3008 cur_mp38 cur_mp40 cur_mp41 cur_mp43 cur_nagan cur_nagan_pb cur_nambu"}
		{tags remove "cur_orita cur_owen_gun cur_ppd40 cur_pps43 cur_ppsh cur_ppsh41 cur_ptrd cur_ptrs cur_pzb39 cur_reibel"}
		{tags remove "cur_reibel_optic cur_rus_maxim_1910_30 cur_scottix cur_sg44 cur_sg44_scope cur_sg44b cur_sg_43 cur_sg_43_mount cur_sks cur_smokecaller"}
		{tags remove "cur_solothurn_31m cur_sten cur_sten_mk2 cur_sten_v cur_sten_v_silencer cur_steyer_pistol_1912 cur_suomi_m31 cur_suomi_m31r cur_svt40 cur_svt40_s"}
		{tags remove "cur_svt40_s_vet cur_thompson cur_thompson_30 cur_thompson_50 cur_throwable_gun cur_tt cur_type100_44 cur_type100_44_bayonet cur_type100smg cur_type100smg_bayonet"}
		{tags remove "cur_type11_mg cur_type1hmg cur_type2rifle cur_type2rifle_vet cur_type2smg cur_type38rifle cur_type38rifle_bayonet cur_type38rifle_bayonet_vet cur_type38rifle_vet cur_type44_carbine"}
		{tags remove "cur_type89_grenadelauncher cur_type92_hmg cur_type96_mg cur_type96_mg_bayonet cur_type97_mg cur_type97_mg_optic cur_type97sniper cur_type99_mg cur_type99_mg_scoped cur_type99lmg"}
		{tags remove "cur_type99rifle cur_type99rifle_at cur_type99rifle_bayonet cur_type99rifle_bayonet_vet cur_type99rifle_vet cur_type99sniper cur_type_4_rifle cur_type_97_antitank cur_valter cur_vickers_k"}
		{tags remove "cur_vickers_mgun cur_vickers_mki cur_vickers_mkiv cur_vsg cur_webley cur_welrod cur_zb24_s cur_zb30 cur_zb53 cur_zb_24rifle"}
		{tags remove "cur_zb_30lmg cur_zb_vz26 cur_other"}
		{tags remove "cur_zb53_mount"}	; 2026-12-06 owner (on "DS, M1919 and ZB 53 stands onto their own mount versions (mount accuracy, 9 s reload)? and fix the second PG-1 boat in the same batch"): "Yes, mount versions" job standmount R1: zb53_mount added by hand in the place jam-models-gen.js gives it (after zb53); the generator output was already out of date before this job (type99rifle_he, uber_browning), so no full rerun here
		{if tagged "jammable"
			{if stuff "kampfpistole weapon"
			{tags add "cur_kampfpistole_weapon"}
			else stuff "12,7mm_dshk"
			{tags add "cur_12_7mm_dshk"}
			else stuff "1xsmokegun"
			{tags add "cur_1xsmokegun"}
			else stuff "2xsmokegun"
			{tags add "cur_2xsmokegun"}
			else stuff "3xsmokegun"
			{tags add "cur_3xsmokegun"}
			else stuff "airstrike_rp3_flaregun"
			{tags add "cur_airstrike_rp3_flaregun"}
			else stuff "artillery_105_flaregun"
			{tags add "cur_artillery_105_flaregun"}
			else stuff "artillery_155_flaregun"
			{tags add "cur_artillery_155_flaregun"}
			else stuff "artillery_240_flaregun"
			{tags add "cur_artillery_240_flaregun"}
			else stuff "bar"
			{tags add "cur_bar"}
			else stuff "bar_rifle"
			{tags add "cur_bar_rifle"}
			else stuff "beam_rifle"
			{tags add "cur_beam_rifle"}
			else stuff "beretta_m1934"
			{tags add "cur_beretta_m1934"}
			else stuff "besa"
			{tags add "cur_besa"}
			else stuff "besa_mount"
			{tags add "cur_besa_mount"}
			else stuff "besa_optic"
			{tags add "cur_besa_optic"}
			else stuff "Bodeo_m1889"
			{tags add "cur_bodeo_m1889"}
			else stuff "boyes"
			{tags add "cur_boyes"}
			else stuff "breda"
			{tags add "cur_breda"}
			else stuff "breda_30"
			{tags add "cur_breda_30"}
			else stuff "breda_37"
			{tags add "cur_breda_37"}
			else stuff "breda_37_x2"
			{tags add "cur_breda_37_x2"}
			else stuff "breda_38"
			{tags add "cur_breda_38"}
			else stuff "breda_38_optic"
			{tags add "cur_breda_38_optic"}
			else stuff "breda_38_x2"
			{tags add "cur_breda_38_x2"}
			else stuff "breda_safat88"
			{tags add "cur_breda_safat88"}
			else stuff "bren"
			{tags add "cur_bren"}
			else stuff "bren_mount"
			{tags add "cur_bren_mount"}
			else stuff "brixia45_m35"
			{tags add "cur_brixia45_m35"}
			else stuff "browning"
			{tags add "cur_browning"}
			else stuff "browning_an_m2"
			{tags add "cur_browning_an_m2"}
			else stuff "browning_m19"
			{tags add "cur_browning_m19"}
			else stuff "browning_m1919a4"
			{tags add "cur_browning_m1919a4"}
			else stuff "browning_m19_hull"
			{tags add "cur_browning_m19_hull"}
			else stuff "browning_m19_mount"
			{tags add "cur_browning_m19_mount"}
			else stuff "browning_m19_optic"
			{tags add "cur_browning_m19_optic"}
			else stuff "browning_m19a6"
			{tags add "cur_browning_m19a6"}
			else stuff "browning_m2hb"
			{tags add "cur_browning_m2hb"}
			else stuff "carcano_m91"
			{tags add "cur_carcano_m91"}
			else stuff "carcano_m91_scoped"
			{tags add "cur_carcano_m91_scoped"}
			else stuff "colt"
			{tags add "cur_colt"}
			else stuff "danuvia_39m"
			{tags add "cur_danuvia_39m"}
			else stuff "danuvia_43m"
			{tags add "cur_danuvia_43m"}
			else stuff "de_lisle"
			{tags add "cur_de_lisle"}
			else stuff "dp"
			{tags add "cur_dp"}
			else stuff "ds"
			{tags add "cur_ds"}
			else stuff "ds_mount"
			{tags add "cur_ds_mount"}
			else stuff "dshk"
			{tags add "cur_dshk"}
			else stuff "dt"
			{tags add "cur_dt"}
			else stuff "dt_mount"
			{tags add "cur_dt_mount"}
			else stuff "dt_optic"
			{tags add "cur_dt_optic"}
			else stuff "em2"
			{tags add "cur_em2"}
			else stuff "em2_vet"
			{tags add "cur_em2_vet"}
			else stuff "em3"
			{tags add "cur_em3"}
			else stuff "em3_mark1"
			{tags add "cur_em3_mark1"}
			else stuff "em3_vet"
			{tags add "cur_em3_vet"}
			else stuff "feg_35m"
			{tags add "cur_feg_35m"}
			else stuff "feg_43m"
			{tags add "cur_feg_43m"}
			else stuff "fg42"
			{tags add "cur_fg42"}
			else stuff "fg42_rifle"
			{tags add "cur_fg42_rifle"}
			else stuff "fg42_sc"
			{tags add "cur_fg42_sc"}
			else stuff "fiat_14"
			{tags add "cur_fiat_14"}
			else stuff "fiat_65"
			{tags add "cur_fiat_65"}
			else stuff "Fnab_m1943"
			{tags add "cur_fnab_m1943"}
			else stuff "frommer_37m"
			{tags add "cur_frommer_37m"}
			else stuff "g41"
			{tags add "cur_g41"}
			else stuff "g41b"
			{tags add "cur_g41b"}
			else stuff "g43"
			{tags add "cur_g43"}
			else stuff "g43_scope"
			{tags add "cur_g43_scope"}
			else stuff "garand"
			{tags add "cur_garand"}
			else stuff "garand_grenade"
			{tags add "cur_garand_grenade"}
			else stuff "gebauer"
			{tags add "cur_gebauer"}
			else stuff "gebauer_optic"
			{tags add "cur_gebauer_optic"}
			else stuff "glisenti"
			{tags add "cur_glisenti"}
			else stuff "hdm"
			{tags add "cur_hdm"}
			else stuff "hotchkiss1914"
			{tags add "cur_hotchkiss1914"}
			else stuff "hotchkiss1914t"
			{tags add "cur_hotchkiss1914t"}
			else stuff "hotchkiss1914t_pol"
			{tags add "cur_hotchkiss1914t_pol"}
			else stuff "hotchkiss_132"
			{tags add "cur_hotchkiss_132"}
			else stuff "johnson"
			{tags add "cur_johnson"}
			else stuff "johnson_m1941"
			{tags add "cur_johnson_m1941"}
			else stuff "johnson_m1941_rifle"
			{tags add "cur_johnson_m1941_rifle"}
			else stuff "k98_gewehrgranat"
			{tags add "cur_k98_gewehrgranat"}
			else stuff "kampfpistole_z"
			{tags add "cur_kampfpistole_z"}
			else stuff "lewis_gun"
			{tags add "cur_lewis_gun"}
			else stuff "lsm26"
			{tags add "cur_lsm26"}
			else stuff "luger"
			{tags add "cur_luger"}
			else stuff "m12_shotgun"
			{tags add "cur_m12_shotgun"}
			else stuff "m1903"
			{tags add "cur_m1903"}
			else stuff "m1903_vet"
			{tags add "cur_m1903_vet"}
			else stuff "m1903a4"
			{tags add "cur_m1903a4"}
			else stuff "m1903a4_vet"
			{tags add "cur_m1903a4_vet"}
			else stuff "m1_carbine"
			{tags add "cur_m1_carbine"}
			else stuff "m1a1_carbine"
			{tags add "cur_m1a1_carbine"}
			else stuff "m2_carbine"
			{tags add "cur_m2_carbine"}
			else stuff "m38_carcano"
			{tags add "cur_m38_carcano"}
			else stuff "m3_carbine"
			{tags add "cur_m3_carbine"}
			else stuff "m3a"
			{tags add "cur_m3a"}
			else stuff "m50reising"
			{tags add "cur_m50reising"}
			else stuff "m9138_carcano"
			{tags add "cur_m9138_carcano"}
			else stuff "m91_carcano"
			{tags add "cur_m91_carcano"}
			else stuff "mab_38a"
			{tags add "cur_mab_38a"}
			else stuff "mannlicher_m1895"
			{tags add "cur_mannlicher_m1895"}
			else stuff "mauzer"
			{tags add "cur_mauzer"}
			else stuff "mauzer_s"
			{tags add "cur_mauzer_s"}
			else stuff "mauzer_s_vet"
			{tags add "cur_mauzer_s_vet"}
			else stuff "mauzer_vet"
			{tags add "cur_mauzer_vet"}
			else stuff "maxim"
			{tags add "cur_maxim"}
			else stuff "maxim_inv"
			{tags add "cur_maxim_inv"}
			else stuff "maxim_mount"
			{tags add "cur_maxim_mount"}
			else stuff "maxim_quad"
			{tags add "cur_maxim_quad"}
			else stuff "mg13"
			{tags add "cur_mg13"}
			else stuff "mg13_x2"
			{tags add "cur_mg13_x2"}
			else stuff "mg34"
			{tags add "cur_mg34"}
			else stuff "mg34_mount_optic"
			{tags add "cur_mg34_mount_optic"}
			else stuff "mg34_optic"
			{tags add "cur_mg34_optic"}
			else stuff "mg34_stan"
			{tags add "cur_mg34_stan"}
			else stuff "mg34_x2"
			{tags add "cur_mg34_x2"}
			else stuff "mg37"
			{tags add "cur_mg37"}
			else stuff "mg42"
			{tags add "cur_mg42"}
			else stuff "mg42_120"
			{tags add "cur_mg42_120"}
			else stuff "mg42_inf"
			{tags add "cur_mg42_inf"}
			else stuff "mg42_inf_250"
			{tags add "cur_mg42_inf_250"}
			else stuff "mg42_mount_optic"
			{tags add "cur_mg42_mount_optic"}
			else stuff "mg42_mount_optic_vet"
			{tags add "cur_mg42_mount_optic_vet"}
			else stuff "mg42_optic"
			{tags add "cur_mg42_optic"}
			else stuff "mkb42"
			{tags add "cur_mkb42"}
			else stuff "mortar_60_flaregun"
			{tags add "cur_mortar_60_flaregun"}
			else stuff "mortar_flaergun"
			{tags add "cur_mortar_flaergun"}
			else stuff "mortar_flaergun_tank"
			{tags add "cur_mortar_flaergun_tank"}
			else stuff "mortar_legrw_36"
			{tags add "cur_mortar_legrw_36"}
			else stuff "mortar_mkvii"
			{tags add "cur_mortar_mkvii"}
			else stuff "mosin"
			{tags add "cur_mosin"}
			else stuff "mosin_fin"
			{tags add "cur_mosin_fin"}
			else stuff "mosin_fin_vet"
			{tags add "cur_mosin_fin_vet"}
			else stuff "mosin_s"
			{tags add "cur_mosin_s"}
			else stuff "mosin_s_elite"
			{tags add "cur_mosin_s_elite"}
			else stuff "mosin_s_fin"
			{tags add "cur_mosin_s_fin"}
			else stuff "mosin_s_vet"
			{tags add "cur_mosin_s_vet"}
			else stuff "mosin_vet"
			{tags add "cur_mosin_vet"}
			else stuff "mp28"
			{tags add "cur_mp28"}
			else stuff "mp28_50"
			{tags add "cur_mp28_50"}
			else stuff "mp3008"
			{tags add "cur_mp3008"}
			else stuff "mp38"
			{tags add "cur_mp38"}
			else stuff "mp40"
			{tags add "cur_mp40"}
			else stuff "mp41"
			{tags add "cur_mp41"}
			else stuff "mp43"
			{tags add "cur_mp43"}
			else stuff "nagan"
			{tags add "cur_nagan"}
			else stuff "nagan_pb"
			{tags add "cur_nagan_pb"}
			else stuff "nambu"
			{tags add "cur_nambu"}
			else stuff "orita"
			{tags add "cur_orita"}
			else stuff "owen_gun"
			{tags add "cur_owen_gun"}
			else stuff "ppd40"
			{tags add "cur_ppd40"}
			else stuff "pps43"
			{tags add "cur_pps43"}
			else stuff "ppsh"
			{tags add "cur_ppsh"}
			else stuff "ppsh41"
			{tags add "cur_ppsh41"}
			else stuff "ptrd"
			{tags add "cur_ptrd"}
			else stuff "ptrs"
			{tags add "cur_ptrs"}
			else stuff "pzb39"
			{tags add "cur_pzb39"}
			else stuff "Reibel"
			{tags add "cur_reibel"}
			else stuff "reibel_optic"
			{tags add "cur_reibel_optic"}
			else stuff "rus_maxim_1910_30"
			{tags add "cur_rus_maxim_1910_30"}
			else stuff "scottix"
			{tags add "cur_scottix"}
			else stuff "sg44"
			{tags add "cur_sg44"}
			else stuff "sg44_scope"
			{tags add "cur_sg44_scope"}
			else stuff "sg44b"
			{tags add "cur_sg44b"}
			else stuff "sg_43"
			{tags add "cur_sg_43"}
			else stuff "sg_43_mount"
			{tags add "cur_sg_43_mount"}
			else stuff "sks"
			{tags add "cur_sks"}
			else stuff "smokecaller"
			{tags add "cur_smokecaller"}
			else stuff "solothurn_31m"
			{tags add "cur_solothurn_31m"}
			else stuff "sten"
			{tags add "cur_sten"}
			else stuff "sten_mk2"
			{tags add "cur_sten_mk2"}
			else stuff "sten_v"
			{tags add "cur_sten_v"}
			else stuff "sten_v_silencer"
			{tags add "cur_sten_v_silencer"}
			else stuff "steyer_pistol_1912"
			{tags add "cur_steyer_pistol_1912"}
			else stuff "suomi_m31"
			{tags add "cur_suomi_m31"}
			else stuff "suomi_m31r"
			{tags add "cur_suomi_m31r"}
			else stuff "svt40"
			{tags add "cur_svt40"}
			else stuff "svt40_s"
			{tags add "cur_svt40_s"}
			else stuff "svt40_s_vet"
			{tags add "cur_svt40_s_vet"}
			else stuff "thompson"
			{tags add "cur_thompson"}
			else stuff "thompson_30"
			{tags add "cur_thompson_30"}
			else stuff "thompson_50"
			{tags add "cur_thompson_50"}
			else stuff "throwable_gun"
			{tags add "cur_throwable_gun"}
			else stuff "tt"
			{tags add "cur_tt"}
			else stuff "type100_44"
			{tags add "cur_type100_44"}
			else stuff "type100_44_bayonet"
			{tags add "cur_type100_44_bayonet"}
			else stuff "type100smg"
			{tags add "cur_type100smg"}
			else stuff "type100smg_bayonet"
			{tags add "cur_type100smg_bayonet"}
			else stuff "type11_mg"
			{tags add "cur_type11_mg"}
			else stuff "type1hmg"
			{tags add "cur_type1hmg"}
			else stuff "type2rifle"
			{tags add "cur_type2rifle"}
			else stuff "type2rifle_vet"
			{tags add "cur_type2rifle_vet"}
			else stuff "type2smg"
			{tags add "cur_type2smg"}
			else stuff "type38rifle"
			{tags add "cur_type38rifle"}
			else stuff "type38rifle_bayonet"
			{tags add "cur_type38rifle_bayonet"}
			else stuff "type38rifle_bayonet_vet"
			{tags add "cur_type38rifle_bayonet_vet"}
			else stuff "type38rifle_vet"
			{tags add "cur_type38rifle_vet"}
			else stuff "type44_carbine"
			{tags add "cur_type44_carbine"}
			else stuff "type89_grenadelauncher"
			{tags add "cur_type89_grenadelauncher"}
			else stuff "type92_hmg"
			{tags add "cur_type92_hmg"}
			else stuff "type96_mg"
			{tags add "cur_type96_mg"}
			else stuff "type96_mg_bayonet"
			{tags add "cur_type96_mg_bayonet"}
			else stuff "type97_mg"
			{tags add "cur_type97_mg"}
			else stuff "type97_mg_optic"
			{tags add "cur_type97_mg_optic"}
			else stuff "type97sniper"
			{tags add "cur_type97sniper"}
			else stuff "type99_mg"
			{tags add "cur_type99_mg"}
			else stuff "type99_mg_scoped"
			{tags add "cur_type99_mg_scoped"}
			else stuff "type99lmg"
			{tags add "cur_type99lmg"}
			else stuff "type99rifle"
			{tags add "cur_type99rifle"}
			else stuff "type99rifle_at"
			{tags add "cur_type99rifle_at"}
			else stuff "type99rifle_bayonet"
			{tags add "cur_type99rifle_bayonet"}
			else stuff "type99rifle_bayonet_vet"
			{tags add "cur_type99rifle_bayonet_vet"}
			else stuff "type99rifle_vet"
			{tags add "cur_type99rifle_vet"}
			else stuff "type99sniper"
			{tags add "cur_type99sniper"}
			else stuff "type_4_rifle"
			{tags add "cur_type_4_rifle"}
			else stuff "type_97_antitank"
			{tags add "cur_type_97_antitank"}
			else stuff "valter"
			{tags add "cur_valter"}
			else stuff "vickers_k"
			{tags add "cur_vickers_k"}
			else stuff "vickers_mgun"
			{tags add "cur_vickers_mgun"}
			else stuff "vickers_mki"
			{tags add "cur_vickers_mki"}
			else stuff "vickers_mkiv"
			{tags add "cur_vickers_mkiv"}
			else stuff "vsg"
			{tags add "cur_vsg"}
			else stuff "webley"
			{tags add "cur_webley"}
			else stuff "welrod"
			{tags add "cur_welrod"}
			else stuff "zb24_s"
			{tags add "cur_zb24_s"}
			else stuff "zb30"
			{tags add "cur_zb30"}
			else stuff "zb53"
			{tags add "cur_zb53"}
			else stuff "zb53_mount"	; 2026-12-06 owner (on "DS, M1919 and ZB 53 stands onto their own mount versions (mount accuracy, 9 s reload)? and fix the second PG-1 boat in the same batch"): "Yes, mount versions" job standmount R2: zb53_mount added by hand in the place jam-models-gen.js gives it (after zb53); the generator output was already out of date before this job (type99rifle_he, uber_browning), so no full rerun here
			{tags add "cur_zb53_mount"}
			else stuff "zb_24rifle"
			{tags add "cur_zb_24rifle"}
			else stuff "zb_30lmg"
			{tags add "cur_zb_30lmg"}
			else stuff "zb_vz26"
			{tags add "cur_zb_vz26"}
			else
			{tags add "cur_other"}
			}
		}
	}

	; jam_held_find: adds jam_held when the model in hand is jammed
	{on "jam_held_find"
		{if tagged "cur_kampfpistole_weapon" {if tagged "jam_kampfpistole_weapon" {tags add "jam_held"}}
		else tagged "cur_12_7mm_dshk" {if tagged "jam_12_7mm_dshk" {tags add "jam_held"}}
		else tagged "cur_1xsmokegun" {if tagged "jam_1xsmokegun" {tags add "jam_held"}}
		else tagged "cur_2xsmokegun" {if tagged "jam_2xsmokegun" {tags add "jam_held"}}
		else tagged "cur_3xsmokegun" {if tagged "jam_3xsmokegun" {tags add "jam_held"}}
		else tagged "cur_airstrike_rp3_flaregun" {if tagged "jam_airstrike_rp3_flaregun" {tags add "jam_held"}}
		else tagged "cur_artillery_105_flaregun" {if tagged "jam_artillery_105_flaregun" {tags add "jam_held"}}
		else tagged "cur_artillery_155_flaregun" {if tagged "jam_artillery_155_flaregun" {tags add "jam_held"}}
		else tagged "cur_artillery_240_flaregun" {if tagged "jam_artillery_240_flaregun" {tags add "jam_held"}}
		else tagged "cur_bar" {if tagged "jam_bar" {tags add "jam_held"}}
		else tagged "cur_bar_rifle" {if tagged "jam_bar_rifle" {tags add "jam_held"}}
		else tagged "cur_beam_rifle" {if tagged "jam_beam_rifle" {tags add "jam_held"}}
		else tagged "cur_beretta_m1934" {if tagged "jam_beretta_m1934" {tags add "jam_held"}}
		else tagged "cur_besa" {if tagged "jam_besa" {tags add "jam_held"}}
		else tagged "cur_besa_mount" {if tagged "jam_besa_mount" {tags add "jam_held"}}
		else tagged "cur_besa_optic" {if tagged "jam_besa_optic" {tags add "jam_held"}}
		else tagged "cur_bodeo_m1889" {if tagged "jam_bodeo_m1889" {tags add "jam_held"}}
		else tagged "cur_boyes" {if tagged "jam_boyes" {tags add "jam_held"}}
		else tagged "cur_breda" {if tagged "jam_breda" {tags add "jam_held"}}
		else tagged "cur_breda_30" {if tagged "jam_breda_30" {tags add "jam_held"}}
		else tagged "cur_breda_37" {if tagged "jam_breda_37" {tags add "jam_held"}}
		else tagged "cur_breda_37_x2" {if tagged "jam_breda_37_x2" {tags add "jam_held"}}
		else tagged "cur_breda_38" {if tagged "jam_breda_38" {tags add "jam_held"}}
		else tagged "cur_breda_38_optic" {if tagged "jam_breda_38_optic" {tags add "jam_held"}}
		else tagged "cur_breda_38_x2" {if tagged "jam_breda_38_x2" {tags add "jam_held"}}
		else tagged "cur_breda_safat88" {if tagged "jam_breda_safat88" {tags add "jam_held"}}
		else tagged "cur_bren" {if tagged "jam_bren" {tags add "jam_held"}}
		else tagged "cur_bren_mount" {if tagged "jam_bren_mount" {tags add "jam_held"}}
		else tagged "cur_brixia45_m35" {if tagged "jam_brixia45_m35" {tags add "jam_held"}}
		else tagged "cur_browning" {if tagged "jam_browning" {tags add "jam_held"}}
		else tagged "cur_browning_an_m2" {if tagged "jam_browning_an_m2" {tags add "jam_held"}}
		else tagged "cur_browning_m19" {if tagged "jam_browning_m19" {tags add "jam_held"}}
		else tagged "cur_browning_m1919a4" {if tagged "jam_browning_m1919a4" {tags add "jam_held"}}
		else tagged "cur_browning_m19_hull" {if tagged "jam_browning_m19_hull" {tags add "jam_held"}}
		else tagged "cur_browning_m19_mount" {if tagged "jam_browning_m19_mount" {tags add "jam_held"}}
		else tagged "cur_browning_m19_optic" {if tagged "jam_browning_m19_optic" {tags add "jam_held"}}
		else tagged "cur_browning_m19a6" {if tagged "jam_browning_m19a6" {tags add "jam_held"}}
		else tagged "cur_browning_m2hb" {if tagged "jam_browning_m2hb" {tags add "jam_held"}}
		else tagged "cur_carcano_m91" {if tagged "jam_carcano_m91" {tags add "jam_held"}}
		else tagged "cur_carcano_m91_scoped" {if tagged "jam_carcano_m91_scoped" {tags add "jam_held"}}
		else tagged "cur_colt" {if tagged "jam_colt" {tags add "jam_held"}}
		else tagged "cur_danuvia_39m" {if tagged "jam_danuvia_39m" {tags add "jam_held"}}
		else tagged "cur_danuvia_43m" {if tagged "jam_danuvia_43m" {tags add "jam_held"}}
		else tagged "cur_de_lisle" {if tagged "jam_de_lisle" {tags add "jam_held"}}
		else tagged "cur_dp" {if tagged "jam_dp" {tags add "jam_held"}}
		else tagged "cur_ds" {if tagged "jam_ds" {tags add "jam_held"}}
		else tagged "cur_ds_mount" {if tagged "jam_ds_mount" {tags add "jam_held"}}
		else tagged "cur_dshk" {if tagged "jam_dshk" {tags add "jam_held"}}
		else tagged "cur_dt" {if tagged "jam_dt" {tags add "jam_held"}}
		else tagged "cur_dt_mount" {if tagged "jam_dt_mount" {tags add "jam_held"}}
		else tagged "cur_dt_optic" {if tagged "jam_dt_optic" {tags add "jam_held"}}
		else tagged "cur_em2" {if tagged "jam_em2" {tags add "jam_held"}}
		else tagged "cur_em2_vet" {if tagged "jam_em2_vet" {tags add "jam_held"}}
		else tagged "cur_em3" {if tagged "jam_em3" {tags add "jam_held"}}
		else tagged "cur_em3_mark1" {if tagged "jam_em3_mark1" {tags add "jam_held"}}
		else tagged "cur_em3_vet" {if tagged "jam_em3_vet" {tags add "jam_held"}}
		else tagged "cur_feg_35m" {if tagged "jam_feg_35m" {tags add "jam_held"}}
		else tagged "cur_feg_43m" {if tagged "jam_feg_43m" {tags add "jam_held"}}
		else tagged "cur_fg42" {if tagged "jam_fg42" {tags add "jam_held"}}
		else tagged "cur_fg42_rifle" {if tagged "jam_fg42_rifle" {tags add "jam_held"}}
		else tagged "cur_fg42_sc" {if tagged "jam_fg42_sc" {tags add "jam_held"}}
		else tagged "cur_fiat_14" {if tagged "jam_fiat_14" {tags add "jam_held"}}
		else tagged "cur_fiat_65" {if tagged "jam_fiat_65" {tags add "jam_held"}}
		else tagged "cur_fnab_m1943" {if tagged "jam_fnab_m1943" {tags add "jam_held"}}
		else tagged "cur_frommer_37m" {if tagged "jam_frommer_37m" {tags add "jam_held"}}
		else tagged "cur_g41" {if tagged "jam_g41" {tags add "jam_held"}}
		else tagged "cur_g41b" {if tagged "jam_g41b" {tags add "jam_held"}}
		else tagged "cur_g43" {if tagged "jam_g43" {tags add "jam_held"}}
		else tagged "cur_g43_scope" {if tagged "jam_g43_scope" {tags add "jam_held"}}
		else tagged "cur_garand" {if tagged "jam_garand" {tags add "jam_held"}}
		else tagged "cur_garand_grenade" {if tagged "jam_garand_grenade" {tags add "jam_held"}}
		else tagged "cur_gebauer" {if tagged "jam_gebauer" {tags add "jam_held"}}
		else tagged "cur_gebauer_optic" {if tagged "jam_gebauer_optic" {tags add "jam_held"}}
		else tagged "cur_glisenti" {if tagged "jam_glisenti" {tags add "jam_held"}}
		else tagged "cur_hdm" {if tagged "jam_hdm" {tags add "jam_held"}}
		else tagged "cur_hotchkiss1914" {if tagged "jam_hotchkiss1914" {tags add "jam_held"}}
		else tagged "cur_hotchkiss1914t" {if tagged "jam_hotchkiss1914t" {tags add "jam_held"}}
		else tagged "cur_hotchkiss1914t_pol" {if tagged "jam_hotchkiss1914t_pol" {tags add "jam_held"}}
		else tagged "cur_hotchkiss_132" {if tagged "jam_hotchkiss_132" {tags add "jam_held"}}
		else tagged "cur_johnson" {if tagged "jam_johnson" {tags add "jam_held"}}
		else tagged "cur_johnson_m1941" {if tagged "jam_johnson_m1941" {tags add "jam_held"}}
		else tagged "cur_johnson_m1941_rifle" {if tagged "jam_johnson_m1941_rifle" {tags add "jam_held"}}
		else tagged "cur_k98_gewehrgranat" {if tagged "jam_k98_gewehrgranat" {tags add "jam_held"}}
		else tagged "cur_kampfpistole_z" {if tagged "jam_kampfpistole_z" {tags add "jam_held"}}
		else tagged "cur_lewis_gun" {if tagged "jam_lewis_gun" {tags add "jam_held"}}
		else tagged "cur_lsm26" {if tagged "jam_lsm26" {tags add "jam_held"}}
		else tagged "cur_luger" {if tagged "jam_luger" {tags add "jam_held"}}
		else tagged "cur_m12_shotgun" {if tagged "jam_m12_shotgun" {tags add "jam_held"}}
		else tagged "cur_m1903" {if tagged "jam_m1903" {tags add "jam_held"}}
		else tagged "cur_m1903_vet" {if tagged "jam_m1903_vet" {tags add "jam_held"}}
		else tagged "cur_m1903a4" {if tagged "jam_m1903a4" {tags add "jam_held"}}
		else tagged "cur_m1903a4_vet" {if tagged "jam_m1903a4_vet" {tags add "jam_held"}}
		else tagged "cur_m1_carbine" {if tagged "jam_m1_carbine" {tags add "jam_held"}}
		else tagged "cur_m1a1_carbine" {if tagged "jam_m1a1_carbine" {tags add "jam_held"}}
		else tagged "cur_m2_carbine" {if tagged "jam_m2_carbine" {tags add "jam_held"}}
		else tagged "cur_m38_carcano" {if tagged "jam_m38_carcano" {tags add "jam_held"}}
		else tagged "cur_m3_carbine" {if tagged "jam_m3_carbine" {tags add "jam_held"}}
		else tagged "cur_m3a" {if tagged "jam_m3a" {tags add "jam_held"}}
		else tagged "cur_m50reising" {if tagged "jam_m50reising" {tags add "jam_held"}}
		else tagged "cur_m9138_carcano" {if tagged "jam_m9138_carcano" {tags add "jam_held"}}
		else tagged "cur_m91_carcano" {if tagged "jam_m91_carcano" {tags add "jam_held"}}
		else tagged "cur_mab_38a" {if tagged "jam_mab_38a" {tags add "jam_held"}}
		else tagged "cur_mannlicher_m1895" {if tagged "jam_mannlicher_m1895" {tags add "jam_held"}}
		else tagged "cur_mauzer" {if tagged "jam_mauzer" {tags add "jam_held"}}
		else tagged "cur_mauzer_s" {if tagged "jam_mauzer_s" {tags add "jam_held"}}
		else tagged "cur_mauzer_s_vet" {if tagged "jam_mauzer_s_vet" {tags add "jam_held"}}
		else tagged "cur_mauzer_vet" {if tagged "jam_mauzer_vet" {tags add "jam_held"}}
		else tagged "cur_maxim" {if tagged "jam_maxim" {tags add "jam_held"}}
		else tagged "cur_maxim_inv" {if tagged "jam_maxim_inv" {tags add "jam_held"}}
		else tagged "cur_maxim_mount" {if tagged "jam_maxim_mount" {tags add "jam_held"}}
		else tagged "cur_maxim_quad" {if tagged "jam_maxim_quad" {tags add "jam_held"}}
		else tagged "cur_mg13" {if tagged "jam_mg13" {tags add "jam_held"}}
		else tagged "cur_mg13_x2" {if tagged "jam_mg13_x2" {tags add "jam_held"}}
		else tagged "cur_mg34" {if tagged "jam_mg34" {tags add "jam_held"}}
		else tagged "cur_mg34_mount_optic" {if tagged "jam_mg34_mount_optic" {tags add "jam_held"}}
		else tagged "cur_mg34_optic" {if tagged "jam_mg34_optic" {tags add "jam_held"}}
		else tagged "cur_mg34_stan" {if tagged "jam_mg34_stan" {tags add "jam_held"}}
		else tagged "cur_mg34_x2" {if tagged "jam_mg34_x2" {tags add "jam_held"}}
		else tagged "cur_mg37" {if tagged "jam_mg37" {tags add "jam_held"}}
		else tagged "cur_mg42" {if tagged "jam_mg42" {tags add "jam_held"}}
		else tagged "cur_mg42_120" {if tagged "jam_mg42_120" {tags add "jam_held"}}
		else tagged "cur_mg42_inf" {if tagged "jam_mg42_inf" {tags add "jam_held"}}
		else tagged "cur_mg42_inf_250" {if tagged "jam_mg42_inf_250" {tags add "jam_held"}}
		else tagged "cur_mg42_mount_optic" {if tagged "jam_mg42_mount_optic" {tags add "jam_held"}}
		else tagged "cur_mg42_mount_optic_vet" {if tagged "jam_mg42_mount_optic_vet" {tags add "jam_held"}}
		else tagged "cur_mg42_optic" {if tagged "jam_mg42_optic" {tags add "jam_held"}}
		else tagged "cur_mkb42" {if tagged "jam_mkb42" {tags add "jam_held"}}
		else tagged "cur_mortar_60_flaregun" {if tagged "jam_mortar_60_flaregun" {tags add "jam_held"}}
		else tagged "cur_mortar_flaergun" {if tagged "jam_mortar_flaergun" {tags add "jam_held"}}
		else tagged "cur_mortar_flaergun_tank" {if tagged "jam_mortar_flaergun_tank" {tags add "jam_held"}}
		else tagged "cur_mortar_legrw_36" {if tagged "jam_mortar_legrw_36" {tags add "jam_held"}}
		else tagged "cur_mortar_mkvii" {if tagged "jam_mortar_mkvii" {tags add "jam_held"}}
		else tagged "cur_mosin" {if tagged "jam_mosin" {tags add "jam_held"}}
		else tagged "cur_mosin_fin" {if tagged "jam_mosin_fin" {tags add "jam_held"}}
		else tagged "cur_mosin_fin_vet" {if tagged "jam_mosin_fin_vet" {tags add "jam_held"}}
		else tagged "cur_mosin_s" {if tagged "jam_mosin_s" {tags add "jam_held"}}
		else tagged "cur_mosin_s_elite" {if tagged "jam_mosin_s_elite" {tags add "jam_held"}}
		else tagged "cur_mosin_s_fin" {if tagged "jam_mosin_s_fin" {tags add "jam_held"}}
		else tagged "cur_mosin_s_vet" {if tagged "jam_mosin_s_vet" {tags add "jam_held"}}
		else tagged "cur_mosin_vet" {if tagged "jam_mosin_vet" {tags add "jam_held"}}
		else tagged "cur_mp28" {if tagged "jam_mp28" {tags add "jam_held"}}
		else tagged "cur_mp28_50" {if tagged "jam_mp28_50" {tags add "jam_held"}}
		else tagged "cur_mp3008" {if tagged "jam_mp3008" {tags add "jam_held"}}
		else tagged "cur_mp38" {if tagged "jam_mp38" {tags add "jam_held"}}
		else tagged "cur_mp40" {if tagged "jam_mp40" {tags add "jam_held"}}
		else tagged "cur_mp41" {if tagged "jam_mp41" {tags add "jam_held"}}
		else tagged "cur_mp43" {if tagged "jam_mp43" {tags add "jam_held"}}
		else tagged "cur_nagan" {if tagged "jam_nagan" {tags add "jam_held"}}
		else tagged "cur_nagan_pb" {if tagged "jam_nagan_pb" {tags add "jam_held"}}
		else tagged "cur_nambu" {if tagged "jam_nambu" {tags add "jam_held"}}
		else tagged "cur_orita" {if tagged "jam_orita" {tags add "jam_held"}}
		else tagged "cur_owen_gun" {if tagged "jam_owen_gun" {tags add "jam_held"}}
		else tagged "cur_ppd40" {if tagged "jam_ppd40" {tags add "jam_held"}}
		else tagged "cur_pps43" {if tagged "jam_pps43" {tags add "jam_held"}}
		else tagged "cur_ppsh" {if tagged "jam_ppsh" {tags add "jam_held"}}
		else tagged "cur_ppsh41" {if tagged "jam_ppsh41" {tags add "jam_held"}}
		else tagged "cur_ptrd" {if tagged "jam_ptrd" {tags add "jam_held"}}
		else tagged "cur_ptrs" {if tagged "jam_ptrs" {tags add "jam_held"}}
		else tagged "cur_pzb39" {if tagged "jam_pzb39" {tags add "jam_held"}}
		else tagged "cur_reibel" {if tagged "jam_reibel" {tags add "jam_held"}}
		else tagged "cur_reibel_optic" {if tagged "jam_reibel_optic" {tags add "jam_held"}}
		else tagged "cur_rus_maxim_1910_30" {if tagged "jam_rus_maxim_1910_30" {tags add "jam_held"}}
		else tagged "cur_scottix" {if tagged "jam_scottix" {tags add "jam_held"}}
		else tagged "cur_sg44" {if tagged "jam_sg44" {tags add "jam_held"}}
		else tagged "cur_sg44_scope" {if tagged "jam_sg44_scope" {tags add "jam_held"}}
		else tagged "cur_sg44b" {if tagged "jam_sg44b" {tags add "jam_held"}}
		else tagged "cur_sg_43" {if tagged "jam_sg_43" {tags add "jam_held"}}
		else tagged "cur_sg_43_mount" {if tagged "jam_sg_43_mount" {tags add "jam_held"}}
		else tagged "cur_sks" {if tagged "jam_sks" {tags add "jam_held"}}
		else tagged "cur_smokecaller" {if tagged "jam_smokecaller" {tags add "jam_held"}}
		else tagged "cur_solothurn_31m" {if tagged "jam_solothurn_31m" {tags add "jam_held"}}
		else tagged "cur_sten" {if tagged "jam_sten" {tags add "jam_held"}}
		else tagged "cur_sten_mk2" {if tagged "jam_sten_mk2" {tags add "jam_held"}}
		else tagged "cur_sten_v" {if tagged "jam_sten_v" {tags add "jam_held"}}
		else tagged "cur_sten_v_silencer" {if tagged "jam_sten_v_silencer" {tags add "jam_held"}}
		else tagged "cur_steyer_pistol_1912" {if tagged "jam_steyer_pistol_1912" {tags add "jam_held"}}
		else tagged "cur_suomi_m31" {if tagged "jam_suomi_m31" {tags add "jam_held"}}
		else tagged "cur_suomi_m31r" {if tagged "jam_suomi_m31r" {tags add "jam_held"}}
		else tagged "cur_svt40" {if tagged "jam_svt40" {tags add "jam_held"}}
		else tagged "cur_svt40_s" {if tagged "jam_svt40_s" {tags add "jam_held"}}
		else tagged "cur_svt40_s_vet" {if tagged "jam_svt40_s_vet" {tags add "jam_held"}}
		else tagged "cur_thompson" {if tagged "jam_thompson" {tags add "jam_held"}}
		else tagged "cur_thompson_30" {if tagged "jam_thompson_30" {tags add "jam_held"}}
		else tagged "cur_thompson_50" {if tagged "jam_thompson_50" {tags add "jam_held"}}
		else tagged "cur_throwable_gun" {if tagged "jam_throwable_gun" {tags add "jam_held"}}
		else tagged "cur_tt" {if tagged "jam_tt" {tags add "jam_held"}}
		else tagged "cur_type100_44" {if tagged "jam_type100_44" {tags add "jam_held"}}
		else tagged "cur_type100_44_bayonet" {if tagged "jam_type100_44_bayonet" {tags add "jam_held"}}
		else tagged "cur_type100smg" {if tagged "jam_type100smg" {tags add "jam_held"}}
		else tagged "cur_type100smg_bayonet" {if tagged "jam_type100smg_bayonet" {tags add "jam_held"}}
		else tagged "cur_type11_mg" {if tagged "jam_type11_mg" {tags add "jam_held"}}
		else tagged "cur_type1hmg" {if tagged "jam_type1hmg" {tags add "jam_held"}}
		else tagged "cur_type2rifle" {if tagged "jam_type2rifle" {tags add "jam_held"}}
		else tagged "cur_type2rifle_vet" {if tagged "jam_type2rifle_vet" {tags add "jam_held"}}
		else tagged "cur_type2smg" {if tagged "jam_type2smg" {tags add "jam_held"}}
		else tagged "cur_type38rifle" {if tagged "jam_type38rifle" {tags add "jam_held"}}
		else tagged "cur_type38rifle_bayonet" {if tagged "jam_type38rifle_bayonet" {tags add "jam_held"}}
		else tagged "cur_type38rifle_bayonet_vet" {if tagged "jam_type38rifle_bayonet_vet" {tags add "jam_held"}}
		else tagged "cur_type38rifle_vet" {if tagged "jam_type38rifle_vet" {tags add "jam_held"}}
		else tagged "cur_type44_carbine" {if tagged "jam_type44_carbine" {tags add "jam_held"}}
		else tagged "cur_type89_grenadelauncher" {if tagged "jam_type89_grenadelauncher" {tags add "jam_held"}}
		else tagged "cur_type92_hmg" {if tagged "jam_type92_hmg" {tags add "jam_held"}}
		else tagged "cur_type96_mg" {if tagged "jam_type96_mg" {tags add "jam_held"}}
		else tagged "cur_type96_mg_bayonet" {if tagged "jam_type96_mg_bayonet" {tags add "jam_held"}}
		else tagged "cur_type97_mg" {if tagged "jam_type97_mg" {tags add "jam_held"}}
		else tagged "cur_type97_mg_optic" {if tagged "jam_type97_mg_optic" {tags add "jam_held"}}
		else tagged "cur_type97sniper" {if tagged "jam_type97sniper" {tags add "jam_held"}}
		else tagged "cur_type99_mg" {if tagged "jam_type99_mg" {tags add "jam_held"}}
		else tagged "cur_type99_mg_scoped" {if tagged "jam_type99_mg_scoped" {tags add "jam_held"}}
		else tagged "cur_type99lmg" {if tagged "jam_type99lmg" {tags add "jam_held"}}
		else tagged "cur_type99rifle" {if tagged "jam_type99rifle" {tags add "jam_held"}}
		else tagged "cur_type99rifle_at" {if tagged "jam_type99rifle_at" {tags add "jam_held"}}
		else tagged "cur_type99rifle_bayonet" {if tagged "jam_type99rifle_bayonet" {tags add "jam_held"}}
		else tagged "cur_type99rifle_bayonet_vet" {if tagged "jam_type99rifle_bayonet_vet" {tags add "jam_held"}}
		else tagged "cur_type99rifle_vet" {if tagged "jam_type99rifle_vet" {tags add "jam_held"}}
		else tagged "cur_type99sniper" {if tagged "jam_type99sniper" {tags add "jam_held"}}
		else tagged "cur_type_4_rifle" {if tagged "jam_type_4_rifle" {tags add "jam_held"}}
		else tagged "cur_type_97_antitank" {if tagged "jam_type_97_antitank" {tags add "jam_held"}}
		else tagged "cur_valter" {if tagged "jam_valter" {tags add "jam_held"}}
		else tagged "cur_vickers_k" {if tagged "jam_vickers_k" {tags add "jam_held"}}
		else tagged "cur_vickers_mgun" {if tagged "jam_vickers_mgun" {tags add "jam_held"}}
		else tagged "cur_vickers_mki" {if tagged "jam_vickers_mki" {tags add "jam_held"}}
		else tagged "cur_vickers_mkiv" {if tagged "jam_vickers_mkiv" {tags add "jam_held"}}
		else tagged "cur_vsg" {if tagged "jam_vsg" {tags add "jam_held"}}
		else tagged "cur_webley" {if tagged "jam_webley" {tags add "jam_held"}}
		else tagged "cur_welrod" {if tagged "jam_welrod" {tags add "jam_held"}}
		else tagged "cur_zb24_s" {if tagged "jam_zb24_s" {tags add "jam_held"}}
		else tagged "cur_zb30" {if tagged "jam_zb30" {tags add "jam_held"}}
		else tagged "cur_zb53" {if tagged "jam_zb53" {tags add "jam_held"}}
		else tagged "cur_zb53_mount" {if tagged "jam_zb53_mount" {tags add "jam_held"}}	; 2026-12-06 owner (on "DS, M1919 and ZB 53 stands onto their own mount versions (mount accuracy, 9 s reload)? and fix the second PG-1 boat in the same batch"): "Yes, mount versions" job standmount R3: zb53_mount added by hand in the place jam-models-gen.js gives it (after zb53); the generator output was already out of date before this job (type99rifle_he, uber_browning), so no full rerun here
		else tagged "cur_zb_24rifle" {if tagged "jam_zb_24rifle" {tags add "jam_held"}}
		else tagged "cur_zb_30lmg" {if tagged "jam_zb_30lmg" {tags add "jam_held"}}
		else tagged "cur_zb_vz26" {if tagged "jam_zb_vz26" {tags add "jam_held"}}
		else tagged "cur_other" {if tagged "jam_other" {tags add "jam_held"}}
		}
	}

	; jam_mark: the model in hand is now jammed
	{on "jam_mark"
		{if tagged "cur_kampfpistole_weapon" {tags add "jam_kampfpistole_weapon"}
		else tagged "cur_12_7mm_dshk" {tags add "jam_12_7mm_dshk"}
		else tagged "cur_1xsmokegun" {tags add "jam_1xsmokegun"}
		else tagged "cur_2xsmokegun" {tags add "jam_2xsmokegun"}
		else tagged "cur_3xsmokegun" {tags add "jam_3xsmokegun"}
		else tagged "cur_airstrike_rp3_flaregun" {tags add "jam_airstrike_rp3_flaregun"}
		else tagged "cur_artillery_105_flaregun" {tags add "jam_artillery_105_flaregun"}
		else tagged "cur_artillery_155_flaregun" {tags add "jam_artillery_155_flaregun"}
		else tagged "cur_artillery_240_flaregun" {tags add "jam_artillery_240_flaregun"}
		else tagged "cur_bar" {tags add "jam_bar"}
		else tagged "cur_bar_rifle" {tags add "jam_bar_rifle"}
		else tagged "cur_beam_rifle" {tags add "jam_beam_rifle"}
		else tagged "cur_beretta_m1934" {tags add "jam_beretta_m1934"}
		else tagged "cur_besa" {tags add "jam_besa"}
		else tagged "cur_besa_mount" {tags add "jam_besa_mount"}
		else tagged "cur_besa_optic" {tags add "jam_besa_optic"}
		else tagged "cur_bodeo_m1889" {tags add "jam_bodeo_m1889"}
		else tagged "cur_boyes" {tags add "jam_boyes"}
		else tagged "cur_breda" {tags add "jam_breda"}
		else tagged "cur_breda_30" {tags add "jam_breda_30"}
		else tagged "cur_breda_37" {tags add "jam_breda_37"}
		else tagged "cur_breda_37_x2" {tags add "jam_breda_37_x2"}
		else tagged "cur_breda_38" {tags add "jam_breda_38"}
		else tagged "cur_breda_38_optic" {tags add "jam_breda_38_optic"}
		else tagged "cur_breda_38_x2" {tags add "jam_breda_38_x2"}
		else tagged "cur_breda_safat88" {tags add "jam_breda_safat88"}
		else tagged "cur_bren" {tags add "jam_bren"}
		else tagged "cur_bren_mount" {tags add "jam_bren_mount"}
		else tagged "cur_brixia45_m35" {tags add "jam_brixia45_m35"}
		else tagged "cur_browning" {tags add "jam_browning"}
		else tagged "cur_browning_an_m2" {tags add "jam_browning_an_m2"}
		else tagged "cur_browning_m19" {tags add "jam_browning_m19"}
		else tagged "cur_browning_m1919a4" {tags add "jam_browning_m1919a4"}
		else tagged "cur_browning_m19_hull" {tags add "jam_browning_m19_hull"}
		else tagged "cur_browning_m19_mount" {tags add "jam_browning_m19_mount"}
		else tagged "cur_browning_m19_optic" {tags add "jam_browning_m19_optic"}
		else tagged "cur_browning_m19a6" {tags add "jam_browning_m19a6"}
		else tagged "cur_browning_m2hb" {tags add "jam_browning_m2hb"}
		else tagged "cur_carcano_m91" {tags add "jam_carcano_m91"}
		else tagged "cur_carcano_m91_scoped" {tags add "jam_carcano_m91_scoped"}
		else tagged "cur_colt" {tags add "jam_colt"}
		else tagged "cur_danuvia_39m" {tags add "jam_danuvia_39m"}
		else tagged "cur_danuvia_43m" {tags add "jam_danuvia_43m"}
		else tagged "cur_de_lisle" {tags add "jam_de_lisle"}
		else tagged "cur_dp" {tags add "jam_dp"}
		else tagged "cur_ds" {tags add "jam_ds"}
		else tagged "cur_ds_mount" {tags add "jam_ds_mount"}
		else tagged "cur_dshk" {tags add "jam_dshk"}
		else tagged "cur_dt" {tags add "jam_dt"}
		else tagged "cur_dt_mount" {tags add "jam_dt_mount"}
		else tagged "cur_dt_optic" {tags add "jam_dt_optic"}
		else tagged "cur_em2" {tags add "jam_em2"}
		else tagged "cur_em2_vet" {tags add "jam_em2_vet"}
		else tagged "cur_em3" {tags add "jam_em3"}
		else tagged "cur_em3_mark1" {tags add "jam_em3_mark1"}
		else tagged "cur_em3_vet" {tags add "jam_em3_vet"}
		else tagged "cur_feg_35m" {tags add "jam_feg_35m"}
		else tagged "cur_feg_43m" {tags add "jam_feg_43m"}
		else tagged "cur_fg42" {tags add "jam_fg42"}
		else tagged "cur_fg42_rifle" {tags add "jam_fg42_rifle"}
		else tagged "cur_fg42_sc" {tags add "jam_fg42_sc"}
		else tagged "cur_fiat_14" {tags add "jam_fiat_14"}
		else tagged "cur_fiat_65" {tags add "jam_fiat_65"}
		else tagged "cur_fnab_m1943" {tags add "jam_fnab_m1943"}
		else tagged "cur_frommer_37m" {tags add "jam_frommer_37m"}
		else tagged "cur_g41" {tags add "jam_g41"}
		else tagged "cur_g41b" {tags add "jam_g41b"}
		else tagged "cur_g43" {tags add "jam_g43"}
		else tagged "cur_g43_scope" {tags add "jam_g43_scope"}
		else tagged "cur_garand" {tags add "jam_garand"}
		else tagged "cur_garand_grenade" {tags add "jam_garand_grenade"}
		else tagged "cur_gebauer" {tags add "jam_gebauer"}
		else tagged "cur_gebauer_optic" {tags add "jam_gebauer_optic"}
		else tagged "cur_glisenti" {tags add "jam_glisenti"}
		else tagged "cur_hdm" {tags add "jam_hdm"}
		else tagged "cur_hotchkiss1914" {tags add "jam_hotchkiss1914"}
		else tagged "cur_hotchkiss1914t" {tags add "jam_hotchkiss1914t"}
		else tagged "cur_hotchkiss1914t_pol" {tags add "jam_hotchkiss1914t_pol"}
		else tagged "cur_hotchkiss_132" {tags add "jam_hotchkiss_132"}
		else tagged "cur_johnson" {tags add "jam_johnson"}
		else tagged "cur_johnson_m1941" {tags add "jam_johnson_m1941"}
		else tagged "cur_johnson_m1941_rifle" {tags add "jam_johnson_m1941_rifle"}
		else tagged "cur_k98_gewehrgranat" {tags add "jam_k98_gewehrgranat"}
		else tagged "cur_kampfpistole_z" {tags add "jam_kampfpistole_z"}
		else tagged "cur_lewis_gun" {tags add "jam_lewis_gun"}
		else tagged "cur_lsm26" {tags add "jam_lsm26"}
		else tagged "cur_luger" {tags add "jam_luger"}
		else tagged "cur_m12_shotgun" {tags add "jam_m12_shotgun"}
		else tagged "cur_m1903" {tags add "jam_m1903"}
		else tagged "cur_m1903_vet" {tags add "jam_m1903_vet"}
		else tagged "cur_m1903a4" {tags add "jam_m1903a4"}
		else tagged "cur_m1903a4_vet" {tags add "jam_m1903a4_vet"}
		else tagged "cur_m1_carbine" {tags add "jam_m1_carbine"}
		else tagged "cur_m1a1_carbine" {tags add "jam_m1a1_carbine"}
		else tagged "cur_m2_carbine" {tags add "jam_m2_carbine"}
		else tagged "cur_m38_carcano" {tags add "jam_m38_carcano"}
		else tagged "cur_m3_carbine" {tags add "jam_m3_carbine"}
		else tagged "cur_m3a" {tags add "jam_m3a"}
		else tagged "cur_m50reising" {tags add "jam_m50reising"}
		else tagged "cur_m9138_carcano" {tags add "jam_m9138_carcano"}
		else tagged "cur_m91_carcano" {tags add "jam_m91_carcano"}
		else tagged "cur_mab_38a" {tags add "jam_mab_38a"}
		else tagged "cur_mannlicher_m1895" {tags add "jam_mannlicher_m1895"}
		else tagged "cur_mauzer" {tags add "jam_mauzer"}
		else tagged "cur_mauzer_s" {tags add "jam_mauzer_s"}
		else tagged "cur_mauzer_s_vet" {tags add "jam_mauzer_s_vet"}
		else tagged "cur_mauzer_vet" {tags add "jam_mauzer_vet"}
		else tagged "cur_maxim" {tags add "jam_maxim"}
		else tagged "cur_maxim_inv" {tags add "jam_maxim_inv"}
		else tagged "cur_maxim_mount" {tags add "jam_maxim_mount"}
		else tagged "cur_maxim_quad" {tags add "jam_maxim_quad"}
		else tagged "cur_mg13" {tags add "jam_mg13"}
		else tagged "cur_mg13_x2" {tags add "jam_mg13_x2"}
		else tagged "cur_mg34" {tags add "jam_mg34"}
		else tagged "cur_mg34_mount_optic" {tags add "jam_mg34_mount_optic"}
		else tagged "cur_mg34_optic" {tags add "jam_mg34_optic"}
		else tagged "cur_mg34_stan" {tags add "jam_mg34_stan"}
		else tagged "cur_mg34_x2" {tags add "jam_mg34_x2"}
		else tagged "cur_mg37" {tags add "jam_mg37"}
		else tagged "cur_mg42" {tags add "jam_mg42"}
		else tagged "cur_mg42_120" {tags add "jam_mg42_120"}
		else tagged "cur_mg42_inf" {tags add "jam_mg42_inf"}
		else tagged "cur_mg42_inf_250" {tags add "jam_mg42_inf_250"}
		else tagged "cur_mg42_mount_optic" {tags add "jam_mg42_mount_optic"}
		else tagged "cur_mg42_mount_optic_vet" {tags add "jam_mg42_mount_optic_vet"}
		else tagged "cur_mg42_optic" {tags add "jam_mg42_optic"}
		else tagged "cur_mkb42" {tags add "jam_mkb42"}
		else tagged "cur_mortar_60_flaregun" {tags add "jam_mortar_60_flaregun"}
		else tagged "cur_mortar_flaergun" {tags add "jam_mortar_flaergun"}
		else tagged "cur_mortar_flaergun_tank" {tags add "jam_mortar_flaergun_tank"}
		else tagged "cur_mortar_legrw_36" {tags add "jam_mortar_legrw_36"}
		else tagged "cur_mortar_mkvii" {tags add "jam_mortar_mkvii"}
		else tagged "cur_mosin" {tags add "jam_mosin"}
		else tagged "cur_mosin_fin" {tags add "jam_mosin_fin"}
		else tagged "cur_mosin_fin_vet" {tags add "jam_mosin_fin_vet"}
		else tagged "cur_mosin_s" {tags add "jam_mosin_s"}
		else tagged "cur_mosin_s_elite" {tags add "jam_mosin_s_elite"}
		else tagged "cur_mosin_s_fin" {tags add "jam_mosin_s_fin"}
		else tagged "cur_mosin_s_vet" {tags add "jam_mosin_s_vet"}
		else tagged "cur_mosin_vet" {tags add "jam_mosin_vet"}
		else tagged "cur_mp28" {tags add "jam_mp28"}
		else tagged "cur_mp28_50" {tags add "jam_mp28_50"}
		else tagged "cur_mp3008" {tags add "jam_mp3008"}
		else tagged "cur_mp38" {tags add "jam_mp38"}
		else tagged "cur_mp40" {tags add "jam_mp40"}
		else tagged "cur_mp41" {tags add "jam_mp41"}
		else tagged "cur_mp43" {tags add "jam_mp43"}
		else tagged "cur_nagan" {tags add "jam_nagan"}
		else tagged "cur_nagan_pb" {tags add "jam_nagan_pb"}
		else tagged "cur_nambu" {tags add "jam_nambu"}
		else tagged "cur_orita" {tags add "jam_orita"}
		else tagged "cur_owen_gun" {tags add "jam_owen_gun"}
		else tagged "cur_ppd40" {tags add "jam_ppd40"}
		else tagged "cur_pps43" {tags add "jam_pps43"}
		else tagged "cur_ppsh" {tags add "jam_ppsh"}
		else tagged "cur_ppsh41" {tags add "jam_ppsh41"}
		else tagged "cur_ptrd" {tags add "jam_ptrd"}
		else tagged "cur_ptrs" {tags add "jam_ptrs"}
		else tagged "cur_pzb39" {tags add "jam_pzb39"}
		else tagged "cur_reibel" {tags add "jam_reibel"}
		else tagged "cur_reibel_optic" {tags add "jam_reibel_optic"}
		else tagged "cur_rus_maxim_1910_30" {tags add "jam_rus_maxim_1910_30"}
		else tagged "cur_scottix" {tags add "jam_scottix"}
		else tagged "cur_sg44" {tags add "jam_sg44"}
		else tagged "cur_sg44_scope" {tags add "jam_sg44_scope"}
		else tagged "cur_sg44b" {tags add "jam_sg44b"}
		else tagged "cur_sg_43" {tags add "jam_sg_43"}
		else tagged "cur_sg_43_mount" {tags add "jam_sg_43_mount"}
		else tagged "cur_sks" {tags add "jam_sks"}
		else tagged "cur_smokecaller" {tags add "jam_smokecaller"}
		else tagged "cur_solothurn_31m" {tags add "jam_solothurn_31m"}
		else tagged "cur_sten" {tags add "jam_sten"}
		else tagged "cur_sten_mk2" {tags add "jam_sten_mk2"}
		else tagged "cur_sten_v" {tags add "jam_sten_v"}
		else tagged "cur_sten_v_silencer" {tags add "jam_sten_v_silencer"}
		else tagged "cur_steyer_pistol_1912" {tags add "jam_steyer_pistol_1912"}
		else tagged "cur_suomi_m31" {tags add "jam_suomi_m31"}
		else tagged "cur_suomi_m31r" {tags add "jam_suomi_m31r"}
		else tagged "cur_svt40" {tags add "jam_svt40"}
		else tagged "cur_svt40_s" {tags add "jam_svt40_s"}
		else tagged "cur_svt40_s_vet" {tags add "jam_svt40_s_vet"}
		else tagged "cur_thompson" {tags add "jam_thompson"}
		else tagged "cur_thompson_30" {tags add "jam_thompson_30"}
		else tagged "cur_thompson_50" {tags add "jam_thompson_50"}
		else tagged "cur_throwable_gun" {tags add "jam_throwable_gun"}
		else tagged "cur_tt" {tags add "jam_tt"}
		else tagged "cur_type100_44" {tags add "jam_type100_44"}
		else tagged "cur_type100_44_bayonet" {tags add "jam_type100_44_bayonet"}
		else tagged "cur_type100smg" {tags add "jam_type100smg"}
		else tagged "cur_type100smg_bayonet" {tags add "jam_type100smg_bayonet"}
		else tagged "cur_type11_mg" {tags add "jam_type11_mg"}
		else tagged "cur_type1hmg" {tags add "jam_type1hmg"}
		else tagged "cur_type2rifle" {tags add "jam_type2rifle"}
		else tagged "cur_type2rifle_vet" {tags add "jam_type2rifle_vet"}
		else tagged "cur_type2smg" {tags add "jam_type2smg"}
		else tagged "cur_type38rifle" {tags add "jam_type38rifle"}
		else tagged "cur_type38rifle_bayonet" {tags add "jam_type38rifle_bayonet"}
		else tagged "cur_type38rifle_bayonet_vet" {tags add "jam_type38rifle_bayonet_vet"}
		else tagged "cur_type38rifle_vet" {tags add "jam_type38rifle_vet"}
		else tagged "cur_type44_carbine" {tags add "jam_type44_carbine"}
		else tagged "cur_type89_grenadelauncher" {tags add "jam_type89_grenadelauncher"}
		else tagged "cur_type92_hmg" {tags add "jam_type92_hmg"}
		else tagged "cur_type96_mg" {tags add "jam_type96_mg"}
		else tagged "cur_type96_mg_bayonet" {tags add "jam_type96_mg_bayonet"}
		else tagged "cur_type97_mg" {tags add "jam_type97_mg"}
		else tagged "cur_type97_mg_optic" {tags add "jam_type97_mg_optic"}
		else tagged "cur_type97sniper" {tags add "jam_type97sniper"}
		else tagged "cur_type99_mg" {tags add "jam_type99_mg"}
		else tagged "cur_type99_mg_scoped" {tags add "jam_type99_mg_scoped"}
		else tagged "cur_type99lmg" {tags add "jam_type99lmg"}
		else tagged "cur_type99rifle" {tags add "jam_type99rifle"}
		else tagged "cur_type99rifle_at" {tags add "jam_type99rifle_at"}
		else tagged "cur_type99rifle_bayonet" {tags add "jam_type99rifle_bayonet"}
		else tagged "cur_type99rifle_bayonet_vet" {tags add "jam_type99rifle_bayonet_vet"}
		else tagged "cur_type99rifle_vet" {tags add "jam_type99rifle_vet"}
		else tagged "cur_type99sniper" {tags add "jam_type99sniper"}
		else tagged "cur_type_4_rifle" {tags add "jam_type_4_rifle"}
		else tagged "cur_type_97_antitank" {tags add "jam_type_97_antitank"}
		else tagged "cur_valter" {tags add "jam_valter"}
		else tagged "cur_vickers_k" {tags add "jam_vickers_k"}
		else tagged "cur_vickers_mgun" {tags add "jam_vickers_mgun"}
		else tagged "cur_vickers_mki" {tags add "jam_vickers_mki"}
		else tagged "cur_vickers_mkiv" {tags add "jam_vickers_mkiv"}
		else tagged "cur_vsg" {tags add "jam_vsg"}
		else tagged "cur_webley" {tags add "jam_webley"}
		else tagged "cur_welrod" {tags add "jam_welrod"}
		else tagged "cur_zb24_s" {tags add "jam_zb24_s"}
		else tagged "cur_zb30" {tags add "jam_zb30"}
		else tagged "cur_zb53" {tags add "jam_zb53"}
		else tagged "cur_zb53_mount" {tags add "jam_zb53_mount"}	; 2026-12-06 owner (on "DS, M1919 and ZB 53 stands onto their own mount versions (mount accuracy, 9 s reload)? and fix the second PG-1 boat in the same batch"): "Yes, mount versions" job standmount R4: zb53_mount added by hand in the place jam-models-gen.js gives it (after zb53); the generator output was already out of date before this job (type99rifle_he, uber_browning), so no full rerun here
		else tagged "cur_zb_24rifle" {tags add "jam_zb_24rifle"}
		else tagged "cur_zb_30lmg" {tags add "jam_zb_30lmg"}
		else tagged "cur_zb_vz26" {tags add "jam_zb_vz26"}
		else tagged "cur_other" {tags add "jam_other"}
		}
	}

	; jam_unmark: the model in hand is cleared
	{on "jam_unmark"
		{if tagged "cur_kampfpistole_weapon" {tags remove "jam_kampfpistole_weapon"}
		else tagged "cur_12_7mm_dshk" {tags remove "jam_12_7mm_dshk"}
		else tagged "cur_1xsmokegun" {tags remove "jam_1xsmokegun"}
		else tagged "cur_2xsmokegun" {tags remove "jam_2xsmokegun"}
		else tagged "cur_3xsmokegun" {tags remove "jam_3xsmokegun"}
		else tagged "cur_airstrike_rp3_flaregun" {tags remove "jam_airstrike_rp3_flaregun"}
		else tagged "cur_artillery_105_flaregun" {tags remove "jam_artillery_105_flaregun"}
		else tagged "cur_artillery_155_flaregun" {tags remove "jam_artillery_155_flaregun"}
		else tagged "cur_artillery_240_flaregun" {tags remove "jam_artillery_240_flaregun"}
		else tagged "cur_bar" {tags remove "jam_bar"}
		else tagged "cur_bar_rifle" {tags remove "jam_bar_rifle"}
		else tagged "cur_beam_rifle" {tags remove "jam_beam_rifle"}
		else tagged "cur_beretta_m1934" {tags remove "jam_beretta_m1934"}
		else tagged "cur_besa" {tags remove "jam_besa"}
		else tagged "cur_besa_mount" {tags remove "jam_besa_mount"}
		else tagged "cur_besa_optic" {tags remove "jam_besa_optic"}
		else tagged "cur_bodeo_m1889" {tags remove "jam_bodeo_m1889"}
		else tagged "cur_boyes" {tags remove "jam_boyes"}
		else tagged "cur_breda" {tags remove "jam_breda"}
		else tagged "cur_breda_30" {tags remove "jam_breda_30"}
		else tagged "cur_breda_37" {tags remove "jam_breda_37"}
		else tagged "cur_breda_37_x2" {tags remove "jam_breda_37_x2"}
		else tagged "cur_breda_38" {tags remove "jam_breda_38"}
		else tagged "cur_breda_38_optic" {tags remove "jam_breda_38_optic"}
		else tagged "cur_breda_38_x2" {tags remove "jam_breda_38_x2"}
		else tagged "cur_breda_safat88" {tags remove "jam_breda_safat88"}
		else tagged "cur_bren" {tags remove "jam_bren"}
		else tagged "cur_bren_mount" {tags remove "jam_bren_mount"}
		else tagged "cur_brixia45_m35" {tags remove "jam_brixia45_m35"}
		else tagged "cur_browning" {tags remove "jam_browning"}
		else tagged "cur_browning_an_m2" {tags remove "jam_browning_an_m2"}
		else tagged "cur_browning_m19" {tags remove "jam_browning_m19"}
		else tagged "cur_browning_m1919a4" {tags remove "jam_browning_m1919a4"}
		else tagged "cur_browning_m19_hull" {tags remove "jam_browning_m19_hull"}
		else tagged "cur_browning_m19_mount" {tags remove "jam_browning_m19_mount"}
		else tagged "cur_browning_m19_optic" {tags remove "jam_browning_m19_optic"}
		else tagged "cur_browning_m19a6" {tags remove "jam_browning_m19a6"}
		else tagged "cur_browning_m2hb" {tags remove "jam_browning_m2hb"}
		else tagged "cur_carcano_m91" {tags remove "jam_carcano_m91"}
		else tagged "cur_carcano_m91_scoped" {tags remove "jam_carcano_m91_scoped"}
		else tagged "cur_colt" {tags remove "jam_colt"}
		else tagged "cur_danuvia_39m" {tags remove "jam_danuvia_39m"}
		else tagged "cur_danuvia_43m" {tags remove "jam_danuvia_43m"}
		else tagged "cur_de_lisle" {tags remove "jam_de_lisle"}
		else tagged "cur_dp" {tags remove "jam_dp"}
		else tagged "cur_ds" {tags remove "jam_ds"}
		else tagged "cur_ds_mount" {tags remove "jam_ds_mount"}
		else tagged "cur_dshk" {tags remove "jam_dshk"}
		else tagged "cur_dt" {tags remove "jam_dt"}
		else tagged "cur_dt_mount" {tags remove "jam_dt_mount"}
		else tagged "cur_dt_optic" {tags remove "jam_dt_optic"}
		else tagged "cur_em2" {tags remove "jam_em2"}
		else tagged "cur_em2_vet" {tags remove "jam_em2_vet"}
		else tagged "cur_em3" {tags remove "jam_em3"}
		else tagged "cur_em3_mark1" {tags remove "jam_em3_mark1"}
		else tagged "cur_em3_vet" {tags remove "jam_em3_vet"}
		else tagged "cur_feg_35m" {tags remove "jam_feg_35m"}
		else tagged "cur_feg_43m" {tags remove "jam_feg_43m"}
		else tagged "cur_fg42" {tags remove "jam_fg42"}
		else tagged "cur_fg42_rifle" {tags remove "jam_fg42_rifle"}
		else tagged "cur_fg42_sc" {tags remove "jam_fg42_sc"}
		else tagged "cur_fiat_14" {tags remove "jam_fiat_14"}
		else tagged "cur_fiat_65" {tags remove "jam_fiat_65"}
		else tagged "cur_fnab_m1943" {tags remove "jam_fnab_m1943"}
		else tagged "cur_frommer_37m" {tags remove "jam_frommer_37m"}
		else tagged "cur_g41" {tags remove "jam_g41"}
		else tagged "cur_g41b" {tags remove "jam_g41b"}
		else tagged "cur_g43" {tags remove "jam_g43"}
		else tagged "cur_g43_scope" {tags remove "jam_g43_scope"}
		else tagged "cur_garand" {tags remove "jam_garand"}
		else tagged "cur_garand_grenade" {tags remove "jam_garand_grenade"}
		else tagged "cur_gebauer" {tags remove "jam_gebauer"}
		else tagged "cur_gebauer_optic" {tags remove "jam_gebauer_optic"}
		else tagged "cur_glisenti" {tags remove "jam_glisenti"}
		else tagged "cur_hdm" {tags remove "jam_hdm"}
		else tagged "cur_hotchkiss1914" {tags remove "jam_hotchkiss1914"}
		else tagged "cur_hotchkiss1914t" {tags remove "jam_hotchkiss1914t"}
		else tagged "cur_hotchkiss1914t_pol" {tags remove "jam_hotchkiss1914t_pol"}
		else tagged "cur_hotchkiss_132" {tags remove "jam_hotchkiss_132"}
		else tagged "cur_johnson" {tags remove "jam_johnson"}
		else tagged "cur_johnson_m1941" {tags remove "jam_johnson_m1941"}
		else tagged "cur_johnson_m1941_rifle" {tags remove "jam_johnson_m1941_rifle"}
		else tagged "cur_k98_gewehrgranat" {tags remove "jam_k98_gewehrgranat"}
		else tagged "cur_kampfpistole_z" {tags remove "jam_kampfpistole_z"}
		else tagged "cur_lewis_gun" {tags remove "jam_lewis_gun"}
		else tagged "cur_lsm26" {tags remove "jam_lsm26"}
		else tagged "cur_luger" {tags remove "jam_luger"}
		else tagged "cur_m12_shotgun" {tags remove "jam_m12_shotgun"}
		else tagged "cur_m1903" {tags remove "jam_m1903"}
		else tagged "cur_m1903_vet" {tags remove "jam_m1903_vet"}
		else tagged "cur_m1903a4" {tags remove "jam_m1903a4"}
		else tagged "cur_m1903a4_vet" {tags remove "jam_m1903a4_vet"}
		else tagged "cur_m1_carbine" {tags remove "jam_m1_carbine"}
		else tagged "cur_m1a1_carbine" {tags remove "jam_m1a1_carbine"}
		else tagged "cur_m2_carbine" {tags remove "jam_m2_carbine"}
		else tagged "cur_m38_carcano" {tags remove "jam_m38_carcano"}
		else tagged "cur_m3_carbine" {tags remove "jam_m3_carbine"}
		else tagged "cur_m3a" {tags remove "jam_m3a"}
		else tagged "cur_m50reising" {tags remove "jam_m50reising"}
		else tagged "cur_m9138_carcano" {tags remove "jam_m9138_carcano"}
		else tagged "cur_m91_carcano" {tags remove "jam_m91_carcano"}
		else tagged "cur_mab_38a" {tags remove "jam_mab_38a"}
		else tagged "cur_mannlicher_m1895" {tags remove "jam_mannlicher_m1895"}
		else tagged "cur_mauzer" {tags remove "jam_mauzer"}
		else tagged "cur_mauzer_s" {tags remove "jam_mauzer_s"}
		else tagged "cur_mauzer_s_vet" {tags remove "jam_mauzer_s_vet"}
		else tagged "cur_mauzer_vet" {tags remove "jam_mauzer_vet"}
		else tagged "cur_maxim" {tags remove "jam_maxim"}
		else tagged "cur_maxim_inv" {tags remove "jam_maxim_inv"}
		else tagged "cur_maxim_mount" {tags remove "jam_maxim_mount"}
		else tagged "cur_maxim_quad" {tags remove "jam_maxim_quad"}
		else tagged "cur_mg13" {tags remove "jam_mg13"}
		else tagged "cur_mg13_x2" {tags remove "jam_mg13_x2"}
		else tagged "cur_mg34" {tags remove "jam_mg34"}
		else tagged "cur_mg34_mount_optic" {tags remove "jam_mg34_mount_optic"}
		else tagged "cur_mg34_optic" {tags remove "jam_mg34_optic"}
		else tagged "cur_mg34_stan" {tags remove "jam_mg34_stan"}
		else tagged "cur_mg34_x2" {tags remove "jam_mg34_x2"}
		else tagged "cur_mg37" {tags remove "jam_mg37"}
		else tagged "cur_mg42" {tags remove "jam_mg42"}
		else tagged "cur_mg42_120" {tags remove "jam_mg42_120"}
		else tagged "cur_mg42_inf" {tags remove "jam_mg42_inf"}
		else tagged "cur_mg42_inf_250" {tags remove "jam_mg42_inf_250"}
		else tagged "cur_mg42_mount_optic" {tags remove "jam_mg42_mount_optic"}
		else tagged "cur_mg42_mount_optic_vet" {tags remove "jam_mg42_mount_optic_vet"}
		else tagged "cur_mg42_optic" {tags remove "jam_mg42_optic"}
		else tagged "cur_mkb42" {tags remove "jam_mkb42"}
		else tagged "cur_mortar_60_flaregun" {tags remove "jam_mortar_60_flaregun"}
		else tagged "cur_mortar_flaergun" {tags remove "jam_mortar_flaergun"}
		else tagged "cur_mortar_flaergun_tank" {tags remove "jam_mortar_flaergun_tank"}
		else tagged "cur_mortar_legrw_36" {tags remove "jam_mortar_legrw_36"}
		else tagged "cur_mortar_mkvii" {tags remove "jam_mortar_mkvii"}
		else tagged "cur_mosin" {tags remove "jam_mosin"}
		else tagged "cur_mosin_fin" {tags remove "jam_mosin_fin"}
		else tagged "cur_mosin_fin_vet" {tags remove "jam_mosin_fin_vet"}
		else tagged "cur_mosin_s" {tags remove "jam_mosin_s"}
		else tagged "cur_mosin_s_elite" {tags remove "jam_mosin_s_elite"}
		else tagged "cur_mosin_s_fin" {tags remove "jam_mosin_s_fin"}
		else tagged "cur_mosin_s_vet" {tags remove "jam_mosin_s_vet"}
		else tagged "cur_mosin_vet" {tags remove "jam_mosin_vet"}
		else tagged "cur_mp28" {tags remove "jam_mp28"}
		else tagged "cur_mp28_50" {tags remove "jam_mp28_50"}
		else tagged "cur_mp3008" {tags remove "jam_mp3008"}
		else tagged "cur_mp38" {tags remove "jam_mp38"}
		else tagged "cur_mp40" {tags remove "jam_mp40"}
		else tagged "cur_mp41" {tags remove "jam_mp41"}
		else tagged "cur_mp43" {tags remove "jam_mp43"}
		else tagged "cur_nagan" {tags remove "jam_nagan"}
		else tagged "cur_nagan_pb" {tags remove "jam_nagan_pb"}
		else tagged "cur_nambu" {tags remove "jam_nambu"}
		else tagged "cur_orita" {tags remove "jam_orita"}
		else tagged "cur_owen_gun" {tags remove "jam_owen_gun"}
		else tagged "cur_ppd40" {tags remove "jam_ppd40"}
		else tagged "cur_pps43" {tags remove "jam_pps43"}
		else tagged "cur_ppsh" {tags remove "jam_ppsh"}
		else tagged "cur_ppsh41" {tags remove "jam_ppsh41"}
		else tagged "cur_ptrd" {tags remove "jam_ptrd"}
		else tagged "cur_ptrs" {tags remove "jam_ptrs"}
		else tagged "cur_pzb39" {tags remove "jam_pzb39"}
		else tagged "cur_reibel" {tags remove "jam_reibel"}
		else tagged "cur_reibel_optic" {tags remove "jam_reibel_optic"}
		else tagged "cur_rus_maxim_1910_30" {tags remove "jam_rus_maxim_1910_30"}
		else tagged "cur_scottix" {tags remove "jam_scottix"}
		else tagged "cur_sg44" {tags remove "jam_sg44"}
		else tagged "cur_sg44_scope" {tags remove "jam_sg44_scope"}
		else tagged "cur_sg44b" {tags remove "jam_sg44b"}
		else tagged "cur_sg_43" {tags remove "jam_sg_43"}
		else tagged "cur_sg_43_mount" {tags remove "jam_sg_43_mount"}
		else tagged "cur_sks" {tags remove "jam_sks"}
		else tagged "cur_smokecaller" {tags remove "jam_smokecaller"}
		else tagged "cur_solothurn_31m" {tags remove "jam_solothurn_31m"}
		else tagged "cur_sten" {tags remove "jam_sten"}
		else tagged "cur_sten_mk2" {tags remove "jam_sten_mk2"}
		else tagged "cur_sten_v" {tags remove "jam_sten_v"}
		else tagged "cur_sten_v_silencer" {tags remove "jam_sten_v_silencer"}
		else tagged "cur_steyer_pistol_1912" {tags remove "jam_steyer_pistol_1912"}
		else tagged "cur_suomi_m31" {tags remove "jam_suomi_m31"}
		else tagged "cur_suomi_m31r" {tags remove "jam_suomi_m31r"}
		else tagged "cur_svt40" {tags remove "jam_svt40"}
		else tagged "cur_svt40_s" {tags remove "jam_svt40_s"}
		else tagged "cur_svt40_s_vet" {tags remove "jam_svt40_s_vet"}
		else tagged "cur_thompson" {tags remove "jam_thompson"}
		else tagged "cur_thompson_30" {tags remove "jam_thompson_30"}
		else tagged "cur_thompson_50" {tags remove "jam_thompson_50"}
		else tagged "cur_throwable_gun" {tags remove "jam_throwable_gun"}
		else tagged "cur_tt" {tags remove "jam_tt"}
		else tagged "cur_type100_44" {tags remove "jam_type100_44"}
		else tagged "cur_type100_44_bayonet" {tags remove "jam_type100_44_bayonet"}
		else tagged "cur_type100smg" {tags remove "jam_type100smg"}
		else tagged "cur_type100smg_bayonet" {tags remove "jam_type100smg_bayonet"}
		else tagged "cur_type11_mg" {tags remove "jam_type11_mg"}
		else tagged "cur_type1hmg" {tags remove "jam_type1hmg"}
		else tagged "cur_type2rifle" {tags remove "jam_type2rifle"}
		else tagged "cur_type2rifle_vet" {tags remove "jam_type2rifle_vet"}
		else tagged "cur_type2smg" {tags remove "jam_type2smg"}
		else tagged "cur_type38rifle" {tags remove "jam_type38rifle"}
		else tagged "cur_type38rifle_bayonet" {tags remove "jam_type38rifle_bayonet"}
		else tagged "cur_type38rifle_bayonet_vet" {tags remove "jam_type38rifle_bayonet_vet"}
		else tagged "cur_type38rifle_vet" {tags remove "jam_type38rifle_vet"}
		else tagged "cur_type44_carbine" {tags remove "jam_type44_carbine"}
		else tagged "cur_type89_grenadelauncher" {tags remove "jam_type89_grenadelauncher"}
		else tagged "cur_type92_hmg" {tags remove "jam_type92_hmg"}
		else tagged "cur_type96_mg" {tags remove "jam_type96_mg"}
		else tagged "cur_type96_mg_bayonet" {tags remove "jam_type96_mg_bayonet"}
		else tagged "cur_type97_mg" {tags remove "jam_type97_mg"}
		else tagged "cur_type97_mg_optic" {tags remove "jam_type97_mg_optic"}
		else tagged "cur_type97sniper" {tags remove "jam_type97sniper"}
		else tagged "cur_type99_mg" {tags remove "jam_type99_mg"}
		else tagged "cur_type99_mg_scoped" {tags remove "jam_type99_mg_scoped"}
		else tagged "cur_type99lmg" {tags remove "jam_type99lmg"}
		else tagged "cur_type99rifle" {tags remove "jam_type99rifle"}
		else tagged "cur_type99rifle_at" {tags remove "jam_type99rifle_at"}
		else tagged "cur_type99rifle_bayonet" {tags remove "jam_type99rifle_bayonet"}
		else tagged "cur_type99rifle_bayonet_vet" {tags remove "jam_type99rifle_bayonet_vet"}
		else tagged "cur_type99rifle_vet" {tags remove "jam_type99rifle_vet"}
		else tagged "cur_type99sniper" {tags remove "jam_type99sniper"}
		else tagged "cur_type_4_rifle" {tags remove "jam_type_4_rifle"}
		else tagged "cur_type_97_antitank" {tags remove "jam_type_97_antitank"}
		else tagged "cur_valter" {tags remove "jam_valter"}
		else tagged "cur_vickers_k" {tags remove "jam_vickers_k"}
		else tagged "cur_vickers_mgun" {tags remove "jam_vickers_mgun"}
		else tagged "cur_vickers_mki" {tags remove "jam_vickers_mki"}
		else tagged "cur_vickers_mkiv" {tags remove "jam_vickers_mkiv"}
		else tagged "cur_vsg" {tags remove "jam_vsg"}
		else tagged "cur_webley" {tags remove "jam_webley"}
		else tagged "cur_welrod" {tags remove "jam_welrod"}
		else tagged "cur_zb24_s" {tags remove "jam_zb24_s"}
		else tagged "cur_zb30" {tags remove "jam_zb30"}
		else tagged "cur_zb53" {tags remove "jam_zb53"}
		else tagged "cur_zb53_mount" {tags remove "jam_zb53_mount"}	; 2026-12-06 owner (on "DS, M1919 and ZB 53 stands onto their own mount versions (mount accuracy, 9 s reload)? and fix the second PG-1 boat in the same batch"): "Yes, mount versions" job standmount R5: zb53_mount added by hand in the place jam-models-gen.js gives it (after zb53); the generator output was already out of date before this job (type99rifle_he, uber_browning), so no full rerun here
		else tagged "cur_zb_24rifle" {tags remove "jam_zb_24rifle"}
		else tagged "cur_zb_30lmg" {tags remove "jam_zb_30lmg"}
		else tagged "cur_zb_vz26" {tags remove "jam_zb_vz26"}
		else tagged "cur_other" {tags remove "jam_other"}
		}
	}

	; jam_some_find: adds jam_some while any model is still jammed (keeps the tick alive)
	{on "jam_some_find"
		{if tagged "jam_kampfpistole_weapon" {tags add "jam_some"}
		else tagged "jam_12_7mm_dshk" {tags add "jam_some"}
		else tagged "jam_1xsmokegun" {tags add "jam_some"}
		else tagged "jam_2xsmokegun" {tags add "jam_some"}
		else tagged "jam_3xsmokegun" {tags add "jam_some"}
		else tagged "jam_airstrike_rp3_flaregun" {tags add "jam_some"}
		else tagged "jam_artillery_105_flaregun" {tags add "jam_some"}
		else tagged "jam_artillery_155_flaregun" {tags add "jam_some"}
		else tagged "jam_artillery_240_flaregun" {tags add "jam_some"}
		else tagged "jam_bar" {tags add "jam_some"}
		else tagged "jam_bar_rifle" {tags add "jam_some"}
		else tagged "jam_beam_rifle" {tags add "jam_some"}
		else tagged "jam_beretta_m1934" {tags add "jam_some"}
		else tagged "jam_besa" {tags add "jam_some"}
		else tagged "jam_besa_mount" {tags add "jam_some"}
		else tagged "jam_besa_optic" {tags add "jam_some"}
		else tagged "jam_bodeo_m1889" {tags add "jam_some"}
		else tagged "jam_boyes" {tags add "jam_some"}
		else tagged "jam_breda" {tags add "jam_some"}
		else tagged "jam_breda_30" {tags add "jam_some"}
		else tagged "jam_breda_37" {tags add "jam_some"}
		else tagged "jam_breda_37_x2" {tags add "jam_some"}
		else tagged "jam_breda_38" {tags add "jam_some"}
		else tagged "jam_breda_38_optic" {tags add "jam_some"}
		else tagged "jam_breda_38_x2" {tags add "jam_some"}
		else tagged "jam_breda_safat88" {tags add "jam_some"}
		else tagged "jam_bren" {tags add "jam_some"}
		else tagged "jam_bren_mount" {tags add "jam_some"}
		else tagged "jam_brixia45_m35" {tags add "jam_some"}
		else tagged "jam_browning" {tags add "jam_some"}
		else tagged "jam_browning_an_m2" {tags add "jam_some"}
		else tagged "jam_browning_m19" {tags add "jam_some"}
		else tagged "jam_browning_m1919a4" {tags add "jam_some"}
		else tagged "jam_browning_m19_hull" {tags add "jam_some"}
		else tagged "jam_browning_m19_mount" {tags add "jam_some"}
		else tagged "jam_browning_m19_optic" {tags add "jam_some"}
		else tagged "jam_browning_m19a6" {tags add "jam_some"}
		else tagged "jam_browning_m2hb" {tags add "jam_some"}
		else tagged "jam_carcano_m91" {tags add "jam_some"}
		else tagged "jam_carcano_m91_scoped" {tags add "jam_some"}
		else tagged "jam_colt" {tags add "jam_some"}
		else tagged "jam_danuvia_39m" {tags add "jam_some"}
		else tagged "jam_danuvia_43m" {tags add "jam_some"}
		else tagged "jam_de_lisle" {tags add "jam_some"}
		else tagged "jam_dp" {tags add "jam_some"}
		else tagged "jam_ds" {tags add "jam_some"}
		else tagged "jam_ds_mount" {tags add "jam_some"}
		else tagged "jam_dshk" {tags add "jam_some"}
		else tagged "jam_dt" {tags add "jam_some"}
		else tagged "jam_dt_mount" {tags add "jam_some"}
		else tagged "jam_dt_optic" {tags add "jam_some"}
		else tagged "jam_em2" {tags add "jam_some"}
		else tagged "jam_em2_vet" {tags add "jam_some"}
		else tagged "jam_em3" {tags add "jam_some"}
		else tagged "jam_em3_mark1" {tags add "jam_some"}
		else tagged "jam_em3_vet" {tags add "jam_some"}
		else tagged "jam_feg_35m" {tags add "jam_some"}
		else tagged "jam_feg_43m" {tags add "jam_some"}
		else tagged "jam_fg42" {tags add "jam_some"}
		else tagged "jam_fg42_rifle" {tags add "jam_some"}
		else tagged "jam_fg42_sc" {tags add "jam_some"}
		else tagged "jam_fiat_14" {tags add "jam_some"}
		else tagged "jam_fiat_65" {tags add "jam_some"}
		else tagged "jam_fnab_m1943" {tags add "jam_some"}
		else tagged "jam_frommer_37m" {tags add "jam_some"}
		else tagged "jam_g41" {tags add "jam_some"}
		else tagged "jam_g41b" {tags add "jam_some"}
		else tagged "jam_g43" {tags add "jam_some"}
		else tagged "jam_g43_scope" {tags add "jam_some"}
		else tagged "jam_garand" {tags add "jam_some"}
		else tagged "jam_garand_grenade" {tags add "jam_some"}
		else tagged "jam_gebauer" {tags add "jam_some"}
		else tagged "jam_gebauer_optic" {tags add "jam_some"}
		else tagged "jam_glisenti" {tags add "jam_some"}
		else tagged "jam_hdm" {tags add "jam_some"}
		else tagged "jam_hotchkiss1914" {tags add "jam_some"}
		else tagged "jam_hotchkiss1914t" {tags add "jam_some"}
		else tagged "jam_hotchkiss1914t_pol" {tags add "jam_some"}
		else tagged "jam_hotchkiss_132" {tags add "jam_some"}
		else tagged "jam_johnson" {tags add "jam_some"}
		else tagged "jam_johnson_m1941" {tags add "jam_some"}
		else tagged "jam_johnson_m1941_rifle" {tags add "jam_some"}
		else tagged "jam_k98_gewehrgranat" {tags add "jam_some"}
		else tagged "jam_kampfpistole_z" {tags add "jam_some"}
		else tagged "jam_lewis_gun" {tags add "jam_some"}
		else tagged "jam_lsm26" {tags add "jam_some"}
		else tagged "jam_luger" {tags add "jam_some"}
		else tagged "jam_m12_shotgun" {tags add "jam_some"}
		else tagged "jam_m1903" {tags add "jam_some"}
		else tagged "jam_m1903_vet" {tags add "jam_some"}
		else tagged "jam_m1903a4" {tags add "jam_some"}
		else tagged "jam_m1903a4_vet" {tags add "jam_some"}
		else tagged "jam_m1_carbine" {tags add "jam_some"}
		else tagged "jam_m1a1_carbine" {tags add "jam_some"}
		else tagged "jam_m2_carbine" {tags add "jam_some"}
		else tagged "jam_m38_carcano" {tags add "jam_some"}
		else tagged "jam_m3_carbine" {tags add "jam_some"}
		else tagged "jam_m3a" {tags add "jam_some"}
		else tagged "jam_m50reising" {tags add "jam_some"}
		else tagged "jam_m9138_carcano" {tags add "jam_some"}
		else tagged "jam_m91_carcano" {tags add "jam_some"}
		else tagged "jam_mab_38a" {tags add "jam_some"}
		else tagged "jam_mannlicher_m1895" {tags add "jam_some"}
		else tagged "jam_mauzer" {tags add "jam_some"}
		else tagged "jam_mauzer_s" {tags add "jam_some"}
		else tagged "jam_mauzer_s_vet" {tags add "jam_some"}
		else tagged "jam_mauzer_vet" {tags add "jam_some"}
		else tagged "jam_maxim" {tags add "jam_some"}
		else tagged "jam_maxim_inv" {tags add "jam_some"}
		else tagged "jam_maxim_mount" {tags add "jam_some"}
		else tagged "jam_maxim_quad" {tags add "jam_some"}
		else tagged "jam_mg13" {tags add "jam_some"}
		else tagged "jam_mg13_x2" {tags add "jam_some"}
		else tagged "jam_mg34" {tags add "jam_some"}
		else tagged "jam_mg34_mount_optic" {tags add "jam_some"}
		else tagged "jam_mg34_optic" {tags add "jam_some"}
		else tagged "jam_mg34_stan" {tags add "jam_some"}
		else tagged "jam_mg34_x2" {tags add "jam_some"}
		else tagged "jam_mg37" {tags add "jam_some"}
		else tagged "jam_mg42" {tags add "jam_some"}
		else tagged "jam_mg42_120" {tags add "jam_some"}
		else tagged "jam_mg42_inf" {tags add "jam_some"}
		else tagged "jam_mg42_inf_250" {tags add "jam_some"}
		else tagged "jam_mg42_mount_optic" {tags add "jam_some"}
		else tagged "jam_mg42_mount_optic_vet" {tags add "jam_some"}
		else tagged "jam_mg42_optic" {tags add "jam_some"}
		else tagged "jam_mkb42" {tags add "jam_some"}
		else tagged "jam_mortar_60_flaregun" {tags add "jam_some"}
		else tagged "jam_mortar_flaergun" {tags add "jam_some"}
		else tagged "jam_mortar_flaergun_tank" {tags add "jam_some"}
		else tagged "jam_mortar_legrw_36" {tags add "jam_some"}
		else tagged "jam_mortar_mkvii" {tags add "jam_some"}
		else tagged "jam_mosin" {tags add "jam_some"}
		else tagged "jam_mosin_fin" {tags add "jam_some"}
		else tagged "jam_mosin_fin_vet" {tags add "jam_some"}
		else tagged "jam_mosin_s" {tags add "jam_some"}
		else tagged "jam_mosin_s_elite" {tags add "jam_some"}
		else tagged "jam_mosin_s_fin" {tags add "jam_some"}
		else tagged "jam_mosin_s_vet" {tags add "jam_some"}
		else tagged "jam_mosin_vet" {tags add "jam_some"}
		else tagged "jam_mp28" {tags add "jam_some"}
		else tagged "jam_mp28_50" {tags add "jam_some"}
		else tagged "jam_mp3008" {tags add "jam_some"}
		else tagged "jam_mp38" {tags add "jam_some"}
		else tagged "jam_mp40" {tags add "jam_some"}
		else tagged "jam_mp41" {tags add "jam_some"}
		else tagged "jam_mp43" {tags add "jam_some"}
		else tagged "jam_nagan" {tags add "jam_some"}
		else tagged "jam_nagan_pb" {tags add "jam_some"}
		else tagged "jam_nambu" {tags add "jam_some"}
		else tagged "jam_orita" {tags add "jam_some"}
		else tagged "jam_owen_gun" {tags add "jam_some"}
		else tagged "jam_ppd40" {tags add "jam_some"}
		else tagged "jam_pps43" {tags add "jam_some"}
		else tagged "jam_ppsh" {tags add "jam_some"}
		else tagged "jam_ppsh41" {tags add "jam_some"}
		else tagged "jam_ptrd" {tags add "jam_some"}
		else tagged "jam_ptrs" {tags add "jam_some"}
		else tagged "jam_pzb39" {tags add "jam_some"}
		else tagged "jam_reibel" {tags add "jam_some"}
		else tagged "jam_reibel_optic" {tags add "jam_some"}
		else tagged "jam_rus_maxim_1910_30" {tags add "jam_some"}
		else tagged "jam_scottix" {tags add "jam_some"}
		else tagged "jam_sg44" {tags add "jam_some"}
		else tagged "jam_sg44_scope" {tags add "jam_some"}
		else tagged "jam_sg44b" {tags add "jam_some"}
		else tagged "jam_sg_43" {tags add "jam_some"}
		else tagged "jam_sg_43_mount" {tags add "jam_some"}
		else tagged "jam_sks" {tags add "jam_some"}
		else tagged "jam_smokecaller" {tags add "jam_some"}
		else tagged "jam_solothurn_31m" {tags add "jam_some"}
		else tagged "jam_sten" {tags add "jam_some"}
		else tagged "jam_sten_mk2" {tags add "jam_some"}
		else tagged "jam_sten_v" {tags add "jam_some"}
		else tagged "jam_sten_v_silencer" {tags add "jam_some"}
		else tagged "jam_steyer_pistol_1912" {tags add "jam_some"}
		else tagged "jam_suomi_m31" {tags add "jam_some"}
		else tagged "jam_suomi_m31r" {tags add "jam_some"}
		else tagged "jam_svt40" {tags add "jam_some"}
		else tagged "jam_svt40_s" {tags add "jam_some"}
		else tagged "jam_svt40_s_vet" {tags add "jam_some"}
		else tagged "jam_thompson" {tags add "jam_some"}
		else tagged "jam_thompson_30" {tags add "jam_some"}
		else tagged "jam_thompson_50" {tags add "jam_some"}
		else tagged "jam_throwable_gun" {tags add "jam_some"}
		else tagged "jam_tt" {tags add "jam_some"}
		else tagged "jam_type100_44" {tags add "jam_some"}
		else tagged "jam_type100_44_bayonet" {tags add "jam_some"}
		else tagged "jam_type100smg" {tags add "jam_some"}
		else tagged "jam_type100smg_bayonet" {tags add "jam_some"}
		else tagged "jam_type11_mg" {tags add "jam_some"}
		else tagged "jam_type1hmg" {tags add "jam_some"}
		else tagged "jam_type2rifle" {tags add "jam_some"}
		else tagged "jam_type2rifle_vet" {tags add "jam_some"}
		else tagged "jam_type2smg" {tags add "jam_some"}
		else tagged "jam_type38rifle" {tags add "jam_some"}
		else tagged "jam_type38rifle_bayonet" {tags add "jam_some"}
		else tagged "jam_type38rifle_bayonet_vet" {tags add "jam_some"}
		else tagged "jam_type38rifle_vet" {tags add "jam_some"}
		else tagged "jam_type44_carbine" {tags add "jam_some"}
		else tagged "jam_type89_grenadelauncher" {tags add "jam_some"}
		else tagged "jam_type92_hmg" {tags add "jam_some"}
		else tagged "jam_type96_mg" {tags add "jam_some"}
		else tagged "jam_type96_mg_bayonet" {tags add "jam_some"}
		else tagged "jam_type97_mg" {tags add "jam_some"}
		else tagged "jam_type97_mg_optic" {tags add "jam_some"}
		else tagged "jam_type97sniper" {tags add "jam_some"}
		else tagged "jam_type99_mg" {tags add "jam_some"}
		else tagged "jam_type99_mg_scoped" {tags add "jam_some"}
		else tagged "jam_type99lmg" {tags add "jam_some"}
		else tagged "jam_type99rifle" {tags add "jam_some"}
		else tagged "jam_type99rifle_at" {tags add "jam_some"}
		else tagged "jam_type99rifle_bayonet" {tags add "jam_some"}
		else tagged "jam_type99rifle_bayonet_vet" {tags add "jam_some"}
		else tagged "jam_type99rifle_vet" {tags add "jam_some"}
		else tagged "jam_type99sniper" {tags add "jam_some"}
		else tagged "jam_type_4_rifle" {tags add "jam_some"}
		else tagged "jam_type_97_antitank" {tags add "jam_some"}
		else tagged "jam_valter" {tags add "jam_some"}
		else tagged "jam_vickers_k" {tags add "jam_some"}
		else tagged "jam_vickers_mgun" {tags add "jam_some"}
		else tagged "jam_vickers_mki" {tags add "jam_some"}
		else tagged "jam_vickers_mkiv" {tags add "jam_some"}
		else tagged "jam_vsg" {tags add "jam_some"}
		else tagged "jam_webley" {tags add "jam_some"}
		else tagged "jam_welrod" {tags add "jam_some"}
		else tagged "jam_zb24_s" {tags add "jam_some"}
		else tagged "jam_zb30" {tags add "jam_some"}
		else tagged "jam_zb53" {tags add "jam_some"}
		else tagged "jam_zb53_mount" {tags add "jam_some"}	; 2026-12-06 owner (on "DS, M1919 and ZB 53 stands onto their own mount versions (mount accuracy, 9 s reload)? and fix the second PG-1 boat in the same batch"): "Yes, mount versions" job standmount R6: zb53_mount added by hand in the place jam-models-gen.js gives it (after zb53); the generator output was already out of date before this job (type99rifle_he, uber_browning), so no full rerun here
		else tagged "jam_zb_24rifle" {tags add "jam_some"}
		else tagged "jam_zb_30lmg" {tags add "jam_some"}
		else tagged "jam_zb_vz26" {tags add "jam_some"}
		else tagged "jam_other" {tags add "jam_some"}
		}
	}

	; end of human_jam_models.inc

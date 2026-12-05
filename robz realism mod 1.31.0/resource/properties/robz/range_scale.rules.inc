; range_scale.rules.inc: range scale groups of this mod for tools/rangescale. NO GAME EXE READS THIS FILE (no .presets or weapon includes it).
; It turns a weapon's REAL max range and muzzle velocity into game values; `rangescale.js macros` writes range_scale.inc from it
; (one define "scale_<group>" per direct, adaptive or curved group) and the (include ...) line into the .presets of the stuff folders that need it.
; Edit by hand or with `rangescale.js set`; comments and line ends stay. 20 game units = 1 m.
;
; Owner rules (RobZ Realism): game max range = offset + range_scale x real max range at 45 deg; game speed = real muzzle velocity x speed_scale
; or a fixed speed; a direct barrage gun's gravity is fitted so the max range is reached at 45 deg (gravity fit45 = speed^2 / (9.82 x range));
; max ranges are never raised (range_scale <= 1). Only a weapon whose WORST spread roll would cross the shell ceiling (204.8 m world z)
; at 45 deg gets a flatter launch: direct gun = lower gravity, adaptive howitzer = {range A R} with A > R plus per-ammo aimRange pins.
;
; Format (every block optional except version and at least one group):
;   {version N}
;   {tolerance P}                 check: a file value more than P percent off the group value = off (default 10)
;   {ceiling {ground M} {safety M} {launch_z M} {target_z M} {pin_tags "tag" ...}}
;                                 design world z of the gun's ground, safety margin under 204.8 m, launch height over the ground
;                                 (assumed, [I]: the unit's aim bone is not read), target height (gunaxis default 1 m),
;                                 ammo tags that get an {aimRange R} pin when an adaptive weapon needs A > R
;   {group "name"                 lowercase letters, digits, _ ; the macro is "scale_<name>"
;     {title "text"}              what the game range stands for
;     {aim direct|adaptive|curved|preset}
;                                 direct = launch angle solved from speed and gravity; adaptive = 45 deg x distance / aim range, file speed
;                                 unused; curved = 85 -> 50 deg launch (mortars); preset = fixed game ranges with no real range behind them
;     {range_offset O}            game range = O + S x real max range (default 0)
;     {range_scale S}             S of the line above (direct, adaptive, curved)
;     {speed_scale K}             game speed = K x real muzzle velocity (direct)
;     {speed N|none}              a fixed game speed instead (none = the file's speed is kept)
;     {gravity fit45|N|none}      direct: fitted to reach the max range at 45 deg, a fixed number, or left as the file has it
;     {round M}                   the mod's hand values are rounded to M m (check compares the rounded value; the macro stays exact)
;     {game_range M}              preset groups: one fixed game range
;     {tier "name" M ["macro"]}   preset groups: one tier (a fixed game range; the preset macro that sets it, when there is one)
;     {tier "name" M1 M2}         preset groups: a band (per-item values from M1 to M2)
;     {reference "weapon"}        its pattern and spread table are used when a new weapon has no file yet
;     {ammo "tag"}                per-ammo group (2026-11-29): only {range}, set by scale_<group> inside the weapon's
;                                 {parameters "tag"} block (aim adaptive); the gun keeps its own weapon group
;     {members "weapon" ...}      weapons in the group by name
;     {uses "macro" ...}          weapons whose own file calls one of these macros are in the group (a weapon whose {from} parent is
;                                 in a group is in it too)
;     {match "regex"}             weapon names matching the regex are in the group
;     {note "text"}               with [V] checked, [I] inferred, [T] needs an in-game test
;     {exception "weapon" {range_scale S} {range_offset O} {speed_scale K} {gravity fit45|N|none} {range M} {speed V} {aim_range A} {why "text"}}
;                                 a named weapon that does not follow the group: the values or scales given win
;   }
; Groups, members and exceptions: the RobZ 1.31.0 weapon survey (weapons.tsv, groups.json). Sky box = the worst spread roll of the
; group values tops the shell ceiling: the file keeps a flatter launch (SKYFIX).
{range_scale_rules
	{version 2}
	{tolerance 10}
	{ceiling {ground 40} {safety 5} {launch_z 2} {target_z 1} {pin_tags "fg" "wp" "aphe" "aphebc" "sm"}}

	; ---------------------------------------------------------------- computing groups (a macro scale_<group>)

	; field and AA guns firing in barrage (arty) mode with direct aim: the _2 weapons of pattern gun2_art
	{group "barrage"
		{title "real max range at 45 deg, barrage mode of field and AA guns (direct aim)"}
		{aim direct}
		{range_scale 0.033333}		; 1/30
		{speed_scale 0.33}		; as the speed_lowarc preset
		{gravity fit45}
		{round 10}
		{reference "76mm_zis3_2"}
		{uses "range_arty_lowarc_low" "range_arty_lowarc"}
		{members "105mm_m4a3_2" "122mm_m30s_2" "128mm_pak44_2" "152mm_ml20a_2" "152mm_ml20a_2_vet" "75mm_dt_2" "75mm_dt_2_elite"
			 "75mm_m2_2" "75mm_m3_2" "75mm_type41_2" "75mm_type90_2" "76mm_m1a2_2" "76mm_m7_2" "76mm_zis3_2" "76mm_zis3_2_vet"
			 "88mm_flak18_2" "88mm_flak36_2" "88mm_flak36_2_vet" "88mm_flak37_2" "90mm_m3_m36_2" "90mm_m3_m36_2_vet"}
		{note "range 1/30 of the real max range, speed 0.33 x MV, gravity fitted to 45 deg, rounded to 10 m [V]"}
		{exception "128mm_pak44_2" {why "sky box; gravity not fitted: 45-deg range 904 m vs file 800, range capped at 800 [V]; cap reason [I]"}}
		{exception "75mm_dt_2" {why "range 1/25.9 vs class median 1/30.2: file range 440 vs group 380; speed_lowarc fed 680 (ZiS-3 HE) while the direct file uses 792; Resita HE MV not found [I]"}}
		{exception "75mm_dt_2_elite" {why "same as 75mm_dt_2: file range 440 vs group 380 [I]"}}
		{exception "75mm_type41_2" {why "range 300 = 1/23.4 of 7022 m (1/30 would be 234); floor for a mountain gun or older data [I]"}}
		{exception "75mm_type90_2" {why "sky box"}}
		{exception "76mm_m7_2" {why "range 1/32.7, MV basis 800 not 853 [V]"}}
	}

	; howitzers and heavy guns with direct aim since 2026-11-28 (were adaptive): speed 0.33 x MV, gravity fitted to 45 deg as the barrage group
	{group "howitzer"
		{title "real max range at 45 deg, howitzers and heavy guns (direct aim)"}
		{aim direct}
		{range_scale 0.033333}		; 1/30
		{speed_scale 0.33}
		{gravity fit45}
		{round 10}
		{reference "155mm_m114"}
		; range_light_howitzer and range_grazing_howitzer are direct-aim presets (tank and assault guns): group direct_lowvel
		{uses "range_small_howitzer" "range_medium_howitzer" "range_medium_howitzer_us_vet" "range_heavy_howitzer" "range_heavy_howitzer_us_vet"}
		{members "105mm_l31" "105mm_m2a1" "105mm_m2a1_vet" "105mm_type91" "114mm_bl45" "122mm_m30" "149mm_obice" "149mm_obice_vet"
			 "150mm_sfh18" "150mm_type96" "150mm_type_89" "152mm_bl6" "152mm_d1" "152mm_ml20" "155mm_c17s" "155mm_gpf"
			 "155mm_longtom" "155mm_longtom_vet" "155mm_m114" "155mm_m114_vet" "155mm_m12" "155mm_m12_vet" "170mm_kanone_18" "183mm_bl72"
			 "203mm_gun" "203mm_m115" "203mm_m115_vet" "210mm_gun" "210mm_mrs18" "280mm_gun" "600mm_gun" "88mm_oqfmk2" "88mm_oqfmk2_vet"
			 "m149_40"}
		{note "range 1/30 of the real max range, rounded to 10 m; speed 0.33 x MV (as the barrage group), gravity fitted so the range is reached at 45 deg; a sky box gun gets a lower gravity and reaches its range below 45 deg [V numbers, T in game]"}
		{exception "149mm_obice" {why "sky box: gravity 9.336 (fit45 9.996), range 710 reached at 34.5 deg; range 710 = 1/33 of 23.7 km (group 790) [V values, I reason]"}}
		{exception "149mm_obice_vet" {why "same as 149mm_obice (inherits its values) [V values, I reason]"}}
		{exception "150mm_type_89" {why "sky box: gravity 8.418 (fit45 8.942), range 670 reached at 35.1 deg; range 1/27.0: file range 670 vs group 600"}}
		{exception "155mm_gpf" {why "range 500 = 1/39 of 19.5 km (group 650); 155mm_m12 (same gun) has 650 [I: inconsistent pair or towed-vs-SP balance]"}}
		{exception "155mm_longtom" {why "sky box: gravity 9.781 (fit45 10.617), range 760 reached at 33.5 deg; range capped at 760 (group 770)"}}
		{exception "155mm_longtom_vet" {why "sky box: gravity 9.318 (fit45 10.214), range 790 reached at 32.9 deg"}}
		{exception "155mm_m12" {why "sky box: gravity 8.701 (fit45 9.217), range 650 reached at 35.3 deg"}}
		{exception "155mm_m12_vet" {why "sky box: gravity 8.701 (fit45 9.217), range 650 reached at 35.3 deg"}}
		{exception "170mm_kanone_18" {why "sky box: gravity 11.502 (fit45 12.485), range 760 reached at 33.5 deg; range 760 = 1/39 of 29.6 km (group 990), capped like the Long Tom [I: map-size cap]"}}
		{exception "183mm_bl72" {why "range 1/25.8: file range 600 vs group 520"}}
		{exception "600mm_gun" {why "Karl: range 310 = 1/21 of 4.3 km (group 140); speed 0.33 x 220 m/s, the heavy shell that gives the 4.3 km [I: playable floor]"}}
	}

	; infantry guns in barrage mode, direct aim since 2026-11-28 (were adaptive): speed 1 x MV, gravity fitted to 45 deg
	{group "infantry_gun"
		{title "real max range at 45 deg, infantry guns in barrage mode (direct aim)"}
		{aim direct}
		{range_scale 0.066667}		; 1/15 (survey median 1/16.8; its rule uses 1/15)
		{speed_scale 1}
		{gravity fit45}
		{round 5}
		{reference "75mm_leig18_2"}
		{members "150mm_sig33_2" "150mm_sig33a" "150mm_type38_2" "75mm_leig18_2" "76mm_m43_2" "skoda_75mm_gebirgskanone_2"}
		{note "range 1/15 of the real max range, rounded to 5 m [V numbers]; speed 1 x MV, gravity fitted so the range is reached at 45 deg; one group for all infantry guns [I]"}
		{exception "150mm_sig33_2" {why "file range 280 vs group 315"}}
		{exception "150mm_sig33a" {why "file range 280 vs group 315"}}
		{exception "150mm_type38_2" {why "range 290 = 1/24.8 (a 7.2 km howitzer): file range 290 vs group 480 [I]"}}
		{exception "75mm_leig18_2" {why "range 1/14.2 vs class median 1/16.8"}}
		{exception "skoda_75mm_gebirgskanone_2" {why "copied leIG 18 barrage block: range 250 (real 349 m/s, 7-8.25 km), group 465 [I copy]; speed 349 and gravity 49.6134 by the group rule (owner 2026-11-30, the 54.3 slow-down of one day is taken back)"}}
	}

	; crew mortars on the heavy line: 226.5 m + 12.33 m per real km
	{group "mortar_heavy"
		{title "effective range of crew mortars (curved aim) against an area target, set from the real max range on the heavy-mortar line"}
		{aim curved}
		{range_offset 226.5}
		{range_scale 0.01233}		; 12.33 game m per real km
		{speed 220}
		{gravity 10}
		{round 5}
		{reference "81mm_m1"}
		{members "12cm_sgrw42" "12cm_sgrw42_vet" "3_inch_mortar" "4_2_inch_m2" "4_2_inch_mortar" "60mm_m2" "81mm_m1" "8cm_sgrw34"
			 "8cm_sgrw34_vet" "90mm_type97" "bm37" "bm37_vet" "mortar150" "pm38" "pm38_vet"}
		{note "range 226.5 + 12.33 per real km, speed 220, gravity 10, rounded to 5 m [I: a line fitted to V data]"}
		{exception "3_inch_mortar" {why "fits only with the 2560 m charge [I]"}}
		{exception "60mm_m2" {speed 250} {gravity 6} {why "speed 250 gravity 6, range 245 on the heavy-mortar line [V]"}}
	}

	; the Type 4 Ha-To 30 cm heavy mortar: direct aim since 2026-11-28 (was adaptive, speed 100 gravity 1, in mortar_heavy);
	; since 2026-11-29 on the heavy-mortar line (range) with speed 0.33 x the real muzzle velocity (owner's figures)
	{group "mortar_direct"
		{title "effective range of the Type 4 Ha-To 30 cm heavy mortar against an area target (direct aim), set from the real max range on the heavy-mortar line"}
		{aim direct}
		{range_offset 226.5}
		{range_scale 0.01233}		; 12.33 game m per real km, the heavy-mortar line
		{speed_scale 0.33}		; one third of the real muzzle velocity, as the barrage, howitzer and rocket groups
		{gravity fit45}
		{round 5}
		{reference "t4_30cm"}
		{members "t4_30cm"}
		{note "owner 2026-11-29: real MV 189.3 m/s (621 ft/s), real max range 3000-3145 m; range 226.5 + 12.33 per real km of 3145 m = 265.3, rounded to 265; speed 0.33 x 189.3 = 62.469; gravity fitted so 265 m is reached at 45 deg [I]"}
	}

	; rocket launchers: 204 m + 14.6 m per real km; speed one third of the real muzzle velocity, gravity keeps each weapon's arc
	{group "rocket"
		{title "effective range of rocket launchers against an area target, set from the real max range on the rocket line"}
		{aim direct}
		{range_offset 204}
		{range_scale 0.0146}		; 14.6 game m per real km
		{speed_scale 0.33}		; one third of the real MV, as the barrage group (owner 2026-11-28: rockets felt too fast)
		{gravity arc 100 3}
		{round 5}
		{reference "katusha"}
		{members "380mm_rw61" "380mm_rw61_2" "8cm_wurfgranate_48" "bm31" "bm8" "bm8_48" "calliope" "katusha" "lm" "nebel" "nebel41" "nebel42" "panzerwerfer42" "swg41" "t4_20cm" "t4_20cm_elite" "tulip" "tulip1" "wurfrahmen40"}
		{note "range 204 + 14.6 per real km, rounded to 5 m; speed = 0.33 x the real muzzle velocity (one third, as the barrage group); gravity keeps the arc that speed 100 with gravity 3 flew, so range, launch angle and arc top stay and the flight time is 3 times the real-MV one [I]"}
		{exception "380mm_rw61" {gravity arc 100 1.5} {why "file range 180 vs group 285; arc of speed 100 gravity 1.5"}}
		; nebel42 = the 28/32 cm Nebelwerfer 41 since 2026-11-29 (owner): no exception; real 1925 m / 145 m/s as wurfrahmen40, range 230 (was exception, 21 cm NbW 42 7.85 km, range 250)
		{exception "t4_20cm" {gravity arc 60 1.25} {why "arc of speed 60 gravity 1.25 (the file's old values)"}}
		{exception "t4_20cm_elite" {gravity arc 60 1.25} {why "arc of speed 60 gravity 1.25 (the file's old values)"}}
		{exception "tulip" {gravity arc 200 3} {why "RP-3 rails: range 180 (group 225), arc of speed 200 gravity 3 [V file, I reason]"}}
		{exception "tulip1" {gravity arc 200 3} {why "RP-3 rails: range 180 (group 225), arc of speed 200 gravity 3 [V file, I reason]"}}
	}

	; canister rounds: a per-ammo range in each gun's {parameters "canister"} block (canister build 2026-11-29)
	{group "canister"
		{title "effective range of canister rounds against men, on the small-arms line (real effective canister range)"}
		{aim adaptive}
		{ammo "canister"}
		{range_offset 45}		; the small_arms line through smg 70 (real 150 m) and carbine 95 (real 300 m): 45 + real / 6
		{range_scale 0.166667}		; 1/6
		{reference "37mm_m3"}
		{note "game range = 45 + real effective canister range / 6: canister is a short-range load against men like small arms, so it sits on their line; no rounding, never above the line. Real: 37 mm M2 200 m, 45 mm Shch-240 250 m, 76 mm Shch-350 300 m (robz-weapon-scales-real.tsv) -> 78.3, 86.7, 95 m. The carrier's rings end at this range (notes/robz-canister-study.md, Built 2026-11-29) [I, T in game]"}
	}

	; shrapnel rounds: the depth of the burst zone of a time-fuzed round; sets no range (shrapnel build 2026-11-29, owner S5 "sure")
	{group "shrapnel"
		{title "depth of the lethal zone past the burst point of shrapnel rounds, on the small-arms line (real lethal depth)"}
		{aim zone}			; a depth only: no {range}, no macro, no members
		{ammo "shrapnel"}
		{range_offset 45}		; the canister line: 45 + real / 6
		{range_scale 0.166667}		; 1/6
		{note "zone depth Z = 45 + real lethal depth past the burst / 6 (field guns 275 m = 300 yd -> 90.8 m; heavy guns 365 m = 400 yd -> 105.8 m, en.wikipedia Shrapnel shell). The round keeps the gun's own HE range R in its parameters shrapnel block; the burst point is R - Z, so the zone ends at R and no range is raised (notes/robz-shrapnel-design.md 4.2) [I, T in game]"}
	}

	; ---------------------------------------------------------------- preset groups (fixed game ranges, no macro)

	{group "direct_hv"
		{title "effective direct fire range against armour, high-velocity guns (a preset tier, about 1/8 of the real effective range)"}
		{aim preset}
		{tier "minimum" 170 "range_minimum"}
		{tier "short" 190 "range_short"}
		{tier "medium" 200 "range_medium"}
		{tier "long" 230 "range_long"}
		{tier "maximum" 250 "range_maximum"}
		{members "100mm_d10c" "100mm_d10c_vet" "105mm_k18" "105mm_type6" "122mm_a19s" "122mm_a19s_vet" "122mm_d25" "122mm_d25_elite"
			 "122mm_d25_vet" "128mm_kwk44" "128mm_l61" "128mm_pak44" "128mm_pak44_vet" "25mm_1934" "25mm_sa35" "28mm_spzb41" "37mm_hori"
			 "37mm_kwk36" "37mm_kwk38t" "37mm_l40" "37mm_m3" "37mm_m5" "37mm_m6" "37mm_pak35" "37mm_pak36" "37mm_type38" "40mm_41m"
			 "40mm_42m" "40mm_oqf2pdr" "40mm_oqf2pdr_at" "40mm_oqf2pdr_lj" "45mm_20k" "45mm_20k_at" "45mm_20k_vet" "45mm_m42" "45mm_m42_vet" "47mm_m47_32"
			 "47mm_m47_40" "47mm_type1" "50mm_kwk38" "50mm_kwk39" "50mm_pak38" "50mm_pak38_elite" "50mm_pak38_vet" "57mm_m1" "57mm_oqf"
			 "57mm_oqf_at" "57mm_type2" "57mm_type97" "57mm_zis2" "57mm_zis2_vet" "57mm_zis4" "75mm_41m_vet" "75mm_43m" "75mm_43m_vet" "75mm_dt"
			 "75mm_dt_elite" "75mm_kwk40" "75mm_kwk40(l48)" "75mm_kwk40(l48)_vet" "75mm_kwk40_vet" "75mm_kwk42" "75mm_kwk42_ace"
			 "75mm_kwk42_veteran" "75mm_m1897a4" "75mm_m3" "75mm_m75_18" "75mm_m75_27" "75mm_m75_32" "75mm_m75_34" "75mm_mk5" "75mm_pak39"
			 "75mm_pak39_vet" "75mm_pak40" "75mm_pak40_vet" "75mm_stuk40" "75mm_stuk40_ace" "75mm_stuk40_l43" "75mm_stuk40_vet"
			 "75mm_stuk42" "75mm_stuk42_vet" "75mm_type3" "75mm_type5" "75mm_type5_elite" "75mm_type5a" "75mm_type90" "76mm_f32" "76mm_f34"
			 "76mm_f34_vet" "76mm_l11" "76mm_m1a2" "76mm_m1a2_fury" "76mm_m1a2_vet" "76mm_m5" "76mm_m7" "76mm_mk4" "76mm_mk4_2"
			 "76mm_mk4_2elite" "76mm_mk4_elite" "76mm_mk4_vet" "76mm_zis3" "76mm_zis3_vet" "76mm_zis5_vet" "77mm_hv" "77mm_hv_elite"
			 "85mm_52k" "85mm_52k_vet" "85mm_d5s_vet" "85mm_d5t_vet" "85mm_zis53" "85mm_zis53_elite" "85mm_zis53_vet" "88mm_flak18"
			 "88mm_flak36" "88mm_flak36_vet" "88mm_flak37" "88mm_kwk36" "88mm_kwk36_ace" "88mm_kwk36_veteran" "88mm_kwk43" "88mm_kwk43_ace"
			 "88mm_kwk43_vet" "88mm_pak43" "88mm_pak43_vet" "88mm_pak43_vet_at" "88mm_type99" "90mm_m15" "90mm_m15_ace" "90mm_m3"
			 "90mm_m3_m36" "90mm_m3_m36_vet" "90mm_m3_vet" "90mm_m90_53" "90mm_m90_53_vet" "93mm_vickers" "np_76mm_f22"}
		; 40mm_oqf2pdr_lj (Littlejohn 2-pdr, rounds audit 2026-11-29): tier minimum 170 as the plain 2-pdr (1/8 of 1400 m real effective);
		; speed = real APSV Mk II MV 1189 m/s; the calibre x MV fit would give 190, too long for a 1400 m gun [V numbers, I reason]
		{note "tiers 170-250 by calibre and MV, +10 veteran, +20 elite; speed = the AP muzzle velocity; gravity per round = speed^2 / (9.82 x R45), R45 = real max range x 0.125 (250 game m = 2000 real m), capped at 1466 m (the Brummbar 45 deg range before), raised where the gun elevation limit would block the aimed range (directgrav 2026-12-05, notes/robz-weapon-scales.md) [I, T]"}	; 2026-12-05 directgrav: note was gravity 1.5 [I]
		{exception "28mm_spzb41" {why "squeeze-bore 1400 m/s: range_minimum 150 [V]; the calibre x MV fit overshoots (tier 190)"}}
		{exception "47mm_m47_32" {why "speed scale 1.43 vs class median 1.00"}}
		{exception "57mm_type97" {why "speed 355 = the real low-velocity 57 mm [V]; range 180, a range_minimum tier inside the HV group"}}
		{exception "57mm_type2" {why "2026-11-29 rounds-axis: mod copy of base 57mm_type1 (pak57, experimental Type 2 57 mm AT gun); no real MV or range found [web]; file keeps the base range_short 190 and speed 900; the tier rule with the Type 1 47 mm MV 830 [V web] gives 190 [I]"}}
		{exception "90mm_m90_53_vet" {why "speed scale 1.18 vs class median 1.00"}}
	}

	{group "aa_autocannon"
		{title "effective range against ground and low air targets, AA guns and autocannons (a preset tier)"}
		{aim preset}
		{tier "zenite" 160 "range_zenite"}
		{tier "zenite long" 170 "range_zenite_long"}
		{tier "zenite high velocity" 180 "range_zenite_hv"}
		{tier "autocannon" 110 "range_autocannon"}
		{members "12mm_vickers50" "15mm_besa" "20mm_breda_m35" "20mm_fka_wz" "20mm_flak38" "20mm_flak38_x4" "20mm_kwk30"
			 "20mm_kwk38(l55)" "20mm_m35" "20mm_oerlikon" "20mm_s18_100" "20mm_scotti" "20mm_scotti_x4" "20mm_solothurn" "20mm_tns"
			 "20mm_type2" "30mm_mk103x2" "37mm_61-k" "37mm_bofors" "37mm_flak43" "37mm_flak_36" "37mm_m1a2" "40mm_bofors" "40mm_bofors_36m"
			 "40mm_m19"}
		{note "tiers 110-180 by the preset macro; gravity 1.5 [V]"}
		{exception "20mm_s18_100" {why "file range 130 vs group 160"}}
	}

	{group "direct_lowvel"
		{title "effective direct fire range of low-velocity guns and direct-aim howitzer files (a preset tier)"}
		{aim preset}
		{tier "light howitzer" 180 "range_light_howitzer"}
		{tier "grazing howitzer" 200 "range_grazing_howitzer"}
		{tier "short 105-150 mm" 190}
		{tier "heavy or long" 210}
		{members "105mm_40_43m" "105mm_l31_2" "105mm_m2a1_2" "105mm_m2a1_2_vet" "105mm_m4a3" "105mm_stuh42" "105mm_stuh42_vet"
			 "105mm_type91_2" "114mm_bl45_2" "120mm_type97" "122mm_m30_2" "122mm_m30s" "150mm_sfh18_2" "150mm_sig33" "150mm_sig33a_2"
			 "150mm_sig33b" "150mm_stuh43" "150mm_type38" "150mm_type96_2" "150mm_type_89_2" "152mm_bl6_2" "152mm_d1_2" "152mm_m10t"
			 "152mm_ml20_2" "152mm_ml20a" "152mm_ml20a_vet" "155mm_longtom_2" "155mm_longtom_2_vet" "155mm_m114_2" "155mm_m114_2_vet"
			 "155mm_m12_2" "155mm_m12_2_vet" "170mm_kanone_18_2" "183mm_bl72_2" "203mm_gun_2" "203mm_m115_2" "203mm_m115_2_vet"
			 "210mm_mrs18_2" "280mm_gun_2" "75mm_41m" "75mm_kwk37" "75mm_kwk37_2" "75mm_leig18" "75mm_m2" "75mm_m2a" "75mm_stuk37"
			 "75mm_type41" "75mm_type99" "76mm_1909" "76mm_kt26" "76mm_m43" "76mm_qf13" "76mm_qf3" "88mm_oqfmk2_2" "88mm_oqfmk2_2_vet"
			 "95mm_oqf" "qf45"}
		{note "tiers 180-210; gravity per round = speed^2 / (9.82 x R45), R45 = real max range x 0.125 (250 game m = 2000 real m), capped at 1466 m (the Brummbar 45 deg range before), raised where the gun elevation limit would block the aimed range (directgrav 2026-12-05, notes/robz-weapon-scales.md) [I, T]"}	; 2026-12-05 directgrav: note was gravity 4 [I]
		{exception "105mm_stuh42" {why "base speed 390 vs HE 470: fg speed 470 = real [V]; 390 is the HEAT base [I]"}}
		{exception "105mm_stuh42_vet" {why "same as 105mm_stuh42"}}
		{exception "120mm_type97" {why "gravity 6 [V]"}}
		{exception "150mm_type_89_2" {why "direct speed 875 vs real 735 [I typo or other source]"}}
		{exception "280mm_gun_2" {why "direct speed 420 vs real 356, file range 210 vs group 190 [I copy of the adaptive file value]"}}
		{exception "75mm_leig18" {why "direct speed 380 vs real 221 (charge 5) [I copy from 75mm_m2]"}}
		{exception "76mm_1909" {why "gravity 1 [V]"}}
		{exception "76mm_qf3" {why "direct speed 210 vs real 180 (sources 180-210) [W disagree]"}}
		{exception "88mm_oqfmk2_2_vet" {why "file range 180 vs group 210"}}
		{exception "95mm_oqf" {why "gravity 8 [V]"}}
		{exception "qf45" {why "BT-42 4.5in: speed 370 vs real 308 [I copy]"}}
	}

	{group "mortar_light"
		{title "effective range of light mortars and grenade-launcher items (a preset band)"}
		{aim preset}
		{tier "crew light mortar (speed 220, gravity 6)" 130}
		{tier "light items (speed 75)" 100 150}
		{members "290mm_mortar" "2inch_mk_ii" "5cm_grw36" "5cm_type89" "brixia45" "brixia45_m35" "mortar_legrw_36" "mortar_mkvii"
			 "type89_grenadelauncher" "werfer42"}
		{note "band 100-150 m, crew mortars 130 (speed 220, gravity 6), items speed 75 [V values, I band]"}
		{exception "290mm_mortar" {why "file range 80 vs group 130"}}
		{exception "5cm_type89" {why "speed 75 gravity 6 gives 96 m at 45 deg < file range 110 [V numbers; I unreachable]"}}
		{exception "brixia45" {why "file range 150 vs group 130"}}
		{exception "brixia45_m35" {why "speed 75 gravity 6: 96 m at 45 deg < file range 100 [V numbers]"}}
		{exception "type89_grenadelauncher" {why "45-deg range 96 m < file range 110"}}
	}

	{group "small_arms"
		{title "effective range against the typical target (a man, for an MG an area target), small arms by class (a preset tier)"}
		{aim preset}
		{tier "pistol" 55}
		{tier "smg" 70}
		{tier "assault rifle" 90}
		{tier "carbine" 95}
		{tier "rifle" 100}
		{tier "automatic rifle" 120}
		{tier "AT rifle" 120}
		{tier "LMG" 130}
		{tier "sniper" 140}
		{tier "mounted MG" 150}
		{members "12,7mm_dshk" "bar" "bar_rifle" "beam_rifle" "beretta_m1934" "besa" "besa_mount" "besa_optic" "bodeo_m1889" "boyes"
			 "breda" "breda_30" "breda_37" "breda_37_x2" "breda_38" "breda_38_optic" "breda_38_x2" "breda_safat88" "bren" "bren_mount"
			 "browning" "browning_an_m2" "browning_m19" "browning_m1919a4" "browning_m19_hull" "browning_m19_mount" "browning_m19_optic"
			 "browning_m19a6" "browning_m2hb" "carcano_m91" "carcano_m91_scoped" "colt" "danuvia_39m" "danuvia_43m" "de_lisle" "dp" "ds"
			 "ds_mount" "dshk" "dt" "dt_mount" "dt_optic" "em2" "em2_vet" "em3" "em3_vet" "feg_35m" "feg_43m" "fg42" "fg42_rifle" "fg42_sc"
			 "fiat_14" "fiat_65" "fnab_m1943" "frommer_37m" "g41" "g41b" "g43" "g43_scope" "garand" "gebauer" "gebauer_optic" "glisenti"
			 "hdm" "hotchkiss1914" "hotchkiss1914t" "hotchkiss1914t_pol" "hotchkiss_132" "johnson" "johnson_m1941" "johnson_m1941_rifle"
			 "kampfpistole_z" "lewis_gun" "lsm26" "luger" "m1903" "m1903_vet" "m1903a4" "m1903a4_vet" "m1_carbine" "m1a1_carbine"
			 "m2_carbine" "m38_carcano" "m3_carbine" "m3a" "m50reising" "m9138_carcano" "m91_carcano" "mab_38a" "mannlicher_m1895" "mauzer"
			 "mauzer_s" "mauzer_s_vet" "mauzer_vet" "maxim" "maxim_inv" "maxim_mount" "maxim_quad" "mg13" "mg13_x2" "mg34"
			 "mg34_mount_optic" "mg34_optic" "mg34_stan" "mg34_x2" "mg37" "mg42" "mg42_120" "mg42_inf" "mg42_inf_250" "mg42_mount_optic"
			 "mg42_mount_optic_vet" "mg42_optic" "mkb42" "mosin" "mosin_fin" "mosin_fin_vet" "mosin_s" "mosin_s_elite" "mosin_s_fin"
			 "mosin_s_vet" "mosin_vet" "mp28" "mp28_50" "mp3008" "mp38" "mp40" "mp41" "mp43" "nagan" "nagan_pb" "nambu" "orita" "owen_gun"
			 "ppd40" "pps43" "ppsh" "ppsh41" "ptrd" "ptrs" "pzb39" "reibel" "reibel_optic" "rus_maxim_1910_30" "scottix" "sg44"
			 "sg44_scope" "sg44b" "sg_43" "sg_43_mount" "sks" "solothurn_31m" "sten" "sten_mk2" "sten_v" "sten_v_silencer"
			 "steyer_pistol_1912" "suomi_m31" "suomi_m31r" "svt40" "svt40_s" "svt40_s_vet" "thompson" "thompson_30" "thompson_50" "tt"
			 "type100_44" "type100_44_bayonet" "type100smg" "type100smg_bayonet" "type11_mg" "type1hmg" "type2rifle" "type2rifle_vet"
			 "type2smg" "type38rifle" "type38rifle_bayonet" "type38rifle_bayonet_vet" "type38rifle_vet" "type44_carbine" "type92_hmg"
			 "type96_mg" "type96_mg_bayonet" "type97_mg" "type97_mg_optic" "type97sniper" "type99_mg" "type99_mg_scoped" "type99lmg"
			 "type99rifle" "type99rifle_bayonet" "type99rifle_bayonet_vet" "type99rifle_vet" "type99sniper" "type_4_rifle"
			 "type_97_antitank" "valter" "vickers_k" "vickers_mgun" "vickers_mki" "vickers_mkiv" "vsg" "webley" "welrod" "zb24_s" "zb30"
			 "zb53" "zb_24rifle" "zb_30lmg" "zb_vz26"}
		{note "class ranges 55-150 m [V]"}
		{exception "beam_rifle" {why "file range 100 vs group 90"}}
		{exception "boyes" {why "speed 884 = W Mk II; 747 = W Mk I (speed scale 1.18 vs class median 1.00) [W disagree]"}}
		{exception "colt" {why "speed scale 0.99 vs class median 0.73"}}
		{exception "luger" {why "speed 250 from pistol.pattern vs real 335-420 [V]"}}
		{exception "m3_carbine" {why "file range 50 vs group 95"}}
		{exception "nagan" {why "speed 250 from pistol.pattern vs real 335-420 [V]"}}
		{exception "sg44" {why "file range 100 vs group 90"}}
		{exception "sg44_scope" {why "file range 120 vs group 90"}}
		{exception "sg44b" {why "file range 120 vs group 90"}}
		{exception "tt" {why "speed 250 from pistol.pattern (real 420), speed scale 0.60 vs class median 0.73 [V]"}}
	}

	{group "at_launcher"
		{title "effective range against a tank, AT launchers (a preset tier)"}
		{aim preset}
		{tier "panzerfaust 30" 30}
		{tier "panzerfaust 45" 45}
		{tier "panzerfaust 60" 60}
		{tier "launcher" 75}
		{tier "launcher or recoilless (cap)" 90}
		{members "bazooka" "bazooka_m9" "doublebazooka" "faustpatrone_30" "m18recoilless" "panzerfaust" "panzerfaust_30" "panzerfaust_60" "panzershreck" "piatrocket" "raketenwerfer43" "type_4at"}
		{note "panzerfaust 30/45/60, launchers 75, 90 the cap; speed = the real muzzle velocity, gravity scaled by (new speed / old speed)^2 so the arc stays [I]"}
	}

	{group "grenade"
		{title "effective throw or launch range of grenades (per item)"}
		{aim preset}
		{tier "thrown (per item)" 6 30}
		{tier "smoke" 22 32}
		{tier "rifle grenade" 95}
		{members "breda35.grenade" "breda42at.grenade" "ccm34smoke.grenade" "em3_mark1" "f1.grenade" "garand_grenade"
			 "hungarian_36m.grenade" "hungarian_42m.grenade" "k98_gewehrgranat" "m15_smoke.grenade" "m24.grenade" "m39.grenade"
			 "m61.grenade" "mk1.grenade" "n73at.grenade" "n77_smoke.grenade" "oto_mod35.grenade" "pwm1.grenade" "rpg40.grenade"
			 "rpg43.grenade" "smoke.grenade" "type97.grenade" "type99.grenade" "type99at.grenade" "type99rifle_at"
			 "type99rifle_he"}
		{note "thrown 6-30 m per item, smoke 22-32, rifle grenades 95 [V]"}
	}

	{group "flame"
		{title "effective fire range of flamethrowers"}
		{aim preset}
		{tier "portable" 35 40}
		{tier "vehicle" 70 75}
		{members "flame_thrower" "flame_thrower_g" "flame_thrower_ssd" "flame_thrower_tank" "flame_thrower_tank_ita" "flamer_t_ger"
			 "flamer_t_ger2" "flamer_t_ks_25" "flamer_t_rus" "flamer_t_uk" "flamer_t_us" "flammenwerfer_14" "l335f_flame" "roks-2" "roks-3"
			 "ronson_flamethrower"}
		{note "portable 35-40 m, vehicle 70-75 m [V values; real ranges W]"}
	}
}

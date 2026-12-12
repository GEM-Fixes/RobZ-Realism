; ====================================================================================================================
; robz_smoke_launchers.inc - historical vehicle smoke launchers: patterns, the launcher scale, the fit list (RobZ 1.31.0, AS64)
; ====================================================================================================================
; 2026-12-05 owner: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games scripts for scale and setup. Then add them. 
;   Japan for instance had long range smokes"; then "Adapt a scale for the smoke launchers. Add bones as needed"
; Job "launchers" 2026-12-05. Included by entity.set right after vehicle.inc (it expands the define robz_asv of vehicle.inc
;   and must come before tank.inc). Replaces the 4 old defines of vehicle.inc (smoke_launcher_3_sides, _ger_turret,
;   _ger_hull, _usa_turret, retired there) and every old launcher call in tank.inc, new/tank_sounds.inc and
;   new/tank_sounds_year.inc. Research: plan/reports/smoke/reports/WW2 vehicle smoke dischargers.md (tools repo).
; Notes: notes/robz-smoke-launchers.md (scale table, fit list, sources), notes/robz-script-alerts.md, BALANCE.md 0zzzzv.
; All of it [T]: not run in game.
;
; THE LAUNCHER SCALE (game m from the real range of the device; 20 game units = 1 m)
;   real <= 30 m          game = real                     (hand throw, 1 to 1, as the mod grenades: smoke 22-32 m)
;   30 < real <= 110 m    game = 30 + (real - 30) / 3       (knee 1 at 30 m)
;   real > 110 m          game = 56.7 + (real - 110) / 5   (knee 2 at 110 m, the 2-inch bomb thrower)
;   cap: never above the light mortar of the same army (mod: crew light mortars 130 m, Type 89 discharger 110 m)
;   checks: rifle grenade real 250 -> 84.7 (mod 95); 2-inch mortar real 460 -> 126.7 (mod 130); leGrW 36 real 520 -> 138.7
;   (mod 130): the line runs under the mod rifle grenade and onto the light mortar band, no jump.
;   device                         real m      game m   speed m/s   elevation   launch height
;   4-inch discharger (GB)         35 [E]      32       17.1        45          2.5 m
;   Nahverteidigungswaffe (DE)     40 [E]      33       17.6        50          2.5 m
;   Nebelwurfgeraet cups (DE)      45 [E]      35       17.9        45          2.5 m
;   cups on side bones (DE)        45 [E]      35       17.7        45.5        3.3 m
;   cups on StuG front (DE)        45 [E]      35       18          45          2.25 m
;   2-inch thrower / M3 (GB, US)   110 [H]     57       23.1        45          2.5 m
;   Type 99 candle mount (JP)      280 [H]     91       29.5        45          2.5 m
;   rear drop (DE, HU, IT, SU)     0 [H]       0        8           15 (back)   1.5 m: lands about 6 m behind the body bone
;   Ballistics: vacuum, g 9.81 [I] (the engine drag of the thrown candle is not known). Gravity, blast and the smoke cloud
;   (grenade.inc block smoke_launcher_grenade: 1 s fuze after landing, cloud 7.5 m then 15 m, about 90 s) are not changed.
;   Japanese candle: 4.4 s flight + the 1 s fuze = smoke 5.4 s after launch (real 4-5 s), so the old grenade is used.
;
; HOW IT WORKS: each pattern is a define with one {on "smoke_launcher" overload} handler (the panel button
;   interface/action/smoke_launcher.set). Charges: tags smoke1_launched .. smokeN_launched, one at a time, never refilled
;   (as the old defines). Reload between shots: tag smoke_reloading. Both are read by robz_asv (auto smoke).
;   Bones: turret, body, and smoke_launcher_left / _right where the model has them. A missing bone CANNOT be detected in
;   script: the spawn just does nothing or starts at the model origin [I]; the fit list was checked against the models.
; Tags only (no flags). Alerts: one per define, robz_<pattern>_foreign_counter (notes/robz-script-alerts.md).
; 2026-12-05 owner: "why is this dead, I thought we made this button from the gear key?" and "Yes" (move the launcher messages to keys).
;   Job fortbtn: every launcher message is now a localization key component/robz_sl_* (localization/dlg_ingame/mod/
;   component.inc); damage_report reads its text as a key (ui_damage_report.cpp:168), a plain text only showed because a
;   missing key comes back as itself. Texts unchanged (each changed line says what it was). 152 lines, 94 keys; the
;   no auto smoke line uses the existing key component/robz_asv_no_launcher (same text). No logic change, no new alert.
; --------------------------------------------------------------------------------------------------------------------

; --------------------------------------------------------------------------------------------------------------------
; PATTERNS
; --------------------------------------------------------------------------------------------------------------------
; ---- robz_smoke_ger_rack: German NKAV rear rack: 5 candles dropped one at a time behind the hull
;   shots 5, no reload; real range drop 0 m [H]; game 0 m; Sept 1938 to Apr 1942 factory fit (M-H)
;   e.g. ("robz_smoke_ger_rack")
(define "robz_smoke_ger_rack"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke6_launched" {con "ROBZ-ALERT robz_ger_rack_foreign_counter: counter tag smoke6_launched is set on a 5-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_ger_rack"}}	; ALERT robz_ger_rack_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke5_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke4_launched"
			{tags add "smoke5_launched"}
			{tags remove "smoke4_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_5_of_5"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (5 of 5)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
			else tagged "smoke3_launched"
			{tags add "smoke4_launched"}
			{tags remove "smoke3_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_4_of_5"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (4 of 5)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
			else tagged "smoke2_launched"
			{tags add "smoke3_launched"}
			{tags remove "smoke2_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_3_of_5"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (3 of 5)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_2_of_5"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (2 of 5)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_1_of_5"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (1 of 5)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
		}
	}
	("robz_asv" last(smoke5_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_hun_rack: Hungarian Turan rear bins: 5 candles dropped one at a time
;   shots 5, no reload; real range drop 0 m [H]; wall 20 x 40 x 80 m real; game 0 m; Turan I 1942 on (M); Turan II probable (L)
;   e.g. ("robz_smoke_hun_rack")
(define "robz_smoke_hun_rack"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke6_launched" {con "ROBZ-ALERT robz_hun_rack_foreign_counter: counter tag smoke6_launched is set on a 5-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_hun_rack"}}	; ALERT robz_hun_rack_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke5_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke4_launched"
			{tags add "smoke5_launched"}
			{tags remove "smoke4_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_5_of_5"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (5 of 5)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
			else tagged "smoke3_launched"
			{tags add "smoke4_launched"}
			{tags remove "smoke3_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_4_of_5"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (4 of 5)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
			else tagged "smoke2_launched"
			{tags add "smoke3_launched"}
			{tags remove "smoke2_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_3_of_5"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (3 of 5)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_2_of_5"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (2 of 5)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_1_of_5"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (1 of 5)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
		}
	}
	("robz_asv" last(smoke5_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_ita_box: Italian rear smoke box: candles dropped behind (count not sourced, 4 [E])
;   shots 4, no reload; real range drop 0 m [I]; game 0 m; M15/42 and M42 hulls from 1943 (M)
;   e.g. ("robz_smoke_ita_box")
(define "robz_smoke_ita_box"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke5_launched" {con "ROBZ-ALERT robz_ita_box_foreign_counter: counter tag smoke5_launched is set on a 4-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_ita_box"}}	; ALERT robz_ita_box_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke4_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke3_launched"
			{tags add "smoke4_launched"}
			{tags remove "smoke3_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_4_of_4"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (4 of 4)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
			else tagged "smoke2_launched"
			{tags add "smoke3_launched"}
			{tags remove "smoke2_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_3_of_4"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (3 of 4)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_2_of_4"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (2 of 4)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_drop_1_of_4"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle dropped (1 of 4)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
		}
	}
	("robz_asv" last(smoke4_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_sov_mdsh: Soviet two MDSh canisters on the rear: each press lights one, a trail of 10 drops 5 s apart while the tank moves
;   shots 2, no reload; real range trail 0 m; real 9-11 min a canister, 500-600 m of smoke for the pair [H]; game 0 m; T-34 Factory 183 holder from Jan 1944, not all tanks (H device, L-M spread)
;   e.g. ("robz_smoke_sov_mdsh")
(define "robz_smoke_sov_mdsh"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke3_launched" {con "ROBZ-ALERT robz_sov_mdsh_foreign_counter: counter tag smoke3_launched is set on a 2-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_sov_mdsh"}}	; ALERT robz_sov_mdsh_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke2_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_canister_2_of_2"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke canister lit (2 of 2)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
			{delay 5 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 10 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 15 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 20 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 25 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 30 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 35 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 40 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 45 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_canister_1_of_2"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke canister lit (1 of 2)"
			{spawn "robz_smoke_launch_rear_drop" "body" x}
			{delay 5 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 10 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 15 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 20 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 25 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 30 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 35 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 40 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
			{delay 45 {if not tagged "destroyed" {spawn "robz_smoke_launch_rear_drop" "body" x}}}
		}
	}
	("robz_asv" last(smoke2_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_ger_cups: German Nebelwurfgeraet: 6 cups, 3 per turret side, fired one at a time, fanned forward and outward, no reload
;   shots 6, no reload; real range 45 m [E] (no source; 30-60 m estimate); game 35 m; Oct 1942 to June/July 1943 (M)
;   e.g. ("robz_smoke_ger_cups")
(define "robz_smoke_ger_cups"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke7_launched" {con "ROBZ-ALERT robz_ger_cups_foreign_counter: counter tag smoke7_launched is set on a 6-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_ger_cups"}}	; ALERT robz_ger_cups_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke6_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke5_launched"
			{tags add "smoke6_launched"}
			{tags remove "smoke5_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_6_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (6 of 6)"
			{spawn "robz_smoke_launch_ger_cup_l3" "turret" x}
			else tagged "smoke4_launched"
			{tags add "smoke5_launched"}
			{tags remove "smoke4_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_5_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (5 of 6)"
			{spawn "robz_smoke_launch_ger_cup_r3" "turret" x}
			else tagged "smoke3_launched"
			{tags add "smoke4_launched"}
			{tags remove "smoke3_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_4_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (4 of 6)"
			{spawn "robz_smoke_launch_ger_cup_l2" "turret" x}
			else tagged "smoke2_launched"
			{tags add "smoke3_launched"}
			{tags remove "smoke2_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_3_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (3 of 6)"
			{spawn "robz_smoke_launch_ger_cup_r2" "turret" x}
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_2_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (2 of 6)"
			{spawn "robz_smoke_launch_ger_cup_l1" "turret" x}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_1_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (1 of 6)"
			{spawn "robz_smoke_launch_ger_cup_r1" "turret" x}
		}
	}
	("robz_asv" last(smoke6_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_ger_cups_sides: German Nebelwurfgeraet on models with side launcher bones (smoke_launcher_left / _right): the corrected 3_sides
;   shots 6, no reload; real range 45 m [E]; game 35 m; as ger_cups; Puma Sept 1943 to Sept 1944 (L/M)
;   e.g. ("robz_smoke_ger_cups_sides")
(define "robz_smoke_ger_cups_sides"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke7_launched" {con "ROBZ-ALERT robz_ger_cups_sides_foreign_counter: counter tag smoke7_launched is set on a 6-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_ger_cups_sides"}}	; ALERT robz_ger_cups_sides_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke6_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke5_launched"
			{tags add "smoke6_launched"}
			{tags remove "smoke5_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_6_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (6 of 6)"
			{spawn "robz_smoke_launch_ger_cupside_l3" "smoke_launcher_left" x}
			else tagged "smoke4_launched"
			{tags add "smoke5_launched"}
			{tags remove "smoke4_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_5_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (5 of 6)"
			{spawn "robz_smoke_launch_ger_cupside_r3" "smoke_launcher_right" x}
			else tagged "smoke3_launched"
			{tags add "smoke4_launched"}
			{tags remove "smoke3_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_4_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (4 of 6)"
			{spawn "robz_smoke_launch_ger_cupside_l2" "smoke_launcher_left" x}
			else tagged "smoke2_launched"
			{tags add "smoke3_launched"}
			{tags remove "smoke2_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_3_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (3 of 6)"
			{spawn "robz_smoke_launch_ger_cupside_r2" "smoke_launcher_right" x}
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_2_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (2 of 6)"
			{spawn "robz_smoke_launch_ger_cupside_l1" "smoke_launcher_left" x}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_1_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (1 of 6)"
			{spawn "robz_smoke_launch_ger_cupside_r1" "smoke_launcher_right" x}
		}
	}
	("robz_asv" last(smoke6_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_ger_cups_hull: German Nebelwurfgeraet on the superstructure front (StuG III G): 6 cups from the body bone
;   shots 6, no reload; real range 45 m [E]; game 35 m; Feb to May 1943 (L/M)
;   e.g. ("robz_smoke_ger_cups_hull")
(define "robz_smoke_ger_cups_hull"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke7_launched" {con "ROBZ-ALERT robz_ger_cups_hull_foreign_counter: counter tag smoke7_launched is set on a 6-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_ger_cups_hull"}}	; ALERT robz_ger_cups_hull_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke6_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke5_launched"
			{tags add "smoke6_launched"}
			{tags remove "smoke5_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_6_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (6 of 6)"
			{spawn "robz_smoke_launch_ger_cuphull_l3" "body" x}
			else tagged "smoke4_launched"
			{tags add "smoke5_launched"}
			{tags remove "smoke4_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_5_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (5 of 6)"
			{spawn "robz_smoke_launch_ger_cuphull_r3" "body" x}
			else tagged "smoke3_launched"
			{tags add "smoke4_launched"}
			{tags remove "smoke3_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_4_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (4 of 6)"
			{spawn "robz_smoke_launch_ger_cuphull_l2" "body" x}
			else tagged "smoke2_launched"
			{tags add "smoke3_launched"}
			{tags remove "smoke2_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_3_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (3 of 6)"
			{spawn "robz_smoke_launch_ger_cuphull_r2" "body" x}
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_2_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (2 of 6)"
			{spawn "robz_smoke_launch_ger_cuphull_l1" "body" x}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_1_of_6"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (1 of 6)"
			{spawn "robz_smoke_launch_ger_cuphull_r1" "body" x}
		}
	}
	("robz_asv" last(smoke6_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_ger_nvw: German Nahverteidigungswaffe: roof, 360 deg, loaded under armour; the corrected ger_turret
;   shots 10, reload 4 s between shots (tag smoke_reloading) [E]; real range 40 m [E] (no source; tens of m); game 33 m; from Mar 1944 (M)
;   e.g. ("robz_smoke_ger_nvw")
(define "robz_smoke_ger_nvw"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke11_launched" {con "ROBZ-ALERT robz_ger_nvw_foreign_counter: counter tag smoke11_launched is set on a 10-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_ger_nvw"}}	; ALERT robz_ger_nvw_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke_reloading"
			{damage_report "smoke_launcher" "component/robz_sl_reloading"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke reloading..."
			else tagged "smoke10_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke9_launched"
			{tags add "smoke10_launched"}
			{tags remove "smoke9_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_10_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (10 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvw_0" "turret" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvw_1" "turret" x}
				else
				{spawn "robz_smoke_launch_ger_nvw_2" "turret" x}
			}
			else tagged "smoke8_launched"
			{tags add "smoke9_launched"}
			{tags remove "smoke8_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_9_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (9 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvw_0" "turret" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvw_1" "turret" x}
				else
				{spawn "robz_smoke_launch_ger_nvw_2" "turret" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke7_launched"
			{tags add "smoke8_launched"}
			{tags remove "smoke7_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_8_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (8 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvw_0" "turret" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvw_1" "turret" x}
				else
				{spawn "robz_smoke_launch_ger_nvw_2" "turret" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke6_launched"
			{tags add "smoke7_launched"}
			{tags remove "smoke6_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_7_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (7 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvw_0" "turret" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvw_1" "turret" x}
				else
				{spawn "robz_smoke_launch_ger_nvw_2" "turret" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke5_launched"
			{tags add "smoke6_launched"}
			{tags remove "smoke5_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_6_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (6 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvw_0" "turret" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvw_1" "turret" x}
				else
				{spawn "robz_smoke_launch_ger_nvw_2" "turret" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke4_launched"
			{tags add "smoke5_launched"}
			{tags remove "smoke4_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_5_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (5 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvw_0" "turret" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvw_1" "turret" x}
				else
				{spawn "robz_smoke_launch_ger_nvw_2" "turret" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke3_launched"
			{tags add "smoke4_launched"}
			{tags remove "smoke3_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_4_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (4 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvw_0" "turret" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvw_1" "turret" x}
				else
				{spawn "robz_smoke_launch_ger_nvw_2" "turret" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke2_launched"
			{tags add "smoke3_launched"}
			{tags remove "smoke2_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_3_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (3 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvw_0" "turret" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvw_1" "turret" x}
				else
				{spawn "robz_smoke_launch_ger_nvw_2" "turret" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_2_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (2 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvw_0" "turret" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvw_1" "turret" x}
				else
				{spawn "robz_smoke_launch_ger_nvw_2" "turret" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_1_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (1 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvw_0" "turret" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvw_1" "turret" x}
				else
				{spawn "robz_smoke_launch_ger_nvw_2" "turret" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
		}
	}
	("robz_asv" last(smoke10_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_ger_nvw_hull: German Nahverteidigungswaffe on a casemate roof (body bone); the corrected ger_hull
;   shots 10, reload 4 s between shots (tag smoke_reloading) [E]; real range 40 m [E]; game 33 m; from Mar 1944 (M)
;   e.g. ("robz_smoke_ger_nvw_hull")
(define "robz_smoke_ger_nvw_hull"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke11_launched" {con "ROBZ-ALERT robz_ger_nvw_hull_foreign_counter: counter tag smoke11_launched is set on a 10-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_ger_nvw_hull"}}	; ALERT robz_ger_nvw_hull_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke_reloading"
			{damage_report "smoke_launcher" "component/robz_sl_reloading"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke reloading..."
			else tagged "smoke10_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke9_launched"
			{tags add "smoke10_launched"}
			{tags remove "smoke9_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_10_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (10 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvwhull_0" "body" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvwhull_1" "body" x}
				else
				{spawn "robz_smoke_launch_ger_nvwhull_2" "body" x}
			}
			else tagged "smoke8_launched"
			{tags add "smoke9_launched"}
			{tags remove "smoke8_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_9_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (9 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvwhull_0" "body" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvwhull_1" "body" x}
				else
				{spawn "robz_smoke_launch_ger_nvwhull_2" "body" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke7_launched"
			{tags add "smoke8_launched"}
			{tags remove "smoke7_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_8_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (8 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvwhull_0" "body" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvwhull_1" "body" x}
				else
				{spawn "robz_smoke_launch_ger_nvwhull_2" "body" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke6_launched"
			{tags add "smoke7_launched"}
			{tags remove "smoke6_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_7_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (7 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvwhull_0" "body" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvwhull_1" "body" x}
				else
				{spawn "robz_smoke_launch_ger_nvwhull_2" "body" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke5_launched"
			{tags add "smoke6_launched"}
			{tags remove "smoke5_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_6_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (6 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvwhull_0" "body" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvwhull_1" "body" x}
				else
				{spawn "robz_smoke_launch_ger_nvwhull_2" "body" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke4_launched"
			{tags add "smoke5_launched"}
			{tags remove "smoke4_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_5_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (5 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvwhull_0" "body" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvwhull_1" "body" x}
				else
				{spawn "robz_smoke_launch_ger_nvwhull_2" "body" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke3_launched"
			{tags add "smoke4_launched"}
			{tags remove "smoke3_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_4_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (4 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvwhull_0" "body" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvwhull_1" "body" x}
				else
				{spawn "robz_smoke_launch_ger_nvwhull_2" "body" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke2_launched"
			{tags add "smoke3_launched"}
			{tags remove "smoke2_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_3_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (3 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvwhull_0" "body" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvwhull_1" "body" x}
				else
				{spawn "robz_smoke_launch_ger_nvwhull_2" "body" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_2_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (2 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvwhull_0" "body" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvwhull_1" "body" x}
				else
				{spawn "robz_smoke_launch_ger_nvwhull_2" "body" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_1_of_10"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (1 of 10)"
			{if rand 0.33
				{spawn "robz_smoke_launch_ger_nvwhull_0" "body" x}
				else rand 0.5
				{spawn "robz_smoke_launch_ger_nvwhull_1" "body" x}
				else
				{spawn "robz_smoke_launch_ger_nvwhull_2" "body" x}
			}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
		}
	}
	("robz_asv" last(smoke10_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_gb_4inch: British 4-inch dischargers: one per turret side, fixed forward-outward, reloaded only outside
;   shots 2, no reload; real range 35 m [E] (no source); game 32 m; Matilda II, A13 1940-42 [I]; Daimler AC (L)
;   e.g. ("robz_smoke_gb_4inch")
(define "robz_smoke_gb_4inch"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke3_launched" {con "ROBZ-ALERT robz_gb_4inch_foreign_counter: counter tag smoke3_launched is set on a 2-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_gb_4inch"}}	; ALERT robz_gb_4inch_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke2_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_2_of_2"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (2 of 2)"
			{spawn "robz_smoke_launch_gb_4inch_l" "turret" x}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_launched_1_of_2"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke launched (1 of 2)"
			{spawn "robz_smoke_launch_gb_4inch_r" "turret" x}
		}
	}
	("robz_asv" last(smoke2_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_gb_2inch: British 2-inch bomb thrower: one tube, loaded under armour, aimed with the turret, 30 bombs (Churchill VII)
;   shots 30, reload 4 s between shots (tag smoke_reloading) [E]; real range 110 m [H] (18-110 m); game 57 m; about 1940-45 (M/L)
;   e.g. ("robz_smoke_gb_2inch")
(define "robz_smoke_gb_2inch"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke31_launched" {con "ROBZ-ALERT robz_gb_2inch_foreign_counter: counter tag smoke31_launched is set on a 30-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_gb_2inch"}}	; ALERT robz_gb_2inch_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke_reloading"
			{damage_report "smoke_launcher" "component/robz_sl_reloading"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke reloading..."
			else tagged "smoke30_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke29_launched"
			{tags add "smoke30_launched"}
			{tags remove "smoke29_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_30_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (30 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			else tagged "smoke28_launched"
			{tags add "smoke29_launched"}
			{tags remove "smoke28_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_29_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (29 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke27_launched"
			{tags add "smoke28_launched"}
			{tags remove "smoke27_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_28_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (28 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke26_launched"
			{tags add "smoke27_launched"}
			{tags remove "smoke26_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_27_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (27 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke25_launched"
			{tags add "smoke26_launched"}
			{tags remove "smoke25_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_26_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (26 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke24_launched"
			{tags add "smoke25_launched"}
			{tags remove "smoke24_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_25_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (25 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke23_launched"
			{tags add "smoke24_launched"}
			{tags remove "smoke23_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_24_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (24 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke22_launched"
			{tags add "smoke23_launched"}
			{tags remove "smoke22_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_23_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (23 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke21_launched"
			{tags add "smoke22_launched"}
			{tags remove "smoke21_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_22_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (22 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke20_launched"
			{tags add "smoke21_launched"}
			{tags remove "smoke20_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_21_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (21 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke19_launched"
			{tags add "smoke20_launched"}
			{tags remove "smoke19_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_20_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (20 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke18_launched"
			{tags add "smoke19_launched"}
			{tags remove "smoke18_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_19_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (19 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke17_launched"
			{tags add "smoke18_launched"}
			{tags remove "smoke17_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_18_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (18 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke16_launched"
			{tags add "smoke17_launched"}
			{tags remove "smoke16_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_17_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (17 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke15_launched"
			{tags add "smoke16_launched"}
			{tags remove "smoke15_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_16_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (16 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke14_launched"
			{tags add "smoke15_launched"}
			{tags remove "smoke14_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_15_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (15 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke13_launched"
			{tags add "smoke14_launched"}
			{tags remove "smoke13_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_14_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (14 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke12_launched"
			{tags add "smoke13_launched"}
			{tags remove "smoke12_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_13_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (13 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke11_launched"
			{tags add "smoke12_launched"}
			{tags remove "smoke11_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_12_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (12 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke10_launched"
			{tags add "smoke11_launched"}
			{tags remove "smoke10_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_11_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (11 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke9_launched"
			{tags add "smoke10_launched"}
			{tags remove "smoke9_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_10_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (10 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke8_launched"
			{tags add "smoke9_launched"}
			{tags remove "smoke8_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_9_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (9 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke7_launched"
			{tags add "smoke8_launched"}
			{tags remove "smoke7_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_8_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (8 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke6_launched"
			{tags add "smoke7_launched"}
			{tags remove "smoke6_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_7_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (7 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke5_launched"
			{tags add "smoke6_launched"}
			{tags remove "smoke5_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_6_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (6 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke4_launched"
			{tags add "smoke5_launched"}
			{tags remove "smoke4_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_5_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (5 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke3_launched"
			{tags add "smoke4_launched"}
			{tags remove "smoke3_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_4_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (4 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke2_launched"
			{tags add "smoke3_launched"}
			{tags remove "smoke2_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_3_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (3 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_2_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (2 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_1_of_30"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (1 of 30)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 4 {tags remove "smoke_reloading"}}
		}
	}
	("robz_asv" last(smoke30_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_us_m3: US 2-inch mortar M3 (and British Shermans): roof, aimed with the turret, 18 rounds; the corrected usa_turret
;   shots 18, reload 3 s between shots (tag smoke_reloading) [E]; real range 110 m [H]; game 57 m; late 1943 to early 1945 (M)
;   e.g. ("robz_smoke_us_m3")
(define "robz_smoke_us_m3"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke19_launched" {con "ROBZ-ALERT robz_us_m3_foreign_counter: counter tag smoke19_launched is set on a 18-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_us_m3"}}	; ALERT robz_us_m3_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke_reloading"
			{damage_report "smoke_launcher" "component/robz_sl_reloading"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke reloading..."
			else tagged "smoke18_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke17_launched"
			{tags add "smoke18_launched"}
			{tags remove "smoke17_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_18_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (18 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			else tagged "smoke16_launched"
			{tags add "smoke17_launched"}
			{tags remove "smoke16_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_17_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (17 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke15_launched"
			{tags add "smoke16_launched"}
			{tags remove "smoke15_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_16_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (16 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke14_launched"
			{tags add "smoke15_launched"}
			{tags remove "smoke14_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_15_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (15 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke13_launched"
			{tags add "smoke14_launched"}
			{tags remove "smoke13_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_14_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (14 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke12_launched"
			{tags add "smoke13_launched"}
			{tags remove "smoke12_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_13_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (13 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke11_launched"
			{tags add "smoke12_launched"}
			{tags remove "smoke11_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_12_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (12 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke10_launched"
			{tags add "smoke11_launched"}
			{tags remove "smoke10_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_11_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (11 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke9_launched"
			{tags add "smoke10_launched"}
			{tags remove "smoke9_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_10_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (10 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke8_launched"
			{tags add "smoke9_launched"}
			{tags remove "smoke8_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_9_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (9 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke7_launched"
			{tags add "smoke8_launched"}
			{tags remove "smoke7_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_8_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (8 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke6_launched"
			{tags add "smoke7_launched"}
			{tags remove "smoke6_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_7_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (7 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke5_launched"
			{tags add "smoke6_launched"}
			{tags remove "smoke5_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_6_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (6 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke4_launched"
			{tags add "smoke5_launched"}
			{tags remove "smoke4_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_5_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (5 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke3_launched"
			{tags add "smoke4_launched"}
			{tags remove "smoke3_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_4_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (4 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke2_launched"
			{tags add "smoke3_launched"}
			{tags remove "smoke2_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_3_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (3 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_2_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (2 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_1_of_18"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (1 of 18)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
		}
	}
	("robz_asv" last(smoke18_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_us_m3_105: US 2-inch mortar M3 on the M4 105 mm: 12 rounds
;   shots 12, reload 3 s between shots (tag smoke_reloading) [E]; real range 110 m [H]; game 57 m; late 1943 to early 1945 (M)
;   e.g. ("robz_smoke_us_m3_105")
(define "robz_smoke_us_m3_105"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke13_launched" {con "ROBZ-ALERT robz_us_m3_105_foreign_counter: counter tag smoke13_launched is set on a 12-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_us_m3_105"}}	; ALERT robz_us_m3_105_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke_reloading"
			{damage_report "smoke_launcher" "component/robz_sl_reloading"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke reloading..."
			else tagged "smoke12_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke11_launched"
			{tags add "smoke12_launched"}
			{tags remove "smoke11_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_12_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (12 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			else tagged "smoke10_launched"
			{tags add "smoke11_launched"}
			{tags remove "smoke10_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_11_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (11 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke9_launched"
			{tags add "smoke10_launched"}
			{tags remove "smoke9_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_10_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (10 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke8_launched"
			{tags add "smoke9_launched"}
			{tags remove "smoke8_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_9_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (9 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke7_launched"
			{tags add "smoke8_launched"}
			{tags remove "smoke7_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_8_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (8 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke6_launched"
			{tags add "smoke7_launched"}
			{tags remove "smoke6_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_7_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (7 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke5_launched"
			{tags add "smoke6_launched"}
			{tags remove "smoke5_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_6_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (6 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke4_launched"
			{tags add "smoke5_launched"}
			{tags remove "smoke4_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_5_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (5 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke3_launched"
			{tags add "smoke4_launched"}
			{tags remove "smoke3_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_4_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (4 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke2_launched"
			{tags add "smoke3_launched"}
			{tags remove "smoke2_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_3_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (3 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_2_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (2 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_1_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (1 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
		}
	}
	("robz_asv" last(smoke12_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_us_m3_m24: US 2-inch mortar M3 on the M24: rounds not found, 12 [E]
;   shots 12, reload 3 s between shots (tag smoke_reloading) [E]; real range 110 m [H]; game 57 m; 1944-45 (M)
;   e.g. ("robz_smoke_us_m3_m24")
(define "robz_smoke_us_m3_m24"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke13_launched" {con "ROBZ-ALERT robz_us_m3_m24_foreign_counter: counter tag smoke13_launched is set on a 12-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_us_m3_m24"}}	; ALERT robz_us_m3_m24_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke_reloading"
			{damage_report "smoke_launcher" "component/robz_sl_reloading"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke reloading..."
			else tagged "smoke12_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke11_launched"
			{tags add "smoke12_launched"}
			{tags remove "smoke11_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_12_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (12 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			else tagged "smoke10_launched"
			{tags add "smoke11_launched"}
			{tags remove "smoke10_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_11_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (11 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke9_launched"
			{tags add "smoke10_launched"}
			{tags remove "smoke9_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_10_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (10 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke8_launched"
			{tags add "smoke9_launched"}
			{tags remove "smoke8_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_9_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (9 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke7_launched"
			{tags add "smoke8_launched"}
			{tags remove "smoke7_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_8_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (8 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke6_launched"
			{tags add "smoke7_launched"}
			{tags remove "smoke6_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_7_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (7 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke5_launched"
			{tags add "smoke6_launched"}
			{tags remove "smoke5_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_6_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (6 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke4_launched"
			{tags add "smoke5_launched"}
			{tags remove "smoke4_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_5_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (5 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke3_launched"
			{tags add "smoke4_launched"}
			{tags remove "smoke3_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_4_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (4 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke2_launched"
			{tags add "smoke3_launched"}
			{tags remove "smoke2_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_3_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (3 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_2_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (2 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_bomb_1_of_12"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke bomb fired (1 of 12)"
			{spawn "robz_smoke_launch_2inch" "turret" x}
			{tags add "smoke_reloading"}
			{delay 3 {tags remove "smoke_reloading"}}
		}
	}
	("robz_asv" last(smoke12_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; ---- robz_smoke_jp_candle: Japanese unit-built mount of Type 99 self-projecting candles on the turret sides: long throw, smoke 4-5 s after launch
;   shots 2, no reload; real range 280 m [H] (ground launch 120-280 m; tank mount angle unknown); game 91 m; field fit about 1940-45 (M Ha-Go, L-M Chi-Ha)
;   e.g. ("robz_smoke_jp_candle")
(define "robz_smoke_jp_candle"
	{on "smoke_launcher" overload	; overload: only the highest level runs, so a launcher reached at two levels spends one charge
		{if tagged "smoke3_launched" {con "ROBZ-ALERT robz_jp_candle_foreign_counter: counter tag smoke3_launched is set on a 2-shot launcher, so a second launcher define (an old smoke_launcher_* call missed by phase 2) counts on this vehicle too, in robz_smoke_launchers.inc define robz_smoke_jp_candle"}}	; ALERT robz_jp_candle_foreign_counter (notes/robz-script-alerts.md)
		{if tagged "smoke2_launched"
			{damage_report "smoke_launcher" "component/robz_sl_empty"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke grenades empty"
			else tagged "smoke1_launched"
			{tags add "smoke2_launched"}
			{tags remove "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_launch_2_of_2"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle launched (2 of 2)"
			{spawn "robz_smoke_launch_jp_candle_l" "turret" x}
			else
			{tags add "smoke1_launched"}
			{damage_report "smoke_launcher" "component/robz_sl_candle_launch_1_of_2"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "Smoke candle launched (1 of 2)"
			{spawn "robz_smoke_launch_jp_candle_r" "turret" x}
		}
	}
	("robz_asv" last(smoke2_launched))	; vehicle auto smoke (vehicle.inc define robz_asv) for this launcher
)

; --------------------------------------------------------------------------------------------------------------------
; NO LAUNCHER: for defs that a fitted base name block below also matches (props); a higher level than the base block
; --------------------------------------------------------------------------------------------------------------------
(define "robz_smoke_none"
	{on "smoke_launcher" overload
		{damage_report "smoke_launcher" "component/robz_sl_none"}	; 2026-12-05 owner: "Yes": text moved to component.inc, was "No smoke launcher"
	}
	{on "robz_asv_go" overload	; no auto smoke: the hit hooks of robz_asv.inc stop here
		{tags remove "robz_asv_cd"}
	}
	{on "robz_auto_smoke_vehicle" overload
		{damage_report "body" "component/robz_asv_no_launcher"}	; 2026-12-05 owner: "Yes": key of vehicle auto smoke (same text), was "<c(FFD040)>No smoke launchers: no auto smoke<c(FFFFFF)>"
	}
)

; --------------------------------------------------------------------------------------------------------------------
; FIT LIST: one block per vehicle def (block = the def name: the def itself and the defs whose props carry the name).
;   Base names first, their prop children after them (later = higher level, so a child keeps its own pattern).
;   Source tag: [H] report, [I] inferred, [E] estimate, [K] report silent, mod had a launcher: kept, type changed.
; --------------------------------------------------------------------------------------------------------------------
{"pz1b"                    ("robz_smoke_ger_rack")}       ; [H] Pz I on the NKAV photo list (M-H)
{"pz2f"                    ("robz_smoke_ger_rack")}       ; [H] Pz II, NKAV 1938-42 (M-H)
{"pz3e"                    ("robz_smoke_ger_rack")}       ; [H] Pz III E, NKAV cut-in E to early J (L per Ausf)
{"pz3f"                    ("robz_smoke_ger_rack")}       ; [H] Pz III F, NKAV E to early J (L per Ausf)
{"pz3"                     ("robz_smoke_ger_rack")}       ; [H] Pz III J1 (1941-42), NKAV to early J (L per Ausf)
{"pz3j"                    ("robz_smoke_ger_rack")}       ; [H] Pz III J, NKAV to early J (L per Ausf)
{"pz4d"                    ("robz_smoke_ger_rack")}       ; [H] Pz IV D, NKAV B to early F (L per Ausf)
{"pz4e"                    ("robz_smoke_ger_rack")}       ; [H] Pz IV F1 (mod name pz4e), NKAV B to early F (L per Ausf)
{"pzkpfw38t_b"             ("robz_smoke_ger_rack")}       ; [H] Pz 38(t) on the NKAV photo list (M-H)
{"pz3_l"                   ("robz_smoke_ger_cups")}       ; [I] Pz III L built June-Dec 1942: late L got the cups (Oct 1942 on)
{"pz3n"                    ("robz_smoke_ger_cups")}       ; [H] Pz III late (N from June 1942), cups Oct 1942-June 1943 (M); was 3_sides with no side bones (dead), now turret bone
{"pz3n_42"                 ("robz_smoke_ger_cups")}       ; [H] as pz3n; was 3_sides with no side bones (dead), now turret bone
{"pz3n_ss"                 ("robz_smoke_ger_cups")}       ; [H] as pz3n (had none)
{"pz3_m"                   ("robz_smoke_ger_cups_sides")} ; [H] Pz III M (Oct 1942 on), cups (M); model has the side bones
{"pz3_m_flamer"            ("robz_smoke_ger_cups_sides")} ; [H] Flammpanzer III on the M hull (1943), cups (M); side bones
{"pz3_m_ss"                ("robz_smoke_ger_cups_sides")} ; [H] as pz3_m; model had launcher bones but no launcher
{"pz4g"                    ("robz_smoke_ger_cups")}       ; [H] Pz IV G, cups Oct 1942-June 1943 (M)
{"pz4g_42"                 ("robz_smoke_ger_cups")}       ; [H] Pz IV G 1942, late 1942 G got cups (M)
{"pz2l"                    ("robz_smoke_ger_cups")}       ; [H] Pz II Luchs on the cups list (M)
{"pz6e"                    ("robz_smoke_ger_cups")}       ; [H] Tiger I, cups to July 1943 (M); was ger_turret (10 shots, reload)
{"pz6e_ace"                ("robz_smoke_ger_cups")}       ; [H] as pz6e
{"veteran_tiger"           ("robz_smoke_ger_cups")}       ; [H] as pz6e
{"pz6h"                    ("robz_smoke_ger_cups_sides")} ; [H] Tiger I (H1) cups to July 1943 (M); side bones
{"pz5d"                    ("robz_smoke_ger_cups")}       ; [H] Panther D cups early/mid production (L); model had cup meshes but no launcher
{"sdkfz234"                ("robz_smoke_ger_cups_sides")} ; [H] Sd.Kfz. 234/2 Puma 3 per turret side, Sept 1943-Sept 1944 (L/M); side bones
{"stug3g"                  ("robz_smoke_ger_cups_hull")}  ; [H] StuG III G 2 x 3 on the superstructure front, Feb-May 1943 (L/M); was ger_hull 10 shots
{"stug3g_vet"              ("robz_smoke_ger_cups_hull")}  ; [H] as stug3g
{"stuh42"                  ("robz_smoke_ger_cups_hull")}  ; [I] StuH 42 from Mar 1943 on the StuG G superstructure: same window; was ger_hull
{"pz5g"                    ("robz_smoke_ger_nvw")}        ; [H] Panther (first, Mar 1944) NVW (M); was ger_turret
{"pz5g_veteran"            ("robz_smoke_ger_nvw")}        ; [H] as pz5g
{"pz5a"                    ("robz_smoke_ger_nvw")}        ; [H] Panther A from Mar 1944 NVW (M); Panther A never had cups (cups: D only); was 3_sides. Model keeps its cup meshes
{"pz6bh"                   ("robz_smoke_ger_nvw")}        ; [H] Tiger II NVW (M); was ger_turret
{"pz6bh_ss"                ("robz_smoke_ger_nvw")}        ; [H] as pz6bh
{"sdkfz182b"               ("robz_smoke_ger_nvw")}        ; [H] Tiger II (Porsche turret) NVW (M); had none
{"pz4j"                    ("robz_smoke_ger_nvw")}        ; [H] Pz IV late (J) NVW (M); was ger_turret
{"pz4j_vet"                ("robz_smoke_ger_nvw")}        ; [H] as pz4j
{"jagdpanther"             ("robz_smoke_ger_nvw_hull")}   ; [H] Jagdpanther NVW (M); was ger_hull
{"jagdpanther_ss"          ("robz_smoke_ger_nvw_hull")}   ; [H] as jagdpanther
{"jagdpanther_vet"         ("robz_smoke_ger_nvw_hull")}   ; [H] as jagdpanther
{"sturmtiger"              ("robz_smoke_ger_nvw_hull")}   ; [H] Sturmtiger NVW (M); was ger_hull
{"jagdtiger"               ("robz_smoke_ger_nvw_hull")}   ; [K] report silent; mod had ger_hull: roof NVW of the Tiger II family [I]
{"jagdpanzer_iv"           ("robz_smoke_ger_nvw_hull")}   ; [K] report silent; mod had ger_hull; built 1944 (NVW era) [I]
{"jagdpanzer_iv_ss"        ("robz_smoke_ger_nvw_hull")}   ; [K] as jagdpanzer_iv
{"jagdpanzer_iv_vet"       ("robz_smoke_ger_nvw_hull")}   ; [K] as jagdpanzer_iv
{"jagdpanzer_iv_l48"       ("robz_smoke_ger_nvw_hull")}   ; [K] as jagdpanzer_iv
{"jagdpanzer_iv_l48_ss"    ("robz_smoke_ger_nvw_hull")}   ; [K] as jagdpanzer_iv
{"stug4g"                  ("robz_smoke_ger_nvw_hull")}   ; [K] report silent; mod had ger_hull; StuG IV from Dec 1943 (NVW era) [I]
{"brummbar"                ("robz_smoke_ger_nvw_hull")}   ; [K] report silent; mod had ger_hull; late Brummbar 1944 (NVW era) [I]
{"turan1"                  ("robz_smoke_hun_rack")}       ; [H] Turan I 5 candles in rear bins (M); was ger_turret
{"turan2"                  ("robz_smoke_hun_rack")}       ; [H] Turan II same bins, probable (L); was ger_turret
{"turan3"                  ("robz_smoke_hun_rack")}       ; [K] report silent; mod had ger_turret; Turan hull bins [I]
{"turan3_vet"              ("robz_smoke_hun_rack")}       ; [K] as turan3
; 2026-12-11 owner: "new crash": m15_contraereo smoke box taken off. Its tag set (tank + flak + opened + this launcher) reacted to 257 events,
;   the engine numbers at most 255 per tag set and stops the game when the unit loads. Without the launcher: 247. Was:
;   {"m15_contraereo" ("robz_smoke_ita_box")} [I] Semovente M15/42 Contraereo on the M15/42 hull (1943 on): rear box (M for M15/42, L for this variant)
{"t34_3"                   ("robz_smoke_sov_mdsh")}       ; [H] T-34-85 1944: Factory 183 MDSh holder from Jan 1944 (H device), by no means all (L-M)
{"mk2a"                    ("robz_smoke_gb_4inch")}       ; [H] Matilda II twin 4-inch (M)
{"matildamk1"              ("robz_smoke_gb_4inch")}       ; [I] Matilda I: report silent; the model has a smoke_dispenser bone; Matilda pattern
{"mk2daimler"              ("robz_smoke_gb_4inch")}       ; [H] Daimler armoured car 4-inch throwers (L)
{"mk2daimler_43"           ("robz_smoke_gb_4inch")}       ; [H] as mk2daimler
{"mk2daimler_lj"           ("robz_smoke_gb_4inch")}       ; [H] as mk2daimler
{"mk3"                     ("robz_smoke_gb_2inch")}       ; [H] Valentine 2-inch through the mantlet (L, conflict with 4-inch)
{"mk3_43"                  ("robz_smoke_gb_2inch")}       ; [H] as mk3
{"crusaderi"               ("robz_smoke_gb_2inch")}       ; [H] Crusader I 2-inch (L)
{"crusaderics"             ("robz_smoke_gb_2inch")}       ; [H] Crusader I CS (II CS 29 bombs) (L)
{"crusaderii"              ("robz_smoke_gb_2inch")}       ; [H] Crusader II 2-inch (L)
{"mk4"                     ("robz_smoke_gb_2inch")}       ; [H] Churchill IV 2-inch through the roof (M)
{"mk4_42"                  ("robz_smoke_gb_2inch")}       ; [H] as mk4
{"churchill_mk_vii"        ("robz_smoke_gb_2inch")}       ; [H] Churchill VII, 30 bombs (M)
{"churchill_mk_ix"         ("robz_smoke_gb_2inch")}       ; [I] Churchill turret family (M)
{"churchill_mk_v_cs"       ("robz_smoke_gb_2inch")}       ; [I] Churchill VIII CS, Churchill turret family (M)
{"churchill_crocodile"     ("robz_smoke_gb_2inch")}       ; [I] on the Churchill VII
{"cromwell_mk_iv"          ("robz_smoke_gb_2inch")}       ; [H] Cromwell 2-inch roof (L)
{"cromwell_mk_vi"          ("robz_smoke_gb_2inch")}       ; [H] as cromwell_mk_iv
{"cromwell_mk_vii"         ("robz_smoke_gb_2inch")}       ; [H] as cromwell_mk_iv
{"cromwell_mk_viii"        ("robz_smoke_gb_2inch")}       ; [H] as cromwell_mk_iv
{"cometa34"                ("robz_smoke_gb_2inch")}       ; [H] Comet 2-inch roof (L)
{"m4a3_75"                 ("robz_smoke_us_m3")}          ; [H] late 75 mm turrets, 18 rounds, late 1943 to early 1945 (M); was usa_turret 12
{"m4a3e8"                  ("robz_smoke_us_m3")}          ; [H] 76 mm T23 turret, 18 rounds (M)
{"m4a3e8_fury"             ("robz_smoke_us_m3")}          ; [H] as m4a3e8
{"m4a3e2_jumbo_76"         ("robz_smoke_us_m3")}          ; [H] 76 mm T23 turret (M)
{"m4a3e2_jumbo"            ("robz_smoke_us_m3")}          ; [K] report silent (Jumbo 75 mm turret); mod had usa_turret
{"m4a3_zippo"              ("robz_smoke_us_m3")}          ; [K] report silent; mod had usa_turret; 75 mm turret
{"m4a3_105"                ("robz_smoke_us_m3_105")}      ; [H] M4 105 mm, 12 rounds (M)
{"m24"                     ("robz_smoke_us_m3_m24")}      ; [H] M24 roof mortar right front (M); rounds not found, 12 [E]
{"m4a2_76w"                ("robz_smoke_us_m3")}          ; [K] report silent (Lend-Lease 76 mm turret); mod had usa_turret twice (doubled block)
{"m4a4"                    ("robz_smoke_us_m3")}          ; [H] Sherman in British service: 2-inch roof on later turrets (M/L); 18 rounds [I]
{"m4a4_tulip"              ("robz_smoke_us_m3")}          ; [H] as m4a4; was a doubled block
{"m4a4_firefly"            ("robz_smoke_us_m3")}          ; [H] as m4a4
{"m4a4_firefly_tulip"      ("robz_smoke_us_m3")}          ; [H] as m4a4
{"m4a1_76w_eng"            ("robz_smoke_us_m3")}          ; [H] 76 mm T23 turret (M)
{"m4a1_76w"                ("robz_smoke_us_m3")}          ; [H] 76 mm T23 turret (M) (no card)
{"ha-go"                   ("robz_smoke_jp_candle")}      ; [H] Type 95 Ha-Go turret-side mounts of 1, 2 or 4 candles, field fit (M); 2 [E]
{"chi-ha57"                ("robz_smoke_jp_candle")}      ; [H] Type 97 Chi-Ha mounts beside the cupola, field fit (L-M)
{"chi-ha47"                ("robz_smoke_jp_candle")}      ; [H] Shinhoto Chi-Ha, Type 97 mounts (L-M)
{"chi-ha120"               ("robz_smoke_jp_candle")}      ; [H] SNLF Chi-Ha 120, Type 97 mounts (L-M)
{"pz1b_ger2"               ("robz_smoke_ger_rack")}       ; [H] Pz I on the NKAV photo list (M-H)
{"pz3_ger2"                ("robz_smoke_ger_rack")}       ; [H] Pz III J, NKAV to early J (L per Ausf)
{"pz6e_ger2"               ("robz_smoke_ger_cups")}       ; [H] as pz6e
{"sdkfz234_ger2"           ("robz_smoke_ger_cups_sides")} ; [H] as sdkfz234; was a doubled block (two charges a press)
{"stug3g_ace"              ("robz_smoke_ger_cups_hull")}  ; [H] as stug3g
{"stuh42_vet"              ("robz_smoke_ger_cups_hull")}  ; [I] as stuh42
{"pz5g_ace"                ("robz_smoke_ger_nvw")}        ; [H] as pz5g
{"pz5g_ger2"               ("robz_smoke_ger_nvw")}        ; [H] as pz5g
{"panther5g_hungarian"     ("robz_smoke_ger_nvw")}        ; [H] as pz5g (German-built)
{"pz6bh_ace"               ("robz_smoke_ger_nvw")}        ; [H] as pz6bh
{"pz6bh_vet"               ("robz_smoke_ger_nvw")}        ; [H] as pz6bh
{"pz6bh_ger2"              ("robz_smoke_ger_nvw")}        ; [H] as pz6bh
{"pz6e_hungarian"          ("robz_smoke_ger_nvw")}        ; [I] Tigers reached Hungary in 1944: late Tiger I NVW (M); was ger_turret
{"jagdtiger_ger2"          ("robz_smoke_ger_nvw_hull")}   ; [K] as jagdtiger
{"stug4g_vet"              ("robz_smoke_ger_nvw_hull")}   ; [K] as stug4g (no card)
{"t34_3_guard"             ("robz_smoke_sov_mdsh")}       ; [H] as t34_3
{"t34_3_elite"             ("robz_smoke_sov_mdsh")}       ; [H] as t34_3
{"cometa34_elite_gun"      ("robz_smoke_gb_2inch")}       ; [H] as cometa34
{"m4a3e2_jumbo_76_vet"     ("robz_smoke_us_m3")}          ; [H] as m4a3e2_jumbo_76
{"m4a4_firefly_elite_gun"  ("robz_smoke_us_m3")}          ; [H] as m4a4
{"m4a4_firefly_vet"        ("robz_smoke_us_m3")}          ; [H] as m4a4 (no card)
{"t34_3_ger2"              ("robz_smoke_none")}           ; [I] none: the {"t34_3"} block above also matches this def (props); it had no device
{"t34_3_43"                ("robz_smoke_none")}           ; [I] none: the {"t34_3"} block above also matches this def (props); it had no device
{"t34_3_fin"               ("robz_smoke_none")}           ; [I] none: the {"t34_3"} block above also matches this def (props); it had no device

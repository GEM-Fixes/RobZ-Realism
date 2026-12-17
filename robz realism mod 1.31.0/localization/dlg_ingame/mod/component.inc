; component/* : keys this mod changed or added
; mod part
; changed from vanilla
{"inventory_broken" "<c(FF1F00)>Ammunition destroyed<c(FFFFFF)>"}
; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." and "knocked out can pop up after hull destroyed" (job popfix1):
;   the engine shows this key by itself whenever the hull armour part breaks, also on a live tank (worn armour).
;   The wreck now has its own line (component/robz_end_wreck), so this says only what happened. Moved here from the
;   vanilla part (README rule 8). Was: {"body_broken" "<c(FF1F00)>Hull destroyed<c(FFFFFF)>"} (red)
{"body_broken" "<c(FFFF00)>Hull Armor Broken<c(FFFFFF)>"}
; new
{"ammo_damaged" "<c(FFFF00)>Ammunition damaged<c(FFFFFF)>"}
{"ammo_fire" "<c(FF8C00)>Ammunition on fire<c(FFFFFF)>"}
{"fuel_leak" "<c(BBBBBB)>Fuel Leak<c(BBBBBB)>"}
{"fuel_fire" "<c(FF8C00)>Fuel on fire<c(FFFFFF)>"}
{"engine_destroyed" "<c(FF1F00)>Engine destroyed<c(FFFFFF)>"}
{"turret_destroyed" "<c(FF1F00)>Turret destroyed<c(FFFFFF)>"}
{"gun_destroyed" "<c(FF1F00)>Main gun destroyed<c(FFFFFF)>"}
{"shell_shatter" "<c(BBBBBB)>Shell Shattered<c(BBBBBB)>"}
{"armor_damage" "<c(BBBBBB)>Armor damaged<c(BBBBBB)>"}
{"armor_heavydamage" "<c(FFFF00)>Armor heavily damaged<c(FFFFFF)>"}
{"armor_spall" "<c(FF1F00)>Armor spalled<c(FFFFFF)>"}
{"turretarmor_damage" "<c(BBBBBB)>Turret armor damaged<c(BBBBBB)>"}
{"turretarmor_heavydamage" "<c(FFFF00)>Turret armor heavily damaged<c(FFFFFF)>"}
{"turretarmor_spall" "<c(FF1F00)>Turret armor spalled<c(FFFFFF)>"}
{"hatch_mode_down" "Commander mode down"}
{"hatch_mode_up" "Commander mode up"}
{"hatch_mode_active" "Commander mode active"}
; 2026-12-17 owner (N-838, job launcherbreak): "It should also say launcher damaged.": the break message of a rocket
;   launcher (robz_rocket_launchers.inc robz_rl_break_gun and robz_rl_break_guns). Same yellow as gun_broken. Not run in
;   the game. New key, was: the launcher showed component/gun_broken "Main gun damaged"
{"launcher_broken" "<c(FFFF00)>Launcher damaged<c(FFFFFF)>"}
; 2026-12-05 owner: "Are all the actions have proper descriptions now?" "And are localized": auto smoke messages moved here from the scripts (damage_report reads
;   its text as a localization key, ui_damage_report.cpp:168). Texts unchanged.
;   human.inc robz_auto_smoke_arm (soldier auto smoke button)
{"robz_auto_smoke_full" "<c(FFD040)>Auto smoke: 3 ready already, this one used now<c(FFFFFF)>"}
{"robz_auto_smoke_on_3" "<c(FFD040)>Auto smoke ON: 3 grenades ready<c(FFFFFF)>"}
{"robz_auto_smoke_on_2" "<c(FFD040)>Auto smoke ON: 2 grenades ready<c(FFFFFF)>"}
{"robz_auto_smoke_on_1" "<c(FFD040)>Auto smoke ON: 1 grenade ready<c(FFFFFF)>"}
;   vehicle.inc define robz_asv and robz_asv.inc (vehicle auto smoke button and launch)
{"robz_asv_on" "<c(FFD040)>Auto smoke ON<c(FFFFFF)>"}
{"robz_asv_off" "<c(FFD040)>Auto smoke OFF<c(FFFFFF)>"}
{"robz_asv_fired" "<c(FFD040)>Auto smoke<c(FFFFFF)>"}
{"robz_asv_no_launcher" "<c(FFD040)>No smoke launchers: no auto smoke<c(FFFFFF)>"}
; ---------------------------------------------------------------------------------------------------------------
; 2026-12-05 owner: "why is this dead, I thought we made this button from the gear key?" and "Yes" (move the launcher messages to keys).
;   Smoke launcher messages of resource/set/interaction_entity/robz_smoke_launchers.inc (job fortbtn), were plain text
;   in the script; texts unchanged. Key = component/robz_sl_<kind>_<n>_of_<m>.
;   Smoke launched (n of m)
{"robz_sl_launched_1_of_2"       "Smoke launched (1 of 2)"}
{"robz_sl_launched_2_of_2"       "Smoke launched (2 of 2)"}
{"robz_sl_launched_1_of_6"       "Smoke launched (1 of 6)"}
{"robz_sl_launched_2_of_6"       "Smoke launched (2 of 6)"}
{"robz_sl_launched_3_of_6"       "Smoke launched (3 of 6)"}
{"robz_sl_launched_4_of_6"       "Smoke launched (4 of 6)"}
{"robz_sl_launched_5_of_6"       "Smoke launched (5 of 6)"}
{"robz_sl_launched_6_of_6"       "Smoke launched (6 of 6)"}
{"robz_sl_launched_1_of_10"      "Smoke launched (1 of 10)"}
{"robz_sl_launched_2_of_10"      "Smoke launched (2 of 10)"}
{"robz_sl_launched_3_of_10"      "Smoke launched (3 of 10)"}
{"robz_sl_launched_4_of_10"      "Smoke launched (4 of 10)"}
{"robz_sl_launched_5_of_10"      "Smoke launched (5 of 10)"}
{"robz_sl_launched_6_of_10"      "Smoke launched (6 of 10)"}
{"robz_sl_launched_7_of_10"      "Smoke launched (7 of 10)"}
{"robz_sl_launched_8_of_10"      "Smoke launched (8 of 10)"}
{"robz_sl_launched_9_of_10"      "Smoke launched (9 of 10)"}
{"robz_sl_launched_10_of_10"     "Smoke launched (10 of 10)"}
;   Smoke bomb fired (n of m)
{"robz_sl_bomb_1_of_12"          "Smoke bomb fired (1 of 12)"}
{"robz_sl_bomb_2_of_12"          "Smoke bomb fired (2 of 12)"}
{"robz_sl_bomb_3_of_12"          "Smoke bomb fired (3 of 12)"}
{"robz_sl_bomb_4_of_12"          "Smoke bomb fired (4 of 12)"}
{"robz_sl_bomb_5_of_12"          "Smoke bomb fired (5 of 12)"}
{"robz_sl_bomb_6_of_12"          "Smoke bomb fired (6 of 12)"}
{"robz_sl_bomb_7_of_12"          "Smoke bomb fired (7 of 12)"}
{"robz_sl_bomb_8_of_12"          "Smoke bomb fired (8 of 12)"}
{"robz_sl_bomb_9_of_12"          "Smoke bomb fired (9 of 12)"}
{"robz_sl_bomb_10_of_12"         "Smoke bomb fired (10 of 12)"}
{"robz_sl_bomb_11_of_12"         "Smoke bomb fired (11 of 12)"}
{"robz_sl_bomb_12_of_12"         "Smoke bomb fired (12 of 12)"}
{"robz_sl_bomb_1_of_18"          "Smoke bomb fired (1 of 18)"}
{"robz_sl_bomb_2_of_18"          "Smoke bomb fired (2 of 18)"}
{"robz_sl_bomb_3_of_18"          "Smoke bomb fired (3 of 18)"}
{"robz_sl_bomb_4_of_18"          "Smoke bomb fired (4 of 18)"}
{"robz_sl_bomb_5_of_18"          "Smoke bomb fired (5 of 18)"}
{"robz_sl_bomb_6_of_18"          "Smoke bomb fired (6 of 18)"}
{"robz_sl_bomb_7_of_18"          "Smoke bomb fired (7 of 18)"}
{"robz_sl_bomb_8_of_18"          "Smoke bomb fired (8 of 18)"}
{"robz_sl_bomb_9_of_18"          "Smoke bomb fired (9 of 18)"}
{"robz_sl_bomb_10_of_18"         "Smoke bomb fired (10 of 18)"}
{"robz_sl_bomb_11_of_18"         "Smoke bomb fired (11 of 18)"}
{"robz_sl_bomb_12_of_18"         "Smoke bomb fired (12 of 18)"}
{"robz_sl_bomb_13_of_18"         "Smoke bomb fired (13 of 18)"}
{"robz_sl_bomb_14_of_18"         "Smoke bomb fired (14 of 18)"}
{"robz_sl_bomb_15_of_18"         "Smoke bomb fired (15 of 18)"}
{"robz_sl_bomb_16_of_18"         "Smoke bomb fired (16 of 18)"}
{"robz_sl_bomb_17_of_18"         "Smoke bomb fired (17 of 18)"}
{"robz_sl_bomb_18_of_18"         "Smoke bomb fired (18 of 18)"}
{"robz_sl_bomb_1_of_30"          "Smoke bomb fired (1 of 30)"}
{"robz_sl_bomb_2_of_30"          "Smoke bomb fired (2 of 30)"}
{"robz_sl_bomb_3_of_30"          "Smoke bomb fired (3 of 30)"}
{"robz_sl_bomb_4_of_30"          "Smoke bomb fired (4 of 30)"}
{"robz_sl_bomb_5_of_30"          "Smoke bomb fired (5 of 30)"}
{"robz_sl_bomb_6_of_30"          "Smoke bomb fired (6 of 30)"}
{"robz_sl_bomb_7_of_30"          "Smoke bomb fired (7 of 30)"}
{"robz_sl_bomb_8_of_30"          "Smoke bomb fired (8 of 30)"}
{"robz_sl_bomb_9_of_30"          "Smoke bomb fired (9 of 30)"}
{"robz_sl_bomb_10_of_30"         "Smoke bomb fired (10 of 30)"}
{"robz_sl_bomb_11_of_30"         "Smoke bomb fired (11 of 30)"}
{"robz_sl_bomb_12_of_30"         "Smoke bomb fired (12 of 30)"}
{"robz_sl_bomb_13_of_30"         "Smoke bomb fired (13 of 30)"}
{"robz_sl_bomb_14_of_30"         "Smoke bomb fired (14 of 30)"}
{"robz_sl_bomb_15_of_30"         "Smoke bomb fired (15 of 30)"}
{"robz_sl_bomb_16_of_30"         "Smoke bomb fired (16 of 30)"}
{"robz_sl_bomb_17_of_30"         "Smoke bomb fired (17 of 30)"}
{"robz_sl_bomb_18_of_30"         "Smoke bomb fired (18 of 30)"}
{"robz_sl_bomb_19_of_30"         "Smoke bomb fired (19 of 30)"}
{"robz_sl_bomb_20_of_30"         "Smoke bomb fired (20 of 30)"}
{"robz_sl_bomb_21_of_30"         "Smoke bomb fired (21 of 30)"}
{"robz_sl_bomb_22_of_30"         "Smoke bomb fired (22 of 30)"}
{"robz_sl_bomb_23_of_30"         "Smoke bomb fired (23 of 30)"}
{"robz_sl_bomb_24_of_30"         "Smoke bomb fired (24 of 30)"}
{"robz_sl_bomb_25_of_30"         "Smoke bomb fired (25 of 30)"}
{"robz_sl_bomb_26_of_30"         "Smoke bomb fired (26 of 30)"}
{"robz_sl_bomb_27_of_30"         "Smoke bomb fired (27 of 30)"}
{"robz_sl_bomb_28_of_30"         "Smoke bomb fired (28 of 30)"}
{"robz_sl_bomb_29_of_30"         "Smoke bomb fired (29 of 30)"}
{"robz_sl_bomb_30_of_30"         "Smoke bomb fired (30 of 30)"}
;   Smoke candle dropped (n of m)
{"robz_sl_candle_drop_1_of_4"    "Smoke candle dropped (1 of 4)"}
{"robz_sl_candle_drop_2_of_4"    "Smoke candle dropped (2 of 4)"}
{"robz_sl_candle_drop_3_of_4"    "Smoke candle dropped (3 of 4)"}
{"robz_sl_candle_drop_4_of_4"    "Smoke candle dropped (4 of 4)"}
{"robz_sl_candle_drop_1_of_5"    "Smoke candle dropped (1 of 5)"}
{"robz_sl_candle_drop_2_of_5"    "Smoke candle dropped (2 of 5)"}
{"robz_sl_candle_drop_3_of_5"    "Smoke candle dropped (3 of 5)"}
{"robz_sl_candle_drop_4_of_5"    "Smoke candle dropped (4 of 5)"}
{"robz_sl_candle_drop_5_of_5"    "Smoke candle dropped (5 of 5)"}
;   Smoke candle launched (n of m)
{"robz_sl_candle_launch_1_of_2"  "Smoke candle launched (1 of 2)"}
{"robz_sl_candle_launch_2_of_2"  "Smoke candle launched (2 of 2)"}
;   Smoke canister lit (n of m)
{"robz_sl_canister_1_of_2"       "Smoke canister lit (1 of 2)"}
{"robz_sl_canister_2_of_2"       "Smoke canister lit (2 of 2)"}
;   empty, reloading, no launcher
{"robz_sl_empty"                 "Smoke grenades empty"}
{"robz_sl_reloading"             "Smoke reloading..."}
{"robz_sl_none"                  "No smoke launcher"}
; ---------------------------------------------------------------------------------------------------------------
; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." and "knocked out can pop up after hull destroyed"
;   (job popfix1): the end-state lines of resource/set/interaction_entity/robz_endstate.inc, one per vehicle, on
;   their own part tags (end, end_fire) so no hit line replaces them. Red = dead, orange = dead by fire,
;   yellow = crew out but the vehicle is intact, grey = no crew, can be recrewed. Was: none (each script path
;   printed its own plain text).
{"robz_end_ko"                  "<c(FF1F00)>Knocked Out: Crew Bailing<c(FFFFFF)>"}
{"robz_end_fire"                "<c(FF8C00)>Knocked Out: On Fire, Crew Bailing<c(FFFFFF)>"}
{"robz_end_bail"                "<c(FFFF00)>Crew Bailing: Vehicle Intact<c(FFFFFF)>"}
{"robz_end_abandoned"           "<c(CCCCCC)>Abandoned: Can Be Recrewed<c(FFFFFF)>"}
{"robz_end_wreck"               "<c(FF1F00)>Destroyed: Wreck<c(FFFFFF)>"}
{"robz_end_wreck_fire"          "<c(FF8C00)>Wreck On Fire<c(FFFFFF)>"}

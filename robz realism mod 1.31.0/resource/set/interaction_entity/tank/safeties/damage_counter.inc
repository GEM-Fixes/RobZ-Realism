; Damage counter of shells that go through: one table per step size, 1 to 10 steps (robz_dam_row_1 to robz_dam_row_10).
;   The event robz_dam_add at the end of the file runs the table named by the tag robz_dam_s<n>.
;   Called by the define robz_dam_step (penetration_safety.inc).
;   2026-12-22 owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic" (event budget: at most 255 events per unit).
;   Was: ten events, {on "1_dam_add"} to {on "10_dam_add"}. The tables inside are unchanged.

(define "robz_dam_row_1"
	{tags remove "0_dam"}
	{if tagged	"1_2_dam"
		{tags remove "1_dam 1_2_dam"}
		{tags add "2_dam"}
		else tagged "2_dam"
		{tags remove "1_dam 2_dam"}
		{tags add "3_dam"}
		else tagged "3_dam"
		{tags remove "1_dam 3_dam"}
		{tags add "4_dam"}
		else tagged "4_dam"
		{tags remove "1_dam 4_dam"}
		{tags add "5_dam"}
		else tagged "5_dam"
		{tags remove "1_dam 5_dam"}
		{tags add "6_dam"}
		else tagged "6_dam"
		{tags remove "1_dam 6_dam"}
		{tags add "7_dam"}
		else tagged "7_dam"
		{tags remove "1_dam 7_dam"}
		{tags add "8_dam"}
		else tagged "8_dam"
		{tags remove "1_dam 8_dam"}
		{tags add "9_dam"}
		else tagged "9_dam"
		{tags remove "1_dam 9_dam"}
		{tags add "10_dam"}
		else tagged "10_dam"
		{tags remove "1_dam 10_dam"}
		{tags add "11_dam"}
		else tagged "11_dam"
		{tags remove "1_dam 11_dam"}
		{tags add "12_dam"}
		else tagged "12_dam"
		{tags remove "1_dam 12_dam"}
		{tags add "13_dam"}
		else tagged "13_dam"
		{tags remove "1_dam 13_dam"}
		{tags add "14_dam"}
		else tagged "14_dam"
		{tags remove "1_dam 14_dam"}
		{tags add "15_dam"}
		else tagged "15_dam"
		{tags remove "1_dam 15_dam"}
		{tags add "16_dam"}
		else tagged "16_dam"
		{tags remove "1_dam 16_dam"}
		{tags add "17_dam"}
		else tagged "17_dam"
		{tags remove "1_dam 17_dam"}
		{tags add "18_dam"}
		else tagged "18_dam"
		{tags remove "1_dam 18_dam"}
		{tags add "19_dam"}
		else tagged "19_dam"
		{tags remove "1_dam 19_dam"}
		{tags add "20_dam"}
		else tagged "20_dam"
		{tags remove "1_dam 20_dam"}
		{tags add "21_dam"}
		else tagged "21_dam"
		{tags remove "1_dam 21_dam"}
		{tags add "22_dam"}
		else tagged "22_dam"
		{tags remove "1_dam 22_dam"}
		{tags add "23_dam"}
		else tagged "23_dam"
		{tags remove "1_dam 23_dam"}
		{tags add "24_dam"}
		else tagged "24_dam"
		{tags remove "1_dam 24_dam"}
		{tags add "25_dam"}
		else tagged "25_dam"
		{tags remove "1_dam 25_dam"}
		{tags add "26_dam"}
		else tagged "26_dam"
		{tags remove "1_dam 26_dam"}
		{tags add "27_dam"}
		else tagged "27_dam"
		{tags remove "1_dam 27_dam"}
		{tags add "28_dam"}
		else tagged "28_dam"
		{tags remove "1_dam 28_dam"}
		{tags add "29_dam"}
		else tagged "29_dam"
		{tags remove "1_dam 29_dam"}
		{tags add "30_dam"}
		; 2026-11-29 (owner: "2.3 yes"): case (b) of robz_damage_counter_no_row, the total is lost: a total with no row in this
		;   step, or this step's double tag left over (no row took it). The tag "dam_no_row" carries it to the alert below.
		else tagged "30_dam"
		{tags add "dam_no_row"}
		else tagged "31_dam"
		{tags add "dam_no_row"}
		else tagged "1_2_dam"
		{tags add "dam_no_row"}
		else
		; 2026-11-29 (owner: "2.3 yes"): case (a), the first counted hit: only the new 1_dam tag is present, no row is
		;   due and the total becomes 1. Quiet; was: the report and the alert below on every such hit (open item E-03).
	}
	; 2026-11-29 (owner: "2.3 yes"): the report and the alert of the old final else, now for case (b) only.
	{if tagged "dam_no_row"
		{tags remove "dam_no_row"}
		{damage_report "penetration" "<c(FF1F00)>Damage Counter: No Row For This Total<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 3: Report" (ERROR 3); notes/robz-script-alerts.md
		{con "ROBZ-ALERT robz_damage_counter_no_row: the damage counter step found no row for the vehicle total: a total past 30 or a left-over double tag (case b; the first counted hit has its own quiet branch since 2026-11-29), in damage_counter.inc 1_dam_add"}	; ALERT robz_damage_counter_no_row 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 3
	}
	{call "combat_capable_check"}
)


(define "robz_dam_row_2"
	{tags remove "0_dam"}
	{if tagged	"1_dam"
		{tags remove "1_dam 2_dam"}
		{tags add "3_dam"}
		else tagged	"2_2_dam"
		{tags remove "2_dam 2_2_dam"}
		{tags add "4_dam"}
		else tagged "3_dam"
		{tags remove "2_dam 3_dam"}
		{tags add "5_dam"}
		else tagged "4_dam"
		{tags remove "2_dam 4_dam"}
		{tags add "6_dam"}
		else tagged "5_dam"
		{tags remove "2_dam 5_dam"}
		{tags add "7_dam"}
		else tagged "6_dam"
		{tags remove "2_dam 6_dam"}
		{tags add "8_dam"}
		else tagged "7_dam"
		{tags remove "2_dam 7_dam"}
		{tags add "9_dam"}
		else tagged "8_dam"
		{tags remove "2_dam 8_dam"}
		{tags add "10_dam"}
		else tagged "9_dam"
		{tags remove "2_dam 9_dam"}
		{tags add "11_dam"}
		else tagged "10_dam"
		{tags remove "2_dam 10_dam"}
		{tags add "12_dam"}
		else tagged "11_dam"
		{tags remove "2_dam 11_dam"}
		{tags add "13_dam"}
		else tagged "12_dam"
		{tags remove "2_dam 12_dam"}
		{tags add "14_dam"}
		else tagged "13_dam"
		{tags remove "2_dam 13_dam"}
		{tags add "15_dam"}
		else tagged "14_dam"
		{tags remove "2_dam 14_dam"}
		{tags add "16_dam"}
		else tagged "15_dam"
		{tags remove "2_dam 15_dam"}
		{tags add "17_dam"}
		else tagged "16_dam"
		{tags remove "2_dam 16_dam"}
		{tags add "18_dam"}
		else tagged "17_dam"
		{tags remove "2_dam 17_dam"}
		{tags add "19_dam"}
		else tagged "18_dam"
		{tags remove "2_dam 18_dam"}
		{tags add "20_dam"}
		else tagged "19_dam"
		{tags remove "2_dam 19_dam"}
		{tags add "21_dam"}
		else tagged "20_dam"
		{tags remove "2_dam 20_dam"}
		{tags add "22_dam"}
		else tagged "21_dam"
		{tags remove "2_dam 21_dam"}
		{tags add "23_dam"}
		else tagged "22_dam"
		{tags remove "2_dam 22_dam"}
		{tags add "24_dam"}
		else tagged "23_dam"
		{tags remove "2_dam 23_dam"}
		{tags add "25_dam"}
		else tagged "24_dam"
		{tags remove "2_dam 24_dam"}
		{tags add "26_dam"}
		else tagged "25_dam"
		{tags remove "2_dam 25_dam"}
		{tags add "27_dam"}
		else tagged "26_dam"
		{tags remove "2_dam 26_dam"}
		{tags add "28_dam"}
		else tagged "27_dam"
		{tags remove "2_dam 27_dam"}
		{tags add "29_dam"}
		else tagged "28_dam"
		{tags remove "2_dam 28_dam"}
		{tags add "30_dam"}
		else tagged "29_dam"
		{tags remove "2_dam 29_dam"}
		{tags add "31_dam"}
		; 2026-11-29 (owner: "2.3 yes"): case (b) of robz_damage_counter_no_row, the total is lost: a total with no row in this
		;   step, or this step's double tag left over (no row took it). The tag "dam_no_row" carries it to the alert below.
		else tagged "30_dam"
		{tags add "dam_no_row"}
		else tagged "31_dam"
		{tags add "dam_no_row"}
		else tagged "2_2_dam"
		{tags add "dam_no_row"}
		else
		; 2026-11-29 (owner: "2.3 yes"): case (a), the first counted hit: only the new 2_dam tag is present, no row is
		;   due and the total becomes 2. Quiet; was: the report and the alert below on every such hit (open item E-03).
	}
	; 2026-11-29 (owner: "2.3 yes"): the report and the alert of the old final else, now for case (b) only.
	{if tagged "dam_no_row"
		{tags remove "dam_no_row"}
		{damage_report "penetration" "<c(FF1F00)>Damage Counter: No Row For This Total<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 3: Report" (ERROR 3); notes/robz-script-alerts.md
		{con "ROBZ-ALERT robz_damage_counter_no_row: the damage counter step found no row for the vehicle total: a total past 30 or a left-over double tag (case b; the first counted hit has its own quiet branch since 2026-11-29), in damage_counter.inc 2_dam_add"}	; ALERT robz_damage_counter_no_row 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 3
	}
	{call "combat_capable_check"}
)

(define "robz_dam_row_3"
	{tags remove "0_dam"}
	{if tagged "1_dam"
		{tags remove "3_dam 1_dam"}
		{tags add "4_dam"}
		else tagged "2_dam"
		{tags remove "3_dam 2_dam"}
		{tags add "5_dam"}
		else tagged "3_2_dam"
		{tags remove "3_dam 3_2_dam"}
		{tags add "6_dam"}
		else tagged "4_dam"
		{tags remove "3_dam 4_dam"}
		{tags add "7_dam"}
		else tagged "5_dam"
		{tags remove "3_dam 5_dam"}
		{tags add "8_dam"}
		else tagged "6_dam"
		{tags remove "3_dam 6_dam"}
		{tags add "9_dam"}
		else tagged "7_dam"
		{tags remove "3_dam 7_dam"}
		{tags add "10_dam"}
		else tagged "8_dam"
		{tags remove "3_dam 8_dam"}
		{tags add "11_dam"}
		else tagged "9_dam"
		{tags remove "3_dam 9_dam"}
		{tags add "12_dam"}
		else tagged "10_dam"
		{tags remove "3_dam 10_dam"}
		{tags add "13_dam"}
		else tagged "11_dam"
		{tags remove "3_dam 11_dam"}
		{tags add "14_dam"}
		else tagged "12_dam"
		{tags remove "3_dam 12_dam"}
		{tags add "15_dam"}
		else tagged "13_dam"
		{tags remove "3_dam 13_dam"}
		{tags add "16_dam"}
		else tagged "14_dam"
		{tags remove "3_dam 14_dam"}
		{tags add "17_dam"}
		else tagged "15_dam"
		{tags remove "3_dam 15_dam"}
		{tags add "18_dam"}
		else tagged "16_dam"
		{tags remove "3_dam 16_dam"}
		{tags add "19_dam"}
		else tagged "17_dam"
		{tags remove "3_dam 17_dam"}
		{tags add "20_dam"}
		else tagged "18_dam"
		{tags remove "3_dam 18_dam"}
		{tags add "21_dam"}
		else tagged "19_dam"
		{tags remove "3_dam 19_dam"}
		{tags add "22_dam"}
		else tagged "20_dam"
		{tags remove "3_dam 20_dam"}
		{tags add "23_dam"}
		else tagged "21_dam"
		{tags remove "3_dam 21_dam"}
		{tags add "24_dam"}
		else tagged "22_dam"
		{tags remove "3_dam 22_dam"}
		{tags add "25_dam"}
		else tagged "23_dam"
		{tags remove "3_dam 23_dam"}
		{tags add "26_dam"}
		else tagged "24_dam"
		{tags remove "3_dam 24_dam"}
		{tags add "27_dam"}
		else tagged "25_dam"
		{tags remove "3_dam 25_dam"}
		{tags add "28_dam"}
		else tagged "26_dam"
		{tags remove "3_dam 26_dam"}
		{tags add "29_dam"}
		else tagged "27_dam"
		{tags remove "3_dam 27_dam"}
		{tags add "30_dam"}
		; 2026-11-29 (owner: "2.3 yes"): case (b) of robz_damage_counter_no_row, the total is lost: a total with no row in this
		;   step, or this step's double tag left over (no row took it). The tag "dam_no_row" carries it to the alert below.
		else tagged "28_dam"
		{tags add "dam_no_row"}
		else tagged "29_dam"
		{tags add "dam_no_row"}
		else tagged "30_dam"
		{tags add "dam_no_row"}
		else tagged "31_dam"
		{tags add "dam_no_row"}
		else tagged "3_2_dam"
		{tags add "dam_no_row"}
		else
		; 2026-11-29 (owner: "2.3 yes"): case (a), the first counted hit: only the new 3_dam tag is present, no row is
		;   due and the total becomes 3. Quiet; was: the report and the alert below on every such hit (open item E-03).
	}
	; 2026-11-29 (owner: "2.3 yes"): the report and the alert of the old final else, now for case (b) only.
	{if tagged "dam_no_row"
		{tags remove "dam_no_row"}
		{damage_report "penetration" "<c(FF1F00)>Damage Counter: No Row For This Total<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 3: Report" (ERROR 3); notes/robz-script-alerts.md
		{con "ROBZ-ALERT robz_damage_counter_no_row: the damage counter step found no row for the vehicle total: a total past 30 or a left-over double tag (case b; the first counted hit has its own quiet branch since 2026-11-29), in damage_counter.inc 3_dam_add"}	; ALERT robz_damage_counter_no_row 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 3
	}
	{call "combat_capable_check"}
)

(define "robz_dam_row_4"
	{tags remove "0_dam"}
	{if tagged "1_dam"
		{tags remove "4_dam 1_dam"}
		{tags add "5_dam"}
		else tagged "2_dam"
		{tags remove "4_dam 2_dam"}
		{tags add "6_dam"}
		else tagged "3_dam"
		{tags remove "4_dam 3_dam"}
		{tags add "7_dam"}
		else tagged "4_2_dam"
		{tags remove "4_dam 4_2_dam"}
		{tags add "8_dam"}
		else tagged "5_dam"
		{tags remove "4_dam 5_dam"}
		{tags add "9_dam"}
		else tagged "6_dam"
		{tags remove "4_dam 6_dam"}
		{tags add "10_dam"}
		else tagged "7_dam"
		{tags remove "4_dam 7_dam"}
		{tags add "11_dam"}
		else tagged "8_dam"
		{tags remove "4_dam 8_dam"}
		{tags add "12_dam"}
		else tagged "9_dam"
		{tags remove "4_dam 9_dam"}
		{tags add "13_dam"}
		else tagged "10_dam"
		{tags remove "4_dam 10_dam"}
		{tags add "14_dam"}
		else tagged "11_dam"
		{tags remove "4_dam 11_dam"}
		{tags add "15_dam"}
		else tagged "12_dam"
		{tags remove "4_dam 12_dam"}
		{tags add "16_dam"}
		else tagged "13_dam"
		{tags remove "4_dam 13_dam"}
		{tags add "17_dam"}
		else tagged "14_dam"
		{tags remove "4_dam 14_dam"}
		{tags add "18_dam"}
		else tagged "15_dam"
		{tags remove "4_dam 15_dam"}
		{tags add "19_dam"}
		else tagged "16_dam"
		{tags remove "4_dam 16_dam"}
		{tags add "20_dam"}
		else tagged "17_dam"
		{tags remove "4_dam 17_dam"}
		{tags add "21_dam"}
		else tagged "18_dam"
		{tags remove "4_dam 18_dam"}
		{tags add "22_dam"}
		else tagged "19_dam"
		{tags remove "4_dam 19_dam"}
		{tags add "23_dam"}
		else tagged "20_dam"
		{tags remove "4_dam 20_dam"}
		{tags add "24_dam"}
		else tagged "21_dam"
		{tags remove "4_dam 21_dam"}
		{tags add "25_dam"}
		else tagged "22_dam"
		{tags remove "4_dam 22_dam"}
		{tags add "26_dam"}
		else tagged "23_dam"
		{tags remove "4_dam 23_dam"}
		{tags add "27_dam"}
		else tagged "24_dam"
		{tags remove "4_dam 24_dam"}
		{tags add "28_dam"}
		else tagged "25_dam"
		{tags remove "4_dam 25_dam"}
		{tags add "29_dam"}
		else tagged "26_dam"
		{tags remove "4_dam 26_dam"}
		{tags add "30_dam"}
		; 2026-11-29 (owner: "2.3 yes"): case (b) of robz_damage_counter_no_row, the total is lost: a total with no row in this
		;   step, or this step's double tag left over (no row took it). The tag "dam_no_row" carries it to the alert below.
		else tagged "27_dam"
		{tags add "dam_no_row"}
		else tagged "28_dam"
		{tags add "dam_no_row"}
		else tagged "29_dam"
		{tags add "dam_no_row"}
		else tagged "30_dam"
		{tags add "dam_no_row"}
		else tagged "31_dam"
		{tags add "dam_no_row"}
		else tagged "4_2_dam"
		{tags add "dam_no_row"}
		else
		; 2026-11-29 (owner: "2.3 yes"): case (a), the first counted hit: only the new 4_dam tag is present, no row is
		;   due and the total becomes 4. Quiet; was: the report and the alert below on every such hit (open item E-03).
	}
	; 2026-11-29 (owner: "2.3 yes"): the report and the alert of the old final else, now for case (b) only.
	{if tagged "dam_no_row"
		{tags remove "dam_no_row"}
		{damage_report "penetration" "<c(FF1F00)>Damage Counter: No Row For This Total<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 3: Report" (ERROR 3); notes/robz-script-alerts.md
		{con "ROBZ-ALERT robz_damage_counter_no_row: the damage counter step found no row for the vehicle total: a total past 30 or a left-over double tag (case b; the first counted hit has its own quiet branch since 2026-11-29), in damage_counter.inc 4_dam_add"}	; ALERT robz_damage_counter_no_row 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 3
	}
	{call "combat_capable_check"}
)

(define "robz_dam_row_5"
	{tags remove "0_dam"}
	{if tagged "1_dam"
		{tags remove "5_dam 1_dam"}
		{tags add "6_dam"}
		else tagged "2_dam"
		{tags remove "5_dam 2_dam"}
		{tags add "7_dam"}
		else tagged "3_dam"
		{tags remove "5_dam 3_dam"}
		{tags add "8_dam"}
		else tagged "4_dam"
		{tags remove "5_dam 4_dam"}
		{tags add "9_dam"}
		else tagged "5_2_dam"
		{tags remove "5_dam 5_2_dam"}
		{tags add "10_dam"}
		else tagged "6_dam"
		{tags remove "5_dam 6_dam"}
		{tags add "11_dam"}
		else tagged "7_dam"
		{tags remove "5_dam 7_dam"}
		{tags add "12_dam"}
		else tagged "8_dam"
		{tags remove "5_dam 8_dam"}
		{tags add "13_dam"}
		else tagged "9_dam"
		{tags remove "5_dam 9_dam"}
		{tags add "14_dam"}
		else tagged "10_dam"
		{tags remove "5_dam 10_dam"}
		{tags add "15_dam"}
		else tagged "11_dam"
		{tags remove "5_dam 11_dam"}
		{tags add "16_dam"}
		else tagged "12_dam"
		{tags remove "5_dam 12_dam"}
		{tags add "17_dam"}
		else tagged "13_dam"
		{tags remove "5_dam 13_dam"}
		{tags add "18_dam"}
		else tagged "14_dam"
		{tags remove "5_dam 14_dam"}
		{tags add "19_dam"}
		else tagged "15_dam"
		{tags remove "5_dam 15_dam"}
		{tags add "20_dam"}
		else tagged "16_dam"
		{tags remove "5_dam 16_dam"}
		{tags add "21_dam"}
		else tagged "17_dam"
		{tags remove "5_dam 17_dam"}
		{tags add "22_dam"}
		else tagged "18_dam"
		{tags remove "5_dam 18_dam"}
		{tags add "23_dam"}
		else tagged "19_dam"
		{tags remove "5_dam 19_dam"}
		{tags add "24_dam"}
		else tagged "20_dam"
		{tags remove "5_dam 20_dam"}
		{tags add "25_dam"}
		else tagged "21_dam"
		{tags remove "5_dam 21_dam"}
		{tags add "26_dam"}
		else tagged "22_dam"
		{tags remove "5_dam 22_dam"}
		{tags add "27_dam"}
		else tagged "23_dam"
		{tags remove "5_dam 23_dam"}
		{tags add "28_dam"}
		else tagged "24_dam"
		{tags remove "5_dam 24_dam"}
		{tags add "29_dam"}
		else tagged "25_dam"
		{tags remove "5_dam 25_dam"}
		{tags add "30_dam"}
		; 2026-11-29 (owner: "2.3 yes"): case (b) of robz_damage_counter_no_row, the total is lost: a total with no row in this
		;   step, or this step's double tag left over (no row took it). The tag "dam_no_row" carries it to the alert below.
		else tagged "26_dam"
		{tags add "dam_no_row"}
		else tagged "27_dam"
		{tags add "dam_no_row"}
		else tagged "28_dam"
		{tags add "dam_no_row"}
		else tagged "29_dam"
		{tags add "dam_no_row"}
		else tagged "30_dam"
		{tags add "dam_no_row"}
		else tagged "31_dam"
		{tags add "dam_no_row"}
		else tagged "5_2_dam"
		{tags add "dam_no_row"}
		else
		; 2026-11-29 (owner: "2.3 yes"): case (a), the first counted hit: only the new 5_dam tag is present, no row is
		;   due and the total becomes 5. Quiet; was: the report and the alert below on every such hit (open item E-03).
	}
	; 2026-11-29 (owner: "2.3 yes"): the report and the alert of the old final else, now for case (b) only.
	{if tagged "dam_no_row"
		{tags remove "dam_no_row"}
		{damage_report "penetration" "<c(FF1F00)>Damage Counter: No Row For This Total<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 3: Report" (ERROR 3); notes/robz-script-alerts.md
		{con "ROBZ-ALERT robz_damage_counter_no_row: the damage counter step found no row for the vehicle total: a total past 30 or a left-over double tag (case b; the first counted hit has its own quiet branch since 2026-11-29), in damage_counter.inc 5_dam_add"}	; ALERT robz_damage_counter_no_row 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 3
	}
	{call "combat_capable_check"}
)

(define "robz_dam_row_6"
	{tags remove "0_dam"}
	{if tagged "1_dam"
		{tags remove "6_dam 1_dam"}
		{tags add "7_dam"}
		else tagged "2_dam"
		{tags remove "6_dam 2_dam"}
		{tags add "8_dam"}
		else tagged "3_dam"
		{tags remove "6_dam 3_dam"}
		{tags add "9_dam"}
		else tagged "4_dam"
		{tags remove "6_dam 4_dam"}
		{tags add "10_dam"}
		else tagged "5_dam"
		{tags remove "6_dam 5_dam"}
		{tags add "11_dam"}
		else tagged "6_2_dam"
		{tags remove "6_dam 6_2_dam"}
		{tags add "12_dam"}
		else tagged "7_dam"
		{tags remove "6_dam 7_dam"}
		{tags add "13_dam"}
		else tagged "8_dam"
		{tags remove "6_dam 8_dam"}
		{tags add "14_dam"}
		else tagged "9_dam"
		{tags remove "6_dam 9_dam"}
		{tags add "15_dam"}
		else tagged "10_dam"
		{tags remove "6_dam 10_dam"}
		{tags add "16_dam"}
		else tagged "11_dam"
		{tags remove "6_dam 11_dam"}
		{tags add "17_dam"}
		else tagged "12_dam"
		{tags remove "6_dam 12_dam"}
		{tags add "18_dam"}
		else tagged "13_dam"
		{tags remove "6_dam 13_dam"}
		{tags add "19_dam"}
		else tagged "14_dam"
		{tags remove "6_dam 14_dam"}
		{tags add "20_dam"}
		else tagged "15_dam"
		{tags remove "6_dam 15_dam"}
		{tags add "21_dam"}
		else tagged "16_dam"
		{tags remove "6_dam 16_dam"}
		{tags add "22_dam"}
		else tagged "17_dam"
		{tags remove "6_dam 17_dam"}
		{tags add "23_dam"}
		else tagged "18_dam"
		{tags remove "6_dam 18_dam"}
		{tags add "24_dam"}
		else tagged "19_dam"
		{tags remove "6_dam 19_dam"}
		{tags add "25_dam"}
		else tagged "20_dam"
		{tags remove "6_dam 20_dam"}
		{tags add "26_dam"}
		else tagged "21_dam"
		{tags remove "6_dam 21_dam"}
		{tags add "27_dam"}
		else tagged "22_dam"
		{tags remove "6_dam 22_dam"}
		{tags add "28_dam"}
		else tagged "23_dam"
		{tags remove "6_dam 23_dam"}
		{tags add "29_dam"}
		else tagged "24_dam"
		{tags remove "6_dam 24_dam"}
		{tags add "30_dam"}
		; 2026-11-29 (owner: "2.3 yes"): case (b) of robz_damage_counter_no_row, the total is lost: a total with no row in this
		;   step, or this step's double tag left over (no row took it). The tag "dam_no_row" carries it to the alert below.
		else tagged "25_dam"
		{tags add "dam_no_row"}
		else tagged "26_dam"
		{tags add "dam_no_row"}
		else tagged "27_dam"
		{tags add "dam_no_row"}
		else tagged "28_dam"
		{tags add "dam_no_row"}
		else tagged "29_dam"
		{tags add "dam_no_row"}
		else tagged "30_dam"
		{tags add "dam_no_row"}
		else tagged "31_dam"
		{tags add "dam_no_row"}
		else tagged "6_2_dam"
		{tags add "dam_no_row"}
		else
		; 2026-11-29 (owner: "2.3 yes"): case (a), the first counted hit: only the new 6_dam tag is present, no row is
		;   due and the total becomes 6. Quiet; was: the report and the alert below on every such hit (open item E-03).
	}
	; 2026-11-29 (owner: "2.3 yes"): the report and the alert of the old final else, now for case (b) only.
	{if tagged "dam_no_row"
		{tags remove "dam_no_row"}
		{damage_report "penetration" "<c(FF1F00)>Damage Counter: No Row For This Total<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 3: Report" (ERROR 3); notes/robz-script-alerts.md
		{con "ROBZ-ALERT robz_damage_counter_no_row: the damage counter step found no row for the vehicle total: a total past 30 or a left-over double tag (case b; the first counted hit has its own quiet branch since 2026-11-29), in damage_counter.inc 6_dam_add"}	; ALERT robz_damage_counter_no_row 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 3
	}
	{call "combat_capable_check"}
)

(define "robz_dam_row_7"
	{tags remove "0_dam"}
	{if tagged "1_dam"
		{tags remove "7_dam 1_dam"}
		{tags add "8_dam"}
		else tagged "2_dam"
		{tags remove "7_dam 2_dam"}
		{tags add "9_dam"}
		else tagged "3_dam"
		{tags remove "7_dam 3_dam"}
		{tags add "10_dam"}
		else tagged "4_dam"
		{tags remove "7_dam 4_dam"}
		{tags add "11_dam"}
		else tagged "5_dam"
		{tags remove "7_dam 5_dam"}
		{tags add "12_dam"}
		else tagged "6_dam"
		{tags remove "7_dam 6_dam"}
		{tags add "13_dam"}
		else tagged "7_2_dam"
		{tags remove "7_dam 7_2_dam"}
		{tags add "14_dam"}
		else tagged "8_dam"
		{tags remove "7_dam 8_dam"}
		{tags add "15_dam"}
		else tagged "9_dam"
		{tags remove "7_dam 9_dam"}
		{tags add "16_dam"}
		else tagged "10_dam"
		{tags remove "7_dam 10_dam"}
		{tags add "17_dam"}
		else tagged "11_dam"
		{tags remove "7_dam 11_dam"}
		{tags add "18_dam"}
		else tagged "12_dam"
		{tags remove "7_dam 12_dam"}
		{tags add "19_dam"}
		else tagged "13_dam"
		{tags remove "7_dam 13_dam"}
		{tags add "20_dam"}
		else tagged "14_dam"
		{tags remove "7_dam 14_dam"}
		{tags add "21_dam"}
		else tagged "15_dam"
		{tags remove "7_dam 15_dam"}
		{tags add "22_dam"}
		else tagged "16_dam"
		{tags remove "7_dam 16_dam"}
		{tags add "23_dam"}
		else tagged "17_dam"
		{tags remove "7_dam 17_dam"}
		{tags add "24_dam"}
		else tagged "18_dam"
		{tags remove "7_dam 18_dam"}
		{tags add "25_dam"}
		else tagged "19_dam"
		{tags remove "7_dam 19_dam"}
		{tags add "26_dam"}
		else tagged "20_dam"
		{tags remove "7_dam 20_dam"}
		{tags add "27_dam"}
		else tagged "21_dam"
		{tags remove "7_dam 21_dam"}
		{tags add "28_dam"}
		else tagged "22_dam"
		{tags remove "7_dam 22_dam"}
		{tags add "29_dam"}
		else tagged "23_dam"
		{tags remove "7_dam 23_dam"}
		{tags add "30_dam"}
		; 2026-11-29 (owner: "2.3 yes"): case (b) of robz_damage_counter_no_row, the total is lost: a total with no row in this
		;   step, or this step's double tag left over (no row took it). The tag "dam_no_row" carries it to the alert below.
		else tagged "24_dam"
		{tags add "dam_no_row"}
		else tagged "25_dam"
		{tags add "dam_no_row"}
		else tagged "26_dam"
		{tags add "dam_no_row"}
		else tagged "27_dam"
		{tags add "dam_no_row"}
		else tagged "28_dam"
		{tags add "dam_no_row"}
		else tagged "29_dam"
		{tags add "dam_no_row"}
		else tagged "30_dam"
		{tags add "dam_no_row"}
		else tagged "31_dam"
		{tags add "dam_no_row"}
		else tagged "7_2_dam"
		{tags add "dam_no_row"}
		else
		; 2026-11-29 (owner: "2.3 yes"): case (a), the first counted hit: only the new 7_dam tag is present, no row is
		;   due and the total becomes 7. Quiet; was: the report and the alert below on every such hit (open item E-03).
	}
	; 2026-11-29 (owner: "2.3 yes"): the report and the alert of the old final else, now for case (b) only.
	{if tagged "dam_no_row"
		{tags remove "dam_no_row"}
		{damage_report "penetration" "<c(FF1F00)>Damage Counter: No Row For This Total<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 3: Report" (ERROR 3); notes/robz-script-alerts.md
		{con "ROBZ-ALERT robz_damage_counter_no_row: the damage counter step found no row for the vehicle total: a total past 30 or a left-over double tag (case b; the first counted hit has its own quiet branch since 2026-11-29), in damage_counter.inc 7_dam_add"}	; ALERT robz_damage_counter_no_row 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 3
	}
	{call "combat_capable_check"}
)

(define "robz_dam_row_8"
	{tags remove "0_dam"}
	{if tagged "1_dam"
		{tags remove "8_dam 1_dam"}
		{tags add "9_dam"}
		else tagged "2_dam"
		{tags remove "8_dam 2_dam"}
		{tags add "10_dam"}
		else tagged "3_dam"
		{tags remove "8_dam 3_dam"}
		{tags add "11_dam"}
		else tagged "4_dam"
		{tags remove "8_dam 4_dam"}
		{tags add "12_dam"}
		else tagged "5_dam"
		{tags remove "8_dam 5_dam"}
		{tags add "13_dam"}
		else tagged "6_dam"
		{tags remove "8_dam 6_dam"}
		{tags add "14_dam"}
		else tagged "7_dam"
		{tags remove "8_dam 7_dam"}
		{tags add "15_dam"}
		else tagged "8_2_dam"
		{tags remove "8_dam 8_2_dam"}
		{tags add "16_dam"}
		else tagged "9_dam"
		{tags remove "8_dam 9_dam"}
		{tags add "17_dam"}
		else tagged "10_dam"
		{tags remove "8_dam 10_dam"}
		{tags add "18_dam"}
		else tagged "11_dam"
		{tags remove "8_dam 11_dam"}
		{tags add "19_dam"}
		else tagged "12_dam"
		{tags remove "8_dam 12_dam"}
		{tags add "20_dam"}
		else tagged "13_dam"
		{tags remove "8_dam 13_dam"}
		{tags add "21_dam"}
		else tagged "14_dam"
		{tags remove "8_dam 14_dam"}
		{tags add "22_dam"}
		else tagged "15_dam"
		{tags remove "8_dam 15_dam"}
		{tags add "23_dam"}
		else tagged "16_dam"
		{tags remove "8_dam 16_dam"}
		{tags add "24_dam"}
		else tagged "17_dam"
		{tags remove "8_dam 17_dam"}
		{tags add "25_dam"}
		else tagged "18_dam"
		{tags remove "8_dam 18_dam"}
		{tags add "26_dam"}
		else tagged "19_dam"
		{tags remove "8_dam 19_dam"}
		{tags add "27_dam"}
		else tagged "20_dam"
		{tags remove "8_dam 20_dam"}
		{tags add "28_dam"}
		else tagged "21_dam"
		{tags remove "8_dam 21_dam"}
		{tags add "29_dam"}
		else tagged "22_dam"
		{tags remove "8_dam 22_dam"}
		{tags add "30_dam"}
		; 2026-11-29 (owner: "2.3 yes"): case (b) of robz_damage_counter_no_row, the total is lost: a total with no row in this
		;   step, or this step's double tag left over (no row took it). The tag "dam_no_row" carries it to the alert below.
		else tagged "23_dam"
		{tags add "dam_no_row"}
		else tagged "24_dam"
		{tags add "dam_no_row"}
		else tagged "25_dam"
		{tags add "dam_no_row"}
		else tagged "26_dam"
		{tags add "dam_no_row"}
		else tagged "27_dam"
		{tags add "dam_no_row"}
		else tagged "28_dam"
		{tags add "dam_no_row"}
		else tagged "29_dam"
		{tags add "dam_no_row"}
		else tagged "30_dam"
		{tags add "dam_no_row"}
		else tagged "31_dam"
		{tags add "dam_no_row"}
		else tagged "8_2_dam"
		{tags add "dam_no_row"}
		else
		; 2026-11-29 (owner: "2.3 yes"): case (a), the first counted hit: only the new 8_dam tag is present, no row is
		;   due and the total becomes 8. Quiet; was: the report and the alert below on every such hit (open item E-03).
	}
	; 2026-11-29 (owner: "2.3 yes"): the report and the alert of the old final else, now for case (b) only.
	{if tagged "dam_no_row"
		{tags remove "dam_no_row"}
		{damage_report "penetration" "<c(FF1F00)>Damage Counter: No Row For This Total<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 3: Report" (ERROR 3); notes/robz-script-alerts.md
		{con "ROBZ-ALERT robz_damage_counter_no_row: the damage counter step found no row for the vehicle total: a total past 30 or a left-over double tag (case b; the first counted hit has its own quiet branch since 2026-11-29), in damage_counter.inc 8_dam_add"}	; ALERT robz_damage_counter_no_row 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 3
	}
	{call "combat_capable_check"}
)

(define "robz_dam_row_9"
	{tags remove "0_dam"}
	{if tagged "1_dam"
		{tags remove "9_dam 1_dam"}
		{tags add "10_dam"}
		else tagged "2_dam"
		{tags remove "9_dam 2_dam"}
		{tags add "11_dam"}
		else tagged "3_dam"
		{tags remove "9_dam 3_dam"}
		{tags add "12_dam"}
		else tagged "4_dam"
		{tags remove "9_dam 4_dam"}
		{tags add "13_dam"}
		else tagged "5_dam"
		{tags remove "9_dam 5_dam"}
		{tags add "14_dam"}
		else tagged "6_dam"
		{tags remove "9_dam 6_dam"}
		{tags add "15_dam"}
		else tagged "7_dam"
		{tags remove "9_dam 7_dam"}
		{tags add "16_dam"}
		else tagged "8_dam"
		{tags remove "9_dam 8_dam"}
		{tags add "17_dam"}
		else tagged "9_2_dam"
		{tags remove "9_dam 9_2_dam"}
		{tags add "18_dam"}
		else tagged "10_dam"
		{tags remove "9_dam 10_dam"}
		{tags add "19_dam"}
		else tagged "11_dam"
		{tags remove "9_dam 11_dam"}
		{tags add "20_dam"}
		else tagged "12_dam"
		{tags remove "9_dam 12_dam"}
		{tags add "21_dam"}
		else tagged "13_dam"
		{tags remove "9_dam 13_dam"}
		{tags add "22_dam"}
		else tagged "14_dam"
		{tags remove "9_dam 14_dam"}
		{tags add "23_dam"}
		else tagged "15_dam"
		{tags remove "9_dam 15_dam"}
		{tags add "24_dam"}
		else tagged "16_dam"
		{tags remove "9_dam 16_dam"}
		{tags add "25_dam"}
		else tagged "17_dam"
		{tags remove "9_dam 17_dam"}
		{tags add "26_dam"}
		else tagged "18_dam"
		{tags remove "9_dam 18_dam"}
		{tags add "27_dam"}
		else tagged "19_dam"
		{tags remove "9_dam 19_dam"}
		{tags add "28_dam"}
		else tagged "20_dam"
		{tags remove "9_dam 20_dam"}
		{tags add "29_dam"}
		else tagged "21_dam"
		{tags remove "9_dam 21_dam"}
		{tags add "30_dam"}
		; 2026-11-29 (owner: "2.3 yes"): case (b) of robz_damage_counter_no_row, the total is lost: a total with no row in this
		;   step, or this step's double tag left over (no row took it). The tag "dam_no_row" carries it to the alert below.
		else tagged "22_dam"
		{tags add "dam_no_row"}
		else tagged "23_dam"
		{tags add "dam_no_row"}
		else tagged "24_dam"
		{tags add "dam_no_row"}
		else tagged "25_dam"
		{tags add "dam_no_row"}
		else tagged "26_dam"
		{tags add "dam_no_row"}
		else tagged "27_dam"
		{tags add "dam_no_row"}
		else tagged "28_dam"
		{tags add "dam_no_row"}
		else tagged "29_dam"
		{tags add "dam_no_row"}
		else tagged "30_dam"
		{tags add "dam_no_row"}
		else tagged "31_dam"
		{tags add "dam_no_row"}
		else tagged "9_2_dam"
		{tags add "dam_no_row"}
		else
		; 2026-11-29 (owner: "2.3 yes"): case (a), the first counted hit: only the new 9_dam tag is present, no row is
		;   due and the total becomes 9. Quiet; was: the report and the alert below on every such hit (open item E-03).
	}
	; 2026-11-29 (owner: "2.3 yes"): the report and the alert of the old final else, now for case (b) only.
	{if tagged "dam_no_row"
		{tags remove "dam_no_row"}
		{damage_report "penetration" "<c(FF1F00)>Damage Counter: No Row For This Total<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 3: Report" (ERROR 3); notes/robz-script-alerts.md
		{con "ROBZ-ALERT robz_damage_counter_no_row: the damage counter step found no row for the vehicle total: a total past 30 or a left-over double tag (case b; the first counted hit has its own quiet branch since 2026-11-29), in damage_counter.inc 9_dam_add"}	; ALERT robz_damage_counter_no_row 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 3
	}
	{call "combat_capable_check"}
)

(define "robz_dam_row_10"
	{tags remove "0_dam"}
	{if tagged "1_dam"
		{tags remove "10_dam 1_dam"}
		{tags add "11_dam"}
		else tagged "2_dam"
		{tags remove "10_dam 2_dam"}
		{tags add "12_dam"}
		else tagged "3_dam"
		{tags remove "10_dam 3_dam"}
		{tags add "13_dam"}
		else tagged "4_dam"
		{tags remove "10_dam 4_dam"}
		{tags add "14_dam"}
		else tagged "5_dam"
		{tags remove "10_dam 5_dam"}
		{tags add "15_dam"}
		else tagged "6_dam"
		{tags remove "10_dam 6_dam"}
		{tags add "16_dam"}
		else tagged "7_dam"
		{tags remove "10_dam 7_dam"}
		{tags add "17_dam"}
		else tagged "8_dam"
		{tags remove "10_dam 8_dam"}
		{tags add "18_dam"}
		else tagged "9_dam"
		{tags remove "10_dam 9_dam"}
		{tags add "19_dam"}
		else tagged "10_2_dam"
		{tags remove "10_dam 10_2_dam"}
		{tags add "20_dam"}
		else tagged "11_dam"
		{tags remove "10_dam 11_dam"}
		{tags add "21_dam"}
		else tagged "12_dam"
		{tags remove "10_dam 12_dam"}
		{tags add "22_dam"}
		else tagged "13_dam"
		{tags remove "10_dam 13_dam"}
		{tags add "23_dam"}
		else tagged "14_dam"
		{tags remove "10_dam 14_dam"}
		{tags add "24_dam"}
		else tagged "15_dam"
		{tags remove "10_dam 15_dam"}
		{tags add "25_dam"}
		else tagged "16_dam"
		{tags remove "10_dam 16_dam"}
		{tags add "26_dam"}
		else tagged "17_dam"
		{tags remove "10_dam 17_dam"}
		{tags add "27_dam"}
		else tagged "18_dam"
		{tags remove "10_dam 18_dam"}
		{tags add "28_dam"}
		else tagged "19_dam"
		{tags remove "10_dam 19_dam"}
		{tags add "29_dam"}
		else tagged "20_dam"
		{tags remove "10_dam 20_dam"}
		{tags add "30_dam"}
		; 2026-11-29 (owner: "2.3 yes"): case (b) of robz_damage_counter_no_row, the total is lost: a total with no row in this
		;   step, or this step's double tag left over (no row took it). The tag "dam_no_row" carries it to the alert below.
		else tagged "21_dam"
		{tags add "dam_no_row"}
		else tagged "22_dam"
		{tags add "dam_no_row"}
		else tagged "23_dam"
		{tags add "dam_no_row"}
		else tagged "24_dam"
		{tags add "dam_no_row"}
		else tagged "25_dam"
		{tags add "dam_no_row"}
		else tagged "26_dam"
		{tags add "dam_no_row"}
		else tagged "27_dam"
		{tags add "dam_no_row"}
		else tagged "28_dam"
		{tags add "dam_no_row"}
		else tagged "29_dam"
		{tags add "dam_no_row"}
		else tagged "30_dam"
		{tags add "dam_no_row"}
		else tagged "31_dam"
		{tags add "dam_no_row"}
		else tagged "10_2_dam"
		{tags add "dam_no_row"}
		else
		; 2026-11-29 (owner: "2.3 yes"): case (a), the first counted hit: only the new 10_dam tag is present, no row is
		;   due and the total becomes 10. Quiet; was: the report and the alert below on every such hit (open item E-03).
	}
	; 2026-11-29 (owner: "2.3 yes"): the report and the alert of the old final else, now for case (b) only.
	{if tagged "dam_no_row"
		{tags remove "dam_no_row"}
		{damage_report "penetration" "<c(FF1F00)>Damage Counter: No Row For This Total<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 3: Report" (ERROR 3); notes/robz-script-alerts.md
		{con "ROBZ-ALERT robz_damage_counter_no_row: the damage counter step found no row for the vehicle total: a total past 30 or a left-over double tag (case b; the first counted hit has its own quiet branch since 2026-11-29), in damage_counter.inc 10_dam_add"}	; ALERT robz_damage_counter_no_row 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 3
	}
	{call "combat_capable_check"}
)

; robz_dam_add: runs the table of the step that robz_dam_step asked for. The step tag goes first, so a later call starts clean.
; ALERT robz_dam_step_missing (2026-12-22): the event was called without a step tag, nothing is counted.
{on "robz_dam_add"
	{if tagged "robz_dam_s1"
		{tags remove "robz_dam_s1"}
		("robz_dam_row_1")
		else tagged "robz_dam_s2"
		{tags remove "robz_dam_s2"}
		("robz_dam_row_2")
		else tagged "robz_dam_s3"
		{tags remove "robz_dam_s3"}
		("robz_dam_row_3")
		else tagged "robz_dam_s4"
		{tags remove "robz_dam_s4"}
		("robz_dam_row_4")
		else tagged "robz_dam_s5"
		{tags remove "robz_dam_s5"}
		("robz_dam_row_5")
		else tagged "robz_dam_s6"
		{tags remove "robz_dam_s6"}
		("robz_dam_row_6")
		else tagged "robz_dam_s7"
		{tags remove "robz_dam_s7"}
		("robz_dam_row_7")
		else tagged "robz_dam_s8"
		{tags remove "robz_dam_s8"}
		("robz_dam_row_8")
		else tagged "robz_dam_s9"
		{tags remove "robz_dam_s9"}
		("robz_dam_row_9")
		else tagged "robz_dam_s10"
		{tags remove "robz_dam_s10"}
		("robz_dam_row_10")
		else
		{con "ROBZ-ALERT robz_dam_step_missing: the damage counter was called without a step tag robz_dam_s1 to robz_dam_s10, nothing counted, in damage_counter.inc robz_dam_add"}
	}
}

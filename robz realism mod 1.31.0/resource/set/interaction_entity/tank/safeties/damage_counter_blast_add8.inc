; retired 2026-11-29, see notes/robz-safety-redesign-plan.md Part 4 W1 (not included anywhere since W1)
{tags remove "0_dam_b"}
{if tagged "1_dam_b"
	{tags remove "8_dam_b 1_dam_b"}
	{tags add "9_dam_b"}
	else tagged "2_dam_b"
	{tags remove "8_dam_b 2_dam_b"}
	{tags add "10_dam_b"}
	else tagged "3_dam_b"
	{tags remove "8_dam_b 3_dam_b"}
	{tags add "11_dam_b"}
	else tagged "4_dam_b"
	{tags remove "8_dam_b 4_dam_b"}
	{tags add "12_dam_b"}
	else tagged "5_dam_b"
	{tags remove "8_dam_b 5_dam_b"}
	{tags add "13_dam_b"}
	else tagged "6_dam_b"
	{tags remove "8_dam_b 6_dam_b"}
	{tags add "14_dam_b"}
	else tagged "7_dam_b"
	{tags remove "8_dam_b 7_dam_b"}
	{tags add "15_dam_b"}
	else tagged "8_dam_b_2"	; 2026-11-29 (owner: "fix"): was "8_2_dam_b", a tag no script adds; blast_safety.inc adds "8_dam_b_2" (12 places) and the next line removes it, so this row never matched and a double 8 fell to robz_damage_counter_no_row; E:/arsenal-tmp/wave8/shatter.records.md
	{tags remove "8_dam_b 8_dam_b_2"}
	{tags add "16_dam_b"}
	else tagged "9_dam_b"
	{tags remove "8_dam_b 9_dam_b"}
	{tags add "17_dam_b"}
	else tagged "10_dam_b"
	{tags remove "8_dam_b 10_dam_b"}
	{tags add "18_dam_b"}
	else tagged "11_dam_b"
	{tags remove "8_dam_b 11_dam_b"}
	{tags add "19_dam_b"}
	; 2026-11-29 (owner: "2.3 yes"): case (b) of robz_damage_counter_no_row, the total is lost: a total with no row in this
	;   step, or this step's double tag left over (no row took it). The tag "dam_no_row" carries it to the alert below.
	else tagged "12_dam_b"
	{tags add "dam_no_row"}
	else tagged "13_dam_b"
	{tags add "dam_no_row"}
	else tagged "14_dam_b"
	{tags add "dam_no_row"}
	else tagged "15_dam_b"
	{tags add "dam_no_row"}
	else tagged "16_dam_b"
	{tags add "dam_no_row"}
	else tagged "17_dam_b"
	{tags add "dam_no_row"}
	else tagged "18_dam_b"
	{tags add "dam_no_row"}
	else tagged "19_dam_b"
	{tags add "dam_no_row"}
	else tagged "20_dam_b"
	{tags add "dam_no_row"}
	else tagged "21_dam_b"
	{tags add "dam_no_row"}
	else tagged "8_dam_b_2"
	{tags add "dam_no_row"}
	else
	; 2026-11-29 (owner: "2.3 yes"): case (a), the first counted blast: only the new 8_dam_b tag is present, no row is
	;   due and the total becomes 8. Quiet; was: the report and the alert below on every such hit (open item E-03).
}
; 2026-11-29 (owner: "2.3 yes"): the report and the alert of the old final else, now for case (b) only.
{if tagged "dam_no_row"
	{tags remove "dam_no_row"}
	{damage_report "body" "<c(FF1F00)>Damage Counter: No Row For This Total<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 3: Report" (ERROR 3); notes/robz-script-alerts.md
	{con "ROBZ-ALERT robz_damage_counter_no_row: the blast counter step +8 found no row for the vehicle blast total: a total past the table or a left-over double tag (case b; the first counted blast has its own quiet branch since 2026-11-29), in damage_counter_blast_add8.inc, included in tank.inc blast_hit"}	; ALERT robz_damage_counter_no_row 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 3
}
{delay 0.01
	("delay_tag" a(combat_capable_check_blast))
}

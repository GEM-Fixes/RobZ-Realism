{tags remove "0_dam_b"}
{if tagged "1_dam_b"
	{tags remove "10_dam_b 1_dam_b"}
	{tags add "11_dam_b"}
	else tagged "2_dam_b"
	{tags remove "10_dam_b 2_dam_b"}
	{tags add "12_dam_b"}
	else tagged "3_dam_b"
	{tags remove "10_dam_b 3_dam_b"}
	{tags add "13_dam_b"}
	else tagged "4_dam_b"
	{tags remove "10_dam_b 4_dam_b"}
	{tags add "14_dam_b"}
	else tagged "5_dam_b"
	{tags remove "10_dam_b 5_dam_b"}
	{tags add "15_dam_b"}
	else tagged "6_dam_b"
	{tags remove "10_dam_b 6_dam_b"}
	{tags add "16_dam_b"}
	else tagged "7_dam_b"
	{tags remove "10_dam_b 7_dam_b"}
	{tags add "17_dam_b"}
	else tagged "8_dam_b"
	{tags remove "10_dam_b 8_dam_b"}
	{tags add "18_dam_b"}
	else tagged "9_dam_b"
	{tags remove "10_dam_b 9_dam_b"}
	{tags add "19_dam_b"}
	else tagged "10_dam_b_2"
	{tags remove "10_dam_b 10_dam_b_2"}
	{tags add "20_dam_b"}
	else tagged "11_dam_b"
	{tags remove "10_dam_b 11_dam_b"}
	{tags add "21_dam_b"}
	else
	{damage_report "body" "<c(FF1F00)>Damage Counter: No Row For This Total<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 3: Report" (ERROR 3); notes/robz-script-alerts.md
	{con "ROBZ-ALERT robz_damage_counter_no_row: the blast counter step +10 found no row for the vehicle blast total: the first counted blast of this step, or a total past the table, in damage_counter_blast_add10.inc, included in tank.inc blast_hit"}	; ALERT robz_damage_counter_no_row 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 3
}
{delay 0.01
	("delay_tag" a(combat_capable_check_blast))
}


{on "combat_capable_check"
	{if tagged "10_dam"
		; 2026-12-11 owner: "Remove both" (No Sustained Damage and Near Ineffective text). Was: {damage_report "x" "<c(FF1F00)>Near Ineffective From Total Damage<c(FFFFFF)>"}
		else tagged "9_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "x" "<c(FF1F00)>90% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "8_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "x" "<c(FF1F00)>80% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "7_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "x" "<c(FF1F00)>70% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "6_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "x" "<c(FF1F00)>60% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "5_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "x" "<c(FF1F00)>50% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "4_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "x" "<c(FF1F00)>40% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "3_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "x" "<c(FF1F00)>30% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "2_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "x" "<c(FF1F00)>20% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "1_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "x" "<c(FF1F00)>10% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "0_dam"
		; 2026-12-11 owner: "Remove both" (No Sustained Damage and Near Ineffective text). Was: {damage_report "x" "<c(FF1F00)>No Sustained Damage<c(FFFFFF)>"}
		else tagged "11_dam"
		{call "break"}
		else tagged "12_dam"
		{call "break"}
		else tagged "13_dam"
		{call "break"}
		else tagged "14_dam"
		{call "break"}
		else tagged "15_dam"
		{call "break"}
		else tagged "16_dam"
		{call "break"}
		else tagged "17_dam"
		{call "break"}
		else tagged "18_dam"
		{call "break"}
		else tagged "19_dam"
		{call "break"}
		else tagged "20_dam"
		{call "break"}
		else tagged "21_dam"
		{call "break"}
		else tagged "22_dam"
		{call "break"}
		else tagged "23_dam"
		{call "break"}
		else tagged "24_dam"
		{call "break"}
		else tagged "25_dam"
		{call "break"}
		else tagged "26_dam"
		{call "break"}
		else tagged "27_dam"
		{call "break"}
		else tagged "28_dam"
		{call "break"}
		else tagged "29_dam"
		{call "break"}
		else tagged "30_dam"
		{call "break"}
		else
		{damage_report "x" "<c(FF1F00)>Damage Check: No Total Damage Tag<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 1: Report" (ERROR 1); notes/robz-script-alerts.md
		{con "ROBZ-ALERT robz_damage_check_no_total: the combat check found no total-damage tag 0_dam to 30_dam on the structure, in combat_capable_check_fortify.inc combat_capable_check"}	; ALERT robz_damage_check_no_total 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 1
	}
	{delay 0.25
		{tags remove "blasted"}
	}
}

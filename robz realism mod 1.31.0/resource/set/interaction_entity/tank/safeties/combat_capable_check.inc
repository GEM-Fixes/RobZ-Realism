; 2026-11-29 W2 (owner: "31.4 drop"; O4 knocked out = crew bails as today and the vehicle is dead): mp_destroy
;   after the last crew_emit. Was: tag-only knock-out, the hull stayed a live target.
; ALERT robz_pierce_ko_twice (2026-11-29): the pierce knock-out ran on a vehicle already tagged destroyed - the
;   wear pool or another knock-out came first. The body is skipped and only mp_destroy runs (review fixes A4).
; 2026-12-04 owner: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems from a high level." (review fixes A4):
;   the body runs only on a vehicle not yet knocked out. On one already knocked out only mp_destroy runs: a no-op
;   when it ran already (its body_destroyed guard), else it makes the wreck of a tag-only knock-out (turret_destroyed,
;   fuel_fire_2 of tank/general_scripts_defines.inc). Was: the body ran again (second report, crew emit, mp_destroy).
{on "cumulative_damage_knockout"
	{if tagged "destroyed"
		{con "ROBZ-ALERT robz_pierce_ko_twice: the pierce knock-out ran on a vehicle already knocked out, body skipped, mp_destroy only, in combat_capable_check.inc cumulative_damage_knockout"}
		{call "mp_destroy"}
		else
		; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the one knock-out line of robz_endstate.inc, part tag end, red Knocked Out: Crew Bailing, once per vehicle; and "knocked out can pop up after hull destroyed": no line when the vehicle already has its end line. Was: {damage_report "penetration" "<c(FF1F00)>Knocked Out From Total Damage<c(FFFFFF)>"}
		("robz_end_ko")
		{reset_manual_control}
		{able select 0}
		{able repaired 0}
		{call "notify_break"}
		{tags add "destroyed"}
		{delay 3 1
			{call "engine stop view"}
			{crew_emit}
			{delay 2
				{crew_emit}
			}
			{delay 4
				{crew_emit}
			}
			{delay 6
				{crew_emit}
			}
			{delay 7 {call "mp_destroy"}}	; W2 O4: after the last crew_emit [T]
		}
	}
}


{on "combat_capable_check"
	; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." and "knocked out can pop up after hull destroyed" (job popfix1, path g): no damage-check line (Degraded, Early Bailing, a second knock-out) and no crew emit on a vehicle that already has its end line (tag robz_end, robz_endstate.inc). The lines inside keep their old indent. Was: the body ran on wrecks too
	{if not tagged "robz_end"
	{if tagged "10_dam"
		; 2026-12-06 owner: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its about to die." (job popfix1): the intact-bail line of robz_endstate.inc, part tag end, yellow Crew Bailing: Vehicle Intact; and "knocked out can pop up after hull destroyed": no line on a knocked out or destroyed vehicle (robz_end_bail_on_dead alert instead). Was: {damage_report "penetration" "<c(FF1F00)>Near Ineffective From Total Damage - Early Bailing<c(FFFFFF)>"}
		("robz_end_bail")
		{crew_emit}
		{delay 2
			{crew_emit}
		}
		{delay 4
			{crew_emit}
		}
		{delay 6
			{crew_emit}
		}
		else tagged "9_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "penetration" "<c(FF1F00)>90% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "8_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "penetration" "<c(FF1F00)>80% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "7_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "penetration" "<c(FF1F00)>70% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "6_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "penetration" "<c(FF1F00)>60% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "5_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "penetration" "<c(FF1F00)>50% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "4_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "penetration" "<c(FF1F00)>40% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "3_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "penetration" "<c(FF1F00)>30% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "2_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "penetration" "<c(FF1F00)>20% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "1_dam"
		; 2026-12-11 owner: "remove only the text pop up for degraded". Was: {damage_report "penetration" "<c(FF1F00)>10% Degraded From Total Damage<c(FFFFFF)>"}
		else tagged "0_dam"
		; 2026-12-11 owner: "Remove both" (No Sustained Damage and Near Ineffective text). Was: {damage_report "penetration" "<c(FF1F00)>No Sustained Damage<c(FFFFFF)>"}
		else tagged "11_dam"
		{call "cumulative_damage_knockout"}
		else tagged "12_dam"
		{call "cumulative_damage_knockout"}
		else tagged "13_dam"
		{call "cumulative_damage_knockout"}
		else tagged "14_dam"
		{call "cumulative_damage_knockout"}
		else tagged "15_dam"
		{call "cumulative_damage_knockout"}
		else tagged "16_dam"
		{call "cumulative_damage_knockout"}
		else tagged "17_dam"
		{call "cumulative_damage_knockout"}
		else tagged "18_dam"
		{call "cumulative_damage_knockout"}
		else tagged "19_dam"
		{call "cumulative_damage_knockout"}
		else tagged "20_dam"
		{call "cumulative_damage_knockout"}
		else tagged "21_dam"
		{call "cumulative_damage_knockout"}
		else tagged "22_dam"
		{call "cumulative_damage_knockout"}
		else tagged "23_dam"
		{call "cumulative_damage_knockout"}
		else tagged "24_dam"
		{call "cumulative_damage_knockout"}
		else tagged "25_dam"
		{call "cumulative_damage_knockout"}
		else tagged "26_dam"
		{call "cumulative_damage_knockout"}
		else tagged "27_dam"
		{call "cumulative_damage_knockout"}
		else tagged "28_dam"
		{call "cumulative_damage_knockout"}
		else tagged "29_dam"
		{call "cumulative_damage_knockout"}
		else tagged "30_dam"
		{call "cumulative_damage_knockout"}
		else
		{damage_report "penetration" "<c(FF1F00)>Damage Check: No Total Damage Tag<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 1: Report" (ERROR 1); notes/robz-script-alerts.md
		{con "ROBZ-ALERT robz_damage_check_no_total: the combat check found no total-damage tag 0_dam to 30_dam on the vehicle, in combat_capable_check.inc combat_capable_check"}	; ALERT robz_damage_check_no_total 2026-11-29 (owner: "3 yes but give them more appropriate names"): game.log line for the report above, was ERROR 1
	}
	}	; popfix1 2026-12-06: end of the robz_end guard opened at the top of this handler
	{delay 0.25
		{tags remove "pierced_cumulative"}
	}
}

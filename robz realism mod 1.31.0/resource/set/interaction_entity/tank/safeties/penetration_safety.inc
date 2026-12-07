{on pierce
	; 2026-12-06 owner: "Halftracks still show the % degraded from rifle fire" (job scrfix1, diagnosis degr1): only HMG rounds (stuff hmgun or bullet15) add to the damage count; pistol and rifle calibre add nothing. Was: every bullet pierce of a body, turret or engine volume added 1 (10 percent Degraded per pierce, knock-out at 11).
	; ALERT robz_pierce_count_tag_stale (2026-12-06, job scrfix1): see notes/robz-script-alerts.md
	{if stuff "bullet"
		{if tagged "pc_hm" {tags remove "pc_hm"} {con "ROBZ-ALERT robz_pierce_count_tag_stale: tag pc_hm was still on the vehicle at the next bullet pierce, its remove did not run, in penetration_safety.inc on pierce"}}
		{if stuff "hmgun"
			{tags add "pc_hm"}
			else stuff "bullet15"
			{tags add "pc_hm"}
		}
		{if tagged "pc_hm"
		{if volume "body"
			{if not tagged "1_dam"
				{tags add "1_dam"}
				{call "1_dam_add"}
				else
				{tags add "1_2_dam"}
				{call "1_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "1_dam"
				{tags add "1_dam"}
				{call "1_dam_add"}
				else
				{tags add "1_2_dam"}
				{call "1_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "1_dam"
				{tags add "1_dam"}
				{call "1_dam_add"}
				else
				{tags add "1_2_dam"}
				{call "1_dam_add"}
			}
		}
		}	; 2026-12-06 owner: "Halftracks still show the % degraded from rifle fire" (job scrfix1, diagnosis degr1): end of the HMG-only count
		{tags remove "pc_hm"}
		else stuff "ptr"
		{if volume "body"
			{if not tagged "2_dam"
				{tags add "2_dam"}
				{call "2_dam_add"}
				else
				{tags add "2_2_dam"}
				{call "2_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "2_dam"
				{tags add "2_dam"}
				{call "2_dam_add"}
				else
				{tags add "2_2_dam"}
				{call "2_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "2_dam"
				{tags add "2_dam"}
				{call "2_dam_add"}
				else
				{tags add "2_2_dam"}
				{call "2_dam_add"}
			}
		}
		else stuff "20mm"
		{if volume "body"
			{if not tagged "2_dam"
				{tags add "2_dam"}
				{call "2_dam_add"}
				else
				{tags add "2_2_dam"}
				{call "2_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "2_dam"
				{tags add "2_dam"}
				{call "2_dam_add"}
				else
				{tags add "2_2_dam"}
				{call "2_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "2_dam"
				{tags add "2_dam"}
				{call "2_dam_add"}
				else
				{tags add "2_2_dam"}
				{call "2_dam_add"}
			}
		}
		else stuff "shell_minimum"
		{if volume "body"
			{if not tagged "3_dam"
				{tags add "3_dam"}
				{call "3_dam_add"}
				else
				{tags add "3_2_dam"}
				{call "3_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "3_dam"
				{tags add "3_dam"}
				{call "3_dam_add"}
				else
				{tags add "3_2_dam"}
				{call "3_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "3_dam"
				{tags add "3_dam"}
				{call "3_dam_add"}
				else
				{tags add "3_2_dam"}
				{call "3_dam_add"}
			}
		}
		else stuff "shell_small_no_filler"
		{if volume "body"
			{if not tagged "3_dam"
				{tags add "3_dam"}
				{call "3_dam_add"}
				else
				{tags add "3_2_dam"}
				{call "3_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "3_dam"
				{tags add "3_dam"}
				{call "3_dam_add"}
				else
				{tags add "3_2_dam"}
				{call "3_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "3_dam"
				{tags add "3_dam"}
				{call "3_dam_add"}
				else
				{tags add "3_2_dam"}
				{call "3_dam_add"}
			}
		}
		else stuff "shell_small_apcr"
		{if volume "body"
			{if not tagged "3_dam"
				{tags add "3_dam"}
				{call "3_dam_add"}
				else
				{tags add "3_2_dam"}
				{call "3_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "3_dam"
				{tags add "3_dam"}
				{call "3_dam_add"}
				else
				{tags add "3_2_dam"}
				{call "3_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "3_dam"
				{tags add "3_dam"}
				{call "3_dam_add"}
				else
				{tags add "3_2_dam"}
				{call "3_dam_add"}
			}
		}
		else stuff "shell_small"
		{if volume "body"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		else stuff "shell_medium_no_filler"
		{if volume "body"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		else stuff "shell_medium_apcr"
		{if volume "body"
			{if not tagged "3_dam"
				{tags add "3_dam"}
				{call "3_dam_add"}
				else
				{tags add "3_2_dam"}
				{call "3_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "3_dam"
				{tags add "3_dam"}
				{call "3_dam_add"}
				else
				{tags add "3_2_dam"}
				{call "3_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "3_dam"
				{tags add "3_dam"}
				{call "3_dam_add"}
				else
				{tags add "3_2_dam"}
				{call "3_dam_add"}
			}
		}
		else stuff "shell_medium"
		{if volume "body"
			{if not tagged "5_dam"
				{tags add "5_dam"}
				{call "5_dam_add"}
				else
				{tags add "5_2_dam"}
				{call "5_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "5_dam"
				{tags add "5_dam"}
				{call "5_dam_add"}
				else
				{tags add "5_2_dam"}
				{call "5_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "5_dam"
				{tags add "5_dam"}
				{call "5_dam_add"}
				else
				{tags add "5_2_dam"}
				{call "5_dam_add"}
			}
		}
		else stuff "heat_small"
		{if volume "body"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		else stuff "shell_big_no_filler"	; 2026-11-29 (owner: "Add the big caliber no filler and fit it in design"): one step below shell_big (7 -> 6), as small 4 -> 3 and medium 5 -> 4
		{if stuff "shell_big" {con "ROBZ-ALERT robz_pierce_class_both_big: a round with both shell_big and shell_big_no_filler pierced a vehicle: the class files roll both odds blocks, in penetration_safety.inc on pierce"}}	; ALERT robz_pierce_class_both_big 2026-11-29 (owner: "1 yes", alerts that cost a small test or one timer per shot), notes/robz-script-alerts.md: one test per no-filler big pierce
		{if volume "body"
			{if not tagged "6_dam"
				{tags add "6_dam"}
				{call "6_dam_add"}
				else
				{tags add "6_2_dam"}
				{call "6_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "6_dam"
				{tags add "6_dam"}
				{call "6_dam_add"}
				else
				{tags add "6_2_dam"}
				{call "6_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "6_dam"
				{tags add "6_dam"}
				{call "6_dam_add"}
				else
				{tags add "6_2_dam"}
				{call "6_dam_add"}
			}
		}
		else stuff "shell_big_apcr"
		{if volume "body"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		else stuff "shell_big"
		{if volume "body"
			{if not tagged "7_dam"
				{tags add "7_dam"}
				{call "7_dam_add"}
				else
				{tags add "7_2_dam"}
				{call "7_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "7_dam"
				{tags add "7_dam"}
				{call "7_dam_add"}
				else
				{tags add "7_2_dam"}
				{call "7_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "7_dam"
				{tags add "7_dam"}
				{call "7_dam_add"}
				else
				{tags add "7_2_dam"}
				{call "7_dam_add"}
			}
		}
		else stuff "heat_medium"
		{if volume "body"
			{if not tagged "6_dam"
				{tags add "6_dam"}
				{call "6_dam_add"}
				else
				{tags add "6_2_dam"}
				{call "6_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "6_dam"
				{tags add "6_dam"}
				{call "6_dam_add"}
				else
				{tags add "6_2_dam"}
				{call "6_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "6_dam"
				{tags add "6_dam"}
				{call "6_dam_add"}
				else
				{tags add "6_2_dam"}
				{call "6_dam_add"}
			}
		}
		else stuff "shell_verybig"
		{if volume "body"
			{if not tagged "9_dam"
				{tags add "9_dam"}
				{call "9_dam_add"}
				else
				{tags add "9_2_dam"}
				{call "9_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "9_dam"
				{tags add "9_dam"}
				{call "9_dam_add"}
				else
				{tags add "9_2_dam"}
				{call "9_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "9_dam"
				{tags add "9_dam"}
				{call "9_dam_add"}
				else
				{tags add "9_2_dam"}
				{call "9_dam_add"}
			}
		}
		else stuff "heat_big"
		{if volume "body"
			{if not tagged "8_dam"
				{tags add "8_dam"}
				{call "8_dam_add"}
				else
				{tags add "8_2_dam"}
				{call "8_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "8_dam"
				{tags add "8_dam"}
				{call "8_dam_add"}
				else
				{tags add "8_2_dam"}
				{call "8_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "8_dam"
				{tags add "8_dam"}
				{call "8_dam_add"}
				else
				{tags add "8_2_dam"}
				{call "8_dam_add"}
			}
		}
		else stuff "shell_maximum"
		{if volume "body"
			{if not tagged "10_dam"
				{tags add "10_dam"}
				{call "10_dam_add"}
				else
				{tags add "10_2_dam"}
				{call "10_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "10_dam"
				{tags add "10_dam"}
				{call "10_dam_add"}
				else
				{tags add "10_2_dam"}
				{call "10_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "10_dam"
				{tags add "10_dam"}
				{call "10_dam_add"}
				else
				{tags add "10_2_dam"}
				{call "10_dam_add"}
			}
		}
		else stuff "cumulative_charge"
		{if volume "body"
			{if not tagged "6_dam"
				{tags add "6_dam"}
				{call "6_dam_add"}
				else
				{tags add "6_2_dam"}
				{call "6_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "6_dam"
				{tags add "6_dam"}
				{call "6_dam_add"}
				else
				{tags add "6_2_dam"}
				{call "6_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "6_dam"
				{tags add "6_dam"}
				{call "6_dam_add"}
				else
				{tags add "6_2_dam"}
				{call "6_dam_add"}
			}
		}
		else stuff "cumulative_tiny"
		{if volume "body"
			{if not tagged "2_dam"
				{tags add "2_dam"}
				{call "2_dam_add"}
				else
				{tags add "2_2_dam"}
				{call "2_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "2_dam"
				{tags add "2_dam"}
				{call "2_dam_add"}
				else
				{tags add "2_2_dam"}
				{call "2_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "2_dam"
				{tags add "2_dam"}
				{call "2_dam_add"}
				else
				{tags add "2_2_dam"}
				{call "2_dam_add"}
			}
		}
		else stuff "cumulative_small"
		{if volume "body"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "4_dam"
				{tags add "4_dam"}
				{call "4_dam_add"}
				else
				{tags add "4_2_dam"}
				{call "4_dam_add"}
			}
		}
		else stuff "cumulative"
		{if volume "body"
			{if not tagged "6_dam"
				{tags add "6_dam"}
				{call "6_dam_add"}
				else
				{tags add "6_2_dam"}
				{call "6_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "6_dam"
				{tags add "6_dam"}
				{call "6_dam_add"}
				else
				{tags add "6_2_dam"}
				{call "6_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "6_dam"
				{tags add "6_dam"}
				{call "6_dam_add"}
				else
				{tags add "6_2_dam"}
				{call "6_dam_add"}
			}
		}
		else stuff "cumulative_big"
		{if volume "body"
			{if not tagged "8_dam"
				{tags add "8_dam"}
				{call "8_dam_add"}
				else
				{tags add "8_2_dam"}
				{call "8_dam_add"}
			}
		}
		{if volume "turret"
			{if not tagged "8_dam"
				{tags add "8_dam"}
				{call "8_dam_add"}
				else
				{tags add "8_2_dam"}
				{call "8_dam_add"}
			}
		}
		{if volume "engine"
			{if not tagged "8_dam"
				{tags add "8_dam"}
				{call "8_dam_add"}
				else
				{tags add "8_2_dam"}
				{call "8_dam_add"}
			}
		}
		else
		{damage_report "penetration" "<c(FF1F00)>Hit Check: Round Has No Damage Class<c(FFFFFF)>"}	; 2026-11-29 (owner: "3 yes but give them more appropriate names"): renamed, was "ERROR 2: Report" (ERROR 2); notes/robz-script-alerts.md
		{con "ROBZ-ALERT robz_pierce_class_missing: a piercing round with none of the 23 class tags reached a vehicle, in penetration_safety.inc on pierce, ERROR 2"}	; ALERT robz_pierce_class_missing (2026-11-29, notes/robz-script-alerts.md): logs the owner's ERROR 2 to game.log; the on-screen report shows only to the vehicle's own player
	}
	{tags add "pierced_cumulative"}
}

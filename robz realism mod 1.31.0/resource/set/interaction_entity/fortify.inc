{"trench"
	(include "fortify/damage_counter_fortify.inc")
	(include "fortify/combat_capable_check_fortify.inc")
	{on blast_hit
		{if min_energy 0.0002	; ring-energy guard 2026-11-29: canister rings (energy codes 0.000105-0.000195, dummy.inc canister_carrier_*) skip this handler: they set the "blasted" lock below before any energy test (same as review R3). min_energy is strictly greater (eIA_If.cpp:406), the same line as the human.inc dispatcher; no new flag name (review R1)
		; 2026-12-03 (owner: "Assign relevant broken models into them, if none are present then just flatten them like how the trenches in the trench script do. They also need appropriate realistic damange handling."):
		;   a broken piece wears its _x model, which has no volume, so no blast should reach it. One that does kept a volume of
		;   the living model: no _x entity (game.log SetSkeleton() failed), or the _x model keeps the bone the volume hangs on
		;   (eVolumes::Relink keeps it). The "blasted" lock leaves out the other layers of the shell that broke it. Once per piece.
		{if "broken"
			{if not tagged "blasted"
				{if not tagged "robz_trench_hit_told"
					{tags add "robz_trench_hit_told"}
					{con "ROBZ-ALERT robz_trench_hit_after_break: a blast reached a fortify piece that is already broken, in fortify.inc trench blast_hit: a volume of the living model outlived set_skeleton _x (no _x entity, or the _x model keeps its bone), told once per piece"}
				}
			}
		}
		{if tagged "trench_weak"
			{if min_energy 5  ;75
				{tags add "blasted"}	; 2026-12-03 (owner: "Assign relevant broken models into them, if none are present then just flatten them like how the trenches in the trench script do. They also need appropriate realistic damange handling."): added, the lock keeps the other layers of this shell out of robz_trench_hit_after_break
				{call "break"}
				else min_energy 4 ;50mm
				{if not tagged "blasted"
					{tags add "blasted"}
					{if not tagged "6_dam"
						{tags add "6_dam"}
						{call "6_dam_add"}
						else
						{tags add "6_2_dam"}
						{call "6_dam_add"}
					}
				}
			}
			; 2026-12-03 (owner: "Assign relevant broken models into them, if none are present then just flatten them like how the trenches in the trench script do. They also need appropriate realistic damange handling."):
			;   three piece kinds by tag (tag classes at the end of this file), estimates [E], reasoning in
			;   E:/arsenal-tmp/wave23/fortify.records.md. Energy = blast_hit value (strictly greater). Direct hit energies of the
			;   mod HE: 50/57 mm 1.9-2.0, 76 mm 3.9, 75 mm 4.0, 105 mm 6.8-7.5, 122 mm 8.6, 150/152 mm 10.7-14, 203 mm 24.1;
			;   105 mm HEAT 6.5; AP and APCR shot 0 (area 0 0), their 1.2 layer only. Bullets never: blast only.
			;   Unlike the default steps below, the bunker and ditch steps take the lock only when a hit counts.
			else tagged "trench_fragile"	; bonfire: any shell, mortar bomb or grenade bursting on or right beside it (0.5 leaves out the 0.1 outer rings only)
			{if min_energy 0.5
				{tags add "blasted"}
				{call "break"}
			}
			else tagged "trench_bunker"	; earth floor of a log and earth bunker: one 122 mm or heavier, two 105 mm or six 75 mm direct hits cave it in; 57 mm and lighter nothing
			{if min_energy 8.5 ;122 direct hit and heavier
				{tags add "blasted"}
				{call "break"}
				else min_energy 5 ;105 direct hit
				{if not tagged "blasted"
					{tags add "blasted"}
					{if not tagged "6_dam"
						{tags add "6_dam"}
						{call "6_dam_add"}
						else
						{tags add "6_2_dam"}
						{call "6_dam_add"}
					}
				}
				else min_energy 4 ;75 direct hit
				{if not tagged "blasted"
					{tags add "blasted"}
					{if not tagged "2_dam"
						{tags add "2_dam"}
						{call "2_dam_add"}
						else
						{tags add "2_2_dam"}
						{call "2_dam_add"}
					}
				}
			}
			else tagged "trench_ditch"	; anti-tank ditch: only 122 mm and heavier count; four 122 to 152 mm or two 203 mm direct hits flatten it
			{if min_energy 14 ;203 direct hit
				{if not tagged "blasted"
					{tags add "blasted"}
					{if not tagged "6_dam"
						{tags add "6_dam"}
						{call "6_dam_add"}
						else
						{tags add "6_2_dam"}
						{call "6_dam_add"}
					}
				}
				else min_energy 8.5 ;122 to 152 direct hit
				{if not tagged "blasted"
					{tags add "blasted"}
					{if not tagged "3_dam"
						{tags add "3_dam"}
						{call "3_dam_add"}
						else
						{tags add "3_2_dam"}
						{call "3_dam_add"}
					}
				}
			}
			else
			; 2026-12-22 (owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"):
			;   B-21: the lock "blasted" is set only by a step that counts. Was: set before the first step, so a 20 mm Flak
			;     burst (energy 0.1 and up) shut out a heavy shell for 0.3 s. One shell still counts once: its layers arrive
			;     in the same moment, the first layer that counts sets the lock.
			;   B-22: 149 to 170 mm shells (tags size_big and shell_maximum) count 8, not 6 as 122 mm. Was: 8 only above
			;     energy 14, which the 14 of a 152 or 155 mm shell never passes. A piece breaks above 10. The steps follow the
			;     filler: 75 mm 0.65 kg 1, 105 mm 2.2 kg 3, 122 mm 3.7 kg 6, 150 to 155 mm 4.3 to 6.9 kg 8, 203 mm 15 kg breaks it.
			{if not tagged "blasted"
				{if min_energy 24 ;203 direct hit
					{tags add "blasted"}
					{call "break"}
					else min_energy 14 ;above 155: 170 mm, 15 cm sIG 33, heavy rockets
					{tags add "blasted"}
					{if not tagged "8_dam"
						{tags add "8_dam"}
						{call "8_dam_add"}
						else
						{tags add "8_2_dam"}
						{call "8_dam_add"}
					}
					else min_energy 8.5 ;122, and 149 to 155 by their tags
					{tags add "blasted"}
					{if stuff "shell_super"	; the M31 rocket has the two tags below as well, but in this step it is only its near burst: 6 as before
						{if not tagged "6_dam"
							{tags add "6_dam"}
							{call "6_dam_add"}
							else
							{tags add "6_2_dam"}
							{call "6_dam_add"}
						}
						else stuff "size_big shell_maximum"	; the tags keep out the wide second layer of 183 mm and up (size_maximum), a near burst
						{if not tagged "8_dam"
							{tags add "8_dam"}
							{call "8_dam_add"}
							else
							{tags add "8_2_dam"}
							{call "8_dam_add"}
						}
						else not tagged "6_dam"
						{tags add "6_dam"}
						{call "6_dam_add"}
						else
						{tags add "6_2_dam"}
						{call "6_dam_add"}
					}
					else min_energy 7.5 ;128
					{tags add "blasted"}
					{if not tagged "4_dam"
						{tags add "4_dam"}
						{call "4_dam_add"}
						else
						{tags add "4_2_dam"}
						{call "4_dam_add"}
					}
					else min_energy 5 ;85 to 105
					{tags add "blasted"}
					{if not tagged "3_dam"
						{tags add "3_dam"}
						{call "3_dam_add"}
						else
						{tags add "3_2_dam"}
						{call "3_dam_add"}
					}
					else min_energy 4 ;75
					{tags add "blasted"}
					{if not tagged "1_dam"
						{tags add "1_dam"}
						{call "1_dam_add"}
						else
						{tags add "1_2_dam"}
						{call "1_dam_add"}
					}
				}
			}
		}
		{if tagged "blasted"	; 2026-12-22 (owner: "Do all 29 but review that it doesnt break anything or becomes unrealistic"): B-21, was without this test: every weak blast started the timer again
			{delay 0.3
				{tags remove "blasted"}
			}
		}
			else stuff "canister"	; ALERT robz_ring_guard_sourced 2026-11-29 (owner: "1 yes", alerts that cost a small test or one timer per shot), notes/robz-script-alerts.md: rings have no source, so a canister-tagged blast of 0.0002 or less here is a ring that carries one. One test per weak blast; the guard's skip is unchanged
			{con "ROBZ-ALERT robz_ring_guard_sourced: a canister-tagged blast of 0.0002 or less reached the ring-energy guard, in fortify.inc trench blast_hit"}
		}	; end of the ring-energy guard 2026-11-29
	}

	;
	{on "break"
		{if not "broken"
			{set "broken" 1}
			; not tagged "crushed": entitymanager.set's construction_broken (limit 8) would remove broken trenches
			{call "disable_volumes"}
			{if not "sliced"
				{set "sliced" 1}
				{delay_ex 0
					{set_skeleton "_x"}
					{call "update_fx"}
					{set "first_stage" 1}
					{set "last_stage" 1}
					{call "effects"}
					{ani_play "crush"}
					{delay 0.1
						{update_visibility_patch}
					}
					{call "cut_pieces"}
				}
			}
		}
	}
}

{"trench_weak"
	{on spawn
		{tags add "trench_weak"}
	}
}

{"trench_fragile"	; 2026-12-03 (owner: "Assign relevant broken models into them, if none are present then just flatten them like how the trenches in the trench script do. They also need appropriate realistic damange handling."): tag class, bonfire; read by trench blast_hit
	{on spawn
		{if tagged "trench_weak"
			{con "ROBZ-ALERT robz_trench_kind_clash: a fortify piece carries two kind tags (trench_fragile and trench_weak), in fortify.inc trench_fragile spawn: only the first branch of trench blast_hit is read"}
			else tagged "trench_bunker"
			{con "ROBZ-ALERT robz_trench_kind_clash: a fortify piece carries two kind tags (trench_fragile and trench_bunker), in fortify.inc trench_fragile spawn: only the first branch of trench blast_hit is read"}
			else tagged "trench_ditch"
			{con "ROBZ-ALERT robz_trench_kind_clash: a fortify piece carries two kind tags (trench_fragile and trench_ditch), in fortify.inc trench_fragile spawn: only the first branch of trench blast_hit is read"}
		}
		{tags add "trench_fragile"}
	}
}

{"trench_bunker"	; 2026-12-03 (owner: "Assign relevant broken models into them, if none are present then just flatten them like how the trenches in the trench script do. They also need appropriate realistic damange handling."): tag class, earth floor of a log and earth bunker (jap_bunker_land*); read by trench blast_hit
	{on spawn
		{if tagged "trench_weak"
			{con "ROBZ-ALERT robz_trench_kind_clash: a fortify piece carries two kind tags (trench_bunker and trench_weak), in fortify.inc trench_bunker spawn: only the first branch of trench blast_hit is read"}
			else tagged "trench_fragile"
			{con "ROBZ-ALERT robz_trench_kind_clash: a fortify piece carries two kind tags (trench_bunker and trench_fragile), in fortify.inc trench_bunker spawn: only the first branch of trench blast_hit is read"}
			else tagged "trench_ditch"
			{con "ROBZ-ALERT robz_trench_kind_clash: a fortify piece carries two kind tags (trench_bunker and trench_ditch), in fortify.inc trench_bunker spawn: only the first branch of trench blast_hit is read"}
		}
		{tags add "trench_bunker"}
	}
}

{"trench_ditch"	; 2026-12-03 (owner: "Assign relevant broken models into them, if none are present then just flatten them like how the trenches in the trench script do. They also need appropriate realistic damange handling."): tag class, anti-tank ditch (ditch_tank*); read by trench blast_hit
	{on spawn
		{if tagged "trench_weak"
			{con "ROBZ-ALERT robz_trench_kind_clash: a fortify piece carries two kind tags (trench_ditch and trench_weak), in fortify.inc trench_ditch spawn: only the first branch of trench blast_hit is read"}
			else tagged "trench_fragile"
			{con "ROBZ-ALERT robz_trench_kind_clash: a fortify piece carries two kind tags (trench_ditch and trench_fragile), in fortify.inc trench_ditch spawn: only the first branch of trench blast_hit is read"}
			else tagged "trench_bunker"
			{con "ROBZ-ALERT robz_trench_kind_clash: a fortify piece carries two kind tags (trench_ditch and trench_bunker), in fortify.inc trench_ditch spawn: only the first branch of trench blast_hit is read"}
		}
		{tags add "trench_ditch"}
	}
}

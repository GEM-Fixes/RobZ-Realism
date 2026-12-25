; 2026-12-24 owner: delete the sound folder weapon/shot/tracer. Its 22 start_sound lines below are switched off (a leading ;), because the
;   folder is not in the original game either and each shot would write "unknown sound file" into the log.
; 2026-12-24 owner: "Layered sound got broken in the merge". The 27 start_sound lines of weapon/shot/distant_small and
;   distant_cannon_medium, _large, _verylarge below are switched off (a leading ;). They were the one far sound of a gun before the layered
;   sounds. They play at full volume up to 400 m ("canonade" in sound/sound.set), so they covered the mid and far layers and took their voices.
;   The mid and far layers are in layered_sounds.inc; a gun with no layered sound gets its old distant sound there.
{"muzzle_zenite"
	{on spawn
		{add_view	"flash_cannon_small"		"flashbarrel1"			"Foresight1"}
	}
	{on fire "gun"
		{spawn "tank_canon_fire_verysmall" 		"Foresight1" x}
	}
}

{"muzzle_minimum"
	{on spawn
		{add_view	"flash_cannon_small"		"flashbarrel1"			"Foresight1"}
	}
	{on fire "gun"
		;{spawn "dust_shot_small" 				"basis"}
		{spawn "tank_canon_fire_verysmall" 		"Foresight1" x}
	}
}

{"muzzle_small"
	{on spawn
		{add_view	"flash_cannon_small"		"flashbarrel1"			"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_small/"}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell/"}
		}
		;{spawn "dust_shot_small" 				"basis"}
		{spawn "tank_canon_fire_small" 			"Foresight1" x}
	}

}

{"muzzle_medium"
	{on spawn
		{add_view	"flash_cannon_medium"		"flashbarrel1"			"Foresight1"}
		{add_view	"flash_cannon_medium"		"flashbarrel2"			"Foresight2"}
		{add_view	"tank_canon_fire_smoke"		"flashbarrel1smoke"		"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_cannon_medium/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot/"}
		{spawn "volume_sphere_6m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell/"}
		}
		;{spawn "dust_shot_norm" 				"basis"}
		{spawn "tank_canon_fire_medium" 		"Foresight1" x}
	;{blastwave c4 0.5 r0 0.5 r1 1 offset 0 0 -05 bone	"Foresight1"}
	}

	{on fire "gun1_2"
		;{start_sound "weapon/shot/distant_cannon_medium/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot/"}
		{spawn "volume_sphere_6m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell/"}
		}
		;{spawn "dust_shot_norm" 				"basis"}
		{spawn "tank_canon_fire_medium" 		"Foresight1" x}
	;{blastwave c4 0.5 r0 0.5 r1 1 offset 0 0 -05 bone	"Foresight1"}
	}
}

{"muzzle_medium_no_blast"
	{on spawn
		{add_view	"flash_cannon_medium"		"flashbarrel1"			"Foresight1"}
		{add_view	"flash_cannon_medium"		"flashbarrel2"			"Foresight2"}
		{add_view	"tank_canon_fire_smoke"		"flashbarrel1smoke"		"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_cannon_medium/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot/"}
		{spawn "volume_sphere_6m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell/"}
		}
		;{spawn "dust_shot_norm" 				"basis"}
		{spawn "tank_canon_fire_medium" 		"Foresight1" x}
	}

	{on fire "gun1_2"
		;{start_sound "weapon/shot/distant_cannon_medium/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot/"}
		{spawn "volume_sphere_6m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell/"}
		}
		;{spawn "dust_shot_norm" 				"basis"}
		{spawn "tank_canon_fire_medium" 		"Foresight1" x}
	}
}
{"muzzle_medium_reduced"
	{on spawn
		{add_view	"flash_cannon_medium"		"flashbarrel1"			"Foresight1"}
		{add_view	"flash_cannon_medium"		"flashbarrel2"			"Foresight2"}
		{add_view	"tank_canon_fire_smoke"		"flashbarrel1smoke"		"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_cannon_medium/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot/"}
		{spawn "volume_sphere_6m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell/"}
		}
		;{spawn "dust_shot_norm" 				"basis"}
		{spawn "tank_canon_fire_medium" 		"Foresight1" x}
	;{blastwave c4 0.5 r0 0.5 r1 1 offset 0 0 -05 bone	"Foresight1"}
	}

	{on fire "gun1_2"
		;{start_sound "weapon/shot/distant_cannon_medium/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot/"}
		{spawn "volume_sphere_6m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell/"}
		}
		;{spawn "dust_shot_norm" 				"basis"}
		{spawn "tank_canon_fire_medium" 		"Foresight1" x}
	;{blastwave c4 0.5 r0 0.5 r1 1 offset 0 0 -05 bone	"Foresight1"}
	}
}

{"muzzle_medium_sides"
	{on spawn
		{add_view	"flash_cannon_medium"		"flashbarrel1"			"Foresight1"}
		{add_view	"flash_cannon_medium"		"flashbarrel2"			"Foresight2"}
		{add_view	"tank_canon_fire_smoke_sides"		"flashbarrel1smoke"		"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_cannon_medium/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot/"}
		{spawn "volume_sphere_6m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell/"}
		}
		;{spawn "dust_shot_norm" 				"basis"}
		{spawn "tank_canon_fire_medium_sides" 		"Foresight1" x}
	;{blastwave c4 0.5 r0 0.5 r1 1 offset 0 0 -05 bone	"Foresight1"}
	}

	{on fire "gun1_2"
		;{start_sound "weapon/shot/distant_cannon_medium/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot/"}
		{spawn "volume_sphere_6m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell/"}
		}
		;{spawn "dust_shot_norm" 				"basis"}
		{spawn "tank_canon_fire_medium" 		"Foresight1" x}
	;{blastwave c4 0.5 r0 0.5 r1 1 offset 0 0 -05 bone	"Foresight1"}
	}
}
{"muzzle_medium_sides_no_blast"
	{on spawn
		{add_view	"flash_cannon_medium"		"flashbarrel1"			"Foresight1"}
		{add_view	"flash_cannon_medium"		"flashbarrel2"			"Foresight2"}
		{add_view	"tank_canon_fire_smoke_sides"		"flashbarrel1smoke"		"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_cannon_medium/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot/"}
		{spawn "volume_sphere_6m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell/"}
		}
		;{spawn "dust_shot_norm" 				"basis"}
		{spawn "tank_canon_fire_medium_sides" 		"Foresight1" x}
	}

	{on fire "gun1_2"
		;{start_sound "weapon/shot/distant_cannon_medium/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot/"}
		{spawn "volume_sphere_6m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell/"}
		}
		;{spawn "dust_shot_norm" 				"basis"}
		{spawn "tank_canon_fire_medium" 		"Foresight1" x}
	}
}

{"muzzle_large"
	{on spawn
		{add_view	"flash_cannon_medium"		"flashbarrel1"			"Foresight1"}
		{add_view	"flash_cannon_medium"		"flashbarrel2"			"Foresight2"}
		{add_view	"tank_canon_fire_smoke"		"flashbarrel1smoke"		"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_cannon_large/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot_large/"}
		{spawn "volume_sphere_10m" 		"Foresight1" x}
		;{spawn "dust_shot_big" 					"basis"}
		{spawn "tank_canon_fire_large" 			"Foresight1" x}
	;{blastwave c4 0.5 r0 1 r1 3 offset 0 0 -05 bone 	"Foresight1"}
	}

	{on fire "gun1_2"
		;{start_sound "weapon/shot/distant_cannon_large/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot_large/"}
		{spawn "volume_sphere_10m" 		"Foresight1" x}
		{spawn "dust_shot_big" 					"basis"}
		{spawn "tank_canon_fire_large_nodust" 			"Foresight1" x}
	;{blastwave c4 0.5 r0 1 r1 3 offset 0 0 -05 bone 	"Foresight1"}
	}
}
{"muzzle_large_nodust"
	{on spawn
		{add_view	"flash_cannon_medium"		"flashbarrel1"			"Foresight1"}
		{add_view	"flash_cannon_medium"		"flashbarrel2"			"Foresight2"}
		{add_view	"tank_canon_fire_smoke"		"flashbarrel1smoke"		"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_cannon_large/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot_large/"}
		{spawn "volume_sphere_10m" 		"Foresight1" x}
		{spawn "dust_shot_big" 					"basis"}
		{spawn "tank_canon_fire_large_nodust" 			"Foresight1" x}
	}

	{on fire "gun1_2"
		;{start_sound "weapon/shot/distant_cannon_large/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot_large/"}
		{spawn "volume_sphere_10m" 		"Foresight1" x}
		;{spawn "dust_shot_big" 					"basis"}
		{spawn "tank_canon_fire_large" 			"Foresight1" x}
	}
}
{"muzzle_large_sides"
	{on spawn
		{add_view	"flash_cannon_medium"		"flashbarrel1"			"Foresight1"}
		{add_view	"flash_cannon_medium"		"flashbarrel2"			"Foresight2"}
		{add_view	"tank_canon_fire_smoke_sides"	"flashbarrel1smoke"		"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_cannon_large/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot_large/"}
		{spawn "volume_sphere_10m" 		"Foresight1" x}
		;{spawn "dust_shot_big" 					"basis"}
		{spawn "tank_canon_fire_large_sides" 			"Foresight1" x}
	;{blastwave c4 0.5 r0 1 r1 3 offset 0 0 -05 bone 	"Foresight1"}
	}

	{on fire "gun1_2"
		;{start_sound "weapon/shot/distant_cannon_large/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot_large/"}
		{spawn "volume_sphere_10m" 		"Foresight1" x}
		;{spawn "dust_shot_big" 					"basis"}
		{spawn "tank_canon_fire_large_sides" 			"Foresight1" x}
	;{blastwave c4 0.5 r0 1 r1 3 offset 0 0 -05 bone 	"Foresight1"}
	}
}
{"muzzle_large_sides_reduced"
	{on spawn
		{add_view	"flash_cannon_medium"		"flashbarrel1"			"Foresight1"}
		{add_view	"flash_cannon_medium"		"flashbarrel2"			"Foresight2"}
		{add_view	"tank_canon_fire_smoke_sides"	"flashbarrel1smoke"		"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_cannon_large/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot_large/"}
		{spawn "volume_sphere_10m" 		"Foresight1" x}
		;{spawn "dust_shot_big" 					"basis"}
		{spawn "tank_canon_fire_large_sides" 			"Foresight1" x}
	;{blastwave c4 0.5 r0 1 r1 3 offset 0 0 -05 bone 	"Foresight1"}
	}

	{on fire "gun1_2"
		;{start_sound "weapon/shot/distant_cannon_large/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot_large/"}
		{spawn "volume_sphere_10m" 		"Foresight1" x}
		;{spawn "dust_shot_big" 					"basis"}
		{spawn "tank_canon_fire_large_sides" 			"Foresight1" x}
	;{blastwave c4 0.5 r0 1 r1 3 offset 0 0 -05 bone 	"Foresight1"}
	}
}

{"muzzle_maximum"
	{on spawn
		{add_view	"flash_cannon_medium"		"flashbarrel1"			"Foresight1"}
		{add_view	"flash_cannon_medium"		"flashbarrel2"			"Foresight2"}
		{add_view	"tank_canon_fire_smoke"		"flashbarrel1smoke"		"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_cannon_verylarge/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot_heavy/"}
		{spawn "volume_sphere_15m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell_heavy/"}
		}
		;{spawn "dust_shot_big" 						"basis"}
		{spawn "tank_canon_fire_verylarge" 		"Foresight1" x}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"} ; 2026-12-22 owner: "Okay then we can adapt the muzzle blast energy to still hurt infantry without damaging the gun no?": five weak layers, each under every armour and script threshold, men take all five. Was: c4 0.5 r0 2 r1 4, one line (off earlier the same day). 2026-12-22 review: point 20 units (1 m) ahead of the muzzle; at offset 0 0 -05 the own barrel of type_89 and 120mm_l50 was inside the radius (cannon.inc robz_cf_sn_mark: false alert and a 0.5 s hold at every shot)
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
	}

	{on fire "gun1_2" ;this is for multirole vehicles
		;{start_sound "weapon/shot/distant_cannon_verylarge/"}
		{start_sound "weapon/shot/aftersounds/aftershot_heavy/"}
		{spawn "volume_sphere_15m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell_heavy/"}
		}
		{spawn "dust_shot_big" 						"basis"}
		{spawn "tank_canon_fire_verylarge_nodust" 		"Foresight1" x}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"} ; 2026-12-22 owner: "Okay then we can adapt the muzzle blast energy to still hurt infantry without damaging the gun no?": five weak layers, each under every armour and script threshold, men take all five. Was: c4 0.5 r0 2 r1 4, one line (off earlier the same day). 2026-12-22 review: point 20 units (1 m) ahead of the muzzle; at offset 0 0 -05 the own barrel of type_89 and 120mm_l50 was inside the radius (cannon.inc robz_cf_sn_mark: false alert and a 0.5 s hold at every shot)
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
	}
}
{"muzzle_maximum_nodmg"
	{on spawn
		{add_view	"flash_cannon_medium"		"flashbarrel1"			"Foresight1"}
		{add_view	"flash_cannon_medium"		"flashbarrel2"			"Foresight2"}
		{add_view	"tank_canon_fire_smoke"		"flashbarrel1smoke"		"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_cannon_verylarge/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot_heavy/"}
		{spawn "volume_sphere_15m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell_heavy/"}
		}
		;{spawn "dust_shot_big" 						"basis"}
		{spawn "tank_canon_fire_verylarge" 		"Foresight1" x}
	}

	{on fire "gun1_2" ;this is for multirole vehicles
		;{start_sound "weapon/shot/distant_cannon_verylarge/"}
		{start_sound "weapon/shot/aftersounds/aftershot_heavy/"}
		{spawn "volume_sphere_15m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell_heavy/"}
		}
		{spawn "dust_shot_big" 						"basis"}
		{spawn "tank_canon_fire_verylarge_nodust" 		"Foresight1" x}
	}
}
{"muzzle_maximum_nodust"
	{on spawn
		{add_view	"flash_cannon_medium"		"flashbarrel1"			"Foresight1"}
		{add_view	"flash_cannon_medium"		"flashbarrel2"			"Foresight2"}
		{add_view	"tank_canon_fire_smoke"		"flashbarrel1smoke"		"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_cannon_verylarge/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot_heavy/"}
		{spawn "volume_sphere_15m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell_heavy/"}
		}
		{spawn "dust_shot_big" 						"basis"}
		{spawn "tank_canon_fire_verylarge_nodust" 		"Foresight1" x}
	}

	{on fire "gun1_2" ;this is for multirole vehicles
		;{start_sound "weapon/shot/distant_cannon_verylarge/"}
		{start_sound "weapon/shot/aftersounds/aftershot_heavy/"}
		{spawn "volume_sphere_15m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell_heavy/"}
		}
		;{spawn "dust_shot_big" 						"basis"}
		{spawn "tank_canon_fire_verylarge" 		"Foresight1" x}
	}
}
{"muzzle_maximum_sides"
	{on spawn
		{add_view	"flash_cannon_medium"		"flashbarrel1"			"Foresight1"}
		{add_view	"flash_cannon_medium"		"flashbarrel2"			"Foresight2"}
		{add_view	"tank_canon_fire_smoke_sides"	"flashbarrel1smoke"		"Foresight1"}
	}
	{on fire "gun"
		;{start_sound "weapon/shot/distant_cannon_verylarge/"}
		;{start_sound "weapon/shot/tracer/"}
		{start_sound "weapon/shot/aftersounds/aftershot_heavy/"}
		{spawn "volume_sphere_15m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell_heavy/"}
		}
		;{spawn "dust_shot_big" 						"basis"}
		{spawn "tank_canon_fire_verylarge_sides" 		"Foresight1" x}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"} ; 2026-12-22 owner: "Okay then we can adapt the muzzle blast energy to still hurt infantry without damaging the gun no?": five weak layers, each under every armour and script threshold, men take all five. Was: c4 0.5 r0 2 r1 4, one line (off earlier the same day). 2026-12-22 review: point 20 units (1 m) ahead of the muzzle; at offset 0 0 -05 the own barrel of type_89 and 120mm_l50 was inside the radius (cannon.inc robz_cf_sn_mark: false alert and a 0.5 s hold at every shot)
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
	}

	{on fire "gun1_2" ;this is for multirole vehicles
		;{start_sound "weapon/shot/distant_cannon_verylarge/"}
		{start_sound "weapon/shot/aftersounds/aftershot_heavy/"}
		{spawn "volume_sphere_15m" 		"Foresight1" x}
		{delay 1
			{start_sound "weapon/shot/aftersounds/aftershell_heavy/"}
		}
		{spawn "dust_shot_big" 						"basis"}
		{spawn "tank_canon_fire_verylarge_nodust" 		"Foresight1" x}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"} ; 2026-12-22 owner: "Okay then we can adapt the muzzle blast energy to still hurt infantry without damaging the gun no?": five weak layers, each under every armour and script threshold, men take all five. Was: c4 0.5 r0 2 r1 4, one line (off earlier the same day). 2026-12-22 review: point 20 units (1 m) ahead of the muzzle; at offset 0 0 -05 the own barrel of type_89 and 120mm_l50 was inside the radius (cannon.inc robz_cf_sn_mark: false alert and a 0.5 s hold at every shot)
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
		{blastwave c4 0.01 r0 1.49 r1 1.5 offset 20 0 -05 bone 	"Foresight1"}
	}
}

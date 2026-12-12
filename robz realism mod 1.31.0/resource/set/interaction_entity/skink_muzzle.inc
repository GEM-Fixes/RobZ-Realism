; Skink muzzle: like Robz muzzle_zenite / muzzle_minimum, with the smaller Skink flash effects
{"muzzle_skink"
	{on spawn
		{add_view	"skink_flash_small"		"flashbarrel1"			"Foresight1"}
	}
	{on fire "gun"
		{spawn "skink_fire_small" 		"Foresight1" x}
	}
}

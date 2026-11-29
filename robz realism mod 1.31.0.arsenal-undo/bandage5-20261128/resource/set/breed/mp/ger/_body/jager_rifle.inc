; breedmove: the breed body of mp/ger/jager_rifle, once for its copies mp/ger/42/jager_rifle mp/ger/43/jager_rifle
;   each copy file includes this file and calls ("breed_body_jager_rifle"); the body expands in the copy file, so relative includes resolve from its folder
(define "breed_body_jager_rifle"
{breed
	("breed_look" skin(ger-cav2-rfl) portrait(ger_soldier2) icon(rifleman) priority(1) nation(ger))
	("breed_armor_vest" vest(ammo_ger3) head(helmet_ger_m40))
	{perks
		("soldier_rifle_5" rocket(1) body(line) sight(soldier))
	}
	("breed_vet" table(standard) start(1))
	{inventory
		("rifle_mauzer")
		{item "ammo mg_mauser drum" 50}
		{item "bandage" 3}
		("give" item(grenade m24) count(2))
		("give_chance" item(grenade m24x5) chance(25))
		{in_hands 0}
	}
}
)

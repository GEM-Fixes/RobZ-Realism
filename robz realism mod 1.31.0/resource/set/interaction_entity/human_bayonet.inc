	; =============================================================================
	; human_bayonet.inc - 2027-01-01 close combat: the bayonet at the muzzle of the rifle in his hand.
	; Why here and not in the rifle's model: the model of the Mosin is a packed file of the original game, and no model can
	;   show a part only for a fight. The engine copies the bone foresight3 (the muzzle) of a gun into the hand that takes it;
	;   add_view puts a mesh on it, as link_weapon does with the muzzle flash. The mesh goes with the gun when he puts it away,
	;   so a rifle on the back or on the ground is without a bayonet.
	; Which rifle has which part says a tag of the item (set/stuff/rifle):
	;   bay_mosin  four-edged bayonet of the Mosin 1891/30: always on, in every game
	;   bay_knife  knife bayonet, blade 0.25 m: Kar98k, Garand, M1903, VZ 24, FEG, Carcano, Mannlicher, Mosin M/39
	;   bay_1907   sword bayonet pattern 1907: Lee-Enfield
	;   bay_sword  sword bayonet Type 30: Type 99, Type 38, Type 2, Type 4 (the items type99rifle_bayonet and
	;              type38rifle_bayonet have it in their model, always on)
	; All but the Mosin's are seen in AS64's close combat only, from the run at the enemy on. The view has the name bayonet_fight.
	;   AS64 calls these events; the original game and an older AS64 call none of them:
	;     as64_charge_begin  he begins to run at an enemy (order, charge zone, Auto charge): bayonet on
	;     as64_melee_begin   the fight takes his body (human.inc): bayonet on
	;     as64_melee_again   a saved game is loaded in the middle of his run or fight: a load forgets what hung on a model; on again
	;     as64_charge_end    the run is over and no fight came of it: bayonet off
	;     as64_melee_end     the fight is over: bayonet off. When he runs at the next enemy, as64_charge_begin follows at once
	; Models: entity/inventory/-weapon/bayonets, written by make_bayonets.py; no items.
	; =============================================================================
	; called by link_weapon: {if stuff} asks for the gun he takes
	{on "bayonet_link"
		{if stuff "bay_mosin"
			{add_view "bayonet_mosin" "bayonet" "foresight3"}
		}
		(mod "as64_close_combat"	; no other game shows them: not even the hidden mesh there
			{if stuff "bay_knife"
				{add_view "bayonet_knife" "bayonet_fight" "foresight3"}
				else stuff "bay_sword"
				{add_view "bayonet_sword" "bayonet_fight" "foresight3"}
				else stuff "bay_1907"
				{add_view "bayonet_1907" "bayonet_fight" "foresight3"}
			}
			{if not tagged "as64_in_melee"	; in a fight he keeps it on, and in his run at the enemy when he takes up the rifle then or the game is loaded
				{if not tagged "robz_charge"
					{view hide "bayonet_fight"}
				}
			}
		)
	}
	; The tag is for bayonet_link only. It is in a saved game, so as64_melee_again sets none: after a player has joined again AS64
	; calls that one on his computer alone, and a tag set there would differ between the players.
	{on "as64_charge_begin"
		{tags add "robz_charge"}
		{view show "bayonet_fight"}
	}
	{on "as64_charge_end"
		{tags remove "robz_charge"}
		{view hide "bayonet_fight"}
	}
	{on "as64_melee_again"
		{view show "bayonet_fight"}
	}
	{on "as64_melee_end"
		{tags remove "robz_charge"}
		{view hide "bayonet_fight"}
	}

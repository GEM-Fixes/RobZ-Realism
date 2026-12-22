; robz_bullet_spent.inc, AS64's copy: the spark and dust of a round with no penetration left, on what it hits.
; 2026-12-22 owner: "Build both" (asked: sparks and dust for bullets out of penetration). Was: no file.
; AS64 calls {on "bullet_spent"} in place of {on bullet_hit} for a bullet or AP shell whose table is at 0 (eBullet.cpp HitVolume). Effects only:
;   no wound, no break, no roll that changes anything. HE, HEAT, WP and smoke run {on bullet_hit} at any distance.
; Replaces the file of the same name in the mod's root, which holds no handler (255 events a unit in the original game, N-793).
; A block here only needs "overload" where its {on bullet_hit} has it: hay tents and cabbages. Trees take the wood effect of the generic block.
{"generic"
	{on "bullet_spent"
		("robz_hit_fx")
	}
}

{"stack"
	{on "bullet_spent"
		{if stuff "shell"
			{spawn "hay_hit_norm"}
			else stuff "bullet"
			{spawn "hay_hit_small2"}
		}
	}
}

{"stack tent"
	{on "bullet_spent" overload
		{if not under_water
			{spawn "spheredust_small_short"}
		}
	}
}

{"sandbag"
	{on "bullet_spent"
		{if stuff "bullet"
			{spawn "ex_air_sm"}
			else stuff "shell"
			{spawn "sand_hit_small"}
		}
	}
}

{"cabbage"
	{on "bullet_spent" overload
		{if rand 0.3
			{spawn "tree_hit_small"}
		}
	}
}

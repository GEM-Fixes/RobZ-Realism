; robz_hit_fx: the spark, dust or burst of a round on the first material it hits: effects only, no wound and no roll.
; 2026-12-22 owner: "Build both" (asked: sparks and dust for bullets out of penetration): moved here unchanged from {on bullet_hit} below, so
;   {on "bullet_spent"} in robz_bullet_spent.inc of the as64 folder shows the same. Put no wound, break or roll in here.
(define "robz_hit_fx"
		{if not under_water
			; ALERT robz_dead_tag_returned (2026-12-03, owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
			;   a round carries plasma or size4 again; their branches were removed from this handler. Costs two tag tests per call.
			{if stuff "plasma" {con "ROBZ-ALERT robz_dead_tag_returned: a round carries plasma, its removed branches are needed again, in generic.inc bullet_hit"} else stuff "size4" {con "ROBZ-ALERT robz_dead_tag_returned: a round carries size4, its removed branches are needed again, in generic.inc bullet_hit"}}
			;flesh
			{if material "flesh"
				{if stuff "zenite"
					;{spawn "ex_air_norm"}
					else stuff "beam"
					{spawn "ex_bul_beam"}
					; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
					;   plasma branch removed, no ammunition, weapon or def in RobZ over vanilla carries the tag (inherited tags counted). Was:
					;else stuff "plasma"
					;					{spawn "ex_bul_plasma_air"}
					else stuff "mortar"
					{spawn "ex_air_big"}
					; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
					;   size4 branch removed, no ammunition, weapon or def in RobZ over vanilla carries the tag (inherited tags counted). Was:
					;else stuff "size4"
					;					{spawn "ex_air_big2"}
					else stuff "heat_small"
					{spawn "metal_hit_heat_small"}
					else stuff "heat_medium"
					{spawn "metal_hit_heat_medium"}
					else stuff "heat_big"
					{spawn "metal_hit_heat_big"}
					else stuff "wp_small"
					{spawn "ex_wp_small"}
					else stuff "wp_medium"
					{spawn "ex_wp_medium"}
					else stuff "wp ammo big"
					{spawn "ex_wp_big"}
					else stuff "wp ammo"
					{spawn "ex_wp"}
					else stuff "shell fg"
					{spawn "ex_air_big"}
					else stuff "bazooka"
					{spawn "ex_air_big"}
					else stuff "rifle_fg"
					{spawn "ex_bul_heavy_inc"}
				}
				;steel
				else material "steel"
				; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
				;   plasma branch removed, no ammunition, weapon or def in RobZ over vanilla carries the tag (inherited tags counted). Was: the chain
				;   opened with stuff "plasma" {spawn "ex_bul_plasma_air"}, then else stuff "beam".
				{if stuff "beam"
					{spawn "ex_bul_beam"}
					else stuff "wp_small"
					{spawn "ex_wp_small"}
					else stuff "wp_medium"
					{spawn "ex_wp_medium"}
					else stuff "wp ammo big"
					{spawn "ex_wp_big"}
					else stuff "wp ammo"
					{spawn "ex_wp"}
					else stuff "bullet hmgun inc"
					{spawn "metal_hit_bul_inc"}
					else stuff "bullet hmgun"
					{spawn "metal_hit_bul_heavy"}
					else stuff "rifle_fg"
					{spawn "metal_hit_bul"}
					{spawn "ex_bul_heavy_inc"}
					else stuff "bullet"
					{spawn "metal_hit_bul"}
					else stuff "mortar"
					{spawn "metal_hit_br"}
					else stuff "zenite"
					{spawn "metal_hit_zenite"}
					{spawn "ex_air_sm"}
					else stuff "rocketlauncher"
					{spawn "metal_hit_bazooka"}
					; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
					;   size4 branch removed, no ammunition, weapon or def in RobZ over vanilla carries the tag (inherited tags counted). Was:
					;else stuff "size4"
					;					{spawn "metal_hit_fg_big"}
					else stuff "heat_small"
					{spawn "metal_hit_heat_small"}
					else stuff "heat_medium"
					{spawn "metal_hit_heat_medium"}
					else stuff "heat_big"
					{spawn "metal_hit_heat_big"}
					else stuff "shell size_minimum fg"
					{spawn "metal_hit_fg_minimum"}
					else stuff "shell size_small fg"
					{spawn "metal_hit_fg_small"}
					else stuff "shell size_medium fg"
					{spawn "metal_hit_fg_medium"}
					else stuff "shell size_big fg"
					{spawn "metal_hit_fg_big"}
					else stuff "shell size_maximum fg"
					{spawn "metal_hit_fg_big"}
					else stuff "shell shell_small_apcr"
					{spawn "metal_hit_br_small_apcr"}
					else stuff "shell shell_small_no_filler"
					{spawn "metal_hit_br_small_ap"}
					else stuff "shell shell_small apcr"	; 2026-12-24 godny merge: APCR hit visual by size (blast stays in {on pierce}, same size as the fall-through)
					{spawn "metal_hit_br_small_apcr"}
					else stuff "shell shell_small"
					{spawn "metal_hit_br_small"}
					else stuff "shell fg"
					{spawn "metal_hit_fg"}
					else stuff "shell size_minimum apcr"	; 2026-12-24 godny merge: APCR hit visual by size (blast stays in {on pierce}, same size as the fall-through)
					{spawn "metal_hit_br_small_apcr"}
					;{blastwave c4 1 r0 1.5 r1 3}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell size_minimum"
					{spawn "metal_hit_br_small_ap"}
					;{blastwave c4 1 r0 1.5 r1 3}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_medium_apcr"
					{spawn "metal_hit_br_apcr"}
					;{blastwave c4 1 r0 3 r1 5}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_medium_no_filler"
					{spawn "metal_hit_br_ap"}
					;{blastwave c4 1 r0 3 r1 5}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_medium apcr"	; 2026-12-24 godny merge: APCR hit visual by size (blast stays in {on pierce}, same size as the fall-through)
					{spawn "metal_hit_br_apcr"}
					;{blastwave c4 1 r0 3 r1 5}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_medium"
					{spawn "metal_hit_br"}
					;{blastwave c4 1 r0 3 r1 5}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_big_apcr"
					{spawn "metal_hit_br_big_apcr"}
					;{blastwave c4 1 r0 4 r1 6}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_big apcr"	; 2026-12-24 godny merge: APCR hit visual by size (blast stays in {on pierce}, same size as the fall-through)
					{spawn "metal_hit_br_big_apcr"}
					;{blastwave c4 1 r0 4 r1 6}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_big_no_filler"	; 2026-11-29 (owner: "Add the big caliber no filler and fit it in design"): same hit as shell_big, as medium no-filler keeps the shell_medium blast
					{spawn "metal_hit_br_big"}
					;{blastwave c4 1 r0 4 r1 6}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_big"
					{spawn "metal_hit_br_big"}
					;{blastwave c4 1 r0 4 r1 6}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_verybig apcr"	; 2026-12-24 godny merge: APCR hit visual by size (blast stays in {on pierce}, same size as the fall-through)
					{spawn "metal_hit_br_big_apcr"}
					;{blastwave c4 1 r0 6 r1 9}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell shell_big_apds"	; 2026-12-24 godny merge: APCR hit visual by size (blast stays in {on pierce}, same size as the fall-through)
					{spawn "metal_hit_br_big_apcr"}
					;{blastwave c4 1 r0 6 r1 9}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
					else stuff "shell"
					{spawn "metal_hit_br_max"}
					;{blastwave c4 1 r0 6 r1 9}	; 2026-11-30 owner: "54.4 b": moved to {on pierce} below
				}
				else material "steelball"
				{spawn "metal_hit_bul"}
				;wood
				else material "wood"
				; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
				;   plasma branch removed, no ammunition, weapon or def in RobZ over vanilla carries the tag (inherited tags counted). Was: the chain
				;   opened with stuff "plasma" {spawn "ex_bul_plasma_air"}, then else stuff "beam".
				{if stuff "beam"
					{spawn "ex_bul_beam"}
					else stuff "wp_small"
					{spawn "ex_wp_small"}
					else stuff "wp_medium"
					{spawn "ex_wp_medium"}
					else stuff "wp ammo big"
					{spawn "ex_wp_big"}
					else stuff "wp ammo"
					{spawn "ex_wp"}
					else stuff "rifle_fg"
					{spawn "wood_hit_bul"}
					{spawn "ex_bul_heavy_inc"}
					else stuff "bullet"
					{spawn "wood_hit_bul"}
					else stuff "mortar"
					{spawn "wood_hit_fg"}
					else stuff "zenite"
					{spawn "wood_hit_bul"}
					else stuff "heat_small"
					{spawn "metal_hit_heat_small"}
					else stuff "heat_medium"
					{spawn "metal_hit_heat_medium"}
					else stuff "heat_big"
					{spawn "metal_hit_heat_big"}
					else stuff "shell small"
					{spawn "wood_hit_br_small"}
					else stuff "shell fg"
					{spawn "ex_mort_big"}
					else stuff "shell"
					{spawn "wood_hit_br"}
				}
				;concrete
				else material "concrete"
				; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
				;   plasma branch removed, no ammunition, weapon or def in RobZ over vanilla carries the tag (inherited tags counted). Was: the chain
				;   opened with stuff "plasma" {spawn "ex_bul_plasma_air"}, then else stuff "beam".
				{if stuff "beam"
					{spawn "ex_bul_beam"}

					else stuff "wp_small"
					{spawn "ex_wp_small"}
					else stuff "wp_medium"
					{spawn "ex_wp_medium"}
					else stuff "wp ammo big"
					{spawn "ex_wp_big"}
					else stuff "wp ammo"
					{spawn "ex_wp"}
					else stuff "rifle_fg"
					{spawn "stone_hit_bul"}
					{spawn "ex_bul_heavy_inc"}
					else stuff "bullet"
					{spawn "stone_hit_bul"}
					{spawn "ex_air_sm"}
					else stuff "zenite"
					{spawn "stone_hit_bul"}
					{spawn "ex_air_sm"}
					else stuff "heat_small"
					{spawn "metal_hit_heat_small"}
					else stuff "heat_medium"
					{spawn "metal_hit_heat_medium"}
					else stuff "heat_big"
					{spawn "metal_hit_heat_big"}
					else stuff "small_deep_fx"
					{spawn "ex_stone_hit_br"}
					else stuff "shell small fg"
					{spawn	"ex_stone_hit_br_small"}
					else stuff "shell size_small fg"
					{spawn "ex_stone_hit_br"}
					else stuff "big shell fg"
					{spawn	"ex_stone_hit_br_big"}
					else stuff "shell small"
					{spawn	"stone_hit_br_small"}
					else
					{spawn	"stone_hit_br"}
				}
				;sand
				else material "sand"
				{if stuff "zenite"
					{spawn "ex_air_sm"}
					{spawn "sand_hit_bul"}
					else stuff "wp_small"
					{spawn "ex_wp_small"}
					else stuff "wp_medium"
					{spawn "ex_wp_medium"}
					else stuff "wp ammo big"
					{spawn "ex_wp_big"}
					else stuff "wp ammo"
					{spawn "ex_wp"}
					else stuff "heat_small"
					{spawn "metal_hit_heat_small"}
					else stuff "heat_medium"
					{spawn "metal_hit_heat_medium"}
					else stuff "heat_big"
					{spawn "metal_hit_heat_big"}
					else stuff "mortar"
					{spawn "ex_mort_sm"}
					else stuff "shell fg"
					{spawn "ex_mort_big"}
					else stuff "bazooka"
					{spawn "ex_air_big"}
					else stuff "rifle_fg"
					{spawn "sand_hit_small"}
					{spawn "ex_bul_heavy_inc"}
					else
					{spawn "sand_hit_small"}
				}
				;ice
				else material "ice"
				{if stuff "shell fg"
					{spawn "ex_mort_sm_snow"}
					else
					{spawn "snow_hit_small"}
				}
			}
		}
)

{"generic"
	{on bullet_hit
		("robz_hit_fx")
	}
	; 2026-11-30 owner: "54.4 b": the spall blast of AP-type rounds on steel, moved here from {on bullet_hit} above.
	; {on pierce} runs once for each plate the round goes through (eBullet.cpp:888-891); a hit that does not
	; go through, and the strikes before and after a ricochet, give no spall blast now. Same class order and
	; blast sizes as the bullet_hit steel chain; classes without a blast keep an empty branch so they never
	; fall through to the "shell" catch-all (eIA_If.cpp:146-167 and eIA_Generic.cpp:559-567: empty is allowed).
	{on pierce
		{if not under_water
			; ALERT robz_dead_tag_returned (2026-12-03, owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
			;   a round carries plasma or size4 again; their branches were removed from this handler. Costs two tag tests per call.
			{if stuff "plasma" {con "ROBZ-ALERT robz_dead_tag_returned: a round carries plasma, its removed branches are needed again, in generic.inc pierce"} else stuff "size4" {con "ROBZ-ALERT robz_dead_tag_returned: a round carries size4, its removed branches are needed again, in generic.inc pierce"}}
			{if material "steel"
				; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
				;   plasma branch removed (empty here), no ammunition, weapon or def in RobZ over vanilla carries the tag. Was: the chain opened
				;   with stuff "plasma", then else stuff "beam".
				{if stuff "beam"
				else stuff "wp_small"
				else stuff "wp_medium"
				else stuff "wp ammo big"
				else stuff "wp ammo"
				else stuff "bullet hmgun inc"
				else stuff "bullet hmgun"
				else stuff "rifle_fg"
				else stuff "bullet"
				else stuff "mortar"
				else stuff "zenite"
				else stuff "rocketlauncher"
				; 2026-12-03 (owner: "102.3 remove after verifying they are really dead when robz loads on top of vanilla"):
				;   size4 branch removed (empty here), no ammunition, weapon or def in RobZ over vanilla carries the tag. Was:
				;				else stuff "size4"
				else stuff "heat_small"
				else stuff "heat_medium"
				else stuff "heat_big"
				else stuff "shell size_minimum fg"
				else stuff "shell size_small fg"
				else stuff "shell size_medium fg"
				else stuff "shell size_big fg"
				else stuff "shell size_maximum fg"
				else stuff "shell shell_small_apcr"
				else stuff "shell shell_small_no_filler"
				else stuff "shell shell_small"
				else stuff "shell fg"
				else stuff "shell size_minimum"
				{blastwave c4 1 r0 1.5 r1 3}
				else stuff "shell shell_medium_apcr"
				{blastwave c4 1 r0 3 r1 5}
				else stuff "shell shell_medium_no_filler"
				{blastwave c4 1 r0 3 r1 5}
				else stuff "shell shell_medium"
				{blastwave c4 1 r0 3 r1 5}
				else stuff "shell shell_big_apcr"
				{blastwave c4 1 r0 4 r1 6}
				else stuff "shell shell_big_no_filler"
				{blastwave c4 1 r0 4 r1 6}
				else stuff "shell shell_big"
				{blastwave c4 1 r0 4 r1 6}
				else stuff "shell"
				{blastwave c4 1 r0 6 r1 9}
				; ALERT robz_ap_steel_blast_smoke_round (notes/robz-script-alerts.md): one test, on this rare path only
				{if stuff "sm" {con "ROBZ-ALERT robz_ap_steel_blast_smoke_round: a smoke round went through steel and got the catch-all spall blast (6-9 m), in generic.inc on pierce"}}
				}
			}
		}
	}
}
{"bullet"
;{on spawn
;	{delay 0
;		{volumes disable bullet}
;		{volumes enable contact}
;						;prevent destroing at spawn moment
;	}
;	{delay 4
;		;{stop_sound "tracer"}
;		;{volumes enable bullet}
;	}
;	{impulse up 0 0}
;	{link_sound "tracer" "weapon/shot/tracer"}
;	{play_sound "tracer"}
;}
}

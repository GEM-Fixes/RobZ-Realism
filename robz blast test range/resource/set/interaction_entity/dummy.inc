; TEST COPY of RobZ set/interaction_entity/dummy.inc: the 37 and 76 mm canister carrier blocks are replaced by two blocks each and the delays of shrapnel_carrier_76 are remapped (canister_v2 2026-11-30, build/canister_v2.js)
{"dummy"
	{on "stop"	{view stop ""}}
	{on "pause"	{view pause ""}}
	{on "delete"{delete}}
}

{"ps_dummy"
	{on "delete"{hide 3}}
}

{"physics_damping"
;	{friction 1000}
;	{restitution 0.001}
}

; throwing_weapon: {on {if}}
;   e.g. ("throwing_weapon")
(define "throwing_weapon"
	{on contact
		{if effector "human"
			{delay 0
				{constrain_velocity 1}
			}
		}
	}
)

{"knife" ("throwing_weapon")}
{"axe" ("throwing_weapon")}

{"stone"
	{on bullet_hit
		{bullet_detonate}
	}
}
;-----------------------------------trenches/foxholes

{"spawner_trench_bighole"
	{on spawn
		{delay 0.2
			{spawn "spheredust_norm" "basis"}
			{spawn "trench_big" "trench1" x }
		}
	}
}
{"eg"
	{on spawn
		{delay 0.2
			{spawn "spheredust_norm" "basis"}
			{spawn "trench_sit_2" "trench1" x }
		}
	}
} ;deep foxhole
{"wires_square_b"
	{on spawn
		{delay 0.2
			{spawn "spheredust_norm" "basis"}
			{spawn "trench_low" "trench1" x }
			{spawn "trench_low_exit" "trench2" x }
			{spawn "trench_low_exit" "trench3" x }
		}
	}
} ;long trench
{"tree_attach_line"
	{on spawn
		{delay 0.2
			{spawn "tree_attach" "tree1" x }
			{spawn "tree_attach" "tree2" x }
			{spawn "tree_attach" "tree3" x }
			{spawn "tree_attach" "tree4" x }
			{spawn "tree_attach" "tree5" x }
		}
	}
}
;-----------------------------------------------------------------------------
{"radio_op_gun"
	{on ground_hit
		{delete}
	}
}
{"wp_piece"
	{on spawn
		{add_view "wp_flare" "wp" "root"}
		{view start "wp"}
		{delay 0.05
			{volumes "body" enable contact}
			{fire radius 1 time 10 heating 1 follow}
		}
		{delay 5
			{delete}
		}
	}
	{on ground_hit
		{delete}
	}
}
{"incendiary_piece"
	{on spawn
		{add_view "incendiary_flare" "flare" "root"}
		{view start "flare"}
		{delay 0.05
			{volumes "body" enable contact}
			{fire radius 1 time 10 heating 1 follow}
		}
		{delay 5
			{delete}
		}
	}
	{on ground_hit
		{delete}
	}
}
{"volume_sphere_6m"
	{on spawn
		{delay 1{delete}}
	}
	{on contact
		{if effector "parts construction"
		;{spawn "dust_houseparts"}
		}
		{delete}
	}
}
{"volume_sphere_10m"
	{on spawn
		{delay 1{delete}}
	}
	{on contact
		{delete}
	}
}
{"volume_sphere_15m"
	{on spawn
		{delay 1{delete}}
	}
	{on contact
		{delete}
	}
}
{"tow_checker"
	{on spawn
		{delay 0.1{delete}}
	}
	{on contact
		{delete}
	}
}
{"tow_check_heavy"
	{on spawn
		{delay 0.1{delete}}
	}
	{on contact
		{delete}
	}
}
{"tow_gun_signal"
	{on spawn
		{delay 0.1{delete}}
	}
	{on contact
		{delete}
	}
}
{"killzone_medium"
	{on spawn
		{delay 1{delete}}
	}
	{on contact
		{delete}
	}
}
{"killzone_big"
	{on spawn
		{delay 1{delete}}
	}
	{on contact
		{delete}
	}
}
{"killzone_maximum"
	{on spawn
		{delay 1{delete}}
	}
	{on contact
		{delete}
	}
}
{"smoke_zone_grenade"
	{on spawn
		{delay 87{delete}}
	}
}
{"smoke_zone_wp_small"
	{on spawn
		{delay 40{delete}}
	}
}
{"smoke_zone_wp"
	{on spawn
		{delay 50{delete}}
	}
}
{"smoke_zone_wp_medium"
	{on spawn
		{delay 60{delete}}
	}
}
{"smoke_zone_wp_big"
	{on spawn
		{delay 60{delete}}
	}
}
{"smoke_zone_medium"
	{on spawn
		{delay 120{delete}}
	}
}
{"smoke_zone_big"
	{on spawn
		{delay 120{delete}}
	}
}
{"part"
	{on "check_delete_part" ; called only inside tear, so with_effector swaps entity&effector for flag check
		{with_effector
			{if "delete_parts"
				{with_effector
					{delay 20
						{hide 3}
					}
				}
			}
		}
	}
	{on ground_hit
		{spawn "spheredust_small_short"}
	}
}

{"flesh part"
	{on spawn
		{delay 0.01 {volumes disable bullet contact blast touch}}
		{delay 1 {volumes enable bullet contact blast touch}}
		{delay 300 240 {hide 1}}
	}
	{on blast
		{if min_energy 0.0002	; ring-energy guard 2026-11-29: canister rings (energy codes 0.000105-0.000195, dummy.inc canister_carrier_*) skip this handler: volumes off 3 s and five blood rolls per ring on a flesh part (review cost line). min_energy is strictly greater (eIA_If.cpp:406), the same line as the human.inc dispatcher; no new flag name (review R1)
		{delay 0.01 {volumes disable bullet contact blast touch}}
		{delay 3 {volumes enable bullet contact blast touch}}
		{if rand 0.1 {spawn "ground_blood_big"}}
		{if rand 0.15 {spawn "ground_blood_small"}}
		{if rand 0.15 {spawn "ground_blood01"}}
		{if rand 0.1 {spawn "ground_blood02"}}
		{if rand 0.1 {spawn "ground_blood03"}}
			else stuff "canister"	; ALERT robz_ring_guard_sourced 2026-11-29 (owner: "1 yes", alerts that cost a small test or one timer per shot), notes/robz-script-alerts.md: rings have no source, so a canister-tagged blast of 0.0002 or less here is a ring that carries one. One test per weak blast; the guard's skip is unchanged
			{con "ROBZ-ALERT robz_ring_guard_sourced: a canister-tagged blast of 0.0002 or less reached the ring-energy guard, in dummy.inc flesh part blast"}
		}	; end of the ring-energy guard 2026-11-29
	}
	{on blast_hit
		{if min_energy 0.3
			{impulse up 4 1 dir 6 2}
		}
	}
	{on bullet_hit
		{if rand 0.15 {spawn "bloodspark_small01"}}
		{if rand 0.15 {spawn "bloodspark_small02"}}
		{if rand 0.15 {spawn "bloodsparks01"}}
		{if rand 0.15 {spawn "bloodsparks02"}}
		{if rand 0.1 {spawn "ground_blood_big"}}
		{if rand 0.05 {spawn "ground_blood_small"}}
		{if rand 0.1 {spawn "ground_blood01"}}
		{if rand 0.05 {spawn "ground_blood02"}}
		{if rand 0.1 {spawn "ground_blood03"}}
	}
	{on contact
		{delay 0.01 {volumes disable bullet contact blast touch}}
		{delay 15 {volumes enable bullet contact touch}}
		{if rand 0.02 {spawn "ground_blood01"}}
		{if rand 0.02 {spawn "ground_blood02"}}
		{if rand 0.02 {spawn "ground_blood03"}}
	}
	{on ground_hit
		{if min_speed 1
			{if rand 0.1 {spawn "ground_blood_big"}}
			{if rand 0.2 {spawn "ground_blood_small"}}
			{if rand 0.15 {spawn "ground_blood01"}}
			{if rand 0.1 {spawn "ground_blood02"}}
			{if rand 0.05 {spawn "ground_blood03"}}
		}
	}
}
{"small part"
	{on spawn
		;		{con "spawn small part"}
		{delay 0.1
			{volumes disable bullet contact blast touch}	;prevent destroing at spawn moment
		}
		{delay 2 {volumes enable bullet contact blast}}
		{call "stop_view"}
		{delay 25 15 {hide 10}}
	}
	{on blast_hit
		{if min_energy 0.0002	; ring-energy guard 2026-11-29: canister rings (energy codes 0.000105-0.000195, dummy.inc canister_carrier_*) skip this handler: on a "small part" each ring below 0.5 gives an impulse up 3 dir 2, so debris jumps once per ring. min_energy is strictly greater (eIA_If.cpp:406), the same line as the human.inc dispatcher; no new flag name (review R1)
		;		{con "blast small part"}
		{if min_energy 0.5
			{hide 1}
			else
			{impulse up 3 1 dir 2 1}
		}
			else stuff "canister"	; ALERT robz_ring_guard_sourced 2026-11-29 (owner: "1 yes", alerts that cost a small test or one timer per shot), notes/robz-script-alerts.md: rings have no source, so a canister-tagged blast of 0.0002 or less here is a ring that carries one. One test per weak blast; the guard's skip is unchanged
			{con "ROBZ-ALERT robz_ring_guard_sourced: a canister-tagged blast of 0.0002 or less reached the ring-energy guard, in dummy.inc small part blast_hit"}
		}	; end of the ring-energy guard 2026-11-29
	}
	{on bullet_hit
		;		{con "bullet small part"}
		{if stuff "bullet"
			{impulse up 2 1 dir 1 0.5}
			else stuff "shell"
			{hide 1}
		}
	}
	{on contact
		;		{con "contact small part"}
		{if effector "vehicle"
			{volumes disable bullet contact blast}	;prevent destroing at spawn moment
			{hide 1}
		}
	}
}

{"small part fx"
	{on "stop_view"
		{delay 0.5 0.3 {view stop ""}}
	}
}

{"medium part"
	;	{friction 2}
	;	{restitution 0.2}
	{on spawn
		{delay 0.1
			{volumes disable bullet contact blast touch}	;prevent destroing at spawn moment
		}
		{delay 2 {volumes enable bullet contact blast}}
	}
	{on blast_hit
		{if min_energy 0.0002	; ring-energy guard 2026-11-29: canister rings (energy codes 0.000105-0.000195, dummy.inc canister_carrier_*) skip this handler: on a "medium part" each ring below 1.0 gives an impulse up 1 dir 2, so debris jumps once per ring. min_energy is strictly greater (eIA_If.cpp:406), the same line as the human.inc dispatcher; no new flag name (review R1)
		{if min_energy 1.0
			{hide 1}
			else
			{impulse up 1 1 dir 2 1}
		}
			else stuff "canister"	; ALERT robz_ring_guard_sourced 2026-11-29 (owner: "1 yes", alerts that cost a small test or one timer per shot), notes/robz-script-alerts.md: rings have no source, so a canister-tagged blast of 0.0002 or less here is a ring that carries one. One test per weak blast; the guard's skip is unchanged
			{con "ROBZ-ALERT robz_ring_guard_sourced: a canister-tagged blast of 0.0002 or less reached the ring-energy guard, in dummy.inc medium part blast_hit"}
		}	; end of the ring-energy guard 2026-11-29
	}
	{on bullet_hit
		{if stuff "bullet"
			{impulse up 0.5 0.5 dir 0.5 0.5}
			else stuff "shell"
			{hide 1}
		}
	}
	{on contact
		{impulse up 0.1 0.1 dir 0.1 0.1}
	}
}

{"big part"
	;	{friction 2}
	;	{restitution 0.1}
	{on spawn
		{delay 0.1
			{volumes disable touch}
		}
	}
	{on blast_hit
		{if min_energy 8
			{impulse up 5 1 dir 5 1}
			else min_energy 0.5
			{impulse up 1 0.3 dir 1 0.5}
		}
	}
	{on bullet_hit
		{if stuff "big shell extra"
			{impulse up 5 1 dir 5 1}
			else stuff "shell"
			{impulse up 1 0.3 dir 1 0.5}
			else stuff "zenite"
			{impulse up 0.2 0.1 dir 0.1 0.05}
		}
	}
}

{"big part delete"
	{on spawn
		{delay 20
			{delete}
		}
	}
}

{"wood part"
	{on spawn
		{delay 2
			{volumes enable float}
		}
	}
;	{on ground_hit
;		{if terrain "water"
;			{call "kick"}
;		else terrain "deep_water"
;			{call "kick"}
;		}
;	}
;	{on "kick"
;		{delay 15
;			{kill_delay "kick_process"}
;		}
;		{call "kick_process"}
;	}
;	{on "kick_process"
;		{delay 0.3 0.1 "kick_process"
;			{impulse up 1}
;			{call "kick_process"}
;		}
;	}
}

{"canister"
	{on spawn
		{volumes "body" disable contact}
		{delay 2.5
			{delete}
		}
		{delay 0.05
			{volumes "body" enable contact}
		}
	}
	{on contact
		{volumes disable contact}
		{delay 0.1
			{delete}
		}
	}
	{on ground_hit
		{spawn "spheredust_small_short"}
		{delay 0.1
			{delete}
		}
	}
}

; ---------------------------------------------------------------- canister carriers, design C (canister build 2026-11-29)
; Rings: ringcalc.js (E:\arsenal-tmp\wave1\canister\ringcalc.js); notes/robz-canister-study.md 12.3, 12.4 and "Built 2026-11-29".
; The ball block "canister" above is the old dummy and is left as it was (no ammo uses it).
; canister_near_37: 37 mm canister carrier, near part (design C, second test build 2026-11-30; owner: "a bit inconsistent even into a group and long range. Also needs to keep going passed max range").
; Starts at 60 m/s, slowed by air drag (time constant 2 s), no gravity. Ring at d game m fires at
; t = -2 x ln(1 - d / 120). Rings 3.5 to 27.9 m; the range end is 78.3 m, the pattern is carried on
; to 1.5 x the range end = 117.5 m (owner: "need the skeletons to go back to only have a chance to kill at 150% of max range"). Layer = blastwave of constant energy 0.0001 x (1 + p) inside r0;
; human.inc blast_hit reads p back and rolls a kill. The carrier is not seen. No ring dirt kicks on this calibre: the ball sprites of the shell tail make their own dust (canister_v7 2026-11-30, owner: "Okay do the sprites. Would there be a way to precalculate where they would hit cheaply to spawn fx?").
; Source: build/canister_v2.js of the blast test range. Not run in the game [T].
{"canister_near_37"
	{on spawn
		{gravity 0}			; flies level (eIA_GameEntity.cpp:281-294) [T]
		{delay 1.3	; ALERT robz_canister_carrier_not_deleted (notes/robz-script-alerts.md): the carrier deletes itself at 0.580 s; this timer dies with it, so it runs only if the carrier still lives. Alert only
			{con "ROBZ-ALERT robz_canister_carrier_not_deleted: canister_near_37 still alive 1.3 s after its spawn, past its 0.580 s end, in dummy.inc canister_near_37 on spawn"}
		}
		{delay 0.059		; ring 1: 3.5 m game = real 8.9 m
			{blastwave c4 0.000175 r0 1.31 r1 1.32}	; inner, p 0.75
			{blastwave c4 0.000175 r0 1.75 r1 1.76}	; outer, p 0.75
		}
		{delay 0.100		; ring 2: 5.8 m game = real 14.9 m
			{blastwave c4 0.000175 r0 1.28 r1 1.29}	; inner, p 0.75
			{blastwave c4 0.000175 r0 1.71 r1 1.72}	; outer, p 0.75
		}
		{delay 0.140		; ring 3: 8.1 m game = real 20.7 m
			{blastwave c4 0.00018 r0 1.26 r1 1.27}	; inner, p 0.80
			{blastwave c4 0.00017 r0 1.68 r1 1.69}	; outer, p 0.70
		}
		{delay 0.180		; ring 4: 10.4 m game = real 26.4 m
			{blastwave c4 0.000175 r0 1.23 r1 1.24}	; inner, p 0.75
			{blastwave c4 0.000175 r0 1.64 r1 1.65}	; outer, p 0.75
		}
		{delay 0.221		; ring 5: 12.5 m game = real 32.0 m
			{blastwave c4 0.00016 r0 1.21 r1 1.22}	; inner, p 0.60
			{blastwave c4 0.00018 r0 1.76 r1 1.77}	; outer, p 0.80
		}
		{delay 0.261		; ring 6: 14.7 m game = real 37.5 m
			{blastwave c4 0.00018 r0 1.18 r1 1.19}	; inner, p 0.80
			{blastwave c4 0.000125 r0 2.06 r1 2.07}	; outer, p 0.25
		}
		{delay 0.302		; ring 7: 16.8 m game = real 42.9 m
			{blastwave c4 0.00017 r0 1.27 r1 1.28}	; inner, p 0.70
			{blastwave c4 0.000135 r0 2.35 r1 2.36}	; outer, p 0.35
		}
		{delay 0.342		; ring 8: 18.9 m game = real 48.2 m
			{blastwave c4 0.00016 r0 1.42 r1 1.43}	; inner, p 0.60
			{blastwave c4 0.00013 r0 2.64 r1 2.65}	; outer, p 0.30
		}
		{delay 0.395		; ring 9: 21.5 m game = real 54.9 m
			{blastwave c4 0.000165 r0 1.60 r1 1.61}	; inner, p 0.65
			{blastwave c4 0.000125 r0 3.01 r1 3.02}	; outer, p 0.25
		}
		{delay 0.457		; ring 10: 24.5 m game = real 62.6 m
			{blastwave c4 0.000155 r0 1.81 r1 1.82}	; inner, p 0.55
			{blastwave c4 0.000125 r0 3.43 r1 3.44}	; outer, p 0.25
		}
		{delay 0.530		; ring 11: 27.9 m game = real 71.4 m
			{blastwave c4 0.000145 r0 2.04 r1 2.05}	; inner, p 0.45
			{blastwave c4 0.000115 r0 3.91 r1 3.92}	; outer, p 0.15
		}
		{delay 0.580		; after the last ring + 0.05 s
			{delete}
		}
	}
	{on contact			; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped
		{delete}
	}
	{on ground_hit
		{delete}
	}
}

; canister_carrier_37: 37 mm canister carrier, far part (design C, second test build 2026-11-30; owner: "a bit inconsistent even into a group and long range. Also needs to keep going passed max range").
; Starts at 150 m/s, slowed by air drag (time constant 2 s), no gravity. Ring at d game m fires at
; t = -2 x ln(1 - d / 300). Rings 31.9 to 110.7 m; the range end is 78.3 m, the pattern is carried on
; to 1.5 x the range end = 117.5 m (owner: "need the skeletons to go back to only have a chance to kill at 150% of max range"). Layer = blastwave of constant energy 0.0001 x (1 + p) inside r0;
; human.inc blast_hit reads p back and rolls a kill. The carrier is not seen. No ring dirt kicks on this calibre: the ball sprites of the shell tail make their own dust (canister_v7 2026-11-30, owner: "Okay do the sprites. Would there be a way to precalculate where they would hit cheaply to spawn fx?").
; Source: build/canister_v2.js of the blast test range. Not run in the game [T].
{"canister_carrier_37"
	{on spawn
		{gravity 0}			; flies level (eIA_GameEntity.cpp:281-294) [T]
		{delay 1.7	; ALERT robz_canister_carrier_not_deleted (notes/robz-script-alerts.md): the carrier deletes itself at 0.971 s; this timer dies with it, so it runs only if the carrier still lives. Alert only
			{con "ROBZ-ALERT robz_canister_carrier_not_deleted: canister_carrier_37 still alive 1.7 s after its spawn, past its 0.971 s end, in dummy.inc canister_carrier_37 on spawn"}
		}
		{delay 0.225		; ring 12: 31.9 m game = real 81.3 m
			{blastwave c4 0.00013 r0 3.02 r1 3.03}	; inner, p 0.30
			{blastwave c4 0.00012 r0 4.46 r1 4.47}	; outer, p 0.20
		}
		{delay 0.265		; ring 13: 37.2 m game = real 95.0 m
			{blastwave c4 0.00013 r0 2.96 r1 2.97}	; inner, p 0.30
			{blastwave c4 0.00011 r0 5.21 r1 5.22}	; outer, p 0.10
		}
		{delay 0.305		; ring 14: 42.5 m game = real 108.5 m
			{blastwave c4 0.00013 r0 2.96 r1 2.97}	; inner, p 0.30
			{blastwave c4 0.00011 r0 5.95 r1 5.96}	; outer, p 0.10
		}
		{delay 0.346		; ring 15: 47.6 m game = real 121.6 m
			{blastwave c4 0.000125 r0 3.26 r1 3.27}	; inner, p 0.25
			{blastwave c4 0.00011 r0 6.67 r1 6.68}	; outer, p 0.10
		}
		{delay 0.399		; ring 16: 54.3 m game = real 138.6 m
			{blastwave c4 0.00012 r0 3.63 r1 3.64}	; inner, p 0.20
			{blastwave c4 0.000105 r0 7.60 r1 7.61}	; outer, p 0.05
		}
		{delay 0.462		; ring 17: 61.9 m game = real 158.0 m
			{blastwave c4 0.000115 r0 4.03 r1 4.04}	; inner, p 0.15
			{blastwave c4 0.000105 r0 8.67 r1 8.68}	; outer, p 0.05
		}
		{delay 0.536		; ring 18: 70.6 m game = real 180.2 m
			{blastwave c4 0.000115 r0 4.45 r1 4.46}	; inner, p 0.15
			{blastwave c4 0.000105 r0 9.88 r1 9.89}	; outer, p 0.05
		}
		{delay 0.624		; ring 19: 80.4 m game = real 205.4 m (past the range end: one narrow layer, chance tapered, owner: "Cannister is also still killing way passed its max range"; steps of 0.01 under 0.05, owner: "73.3 rarer")
			{blastwave c4 0.00011 r0 4.93 r1 4.94}	; one layer, p 0.10
		}
		{delay 0.688		; ring 20: 87.3 m game = real 223.0 m (past the range end: one narrow layer, chance tapered, owner: "Cannister is also still killing way passed its max range"; steps of 0.01 under 0.05, owner: "73.3 rarer")
			{blastwave c4 0.000105 r0 5.35 r1 5.36}	; one layer, p 0.05
		}
		{delay 0.760		; ring 21: 94.8 m game = real 242.1 m (past the range end: one narrow layer, chance tapered, owner: "Cannister is also still killing way passed its max range"; steps of 0.01 under 0.05, owner: "73.3 rarer")
			{blastwave c4 0.000102 r0 5.81 r1 5.82}	; one layer, p 0.02
		}
		{delay 0.841		; ring 22: 103.0 m game = real 262.9 m (past the range end: one narrow layer, chance tapered, owner: "Cannister is also still killing way passed its max range"; steps of 0.01 under 0.05, owner: "73.3 rarer")
			{blastwave c4 0.000101 r0 6.31 r1 6.32}	; one layer, p 0.01
		}
		{delay 0.921		; ring 23: 110.7 m game = real 282.7 m (past the range end: one narrow layer, chance tapered, owner: "Cannister is also still killing way passed its max range"; steps of 0.01 under 0.05, owner: "73.3 rarer")
			{blastwave c4 0.000101 r0 6.78 r1 6.79}	; one layer, p 0.01
		}
		{delay 0.971		; after the last ring + 0.05 s
			{delete}
		}
	}
	{on contact			; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped
		{delete}
	}
	{on ground_hit
		{delete}
	}
}

; canister_carrier_45: 45 mm canister carrier (design C, 2026-11-29). Spawned by the tail fx canister_tail_45 of the
; canister shell; flies the bore line at 100 m/s with no gravity and fires 18 timed rings of two layers. Each layer is a
; blastwave of constant energy E = 0.0001 x (1 + p) inside r0 (r1 = r0 + 0.01 m); human.inc blast_hit reads p back and rolls
; a kill with chance p. Ring k sits at d_k game m (t = d / 100); radii = 0.9..0.7 w inner, 1.6 w outer, w = 0.0965 x d;
; chances = the real pattern at real d / 0.3467 (game range 86.7 m = real 250 m). Source: E:\arsenal-tmp\wave1\canister\ringcalc.js [I/T]
{"canister_carrier_45"
	{on spawn
		{gravity 0}			; flies level (eIA_GameEntity.cpp:281-294) [T]
		{delay 1.5	; ALERT robz_canister_carrier_not_deleted 2026-11-29 (owner: "1 yes", alerts that cost a small test or one timer per shot), notes/robz-script-alerts.md: the carrier deletes itself at 0.917 s (end delay below, and the tail's lifetime); this timer dies with it, so it runs only if the carrier still lives at 1.5 s. Alert only: no delete, nothing else changed
			{con "ROBZ-ALERT robz_canister_carrier_not_deleted: canister_carrier_45 still alive 1.5 s after its spawn, past its 0.917 s end, in dummy.inc canister_carrier_45 on spawn"}
		}
		{delay 0.080		; ring 1: 8.0 m game = real 23.1 m
			{blastwave c4 0.000195 r0 0.69 r1 0.70}	; inner 0.90 w, p 0.95
			{blastwave c4 0.00015 r0 1.24 r1 1.25}	; outer 1.6 w, p 0.50
		}
		{delay 0.092		; ring 2: 9.2 m game = real 26.5 m
			{blastwave c4 0.000195 r0 0.79 r1 0.80}	; inner 0.89 w, p 0.95
			{blastwave c4 0.00013 r0 1.42 r1 1.43}	; outer 1.6 w, p 0.30
		}
		{delay 0.106		; ring 3: 10.6 m game = real 30.5 m
			{blastwave c4 0.00019 r0 0.90 r1 0.91}	; inner 0.88 w, p 0.90
			{blastwave c4 0.00015 r0 1.63 r1 1.64}	; outer 1.6 w, p 0.50
		}
		{delay 0.122		; ring 4: 12.2 m game = real 35.1 m
			{blastwave c4 0.000185 r0 1.02 r1 1.03}	; inner 0.86 w, p 0.85
			{blastwave c4 0.000135 r0 1.88 r1 1.89}	; outer 1.6 w, p 0.35
		}
		{delay 0.140		; ring 5: 14.0 m game = real 40.4 m
			{blastwave c4 0.00018 r0 1.15 r1 1.16}	; inner 0.85 w, p 0.80
			{blastwave c4 0.00013 r0 2.16 r1 2.17}	; outer 1.6 w, p 0.30
		}
		{delay 0.161		; ring 6: 16.1 m game = real 46.5 m
			{blastwave c4 0.00017 r0 1.31 r1 1.32}	; inner 0.84 w, p 0.70
			{blastwave c4 0.000135 r0 2.49 r1 2.50}	; outer 1.6 w, p 0.35
		}
		{delay 0.185		; ring 7: 18.5 m game = real 53.5 m
			{blastwave c4 0.000165 r0 1.48 r1 1.49}	; inner 0.83 w, p 0.65
			{blastwave c4 0.000125 r0 2.86 r1 2.87}	; outer 1.6 w, p 0.25
		}
		{delay 0.213		; ring 8: 21.3 m game = real 61.6 m
			{blastwave c4 0.000155 r0 1.68 r1 1.69}	; inner 0.82 w, p 0.55
			{blastwave c4 0.000125 r0 3.29 r1 3.30}	; outer 1.6 w, p 0.25
		}
		{delay 0.245		; ring 9: 24.5 m game = real 70.8 m
			{blastwave c4 0.00015 r0 1.91 r1 1.92}	; inner 0.81 w, p 0.50
			{blastwave c4 0.000115 r0 3.79 r1 3.80}	; outer 1.6 w, p 0.15
		}
		{delay 0.282		; ring 10: 28.2 m game = real 81.5 m
			{blastwave c4 0.00015 r0 2.16 r1 2.17}	; inner 0.79 w, p 0.50
			{blastwave c4 0.000115 r0 4.36 r1 4.37}	; outer 1.6 w, p 0.15
		}
		{delay 0.325		; ring 11: 32.5 m game = real 93.7 m
			{blastwave c4 0.00014 r0 2.45 r1 2.46}	; inner 0.78 w, p 0.40
			{blastwave c4 0.00011 r0 5.02 r1 5.03}	; outer 1.6 w, p 0.10
		}
		{delay 0.374		; ring 12: 37.4 m game = real 107.8 m
			{blastwave c4 0.00013 r0 2.78 r1 2.79}	; inner 0.77 w, p 0.30
			{blastwave c4 0.00011 r0 5.77 r1 5.78}	; outer 1.6 w, p 0.10
		}
		{delay 0.430		; ring 13: 43.0 m game = real 124.1 m
			{blastwave c4 0.00012 r0 3.15 r1 3.16}	; inner 0.76 w, p 0.20
			{blastwave c4 0.00011 r0 6.64 r1 6.65}	; outer 1.6 w, p 0.10
		}
		{delay 0.495		; ring 14: 49.5 m game = real 142.7 m
			{blastwave c4 0.000115 r0 3.57 r1 3.58}	; inner 0.75 w, p 0.15
			{blastwave c4 0.000105 r0 7.64 r1 7.65}	; outer 1.6 w, p 0.05
		}
		{delay 0.569		; ring 15: 56.9 m game = real 164.2 m
			{blastwave c4 0.000115 r0 4.04 r1 4.05}	; inner 0.74 w, p 0.15
			{blastwave c4 0.000105 r0 8.79 r1 8.80}	; outer 1.6 w, p 0.05
		}
		{delay 0.655		; ring 16: 65.5 m game = real 188.9 m
			{blastwave c4 0.00011 r0 4.57 r1 4.58}	; inner 0.72 w, p 0.10
		}
		{delay 0.753		; ring 17: 75.3 m game = real 217.3 m
			{blastwave c4 0.00011 r0 5.17 r1 5.18}	; inner 0.71 w, p 0.10
			{blastwave c4 0.000105 r0 11.63 r1 11.64}	; outer 1.6 w, p 0.05
		}
		{delay 0.867		; ring 18: 86.7 m game = real 250.0 m
			{blastwave c4 0.000105 r0 5.85 r1 5.86}	; inner 0.70 w, p 0.05
		}
		{delay 0.917		; end of the scaled range + 0.05 s
			{delete}
		}
	}
	{on contact			; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped
		{delete}
	}
	{on ground_hit
		{delete}
	}
}

; canister_near_76: 76 mm canister carrier, near part (design C, second test build 2026-11-30; owner: "a bit inconsistent even into a group and long range. Also needs to keep going passed max range").
; Starts at 60 m/s, slowed by air drag (time constant 2 s), no gravity. Ring at d game m fires at
; t = -2 x ln(1 - d / 120). Rings 3.5 to 20.7 m; the range end is 95.0 m, the pattern is carried on
; to 1.5 x the range end = 142.5 m (owner: "need the skeletons to go back to only have a chance to kill at 150% of max range"). Layer = blastwave of constant energy 0.0001 x (1 + p) inside r0;
; human.inc blast_hit reads p back and rolls a kill. The carrier is not seen; each ring shows dirt kicks (owner: "Keep canister as it is. Drop the balls but keep the dust fx.").
; Source: build/canister_v2.js of the blast test range. Not run in the game [T].
{"canister_near_76"
	{on spawn
		{gravity 0}			; flies level (eIA_GameEntity.cpp:281-294) [T]
		{delay 1.1	; ALERT robz_canister_carrier_not_deleted (notes/robz-script-alerts.md): the carrier deletes itself at 0.428 s; this timer dies with it, so it runs only if the carrier still lives. Alert only
			{con "ROBZ-ALERT robz_canister_carrier_not_deleted: canister_near_76 still alive 1.1 s after its spawn, past its 0.428 s end, in dummy.inc canister_near_76 on spawn"}
		}
		{delay 0.059		; ring 1: 3.5 m game = real 11.1 m
			{blastwave c4 0.000175 r0 1.31 r1 1.32}	; inner, p 0.75
			{blastwave c4 0.000175 r0 1.75 r1 1.76}	; outer, p 0.75
			{spawn "canister_balls_2"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.100		; ring 2: 5.8 m game = real 18.4 m
			{blastwave c4 0.00018 r0 1.28 r1 1.29}	; inner, p 0.80
			{blastwave c4 0.00017 r0 1.71 r1 1.72}	; outer, p 0.70
			{spawn "canister_balls_2"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.140		; ring 3: 8.1 m game = real 25.6 m
			{blastwave c4 0.00017 r0 1.26 r1 1.27}	; inner, p 0.70
			{blastwave c4 0.00018 r0 1.68 r1 1.69}	; outer, p 0.80
			{spawn "canister_balls_2"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.180		; ring 4: 10.4 m game = real 32.7 m
			{blastwave c4 0.00018 r0 1.23 r1 1.24}	; inner, p 0.80
			{blastwave c4 0.00017 r0 1.92 r1 1.93}	; outer, p 0.70
			{spawn "canister_balls_2"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.221		; ring 5: 12.5 m game = real 39.6 m
			{blastwave c4 0.00019 r0 1.28 r1 1.29}	; inner, p 0.90
			{blastwave c4 0.00013 r0 2.33 r1 2.34}	; outer, p 0.30
			{spawn "canister_balls_3"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.261		; ring 6: 14.7 m game = real 46.4 m
			{blastwave c4 0.000185 r0 1.49 r1 1.50}	; inner, p 0.85
			{blastwave c4 0.00014 r0 2.73 r1 2.74}	; outer, p 0.40
			{spawn "canister_balls_3"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.314		; ring 7: 17.4 m game = real 55.0 m
			{blastwave c4 0.00018 r0 1.76 r1 1.77}	; inner, p 0.80
			{blastwave c4 0.000145 r0 3.23 r1 3.24}	; outer, p 0.45
			{spawn "canister_balls_3"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.378		; ring 8: 20.7 m game = real 65.2 m
			{blastwave c4 0.00017 r0 2.07 r1 2.08}	; inner, p 0.70
			{blastwave c4 0.000125 r0 3.83 r1 3.84}	; outer, p 0.25
			{spawn "canister_balls_4_5"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.428		; after the last ring + 0.05 s
			{delete}
		}
	}
	{on contact			; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped
		{delete}
	}
	{on ground_hit
		{delete}
	}
}

; canister_carrier_76: 76 mm canister carrier, far part (design C, second test build 2026-11-30; owner: "a bit inconsistent even into a group and long range. Also needs to keep going passed max range").
; Starts at 150 m/s, slowed by air drag (time constant 2 s), no gravity. Ring at d game m fires at
; t = -2 x ln(1 - d / 300). Rings 24.5 to 131.7 m; the range end is 95.0 m, the pattern is carried on
; to 1.5 x the range end = 142.5 m (owner: "need the skeletons to go back to only have a chance to kill at 150% of max range"). Layer = blastwave of constant energy 0.0001 x (1 + p) inside r0;
; human.inc blast_hit reads p back and rolls a kill. The carrier is not seen; each ring shows dirt kicks (owner: "Keep canister as it is. Drop the balls but keep the dust fx.").
; Source: build/canister_v2.js of the blast test range. Not run in the game [T].
{"canister_carrier_76"
	{on spawn
		{gravity 0}			; flies level (eIA_GameEntity.cpp:281-294) [T]
		{delay 1.9	; ALERT robz_canister_carrier_not_deleted (notes/robz-script-alerts.md): the carrier deletes itself at 1.206 s; this timer dies with it, so it runs only if the carrier still lives. Alert only
			{con "ROBZ-ALERT robz_canister_carrier_not_deleted: canister_carrier_76 still alive 1.9 s after its spawn, past its 1.206 s end, in dummy.inc canister_carrier_76 on spawn"}
		}
		{delay 0.170		; ring 9: 24.5 m game = real 77.3 m
			{blastwave c4 0.00016 r0 3.10 r1 3.11}	; inner, p 0.60
			{blastwave c4 0.00014 r0 4.54 r1 4.55}	; outer, p 0.40
			{spawn "canister_balls_4_5"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.211		; ring 10: 30.0 m game = real 94.7 m
			{blastwave c4 0.00016 r0 3.04 r1 3.05}	; inner, p 0.60
			{blastwave c4 0.000125 r0 5.57 r1 5.58}	; outer, p 0.25
			{spawn "canister_balls_6_5"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.251		; ring 11: 35.4 m game = real 111.8 m
			{blastwave c4 0.000145 r0 3.41 r1 3.42}	; inner, p 0.45
			{blastwave c4 0.000115 r0 6.57 r1 6.58}	; outer, p 0.15
			{spawn "canister_balls_6_5"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.292		; ring 12: 40.7 m game = real 128.5 m
			{blastwave c4 0.00014 r0 3.86 r1 3.87}	; inner, p 0.40
			{blastwave c4 0.000115 r0 7.55 r1 7.56}	; outer, p 0.15
			{spawn "canister_balls_9"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.351		; ring 13: 48.2 m game = real 152.3 m
			{blastwave c4 0.000135 r0 4.49 r1 4.50}	; inner, p 0.35
			{blastwave c4 0.00011 r0 8.95 r1 8.96}	; outer, p 0.10
			{spawn "canister_balls_9"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.423		; ring 14: 57.2 m game = real 180.6 m
			{blastwave c4 0.00013 r0 5.19 r1 5.20}	; inner, p 0.30
			{blastwave c4 0.00011 r0 10.62 r1 10.63}	; outer, p 0.10
			{spawn "canister_balls_13"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.512		; ring 15: 67.8 m game = real 214.1 m
			{blastwave c4 0.000125 r0 5.97 r1 5.98}	; inner, p 0.25
			{blastwave c4 0.000105 r0 12.59 r1 12.60}	; outer, p 0.05
			{spawn "canister_balls_13"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.624		; ring 16: 80.4 m game = real 253.9 m
			{blastwave c4 0.00012 r0 6.83 r1 6.84}	; inner, p 0.20
			{blastwave c4 0.000105 r0 14.92 r1 14.93}	; outer, p 0.05
			{spawn "canister_balls_18"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.765		; ring 17: 95.3 m game = real 301.0 m (past the range end: one narrow layer, chance tapered, owner: "Cannister is also still killing way passed its max range"; steps of 0.01 under 0.05, owner: "73.3 rarer")
			{blastwave c4 0.000115 r0 7.74 r1 7.75}	; one layer, p 0.15
			{spawn "canister_balls_9"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 0.873		; ring 18: 106.2 m game = real 335.2 m (past the range end: one narrow layer, chance tapered, owner: "Cannister is also still killing way passed its max range"; steps of 0.01 under 0.05, owner: "73.3 rarer")
			{blastwave c4 0.000105 r0 8.62 r1 8.63}	; one layer, p 0.05
			{spawn "canister_balls_9"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 1.002		; ring 19: 118.2 m game = real 373.3 m (past the range end: one narrow layer, chance tapered, owner: "Cannister is also still killing way passed its max range"; steps of 0.01 under 0.05, owner: "73.3 rarer")
			{blastwave c4 0.000102 r0 9.60 r1 9.61}	; one layer, p 0.02
			{spawn "canister_balls_9"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 1.156		; ring 20: 131.7 m game = real 415.8 m (past the range end: one narrow layer, chance tapered, owner: "Cannister is also still killing way passed its max range"; steps of 0.01 under 0.05, owner: "73.3 rarer")
			{blastwave c4 0.000101 r0 10.69 r1 10.70}	; one layer, p 0.01
			{spawn "canister_balls_13"}	; the look of this ring (owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx") 2026-11-30
		}
		{delay 1.206		; after the last ring + 0.05 s
			{delete}
		}
	}
	{on contact			; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped
		{delete}
	}
	{on ground_hit
		{delete}
	}
}

; shrapnel_carrier_76: Soviet Sh-354, 76 mm (ZiS-3, F-32, F-34, ZiS-5) shrapnel carrier (shrapnel build 2026-11-29, design O1 with the O5 arc). Spawned by the tail fx
; shrapnel_tail_76; flies at 100 m/s with gravity 0.3182 = 9.81 x 1.5 x (100 / 680)^2, so it keeps the shell's own arc (HE
; speed 680, params gravity 1.5; was 2.1215 from gravity 10, a build error fixed 2026-11-29) [I, T]. Fixed time fuze: nothing until 0.892 s (burst 89.17 game m = HE range 180 - zone 90.83),
; then 19 rings of two layers (inner 0.8 w, outer 1.6 w, w = 0.5 + tan 8 deg x m past the burst), raised 1 m (offset 0 0 20: engine units of 1/20 m, fixed 2026-11-29).
; Each layer is a sourceless blastwave of code E = 0.0001 x (1 + p) inside r0 (r1 = r0 + 0.01 m): human.inc blast_hit
; -> canister_ring rolls a kill with chance p. Model: E:\arsenal-tmp\wave7\shrapnel\build.js (zone.js) [I/T].
; TEST canister_v2 2026-11-30 (owner: "Setup the 76 cannisters and shrapnel in the test"): the delays of this block are remapped for the air drag,
; t = -2 x ln(1 - d / 400) with the tail speed 200 (test copy of shrapnel_tail_76.def); the burst is at 0.505 s. Distances in the comments hold.
{"shrapnel_carrier_76"
	{on spawn
		{gravity 1.0796}	; TEST canister_v2 2026-11-30: the same drop at the burst with the start speed 200 and the air drag; was 0.3182 |		; the shell's arc at 100 m/s (eIA_GameEntity.cpp:281-300 [V]; the flight [T]); was 2.1215 (fixed 2026-11-29)
		{delay 1.6	; ALERT robz_shrapnel_carrier_not_deleted 2026-11-29 (shrapnel build 2026-11-29): the carrier deletes itself at 0.900 s; this timer dies with it, so it runs only if the carrier still lives. Alert only
			{con "ROBZ-ALERT robz_shrapnel_carrier_not_deleted: shrapnel_carrier_76 still alive 1.6 s after its spawn, past its 0.900 s end, in dummy.inc shrapnel_carrier_76 on spawn"}
		}
		{delay 0.505		; the burst (fuze time): from here a stop on a wall or the ground is normal
			{tags add "shr_burst"}	; a tag, not a flag (flag table 127 of 128)
		}
		{delay 0.518		; ring 1: 91.2 m game, 2.0 m past the burst = real 6 m
			{blastwave c4 0.000195 r0 0.62 r1 0.63 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.25 r1 1.26 offset 0 0 20}	; outer 1.6 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.522		; ring 2: 91.9 m game, 2.7 m past the burst = real 8 m
			{blastwave c4 0.000195 r0 0.71 r1 0.72 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.42 r1 1.43 offset 0 0 20}	; outer 1.6 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.528		; ring 3: 92.8 m game, 3.6 m past the burst = real 11 m
			{blastwave c4 0.000195 r0 0.80 r1 0.81 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00019 r0 1.61 r1 1.62 offset 0 0 20}	; outer 1.6 w, p 0.90 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.534		; ring 4: 93.7 m game, 4.6 m past the burst = real 14 m
			{blastwave c4 0.000195 r0 0.91 r1 0.92 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00018 r0 1.83 r1 1.84 offset 0 0 20}	; outer 1.6 w, p 0.80 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.541		; ring 5: 94.8 m game, 5.7 m past the burst = real 17 m
			{blastwave c4 0.000195 r0 1.04 r1 1.05 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000165 r0 2.07 r1 2.08 offset 0 0 20}	; outer 1.6 w, p 0.65 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.550		; ring 6: 96.1 m game, 6.9 m past the burst = real 21 m
			{blastwave c4 0.00019 r0 1.18 r1 1.19 offset 0 0 20}	; inner 0.8 w, p 0.90 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00015 r0 2.35 r1 2.36 offset 0 0 20}	; outer 1.6 w, p 0.50 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.559		; ring 7: 97.5 m game, 8.3 m past the burst = real 25 m
			{blastwave c4 0.00018 r0 1.34 r1 1.35 offset 0 0 20}	; inner 0.8 w, p 0.80 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00014 r0 2.67 r1 2.68 offset 0 0 20}	; outer 1.6 w, p 0.40 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.569		; ring 8: 99.1 m game, 9.9 m past the burst = real 30 m
			{blastwave c4 0.000165 r0 1.52 r1 1.53 offset 0 0 20}	; inner 0.8 w, p 0.65 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00013 r0 3.03 r1 3.04 offset 0 0 20}	; outer 1.6 w, p 0.30 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.581		; ring 9: 100.9 m game, 11.7 m past the burst = real 36 m
			{blastwave c4 0.000155 r0 1.72 r1 1.73 offset 0 0 20}	; inner 0.8 w, p 0.55 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00012 r0 3.44 r1 3.45 offset 0 0 20}	; outer 1.6 w, p 0.20 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.595		; ring 10: 103.0 m game, 13.8 m past the burst = real 42 m
			{blastwave c4 0.000145 r0 1.95 r1 1.96 offset 0 0 20}	; inner 0.8 w, p 0.45 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000115 r0 3.90 r1 3.91 offset 0 0 20}	; outer 1.6 w, p 0.15 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.611		; ring 11: 105.3 m game, 16.1 m past the burst = real 49 m
			{blastwave c4 0.000135 r0 2.22 r1 2.23 offset 0 0 20}	; inner 0.8 w, p 0.35 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 4.43 r1 4.44 offset 0 0 20}	; outer 1.6 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.629		; ring 12: 108.0 m game, 18.8 m past the burst = real 57 m
			{blastwave c4 0.000125 r0 2.51 r1 2.52 offset 0 0 20}	; inner 0.8 w, p 0.25 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 5.03 r1 5.04 offset 0 0 20}	; outer 1.6 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.650		; ring 13: 111.0 m game, 21.8 m past the burst = real 66 m
			{blastwave c4 0.00012 r0 2.85 r1 2.86 offset 0 0 20}	; inner 0.8 w, p 0.20 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 5.71 r1 5.72 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.674		; ring 14: 114.4 m game, 25.2 m past the burst = real 76 m
			{blastwave c4 0.000115 r0 3.24 r1 3.25 offset 0 0 20}	; inner 0.8 w, p 0.15 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 6.48 r1 6.49 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.701		; ring 15: 118.3 m game, 29.1 m past the burst = real 88 m
			{blastwave c4 0.00011 r0 3.68 r1 3.69 offset 0 0 20}	; inner 0.8 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 7.35 r1 7.36 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.733		; ring 16: 122.7 m game, 33.5 m past the burst = real 102 m
			{blastwave c4 0.00011 r0 4.17 r1 4.18 offset 0 0 20}	; inner 0.8 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 8.34 r1 8.35 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.769		; ring 17: 127.7 m game, 38.5 m past the burst = real 117 m
			{blastwave c4 0.000105 r0 4.73 r1 4.74 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 9.47 r1 9.48 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.811		; ring 18: 133.4 m game, 44.2 m past the burst = real 134 m
			{blastwave c4 0.000105 r0 5.37 r1 5.38 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 10.75 r1 10.76 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.860		; ring 19: 139.8 m game, 50.7 m past the burst = real 153 m
			{blastwave c4 0.000105 r0 6.10 r1 6.11 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 12.20 r1 12.21 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.900		; last ring + 0.05 s
			{delete}
		}
	}
	{on contact			; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_76 met a wall, vehicle, gun or tree before its burst at 0.505 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_76 on contact"}}	; ALERT 2026-11-29
		{delete}
	}
	{on ground_hit		; the ground at the aim point (the arc ends there) or a slope before it
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_76 met the ground before its burst at 0.505 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_76 on ground_hit"}}	; ALERT 2026-11-29
		{delete}
	}
}

; shrapnel_carrier_76l11: Soviet Sh-354, 76 mm (L-11) shrapnel carrier (shrapnel build 2026-11-29, design O1 with the O5 arc). Spawned by the tail fx
; shrapnel_tail_76l11; flies at 100 m/s with gravity 0.3891 = 9.81 x 1.5 x (100 / 615)^2, so it keeps the shell's own arc (HE
; speed 615, params gravity 1.5; was 2.5937 from gravity 10, a build error fixed 2026-11-29) [I, T]. Fixed time fuze: nothing until 0.892 s (burst 89.17 game m = HE range 180 - zone 90.83),
; then 19 rings of two layers (inner 0.8 w, outer 1.6 w, w = 0.5 + tan 8 deg x m past the burst), raised 1 m (offset 0 0 20: engine units of 1/20 m, fixed 2026-11-29).
; Each layer is a sourceless blastwave of code E = 0.0001 x (1 + p) inside r0 (r1 = r0 + 0.01 m): human.inc blast_hit
; -> canister_ring rolls a kill with chance p. Model: E:\arsenal-tmp\wave7\shrapnel\build.js (zone.js) [I/T].
{"shrapnel_carrier_76l11"
	{on spawn
		{gravity 0.3891}		; the shell's arc at 100 m/s (eIA_GameEntity.cpp:281-300 [V]; the flight [T]); was 2.5937 (fixed 2026-11-29)
		{delay 1.95	; ALERT robz_shrapnel_carrier_not_deleted 2026-11-29 (shrapnel build 2026-11-29): the carrier deletes itself at 1.450 s; this timer dies with it, so it runs only if the carrier still lives. Alert only
			{con "ROBZ-ALERT robz_shrapnel_carrier_not_deleted: shrapnel_carrier_76l11 still alive 1.95 s after its spawn, past its 1.450 s end, in dummy.inc shrapnel_carrier_76l11 on spawn"}
		}
		{delay 0.892		; the burst (fuze time): from here a stop on a wall or the ground is normal
			{tags add "shr_burst"}	; a tag, not a flag (flag table 127 of 128)
		}
		{delay 0.912		; ring 1: 91.2 m game, 2.0 m past the burst = real 6 m
			{blastwave c4 0.000195 r0 0.62 r1 0.63 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.25 r1 1.26 offset 0 0 20}	; outer 1.6 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.919		; ring 2: 91.9 m game, 2.7 m past the burst = real 8 m
			{blastwave c4 0.000195 r0 0.71 r1 0.72 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.42 r1 1.43 offset 0 0 20}	; outer 1.6 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.928		; ring 3: 92.8 m game, 3.6 m past the burst = real 11 m
			{blastwave c4 0.000195 r0 0.80 r1 0.81 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00019 r0 1.61 r1 1.62 offset 0 0 20}	; outer 1.6 w, p 0.90 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.937		; ring 4: 93.7 m game, 4.6 m past the burst = real 14 m
			{blastwave c4 0.000195 r0 0.91 r1 0.92 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00018 r0 1.83 r1 1.84 offset 0 0 20}	; outer 1.6 w, p 0.80 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.948		; ring 5: 94.8 m game, 5.7 m past the burst = real 17 m
			{blastwave c4 0.000195 r0 1.04 r1 1.05 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000165 r0 2.07 r1 2.08 offset 0 0 20}	; outer 1.6 w, p 0.65 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.961		; ring 6: 96.1 m game, 6.9 m past the burst = real 21 m
			{blastwave c4 0.00019 r0 1.18 r1 1.19 offset 0 0 20}	; inner 0.8 w, p 0.90 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00015 r0 2.35 r1 2.36 offset 0 0 20}	; outer 1.6 w, p 0.50 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.975		; ring 7: 97.5 m game, 8.3 m past the burst = real 25 m
			{blastwave c4 0.00018 r0 1.34 r1 1.35 offset 0 0 20}	; inner 0.8 w, p 0.80 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00014 r0 2.67 r1 2.68 offset 0 0 20}	; outer 1.6 w, p 0.40 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.991		; ring 8: 99.1 m game, 9.9 m past the burst = real 30 m
			{blastwave c4 0.000165 r0 1.52 r1 1.53 offset 0 0 20}	; inner 0.8 w, p 0.65 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00013 r0 3.03 r1 3.04 offset 0 0 20}	; outer 1.6 w, p 0.30 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.009		; ring 9: 100.9 m game, 11.7 m past the burst = real 36 m
			{blastwave c4 0.000155 r0 1.72 r1 1.73 offset 0 0 20}	; inner 0.8 w, p 0.55 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00012 r0 3.44 r1 3.45 offset 0 0 20}	; outer 1.6 w, p 0.20 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.030		; ring 10: 103.0 m game, 13.8 m past the burst = real 42 m
			{blastwave c4 0.000145 r0 1.95 r1 1.96 offset 0 0 20}	; inner 0.8 w, p 0.45 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000115 r0 3.90 r1 3.91 offset 0 0 20}	; outer 1.6 w, p 0.15 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.053		; ring 11: 105.3 m game, 16.1 m past the burst = real 49 m
			{blastwave c4 0.000135 r0 2.22 r1 2.23 offset 0 0 20}	; inner 0.8 w, p 0.35 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 4.43 r1 4.44 offset 0 0 20}	; outer 1.6 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.080		; ring 12: 108.0 m game, 18.8 m past the burst = real 57 m
			{blastwave c4 0.000125 r0 2.51 r1 2.52 offset 0 0 20}	; inner 0.8 w, p 0.25 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 5.03 r1 5.04 offset 0 0 20}	; outer 1.6 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.110		; ring 13: 111.0 m game, 21.8 m past the burst = real 66 m
			{blastwave c4 0.00012 r0 2.85 r1 2.86 offset 0 0 20}	; inner 0.8 w, p 0.20 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 5.71 r1 5.72 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.144		; ring 14: 114.4 m game, 25.2 m past the burst = real 76 m
			{blastwave c4 0.000115 r0 3.24 r1 3.25 offset 0 0 20}	; inner 0.8 w, p 0.15 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 6.48 r1 6.49 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.183		; ring 15: 118.3 m game, 29.1 m past the burst = real 88 m
			{blastwave c4 0.00011 r0 3.68 r1 3.69 offset 0 0 20}	; inner 0.8 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 7.35 r1 7.36 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.227		; ring 16: 122.7 m game, 33.5 m past the burst = real 102 m
			{blastwave c4 0.00011 r0 4.17 r1 4.18 offset 0 0 20}	; inner 0.8 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 8.34 r1 8.35 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.277		; ring 17: 127.7 m game, 38.5 m past the burst = real 117 m
			{blastwave c4 0.000105 r0 4.73 r1 4.74 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 9.47 r1 9.48 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.334		; ring 18: 133.4 m game, 44.2 m past the burst = real 134 m
			{blastwave c4 0.000105 r0 5.37 r1 5.38 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 10.75 r1 10.76 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.398		; ring 19: 139.8 m game, 50.7 m past the burst = real 153 m
			{blastwave c4 0.000105 r0 6.10 r1 6.11 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 12.20 r1 12.21 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.450		; last ring + 0.05 s
			{delete}
		}
	}
	{on contact			; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_76l11 met a wall, vehicle, gun or tree before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_76l11 on contact"}}	; ALERT 2026-11-29
		{delete}
	}
	{on ground_hit		; the ground at the aim point (the arc ends there) or a slope before it
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_76l11 met the ground before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_76l11 on ground_hit"}}	; ALERT 2026-11-29
		{delete}
	}
}

; shrapnel_carrier_76reg: Soviet Sh-354, 76 mm regimental (KT-28) shrapnel carrier (shrapnel build 2026-11-29, design O1 with the O5 arc). Spawned by the tail fx
; shrapnel_tail_76reg; flies at 100 m/s with gravity 2.8663 = 9.81 x 4 x (100 / 370)^2, so it keeps the shell's own arc (HE
; speed 370, params gravity 4; was 7.1658 from gravity 10, a build error fixed 2026-11-29) [I, T]. Fixed time fuze: nothing until 0.892 s (burst 89.17 game m = HE range 180 - zone 90.83),
; then 19 rings of two layers (inner 0.8 w, outer 1.6 w, w = 0.5 + tan 8 deg x m past the burst), raised 0.5 m (offset 0 0 10: engine units of 1/20 m, fixed 2026-11-29).
; Each layer is a sourceless blastwave of code E = 0.0001 x (1 + p) inside r0 (r1 = r0 + 0.01 m): human.inc blast_hit
; -> canister_ring rolls a kill with chance p. Model: E:\arsenal-tmp\wave7\shrapnel\build.js (zone.js) [I/T].
{"shrapnel_carrier_76reg"
	{on spawn
		{gravity 2.8663}		; the shell's arc at 100 m/s (eIA_GameEntity.cpp:281-300 [V]; the flight [T]); was 7.1658 (fixed 2026-11-29)
		{delay 1.95	; ALERT robz_shrapnel_carrier_not_deleted 2026-11-29 (shrapnel build 2026-11-29): the carrier deletes itself at 1.450 s; this timer dies with it, so it runs only if the carrier still lives. Alert only
			{con "ROBZ-ALERT robz_shrapnel_carrier_not_deleted: shrapnel_carrier_76reg still alive 1.95 s after its spawn, past its 1.450 s end, in dummy.inc shrapnel_carrier_76reg on spawn"}
		}
		{delay 0.892		; the burst (fuze time): from here a stop on a wall or the ground is normal
			{tags add "shr_burst"}	; a tag, not a flag (flag table 127 of 128)
		}
		{delay 0.912		; ring 1: 91.2 m game, 2.0 m past the burst = real 6 m
			{blastwave c4 0.000195 r0 0.62 r1 0.63 offset 0 0 10}	; inner 0.8 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.25 r1 1.26 offset 0 0 10}	; outer 1.6 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.919		; ring 2: 91.9 m game, 2.7 m past the burst = real 8 m
			{blastwave c4 0.000195 r0 0.71 r1 0.72 offset 0 0 10}	; inner 0.8 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.42 r1 1.43 offset 0 0 10}	; outer 1.6 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.928		; ring 3: 92.8 m game, 3.6 m past the burst = real 11 m
			{blastwave c4 0.000195 r0 0.80 r1 0.81 offset 0 0 10}	; inner 0.8 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00019 r0 1.61 r1 1.62 offset 0 0 10}	; outer 1.6 w, p 0.90 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.937		; ring 4: 93.7 m game, 4.6 m past the burst = real 14 m
			{blastwave c4 0.000195 r0 0.91 r1 0.92 offset 0 0 10}	; inner 0.8 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00018 r0 1.83 r1 1.84 offset 0 0 10}	; outer 1.6 w, p 0.80 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.948		; ring 5: 94.8 m game, 5.7 m past the burst = real 17 m
			{blastwave c4 0.000195 r0 1.04 r1 1.05 offset 0 0 10}	; inner 0.8 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000165 r0 2.07 r1 2.08 offset 0 0 10}	; outer 1.6 w, p 0.65 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.961		; ring 6: 96.1 m game, 6.9 m past the burst = real 21 m
			{blastwave c4 0.00019 r0 1.18 r1 1.19 offset 0 0 10}	; inner 0.8 w, p 0.90 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00015 r0 2.35 r1 2.36 offset 0 0 10}	; outer 1.6 w, p 0.50 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.975		; ring 7: 97.5 m game, 8.3 m past the burst = real 25 m
			{blastwave c4 0.00018 r0 1.34 r1 1.35 offset 0 0 10}	; inner 0.8 w, p 0.80 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00014 r0 2.67 r1 2.68 offset 0 0 10}	; outer 1.6 w, p 0.40 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.991		; ring 8: 99.1 m game, 9.9 m past the burst = real 30 m
			{blastwave c4 0.000165 r0 1.52 r1 1.53 offset 0 0 10}	; inner 0.8 w, p 0.65 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00013 r0 3.03 r1 3.04 offset 0 0 10}	; outer 1.6 w, p 0.30 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.009		; ring 9: 100.9 m game, 11.7 m past the burst = real 36 m
			{blastwave c4 0.000155 r0 1.72 r1 1.73 offset 0 0 10}	; inner 0.8 w, p 0.55 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00012 r0 3.44 r1 3.45 offset 0 0 10}	; outer 1.6 w, p 0.20 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.030		; ring 10: 103.0 m game, 13.8 m past the burst = real 42 m
			{blastwave c4 0.000145 r0 1.95 r1 1.96 offset 0 0 10}	; inner 0.8 w, p 0.45 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000115 r0 3.90 r1 3.91 offset 0 0 10}	; outer 1.6 w, p 0.15 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.053		; ring 11: 105.3 m game, 16.1 m past the burst = real 49 m
			{blastwave c4 0.000135 r0 2.22 r1 2.23 offset 0 0 10}	; inner 0.8 w, p 0.35 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 4.43 r1 4.44 offset 0 0 10}	; outer 1.6 w, p 0.10 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.080		; ring 12: 108.0 m game, 18.8 m past the burst = real 57 m
			{blastwave c4 0.000125 r0 2.51 r1 2.52 offset 0 0 10}	; inner 0.8 w, p 0.25 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 5.03 r1 5.04 offset 0 0 10}	; outer 1.6 w, p 0.10 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.110		; ring 13: 111.0 m game, 21.8 m past the burst = real 66 m
			{blastwave c4 0.00012 r0 2.85 r1 2.86 offset 0 0 10}	; inner 0.8 w, p 0.20 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 5.71 r1 5.72 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.144		; ring 14: 114.4 m game, 25.2 m past the burst = real 76 m
			{blastwave c4 0.000115 r0 3.24 r1 3.25 offset 0 0 10}	; inner 0.8 w, p 0.15 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 6.48 r1 6.49 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.183		; ring 15: 118.3 m game, 29.1 m past the burst = real 88 m
			{blastwave c4 0.00011 r0 3.68 r1 3.69 offset 0 0 10}	; inner 0.8 w, p 0.10 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 7.35 r1 7.36 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.227		; ring 16: 122.7 m game, 33.5 m past the burst = real 102 m
			{blastwave c4 0.00011 r0 4.17 r1 4.18 offset 0 0 10}	; inner 0.8 w, p 0.10 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 8.34 r1 8.35 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.277		; ring 17: 127.7 m game, 38.5 m past the burst = real 117 m
			{blastwave c4 0.000105 r0 4.73 r1 4.74 offset 0 0 10}	; inner 0.8 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 9.47 r1 9.48 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.334		; ring 18: 133.4 m game, 44.2 m past the burst = real 134 m
			{blastwave c4 0.000105 r0 5.37 r1 5.38 offset 0 0 10}	; inner 0.8 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 10.75 r1 10.76 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.398		; ring 19: 139.8 m game, 50.7 m past the burst = real 153 m
			{blastwave c4 0.000105 r0 6.10 r1 6.11 offset 0 0 10}	; inner 0.8 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 12.20 r1 12.21 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.450		; last ring + 0.05 s
			{delete}
		}
	}
	{on contact			; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_76reg met a wall, vehicle, gun or tree before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_76reg on contact"}}	; ALERT 2026-11-29
		{delete}
	}
	{on ground_hit		; the ground at the aim point (the arc ends there) or a slope before it
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_76reg met the ground before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_76reg on ground_hit"}}	; ALERT 2026-11-29
		{delete}
	}
}

; shrapnel_carrier_76reg43: Soviet Sh-354, 76 mm regimental (M1943) shrapnel carrier (shrapnel build 2026-11-29, design O1 with the O5 arc). Spawned by the tail fx
; shrapnel_tail_76reg43; flies at 100 m/s with gravity 5.7165 = 9.81 x 4 x (100 / 262)^2, so it keeps the shell's own arc (HE
; speed 262, params gravity 4; was 14.2911 from gravity 10, a build error fixed 2026-11-29) [I, T]. Fixed time fuze: nothing until 0.892 s (burst 89.17 game m = HE range 180 - zone 90.83),
; then 19 rings of two layers (inner 0.8 w, outer 1.6 w, w = 0.5 + tan 8 deg x m past the burst), not raised (high arc).
; Each layer is a sourceless blastwave of code E = 0.0001 x (1 + p) inside r0 (r1 = r0 + 0.01 m): human.inc blast_hit
; -> canister_ring rolls a kill with chance p. Model: E:\arsenal-tmp\wave7\shrapnel\build.js (zone.js) [I/T].
{"shrapnel_carrier_76reg43"
	{on spawn
		{gravity 5.7165}		; the shell's arc at 100 m/s (eIA_GameEntity.cpp:281-300 [V]; the flight [T]); was 14.2911 (fixed 2026-11-29)
		{delay 1.95	; ALERT robz_shrapnel_carrier_not_deleted 2026-11-29 (shrapnel build 2026-11-29): the carrier deletes itself at 1.450 s; this timer dies with it, so it runs only if the carrier still lives. Alert only
			{con "ROBZ-ALERT robz_shrapnel_carrier_not_deleted: shrapnel_carrier_76reg43 still alive 1.95 s after its spawn, past its 1.450 s end, in dummy.inc shrapnel_carrier_76reg43 on spawn"}
		}
		{delay 0.892		; the burst (fuze time): from here a stop on a wall or the ground is normal
			{tags add "shr_burst"}	; a tag, not a flag (flag table 127 of 128)
		}
		{delay 0.912		; ring 1: 91.2 m game, 2.0 m past the burst = real 6 m
			{blastwave c4 0.000195 r0 0.62 r1 0.63}	; inner 0.8 w, p 0.95
			{blastwave c4 0.000195 r0 1.25 r1 1.26}	; outer 1.6 w, p 0.95
		}
		{delay 0.919		; ring 2: 91.9 m game, 2.7 m past the burst = real 8 m
			{blastwave c4 0.000195 r0 0.71 r1 0.72}	; inner 0.8 w, p 0.95
			{blastwave c4 0.000195 r0 1.42 r1 1.43}	; outer 1.6 w, p 0.95
		}
		{delay 0.928		; ring 3: 92.8 m game, 3.6 m past the burst = real 11 m
			{blastwave c4 0.000195 r0 0.80 r1 0.81}	; inner 0.8 w, p 0.95
			{blastwave c4 0.00019 r0 1.61 r1 1.62}	; outer 1.6 w, p 0.90
		}
		{delay 0.937		; ring 4: 93.7 m game, 4.6 m past the burst = real 14 m
			{blastwave c4 0.000195 r0 0.91 r1 0.92}	; inner 0.8 w, p 0.95
			{blastwave c4 0.00018 r0 1.83 r1 1.84}	; outer 1.6 w, p 0.80
		}
		{delay 0.948		; ring 5: 94.8 m game, 5.7 m past the burst = real 17 m
			{blastwave c4 0.000195 r0 1.04 r1 1.05}	; inner 0.8 w, p 0.95
			{blastwave c4 0.000165 r0 2.07 r1 2.08}	; outer 1.6 w, p 0.65
		}
		{delay 0.961		; ring 6: 96.1 m game, 6.9 m past the burst = real 21 m
			{blastwave c4 0.00019 r0 1.18 r1 1.19}	; inner 0.8 w, p 0.90
			{blastwave c4 0.00015 r0 2.35 r1 2.36}	; outer 1.6 w, p 0.50
		}
		{delay 0.975		; ring 7: 97.5 m game, 8.3 m past the burst = real 25 m
			{blastwave c4 0.00018 r0 1.34 r1 1.35}	; inner 0.8 w, p 0.80
			{blastwave c4 0.00014 r0 2.67 r1 2.68}	; outer 1.6 w, p 0.40
		}
		{delay 0.991		; ring 8: 99.1 m game, 9.9 m past the burst = real 30 m
			{blastwave c4 0.000165 r0 1.52 r1 1.53}	; inner 0.8 w, p 0.65
			{blastwave c4 0.00013 r0 3.03 r1 3.04}	; outer 1.6 w, p 0.30
		}
		{delay 1.009		; ring 9: 100.9 m game, 11.7 m past the burst = real 36 m
			{blastwave c4 0.000155 r0 1.72 r1 1.73}	; inner 0.8 w, p 0.55
			{blastwave c4 0.00012 r0 3.44 r1 3.45}	; outer 1.6 w, p 0.20
		}
		{delay 1.030		; ring 10: 103.0 m game, 13.8 m past the burst = real 42 m
			{blastwave c4 0.000145 r0 1.95 r1 1.96}	; inner 0.8 w, p 0.45
			{blastwave c4 0.000115 r0 3.90 r1 3.91}	; outer 1.6 w, p 0.15
		}
		{delay 1.053		; ring 11: 105.3 m game, 16.1 m past the burst = real 49 m
			{blastwave c4 0.000135 r0 2.22 r1 2.23}	; inner 0.8 w, p 0.35
			{blastwave c4 0.00011 r0 4.43 r1 4.44}	; outer 1.6 w, p 0.10
		}
		{delay 1.080		; ring 12: 108.0 m game, 18.8 m past the burst = real 57 m
			{blastwave c4 0.000125 r0 2.51 r1 2.52}	; inner 0.8 w, p 0.25
			{blastwave c4 0.00011 r0 5.03 r1 5.04}	; outer 1.6 w, p 0.10
		}
		{delay 1.110		; ring 13: 111.0 m game, 21.8 m past the burst = real 66 m
			{blastwave c4 0.00012 r0 2.85 r1 2.86}	; inner 0.8 w, p 0.20
			{blastwave c4 0.000105 r0 5.71 r1 5.72}	; outer 1.6 w, p 0.05
		}
		{delay 1.144		; ring 14: 114.4 m game, 25.2 m past the burst = real 76 m
			{blastwave c4 0.000115 r0 3.24 r1 3.25}	; inner 0.8 w, p 0.15
			{blastwave c4 0.000105 r0 6.48 r1 6.49}	; outer 1.6 w, p 0.05
		}
		{delay 1.183		; ring 15: 118.3 m game, 29.1 m past the burst = real 88 m
			{blastwave c4 0.00011 r0 3.68 r1 3.69}	; inner 0.8 w, p 0.10
			{blastwave c4 0.000105 r0 7.35 r1 7.36}	; outer 1.6 w, p 0.05
		}
		{delay 1.227		; ring 16: 122.7 m game, 33.5 m past the burst = real 102 m
			{blastwave c4 0.00011 r0 4.17 r1 4.18}	; inner 0.8 w, p 0.10
			{blastwave c4 0.000105 r0 8.34 r1 8.35}	; outer 1.6 w, p 0.05
		}
		{delay 1.277		; ring 17: 127.7 m game, 38.5 m past the burst = real 117 m
			{blastwave c4 0.000105 r0 4.73 r1 4.74}	; inner 0.8 w, p 0.05
			{blastwave c4 0.000105 r0 9.47 r1 9.48}	; outer 1.6 w, p 0.05
		}
		{delay 1.334		; ring 18: 133.4 m game, 44.2 m past the burst = real 134 m
			{blastwave c4 0.000105 r0 5.37 r1 5.38}	; inner 0.8 w, p 0.05
			{blastwave c4 0.000105 r0 10.75 r1 10.76}	; outer 1.6 w, p 0.05
		}
		{delay 1.398		; ring 19: 139.8 m game, 50.7 m past the burst = real 153 m
			{blastwave c4 0.000105 r0 6.10 r1 6.11}	; inner 0.8 w, p 0.05
			{blastwave c4 0.000105 r0 12.20 r1 12.21}	; outer 1.6 w, p 0.05
		}
		{delay 1.450		; last ring + 0.05 s
			{delete}
		}
	}
	{on contact			; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_76reg43 met a wall, vehicle, gun or tree before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_76reg43 on contact"}}	; ALERT 2026-11-29
		{delete}
	}
	{on ground_hit		; the ground at the aim point (the arc ends there) or a slope before it
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_76reg43 met the ground before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_76reg43 on ground_hit"}}	; ALERT 2026-11-29
		{delete}
	}
}

; shrapnel_carrier_76mtn: Russian Sh-354 (USh-352), 76 mm mountain M1909 shrapnel carrier (shrapnel build 2026-11-29, design O1 with the O5 arc). Spawned by the tail fx
; shrapnel_tail_76mtn; flies at 100 m/s with gravity 0.6618 = 9.81 x 1 x (100 / 385)^2, so it keeps the shell's own arc (HE
; speed 385, params gravity 1) [I, T]. Fixed time fuze: nothing until 0.892 s (burst 89.17 game m = HE range 180 - zone 90.83),
; then 19 rings of two layers (inner 0.8 w, outer 1.6 w, w = 0.5 + tan 8 deg x m past the burst), raised 1 m (offset 0 0 20: engine units of 1/20 m, fixed 2026-11-29).
; Each layer is a sourceless blastwave of code E = 0.0001 x (1 + p) inside r0 (r1 = r0 + 0.01 m): human.inc blast_hit
; -> canister_ring rolls a kill with chance p. Model: E:\arsenal-tmp\wave7\shrapnel\build.js (zone.js) [I/T].
{"shrapnel_carrier_76mtn"
	{on spawn
		{gravity 0.6618}		; the shell's arc at 100 m/s (eIA_GameEntity.cpp:281-300 [V]; the flight [T])
		{delay 1.95	; ALERT robz_shrapnel_carrier_not_deleted 2026-11-29 (shrapnel build 2026-11-29): the carrier deletes itself at 1.450 s; this timer dies with it, so it runs only if the carrier still lives. Alert only
			{con "ROBZ-ALERT robz_shrapnel_carrier_not_deleted: shrapnel_carrier_76mtn still alive 1.95 s after its spawn, past its 1.450 s end, in dummy.inc shrapnel_carrier_76mtn on spawn"}
		}
		{delay 0.892		; the burst (fuze time): from here a stop on a wall or the ground is normal
			{tags add "shr_burst"}	; a tag, not a flag (flag table 127 of 128)
		}
		{delay 0.912		; ring 1: 91.2 m game, 2.0 m past the burst = real 6 m
			{blastwave c4 0.000195 r0 0.62 r1 0.63 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.25 r1 1.26 offset 0 0 20}	; outer 1.6 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.919		; ring 2: 91.9 m game, 2.7 m past the burst = real 8 m
			{blastwave c4 0.000195 r0 0.71 r1 0.72 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.42 r1 1.43 offset 0 0 20}	; outer 1.6 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.928		; ring 3: 92.8 m game, 3.6 m past the burst = real 11 m
			{blastwave c4 0.000195 r0 0.80 r1 0.81 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00019 r0 1.61 r1 1.62 offset 0 0 20}	; outer 1.6 w, p 0.90 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.937		; ring 4: 93.7 m game, 4.6 m past the burst = real 14 m
			{blastwave c4 0.000195 r0 0.91 r1 0.92 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00018 r0 1.83 r1 1.84 offset 0 0 20}	; outer 1.6 w, p 0.80 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.948		; ring 5: 94.8 m game, 5.7 m past the burst = real 17 m
			{blastwave c4 0.000195 r0 1.04 r1 1.05 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000165 r0 2.07 r1 2.08 offset 0 0 20}	; outer 1.6 w, p 0.65 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.961		; ring 6: 96.1 m game, 6.9 m past the burst = real 21 m
			{blastwave c4 0.00019 r0 1.18 r1 1.19 offset 0 0 20}	; inner 0.8 w, p 0.90 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00015 r0 2.35 r1 2.36 offset 0 0 20}	; outer 1.6 w, p 0.50 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.975		; ring 7: 97.5 m game, 8.3 m past the burst = real 25 m
			{blastwave c4 0.00018 r0 1.34 r1 1.35 offset 0 0 20}	; inner 0.8 w, p 0.80 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00014 r0 2.67 r1 2.68 offset 0 0 20}	; outer 1.6 w, p 0.40 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.991		; ring 8: 99.1 m game, 9.9 m past the burst = real 30 m
			{blastwave c4 0.000165 r0 1.52 r1 1.53 offset 0 0 20}	; inner 0.8 w, p 0.65 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00013 r0 3.03 r1 3.04 offset 0 0 20}	; outer 1.6 w, p 0.30 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.009		; ring 9: 100.9 m game, 11.7 m past the burst = real 36 m
			{blastwave c4 0.000155 r0 1.72 r1 1.73 offset 0 0 20}	; inner 0.8 w, p 0.55 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00012 r0 3.44 r1 3.45 offset 0 0 20}	; outer 1.6 w, p 0.20 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.030		; ring 10: 103.0 m game, 13.8 m past the burst = real 42 m
			{blastwave c4 0.000145 r0 1.95 r1 1.96 offset 0 0 20}	; inner 0.8 w, p 0.45 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000115 r0 3.90 r1 3.91 offset 0 0 20}	; outer 1.6 w, p 0.15 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.053		; ring 11: 105.3 m game, 16.1 m past the burst = real 49 m
			{blastwave c4 0.000135 r0 2.22 r1 2.23 offset 0 0 20}	; inner 0.8 w, p 0.35 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 4.43 r1 4.44 offset 0 0 20}	; outer 1.6 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.080		; ring 12: 108.0 m game, 18.8 m past the burst = real 57 m
			{blastwave c4 0.000125 r0 2.51 r1 2.52 offset 0 0 20}	; inner 0.8 w, p 0.25 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 5.03 r1 5.04 offset 0 0 20}	; outer 1.6 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.110		; ring 13: 111.0 m game, 21.8 m past the burst = real 66 m
			{blastwave c4 0.00012 r0 2.85 r1 2.86 offset 0 0 20}	; inner 0.8 w, p 0.20 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 5.71 r1 5.72 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.144		; ring 14: 114.4 m game, 25.2 m past the burst = real 76 m
			{blastwave c4 0.000115 r0 3.24 r1 3.25 offset 0 0 20}	; inner 0.8 w, p 0.15 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 6.48 r1 6.49 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.183		; ring 15: 118.3 m game, 29.1 m past the burst = real 88 m
			{blastwave c4 0.00011 r0 3.68 r1 3.69 offset 0 0 20}	; inner 0.8 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 7.35 r1 7.36 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.227		; ring 16: 122.7 m game, 33.5 m past the burst = real 102 m
			{blastwave c4 0.00011 r0 4.17 r1 4.18 offset 0 0 20}	; inner 0.8 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 8.34 r1 8.35 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.277		; ring 17: 127.7 m game, 38.5 m past the burst = real 117 m
			{blastwave c4 0.000105 r0 4.73 r1 4.74 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 9.47 r1 9.48 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.334		; ring 18: 133.4 m game, 44.2 m past the burst = real 134 m
			{blastwave c4 0.000105 r0 5.37 r1 5.38 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 10.75 r1 10.76 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.398		; ring 19: 139.8 m game, 50.7 m past the burst = real 153 m
			{blastwave c4 0.000105 r0 6.10 r1 6.11 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 12.20 r1 12.21 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.450		; last ring + 0.05 s
			{delete}
		}
	}
	{on contact			; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_76mtn met a wall, vehicle, gun or tree before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_76mtn on contact"}}	; ALERT 2026-11-29
		{delete}
	}
	{on ground_hit		; the ground at the aim point (the arc ends there) or a slope before it
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_76mtn met the ground before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_76mtn on ground_hit"}}	; ALERT 2026-11-29
		{delete}
	}
}

; shrapnel_carrier_75ita: Italian granata a pallette, 75 mm (75/27) shrapnel carrier (shrapnel build 2026-11-29, design O1 with the O5 arc). Spawned by the tail fx
; shrapnel_tail_75ita; flies at 100 m/s with gravity 0.5839 = 9.81 x 1.5 x (100 / 502)^2, so it keeps the shell's own arc (HE
; speed 502, params gravity 1.5; was 3.8928 from gravity 10, a build error fixed 2026-11-29) [I, T]. Fixed time fuze: nothing until 0.892 s (burst 89.17 game m = HE range 180 - zone 90.83),
; then 19 rings of two layers (inner 0.8 w, outer 1.6 w, w = 0.5 + tan 8 deg x m past the burst), raised 1 m (offset 0 0 20: engine units of 1/20 m, fixed 2026-11-29).
; Each layer is a sourceless blastwave of code E = 0.0001 x (1 + p) inside r0 (r1 = r0 + 0.01 m): human.inc blast_hit
; -> canister_ring rolls a kill with chance p. Model: E:\arsenal-tmp\wave7\shrapnel\build.js (zone.js) [I/T].
{"shrapnel_carrier_75ita"
	{on spawn
		{gravity 0.5839}		; the shell's arc at 100 m/s (eIA_GameEntity.cpp:281-300 [V]; the flight [T]); was 3.8928 (fixed 2026-11-29)
		{delay 1.95	; ALERT robz_shrapnel_carrier_not_deleted 2026-11-29 (shrapnel build 2026-11-29): the carrier deletes itself at 1.450 s; this timer dies with it, so it runs only if the carrier still lives. Alert only
			{con "ROBZ-ALERT robz_shrapnel_carrier_not_deleted: shrapnel_carrier_75ita still alive 1.95 s after its spawn, past its 1.450 s end, in dummy.inc shrapnel_carrier_75ita on spawn"}
		}
		{delay 0.892		; the burst (fuze time): from here a stop on a wall or the ground is normal
			{tags add "shr_burst"}	; a tag, not a flag (flag table 127 of 128)
		}
		{delay 0.912		; ring 1: 91.2 m game, 2.0 m past the burst = real 6 m
			{blastwave c4 0.000195 r0 0.62 r1 0.63 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.25 r1 1.26 offset 0 0 20}	; outer 1.6 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.919		; ring 2: 91.9 m game, 2.7 m past the burst = real 8 m
			{blastwave c4 0.000195 r0 0.71 r1 0.72 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.42 r1 1.43 offset 0 0 20}	; outer 1.6 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.928		; ring 3: 92.8 m game, 3.6 m past the burst = real 11 m
			{blastwave c4 0.000195 r0 0.80 r1 0.81 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00019 r0 1.61 r1 1.62 offset 0 0 20}	; outer 1.6 w, p 0.90 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.937		; ring 4: 93.7 m game, 4.6 m past the burst = real 14 m
			{blastwave c4 0.000195 r0 0.91 r1 0.92 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00018 r0 1.83 r1 1.84 offset 0 0 20}	; outer 1.6 w, p 0.80 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.948		; ring 5: 94.8 m game, 5.7 m past the burst = real 17 m
			{blastwave c4 0.000195 r0 1.04 r1 1.05 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000165 r0 2.07 r1 2.08 offset 0 0 20}	; outer 1.6 w, p 0.65 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.961		; ring 6: 96.1 m game, 6.9 m past the burst = real 21 m
			{blastwave c4 0.00019 r0 1.18 r1 1.19 offset 0 0 20}	; inner 0.8 w, p 0.90 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00015 r0 2.35 r1 2.36 offset 0 0 20}	; outer 1.6 w, p 0.50 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.975		; ring 7: 97.5 m game, 8.3 m past the burst = real 25 m
			{blastwave c4 0.00018 r0 1.34 r1 1.35 offset 0 0 20}	; inner 0.8 w, p 0.80 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00014 r0 2.67 r1 2.68 offset 0 0 20}	; outer 1.6 w, p 0.40 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.991		; ring 8: 99.1 m game, 9.9 m past the burst = real 30 m
			{blastwave c4 0.000165 r0 1.52 r1 1.53 offset 0 0 20}	; inner 0.8 w, p 0.65 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00013 r0 3.03 r1 3.04 offset 0 0 20}	; outer 1.6 w, p 0.30 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.009		; ring 9: 100.9 m game, 11.7 m past the burst = real 36 m
			{blastwave c4 0.000155 r0 1.72 r1 1.73 offset 0 0 20}	; inner 0.8 w, p 0.55 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00012 r0 3.44 r1 3.45 offset 0 0 20}	; outer 1.6 w, p 0.20 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.030		; ring 10: 103.0 m game, 13.8 m past the burst = real 42 m
			{blastwave c4 0.000145 r0 1.95 r1 1.96 offset 0 0 20}	; inner 0.8 w, p 0.45 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000115 r0 3.90 r1 3.91 offset 0 0 20}	; outer 1.6 w, p 0.15 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.053		; ring 11: 105.3 m game, 16.1 m past the burst = real 49 m
			{blastwave c4 0.000135 r0 2.22 r1 2.23 offset 0 0 20}	; inner 0.8 w, p 0.35 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 4.43 r1 4.44 offset 0 0 20}	; outer 1.6 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.080		; ring 12: 108.0 m game, 18.8 m past the burst = real 57 m
			{blastwave c4 0.000125 r0 2.51 r1 2.52 offset 0 0 20}	; inner 0.8 w, p 0.25 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 5.03 r1 5.04 offset 0 0 20}	; outer 1.6 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.110		; ring 13: 111.0 m game, 21.8 m past the burst = real 66 m
			{blastwave c4 0.00012 r0 2.85 r1 2.86 offset 0 0 20}	; inner 0.8 w, p 0.20 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 5.71 r1 5.72 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.144		; ring 14: 114.4 m game, 25.2 m past the burst = real 76 m
			{blastwave c4 0.000115 r0 3.24 r1 3.25 offset 0 0 20}	; inner 0.8 w, p 0.15 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 6.48 r1 6.49 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.183		; ring 15: 118.3 m game, 29.1 m past the burst = real 88 m
			{blastwave c4 0.00011 r0 3.68 r1 3.69 offset 0 0 20}	; inner 0.8 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 7.35 r1 7.36 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.227		; ring 16: 122.7 m game, 33.5 m past the burst = real 102 m
			{blastwave c4 0.00011 r0 4.17 r1 4.18 offset 0 0 20}	; inner 0.8 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 8.34 r1 8.35 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.277		; ring 17: 127.7 m game, 38.5 m past the burst = real 117 m
			{blastwave c4 0.000105 r0 4.73 r1 4.74 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 9.47 r1 9.48 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.334		; ring 18: 133.4 m game, 44.2 m past the burst = real 134 m
			{blastwave c4 0.000105 r0 5.37 r1 5.38 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 10.75 r1 10.76 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.398		; ring 19: 139.8 m game, 50.7 m past the burst = real 153 m
			{blastwave c4 0.000105 r0 6.10 r1 6.11 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 12.20 r1 12.21 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.450		; last ring + 0.05 s
			{delete}
		}
	}
	{on contact			; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_75ita met a wall, vehicle, gun or tree before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_75ita on contact"}}	; ALERT 2026-11-29
		{delete}
	}
	{on ground_hit		; the ground at the aim point (the arc ends there) or a slope before it
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_75ita met the ground before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_75ita on ground_hit"}}	; ALERT 2026-11-29
		{delete}
	}
}

; shrapnel_carrier_75jap: Japanese shrapnel, 75 mm (Type 90) shrapnel carrier (shrapnel build 2026-11-29, design O1 with the O5 arc). Spawned by the tail fx
; shrapnel_tail_75jap; flies at 100 m/s with gravity 0.3182 = 9.81 x 1.5 x (100 / 680)^2, so it keeps the shell's own arc (HE
; speed 680, params gravity 1.5; was 2.1215 from gravity 10, a build error fixed 2026-11-29) [I, T]. Fixed time fuze: nothing until 0.892 s (burst 89.17 game m = HE range 180 - zone 90.83),
; then 19 rings of two layers (inner 0.8 w, outer 1.6 w, w = 0.5 + tan 8 deg x m past the burst), raised 1 m (offset 0 0 20: engine units of 1/20 m, fixed 2026-11-29).
; Each layer is a sourceless blastwave of code E = 0.0001 x (1 + p) inside r0 (r1 = r0 + 0.01 m): human.inc blast_hit
; -> canister_ring rolls a kill with chance p. Model: E:\arsenal-tmp\wave7\shrapnel\build.js (zone.js) [I/T].
{"shrapnel_carrier_75jap"
	{on spawn
		{gravity 0.3182}		; the shell's arc at 100 m/s (eIA_GameEntity.cpp:281-300 [V]; the flight [T]); was 2.1215 (fixed 2026-11-29)
		{delay 1.95	; ALERT robz_shrapnel_carrier_not_deleted 2026-11-29 (shrapnel build 2026-11-29): the carrier deletes itself at 1.450 s; this timer dies with it, so it runs only if the carrier still lives. Alert only
			{con "ROBZ-ALERT robz_shrapnel_carrier_not_deleted: shrapnel_carrier_75jap still alive 1.95 s after its spawn, past its 1.450 s end, in dummy.inc shrapnel_carrier_75jap on spawn"}
		}
		{delay 0.892		; the burst (fuze time): from here a stop on a wall or the ground is normal
			{tags add "shr_burst"}	; a tag, not a flag (flag table 127 of 128)
		}
		{delay 0.912		; ring 1: 91.2 m game, 2.0 m past the burst = real 6 m
			{blastwave c4 0.000195 r0 0.62 r1 0.63 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.25 r1 1.26 offset 0 0 20}	; outer 1.6 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.919		; ring 2: 91.9 m game, 2.7 m past the burst = real 8 m
			{blastwave c4 0.000195 r0 0.71 r1 0.72 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.42 r1 1.43 offset 0 0 20}	; outer 1.6 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.928		; ring 3: 92.8 m game, 3.6 m past the burst = real 11 m
			{blastwave c4 0.000195 r0 0.80 r1 0.81 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00019 r0 1.61 r1 1.62 offset 0 0 20}	; outer 1.6 w, p 0.90 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.937		; ring 4: 93.7 m game, 4.6 m past the burst = real 14 m
			{blastwave c4 0.000195 r0 0.91 r1 0.92 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00018 r0 1.83 r1 1.84 offset 0 0 20}	; outer 1.6 w, p 0.80 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.948		; ring 5: 94.8 m game, 5.7 m past the burst = real 17 m
			{blastwave c4 0.000195 r0 1.04 r1 1.05 offset 0 0 20}	; inner 0.8 w, p 0.95 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000165 r0 2.07 r1 2.08 offset 0 0 20}	; outer 1.6 w, p 0.65 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.961		; ring 6: 96.1 m game, 6.9 m past the burst = real 21 m
			{blastwave c4 0.00019 r0 1.18 r1 1.19 offset 0 0 20}	; inner 0.8 w, p 0.90 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00015 r0 2.35 r1 2.36 offset 0 0 20}	; outer 1.6 w, p 0.50 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.975		; ring 7: 97.5 m game, 8.3 m past the burst = real 25 m
			{blastwave c4 0.00018 r0 1.34 r1 1.35 offset 0 0 20}	; inner 0.8 w, p 0.80 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00014 r0 2.67 r1 2.68 offset 0 0 20}	; outer 1.6 w, p 0.40 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 0.991		; ring 8: 99.1 m game, 9.9 m past the burst = real 30 m
			{blastwave c4 0.000165 r0 1.52 r1 1.53 offset 0 0 20}	; inner 0.8 w, p 0.65 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00013 r0 3.03 r1 3.04 offset 0 0 20}	; outer 1.6 w, p 0.30 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.009		; ring 9: 100.9 m game, 11.7 m past the burst = real 36 m
			{blastwave c4 0.000155 r0 1.72 r1 1.73 offset 0 0 20}	; inner 0.8 w, p 0.55 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00012 r0 3.44 r1 3.45 offset 0 0 20}	; outer 1.6 w, p 0.20 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.030		; ring 10: 103.0 m game, 13.8 m past the burst = real 42 m
			{blastwave c4 0.000145 r0 1.95 r1 1.96 offset 0 0 20}	; inner 0.8 w, p 0.45 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000115 r0 3.90 r1 3.91 offset 0 0 20}	; outer 1.6 w, p 0.15 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.053		; ring 11: 105.3 m game, 16.1 m past the burst = real 49 m
			{blastwave c4 0.000135 r0 2.22 r1 2.23 offset 0 0 20}	; inner 0.8 w, p 0.35 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 4.43 r1 4.44 offset 0 0 20}	; outer 1.6 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.080		; ring 12: 108.0 m game, 18.8 m past the burst = real 57 m
			{blastwave c4 0.000125 r0 2.51 r1 2.52 offset 0 0 20}	; inner 0.8 w, p 0.25 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 5.03 r1 5.04 offset 0 0 20}	; outer 1.6 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.110		; ring 13: 111.0 m game, 21.8 m past the burst = real 66 m
			{blastwave c4 0.00012 r0 2.85 r1 2.86 offset 0 0 20}	; inner 0.8 w, p 0.20 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 5.71 r1 5.72 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.144		; ring 14: 114.4 m game, 25.2 m past the burst = real 76 m
			{blastwave c4 0.000115 r0 3.24 r1 3.25 offset 0 0 20}	; inner 0.8 w, p 0.15 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 6.48 r1 6.49 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.183		; ring 15: 118.3 m game, 29.1 m past the burst = real 88 m
			{blastwave c4 0.00011 r0 3.68 r1 3.69 offset 0 0 20}	; inner 0.8 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 7.35 r1 7.36 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.227		; ring 16: 122.7 m game, 33.5 m past the burst = real 102 m
			{blastwave c4 0.00011 r0 4.17 r1 4.18 offset 0 0 20}	; inner 0.8 w, p 0.10 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 8.34 r1 8.35 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.277		; ring 17: 127.7 m game, 38.5 m past the burst = real 117 m
			{blastwave c4 0.000105 r0 4.73 r1 4.74 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 9.47 r1 9.48 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.334		; ring 18: 133.4 m game, 44.2 m past the burst = real 134 m
			{blastwave c4 0.000105 r0 5.37 r1 5.38 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 10.75 r1 10.76 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.398		; ring 19: 139.8 m game, 50.7 m past the burst = real 153 m
			{blastwave c4 0.000105 r0 6.10 r1 6.11 offset 0 0 20}	; inner 0.8 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 12.20 r1 12.21 offset 0 0 20}	; outer 1.6 w, p 0.05 | raise 20 units = 1 m (offset is in engine units of 1/20 m; was 1 = 5 cm) 2026-11-29
		}
		{delay 1.450		; last ring + 0.05 s
			{delete}
		}
	}
	{on contact			; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_75jap met a wall, vehicle, gun or tree before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_75jap on contact"}}	; ALERT 2026-11-29
		{delete}
	}
	{on ground_hit		; the ground at the aim point (the arc ends there) or a slope before it
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_75jap met the ground before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_75jap on ground_hit"}}	; ALERT 2026-11-29
		{delete}
	}
}

; shrapnel_carrier_105jap: Japanese 105 mm (Type 91 howitzer, direct-fire mount 105mm_type91_2) shrapnel carrier (shrapnel stage 1 for 105mm_type91_2, owner "yes", 2026-11-29, design O1 with the O5 arc). Spawned by the tail fx
; shrapnel_tail_105jap; flies at 100 m/s with gravity 1.3163 = 9.81 x 4 x (100 / 546)^2, so it keeps the shell's own arc (HE
; speed 546, params gravity 4) [I, T]. Fixed time fuze: nothing until 0.892 s (burst 89.17 game m = HE range 180 - zone 90.83),
; then 19 rings of two layers (inner 0.8 w, outer 1.6 w, w = 0.5 + tan 8 deg x m past the burst), raised 0.5 m (offset 0 0 10: engine units of 1/20 m, fixed 2026-11-29).
; Each layer is a sourceless blastwave of code E = 0.0001 x (1 + p) inside r0 (r1 = r0 + 0.01 m): human.inc blast_hit
; -> canister_ring rolls a kill with chance p. Model: E:\arsenal-tmp\wave7\shrapnel\build.js (zone.js) [I/T].
{"shrapnel_carrier_105jap"
	{on spawn
		{gravity 1.3163}		; the shell's arc at 100 m/s (eIA_GameEntity.cpp:281-300 [V]; the flight [T])
		{delay 1.95	; ALERT robz_shrapnel_carrier_not_deleted 2026-11-29 (shrapnel stage 1 for 105mm_type91_2, owner "yes", 2026-11-29): the carrier deletes itself at 1.450 s; this timer dies with it, so it runs only if the carrier still lives. Alert only
			{con "ROBZ-ALERT robz_shrapnel_carrier_not_deleted: shrapnel_carrier_105jap still alive 1.95 s after its spawn, past its 1.450 s end, in dummy.inc shrapnel_carrier_105jap on spawn"}
		}
		{delay 0.892		; the burst (fuze time): from here a stop on a wall or the ground is normal
			{tags add "shr_burst"}	; a tag, not a flag (flag table 127 of 128)
		}
		{delay 0.912		; ring 1: 91.2 m game, 2.0 m past the burst = real 6 m
			{blastwave c4 0.000195 r0 0.62 r1 0.63 offset 0 0 10}	; inner 0.8 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.25 r1 1.26 offset 0 0 10}	; outer 1.6 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.919		; ring 2: 91.9 m game, 2.7 m past the burst = real 8 m
			{blastwave c4 0.000195 r0 0.71 r1 0.72 offset 0 0 10}	; inner 0.8 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000195 r0 1.42 r1 1.43 offset 0 0 10}	; outer 1.6 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.928		; ring 3: 92.8 m game, 3.6 m past the burst = real 11 m
			{blastwave c4 0.000195 r0 0.80 r1 0.81 offset 0 0 10}	; inner 0.8 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00019 r0 1.61 r1 1.62 offset 0 0 10}	; outer 1.6 w, p 0.90 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.937		; ring 4: 93.7 m game, 4.6 m past the burst = real 14 m
			{blastwave c4 0.000195 r0 0.91 r1 0.92 offset 0 0 10}	; inner 0.8 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00018 r0 1.83 r1 1.84 offset 0 0 10}	; outer 1.6 w, p 0.80 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.948		; ring 5: 94.8 m game, 5.7 m past the burst = real 17 m
			{blastwave c4 0.000195 r0 1.04 r1 1.05 offset 0 0 10}	; inner 0.8 w, p 0.95 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000165 r0 2.07 r1 2.08 offset 0 0 10}	; outer 1.6 w, p 0.65 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.961		; ring 6: 96.1 m game, 6.9 m past the burst = real 21 m
			{blastwave c4 0.00019 r0 1.18 r1 1.19 offset 0 0 10}	; inner 0.8 w, p 0.90 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00015 r0 2.35 r1 2.36 offset 0 0 10}	; outer 1.6 w, p 0.50 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.975		; ring 7: 97.5 m game, 8.3 m past the burst = real 25 m
			{blastwave c4 0.00018 r0 1.34 r1 1.35 offset 0 0 10}	; inner 0.8 w, p 0.80 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00014 r0 2.67 r1 2.68 offset 0 0 10}	; outer 1.6 w, p 0.40 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 0.991		; ring 8: 99.1 m game, 9.9 m past the burst = real 30 m
			{blastwave c4 0.000165 r0 1.52 r1 1.53 offset 0 0 10}	; inner 0.8 w, p 0.65 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00013 r0 3.03 r1 3.04 offset 0 0 10}	; outer 1.6 w, p 0.30 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.009		; ring 9: 100.9 m game, 11.7 m past the burst = real 36 m
			{blastwave c4 0.000155 r0 1.72 r1 1.73 offset 0 0 10}	; inner 0.8 w, p 0.55 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00012 r0 3.44 r1 3.45 offset 0 0 10}	; outer 1.6 w, p 0.20 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.030		; ring 10: 103.0 m game, 13.8 m past the burst = real 42 m
			{blastwave c4 0.000145 r0 1.95 r1 1.96 offset 0 0 10}	; inner 0.8 w, p 0.45 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000115 r0 3.90 r1 3.91 offset 0 0 10}	; outer 1.6 w, p 0.15 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.053		; ring 11: 105.3 m game, 16.1 m past the burst = real 49 m
			{blastwave c4 0.000135 r0 2.22 r1 2.23 offset 0 0 10}	; inner 0.8 w, p 0.35 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 4.43 r1 4.44 offset 0 0 10}	; outer 1.6 w, p 0.10 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.080		; ring 12: 108.0 m game, 18.8 m past the burst = real 57 m
			{blastwave c4 0.000125 r0 2.51 r1 2.52 offset 0 0 10}	; inner 0.8 w, p 0.25 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.00011 r0 5.03 r1 5.04 offset 0 0 10}	; outer 1.6 w, p 0.10 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.110		; ring 13: 111.0 m game, 21.8 m past the burst = real 66 m
			{blastwave c4 0.00012 r0 2.85 r1 2.86 offset 0 0 10}	; inner 0.8 w, p 0.20 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 5.71 r1 5.72 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.144		; ring 14: 114.4 m game, 25.2 m past the burst = real 76 m
			{blastwave c4 0.000115 r0 3.24 r1 3.25 offset 0 0 10}	; inner 0.8 w, p 0.15 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 6.48 r1 6.49 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.183		; ring 15: 118.3 m game, 29.1 m past the burst = real 88 m
			{blastwave c4 0.00011 r0 3.68 r1 3.69 offset 0 0 10}	; inner 0.8 w, p 0.10 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 7.35 r1 7.36 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.227		; ring 16: 122.7 m game, 33.5 m past the burst = real 102 m
			{blastwave c4 0.00011 r0 4.17 r1 4.18 offset 0 0 10}	; inner 0.8 w, p 0.10 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 8.34 r1 8.35 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.277		; ring 17: 127.7 m game, 38.5 m past the burst = real 117 m
			{blastwave c4 0.000105 r0 4.73 r1 4.74 offset 0 0 10}	; inner 0.8 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 9.47 r1 9.48 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.334		; ring 18: 133.4 m game, 44.2 m past the burst = real 134 m
			{blastwave c4 0.000105 r0 5.37 r1 5.38 offset 0 0 10}	; inner 0.8 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 10.75 r1 10.76 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.398		; ring 19: 139.8 m game, 50.7 m past the burst = real 153 m
			{blastwave c4 0.000105 r0 6.10 r1 6.11 offset 0 0 10}	; inner 0.8 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
			{blastwave c4 0.000105 r0 12.20 r1 12.21 offset 0 0 10}	; outer 1.6 w, p 0.05 | raise 10 units = 0.5 m (offset is in engine units of 1/20 m; was 0.5 = 2.5 cm) 2026-11-29
		}
		{delay 1.450		; last ring + 0.05 s
			{delete}
		}
	}
	{on contact			; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_105jap met a wall, vehicle, gun or tree before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_105jap on contact"}}	; ALERT 2026-11-29
		{delete}
	}
	{on ground_hit		; the ground at the aim point (the arc ends there) or a slope before it
		{if not tagged "shr_burst" {con "ROBZ-ALERT robz_shrapnel_carrier_stopped_before_burst: shrapnel_carrier_105jap met the ground before its burst at 0.892 s (89.17 m): this shot fired no ring (aimed short of the burst point, or a wall or slope on the line), in dummy.inc shrapnel_carrier_105jap on ground_hit"}}	; ALERT 2026-11-29
		{delete}
	}
}

{"fx_piece_flame"
	{on spawn
		{volumes "body" disable contact}
		{gravity 10}
		{delay 0
			{add_view "fire_flame_thrower_fly" "fire1" "root"}
			{view start "fire1"}
		}
		{delay 0.2
			{add_view "fire_flame_thrower_fly4" "fire2" "root"}
			{view start "fire2"}
		}
		;		{delay 0.3
		;			{add_view "fire_flame_thrower_fly5" "fire" "root"}
		;			{view start "fire"}
		;		}
		{delay 0.05
			{volumes "body" enable contact}
			{fire radius 0.5 time 0.7 heating 1.5 follow}
		}
	;		{delay 0.2
	;			{fire radius 0.5 time 0.5 heating 0.5 follow}
	;		}
	;		{delay 0.5
	;			{call "end"}
	;		}
	}
	{on contact
		{volumes disable contact}
		{call "end_object"}
	}
	{on ground_hit
		{view stop "fire1"}
		{view stop "fire2"}
		{delay 0.1
			{call "end"}
		}
	}
	{on "end_object"
		{if rand 0.2
			{spawn "fire_die"}
		}
		{call "end"}
	}
	{on "end"
		{if rand 0.5
			{fire radius 3 time 4 heating 0.3}
			{fire radius 1.5 time 0.8 heating 0.5}
			{fire radius 1.5 time 60 heating 0.1}

			{if not air
				{if not under_water
					{spawn "fire_flame_thrower" dir_velocity}
					{if rand 0.05
						{spawn "fx_piece_flame_end"}
					}
				;					{spawn "fire_shellhole2"}
				}
			}
		}
		{if terrain_fx "ground"
			{if rand 0.05
				{spawn "burn_grass1"}
			}
		}
		{if terrain_fx "grass"
			{if rand 0.05
				{spawn "burn_grass1"}
			}
		}
		{delete}
	}
}



{"fx_piece_flame_end"
	{on spawn
		{add_view "fire_flame_thrower_light" "light" "root"}
		{view start "light"}
		{delay 7
			{delete}
		}
	}
}

{"napalm"
	{on "start"
		{add_view "fire_napalm" "flame" "root"}
		{view start "flame"}
		{fire radius 2 time 1000000 heating 70 follow}
	}
	{on "end"
		{delete}
	}
}

{## "tagged_piece"
	{on spawn
		{tags add "isu_fire"}
		{delay 25
			{delete}
		}
	}
}
{"ammo_box_small"
	{on contact
		{if not impregnable
			{if effector "killzone_medium"
				{call "delete"}
			}
			{if effector "killzone_big"
				{call "delete"}
			}
			{if effector "killzone_maximum"
				{call "delete"}
			}
			{if effector "tank"
				{if effector_velocity 1
					{call "delete"}
				}
				else effector "armored_car"
				{if effector_velocity 1
					{call "delete"}
				}
				else effector "car"
				{if effector_velocity 1
					{call "delete"}
				}
			}
		}
	}
	{on blast_hit
		{if min_energy 0.5
			{call "delete"}
		}
	}
	{on bullet_hit
		{if stuff "fg"
			{call "delete"}
		}
	}
	{on spawn
		{ani_play "land_on"}
	}
	{on "delete"
		{spawn "wood_hit_small"}
		;{spawn "wood_hit_circle_big"}
		{delete}
	}
}

{"inventory_box"
	{on "break"
		{explode_inventory
			{5			"ex_arm_sm"		3	}
			{30			"ex_anti_big"	5	}
			{100		"ex_bomb_big"	10	}
			{1000		"train_die"		15	}
			{10000		"train_die"		20	}
			{100000		"train_die"		25	}
			{1000000	"train_die"		30	}
		}
	}
}

{"flag"
	{on spawn
		{call "start"}
	}
	{on "stop"
		{ani_stop "flattern"}
		{ani_play "stop"}
	}
	{on "start"
		{ani_play "flattern" loop}
	}
}

{"flag captureable"
	{on "capture"
		{if tex_mod "1"
			{ani_play "up" resume callback}
			else
			{ani_play "down" resume callback}
		}
	}
	{on "cancel"
		{set "stop" 1}
		{ani_stop "up"}
		{ani_stop "down"}
		{set "stop" 0}
	}
	{on "enable"
		{volumes "activate" enable contact}
	}
	{on "disable"
		{volumes "activate" disable contact}
	}
	{on animation_end "down"
		{if not "stop"
			{tex_mod "1"}
			{call "capture"}
		}
	}
	{on animation_end "up"
		{if not "stop"
			{tags add "captured"}
		}
	}
}

{"map_point"
	{on "start"
		{ani_play "rotate" loop}
	}
}


{"starshell"
	{on spawn
		{add_view "starshell_light"	"light" "root"}
		{delay 0.4
			{view start "light"}
		}
		{impulse up 40 fx 10 20 fy 10 20}
		{delay 4 1
			{delete}
		}
	}
}
{"water"
	{on spawn
		{ani_play "wave" loop}
		{add_view "wash_big_flow" "wash" "FX_wash"}
		{add_view "wash_big_flow" "wash" "FX_wash1"}
		{add_view "wash_big_flow" "wash" "FX_wash2"}
		{add_view "wash_big_flow" "wash" "FX_wash3"}
		{add_view "wash_big_flow" "wash" "FX_wash4"}
		{add_view "wash_big_flow" "wash" "FX_wash5"}
		{add_view "wash_big_flow" "wash" "FX_wash6"}
		{add_view "wash_big_flow" "wash" "FX_wash7"}
		{add_view "wash_big_flow" "wash" "FX_wash8"}
		{add_view "wash_big_flow" "wash" "FX_wash9"}
		{view start "wash"}
	}
}

{"water_animation_pingpong"
	{on spawn
		{set "backward" 0}
		{call "animate"}
	}
	{on animation_end "wave"
		{call "animate"}
	}
	{on "animate"
		{if "backward"
			{ani_play "wave" -1 callback}
			{set "backward" 0}
			else
			{ani_play "wave" 1 callback}
			{set "backward" 1}
		}
	}
}

{"cord_wood"
	{inflammation_time 3}
	; burn_start: {add_view "smoke_camp_norm"} {set "burning"} {view} {burn} {fire} {delay}
	;   %0 - {burn}, [?], {fire}, [?], {delay}, s
	;   e.g. ("burn_start" args 300)
	(define "burn_start"
		{add_view "smoke_camp_norm" "fire" "fx_light"}
		{set "burning" 1}
		{view start "fire"}
		{burn time %0}
		{fire radius 0.7 time %0 heating 0.3 follow}
		{delay %0
			{view stop "fire"}
			{set "burning" 0}
			{tags remove "burned"}
		}
	)
	{on spawn
		{if "burning"
			{add_view "smoke_camp_norm" "fire" "fx_light"}
			{view start "fire"}
		}
	}
	{on "_burn"
		{if "poured"
			{tags add "burned"}
			("burn_start" args 300)
		}
	}
	{on "burn"
		{if not burned
			{call "_burn"}
		}
	}
	{on contact
		{if effector "vehicle"
			{call "break"}
		}
	}
	{on blast
		{if volume "body"
			{if min_energy 0.5
				{call "break"}
			}
		}
	}
	{on "break"
		{if "burning"
			{spawn "camp_die" no_position offset 0 0 5}
			else
			{spawn "wood_hit_small" no_position}
		}
		{delete}
	}
	{on "pour_over"
		{if name "fuel"
			{tags add "poured"}
			{set "poured" 1}
		}
	}
}

{"camp_fire"
	{on spawn
		{call "burn"}
	}
	{on "_burn" overload
		("burn_start" args 7200)
	}
}

{"camp_fire_o"
	{on "_burn" overload}
}

{"camp_fire2"
	{on contact overload}
}

{"post_way"
	{on "hide"
		{bone hide "root"}
	}
	{on "show"
		{bone show "root"}
	}
}

{"stuff"
	{on "crush_container"
		;		{impulse up 2 1 cx 0 1 cy 0 1}
		{impulse dir 2 1 up 2 1 dir 3 1 cx 2 0.5 cy 2 0.5} ;{impulse dir 2 1 up 2 1 dir 7 2 cx 0 0.5 cy 0 0.5}
	}
	{on "drop_item"
		{impulse dir 2 1 cx 2 0.5 cy 2 0.5}
	}
	{on blast_hit
		{if not linked
			{call "blast_physics"}
		}
	}
	{on bullet_hit
		{if not linked
			{impulse up 0.4 0.2 dir 1 0.5}
		}
	}
	{on "blast_physics"
		{if min_energy 0.3
			{impulse up 5 1 dir 7 2}
		}
	}
}
{"waffen_camo_helmet"
	{on spawn
		{delay 0.1
			{if rand 0.5 {delay 0.1 {tex_mod "1var1"}}} ;2 skins

			{if rand 0.25 {delay 0.1 {tex_mod "4var1"}}	;5 skins
				else rand 0.25 {delay 0.1 {tex_mod "4var2"}}
				else rand 0.25 {delay 0.1 {tex_mod "4var3"}}
				else rand 0.25 {delay 0.1 {tex_mod "4var4"}}
			}
		}
	}
}
{"stuff no_blast_physics"
	{on "blast_physics" overload}
}

{"paratrooper"
	{on spawn
		{tags add "paratrooper_air"}
		{view hide "parachute_x"}
	}
	{on "start"
		{ani_play "flight" callback}
	}
	{on animation_end "flight"
		{tags add "paratrooper"}
		{ani_play "landing" callback}
	}
	{on animation_end "landing"
		{view show "parachute_x"}
	}
}

{"paratrooper_attach"
	{on "start"
		{animate_place "attach" "paratruper_flight"}
	}
	{on animation_end "flight"
		{with_linked_entity "attach"
			{get_off}
		}
	}
}

{"random_animation"
	{on spawn
		{call "random_animation"}
	}

	; random_animation: {ani_play "animation%0"}
	;   %0 - text in {ani_play}
	;   e.g. ("random_animation" args 0)
	(define "random_animation"
		rand 0.1
		{ani_play "animation%0" callback}
	)
	{on "random_animation"
		{if  ("random_animation" args 0)
			else ("random_animation" args 1)
			else ("random_animation" args 2)
			else ("random_animation" args 3)
			else ("random_animation" args 4)
			else ("random_animation" args 5)
			else ("random_animation" args 6)
			else ("random_animation" args 7)
			else ("random_animation" args 8)
			else rand 0.1
			{call "delay"}
			else
			{call "random_animation"}
		}
	}

	; random_animation_end: {on {call}}
	;   %0 - text in {on}
	;   e.g. ("random_animation_end" args 0)
	(define "random_animation_end"
		{on animation_end "animation%0"
			{call "random_animation"}
		}
	)
	("random_animation_end" args 0)
	("random_animation_end" args 1)
	("random_animation_end" args 2)
	("random_animation_end" args 3)
	("random_animation_end" args 4)
	("random_animation_end" args 5)
	("random_animation_end" args 6)
	("random_animation_end" args 7)
	("random_animation_end" args 8)

	{on "delay"
		{call "random_animation"}
	}
}

{"random_animation with_delay"
	{on "delay" overload
		{delay 12 4
			{call "random_animation"}
		}
	}
}

{"blast_flattern"
	{on blast
		{if volume "flattern"
			{if min_energy 0.3
				{ani_play "flattern"}
			}
		}
	}
}

{"pointer"
	{on spawn
		{tags add "pointer"}
	}
	{on "show"
		{inactive 0}
		{delay 5
			{inactive 1}
		}
	}
}

{"user_guide"
	{on spawn
		{tags add "user_guide"}
		{inactive 0}
		{delay 10
			{hide 5}
		}
	}
}

{"radio_beacon"
	{on spawn
		{add_view "stop_signal" "lamp" "fx_lamp"}
		{view start "lamp"}
	}
}

{"sandstorm"
	{on spawn
		{add_view "desert2_fx" "lamp" "fx_lamp"}
		{view start "super"}
	}
}
{"big_flying_rocket"
	{on spawn
		{link_sound "fly" "weapon/shot/reactive/rocket"}
		{play_sound "fly" 1}
	}
}

{"welding"
	{on spawn
		{add_view "spark_electro02a" "welding" "root"}
		{view start "welding"}
	}
}
{"air_cloud"
	{on spawn
		{add_view "dustrun_snow_big" "air_cloud" "root"}
		{view start "air_cloud"}
	}
}
{"exp_det_dust"
	{on "explode"
		{add_view "ex_det" "detonation" "basis"}
		{view start "detonation"}
	}
}
{"flash_gun_big_entity"
	{on "explode"
		{add_view "flash_gun_big" "detonation" "basis"}
		{view start "detonation"}
	}
}
{"light_plafond_dim_entity"
	{on spawn
		{add_view "light_plafond_dim" "welding" "root"}
		{view start "welding"}
	}
}
{"light_plafond_dim_w_entity"
	{on spawn
		{add_view "light_plafond_dim_w" "welding" "root"}
		{view start "welding"}
	}
}

; shellhole_show_with_delay: {on {view} {delay}}
;   %0 - {delay}, s
;   e.g. ("shellhole_show_with_delay" args 0.1)
(define "shellhole_show_with_delay"
	{on spawn
		{view hide "shellhole"}
		{delay %0
			{view show "shellhole"}
		}
	}
)

{"shellhole_dead_moto"
	("shellhole_show_with_delay" args 0.1)
}
{"shellhole_dead_car"
	("shellhole_show_with_delay" args 0.2)
}
{"shellhole_dead_tank"
	("shellhole_show_with_delay" args 0.35)
}
{"flare"
	{on spawn
		{gravity 1.3}
		{tags add "flare"}
		{add_view "signal_rocket" "flare" "root"}
		{view start "flare"}
		{delay 15.5
			{delete}
		}
	}
}
{"parachute_signal_fire"
	{on spawn
		{add_view "signal_rocket2" "signal" "fx_signal"}
		{view start "signal"}
		{ani_play "flight" 0.5}
		{delay 3
			{ani_stop "flight"}
			{delay 35
				{ani_play "flight" resume callback}
			}
		}
	}
	{on animation_end "flight"
		{delay 0
			{delete}
		}
	}
}

; register engine-used props
{"steel"}
{"wood"}
{"flesh"}
{"concrete"}
{"sand"}
{"ice"}

{"collectable"}
{"nocover"}
{"shoulderbag"}
{"capacity"}
{"obstacle_ignore_height"}
{"trailer"
;	{on spawn
;		{tags add "tow2"}
;		{chassis_work 0}
;		{delay 5 {chassis_work 0}}
;	}
}
{"tractor"
	{on accelerate on
		{if tagged "heavy_tow"
			;{spawn "tow_check_heavy" "link2" offset 0 0 500}
			else
			{spawn "tow_checker" "link2"}
		}
	}
;{on contact
;	{if effector "tow_gun_signal"
;		{damage_report "tow" "tow"}
;		;{chassis_work 0}
;		{delay 10
;			{if work "mover"
;				{if not tagged "engine_brake"
;					{if "engine_on"
;						{chassis_work 1}
;					}
;				}
;			}
;		}
;	}
;}
}
{"spread_items"}
{"slow_on_crush"}
{"turn_over"}
{"no_plant"}
{"flag_slave"}

{"vision_cannon_minimum"}
{"vision_cannon_low"}
{"vision_cannon_medium"}
{"vision_cannon_high"}
{"vision_cannon_maximum"}

{"vision_vehicle_minimum"}
{"vision_vehicle_low"}
{"vision_vehicle_medium"}
{"vision_vehicle_high"}
{"vision_vehicle_maximum"}

{"round_sandbag"}
{"round_sandbag2"}
{"round_sandbag3"}
{"sandbag_round"}
{"no_minimap_view"}
{"delete_after_burn"}

{"sturmtiger"}

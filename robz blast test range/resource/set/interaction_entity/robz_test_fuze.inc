; robz_test_fuze.inc: TEST ONLY scripts of the fuze and pierce test set (blast test range, owner 30.3 "build the test set", 2026-11-29).
; Included by this sub-mod's copy of entity.set. Every step prints a named ROBZ-ALERT line to the console and
; game.log. Tags only, no flag; handler names used: spawn, contact, ground_hit (all exist already).

; robz_test_carrier_air: T1, stage-1 form (owner 30.3 "build the test set", 2026-11-29). Flies the shell's arc at 100 m/s (gravity 0.3924 =
; 9.81 x 1 x (100 / 500)^2). At 0.30 s (30 m) it marks the point with red smoke and detonates its stuff along
; its own velocity: one cumulative jet, 3 / 2 / 1 mm by distance from the point.
{"robz_test_carrier_air"
	{on spawn
		{gravity 0.3924}
		{con "ROBZ-ALERT robz_test_air_spawn: T1 carrier spawned by the shell tail; burst due at 0.30 s = 30 m from the gun"}
		{delay 0.30
			{tags add "rt_burst"}	; a tag, not a flag
			{spawn "smoke_red_norm" no_position}	; red smoke at the burst point
			{con "ROBZ-ALERT robz_test_air_detonate: T1 at its burst point (30 m, red smoke); calling stuff_detonate along its own velocity"}
			{stuff_detonate}
			{con "ROBZ-ALERT robz_test_air_detonate_done: T1 stuff_detonate returned; the jet flies on along the flight line"}
		}
		{delay 1.0
			{delete}
		}
		{delay 1.5
			{con "ROBZ-ALERT robz_test_air_not_deleted: T1 carrier still alive 1.5 s after its spawn, past its 1.0 s end"}
		}
	}
	{on contact
		{if not tagged "rt_burst" {con "ROBZ-ALERT robz_test_air_contact_before_burst: T1 carrier met a wall, vehicle, gun or tree before 30 m: no burst"}}
		{delete}
	}
	{on ground_hit
		{if not tagged "rt_burst" {con "ROBZ-ALERT robz_test_air_ground_before_burst: T1 carrier met the ground before 30 m: aim further, no burst"}}
		{delete}
	}
}

; robz_test_carrier_trace: T2 (owner 30.3 "build the test set", 2026-11-29). Flies the shell's arc (500 m/s, gravity 1) at 100 m/s with
; gravity 0.3924. At ground hit (velocity still the one before the impact, eBodySimulator.cpp:125 before
; :126-141): pointer along that velocity at the landing point L; from it red smoke at B = 3 m back up the line
; (local_offset -60 units) and the pierce entity, which flies back to B at 10 m/s, turns, and detonates along the line.
{"robz_test_carrier_trace"
	{on spawn
		{gravity 0.3924}
		{con "ROBZ-ALERT robz_test_trace_spawn: T2 trace carrier spawned by the shell tail; it waits for the ground"}
		{delay 2.5
			{delete}
		}
		{delay 3.0
			{con "ROBZ-ALERT robz_test_trace_not_deleted: T2 trace carrier still alive 3 s after its spawn, past its 2.5 s end"}
		}
	}
	{on contact
		{con "ROBZ-ALERT robz_test_trace_contact: T2 trace carrier met a wall, vehicle, gun or tree before the ground: no burst"}
		{delete}
	}
	{on ground_hit
		{con "ROBZ-ALERT robz_test_trace_ground_hit: T2 trace carrier hit the ground at L; spawning the pointer along its flight velocity"}
		{spawn "robz_test_pointer" dir_velocity no_position
			{con "ROBZ-ALERT robz_test_trace_pointer: T2 trace pointer spawned at L along the flight line; next the burst point 3 m back"}
			{spawn "smoke_red_norm" no_position local_offset -60 0 0
				{con "ROBZ-ALERT robz_test_trace_burst_point: T2 trace red smoke spawned at B, 3 m back up the flight line from L"}
			}
			{spawn "robz_test_pierce_ent" "basis" x
				{con "ROBZ-ALERT robz_test_trace_pierce_spawn: T2 trace pierce entity spawned at L along the line; it flies back to B"}
				{gravity 0}
				{impulse forward -200 com}	; 10 m/s back up the line [I units]
				{delay 0.3	; 3 m / 10 m/s
					{impulse forward 400 com}	; now 10 m/s down the line
					{delay 0.05
						{spawn "dust_shot_norm" no_position}	; dust puff where the pierce entity really is
						{con "ROBZ-ALERT robz_test_trace_detonate: T2 trace pierce entity at about B (dust puff), moving down the line; calling stuff_detonate"}
						{stuff_detonate}
						{con "ROBZ-ALERT robz_test_trace_detonate_done: T2 trace stuff_detonate returned; the jet flies down the line to L"}
						{delete}
					}
				}
				{delay 1.5
					{delete}
				}
			}
			{delay 3
				{delete}
			}
		}
		{delete}
	}
}

; robz_test_carrier_steep: T2 (owner 30.3 "build the test set", 2026-11-29). Flies the shell's arc (60 m/s, gravity 9) at 60 m/s with
; gravity 88.29. At ground hit (velocity still the one before the impact, eBodySimulator.cpp:125 before
; :126-141): pointer along that velocity at the landing point L; from it red smoke at B = 3 m back up the line
; (local_offset -60 units) and the pierce entity, which flies back to B at 10 m/s, turns, and detonates along the line.
{"robz_test_carrier_steep"
	{on spawn
		{gravity 88.29}
		{con "ROBZ-ALERT robz_test_steep_spawn: T2 steep carrier spawned by the shell tail; it waits for the ground"}
		{delay 2.5
			{delete}
		}
		{delay 3.0
			{con "ROBZ-ALERT robz_test_steep_not_deleted: T2 steep carrier still alive 3 s after its spawn, past its 2.5 s end"}
		}
	}
	{on contact
		{con "ROBZ-ALERT robz_test_steep_contact: T2 steep carrier met a wall, vehicle, gun or tree before the ground: no burst"}
		{delete}
	}
	{on ground_hit
		{con "ROBZ-ALERT robz_test_steep_ground_hit: T2 steep carrier hit the ground at L; spawning the pointer along its flight velocity"}
		{spawn "robz_test_pointer" dir_velocity no_position
			{con "ROBZ-ALERT robz_test_steep_pointer: T2 steep pointer spawned at L along the flight line; next the burst point 3 m back"}
			{spawn "smoke_red_norm" no_position local_offset -60 0 0
				{con "ROBZ-ALERT robz_test_steep_burst_point: T2 steep red smoke spawned at B, 3 m back up the flight line from L"}
			}
			{spawn "robz_test_pierce_ent" "basis" x
				{con "ROBZ-ALERT robz_test_steep_pierce_spawn: T2 steep pierce entity spawned at L along the line; it flies back to B"}
				{gravity 0}
				{impulse forward -200 com}	; 10 m/s back up the line [I units]
				{delay 0.3	; 3 m / 10 m/s
					{impulse forward 400 com}	; now 10 m/s down the line
					{delay 0.05
						{spawn "dust_shot_norm" no_position}	; dust puff where the pierce entity really is
						{con "ROBZ-ALERT robz_test_steep_detonate: T2 steep pierce entity at about B (dust puff), moving down the line; calling stuff_detonate"}
						{stuff_detonate}
						{con "ROBZ-ALERT robz_test_steep_detonate_done: T2 steep stuff_detonate returned; the jet flies down the line to L"}
						{delete}
					}
				}
				{delay 1.5
					{delete}
				}
			}
			{delay 3
				{delete}
			}
		}
		{delete}
	}
}

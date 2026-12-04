; robz_shrapnel2.inc: TEST ONLY scripts of shrapnel plan 2 (shrapnel_v2 2026-11-30, owner: "build the shrapnel plan").
; Written by build/shrapnel_v2.js of the blast test range; do not edit by hand. Included by the test copy of entity.set.
; Plan: notes/robz-shrapnel-design.md section 11. Alerts and test prints: notes/robz-script-alerts.md.
;
; A probe is dropped by the shell tail every 50 ms and flies on along the shell arc. Younger than 0.1 s it is not
; armed and fires nothing (muzzle safety). Armed, where it meets the ground or a solid thing, it spawns a pointer
; along its velocity and 29 blast spheres along that line: the ball cone, from the burst point B (16.5 m back up
; the line) outward. Sphere radius = distance from B x tan(8 degrees). Energy code E = 0.00005 x (1 + p): the
; chance p that a man inside the sphere is struck by a ball (260 balls over the cone cross-section, man 0.5 m2).
; A man rolls once per burst (human.inc "shrapnel_ring"). Spheres past the landing point sit under the ground:
; on a flat shot they still reach the surface, on a steep shot they reach nobody.
;
; Alerts (named, notes/robz-script-alerts.md): robz_shrapnel2_probe_not_deleted, robz_shrapnel2_probe_second_burst.
; Test prints (ROBZ-TEST): robz_shrapnel2_probe_spawn, _probe_landed, _probe_contact, _probe_unarmed, _probe_expired,
; _pointer_spawn.

; shrapnel2_probe_76: probe of the ZiS-3 shrapnel round Sh-354 (block "shrapnel" of 76mm_zis3).
; Shell 680 m/s, gravity 1.5; probe 170 m/s, gravity 9.81 x 1.5 x (170 / 680)^2 = 0.9197 m/s2; life 0.61 s (tail def);
; armed after 0.1 s = 16.6 m of its own flight; found up to 8.5 m past the true landing point (50 ms step).
; Cone: 260 balls, half-angle 8 degrees, B 16.5 m back up the fall line, 29 spheres to 90.8 m from B.
{"shrapnel2_probe_76"
	{on spawn
		{gravity 0.9197}
		{con "ROBZ-TEST robz_shrapnel2_probe_spawn: probe 76 dropped by the shell tail"}
		{delay 0.1
			{tags add "robz_shr2_armed"}
		}
		{delay 0.91	; ALERT robz_shrapnel2_probe_not_deleted (2026-11-30, owner: "build the shrapnel plan"): the life timer of the tail def (0.61 s) did not delete the probe
			{con "ROBZ-ALERT robz_shrapnel2_probe_not_deleted: probe 76 still alive 0.91 s after its spawn, past its life of 0.61 s; deleted now, in robz_shrapnel2.inc"}
			{delete}
		}
	}
	{on "delete"	; TEST shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the tail {lifetime} timer calls this effect (eParticleGeneratorEntity.cpp:108-112); without it the probe lived on
		{con "ROBZ-TEST robz_shrapnel2_probe_expired: probe 76 reached its life of 0.61 s without landing; deleted"}
		{delete}
	}
	{on grounded on	; TEST shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): first ground touch at any speed (eBodySimulator.cpp:477-480); was on ground_hit, raised only over 2.5 m/s into the ground (:470-476), never on a flat shot
		{if tagged "robz_shr2_done"	; ALERT robz_shrapnel2_probe_second_burst (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the probe already burst once and was not deleted
			{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe 76 met the ground after it had already burst; no second burst, deleted now, in robz_shrapnel2.inc"}
		else tagged "robz_shr2_armed"
			{tags add "robz_shr2_done"}
			{con "ROBZ-TEST robz_shrapnel2_probe_landed: probe 76 met the ground armed; pointer, puff at B and 29 spheres follow"}
			{spawn "shrapnel2_pointer" dir_velocity no_position	; at the probe, X axis along its velocity = the fall line
				{spawn "spheredust_norm" no_position local_offset -330 0 0}	; the look: a puff at the burst point B, 16.5 m back up the line
				{spawn "shrapnel2_node" no_position local_offset -290 0 0 {blastwave c4 0.000095 r0 0.28 r1 0.29}}	; 01: 2 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -284.4 0 0 {blastwave c4 0.000095 r0 0.32 r1 0.33}}	; 02: 2.3 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -278 0 0 {blastwave c4 0.000095 r0 0.37 r1 0.38}}	; 03: 2.6 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -270.7 0 0 {blastwave c4 0.000095 r0 0.42 r1 0.43}}	; 04: 3 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -262.3 0 0 {blastwave c4 0.000095 r0 0.48 r1 0.49}}	; 05: 3.4 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -252.8 0 0 {blastwave c4 0.000095 r0 0.54 r1 0.55}}	; 06: 3.9 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -242 0 0 {blastwave c4 0.000095 r0 0.62 r1 0.63}}	; 07: 4.4 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -229.6 0 0 {blastwave c4 0.000095 r0 0.71 r1 0.72}}	; 08: 5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -215.5 0 0 {blastwave c4 0.000095 r0 0.8 r1 0.81}}	; 09: 5.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -199.4 0 0 {blastwave c4 0.000095 r0 0.92 r1 0.93}}	; 10: 6.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -181 0 0 {blastwave c4 0.000095 r0 1.05 r1 1.06}}	; 11: 7.4 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -160.1 0 0 {blastwave c4 0.000095 r0 1.19 r1 1.2}}	; 12: 8.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -136.2 0 0 {blastwave c4 0.000095 r0 1.36 r1 1.37}}	; 13: 9.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -108.9 0 0 {blastwave c4 0.00009 r0 1.55 r1 1.56}}	; 14: 11.1 m from B, p 0.80
				{spawn "shrapnel2_node" no_position local_offset -77.9 0 0 {blastwave c4 0.000085 r0 1.77 r1 1.78}}	; 15: 12.6 m from B, p 0.70
				{spawn "shrapnel2_node" no_position local_offset -42.4 0 0 {blastwave c4 0.00008 r0 2.02 r1 2.03}}	; 16: 14.4 m from B, p 0.60
				{spawn "shrapnel2_node" no_position local_offset -2 0 0 {blastwave c4 0.000075 r0 2.3 r1 2.31}}	; 17: 16.4 m from B, p 0.50
				{spawn "shrapnel2_node" no_position local_offset 44.1 0 0 {blastwave c4 0.0000725 r0 2.63 r1 2.64}}	; 18: 18.7 m from B, p 0.45
				{spawn "shrapnel2_node" no_position local_offset 96.6 0 0 {blastwave c4 0.0000675 r0 3 r1 3.01}}	; 19: 21.3 m from B, p 0.35
				{spawn "shrapnel2_node" no_position local_offset 156.6 0 0 {blastwave c4 0.000065 r0 3.42 r1 3.43}}	; 20: 24.3 m from B, p 0.30
				{spawn "shrapnel2_node" no_position local_offset 225 0 0 {blastwave c4 0.0000625 r0 3.9 r1 3.91}}	; 21: 27.7 m from B, p 0.25
				{spawn "shrapnel2_node" no_position local_offset 303 0 0 {blastwave c4 0.00006 r0 4.45 r1 4.46}}	; 22: 31.6 m from B, p 0.20
				{spawn "shrapnel2_node" no_position local_offset 391.9 0 0 {blastwave c4 0.0000575 r0 5.07 r1 5.08}}	; 23: 36.1 m from B, p 0.15
				{spawn "shrapnel2_node" no_position local_offset 493.4 0 0 {blastwave c4 0.000055 r0 5.79 r1 5.8}}	; 24: 41.2 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 609.1 0 0 {blastwave c4 0.000055 r0 6.6 r1 6.61}}	; 25: 47 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 741.1 0 0 {blastwave c4 0.0000525 r0 7.53 r1 7.54}}	; 26: 53.6 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 891.6 0 0 {blastwave c4 0.0000525 r0 8.58 r1 8.59}}	; 27: 61.1 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1063.3 0 0 {blastwave c4 0.0000525 r0 9.79 r1 9.8}}	; 28: 69.7 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1259.1 0 0 {blastwave c4 0.0000525 r0 11.17 r1 11.18}}	; 29: 79.5 m from B, p 0.05
			}
		else
			{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe 76 met the ground younger than 0.1 s; no burst"}
		}
		{delete}
	}
	{on contact
		{if tagged "robz_shr2_done"	; ALERT robz_shrapnel2_probe_second_burst (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the probe already burst once and was not deleted
			{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe 76 met a wall, vehicle, gun or tree after it had already burst; no second burst, deleted now, in robz_shrapnel2.inc"}
		else tagged "robz_shr2_armed"
			{tags add "robz_shr2_done"}
			{con "ROBZ-TEST robz_shrapnel2_probe_contact: probe 76 met a wall, vehicle, gun or tree armed; pointer, puff at B and 29 spheres follow"}
			{spawn "shrapnel2_pointer" dir_velocity no_position	; at the probe, X axis along its velocity = the fall line
				{spawn "spheredust_norm" no_position local_offset -330 0 0}	; the look: a puff at the burst point B, 16.5 m back up the line
				{spawn "shrapnel2_node" no_position local_offset -290 0 0 {blastwave c4 0.000095 r0 0.28 r1 0.29}}	; 01: 2 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -284.4 0 0 {blastwave c4 0.000095 r0 0.32 r1 0.33}}	; 02: 2.3 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -278 0 0 {blastwave c4 0.000095 r0 0.37 r1 0.38}}	; 03: 2.6 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -270.7 0 0 {blastwave c4 0.000095 r0 0.42 r1 0.43}}	; 04: 3 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -262.3 0 0 {blastwave c4 0.000095 r0 0.48 r1 0.49}}	; 05: 3.4 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -252.8 0 0 {blastwave c4 0.000095 r0 0.54 r1 0.55}}	; 06: 3.9 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -242 0 0 {blastwave c4 0.000095 r0 0.62 r1 0.63}}	; 07: 4.4 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -229.6 0 0 {blastwave c4 0.000095 r0 0.71 r1 0.72}}	; 08: 5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -215.5 0 0 {blastwave c4 0.000095 r0 0.8 r1 0.81}}	; 09: 5.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -199.4 0 0 {blastwave c4 0.000095 r0 0.92 r1 0.93}}	; 10: 6.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -181 0 0 {blastwave c4 0.000095 r0 1.05 r1 1.06}}	; 11: 7.4 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -160.1 0 0 {blastwave c4 0.000095 r0 1.19 r1 1.2}}	; 12: 8.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -136.2 0 0 {blastwave c4 0.000095 r0 1.36 r1 1.37}}	; 13: 9.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -108.9 0 0 {blastwave c4 0.00009 r0 1.55 r1 1.56}}	; 14: 11.1 m from B, p 0.80
				{spawn "shrapnel2_node" no_position local_offset -77.9 0 0 {blastwave c4 0.000085 r0 1.77 r1 1.78}}	; 15: 12.6 m from B, p 0.70
				{spawn "shrapnel2_node" no_position local_offset -42.4 0 0 {blastwave c4 0.00008 r0 2.02 r1 2.03}}	; 16: 14.4 m from B, p 0.60
				{spawn "shrapnel2_node" no_position local_offset -2 0 0 {blastwave c4 0.000075 r0 2.3 r1 2.31}}	; 17: 16.4 m from B, p 0.50
				{spawn "shrapnel2_node" no_position local_offset 44.1 0 0 {blastwave c4 0.0000725 r0 2.63 r1 2.64}}	; 18: 18.7 m from B, p 0.45
				{spawn "shrapnel2_node" no_position local_offset 96.6 0 0 {blastwave c4 0.0000675 r0 3 r1 3.01}}	; 19: 21.3 m from B, p 0.35
				{spawn "shrapnel2_node" no_position local_offset 156.6 0 0 {blastwave c4 0.000065 r0 3.42 r1 3.43}}	; 20: 24.3 m from B, p 0.30
				{spawn "shrapnel2_node" no_position local_offset 225 0 0 {blastwave c4 0.0000625 r0 3.9 r1 3.91}}	; 21: 27.7 m from B, p 0.25
				{spawn "shrapnel2_node" no_position local_offset 303 0 0 {blastwave c4 0.00006 r0 4.45 r1 4.46}}	; 22: 31.6 m from B, p 0.20
				{spawn "shrapnel2_node" no_position local_offset 391.9 0 0 {blastwave c4 0.0000575 r0 5.07 r1 5.08}}	; 23: 36.1 m from B, p 0.15
				{spawn "shrapnel2_node" no_position local_offset 493.4 0 0 {blastwave c4 0.000055 r0 5.79 r1 5.8}}	; 24: 41.2 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 609.1 0 0 {blastwave c4 0.000055 r0 6.6 r1 6.61}}	; 25: 47 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 741.1 0 0 {blastwave c4 0.0000525 r0 7.53 r1 7.54}}	; 26: 53.6 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 891.6 0 0 {blastwave c4 0.0000525 r0 8.58 r1 8.59}}	; 27: 61.1 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1063.3 0 0 {blastwave c4 0.0000525 r0 9.79 r1 9.8}}	; 28: 69.7 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1259.1 0 0 {blastwave c4 0.0000525 r0 11.17 r1 11.18}}	; 29: 79.5 m from B, p 0.05
			}
		else
			{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe 76 met a solid thing younger than 0.1 s; no burst"}
		}
		{delete}
	}
}

; shrapnel2_probe_lob: probe of the TEST lob round (block "robz_shr_lob" of 76mm_zis3): slow, high arc.
; Shell 100 m/s, gravity 10; probe 100 m/s, gravity 9.81 x 10 x (100 / 100)^2 = 98.1 m/s2; life 0.24 s (tail def);
; armed after 0.1 s = 9.8 m of its own flight; found up to 5 m past the true landing point (50 ms step).
; Cone: 260 balls, half-angle 8 degrees, B 16.5 m back up the fall line, 29 spheres to 90.8 m from B.
{"shrapnel2_probe_lob"
	{on spawn
		{gravity 98.1}
		{con "ROBZ-TEST robz_shrapnel2_probe_spawn: probe lob dropped by the shell tail"}
		{delay 0.1
			{tags add "robz_shr2_armed"}
		}
		{delay 0.54	; ALERT robz_shrapnel2_probe_not_deleted (2026-11-30, owner: "build the shrapnel plan"): the life timer of the tail def (0.24 s) did not delete the probe
			{con "ROBZ-ALERT robz_shrapnel2_probe_not_deleted: probe lob still alive 0.54 s after its spawn, past its life of 0.24 s; deleted now, in robz_shrapnel2.inc"}
			{delete}
		}
	}
	{on "delete"	; TEST shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the tail {lifetime} timer calls this effect (eParticleGeneratorEntity.cpp:108-112); without it the probe lived on
		{con "ROBZ-TEST robz_shrapnel2_probe_expired: probe lob reached its life of 0.24 s without landing; deleted"}
		{delete}
	}
	{on grounded on	; TEST shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): first ground touch at any speed (eBodySimulator.cpp:477-480); was on ground_hit, raised only over 2.5 m/s into the ground (:470-476), never on a flat shot
		{if tagged "robz_shr2_done"	; ALERT robz_shrapnel2_probe_second_burst (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the probe already burst once and was not deleted
			{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe lob met the ground after it had already burst; no second burst, deleted now, in robz_shrapnel2.inc"}
		else tagged "robz_shr2_armed"
			{tags add "robz_shr2_done"}
			{con "ROBZ-TEST robz_shrapnel2_probe_landed: probe lob met the ground armed; pointer, puff at B and 29 spheres follow"}
			{spawn "shrapnel2_pointer" dir_velocity no_position	; at the probe, X axis along its velocity = the fall line
				{spawn "spheredust_norm" no_position local_offset -330 0 0}	; the look: a puff at the burst point B, 16.5 m back up the line
				{spawn "shrapnel2_node" no_position local_offset -290 0 0 {blastwave c4 0.000095 r0 0.28 r1 0.29}}	; 01: 2 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -284.4 0 0 {blastwave c4 0.000095 r0 0.32 r1 0.33}}	; 02: 2.3 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -278 0 0 {blastwave c4 0.000095 r0 0.37 r1 0.38}}	; 03: 2.6 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -270.7 0 0 {blastwave c4 0.000095 r0 0.42 r1 0.43}}	; 04: 3 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -262.3 0 0 {blastwave c4 0.000095 r0 0.48 r1 0.49}}	; 05: 3.4 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -252.8 0 0 {blastwave c4 0.000095 r0 0.54 r1 0.55}}	; 06: 3.9 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -242 0 0 {blastwave c4 0.000095 r0 0.62 r1 0.63}}	; 07: 4.4 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -229.6 0 0 {blastwave c4 0.000095 r0 0.71 r1 0.72}}	; 08: 5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -215.5 0 0 {blastwave c4 0.000095 r0 0.8 r1 0.81}}	; 09: 5.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -199.4 0 0 {blastwave c4 0.000095 r0 0.92 r1 0.93}}	; 10: 6.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -181 0 0 {blastwave c4 0.000095 r0 1.05 r1 1.06}}	; 11: 7.4 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -160.1 0 0 {blastwave c4 0.000095 r0 1.19 r1 1.2}}	; 12: 8.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -136.2 0 0 {blastwave c4 0.000095 r0 1.36 r1 1.37}}	; 13: 9.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -108.9 0 0 {blastwave c4 0.00009 r0 1.55 r1 1.56}}	; 14: 11.1 m from B, p 0.80
				{spawn "shrapnel2_node" no_position local_offset -77.9 0 0 {blastwave c4 0.000085 r0 1.77 r1 1.78}}	; 15: 12.6 m from B, p 0.70
				{spawn "shrapnel2_node" no_position local_offset -42.4 0 0 {blastwave c4 0.00008 r0 2.02 r1 2.03}}	; 16: 14.4 m from B, p 0.60
				{spawn "shrapnel2_node" no_position local_offset -2 0 0 {blastwave c4 0.000075 r0 2.3 r1 2.31}}	; 17: 16.4 m from B, p 0.50
				{spawn "shrapnel2_node" no_position local_offset 44.1 0 0 {blastwave c4 0.0000725 r0 2.63 r1 2.64}}	; 18: 18.7 m from B, p 0.45
				{spawn "shrapnel2_node" no_position local_offset 96.6 0 0 {blastwave c4 0.0000675 r0 3 r1 3.01}}	; 19: 21.3 m from B, p 0.35
				{spawn "shrapnel2_node" no_position local_offset 156.6 0 0 {blastwave c4 0.000065 r0 3.42 r1 3.43}}	; 20: 24.3 m from B, p 0.30
				{spawn "shrapnel2_node" no_position local_offset 225 0 0 {blastwave c4 0.0000625 r0 3.9 r1 3.91}}	; 21: 27.7 m from B, p 0.25
				{spawn "shrapnel2_node" no_position local_offset 303 0 0 {blastwave c4 0.00006 r0 4.45 r1 4.46}}	; 22: 31.6 m from B, p 0.20
				{spawn "shrapnel2_node" no_position local_offset 391.9 0 0 {blastwave c4 0.0000575 r0 5.07 r1 5.08}}	; 23: 36.1 m from B, p 0.15
				{spawn "shrapnel2_node" no_position local_offset 493.4 0 0 {blastwave c4 0.000055 r0 5.79 r1 5.8}}	; 24: 41.2 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 609.1 0 0 {blastwave c4 0.000055 r0 6.6 r1 6.61}}	; 25: 47 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 741.1 0 0 {blastwave c4 0.0000525 r0 7.53 r1 7.54}}	; 26: 53.6 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 891.6 0 0 {blastwave c4 0.0000525 r0 8.58 r1 8.59}}	; 27: 61.1 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1063.3 0 0 {blastwave c4 0.0000525 r0 9.79 r1 9.8}}	; 28: 69.7 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1259.1 0 0 {blastwave c4 0.0000525 r0 11.17 r1 11.18}}	; 29: 79.5 m from B, p 0.05
			}
		else
			{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe lob met the ground younger than 0.1 s; no burst"}
		}
		{delete}
	}
	{on contact
		{if tagged "robz_shr2_done"	; ALERT robz_shrapnel2_probe_second_burst (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the probe already burst once and was not deleted
			{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe lob met a wall, vehicle, gun or tree after it had already burst; no second burst, deleted now, in robz_shrapnel2.inc"}
		else tagged "robz_shr2_armed"
			{tags add "robz_shr2_done"}
			{con "ROBZ-TEST robz_shrapnel2_probe_contact: probe lob met a wall, vehicle, gun or tree armed; pointer, puff at B and 29 spheres follow"}
			{spawn "shrapnel2_pointer" dir_velocity no_position	; at the probe, X axis along its velocity = the fall line
				{spawn "spheredust_norm" no_position local_offset -330 0 0}	; the look: a puff at the burst point B, 16.5 m back up the line
				{spawn "shrapnel2_node" no_position local_offset -290 0 0 {blastwave c4 0.000095 r0 0.28 r1 0.29}}	; 01: 2 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -284.4 0 0 {blastwave c4 0.000095 r0 0.32 r1 0.33}}	; 02: 2.3 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -278 0 0 {blastwave c4 0.000095 r0 0.37 r1 0.38}}	; 03: 2.6 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -270.7 0 0 {blastwave c4 0.000095 r0 0.42 r1 0.43}}	; 04: 3 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -262.3 0 0 {blastwave c4 0.000095 r0 0.48 r1 0.49}}	; 05: 3.4 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -252.8 0 0 {blastwave c4 0.000095 r0 0.54 r1 0.55}}	; 06: 3.9 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -242 0 0 {blastwave c4 0.000095 r0 0.62 r1 0.63}}	; 07: 4.4 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -229.6 0 0 {blastwave c4 0.000095 r0 0.71 r1 0.72}}	; 08: 5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -215.5 0 0 {blastwave c4 0.000095 r0 0.8 r1 0.81}}	; 09: 5.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -199.4 0 0 {blastwave c4 0.000095 r0 0.92 r1 0.93}}	; 10: 6.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -181 0 0 {blastwave c4 0.000095 r0 1.05 r1 1.06}}	; 11: 7.4 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -160.1 0 0 {blastwave c4 0.000095 r0 1.19 r1 1.2}}	; 12: 8.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -136.2 0 0 {blastwave c4 0.000095 r0 1.36 r1 1.37}}	; 13: 9.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -108.9 0 0 {blastwave c4 0.00009 r0 1.55 r1 1.56}}	; 14: 11.1 m from B, p 0.80
				{spawn "shrapnel2_node" no_position local_offset -77.9 0 0 {blastwave c4 0.000085 r0 1.77 r1 1.78}}	; 15: 12.6 m from B, p 0.70
				{spawn "shrapnel2_node" no_position local_offset -42.4 0 0 {blastwave c4 0.00008 r0 2.02 r1 2.03}}	; 16: 14.4 m from B, p 0.60
				{spawn "shrapnel2_node" no_position local_offset -2 0 0 {blastwave c4 0.000075 r0 2.3 r1 2.31}}	; 17: 16.4 m from B, p 0.50
				{spawn "shrapnel2_node" no_position local_offset 44.1 0 0 {blastwave c4 0.0000725 r0 2.63 r1 2.64}}	; 18: 18.7 m from B, p 0.45
				{spawn "shrapnel2_node" no_position local_offset 96.6 0 0 {blastwave c4 0.0000675 r0 3 r1 3.01}}	; 19: 21.3 m from B, p 0.35
				{spawn "shrapnel2_node" no_position local_offset 156.6 0 0 {blastwave c4 0.000065 r0 3.42 r1 3.43}}	; 20: 24.3 m from B, p 0.30
				{spawn "shrapnel2_node" no_position local_offset 225 0 0 {blastwave c4 0.0000625 r0 3.9 r1 3.91}}	; 21: 27.7 m from B, p 0.25
				{spawn "shrapnel2_node" no_position local_offset 303 0 0 {blastwave c4 0.00006 r0 4.45 r1 4.46}}	; 22: 31.6 m from B, p 0.20
				{spawn "shrapnel2_node" no_position local_offset 391.9 0 0 {blastwave c4 0.0000575 r0 5.07 r1 5.08}}	; 23: 36.1 m from B, p 0.15
				{spawn "shrapnel2_node" no_position local_offset 493.4 0 0 {blastwave c4 0.000055 r0 5.79 r1 5.8}}	; 24: 41.2 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 609.1 0 0 {blastwave c4 0.000055 r0 6.6 r1 6.61}}	; 25: 47 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 741.1 0 0 {blastwave c4 0.0000525 r0 7.53 r1 7.54}}	; 26: 53.6 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 891.6 0 0 {blastwave c4 0.0000525 r0 8.58 r1 8.59}}	; 27: 61.1 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1063.3 0 0 {blastwave c4 0.0000525 r0 9.79 r1 9.8}}	; 28: 69.7 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1259.1 0 0 {blastwave c4 0.0000525 r0 11.17 r1 11.18}}	; 29: 79.5 m from B, p 0.05
			}
		else
			{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe lob met a solid thing younger than 0.1 s; no burst"}
		}
		{delete}
	}
}

; pointer and node: nothing but their own end. If on spawn does not run on an entity that is not simulated,
; they stay on the map (invisible, no volume): the pointer print below tells [T].
{"shrapnel2_pointer"
	{on spawn
		{con "ROBZ-TEST robz_shrapnel2_pointer_spawn: pointer spawned at the landing point; it is deleted in 2 s"}
		{delay 2
			{delete}
		}
	}
}
{"shrapnel2_node"
	{on spawn
		{delay 2
			{delete}
		}
	}
}

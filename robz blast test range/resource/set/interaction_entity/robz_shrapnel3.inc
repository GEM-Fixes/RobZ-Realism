; robz_shrapnel3.inc: TEST ONLY probe scripts of shrapnel plan 2, third build (shrapnel_v3 2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct").
; Written by build/shrapnel_v3.js of the blast test range; do not edit by hand. Included by the test copy of entity.set.
; The pointer and node scripts are in robz_shrapnel2.inc. Plan: notes/robz-shrapnel-design.md 11 (this build: 11.9).
; Alerts (named, notes/robz-script-alerts.md): robz_shrapnel2_probe_not_deleted, robz_shrapnel2_probe_second_burst.
; Test prints (ROBZ-TEST): robz_shrapnel2_probe_spawn, _probe_landed, _probe_contact, _probe_unarmed, _probe_expired.
; Energy codes as robz_shrapnel2.inc: E = 0.00005 x (1 + p), read by human.inc "shrapnel_ring".

; shrapnel2_probe_76i: probe of the ZiS-3 Sh-354 shrapnel in arty mode (block "robz_sh354" of 76mm_zis3_2).
; Shell 224.4 m/s, gravity 11.66; probe 170 m/s, gravity 9.81 x 11.66 x (170 / 224.4)^2 = 65.6477 m/s2; life 0.28 s (tail def);
; armed after 0.1 s = 16.6 m of its own flight; found up to 8.5 m past the true landing point (50 ms step).
; Cone: 260 balls, half-angle 8 degrees, B 16.5 m back up the fall line, 29 spheres to 90.8 m from B.
{"shrapnel2_probe_76i"
	{on spawn
		{gravity 65.6477}
		{con "ROBZ-TEST robz_shrapnel2_probe_spawn: probe 76i dropped by the shell tail"}
		{delay 0.1
			{tags add "robz_shr2_armed"}
		}
		{delay 0.58	; ALERT robz_shrapnel2_probe_not_deleted (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the life timer of the tail def (0.28 s) did not delete the probe
			{con "ROBZ-ALERT robz_shrapnel2_probe_not_deleted: probe 76i still alive 0.58 s after its spawn, past its life of 0.28 s; deleted now, in robz_shrapnel3.inc"}
			{delete}
		}
	}
	{on "delete"	; TEST shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the tail {lifetime} timer calls this effect (eParticleGeneratorEntity.cpp:108-112); without it the probe lived on
		{con "ROBZ-TEST robz_shrapnel2_probe_expired: probe 76i reached its life of 0.28 s without landing; deleted"}
		{delete}
	}
	{on grounded on	; TEST shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): first ground touch at any speed (eBodySimulator.cpp:477-480); was on ground_hit, raised only over 2.5 m/s into the ground (:470-476), never on a flat shot
		{if tagged "robz_shr2_done"	; ALERT robz_shrapnel2_probe_second_burst (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the probe already burst once and was not deleted
			{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe 76i met the ground after it had already burst; no second burst, deleted now, in robz_shrapnel3.inc"}
		else tagged "robz_shr2_armed"
			{tags add "robz_shr2_done"}
			{con "ROBZ-TEST robz_shrapnel2_probe_landed: probe 76i met the ground armed; pointer, puff at B and 29 spheres follow"}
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
			{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe 76i met the ground younger than 0.1 s; no burst"}
		}
		{delete}
	}
	{on contact
		{if tagged "robz_shr2_done"	; ALERT robz_shrapnel2_probe_second_burst (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the probe already burst once and was not deleted
			{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe 76i met a wall, vehicle, gun or tree after it had already burst; no second burst, deleted now, in robz_shrapnel3.inc"}
		else tagged "robz_shr2_armed"
			{tags add "robz_shr2_done"}
			{con "ROBZ-TEST robz_shrapnel2_probe_contact: probe 76i met a wall, vehicle, gun or tree armed; pointer, puff at B and 29 spheres follow"}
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
			{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe 76i met a solid thing younger than 0.1 s; no burst"}
		}
		{delete}
	}
}

; shrapnel2_probe_122i: probe of the M-30 Sh-460 shrapnel in howitzer mode (block "robz_sh460" of 122mm_m30).
; Shell 169.95 m/s, gravity 7.54165; probe 169.95 m/s, gravity 9.81 x 7.54165 x (169.95 / 169.95)^2 = 73.9836 m/s2; life 0.24 s (tail def);
; armed after 0.1 s = 16.6 m of its own flight; found up to 8.5 m past the true landing point (50 ms step).
; Cone: 478 balls, half-angle 9 degrees, B 16.5 m back up the fall line, 27 spheres to 120.5 m from B.
{"shrapnel2_probe_122i"
	{on spawn
		{gravity 73.9836}
		{con "ROBZ-TEST robz_shrapnel2_probe_spawn: probe 122i dropped by the shell tail"}
		{delay 0.1
			{tags add "robz_shr2_armed"}
		}
		{delay 0.54	; ALERT robz_shrapnel2_probe_not_deleted (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the life timer of the tail def (0.24 s) did not delete the probe
			{con "ROBZ-ALERT robz_shrapnel2_probe_not_deleted: probe 122i still alive 0.54 s after its spawn, past its life of 0.24 s; deleted now, in robz_shrapnel3.inc"}
			{delete}
		}
	}
	{on "delete"	; TEST shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the tail {lifetime} timer calls this effect (eParticleGeneratorEntity.cpp:108-112); without it the probe lived on
		{con "ROBZ-TEST robz_shrapnel2_probe_expired: probe 122i reached its life of 0.24 s without landing; deleted"}
		{delete}
	}
	{on grounded on	; TEST shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): first ground touch at any speed (eBodySimulator.cpp:477-480); was on ground_hit, raised only over 2.5 m/s into the ground (:470-476), never on a flat shot
		{if tagged "robz_shr2_done"	; ALERT robz_shrapnel2_probe_second_burst (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the probe already burst once and was not deleted
			{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe 122i met the ground after it had already burst; no second burst, deleted now, in robz_shrapnel3.inc"}
		else tagged "robz_shr2_armed"
			{tags add "robz_shr2_done"}
			{con "ROBZ-TEST robz_shrapnel2_probe_landed: probe 122i met the ground armed; pointer, puff at B and 27 spheres follow"}
			{spawn "shrapnel2_pointer" dir_velocity no_position	; at the probe, X axis along its velocity = the fall line
				{spawn "spheredust_norm" no_position local_offset -330 0 0}	; the look: a puff at the burst point B, 16.5 m back up the line
				{spawn "shrapnel2_node" no_position local_offset -290 0 0 {blastwave c4 0.000095 r0 0.32 r1 0.33}}	; 01: 2 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -283.7 0 0 {blastwave c4 0.000095 r0 0.37 r1 0.38}}	; 02: 2.3 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -276.3 0 0 {blastwave c4 0.000095 r0 0.43 r1 0.44}}	; 03: 2.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -267.8 0 0 {blastwave c4 0.000095 r0 0.49 r1 0.5}}	; 04: 3.1 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -258 0 0 {blastwave c4 0.000095 r0 0.57 r1 0.58}}	; 05: 3.6 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -246.6 0 0 {blastwave c4 0.000095 r0 0.66 r1 0.67}}	; 06: 4.2 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -233.4 0 0 {blastwave c4 0.000095 r0 0.77 r1 0.78}}	; 07: 4.8 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -218 0 0 {blastwave c4 0.000095 r0 0.89 r1 0.9}}	; 08: 5.6 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -200.3 0 0 {blastwave c4 0.000095 r0 1.03 r1 1.04}}	; 09: 6.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -179.8 0 0 {blastwave c4 0.000095 r0 1.19 r1 1.2}}	; 10: 7.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -156 0 0 {blastwave c4 0.000095 r0 1.38 r1 1.39}}	; 11: 8.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -128.4 0 0 {blastwave c4 0.000095 r0 1.6 r1 1.61}}	; 12: 10.1 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -96.5 0 0 {blastwave c4 0.000095 r0 1.85 r1 1.86}}	; 13: 11.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -59.5 0 0 {blastwave c4 0.00009 r0 2.14 r1 2.15}}	; 14: 13.5 m from B, p 0.80
				{spawn "shrapnel2_node" no_position local_offset -16.7 0 0 {blastwave c4 0.000085 r0 2.48 r1 2.49}}	; 15: 15.7 m from B, p 0.70
				{spawn "shrapnel2_node" no_position local_offset 33 0 0 {blastwave c4 0.00008 r0 2.87 r1 2.88}}	; 16: 18.1 m from B, p 0.60
				{spawn "shrapnel2_node" no_position local_offset 90.4 0 0 {blastwave c4 0.0000725 r0 3.33 r1 3.34}}	; 17: 21 m from B, p 0.45
				{spawn "shrapnel2_node" no_position local_offset 157 0 0 {blastwave c4 0.00007 r0 3.86 r1 3.87}}	; 18: 24.4 m from B, p 0.40
				{spawn "shrapnel2_node" no_position local_offset 234.2 0 0 {blastwave c4 0.000065 r0 4.47 r1 4.48}}	; 19: 28.2 m from B, p 0.30
				{spawn "shrapnel2_node" no_position local_offset 323.5 0 0 {blastwave c4 0.0000625 r0 5.18 r1 5.19}}	; 20: 32.7 m from B, p 0.25
				{spawn "shrapnel2_node" no_position local_offset 427 0 0 {blastwave c4 0.00006 r0 6 r1 6.01}}	; 21: 37.9 m from B, p 0.20
				{spawn "shrapnel2_node" no_position local_offset 546.9 0 0 {blastwave c4 0.0000575 r0 6.94 r1 6.95}}	; 22: 43.8 m from B, p 0.15
				{spawn "shrapnel2_node" no_position local_offset 685.8 0 0 {blastwave c4 0.000055 r0 8.04 r1 8.05}}	; 23: 50.8 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 846.7 0 0 {blastwave c4 0.000055 r0 9.32 r1 9.33}}	; 24: 58.8 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 1033.1 0 0 {blastwave c4 0.0000525 r0 10.79 r1 10.8}}	; 25: 68.2 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1249 0 0 {blastwave c4 0.0000525 r0 12.5 r1 12.51}}	; 26: 78.9 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1499.1 0 0 {blastwave c4 0.0000525 r0 14.48 r1 14.49}}	; 27: 91.5 m from B, p 0.05
			}
		else
			{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe 122i met the ground younger than 0.1 s; no burst"}
		}
		{delete}
	}
	{on contact
		{if tagged "robz_shr2_done"	; ALERT robz_shrapnel2_probe_second_burst (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the probe already burst once and was not deleted
			{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe 122i met a wall, vehicle, gun or tree after it had already burst; no second burst, deleted now, in robz_shrapnel3.inc"}
		else tagged "robz_shr2_armed"
			{tags add "robz_shr2_done"}
			{con "ROBZ-TEST robz_shrapnel2_probe_contact: probe 122i met a wall, vehicle, gun or tree armed; pointer, puff at B and 27 spheres follow"}
			{spawn "shrapnel2_pointer" dir_velocity no_position	; at the probe, X axis along its velocity = the fall line
				{spawn "spheredust_norm" no_position local_offset -330 0 0}	; the look: a puff at the burst point B, 16.5 m back up the line
				{spawn "shrapnel2_node" no_position local_offset -290 0 0 {blastwave c4 0.000095 r0 0.32 r1 0.33}}	; 01: 2 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -283.7 0 0 {blastwave c4 0.000095 r0 0.37 r1 0.38}}	; 02: 2.3 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -276.3 0 0 {blastwave c4 0.000095 r0 0.43 r1 0.44}}	; 03: 2.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -267.8 0 0 {blastwave c4 0.000095 r0 0.49 r1 0.5}}	; 04: 3.1 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -258 0 0 {blastwave c4 0.000095 r0 0.57 r1 0.58}}	; 05: 3.6 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -246.6 0 0 {blastwave c4 0.000095 r0 0.66 r1 0.67}}	; 06: 4.2 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -233.4 0 0 {blastwave c4 0.000095 r0 0.77 r1 0.78}}	; 07: 4.8 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -218 0 0 {blastwave c4 0.000095 r0 0.89 r1 0.9}}	; 08: 5.6 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -200.3 0 0 {blastwave c4 0.000095 r0 1.03 r1 1.04}}	; 09: 6.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -179.8 0 0 {blastwave c4 0.000095 r0 1.19 r1 1.2}}	; 10: 7.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -156 0 0 {blastwave c4 0.000095 r0 1.38 r1 1.39}}	; 11: 8.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -128.4 0 0 {blastwave c4 0.000095 r0 1.6 r1 1.61}}	; 12: 10.1 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -96.5 0 0 {blastwave c4 0.000095 r0 1.85 r1 1.86}}	; 13: 11.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -59.5 0 0 {blastwave c4 0.00009 r0 2.14 r1 2.15}}	; 14: 13.5 m from B, p 0.80
				{spawn "shrapnel2_node" no_position local_offset -16.7 0 0 {blastwave c4 0.000085 r0 2.48 r1 2.49}}	; 15: 15.7 m from B, p 0.70
				{spawn "shrapnel2_node" no_position local_offset 33 0 0 {blastwave c4 0.00008 r0 2.87 r1 2.88}}	; 16: 18.1 m from B, p 0.60
				{spawn "shrapnel2_node" no_position local_offset 90.4 0 0 {blastwave c4 0.0000725 r0 3.33 r1 3.34}}	; 17: 21 m from B, p 0.45
				{spawn "shrapnel2_node" no_position local_offset 157 0 0 {blastwave c4 0.00007 r0 3.86 r1 3.87}}	; 18: 24.4 m from B, p 0.40
				{spawn "shrapnel2_node" no_position local_offset 234.2 0 0 {blastwave c4 0.000065 r0 4.47 r1 4.48}}	; 19: 28.2 m from B, p 0.30
				{spawn "shrapnel2_node" no_position local_offset 323.5 0 0 {blastwave c4 0.0000625 r0 5.18 r1 5.19}}	; 20: 32.7 m from B, p 0.25
				{spawn "shrapnel2_node" no_position local_offset 427 0 0 {blastwave c4 0.00006 r0 6 r1 6.01}}	; 21: 37.9 m from B, p 0.20
				{spawn "shrapnel2_node" no_position local_offset 546.9 0 0 {blastwave c4 0.0000575 r0 6.94 r1 6.95}}	; 22: 43.8 m from B, p 0.15
				{spawn "shrapnel2_node" no_position local_offset 685.8 0 0 {blastwave c4 0.000055 r0 8.04 r1 8.05}}	; 23: 50.8 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 846.7 0 0 {blastwave c4 0.000055 r0 9.32 r1 9.33}}	; 24: 58.8 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 1033.1 0 0 {blastwave c4 0.0000525 r0 10.79 r1 10.8}}	; 25: 68.2 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1249 0 0 {blastwave c4 0.0000525 r0 12.5 r1 12.51}}	; 26: 78.9 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1499.1 0 0 {blastwave c4 0.0000525 r0 14.48 r1 14.49}}	; 27: 91.5 m from B, p 0.05
			}
		else
			{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe 122i met a solid thing younger than 0.1 s; no burst"}
		}
		{delete}
	}
}

; shrapnel2_probe_122d: probe of the M-30 Sh-460 shrapnel in direct mode (block "robz_sh460" of 122mm_m30_2).
; Shell 515 m/s, gravity 4; probe 170 m/s, gravity 9.81 x 4 x (170 / 515)^2 = 4.2758 m/s2; life 0.48 s (tail def);
; armed after 0.1 s = 16.6 m of its own flight; found up to 8.5 m past the true landing point (50 ms step).
; Cone: 478 balls, half-angle 9 degrees, B 16.5 m back up the fall line, 27 spheres to 120.5 m from B.
{"shrapnel2_probe_122d"
	{on spawn
		{gravity 4.2758}
		{con "ROBZ-TEST robz_shrapnel2_probe_spawn: probe 122d dropped by the shell tail"}
		{delay 0.1
			{tags add "robz_shr2_armed"}
		}
		{delay 0.78	; ALERT robz_shrapnel2_probe_not_deleted (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the life timer of the tail def (0.48 s) did not delete the probe
			{con "ROBZ-ALERT robz_shrapnel2_probe_not_deleted: probe 122d still alive 0.78 s after its spawn, past its life of 0.48 s; deleted now, in robz_shrapnel3.inc"}
			{delete}
		}
	}
	{on "delete"	; TEST shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the tail {lifetime} timer calls this effect (eParticleGeneratorEntity.cpp:108-112); without it the probe lived on
		{con "ROBZ-TEST robz_shrapnel2_probe_expired: probe 122d reached its life of 0.48 s without landing; deleted"}
		{delete}
	}
	{on grounded on	; TEST shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): first ground touch at any speed (eBodySimulator.cpp:477-480); was on ground_hit, raised only over 2.5 m/s into the ground (:470-476), never on a flat shot
		{if tagged "robz_shr2_done"	; ALERT robz_shrapnel2_probe_second_burst (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the probe already burst once and was not deleted
			{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe 122d met the ground after it had already burst; no second burst, deleted now, in robz_shrapnel3.inc"}
		else tagged "robz_shr2_armed"
			{tags add "robz_shr2_done"}
			{con "ROBZ-TEST robz_shrapnel2_probe_landed: probe 122d met the ground armed; pointer, puff at B and 27 spheres follow"}
			{spawn "shrapnel2_pointer" dir_velocity no_position	; at the probe, X axis along its velocity = the fall line
				{spawn "spheredust_norm" no_position local_offset -330 0 0}	; the look: a puff at the burst point B, 16.5 m back up the line
				{spawn "shrapnel2_node" no_position local_offset -290 0 0 {blastwave c4 0.000095 r0 0.32 r1 0.33}}	; 01: 2 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -283.7 0 0 {blastwave c4 0.000095 r0 0.37 r1 0.38}}	; 02: 2.3 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -276.3 0 0 {blastwave c4 0.000095 r0 0.43 r1 0.44}}	; 03: 2.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -267.8 0 0 {blastwave c4 0.000095 r0 0.49 r1 0.5}}	; 04: 3.1 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -258 0 0 {blastwave c4 0.000095 r0 0.57 r1 0.58}}	; 05: 3.6 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -246.6 0 0 {blastwave c4 0.000095 r0 0.66 r1 0.67}}	; 06: 4.2 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -233.4 0 0 {blastwave c4 0.000095 r0 0.77 r1 0.78}}	; 07: 4.8 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -218 0 0 {blastwave c4 0.000095 r0 0.89 r1 0.9}}	; 08: 5.6 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -200.3 0 0 {blastwave c4 0.000095 r0 1.03 r1 1.04}}	; 09: 6.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -179.8 0 0 {blastwave c4 0.000095 r0 1.19 r1 1.2}}	; 10: 7.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -156 0 0 {blastwave c4 0.000095 r0 1.38 r1 1.39}}	; 11: 8.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -128.4 0 0 {blastwave c4 0.000095 r0 1.6 r1 1.61}}	; 12: 10.1 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -96.5 0 0 {blastwave c4 0.000095 r0 1.85 r1 1.86}}	; 13: 11.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -59.5 0 0 {blastwave c4 0.00009 r0 2.14 r1 2.15}}	; 14: 13.5 m from B, p 0.80
				{spawn "shrapnel2_node" no_position local_offset -16.7 0 0 {blastwave c4 0.000085 r0 2.48 r1 2.49}}	; 15: 15.7 m from B, p 0.70
				{spawn "shrapnel2_node" no_position local_offset 33 0 0 {blastwave c4 0.00008 r0 2.87 r1 2.88}}	; 16: 18.1 m from B, p 0.60
				{spawn "shrapnel2_node" no_position local_offset 90.4 0 0 {blastwave c4 0.0000725 r0 3.33 r1 3.34}}	; 17: 21 m from B, p 0.45
				{spawn "shrapnel2_node" no_position local_offset 157 0 0 {blastwave c4 0.00007 r0 3.86 r1 3.87}}	; 18: 24.4 m from B, p 0.40
				{spawn "shrapnel2_node" no_position local_offset 234.2 0 0 {blastwave c4 0.000065 r0 4.47 r1 4.48}}	; 19: 28.2 m from B, p 0.30
				{spawn "shrapnel2_node" no_position local_offset 323.5 0 0 {blastwave c4 0.0000625 r0 5.18 r1 5.19}}	; 20: 32.7 m from B, p 0.25
				{spawn "shrapnel2_node" no_position local_offset 427 0 0 {blastwave c4 0.00006 r0 6 r1 6.01}}	; 21: 37.9 m from B, p 0.20
				{spawn "shrapnel2_node" no_position local_offset 546.9 0 0 {blastwave c4 0.0000575 r0 6.94 r1 6.95}}	; 22: 43.8 m from B, p 0.15
				{spawn "shrapnel2_node" no_position local_offset 685.8 0 0 {blastwave c4 0.000055 r0 8.04 r1 8.05}}	; 23: 50.8 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 846.7 0 0 {blastwave c4 0.000055 r0 9.32 r1 9.33}}	; 24: 58.8 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 1033.1 0 0 {blastwave c4 0.0000525 r0 10.79 r1 10.8}}	; 25: 68.2 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1249 0 0 {blastwave c4 0.0000525 r0 12.5 r1 12.51}}	; 26: 78.9 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1499.1 0 0 {blastwave c4 0.0000525 r0 14.48 r1 14.49}}	; 27: 91.5 m from B, p 0.05
			}
		else
			{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe 122d met the ground younger than 0.1 s; no burst"}
		}
		{delete}
	}
	{on contact
		{if tagged "robz_shr2_done"	; ALERT robz_shrapnel2_probe_second_burst (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the probe already burst once and was not deleted
			{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe 122d met a wall, vehicle, gun or tree after it had already burst; no second burst, deleted now, in robz_shrapnel3.inc"}
		else tagged "robz_shr2_armed"
			{tags add "robz_shr2_done"}
			{con "ROBZ-TEST robz_shrapnel2_probe_contact: probe 122d met a wall, vehicle, gun or tree armed; pointer, puff at B and 27 spheres follow"}
			{spawn "shrapnel2_pointer" dir_velocity no_position	; at the probe, X axis along its velocity = the fall line
				{spawn "spheredust_norm" no_position local_offset -330 0 0}	; the look: a puff at the burst point B, 16.5 m back up the line
				{spawn "shrapnel2_node" no_position local_offset -290 0 0 {blastwave c4 0.000095 r0 0.32 r1 0.33}}	; 01: 2 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -283.7 0 0 {blastwave c4 0.000095 r0 0.37 r1 0.38}}	; 02: 2.3 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -276.3 0 0 {blastwave c4 0.000095 r0 0.43 r1 0.44}}	; 03: 2.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -267.8 0 0 {blastwave c4 0.000095 r0 0.49 r1 0.5}}	; 04: 3.1 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -258 0 0 {blastwave c4 0.000095 r0 0.57 r1 0.58}}	; 05: 3.6 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -246.6 0 0 {blastwave c4 0.000095 r0 0.66 r1 0.67}}	; 06: 4.2 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -233.4 0 0 {blastwave c4 0.000095 r0 0.77 r1 0.78}}	; 07: 4.8 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -218 0 0 {blastwave c4 0.000095 r0 0.89 r1 0.9}}	; 08: 5.6 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -200.3 0 0 {blastwave c4 0.000095 r0 1.03 r1 1.04}}	; 09: 6.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -179.8 0 0 {blastwave c4 0.000095 r0 1.19 r1 1.2}}	; 10: 7.5 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -156 0 0 {blastwave c4 0.000095 r0 1.38 r1 1.39}}	; 11: 8.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -128.4 0 0 {blastwave c4 0.000095 r0 1.6 r1 1.61}}	; 12: 10.1 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -96.5 0 0 {blastwave c4 0.000095 r0 1.85 r1 1.86}}	; 13: 11.7 m from B, p 0.90
				{spawn "shrapnel2_node" no_position local_offset -59.5 0 0 {blastwave c4 0.00009 r0 2.14 r1 2.15}}	; 14: 13.5 m from B, p 0.80
				{spawn "shrapnel2_node" no_position local_offset -16.7 0 0 {blastwave c4 0.000085 r0 2.48 r1 2.49}}	; 15: 15.7 m from B, p 0.70
				{spawn "shrapnel2_node" no_position local_offset 33 0 0 {blastwave c4 0.00008 r0 2.87 r1 2.88}}	; 16: 18.1 m from B, p 0.60
				{spawn "shrapnel2_node" no_position local_offset 90.4 0 0 {blastwave c4 0.0000725 r0 3.33 r1 3.34}}	; 17: 21 m from B, p 0.45
				{spawn "shrapnel2_node" no_position local_offset 157 0 0 {blastwave c4 0.00007 r0 3.86 r1 3.87}}	; 18: 24.4 m from B, p 0.40
				{spawn "shrapnel2_node" no_position local_offset 234.2 0 0 {blastwave c4 0.000065 r0 4.47 r1 4.48}}	; 19: 28.2 m from B, p 0.30
				{spawn "shrapnel2_node" no_position local_offset 323.5 0 0 {blastwave c4 0.0000625 r0 5.18 r1 5.19}}	; 20: 32.7 m from B, p 0.25
				{spawn "shrapnel2_node" no_position local_offset 427 0 0 {blastwave c4 0.00006 r0 6 r1 6.01}}	; 21: 37.9 m from B, p 0.20
				{spawn "shrapnel2_node" no_position local_offset 546.9 0 0 {blastwave c4 0.0000575 r0 6.94 r1 6.95}}	; 22: 43.8 m from B, p 0.15
				{spawn "shrapnel2_node" no_position local_offset 685.8 0 0 {blastwave c4 0.000055 r0 8.04 r1 8.05}}	; 23: 50.8 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 846.7 0 0 {blastwave c4 0.000055 r0 9.32 r1 9.33}}	; 24: 58.8 m from B, p 0.10
				{spawn "shrapnel2_node" no_position local_offset 1033.1 0 0 {blastwave c4 0.0000525 r0 10.79 r1 10.8}}	; 25: 68.2 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1249 0 0 {blastwave c4 0.0000525 r0 12.5 r1 12.51}}	; 26: 78.9 m from B, p 0.05
				{spawn "shrapnel2_node" no_position local_offset 1499.1 0 0 {blastwave c4 0.0000525 r0 14.48 r1 14.49}}	; 27: 91.5 m from B, p 0.05
			}
		else
			{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe 122d met a solid thing younger than 0.1 s; no burst"}
		}
		{delete}
	}
}

; shrapnel2_probe_105: probe of the Type 91 105 mm shrapnel in direct mode (block "shrapnel" of 105mm_type91_2).
; Shell 546 m/s, gravity 4; probe 170 m/s, gravity 9.81 x 4 x (170 / 546)^2 = 3.804 m/s2; life 0.5 s (tail def);
; armed after 0.1 s = 16.6 m of its own flight; found up to 8.5 m past the true landing point (50 ms step).
; Cone: 260 balls, half-angle 8 degrees, B 16.5 m back up the fall line, 29 spheres to 90.8 m from B.
{"shrapnel2_probe_105"
	{on spawn
		{gravity 3.804}
		{con "ROBZ-TEST robz_shrapnel2_probe_spawn: probe 105 dropped by the shell tail"}
		{delay 0.1
			{tags add "robz_shr2_armed"}
		}
		{delay 0.8	; ALERT robz_shrapnel2_probe_not_deleted (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the life timer of the tail def (0.5 s) did not delete the probe
			{con "ROBZ-ALERT robz_shrapnel2_probe_not_deleted: probe 105 still alive 0.8 s after its spawn, past its life of 0.5 s; deleted now, in robz_shrapnel3.inc"}
			{delete}
		}
	}
	{on "delete"	; TEST shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the tail {lifetime} timer calls this effect (eParticleGeneratorEntity.cpp:108-112); without it the probe lived on
		{con "ROBZ-TEST robz_shrapnel2_probe_expired: probe 105 reached its life of 0.5 s without landing; deleted"}
		{delete}
	}
	{on grounded on	; TEST shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): first ground touch at any speed (eBodySimulator.cpp:477-480); was on ground_hit, raised only over 2.5 m/s into the ground (:470-476), never on a flat shot
		{if tagged "robz_shr2_done"	; ALERT robz_shrapnel2_probe_second_burst (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the probe already burst once and was not deleted
			{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe 105 met the ground after it had already burst; no second burst, deleted now, in robz_shrapnel3.inc"}
		else tagged "robz_shr2_armed"
			{tags add "robz_shr2_done"}
			{con "ROBZ-TEST robz_shrapnel2_probe_landed: probe 105 met the ground armed; pointer, puff at B and 29 spheres follow"}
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
			{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe 105 met the ground younger than 0.1 s; no burst"}
		}
		{delete}
	}
	{on contact
		{if tagged "robz_shr2_done"	; ALERT robz_shrapnel2_probe_second_burst (2026-11-30, owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"): the probe already burst once and was not deleted
			{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe 105 met a wall, vehicle, gun or tree after it had already burst; no second burst, deleted now, in robz_shrapnel3.inc"}
		else tagged "robz_shr2_armed"
			{tags add "robz_shr2_done"}
			{con "ROBZ-TEST robz_shrapnel2_probe_contact: probe 105 met a wall, vehicle, gun or tree armed; pointer, puff at B and 29 spheres follow"}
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
			{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe 105 met a solid thing younger than 0.1 s; no burst"}
		}
		{delete}
	}
}


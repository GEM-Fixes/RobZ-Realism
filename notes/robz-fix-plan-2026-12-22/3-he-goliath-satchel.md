# HE wear, small HE, Goliath, satchel

Part of [the fix plan of 2026-12-22](../robz-fix-plan-2026-12-22.md). **State: items 4 and 5 (Goliath, charges) and item 2 (guns) are BUILT 2026-12-22, not run in the game** (N-849, N-917, N-918).
The Goliath figures were computed again for the goal in the correction block: core 63.5 at 1-3.5 m, ring 10 at 8-16 m, thin ring 1.5 at 25-35 m.
The charges follow satchel.final.md, without its soldier layers (N-855). **Item 3 (75 to 122 mm HE) was not built as written here**: replaced by [9-mid-calibre-he-wear.md](9-mid-calibre-he-wear.md), built 2026-12-22 (N-864).

All paths start at `E:/RobZ Realism/robz realism mod 1.31.0/resource/`. IE = `set/interaction_entity/`.
Line numbers are those of commit e12857a7a, before any edit. Work each file from the bottom up. CRLF, tabs as shown.
Nothing here was run in the game. Every keyword used is already in use in the mod, so vanilla 3.262 still loads it.

| item | verdict |
|---|---|
| 1 "81 heavy" too strong | not an issue against tanks; against guns item 2 fixes it |
| 2 small HE breaks guns too often | real for towed guns, mortars, MG stands |
| 3 75-122 mm HE too weak on medium tanks | real for 75-94 mm, partly for 95-128 mm |
| 4 Goliath does not kill | real, cause confirmed in script and engine |
| 5 satchel does not kill an 81 mm mortar | real, same cause |

## Changed Against The First Report

- Goliath: the new charge has no owner, so its kills would give no score. One very weak blast stays in the vehicle and names the owner.
- Goliath: the cannon.inc line as first written would let the thin outer ring destroy mortars out to 27.7 m. Now only the inner zone may.
- Satchel: exempt every thrown charge ("throwable"), not only "dynamite". The Greek 2 and 4 kg charges and the No. 73 were stuck in the same gate.
- Tyres: `{if work (...)}` without a part name has no example in the mod. Removed. Hand grenades are kept out.
- 75 mm table: three rows could never run. Removed. Mortar bombs now stay exactly as today.
- Item 3: the StuG III G has rungs 80 / 50, not 30. Its side and rear behave like the Pz IV H front. Rung 30 is right for the StuG III E, F, F/8 and the StuG IV front.

---

## Items 4 And 5: Goliath And Satchel

Cause: any untagged blast over 10.6 energy is taken for a near miss of a 150 or 203 mm shell, and the first near miss may never kill.

> **CORRECTION 2026-12-22, READ BEFORE BUILDING.** The figures of this chapter leave out the factor 5 of the engine: armour sees 5 x the blast energy
> (as2 `edamage.cpp:24, 47-49`; found by the satchel check, `E:/arsenal-tmp/robzplan/out/satchel.final.md`).
>
> - **Edit 4 is void: do not add the 260 energy layer.** It would break about 866 mm (medium) and 650 mm (heavy), not 130 mm. The 63.5 core of today already breaks 212 / 159 mm.
> - Edit 1: the `throwable` line comes from satchel.final.md. The Goliath part of edit 1 must be recomputed with the factor 5 before it is built.
> - Edit 7 is replaced by satchel.final.md.
> - The two tables under "Result" are wrong for the same reason. Recompute them.
> - Goal for the Goliath, 100 kg: light tanks die within about 8 m; medium and heavy tanks only up close (about 1.5 to 3 m, also from behind or below);
>   farther out they lose tracks and wear. Set the layers of `goliath.ammo` and the energy limit of edit 1 so that the computed result gives this, and leave the reach against soldiers as it is.

### 1. `IE/robz_nearmiss.inc`

Line 97, old:
```
		else stuff "mine_light"
```
new:
```
		else stuff "mine_light"
		else stuff "throwable"	; 2026-12-22 owner: "81 survived satchel charge?": thrown and placed charges are no near miss. Was: near miss over 10.6 energy
```

Lines 93-94, old:
```
(define "robz_nm_layer"
	{if tagged "destroyed"
```
new:
```
(define "robz_nm_layer"
	; 2026-12-22 owner: "goliath not killing tank from behind/under t70 engine": the Goliath charge (stuff goliath = file name of
	;   reactive/goliath.ammo) at 40 energy and up (to 7.8 m) is a kill, not a near miss; farther out it is a near miss of the
	;   203 class at any energy over 1.5. Was: a near miss at every distance, so the first one never killed.
	{if stuff "goliath"
		{if min_energy 40
			{tags remove "rz_nm"}
			{tags add "nm_dh nm_on"}
			else min_energy 1.5
			{if not tagged "nm_dh" {tags add "nm_c3"}}
		}
	}
	{if tagged "destroyed"
```

Line 57 (comment), old:
```
;   c3 inside their core; the Goliath charge the same by its energy. Layers under 10.6 of such a burst are not seen
```
new:
```
;   c3 inside their core. The Goliath charge has its own rule in robz_nm_layer (2026-12-22). Layers under 10.6 of such a burst are not seen
```

### 2. `IE/tank.inc` lines 2973-2975

Old:
```
			{blastwave c4 30 r0 5 r1 10 offset 0 0 20}
			{blastwave c4 15 r0 15 r1 20 offset 0 0 20}
			{blastwave c4 1.5 r0 25 r1 35 offset 0 0 20}
```
New (line 2976 `{delete}` stays after it):
```
			; 2026-12-22 owner: "goliath not killing tank from behind/under t70 engine" and "Use the 100 kg Goliath load": the real item
			;   goes off, so its figures count and the damage scripts know the charge (stuff "goliath"). Was: {blastwave c4 30 r0 5 r1 10},
			;   {c4 15 r0 15 r1 20}, {c4 1.5 r0 25 r1 35}, all offset 0 0 20.
			;   The weak blast does no damage: it only names the owner, because the spawned charge has none (kill score).
			; ALERT robz_goliath_charge_dud: the charge still exists 2 s after its spawn: it did not go off.
			{blastwave c4 0.0001 r0 45 r1 45 offset 0 0 20}
			{spawn "robz_goliath_charge" no_position offset 0 0 8
				{delay 0.1 {stuff_detonate}}	; 0.1 s: the vehicle is deleted first and shields nothing
				{delay 2
					{con "ROBZ-ALERT robz_goliath_charge_dud: the Goliath charge still exists 2 s after its spawn, deleted now, in tank.inc sdkfz303 tank explosion"}
					{delete}
				}
			}
```

### 3. New file `entity/service/damage/robz_goliath_charge.def`

```
; robz_goliath_charge.def
; Invisible Goliath charge: carries reactive/goliath.ammo, set off with stuff_detonate by tank.inc (sdkfz303 tank explosion).
; 2026-12-22 owner: "goliath not killing tank from behind/under t70 engine". Was: none (new file)
{game_entity
	{Skeleton}	; no model
	{extender "stuff"
		{item "goliath ammo"}
	}
}
```

### 4. `set/stuff/reactive/goliath.ammo`: insert after line 30, before the last `}`

```
	; 2026-12-22 owner: "goliath not killing tank from behind/under t70 engine": contact layer, 100 kg against the plate breaks 130 mm
	;   on a heavy tank inside 1.2 m, 80 mm to 1.4 m. The soldier radius is not touched. Was: none
	{damage add blastwave
		{energy 260}
		{area 1.2 1.8}
	}
```

### 5. `IE/tank/safeties/safety_pool.inc` line 1854

Old:
```
		else stuff "dynamite_ladung"
```
new:
```
		else stuff "dynamite_ladung"
		else stuff "goliath"	; 2026-12-22 owner: "goliath not killing tank from behind/under t70 engine": old rule, lethal. Was: floor rule, wear only
```

### 6. `IE/cannon.inc` line 1717

Old:
```
		else stuff "throwable"	; thrown grenades and charges: not a shell, not gated
```
new:
```
		else stuff "throwable"	; thrown grenades and charges: not a shell, not gated
		else stuff "goliath" {if tagged "nm_dh" else min_energy 1.5 else ("robz_cf_sn_open")}	; 2026-12-22: the inner zone kills, the thin outer ring (1.5 energy, 25 to 35 m) stays a small near burst. Was: none
```

### 7. Radius of the strong layer (the soldier layer below it stays)

| file | line | old | new |
|---|---|---|---|
| `set/stuff/grenade/01 grenade_ap/satchel.grenade` | 18 | `{area 4 6}` | `{area 1.5 3.5}` |
| `set/stuff/explosive/dynamite` | 20 | `{area 3 5}` | `{area 1.5 3}` |
| `set/stuff/explosive/dynamite_ladung` | 20 | `{area 3 8}` | `{area 1.5 4}` |

```
		{area 1.5 3.5}	; 2026-12-22 owner: "81 survived satchel charge?": kill radius of 3 kg, now that the near-miss gate lets it through. Was: 4 6
```
```
		{area 1.5 3}	; 2026-12-22 owner: "81 survived satchel charge?": kill radius of 2 kg. Was: 3 5
```
```
		{area 1.5 4}	; 2026-12-22 owner: "81 survived satchel charge?": kill radius of 3 kg. Was: 3 8
```

### Result

| target | Goliath kills to | satchel kills to |
|---|---|---|
| mortar, MG stand | 7.8 m sure, then near-miss chances | 3.4 m |
| light tank | 7.8 m | 2.6 m |
| medium tank | 5 m if a facing plate is 42 mm or thinner, else about 1.4 m | only through a plate of 13 mm or less (3 kg Ladung: 20 mm), about 1.5 m |
| heavy tank | 5 m if a facing plate is 31 mm or thinner, 1.4 m through 80 mm | only through a plate of 10 mm or less (Ladung 15 mm) |

So a satchel does not become a heavy tank killer. Buildings: the charge must now lie within about 3 m.

### Test
T-70, Pz IV H, Tiger: Goliath against the rear, all die. T-70 at 6 m dies. An 81 mm mortar with a satchel at 1 and 3 m dies, at 5 m lives.
Multiplayer: the Goliath kill counts for its owner. No `robz_goliath_charge_dud` in the log. Look for a double explosion effect: if so, remove the
`ex_fg_maximum` spawns at tank.inc 2964-2972.

---

## Item 2: Small HE Against Guns

### 8. Near burst against guns: BUILT 2026-12-22

`IE/cannon.inc` robz_cf_held: 0.25 for the 105 mm class, 0.08 below it. Do not apply it again. Below line 1760 the file is now 10 lines longer;
edits 6 (line 1717) and 9 (line 536) keep their numbers. Do 6 first, then 9.

### 9. `IE/cannon.inc` lines 536-537

Old:
```
				else min_energy 1.5
				("robz_tear_flat")
```
new:
```
				else min_energy 1.5
				("robz_tear_flat")
				else min_energy 1.1	; 2026-12-22 owner: "More realistic handling of HE gun sizes vs subcomponent damage": 75 mm and up near bursts cut a tyre at 0.2, hand grenades do not. Was: none
				{if not stuff "throwable" {if rand 0.2 ("robz_tear_flat")}}
```

### 10. `IE/tank/safeties/safety_modules.inc` line 159

Old:
```
		{if tagged "sg_b_d" {if rand 0.3 ("robz_mod_gun")}}
```
new:
```
		; 2026-12-22 owner: "More realistic handling of HE gun sizes vs subcomponent damage, especially guns": below 95 mm the gun is
		;   damaged (red, can be repaired), at 0.05 (20-57 mm) or 0.15 (75-94 mm). Was: {if rand 0.3 ("robz_mod_gun")} for every size
		{if tagged "sg_b_d"
			{if tagged "sg_c_small"
				{if rand 0.05 {if work "gun" 1 {components "gun" break}{damage_report "gun" "component/gun_broken"}}}
				else tagged "sg_c_mid"
				{if rand 0.15 {if work "gun" 1 {components "gun" break}{damage_report "gun" "component/gun_broken"}}}
				else rand 0.3
				("robz_mod_gun")
			}
		}
```

Result: a near burst of 75 to 88 mm breaks a mortar or MG stand in 1 of 12 bursts (now 1 of 2), 105 mm in 1 of 4. Direct hits and 150 mm and up stay.

### Test
`robz_test_blast_rep_he075` and `robz_test_blast_rep_mor081` at 3 m from a mortar, an MG stand and a Pak 40, 10 bursts each.

---

## Item 3: 75 To 122 mm HE On Medium Tanks

All in `IE/tank/safeties/safety_pool.inc`, in this order. Edit 5 above (line 1854) comes between steps 1 and 2.
Do not edit `safety_rungs.inc` (generated).

**Step 1, line 1874, and step 2, line 1781.** In each, old:
```
sg_c_small sg_c_mid sg_c_big"}
```
new:
```
sg_c_small sg_c_mid sg_c_lrg sg_c_big"}
```

**Step 3, line 1724.** Old:
```
sg_lr sg_cap6 sg_cap10 sg_capr"}
```
new:
```
sg_lr sg_cap6 sg_cap10 sg_capr sg_capm sg_caph"}
```

**Step 4, insert after line 1699:**
```
		else tagged "sg_c_lrg"	; 2026-12-22 owner: "Armor degredation against mid caliber HE 75-122 too weak against mid sized vehicles". Was: the normal table
		{if "medium_tank" {if tagged "sg_p_body" {tags add "sg_caph"} else tagged "sg_p_turret" {tags add "sg_caph"}}}
```

**Step 5, line 1696.** Old:
```
	{tags remove "sg_cap6 sg_cap10 sg_capr sg_lr sg_wtear"}
```
new:
```
	{tags remove "sg_cap6 sg_cap10 sg_capr sg_capm sg_caph sg_lr sg_wtear"}
```

**Step 6, insert after line 1686:**
```
		else tagged "sg_b_l1"	; 2026-12-22: on a medium tank band l1 of a gun shell now wears to the end. Was: cap 6 for all
		{if stuff "shell_big_mortar" ("robz_wp_cap_small") else "medium_tank" ("robz_wp_cap_mid_hit") else ("robz_wp_cap_small")}
```

**Step 7, line 1680.** Old:
```
		else {tags add "sg_capr"}
```
new:
```
		else stuff "shell_big_mortar" {tags add "sg_capr"}	; mortar bombs keep the reduced table
		else "medium_tank" {tags add "sg_capm"}	; 2026-12-22 owner: "Armor degredation against mid caliber HE 75-122 too weak against mid sized vehicles". Was: sg_capr
		else {tags add "sg_capr"}
```

**Step 8, lines 1657-1658.** Old:
```
		else stuff "shell_verybig"
		else stuff "shell_big"
```
new:
```
		else stuff "shell_verybig" {tags add "sg_c_lrg"}	; 2026-12-22: own class, 95 to 128 mm. Was: no class tag
		else stuff "shell_big" {tags add "sg_c_lrg"}	; 2026-12-22: as above
```

**Step 9, line 1653.** Old:
```
	{tags remove "sg_c_small sg_c_mid sg_c_big"}
```
new:
```
	{tags remove "sg_c_small sg_c_mid sg_c_lrg sg_c_big"}
```

**Step 10, insert after line 1129 (turret table):**
```
		else tagged "sg_capm"	; 2026-12-22 owner: "Armor degredation against mid caliber HE 75-122 too weak against mid sized vehicles": 75 to 94 mm HE on a medium tank, bands d to l1 only. Was: sg_capr
			{if tagged "sg_b_d" ("robz_wp_add" p(turret) steps(2) cap(10))
				else tagged "sg_b_h" ("robz_wp_add" p(turret) steps(1) cap(10))("robz_wp_addq" p(turret) q(10) cap(10))
				else tagged "sg_b_l2" ("robz_wp_add" p(turret) steps(1) cap(10))
				else tagged "sg_b_l1" ("robz_wp_addq" p(turret) q(10) cap(10))
			}
		else tagged "sg_caph"	; 2026-12-22 same owner line: 95 to 128 mm HE on a medium tank. Was: the normal table below
			{if tagged "sg_b_d" ("robz_wp_add" p(turret) steps(4) cap(10))
				else tagged "sg_b_h" ("robz_wp_add" p(turret) steps(3) cap(10))
				else tagged "sg_b_l2" ("robz_wp_add" p(turret) steps(1) cap(10))("robz_wp_addq" p(turret) q(10) cap(10))
				else tagged "sg_b_l1" ("robz_wp_addq" p(turret) q(10) cap(9))
				else tagged "sg_b_f3" ("robz_wp_addq" p(turret) q(6) cap(8))
				else tagged "sg_b_f2" ("robz_wp_addq" p(turret) q(3) cap(8))
				else tagged "sg_b_f1" ("robz_wp_addq" p(turret) q(1) cap(8))
			}
```

**Step 11, insert after line 1090 (body table):**
```
		else tagged "sg_capm"	; 2026-12-22 owner: "Armor degredation against mid caliber HE 75-122 too weak against mid sized vehicles": 75 to 94 mm HE on a medium tank, bands d to l1 only. Was: sg_capr
			{if tagged "sg_b_d" ("robz_wp_add" p(body) steps(2) cap(10))
				else tagged "sg_b_h" ("robz_wp_add" p(body) steps(1) cap(10))("robz_wp_addq" p(body) q(10) cap(10))
				else tagged "sg_b_l2" ("robz_wp_add" p(body) steps(1) cap(10))
				else tagged "sg_b_l1" ("robz_wp_addq" p(body) q(10) cap(10))
			}
		else tagged "sg_caph"	; 2026-12-22 same owner line: 95 to 128 mm HE on a medium tank. Was: the normal table below
			{if tagged "sg_b_d" ("robz_wp_add" p(body) steps(4) cap(10))
				else tagged "sg_b_h" ("robz_wp_add" p(body) steps(3) cap(10))
				else tagged "sg_b_l2" ("robz_wp_add" p(body) steps(1) cap(10))("robz_wp_addq" p(body) q(10) cap(10))
				else tagged "sg_b_l1" ("robz_wp_addq" p(body) q(10) cap(9))
				else tagged "sg_b_f3" ("robz_wp_addq" p(body) q(6) cap(8))
				else tagged "sg_b_f2" ("robz_wp_addq" p(body) q(3) cap(8))
				else tagged "sg_b_f1" ("robz_wp_addq" p(body) q(1) cap(8))
			}
```

**Step 12, line 1056.** Same change as step 3.

**Step 13, comment, insert before the line `;   non-hull parts: cap 10 for every band` (about line 85):**
```
;   medium tanks (2026-12-22): sg_capm (75 to 94 mm HE, cap 10): d 2 steps, h 1 step + 10 q, l2 1 step, l1 10 q;
;     sg_caph (95 to 128 mm HE): d 4 steps, h 3 steps, l2 1 step + 10 q (cap 10), l1 10 q (cap 9), f3 to f1 as the normal table.
```

Hits to knock out (step tables only, rechecked by hand):

| plate rung | 75-94 mm now | new | 95-114 mm now | new |
|---|---|---|---|---|
| 20 (Pz IV side, rear) | 8 | 6 | 4-5 | 3-4 |
| 30 (StuG III F/8) | 9 | 7 | 4-5 | 3-4 |
| 40-45 (T-34, M4) | 14 | 10-11 | 5-6 | 4-5 |
| 50 (Pz IV H front, StuG III G side) | never | 20 | 5-6 | 4-5 |
| 60 (M4 76W front) | never | never | never | 7 |

Light and heavy tanks, armoured cars, 20-57 mm, mortar bombs, 149 mm and up do not change.

### Test
M4, Pz IV H, T-34: 75 mm and 105 mm HE at one side until knocked out. Compare with the table.

---

## Item 1: "81 Heavy"

No edit of its own. The US heavy bomb wears medium and heavy tanks like a 75 mm shell, not like a 105. Light tanks: a direct hit kills at 0.5, fair for 2 kg on a 10 mm roof.
Against guns it broke the gun at 0.5 out to 7.5 m. That is 0.08 since 2026-12-22 (built).

---

## After The Edits

- Add `robz_goliath_charge_dud` to `notes/robz-script-alerts.md`, next to `robz_goliath_twice` (line 670).
- Add the changes to CHANGES.md and BALANCE.md, and the tests above to `notes/robz-open-items.md`.
- Known leftover: the Japanese kamikaze charge (`IE/explosive.inc:34-56`) and the first aircraft bomb are held by the same gate. Not changed here.
- Known leftover: open-items line 1197 accepted a satchel soldier kill radius of 3.5 m, but the file still has the soldier layer 1 energy at 10 to 15 m. Owner question.

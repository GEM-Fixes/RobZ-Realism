# Small cannons against very small AP

Part of [the fix plan of 2026-12-22](../robz-fix-plan-2026-12-22.md). **State: BUILT 2026-12-22, not run in the game** (N-917). Different from the text below: the rule tests the tag cf_small, set on spawn, because
the script test cannot see props. The DShK stands and the quad .50 mounts (maxson, maxson_fix) take the rule too: question N-856.

Read in the mod files and the as2 engine code. Nothing was run in the game. [V] = read or computed, [E] = my estimate, [T] = needs a game run.
File: `E:/RobZ Realism/robz realism mod 1.31.0/resource/set/interaction_entity/cannon.inc`

## Verdict: real issue, a gap in the script. Data edit, no engine change.

A .50 AP, rifle AP or AT rifle round goes through the carriage of a small gun (5 to 10 mm) and does nothing to the gun [V].
`robz_cf_pierce` leaves at once for "bullet", "ptr" and "ptr20", and the older AT rifle row only makes smoke there.
Only the barrel counts, a small target behind the shield. The thicknesses themselves are fine: do not change them.

## What applies today [V]

| gun | shield | upper carriage | carriage | barrel wall |
|---|---|---|---|---|
| 37 mm Pak 36 | 4.5 | 7 | 10 | 19 |
| 37 mm Bofors | 4 | 5 | 10 | 19 |
| 45 mm M1937 / M-42 | 4.5 / 7 | 7 | 10 | 23 |
| 2-pounder | 5 | 7 | 10 | 21 |
| 2 cm Flak 38 on wheels | 4.5 | 7 | 10 | 10 |
| Breda 20 mm | (not read) | 7 | 10 | 10 |

- The engine adds wear only from 2/3 of the thickness up. One hit adds at least half of the wear limit.
- Barrel worn out = gun red: it cannot fire, the crew repairs it.
- The shield never wears down (limit 999). Rounds that go through it still hit the crew.
- The gun wear pool (robz_gun_wear.inc) counts blast only. Bullets never add to it.

Barrel hits until the gun is red (square hit, game range 62 / 128):

| round (penetration at 62 / 128) | Pak 36, Bofors 37 | 45 mm | 2-pdr | 20 mm Flak, Breda |
|---|---|---|---|---|
| rifle and MG ball (5.6 / 3.8) | never | never | never | never |
| .30-06 AP (11.7 / 7.2) | never | never | never | 1 / 2 |
| .50 ball (12 / 8.5) | never | never | never | 1 / 2 |
| .50 AP (22.2 / 19) | 1 / 1 | 2 / 2 | 1 / 2 | 1 / 1 |
| Boys (23.2 / 18.8) | 1 / 2 | 1 / 2 | 1 / 2 | 1 / 1 |
| PTRD (40 / 30) | 1 / 1 | 1 / 1 | 1 / 1 | 1 / 1 |

Hits through the carriage until the gun is red: **never, for every round in the table**.
20 mm AP is a shell and already works: carriage 0.3 per hit, barrel red on the first hit, then black at 0.5. No change.

## After the edit

Chance per round that gets through the carriage [E]: AT rifle 0.3, .50 and 12.7 mm 0.15, rifle or MG AP 0.04. Rifle and MG ball: nothing. .50 ball counts as .50 (it goes through 10 mm up to about game range 95).
That is about 3, 7 and 25 hits. The launcher rule (3 AT rifle hits, 4 heavy MG hits) is close to it.

- Only red, never black. This keeps the ruling of 2026-12-11 (bullets and AT rifles do not destroy a towed gun of class g1 and up). N-682 stays open.
- Only guns with the prop `cannon_small`: 20 to 47 mm guns, the light infantry and mountain guns, class g1 mortars.
- Not touched: MG stands and light mortars (class g0), rocket launchers (robz_rl), Pak 38, 6-pounder, Pak 40 and larger, wheels and trail legs.
- `flak38` (fixed mount) has no `cannon_small` prop. Its barrel already breaks on 1 to 2 hits.
- All words used are already in this file, so vanilla 3.262 and Classic load it. No new event, no change to the 255 count.
- No new alert: rifle ball that goes through is a normal case, not an error.

## Final edits

Line numbers are for the file as it is now in the working tree (the near-burst change is in it). In HEAD e12857a7a they are 10 lower.
Bottom first. CRLF, tabs as shown. Braces and brackets balance after the three edits (checked on a copy).

### 1. Lines 1964-1970
Old:
```
		else stuff "bullet"
		else stuff "ptr"
		else stuff "ptr20"
		else stuff "fg"
		else stuff "throwable"
		else component "gun"
		{if tagged "cf_gh"	; one roll per shell: a shell through two volumes of the part gun rolls once
```
New:
```
		; 2026-12-22 owner: "small cannons too resistant to very small AP": bullets and AT rifle rounds no longer stop here. The part gun keeps its own rows
		;   (nothing more here); through the carriage they roll robz_cf_carr_small. Was: else stuff "bullet", else stuff "ptr", else stuff "ptr20" (no effect at all)
		else stuff "fg"
		else stuff "throwable"
		else component "gun"
		{if stuff "bullet"
			else stuff "ptr"
			else stuff "ptr20"
			else tagged "cf_gh"	; one roll per shell: a shell through two volumes of the part gun rolls once
```

### 2. Line 1957
Old:
```
		("robz_cf_carr_hit")
```
New:
```
		; 2026-12-22 owner: "small cannons too resistant to very small AP": was ("robz_cf_carr_hit") alone
		{if stuff "bullet" ("robz_cf_carr_small")
			else stuff "ptr" ("robz_cf_carr_small")
			else stuff "ptr20" ("robz_cf_carr_small")
			else
			("robz_cf_carr_hit")
		}
```

### 3. Insert before line 1951 (`; robz_cf_carr_once: one carriage roll per shell ...`)
```
(define "robz_cf_gun_red_small"
	{components "gun" break}
	{damage_report "gun" "<c(FFFF00)>Bullet Hit: Gun Damaged<c(FFFFFF)>"}
)
; robz_cf_carr_small: a bullet or AT rifle round went through the carriage of a small gun (props cannon_small: 20 to 50 mm guns, light howitzers, mortars)
; 2026-12-22 owner: "small cannons too resistant to very small AP". Real: sight, recoil gear, breech and laying gear sit behind 7 to 10 mm at most.
;   Chance per round that gets through [E]: AT rifle 0.3, heavy MG 0.15, rifle or MG AP 0.04; ball does nothing. The gun goes red (crew repairs it), never black.
;   Not for rocket launchers (robz_rl, own count of hits) and MG stands, light mortars (class g0, rgs_s0). Was: none
(define "robz_cf_carr_small"
	{if tagged "robz_rl"
		else tagged "rgs_s0"
		else tagged "cannon_small"
		{if work "gun" 1
			{if stuff "ptr" {if rand 0.3 ("robz_cf_gun_red_small")}
				else stuff "ptr20" {if rand 0.3 ("robz_cf_gun_red_small")}
				else stuff "hmgun" {if rand 0.15 ("robz_cf_gun_red_small")}
				else stuff "bullet15" {if rand 0.15 ("robz_cf_gun_red_small")}
				else stuff "ap" {if rand 0.04 ("robz_cf_gun_red_small")}
				else stuff "inc" {if rand 0.04 ("robz_cf_gun_red_small")}
			}
		}
	}
)
```

## Test [T]
Pak 36 without crew, side on, 60 m: Browning .50 AP, PTRD, .30 AP belt, .30 ball. Expected: red after about 7, 3 and 25 carriage hits, ball never.
Then more fire on the red gun: it must not go black. Repair: it must fire again. Repeat with an MG 42 stand and a Nebelwerfer 41: same as before.

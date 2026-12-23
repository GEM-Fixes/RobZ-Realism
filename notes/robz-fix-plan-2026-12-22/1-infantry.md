# Infantry: .50 cal, rifle grenadiers, limits on the ground

Part of [the fix plan of 2026-12-22](../robz-fix-plan-2026-12-22.md). **State: BUILT 2026-12-22, not run in the game** (N-916, N-912).
Different from the text below: all three limits on the ground are 100 (owner), not 40. The attack order (item 5) is engine work: as2 pull request 335.

Checked against the mod files and the as2 engine code. Nothing was changed, nothing was run in the game.
All paths start at `E:/RobZ Realism/robz realism mod 1.31.0/resource/`. Files are CRLF. Indents in the code blocks are tabs.
In human.inc work from the bottom of the file up (order below), so the line numbers stay right.

| item | verdict | edits |
|---|---|---|
| 1. .50 too weak against men | real | human.inc, 3 places |
| 2. .50 fired from the hands | real | human.inc, 3 places; 4 weapon files; 1 notes row |
| 3. entity manager limits | real, plus an order fault | AT rifles BUILT 2026-12-22; MGs and AT rockets below |
| 4. sandbags in the hands | real, 12 breeds | soldiers-inhands.tsv |
| 5. rifle grenade not preferred | partly real | soldiers-launcher-in-hand.tsv; the attack order needs the engine |
| 6. inventories cut off | real | BUILT 2026-12-22, by class (CHANGES.md) |

---

## Items 1 and 2: `set/interaction_entity/human.inc`, bottom to top

### A. After line 2283 (`{call "bleed_quiet_reset"}`, inside `{on fire "hand_right"`), insert (item 2)

```
		; ALERT robz_mount_only_fired (2026-12-22, notes/robz-script-alerts.md): a man fired a gun that needs a mount; jam_recheck should have switched the hand off
		{if tagged "mount_only" {con "ROBZ-ALERT robz_mount_only_fired: a soldier fired a mount-only gun from his hands, in human.inc on fire hand_right"}}
```

### B. Lines 2049-2053, in `{on "jam_recheck"` (item 2)

Old:
```
		{if tagged "jam_held"
			{weapon_work "hand_right" 0}
			else not tagged "hangfire"
			{weapon_work "hand_right" 1}
		}
```
New:
```
		{if tagged "jam_held"
			{weapon_work "hand_right" 0}
			else tagged "mount_only"	; mountonly 2026-12-22 (owner: "50 cal should be blocked from firing in a single soldiers hands"): was no such branch
			{weapon_work "hand_right" 0}
			else not tagged "hangfire"
			{weapon_work "hand_right" 1}
		}
```

### C. Before line 1926 (`{call "jam_cur"}`, in `{on "link_weapon"`), insert (item 2)

```
		; mountonly 2026-12-22 (owner: "50 cal should be blocked from firing in a single soldiers hands"): a gun tagged mount_only (.50 M2,
		;   AN/M2, DShK, 13.2 Hotchkiss) can be carried, not fired: jam_recheck below keeps hand_right off while it is in hand.
		;   Tripods and vehicles fire from their own weapon place and do not run this. Was: none.
		{if stuff "mount_only"
			{tags add "mount_only"}
			{damage_report "body" "<c(9e8af6)>needs a mount to fire"}
			else
			{tags remove "mount_only"}
		}
```

### D. Lines 728-731, end of the `foot1r` block (item 1). The same text stands at 699-702: go by line number

Old:
```
				{if stuff "hmgun"  		{if rand 0.15 {call "bleeding"}} {if rand 0.7 ("rand_damage2" dmg(125)) {call "bleed_minor"}}}
				{if stuff "bullet15"  	{if rand 0.20 {call "bleeding"}} {if rand 0.9 ("rand_damage2" dmg(200)) {call "bleed_minor"}}}
			}
		}
```
New:
```
				; hmgmen 2026-12-22 (owner: "50 cal needs to do more damage troops surviving up the 3 hits from it"): every hit counts.
				;   Was: hmgun bleeding 0.15, damage chance 0.7, dmg(125); bullet15 bleeding 0.20, damage chance 0.9, dmg(200)
				{if stuff "hmgun"  		{if rand 0.5 {call "bleeding"}} ("rand_damage2" dmg(200)) {call "bleed_minor"}}
				{if stuff "bullet15"  	{if rand 0.5 {call "bleeding"}} ("rand_damage2" dmg(250)) {call "bleed_minor"}}
			}
		}
		; hmgmen 2026-12-22 (owner: "50 cal needs to do more damage troops surviving up the 3 hits from it"): lower legs (foot2l,
		;   foot2r), the only volumes with no block above. Was: none, only the engine pierce of 75 HP x range curve counted there.
		{if volume "head" else volume "body" else volume "foot1l" else volume "foot1r" else
			{if not dead
				{if stuff "hmgun"  		{if rand 0.5 {call "bleeding"}} ("rand_damage2" dmg(125)) {call "bleed_minor"}}
				{if stuff "bullet15"  	{if rand 0.5 {call "bleeding"}} ("rand_damage2" dmg(150)) {call "bleed_minor"}}
			}
		}
```

### E. Lines 699-700, `foot1l` block (item 1)

Old:
```
				{if stuff "hmgun"  		{if rand 0.15 {call "bleeding"}} {if rand 0.7 ("rand_damage2" dmg(125)) {call "bleed_minor"}}}
				{if stuff "bullet15"  	{if rand 0.20 {call "bleeding"}} {if rand 0.9 ("rand_damage2" dmg(200)) {call "bleed_minor"}}}
```
New:
```
				; hmgmen 2026-12-22 (owner: "50 cal needs to do more damage troops surviving up the 3 hits from it"): every hit counts.
				;   Was: hmgun bleeding 0.15, damage chance 0.7, dmg(125); bullet15 bleeding 0.20, damage chance 0.9, dmg(200)
				{if stuff "hmgun"  		{if rand 0.5 {call "bleeding"}} ("rand_damage2" dmg(200)) {call "bleed_minor"}}
				{if stuff "bullet15"  	{if rand 0.5 {call "bleeding"}} ("rand_damage2" dmg(250)) {call "bleed_minor"}}
```

### F. Lines 659-671, `body` block (item 1). Corrected: the bleeding line stays

Old:
```
				{if stuff "hmgun"
					{spawn "blood_hit"}
					{if rand 0.9
						("rand_damage" args 110 125 150 175 200)
						else
						("rand_damage" args 75 90 100 110 125)
					}
					{if rand 0.3 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "bullet15"
					{spawn "blood_hit"}
					("health_damage" c(250))
				}
```
New:
```
				; hmgmen 2026-12-22 (owner: "50 cal needs to do more damage troops surviving up the 3 hits from it"): a torso hit by 12.7 to
				;   15 mm does 500, as the head row does: it kills men up to 500 HP in the open, 350 HP behind cover (x 0.7). The bleeding
				;   line is for the few breeds above that (health 400% to 600%). Was: hmgun 90 % rand_damage 110 125 150 175 200, else
				;   75 90 100 110 125, then the same bleeding line; bullet15 health_damage 250, no bleeding line
				{if stuff "hmgun"
					{spawn "blood_hit"}
					("health_damage" c(500))
					{if rand 0.3 {call "bleeding"} else {call "bleed_minor"}}
				}
				{if stuff "bullet15"
					{spawn "blood_hit"}
					("health_damage" c(500))
					{if rand 0.3 {call "bleeding"} else {call "bleed_minor"}}
				}
```

What this gives: a torso hit kills every normal and veteran man. An upper leg hit does 150 to 250, a lower leg hit 94 to 156,
plus the engine part (37 at 75 m), all x 0.7 behind cover. The few hero breeds with 400 to 600 % health can still live through one.
A bullet hits one zone only, so the new block never adds to another row. Helmets and vests are not zones of their own.

## Item 2: weapon files

`set/stuff/mgun/browning` line 2, `set/stuff/mgun/browning_an_m2` line 2, `set/stuff/mgun/dshk` line 2. Old:
```
	{tag "itemin2hands"}
```
New, in all three:
```
	{tag "itemin2hands mount_only"}	; 2026-12-22 owner: "50 cal should be blocked from firing in a single soldiers hands": human.inc link_weapon; was "itemin2hands"
```
`set/stuff/mgun/uber_browning`, insert after line 5 (`{from "pattern mgun"`):
```
	{tag "mount_only"}	; 2026-12-22 owner: "50 cal should be blocked from firing in a single soldiers hands": human.inc link_weapon; was none
```
browning_m2hb, hotchkiss_132 and 12,7mm_dshk take the tag from their base file: no edit.

`E:/RobZ Realism/notes/robz-script-alerts.md`, one row at the end of the table in section 6.1:
```
| robz_mount_only_fired | human.inc {on fire "hand_right"} | a man fired a .50 class gun from his hands | jam_recheck did not switch the hand off; check link_weapon | 1 test per shot | low |
```

Known limit: grenades are thrown through the same hand. A man whose last drawn gun is the .50 cannot throw a grenade until he
draws another gun. A jammed gun already behaves like that today.

Engine, AS64+ only, later: `eHolderHandRight::canHold` (src/game/inventory/eInventoryHolderHandRight.cpp:14) returns false for a
`mount_only` weapon, and `Actor::RateWeapon` (src/game/entity/eWeaponSelector.cpp:202) returns 0 for a human with one. Then the gun never
reaches the hand, the grenade limit is gone and the AI does not choose it. Check first that no crew step moves the gun through the hand.

---

## Item 3: `set/entitymanager.set`, machine guns and rocket launchers

The AT rifles are built (own group in front of "guns", limit 40). Left are the two limits. Do line 116 first.

Line 116 (rocketlauncher), old:
```
		{limit 15}
```
New:
```
		{limit 40}	; 2026-12-22 owner: "increase entity manage limits for machine guns, at rifles, and at rockets". Was: 15
```
Line 111 (mgun), old:
```
		{limit 20}
```
New:
```
		{limit 40}	; 2026-12-22 owner: "increase entity manage limits for machine guns, at rifles, and at rockets". Was: 20
```

---

## Item 4: sandbags in the hands

Apply all 12 rows of `soldiers-inhands.tsv` (`\t` there is one tab; keep the two tabs in front of
`{in_hands`). Every row was checked. An own expansion of all 1334 breeds finds the same 12 and no more.

| file in set/breed/mp/usa/ | line | old | new |
|---|---|---|---|
| usa_armor_rifle_grenadier.set | 18 | `{in_hands 4}` | `{in_hands 5}` |
| usa_engineer_grenadier.set | 18 | `{in_hands 4}` | `{in_hands 5}` |
| usa_rifle_grenadier.set | 18 | `{in_hands 4}` | `{in_hands 5}` |
| devil_brigade_grenadier.set | 18 | `{in_hands 5}` | `{in_hands 6}` |
| usa_devil_brigade_grenadier.set | 19 | `{in_hands 5}` | `{in_hands 6}` |
| usa_elite_101st_para_grenadier.set | 17 | `{in_hands 3}` | `{in_hands 4}` |
| usa_elite_grenadier.set | 17 | `{in_hands 3}` | `{in_hands 4}` |
| usa_marine_grenadier.set | 18 | `{in_hands 3}` | `{in_hands 4}` |
| usa_paramarine_grenadier.set | 18 | `{in_hands 3}` | `{in_hands 4}` |
| usa_raidergren.set | 18 | `{in_hands 3}` | `{in_hands 4}` |
| usa_ranger_grenadier.set | 17 | `{in_hands 3}` | `{in_hands 4}` |
| usa_ranger_sniper.set | 19 | `{in_hands 4}` | `{in_hands 5}` |

`set/breed/breed_kit.inc`, insert after line 343 (above `(define "rifle_garand"`):
```
; 2026-12-22 a new item line in this macro moves every {in_hands N} behind it: add new lines, then correct the breeds
```

## Item 5: rifle grenade not preferred

When he picks a target himself, the grenade already wins over the bullet in range, so `ammo.set` stays as it is. Apply the 3 rows of
`soldiers-launcher-in-hand.tsv` (checked):

| file in set/breed/mp/ | line | old | new | in hand then |
|---|---|---|---|---|
| ger/ger_volksgren_grenadier.set | 16 | `{in_hands 0}` | `{in_hands 4}` | k98_gewehrgranat |
| ger_ss/ss_grenadier_rifle_grenadier3.set | 19 | `{in_hands 0}` | `{in_hands 4}` | k98_gewehrgranat |
| jap/rifle_grenadier_he.set | 21 | `{in_hands 0}` | `{in_hands 3}` | type99rifle_he |

Still open after that: on a direct attack order the engine keeps the gun in his hand if it can hit
(`eWeaponSelector::SelectLoosely`, src/game/entity/eWeaponSelector.cpp:73-88). Data cannot change this.
Engine proposal, corrected: do not simply remove the early return at line 81-83. Then every rifleman on an attack order would also
throw hand grenades at men in cover and at cars, because those rank above bullets. Instead, after the held gun was weighed, set `m_0f = true` (this skips
thrown items), run `ConsiderInventory()`, set `m_0f` back, and return if `m_best` is set. Enhanced only, behind a rule flag, same setting
for all players. It would also make bazooka and Panzerfaust men draw the launcher when it ranks higher.

---

## Notes to update in the same change

- `E:/RobZ Realism/BALANCE.md`: items 1 and 3; also its row at line 4177 (bullet15, "flat 250") becomes 500.
- `CHANGES.md`: items 1 to 5. `notes/robz-open-items.md`: the game tests below.

## Game tests

1. M2HB at 75 m against basic and level 7 men, open and behind sandbags: one torso hit kills.
2. Take the .50 from a Sherman into a man's hands: text shows, no shot. Draw his rifle: it fires. Tripod, DShK stand and roof gun: all fire.
   No `robz_mount_only_fired` in game.log.
3. Drop 30 PTRD, 30 bazookas, 30 MG 42: all still there after 30 s.
4. Buy the USA rifle grenadiers and rangers: launcher rifle and scoped Springfield in hand.

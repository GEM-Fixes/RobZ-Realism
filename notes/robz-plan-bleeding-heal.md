# RobZ Realism 1.31.0: bleeding soldiers that never start healing

Report : "they sometimes do not start healing and just bleed out" (owner)
Scope  : read-only study of mod data, vanilla data and AS64 engine source. No game run.
Tags   : [V] read in data or code   [I] inferred   [T] needs a game run
Paths  : H   = E:\RobZ Realism\robz realism mod 1.31.0\resource\set\interaction_entity\human.inc
         HS  = game/entity/eHumanState.cpp (engine, under C:\dev\as64\src)
         Earlier study of the bleed loop itself: E:\arsenal-tmp\fixplan\bleeding.md

---------------------------------------------------------------------------------------------------

## A. Who starts the healing, and when

### A.1 Three ways a heal order (Order::eHeal) is made [V]

| Way                         | Code                                                    | Conditions                                                                 |
|-----------------------------|---------------------------------------------------------|----------------------------------------------------------------------------|
| Player Heal button          | e_heal::IsUnitAble / OnSelect game/interface/eActions.cpp:2137-2178 | free soldier (alive, not senseless, not seated in a vehicle: eActorFSM.cpp:67-83), health < 95 %, carries an item tagged `bandage`. With a group: if anyone is < 75 %, only those get the order, men at 75-95 % are skipped |
| Bandage dragged onto the man | game/inventory/eInventoryOperationsStd.cpp:324-329     | any health; heal order then ends at once if health > 99 % (eRepair.cpp:411) |
| **Automatic self-heal (brain)** | eHumanState::CheckHealing HS:1898-1909, CheckHealingInCover HS:1916-1976, StartHealing HS:1892-1896 | see A.2                                                         |

### A.2 Automatic self-heal: it exists, with these gates [V unless tagged]

| Gate                                  | Code                               | Meaning                                                              |
|---------------------------------------|------------------------------------|----------------------------------------------------------------------|
| checked every 1-2 s; 3-5 s after a cut heal | HS:1902-1903, 1920-1921, 1986-1987 | random step                                                          |
| health < 70 %                         | IsBadlyHurt HS:1882-1885           | fixed in code, no data key                                           |
| has an item tagged `bandage`          | HasBandage HS:1887-1890            | inventory tag `bandage` (eInventoryManager.cpp:345)                  |
| **not "pinned" = not selected**       | eBrain::IsPinned game/entity/eActorBrain.cpp:111-113 | `mode == MODE_USER && IsSelected()`: a player's man who is selected never self-heals |
| not hurt by an enemy in the last 5 s  | HadRecentSighting HS:1978-1980 -> eSensor::SecondsSinceSighting eSensor.cpp:1110-1115; the time is set only when an actor damages him (eSensor.cpp:413-419) | bleed ticks have no attacker, so they do not reset it [I] |
| brain is idle: no orders queued       | eBrain think game/entity/eActorBrain.cpp:509-532 (`Decide` only when `m_orders` empty, no hold, no wait) | a man on a move, attack, hold-manual or any running order never self-heals |
| in a state that asks                  | eCoverIdle HS:109-113, eOutdoorsIdle HS:1468-1471 (CheckHealing); eCoverBattle HS:142-145, eOutdoorsBattle HS:717-720 (CheckHealingInCover) | eOutdoorsFindEnemy HS:1075 and boarded states do not ask |
| in battle: wall between him and enemy, or no threat in reach | HS:1925-1972               | otherwise 30 % chance he moves to a cover within 7 m first (HS:1946-1966), else no heal |
| heal cut when hurt again              | HS:202-207, 648-653 (`m_returning && HadRecentSighting` -> StopHealing HS:1982-1990) | |
| player or AI                          | same code for both; only "pinned" and "IsAutonomous" look at the mode | [V] code, [I] that player men run these states |
| SP or MP                              | no difference in code                                       | [V] |

No data key tunes any of this (thresholds are literals) [V].

### A.3 Does the engine know about `human_bleeding`?

No. The tag is mod-only (H:365-651); no engine heal rule reads tags [V: A.1/A.2 code]. The
engine's own tag `bleeding` is only for knocked-out heroes (eActorVitality.cpp:302) [V].

The only link is the event "start_healing": eHeal sends it to a player-controlled man on the
first quant his health really rises, once per heal order (game/entity/eRepair.cpp:459-497); the
mod then removes the tag 5 s later (H:1974-1981) [V]. A heal cut before health rises (weapon not
yet put away, eRepair.cpp:433-458) never sends it [V].

### A.4 Health while a man bleeds

Tick = 10 HP / 5 s (H:631-637), regen 0.25 HP/s (mod properties/human.ext `{inc 0.25}`), so about
-8.75 HP per tick, -1.75 HP/s [V data, I arithmetic].

| Health    | Heal button | Group Heal                  | Self-heal                      | Time left at -1.75/s |
|-----------|-------------|-----------------------------|--------------------------------|----------------------|
| >= 95 %   | refused     | refused                     | no                             | ~55 s                |
| 75-95 %   | yes         | skipped if a mate is < 75 % | no                             | 43-54 s              |
| 70-75 %   | yes         | yes                         | no                             | ~40 s                |
| < 70 %    | yes         | yes                         | only if all A.2 gates pass     | <= 40 s              |

A typical body hit leaves 50-85 % (H:358-537 damage tables) [I], so self-heal is possible at
once or after 1-2 ticks, but only while unselected, idle and not being shot.

---------------------------------------------------------------------------------------------------

## B. Paths to "never heals and bleeds out", ranked

| # | Path                                                                                   | Code                                   | Sign for the player                              | How often (judgment) |
|---|----------------------------------------------------------------------------------------|----------------------------------------|--------------------------------------------------|----------------------|
| 1 | Man is selected: self-heal is off for selected player units                           | eActorBrain.cpp:111-113, HS:1904,1922  | red "bleeding" line in the message log only      | very often: players keep the squad selected in a fight |
| 2 | Man has an order running (move, attack, hold-manual, gun crew task)                    | eActorBrain.cpp:509-532                | same                                             | often |
| 3 | Shot at again within 5 s, or enemy in reach and no wall cover: self-heal skipped or cut | HS:1904, 1922-1972, 202-207           | same                                             | often in a firefight; 40 s of bleeding is shorter than most firefights |
| 4 | Above 70 %: no self-heal yet; vanilla wounds wait, bleeding does not                   | HS:1882-1885                           | same                                             | every bleed above 70 %; adds ~10-15 s, then 1-3 decide |
| 5 | No bandage: 111 of 1189 MP breeds carry none (sappers, tankmen and tank commanders, officers, flamers, AP/AT miners, kamikaze, some AT riflemen); the rest carry 2-7 (540 x3, 487 x5) | grep of set\breed\mp\**\*.set; e.g. eng/eng_saper.set:9-16 | Heal button not offered for him; nothing else | sometimes; each heal uses 1-3 bandages (30 % each, repeats to > 85 %, eRepair.cpp:426-466), so a man hit 2-3 times runs out |
| 6 | Group Heal skips men at 75-95 % when a mate is < 75 %                                  | eActions.cpp:2160-2172                 | none: the button "worked"                        | sometimes, when players heal a whole squad |
| 7 | Heal refused at >= 95 % (blast bleed rolls with tiny damage, H:648-652)                 | eActions.cpp:2143, eRepair.cpp:411     | Heal button greyed for him                       | rare; health falls under 95 % after one tick |
| 8 | New bleed roll after a bandage: man is now > 85 % (heal stops at > 85 %, eRepair.cpp:462), so no self-heal until under 70 % (~15-20 s) and the gates again | H:365-590 re-add the tag | same message line                          | sometimes in long fights |
| 9 | Heal cut before health rises (new order, hit again): "start_healing" never sent        | eRepair.cpp:433-497; HS:202-207        | none                                             | sometimes; a cut after health rises still stops bleeding (the 5 s delay at H:1977 is not cancelled) |
| 10 | Knocked-out hero (senseless): cannot take Heal (eActorFSM.cpp:73-75), loop keeps running (H:632 checks only `dead`) | | knocked-out icon                                 | rare (heroes only) |
| - | Vehicle: not a path. The tick re-checks `linked "vehicle"` and drops the tag (H:630, 641); cannons carry prop "vehicle" (entity/-vehicle/cannon/155gpf/155gpf.def:3) [V data, I that props = tags]. Getting out does not bring bleeding back. Boarding cures bleeding (exploit) | | | |
| - | Timer restart (bleeding.md cause 2) only delays ticks; it does not block healing | | | |

Most likely together: in a firefight the bleeding man is selected and/or under orders and/or
being shot, so the engine never self-heals him, and the only sign is a red line in the message
log every 5 s. Vanilla had no damage over time, so the same gates never killed anyone [I].

---------------------------------------------------------------------------------------------------

## C. Mod-side plan, in order

All in H. Script facts used: actions and conditions available are listed by
`REGISTER_INTERACTION` / `REGISTER_CONDITION` in game/interaction/*.cpp [V]. There is **no**
action that gives a heal order or uses an inventory item, **no** health condition, **no**
"selected" or "has item" condition [V]. `drop_orders` exists (eIA_Actor.cpp:850-859); `con` writes
a console line (eIA_Generic.cpp:224-231); `damage_report` shows only to the owner's side
(eIA_Actor.cpp:986-991); `kill_delay "name"` removes a named delay (eInteractionEntity.cpp:97-111).

### C1. Make bleeding visible and countable (do first)

Replace `{on "bleeding"}` H:628-647 with a start handler and a tick handler (as in bleeding.md F1),
plus a marker and console lines:

```
	{on "bleeding"
		{if user_control
			{if not linked "vehicle"
				{if not tagged "human_bleed_loop"
					{tags add "human_bleed_loop"}
					{view start "marker_bleeding"}
					{damage_report "body" "<c(dd0000)>bleeding - bandage him"}
					{talk "injuring"}
					{con "robz_bleed start"}
					{call "bleed_tick"}
				}
				else
				{call "bleed_end"}
			}
			else
			{call "bleed_end"}
		}
	}
	{on "bleed_tick"
		{delay 5
			{if not dead
				{if tagged "human_bleeding"
					{if not linked "vehicle"
						("health_damage" c(10))
						{damage_report "body" "<c(dd0000)>bleeding"}
						{con "robz_bleed tick"}
						{call "bleed_tick"}
						else
						{call "bleed_end"}
					}
					else
					{call "bleed_end"}
				}
				else
				{con "robz_bleed died"}
				{call "bleed_end"}
			}
		}
	}
	{on "bleed_end"
		{tags remove "human_bleeding"}
		{tags remove "human_bleed_loop"}
		{view pause "marker_bleeding"}
		{kill_delay "bleed_cap"}
	}
```

(The `{if not dead ... else ...}` branch: make "died" fire on the dead branch; check the
`else` placement against the parser with `node tools/check` / ialint before shipping [T].)

Marker: add in `{on spawn}` next to H:17-21 `{add_view "marker_ammo_out" "marker_bleeding" "head"}`
(reuses an existing marker look) or a new marker fx [T: the view must exist and show over the head].

- Balance: none (drain unchanged).
- MP: data only; tags, views and rand are sim state, damage_report and con are local display
  [I]. Same files for all players, as always.
- Count: `con` lines should reach game.log or the console log [T]; count `start` against `died`.

### C2. Any heal that starts stops the bleeding at once

H:1974-1981 -> `{on "start_healing" {view start "marker_healing"} {if tagged "human_bleeding" {con "robz_bleed bandaged"} {call "bleed_end"}}}`
- Fixes path 9 partly (no 5 s window) and makes the stop visible.
- Balance: one tick less per bandage (about -10 HP less loss).

### C3. Make a bleeding man able to take Heal at any time

Add `("health_damage" c(6))` in the start block of C1. A man at >= 95 % drops under 95 % at once
(path 7). Group-Heal skipping (path 6) and the 70 % / selected self-heal gates (paths 1-4) cannot
be changed by data [V A.2]. Tell players: select the bleeding man alone and press Heal.
- Balance: +6 HP at bleed start.

### C4. Script self-help (choose one; there is no script way to make him use a bandage)

**C4a "pressure" (recommended if the owner wants no-order healing):** bleeding stops by itself when
the man is not being hit and lies still, without using a bandage or giving back health.

In `{on bullet_hit}` (H:176) and `{on blast_hit overload}` (H:648) add at the top:
```
		{tags add "human_under_fire"}
		{delay 6 "under_fire_clear" {tags remove "human_under_fire"}}
```
(each hit restarts this one named delay, eInteractionEntity.cpp:57-79 - here the restart rule is
what we want). In `bleed_tick`, before the damage line:
```
						{if not tagged "human_under_fire"
							{if lying
								{if not velocity 0.1
									{con "robz_bleed pressure"}
									{call "bleed_end"}
								}
							}
						}
```
- Does not interrupt anything: no order is dropped, the man keeps fighting or moving.
- Balance: prone and unshot men survive; men under fire still need a bandage.
- AI men: not affected (they never bleed, H:629/645).

**C4b `drop_orders` (not recommended):** dropping orders makes the brain idle so the engine
self-heal can run, but only if he is also unselected, < 70 % and not shot (A.2); it cancels the
player's orders mid-fight and can get him killed.

### C5. Last-resort rule (owner's choice)

No health condition exists, so a health floor is not possible in script [V]. A time cap is:
in the C1 start block add
```
					{delay 40 "bleed_cap" {con "robz_bleed cap"} {call "bleed_end"}}
```
40 s = 8 ticks, at most ~70 HP net loss. 20 s = 4 ticks = ~35 HP. `bleed_end` kills the cap so a
later bleed starts a fresh one.
- Balance: from 100 % a man can no longer bleed out alone (40 s cap); from 60 % he still can.
  Choose N with the BALANCE.md bleed-out target.
- MP: deterministic.

### C6. Optional: give bandages to breeds with none

Sappers, tankmen, officers, flamers, miners (111 breeds, path 5): add `{item "bandage" 2}` to their
inventory blocks. Balance: crews and specialists survive bleeding; log it in BALANCE.md.

---------------------------------------------------------------------------------------------------

## D. Engine-side plan (what data cannot do)

| # | Where (C:\dev\as64\src)                                  | Change                                                                                   | Lockstep risk |
|---|----------------------------------------------------------|------------------------------------------------------------------------------------------|---------------|
| D1 | eHumanState::CheckHealing HS:1898-1909 and CheckHealingInCover HS:1916-1976 | read a tag name from data (new human.ext key or console var, e.g. `NeedBandageTag "human_bleeding"`); a man with that tag: skip `IsBadlyHurt`, skip `IsPinned` when he has no order, use a shorter `HadRecentSighting` (e.g. 2 s) or allow in any cover | brain runs in the sim on every machine; tags and inventory are sim state; `IsPinned` already uses selection today, so no new input [I]; replay-test a match |
| D2 | eActorBrain.cpp:509-532                                   | let a tagged man with only a standing order (hold, idle aim) still run CheckHealing     | medium: changes order flow; same determinism note |
| D3 | e_heal::IsUnitAble / OnSelect eActions.cpp:2137-2178      | tagged men: allowed at any health, never skipped by the < 75 % rule                     | UI side; check that the heal order reaches the other clients as a command before changing [I]; low |
| D4 | eHeal::Work eRepair.cpp:411                               | do not end at > 99 % for a tagged man (so dragging a bandage always fires "start_healing") | low |
| D5 | new interaction action `heal_order` near eIA_Actor.cpp:1330 | `actor->AddOrder(MakeHealOrder(), timing)` so a script can start a real bandage        | sim-side, deterministic [I]; low |
| D6 | new conditions `health_below <ratio>` and `has_item "<tag>"` in eIA_If.cpp | lets the mod script a health floor and a bandage check                                | none (read-only) |

Do not set the engine tag `bleeding` from the mod: kill events are skipped for men carrying it
(eActorVitality.cpp:314-316) and pick-up allows looting a living man (eActions.cpp:213) [V].

---------------------------------------------------------------------------------------------------

## E. Tests in the game

| # | Setup                                                              | Look for                                                                   | Tag |
|---|--------------------------------------------------------------------|----------------------------------------------------------------------------|-----|
| 1 | 1.31.0 as is: own rifle squad, enemy MG, keep the squad selected   | bleeding men never bandage; red line every 5 s; time to death ~40-55 s     | [T] |
| 2 | same, deselect, no orders, move enemy out of sight                 | men under 70 % with bandages self-heal within 2-3 s after 5 s without hits | [T] |
| 3 | sapper / tankman bleeding                                          | Heal not offered; bleeds out                                               | [T] |
| 4 | group Heal with one man at 60 %, a bleeder at 85 %                 | the 85 % bleeder gets no order                                             | [T] |
| 5 | after C1-C2: count `robz_bleed start/bandaged/pressure/cap/died` in the log | every start ends in one of them; marker shows and hides                    | [T] |
| 6 | after C4a: bleeder goes prone, not hit for 6 s                     | `pressure` line, marker off, no more ticks                                 | [T] |
| 7 | MP 1v1 with C1-C5, replay played back                              | no out-of-sync; replay shows the same deaths                               | [T] |
| 8 | game.log after each run                                            | no `unknown action/condition`, no view errors for `marker_bleeding`        | [T] |

---------------------------------------------------------------------------------------------------

## F. Questions for the owner (max 3)

1. Should a bleeding man stop bleeding without an order? Options: (a) no, player must press Heal
   (do C1-C3 only), (b) yes when prone and not hit (C4a), (c) engine change so he really bandages
   himself (D1).
2. Should bleeding ever stop on its own? Options: (a) never, (b) after N ticks (C5; say N),
   (c) only with C4a.
3. Should sappers, tankmen, officers, flamers and miners carry bandages (C6)? Options: yes 2 /
   yes 1 / no.

Not determined: whether `con` lines reach game.log [T]; whether a reused marker view shows over the
head [T]; whether player men always run the eCoverIdle/eOutdoorsIdle states [I]; real time from
Heal to "start_healing" [T].

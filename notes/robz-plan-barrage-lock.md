# RobZ Realism 1.31.0: units locked in barrage mode, mechanism and fix plan

Report : "Units getting locked into the barrage mode while firing and cant be made to do other stuff or cancel the barrage"
Scope  : read-only study of the mod data (E:\RobZ Realism\robz realism mod 1.31.0\resource) and the AS64 engine source (C:\dev\as64\src)
Date   : 2026-11-28. Nothing was run in the game.
Tags   : [V] read in the data or code, [I] inferred, [T] needs a game run

Paths below are short:
- `mod:`  = `E:\RobZ Realism\robz realism mod 1.31.0\resource\`
- `src:`  = `C:\dev\as64\src\`
- `van:`  = vanilla `gamelogic.pak` in `F:\SteamLibrary\steamapps\common\Men of War Assault Squad 2\resource`


## 1. Mechanism

### 1a. Which "barrage mode" exists

| Kind                                  | Where                                                                                       | Can it lock a unit |
|---------------------------------------|---------------------------------------------------------------------------------------------|--------------------|
| Direct / indirect fire switch (script)| button `mod:interface/action/gun_mode.set:1-13`, panel slot `mod:set/panel_control/right_main.set` `{gun_mode {position 2 0}}`, handler `mod:set/interaction_entity/vehicle.inc:428-507` | yes, see 2 |
| Engine salvo of a howitzer weapon     | `{burst {min N} {noaiming}}` in the weapon file or howitzer preset                          | yes, main cause    |
| Off-map call-in                       | `{spawn "mortar_barrage"}` / `"mortar_barrage_60"`, `mod:set/interaction_entity/explosive.inc:530`, `:630` | no unit is held [I] |

### 1b. The mode switch (script) [V]

- Def props pick the script: `"gun_mode_change"` (cannons, e.g. `mod:entity/-vehicle/cannon/m37/m43.def:3`) or `"gun_mode_change_art"` (SP howitzers, e.g. `mod:entity/-vehicle/tank_medium/m7/m7.def:5`). 92 defs under `entity/-vehicle` carry one of them.
- Spawn handlers `mod:set/interaction_entity/vehicle.inc:1449-1478` and `:1480-1510` enable `gun` or `gun1_2` by the variable `gun_mode` and add the tag `gun_mode_unit` / `gun_mode_unit_art`.
- Button press, `vehicle.inc:428-507`: if `gun_reloading` is tagged it only says "Can't change while reloading" (`:460`, `:499`). Otherwise both places go off (`weapon_work 0`), `gun_mode` flips, tag `gun_changing`, and after `{delay 5}` the new place is switched on (`:443-457`, `:482-496`).
- Two layouts:
  - cannon (m43): `gun` = direct, `gun1_2` = barrage weapon `76mm_m43_2` with `{StationaryFiring}` (`m43.def:47-55`).
  - SP howitzer (m7): `gun` = howitzer `105mm_m2a1` with `{StationaryFiring}`, `gun1_2` = direct (`m7.def:170-184`); the chassis has `{DisableMoveWhileFiring}` (`m7.def:222`).
- Counts: 105 defs have `StationaryFiring`, 58 have `DisableMoveWhileFiring` (grep of `mod:entity/-vehicle`, *.def).

### 1c. The salvo (engine) [V]

The barrage and howitzer weapons fire a fixed salvo:

| Weapon or preset (mod)                        | Burst | Gap between shots (recoveryTime) | Salvo length (burst-1) x gap |
|-----------------------------------------------|-------|----------------------------------|------------------------------|
| `range_small_howitzer` (`mod:set/stuff/gun/.presets:1645`)  | 6 | 8 s  | 40 s |
| `range_medium_howitzer` (`.presets:1681-1691`)              | 4 | 12 s | 36 s |
| `range_heavy_howitzer` (`.presets:1751-1759`)               | 3 | 20 s | 40 s |
| `range_heavy_howitzer_us_vet` (`.presets:1813-1821`)        | 3 | 23 s | 46 s |
| `76mm_m43_2` (`mod:set/stuff/gun/76mm_m43_2:6-8`)           | 6 | 7 s  | 35 s |
| 20 `_2` gun files: 14 x min 6, 3 x min 3, 2 x min 4, 1 x min 1 | | | |
| rockets (`set/stuff/reactive`, e.g. bm8 24 x 0.15 s)        | 3-24 | 0.15-0.5 s | under 12 s |
| vanilla `range_medium_howitzer` (`van:set/stuff/gun/.presets`) | 6 | 4.5 s | 22.5 s |

How the engine runs the salvo:
1. Trigger press sets `m_burstLeft = m_burstMin` (`src:game/entity/eWeaponShooterBullet.cpp:84-89`).
2. A release (`SetTrigger(false)`) is honoured only when `m_burstLeft == 0` (`eWeaponShooterBullet.cpp:66-69`). While shots are left, the release call goes on and fires the next shot when ready, even with no target (`:91-96`, `m_burstLeft != 0 || target`).
3. The base release is also refused while the ammo reloads (`src:game/entity/eWeaponShooter.cpp:90-95`).
4. The burst ends only by its last shot (`eWeaponShooterBullet.cpp:212-217`) or an empty magazine on a vehicle (`:224-230`).
5. A stop or a new order clears the target: `eWeapon::StopAiming` -> `SetTrigger(false)` (`src:game/entity/eWeapon.cpp:235-249`), which step 2 ignores.

What the held trigger does to the unit [V]:
- `eWeaponry::Update` sets `m_stateLocked` while any enabled (`IsAimable`) weapon whose place has `StationaryFiring` has its trigger held (`src:game/entity/eActorWeaponry.cpp:396-404`; `IsAimable` needs the place enabled, `src:game/entity/eWeapon.cpp:150-152`).
- Locked plus a chassis with `DisableMoveWhileFiring` or `Driver` (`src:game/entity/eChassis.cpp:385-391`): `CanAcceptManualCommand` is false (`eChassis.cpp:180-187`) and a move order **fails at once** and is dropped, not queued (`src:game/entity/eOrderMovement.cpp:670-672` eMoveTask::Start, `:216`, `:712`).
- Locked cannon: `CanSwitchMode` is false (`src:game/entity/eCannonExtender.cpp:414-416`), so the move/fire mode order fails (`eCannonExtender.cpp:656-672`), the mode buttons are not offered (`src:game/control/eGC_Selection.cpp:79-82`), and no crew can board (`src:game/entity/eChassisTrack.cpp:233-239`).
- Locked: no weapon of the unit aims again (`src:game/entity/eWeaponAimer.cpp:74`).
- A new attack order fails while a noaiming weapon is still in its burst (`src:game/entity/eOrderItem.cpp:743-745`, `eAttack::IsFiring` `:757-766`).

What the player can do during a salvo: nothing that moves, aims again or switches cannon mode. The orders fail at once and are dropped, so the player has to give them again after the salvo [V code, T in game]. The mod's `gun_mode` button does still work for most units, see 2, path P3.


## 2. Lock paths, ranked

| # | Path | Evidence | Does stop/move reach the unit | Length |
|---|------|----------|-------------------------------|--------|
| P1 | **Engine salvo cannot be cancelled.** The trigger stays held until the last burst shot. StationaryFiring then locks move, mode switch and aim. RobZ salvos last 35-46 s against 22.5 s in vanilla (gaps of 7-23 s instead of 4.5 s). | 1c, all [V] code and data | The order arrives, but the release is ignored (`eWeaponShooterBullet.cpp:66`). Move and mode orders fail at once (`eOrderMovement.cpp:670`, `eCannonExtender.cpp:672`). | to the end of the salvo, then free [V]. Under an attack-ground order a new salvo starts after each reload [I] |
| P2 | **Salvo stuck after losing the gunner.** `FireShot` returns before counting the shot when `ReserveGunner()` fails or `m_halted` is set (`eWeaponShooterBullet.cpp:184-189`). `m_burstLeft` stays above 0 and the trigger stays held, so the unit stays locked until a gunner sits in the seat again. The m43 barrage gun uses the gunner as charger too (`m43.def:53`). | [V] code; that crew loss mid-salvo causes it in play is [I] | No: the release is ignored as in P1 | until a gunner is back, possibly for good [T] |
| P3 | **Script blocks the mod's own way out.** `weapon_work 0` takes the place out of `IsAimable`, which ends the lock at once (`eActorWeaponry.cpp:399`). The `gun_mode` button does that, but it is refused while `gun_reloading` is tagged (`vehicle.inc:431`, `:470`). The tag is set for 55-180 s after every shot on morser18, m115, bl72 (`mod:set/interaction_entity/cannon.inc:1118-1126`), 203b4, 280br5 (`mod:set/interaction_entity/tank.inc:3791-3800`) and sturmtiger (`tank.inc:3853-3866`, 180 s), via `gun_mode_reloadtimer` (`vehicle.inc:29-42`). | [V] | Button says "Can't change while reloading" | 55-180 s after each shot [V] |
| P4 | **Paused salvo comes back.** `weapon_work 0` only pauses the salvo. `m_burstLeft` stays, and when the place is switched on again the rest of the salvo fires with no target, at the stale point (`eWeaponShooterBullet.cpp:72-96`; `eTarget::Clear` keeps `m_position`, `src:game/entity/eTarget.cpp:100-104`). After a mode switch back, or after crew shock (`tank.inc:335-372`, `:543-567`, `:1386-1409`), the unit goes on firing and locks again. | [V] code, [I] effect | No | the rest of the salvo [T] |
| P5 | **Shock restore sets the wrong mode.** `mod:set/interaction_entity/tank/general_scripts_defines.inc:341` reads `{if "gun_mode_unit"` (a variable that never exists; it is a tag), so after `crew_shock` it always switches on `gun`. On an `_art` SP gun with `gun_mode` 1 that is the howitzer (StationaryFiring) while the player chose direct. Seen as "stuck in barrage". | [V] data, which units use `crew_shock` not checked | Button flips again and fixes it | until the next press [I] |
| P6 | **Stale out-of-range point.** With noaiming, a release during a salvo returns early when the stale target point is beyond max range (`eWeaponShooterBullet.cpp:72-80`). No shot is fired and no shot is counted, so the trigger is held for good until a new in-range target is given. | [V] code, rare [I] | No | until a new attack order [T] |

Not causes (checked):
- Elevation the gun cannot reach does not hold the trigger. Noaiming fires without the aim being reached (`eWeaponShooterBullet.cpp:92`) [V].
- The 5 s `gun_changing` delay always ends and switches a place on if `gun` works (`vehicle.inc:444-457`) [V]. A gun broken during those 5 s leaves both places off until repair; `on repair` restores them (`vehicle.inc:1462-1471`) [V].


## 3. Mod-side fixes (in order of preference)

| Fix | Change | Removes | Side effects | Check in game |
|-----|--------|---------|--------------|---------------|
| F1 shorter salvo | In `mod:set/stuff/gun/.presets` set `{burst {min 1} {noaiming}}` at `:1653`, `:1689`, `:1724`, `:1759`, `:1821`, and in the 20 `set/stuff/gun/*_2` files that have a burst. Use `{min 0}` (engine default, `src:game/entity/eStuffWeaponBullet.cpp:179`) to make a stop act at once. | P1, P2, P4, P6 mostly. With min 1 a stop still lets one more shot go after the current gap (up to 7-23 s). With min 0, nothing more. | The salvo is no longer forced. The AI and auto-fire re-check after each shot, so they may fire less [I]. An attack-ground order still fires on while it lasts [I]. Fire rate is unchanged. MP: data only, everyone needs the same files; no lockstep risk beyond that [I]. Balance note goes in BALANCE.md. | M7 and m43: attack ground, then Stop and Move after shot 1. The unit should move at once (min 0) or after the next shot (min 1). Read game.log. [T] |
| F1b shorter gaps (keeps salvos) | Lower the `recoveryTime` in a salvo to vanilla-like 4.5-5 s and keep the reload length in `rechargeTime`. | Shortens P1 to about 15-25 s | Changes the RobZ rate of fire within a salvo. That is balance; ask the owner | time Stop to Move [T] |
| F2 let the button cancel | Drop `{if not tagged "gun_reloading"` (`vehicle.inc:431`, `:470`), or let a cancel go through while reloading. Or add a "cease fire" button: `{weapon_work "gun" 0}{weapon_work "gun1_2" 0}`, then re-enable after the delay. | P3. It ends the lock at once because a disabled place is not checked (`eActorWeaponry.cpp:399`) | The shots left in the salvo still come back when the place is switched on again (P4). Combine with F1. Units with the reload timer could then dodge the 55-180 s switch penalty, which is balance. | switch during a salvo; the unit should move [T] |
| F3 fix the shock restore | `general_scripts_defines.inc:341` `{if "gun_mode_unit"` -> `{if tagged "gun_mode_unit"`, and add the `else tagged "gun_mode_unit_art"` branch as in `tank.inc:352-369` | P5 | none [I] | shock an M7 in direct mode; it should stay direct [T] |
| F4 no stationary lock | Remove `{StationaryFiring}` from the barrage places (and `{DisableMoveWhileFiring}` on SP guns) | the move and mode lock of P1 | The gun fires while moving or limbering. Realism loss. In move mode the gunner seat is off, so the salvo pauses as in P2/P4 and fires late [I]. Not recommended. | [T] |

F1 is the fix to do first. It is one line per preset and per `_2` file, and data only. It removes the engine salvo, which is the root of P1, P2, P4 and P6. Use `{min 0}` if the owner wants Stop to act at once.


## 4. Engine-side suggestions (only if the mod fix is not wanted)

| Where | Change | Risk |
|-------|--------|------|
| `src:game/entity/eWeapon.cpp:235-249` `eWeapon::StopAiming(release)` | On a player order (release), also set `m_shooter->m_burstLeft = 0` before `SetTrigger(false)`, so a stop ends the salvo | Simulation code: every peer must run the same build or it desyncs. Low otherwise; AI salvos end earlier when the AI drops a target [I] |
| `src:game/entity/eWeaponShooterBullet.cpp:184-189` `FireShot` | When `ReserveGunner()` fails, end the burst (`m_burstLeft = 0; eShooter::SetTrigger(false)`) | Same lockstep rule. Fixes P2 |
| `src:game/entity/eWeaponShooterBullet.cpp:72-80` | Skip the range check when the target is `TYPE_NONE` and finish or drop the burst | Same. Fixes P6 |
| `src:game/entity/eActorWeaponry.cpp:396-404` | Lock only while the shooter is actually firing (`m_firing`) or in the gap of a burst that has a target, not while the trigger is held through a reload | Changes when guns may move; same build needed |
| `src:game/entity/eOrderMovement.cpp:670` | Make a refused move wait (RESULT_RUNNING) instead of fail, so the order runs when the salvo ends | UI and AI change; same build needed |

All of these are simulation changes. AS64 peers must run the same exe, and they cannot play with AS2 peers on a different engine [I].


## 5. Open questions for the owner

1. Which units lock? Towed guns (m43, sfh18, ...), SP howitzers (M7), rocket launchers? Rockets have salvos under 12 s, so a lock there points to another cause.
2. How long does it last? Does the unit come free after about 35-45 s (P1), or never (P2/P6)? Did a crew member die or bail during the salvo?
3. What did they press: Stop, a move order, the direct/indirect button (did it say "Can't change while reloading"?), or a new attack order?
4. Single player or multiplayer? MP uses the howitzer `Special` aim mode (`.presets:1702-1709`).
5. For F1: keep forced salvos (F1b) or single shots (F1, min 0 or 1)?
6. Not determined here: whether attack ground on a howitzer starts a new salvo after each reload on its own [I], and whether vanilla AS2 howitzer places also carry `StationaryFiring` (the vanilla def was not found in gamelogic.pak).

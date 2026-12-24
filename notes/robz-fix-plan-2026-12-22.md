# Fix Plan For The Issue List Of 2026-12-22

Mod folder: `robz realism mod 1.31.0/resource/`, version 1.31.6, commit e12857a7a plus the uncommitted work of 2026-12-22.
Every edit was written by one reviewer, checked by a second one against the mod files and the as2 engine code (branch 1.3.0), and tried together
on copies: no two edits touch the same lines, brackets balance, no new name exists twice. **Nothing was run in the game.**

**State, 2026-12-22 evening:** everything is built except the engine parts. The wear from 75 to 128 mm HE (point 24, file
9-mid-calibre-he-wear.md) was built last, with stronger numbers. Tests and open questions: robz-open-items.md N-910 to N-918 and N-849 to N-868.

The exact old and new text of every edit is in the folder [robz-fix-plan-2026-12-22](robz-fix-plan-2026-12-22/), one file per subject.

## 1. The three "is there an issue" points, and two more questions

| point | answer |
|---|---|
| Ha-Go side armour | The plate is right: 12 mm, as on the real tank. The fault was the solid track box in front of it: it added 15 mm everywhere, so a .50 AP (23 mm) never got through 27 mm. The hollow track volumes (built) fix that. |
| Panzer IV 133, StuG III 135 | No issue. L/43 barrel = 133, L/48 barrel = 135. Panzer IV H/J and StuG III G both read 135, Panzer IV F2/G and StuG III F both read 133. The names now say L/48 (built). |
| 81 mm heavy against vehicles | No issue. It wears medium and heavy tanks like a 75 mm shell. A direct hit kills a light tank in 1 of 2, fair for 2 kg on a 10 mm roof. Against guns it was too strong: built. |
| "81 survived satchel charge?" | Real. The script takes every untagged blast for a near miss of a 150 mm shell, and the first near miss may never kill. |
| Goliath under a T-70 | Real, same cause. |

## 2. Every point of the list

"built" = in the mod files since 2026-12-22, not run in the game.

| # | point | verdict | edits | state |
|---|---|---|---|---|
| 1 | .50 cal more damage to men | real | 1-infantry D, E, F | built |
| 2 | Rifle grenadiers with sandbags in hand | real, 12 American breeds | 1-infantry item 4 | built |
| 3 | Ha-Go side armour | see above | - | built (tracks) |
| 4 | M8 gun paradrop, crew far away | real, the 57 mm M1 too | 4-guns item 4 | built |
| 5 | Panzer IV 133, StuG 135 | no issue | names; figure slips in 2-buy-lists group G | built |
| 6 | .50 cal fired from a man's hands | real | 1-infantry A, B, C + 4 weapon files | built |
| 7 | All cannons towable | real, 2 wheeled guns had no tow eye | 4-guns item 3 | built; B-4 and Br-5 need a game run first |
| 8 | 1.3.0 keys in the mod's as64 folder | layout confirmed, 439 files | 7-as64-keys | built |
| 9 | Inventories cut off | real, 20 vehicles and 56 soldiers | - | built |
| 10 | Guns hurt by their own muzzle blast | real, the two largest muzzle effects | 4-guns item 5 | built |
| 11 | Wheels black from small rounds | real | 5-wheels item 1 | built |
| 12 | Rocket launchers stop or do not reload | real, several causes | 4-guns item 1 | data built; **full cure needs the engine** (pull requests 213, 473) |
| 13 | Axis minor cards missing, all buy lists | real: 48 cards lack the tag 45, plus German, American and Soviet slips | 2-buy-lists A to E | built |
| 14 | X and XX models | real | - | built, see CHANGES.md |
| 15 | SS Fallschirmjaeger card | card is right, 3 text slips | 2-buy-lists S | built |
| 16 | Floating trenches | real, 26 models | 6-trenches item 2 | built |
| 17 | Goliath | real | 3-he 1 to 6 | built |
| 18 | Small cannons against very small AP | real, a gap in the script | 8-small-cannons | built |
| 19 | GAZ-67 crash checks | partly real, holds for every car | 6-trenches item 4 | built, approved table for all obstacles |
| 20 | Mantlet damage without effect | partly real, 3 holes | 5-wheels item 2 | built |
| 21 | Broken parts without a loss | real, 22 vehicles and more | 5-wheels item 3 | built |
| 22 | 81 mm heavy | see above | - | built (guns) |
| 23 | HE size against parts and guns | real | 3-he 9, 10 | built |
| 24 | Wear from 75 to 122 mm HE | real for 75-94 mm, partly for 95-128 mm | 9-mid-calibre-he-wear | built with stronger numbers, not run (N-864) |
| 25 | Soviet rocket trucks, collision and repair | footprint fault is real; that it blocks the repair is not proven | 4-guns item 2 | built |
| 26 | Jeep floats without wheels | wreck: real. Live jeep: not proven | 6-trenches item 3 | built |
| 27 | Rifle grenade not preferred | partly real | 1-infantry item 5 | data built; the attack order needs the engine (pull request 335) |
| 28 | 81 mm mortar and satchel | real | 3-he 1, 7 | built |
| 29 | Limits for MGs, AT rifles, AT rockets | real | 1-infantry item 3 | built |

## 3. Where the engine is the better place

The data edits stay in any case: vanilla 3.262 and Classic never get an engine change. All of these change the simulation, so all players need the
same build. File names are in the as2 repo, branch 1.3.0. E1 and E2 are in pull request https://github.com/Pannoniae/as2/pull/213 (owner OK 2026-12-22; not built, not run).
E3 is pull request 335, and the reload of an empty weapon after a resupply (wider than E8) is 473; neither is compiled or run. Nothing else is started
(standing order: no engine changes for RobZ for now).

| # | what | where | why | advice |
|---|---|---|---|---|
| E1 | A salvo that has begun goes on when the target moves out of range | `src/game/entity/eWeaponShooterBullet.cpp:71-72` | the trigger stays down: no fire, no driving, no new orders. No data edit can fix it | **do it**, exact text in 4-guns 1c |
| E2 | A salvo that runs dry releases the trigger before the reload | same file, `:241-244` | the vehicle is locked for the whole reload | **do it**, 4-guns 1d |
| E3 | On an attack order the launcher rifle counts too | `src/game/entity/eWeaponSelector.cpp:73-88` | the engine stops at the gun in hand | worth it; bazooka and Panzerfaust men draw the launcher too |
| E4 | A gun with the tag mount_only never goes into the hand | `src/game/inventory/eInventoryHolderHandRight.cpp:14`, `src/game/entity/eWeaponSelector.cpp:202` | ends the grenade limit of the data edit | written 2026-12-24, N-932: the pickup, the double click and the choice are closed instead of canHold |
| E5 | Torn wheels lose their volume on the wreck | `src/game/entity/eEntityAPI.cpp`, `Entity::SetSkeleton` | cures every vehicle and mod at once | later |
| E6 | Repair looks for the nearest place that can be reached | `eOrderBind.cpp:687-704` | it compares a distance with a squared distance | later, small |
| E7 | A broken part switches its weapon off itself | `src/game/entity/eActorComponent.cpp:168` | no script can switch a broken gun on again | later |
| E8 | Automatic reload for every empty weapon (Calliope) | `src/game/entity/eActorWeaponry.cpp:494-559` | only the weapon in use is looked at | idea only |

## 4. Order of work

Steps 2 to 5 and 7 are done, and the notes of step 6. Open: every commit, and step 8.

1. Commit the finished work first: later line numbers count on it.
2. Trenches (6-trenches item 2). No link to the rest.
3. Scripts, each file once and from the bottom up:
   1. `cannon.inc`: 8-small-cannons, then 3-he 6, then 3-he 9.
   2. `robz_rocket_launchers.inc`: 5-wheels gap B, then 4-guns 1a and 1b.
   3. `tank.inc`, `general_scripts_defines.inc`, `safety_pool.inc`, `safety_modules.inc`, `vehicle.inc`.
   4. `human.inc`, `muzzle.inc`, `robz_nearmiss.inc`, `robz_redblack.inc`, `robz_crash.inc`, `robz_tear.inc` (line 342 before the insert after 302).
   5. Weapon files, breeds, the 22 `with_gun` lines, rocket trucks, tow eyes, paradrops, `entitymanager.set`.
4. Buy lists and texts: `cards-edits.tsv` groups A, B, C, D, G, S. **Not E1, not E2, not F** (owner 2026-12-22: the year versions he switched off stay off).
5. Checks: brackets, line ends, at most 255 script events per entity (highest after the edits: 249, M16).
6. Notes: CHANGES.md, BALANCE.md, robz-open-items.md. robz-script-alerts.md gets `robz_rl_salvo_short`, `robz_rl_salvo_unknown`,
   `robz_goliath_charge_dud`, `robz_mount_only_fired`. Commit.
7. The as64 split (7-as64-keys), last. After it every change of these 439 files needs `--sync --write`.
8. Repack. The entity pak must lose the deleted wreck files too, or the bad models stay in the game copy.

## 5. Questions for the owner

| # | question | advice |
|---|---|---|
| 1 | IS-2 and ISU-122 in 1945 | **Answered 2026-12-22: they stay off.** Do not apply E1 or E2 |
| 2 | Should rocks damage a fast car? Fences and wooden houses would stay harmless. | **Answered 2026-12-22: built** with a table for all obstacles (6-trenches item 4) |
| 3 | Bring back the five axis minor units that are only comments (Solothurn, Buzoganyveto, L3/35, L3/35c, Finnish T-34)? | **Left off**: the yardstick is version 1.30.10 (owner 2026-12-22), and they were off there |
| 4 | The satchel still hurts soldiers to 10-15 m; you once accepted 3.5 m. Use 3.5 m? | yes. Still open: N-855 |
| 5 | Higher chances that a pierced mantlet jams the gun? | not now, test the needed edits first |
| 6 | AT rifles on towed guns: only damage, never destroy (open item N-682)? | only damage; built that way (AT rifles through the carriage: red at most) |
| 7 | The BM-13 launcher turns 90 degrees each way, its model says 40. Cut it? | only with a source for the real arc |
| 8 | Which preset, and which older version, was the axis minor list compared with? | **Answered 2026-12-22: 1.30.10** |

## 6. Known gaps that this plan does not close

- The Japanese kamikaze charge and the first aircraft bomb are held by the same near-miss rule as the Goliath. No edit written.
- A man whose last drawn gun is the .50 cannot throw a grenade until he draws another gun (E4 ends that).
- GAZ-67B and Kuebelwagen: a wheel lost at death is not thrown and gives a false alert (`robz_tear_death_wheels` misses wheelleft1, wheelright1).
- B-4 and Br-5: they may hook to a tractor and not follow. Needs a game run.
- MG stands with a broken gun keep firing. Left as it is: else a few rifle hits would silence a stand.
- ARSENAL does not read the mod's as64 folder yet (`tools/lib/vfs.js`, 7-as64-keys "Later").

## 7. Game tests

Each detail file ends with its own short test. Load vanilla 3.262 first, then AS64+; read game.log for ROBZ-ALERT lines after each run.

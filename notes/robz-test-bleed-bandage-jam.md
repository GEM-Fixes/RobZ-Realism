# RobZ Realism 1.31.0: what to try in the game (bleeding, bandages, weapon jam)

Written 2026-11-28. None of this has been run in the game yet.
Sections: 1. bleeding and fire mode, 2. bandages, 3. weapon jam.

## 1. Bleeding and fire mode after crew shock (BALANCE.md 0za)

Mod   : RobZ Realism 1.31.0 (loose tree), AS64
Setup : skirmish, own rifle squad, one enemy MG at range; console open (-console) for robz_bleed lines
After : read game.log for "unknown action", "unknown condition", "unexpected token", human.inc,
        general_scripts_defines.inc

### Single player

| #  | Do                                                                 | Look for                                                                        |
|----|--------------------------------------------------------------------|---------------------------------------------------------------------------------|
| 1  | Let one man take a bleeding hit, then pull back out of sight, no orders | red "bleeding" report at the hit; one more at 5 s; green "bleeding stopped - kept still" at about 10 s after the hit |
| 2  | Keep a bleeding man under MG fire for 20 s                          | "bleeding" every 5 s, steady, not pushed back by new hits; no self-stop while hit |
| 3  | Bleeding man fires his rifle every few seconds, out of enemy fire   | keeps bleeding; stops about 10 s after his last shot if he stands still          |
| 4  | Bleeding man walks or crawls across the map                         | keeps bleeding while moving; stops about 10 s after he stops                     |
| 5  | Bleeding man at full health (blast bleed roll): select him alone, Heal | Heal offered at once; when health starts to rise: green "bleeding stopped - bandaged", no more "bleeding" lines |
| 6  | Wound him again right after a bandage                               | bleeding starts again with its own reports (old 5 s wipe gone)                  |
| 7  | Let a bleeding man die                                              | no "bleeding" lines after death; console robz_bleed died or nothing (die handler) |
| 8  | Put a bleeding man into a truck or tank                             | bleeding ends at boarding or within 5 s; no ticks inside; none after getting out |
| 9  | Bleeding man in stance prone, crouch and standing, all still        | self-stop works in every stance                                                  |
| 10 | Count console lines in one fight                                    | every "robz_bleed start" ends in bandaged, quiet or died (vehicle/AI end has no line) |
| 11 | SP gun (e.g. M7) in direct mode, crew shocked by a hit              | after the shock it is still in direct mode (was barrage)                         |
| 12 | Cannon with a mode switch (e.g. m43) in the second mode, crew shocked | comes back in the chosen mode                                                  |
| 13 | Rifle hit on the body of a selected man (2026-12-04, BALANCE 0zzzza) | mostly orange "minor bleeding", sometimes red "bleeding"; console robz_bleed minor start |
| 14 | Minor bleeding man, left still                                        | 2.5 HP lost at 5 s (health bar), self-stop at about 10 s                          |
| 15 | Minor bleeding man, hit 2 more times by rifle fire                    | 2nd hit: console minor again; 3rd: red "bleeding - worse", 10 HP ticks from then  |
| 16 | Minor bleeding man takes a major roll                                 | switches to major at once; one tick every 5 s, never two                          |
| 17 | Grenade at 5, 10 and 20 m from still men (repeat 10 times each)       | about 45 / 37 / 30 % of survivors bleed; few red; none outside the blast          |
| 18 | Barbed wire, falling debris, melee blow, hangfire                     | each starts minor (or adds a count); a flame or swamp wound does not              |
| 19 | Bandage or board a vehicle during minor, then during worsened major   | ends both; robz_bleed bandaged (vehicle: no line); no ROBZ-ALERT line             |
| 20 | MG burst (several hits within 0.05 s) on a minor bleeder              | one count per burst (lock), note how fast it worsens                              |

### Multiplayer (1v1, both with the same files)

| #  | Do                                                                 | Look for                                                                        |
|----|--------------------------------------------------------------------|---------------------------------------------------------------------------------|
| 1  | 10 min match with infantry firefights and grenades                  | no out-of-sync                                                                  |
| 2  | Both sides wound men; one side bandages, the other keeps men still  | reports show only to the owner; men stop bleeding the same on both screens      |
| 3  | Play back the replay                                                | same deaths and same survivors as in the match                                  |

### Unsure, check on purpose

- {on move on} / {on move off} fire for soldiers (the mod already uses them for the bolt animation).
- `velocity 0.5` (km/h) is near 0 for a still man in any idle animation, and above it when crawling.
- The 7 HP start hit is enough for the 95 % gate (assumes 100 HP soldiers; heroes may have more).
- No bleeding marker over the head was added (no fitting marker look found); only reports and voice.

## 2. Bandages (BALANCE.md 0zb)

- Open the inventory of a tank crewman, a sapper, a flamer and an officer: 5 bandages in one 2 x 1 stack, no other item missing.
- A man with a full kit (machine gunner, AT soldier): nothing lost from the kit, 5 bandages present.
- Leave a wounded, unselected man alone below 70 % health: he bandages himself.

## 3. Weapon jam (BALANCE.md 0zc)

All items [T]. Read game.log after every run: no "unknown action", "unknown condition",
"unexpected token", "Number of tagged flags overflow", no error naming human_jam_models.inc.

### 0. Test build (temporary - put it back before release)

| Step | File / text | Test value | Put back |
|------|-------------|------------|----------|
| a | human.inc, line `{on "riflejam" {if "gun_jamming_enabled" {if bone "foresight3" {if rand 0.0009 {tags add "js"} }}}}` | `rand 0.0009` -> `rand 0.2` | `rand 0.2` -> `rand 0.0009` |
| b | (hangfire tests only) fire handler `{if not tagged "jamre"{if rand 0.0002 {call"hangfire"}}}` | `0.0002` -> `0.2` | `0.2` -> `0.0002` |
| c | after the test: `findstr /n "rand 0.2" human.inc` must show no jam line | - | - |

Sniper rifles also use riflejam, so (a) covers them. For pistol / smg / mgun use pistoljam,
smgjam, mgunjam the same way.

### 1. Single player (skirmish or editor test map, one rifle squad, some targets)

| #  | Do | Look for |
|----|----|----------|
| 1  | Rifleman fires until "jammed" text, then order a move | "jammed" and a dry click at the moment of the jam (not 1.6 s later); he moves at once; no frozen pose |
| 2  | Jam, stand still, count | "clearing jam" about 1 s after the jam; the clearing animation keeps going (starts again every 2 s) until "jam fixed" 4-15 s after the jam; reload sounds |
| 2b | Jam, keep him running | "jammed - keep still to clear" every 3 s, never every second; no animation while he runs |
| 2c | Jam, stand 3 s, then order a move in the middle of the animation | the animation stops at once and he walks at once; when he stops, "clearing jam" again |
| 2d | Jam, go prone or into cover while clearing | the next second the animation fits the new stance |
| 2e | Jam, switch to pistol, then back to the rifle | animation stops on the switch; no reminders with the pistol in hand; "jammed" at once when the rifle is drawn |
| 2f | Set jam_loop_animation 0 (mod menu), jam, stand still | one animation only per work spell, texts the same |
| 3  | Jam, then throw a grenade | grenade is thrown |
| 4  | Jam, switch to pistol, fire | pistol fires |
| 5  | Switch back to the jammed rifle | it does not fire; clearing goes on when he stands still |
| 6  | Jam, stand 3 s, run 5 s, stand | time to "jam fixed" = N + the run, not N again (progress kept) |
| 7  | Jam, knock him out (blast), wait | clearing goes on after he gets up |
| 8  | Jam, board a truck or tank, leave | still jammed after leaving; clears outside |
| 9  | Jam inside a house at a window, stand | clears inside the house (if not: the house host tag matters, note it) |
| 10 | Jam, drop the rifle, a second man picks it up | it fires for him (known limit) |
| 11 | Pick up a second rifle of the same model while jammed | it is blocked too (known limit) |
| 12 | Give an attack order on a far target, get a jam, do not touch him | after "jam fixed": does he fire at the same target again? note yes / no (expected: maybe not) |
| 13 | AI squad (enemy side) in a long fight | no AI man frozen in place; jammed AI men stand or move, then fire again |
| 14 | Flamethrower and bazooka, many shots with the test rate | never "jammed" |
| 14b| Anti-tank rifle (PTRD / PzB 39), many shots with the test rate | it CAN jam (rifle class, unchanged); note it |
| 15 | Hangfire test (0 b): hangfire on a pistol while the rifle is jammed | pistol comes back; the jammed rifle stays blocked when drawn |
| 16 | Save during a jam, load | still jammed; clears with the progress it had |
| 17 | Console, selected jammed man: `g_place_work "hand_right" 1` | emergency only: frees his hand if something sticks (eWeaponPlace.cpp:574) |

### 2. Multiplayer (2 players, same mod files, both with the test build)

| #  | Do | Look for |
|----|----|----------|
| 1  | 15 min fight, rifles and MGs, many jams on both sides | no out-of-sync message |
| 2  | Watch one jammed man on both screens | same "jammed" moment, same clearing time, same "jam fixed" moment |
| 3  | Host saves and both reload (if the mode allows) | no desync after load |

### 3. Before release

- Put the test rates back (section 0), then `node "E:\RobZ Realism\notes\tools\jam-models-gen.js" --mod "<mod>" --out "<mod>\resource\set\interaction_entity\human_jam_models.inc" --check` -> "up to date".
- If the mod ships as paks, human_jam_models.inc must be in the same pak / folder as human.inc.

# RobZ: one shared mission script for all maps and missions

Owner 2026-12-04: "Add an include mission script file to all multiplayer maps and missions so that I can add stuff
to all of them at once". Done 2026-12-05 (job miinclude). Nothing of it has run in the game yet [T].

## What and where

| item              | value                                                                                  |
|-------------------|----------------------------------------------------------------------------------------|
| shared file       | robz realism mod 1.31.0/resource/map/_robz_all_missions.inc (ASCII, CRLF, comments only) |
| line in each .mi  | (include "/map/_robz_all_missions.inc"), with a dated owner comment on the line above  |
| spot in each .mi  | just before the brace that closes {mission ...}: the shared file is read LAST          |
| files with it     | all 449 .mi files of the mod: 399 under map/multi, 50 under map/single                 |
| packing           | resource/map/ goes into map.pak (packer role map); repack before a game test           |

Files by kind: multi battle_zones.mi 185, combat.mi 160, frontline.mi 22, captureflag.mi 17, and 15 other .mi
in map folders (0.mi 5, test.mi 3, mission.mi 2, 01.mi 2, frontline_2.mi, battle_zones_2.mi, conquest.mi); single
0.mi 50 (skirmish missions). The 15 other multi files are not lobby modes (the lobby lists a .mi only when its
name is a game mode: game/multiplayer/mp_card_map.cpp:264-271), so for them the line does nothing; it is there
so that every mission file is the same.

## How to use it

Put blocks that are legal at the top level of a mission file below the last comment line of the shared file.
Example (prints one line to game.log when any mission starts; [T]):

    {Helpers
        {triggers
            {"robz_all_hello"
                {condition {expression "1"} {terms {"1.event" {id "start"}}}}
                {actions {"con" {text "ROBZ_ALL_MISSIONS loaded"}}}
            }
        }
    }

Only multiplayer: wrap in (mod "mp" ...). Only single player and cooperative: (mod not "mp" ...). Cooperative
alone: (mod "coop" ...).

## What must not go in it

- Anything not legal at the top level of {mission ...}: a bare word, a number or an unknown block stops the load
  ("unexpected token"). Allowed: Helpers, Entity, Human, Tags, Environment, Fog, EntityManager, Players and the
  other scene blocks (game/eSceneSerialize.cpp:517-677).
- Names a map already uses. Triggers, vars, waypoints, zones are named lists: a second block with the same name
  is merged into the map own item and changes it silently. Start every name with robz_all_.
- References to one map: waypoints, zones, flag names, entity ids differ from map to map.
- A (mod ...) inside another (mod ...): "Nested mods not supported".
- Apostrophes and non-ASCII text in comments are harmless to the game, but keep the file ASCII (house rule).

## Proven in code [V]

- The mission file is read by the SDL reader with signature mission (game/eSceneManager.cpp:392); the top level
  is a loop over blocks (gem/core/eResource.cpp:22-30) and the reader expands (include ...) wherever it reads a
  token (gem/io/eSDLReader.cpp:292-298, 358-362).
- A leading / reads from the resource folder with the mod overlay (gem/core/eResourceName.cpp:241-247), so one
  line works in every map folder and in map/single.
- An empty (comments only) include is legal: comments are skipped by the lexer (gem/io/eSDLParser.cpp:67), the
  empty file ends at once and the reader goes on in the mission file (eSDLReader.cpp:308-312, 260-276).
- A missing include file stops the map load (IO open error; seen in game, plan/reports/chain-n.md g1).
- A second {Helpers ...} block adds: Helper::Read reads into the same named lists (game/helper/eHelper.cpp:16-51),
  a named list finds an item by name or makes a new one (dda_generic_vector.cpp:458-489).
- mp, coop and game:<map> are switched on while a multiplayer mission loads (game/multiplayer/mp_game.cpp:659-698).
- The base game uses the same top level include in its tutorial mission (map.pak map/single/06_bonus/00_tutorial/
  0.mi, line 2) [V data].
- The map editor does NOT keep the line: it writes the mission from memory (game/eSceneManager.cpp:441-453,
  game/helper/eHelper.cpp:60-85), so after an editor save the include line is gone and the shared text is copied
  into that mission. Put the line back after every editor save.
- milint on a sample (2v2_arad, 01_usa-overlord): same findings before and after; with the shared file removed it
  reports INCLUDE_MISSING on all three files (control).

## Not covered

- Base game mission files of maps the mod does not override (136, job miinclude2 2026-12-05). Owner:
  "IF the maps are not patched out, so they are still playable. Then add them to the mod so we can do it".
  - How the mod removes base maps: 1.pat (a zip holding a .patch) deletes the base battle_zones.mi and combat.mi
    of the stock maps and the mode files set/multiplayer/games/captureflag.set and battle_zones_8x8.set. The
    deletes run after the mod files are mounted (gem/io/eIOInit.cpp:155-171, 195-228; limits KEY-23 [V] live).
    The lobby lists every .mi under map/multi whose name is a known mode (.set file in set/multiplayer/games)
    and skips the rest (game/multiplayer/mp_card_map.cpp:263-270). map/multi/filenames.txt is not read by the
    engine (no code use).
  - Patched out, not copied (133): 109 battle_zones.mi / combat.mi deleted by 1.pat; 19 captureflag.mi and 5
    battle_zones_8x8.mi whose mode file 1.pat deletes. A copy in the mod would be deleted too (KEY-23).
  - Now covered (1): map/single/06_bonus/00_tutorial/0.mi (the tutorial, still in the single player list,
    06_bonus). Copied byte for byte from map.pak into the mod with the two lines added; the map
    itself and its two part files skirmish_units(tutorial).mi and skirmish_script(tutorial).mi still come
    from the base game (the 50 skirmish .mi of the mod already work that way).
  - Not copied, no line needed (2): the two tutorial part files above are read through 0.mi, not missions.
  - Side finding: captureflag.set is deleted and the mod ships none, so the 17 captureflag.mi of the mod
    itself are not offered in the lobby either [I code, T].
- A map downloaded or made later needs the line added by hand (or rerun the job script).

## Still needs a game test [T]

1. One multiplayer map per mode (battle_zones, combat, frontline, captureflag) and one skirmish: loads, plays,
   game.log has no new error.
2. Put the worked example into the shared file, start two different maps: the line ROBZ_ALL_MISSIONS loaded is in
   game.log both times. Then a (mod "mp" ...) example in multiplayer and in a skirmish.
3. Repack (map.pak) before the test; the game copy is packed.

## What the shared file holds now

Owner 2026-12-05 (job officerbell), word for word:
"Add to the all mission script one done a dong song sound effect and a text popup to all players at
10 minutes and 40 minutes for them to "Buy Officers""
Meaning: a ding dong bell sound and a text on screen for every player at minute 10 and at minute 40. Built
2026-12-05, not run in the game [T].

| item                      | value                                                                         |
|---------------------------|-------------------------------------------------------------------------------|
| triggers                  | robz_all_buy_officers_10 (600 s), robz_all_buy_officers_40 (2400 s)           |
| limited to                | (mod "mp" ...): multiplayer only, not cooperative, not single player           |
| sound                     | {"sound" {name "push/ring"}} twice, 1 s apart (base sound/push/ring.wav, gong) |
| text                      | {"objective_progress" {title "mp/scene/robz_all_buy_officers"}}, hidden at +20 s |
| text key                  | localization/dlg_mp/mod/mp/scene.inc: {"robz_all_buy_officers" "Buy Officers"} |

Proven in code [V]:
- Triggers run on every PC: eScene::Quant calls Helper::g_triggers.Update() (game/eScene.cpp:458-488) in the
  lockstep simulation; the base multiplayer music trigger (empty condition, delays, music) plays for every
  player that way (map.pak map/multi/1v1_argentan/combat.mi:377-411) [V data].
- An empty condition is true (game/helper/eHelperCondition.cpp:48-51); a trigger that is not autoreset starts
  its actions once (eHelperTrigger.cpp:100-108). Checks every 0.25 s of game time (eHelperTrigger.cpp:22).
- {"delay" {time N}} waits N s of game time and draws no random number when there is no spread
  (eHelperThreadStatement.cpp:295-317). Game time is reset when the scene is made (game/eScene.cpp:142), so
  lobby and loading do not count; frontline and captureflag preparation time does count; pause does not.
  The lobby Preparation time does not count either: see "When the clock starts" below.
- "sound" with no waypoint plays an interface sound on the local PC (game/helper/eCmd_music.cpp:72-80): no
  game state, no desync. "objective_progress" sets the top centre text box (eHelperCommandScenario.cpp:375-382,
  game/control/eObjectiveProgressDlg.cpp:144-160); the text has no % so the count is not shown
  (gem/core/eText.h:244-272). No multiplayer mode uses that box (no g_objectiveProgress in game/multiplayer).
- Not chosen: "timer" (the combat inactivity check stops the countdown every update,
  game/multiplayer/mp_game_combat.cpp:115-124), "task" (popup says New mission objective and adds an
  objective), "scenario" (cutscene; in multiplayer a non quant scenario closes at once, game/gui/ui_scenario.cpp),
  "talk" (needs a unit), "mp_event" (changes the score).

Sound candidates (no bell or chime file exists in the base game or the mod; all base sound.pak):
1. sound/push/ring.wav (2.5 s): the alarm gong of the ring post (set/interaction_entity/construction/post.inc
   "ring_post": ani_play gong, start_sound push/ring). Picked: the only struck metal bell sound.
2. sound/gui/multi/money.wav (2.7 s): ends in a ringing 2.2 kHz tone; played when the budget grows
   (game/gui/ePageMultiplayer.cpp:260-264), so players would take it for income.
3. sound/gui/hint.wav / sound/mission/task_new.wav (3.6 s): the hint and new objective sting; a swell, not a bell.

Checks: milint (--exe mowas_2) on 2v2_arad battle_zones.mi + combat.mi and single 01_usa-overlord 0.mi: same 4
findings before and after (old, sample has no set folder). milint does not lint inside the include, so the
trigger text was linted in a probe mission: 0 trigger findings; a seeded wrong command gave MI_CMD_UNKNOWN
(control). mow_script_check on the include: 0 findings. Braces and parens balance.

Needs a game test [T]: a multiplayer game (2 PCs or 2 instances), battle_zones and combat: at 10:00 and 40:00
both PCs hear two gong strikes and see Buy Officers for 20 s; no out of sync; game.log has no Local string not
found. A skirmish (single) mission: nothing shows. Is the gong loud enough (folder volume 0.5)?

### When the clock starts (job officerclock, 2026-12-05)

Owner, word for word: "Prep time only matters if it pauses the unit buy list. Frontlines does not but the lobby
settings for others does." The 10 and 40 minutes must count only time in which players can buy.

Answer: the triggers already do that; the numbers 600 and 2400 stay. Only the comment in the shared file changed.

| mode (mod file) | lobby setting that holds the start                | buying during it | clock of the triggers |
|-----------------|---------------------------------------------------|------------------|-----------------------|
| battle_zones    | preparationTime, lobby option, 0-180 s, def. 20   | no (game held)   | stopped while held    |
| combat          | preparationTime, advanced option, 0-60 s, def. 15 | no (game held)   | stopped while held    |
| frontline       | none (freezeTime 180 s is a game phase)           | yes              | runs from the start   |
| captureflag     | none; mode file patched out, not offered          | -                | -                     |

Proven in code [V]:
- The lobby value: settings.preparationTime, clamped to preparationTimeMin..Max, kept in the session card as
  m_countdown (game/multiplayer/eSessionCard.cpp:122-124, 162-166; eSessionCard.h:133-135). Mod values:
  set/multiplayer/games/battle_zones.set:6,14-16 and combat.set:6,14-16. frontline.set has no preparationTime,
  so its countdown stays 0 (eSessionCard.cpp:89).
- At game start the competitive game takes it (0 in test mode and replays): mp_gamecompetitive.cpp:270-276.
  At its first update it calls RequestPause(1) and returns before the unit manager runs
  (mp_gamecompetitive.cpp:248-261). RequestPause(1) holds the quants on every PC (mp_service_gameclient.cpp:
  172-180). The countdown ticks on a real time timer; at 0 the host releases the pause (mp_gamecompetitive.cpp:
  43-56), the release reaches all PCs through the lockstep messages (mp_service_gameclient.cpp:366-377, 580-584).
- While held, the quant executor skips g_quantControl.Update (game/eQuantExecutor.cpp:72-82), which is what
  advances game time and sends EVENT_GAME_TICK (gem/core/eQuantControl.cpp:238-243); the scene runs its triggers
  only on EVENT_GAME_TICK (game/eScene.cpp:757-760, 458-488) and a delay compares game time
  (eHelperThreadStatement.cpp:295-317). So no delay second passes during the preparation countdown.
- Bots buy only after the countdown (game/multiplayer/eBotExports.cpp:48, IsCountdownOver).
- frontline: the preparation is freezeTime by player count (frontline.set:3, 180 s) shown with g_countdown and
  ended by game time (mp_game_frontline.cpp:262-270, 441-447); the game is not held, buying is open.
- combat freezeTime=30 (combat.set:3) only delays the inactivity check (mp_game_combat.cpp:191-196); it holds
  nothing.
- No condition term or helper event reads the countdown state (no use of IsCountdownOver or the quant hold in
  game/helper), so a trigger cannot wait for a signal. None is needed: game time itself is the signal.

Error left: the trigger starts its delay at its first check, at most a few quants (well under 1 s) before the
hold begins. The rejoin path skips the countdown (mp_gamecompetitive.cpp:249-257) and reads the saved game time.
No fallback and no alert were added: there is no signal that could fail to come.

Game check [T]: battle_zones with Preparation time 180: the bell comes at 13:00 of wall time after the map
opens (180 s countdown + 10:00), i.e. 10:00 after the countdown ends; frontline: at 10:00 from the map opening.

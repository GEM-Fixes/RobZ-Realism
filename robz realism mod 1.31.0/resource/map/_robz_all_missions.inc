; ============================================================================================================
;  _robz_all_missions.inc  -  RobZ Realism: shared mission script for ALL maps and missions
; ============================================================================================================
;
;  WHAT THIS IS
;    One file that every mission file of the mod reads. Whatever you put here is added to every
;    multiplayer map (every mode file: battle_zones.mi, combat.mi, frontline.mi, captureflag.mi and the
;    other .mi files in resource/map/multi/<map>/) and to every skirmish mission in resource/map/single/.
;    Added 2026-12-04 on the owner request:
;    "Add an include mission script file to all multiplayer maps and missions so that I can add stuff
;     to all of them at once"
;
;  HOW IT IS READ
;    Each .mi file has this line just before the brace that closes its {mission ...} block:
;        (include "/map/_robz_all_missions.inc")
;    The leading / means: from the resource folder, so the same line works in every map folder.
;    The game reads this file at that spot, as if its text stood there. It is read LAST, after the
;    map has read all of its own blocks.
;
;  WHAT MAY GO IN IT
;    Only blocks that are legal at the top level of a {mission ...} file, for example:
;      {Helpers {triggers ...} {vars ...} {functions ...} {waypoints ...} {zones ...}}
;      {Entity ...}  {Tags ...}  {Environment "..."}  {Fog 1}  {EntityManager ...}
;    A second {Helpers ...} block adds to the map own helpers; it does not replace them.
;    Anything else at the top level (a bare word, a number, an unknown block name) stops the map load
;    with "unexpected token".
;    Lines that start with ; are comments. An empty file (comments only) is legal and changes nothing.
;
;  ONLY MULTIPLAYER OR ONLY SINGLE PLAYER
;    The game turns on the name "mp" (or "coop" for cooperative) while a multiplayer mission loads:
;      (mod "mp" {Helpers ...})          read only in multiplayer (not cooperative)
;      (mod not "mp" {Helpers ...})      read everywhere else (single player skirmish, cooperative)
;    Do not put a (mod ...) inside another (mod ...): the game stops with "Nested mods not supported".
;
;  RULES
;    - Start every name you define here with robz_all_ (triggers, vars, waypoints, zones, functions).
;      A name that a map already uses is merged into the map own item and silently changes it.
;    - Do not refer to waypoints, zones, flags or units by the name one map uses: other maps do not
;      have them. Use tags, players and selectors that exist on every map.
;    - A mistake in this file breaks EVERY map. Test one multiplayer map and one skirmish after a change
;      and read game.log.
;    - The map editor does not keep the include line: when a mission is saved in the editor, the line
;      is gone and the text of this file is written into that mission. Put the line back after an
;      editor save (and remove the copied text).
;    - Every player in a multiplayer game must have the same version of this file.
;
;  WORKED EXAMPLE (remove the ; in front of each line to use it; not yet tested in the game)
;    Prints one line to game.log when any mission starts:
;
;    {Helpers
;        {triggers
;            {"robz_all_hello"
;                {condition {expression "1"} {terms {"1.event" {id "start"}}}}
;                {actions {"con" {text "ROBZ_ALL_MISSIONS loaded"}}}
;            }
;        }
;    }
;
; ============================================================================================================
;  Your additions go below this line.
; ============================================================================================================
;
; ------------------------------------------------------------------------------------------------------------
;  ROBZ_ALL_BUY_OFFICERS  -  bell sound and the text "Buy Officers" at minute 10 and minute 40 (multiplayer)
; ------------------------------------------------------------------------------------------------------------
;  Owner 2026-12-05, word for word:
;    "Add to the all mission script one done a dong song sound effect and a text popup to all players at
;     10 minutes and 40 minutes for them to "Buy Officers""
;    Meaning: a ding dong bell sound and a text on screen for every player, at minute 10 and at minute 40.
;
;  WHAT IT DOES
;    robz_all_buy_officers_10   at 10:00 game time (600 s): bell, text box "Buy Officers" for 20 s, bell again
;    robz_all_buy_officers_40   at 40:00 game time (2400 s): the same
;
;  HOW IT WORKS
;    - Empty condition: each trigger starts once, at the first trigger check after the mission begins (the
;      same form as the music trigger of the base game multiplayer maps). It never starts again.
;    - {"delay" {time 600}} waits 600 seconds of game time. Game time starts at 0 when the map has loaded
;      and counts only while the game runs: the lobby countdown, the loading screen and a paused game do
;      not count.
;    - WHEN THE CLOCK STARTS (2026-12-05, job officerclock). Owner, word for word:
;        "Prep time only matters if it pauses the unit buy list. Frontlines does not but the lobby settings
;         for others does."
;      Read in the engine: the lobby setting Preparation time (battle_zones: 0 to 180 s, default 20;
;      combat: advanced options, 0 to 60 s, default 15) holds the whole game at its first update: no game
;      time passes, no trigger runs, nobody buys and bots wait until it ends. So in those modes the 10 and
;      40 minutes already count from the moment buying opens, with no signal to wait for; the numbers 600
;      and 2400 stay as they were. Frontline has no such setting: its 180 s preparation is game time with
;      buying open, so there the clock runs from the start, as the owner wants.
;      Was (comment only, same meaning): "The preparation phase of frontline and captureflag DOES count
;      (it is game time)." Captureflag is not offered by the mod (its mode file is patched out).
;    - {"sound" {name "push/ring"}} plays resource/sound/push/ring.wav, the alarm gong of the base game
;      ring post, as an interface sound: not placed on the map, the same loudness for every player.
;      Two strikes one second apart make the ding dong.
;    - {"objective_progress" {title ...}} shows the text box at the top centre of the screen. The text is
;      the key mp/scene/robz_all_buy_officers in localization/dlg_mp/mod/mp/scene.inc. {hide} removes it.
;
;  ALL PLAYERS, NO DESYNC
;    Triggers run in the game simulation on every PC of a multiplayer game, from the same game time, so
;    every player gets the sound and the text at the same moment. Nothing here changes units, money,
;    players, sides or the map, and both delays are fixed numbers (no random draw).
;
;  ONLY MULTIPLAYER
;    Wrapped in (mod "mp" ...): read only in multiplayer games, not in cooperative and not in single
;    player missions. Those use the same text box for their own counters (the money counter of the
;    skirmish missions) and have no officer cards to buy.
;
;  Not yet tested in the game [T].
; ------------------------------------------------------------------------------------------------------------
; ------------------------------------------------------------------------------------------------------------
;  2026-12-11 owner: "the buy officer multi mission script text at the top sometimes reapears or doesnt go away",
;  then: "continue hiding the officer text repeatedly then except for 30 seconds at the 10 min mark and 30
;  seconds at the 40 minute mark".
;  Cause (engine read): the text box shows itself again with its old text when a player turns direct control on
;  or off, loses a directly controlled unit or zooms out of gun sights, and a second {hide} does nothing while
;  the box has no title. So:
;    - robz_all_officer_hide runs every 3 s for the whole game: it gives the box a blank text
;      (mp/scene/robz_all_blank) and hides it. A box that came back is gone within 3 s and has no words.
;      Its last action switches the trigger off; with its condition true it starts again at the next check.
;    - the two show triggers set robz_officer_show to 1 four seconds before the text, so the hide loop has
;      ended its last round, show the text for 30 s (was 20), then blank, hide and set it back to 0.
;    - robz_officer_show is declared in {vars}; all delays are fixed numbers, no random draw, nothing in the
;      game world changes.
;  Was: two triggers, show at 600 / 2400 s, one {hide} 20 s later (git 3beb3a2d4 and before).
;  Not yet tested in the game [T]: that the blank box does not flash every 3 s.
; ------------------------------------------------------------------------------------------------------------
(mod "mp"
{Helpers
	{vars
		{"robz_officer_show"}
	}
	{triggers
		; hide loop, every 3 s while no officer text is due
		{"robz_all_officer_hide"
			{condition
				{terms
					{"1.cmp_i"
						{var "robz_officer_show$"}
						{op "=="}
						{value 0}
					}
				}
			}
			{actions
				{"delay"
					{time 3}
				}
				{"objective_progress"
					{set 0}
					{title "mp/scene/robz_all_blank"}
				}
				{"objective_progress"
					{hide}
				}
				{"trigger"
					{name "robz_all_officer_hide"}
				}
			}
		}
		; minute 10: text from 600 s to 630 s
		{"robz_all_buy_officers_10"
			{condition
			}
			{actions
				{"delay"
					{time 596}
				}
				{"set_i"
					{var "robz_officer_show$"}
					{op "="}
					{value 1}
				}
				{"delay"
					{time 4}
				}
				{"sound"
					{name "push/ring"}
				}
				{"objective_progress"
					{set 0}
					{title "mp/scene/robz_all_buy_officers"}
				}
				{"delay"
					{time 1}
				}
				{"sound"
					{name "push/ring"}
				}
				{"delay"
					{time 29}
				}
				{"objective_progress"
					{set 0}
					{title "mp/scene/robz_all_blank"}
				}
				{"objective_progress"
					{hide}
				}
				{"set_i"
					{var "robz_officer_show$"}
					{op "="}
					{value 0}
				}
			}
		}
		; minute 40: text from 2400 s to 2430 s
		{"robz_all_buy_officers_40"
			{condition
			}
			{actions
				{"delay"
					{time 2396}
				}
				{"set_i"
					{var "robz_officer_show$"}
					{op "="}
					{value 1}
				}
				{"delay"
					{time 4}
				}
				{"sound"
					{name "push/ring"}
				}
				{"objective_progress"
					{set 0}
					{title "mp/scene/robz_all_buy_officers"}
				}
				{"delay"
					{time 1}
				}
				{"sound"
					{name "push/ring"}
				}
				{"delay"
					{time 29}
				}
				{"objective_progress"
					{set 0}
					{title "mp/scene/robz_all_blank"}
				}
				{"objective_progress"
					{hide}
				}
				{"set_i"
					{var "robz_officer_show$"}
					{op "="}
					{value 0}
				}
			}
		}
	}
}
)

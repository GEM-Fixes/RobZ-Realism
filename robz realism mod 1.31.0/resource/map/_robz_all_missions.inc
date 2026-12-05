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

# build/deploy - put RobZ Realism into the mods folder of the game

Owner, 2026-12-05: "Write a script that for the deployment to mods folder of the game from it current location.
Write another script that strips all the comment lines fron all files and then does the same as above"
(job deployscripts, wave 23). Standing rule: deploy = the ARSENAL packer in --package mode from the loose tree,
never loose files beside the paks.

STATUS: written and tested against test folders only. Never run against the game folder: the owner holds
"do not pack yet" (open item N-248).

## Files

| file                | what it is                                                                     |
|---------------------|--------------------------------------------------------------------------------|
| deploy.js           | pack the loose tree as it is and deploy it                                      |
| deploy-stripped.js  | strip comment lines into a copy, then pack and deploy that copy                 |
| lib.js              | shared steps: checks, pack, verify, preview, swap, backup                       |
| as64maps.js         | puts the maps of AS64's High Command into as64/resource/map.pak of the package    |
| strip.js            | the stripping rules and checks; also runs on its own                            |
| .gitignore          | keeps backup/ out of git                                                        |
| backup/<date>/      | made by --write runs: the files the target held before (last 2 kept)           |

## Run (from this folder, E:\RobZ Realism\build\deploy)

```
node deploy.js                                     preview: pack + verify, print the plan, touch nothing
node deploy.js --write                             deploy to the game mod folder
node deploy-stripped.js                            preview of the stripped copy
node deploy-stripped.js --write                    deploy the stripped copy to the game mod folder
node deploy.js --write --out E:\some\test\folder   deploy to a test folder instead of the game
```

Close the game first, and run it when no other job or editor is writing to the loose tree: the pack takes about
15 to 25 minutes, and a file written meanwhile makes the verify step fail (exit 1, target untouched, the run says
which files changed). A whole run takes about 20 to 45 minutes; the staging package is about 8.5 GB.

## What one run does

| step     | what happens                                                                                   |
|----------|------------------------------------------------------------------------------------------------|
| checks   | source has mod.info; target found; paths do not overlap; no half-done run in the target;       |
|          | game not running (harmless test: preview opens each pak for writing and closes it, --write     |
|          | renames each pak and back; nothing is ever stopped); enough disk space                         |
| as64twin | runs build/as64twin/as64twin.js --check --full on the source. Alert AS64TWIN (exit 1, target   |
|          | untouched): a root file was changed without its as64/ copy, or an AS64+ key is in a root file. |
|          | Repair, from E:\RobZ Realism: node build/as64twin/as64twin.js --sync --write; move a key left  |
|          | in a root file to the as64 copy by hand. (Added 2026-12-22; not yet seen in a real run.)       |
| script   | runs tests/check_script_numbers.py on the source. Warning SCRIPT-NUMBERS, the run goes on:     |
| numbers  | script lines were added or taken out in the middle of set/interaction_entity, so running       |
|          | timers in older saves are lost once. New lines go to the end of robz_load.inc. After a version |
|          | is published: python tests/check_script_numbers.py --write, and commit tests/script_numbers.json|
| strip    | deploy-stripped.js only: stripped COPY in the staging folder (see "Stripping" below)           |
| pack     | `packer.js <mod> --package --out <staging>\pkg` (C:\dev\as64\src\tools\packer, as a child)     |
| clean    | the tool backup folders the packer copies along (.arsenal-undo, .mapviz-backup) are removed    |
| maps     | as64/resource/map/ of the package goes into as64/resource/map.pak (as64maps.js), about a fifth |
|          | of its size; every file is read back and compared. Added 2026-12-31, not yet run in a real deploy |
| verify   | the 7 role paks entity gamelogic interface map music sound texture and nothing else loose in  |
|          | resource\; mod.info present and the same as the source; every pak opens; every pak entry and  |
|          | every other file has the name and size of its source file; 3 entries per pak read and compared|
|          | byte for byte; source count = packed + other + left out by design                              |
| preview  | prints the paks with sizes, the other files, what is replaced, added, and moved to the backup. |
|          | A run without --write ends here and deletes its staging folder.                                |
| write    | 1. every new file copied into the target as <name>.deploy-new (the old copy still works)       |
|          | 2. old files renamed <name>.deploy-old, new files renamed into place (fast renames)            |
|          | 3. old files moved to backup\<date>\ (outside the game), empty folders removed                 |
|          | A failure in 1 or 2 puts everything back as it was (exit 6).                                   |

pakpatch.js patches only paks: after it, copy the changed as64/ file into the game's mod folder by hand.

Left out by design (the packer, plus this script): .arsenal-undo and .mapviz-backup (tool backups), .svn and
other version-control folders, .bak and other editor junk files, author notes / logs named as in the packer's
PKG_SKIP list. Everything else under resource\ goes into the 7 paks; mod.info, the other root files and
localization\ go in as loose files (as in the copy in the game today).

## Flags (both scripts)

| flag            | meaning                                   | default                                       |
|-----------------|-------------------------------------------|-----------------------------------------------|
| --write         | really replace the target copy            | off (preview)                                 |
| --out <dir>     | the mod folder to write instead           | <game>\mods\robz realism mod 1.31.0           |
| --backup <dir>  | where dated backups go (last 2 kept)      | E:\RobZ Realism\build\deploy\backup           |
| --staging <dir> | scratch for the package                   | E:\arsenal-tmp\robz-deploy                    |
| --keep-staging  | keep the staging folder after the run     | off                                           |
| --src <dir>     | the loose tree (only read)                | E:\RobZ Realism\robz realism mod 1.31.0       |
| --game <dir>    | the game folder                           | F:\SteamLibrary\steamapps\common\Men of War   |
|                 |                                           | Assault Squad 2                               |
| --tools <dir>   | ARSENAL tools (packer, lib)               | C:\dev\as64\src\tools (env ROBZ_DEPLOY_TOOLS) |
| --trailing      | also cut ";" comments after data          | off (deploy-stripped.js only)                 |
| --copy          | real copies, not hard links, for staging  | off (deploy-stripped.js only)                 |

Exit codes: 0 done, 1 AS64TWIN, pack or verify failed (target untouched), 2 bad arguments, 3 target locked (game
running?), 4 target not ready (not found, half-done run, unsafe paths), 5 not enough disk space, 6 swap failed and
the old copy was put back, 7 swap failed and could not be put back (the message says what to do), 8 deployed but
some old files could not be moved to the backup (still in the target as *.deploy-old). The last line of every run
starts with "SUMMARY".

## Backups and going back

Every --write run moves the files the target held before into `E:\RobZ Realism\build\deploy\backup\<date>_<time>\`
(outside the game mods folder, with a DEPLOY-BACKUP.txt that says what and where). Only the last 2 backup folders
are kept: a third run deletes the oldest. Each one is about 9 GB.

Going back to the copy before a deploy: close the game; move everything out of the game mod folder
`...\mods\robz realism mod 1.31.0`; copy every file of the backup folder except DEPLOY-BACKUP.txt into it, keeping
the folders (resource\*.pak, localization\..., mod.info and the root files).

If a run stopped half way (power cut, window closed during "write"): the target may hold *.deploy-new and
*.deploy-old files; a new run refuses (exit 4) until they are sorted out. If every *.deploy-new still exists, delete
them and rename every *.deploy-old back to its name (old copy). If the new files are already in place, move the
*.deploy-old files to a backup folder by hand.

## Stripping (deploy-stripped.js, strip.js)

The stripped copy is made in the staging folder; the loose tree is never changed. Files are read and written as
raw bytes: cp1251 and UTF-8 bytes, CRLF / LF line ends and a UTF-8 BOM stay as they were. Only whole lines are
removed, with their own line end. Blank lines stay.

Comment line rules:
- SDL text (engine lexer: ";" comment to the line end, '"' strings that never span a line): a line that starts
  outside a string and whose first byte after spaces and TABs is ";".
- .lng: the same lexer (localization reads it as SDL; ";" is a comment there too).
- .lua: a line whose first bytes after blanks are "--", outside long strings and long comments; a "--[[" block
  comment start is always kept.
- Kept on purpose: comment lines that credit a source (words credit, author, courtesy, made by, thanks to), and
  every file with a licence or copyright notice in its comments is kept whole (licence terms such as MIT ask for
  the notice in every copy).
- --trailing (off by default): also cuts a ";" comment after data on a line, with the blanks before it; a ";"
  inside a quoted string is never touched. Checked on the whole tree on 2026-12-05 (strip.js --trailing):
  11593 files, 73870 lines plus 50187 trailing comments, 12.3 MB saved, 0 check failures. Every run checks each
  file again; the owner asked for comment LINES, so it stays off unless asked.

Types stripped, counts on the 2026-12-05 tree (files in the game copy; tool backup folders not counted):

| ext                  | text files | stripped | lines removed | bytes saved |
|----------------------|-----------:|---------:|--------------:|------------:|
| .mtl                 |      16927 |       76 |            99 |        4057 |
| .def                 |       8012 |     2619 |         20901 |     2276582 |
| .mdl                 |       5841 |     5774 |         23901 |     1589454 |
| .set                 |       1803 |      391 |          7536 |      591887 |
| .inc                 |        762 |      655 |         19365 |     1646517 |
| no ext. (set\stuff)  |        761 |      155 |           410 |       46501 |
| .ammo                |        497 |      170 |           495 |       25717 |
| .mi                  |        451 |      451 |           616 |       95770 |
| .tex                 |        373 |        2 |             4 |          96 |
| .info                |        207 |      200 |           240 |        2021 |
| .lng                 |         68 |       14 |            16 |        1931 |
| .ext                 |         67 |       57 |           913 |       48581 |
| .weapon              |         56 |       23 |            40 |        1623 |
| .pattern             |         39 |       13 |           130 |       12350 |
| .grenade             |         34 |        8 |            23 |        1234 |
| .presets             |         17 |       12 |           807 |       54441 |
| .lua                 |          4 |        0 |             0 |           0 |
| .reg                 |          2 |        2 |            19 |         951 |
| .mine                |          2 |        1 |             2 |         244 |
| .ctm                 |          2 |        0 |             0 |           0 |
| .accuracy            |          1 |        1 |            98 |        3952 |

26 files are kept whole for a licence or copyright notice in their comments (the 4 .lua bot scripts, taken from
another mod under the MIT licence, and 22 SDL files); 6 files hold nothing but comments and are kept as they are.

Everything else is copied untouched: binaries (.ply .dds .tga .wav .anm .vol .net .grs .ogg .bmp .jpg .png ...),
text the engine does not read as SDL (.txt .md .tsv .json .s .ini), .ebm (unsure: copied), shaders
(resource\shader, HLSL), map\multi\pattern.info and ranked.info (not SDL), root .patch and 1.pat.

Checks on every stripped file (a failure = the file goes in unstripped and is listed):
1. the data with comments and blanks taken out (engine rules, "=" counts as blank) is byte-identical before and after;
2. a second tokenizer (ARSENAL tools/lib/sdl.js) gives the same tokens before and after (SDL types);
3. the "{" and "}" outside strings and comments: same counts;
4. the file still holds data (a file of comments only is kept as it was);
5. files with a string not closed on its line, a NUL byte or a UTF-16 BOM are not stripped.

What stripping saves: 10624 files, 75615 comment lines, 6.4 MB of text (2026-12-05 tree). The paks do not
shrink in a way that shows (8.44 GB either way; text is deflated in the paks); the gain is a little less text for
the game to read at load.

WARNING: a stripped copy and an unstripped copy have different file contents. Everyone in one multiplayer game
needs the same one (all stripped or all unstripped), or the game may refuse the match or go out of sync.

## Test results (2026-12-05, test folders only)

| run                                       | result | time   | notes                                         |
|-------------------------------------------|--------|--------|-----------------------------------------------|
| deploy.js (preview, game target)          | OK     | 1369 s | would replace 554 files; game not touched     |
| deploy.js --write --out ...\out\plain     | OK     | 1131 s | pack 939 s, verify 34 s, write 104 s          |
| deploy-stripped.js (preview, game target) | OK     | 2853 s | ran beside another pack, so slower            |
| deploy-stripped.js --write --out          | OK     | 1209 s | strip 227 s, pack 820 s, write 104 s;         |
|   ...\out\stripped                        |        |        | replaced a test copy, 554 old files backed up |

Paks, bytes (plain / stripped): entity 3041351986 / 3039859287, gamelogic 5940914 / 5597603, interface
116089506 / 116088188, map 2601936507 / 2601883967, music 101043766 / 101043766, sound 531531770 / 531530786,
texture 2658603440 / 2658455804. 97853 pak entries + 547 other files, 8.44 GB a copy. Disk while running: about
8.5 GB staging (the stripped copy is hard links plus 6 MB), 8.5 GB the target, 8.5 GB a backup.

Two earlier plain --write runs failed at verify (exit 1, target untouched) because other jobs wrote 161 files to
the loose tree while the packer ran: the check works as meant.

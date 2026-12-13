# RobZ Realism - credits for integrated mods

Parts of four Steam Workshop mods for Men of War: Assault Squad 2 are built into RobZ Realism 1.31.4.
The owner asked for it on 2026-12-04: "batch integrate the following mods and make a credit.md file.
You can ignore the no copy rule for theses".
Names, authors and ids below are written as the mods themselves state them (mod.info, readme, changelog).
Paths are inside `robz realism mod 1.31.0/resource/`.

- Get Over It - SDT: climbing.
- Cover Snipe Re-animation: cover and fire animations.
- Leaning Animation Replacement (Cold War mod): leaning.
- AI Spawn Improved by marcohwlam: the bot.
- Vanilla Skirmish Missions for RobZ by bro918: single-player missions.
- Valour mod: some damage pictures.
- GodnyMod (Igetfer): Models

## 1. Get Over It - SDT

- Author:          "Created by S.P.E.C.T.R. Development Team" (mod.info and readme.txt). The readme also names,
                   in Russian, the mod author as "ncenka or Dzamhyt or Voloshin Arseniy" (name transliterated).
- Workshop item:   3350800928
- Version:         1.2.0 (readme), made for game 3.261 to 3.267
- Integrated:      2026-12-04
- What it adds:    soldiers can climb over fences, walls, wire fences, concrete blocks and crates.
                   Low objects get a "climb" or "climb1" volume tag and hidden climb bones; tall walls and fences
                   become climb-over objects with an up / over / down path (boarding animations).
                   A new action `climb1` (cursor `climb1`) and a new getover_middle_1 animation.
- Files from it:   97 files added unchanged
                   - 94 in entity/construction/ (fence, africa/fence, social/fortification, social/plant):
                     42 .def, 48 .mdl, 2 .ply, 2 .mtl. Six of the .mdl belong to walls whose .def RobZ
                     already holds (fence2000_3, fence2000_3a, fence2000_4, town_wall_cr2, town_wall_cr3,
                     box_metall2)
                   - interface/action/climb1.set, interface/cursor/climb1.ebm
                   - properties/animation/human/getover_middle_1.anm
- Adapted:         climb1.ebm line endings set to CRLF. The 6 .def files of those walls hold RobZ armour work,
                   so the climb lines were merged into them by hand, not copied (2026-12-04): their body volumes
                   gained the "x" "attach" tags and touch, and the placer and boarder blocks were added as in the
                   mod. RobZ thickness figures and obstacles are kept.

## 2. Cover Snipe Re-animation (RobZ) V1.2

- Author:          author not named in the mod files. The fire animation part inside it is marked in the file
                   as "WARRIOR250" work ("Fixed Firing Animation & Direct Control (FFADC)" in the changelog).
- Workshop item:   1872838348
- Version:         V1.2_FFA (changelog, November 4, 2019), made for game 3.260 to 3.265
- Integrated:      2026-12-04
- What it adds:    soldiers in mid-high cover change between standing and kneeling instead of turning around;
                   smoother and slower fire animations standing, kneeling and lying; faster leaning (1.2 -> 1.6).
- Files from it:   none copied. Its changes to properties/animation/human/human_anm.ext are merged into the
                   RobZ file of that name (11 marked blocks).
- Adapted:         merged line by line into the RobZ file, which keeps its own bolt-action lines.
                   Not taken: human_fsm/stand.inc (it sat outside properties/, so the game never read it).

## 3. Leaning animation replacement

- Author:          author not named in the mod files.
                   The animation itself comes from the "Cold War mod", as the mod states:
                   "Change the default leaning animation by the one from Cold War mod".
- Workshop item:   2077563544
- Made for:        game 3.262.1
- Integrated:      already in RobZ before 2026-12-04; credited here on 2026-12-04
- What it adds:    a different lean-out animation (left and right, normal and stealth).
- Files from it:   4 files in properties/animation/human/ (llook_gun, llook_stealth_gun, rlook_gun,
                   rlook_stealth_gun .anm). RobZ already holds them, byte for byte the same.
- Adapted:         nothing.

## 4. AI Spawn Improved for RobZ 1.30.x

- Author:          marcohwlam ("Copyright (c) 2026 marcohwlam" in LICENSE; the Steam description links
                   github.com/marcohwlam/ai-spawn-improved-robz). mod.info names no author.
- Based on:        "Based on cbyyy2013 Better AI and frontlines AI concepts." (mod.info Desc)
- Workshop item:   3756666257
- Made for:        RobZ Realism 1.30.x, game 3.262 (mod.info Min and Max)
- Licence:         MIT License, "Copyright (c) 2026 marcohwlam". It allows use, copy, change, merge, publish and
                   distribute, on one condition: "The above copyright notice and this permission notice shall be
                   included in all copies or substantial portions of the Software." No warranty. The full notice
                   is kept at the top of each of the four files below.
- Integrated:      2026-12-04. Owner: "batch integrate just the non test lua scripts from here with credit"
- What it adds:    a new multiplayer bot: buys in timed waves by game phase (early, mid, late per army), keeps a
                   mix of heavy / medium / light / rifle / smg units, small keep-alive buys (MG, mortar, artillery,
                   tank hunter, sniper, officer, AT rifle, support vehicle, paratroopers), sends groups to the
                   flags next to the ones it holds first, and leans towards strong guns when the enemy has tanks.
- Files from it:   4 files in script/multiplayer/: flag_sectors.lua byte for byte; bot.lua, bot.data.lua and
                   gun_ratings.lua with the changes below. Each starts with a comment block naming the source.
- Adapted:         bot.data.lua: 38 unit names set to the RobZ 1.31.0 buy card names (for example pz4h_seq ->
                   pz4h_seq(ger), m3_usa_seq -> m3_seq(usa)); gun_ratings.lua: the 18 matching keys renamed.
                   bot.lua: two start-up test parts removed (printing of environment values such as the
                   user name and profile path to game.log; writing aispawn_probe.txt into the game folder).
                   Not taken: the tests folder, its set/multiplayer/games/bots_generic.inc (stronger AI income
                   on hard), its set/stuff artillery presets (PrepareTime 0), its tools and docs.
                   The earlier RobZ 1.31.0 bot (its own bot.lua, bot.data.lua, bot.units.lua, bot.maps.lua,
                   maps/) was removed by the mod owner to make room for this one; it is still in git history.

These parts remain the work of their authors. Thank you to all of them.

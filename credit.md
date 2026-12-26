# RobZ Realism - credits for integrated mods

Parts of ten Steam Workshop mods for Men of War: Assault Squad 2 are built into RobZ Realism 1.31.4.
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
- "robz changes" (Workshop 3276952902, godny session of 2026-12-22 to 2026-12-25): layered gun sounds, effects, uniforms.
- cbyyy2013's Super Robz Realism Effect: explosions, ground hits, ricochets and their pictures (through "robz changes").
- Skins for Robz Realism Mod: uniforms (through "robz changes").
- Valour mod: winter uniforms and the head pictures of the inventory (through "robz changes").
- HD Vehicles Package (Workshop 3171424636): paint of 24 American vehicles.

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

## 5. "robz changes" (godny session)

- Author:          author not named in the mod files (mod.info: Name "robz changes", Desc "changes to robz"; no FileId).
                   Its CHANGES.txt calls it "GODNY MOD - EVERYTHING CHANGED IN THIS SESSION (Dec 22 to Dec 25, 2026)",
                   copied from the godny implementation of RobZ 1.30.10 (Workshop 3449886519).
- Workshop item:   3276952902
- Made for:        game 3.262 to 3.265 (mod.info), built on RobZ 1.30.10
- Integrated:      2026-12-24. Owner: "smart merge this ... into the robz repo"; and the same day: "Sounds uniforms and
                   textures can all be brought over from the workshop linked".
- What it adds:    layered near / mid / far gun sounds with tails for rifles, pistols, SMGs, machine guns and cannons;
                   sonic cracks for small arms and autocannons; new hit, ricochet, penetration and explosion sounds;
                   tank cook-off, tank explosions and ground hits combined with the CBYYY effects (sections 6 and 8);
                   uniforms matched to the units, winter and desert outfits and headgear, and the map triggers that
                   switch them.
- Files from it:   13,641 of 13,645 files (11,573 added, 699 taken whole, 1,367 merged, 2 into moved files).
                   By where the bytes come from (content hash against the other mods, 2026-12-24):
                   - Skins for Robz Realism Mod (section 7): 1,033 files (439 MB)
                   - CBYYY effects (section 6): 478 files (40 MB)
                   - Valour mod (section 8): 1,576 files (61 MB)
                   - Gates of Hell, byte for byte: 3 sound files, 2 pictures (see "Gates of Hell material" below)
                   - the RobZ 1.30.10 Sounds mod (Workshop 3856096849): 12 sound files
                   - base game Men of War: Assault Squad 2: 3 inventory pictures
                   - earlier godny / RobZ 1.30.10 files moved to a new path: 79 files
                   - changed RobZ 1.30.10 files (the session's own edits): 2,056 text and model files
                   - new, source not provable by hash: 8,405 files (897 MB), most of them the layered gun sounds
                     (3,731 .wav, 563 MB) and new uniform models (.ply, .mtl, .mdl)
- Added on 2026-12-24 from the same full godny mod (Workshop 3449886519): 147 sounds, byte for byte. Engine and track sounds,
                   117 files (sound/vehicle/engine, sound/vehicle/tracks); explosion sounds, 30 files
                   (sound/detonation/wob_he_s1, wob_he_s2). None is a file of Gates of Hell or of the base game (compared by
                   CRC32 and size with their sound paks); the mod names no other source for them.
- Added later the same day, from the full godny mod (Workshop 3449886519, update of 2026-12-24): 9 textures of the
                   M4A3E8 (entity/-vehicle/tank_medium/m4a3e8, x/m4a3e8_x, x/m4a3e8_xx). The mod names no other source for them.
- Added on 2026-12-25 from the same full godny mod: 46 weapon sounds (sound/weapon/shot: gun/mortar, gun/sturmtiger_burst, pistol/silent/welrod,
                   reactive/launch03, reactive/nebelwerfer_real, reactive/type89_mortar, smg/beam-rifle_burst). gun/mortar and
                   gun/sturmtiger_burst 02 to 07 were turned down by 1.3 and 0.9 dB to fit the sound RobZ had; the others are byte for byte.
- 2026-12-25: the 5 files of sound/weapon/shot/reactive/mortar_heavy were turned up by 4.7 dB; otherwise unchanged.
- Voices, 2026-12-25: 747 files under sound/human, cannon and vehicle/talk (ger2, anzac, eng, jap) are byte copies of voices of the base game
                   Men of War: Assault Squad 2 and of RobZ, placed under a second army name.
- Gates of Hell material:
                   - Byte for byte from Gates of Hell (sound/weapon.pak, weapon/shot/smallarms/s3/d2/FIN/LS26/Tail/):
                     3 files, sound/weapon/shot/layered/mguns/type99_lmg_burst_b/mid_tail/
                     shot_smallarms_s3_d2_FIN_LS26_Tail_01 to _03.wav.
                   - Pictures byte for byte, come in through the CBYYY effects: texture/fx/additional/water2.ebm
                     and water2.tga.
                   - Made from Gates of Hell sounds, as the item states ("New sounds for the shotgun, M1903, Bredas,
                     Danuvia, ZB26, Carcano, Gebauer and others, mostly from Gates of Hell"). Converted to 44.1 kHz
                     mono, so no byte matches a Gates of Hell file. Folders (sound/weapon/shot/layered/): rifles/
                     shotgun_s, m1903a4_s_s, m1903a4_shot_s, carcano_m91_s; mguns/breda_37_burst_a/b/c, breda_m31_c,
                     breda_safat_b, bar_burst_b; smgs/danuvia_39m_burst_b, danuvia_43m_burst_b; the 20 mm cannon
                     folders (20mm_burst_d, zenite_20mm_*). Which folders are Gates of Hell and which are not is not
                     written in the item: [I].
                   - The owner's rule "reference only, no file copies" applies to Gates of Hell models for armour;
                     for this item the owner allowed the sounds on 2026-12-24 (quote above).
- Other sources named in the files:
                   - sound/weapon/shot/layered/smgs/tacsmg_burst_b/ (39 files, PPSh and PPSh-41): the GTA V
                     "Tactical SMG" sound from Realistic Weapon Sounds 5.7, as the godny port notes state
                     (Workshop 3449886519, godny port notes.txt line 272).
                   - Several cannon shot files carry the comment "Mastering by Maurice T. Anderson" in their wav
                     header (for example layered/cannons/85to100_cal_88mm_kwk36_s/near/01.wav); author of the
                     sound library not otherwise named.
                   - Two explosion files carry the names "volcanic_fury@yahoo.com" and "Deepz0ne" in their wav
                     header (entity/fx/detonation/vehic_die_new2.wav, vehic_die_new3.wav).
- Not in the item: 40 engine and track sounds (sound/vehicle/engine and tracks: chaffee, m3ht, m3stuart, marder, stug3,
                   sdkfz251, kv1, pz6bh) from the full mod it was made from, Workshop 3449886519. Owner 2026-12-24.
- Adapted:         three-way merge against RobZ 1.30.10: only what the session changed came in. RobZ 1.31 values
                   (ranges, damage, prices, armour, ammunition, blast waves, dated owner fixes) are kept. Details:
                   CHANGES.md, "Sounds, effects and uniforms from the workshop item" (2026-12-24).

## 6. cbyyy2013's Super Robz Realism Effect

- Author:          cbyyy2013 ("Super Robz Realism Effect made by cbyyy2013", mod.info Desc)
- Workshop item:   2376450562 (the mod.info inside names FileId 1795054492)
- Version:         for Assault Squad 2 v3.262.1 (mod.info: "Only supports Assault Squad 2 v3.262.1 base games"),
                   game 3.262 to 3.265
- Integrated:      2026-12-24, through "robz changes" (section 5); nothing was copied from the mod itself.
- What it adds:    explosion, ground hit, flash, dust and smoke effects and their pictures; some explosion,
                   hit and shot sounds.
- Files from it:   478 files byte for byte (text compared without line ends and trailing blanks):
                   texture/fx/ 391 (additional/ 212, _bmp/ 142, explosion/ 25, dust/ 8, others 4),
                   entity/fx/ 38 .def (smoke 16, flash 12, detonation 7, weapon 2, dust 1),
                   sound/ 49 (detonation/wob_he_s4 28, wob_he_s6 1, weapon/shot 17, hit/medium 3 .set).
                   Of the 38 .def files 9 met a RobZ file of the same name and were merged, not copied.
- Adapted:         see section 5.

## 7. Skins for Robz Realism Mod

- Author:          author not named in the mod files (mod.info Name and Desc "Skins for Robz Realism Mod").
- Workshop item:   742047091
- Made for:        game 3.260 to 3.262 (mod.info)
- Integrated:      2026-12-24, through "robz changes" (section 5); nothing was copied from the mod itself.
- What it adds:    uniforms of the soldiers.
- Files from it:   1,033 files byte for byte: texture/common/humanskin/ 186 (.dds 183, .bmp 2, .tga 1, 389 MB),
                   entity/humanskin/ 814 (.mtl 604, .ply 105, .def 105, 50 MB), entity/inventory/ 33 (.vol 31,
                   .ply 2). Many textures are in robz_skins/ under a new name with a 6-character suffix.
- Adapted:         see section 5.

## 8. Valour mod (more parts)

- Author:          author not named in the mod files (mod.info Name and Desc "# v a l o u r").
- Workshop item:   455424236
- Integrated:      damage pictures earlier (summary list); on 2026-12-24 more parts through "robz changes".
- Files from it:   1,576 files byte for byte: 819 entity/humanskin/ .mtl, texture/common/inventory/rz_heads/ 525 (head pictures of the
                   inventory), texture/common/humanskin/winter_valour/ 142, entity/inventory/-equipment/head/ 48,
                   texture/inventory/-equipment/head/ 20, texture/common/humanskin/face and face2 20, robz_skins 2.
                   Four of the winter_valour pictures (ger equipment.dds, toolbox.dds, smg pouch.dds; 824 bytes) are an
                   empty placeholder that is byte for byte the Gates of Hell file model/dummy.dds; Valour holds the same.
- Adapted:         see section 5.

## 9. HD Vehicles Package

- Author:          uploaded by Gundam RX-79. The item is a compilation: "All credit goes to the original makers of
                   these mods" (Workshop page). It names no maker, but links Workshop item 1411509004 as
                   one of its sources.
- Workshop item:   3171424636 (title on the Workshop page: "HD compilation tank pack")
- Integrated:      2026-12-26, pull request 14 by WobbleWobble69.
- What it adds:    paint of 24 American vehicles, listed in CHANGES.md, "New paint for American vehicles and Soviet
                   markings" (2026-12-26). The models did not change.
- Files from it:   none named as byte copies: the pull request describes its 316 pictures (.dds) as made from the
                   package, with versions for snow, green camouflage and desert, damaged and burnt.

These parts remain the work of their authors. Thank you to all of them.

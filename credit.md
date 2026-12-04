# RobZ Realism - credits for integrated mods

Parts of three Steam Workshop mods for Men of War: Assault Squad 2 are built into RobZ Realism 1.31.0.
The owner asked for it on 2026-12-04: "batch integrate the following mods and make a credit.md file.
You can ignore the no copy rule for theses".
Names, authors and ids below are written as the mods themselves state them (mod.info, readme, changelog).
Paths are inside `robz realism mod 1.31.0/resource/`.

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

These parts remain the work of their authors. Thank you to all of them.

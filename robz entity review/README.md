# RobZ entity review

A single-player sub-mod of RobZ Realism 1.31.0 for looking at every placeable RobZ entity in every broken level and
form, side by side. Made 2026-12-11 by reviewmap.js (E:/arsenal-tmp/wave31/review-map/build). Only the pilot mission
has run in the game (2026-12-11, one start, stopped early: few cells judged); the editor has not been tried. See "What
the pilot settled" and "Untested" below.

## What is in it

One campaign, "RobZ entity review", with 279 missions on the flat terrain of the RobZ blast test range (its own map
files, no props). In each mission every entity has one ROW and every state one COLUMN, in the same column order for a
whole group. Row 1 is the most southern row, column 1 the most western.

- 000 pilot: 12 rows of every kind with all columns (1 missions, 75 objects). Play it first.
- main missions: every entity in every state (110 missions, 14012 objects).
- parts missions: vehicles, one part at a time, broken and destroyed (54 missions, 7699 objects).
- CAUTION missions: rows the editor sweep flagged ("No Stuff found", mines, odd service helpers) (7 missions, 852
  objects).
- variants missions: one copy per paint / camo / nation / season texture (107 missions, 14467 objects).

In all 37105 objects are placed (4435 of them play-only) plus 6958 wooden marker posts. No crew: vehicles are empty,
owned by the neutral player and indestructible ({Impregnability full}) except the play-only cells. You control one
observer soldier south-west of the rows.

The legend of every mission (which row is which entity, which column is which state) is in REVIEW-LIST.md;
REVIEW-LIST.tsv has one line per placed object (mission, row, strip, line, column, entity, x, y, id).

## How to open it

### In the game

- Copy this folder into the game mods folder, beside "robz realism mod 1.31.0" (the Require needs that folder name
  next to it), and enable it AFTER RobZ Realism. It is loose files; pack it like the RobZ game copy if you prefer.
- Single player > campaigns: "RobZ entity review". Missions are numbered in folder order (000 pilot first).
- Move the camera with the keys or the minimap; the observer soldier is selectable but nothing attacks.
- There is no enemy and no win condition: leave through the menu when done.

### In the editor

- Start the editor with RobZ Realism and this sub-mod enabled, open resource/map/single/robz_entity_review/<mission>.
- Load-time columns should show in the editor too [I]; play-only columns show as the intact entity there.
- Do not save the missions from the editor over this folder if you want to rebuild them with reviewmap.js later.

## Reading a mission

- Narrow missions hold several strips side by side: strip 1 runs south to north, then strip 2 starts again in the
  south, east of strip 1; row numbers run on.
- Wooden posts west of each strip: one post on the first row of the strip and on rows 5, 15, 25 ..., two posts on rows
  10, 20, 30 ...
- Posts along the south edge: one per column position of each strip.
- A row too wide for the map wraps: its later columns go on in the next line north (the "line" field of the tsv).
- Buildings and fences go small first, then medium, then large; the mission name says which sizes it holds.

## Play-only columns

These states have no mission key that stores them. The mission start trigger "review:play_columns" sets them 2 seconds
after the start, so they show only when the mission is PLAYED, not in the editor. The trigger uses only stock commands
(ables, animate, effect, delay) on tagged entities (tags rv_*).

- Vehicles: hatches open (animate each open / door / hatch sequence); burning (effect _burn (not for props cannon:
  RobZ refuses a gun burn)); exploded (effect explosion (RobZ sets exploded itself, or burns the vehicle out)); turret
  torn off (ables add exploded, 1 s later effect tear_turret (props turret only)); gun cut (effect tear_guns (RobZ has
  it only for m4calliope)); sunk (animate sink).
- Buildings, fences: break 1 (effect break once (parts: collapse, staged: stage 1)); break 2 (effect break twice, 3 s
  apart (staged)); break 3 (effect break three times (staged)); burned script (effect burn_end (roof hidden + burned
  TexMod, parts buildings)); animation (animate the first door / gate / crush / fall sequence).
- Flora: burning (effect burn).
- Soldiers: on fire (effect _burn).

Building break 1, 2, 3: the trigger sends effect break 1, 2 or 3 times, 3 seconds apart, so the staged collapse ends
about 10 seconds after the start.

## Left out, and why

-  1350  wreck model (shown through its owner: wreck column)
-   857  _x / _xx view of a building, fence, plant or landscape piece (shown through its owner: ruin / x view column)
-   431  skip: fx : fx entity: plays and removes itself, nothing static to review
-   279  test helper (RobZ test markers, blast spawners)
-   127  skip: fx : detonation fx: explosion effect, may deal blast damage on spawn
-    45  skip: service/helper : spawner/script helper: spawns or cuts other entities on spawn
-    22  skip: service/helper : service helper that deals damage or drops explosives on spawn
-    18  skip: service/helper : zone/trigger helper volume no visible model; collider profile missing on
         tow_gun_signal
-     3  skip: inventory ammo : torpedo projectile: collider profile torpedo not found at spawn wave23 sweep

- Seat states of the Placer (crew in, hatches by crew) and the burning extender: no crew is placed, burning is
  play-only.
- Soldiers show as skins on one carrier breed (mp/ger/rifle); kits, weapons and breeds are not reviewed.
- Torpedoes and ammo that explode on spawn are skip rows; the inventory groups show one item each.

## Scripts and alerts

No interaction script code was added; the only scripted part is the mission start trigger. So no new named alerts are
needed. The play columns follow the RobZ handlers (set/interaction_entity, read 2026-12-11):

- burning: effect _burn, not for defs with props "cannon" (guns, mortars, MGs): RobZ cannon.inc refuses it with
  ROBZ-ALERT robz_nx_gun_burn_called, so those cells are "." now.
- exploded: effect explosion only; RobZ vehicle.inc sets "exploded" itself or burns a vehicle without a real load out
  (that is RobZ behaviour, the cell then shows a burnt-out vehicle).
- turret torn off: only defs with props "turret" (RobZ tank.inc block turret) and a turret bone; the trigger adds the
  able "exploded" first and sends tear_turret 1 s later in its own step, so robz_tear_turret_live stays quiet.
- gun cut: RobZ has tear_guns only in the m4calliope block; every other cell is "." now.
- Expected RobZ alerts that are not faults of this sub-mod: robz_nx_base_tag_missing and robz_ck_box_tags_missing
  (base defs outside the multiplayer lists have no generated load tags, RobZ says so in vehicle.inc),
  robz_pool_volume_unknown and robz_cf_blast_unknown (blasts of the exploding cells reach the neighbour cells).

## What the pilot settled (2026-12-11)

- The campaign loads: map id single/robz_entity_review/000_pilot:0, about 9 s mission load, about 1.05 GB working set,
  no crash, no unknown key; playing it runs the start trigger, the scenario camera and the observer autoassign.
- A mission with no enemy does not end by itself (ran 3 minutes).
- Fixed in the generator after the pilot: no component the description lacks (9 "not found" lines: a {component}
  inside a {volume} only links the volume, it makes no part); no part at a level whose _x / _xx view lacks its bone
  (59 "has no broken view" lines; those cells are "." now); the turret tear in its own step; no gun burn; no scenario
  message (it looked for a sound file "start").
- Shows: intact column of every row seen; 3ro destroyed and wreck; pz4h wreck [I]; pak40 broken [I].
- Unclear at the distance of the pictures: all broken / all destroyed of pz4h, t34_0, pz6e (they looked near intact)
  and the buildings of row 7; the rest of the cells were not judged (the run stopped early).

## Known RobZ model faults in these cells (another job fixes the RobZ files)

These cells show the fault as long as RobZ has it; they are kept so the fix can be checked here. REVIEW-LIST.md has a
"fault:" line under each such row.

- F1 [V]: Tiger pz6e_xx view: the vehicle is invisible ("eViewPyramid::Insert failed: invalid bounding box", wreck
  also enumerator bones not found); view model entity/-vehicle/tank_heavy/x/pz6e_xx/pz6e_xx.mdl.
- F2 [I]: PaK 40 pak40_x view: the barrel stands up / tilted in the broken state (picture only); view model
  entity/-vehicle/cannon/x/pak40_x/pak40_x.mdl.

```
F1 (11 rows; mission, row, entity: columns)
  000_pilot row 3 pz6e: 3 4 9 10 11
  009_tank_09 row 23 pz6e: 3 4 9 10 11
  009_tank_09 row 25 pz6e_ger2: 3 4 9 10 11
  010_tank_10 row 1 pz6e_hun: 3 4 9 10 11
  010_tank_10 row 2 pz6e_hun_vet: 3 4 9 10 11
  010_tank_10 row 3 pz6e_hungarian: 3 4 9 10 11
  127_parts_tank_17 row 6 pz6e destroyed: 1 2 3 4 5 6 8 10 13
  127_parts_tank_17 row 10 pz6e_ger2 destroyed: 1 2 3 4 5 6 8 10 13
  127_parts_tank_17 row 11 pz6e_hun destroyed: 1 2 3 4 5 6 8 10 13
  127_parts_tank_17 row 12 pz6e_hun_vet destroyed: 1 2 3 4 5 6 8 10 13
  127_parts_tank_17 row 13 pz6e_hungarian destroyed: 1 2 3 4 5 6 8 10 13
F2 (5 rows; mission, row, entity: columns)
  000_pilot row 5 pak40: 2
  024_gun_04 row 19 pak40: 2
  024_gun_04 row 20 pak40_ger2: 2
  152_parts_gun_05 row 33 pak40 broken: 1 2 3 4 5
  152_parts_gun_05 row 35 pak40_ger2 broken: 1 2 3 4 5
```

## Untested [T]: what a next run must settle

- Component {State broken|destroyed} at load shows the _x / _xx part views (pilot: unclear at a distance for tanks;
  look close).
- Wreck column: SkeletonSrc <name>_xx + Able exploded + Chassis Broken loads and looks like a wreck.
- Cannon move / trailing at load: the Extender cannon state shows the packed gun.
- Window extender (broken windows) and light extender (lamps on / broken) at load.
- Dead soldiers: Extender vitality {Dead} loads a corpse; TexMod burned survives the Skin set on a Human.
- Felled trees: PillarFallen + Simulation Able 1.
- Play columns: _burn, explosion (may damage the neighbour cells), the turret tear 1 s after the able (no
  robz_tear_turret_live expected now), break chain, burn_end, hatch and sink animations.
- The scenario start without a message still shows the start camera.
- The editor (-edit) shows the load-time states.
- Load time of the bigger missions (the pilot had 150 scene entities); marker posts in pictures.
- game.log after the next run: no "component not found" and no "has no broken view" lines from load-time cells (play
  cells that explode can still destroy parts with no view; that is the engine, not the mission).
- A pipe-free review aid (cameras aimed at row groups) for judging without steering the camera: not built yet.
- Some variant cells (21 at the 2026-12-11 check) name a variant that no texture of the model has as a "#variant"
  picture (check.js TEXMOD_FIT, e.g. fiat35 "1" / "2", jagdtiger "2a"): the engine shows the default skin there.
- Flora "burning" uses effect burn (the RobZ flora handler name); the checker warns it is not a vanilla effect name.

## Files

- resource/map/single/robz_entity_review/NNN_<name>/: 0.mi (the mission), map + map.net + map.ply + mtl0.mtl (blast
  range terrain), interface.set
- localization/mission/single/robz_entity_review/: campaign.lng and one <mission>.lng each (name, story)
- REVIEW-LIST.md / REVIEW-LIST.tsv: legends; README.md: this file; mod.info
- Rebuild: node --max-old-space-size=3000 E:/arsenal-tmp/wave31/review-map/build/reviewmap.js (rewrites the campaign
  folders only)

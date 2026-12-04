# RobZ blast test range (sub-mod of RobZ Realism 1.31.0)

Made 2026-11-29 to check the blast notes (`notes/robz-blast-units.md`, `-world.md`, `-structure.md`) by eye.
Status: built by tools, checked by lint only. **Not run in the game [T].**

## Enable and start
1. Copy or link this folder into `<game>/mods/`. Enable it in the mod list **after** "Robz Realism mod 1.31.0"
   (mod.info: game 3.262 to 3.262, `Require "robz realism mod 1.31.0"`).
2. Single player > campaign "RobZ blast test range" > "Blast test range".
3. Pick a gun on the gun line, load HE, order attack ground on a marker post. One tier per run:
   **restart the mission between tiers** (no respawn is built in). Fog of war is off; every unit holds fire.

## Lane plan (metres; x east, y north; 1 m = 20 map units)
```
 y=+140  soldiers   S1 x=-150      S2 x=-50       S3 x=+50       S4 x=+150
                    player plain   player elite   AI plain       AI elite
                    centre post = impact point; soldier k stands at 2k m (2..30 m), flags east at 5..30 m,
                    the side toward the guns (south) is left open
 y=+50   row X      trench -182 | hedgehog -130 | expl. barrel -78 | fuel barrel -26 | AP mine +26
                    | gun light Pak36 +78 | gun medium leFH18 +130 | gun heavy Pak43 +182   (guns crewed, AI)
 y=-20   row W      wood fence -180 | sandbag -120 | brick wall -60 | concrete wall 0 | default concrete +60
                    | house +120 | tree row (5 birches) +180
 y=-90   row V      truck -180 | Sd.Kfz.251 -120 | Univ. Carrier -60 | Sd.Kfz.222 0 | Pz II +60 | Pz IV +120 | Tiger +180
                    (empty, AI side, side toward the ladder)
 y=-190  gun line   37 -63 | 75 -45 | 88 -27 | 105 -9 | 150 +9 | 203 +27 | 120 mortar +45 | 28 cm +63 | pioneers +85
```
Each target in rows V, W, X has a ladder of posts running **west from its west face**:
0, 0.25, 0.5, 0.75, 1, 1.5, 2, 2.5, 3, 3.5, 4, 5, 6 ... 15, 17.5, 20 m. Flags instead of posts at 5, 10, 15, 20 m.
Posts from 1 m on stand 0.4 m north or south of the line, alternately. The face is estimated from the model size
class [I]; if post 0 stands inside the target or far from it, read the distances from the face you see.
Pioneers (Pz.Gren. pioneer) carry M24 grenades and two satchel charges (dynamite_ladung); walk them to a lane.

## What the notes say (break distance in m, from the burst to the face; soldiers: kill distance standing)
"w" = weak hit only, as in the notes; "no" = never breaks; prone soldiers about 20 % shorter.
| tier (gun, shell)          | soldiers AI 100 / AI 450 / player 100 / player 450                     | vehicles and guns                                                                                     | world objects                                                                                                        | seen |
|----------------------------|-------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------|------|
| 37 Pak36, bullet37 ger fg  | 3.70 / 2.55 / 3.25 / 0.15                                               | truck 0.10, btr w.36, gun light 0.10, tanks no                                                        | wood fence 0.13, barrel 4.17 (first damage 3.48)                                                                     |      |
| 75 Pak40, bullet75 gerp fg | 6.50 / 5.10 / 5.95 / 0.15                                               | truck 0.15, btr 0.10, LT side 0.10, MT track w.89                                                     | default/house 0.15, concrete 0.13, fence 0.17, tree 0.15, mine 0.16, trench 0.10, barrel 7.08                        |      |
| 88 Pak43, bullet88 gerl fg | 8.25 / 6.45 / 7.55 / 1.90                                               | truck 1.85, btr 1.60, gun light 1.85 / heavy 0.45, LT side 1.55 / front 0.40, MT side w.74, track 0.40 | (not in the world table)                                                                                             |      |
| 105 leFH18, bullet105 fg   | 11.4 / 9.85 / 10.8 / 2.90                                               | truck 2.90, btr 2.65, gun 2.90 / 2.75 / 2.65, LT 2.55, MT top 0.80, track 0.90, MT side w.83          | default/house 2.79, concrete 2.65, fence 2.86, tree 2.72, mine 2.79, hedgehog 0.83, trench 0.89, barrel 12.03         |      |
| 150 sFH18, bullet150 ger fg| 16.85 / 14.6 / 16.0 / 5.90                                              | truck 5.85, btr 1.75, gun 5.85 / 5.65 / 1.75, LT 1.45, MT side 0.50, track 1.20, HT top 0.30          | default/house 5.68, concrete 1.79, fence 5.79, tree 5.58, mine 5.68, hedgehog 1.00, trench 1.33, barrel 17.79         |      |
| 203 B-4, bullet203         | 25.3 / 22.4 / 24.2 / 11.85                                              | truck 11.8, btr 10.9, gun 11.75 / 11.35 / 10.90, LT 10.70, MT side 8.05, front w.98, HT top 7.60       | default/house 11.38, concrete 10.93, fence 11.60, tree 11.16, mine 11.38, hedgehog 9.38, trench 10.27, barrel 26.48  |      |
| 120 sGrW42, mortar120 ger fg| player 11.12 / AI 11.72                                                | LT 0.47, MT 0.42, btr 0.46                                                                            | house 0.48                                                                                                           |      |
| 28 cm NbW 41, ammo nebel   | player 30.08 / AI 31.66                                                 | LT 14.22, MT 12.66, HT 10.33, btr 13.91                                                               | default/house 14.30, concrete 13.91, fence 14.61, tree 14.22, mine 14.41, hedgehog 12.66, trench 13.44, barrel 33.33 |      |
| M24 grenade                | player 3.36 / AI 4.33                                                   | -                                                                                                     | default first damage 3.53, barrel 6.50                                                                               |      |
| satchel dynamite_ladung    | player 17.05 / AI 17.5                                                  | LT 7.66, MT 7, HT 6, btr 7.33                                                                         | house 7.5                                                                                                            |      |
Tiger side (80) never breaks to any tier. Sandbag = default part (2.5/15). Fuel barrel bursts 15 at 6-20 m by itself.
Not on the range: the 150 mm v14 / v18 shells (no gun with them on the gun line) and the first-damage ring beyond 20 m.

## Known risks on first load [T]
RobZ-only names (volkssturm, SS fallschirm, pioneer breeds, sgrw_42, eg2) need RobZ loaded first; AI soldiers may lie
down when shells land (prone row of the notes); howitzers, mortar and rocket may not fire this close or scatter.
Rebuild: `build/` holds spec.json and post.js (testmap, then spmis --force, then post.js).

## Canister lanes (added 2026-11-29, canister build design C; notes/robz-canister-study.md 12.3-12.5 and "Built 2026-11-29")
Not run in the game [T]. Four US 37 mm M3 guns (`m3cannon`, player) at x = -200, facing east, crews boarded by the
start trigger, each with 10 `bullet37 us canister` (design C) and 10 `bullet37 us g1test` (G1, this sub-mod only).
```
 y=-170  lane c25    gun x=-200 -> row of 3 AI plain soldiers at game  9.79 m (= real  25 m)
 y=-150  lane c50    gun x=-200 -> row at game 19.59 m (= real  50 m)
 y=-130  lane c100   gun x=-200 -> row at game 39.17 m (= real 100 m)
         each row: c = on the bore line, e = 0.8 w north (edge of the real pattern), o = 1.5 w south (outside it)
         w = 0.0875 x game m: e/o = +0.69/-1.29, +1.37/-2.57, +2.74/-5.14 m; a post marks each row (north)
 y=+85   lane cwall  gun x=-200, brick wall (fence_wall) at x=-190 across the line, soldiers at 14, 18, 25 m (on the line)
```
Exact spots: `build/layout.tsv` (ids c25_c ... cwall_25). Mapping real m -> game m: x 0.3917 (78.3 game m = real 200 m).

How to run, per lane and per round type: select the lane's gun, load the round, order attack ground on the centre
man's spot (just short of him), fire 1 shot, count who died (c / e / o), **restart the mission**, repeat. 10 shots
per cell at least; 20 halves the noise (one cell of 10 shots has a spread of about +-0.15).

Expected deaths per shot (chance of at least one kill roll; model, ringcalc.js [I]):
| lane | real m -> game m | real P c / e (study 12.4) | design C P c / e / o | G1 P c / e (study 12.4) |
|------|------------------|---------------------------|----------------------|-------------------------|
| c25  | 25 -> 9.8        | 1.00 / 0.98               | 0.98 / 0.64 / 0.45   | 0.90 / 0.90             |
| c50  | 50 -> 19.6       | 0.95 / 0.63               | 0.84 / 0.84 / 0.30   | 0.90 / 0.70             |
| c100 | 100 -> 39.2      | 0.53 / 0.22               | 0.46 / 0.23 / 0.10   | 0.90 / 0.40             |
| cwall| 14 / 18 / 25 m behind a brick wall at 10 m | 0 | 0 / 0 / 0 | 0 |
The centre man is also struck by the shell itself in most shots (healthDamage 500): count a death of c as a hit
either way; e and o die only from rings. G1 bursts at the first man it strikes, so its e and o follow its burst point.

Pass (design C), all of:
1. Deaths follow the C column within about 0.15 per cell, and the o man dies clearly less often than e.
2. Lane cwall: nobody behind the wall dies; the carrier's smoke trail (test-only, `canister_tail_37` copy) ends at the wall.
3. On open lanes the smoke trail runs level along the bore line (`gravity 0`) out to about 78 m and then ends.
4. game.log: no `collider profile`, `unknown simulator`, `Unknown props "canister_carrier`, script or parse errors.
Fall back to G1 (study 12.5) if the carrier sinks, stops on men, flies through the wall, or the ring kills do not occur.
Also watch: windows break along the ring line (cosmetic side effect of the tiny ring blasts) [T]. Debris, cabbage,
flesh parts, tree crowns, trenches, tank areas (blast_safety.inc) and the longtom wheel script skip ring energies since
the 2026-11-29 review guard (`{if min_energy 0.0002` at the handler entry) [T].

Friendly fire (added 2026-11-29, review R15) [T]. Code read: a ring's source record is empty (the carrier is no actor:
eInflictor.cpp:38-48 -> Clear), so CanHarm gets no player and always harms (eScenePlayer.cpp:129-139): rings kill own
men like enemies, with friendly fire off. The first ring point is at 15 m (0.15 s), so men closer than about 13 m are
outside every ring. Test, friendly fire off, own infantry from the gun's player:
1. One own man 5 m in front of a canister gun, 0.5 m off the bore line, prone; fire 10 shots past him (attack ground
   at 40 m). Expect: 0 deaths from rings (the shell itself can still strike him if he is on the line).
2. Same with own men at 15 m and 30 m, 1 m off the line. Expect: deaths at about the enemy rate of the c25 / c50 cells
   (the rings do not tell sides apart). If they never die, the engine filters sides after all: write it in the study note.
3. game.log after both: no access violation, no assert; the kill list names no killer for ring deaths.

Targeting (added 2026-11-29, set/target/ammo.set canister rules) [T]. Use lane c25 and add, by hand in the editor or a
copy of the lane, one light vehicle (a jeep or an armoured car) 3 m beside the c25 row. Gun on free fire (no order).
1. Gun starts with HE loaded: it fires HE at the men and AP / HE at the vehicle; it never loads canister by itself.
2. Load canister by hand (ammo button): it keeps canister against the men in the open (ring kills, one shell per
   reload), and swaps to AP or HE as soon as it turns on the vehicle (no canister rule for any vehicle class).
3. Put the men in cover (a trench or sandbags): with canister loaded, the gun swaps to HE (HE in cover outranks it).
4. Move the c100 row to 90 m (game m), beyond the 37 mm canister range of 78.3 m: with canister loaded the gun
   waits and does not fire (known gap: no per-ammo range test in the vehicle brain). Note how long it waits, then
   swap to HE by hand.
5. Bot side: give the bots the same gun with canister in the box: they never load canister (no plain rule).

What data alone cannot do here (stated, not built): no death counter (count by eye or from the kill list), and ring
kills credit nobody (no veterancy for the gun crew): the carrier and its rings have no bullet inflictor
(eBullet.cpp:338, eParticleGeneratorEntity.cpp:96-103). G1 rings would credit the gun (eBullet.cpp:436-446,
edamageblastwave.cpp:236-239) [I, T].
Test-only files (copies, run `node build/canister_test.js` again after RobZ changes them): set/stuff/gun/37mm_m3,
set/interaction_entity/human.inc, entity/fx/weapon/canister_tail_37.def, plus set/stuff/shell/bullet37.us.g1test.ammo.
The G1 round has no localized name (raw key `bullet37 us g1test`).

## Grid lanes (added 2026-11-29, canister design D, test only; notes/robz-canister-study.md section 13)

 y=-110  lane dhouse  gun x=-200, house_wood_4 at x=-176 y=-105.5 (covers the left of the line), men at 40 m and 60 m
 y=-55   lane dhull   gun x=-200, empty enemy Pz II F at x=-185 y=-52.3, men at 30 m
Every 37 mm lane gun also carries 10 "cgrid" rounds. Test steps: notes/robz-shrapnel-fuze-test.md section 8.
Build order: post.js, canister_test.js, fuze_test.js, then E:\arsenal-tmp\wave10\grid\gridgen.js --write (the grid
lanes, the cgrid round, the cell defs and robz_test_grid.inc). Rerun gridgen.js after any of the other three.


## F-long blast rework (added 2026-11-30, test build)
Owner: "Begin implementing the now current version of the blast rework".

Status: built by `build/blast_f/fbuild.js`, checked by `build/blast_f/fcheck.js` (ALL PASS).
**Not run in the game [T].**
What it changes in this sub-mod (RobZ itself only read):
- 174 HE / fragmentation rounds under resource/set/stuff (RobZ copies): one ladder layer listed first,
  `{damage blastwave {energy 0.006}{area c rz}}`; the strong layers follow byte for byte as "damage add"; the flat
  0.1 ring is cut.
- 20-30 mm (13 rounds), owner 2026-11-30: "Give 20mm itd own sure kill zone based on those around it". They now have
  a core too (they had none: energy 0.00598, area 0 rz). build/blast_f/fcore.js fits the core on 37 neighbours
  (37-57 mm shells, hand and rifle grenades; filler from tools/blastscale robz.seed.inc) and caps it at 0.49 x R
  (median c / R of the neighbours that are a family row): c 0.79 m for all 13 (R 1.6 [I]); rz kept as before
  (1.40 m for the 20/25/28 mm AA rounds and ptr_fg, 2.03 m for 30 mm, 6.38 / 6.45 m for the 20 mm 105b hun and
  25 mm fra, which use an fg preset). Today 0.13 m sure-kill radius of the 20 mm is not used.
- properties/robz/weapon.inc: RobZ copy plus 12 strong-only define copies (`name_f`, `_f_r`, `_f_mortarNN`, `_f_b`).
  No RobZ define is changed.
- set/interaction_entity/human.inc: RobZ copy plus the define robz_blast_f_w2 (W2, owner "51.1 a", on), the dispatcher
  line `{if stuff "" {call "blast_f"}` and the handlers blast_f, blast_f_core, blast_f_ladder, blast_f_rungs (32 rungs,
  one shared table), blast_f_kill, blast_f_spared, blast_f_lock_on / _locked (tag blast_f_lock, 0.05 s).
- Bands on a man hit by a blast with a source: strong E > 0.006001 (W2: blast_hit_main as today, unless the man is
  locked by a ladder event of the same burst); core 0.00599 < E <= 0.006001 (sure kill, 100000 damage); ladder
  0 < E <= 0.00599 (one roll on the rung table; spared men take 150 x p damage and the bleed roll).
- Sourceless blasts (canister, shrapnel, grid rings 0.0001-0.0002) still go to canister_ring, unchanged.

Build order: post.js, canister_test.js, fuze_test.js, gridgen.js --write, then `node build/blast_f/fbuild.js` and
`node build/blast_f/fcheck.js`. fbuild.js keeps build/blast_f/fbuild-manifest.txt (the ammo files it wrote) and on
each run deletes the copies in it whose RobZ file is gone or no longer converted (RobZ renames); fcheck.js fails on
any ladder copy without a RobZ file of the same path.
Then, 2026-11-30: `node build/canister_v2.js` (second canister build for 37 and 76 mm, corrected 76 mm shrapnel;
run it after every script that writes human.inc, the gun copies or dummy.inc) and last `node build/lane76.js` (the
76 mm lane: T-34/76 and 115 men; post.js and gridgen.js rewrite the unit block of 0.mi and drop the lane).
canister_test.js writes human.inc too: run after it, the F handler is gone and the G1 bands come back; run
fbuild.js again after it. With the F human.inc the g1test round (sourced 0.00101-0.00103) reads as
ladder rung 32 (about 2 % kill), not as G1.
To switch W2 off: empty the body of the define robz_blast_f_w2 at the top of human.inc. Then rounds that are not on
the ladder do no blast damage to men at all: test only, never ship that way.

### Test plan (written 2026-11-30, not run)
Load: enable this sub-mod after RobZ 1.31.0, start "Blast test range", open the console (-console) and type
`dbg_blast 1` to see the blast rings. Restart the mission between tests. Read game.log after each test.
1. Five rounds, each at the soldier ladders (S1-S4, men every 2 m): f1 grenade (pioneers swap to it by hand or a
   test man), 82 mm mortar (mortar82.rus.fg), 75 mm US HE (bullet75.us.fg.art), 105 mm US HE (bullet105.us.fg),
   152 mm Soviet HE (bullet152.rus.fg). Attack ground on the centre post, 10 shots each.
   Expect dead men inside c (f1 3.1 m, 82 mm 2.8 m, 75 mm 3.0 m, 105 mm 5.4 m, 152 mm 9.0 m) every time; about half
   dead near the 50 % ring (4.9 / 5.3 / 5.5 / 9.2 / 13.6 m); a few to the 10 % ring (9.1 / 11.1 / 11.3 / 17.9 /
   24.1 m); none beyond rz (13.6 / 17.3 / 17.5 / 27.2 / 35.4 m).
2. Ladder read: game.log must show no ROBZ-ALERT robz_blast_f_band_gap, _two_ladder or _core_alive. _player shows
   only when a player man is in the ladder band (S1, S2); it is a trace, not a fault.
3. No desync: the roll is `rand`, the thread generator Random(1.0f) [I]. Play test 1 in a 2-player LAN game with the
   same shots; no "out of sync". Watch a replay of it: the same men die.
4. Ramp-edge misread ring: a strong layer whose ramp ends at the burst edge reads as the ladder band in a thin ring,
   median 2 mm, widest 9 cm (bullet600 at 63 m), 8 cm and 7 cm (sturmtiger). Fire the 28 cm gun once at the soldier
   ladder and look for a man dying off the expected ring; expect none seen.
5. Light cover: men behind the wood fence and sandbags of row W, 2-6 m from the burst, with W2 on and then off. W2 on:
   the deaths match today (RobZ) plus the ladder rolls. W2 off: only the ladder kills; note the difference.
6. Frame time: 10 shots of the 152 mm into S1-S4 (about 60 men in the rings); compare the frame time with RobZ alone
   (same shots). Expect no visible stall.
7. A 600 HP man: give one soldier 600 health in the editor and stand him 1 m from the post. Expect dead each time
   (core kill is 100000 damage). On the 50 % ring he dies as often as a 150 HP man: the roll is the same [I].
8. Kill credit and friendly fire: the kill list must name the gun for ladder kills; own men in the ladder band die as
   enemy men do (friendly fire as today).
9. AP hit on a tank of row V next to a man 2 m away: today's handling (strong band, W2); the man dies only as in RobZ.
10. 20 mm AA HE (owner 2026-11-30, 20-30 mm core): place a 20 mm AA gun (Flak 38 or any gun firing
    bullet20.ger.zenite.fg) on the gun line in the editor, and men by hand at 0.5, 0.75, 1.0, 1.25, 1.5 and 2 m from
    one marker post. Attack ground on the post, 20 shots, count by shot distance (the burst, not the post).
    Expect: dead every time inside 0.79 m (core); about half at 0.9 m (50 % ring); a few to 1.14 m (10 % ring); none
    beyond 1.40 m (rz) from the ladder layer. The strong layers (0.8 at 0.1-0.2 m, 0.2 at 1.5-2.5 m) add as today.
    game.log: no robz_blast_f_core_alive. Repeat with the 30 mm (bullet30.ger.zenite.fg): core 0.79 m, rz 2.03 m.

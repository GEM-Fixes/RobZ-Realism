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

# RobZ: in-game test of the shrapnel time fuze and the pierce entity (test set 30.3)

Built 2026-11-29 for owner 30.3 "build the test set". Not run in the game. Everything here is test-only and lives in
the blast test range sub-mod (E:\RobZ Realism\robz blast test range\); no RobZ unit or round changes.
What it tests:
- owner 23.1: the time fuze traced back along the flight line: at ground hit, find the point B 3 m back up the line
  the shell came along, and burst there;
- owner 23.3: a pierce entity at the burst point that detonates through the engine's "cumulative" path, so the
  piercing is done by a real jet bullet (3 mm at the burst point, 2 mm at 16 m, 1 mm at 32 m).
Build script: robz blast test range\build\fuze_test.js (run after canister_test.js; `node fuze_test.js --write`).

------------------------------------------------------------------------------------------------------------------------
## 1. The rounds

All four are loaded in each of the four US 37 mm M3 lane guns (c25, c50, c100, cwall), 5 of each, by the start
trigger. Their names show as raw keys in the ammo list (no text keys on purpose).

| round (ammo list)              | what it does                                                         | risk  | # |
|--------------------------------|----------------------------------------------------------------------|-------|---|
| bullet37 us robz_test_dud      | control: same shell, no tail; nothing should happen beyond the shell | none  | 1 |
| bullet37 us robz_test_air      | T1: the flying carrier bursts at 30 m and detonates along its flight | lower | 2 |
| bullet37 us robz_test_trace    | T2 flat: trace-back at ground hit, pierce entity flies to B, bursts  | high  | 3 |
| bullet37 us robz_test_steep    | T2 plunging: the same on a slow, curved arc (60 m/s, gravity 9)      | high  | 4 |

Why this order (crash risk, from the engine code, not from a run):
- Both T1 and T2 need the two engine-named stuffs cumulative_launcher and cumulative_charge. If either does not load,
  game.log shows `No Stuff found for tags 'cumulative_launcher'` (or `'cumulative_charge'`) and the game crashes at
  the first detonate (eDamageCumulative.cpp:37-46). That risk is the same for every round but the dud.
- T1 is safer: its carrier is made by the shell's tail, so it gets the gun's crew as its owner when the generator's
  owner is an actor (eParticleGeneratorEntity.cpp:96-103) [I]. It uses no pointer, no impulse, no nested spawn.
- T2 is riskier: the pierce entity is made by a script spawn, so it has NO owner. The jet bullet then runs with a
  null owner. Every bullet line read checks that owner first (eBullet.cpp:407, 495, 777, 826, 869, 920, 931;
  eInflictor.cpp:38-60; eInteractionTerrain.cpp:29-32), so a crash is not expected [I], but it is not proven.
  T2 also relies on two unrun guesses: the impulse unit (`impulse forward 200` = 10 m/s) and that the pointer keeps
  the flight direction it was made with [I].

------------------------------------------------------------------------------------------------------------------------
## 2. How to start

1. Mods list: "Robz Realism mod 1.31.0", then "RobZ blast test range" after it. Start AS64 / AS2 with the console on
   if you have it (`-console`); the alerts also go to game.log either way.
2. Single player > campaign "RobZ blast test range" > "Blast test range".
3. The four 37 mm canister-lane guns stand at x = -200 facing east. The lanes (see the sub-mod README):
   c25 (men at 9.8 m), c50 (19.6 m), c100 (39.2 m), cwall (wall at 10 m, men at 14 / 18 / 25 m).
4. For each shot: select the lane's gun, pick the round with the ammo button, order attack ground on the point the
   shot list names, fire ONE shot, look, then restart the mission before the next shot (no respawn is built in).

------------------------------------------------------------------------------------------------------------------------
## 3. Shots

| # | round  | lane | aim at                                          | why                                        |
|---|--------|------|-------------------------------------------------|--------------------------------------------|
| 1 | dud    | c25  | the centre man                                  | the shell alone harms nobody               |
| 2 | air    | c100 | the centre man (39 m)                           | burst at 30 m, jet runs on 9 m to the man  |
| 3 | air    | c100 | the truck of row V (about 45 m, y -90)          | a thin plate 15 m past the burst           |
| 4 | trace  | c25  | the ground 1 m BEHIND the centre man (10.8 m)   | B lands about 2 m in front of the man      |
| 5 | trace  | c50  | the ground 1 m behind the centre man (20.6 m)   | same, longer range                         |
| 6 | trace  | c100 | the ground 1 m behind the centre man (40.2 m)   | same, longest lane                         |
| 7 | steep  | c25  | the ground 1 m behind the centre man            | curved arc: B sits higher than on shot 4   |
| 8 | steep  | c50  | the ground 1 m behind the centre man            | the steepest the gun can reach (about 14 d)|

Shot 8: the M3's elevation limit may stop it (it needs about 14 degrees) [T]. If the gun says out of range, skip it.
The 37 mm M3 cannot fire a true plunging arc: "steep" here means a 7 to 15 degree descent, against about half a
degree for the flat rounds. That still tests that B follows the flight line and not the ground.

------------------------------------------------------------------------------------------------------------------------
## 4. What to look for

Markers: RED SMOKE = the burst point B the script worked out. DUST PUFF = where the pierce entity really was when it
detonated (T2 only). Smoke trail = the carrier's flight.
Every step prints a line `ROBZ-ALERT robz_test_<name>: ...` to the console and game.log.

Shot 1 (dud): no ROBZ-ALERT robz_test line at all; the man the shell strikes should live (healthDamage 0) [I].
- A man dies: the shell itself does harm; read the T1/T2 kills with that in mind.

T1 (shots 2, 3), expected lines in this order:
  robz_test_air_spawn -> robz_test_air_detonate -> robz_test_air_detonate_done
- Red smoke about 30 m from the gun, on the line to the aim point, at bore height.
- Shot 2: the centre man dies or is hit; shot 3: the truck shows a 3 mm-class hit (or a hole in the damage view).
- robz_test_air_ground_before_burst or robz_test_air_contact_before_burst instead of detonate: the carrier met the
  ground or something solid before 30 m; aim further or clear the line. Nothing is wrong with the fuze.
- robz_test_air_not_deleted: the carrier outlived its end; harmless, but tell the build job.

T2 (shots 4 to 8), expected lines in this order (`trace` or `steep` in the name):
  _spawn -> _ground_hit -> _pointer -> _burst_point -> _pierce_spawn -> _detonate -> _detonate_done
- Red smoke 3 m back from the landing point toward the gun; on flat shots just above the ground, on steep shots a bit
  higher (about 0.4 to 0.8 m).
- Dust puff on or near the red smoke. Then the jet flies on from there down the line through the landing point.
- The man 1 m in front of the landing point is in the jet's path at about 2 m from B: he should be hit.

------------------------------------------------------------------------------------------------------------------------
## 5. What each outcome means

| what you see                                             | what it means                                          |
|----------------------------------------------------------|--------------------------------------------------------|
| all lines, red smoke and dust together, man hit          | 23.1 and 23.3 work as built: go on to the real rounds  |
| lines stop after _ground_hit (no _pointer)               | the pointer entity did not spawn (def or path)          |
| _pointer but no _burst_point                             | the local_offset spawn failed (smoke_red_norm missing)  |
| red smoke at the landing point, not 3 m back             | local_offset is not in 1/20 m units (eLightView.cpp:399)|
| red smoke 3 m off sideways or up in the air              | the pointer did not take the flight direction           |
| _burst_point but no _pierce_spawn                        | the pointer has no "basis" bone (piece.ext)            |
| dust puff far from the red smoke (tens of metres)        | impulse units differ from the guess: scale 200 down     |
| dust puff on the landing point                           | the impulse did nothing (pierce entity not simulated)  |
| _detonate but no _detonate_done                          | the game hung or crashed inside the detonate           |
| _detonate_done, nothing hit, men in the path              | the jet did not fly or did no harm: check the stuffs    |
| no ROBZ-ALERT line at all on T1/T2                       | the scripts did not load: entity.set copy or include    |

------------------------------------------------------------------------------------------------------------------------
## 6. Crashes, and the step each points at

- Crash right at the first `_detonate` line (T1 or T2), game.log ends with
  `No Stuff found for tags 'cumulative_launcher' (may lead to crash)` or `'cumulative_charge'`:
  the helper stuff did not load (resource/set/stuff/special/ of the sub-mod). eDamageCumulative.cpp:37-46.
- Crash on T2 at `_detonate` with no such warning, while T1 worked: the null-owner path of the jet bullet
  (the pierce entity has no owner). Tell the build job: the pierce entity must be made by a generator, as on T1.
- Crash on T2 at `_pierce_spawn` or right after: the pierce entity def (simulation, volume or extender).
- Crash at the landing (after `_ground_hit`): the pointer spawn with dir_velocity (eIA_Generic.cpp:302-318).
- Crash with no robz_test line printed: a parse error in a test file; game.log names the file and line.
After any crash send game.log and the newest file in log/minidumps/.

------------------------------------------------------------------------------------------------------------------------
## 7. Where game.log is

<Documents>\My Games\Men of War - Assault Squad 2\log\game.log (overwritten at every start; copy it before the next
start). Crash dumps: the same log\minidumps\ folder. With `-instance N` the folder name gets " - instance N".
Documents may be moved to OneDrive; then look under the OneDrive Documents folder.
Search the log for `ROBZ-ALERT robz_test` and for `No Stuff found`.

------------------------------------------------------------------------------------------------------------------------
## 8. Canister grid (design D, test round "cgrid", added 2026-11-29)

Not run in the game yet. Design and numbers: robz-canister-study.md section 13. Build: E:\arsenal-tmp\wave10\grid\
gridgen.js (`node gridgen.js --write`, run AFTER post.js, canister_test.js and fuze_test.js; those rebuild 0.mi).
Every 37 mm lane gun (c25, c50, c100, cwall) and the two grid-lane guns carry 10 "canister" (C) and 10 "cgrid" (D).
Grid lanes, guns at x = -200 facing east:
- dhouse (y = -110): wooden house (house_wood_4) whose corner covers the left of the line from about 20 m; AI men at
  40 m (+2.8 behind the house, on the line, -2.8 open) and 60 m (+4.2 behind, -4.2 open).
- dhull (y = -55): empty enemy Pz II F side-on at 15 m, a little left of the line; men at 30 m (+2 behind, on the
  line, -2 open).

| # | lane   | round    | aim (attack ground) | expect (D)                                              | C (compare) |
|---|--------|----------|---------------------|---------------------------------------------------------|-------------|
| 1 | c25    | cgrid    | centre man          | 5 trails, a level fan; centre/inner men die (1.00/0.95) | 0.98 / 0.64 |
| 2 | c50    | cgrid    | centre man          | centre 0.83, edge 0.30 (10 shots, count deaths)         | 0.84 / 0.84 |
| 3 | c100   | cgrid    | centre man          | centre 0.32, edge 0.15                                  | 0.46 / 0.23 |
| 4 | dhouse | cgrid    | line man, 40 m      | left trails end at the corner; +2.8, +4.2 never die     | +2.8: 0.23  |
| 5 | dhull  | cgrid    | line man, 30 m      | trails end at the hull; +2 never dies; others 0.30      | +2: 0.32    |
| 6 | cwall  | cgrid    | centre man          | every trail ends at the wall; nobody behind dies        | nobody      |
| 7 | any    | canister | as 1-6              | the C figures, for the side-by-side count               | -           |

Rising ground: the flat range has none. Proxy: on c50, attack ground 5 m short of the men; the low trails should end
where they touch the ground (console robz_test_cell_ground). A slope map is an open point.

Cost (volley): fire all 6 guns' cgrid at once, then 10 guns' worth (fire again before the first cells end, about
0.8 s). Note the frame rate before and during; then the same with "canister". D has 5 bodies + 76 blasts + 15 model
swaps per shot against C's 1 + 38.

What the console and game.log should show:
- one `robz_test_cell_end`, `robz_test_cell_contact` or `robz_test_cell_ground` per cell, 5 per shot;
- never `ROBZ-ALERT robz_canister_cell_not_deleted`, `..._contact_at_muzzle` or `..._ground_at_muzzle`;
- never `SetSkeleton() failed` (a growth def did not load);
- no script errors naming robz_test_grid.inc or canister_cell_37.
Also watch: which side the l cells take (left of the shell's line = toward +y); whether the trail survives the first
growth step at about 15 m; whether a cell stalls or bunches after a ground touch.

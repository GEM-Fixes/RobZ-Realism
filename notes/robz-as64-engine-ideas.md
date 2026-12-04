# RobZ Realism: AS64 engine changes: ideas, described broadly, none built

| item    | value                                                                                      |
|---------|--------------------------------------------------------------------------------------------|
| date    | 2026-11-29 (late)                                                                          |
| status  | IDEAS ONLY. No AS64 engine code is written for RobZ for now. Nothing here was run in game. |
| source  | robz-safety-redesign-plan.md (Part 1 E1-E3, Part 2 A1-A9), robz-deep-dive-review.md,       |
|         | robz-canister-study.md, robz-blast-safety-suggestions.md, wave 1 `captured` records        |
| engine  | pointers are relative to C:\dev\as64\src (game\ or gem\)                                   |

Owner (2026-11-29): "Also drop the as64 engine changes. Only describe them broadly for jow" (for now).
Owner again (2026-11-29, after a design job found that the turned-out man's view cannot be switched in data):
"Add to notes no writing engine work for now."
Rule: no engine work is written for RobZ for now. That means no engine code, no patch, no engine build. A wish
that needs the engine gets one broad entry below and its data-only fallback; the mod keeps what the data can do.

So the mod keeps one data set that runs on the original game and on AS64. Every design note works on its data-only
path. The only engine change that had been written (canister ring owner) was taken out of the engine tree again;
its diff is kept at E:\arsenal-tmp\wave3\canister-engine\ring-owner.patch.

Each entry: what it would give in play, what the mod does without it, rough size, the design question it touches.

## Ideas

1. Canister ring owner and kill credit.
   Gives: canister rings follow the lobby friendly-fire rule and their kills count for the gun crew.
   Without: rings are sourceless: they harm every side and credit nobody (on AS2 and AS64 alike).
   Size: small. Touches: plan A4, Q4 (far ring); canister study. Where: gem/render/eParticleGeneratorEntity.cpp:105.
2. Guns and bots pick canister by themselves.
   Gives: a gun crew switches to canister when infantry is close, without the player loading it.
   Without: canister is fired only when it is loaded by hand.
   Size: medium (a per-ammunition range test in the vehicle brain). Touches: canister study (targeting).
3. Per-face armour table.
   Gives: own values for roof, belly, lower glacis and the other faces of one armour area.
   Without: top = bottom per area; split model volumes unit by unit, or leave roof = belly (plan A3, Q5).
   Size: medium in the engine, large in data. Touches: A3 steps 7-8, A5 band tags. Where: game\entity\
   eGameEntityArmor.cpp:117.
4. Vision cost for buttoning up.
   Gives: a commander who closes his hatch sees less, so the open hatch (and its exposure, A9) is a real trade.
   Without: buttoning up costs only the commander MG; no data lever for vision is known (plan A9.6, Q7).
   Size: small. Touches: A9, Q7.
5. Real hit side in blast_hit (Part 1 E1).
   Gives: left, right and top work in blast scripts, so wear and spall can be per face for near bursts.
   Without: front or back by the burst position, per half (Part 1 D1 + D2); 9 of 15 side blocks stay dead.
   Size: small. Touches: S1, S6; blast safety suggestions F1. Where: game\damage\edamageblastwave.cpp:314.
6. Remove or add one inventory item by chance.
   Gives: the owner's "50 percent chance of one rare round" on captured units.
   Without: the one-round limit only; the chance is not in.
   Size: small (one script action). Touches: wave 1 part `captured`.
7. Skip blast handlers for allies when friendly fire is off (C21, R5).
   Gives: own barrage danger-close no longer wears, stuns or bails own vehicles.
   Without: handlers run for allies at full energy; keep open-top odds low and document it.
   Size: small. Touches: S6, A9 (open tops near own fire).
8. Remove the rand debug break (C45, defect 24).
   Gives: no shared crash when the random seed hits one value.
   Without: about 1 in 4.3e9 per roll, accepted. Size: small. Where: game\interaction\eIA_If.cpp:347.
9. An `armor_stop` ratio event (C44).
   Gives: scripts know how close a stopped shot came to going through, for spall and wear.
   Without: the engine's near-limit band 0.77-0.91 is used as a guess (A6). Size: small. Touches: A6, S7.
10. Penetration details: slope per ammunition, overmatch, residual after a plate, pass spread, HEAT stand-off behind
   skirts, jets along the surface normal (C25, C33).
   Gives: closer real penetration on sloped, thin and spaced armour.
   Without: today's engine rules. Size: large. Touches: S6.
11. Soft links for blast entities (save during a long tail, R16).
   Gives: big rings can reach farther without a save risk.
   Without: ring radius capped at 30 m (A4, A2.6). Size: medium.
12. Numeric fatigue per armour area and a `blast_ratio` condition (Part 1 E2, E3).
   Gives: wear kept by the engine, ratio computed in the engine.
   Without: the tag pool and generated band tags (Part 1, A5). Size: medium. Touches: S1, S6.
13. A per-seat fitness scale for accuracy and reload (A1 option I-c).
   Gives: a wounded gunner aims worse, not only slower.
   Without: wounds act through reload delays, movement limits and com_mode (A1). Size: small to medium. Touches: Q2.
14. Count boarded men's kit in the explosive total (A2.7).
   Gives: grenades, mines and satchels of passengers go up with the vehicle.
   Without: not counted. Size: small. Touches: A2 (explosion size).
15. Switch one seat view by script (owner 2026-11-29: the turned-out man's view should go when he goes down).
   Gives: the top MG man's 90 degree view only while he is up; buttoned-up tanks see less.
   Without: the view is on whenever the seat is filled, hatch up or down. Size: small.
16. A time fuze on a shell, and per-ammo range limits in the vehicle brain (shrapnel build 2026-11-29).
   Gives: a shrapnel round bursts on its own flight after a fuze time, either one fixed per ammo or set from the
   aim range when the gun fires; the brain also takes a minimum and maximum range per ammo, so the AI loads
   shrapnel only when the target sits inside its zone. Howitzer shrapnel becomes possible, because the burst
   follows the aim on any arc and at any range.
   Without: a ring carrier flies the shell's arc and lays fixed-time rings (data only, scripts in dummy.inc);
   one fixed fuze per round bursts at 89 m game; howitzers get no shrapnel (stage 2 not built); the AI keeps
   the round only after a man loads it by hand.
   Replaces: the ring carrier, its rings and the fixed fuze time.
   Size: medium. Touches: shrapnel design sections 9 and 10, S2 (one fixed fuze), S4 (howitzers), canister.
17. Canister, shrapnel and buckshot as sampled bullets (design 2026-11-30, section "Canister in the engine").
   Gives: the balls are real bullets, but only the few that matter are flown: walls, gun shields, prone men,
   armour, kill credit, friendly fire and flight time all follow the normal bullet rules; the dust lands where
   and when balls land; about 15 to 50 bullet traces per shot.
   Without: the ring system (20 rings, 36 blasts per 76 mm shot; 23 and 41 on the 37 mm; kill roll in
   human.inc, sourceless).
   Replaces: ideas 1 and, for shrapnel together with idea 16, the ring carrier.
   Size: medium (one new file of about 300 lines, one data block, two call sites).

Not run in the game.

## Canister in the engine

| item    | value                                                                                          |
|---------|------------------------------------------------------------------------------------------------|
| date    | 2026-11-30                                                                                     |
| status  | DESIGN ONLY, high level. No engine code written, nothing built, nothing deployed, nothing run. |
| asked   | Owner 2026-11-30: "think of a high level on how to implement canister in the engine code       |
|         | efficiently to where it works and looks good without deploying it. Think deep on that. As well |
|         | as a way to test and verify the looks, functionality, and performance impact yourself."        |
| read    | game/entity/eBullet.h, eBullet.cpp:225,634-680; game/entity/eWeaponShooterBullet.cpp:120-215,  |
|         | 351-446; game/damage/edamageblastwave.cpp:134-302; gem/render/eParticle*.cpp [V code]          |

### C1. What the problem really is

A 76 mm canister holds 549 balls, a 45 mm 137, a 37 mm 122 (canister study, section 6). Almost all of them hit
the ground or fly off. A man at 100 m in the middle of the 76 mm pattern is hit by about 2 balls, at 50 m by
about 8 (study 12.4). So the work that matters per shot is small: a handful of balls per man who stands in
the cone. Everything else is only something to look at.

The data-only ring system pays for the whole cone instead: 20 rings and 36 blasts per 76 mm shot (37 mm: 23
and 41; build log of canister_v2.js; "43" in earlier notes was the ring count of both calibres). Each blast
asks the entity tree for everything in its sphere, then traces one ray per target against the volumes of every
other target (edamageblastwave.cpp, CollectTargets and Start), then runs the kill roll script per man. It also
has no owner (no kill credit, hits friends), has steps in its density, and cannot see a wall as a bullet does.

### C2. The mechanism: fly only the balls that matter

One small routine, called once per shot. Name here: the pattern sampler.

1. FIND. One query of the entity tree for the cone (apex at the muzzle, axis = the fired direction with the
   normal gun spread already applied, length = the round's range, half-angle from the data). The same kind of
   query one blast makes today, made once. Result: the men, guns and vehicles in the cone. Sort by entity id,
   so every machine in a multiplayer match walks them in the same order.
2. COUNT. For each target: expected balls = balls of the round x share of the pattern that the target covers.
   The share = pattern density at the target's angle off the axis (centre 1.5x, edge 0.5x the mean, as in the
   study) x the area of the target's box as seen from the gun / distance squared. A prone man is a small box
   and so gets fewer balls by himself. Draw the count from that expected value with the game's own synced
   random numbers (the ones the gun spread uses, gem/math/eRandom.h). Cap it: 4 per man, 6 per vehicle or
   gun, 48 per shot (a man is dead after one hit; more adds cost and nothing else).
3. FLY. Each counted ball becomes one normal pooled bullet (eBullet) of a small "canister ball" ammo, aimed at
   a random point of the target's box, led by the target's speed x the flight time, and set to end just behind
   the target (eBullet::SetMaxDistance). From here on nothing is new code: the bullet is traced each frame
   like a rifle bullet (eBullet::Move), so a wall, a sandbag, a gun shield, a truck or another man in the way
   stops it; armour and pierce tables, wounds, the death animation, the hit effect, the kill credit and the
   friendly-fire rule all come from the bullet code and the mod's existing data. Bullets are already in the
   sync check and in save games (eBullet::SyncCheckAll, WriteAll, ReadAll).
4. BACKGROUND. 8 to 12 more balls are drawn from the whole pattern with no target and flown as the same
   bullets. They are honest balls: they break glass and fences, kick real dust where they land, and can hit a
   man who walks into the cone after the shot. The expected count of step 2 is scaled down by their share, so
   nobody is counted twice.
5. LOOK. See C4.

Why the result is right and not a trick: the 549 balls are independent. Splitting them into "the ones that
happen to point at something" and "the rest" changes nothing as long as each group is drawn with its true
chance. Step 2 draws the first group directly; the rest hits ground and is drawn as a picture.

Shrapnel is the same routine, called at the burst point of the shell in flight with the shell's direction as
the axis (needs the time fuze of idea 16). Buckshot needs no sampler: 9 balls are just 9 bullets (a "balls per
shot" number on the weapon), which also replaces the shotgun blast.

### C3. Where it goes in the code (for whoever builds it)

| piece                     | place                                                           | size            |
|---------------------------|-----------------------------------------------------------------|-----------------|
| data block                | the ammo's bullet stuff (eStuffBullet), a new block, see below  | about 40 lines  |
| call at the muzzle        | eWeaponShooterBullet.cpp, where the one bullet is made (:156)   | about 10 lines  |
| call at a shell's burst   | eBullet, where a fuzed shell ends (idea 16)                     | about 10 lines  |
| the sampler               | new game/entity/eCanister.h/.cpp                                | about 300 lines |
| debug print and counters  | console vars dbg_canister, dbg_quant_time (C6)                  | about 60 lines  |

Data, per canister round (names are a proposal):

    {canister
        {balls 549}             ; real ball count
        {ball "canister ball 12"} ; the ammo each flown ball uses: speed, damage and pierce by distance
        {half_angle 5.5}        ; cone, degrees
        {centre 1.5} {edge 0.5} ; density across the cone
        {range 100}             ; game metres, the scaled real reach
        {background 10}         ; untargeted balls flown
        {cap_man 4} {cap_vehicle 6} {cap_shot 48}
    }

Only AS64 would read the block. The mod must still load on the original game, which keeps the rings: how the
block is kept away from the original game's parser (an AS64-only file, or a key the old parser skips) is not
checked [T].

### C4. Looks

- At the muzzle: the normal gun flash plus one sprite effect, a short cone of fast streaks (plain particles,
  about 60, life about 0.25 s). Plain particles are not entities and cost almost nothing; the particle pool
  holds 40000 (gem/render/eParticle*.cpp). It is an ordinary effect file, like any muzzle flash.
- In the air: every second or third flown ball carries the bullet's normal tracer (eBullet has one). These
  are the balls that really hit, so what is seen is what happens. Nothing spins, nothing is a model.
- On the ground: every flown ball makes the normal small bullet strike where and when it lands (dirt kick,
  wall chip, blood). Around them a second, picture-only group of 20 to 40 strikes is laid over the pattern:
  a terrain height lookup each, no trace, no damage, drawn with unsynced random numbers and only when the
  spot is on screen. They appear near to far as the cloud arrives, not in rings.
- At distance: effects are placed in the world once and then live on their own, so they do not vanish when
  the shell or a carrier is removed (the fault of the mesh balls).

### C5. Cost, and what else was weighed

Per shot: 1 tree query, then about 15 to 50 bullets flying for 0.1 to 0.6 s. That is the load of one machine
gun burst of two to three seconds. Today: 36 to 41 blasts, each with its own tree query, a ray per target against
every other target, and a script roll per man. Neither figure has been measured in the game (C6).
A hard bound exists (cap_shot); a second bound can drop the background balls when many canister bullets are
already alive (decided from game state, so it stays in sync).

| way                                        | cost per 76 mm shot            | why not                              |
|--------------------------------------------|--------------------------------|--------------------------------------|
| every ball a real bullet                   | 549 bullets                    | too many; fine for buckshot (9)      |
| no balls: a hit chance and one line-of-    | 1 ray per man, no flight       | cover is yes or no per man, armour   |
| sight ray per man                          |                                | and shields must be written anew, no |
|                                            |                                | flight time, nothing breaks          |
| a few thick "bundle" bullets               | 10 to 20 swept volumes         | new hit code, new damage code        |
| rings with an owner (idea 1)               | as today                       | fixes credit only                    |
| sampled bullets (this design)              | 1 query + 15 to 50 bullets     | chosen                               |

Known weak points:
- A ball aimed at man B that is stopped by man A in front counts for A, who also has his own count: A is hit
  a little too often. With one hit killing, the effect is small. Clean fix: a flown ball harms only its own
  target and anything that was not in the list.
- A man who enters the cone after the shot is only hit by a background ball.
- Open vehicles: the crew must be listed as men, not hidden behind the vehicle's box [I].
- At very short range the caps cut the count (30 expected, 4 flown): no change in kills.

### C6. How Claude would test it without the owner's eyes

Nothing below was run. Stage A needs no game and no engine work. Stages B to D need: the "no engine work"
rule lifted for this, a build of AS64 into a folder of its own (not the owner's install), and the owner's
yes to start a game from the session (the launch tools refuse without ARSENAL_ALLOW_LAUNCH=1). Every run
uses its own instance (-instance N: own pipe, own profile folder, own log), so the owner's editor and game
are not touched.

A. The mathematics, offline (node, no game). Two programs over the same rows of men as the test range:
   (1) brute force: all 549 balls as rays against boxes, with walls; (2) the sampler exactly as in C2.
   10000 shots each. Pass: the kill chance per row and per side offset agrees within the noise, also with men
   one behind another, prone men, moving men and a wall; both agree with the "real P" column of study 12.4.
   Also printed: bullets per shot (mean, worst), which is the cost bound.
B. Function in the game. A generated range mission (tools/edrun, tools/testmap) with rows of men, started
   with -game, the gun fired by the mission script, no clicks. The engine prints one line per shot under
   dbg_canister 1 (targets, expected, flown). 200 shots at fast game speed (edrun very_fast, or the quant
   ratio). Pass or fail is read from the log:
   - kills per row within three sigma of stage A;
   - a wall row, men behind a gun shield, a truck in the way: no kills behind full cover;
   - friends in the cone follow the lobby friendly-fire setting; kills are credited to the gun;
   - men running across the cone are hit as often as standing men;
   - a save in mid flight loads and ends the same way.
   Multiplayer: two instances on one PC in a local match, the same shots; no "Desync detected" in either log;
   a replay of the match plays to the same result.
C. Performance. The engine has no profiler (dbg_stats is registered and read by nothing), so two measures:
   - a timer in the build: time per quant spent in bullets, in blasts and in the sampler, printed every N
     quants (dbg_quant_time). Reported: mean and the worst single quant, because a stutter matters more than
     an average;
   - wall clock, A against B: one stress mission, 20 guns firing volleys at 200 men, a fixed number of quants
     at unlimited game speed, sound off. Four runs, five times each, medians: guns silent / today's rings /
     engine canister / the same guns firing a machine gun at the same bullet rate (the yardstick).
   Result: milliseconds per shot for rings and for the engine way, and the worst quant of each. tools/memsample
   watches the bullet pool.
   The ring system's cost can be measured this way today, with no engine change (wall clock only).
D. Looks. A fixed camera in the test mission (gunner, side, target end) and screenshots at fixed game times
   after a shot (0.05, 0.15, 0.4, 1.0 s), taken by tools/uidrive or the game shot tool and cut by
   tools/shotcrop into one sheet per build. Claude reads the pictures against a list: a cone at the muzzle;
   streaks straight, not spinning; strikes on the ground near before far; nothing missing at 150 m that is
   there at 30 m; no strike behind a wall. The same sheets of today's ring build beside them.
   Limit: stills show faults and layout, not how it feels in motion. The owner's eye stays the last check.

### C7. What this does not solve

- It is AS64 only. RobZ in the owner's game runs on the original exe; there the rings stay.
- The AI still does not choose canister by itself (idea 2) and has no range limits per round (idea 16).
- The owner rule stands: no engine work for RobZ for now. This section is a description, not a task.
